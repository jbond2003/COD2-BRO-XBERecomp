// Shared player code of the game module: weapon lookups and ammo, the player's inventory slots, the pmove helpers
// (pm at 0x0092eff4, its player state first), player events, the player state copied into its entity state, the move
// scale, weapon spread and a trajectory's position and velocity.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kPm = 0x0092EFF4;            // pm: +0 the player state, +0xa, +0x7c/+0x80 the touch list
constexpr uint32_t kWeaponDefs = 0x0095F4D8;    // bg_weaponDefs: a pointer to the weapon defs' pointers
constexpr uint32_t kLastWeapon = 0x0095F4D4;    // bg_lastWeaponIndex
constexpr uint32_t kPmlMsec = 0x0095FFA8;       // pml.msec
constexpr uint32_t kPredictableOnly = 0x008D2188;  // a pointer to the events that are only predicted (ended by <= 0)
constexpr uint32_t kGravity = 0x0094D450;       // g_gravity's value

uint32_t Pm() { return title_global<uint32_t>(kPm); }
uint32_t Ps() { return at<uint32_t>(Pm(), 0); }

// the weapon def of a weapon index (signed, as the game's movsx gives it)
uint32_t WeaponDef(int32_t weapon) { return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), uint32_t(weapon) * 4); }

// the address of the player's ammo in the weapon's clip slot (+0x5a0 -> ps +0x280)
uint32_t ClipAmmoAddr(uint32_t weapon) { return Ps() + 0x280 + at<uint32_t>(WeaponDef(int32_t(weapon)), 0x5A0) * 4; }

// the case of a jump table the game's code takes for an index: the target address in the table
uint32_t JumpTarget(uint32_t table, uint32_t index) { return title_global<uint32_t>(table + index * 4); }

// a weapon held in an inventory slot byte takes a slot (+0xa0 set)
bool TakesSlot(int8_t weapon) { return at<uint32_t>(WeaponDef(weapon), 0xA0) != 0; }

// a + (b - a) * frac, as the game's SSE does it
float Lerp(float a, float b, float frac) {
    float v = b - a;
    v = v * frac;
    return v + a;
}

}  // namespace

// the index of the weapon whose hash (+4) is hash, among bg_weaponDefs[0..last]; when none is, the loop counter
// with its low byte cleared (the game's al = 0)
uint32_t BG_FindWeaponIndexForHash(uint32_t hash) {
    const int32_t last = title_global<int32_t>(kLastWeapon);
    int32_t i = 0;
    if (last >= 0) {
        for (; i <= last; i++) {
            if (at<uint32_t>(WeaponDef(i), 4) == hash) return uint32_t(i);
        }
    }
    return uint32_t(i) & ~0xFFu;
}

// the player's ammo in the weapon's clip; whether it is empty; amount taken from it (returns the clip's address)
int32_t PM_GetClipAmmo(uint32_t weapon) { return title_global<int32_t>(ClipAmmoAddr(weapon)); }
bool PM_ClipIsEmpty(uint32_t weapon) { return PM_GetClipAmmo(weapon) == 0; }
uint32_t PM_WeaponUseAmmo(uint32_t weapon, int32_t amount) {
    const uint32_t clip = ClipAmmoAddr(weapon);
    title_global<uint32_t>(clip) = title_global<uint32_t>(clip) - uint32_t(amount);
    return clip;
}

// counts the pm_time (+0x30) down by pml.msec; when it runs out, clears it and the time flags of pm_flags (+0x2c)
void PM_DropTimers() {
    const uint32_t ps = Ps();
    const int32_t time = at<int32_t>(ps, 0x30);
    if (time == 0) return;
    const int32_t msec = title_global<int32_t>(kPmlMsec);
    if (msec >= time) {
        at<uint32_t>(ps, 0x2C) &= 0xFFFBDCFFu;
        at<uint32_t>(Ps(), 0x30) = 0;
    } else {
        at<int32_t>(ps, 0x30) = Wrap(uint32_t(time) - uint32_t(msec));
    }
}

// queues a predictable event and its parameter (low bytes) in the player state's ring of 4 (+0xc8 events, +0xd8
// parameters, +0xc4 the sequence); event 0 does nothing
void BG_AddPredictableEventToPlayerstate(uint32_t ps, uint32_t event, uint32_t parm) {
    if (event == 0) return;
    at<uint32_t>(ps, 0xC8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = uint8_t(event);
    at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = uint8_t(parm);
    at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
}

// the same for pm's player, with parameter 0
void PM_AddEvent(uint32_t event) {
    const uint32_t ps = Ps();
    if (event == 0) return;
    at<uint32_t>(ps, 0xC8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = uint8_t(event);
    at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = 0;
    at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
}

// adds an entity number to pm's touch list (+0x7c count, +0x80 numbers, 32 at most) unless it is 0 or already there
void PM_AddTouchEnt(uint32_t entity) {
    if (entity == 0) return;
    const uint32_t pm = Pm();
    const int32_t count = at<int32_t>(pm, 0x7C);
    if (count == 0x20) return;
    for (int32_t i = 0; i < count; i++) {
        if (at<uint32_t>(pm, 0x80 + uint32_t(i) * 4) == entity) return;
    }
    at<uint32_t>(pm, 0x80 + uint32_t(count) * 4) = entity;
    at<uint32_t>(pm, 0x7C) = at<uint32_t>(pm, 0x7C) + 1;
}

// the legs animation (+0x4ec, its toggle bit 0x200 flipped each time) unless the player is dead (+0x24 from 4) or
// pm +0xa is clear; anim 0 above the +0x88 limit becomes 0x17; in mode 5 (0x00960020 -> +0x94) it is stored as is
void PM_StartLegsAnim(uint32_t anim) {
    const uint32_t ps = Ps();
    if (at<int32_t>(ps, 0x24) >= 4) return;
    if (at<uint8_t>(Pm(), 0x0A) == 0) return;
    if (at<int32_t>(title_global<uint32_t>(0x00960020), 0x94) == 5) {
        at<uint32_t>(ps, 0x4EC) = anim;
        return;
    }
    if (anim == 0 && at<float>(ps, 0x88) > g(0x0083EC18)) anim = 0x17;
    at<uint32_t>(ps, 0x4EC) = (~at<uint32_t>(ps, 0x4EC) & 0x200) | anim;
}

// the player state into its entity state: origin, angles, the lean (+0x78 as a signed byte), the newest predictable
// event's parameter, and every external event since the last call (+0xe8 up to +0xc4) that is not only predicted;
// the predictable-only list is searched up to its first value <= 0, and an event is added only when that value is
// below 0
void BG_PlayerStateToEntityState(uint32_t es, uint32_t ps) {
    at<uint8_t>(es, 0x00) = 1;
    at<uint32_t>(es, 0x14) = 1;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(es, 0x20 + i) = at<uint32_t>(ps, i);
    at<uint32_t>(es, 0x38) = 1;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(es, 0x44 + i) = at<uint32_t>(ps, 0x9C + i);
    const int32_t lean = at<int32_t>(ps, 0x78);
    float leanf = float(lean);
    if (lean > 0x80) leanf = leanf - g(0x0083ECF4);
    at<float>(es, 0x94) = leanf;
    at<uint32_t>(es, 0x10) = at<uint32_t>(ps, 0xC0);

    // the newest predictable event's parameter (at most 4 behind)
    const uint32_t seen = at<uint32_t>(ps, 0xFC), sequence = at<uint32_t>(ps, 0xC4);
    if (int32_t(seen - sequence) < 0) {
        if (Wrap(sequence - seen) > 4) at<uint32_t>(ps, 0xFC) = sequence - 4;
        at<uint8_t>(es, 0x04) = at<uint8_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xFC) & 3) * 4);
        at<uint32_t>(ps, 0xFC) = at<uint32_t>(ps, 0xFC) + 1;
    } else {
        at<uint8_t>(es, 0x04) = 0;
    }

    // the external events
    uint32_t seq = at<uint32_t>(ps, 0xE8);
    if (seq != at<uint32_t>(ps, 0xC4)) {
        const uint32_t list = title_global<uint32_t>(kPredictableOnly);
        do {
            const uint32_t slot = seq & 3;
            const uint8_t event = at<uint8_t>(ps, 0xC8 + slot * 4);
            uint32_t i = 0;
            if (at<int32_t>(list, 0) > 0) {
                int32_t v = at<int32_t>(list, 0);
                while (v != int32_t(event)) {
                    v = at<int32_t>(list, (i + 1) * 4);
                    i++;
                    if (v <= 0) break;
                }
            }
            if (at<int32_t>(list, i * 4) < 0) {
                at<uint8_t>(es, 0xB4 + (at<uint32_t>(es, 0xB0) & 3)) = at<uint8_t>(ps, 0xC8 + slot * 4);
                at<uint8_t>(es, 0xB8 + (at<uint32_t>(es, 0xB0) & 3)) = at<uint8_t>(ps, 0xD8 + slot * 4);
                at<uint32_t>(es, 0xB0) = at<uint32_t>(es, 0xB0) + 1;
            }
            seq++;
        } while (seq != at<uint32_t>(ps, 0xC4));
    }
    at<uint32_t>(ps, 0xE8) = at<uint32_t>(ps, 0xC4);
    at<uint8_t>(es, 0x03) = at<uint8_t>(ps, 0x80);
    at<uint32_t>(es, 0x0C) = at<uint32_t>(ps, 0x60);
}

// the move scale of a usercmd: speed (+0x50) * the largest of |forward|, |right|, |up| / (127 * |move|) on the x87,
// times the stance's speed scale (+0x430; +0x438 or +0x434 when the vertical move +0x4c is 0 and pm_flags bit 7 is
// clear), and more for pm types 2 and 3; 0 for no move
float PM_CmdScale(uint32_t cmd) {
    const int32_t forward = at<int8_t>(cmd, 0x14), right = at<int8_t>(cmd, 0x15), up = at<int8_t>(cmd, 0x16);
    int32_t max = std::abs(forward);
    if (std::abs(right) > max) max = std::abs(right);
    if (std::abs(up) > max) max = std::abs(up);
    if (max == 0) return 0.0f;
    const uint32_t ps = Ps();
    const double speed = X87(double(at<int32_t>(ps, 0x50)) * double(max));
    double total = X87(double(right * right) + double(up * up));
    const double ff = X87(double(forward) * double(forward));
    total = X87(total + ff);
    double len = X87(std::sqrt(total));
    len = X87(len * double(g(0x0083ED88)));
    const float scale = float(X87(speed / len));
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    float stance;
    if (!(flags & 0x80) && at<float>(ps, 0x4C) == g(0x0083EAFC)) stance = at<float>(ps, (flags & 0x10000) ? 0x438 : 0x434);
    else stance = at<float>(ps, 0x430);
    float v = stance * scale;
    const int32_t type = at<int32_t>(ps, 0x24);
    if (type == 2) v = v * g(0x0083EC9C);
    if (type == 3) v = v * g(0x0083ECD0);
    return v;
}

// how much more ammo the player state can take for the weapon: room in its ammo slot (+0x598, max 0x00929818) or,
// with +0x6ec set, its clip slot (+0x5a0, max 0x00935338); for shared ammo (+0x5b0 from 0, max 0x00934a68) the
// group's maximum less each distinct slot of the group's weapons the player has (bits +0x3f0). The game marks the
// slots it has counted in two tables of 0x5c on its stack; the game's data has no slot past them.
int32_t BG_AmmoRoomForWeapon(uint32_t weapon, uint32_t ps) {
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    const uint32_t def = at<uint32_t>(defs, weapon * 4);
    const uint32_t ammo = at<uint32_t>(def, 0x598), clip = at<uint32_t>(def, 0x5A0);
    const int32_t shared = at<int32_t>(def, 0x5B0);
    if (shared < 0) {
        if (at<uint32_t>(def, 0x6EC) != 0)
            return Wrap(title_global<uint32_t>(0x00935338 + clip * 4) - at<uint32_t>(ps, 0x280 + clip * 4));
        return Wrap(title_global<uint32_t>(0x00929818 + ammo * 4) - at<uint32_t>(ps, 0x110 + ammo * 4));
    }
    uint32_t room = title_global<uint32_t>(0x00934A68 + uint32_t(shared) * 4);
    uint32_t clip_seen[0x5C] = {}, ammo_seen[0x5C] = {};
    for (int32_t i = 1; i <= title_global<int32_t>(kLastWeapon); i++) {
        if (!(at<uint32_t>(ps, 0x3F0 + uint32_t(i >> 5) * 4) & (1u << (i & 31)))) continue;
        const uint32_t other = at<uint32_t>(defs, uint32_t(i) * 4);
        if (at<int32_t>(other, 0x5B0) != shared) continue;
        if (at<uint32_t>(other, 0x6EC) != 0) {
            const uint32_t slot = at<uint32_t>(other, 0x5A0);
            if (slot < 0x5C && clip_seen[slot]) continue;
            if (slot < 0x5C) clip_seen[slot] = 1;
            room -= at<uint32_t>(ps, 0x280 + slot * 4);
        } else {
            const uint32_t slot = at<uint32_t>(other, 0x598);
            if (slot < 0x5C && ammo_seen[slot]) continue;
            if (slot < 0x5C) ammo_seen[slot] = 1;
            room -= at<uint32_t>(ps, 0x110 + slot * 4);
        }
    }
    return Wrap(room);
}

// the inventory slot (bytes +0x3f8 + slot) that holds the weapon, or with follow set one of its alternate weapons
// (+0x718 chain), by the weapon's slot type (+0x9c: the game's jump table sends types 1 and 2 to slots 1 and 2);
// 0 when the player does not have it
uint32_t BG_GetWeaponSlot(uint32_t ps, int32_t weapon, uint32_t follow) {
    if (!(at<uint32_t>(ps, 0x3F0 + uint32_t(weapon >> 5) * 4) & (1u << (weapon & 31)))) return 0;
    int32_t cur = weapon;
    do {
        const uint32_t def = WeaponDef(cur);
        const uint32_t type = at<uint32_t>(def, 0x9C);
        if (type - 1 > 5) return 0;
        if (JumpTarget(0x002B54A4, type - 1) == 0x002B5448) {
            if (int32_t(at<int8_t>(ps, 0x3F9)) == cur) return 1;
            if (int32_t(at<int8_t>(ps, 0x3FA)) == cur) return 2;
        } else if (int32_t(at<int8_t>(ps, 0x3F8 + type)) == cur) {
            return at<uint32_t>(def, 0x9C);
        }
        if (follow != 0 && at<uint32_t>(def, 0x718) != 0) cur = at<int32_t>(def, 0x718);
    } while (cur != weapon);
    return 0;
}

// the slot a picked up weapon goes to: weapons without +0xa0 take none; slot types 1 and 2 (the game's jump table)
// the preferred primary slot when it is free, else the first primary slot that is free or holds a weapon that takes a
// slot, else 0; the others their type's slot unless a weapon there takes no slot
uint32_t BG_ChooseWeaponSlot(uint32_t preferred, uint32_t weapon, uint32_t ps) {
    const uint32_t def = WeaponDef(int32_t(weapon));
    if (at<uint32_t>(def, 0xA0) == 0) return 0;
    const uint32_t type = at<uint32_t>(def, 0x9C);
    if (type - 1 > 5) return 0;
    if (JumpTarget(0x002B536C, type - 1) == 0x002B52E1) {
        if (preferred == 1 || preferred == 2) {
            const int8_t held = at<int8_t>(ps, 0x3F8 + preferred);
            if (held == 0 || TakesSlot(held)) return preferred;
        }
        const int8_t first = at<int8_t>(ps, 0x3F9);
        if (first == 0 || TakesSlot(first)) return 1;
        const int8_t second = at<int8_t>(ps, 0x3FA);
        if (second != 0 && !TakesSlot(second)) return 0;
        return 2;
    }
    const int8_t held = at<int8_t>(ps, 0x3F8 + type);
    if (held != 0 && !TakesSlot(held)) return 0;
    return type;
}

// a trajectory's velocity at time into result, by its type (+0; the game's jump table): stationary ones and those
// past their end zero, linear ones their delta (+0x18), sine ones the delta times the cosine of the cycle, gravity
// ones the delta less gravity (times 1, +0x0083066c or 0.5) * t on z, and two more the delta * t^2 or * t until the
// end (start +4, duration +8; t in seconds)
void BG_EvaluateTrajectoryDelta(uint32_t tr, int32_t time, uint32_t result, uint32_t slot) {
    const uint32_t type = at<uint32_t>(tr, 0);
    const uint32_t target = type > 10 ? 0x002B68A8 : JumpTarget(0x002B68BC, type);
    const uint32_t start = at<uint32_t>(tr, 4), duration = at<uint32_t>(tr, 8);
    const auto copy = [&] { for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(result, i) = at<uint32_t>(tr, 0x18 + i); };
    const auto seconds = [&] { return float(Wrap(uint32_t(time) - start)) * g(0x0083EB4C); };
    const auto gravity = [&](float scale_of_g, bool scaled) {
        const float t = seconds();
        copy();
        float fall = g(kGravity);
        if (scaled) fall = fall * scale_of_g;
        fall = fall * t;
        at<float>(result, 8) = at<float>(tr, 0x20) - fall;
    };
    const auto scaled = [&](bool squared) {
        float t = seconds();
        if (squared) t = t * t;
        for (uint32_t i = 0; i < 12; i += 4) at<float>(result, i) = at<float>(tr, 0x18 + i) * t;
    };
    switch (target) {
    case 0x002B6728: {
        // the game keeps time - start in the trajectory's argument slot
        const int32_t elapsed = Wrap(uint32_t(time) - start);
        title_global<int32_t>(slot) = elapsed;
        double v = X87(double(elapsed) / double(int32_t(duration)));
        v = X87(v * double(g(0x0083EDAC)));
        v = std::cos(v);
        t_ctx->fsw &= uint16_t(~0x400u);
        v = X87(v * double(g(0x0083EB24)));
        for (uint32_t i = 0; i < 12; i += 4) at<float>(result, i) = float(X87(v * double(at<float>(tr, 0x18 + i))));
        return;
    }
    case 0x002B675C:
        if (time > Wrap(duration + start)) break;
        copy();
        return;
    case 0x002B676A:
        copy();
        return;
    case 0x002B677E:
        gravity(0.0f, false);
        return;
    case 0x002B67BA:
        gravity(g(0x0083066C), true);
        return;
    case 0x002B67FE:
        gravity(g(0x0083ECA0), true);
        return;
    case 0x002B6842:
        if (time > Wrap(duration + start)) break;
        scaled(true);
        return;
    case 0x002B6862:
        if (time > Wrap(duration + start)) break;
        scaled(false);
        return;
    default:
        break;
    }
    at<float>(result, 4) = 0.0f;
    at<float>(result, 0) = 0.0f;
    at<float>(result, 8) = 0.0f;
}

// a trajectory's position at time into result, by its type (+0; the game's jump table): the stationary ones (0, 1, 8)
// and unknown types their base (+0xc; an unknown one zero), the linear ones base + delta (+0x18) * t (3 stops at the
// end), the sine one base + delta * sin(cycle), the gravity ones linear less gravity (times 1, +0x0083066c or, with t
// once, +0x0083eca0) * t^2 / 2 on z, and two that accelerate (9) or decelerate (10) along the delta's direction at its
// length per duration until the end (start +4, duration +8; t in seconds). Like the game's code it leaves eax, ecx,
// edx and the SSE registers as its branch leaves them, and writes its frame (ebp pushed, esp aligned to 16 less 0x20)
void BG_EvaluateTrajectory(uint32_t tr, int32_t time, uint32_t result) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry_esp = ctx.esp;
    const uint32_t frame = ((entry_esp - 4) & ~15u) - 0x20;
    at<uint32_t>(entry_esp - 4, 0) = ctx.ebp;
    at<uint32_t>(frame, 0) = ctx.esi;
    const uint32_t type = at<uint32_t>(tr, 0);
    ctx.ecx = type;
    const uint32_t target = type > 10 ? 0x002D66C0 : JumpTarget(0x002D66D8, type);
    const auto low = [&](int reg, float v) {  // a movss load: the low lane set, the others cleared
        ctx.xmm[reg].f[0] = v;
        ctx.xmm[reg].u[1] = ctx.xmm[reg].u[2] = ctx.xmm[reg].u[3] = 0;
    };
    const auto seconds = [&](uint32_t elapsed) { return float(Wrap(elapsed)) * g(0x0083EB4C); };
    // result = base + delta * t, one SSE operation at a time
    const auto linear = [&](float t) {
        float v = 0.0f;
        for (uint32_t i = 0; i < 12; i += 4) {
            v = at<float>(tr, 0x18 + i);
            v = v * t;
            v = v + at<float>(tr, 0xC + i);
            at<float>(result, i) = v;
        }
        low(1, v);
    };
    switch (target) {
    case 0x002D62DE:  // stationary: the base, word by word
        ctx.eax = at<uint32_t>(tr, 0xC);
        at<uint32_t>(result, 0) = ctx.eax;
        ctx.ecx = at<uint32_t>(tr, 0x10);
        at<uint32_t>(result, 4) = ctx.ecx;
        ctx.edx = at<uint32_t>(tr, 0x14);
        at<uint32_t>(result, 8) = ctx.edx;
        return;
    case 0x002D62F4: {  // linear
        ctx.eax = uint32_t(time) - at<uint32_t>(tr, 4);
        const float t = seconds(ctx.eax);
        ctx.xmm[0].f[0] = t;
        linear(t);
        return;
    }
    case 0x002D633E: {  // linear until the end
        const uint32_t start = at<uint32_t>(tr, 4);
        const uint32_t end = at<uint32_t>(tr, 8) + start;
        ctx.edx = start, ctx.ecx = end;
        ctx.xmm[1] = X86Xmm{};
        const int32_t at_time = time > Wrap(end) ? Wrap(end) : time;
        ctx.eax = uint32_t(at_time) - start;
        float t = seconds(ctx.eax);
        ctx.xmm[0].f[0] = t;
        if (0.0f > t) {
            ctx.xmm[0] = ctx.xmm[1];
            t = ctx.xmm[0].f[0];
        }
        linear(t);
        return;
    }
    case 0x002D6305: {  // sine: the game keeps time - start in its frame (+0xc)
        ctx.eax = uint32_t(time) - at<uint32_t>(tr, 4);
        at<uint32_t>(frame, 0xC) = ctx.eax;
        double v = double(at<int32_t>(frame, 0xC));
        v = X87(v / double(at<int32_t>(tr, 8)));
        v = X87(v * double(g(0x0083EDAC)));
        v = std::sin(v);
        ctx.fsw &= uint16_t(~0x400u);
        for (uint32_t i = 0; i < 12; i += 4) {
            double c = X87(v * double(at<float>(tr, 0x18 + i)));
            c = X87(c + double(at<float>(tr, 0xC + i)));
            at<float>(result, i) = float(c);
        }
        return;
    }
    case 0x002D63A1:  // gravity
    case 0x002D63FB:  // gravity times +0x0083066c
    case 0x002D645A: {  // gravity times +0x0083eca0, t once
        const uint32_t start = at<uint32_t>(tr, 4);
        ctx.ecx = start;
        ctx.eax = uint32_t(time) - start;
        const float t = seconds(ctx.eax);
        ctx.xmm[0].f[0] = t;
        linear(t);
        float fall = g(kGravity);
        if (target == 0x002D63FB) fall = fall * g(0x0083066C);
        if (target == 0x002D645A) fall = fall * g(0x0083ECA0);
        else fall = fall * t;
        fall = fall * t;
        fall = fall * g(0x0083EB24);
        float z = at<float>(result, 8);
        z = z - fall;
        at<float>(result, 8) = z;
        low(0, z);
        low(1, fall);
        return;
    }
    case 0x002D64D2:    // accelerating
    case 0x002D65B6: {  // decelerating
        const bool accelerate = target == 0x002D64D2;
        // the speed: the delta's length (x87) over the duration in seconds
        const double z = at<float>(tr, 0x20);
        const uint32_t duration = at<uint32_t>(tr, 8);
        const double y = at<float>(tr, 0x1C);
        at<uint32_t>(frame, 8) = duration;
        const double x = at<float>(tr, 0x18);
        const uint32_t start = at<uint32_t>(tr, 4);
        const float dz = at<float>(tr, 0x20);
        double sum = X87(x * x);
        const uint32_t end = duration + start;
        const double yy = X87(y * y);
        const int32_t at_time = time > Wrap(end) ? Wrap(end) : time;
        const float t = seconds(uint32_t(at_time) - start);
        sum = X87(sum + yy);
        const double zz = X87(z * z);
        at<float>(frame, 0x18) = dz;
        const float dy = at<float>(tr, 0x1C);
        at<float>(frame, 0xC) = t;
        const float dx = at<float>(tr, 0x18);
        sum = X87(sum + zz);
        at<float>(frame, 0x1C) = dx;
        at<float>(frame, 0x14) = dy;
        at<float>(frame, 0x10) = dx;
        const double length = X87(std::sqrt(sum));
        const double secs = X87(double(at<int32_t>(frame, 8)) * double(g(0x0083EB4C)));
        at<float>(frame, 8) = float(X87(length / secs));
        // the direction into result (all 16 bytes) by Vec4Normalize of the frame's copy of the delta (+0x10)
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(frame, 0x10 + i * 4);
        low(1, dy);
        ctx.eax = frame + 0x10, ctx.ecx = start, ctx.edx = end;
        ctx.esi = result, ctx.ebp = entry_esp - 4, ctx.esp = frame;
        CallRet(accelerate ? 0x002D6562 : 0x002D6646, 0x002A3240, {});
        x87_pop(ctx);
        if (accelerate) {  // base + direction * speed * t^2 / 2
            const float t2 = at<float>(frame, 0xC);
            float s = at<float>(frame, 8);
            s = s * t2;
            s = s * t2;
            s = s * g(0x0083EB24);
            float v = 0.0f;
            for (uint32_t i = 0; i < 8; i += 4) {
                v = s * at<float>(result, i);
                v = v + at<float>(tr, 0xC + i);
                at<float>(result, i) = v;
            }
            float w = s * at<float>(result, 8);
            w = w + at<float>(tr, 0x14);
            at<float>(result, 8) = w;
            low(0, w);
            low(1, v);
        } else {  // base + delta * t + direction * speed * t^2 * +0x0083eb28
            const float t2 = at<float>(frame, 0xC);
            float px = at<float>(tr, 0x18);
            float pz = at<float>(tr, 0x20);
            float s = at<float>(frame, 8);
            s = s * t2;
            s = s * t2;
            s = s * g(0x0083EB28);
            px = px * t2;
            px = px + at<float>(tr, 0xC);
            float py = t2;
            py = py * at<float>(tr, 0x1C);
            py = py + at<float>(tr, 0x10);
            pz = pz * t2;
            pz = pz + at<float>(tr, 0x14);
            float v = s * at<float>(result, 0);
            v = v + px;
            at<float>(result, 0) = v;
            v = s * at<float>(result, 4);
            v = v + py;
            at<float>(result, 4) = v;
            float w = s * at<float>(result, 8);
            w = w + pz;
            at<float>(result, 8) = w;
            low(0, w);
            low(1, py);
            low(2, v);
            low(3, px);
            low(4, pz);
        }
        ctx.esi = at<uint32_t>(frame, 0), ctx.ebp = at<uint32_t>(entry_esp - 4, 0), ctx.esp = entry_esp;
        return;
    }
    default:  // an unknown type: zero
        ctx.xmm[0] = X86Xmm{};
        at<float>(result, 8) = 0.0f;
        at<float>(result, 4) = 0.0f;
        at<float>(result, 0) = 0.0f;
        return;
    }
}

// the weapon's spread for the player's stance: weapon def +0x64c standing, +0x650 crouched, +0x654 prone (aiming down
// the sights: +0x7b8, +0x7bc, +0x7c0) by pm_flags (+0x2c bits 1 prone, 2 crouched); while the view height (+0xac) moves
// to its target (+0xb4) since +0xb0, blended from the old stance's value: 400 ms into prone or, without +0xb8, into
// crouch, else 200 ms, the fraction kept from 0 to 1
float BG_GetWeaponSpread(uint32_t weapon, uint32_t ps, int32_t time, uint32_t ads) {
    const uint32_t def = WeaponDef(int32_t(weapon));
    const int32_t target = at<int32_t>(ps, 0xB4);
    const uint32_t since = at<uint32_t>(ps, 0xB0);
    const uint32_t stand = ads ? 0x7B8 : 0x64C, crouch = ads ? 0x7BC : 0x650, prone = ads ? 0x7C0 : 0x654;
    if (float(target) == at<float>(ps, 0xAC) || since == 0) {
        const uint32_t flags = at<uint32_t>(ps, 0x2C);
        if (flags & 1) return at<float>(def, prone);
        if (flags & 2) return at<float>(def, crouch);
        return at<float>(def, stand);
    }
    const int32_t prone_height = at<int32_t>(ps, 0x420);
    int32_t ms;
    if (target == prone_height) ms = 0x190;
    else if (target == at<int32_t>(ps, 0x424)) ms = at<uint32_t>(ps, 0xB8) != 0 ? 0xC8 : 0x190;
    else ms = 0xC8;
    float frac = float(Wrap(uint32_t(time) - since)) / float(ms);
    if (0.0f > frac) frac = 0.0f;
    else if (frac > g(0x0083EB20)) frac = g(0x0083EB20);
    const auto blend = [&](uint32_t from, uint32_t to) { return Lerp(at<float>(def, from), at<float>(def, to), frac); };
    if (target == prone_height) return blend(crouch, prone);
    if (target == at<int32_t>(ps, 0x428)) return blend(crouch, stand);
    if (at<uint32_t>(ps, 0xB8) != 0) return blend(stand, crouch);
    return blend(prone, crouch);
}

// Bullet_RandomSpreadFixed: the end of a bullet with spread, from the axis and start in edi (forward, right, up,
// then the start at +0x24) into esi: the start plus forward times the range (0x0083f010) plus right and up times
// the spread circle's point, its radius tan(spread degrees, stack 0) times the range times a random fraction, its
// angle random. In the game's frame: tan's result and then cos in the spread's slot, sin at -8, the fraction at
// -0xc, the radius at -4. eax and ecx are left at the sin and cos slots
void Bullet_RandomSpreadFixed(uint32_t out, uint32_t axis) {
    X86Context& ctx = *t_ctx;
    X86Context& c = ctx;
    const uint32_t entry = c.esp;
    struct EspGuard {
        uint32_t e;
        ~EspGuard() { t_ctx->esp = e; }
    } keep{entry};
    const uint32_t frame = entry - 0x0C;
    c.esp = frame;
    const uint32_t spread_slot = entry + 4, sin_slot = entry - 8, frac_slot = entry - 0x0C, radius_slot = entry - 4;
    double a = X87(double(at<float>(spread_slot, 0)) * double(g(0x0083ED00)));
    a = X87(a / double(g(0x0083EB60)));
    x87_push(c, a);
    Call(0x0033AF10, {});
    at<float>(spread_slot, 0) = float(X87_ST(0));
    x87_pop(c);
    const double r = X87(double(at<float>(spread_slot, 0)) * double(g(0x0083F010)));
    at<float>(radius_slot, 0) = float(r);
    float angle = float(Wrap(Call(0x001EFCC0, {})));
    angle = angle / g(0x0083EBC8);
    angle = angle * g(0x0083EBCC);
    at<float>(spread_slot, 0) = angle;
    float frac = float(Wrap(Call(0x001EFCC0, {})));
    frac = frac / g(0x0083EBC8);
    at<float>(frac_slot, 0) = frac;
    float rad = at<float>(spread_slot, 0);
    rad = rad * g(0x0083ED00);
    rad = rad / g(0x0083EB60);
    CallRegs(0x000110F0, {{&X86Context::eax, sin_slot}, {&X86Context::ecx, spread_slot}}, {Bits(rad)});
    c.eax = sin_slot;
    c.ecx = spread_slot;
    float x3 = at<float>(axis, 0);
    float x2 = at<float>(frac_slot, 0);
    float x0 = at<float>(spread_slot, 0);
    float x1 = at<float>(sin_slot, 0);
    x0 = x0 * x2;
    x1 = x1 * x2;
    x2 = at<float>(radius_slot, 0);
    x0 = x0 * x2;
    x1 = x1 * x2;
    x2 = g(0x0083F010);
    x3 = x3 * x2;
    x3 = x3 + at<float>(axis, 0x24);
    at<float>(out, 0) = x3;
    x3 = at<float>(axis, 4);
    x3 = x3 * x2;
    x3 = x3 + at<float>(axis, 0x28);
    at<float>(out, 4) = x3;
    x3 = at<float>(axis, 8);
    x3 = x3 * x2;
    x3 = x3 + at<float>(axis, 0x2C);
    at<float>(out, 8) = x3;
    x2 = at<float>(axis, 0x0C);
    x2 = x2 * x0;
    x2 = x2 + at<float>(out, 0);
    at<float>(out, 0) = x2;
    x2 = at<float>(axis, 0x10);
    x2 = x2 * x0;
    x2 = x2 + at<float>(out, 4);
    at<float>(out, 4) = x2;
    x2 = at<float>(axis, 0x14);
    x2 = x2 * x0;
    x2 = x2 + x3;
    at<float>(out, 8) = x2;
    x0 = at<float>(axis, 0x18);
    x0 = x0 * x1;
    x0 = x0 + at<float>(out, 0);
    at<float>(out, 0) = x0;
    x0 = at<float>(axis, 0x1C);
    x0 = x0 * x1;
    x0 = x0 + at<float>(out, 4);
    at<float>(out, 4) = x0;
    x0 = at<float>(axis, 0x20);
    x0 = x0 * x1;
    x0 = x0 + x2;
    at<float>(out, 8) = x0;
    const float xs[4] = {x0, x1, x2, x3};
    for (uint32_t i = 0; i < 4; i++) {
        c.xmm[i] = X86Xmm{};
        c.xmm[i].f[0] = xs[i];
    }
}

}  // namespace decomp

// the hash in esi; the index in eax
DECOMP_FUNC(002ACB00) {
    ctx.eax = decomp::BG_FindWeaponIndexForHash(ctx.esi);
    ctx.ecx = decomp::title_global<uint32_t>(decomp::kLastWeapon);
    if (int32_t(ctx.ecx) >= 0) ctx.edx = decomp::title_global<uint32_t>(decomp::kWeaponDefs);
    decomp::ReturnCdecl(ctx);
}

// the weapon in ecx; the answers in eax
DECOMP_FUNC(002BC610) {
    ctx.eax = uint32_t(decomp::PM_GetClipAmmo(ctx.ecx));
    ctx.ecx = decomp::Pm();
    ctx.edx = decomp::Ps();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BC5E0) {
    ctx.eax = decomp::PM_ClipIsEmpty(ctx.ecx) ? 1 : 0;
    ctx.ecx = ctx.eax;
    ctx.edx = decomp::Ps();
    decomp::ReturnCdecl(ctx);
}

// the weapon in ecx, the amount on the stack; the clip's address in eax
DECOMP_FUNC(002BC630) {
    ctx.eax = decomp::PM_WeaponUseAmmo(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.edx = decomp::Ps();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AD5A0) {
    decomp::PM_DropTimers();
    decomp::ReturnCdecl(ctx);
}

// the player state in eax (kept), the event in ecx, the parameter on the stack
DECOMP_FUNC(002AD700) {
    decomp::BG_AddPredictableEventToPlayerstate(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the event in ecx; eax ends as pm's player state
DECOMP_FUNC(002B63F0) {
    decomp::PM_AddEvent(ctx.ecx);
    ctx.eax = decomp::Ps();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BCDA0) {
    decomp::PM_AddTouchEnt(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the animation in ecx
DECOMP_FUNC(002AC7E0) {
    decomp::PM_StartLegsAnim(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity state in eax (kept), the player state in ecx
DECOMP_FUNC(002BCF90) {
    const uint32_t ps = ctx.ecx;
    decomp::BG_PlayerStateToEntityState(ctx.eax, ps);
    ctx.ecx = decomp::at<uint32_t>(ps, 0x60);
    decomp::ReturnCdecl(ctx);
}

// the usercmd in eax; the answer in xmm0
DECOMP_FUNC(002B62F0) {
    ctx.xmm[0].f[0] = decomp::PM_CmdScale(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in ebx; the answer in eax
DECOMP_FUNC(002B5120) {
    ctx.eax = uint32_t(decomp::BG_AmmoRoomForWeapon(ctx.eax, ctx.ebx));
    decomp::ReturnCdecl(ctx);
}

// the player state in edi, the weapon and follow on the stack; the slot in eax
DECOMP_FUNC(002B5400) {
    ctx.eax = decomp::BG_GetWeaponSlot(ctx.edi, int32_t(decomp::Arg(ctx, 0)), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the preferred slot in eax, the weapon in ecx, the player state in esi; the slot in eax
DECOMP_FUNC(002B52B0) {
    ctx.eax = decomp::BG_ChooseWeaponSlot(ctx.eax, ctx.ecx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the time in edx, the result in ecx, the trajectory on the stack
DECOMP_FUNC(002B6710) {
    decomp::BG_EvaluateTrajectoryDelta(decomp::Arg(ctx, 0), int32_t(ctx.edx), ctx.ecx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the weapon in edx, the player state in ecx, the time and ads on the stack; the answer in xmm0
DECOMP_FUNC(002B4D80) {
    ctx.xmm[0].f[0] = decomp::BG_GetWeaponSpread(ctx.edx, ctx.ecx, int32_t(decomp::Arg(ctx, 0)), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the end in esi, the axis and start in edi; the spread in degrees on the stack
DECOMP_FUNC(002D5BF0) {
    decomp::Bullet_RandomSpreadFixed(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the time in eax, the trajectory in edi, the result in ecx
DECOMP_FUNC(002D62C0) {
    decomp::BG_EvaluateTrajectory(ctx.edi, int32_t(ctx.eax), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
