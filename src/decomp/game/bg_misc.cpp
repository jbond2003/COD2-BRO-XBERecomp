// game / bg_misc: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <cmath>

// ---- from bg_misc.cpp ----
// Shared player code of the game module: weapon lookups and ammo, the player's inventory slots, the pmove helpers
// (pm at 0x0092eff4, its player state first), player events, the player state copied into its entity state, the move
// scale, weapon spread and a trajectory's position and velocity.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
}  // namespace

// the hash in esi; the index in eax
DECOMP_HOOKED_FUNC(002ACB00) {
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

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: reserve ammo.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// BG_GetTotalReserveAmmo (002B4FD0): the reserve ammo of a weapon summed over the weapons that share its ammo
void BG_GetTotalReserveAmmo(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002B4FD0 push ebp
    c.ebp = c.esp;  // 002B4FD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002B4FD3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x2ECu;  // 002B4FD6 sub esp, 0x2EC
    Push(c, c.ebx);  // 002B4FDC push ebx
    c.ebx = R32(0x95F4D8u);  // 002B4FDD mov ebx, [0x0095F4D8]
    Push(c, c.esi);  // 002B4FE3 push esi
    c.esi = R32(c.ebx + c.eax * 4);  // 002B4FE4 mov esi, [ebx+eax*4]
    c.ecx = R32(c.esi + 0x598u);  // 002B4FE7 mov ecx, [esi+0x598]
    c.eax = R32(c.esi + 0x5A0u);  // 002B4FED mov eax, [esi+0x5A0]
    Push(c, c.edi);  // 002B4FF3 push edi
    W32(c.esp + 0xCu, c.ecx);  // 002B4FF4 mov [esp+0x0C], ecx
    W32(c.esp + 0x14u, c.eax);  // 002B4FF8 mov [esp+0x14], eax
    c.eax = 0u;  // 002B4FFC xor eax, eax
    c.ecx = 0x5Cu;  // 002B4FFE mov ecx, 0x5C
    c.edi = c.esp + 0x188u;  // 002B5003 lea edi, [esp+0x188]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B500A rep stosd
    c.ecx = 0x5Cu;  // 002B500C mov ecx, 0x5C
    c.edi = c.esp + 0x18u;  // 002B5011 lea edi, [esp+0x18]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B5015 rep stosd
    c.eax = R32(c.esi + 0x5B0u);  // 002B5017 mov eax, [esi+0x5B0]
    c.edx = 0u;  // 002B501D xor edx, edx
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002B5021 mov [esp+0x10], eax
    if (int32_t(ua) < 0) goto loc_002B50E4;  // 002B5025 jl 0x002B50E4
    c.ecx = R32(0x95F4D4u);  // 002B502B mov ecx, [0x0095F4D4]
    c.eax = 0x1u;  // 002B5031 mov eax, 0x01
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_002B50DB;  // 002B5038 jl 0x002B50DB
    c.edi = c.edi;  // 002B503E mov edi, edi
loc_002B5040:
    c.esi = R32(c.ebp + 0x8u);  // 002B5040 mov esi, [ebp+0x08]
    c.ecx = c.eax;  // 002B5043 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002B5045 and ecx, 0x1F
    c.edi = 0x1u;  // 002B5048 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002B504D shl edi, cl
    c.ecx = c.eax;  // 002B504F mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B5051 sar ecx, 0x05
    if ((R32(c.esi + c.ecx * 4 + 0x3F0u) & c.edi) == 0) goto loc_002B50CC;  // 002B505B jz 0x002B50CC
    c.ecx = R32(c.ebx + c.eax * 4);  // 002B505D mov ecx, [ebx+eax*4]
    c.edi = R32(c.esp + 0x10u);  // 002B5060 mov edi, [esp+0x10]
    if (R32(c.ecx + 0x5B0u) != c.edi) goto loc_002B50CC;  // 002B506A jnz 0x002B50CC
    c.edi = R32(c.ecx + 0x6ECu);  // 002B506C mov edi, [ecx+0x6EC]
    if (c.edi != 0) {  // 002B5074 jz 0x002B509E
        c.ecx = R32(c.ecx + 0x5A0u);  // 002B5076 mov ecx, [ecx+0x5A0]
        c.edi = R32(c.esp + c.ecx * 4 + 0x18u);  // 002B507C mov edi, [esp+ecx*4+0x18]
        if (c.edi != 0) goto loc_002B50CC;  // 002B5082 jnz 0x002B50CC
        c.ecx = R32(c.ebx + c.eax * 4);  // 002B5084 mov ecx, [ebx+eax*4]
        c.ecx = R32(c.ecx + 0x5A0u);  // 002B5087 mov ecx, [ecx+0x5A0]
        c.edi = R32(c.esi + c.ecx * 4 + 0x280u);  // 002B508D mov edi, [esi+ecx*4+0x280]
        W32(c.esp + c.ecx * 4 + 0x18u, 0x1u);  // 002B5094 mov dword ptr [esp+ecx*4+0x18], 0x01
        goto loc_002B50CA;  // 002B509C jmp 0x002B50CA
    }
    c.ecx = R32(c.ecx + 0x598u);  // 002B509E mov ecx, [ecx+0x598]
    c.edi = R32(c.esp + c.ecx * 4 + 0x188u);  // 002B50A4 mov edi, [esp+ecx*4+0x188]
    if (c.edi != 0) goto loc_002B50CC;  // 002B50AD jnz 0x002B50CC
    c.ecx = R32(c.ebx + c.eax * 4);  // 002B50AF mov ecx, [ebx+eax*4]
    c.ecx = R32(c.ecx + 0x598u);  // 002B50B2 mov ecx, [ecx+0x598]
    c.edi = R32(c.esi + c.ecx * 4 + 0x110u);  // 002B50B8 mov edi, [esi+ecx*4+0x110]
    W32(c.esp + c.ecx * 4 + 0x188u, 0x1u);  // 002B50BF mov dword ptr [esp+ecx*4+0x188], 0x01
loc_002B50CA:
    c.edx = c.edx + c.edi;  // 002B50CA add edx, edi
loc_002B50CC:
    c.ecx = R32(0x95F4D4u);  // 002B50CC mov ecx, [0x0095F4D4]
    c.eax = c.eax + 1u;  // 002B50D2 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002B5040;  // 002B50D5 jle 0x002B5040
loc_002B50DB:
    c.eax = c.edx;  // 002B50DB mov eax, edx
    c.edi = Pop(c);  // 002B50DD pop edi
    c.esi = Pop(c);  // 002B50DE pop esi
    c.ebx = Pop(c);  // 002B50DF pop ebx
    c.esp = c.ebp;  // 002B50E0 mov esp, ebp
    c.ebp = Pop(c);  // 002B50E2 pop ebp
    return Ret(c);  // 002B50E3 ret
loc_002B50E4:
    c.eax = R32(c.esi + 0x6ECu);  // 002B50E4 mov eax, [esi+0x6EC]
    if (c.eax != 0) {  // 002B50EC jz 0x002B5103
        c.edx = R32(c.ebp + 0x8u);  // 002B50EE mov edx, [ebp+0x08]
        c.eax = R32(c.esp + 0x14u);  // 002B50F1 mov eax, [esp+0x14]
        c.eax = R32(c.edx + c.eax * 4 + 0x280u);  // 002B50F5 mov eax, [edx+eax*4+0x280]
        c.edi = Pop(c);  // 002B50FC pop edi
        c.esi = Pop(c);  // 002B50FD pop esi
        c.ebx = Pop(c);  // 002B50FE pop ebx
        c.esp = c.ebp;  // 002B50FF mov esp, ebp
        c.ebp = Pop(c);  // 002B5101 pop ebp
        return Ret(c);  // 002B5102 ret
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002B5103 mov ecx, [ebp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 002B5106 mov edx, [esp+0x0C]
    c.eax = R32(c.ecx + c.edx * 4 + 0x110u);  // 002B510A mov eax, [ecx+edx*4+0x110]
    c.edi = Pop(c);  // 002B5111 pop edi
    c.esi = Pop(c);  // 002B5112 pop esi
    c.ebx = Pop(c);  // 002B5113 pop ebx
    c.esp = c.ebp;  // 002B5114 mov esp, ebp
    c.ebp = Pop(c);  // 002B5116 pop ebp
    return Ret(c);  // 002B5117 ret
}
}  // namespace decomp

DECOMP_FUNC(002B4FD0) { decomp::BG_GetTotalReserveAmmo(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// BG_GetFreeWeaponSlot (002B5390): the slot a weapon (index ecx in the table 0x95f4d8, its slot type +0x9c 1 .. 6) would take in the player state edx: the primary slots (+0x3f9, +0x3fa) give 1 or 2 when free, the other types their own byte (+0x3f8 + type) or 0
void BG_GetFreeWeaponSlot(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002B5390 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.ecx * 4);  // 002B5395 mov eax, [eax+ecx*4]
    c.eax = R32(c.eax + 0x9Cu);  // 002B5398 mov eax, [eax+0x9C]
    c.ecx = c.eax - 0x1u;  // 002B539E lea ecx, [eax-0x01]
    if (c.ecx > 0x5u) goto loc_002B53D8;  // 002B53A4 jnbe 0x002B53D8
    switch (R32(c.ecx * 4 + 0x2B53DCu)) {  // 002B53A6 jmp [ecx*4+0x2B53DC]
    case 0x2B53ADu: goto loc_002B53AD;
    case 0x2B53CDu: goto loc_002B53CD;
    default: return Jump(c, R32(c.ecx * 4 + 0x2B53DCu));
    }
loc_002B53AD:
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x3F9u)));  // 002B53AD mov al, byte ptr [edx+0x3F9]
    if ((c.eax & 0xFF) == 0) {  // 002B53B5 jnz 0x002B53BD
        c.eax = 0x1u;  // 002B53B7 mov eax, 0x01
        return Ret(c);  // 002B53BC ret
    }
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x3FAu)));  // 002B53BD mov al, byte ptr [edx+0x3FA]
    if ((c.eax & 0xFF) != 0) goto loc_002B53D8;  // 002B53C5 jnz 0x002B53D8
    c.eax = 0x2u;  // 002B53C7 mov eax, 0x02
    return Ret(c);  // 002B53CC ret
loc_002B53CD:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edx * 1 + 0x3F8u)));  // 002B53CD mov cl, byte ptr [eax+edx*1+0x3F8]
    if ((c.ecx & 0xFF) == 0) goto loc_002B53DA;  // 002B53D6 jz 0x002B53DA
loc_002B53D8:
    c.eax = 0u;  // 002B53D8 xor eax, eax
loc_002B53DA:
    return Ret(c);  // 002B53DA ret
}
}  // namespace decomp

DECOMP_FUNC(002B5390) { decomp::BG_GetFreeWeaponSlot(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// BG_CanItemBeGrabbed (002B68F0): tells whether a player can pick up an item
void BG_CanItemBeGrabbed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x6u)));  // 002B68F0 mov ax, word ptr [ecx+0x06]
    ua = (c.eax & 0xFFFF); ub = 0x1u;
    Push(c, c.ebx);  // 002B68F8 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002B68F9 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 002B68FD push esi
    if (ua >= ub) {  // 002B68FE jb 0x002B6906
        if ((c.eax & 0xFFFF) < 0x88u) goto loc_002B6915;  // 002B6904 jb 0x002B6915
    }
    Push(c, 0x8374F8u);  // 002B6906 push 0x8374F8
    Push(c, 0x1u);  // 002B690B push 0x01
    CallAt(c, 0x002938F0, 0x002B6912);  // 002B690D call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002B6912 add esp, 0x08
loc_002B6915:
    c.eax = uint32_t(R16(c.ecx + 0x6u));  // 002B6915 movzx eax, word ptr [ecx+0x06]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 002B6919 imul eax, eax, 0x34
    c.eax = c.eax + 0x96BD10u;  // 002B691C add eax, 0x96BD10
    c.ecx = R32(c.eax + 0x24u);  // 002B6921 mov ecx, [eax+0x24]
    if (c.ecx > 0x5u) goto loc_002B6A4C;  // 002B6927 jnbe 0x002B6A4C
    switch (R32(c.ecx * 4 + 0x2B6A54u)) {  // 002B692D jmp [ecx*4+0x2B6A54]
    case 0x2B6A3Du: goto loc_002B6A3D;
    case 0x2B6934u: goto loc_002B6934;
    case 0x2B69EEu: goto loc_002B69EE;
    case 0x2B6996u: goto loc_002B6996;
    case 0x2B69ACu: goto loc_002B69AC;
    default: return Jump(c, R32(c.ecx * 4 + 0x2B6A54u));
    }
loc_002B6934:
    c.eax = R32(c.eax + 0x28u);  // 002B6934 mov eax, [eax+0x28]
    c.ecx = R32(0x95F4D8u);  // 002B6937 mov ecx, [0x0095F4D8]
    c.ecx = R32(c.ecx + c.eax * 4);  // 002B693D mov ecx, [ecx+eax*4]
    if (R32(c.ecx + 0x9Cu) != 0x4u) goto loc_002B695E;  // 002B6947 jnz 0x002B695E
    if (c.edx == 0) goto loc_002B695E;  // 002B694B jz 0x002B695E
    CallAt(c, 0x002B5120, 0x002B6952);  // 002B694D call 0x002B5120
    c.edx = 0u;  // 002B6952 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 002B6956 setnle dl
    c.esi = Pop(c);  // 002B6959 pop esi
    c.ebx = Pop(c);  // 002B695A pop ebx
    c.eax = c.edx;  // 002B695B mov eax, edx
    return Ret(c);  // 002B695D ret
loc_002B695E:
    c.ecx = c.eax;  // 002B695E mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002B6960 and ecx, 0x1F
    c.esi = 0x1u;  // 002B6963 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002B6968 shl esi, cl
    c.ecx = c.eax;  // 002B696A mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B696C sar ecx, 0x05
    if ((R32(c.ebx + c.ecx * 4 + 0x3F0u) & c.esi) != 0) {  // 002B6976 jz 0x002B6986
        CallAt(c, 0x002B5120, 0x002B697D);  // 002B6978 call 0x002B5120
        if (int32_t(c.eax) > 0) goto loc_002B698E;  // 002B697F jnle 0x002B698E
        c.esi = Pop(c);  // 002B6981 pop esi
        c.eax = 0u;  // 002B6982 xor eax, eax
        c.ebx = Pop(c);  // 002B6984 pop ebx
        return Ret(c);  // 002B6985 ret
    }
    if (c.edx != 0) goto loc_002B6A4C;  // 002B6988 jnz 0x002B6A4C
loc_002B698E:
    c.esi = Pop(c);  // 002B698E pop esi
    c.eax = 0x1u;  // 002B698F mov eax, 0x01
    c.ebx = Pop(c);  // 002B6994 pop ebx
    return Ret(c);  // 002B6995 ret
loc_002B6996:
    c.edx = R32(c.ebx + 0x100u);  // 002B6996 mov edx, [ebx+0x100]
    c.ecx = R32(c.ebx + 0x108u);  // 002B699C mov ecx, [ebx+0x108]
    c.eax = 0u;  // 002B69A2 xor eax, eax
    ua = c.edx; ub = c.ecx;
    c.esi = Pop(c);  // 002B69A6 pop esi
    SetLow8(c.eax, (int32_t(ua) < int32_t(ub)) ? 1u : 0u);  // 002B69A7 setl al
    c.ebx = Pop(c);  // 002B69AA pop ebx
    return Ret(c);  // 002B69AB ret
loc_002B69AC:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x3FCu)))));  // 002B69AC movsx eax, byte ptr [ebx+0x3FC]
    CallAt(c, 0x002B5120, 0x002B69B8);  // 002B69B3 call 0x002B5120
    c.esi = c.eax;  // 002B69B8 mov esi, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x3FBu)))));  // 002B69BA movsx eax, byte ptr [ebx+0x3FB]
    CallAt(c, 0x002B5120, 0x002B69C6);  // 002B69C1 call 0x002B5120
    c.esi = c.esi + c.eax;  // 002B69C6 add esi, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x3FAu)))));  // 002B69C8 movsx eax, byte ptr [ebx+0x3FA]
    CallAt(c, 0x002B5120, 0x002B69D4);  // 002B69CF call 0x002B5120
    c.esi = c.esi + c.eax;  // 002B69D4 add esi, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x3F9u)))));  // 002B69D6 movsx eax, byte ptr [ebx+0x3F9]
    CallAt(c, 0x002B5120, 0x002B69E2);  // 002B69DD call 0x002B5120
    c.esi = c.esi + c.eax;  // 002B69E2 add esi, eax
    c.eax = 0u;  // 002B69E4 xor eax, eax
    ua = c.esi;
    c.esi = Pop(c);  // 002B69E8 pop esi
    SetLow8(c.eax, (int32_t(ua) > 0) ? 1u : 0u);  // 002B69E9 setnle al
    c.ebx = Pop(c);  // 002B69EC pop ebx
    return Ret(c);  // 002B69ED ret
loc_002B69EE:
    c.eax = R32(c.eax + 0x28u);  // 002B69EE mov eax, [eax+0x28]
    c.ecx = c.eax;  // 002B69F1 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002B69F3 and ecx, 0x1F
    c.edx = 0x1u;  // 002B69F6 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002B69FB shl edx, cl
    c.ecx = c.eax;  // 002B69FD mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B69FF sar ecx, 0x05
    if ((R32(c.ebx + c.ecx * 4 + 0x3F0u) & c.edx) != 0) {  // 002B6A09 jz 0x002B6A19
        CallAt(c, 0x002B5120, 0x002B6A10);  // 002B6A0B call 0x002B5120
        if (int32_t(c.eax) > 0) goto loc_002B6A35;  // 002B6A12 jnle 0x002B6A35
        c.esi = Pop(c);  // 002B6A14 pop esi
        c.eax = 0u;  // 002B6A15 xor eax, eax
        c.ebx = Pop(c);  // 002B6A17 pop ebx
        return Ret(c);  // 002B6A18 ret
    }
    c.edx = R32(0x95F4D8u);  // 002B6A19 mov edx, [0x0095F4D8]
    c.ecx = R32(c.edx + c.eax * 4);  // 002B6A1F mov ecx, [edx+eax*4]
    c.edx = R32(c.ecx + 0x6ECu);  // 002B6A22 mov edx, [ecx+0x6EC]
    if (c.edx == 0) goto loc_002B6A4C;  // 002B6A2A jz 0x002B6A4C
    CallAt(c, 0x002B5120, 0x002B6A31);  // 002B6A2C call 0x002B5120
    if (int32_t(c.eax) <= 0) goto loc_002B6A4C;  // 002B6A33 jle 0x002B6A4C
loc_002B6A35:
    c.esi = Pop(c);  // 002B6A35 pop esi
    c.eax = 0x1u;  // 002B6A36 mov eax, 0x01
    c.ebx = Pop(c);  // 002B6A3B pop ebx
    return Ret(c);  // 002B6A3C ret
loc_002B6A3D:
    Push(c, 0x8374D8u);  // 002B6A3D push 0x8374D8
    Push(c, 0x1u);  // 002B6A42 push 0x01
    CallAt(c, 0x002938F0, 0x002B6A49);  // 002B6A44 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002B6A49 add esp, 0x08
loc_002B6A4C:
    c.esi = Pop(c);  // 002B6A4C pop esi
    c.eax = 0u;  // 002B6A4D xor eax, eax
    c.ebx = Pop(c);  // 002B6A4F pop ebx
    return Ret(c);  // 002B6A50 ret
}
}  // namespace decomp

DECOMP_FUNC(002B68F0) { decomp::BG_CanItemBeGrabbed(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf_a3r10(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r10(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// BG_DirToAxis (002B6430): builds an axis from a direction, straight up when it is near zero
void BG_DirToAxis(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x2Cu;  // 002B6430 sub esp, 0x2C
    LoadSS(c, 2, R32(c.esi));  // 002B6433 movss xmm2, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002B6437 movss xmm1, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(0x83066Cu));  // 002B643C movss xmm0, dword ptr [0x0083066C]
    c.xmm[3] = c.xmm[2];  // 002B6444 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002B6447 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002B644B movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002B644E mulss xmm2, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002B6452 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002B6458 movss xmm0, dword ptr [esi+0x08]
    c.xmm[1] = c.xmm[0];  // 002B645D movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002B6460 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002B6464 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002B6468 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 002B646C movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002B6471 fld [esp]
    CallAt(c, 0x0033ACF4, 0x002B6479);  // 002B6474 call 0x0033ACF4
    FstpF_a3r10(c, c.esp);  // 002B6479 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002B647C fld [esp]
    c.xmm[0] = X86Xmm{};  // 002B647F xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 002B6482 fld [0x0083EB10]
    da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 002B6488 fcomip st0, st1
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 002B648A fstp st0
    if (da > db) {  // 002B648C jbe 0x002B64A4
        LoadSS(c, 1, R32(0x83EB20u));  // 002B648E movss xmm1, dword ptr [0x0083EB20]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002B6496 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002B649C movss [esp+0x24], xmm0
        goto loc_002B64BE;  // 002B64A2 jmp 0x002B64BE
    }
    LoadSS(c, 1, R32(c.esi));  // 002B64A4 movss xmm1, dword ptr [esi]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002B64A8 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002B64AE movss xmm1, dword ptr [esi+0x04]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002B64B3 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002B64B9 movss xmm1, dword ptr [esi+0x08]
loc_002B64BE:
    c.xmm[2] = c.xmm[0];  // 002B64BE movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x4u);  // 002B64C1 subss xmm2, [edi+0x04]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002B64C6 movss [esp+0x28], xmm1
    c.xmm[1] = c.xmm[0];  // 002B64CC movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 002B64CF subss xmm0, [edi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 002B64D4 subss xmm1, [edi]
    c.xmm[3] = c.xmm[0];  // 002B64D8 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 002B64DB mulss xmm3, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002B64DF movss [esp+0x1C], xmm0
    c.xmm[0] = c.xmm[2];  // 002B64E5 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002B64E8 mulss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 002B64EC addss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 002B64F0 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002B64F3 mulss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 002B64F7 addss xmm3, xmm0
    W32(c.esp, c.xmm[3].u[0]);  // 002B64FB movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002B6500 fld [esp]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002B6503 movss [esp+0x14], xmm1
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 002B6509 movss [esp+0x18], xmm2
    CallAt(c, 0x0033ACF4, 0x002B6514);  // 002B650F call 0x0033ACF4
    FstpF_a3r10(c, c.esp);  // 002B6514 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002B6517 fld [esp]
    FstpF_a3r10(c, c.esp);  // 002B651A fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002B651D fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 002B6523 fld [esp]
    da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 002B6526 fucomip st0, st1
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 002B6528 fstp st0
    SetHigh8(c.eax, LahfOf_a3r10(da, db));  // 002B652A lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B652E jnp 0x002B6560
        LoadSS(c, 0, R32(0x83EB20u));  // 002B6530 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 002B6538 divss xmm0, [esp]
        c.xmm[1] = c.xmm[0];  // 002B653D movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 002B6540 mulss xmm1, [esp+0x14]
        c.xmm[3] = c.xmm[1];  // 002B6546 movaps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 002B6549 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 002B654C mulss xmm1, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 002B6552 mulss xmm0, [esp+0x1C]
        c.xmm[4] = c.xmm[1];  // 002B6558 movaps xmm4, xmm1
        c.xmm[5] = c.xmm[0];  // 002B655B movaps xmm5, xmm0
        goto loc_002B6572;  // 002B655E jmp 0x002B6572
    }
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 002B6560 movss xmm3, dword ptr [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 002B6566 movss xmm4, dword ptr [esp+0x18]
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 002B656C movss xmm5, dword ptr [esp+0x1C]
loc_002B6572:
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002B6572 movss xmm0, dword ptr [esi+0x08]
    if (c.xmm[0].f[0] > F(0x83EBC0u)) {  // 002B657E jbe 0x002B658E
        LoadSS(c, 0, R32(0x83ED28u));  // 002B6580 movss xmm0, dword ptr [0x0083ED28]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002B6588 movss [esp+0x04], xmm0
    }
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 002B658E movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002B6594 movss xmm1, dword ptr [esp+0x24]
    c.xmm[6] = c.xmm[5];  // 002B659A movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002B659D mulss xmm6, xmm2
    c.xmm[0] = c.xmm[4];  // 002B65A1 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002B65A4 mulss xmm0, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 002B65A8 addss xmm6, xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002B65AC movss xmm0, dword ptr [esp+0x20]
    c.xmm[7] = c.xmm[3];  // 002B65B2 movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 002B65B5 mulss xmm7, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002B65B9 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x4u));  // 002B65BD movss xmm7, dword ptr [esp+0x04]
    if (!(c.xmm[7].f[0] > c.xmm[6].f[0])) goto loc_002B66F8;  // 002B65C6 jbe 0x002B66F8
    LoadSS(c, 6, R32(0x83EB24u));  // 002B65CC movss xmm6, dword ptr [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 002B65D4 mulss xmm0, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 002B65D8 mulss xmm1, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[6].f[0];  // 002B65DC mulss xmm2, xmm6
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002B65E0 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002B65E6 movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002B65EC movss [esp+0x08], xmm2
    goto loc_002B6610;  // 002B65F2 jmp 0x002B6610
loc_002B65F4:
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002B65F4 movss xmm2, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002B65FA movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002B6600 movss xmm0, dword ptr [esp+0x10]
    goto loc_002B6610;  // 002B6606 jmp 0x002B6610
loc_002B6610:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002B6610 addss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[5].f[0];  // 002B6614 addss xmm2, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 002B6618 addss xmm1, xmm4
    c.xmm[3] = c.xmm[2];  // 002B661C movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002B661F mulss xmm3, xmm2
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002B6623 movss [esp+0x1C], xmm2
    c.xmm[2] = c.xmm[1];  // 002B6629 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002B662C mulss xmm2, xmm1
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002B6630 movss [esp+0x18], xmm1
    c.xmm[1] = c.xmm[0];  // 002B6636 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002B6639 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002B663D mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002B6641 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 002B6645 movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002B664A fld [esp]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002B664D movss [esp+0x14], xmm0
    CallAt(c, 0x0033ACF4, 0x002B6658);  // 002B6653 call 0x0033ACF4
    FstpF_a3r10(c, c.esp);  // 002B6658 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002B665B fld [esp]
    FstpF_a3r10(c, c.esp);  // 002B665E fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002B6661 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 002B6667 fld [esp]
    da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 002B666A fucomip st0, st1
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 002B666C fstp st0
    SetHigh8(c.eax, LahfOf_a3r10(da, db));  // 002B666E lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B6672 jnp 0x002B66AB
        LoadSS(c, 0, R32(0x83EB20u));  // 002B6674 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 002B667C divss xmm0, [esp]
        c.xmm[1] = c.xmm[0];  // 002B6681 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 002B6684 mulss xmm1, [esp+0x14]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002B668A movss [esp+0x14], xmm1
        c.xmm[1] = c.xmm[0];  // 002B6690 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 002B6693 mulss xmm1, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 002B6699 mulss xmm0, [esp+0x1C]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002B669F movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002B66A5 movss [esp+0x1C], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002B66AB movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 002B66B1 mulss xmm0, [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002B66B7 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x24u);  // 002B66BD mulss xmm1, [esp+0x24]
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 002B66C3 movss xmm5, dword ptr [esp+0x1C]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 002B66C9 movss xmm4, dword ptr [esp+0x18]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 002B66CF movss xmm3, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002B66D5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 002B66D9 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x20u);  // 002B66DF mulss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002B66E5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 002B66E9 movss xmm1, dword ptr [esp+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002B65F4;  // 002B66F2 jnbe 0x002B65F4
loc_002B66F8:
    W32(c.ebx, c.xmm[3].u[0]);  // 002B66F8 movss [ebx], xmm3
    W32(c.ebx + 0x4u, c.xmm[4].u[0]);  // 002B66FC movss [ebx+0x04], xmm4
    W32(c.ebx + 0x8u, c.xmm[5].u[0]);  // 002B6701 movss [ebx+0x08], xmm5
    c.esp = c.esp + 0x2Cu;  // 002B6706 add esp, 0x2C
    return Ret(c);  // 002B6709 ret
}
}  // namespace decomp

DECOMP_FUNC(002B6430) { decomp::BG_DirToAxis(ctx); }
