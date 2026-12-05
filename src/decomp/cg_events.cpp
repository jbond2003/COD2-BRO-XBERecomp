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

constexpr uint32_t kTransformInit = 0x0001C360;  // FxTransform_Init(ecx rotation, edx origin; out, index), pops its 2
constexpr uint32_t kFxType0 = 0x002A6C40;        // (eax cent; kind, transform)
constexpr uint32_t kFxType1 = 0x002A6B70;        // (eax cent; kind, transform)
constexpr uint32_t kFxType6 = 0x002A60E0;        // (eax cent; effect, transform)
constexpr uint32_t kFxType7 = 0x002A5FD0;        // (eax cent; effect, transform)
constexpr uint32_t kPlayWeaponSound = 0x002A62D0;      // (eax cent; sound, kind)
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
    uint32_t transform = CallRegs(kTransformInit, {{&X86Context::ecx, f.at(0x10)}, {&X86Context::edx, f.at(0x20)}},
                                  {f.at(0x50), index});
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
        case 0x8E: return Stance(0x0082E098);  // "0"
        case 0x8F: return Stance(0x0082E058);  // "1"
        case 0x90: return Stance(0x008351BC);  // "2"
        case 0x91: return StepChange(parm, ent);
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
