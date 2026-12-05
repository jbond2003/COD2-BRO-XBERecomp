// The client game's entity events: what an entity's or the player state's event does on the client (effects at the
// entity, landing and falling view dips, stance, step smoothing, pickups, weapon sounds and firing, impacts).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kTime = 0x0097253C;        // cg.time
constexpr uint32_t kClientNum = 0x009725CC;   // the entity the player's view follows
constexpr uint32_t kWeaponDefs = 0x0095F4D8;  // bg_weaponDefs
constexpr uint32_t kSnap = 0x00971AA8;        // cg.snap: +0x8c the player's client number

constexpr uint32_t kTransformInit = 0x0001C360;    // FxTransform_Init(ecx rotation, edx origin; out, index), pops its 2
constexpr uint32_t kFxType0 = 0x002A6C40;          // (eax cent; kind, transform)
constexpr uint32_t kFxType1 = 0x002A6B70;          // (eax cent; kind, transform)
constexpr uint32_t kFxType6 = 0x002A60E0;          // (eax cent; effect, transform)
constexpr uint32_t kFxType7 = 0x002A5FD0;          // (eax cent; effect, transform)
constexpr uint32_t kPlayWeaponSound = 0x002A62D0;  // (eax cent; sound, kind)
constexpr uint32_t kPlayWeaponSoundLoop = 0x002A63D0;  // (eax cent; sound, kind, 0)
constexpr uint32_t kPlaySoundAlias = 0x002A6990;       // (ecx cent; alias name, 0, -1, 0)
constexpr uint32_t kFireWeapon = 0x002893B0;           // CG_FireWeapon(eax, ecx cent; event, which)
constexpr uint32_t kByteToDir = 0x00295B40;            // ByteToDir(eax byte, ecx out)

// CG_EntityEvent's own frame. The game's code builds the effects' rotations and origins in its stack frame and the
// effect commands copy whole 16-byte blocks of it, a lane of which the game leaves as it was; so the decompiled code
// keeps the same frame at the same address (x is the game's esp inside the function) and makes its calls from there.
struct Frame {
    uint32_t x;
    uint32_t at(uint32_t offset) const { return x + offset; }
    uint32_t& word(uint32_t offset) const { return title_global<uint32_t>(x + offset); }
};

// the cent's weapon's def +8 (its sounds and effects)
uint32_t WeaponDefSounds(uint32_t cent) {
    return at<uint32_t>(title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + at<uint8_t>(cent, 3) * 4), 8);
}

// the 4 floats of the identity rotation (0x0082e290) to +0x10
void IdentityRotation(const Frame& f) {
    for (uint32_t i = 0; i < 4; i++) f.word(0x10 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
}

// the cent's effect of this kind and index (FX command type 0), then of the kind (type 1), at its origin (+0x20)
void EntityEffects(const Frame& f, uint32_t cent, uint32_t kind, uint32_t index) {
    IdentityRotation(f);
    for (uint32_t i = 0; i < 4; i++) f.word(0x20 + i * 4) = at<uint32_t>(cent, 0x20 + i * 4);
    uint32_t transform =
        CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, f.at(0x20)}}, {f.at(0x50), index});
    CallEax(kFxType0, cent, {kind, transform});
    IdentityRotation(f);
    transform = CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, f.at(0x20)}},
                         {f.at(0x50), 0xFFFFFFFFu});
    CallEax(kFxType1, cent, {kind, transform});
}

// the view's landing dip: down by amount, from now (0x00972af0, 0x00972af4)
void LandDip(float amount) {
    title_global<float>(0x00972AF0) = 0.0f - amount;
    title_global<int32_t>(0x00972AF4) = title_global<int32_t>(kTime);
}

void SoundAlias(uint32_t cent, uint32_t name, uint32_t parm, uint32_t ent) {
    CallRegs(kPlaySoundAlias, {{&X86Context::ecx, cent}, {&X86Context::eax, parm}, {&X86Context::edx, ent}},
             {name, 0, 0xFFFFFFFFu, 0});
}

void Stance(uint32_t value) {
    if (title_global<uint32_t>(0x0094BDBC) != 0) return;
    CallEax(0x0029FE40, value, {0x00948778});  // cl_stance set through its vmCvar
}

// a step up or down (parm - 128 units) smoothed over 100 ms, what is left of the last one added; kept in -16..24
// (0x00972ae8, from 0x00972aec), for the followed entity only and not while 0x0094b66c
void StepChange(uint32_t parm, uint32_t ent) {
    if (ent != title_global<uint32_t>(kClientNum) || title_global<uint32_t>(0x0094B66C) != 0) return;
    const int32_t now = title_global<int32_t>(kTime);
    const int32_t since = Wrap(uint32_t(now) - title_global<uint32_t>(0x00972AEC));
    float left = 0.0f;
    if (since < 100) {
        left = float(Wrap(100u - uint32_t(since)));
        left = left * g(0x00972AE8);
        left = left * g(0x0083EB94);
        left = left * g(0x0083EC18);
    }
    const float change = float(Wrap(parm - 0x80)) + left;
    float& step = title_global<float>(0x00972AE8);
    step = change;
    const float most = g(0x0083EF04);
    if (change > most) {
        step = most;
    } else {
        const float least = g(0x0083F238);
        if (least > change) step = least;
    }
    title_global<int32_t>(0x00972AEC) = now;
}

// the view's dip on landing from a fall: from the fall's speed (parm / 256 of the way from 0x00934be0 to 0x0092bd68)
// above 0x0083eccc, at most 24
void FallDip(uint32_t parm, uint32_t ent) {
    if (ent != title_global<uint32_t>(kClientNum)) return;
    const float low = g(0x00934BE0);
    float v = g(0x0092BD68) - low;
    float t = float(int32_t(parm));
    t = t * g(0x0083EB94);
    v = v * t;
    v = v + low;
    const float floor = g(0x0083ECCC);
    if (floor >= v) return;
    float d = v - floor;
    d = d * g(0x0083EE7C);
    d = d + g(0x0083EB20);
    d = d * g(0x0083100C);
    int32_t dip = sse_cvtt(d);
    if (dip > 0x18)
        dip = 0x18;
    else if (dip <= 0)
        return;
    LandDip(float(dip));
}

}  // namespace

// Q3's CG_EntityEvent: event (0: none) on the cent; from_ps for an event of the player state. Its parm is the cent's
// +4, the entity number +0x224.
void CG_EntityEvent(const Frame& f, int32_t event, uint32_t cent, uint32_t from_ps) {
    if (event == 0) return;
    const uint32_t parm = at<uint8_t>(cent, 4);
    const uint32_t ent = at<uint32_t>(cent, 0x224);
    f.word(0x38) = parm;
    f.word(0x3C) = ent;
    if (!from_ps) {
        // the cent's effects: 1..0x17 kind 1, 0x46..0x5c kind 0, 0x18..0x2e kind 2, 0x2f..0x45 kind 3
        if (event >= 1 && event < 0x18) return EntityEffects(f, cent, 1, uint32_t(event - 1));
        if (event >= 0x46 && event < 0x5D) return EntityEffects(f, cent, 0, uint32_t(event - 0x46));
        if (event >= 0x18 && event < 0x2F) return EntityEffects(f, cent, 2, uint32_t(event - 0x18));
        if (event >= 0x2F && event < 0x46) return EntityEffects(f, cent, 3, uint32_t(event - 0x2F));
    } else {
        // landing (0x5d..0x73: a dip of parm) and falling (0x74..0x8a)
        if (event >= 0x5D && event < 0x74) {
            if (ent == title_global<uint32_t>(kClientNum)) LandDip(float(int32_t(parm)));
            return;
        }
        if (event >= 0x74 && event < 0x8B) return FallDip(parm, ent);
    }
    const uint32_t me = at<uint32_t>(title_global<uint32_t>(kSnap), 0x8C);
    switch (event) {
        case 0x8B:  // moving through bushes
            if (!from_ps) SoundAlias(cent, 0x008399B8, parm, ent);  // "Body_Bushes"
            return;
        case 0x8E:
            return Stance(0x0082E098);  // "0"
        case 0x8F:
            return Stance(0x0082E058);  // "1"
        case 0x90:
            return Stance(0x008351BC);  // "2"
        case 0x91:
            return StepChange(parm, ent);
        case 0x94:  // an item picked up: weapon, (0x95) other, ammo
        case 0x95:
        case 0x96: {
            if (from_ps || int32_t(parm) < 1 || int32_t(parm) >= 0x88) return;
            uint32_t got = parm, by = ent;
            if (event != 0x95) {
                SoundAlias(cent, event == 0x94 ? 0x008399A8 : 0x0083999C, parm, ent);  // "WEAPON_PICKUP", "AMMO_PICKUP"
                by = f.word(0x3C);
                got = f.word(0x38);
            }
            if (by != at<uint32_t>(title_global<uint32_t>(kSnap), 0x8C)) return;
            CallReg(&X86Context::ecx, got, 0x0027CD20, {});  // CG_ItemPickup
            return;
        }
        case 0x97:  // out of ammo: CG_OutOfAmmoChange for the player's own entity
            if (ent == me) Call(0x0027DF30, {});
            return;
        case 0x9B:
        case 0x9C:
            if (!from_ps)
                CallEax(kPlayWeaponSoundLoop, cent, {WeaponDefSounds(cent), event == 0x9B ? 0x10u : 0x11u, 0});
            return;
        case 0x9D:
            CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), 0x13});
            return;
        case 0x9F:
        case 0xA0:
        case 0xA1: {
            static constexpr uint32_t kKinds[3] = {0x12, 0x15, 0x16};
            if (!from_ps) CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), kKinds[event - 0x9F]});
            return;
        }
        case 0xA7:
            if (from_ps) CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), 0x0D});
            return;
        case 0xA8:
            if (from_ps) CallEax(0x002887F0, cent, {uint32_t(event)});  // CG_FireWeaponEmpty
            return;
        case 0xA9:
            if (!from_ps) SoundAlias(cent, 0x00839990, parm, ent);  // "MELEE_SWIPE"
            return;
        case 0xAB:
            if (!from_ps) SoundAlias(cent, 0x00839984, parm, ent);  // "MELEE_HIT"
            return;
        case 0xAD:  // firing: one shot (0xad), both of a pair (0xae: 0 and 1, 0xaf: 2 and 3), the second call's
        case 0xAE:  // arguments pushed below the first's as the game leaves them
        case 0xAF: {
            if (!from_ps) return;
            const uint32_t first = event == 0xAF ? 2 : 0;
            const auto fire = [&](uint32_t which) {
                CallRegs(kFireWeapon, {{&X86Context::eax, cent}, {&X86Context::ecx, cent}}, {uint32_t(event), which});
            };
            fire(first);
            if (event == 0xAD) return;
            t_ctx->esp = f.at(0) - 8;
            fire(first + 1);
            t_ctx->esp = f.at(0);
            return;
        }
        case 0xB0: {  // a bullet's tracer, maybe, from the cent's origin (+0x20; its 4th lane the x again) to +0x80
            const float x = at<float>(cent, 0x20);
            at<float>(f.at(0x28), 0) = at<float>(cent, 0x28);
            at<float>(f.at(0x2C), 0) = x;
            at<float>(f.at(0x24), 0) = at<float>(cent, 0x24);
            at<float>(f.at(0x20), 0) = x;
            CallRegs(0x0027AB40, {{&X86Context::esi, at<uint8_t>(cent, 3)}, {&X86Context::edi, cent + 0x80}},
                     {f.at(0x20), cent + 0x80});  // CG_MaybeSpawnTracer(esi weapon; end, start)
            return;
        }
        case 0xB6: {  // the weapon's effect (FX type 6) at +0x140, turned to the parm's direction (a rotation of
                      // which the 4th lane is left as it was)
            CallRegs(kByteToDir, {{&X86Context::eax, parm}, {&X86Context::ecx, f.at(0x10)}}, {});
            if (from_ps) return;
            const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + at<uint8_t>(cent, 3) * 4);
            const uint32_t transform =
                CallRegs(kTransformInit,
                         {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, cent + 0x140}, {&X86Context::esi, def}},
                         {f.at(0x80), at<uint8_t>(cent, 5)});
            CallRegs(kFxType6, {{&X86Context::eax, cent}, {&X86Context::esi, def}}, {at<uint32_t>(def, 8), transform});
            return;
        }
        case 0xBA:  // the same as FX type 7, the origin and direction copied first; nothing for surface 8 (+5)
        case 0xBB: {
            CallRegs(kByteToDir, {{&X86Context::eax, parm}, {&X86Context::ecx, f.at(0x10)}}, {});
            if (at<uint8_t>(cent, 5) == 8) return;
            for (uint32_t i = 0; i < 4; i++) f.word(0x40 + i * 4) = at<uint32_t>(cent, 0x140 + i * 4);
            for (uint32_t i = 0; i < 4; i++) f.word(0x20 + i * 4) = f.word(0x10 + i * 4);
            if (from_ps) return;
            const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + at<uint8_t>(cent, 3) * 4);
            const uint32_t transform =
                CallRegs(kTransformInit,
                         {{&X86Context::ecx, f.at(0x20)}, {&X86Context::edx, f.at(0x40)}, {&X86Context::esi, def}},
                         {f.at(0xB0), at<uint8_t>(cent, 2)});
            CallRegs(kFxType7, {{&X86Context::eax, cent}, {&X86Context::esi, def}}, {at<uint32_t>(def, 8), transform});
            return;
        }
        case 0xC5:  // 0x0024bce0: a count in the block at +0x248 (+0x2fc) up (parm not 0) or down
            CallEax(0x0024BCE0, cent, {parm});
            return;
        case 0xC6: {  // a grenade's explosion ("fraggrenade", FX type 7) at +0x140, upright: rotation (0, 0, 1, the
                      // 4th lane as it was) built at +0x10 and copied to +0x40
            if (from_ps) return;
            f.word(0x20) = at<uint32_t>(cent, 0x140);
            at<float>(f.at(0x14), 0) = 0.0f;
            f.word(0x28) = at<uint32_t>(cent, 0x148);
            f.word(0x44) = f.word(0x14);
            at<float>(f.at(0x10), 0) = 0.0f;
            f.word(0x24) = at<uint32_t>(cent, 0x144);
            f.word(0x2C) = at<uint32_t>(cent, 0x14C);
            f.word(0x18) = title_global<uint32_t>(0x0083EB20);  // 1.0
            f.word(0x40) = f.word(0x10);
            f.word(0x48) = f.word(0x18);
            f.word(0x4C) = f.word(0x1C);
            const uint32_t transform =
                CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x40)}, {&X86Context::edx, f.at(0x20)}},
                         {f.at(0x50), at<uint8_t>(cent, 2)});
            CallEax(kFxType7, cent, {0x00839978, transform});
            return;
        }
        default:
            return;
    }
}

// the events handled before the snapshot is taken in (entities only): firing (0xa3, 0xa4, 0xa6, 0xad one shot; 0xae
// and 0xaf both of a pair, the second call's arguments pushed below the first's), the weapon's sound 0x0d (0xa7), an
// empty click (0xa8), a bullet (0xb3: from +0x140 the parm's direction), a bullet's tracer and whiz-by (0xb4, 0xb5)
// and a camera shake (0xc4: at +0x140, scale +0x90, duration +0xa0, radius +0x94). The frame is the game's (x its esp
// inside), the bullet's direction built in it.
void CG_EntityPreEvent(const Frame& f, int32_t event, uint32_t cent) {
    const auto fire = [&](uint32_t which) {
        CallRegs(kFireWeapon, {{&X86Context::eax, cent}, {&X86Context::ecx, cent}}, {uint32_t(event), which});
    };
    switch (event) {
        case 0xA3:
        case 0xA4:
        case 0xA6:
        case 0xAD:
            fire(0);
            return;
        case 0xAE:
        case 0xAF:
            fire(event == 0xAF ? 2 : 0);
            t_ctx->esp = f.at(0) - 8;
            fire(event == 0xAF ? 3 : 1);
            t_ctx->esp = f.at(0);
            return;
        case 0xA7:
            CallEax(kPlayWeaponSound, cent, {WeaponDefSounds(cent), 0x0D});
            return;
        case 0xA8:
            CallEax(0x002887F0, cent, {uint32_t(event)});  // CG_FireWeaponEmpty
            return;
        case 0xB3: {
            CallRegs(kByteToDir, {{&X86Context::eax, at<uint8_t>(cent, 4)}, {&X86Context::ecx, f.at(0x08)}}, {});
            // CG_Bullet(eax direction, ecx cent, edi weapon; start, +2)
            CallRegs(
                0x0028A370,
                {{&X86Context::eax, f.at(0x08)}, {&X86Context::ecx, cent}, {&X86Context::edi, at<uint8_t>(cent, 3)}},
                {cent + 0x140, at<uint8_t>(cent, 2)});
            return;
        }
        case 0xB4:
        case 0xB5:  // CG_BulletTracerAndWhizBy(eax 0x008da6e0; shooter +8, end +0x60, weapon)
            CallRegs(0x00289270,
                     {{&X86Context::eax, title_global<uint32_t>(0x008DA6E0)},
                      {&X86Context::ecx, at<uint8_t>(cent, 3)},
                      {&X86Context::esi, cent + 0x60}},
                     {at<uint32_t>(cent, 0x08), cent + 0x60, at<uint8_t>(cent, 3)});
            return;
        case 0xC4: {  // CG_StartShakeCamera(eax origin, xmm0 scale; duration, radius)
            t_ctx->xmm[0].f[0] = at<float>(cent, 0x90);
            CallEax(0x0027FE10, cent + 0x140, {at<uint32_t>(cent, 0xA0), at<uint32_t>(cent, 0x94)});
            return;
        }
        default:
            return;
    }
}

// a weapon's empty click (weapon def +8, kind 4 for event 0xa6, else 3) for a cent that has its info (+0x23c), below
// type 0x11, with a weapon (+3); a weapon past bg_lastWeaponIndex is an error (the game jumps to CG_Error with its
// own argument slot holding the message: slot)
void CG_FireWeaponEmpty(uint32_t cent, int32_t event, uint32_t slot) {
    if (at<uint32_t>(cent, 0x23C) == 0 || at<uint8_t>(cent, 0) >= 0x11) return;
    const uint32_t weapon = at<uint8_t>(cent, 3);
    if (weapon == 0) return;
    if (int32_t(weapon) > title_global<int32_t>(0x0095F4D4)) {
        at<uint32_t>(slot, 0) = 0x00838764;
        Call(0x00277630, {0x00838764});  // CG_Error
        return;
    }
    const uint32_t sounds = at<uint32_t>(title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + weapon * 4), 8);
    CallEax(kPlayWeaponSound, cent, {sounds, event == 0xA6 ? 4u : 3u});
}

// a weapon's fire sound (kind 1 for the player's own, else 2) and the FX command type 9 kind 2, on the cent
void CG_PlayWeaponFireSound(uint32_t weapon, uint32_t own, uint32_t cent) {
    const uint32_t sounds = at<uint32_t>(title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + weapon * 4), 8);
    CallRegs(kPlayWeaponSound, {{&X86Context::eax, cent}, {&X86Context::esi, cent}}, {sounds, own ? 1u : 2u});
    CallRegs(0x002A5BB0, {{&X86Context::eax, cent}, {&X86Context::esi, cent}}, {2});
}

// Q3's CG_FireWeapon: es the entity state (type +0, weapon +3), cent the entity. A vehicle's (type 0x0e) main gun
// (event 0xa4) fires the vehicle's weapon (+0x248 block, +0x1a4). The player's own weapon kicks (0x002766d0). The
// shot is the player's own when cent is the player's, the vehicle the player rides (types 0x0a, 0x0e: snapshot
// +0x478), or the one the player's cent links to (+0x3cc); its sounds and FX (own: kind 0x28 sound, FX type 0x0b
// commands 9 or 7 with the barrel; others: 0x0a or 8), then a weapon without ammo use (def +0x6d8 0) clicks empty.
void CG_FireWeapon(uint32_t es, uint32_t cent, int32_t event, uint32_t which, uint32_t frame) {
    uint32_t weapon;
    if (at<uint8_t>(es, 0) == 0x0E && event == 0xA4)
        weapon = at<uint32_t>(at<uint32_t>(cent, 0x248), 0x1A4);
    else
        weapon = at<uint8_t>(es, 3);
    if (weapon == 0) return;
    if (int32_t(weapon) > title_global<int32_t>(0x0095F4D4)) {
        Call(0x00277630, {0x00838738});  // CG_Error
        return;
    }
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + weapon * 4);
    t_ctx->ebp = weapon;  // as the game's registers hold them from here
    t_ctx->ebx = def;
    if (at<uint32_t>(cent, 0x224) == at<uint32_t>(title_global<uint32_t>(kSnap), 0x8C)) Call(0x002766D0, {});
    const uint8_t type = at<uint8_t>(es, 0);
    const uint32_t player = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
    uint32_t own = 0;
    if ((type == 0x0A || type == 0x0E) &&
        at<uint32_t>(title_global<uint32_t>(kSnap), 0x478) == at<uint32_t>(cent, 0x224))
        own = 1;
    if (cent == player) {
        own = 1;
    } else if (!own) {
        const uint32_t linked = at<uint32_t>(player, 0x3CC);
        if (linked != 0 && at<uint32_t>(linked, 0) == cent) own = 1;
    }
    t_ctx->edi = own;
    // the flash tag's name, kept in the game's frame though nothing reads it
    uint32_t flash = title_global<uint32_t>(0x008DA6E0 + which * 4);
    if (type == 0x0E && event == 0xA4) flash = 0x0083872C;
    title_global<uint32_t>(frame + 0x10) = flash;
    if (type < 0x11) {
        CallRegs(0x00288DC0, {{&X86Context::eax, weapon}, {&X86Context::ecx, own}, {&X86Context::esi, cent}}, {});
        const uint32_t sounds = at<uint32_t>(def, 8);
        if (own) CallEax(kPlayWeaponSound, cent, {sounds, 0x28});
        if (event == 0xA6) {
            if (own)
                CallEax(0x002A6600, sounds, {cent, sounds, 9, 0xFFFFFFFFu, which});
            else
                CallReg(&X86Context::ecx, sounds, 0x002A64E0, {cent, sounds, 0x0A, 0xFFFFFFFFu});
        } else {
            if (own)
                CallEax(0x002A6600, sounds, {cent, sounds, 7, 0, which});
            else
                CallReg(&X86Context::ecx, sounds, 0x002A64E0, {cent, sounds, 8, 1});
        }
    }
    t_ctx->esp = frame + 4;  // ebx popped
    if (at<uint32_t>(title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + weapon * 4), 0x6D8) == 0)
        CallEax(0x002887F0, cent, {uint32_t(event)});  // CG_FireWeaponEmpty
}

// the chance of a tracer for a weapon: the cvar 0x0094a8e0, or 0x0083ed28 for weapon kinds 3 and 4 (def +0xa8)
float TracerChance(uint32_t weapon) {
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + weapon * 4);
    float chance = g(0x0094A8E0);
    if (def != 0 && (at<uint32_t>(def, 0xA8) == 3 || at<uint32_t>(def, 0xA8) == 4)) chance = g(0x0083ED28);
    return chance;
}

// a tracer from start to end, with that chance in 32 (rand() & 31 below chance * 32); CG_SpawnTracer(eax end... as
// the game passes them: eax the second argument, ecx the first; weapon)
void CG_MaybeSpawnTracer(uint32_t weapon, uint32_t a, uint32_t b) {
    const float chance = TracerChance(weapon);
    title_global<float>(t_ctx->esp) = chance;
    const uint32_t r = Call(0x001EFCC0, {}) & 0x1F;  // rand()
    const float limit = chance * g(0x0083EEAC);
    if (limit > float(int32_t(r)))
        CallRegs(0x0027A000, {{&X86Context::eax, b}, {&X86Context::ecx, a}, {&X86Context::esi, weapon}}, {weapon});
}

// a bullet: its impact effect (FX command 0x002a61f0 with the weapon def's kind +0xa8 and the block start, direction,
// extra built in the frame at +0x20), then its tracer and whiz-by from the shooter's flash tag: "tag_flash" for a
// vehicle's own weapon (+0x248 block +0x1a4), else the vehicle's tag by its +0x188, or the first
void CG_Bullet(uint32_t dir, uint32_t cent, uint32_t weapon, uint32_t start, uint32_t extra, uint32_t frame) {
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(frame + 0x10 + i * 4) = at<uint32_t>(dir, i * 4);
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(frame + 0x20 + i * 4) = at<uint32_t>(start, i * 4);
    for (uint32_t i = 0; i < 4; i++)
        title_global<uint32_t>(frame + 0x30 + i * 4) = title_global<uint32_t>(frame + 0x10 + i * 4);
    title_global<uint32_t>(frame + 0x40) = extra;
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(kWeaponDefs) + weapon * 4);
    CallRegs(0x002A61F0, {{&X86Context::eax, cent}, {&X86Context::esi, cent}}, {at<uint32_t>(def, 0xA8), frame + 0x20});
    const uint32_t vehicle = at<uint32_t>(cent, 0x248);
    uint32_t tag;
    if (vehicle != 0 && at<uint32_t>(vehicle, 0x1A4) == weapon)
        tag = 0x00838714;
    else if (vehicle != 0)
        tag = title_global<uint32_t>(0x008DA6E0 + at<uint32_t>(vehicle, 0x188) * 4);
    else
        tag = title_global<uint32_t>(0x008DA6E0);
    const uint32_t ent = at<uint32_t>(cent, 0x224);
    CallRegs(0x00289270, {{&X86Context::eax, tag}, {&X86Context::esi, ent}}, {ent, start, weapon});
}

// a bullet's tracer (with the weapon's tracer chance in 100) from the shooter's eye or tag position to end, and its
// whiz-by past the view; not for the player's own shots, nor without tracers (cvar 0x0094a8e0 not above 0)
void CG_BulletTracerAndWhizBy(uint32_t tag, uint32_t shooter, uint32_t end, uint32_t weapon, uint32_t frame) {
    if (0.0f >= g(0x0094A8E0)) return;
    const uint32_t eye = frame + 0x14;
    if (CallRegs(0x002860F0, {{&X86Context::edi, eye}}, {shooter, tag}) == 0) return;  // CG_GetEntityEyePosition
    const uint32_t index = shooter & 0xFFF;
    if (index >= 0x540 || (shooter >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return;
    const uint32_t cent = title_global<uint32_t>(0x0097A968 + index * 8);
    if (cent == 0) return;
    if (cent != at<uint32_t>(title_global<uint32_t>(0x0095F534), 4)) {
        const float chance = TracerChance(weapon);
        title_global<float>(frame + 0x10) = chance;
        const int32_t r = int32_t(Call(0x001EFCC0, {})) % 100;  // rand() % 100
        const float limit = chance * g(0x0083EB90);
        if (limit > float(r)) {
            const uint32_t x = title_global<uint32_t>(eye);
            title_global<uint32_t>(frame + 0x28) = title_global<uint32_t>(eye + 8);
            title_global<uint32_t>(frame + 0x2C) = x;
            title_global<uint32_t>(frame + 0x24) = title_global<uint32_t>(eye + 4);
            title_global<uint32_t>(frame + 0x20) = x;
            CallRegs(0x0027A000,
                     {{&X86Context::eax, end}, {&X86Context::ecx, frame + 0x20}, {&X86Context::edi, weapon}},
                     {weapon});  // CG_SpawnTracer
        }
    }
    if (cent != at<uint32_t>(title_global<uint32_t>(0x0095F534), 4))
        CallRegs(0x00288620, {{&X86Context::eax, end}, {&X86Context::esi, eye}}, {shooter});  // CG_BulletWhizBy
}

}  // namespace decomp

// the event in eax, the cent in ecx, ebx not 0 for a player state event. The body runs in the game's own frame: ebp,
// esi and edi pushed where the game pushes them, esi the event and edi the cent there, as the game's code has them.
DECOMP_FUNC(00289790) {
    const uint32_t entry = ctx.esp;
    const uint32_t esi = ctx.esi, edi = ctx.edi;
    decomp::title_global<uint32_t>(entry - 4) = ctx.ebp;
    const uint32_t top = ((entry - 4) & ~15u) - 0xD8;
    decomp::title_global<uint32_t>(top - 4) = esi;
    decomp::title_global<uint32_t>(top - 8) = edi;
    ctx.esp = top - 8;
    ctx.esi = ctx.eax;
    ctx.edi = ctx.ecx;
    decomp::CG_EntityEvent(decomp::Frame{top - 8}, int32_t(ctx.eax), ctx.ecx, ctx.ebx);
    ctx.esi = esi;
    ctx.edi = edi;
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the event in eax, the cent in ecx; the game's frame: 0x0c bytes, then esi and edi pushed (esi the cent and edi the
// event there)
DECOMP_FUNC(0028A5E0) {
    const uint32_t entry = ctx.esp;
    const uint32_t esi = ctx.esi, edi = ctx.edi;
    decomp::title_global<uint32_t>(entry - 0x10) = esi;
    decomp::title_global<uint32_t>(entry - 0x14) = edi;
    ctx.esp = entry - 0x14;
    ctx.esi = ctx.ecx;
    ctx.edi = ctx.eax;
    decomp::CG_EntityPreEvent(decomp::Frame{entry - 0x14}, int32_t(ctx.eax), ctx.ecx);
    ctx.esi = esi;
    ctx.edi = edi;
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the cent in eax, the event on the stack
DECOMP_FUNC(002887F0) {
    decomp::CG_FireWeaponEmpty(ctx.eax, int32_t(decomp::Arg(ctx, 0)), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player's own in ecx, the cent in esi
DECOMP_FUNC(00288DC0) {
    decomp::CG_PlayWeaponFireSound(ctx.eax, ctx.ecx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity state in eax, the cent in ecx; the event and which barrel on the stack. The game's frame: ecx, ebp, esi,
// edi and ebx pushed (its calls are made from below them)
DECOMP_FUNC(002893B0) {
    const uint32_t entry = ctx.esp;
    const uint32_t es = ctx.eax, cent = ctx.ecx;
    const int32_t event = int32_t(decomp::Arg(ctx, 0));
    const uint32_t which = decomp::Arg(ctx, 1);
    const uint32_t saved[4] = {ctx.ebp, ctx.esi, ctx.edi, ctx.ebx};
    ctx.esp = entry - 0x14;
    ctx.esi = cent, ctx.edi = es;
    decomp::CG_FireWeapon(es, cent, event, which, entry - 0x14);
    ctx.ebp = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebx = saved[3];
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the weapon in esi; two points on the stack
DECOMP_FUNC(0027AB40) {
    const uint32_t entry = ctx.esp;
    const uint32_t a = decomp::Arg(ctx, 0), b = decomp::Arg(ctx, 1);
    ctx.esp = entry - 4;
    decomp::CG_MaybeSpawnTracer(ctx.esi, a, b);
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the direction in eax, the cent in ecx, the weapon in edi; the start and extra on the stack. The game's frame:
// ebp pushed, aligned to 16, 0x48 bytes, ebx and esi pushed
DECOMP_FUNC(0028A370) {
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x48 - 8;
    const uint32_t start = decomp::Arg(ctx, 0), extra = decomp::Arg(ctx, 1);
    decomp::title_global<uint32_t>(entry - 4) = ctx.ebp;
    decomp::title_global<uint32_t>(frame + 4) = ctx.ebx;
    decomp::title_global<uint32_t>(frame) = ctx.esi;
    const uint32_t ebx = ctx.ebx, esi = ctx.esi;
    ctx.esp = frame;
    ctx.ebx = start;
    decomp::CG_Bullet(ctx.eax, ctx.ecx, ctx.edi, start, extra, frame);
    ctx.ebx = ebx, ctx.esi = esi;
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the tag in eax; the shooter's entity handle, end and weapon on the stack. The game's frame: ebp pushed, aligned to
// 16, 0x24 bytes, ebx, esi and edi pushed
DECOMP_FUNC(00289270) {
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x24 - 12;
    const uint32_t shooter = decomp::Arg(ctx, 0), end = decomp::Arg(ctx, 1), weapon = decomp::Arg(ctx, 2);
    decomp::title_global<uint32_t>(entry - 4) = ctx.ebp;
    decomp::title_global<uint32_t>(frame + 8) = ctx.ebx;
    decomp::title_global<uint32_t>(frame + 4) = ctx.esi;
    decomp::title_global<uint32_t>(frame) = ctx.edi;
    const uint32_t saved[3] = {ctx.ebx, ctx.esi, ctx.edi};
    ctx.esp = frame;
    ctx.ebx = shooter;
    decomp::CG_BulletTracerAndWhizBy(ctx.eax, shooter, end, weapon, frame);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2];
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}
