// The client game's entities: each frame's packet entities placed (their positions and angles lerped, moved with the
// movers they ride) and added to the scene by type, their render records, and the local entities.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kTime = 0x0097253C;               // cg.time
constexpr uint32_t kFrameInterpolation = 0x00972530;  // cg.frameInterpolation
constexpr uint32_t kPredictedPlayer = 0x0095F534;     // +4: the player's cent
constexpr uint32_t kSnap = 0x00971AA8;                // cg.snap: +4 its server time
constexpr uint32_t kEntities = 0x0097A968;            // the entity handles: {cent, generation}, 0x540 of them

constexpr uint32_t kEvaluateTrajectory = 0x002D62C0;  // BG_EvaluateTrajectory(eax time, edi trajectory, ecx result)
constexpr uint32_t kAngleVectors = 0x002A2AF0;        // AngleVectors(angles, forward, edi right, esi up)
constexpr uint32_t kAnglesToAxis = 0x002A4610;        // AnglesToAxis(eax angles, axis)
constexpr uint32_t kAddRefEntityToScene = 0x00238820;  // R_AddRefEntityToScene(esi refEntity, -1)
constexpr uint32_t kError = 0x00277630;               // CG_Error(format, ...)
constexpr uint32_t kMemContextAlloc = 0x0028C0F0;     // thiscall (ecx context, alignment, size)
constexpr uint32_t kHeapAllocAligned = 0x00042C50;    // (alignment, size)
constexpr uint32_t kEntityEvent = 0x00289790;         // CG_EntityEvent(eax event, ecx cent, ebx 1 for the player's)
constexpr uint32_t kEntityPreEvent = 0x0028A5E0;      // CG_EntityPreEvent(eax event, ecx cent)

void EvaluateTrajectory(int32_t time, uint32_t trajectory, uint32_t result) {
    CallRegs(kEvaluateTrajectory,
             {{&X86Context::eax, uint32_t(time)}, {&X86Context::edi, trajectory}, {&X86Context::ecx, result}}, {});
}

void AddRefEntityToScene(uint32_t ref) { CallReg(&X86Context::esi, ref, kAddRefEntityToScene, {0xFFFFFFFFu}); }

void CopyVec3(uint32_t to, uint32_t from) {
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(to, i * 4) = at<uint32_t>(from, i * 4);
}

// the axis of the entity's angles (+0x70) into the refEntity's axis (+0x14): forward, left (0 - right), up
void EntityAxis(uint32_t cent, uint32_t re) {
    GuestArray<float, 3> right({});
    CallRegs(kAngleVectors, {{&X86Context::edi, right.addr()}, {&X86Context::esi, re + 0x2C}},
             {cent + 0x70, re + 0x14});
    for (uint32_t i = 0; i < 3; i++) at<float>(re, 0x20 + i * 4) = 0.0f - at<float>(right.addr(), i * 4);
}

}  // namespace

uint32_t CG_GetEntityRefEntity(uint32_t cent);

// a cent's render record (0x100 bytes) reset: its header and refEntity (+0x80, 0x60 bytes) zeroed, scale +0xf4 1,
// the bytes +0xee/+0xef 0xff
uint32_t RefEntity_Clear(uint32_t record) {
    at<uint32_t>(record, 0x00) = 0;
    at<uint32_t>(record, 0x04) = 0;
    at<uint32_t>(record, 0x08) = 0;
    at<uint32_t>(record, 0x0C) = 0;
    for (uint32_t i = 0; i < 0x18; i++) at<uint32_t>(record, 0x80 + i * 4) = 0;
    at<uint8_t>(record, 0xED) &= 0xFD;
    at<uint8_t>(record, 0xEE) = 0xFF;
    at<uint8_t>(record, 0xEF) = 0xFF;
    at<uint16_t>(record, 0xF8) = 0;
    at<uint32_t>(record, 0xFC) = 0;
    at<uint32_t>(record, 0xF4) = title_global<uint32_t>(0x0083EB20);  // 1.0
    at<uint32_t>(record, 0xE0) = 0;
    at<uint32_t>(record, 0xE4) = 0;
    at<uint32_t>(record, 0xE8) = 0;
    return record;
}

// the cent's render record (+0x250), allocated (0x100 bytes, aligned 16) on first use from the memory context of its
// client (+0x220, 0..0x62: 0x0095f638 +0x38; another client number gives context 0), else (or with no client, -1)
// from the heap; 0 when both fail
uint32_t CG_GetEntityRefEntity(uint32_t cent) {
    if (at<uint32_t>(cent, 0x250) != 0) return at<uint32_t>(cent, 0x250);
    const int32_t client = at<int32_t>(cent, 0x220);
    uint32_t memory = 0;
    if (client != -1) {
        uint32_t context = 0;
        if (client >= 0 && client < 0x63) context = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x38 + client * 4);
        memory = CallReg(&X86Context::ecx, context, kMemContextAlloc, {0x10, 0x100});
    }
    if (memory == 0) memory = Call(kHeapAllocAligned, {0x10, 0x100});
    if (memory == 0) {
        at<uint32_t>(cent, 0x250) = 0;
        return 0;
    }
    at<uint32_t>(cent, 0x250) = RefEntity_Clear(memory);
    return at<uint32_t>(cent, 0x250);
}

// with entity flag 0x8000 the lighting origin is the origin (+0x60) of the first frame it is drawn, kept in the render
// record (+0x88; all zero until then) and given to the refEntity (+0x08, flag 0x80); without it, the kept one is
// cleared (when the cent has a render record). The game asks for the record before each access.
void CG_SetLightingOrigin(uint32_t cent, uint32_t re) {
    if (at<uint32_t>(cent, 0x10) & 0x8000) {
        const float zero = g(0x0083EAFC);
        if (at<float>(CG_GetEntityRefEntity(cent), 0x88) == zero &&
            at<float>(CG_GetEntityRefEntity(cent), 0x8C) == zero &&
            at<float>(CG_GetEntityRefEntity(cent), 0x90) == zero) {
            at<uint32_t>(CG_GetEntityRefEntity(cent), 0x88) = at<uint32_t>(cent, 0x60);
            at<uint32_t>(CG_GetEntityRefEntity(cent), 0x8C) = at<uint32_t>(cent, 0x64);
            at<uint32_t>(CG_GetEntityRefEntity(cent), 0x90) = at<uint32_t>(cent, 0x68);
        }
        at<uint32_t>(re, 0x08) = at<uint32_t>(CG_GetEntityRefEntity(cent), 0x88);
        at<uint32_t>(re, 0x0C) = at<uint32_t>(CG_GetEntityRefEntity(cent), 0x8C);
        at<uint32_t>(re, 0x10) = at<uint32_t>(CG_GetEntityRefEntity(cent), 0x90);
        at<uint32_t>(re, 0x04) |= 0x80;
        return;
    }
    if (at<uint32_t>(cent, 0x250) != 0) {
        at<float>(CG_GetEntityRefEntity(cent), 0x90) = 0.0f;
        at<float>(CG_GetEntityRefEntity(cent), 0x8C) = 0.0f;
        at<float>(CG_GetEntityRefEntity(cent), 0x88) = 0.0f;
    }
}

// Q3's CG_AdjustPositionForMover: in moved to out by what the mover (an entity handle; a mover, type 4, or script
// mover, type 7) moved from from_time to to_time, and what it turned to delta_angles (when given; else zero); out is
// in when the handle is no such entity
void CG_AdjustPositionForMover(uint32_t out, uint32_t in, uint32_t mover, int32_t from_time, int32_t to_time,
                               uint32_t delta_angles) {
    if (delta_angles != 0) {
        at<float>(delta_angles, 8) = 0.0f;
        at<float>(delta_angles, 4) = 0.0f;
        at<float>(delta_angles, 0) = 0.0f;
    }
    const uint32_t index = mover & 0xFFF;
    uint32_t cent = 0;
    if (index < 0x540 && (mover >> 12) == title_global<uint32_t>(kEntities + 4 + index * 8))
        cent = title_global<uint32_t>(kEntities + index * 8);
    if (cent == 0 || (at<uint8_t>(cent, 0) != 4 && at<uint8_t>(cent, 0) != 7)) {
        CopyVec3(out, in);
        return;
    }
    GuestArray<float, 16> v({});  // origin then, angles then, origin now, angles now: 4 floats each
    EvaluateTrajectory(from_time, cent + 0x14, v.addr());
    EvaluateTrajectory(from_time, cent + 0x38, v.addr() + 0x10);
    EvaluateTrajectory(to_time, cent + 0x14, v.addr() + 0x20);
    EvaluateTrajectory(to_time, cent + 0x38, v.addr() + 0x30);
    float moved[3], turned[3];
    for (uint32_t i = 0; i < 3; i++) {
        moved[i] = at<float>(v.addr(), 0x20 + i * 4) - at<float>(v.addr(), i * 4);
        turned[i] = at<float>(v.addr(), 0x30 + i * 4) - at<float>(v.addr(), 0x10 + i * 4);
    }
    for (uint32_t i = 0; i < 3; i++) at<float>(out, i * 4) = at<float>(in, i * 4) + moved[i];
    if (delta_angles != 0) {
        for (uint32_t i = 0; i < 3; i++) at<float>(delta_angles, i * 4) = turned[i];
    }
}

// Q3's CG_CalcEntityLerpPositions: the origin (+0x60) from the position trajectory (+0x14; type 1: the interpolated
// origin +0x140), moved with its mover from the snapshot's time to now (not for the player); the angles (+0x70) from
// the angle trajectory (+0x38; type 1: between the previous +0x44 and next +0x50 angles by cg.frameInterpolation,
// the short way round)
void CG_CalcEntityLerpPositions(uint32_t cent) {
    if (at<int32_t>(cent, 0x14) == 1) {
        CopyVec3(cent + 0x60, cent + 0x140);
    } else {
        EvaluateTrajectory(title_global<int32_t>(kTime), cent + 0x14, cent + 0x60);
        if (cent != at<uint32_t>(title_global<uint32_t>(kPredictedPlayer), 4)) {
            const int32_t now = title_global<int32_t>(kTime);
            const int32_t snap_time = at<int32_t>(title_global<uint32_t>(kSnap), 4);
            CallReg(&X86Context::esi, cent + 0x60, 0x0027FAC0,
                    {cent + 0x60, at<uint32_t>(cent, 0x0C), uint32_t(snap_time), uint32_t(now), 0});
        }
    }
    if (at<int32_t>(cent, 0x38) != 1) {
        EvaluateTrajectory(title_global<int32_t>(kTime), cent + 0x38, cent + 0x70);
        return;
    }
    const float half_turn = g(0x0083EB60), turn = g(0x0083EBCC), minus_half_turn = g(0x0083EBD0);
    const float f = g(kFrameInterpolation);
    for (uint32_t i = 0; i < 3; i++) {
        float next = at<float>(cent, 0x50 + i * 4);
        const float prev = at<float>(cent, 0x44 + i * 4);
        if (next - prev > half_turn) next = next - turn;
        if (minus_half_turn > next - prev) next = next + turn;
        float a = next - prev;
        a = a * f;
        at<float>(cent, 0x70 + i * 4) = a + prev;
    }
}

// the world matrix (4 x 3: axis then origin) of a tag (its name's hash) of the cent's DObj: the tag's matrix in the
// model (0x0027fa50, which builds the skeleton when needed) times the cent's placement (axis from its angles +0x70,
// origin +0x60); 0 (and out untouched) when the DObj has no such tag
uint32_t CG_DObjGetWorldTagMatrix(uint32_t tag, uint32_t obj, uint32_t cent, uint32_t out) {
    const uint32_t bone = CallRegs(0x0027FA50, {{&X86Context::eax, tag}, {&X86Context::edi, obj}}, {});
    if (bone == 0) return 0;
    GuestArray<float, 15> m({});  // axis 0-8, origin 9-11; the right vector before its negation 12-14
    const uint32_t right = m.addr() + 0x30;
    CallRegs(kAngleVectors, {{&X86Context::edi, right}, {&X86Context::esi, m.addr() + 0x18}}, {cent + 0x70, m.addr()});
    for (uint32_t i = 0; i < 3; i++) at<float>(m.addr(), 0x0C + i * 4) = 0.0f - at<float>(right, i * 4);
    CopyVec3(m.addr() + 0x24, cent + 0x60);
    CallRegs(0x00295060, {{&X86Context::ecx, bone}, {&X86Context::eax, m.addr()}, {&X86Context::edx, out}}, {});
    return 1;
}

// an entity's weapon flash timer (+0x41c, ms) counted down by the frame's time while it runs, with the weapon's
// flash sound (weapon def +8) kept playing at "tag_flash" (its hash kept at 0x0098f1c4 once made): kind 0x0b while
// the timer is still on, 0x0c on its last frame. The tag's place is looked up (the player's view model or the
// cent's DObj, else its trajectory) as the game does, though nothing reads it.
void CG_UpdateFlashSound(uint32_t cent) {
    const uint32_t weapon_info = 0x00975FA8 + at<uint8_t>(cent, 0x03) * 0xC4;
    uint32_t hash;
    if (!(title_global<uint8_t>(0x0098F1C8) & 1)) {
        const uint32_t made = title_global<uint32_t>(0x0098F1C8) | 1;
        title_global<uint32_t>(0x0098F1C8) = made;
        hash = CallRegs(0x00292FE0, {{&X86Context::eax, 1}, {&X86Context::ecx, made}, {&X86Context::edx, 0x008389C0}},
                        {});  // Com_HashKey("tag_flash")
        title_global<uint32_t>(0x0098F1C4) = hash;
    } else {
        hash = title_global<uint32_t>(0x0098F1C4);
    }
    if (at<int32_t>(cent, 0x41C) <= 0) return;
    at<uint32_t>(cent, 0x41C) = at<uint32_t>(cent, 0x41C) - title_global<uint32_t>(0x00972534);
    GuestArray<float, 20> place({});  // the tag's matrix (16 floats room), the trajectory's position after it
    uint32_t found = 0;
    if (at<uint32_t>(cent, 0x224) == at<uint32_t>(title_global<uint32_t>(kSnap), 0x8C)) {
        const uint32_t view_model = at<uint32_t>(weapon_info, 0);
        if (view_model != 0)
            found = CallRegs(0x0027F920, {{&X86Context::eax, hash}, {&X86Context::edi, view_model}}, {place.addr()});
    } else if (at<uint32_t>(cent, 0x22C) != 0) {
        found = CallRegs(0x00284D00, {{&X86Context::eax, hash}, {&X86Context::ecx, at<uint32_t>(cent, 0x22C)}},
                         {cent, place.addr()});  // CG_DObjGetWorldTagMatrix
    }
    if (found == 0) EvaluateTrajectory(title_global<int32_t>(kTime), cent + 0x14, place.addr() + 0x40);
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + at<uint8_t>(cent, 0x03) * 4);
    const uint32_t kind = at<int32_t>(cent, 0x41C) > 0 ? 0x0B : 0x0C;
    CallRegs(0x002A62D0, {{&X86Context::eax, cent}, {&X86Context::esi, cent}}, {at<uint32_t>(def, 0x08), kind});
}

namespace {

// the refEntity (+0x80 of the render record) of a model entity: origin and lighting origin at the entity's origin,
// axis from its angles
uint32_t ModelRefEntity(uint32_t cent) {
    const uint32_t re = CG_GetEntityRefEntity(cent) + 0x80;
    CopyVec3(re + 0x3C, cent + 0x60);
    CopyVec3(re + 0x48, cent + 0x60);
    EntityAxis(cent, re);
    return re;
}

// the lighting origin 0x0083eeac (32) units above the entity's origin (flag 0x80)
void RaisedLightingOrigin(uint32_t cent, uint32_t re) {
    at<uint32_t>(re, 0x08) = at<uint32_t>(cent, 0x60);
    at<uint32_t>(re, 0x0C) = at<uint32_t>(cent, 0x64);
    at<float>(re, 0x10) = at<float>(cent, 0x68) + g(0x0083EEAC);
    at<uint32_t>(re, 0x04) = 0x80;
}

// a refEntity of a model (+0x54, the DObj) for a cent (+0x58), added to the scene
void AddModel(uint32_t cent, uint32_t re, uint32_t obj) {
    at<uint32_t>(re, 0x54) = obj;
    at<uint32_t>(re, 0x58) = cent;
    at<uint32_t>(re, 0x00) = 1;
}

}  // namespace

// The per-type adds of a model entity: nothing for a hidden entity (flag 0x80) or one without a DObj (+0x22c). Each
// keeps a value in its stack argument's slot as the game does (slot: that address, 0 for none).

// a vehicle: lit from above its origin, flag 0x10 instead while it has flag 0x100000 but not 0x400
void CG_Vehicle(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj == 0) return;
    const uint32_t re = ModelRefEntity(cent);
    if (slot != 0) at<uint32_t>(slot, 0) = re + 0x14;
    RaisedLightingOrigin(cent, re);
    AddModel(cent, re, obj);
    const uint32_t flags = at<uint32_t>(cent, 0x10);
    if ((flags & 0x100000) && !(flags & 0x400)) at<uint32_t>(re, 0x04) = 0x10;
    AddRefEntityToScene(re);
}

// a script mover (flag 0x40), drawn without a DObj too when its +0xac is 0xffffff; lit by CG_SetLightingOrigin unless
// so
void CG_ScriptMover(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (slot != 0) at<uint32_t>(slot, 0) = obj;
    if (at<uint32_t>(cent, 0xAC) != 0xFFFFFF && obj == 0) return;
    const uint32_t re = ModelRefEntity(cent);
    at<uint32_t>(re, 0x04) = 0x40;
    at<uint32_t>(re, 0x00) = 1;
    at<uint32_t>(re, 0x58) = cent;
    at<uint32_t>(re, 0x54) = obj;
    if (at<uint32_t>(cent, 0xAC) != 0xFFFFFF) CG_SetLightingOrigin(cent, re);
    AddRefEntityToScene(re);
}

// a mover (flag 0x40), drawn without a DObj too when its +0xac is 0xffffff
void CG_Mover(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (at<uint32_t>(cent, 0xAC) != 0xFFFFFF && obj == 0) return;
    const uint32_t re = ModelRefEntity(cent);
    if (slot != 0) at<uint32_t>(slot, 0) = re + 0x14;
    at<uint32_t>(re, 0x04) = 0x40;
    AddModel(cent, re, obj);
    AddRefEntityToScene(re);
}

// a missile: its weapon (+3; one past bg_lastWeaponIndex 0x0095f4d4 is made 0) gives the refEntity's flags (weapon
// info 0x00975fa8 + weapon * 0xc4, +0xb4) | 0x40
void CG_Missile(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    if (int32_t(at<uint8_t>(cent, 0x03)) > title_global<int32_t>(0x0095F4D4)) at<uint8_t>(cent, 0x03) = 0;
    const uint32_t weapon = 0x00975FA8 + at<uint8_t>(cent, 0x03) * 0xC4;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj == 0) return;
    const uint32_t re = CG_GetEntityRefEntity(cent) + 0x80;
    CopyVec3(re + 0x3C, cent + 0x60);
    CopyVec3(re + 0x48, cent + 0x60);
    at<uint32_t>(re, 0x04) = at<uint32_t>(weapon, 0xB4) | 0x40;
    if (slot != 0) at<uint32_t>(slot, 0) = re + 0x14;
    EntityAxis(cent, re);
    AddModel(cent, re, obj);
    AddRefEntityToScene(re);
}

// a mounted gun: lit from above its origin
void CG_MG42(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj == 0) return;
    const uint32_t re = CG_GetEntityRefEntity(cent) + 0x80;
    CopyVec3(re + 0x3C, cent + 0x60);
    const float z = at<float>(re, 0x44) + g(0x0083EEAC);
    CopyVec3(re + 0x48, cent + 0x60);
    at<uint32_t>(re, 0x08) = at<uint32_t>(re, 0x3C);
    at<uint32_t>(re, 0x0C) = at<uint32_t>(re, 0x40);
    at<float>(re, 0x10) = z;
    at<uint32_t>(re, 0x04) = 0x80;
    if (slot != 0) at<uint32_t>(slot, 0) = re + 0x14;
    EntityAxis(cent, re);
    AddModel(cent, re, obj);
    AddRefEntityToScene(re);
}

// any other model entity, lit by CG_SetLightingOrigin
void CG_General(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj == 0) return;
    const uint32_t re = ModelRefEntity(cent);
    if (slot != 0) at<uint32_t>(slot, 0) = re + 0x14;
    AddModel(cent, re, obj);
    CG_SetLightingOrigin(cent, re);
    AddRefEntityToScene(re);
}

// an actor: lit from above its origin, flag 0x20 too with entity flag 0x100; then its weapon's flash sound
void CG_Actor(uint32_t cent, uint32_t slot) {
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj == 0) return;
    const uint32_t re = ModelRefEntity(cent);
    if (slot != 0) at<uint32_t>(slot, 0) = re + 0x14;
    RaisedLightingOrigin(cent, re);
    AddModel(cent, re, obj);
    if (at<uint32_t>(cent, 0x10) & 0x100) at<uint32_t>(re, 0x04) |= 0x20;
    AddRefEntityToScene(re);
    CallReg(&X86Context::esi, cent, 0x00288510, {});  // CG_UpdateFlashSound
}

// an item (+6, below 0x88; item info 0x0096bd10 + item * 0x34): registered on first sight (0x00949a98 + item * 8
// still 0) instead of drawn; the refEntity's +0x38 is 1 for an item of kind 1 (+0x24), else 0
void CG_Item(uint32_t cent) {
    if (at<uint16_t>(cent, 0x06) >= 0x88) Call(kError, {0x00839A20, at<uint16_t>(cent, 0x06)});
    if (int8_t(at<uint8_t>(cent, 0x10)) < 0) return;
    const uint32_t item = at<uint16_t>(cent, 0x06);
    const uint32_t info = 0x0096BD10 + item * 0x34;
    if (title_global<uint8_t>(0x00949A98 + item * 8) == 0) {
        Call(0x00285D50, {at<uint16_t>(cent, 0x06)});  // CG_RegisterItemVisuals
        return;
    }
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj == 0) return;
    const uint32_t re = CG_GetEntityRefEntity(cent) + 0x80;
    at<float>(re, 0x38) = 0.0f;
    const bool kind1 = at<int32_t>(info, 0x24) == 1;
    CallEax(kAnglesToAxis, cent + 0x70, {re + 0x14});
    if (kind1) at<uint32_t>(re, 0x38) = title_global<uint32_t>(0x0083EB20);  // 1.0
    CopyVec3(re + 0x3C, cent + 0x60);
    CopyVec3(re + 0x48, cent + 0x60);
    AddModel(cent, re, obj);
    AddRefEntityToScene(re);
}

// a portal surface (type 5; reached only from CG_AddCEntity, which jumps to it): origin +0x60, the origin seen through
// it +0x80 (as the lighting origin), facing its byte direction +4 (bytedirs 0x008d52d8, 162 of them; another value
// faces nowhere): axis[1] the negated perpendicular of that, axis[2] their cross product; refEntity type 0x0b
void CG_Portal(uint32_t cent) {
    const uint32_t re = CG_GetEntityRefEntity(cent) + 0x80;
    CopyVec3(re + 0x3C, cent + 0x60);
    CopyVec3(re + 0x48, cent + 0x80);
    const uint32_t a0 = re + 0x14, a1 = re + 0x20;
    const int32_t dir = at<uint8_t>(cent, 4);
    if (dir >= 0 && dir < 0xA2) {
        CopyVec3(a0, 0x008D52D8 + uint32_t(dir) * 12);
    } else {
        for (uint32_t i = 0; i < 3; i++) at<float>(a0, i * 4) = 0.0f;
    }
    CallRegs(0x0029A230, {{&X86Context::eax, a0}, {&X86Context::esi, a1}}, {});  // PerpendicularVector(eax, esi)
    for (uint32_t i = 0; i < 3; i++) at<float>(a1, i * 4) = 0.0f - at<float>(a1, i * 4);
    const auto cross = [&](uint32_t i, uint32_t j) {
        const float p = at<float>(a1, i * 4) * at<float>(a0, j * 4);
        const float q = at<float>(a1, j * 4) * at<float>(a0, i * 4);
        return p - q;
    };
    at<float>(re, 0x2C) = cross(2, 1);
    at<float>(re, 0x30) = cross(0, 2);
    at<float>(re, 0x34) = cross(1, 0);
    at<uint32_t>(re, 0x00) = 0x0B;
    AddRefEntityToScene(re);
}

// Q3's CG_AddCEntity: the cent added by its type (+0): 0 general, 2 item, 3 missile, 4 mover, 5 portal, 7 script
// mover, 10 mounted gun, 11 and 13 actor, 14 and 15 vehicle; others below 16 nothing, 16 and up an error
void CG_AddCEntity(uint32_t cent) {
    const uint32_t type = at<uint8_t>(cent, 0);
    switch (type) {
        case 0: Call(0x00285190, {cent}); break;  // CG_General
        case 2: CallReg(&X86Context::edi, cent, 0x00285E70, {}); break;  // CG_Item
        case 3: Call(0x00284FA0, {cent}); break;  // CG_Missile
        case 4: Call(0x00284EC0, {cent}); break;  // CG_Mover
        case 5: CG_Portal(cent); break;
        case 7: Call(0x00284DB0, {cent}); break;  // CG_ScriptMover
        case 10: Call(0x002850A0, {cent}); break;  // CG_MG42
        case 11:
        case 13: Call(0x00289170, {cent}); break;  // CG_Actor
        case 14:
        case 15: Call(0x00284BF0, {cent}); break;  // CG_Vehicle
        case 1:
        case 6:
        case 8:
        case 9:
        case 12: break;
        default: Call(kError, {0x008399C4, type}); break;
    }
}

// Q3's CG_AddPacketEntities: the frame counter 0x0093fc28 (never 0), the three auto-rotate axes (yaw 360 degrees
// every 4096, 2048 and 1024 ms: angles 0x00972af8, 0x00972b28, 0x00972b58, each followed by its axis), then the
// player's cent and every entity whose render record was used this frame (+0xfc is 0x00985414), lerped and added
// (types below 0x11)
void CG_AddPacketEntities() {
    uint32_t& frame = title_global<uint32_t>(0x0093FC28);
    frame = frame + 1;
    if (frame == 0) frame = 1;
    const uint32_t now = title_global<uint32_t>(kTime);
    title_global<float>(0x00972AFC) = float(int32_t((now & 0xFFF) * 0x168)) / g(0x0083F244);
    title_global<float>(0x00972B2C) = float(int32_t((now & 0x7FF) * 0x168)) / g(0x0083EB7C);
    const float yaw3 = float(int32_t((now & 0x3FF) * 0x168)) / g(0x0083EFF8);
    title_global<float>(0x009730A0) = 0.0f;
    title_global<float>(0x00972AF8) = 0.0f;
    title_global<float>(0x00972B00) = 0.0f;
    title_global<float>(0x00972B28) = 0.0f;
    title_global<float>(0x00972B30) = 0.0f;
    title_global<float>(0x00972B58) = 0.0f;
    title_global<float>(0x00972B5C) = yaw3;
    title_global<float>(0x00972B60) = 0.0f;
    for (uint32_t angles = 0x00972AF8; angles <= 0x00972B58; angles += 0x30) {
        GuestArray<float, 3> right({});
        CallRegs(kAngleVectors, {{&X86Context::edi, right.addr()}, {&X86Context::esi, angles + 0x24}},
                 {angles, angles + 0x0C});
        for (uint32_t i = 0; i < 3; i++)
            title_global<float>(angles + 0x18 + i * 4) = 0.0f - at<float>(right.addr(), i * 4);
    }
    const uint32_t player = at<uint32_t>(title_global<uint32_t>(kPredictedPlayer), 4);
    if (at<uint8_t>(player, 0) < 0x11) {
        Call(0x002821E0, {player});  // CG_CalcEntityLerpPositions
        CallEax(0x0028A250, player, {});  // CG_AddCEntity
    }
    const uint32_t first = 0x0097D370;
    const uint32_t end = first + title_global<uint32_t>(0x0097D36C) * 4;
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t cent = title_global<uint32_t>(p);
        if (cent == 0) continue;
        const uint32_t record = at<uint32_t>(cent, 0x250);
        if (record == 0 || at<uint32_t>(record, 0xFC) != title_global<uint32_t>(0x00985414)) continue;
        if (at<uint8_t>(cent, 0) >= 0x11) continue;
        Call(0x002821E0, {cent});
        CallEax(0x0028A250, cent, {});
    }
}

// The entity events: a cent's queue is its sequence (+0xb0) with 4 events (+0xb4) and their parms (+0xb8), one byte
// each; how far it was handled is +0x420 (events) or +0x424 (pre-events). An event entity (type above 0x11) fires its
// type - 0x11 once. Each event is handled with its parm in the cent's +4, which is put back afterwards.

namespace {

// how far to start in the queue: from the handled count, not past the sequence and at most 4 back
int32_t EventStart(uint32_t cent, uint32_t handled) {
    const int32_t sequence = at<int32_t>(cent, 0xB0);
    if (Wrap(uint32_t(sequence) - at<uint32_t>(cent, handled)) < 0) at<int32_t>(cent, handled) = 0;
    if (Wrap(uint32_t(sequence) - at<uint32_t>(cent, handled)) > 4)
        at<int32_t>(cent, handled) = Wrap(uint32_t(sequence) - 4);
    return at<int32_t>(cent, handled);
}

}  // namespace

// Q3's CG_CheckEvents, through CG_EntityEvent (ebx 0, esi the cent, edi the queue position)
void CG_CheckEvents(uint32_t cent, uint32_t edi) {
    const uint8_t type = at<uint8_t>(cent, 0);
    if (type > 0x11) {
        if (at<uint32_t>(cent, 0x420) != 0) return;
        at<uint32_t>(cent, 0x420) = 1;
        CallRegs(kEntityEvent, {{&X86Context::eax, type - 0x11u}, {&X86Context::ecx, cent}, {&X86Context::ebx, 0},
                                {&X86Context::esi, cent}, {&X86Context::edi, edi}}, {});
        return;
    }
    const int32_t sequence = at<int32_t>(cent, 0xB0);
    if (sequence == 0) {
        at<uint32_t>(cent, 0x420) = 0;
        return;
    }
    int32_t i = EventStart(cent, 0x420);
    if (i >= sequence) {
        at<int32_t>(cent, 0x420) = sequence;
        return;
    }
    const uint8_t parm = at<uint8_t>(cent, 4);
    do {
        const uint32_t slot = uint32_t(i) & 3;
        at<uint8_t>(cent, 4) = at<uint8_t>(cent, 0xB8 + slot);
        CallRegs(kEntityEvent, {{&X86Context::eax, at<uint8_t>(cent, 0xB4 + slot)}, {&X86Context::ecx, cent},
                                {&X86Context::ebx, 0}, {&X86Context::esi, cent}, {&X86Context::edi, uint32_t(i)}}, {});
        i = Wrap(uint32_t(i) + 1);
    } while (i != at<int32_t>(cent, 0xB0));
    at<uint8_t>(cent, 4) = parm;
    at<int32_t>(cent, 0x420) = at<int32_t>(cent, 0xB0);
}

// the same before the snapshot is taken in, through CG_EntityPreEvent (ebx: the caller's, its low byte the saved
// parm in the loop)
void CG_CheckEntityPreEvents(uint32_t cent, uint32_t ebx, uint32_t edi) {
    const uint8_t type = at<uint8_t>(cent, 0);
    if (type > 0x11) {
        if (at<uint32_t>(cent, 0x424) != 0) return;
        at<uint32_t>(cent, 0x424) = 1;
        CallRegs(kEntityPreEvent, {{&X86Context::eax, type - 0x11u}, {&X86Context::ecx, cent}, {&X86Context::ebx, ebx},
                                   {&X86Context::esi, cent}, {&X86Context::edi, edi}}, {});
        return;
    }
    const int32_t sequence = at<int32_t>(cent, 0xB0);
    if (sequence == 0) {
        at<uint32_t>(cent, 0x424) = 0;
        return;
    }
    int32_t i = EventStart(cent, 0x424);
    if (i >= sequence) {
        at<int32_t>(cent, 0x424) = sequence;
        return;
    }
    const uint8_t parm = at<uint8_t>(cent, 4);
    const uint32_t loop_ebx = (ebx & 0xFFFFFF00u) | parm;
    do {
        const uint32_t slot = uint32_t(i) & 3;
        at<uint8_t>(cent, 4) = at<uint8_t>(cent, 0xB8 + slot);
        CallRegs(kEntityPreEvent, {{&X86Context::eax, at<uint8_t>(cent, 0xB4 + slot)}, {&X86Context::ecx, cent},
                                   {&X86Context::ebx, loop_ebx}, {&X86Context::esi, cent},
                                   {&X86Context::edi, uint32_t(i)}}, {});
        i = Wrap(uint32_t(i) + 1);
    } while (i != at<int32_t>(cent, 0xB0));
    at<int32_t>(cent, 0x424) = at<int32_t>(cent, 0xB0);
    at<uint8_t>(cent, 4) = parm;
}

// Q3's CG_CheckPlayerstateEvents: the new player state's events (ps: sequence, 4 events, 4 parms) that the old one
// (ops) had not, handled on the player's cent (ebx 1) and counted (0x00972ae4); a teleport (flag 4 changed) forgets
// the old ones
void CG_CheckPlayerstateEvents(uint32_t flags, uint32_t old_flags, uint32_t ops, uint32_t ps) {
    int32_t old_sequence = 0;
    int32_t old_events[4] = {0, 0, 0, 0};
    if (!((flags ^ old_flags) & 4)) {
        old_sequence = at<int32_t>(ops, 0);
        for (uint32_t k = 0; k < 4; k++) old_events[k] = at<int32_t>(ops, 4 + k * 4);
    }
    const uint32_t cent = at<uint32_t>(title_global<uint32_t>(kPredictedPlayer), 4);
    uint32_t i = at<uint32_t>(ps, 0) - 4;
    if (i == at<uint32_t>(ps, 0)) return;
    do {
        const uint32_t k = i & 3;
        const bool fire = Wrap(i - uint32_t(old_sequence)) >= 0 ||
                          (Wrap(uint32_t(old_sequence) - i) < 4 && at<int32_t>(ps, 4 + k * 4) != old_events[k]);
        if (fire) {
            at<uint8_t>(cent, 4) = at<uint8_t>(ps, 0x14 + k * 4);
            CallRegs(kEntityEvent, {{&X86Context::eax, at<uint32_t>(ps, 4 + k * 4)}, {&X86Context::ecx, cent},
                                    {&X86Context::ebx, 1}, {&X86Context::esi, i}, {&X86Context::edi, ps},
                                    {&X86Context::ebp, cent}}, {});
            title_global<int32_t>(0x00972AE4) = title_global<int32_t>(0x00972AE4) + 1;
        }
        i = i + 1;
    } while (i != at<uint32_t>(ps, 0));
}

// a tracer local entity (le): a streak from its trajectory's position (+0x10) now along its direction (+0x28),
// length 0x0083ed04 and width 0x00830f60 for kind 0x20 (+0xa), else the cvars 0x0094ca78 and 0x0094bb78 (nothing
// when either is below 0x0083f02c)
void CG_AddTracerLocalEntity(uint32_t le) {
    float length, width;
    if (at<uint16_t>(le, 0x0A) == 0x20) {
        length = g(0x0083ED04);
        width = g(0x00830F60);
    } else {
        length = g(0x0094CA78);
        width = g(0x0094BB78);
        const float least = g(0x0083F02C);
        if (least > length || least > width) return;
    }
    GuestArray<float, 12> v({});  // start +0, direction +0x10, end +0x20
    EvaluateTrajectory(title_global<int32_t>(kTime), le + 0x10, v.addr());
    CallRegs(0x002975C0, {{&X86Context::esi, le + 0x28}, {&X86Context::edi, v.addr() + 0x10}}, {});  // VectorNormalize2
    for (uint32_t i = 0; i < 3; i++) {
        const float d = at<float>(v.addr(), 0x10 + i * 4) * length;
        at<float>(v.addr(), 0x20 + i * 4) = d + at<float>(v.addr(), i * 4);
    }
    // CG_Tracer(edx start, ecx end, width)
    CallRegs(0x0027D850,
             {{&X86Context::eax, Bits(width)}, {&X86Context::ecx, v.addr() + 0x20}, {&X86Context::edx, v.addr()}},
             {Bits(width)});
}

// Q3's CG_AddLocalEntities: each active local entity (the list at 0x0095f748) that has ended (+0xc) goes back on the
// free list (0x0094c9d8); the others are added by kind (+8): 0 a model (refEntity +0x3c), 1 culled by distance, 2 a
// tracer
void CG_AddLocalEntities() {
    title_global<float>(0x00972F70) = 0.0f;
    constexpr uint32_t kActive = 0x0095F748;
    uint32_t le = title_global<uint32_t>(kActive);
    if (le == kActive) return;
    uint32_t next;
    do {
        next = at<uint32_t>(le, 0);
        if (title_global<int32_t>(kTime) >= at<int32_t>(le, 0x0C)) {
            if (next == 0) Call(kError, {0x00839910});
            at<uint32_t>(at<uint32_t>(le, 0), 4) = at<uint32_t>(le, 4);
            at<uint32_t>(at<uint32_t>(le, 4), 0) = at<uint32_t>(le, 0);
            at<uint32_t>(le, 4) = title_global<uint32_t>(0x0094C9D8);
            title_global<uint32_t>(0x0094C9D8) = le;
        } else {
            const int32_t kind = at<int16_t>(le, 8);
            switch (kind) {
                case 0: AddRefEntityToScene(le + 0x3C); break;
                case 1: CallRegs(0x00279530, {{&X86Context::edi, le}, {&X86Context::eax, 0}}, {}); break;
                case 2: CallEax(0x0027EF60, le, {}); break;  // CG_AddTracerLocalEntity
                default: Call(kError, {0x00839900, uint32_t(kind)}); break;
            }
        }
        le = next;
    } while (next != kActive);
}

// the local entities (0x973a90, 20 of 0x9c bytes) zeroed and chained on the free list (0x94c9d8, the link at +4); the
// active list (0x95f748) empty
void CG_InitLocalEntities() {
    for (uint32_t i = 0; i < 0x30C; i++) title_global<uint32_t>(0x00973A90 + i * 4) = 0;
    title_global<uint32_t>(0x0095F74C) = 0x0095F748;
    title_global<uint32_t>(0x0095F748) = 0x0095F748;
    title_global<uint32_t>(0x0094C9D8) = 0x00973A90;
    for (uint32_t link = 0x00973A94; link < 0x00974628; link += 0x9C) title_global<uint32_t>(link) = link + 0x98;
}

// a local entity taken off the active list (its links +0, +4) and put on the free list; one that is not active is an
// error
void CG_FreeLocalEntity(uint32_t le) {
    if (at<uint32_t>(le, 0) == 0) Call(kError, {0x00839910});  // "CG_FreeLocalEntity: not active"
    at<uint32_t>(at<uint32_t>(le, 0), 4) = at<uint32_t>(le, 4);
    at<uint32_t>(at<uint32_t>(le, 4), 0) = at<uint32_t>(le, 0);
    at<uint32_t>(le, 4) = title_global<uint32_t>(0x0094C9D8);
    title_global<uint32_t>(0x0094C9D8) = le;
}

// a local entity that disappears once the view comes nearer than its distance (+0x34) to its origin (+0x78): freed
// then, else its refEntity (+0x3c) is added to the scene
void CG_AddNearCulledLocalEntity(uint32_t le) {
    const double dz = X87(double(at<float>(le, 0x80)) - double(g(0x00972BB8)));
    const double dy = X87(double(at<float>(le, 0x7C)) - double(g(0x00972BB4)));
    const double dx = X87(double(at<float>(le, 0x78)) - double(g(0x00972BB0)));
    double d = X87(dz * dz);
    d = X87(d + X87(dy * dy));
    d = X87(d + X87(dx * dx));
    const double dist = X87(std::sqrt(d));
    const double cull = double(at<float>(le, 0x34));
    if (cull > dist) {  // jbe takes equal and unordered
        CG_FreeLocalEntity(le);
    } else {
        AddRefEntityToScene(le + 0x3C);
    }
}

// a zeroed local entity linked in at the active list's tail (0x95f74c); with none free, the one at the list's head
// (the oldest) is freed for it
uint32_t CG_AllocLocalEntity() {
    uint32_t le = title_global<uint32_t>(0x0094C9D8);
    if (le == 0) {
        const uint32_t oldest = title_global<uint32_t>(0x0095F748);
        if (at<uint32_t>(oldest, 0) == 0) {
            Call(kError, {0x00839910});
            le = title_global<uint32_t>(0x0094C9D8);
        }
        at<uint32_t>(at<uint32_t>(oldest, 0), 4) = at<uint32_t>(oldest, 4);
        at<uint32_t>(at<uint32_t>(oldest, 4), 0) = at<uint32_t>(oldest, 0);
        at<uint32_t>(oldest, 4) = le;
        le = oldest;
    }
    title_global<uint32_t>(0x0094C9D8) = at<uint32_t>(le, 4);
    for (uint32_t i = 0; i < 0x27; i++) at<uint32_t>(le, i * 4) = 0;
    at<uint32_t>(le, 4) = title_global<uint32_t>(0x0095F74C);
    at<uint32_t>(le, 0) = 0x0095F748;
    at<uint32_t>(title_global<uint32_t>(0x0095F74C), 0) = le;
    title_global<uint32_t>(0x0095F74C) = le;
    return le;
}

// Q3's CG_BuildSolidList: the snapshot's entities (0x97d370, count 0x97d36c) that collide - a model (+0xac) other
// than 0, not type 2, not the 0xffffff model with flag 2 - at most 0x400 of them into cg_solidEntities (0x974810,
// count 0x94af98), as their handles (+0x224)
void CG_BuildSolidList() {
    const uint32_t end = 0x0097D370 + title_global<uint32_t>(0x0097D36C) * 4;
    int32_t n = 0;
    title_global<int32_t>(0x0094AF98) = 0;
    if (end == 0x0097D370) return;
    for (uint32_t p = 0x0097D370; p != end; p += 4) {
        const uint32_t es = title_global<uint32_t>(p);
        if (es == 0) continue;
        const uint32_t model = at<uint32_t>(es, 0xAC);
        if (model == 0x00FFFFFF && (at<uint8_t>(es, 0x10) & 2)) continue;
        if (at<uint8_t>(es, 0) == 2 || model == 0 || n >= 0x400) continue;
        title_global<uint32_t>(0x00974810 + uint32_t(n) * 4) = at<uint32_t>(es, 0x224);
        n++;
    }
    title_global<int32_t>(0x0094AF98) = n;
}

// the server commands up to the latest one (cgs.serverCommandSequence 0x971a94 counts them) run in turn
void CG_ExecuteNewServerCommands(int32_t latest) {
    while (title_global<int32_t>(0x00971A94) < latest) {
        const uint32_t sequence = title_global<uint32_t>(0x00971A94) + 1;
        title_global<uint32_t>(0x00971A94) = sequence;
        if (CallEax(0x002D59F0, sequence, {}) != 0) Call(0x00287AB0, {});  // trap_GetServerCommand, CG_ServerCommand
    }
}

// a DObj's skeleton (+0x20), made when it has none: a hunk block of its bones' size (64 bytes each, +0x2f, and a
// header) is allocated first and handed to DObj_CreateSkeleton
void CG_DObjEnsureSkeleton(uint32_t obj) {
    if (at<uint32_t>(obj, 0x20) != 0) return;
    const uint32_t size = uint32_t(at<uint8_t>(obj, 0x2F)) * 64 + 0x30;
    const uint32_t block = Call(0x00042C20, {size, 0x0083534C, 0x00835354, 0x21C});
    Call(0x00240C00, {obj, block});
}

// the tag's matrix of a DObj drawn in the view model's space: the tag's bone matrix times the gun's axis and origin
// (0x972fe4.., origin 0x972fd8) into out; 0 when the DObj has no such tag
uint32_t CG_DObjGetTagMatrix(uint32_t tag, uint32_t obj, uint32_t out) {
    const int32_t bone = int32_t(CallRegs(0x0023AEA0, {{&X86Context::eax, obj}, {&X86Context::esi, tag}}, {}));
    if (bone < 0) return 0;
    CG_DObjEnsureSkeleton(obj);
    uint32_t bones = at<uint32_t>(obj, 0x20);
    if (bones != 0) bones = uint32_t(at<uint8_t>(obj, 0x60)) * 64 + bones + 0x30;
    GuestArray<float, 12> axis({});
    for (uint32_t i = 0; i < 9; i++) at<float>(axis.addr(), i * 4) = g(0x00972FE4 + i * 4);
    for (uint32_t i = 0; i < 3; i++) at<float>(axis.addr(), 0x24 + i * 4) = g(0x00972FD8 + i * 4);
    CallRegs(0x00295060, {{&X86Context::eax, axis.addr()}, {&X86Context::ecx, uint32_t(bone) * 64 + bones},
                          {&X86Context::edx, out}}, {});
    return 1;
}

// an item's models (cg_items 0x949a98, 8 bytes each: registered, world model) registered once; a weapon's (type +0x24
// 1) weapon too
void CG_RegisterItemVisuals(int32_t item_num) {
    const uint32_t info = 0x00949A98 + uint32_t(item_num) * 8;
    if (at<uint8_t>(info, 0) != 0) return;
    const uint32_t item = uint32_t(item_num) * 0x34 + 0x0096BD10;  // bg_itemlist
    at<uint32_t>(info, 0) = 0;
    at<uint32_t>(info, 4) = CallReg(&X86Context::edx, at<uint32_t>(item, 0x14), 0x0023EC30, {});  // R_RegisterModel
    if (at<uint32_t>(item, 0x24) == 1) Call(0x002832B0, {at<uint32_t>(item, 0x28)});              // CG_RegisterWeapon
    at<uint8_t>(info, 0) = 1;
}

// an effect transform: the quaternion and origin blocks (16 bytes each) and the scale
uint32_t FxTransform_Init(uint32_t out, uint32_t quat, uint32_t origin, uint32_t scale) {
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(quat, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = at<uint32_t>(origin, i * 4);
    at<uint32_t>(out, 0x20) = scale;
    return out;
}

namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address), so that the calls made
// meanwhile run as deep as the game's own (some keep pointers into their stack)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// the player's cent of a snapshot's player state (its client handle +0x8c), 0 when the handle is stale or out of range
uint32_t SnapshotPlayerCent(uint32_t snap) {
    const uint32_t handle = at<uint32_t>(snap, 0x8C);
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(kEntities + 4 + uint32_t(index) * 8)) return 0;
    return title_global<uint32_t>(kEntities + uint32_t(index) * 8);
}

// cg.frameInterpolation (0x972530): how far cg.time is from the current snapshot to the next, 0 when they are at the
// same server time or cg.time is before the current one
void SetFrameInterpolation(uint32_t snap, uint32_t next) {
    const int32_t span = Wrap(at<uint32_t>(next, 4) - at<uint32_t>(snap, 4));
    if (span == 0) {
        title_global<float>(kFrameInterpolation) = 0.0f;
        return;
    }
    const float f = float(Wrap(title_global<uint32_t>(kTime) - at<uint32_t>(snap, 4))) / float(span);
    title_global<float>(kFrameInterpolation) = f;
    if (0.0f > f) title_global<float>(kFrameInterpolation) = 0.0f;
}

// the frame of a game function that aligns its stack (push ebp; mov ebp, esp; and esp, ~15; sub esp, locals; then
// pushes): the pushed registers written where the game has them, esp at the frame's bottom for the calls made from
// it (and ebp at the pushed ebp), all as it was again at the end. at(off) is the game's esp + off.
struct AlignedFrame {
    uint32_t entry, ebp, x;
    AlignedFrame(uint32_t locals, std::initializer_list<uint32_t> pushes) : entry(t_ctx->esp), ebp(t_ctx->ebp) {
        kernel::W32(entry - 4, ebp);
        t_ctx->ebp = entry - 4;
        x = ((entry - 4) & ~15u) - locals;
        for (uint32_t v : pushes) {
            x -= 4;
            kernel::W32(x, v);
        }
        t_ctx->esp = x;
    }
    ~AlignedFrame() {
        t_ctx->esp = entry;
        t_ctx->ebp = ebp;
    }
    uint32_t at(uint32_t off) const { return x + off; }
};

// CallRegs with the game's own return address on the stack instead of the host's marker: the box traces copy 16-byte
// blocks of their stack, the return address among them, into the caller's vectors' fourth lanes
uint32_t CallRegsFrom(uint32_t ret, uint32_t fn, std::initializer_list<RegArg> regs,
                      std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[8] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    const uint32_t result = c.eax;
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3];
    c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6], c.esp = saved[7];
    return result;
}

// a square root through the game's C library (__CIsqrt, 0x33acf4: its argument and result on the x87 stack), stored as
// a float as the game's code does
float CrtSqrt(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(0x0033ACF4, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// an angle from `from` towards `to` by f the short way round (the difference brought within -180..180 first)
float LerpAngle(float to, float from, float f) {
    float a = to;
    const float d1 = a - from;
    if (d1 > g(0x0083EB60)) a = a - g(0x0083EBCC);  // 180, 360
    const float d2 = a - from;
    if (g(0x0083EBD0) > d2) a = a + g(0x0083EBCC);  // -180
    a = a - from;
    a = a * f;
    return a + from;
}

// a float field between two snapshots by f
float LerpField(uint32_t next, uint32_t snap, uint32_t off, float f) {
    float v = at<float>(next, off) - at<float>(snap, off);
    v = v * f;
    return v + at<float>(snap, off);
}

// a solid entity's cent from its handle in cg_solidEntities, 0 when the handle is stale or out of range
uint32_t SolidEntityCent(uint32_t i) {
    const uint32_t handle = title_global<uint32_t>(0x00974810 + i * 4);
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(kEntities + 4 + uint32_t(index) * 8)) return 0;
    return title_global<uint32_t>(kEntities + uint32_t(index) * 8);
}

}  // namespace

// Q3's CG_SetNextSnap: the snapshot after the current one (cg.nextSnap 0x971aac), a new entity frame, the
// interpolation fraction and its server commands; the player state copied into the current snapshot when the player's
// cent has not been seen yet (+0x418) or is flagged 8, the view offsets (0x972ad8..) zeroed then; a weapon named in
// the snapshot (+0xa8, then +0x48) looked up; the solid list rebuilt and each entity's pre-snapshot events run
void CG_SetNextSnap(uint32_t snap) {
    StackDepth frame_depth(12);  // ebx, esi, edi
    title_global<uint32_t>(0x00971AAC) = snap;
    uint32_t& frame = title_global<uint32_t>(0x0093FC28);
    frame = frame + 1;
    if (frame == 0) frame = 1;
    SetFrameInterpolation(title_global<uint32_t>(kSnap), snap);
    {
        StackDepth call(4);
        CG_ExecuteNewServerCommands(at<int32_t>(snap, 0x538));
    }
    const uint32_t cent = SnapshotPlayerCent(snap);
    if (cent != 0 && (at<uint32_t>(cent, 0x418) == 0 || (at<uint8_t>(cent, 0x10) & 0x08))) {
        const uint32_t to = title_global<uint32_t>(kSnap) + 0x10;
        for (uint32_t i = 0; i < 0x148; i++) at<uint32_t>(to, i * 4) = at<uint32_t>(snap, 0x10 + i * 4);
        title_global<float>(0x00972AE0) = 0.0f;
        title_global<float>(0x00972ADC) = 0.0f;
        title_global<float>(0x00972AD8) = 0.0f;
    }
    const uint32_t extra = at<uint32_t>(snap, 0xA8);
    if (extra != 0) {
        const uint32_t name = at<uint32_t>(extra, 0x48);
        if (name != 0 && at<uint8_t>(name, 0) != 0) CallReg(&X86Context::ebx, name, 0x00285E00, {});
    }
    CG_BuildSolidList();
    StackDepth call(4);
    const uint32_t end = 0x0097D370 + title_global<uint32_t>(0x0097D36C) * 4;
    for (uint32_t p = 0x0097D370; p != end; p += 4) {
        const uint32_t es = title_global<uint32_t>(p);
        if (es != 0) CG_CheckEntityPreEvents(es, end, p);
    }
}

// Q3's CG_TransitionSnapshot: the next snapshot becomes the current one; when its player's cent is valid, that and
// every entity of it are marked as seen (+0x418) and the entities' events run, and with 0x94b66c set the player
// state's: a new damage (+0x28 against the old +0x28, with +0x2c/+0x30/+0x34), the ammo check, its events
void CG_TransitionSnapshot() {
    const uint32_t old = title_global<uint32_t>(kSnap);
    const uint32_t snap = title_global<uint32_t>(0x00971AAC);
    title_global<uint32_t>(kSnap) = snap;
    const uint32_t cent = SnapshotPlayerCent(snap);
    if (cent == 0) return;
    StackDepth frame_depth(0x14);  // ecx, esi, ebx, ebp, edi
    at<uint32_t>(cent, 0x418) = 1;
    const uint32_t end = 0x0097D370 + title_global<uint32_t>(0x0097D36C) * 4;
    for (uint32_t p = 0x0097D370; p != end; p += 4) {
        const uint32_t es = title_global<uint32_t>(p);
        if (es == 0) continue;
        at<uint32_t>(es, 0x418) = 1;
        StackDepth call(4);
        CG_CheckEvents(es, p);
    }
    if (title_global<uint32_t>(0x0094B66C) == 0) return;
    const uint32_t current = title_global<uint32_t>(kSnap);
    const uint32_t old_flags = at<uint32_t>(old, 0xD0), flags = at<uint32_t>(current, 0xD0);
    const uint32_t ops = old + 0xD4, ps = current + 0xD4;
    if (at<uint32_t>(ps, 0x28) != at<uint32_t>(ops, 0x28) && at<uint32_t>(ps, 0x34) != 0) {
        CallRegs(0x0027EB80,  // CG_DamageFeedback(eax yaw byte, ecx pitch byte; damage)
                 {{&X86Context::eax, at<uint32_t>(ps, 0x2C)}, {&X86Context::ecx, at<uint32_t>(ps, 0x30)},
                  {&X86Context::ebx, old_flags}, {&X86Context::ebp, flags}, {&X86Context::esi, ops},
                  {&X86Context::edi, ps}},
                 {at<uint32_t>(ps, 0x34)});
    }
    CallRegs(0x002793F0,  // CG_CheckAmmo
             {{&X86Context::ebx, old_flags}, {&X86Context::ebp, flags}, {&X86Context::esi, ops},
              {&X86Context::edi, ps}},
             {});
    StackDepth call(4);
    CG_CheckPlayerstateEvents(flags, old_flags, ops, ps);
}

// Q3's CG_ReadNextSnapshot: the snapshots the client has after the last one read (cg.processedSnapshotNum 0x971a98,
// up to cg.latestSnapshotNum 0x971a9c; a warning when more than 1000 behind), each read into the snapshot buffer
// the current one is not in (0x971ab0 or 0x971ff0) until one is valid; with one and a current snapshot whose +0x90 is
// set (and 0x947fa4 clear), that value and cg.time are stored as text in two vmCvars. The snapshot, or 0.
uint32_t CG_ReadNextSnapshot() {
    uint32_t processed = title_global<uint32_t>(0x00971A98);
    int32_t latest = title_global<int32_t>(0x00971A9C);
    if (latest > Wrap(processed + 1000)) {
        Call(0x00277660, {0x00838AC4, uint32_t(latest), processed});  // CG_Printf("WARNING: ... way out of range")
        processed = title_global<uint32_t>(0x00971A98);
        latest = title_global<int32_t>(0x00971A9C);
    }
    if (int32_t(processed) >= latest) return 0;
    StackDepth frame_depth(4);  // esi
    uint32_t dest;
    for (;;) {
        dest = title_global<uint32_t>(kSnap) == 0x00971AB0 ? 0x00971FF0 : 0x00971AB0;
        processed = processed + 1;
        title_global<uint32_t>(0x00971A98) = processed;
        const uint32_t ok =
            CallRegs(0x002AC510, {{&X86Context::ecx, processed}, {&X86Context::edx, dest}}, {});  // trap_GetSnapshot
        if (ok != 0) break;
        processed = title_global<uint32_t>(0x00971A98);
        if (int32_t(processed) >= title_global<int32_t>(0x00971A9C)) return 0;
    }
    const uint32_t current = title_global<uint32_t>(kSnap);
    if (current != 0 && title_global<uint32_t>(0x00947FA4) == 0 && at<uint32_t>(current, 0x90) != 0) {
        uint32_t text = Call(0x002A93D0, {0x0082DED4, at<uint32_t>(current, 0x90)});  // va("%i")
        CallEax(0x0029FE40, text, {0x00947F98});                                    // the vmCvar set to it
        text = Call(0x002A93D0, {0x0082DED4, title_global<uint32_t>(kTime)});
        CallEax(0x0029FE40, text, {0x0094C230});
    }
    return dest;
}

// Q3's CG_ProcessSnapshots: the client's latest snapshot number (0x96016c; going back is an error) and time
// (0x960168 into 0x971aa0); the first snapshot read and set up when there is none; then the interpolation fraction,
// the next snapshot read when there is none after the current one (server time going back is an error), and
// transitions while cg.time is past the next one (or before the current one)
void CG_ProcessSnapshots() {
    title_global<uint32_t>(0x00971AA0) = title_global<uint32_t>(0x00960168);
    const int32_t n = title_global<int32_t>(0x0096016C);
    if (n != title_global<int32_t>(0x00971A9C)) {
        if (n < title_global<int32_t>(0x00971A9C)) Call(kError, {0x00838A94});  // "n < cg.latestSnapshotNum"
        title_global<int32_t>(0x00971A9C) = n;
    }
    uint32_t snap = title_global<uint32_t>(kSnap);
    if (snap == 0) {
        {
            StackDepth frame_depth(4);  // esi
            uint32_t first;
            {
                StackDepth call(4);
                first = CG_ReadNextSnapshot();
            }
            CallRegs(0x0027E2F0, {{&X86Context::eax, first}, {&X86Context::esi, first}}, {});  // CG_SetInitialSnapshot
            StackDepth call(4);
            CG_SetNextSnap(first);
        }
        CG_TransitionSnapshot();  // a jump, from the game's caller's depth
        return;
    }
    StackDepth frame_depth(4);  // esi
    SetFrameInterpolation(snap, title_global<uint32_t>(0x00971AAC));
    for (;;) {
        if (title_global<uint32_t>(0x00971AAC) == snap) {
            uint32_t next;
            {
                StackDepth call(4);
                next = CG_ReadNextSnapshot();
            }
            if (next == 0) return;
            if (Wrap(at<uint32_t>(next, 4) - at<uint32_t>(title_global<uint32_t>(kSnap), 4)) < 0)
                Call(kError, {0x00838A64});  // "Server time went backwards"
            StackDepth call(4);
            CG_SetNextSnap(next);
            snap = title_global<uint32_t>(kSnap);
        }
        const uint32_t time = title_global<uint32_t>(kTime);
        if (Wrap(time - at<uint32_t>(snap, 4)) >= 0 &&
            Wrap(time - at<uint32_t>(title_global<uint32_t>(0x00971AAC), 4)) < 0)
            return;
        {
            StackDepth call(4);
            CG_TransitionSnapshot();
        }
        snap = title_global<uint32_t>(kSnap);
    }
}

// Q3's CG_PointContents: the world's contents at the point, with those of every solid brush-model entity (model
// 0xffffff, its clip model +0xdc, placed at +0x60/+0x70) but the one numbered pass, masked
uint32_t CG_PointContents(uint32_t point, int32_t pass, uint32_t mask) {
    StackDepth frame_depth(12);  // ebp, esi, edi
    uint32_t contents = CallRegs(0x002CC480, {{&X86Context::eax, point}, {&X86Context::ecx, 0}}, {});
    StackDepth push_ebx(4);
    for (int32_t i = 0; i < title_global<int32_t>(0x0094AF98); i++) {
        const uint32_t cent = SolidEntityCent(uint32_t(i));
        if (cent == 0 || at<int32_t>(cent, 0x224) == pass || at<uint32_t>(cent, 0xAC) != 0x00FFFFFF) continue;
        const uint32_t model = at<uint32_t>(cent, 0xDC);
        if (model == 0) continue;
        contents |= CallRegs(0x002DB500,  // CM_TransformedPointContents(point; eax origin, edx angles, ebx model)
                             {{&X86Context::eax, cent + 0x60}, {&X86Context::edx, cent + 0x70},
                              {&X86Context::ebx, model}, {&X86Context::ecx, uint32_t(pass)},
                              {&X86Context::esi, uint32_t(i)}, {&X86Context::edi, contents}, {&X86Context::ebp, point}},
                             {point});
    }
    return contents & mask;
}

// Q3's CG_ClipMoveToEntities: the trace tr clipped against every solid entity but skip: brush models (0xffffff) by
// their clip model at their lerped origin and angles, the others as boxes made from their packed size (+0xac:
// half-width, depth + 1, height + 32) that collide with the mask by type (1 0x2000000, 11 0x4000, 13 0x4000000, others
// 1; flag 0x10 a capsule); a nearer or all-solid hit takes the entity's trace (with its number at +0x30), a start
// inside one marks +0x3d; it stops once tr is all solid. The local trace and boxes live in the game's own frame, since
// the box trace leaves some of the local trace as it was.
void CG_ClipMoveToEntities(uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, int32_t skip, uint32_t mask,
                           uint32_t capsule, uint32_t tr) {
    const X86Context& c = *t_ctx;
    const AlignedFrame f(0x94, {c.ebx, c.esi, c.edi});
    const uint32_t local = f.at(0x60), origin = f.at(0x20), angles = f.at(0x30), box_mins = f.at(0x40),
                   box_maxs = f.at(0x50);
    kernel::W32(f.at(0x90), 0);
    kernel::W32(f.at(0x94), 0);
    kernel::W32(f.at(0x18), 0);
    if (title_global<int32_t>(0x0094AF98) <= 0) return;
    int32_t i = 0;
    for (;;) {
        const uint32_t cent = SolidEntityCent(uint32_t(i));
        uint32_t model = 0;
        bool clip = cent != 0 && at<int32_t>(cent, 0x224) != skip;
        if (clip && at<uint32_t>(cent, 0xAC) == 0x00FFFFFF) {
            model = at<uint32_t>(cent, 0xDC);
            const uint32_t time = title_global<uint32_t>(0x00972544);  // cg.physicsTime
            CallRegsFrom(0x002869EC, kEvaluateTrajectory,
                         {{&X86Context::eax, time}, {&X86Context::edi, cent + 0x38}, {&X86Context::ecx, angles},
                          {&X86Context::esi, model}, {&X86Context::ebx, cent}, {&X86Context::edx, uint32_t(i)}},
                         {});
            CallRegsFrom(0x002869FD, kEvaluateTrajectory,
                         {{&X86Context::eax, title_global<uint32_t>(0x00972544)}, {&X86Context::edi, cent + 0x14},
                          {&X86Context::ecx, origin}, {&X86Context::esi, model}, {&X86Context::ebx, cent},
                          {&X86Context::edx, uint32_t(i)}},
                         {});
        } else if (clip) {
            const uint32_t packed = at<uint32_t>(cent, 0xAC);
            const float half = float(int32_t(packed & 0xFF));
            const float neg_half = 0.0f - half;
            kernel::W32(f.at(0x1C), packed);
            at<float>(box_mins, 4) = neg_half;
            at<float>(box_mins, 0) = neg_half;
            at<float>(box_maxs, 4) = half;
            at<float>(box_maxs, 0) = half;
            const float depth = float(int32_t(((packed >> 8) & 0xFF) - 1));
            at<float>(box_mins, 8) = 0.0f - depth;
            at<float>(box_maxs, 8) = float(int32_t(((packed >> 16) & 0xFF) - 0x20));
            const uint32_t type = at<uint8_t>(cent, 0);
            const uint32_t contents = type == 1 ? 0x2000000 : type == 11 ? 0x4000 : type == 13 ? 0x4000000 : 1;
            if (mask & contents) {
                const uint32_t round = (at<uint8_t>(cent, 0x10) & 0x10) ? 1 : 0;
                // CM_TempBoxModel(eax maxs, edx capsule; mins, contents)
                model = CallRegsFrom(0x00286ABE, 0x002CCC50,
                                     {{&X86Context::eax, box_maxs}, {&X86Context::edx, round},
                                      {&X86Context::ebx, cent}, {&X86Context::edi, mask}},
                                     {box_mins, contents});
                for (uint32_t k = 0; k < 3; k++) at<uint32_t>(origin, k * 4) = at<uint32_t>(cent, 0x60 + k * 4);
                for (uint32_t k = 0; k < 3; k++) at<float>(angles, k * 4) = 0.0f;
            } else {
                clip = false;
            }
        }
        if (clip) {
            at<float>(local, 0x20) = g(0x0083EB20);  // 1
            // CM_TransformedBoxTrace(eax origin, ecx maxs; trace, start, end, mins, model, mask, angles, capsule)
            CallRegsFrom(0x00286B50, 0x002E70C0,
                         {{&X86Context::eax, origin}, {&X86Context::ecx, maxs}, {&X86Context::ebx, cent},
                          {&X86Context::esi, model}, {&X86Context::edi, mask}},
                         {local, start, end, mins, model, mask, angles, capsule ? 1u : 0u});
            if (at<uint8_t>(local, 0x3C) != 0 || at<float>(tr, 0x20) > at<float>(local, 0x20)) {
                at<uint32_t>(local, 0x30) = at<uint32_t>(cent, 0x224);
                for (uint32_t k = 0; k < 16; k++) at<uint32_t>(tr, k * 4) = at<uint32_t>(local, k * 4);
            } else if (at<uint8_t>(local, 0x3D) != 0) {
                at<uint8_t>(tr, 0x3D) = 1;
            }
            if (at<uint8_t>(tr, 0x3C) != 0) return;
            i = kernel::R32(f.at(0x18));
        }
        i = i + 1;
        kernel::W32(f.at(0x18), uint32_t(i));
        if (i >= title_global<int32_t>(0x0094AF98)) return;
    }
}

// the world trace from start to end with the box, its entity the player's when it hits (fraction not 1), then the
// solid entities clipped in (capsule as given) into result; ebx and edi are what the game holds in them, ret and
// ret2 the game's return addresses of its two calls
void TraceFrom(uint32_t result, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t skip,
               uint32_t mask, uint32_t capsule, uint32_t ebx, uint32_t edi, uint32_t ret,
               uint32_t ret2) {
    const X86Context& c = *t_ctx;
    const AlignedFrame f(0x44, {c.ebx, c.esi, c.edi});
    const uint32_t trace = f.at(0x10);
    at<uint32_t>(trace, 0x30) = 0;
    at<uint32_t>(trace, 0x34) = 0;
    CallRegsFrom(ret, 0x002E5030,  // CM_BoxTrace(ecx maxs; trace, start, end, mins, model 0, mask, capsule 0)
                 {{&X86Context::eax, 0}, {&X86Context::ecx, maxs}, {&X86Context::ebx, ebx}, {&X86Context::esi, mask},
                  {&X86Context::edi, edi}},
                 {trace, start, end, mins, 0, mask, 0});
    uint32_t entity = 0;
    if (!(double(at<float>(trace, 0x20)) == title_global<double>(0x0083EB10)))  // 1.0, a double
        entity = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F534), 8), 0x224);
    at<uint32_t>(trace, 0x30) = entity;
    CallRegsFrom(ret2, 0x00286950,  // CG_ClipMoveToEntities
                 {{&X86Context::ebx, ebx}, {&X86Context::esi, mask}, {&X86Context::edi, edi}},
                 {start, mins, maxs, end, skip, mask, capsule, trace});
    for (uint32_t k = 0; k < 16; k++) at<uint32_t>(result, k * 4) = at<uint32_t>(trace, k * 4);
}

// Q3's CG_Trace: the world and the solid entities, entity boxes as capsules
void CG_Trace(uint32_t result, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t skip,
              uint32_t mask) {
    TraceFrom(result, start, mins, maxs, end, skip, mask, 1, end, mins, 0x00286C97, 0x00286CE0);
}

// CG_Trace with the entity boxes square (the mask and end come in registers)
void CG_TracePoint(uint32_t mask, uint32_t end, uint32_t result, uint32_t start, uint32_t mins, uint32_t maxs,
                   uint32_t skip) {
    TraceFrom(result, start, mins, maxs, end, skip, mask, 0, maxs, end, 0x00286D37, 0x00286D7F);
}

// an item picked up (ecx): cg.itemPickup (0x972ecc) and its times (0x972ed0, blend 0x972ed4) at cg.time; for a weapon
// (type +0x24 1, unless 0x947fa4 is set) the time and the weapon's tag (+0x28) as text into two vmCvars
void CG_ItemPickup(int32_t item_num) {
    const uint32_t item = uint32_t(item_num) * 0x34 + 0x0096BD10;  // bg_itemlist
    title_global<int32_t>(0x00972ECC) = item_num;
    const uint32_t time = title_global<uint32_t>(kTime);
    const uint32_t tag = at<uint32_t>(item, 0x28);
    title_global<uint32_t>(0x00972ED0) = time;
    title_global<uint32_t>(0x00972ED4) = time;
    if (at<uint32_t>(item, 0x24) != 1 || title_global<uint32_t>(0x00947FA4) != 0) return;
    StackDepth frame_depth(8);  // esi, ebx; the arguments below stay pushed until the end
    uint32_t text;
    {
        text = Call(0x002A93D0, {0x0082DED4, time});  // va("%i")
        StackDepth args(8);
        // Cvar_Set2(the vmCvar's cvar name, text, force), then Cvar_Update(ebx vmCvar)
        Call(0x0029C030, {title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(0x0094C230) * 0x2C), text, 1});
        StackDepth args2(12);
        CallReg(&X86Context::ebx, 0x0094C230, 0x00296EC0, {});
        text = Call(0x002A93D0, {0x0082DED4, tag});
        StackDepth args3(8);
        Call(0x0029C030, {title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(0x00947F98) * 0x2C), text, 1});
    }
    CallReg(&X86Context::ebx, 0x00947F98, 0x00296EC0, {});
}

// where an entity's eyes are (into out): the player's from the snapshot (origin +0x10, plus the view height +0xbc,
// leaned by +0x5c); another's at its DObj's tag (named by tag, its hash kept at 0x98ebd4 once made) when it has one,
// else its origin (+0x20) raised by the stance height (prone 0x929b6c, crouched 0x9354b4, standing 0x9341c4) when
// its client info (+0x23c) is set. Always 1; a stale handle leaves out as it was.
uint32_t CG_GetEntityEyePosition(uint32_t out, uint32_t handle, uint32_t tag_name) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame_depth(0x48);  // locals, esi
    const uint32_t snap = title_global<uint32_t>(kSnap);
    if (handle == at<uint32_t>(snap, 0x8C)) {
        at<uint32_t>(out, 0) = at<uint32_t>(snap, 0x10);
        at<uint32_t>(out, 4) = at<uint32_t>(title_global<uint32_t>(kSnap), 0x14);
        const float z = at<float>(title_global<uint32_t>(kSnap), 0x18);
        at<float>(out, 8) = z;
        at<float>(out, 8) = at<float>(title_global<uint32_t>(kSnap), 0xBC) + z;
        t_ctx->xmm[1].f[0] = at<float>(title_global<uint32_t>(kSnap), 0x5C);  // the lean
        CallReg(&X86Context::esi, out, 0x002D9CC0, {title_global<uint32_t>(0x00972BF4), 0x41800000, 0x41A00000});
        return 1;
    }
    StackDepth push_ebx(4);
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540 || (handle >> 12) != title_global<uint32_t>(kEntities + 4 + uint32_t(index) * 8)) return 1;
    const uint32_t cent = title_global<uint32_t>(kEntities + uint32_t(index) * 8);
    if (cent == 0) return 1;
    if (!(title_global<uint8_t>(0x0098EBD8) & 1)) {
        const uint32_t made = title_global<uint32_t>(0x0098EBD8) | 1;
        title_global<uint32_t>(0x0098EBD8) = made;
        title_global<uint32_t>(0x0098EBD4) = CallRegs(  // Com_HashKey(edx name)
            0x00292FE0, {{&X86Context::eax, made}, {&X86Context::ecx, handle >> 12}, {&X86Context::edx, tag_name}}, {});
    }
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    if (obj != 0) {
        const int32_t bone = int32_t(CallRegs(
            0x0023AEA0, {{&X86Context::eax, obj}, {&X86Context::esi, title_global<uint32_t>(0x0098EBD4)}}, {}));
        if (bone >= 0) {
            const uint32_t matrix = entry - 0x40;  // the game's local
            Call(0x002E3780, {cent, uint32_t(bone), matrix});  // the bone's world matrix
            for (uint32_t k = 0; k < 3; k++) at<uint32_t>(out, k * 4) = at<uint32_t>(matrix, 0x30 + k * 4);  // origin
            return 1;
        }
    }
    at<uint32_t>(out, 0) = at<uint32_t>(cent, 0x20);
    at<uint32_t>(out, 4) = at<uint32_t>(cent, 0x24);
    const float z = at<float>(cent, 0x28);
    kernel::W32(entry - 0x44, Bits(z));
    at<float>(out, 8) = z;
    const uint32_t info = CallEax(0x00013860, entry + 4, {});  // the cent of the handle in the argument
    if (at<uint32_t>(info, 0x23C) == 0) return 1;
    const uint32_t flags = at<uint32_t>(cent, 0x10);
    const uint32_t height = (flags & 0x40) ? 0x00929B6C : (flags & 0x20) ? 0x009354B4 : 0x009341C4;
    at<float>(out, 8) = float(title_global<int32_t>(height)) + z;
    return 1;
}

// the whiz of a bullet passing the view: the view's nearest point on the line from start to end (at least 64 along it
// and no more than 64 past its end), within 140 of the view, plays "WhizBySound" at the shooter (its handle the
// argument)
void CG_BulletWhizBy(uint32_t end, uint32_t start) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame_depth(0x10);
    const float dz = at<float>(end, 8) - at<float>(start, 8);
    const float dy = at<float>(end, 4) - at<float>(start, 4);
    const float dx = at<float>(end, 0) - at<float>(start, 0);
    float sq = dz * dz;
    const float yy = dy * dy;
    sq = sq + yy;
    const float xx = dx * dx;
    sq = sq + xx;
    const float length = CrtSqrt(double(sq));
    float nx = 0.0f, ny = 0.0f, nz = 0.0f;
    if (!(double(length) == double(g(0x0083EAFC)))) {  // 0; a NaN length divides too
        const float inv = g(0x0083EB20) / length;
        nx = inv * dx;
        ny = inv * dy;
        nz = inv * dz;
    }
    const float view_x = g(0x00972BB0);
    float vy = g(0x00972BB4) - at<float>(start, 4);
    float along = nz * dz;
    const float along_y = ny * dy;
    along = along + along_y;
    const float along_x = nx * dx;
    along = along + along_x;
    float t = g(0x00972BB8) - at<float>(start, 8);
    float vx = view_x - at<float>(start, 0);
    t = t * nz;
    vy = vy * ny;
    vx = vx * nx;
    t = t + vy;
    t = t + vx;
    if (g(0x00830C1C) > t) return;  // 64
    const float past = t - g(0x0083F1F4);  // -64
    if (past > along) return;
    float ez = t * nz;
    ez = ez + at<float>(start, 8);
    ez = ez - g(0x00972BB8);
    float dist = ez * ez;
    float ey = t * ny;
    ey = ey + at<float>(start, 4);
    ey = ey - g(0x00972BB4);
    float ex = t * nx;
    ex = ex + at<float>(start, 0);
    const float eyy = ey * ey;
    dist = dist + eyy;
    ex = ex - view_x;
    const float exx = ex * ex;
    dist = dist + exx;
    if (double(CrtSqrt(double(dist))) > double(g(0x0083EDCC))) return;  // 140
    uint32_t shooter;
    {
        StackDepth args(0x10);  // the sound's arguments are pushed first
        shooter = CallEax(0x00013860, entry + 4, {});  // the cent of the handle in the argument
    }
    CallReg(&X86Context::ecx, shooter, 0x002A6990, {0x00838720, 0, 0xFFFFFFFF, 0});  // CG_PlaySoundAlias
}

// a tracer local entity (type 2) for a shot from start (ecx) to end (eax): it starts a random 0..32 ms from now at
// start, minus the time it takes to cover the distance from the end pulled back by cg_tracerLength (0x94ca78) at
// cg_tracerSpeed (0x94a330) units a second, and moves along the shot at that speed; weapons of kind 3 or 4 (def
// +0xa8) get flag 0x20. The argument slot keeps the last distance, as the game leaves it.
void CG_SpawnTracer(uint32_t end, uint32_t start, uint32_t weapon) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame_depth(0x30);  // locals, ebx, esi, edi
    const float sx = at<float>(start, 0), sy = at<float>(start, 4), sz = at<float>(start, 8);
    const float ex = at<float>(end, 0), ey = at<float>(end, 4), ez = at<float>(end, 8);
    float dz = ez - sz;
    float dx = ex - sx;
    float dy = ey - sy;
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + weapon * 4);
    float sq = dz * dz;
    const float yy = dy * dy;
    sq = sq + yy;
    const float xx = dx * dx;
    sq = sq + xx;
    at<float>(entry, 4) = sq;
    const float length = CrtSqrt(double(sq));
    at<float>(entry, 4) = length;
    if (!(double(length) == double(g(0x0083EAFC)))) {  // 0
        const float inv = g(0x0083EB20) / length;
        dx = inv * dx;
        dy = inv * dy;
        dz = inv * dz;
    }
    const float back = 0.0f - g(0x0094CA78);
    float px = back * dx;
    px = px + ex;
    px = px - sx;
    float pz = back * dz;
    pz = pz + ez;
    float py = back * dy;
    pz = pz - sz;
    py = py + ey;
    py = py - sy;
    double d = X87(double(pz) * double(pz));
    d = X87(d + X87(double(py) * double(py)));
    d = X87(d + X87(double(px) * double(px)));
    const float dist = CrtSqrt(d);
    at<float>(entry, 4) = dist;
    const uint32_t le = Call(0x002795D0, {});  // CG_AllocLocalEntity
    at<int16_t>(le, 8) = 2;
    const int32_t r = int32_t(Call(0x001EFCC0, {}));  // rand
    double travel = X87(double(dist) * double(g(0x0083EC74)));  // -1000
    const int32_t start_time = Wrap(uint32_t(r % 0x21) + title_global<uint32_t>(kTime));
    travel = X87(travel / double(g(0x0094A330)));
    x87_push(*t_ctx, travel);
    const uint32_t ms = Call(0x001F0BF4, {});  // _ftol
    at<uint32_t>(le, 0x0C) = uint32_t(start_time) - ms;
    if (def != 0 && (at<uint32_t>(def, 0xA8) == 3 || at<uint32_t>(def, 0xA8) == 4)) at<int16_t>(le, 0x0A) = 0x20;
    at<float>(le, 0x1C) = sx;
    at<float>(le, 0x20) = sy;
    at<float>(le, 0x24) = sz;
    at<int32_t>(le, 0x14) = start_time;
    at<uint32_t>(le, 0x10) = 2;
    at<float>(le, 0x28) = g(0x0094A330) * dx;
    at<float>(le, 0x2C) = g(0x0094A330) * dy;
    at<float>(le, 0x30) = g(0x0094A330) * dz;
}

// Q3's CG_InterpolatePlayerState: cg.predictedPlayerState (0x972550) from the next snapshot's player state, with the
// weapon's def (0x972acc); with grab_angles the latest user command's view angles applied (PM_UpdateViewAngles, with
// CG_Trace); then, while the next snapshot is later than the current one, the bob cycle (wrapping at 256), +0x500,
// the origin, velocity, the delta angles (+0x47c..) and, unless grabbed, the view angles (+0xac..) lerped between them
// by how far cg.time is between their server times
void CG_InterpolatePlayerState(uint32_t grab_angles) {
    const uint32_t entry = t_ctx->esp;
    const uint32_t snap = title_global<uint32_t>(kSnap), next = title_global<uint32_t>(0x00971AAC);
    constexpr uint32_t ps = 0x00972550;
    for (uint32_t i = 0; i < 0x148; i++) title_global<uint32_t>(ps + i * 4) = at<uint32_t>(next, 0x10 + i * 4);
    title_global<uint32_t>(0x00972ACC) =
        title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + title_global<uint32_t>(0x009725D0) * 4);
    if (grab_angles != 0) {
        StackDepth frame_depth(0x3C);  // locals, ebx, ebp, esi, edi
        const uint32_t cmd = entry - 0x2C;  // the game's local: left as it was when there is no such command
        CallRegs(0x002AC630, {{&X86Context::eax, title_global<uint32_t>(0x009622AC)}, {&X86Context::edx, cmd}},
                 {});  // trap_GetUserCmd(eax number, edx out)
        CallRegs(0x002E5530,  // PM_UpdateViewAngles(eax ps; cmd, cmd, the trace)
                 {{&X86Context::eax, ps}, {&X86Context::ecx, cmd}, {&X86Context::edx, cmd}, {&X86Context::ebx, snap},
                  {&X86Context::ebp, next}, {&X86Context::esi, grab_angles}, {&X86Context::edi, ps + 0x520}},
                 {cmd, cmd, 0x00286C60});
    }
    const int32_t snap_time = at<int32_t>(snap, 4);
    if (at<int32_t>(next, 4) <= snap_time) return;
    const int32_t span = Wrap(at<uint32_t>(next, 4) - uint32_t(snap_time));
    const int32_t into = Wrap(title_global<uint32_t>(kTime) - uint32_t(snap_time));
    const float f = float(into) / float(span);
    int32_t to_bob = at<int32_t>(next, 0x38);
    if (to_bob < at<int32_t>(snap, 0x38)) to_bob += 0x100;
    const int32_t bob = at<int32_t>(snap, 0x38);
    const float bob_step = float(Wrap(uint32_t(to_bob) - uint32_t(bob))) * f;
    title_global<int32_t>(0x00972578) = Wrap(uint32_t(sse_cvtt(bob_step)) + uint32_t(bob));
    title_global<float>(0x00972A40) = LerpField(next, snap, 0x500, f);
    for (uint32_t k = 0; k < 3; k++) {
        title_global<float>(ps + k * 4) = LerpField(next, snap, 0x10 + k * 4, f);  // origin
        if (grab_angles == 0)
            title_global<float>(0x009725EC + k * 4) =
                LerpAngle(at<float>(next, 0xAC + k * 4), at<float>(snap, 0xAC + k * 4), f);  // view angles
        title_global<float>(0x00972560 + k * 4) = LerpField(next, snap, 0x20 + k * 4, f);  // velocity
        title_global<float>(0x009729BC + k * 4) =
            LerpAngle(at<float>(next, 0x47C + k * 4), at<float>(snap, 0x47C + k * 4), f);
    }
}

// CG_PredictPlayerState: the local player's state (cg.predictedPlayerState 0x972550) run forward from the latest
// snapshot through the user commands not yet acknowledged (Pmove 0x2e5530 on pm 0x9746d0), the error from a moving
// platform decayed (cg_errorDecay 0x94b9c8), then the damage feedback, ammo check and the state's transition
void CG_PredictPlayerState() {
    X86Context& ctx = *t_ctx;
    const AlignedFrame f(0xB4, {ctx.ebx, ctx.esi, ctx.edi});
    constexpr uint32_t kPs = 0x00972550, kGetUserCmd = 0x002AC630, kPmove = 0x002E5530,
                       kInterpolate = 0x00287D60, kAdjustForMover = 0x0027FAC0;
    const auto copy = [](uint32_t to, uint32_t from, uint32_t dwords) {
        for (uint32_t i = 0; i < dwords * 4; i += 4) title_global<uint32_t>(to + i) = title_global<uint32_t>(from + i);
    };
    const auto weapon_def = [] {
        title_global<uint32_t>(0x00972ACC) =
            title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + title_global<uint32_t>(0x009725D0) * 4);
    };
    if (title_global<uint32_t>(0x00972AD0) == 0) {
        title_global<uint32_t>(0x00972AD0) = 1;
        copy(kPs, title_global<uint32_t>(0x00971AA8) + 0x10, 0x148);
        weapon_def();
    }
    if (title_global<uint32_t>(0x0094B66C) != 0) {  // cg_nopredict / synchronous clients: interpolated instead
        Call(kInterpolate, {1});
        return;
    }
    const int32_t pm_type = title_global<int32_t>(0x00972574);
    title_global<uint32_t>(0x00974800) = 0x00286C60;
    title_global<uint32_t>(0x00974804) = 0x00286C60;
    title_global<uint32_t>(0x00974808) = 0x00286C60;
    const uint32_t current = title_global<uint32_t>(0x009622AC);
    const uint32_t latest = f.at(0x94);  // the latest user command
    title_global<uint32_t>(0x009746D0) = kPs;
    title_global<uint32_t>(0x0097480C) = 0x00281FA0;
    title_global<uint32_t>(f.at(0x1C)) = current;
    title_global<uint32_t>(0x0097472C) = Wrap((((pm_type < 4 ? 1u : 0u) - 1u) & 0xFDFF4000u) + 0x0381C011u);
    if (CallRegs(kGetUserCmd, {{&X86Context::eax, current}, {&X86Context::edx, latest}, {&X86Context::ebx, current}},
                 {}) == 0)
        return;
    const uint32_t old_command_time = title_global<uint32_t>(0x00972570);
    title_global<uint32_t>(f.at(0x30)) = old_command_time;
    copy(f.at(0x58), 0x00972614, 0x0F);
    title_global<uint32_t>(f.at(0x20)) = title_global<uint32_t>(kPs);
    title_global<uint32_t>(f.at(0x24)) = title_global<uint32_t>(kPs + 4);
    title_global<uint32_t>(f.at(0x28)) = title_global<uint32_t>(kPs + 8);
    title_global<uint32_t>(f.at(0x2C)) = title_global<uint32_t>(0x00972610);
    copy(kPs, title_global<uint32_t>(0x00971AAC) + 0x10, 0x148);
    title_global<uint32_t>(0x00972544) = at<uint32_t>(title_global<uint32_t>(0x00971AAC), 4);
    {
        const int32_t t = title_global<int32_t>(0x00972574);
        if (t == 1 || t == 5) Call(kInterpolate, {0});
    }
    weapon_def();
    const int32_t fps = title_global<int32_t>(0x00948AE4);  // pmove_fps
    if (fps < 8) {
        Call(0x0029C030, {title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(0x00948AD8) * 0x2C), 0x00839454, 1});
        CallReg(&X86Context::ebx, 0x00948AD8, 0x00296EC0, {});  // Cvar_Update
    } else if (fps > 0x21) {
        CallRegs(0x0029FE40, {{&X86Context::eax, 0x00838CA4}, {&X86Context::ebx, current}}, {0x00948AD8});
    }
    title_global<uint32_t>(0x009747F8) = title_global<uint32_t>(0x0094BE4C);  // pmove_fixed
    title_global<uint32_t>(0x009747FC) = title_global<uint32_t>(0x00948AE4);
    const uint32_t flag = f.at(0x0C);  // "predicted", in a local the error's length is also stored in
    title_global<uint32_t>(flag) = 0;
    int32_t number = Wrap(current - 0x3F);
    if (number > int32_t(current)) return;
    for (; number <= title_global<int32_t>(f.at(0x1C)); number++) {
        const uint32_t n = uint32_t(number);
        const auto regs_call = [&](uint32_t fn, uint32_t eax, std::initializer_list<uint32_t> args) {
            return CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::ebx, n}}, args);
        };
        const int32_t now = title_global<int32_t>(0x009622AC);
        if (number > now)
            CallReg(&X86Context::ebx, n, 0x002938F0, {1, 0x00835374, n, uint32_t(now)});  // a warning
        if (number <= Wrap(title_global<uint32_t>(0x009622AC) - 0x40) || number <= 0) continue;
        copy(0x009746D4, 0x009617AC + (n & 0x3F) * 0x2C, 0x0B);
        if (title_global<uint32_t>(0x009747F8) != 0)
            regs_call(kPmove, title_global<uint32_t>(0x009746D0), {0x009746D4, 0x00974700, 0x00286C60});
        const int32_t server_time = title_global<int32_t>(0x009746D4);
        if (server_time <= title_global<int32_t>(0x00972570)) continue;
        if (server_time > title_global<int32_t>(latest)) continue;
        if (CallRegs(kGetUserCmd, {{&X86Context::eax, n - 1}, {&X86Context::edx, 0x00974700}, {&X86Context::ebx, n}},
                     {}) == 0)
            continue;
        if (title_global<uint32_t>(0x00972570) == title_global<uint32_t>(f.at(0x30))) {
            // the old state adjusted for its mover; the difference is the prediction error
            CallRegs(kAdjustForMover, {{&X86Context::ebx, n}, {&X86Context::esi, f.at(0x40)}},
                     {kPs, title_global<uint32_t>(0x009725B0), title_global<uint32_t>(0x00972544),
                      title_global<uint32_t>(0x00972540), f.at(0x34)});
            const double dx = X87(double(title_global<float>(f.at(0x20))) - double(title_global<float>(f.at(0x40))));
            float yaw = title_global<float>(f.at(0x38));
            yaw = yaw * g(0x0083EBD8);
            title_global<float>(f.at(0x10)) = float(dx);
            const uint32_t delta = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
            const double dy = X87(double(title_global<float>(f.at(0x24))) - double(title_global<float>(f.at(0x44))));
            title_global<uint32_t>(0x009725A8) = title_global<uint32_t>(0x009725A8) + delta;
            title_global<float>(f.at(0x14)) = float(dy);
            const double dz = X87(double(title_global<float>(f.at(0x28))) - double(title_global<float>(f.at(0x48))));
            title_global<float>(f.at(0x18)) = float(dz);
            const float ex = title_global<float>(f.at(0x10)), ey = title_global<float>(f.at(0x14)),
                        ez = title_global<float>(f.at(0x18));
            double sum = X87(double(ez) * double(ez));
            const double yy = X87(double(ey) * double(ey));
            sum = X87(sum + yy);
            const double xx = X87(double(ex) * double(ex));
            sum = X87(sum + xx);
            const float length = CrtSqrt(sum);
            title_global<float>(flag) = length;
            if (double(length) > double(g(0x0083EBF8))) {
                float sx = 0.0f, sy = 0.0f, sz = 0.0f;
                if (title_global<uint32_t>(0x0094B9CC) != 0) {
                    const float decay = g(0x0094B9C8);
                    const float since = float(Wrap(title_global<uint32_t>(kTime) - title_global<uint32_t>(0x00972AD4)));
                    float k = decay - since;
                    k = k / decay;
                    if (0.0f > k) k = 0.0f;
                    sx = title_global<float>(0x00972AD8) * k;
                    sy = title_global<float>(0x00972ADC) * k;
                    sz = title_global<float>(0x00972AE0) * k;
                }
                sx = sx + ex;
                sy = sy + ey;
                sz = sz + ez;
                title_global<float>(0x00972AD8) = sx;
                title_global<float>(0x00972ADC) = sy;
                title_global<float>(0x00972AE0) = sz;
                title_global<uint32_t>(0x00972AD4) = title_global<uint32_t>(0x00972540);
            }
        }
        int32_t t = title_global<int32_t>(0x009746D4);
        if (title_global<uint32_t>(0x009747F8) != 0) {  // rounded up to a whole frame of pmove_fps
            const int32_t step = title_global<int32_t>(0x00948AE4);
            t = Wrap(uint32_t(t) + uint32_t(step) - 1) / step;
            t = Wrap(uint32_t(t) * uint32_t(step));
            title_global<int32_t>(0x009746D4) = t;
        }
        if (title_global<uint32_t>(0x0094A974) != 0) {
            title_global<uint8_t>(0x009746D9) &= 0xC0;
            title_global<uint32_t>(0x009746DC) = title_global<uint32_t>(0x00974708);
            title_global<uint32_t>(0x009746E4) = title_global<uint32_t>(0x00974710);
            const uint32_t command_time = title_global<uint32_t>(0x00972570);
            title_global<uint8_t>(0x009746D8) = 0;
            title_global<uint8_t>(0x009746E8) = 0;
            title_global<uint8_t>(0x009746E9) = 0;
            title_global<uint8_t>(0x009746EA) = 0;
            title_global<uint32_t>(0x009746E0) = title_global<uint32_t>(0x0097470C);
            if (Wrap(uint32_t(t) - command_time) > 1) title_global<uint32_t>(0x009746D4) = command_time + 1;
        }
        regs_call(kPmove, title_global<uint32_t>(0x009746D0), {0x009746D4, 0x00974700, 0x00286C60});
        title_global<uint32_t>(flag) = 1;
    }
    if (title_global<uint32_t>(flag) == 0) return;
    CallReg(&X86Context::esi, kPs, kAdjustForMover,
            {kPs, title_global<uint32_t>(0x009725B0), title_global<uint32_t>(0x00972544), title_global<uint32_t>(kTime),
             f.at(0x34)});
    const uint32_t ps_0x610 = title_global<uint32_t>(0x00972610);
    if (title_global<uint32_t>(0x0097263C) != title_global<uint32_t>(f.at(0x80)) &&
        title_global<uint32_t>(0x00972648) != 0)
        CallRegs(0x0027EB80, {{&X86Context::eax, title_global<uint32_t>(0x00972640)},
                              {&X86Context::ecx, title_global<uint32_t>(0x00972644)}, {&X86Context::esi, ps_0x610}},
                 {title_global<uint32_t>(0x00972648)});  // CG_DamageFeedback
    CallReg(&X86Context::esi, ps_0x610, 0x002793F0, {});  // CG_CheckAmmo
    CallRegs(0x0028A440, {{&X86Context::eax, ps_0x610}, {&X86Context::ecx, f.at(0x58)},
                          {&X86Context::edx, title_global<uint32_t>(f.at(0x2C))}, {&X86Context::esi, ps_0x610},
                          {&X86Context::edi, 0x00972614}},
             {});
    weapon_def();
}

namespace {
// a kick value between two of the weapon's numbers (cg.weapon +lo and +lo+4), by the game's rand: lo + (hi - lo) *
// (rand * 1/32767)
float KickRandom(uint32_t lo) {
    const float r = float(int32_t(Call(0x001EFCC0, {})));  // rand
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    float range = at<float>(weapon, lo + 4) - at<float>(weapon, lo);
    const float scaled = r * g(0x0083EBE0);
    range = range * scaled;
    return range + at<float>(weapon, lo);
}
}  // namespace

// CG_KickWeapon: the view kick of a shot. Its pitch and yaw drawn from the weapon's (0x00972acc) aimed ranges (+0x79c,
// +0x7a4) when the aim fraction (0x009725d8) is exactly 1, from the hip ranges (+0x7e4, +0x7ec) otherwise; the kick
// angles (0x00972f88 = -pitch, +4 yaw, +8 yaw * 0x0083eb28); then the gun's own kick, aimed (+0x77c, +0x784) when the
// fraction is above 0, else hip (+0x7c4, +0x7cc), added to 0x00972fc0 / +4
void CG_KickWeapon() {
    const float fraction = title_global<float>(0x009725D8);
    float pitch, yaw;
    if (fraction == g(0x0083EB20)) {
        pitch = KickRandom(0x79C);
        yaw = KickRandom(0x7A4);
    } else {
        pitch = KickRandom(0x7E4);
        yaw = KickRandom(0x7EC);
    }
    const float roll = yaw * g(0x0083EB28);
    title_global<float>(0x00972F8C) = yaw;
    title_global<float>(0x00972F88) = 0.0f - pitch;
    title_global<float>(0x00972F90) = roll;
    float gun_pitch, gun_yaw;
    if (fraction > 0.0f) {
        gun_pitch = KickRandom(0x77C);
        gun_yaw = KickRandom(0x784);
    } else {
        gun_pitch = KickRandom(0x7C4);
        gun_yaw = KickRandom(0x7CC);
    }
    title_global<float>(0x00972FC0) = title_global<float>(0x00972FC0) + gun_pitch;
    title_global<float>(0x00972FC4) = title_global<float>(0x00972FC4) + gun_yaw;
}

// CG_SetViewHandsModel: every client (1 .. 0x0095f4d4) whose hands model name (0x009760d4, 0xc4 bytes apart) is not
// name gets it set (0x283120, CG_SetClientHandsModel)
void CG_SetViewHandsModel(uint32_t name) {
    uint32_t model = 0x009760D4;
    for (int32_t client = 1; client <= title_global<int32_t>(0x0095F4D4); client++, model += 0xC4) {
        uint32_t i = 0;
        while (at<uint8_t>(model, i) == at<uint8_t>(name, i) && at<uint8_t>(model, i) != 0) i++;
        if (at<uint8_t>(model, i) != at<uint8_t>(name, i)) Call(0x00283120, {uint32_t(client), name});
    }
}

// CG_CalcLinkedViewOrigin: with the player linked (cg.predictedPlayerState pm_flags 0x00972610 & 0x6000) to a live
// entity (handle 0x009729b8) and 0x009729b4 set, the view origin (0x00972bf0) is that entity's trajectory now (its
// +0x38) moved by its +0x90/+0x94, and the third person origin (0x00972bb0) its "tag_player" bone's origin, z less the
// view height (0x009725fc). A model without the bone stops the game (__break); the game then reads its unwritten
// frame, so that path is not followed here past the break
void CG_CalcLinkedViewOrigin(uint32_t entry_esp) {
    if ((title_global<uint32_t>(0x00972610) & 0x6000) == 0) return;
    const uint32_t handle = title_global<uint32_t>(0x009729B8);
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x540) return;
    if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + slot * 8)) return;
    if (title_global<uint32_t>(0x0097A968 + slot * 8) == 0) return;
    if (title_global<uint32_t>(0x009729B4) == 0) return;
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry_esp - 0x40;  // the game's 0x40-byte frame: the bone's matrix
    ctx.esp = frame - 4;
    uint32_t cent = CallEax(0x00013860, 0x009729B8, {});
    EvaluateTrajectory(title_global<int32_t>(kTime), cent + 0x38, 0x00972BF0);
    cent = CallEax(0x00013860, 0x009729B8, {});
    if ((title_global<uint8_t>(0x0098EBE0) & 1) == 0) {
        title_global<uint32_t>(0x0098EBE0) |= 1;
        title_global<uint32_t>(0x0098EBDC) = CallReg(&X86Context::edx, 0x00838A54, 0x00292FE0, {});
    }
    const uint32_t obj = at<uint32_t>(cent, 0x22C);
    int32_t bone = -1;
    if (obj != 0)
        bone = int32_t(CallRegs(0x0023AEA0, {{&X86Context::eax, obj}, {&X86Context::esi, title_global<uint32_t>(0x0098EBDC)}}, {}));
    if (bone >= 0)
        Call(0x002E3780, {cent, uint32_t(bone), frame});
    else
        Call(0x002938F0, {1, 0x00838A04});
    const float x = title_global<float>(0x00972BF0) + at<float>(cent, 0x90);
    const float y = title_global<float>(0x00972BF4) + at<float>(cent, 0x94);
    title_global<float>(0x00972BF4) = y;
    title_global<uint32_t>(0x00972BB0) = at<uint32_t>(frame, 0x30);
    title_global<float>(0x00972BF0) = x;
    title_global<uint32_t>(0x00972BB4) = at<uint32_t>(frame, 0x34);
    title_global<float>(0x00972BB8) = at<float>(frame, 0x38) - title_global<float>(0x009725FC);
    ctx.esp = entry_esp;
}

// CG_DamageFeedback: the view's reaction to the player being hit. The kick (damage * 0x0094b938 clamped to
// 0x0083ece8 .. 0x0094a4f0) is stored in the game's own argument slot. Damage from no direction (yaw and pitch 255)
// pitches the view by -kick; else the direction (the bytes as angles, sines and cosines by 0x110f0) is dotted with the
// view axis (0x00972bc0 / 0x00972bcc) for roll (0x00972f84) and pitch (0x00972f80), and the oldest of the 8 damage
// indicators (0x00972f00, 0xc bytes, by time) gets the snapshot time, 0x0094bffc and the yaw with a little rand. Then
// the blend's end time (cg.time + 500), its snapshot time, and the screen blood effect: two 0x20-byte records in the
// game's frame holding script references, played (0x29b1f0) when 0x0095f5c4 is set, with the slot's value as scale
void CG_DamageFeedback(uint32_t yaw, uint32_t pitch, uint32_t entry_esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t f = entry_esp - 0x58;  // the game's frame
    const uint32_t slot = entry_esp + 4;   // its argument slot, reused
    const float damage = float(at<int32_t>(slot, 0));
    float kick = damage * title_global<float>(0x0094B938);
    at<float>(f, 0x14) = damage;
    at<float>(slot, 0) = kick;
    if (g(0x0083ECE8) > kick) {
        kick = g(0x0083ECE8);
        at<float>(slot, 0) = kick;
    } else if (kick > title_global<float>(0x0094A4F0)) {
        kick = title_global<float>(0x0094A4F0);
        at<float>(slot, 0) = kick;
    }
    ctx.esp = f - 0x0C;  // after the game's three pushes
    if (yaw == 0xFF && pitch == 0xFF) {
        title_global<float>(0x00972F84) = 0.0f;
        title_global<float>(0x00972F80) = 0.0f - kick;
    } else {
        const float full = g(0x0083EB8C), turn = g(0x0083EBCC);
        float pitch_angle = float(int32_t(pitch)) / full;
        pitch_angle = pitch_angle * turn;
        at<float>(f, 0) = pitch_angle;
        float yaw_angle = float(int32_t(yaw)) / full;
        yaw_angle = yaw_angle * turn;
        at<float>(f, 0x10) = yaw_angle;
        CallRegs(0x000110F0, {{&X86Context::eax, f + 8}, {&X86Context::ecx, f + 4}},
                 {Bits(yaw_angle * g(0x0083EDD8))});
        CallRegs(0x000110F0, {{&X86Context::eax, f + 0x0C}, {&X86Context::ecx, f}},
                 {Bits(at<float>(f, 0) * g(0x0083EDD8))});
        const float pc = at<float>(f, 0);
        const float a = pc * at<float>(f, 8);
        const float b = pc * at<float>(f, 4);
        const float dir0 = 0.0f - b;
        const float dir1 = 0.0f - a;
        const float neg = 0.0f - at<float>(f, 0x0C);
        const float dir2 = 0.0f - neg;
        float roll = title_global<float>(0x00972BD4) * dir2;
        const float r1 = title_global<float>(0x00972BD0) * dir1;
        roll = roll + r1;
        const float r0 = title_global<float>(0x00972BCC) * dir0;
        roll = roll + r0;
        roll = roll * at<float>(slot, 0);
        title_global<float>(0x00972F84) = roll;
        float front = title_global<float>(0x00972BC8) * dir2;
        const float f1 = title_global<float>(0x00972BC4) * dir1;
        front = front + f1;
        const float f0 = title_global<float>(0x00972BC0) * dir0;
        front = front + f0;
        front = front * at<float>(slot, 0);
        title_global<float>(0x00972F80) = 0.0f - front;
        uint32_t oldest = 0;
        for (uint32_t k = 1; k < 8; k++)
            if (title_global<int32_t>(0x00972F00 + k * 0x0C) < title_global<int32_t>(0x00972F00 + oldest * 0x0C)) oldest = k;
        const uint32_t indicator = 0x00972F00 + oldest * 0x0C;
        title_global<uint32_t>(indicator) = at<uint32_t>(title_global<uint32_t>(kSnap), 4);
        title_global<uint32_t>(indicator + 4) = title_global<uint32_t>(0x0094BFFC);
        float r = float(int32_t(Call(0x001EFCC0, {})));  // rand
        r = r / g(0x0083EBC8);
        r = r - g(0x0083EB24);
        r = r * g(0x0083EB5C);
        r = r + at<float>(f, 0x10);
        r = r * g(0x0083EBD8);
        const uint32_t angle = uint32_t(sse_cvtt(r)) & 0xFFFF;
        title_global<float>(indicator + 8) = float(int32_t(angle)) * g(0x0083EBD4);
    }
    title_global<int32_t>(0x00972F7C) = Wrap(uint32_t(title_global<int32_t>(kTime)) + 0x1F4);
    title_global<uint32_t>(0x00972F60) = at<uint32_t>(title_global<uint32_t>(kSnap), 4);
    const float big = g(0x0083EC44);
    const float alpha_in = damage * g(0x00830670);
    if (big > alpha_in)
        at<float>(slot, 0) = big;
    else {
        at<float>(slot, 0) = g(0x0083EB20);
        if (!(alpha_in > g(0x0083EB20))) at<float>(slot, 0) = alpha_in;
    }
    const float size_in = damage * g(0x0083EB88);
    float size;
    if (g(0x0083F068) > size_in)
        size = g(0x0083F068);
    else
        size = size_in > big ? big : size_in;
    at<float>(f, 0) = size;
    for (uint32_t r = 0; r < 2; r++) CallReg(&X86Context::ecx, f + 0x30 + r * 0x20, 0x0011D5D0, {0});
    const float alpha = at<float>(slot, 0);
    for (uint32_t r = 0; r < 2; r++) {
        const uint32_t rec = f + 0x18 + r * 0x20;
        at<float>(rec, 0x04) = 0.0f;
        at<float>(rec, 0x0C) = 0.0f;
        at<float>(rec, 0x14) = 0.0f;
        at<uint8_t>(rec, 0) = 0;
        at<uint8_t>(rec, 0x1C) = 0;
        at<float>(rec, 0x08) = alpha;
        at<float>(rec, 0x10) = size;
    }
    const uint32_t effect = title_global<uint32_t>(0x0095F5C4);
    if (effect != 0) CallReg(&X86Context::ecx, f + 0x18, 0x0029B1F0, {effect, slot, 0x3F800000});
    for (uint32_t r = 2; r-- > 0;) CallReg(&X86Context::ecx, f + 0x30 + r * 0x20, 0x0011D640, {});
    ctx.esp = entry_esp;
}

}  // namespace decomp

// the record in edx; the answer in eax
DECOMP_FUNC(0001C210) {
    ctx.eax = decomp::RefEntity_Clear(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the cent in esi; the answer in eax
DECOMP_FUNC(002BE200) {
    ctx.eax = decomp::CG_GetEntityRefEntity(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the cent in eax, the refEntity in edi
DECOMP_FUNC(0027BC90) {
    decomp::CG_SetLightingOrigin(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// out in esi; in, the mover, the two times and the angles' change on the stack
DECOMP_FUNC(0027FAC0) {
    using decomp::Arg;
    decomp::CG_AdjustPositionForMover(ctx.esi, Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), int32_t(Arg(ctx, 3)),
                                      Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002821E0) {
    decomp::CG_CalcEntityLerpPositions(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the per-type adds: the cent on the stack, whose slot the game reuses
DECOMP_FUNC(00284BF0) {
    decomp::CG_Vehicle(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00284DB0) {
    decomp::CG_ScriptMover(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00284EC0) {
    decomp::CG_Mover(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00284FA0) {
    decomp::CG_Missile(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002850A0) {
    decomp::CG_MG42(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00285190) {
    decomp::CG_General(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00289170) {
    decomp::CG_Actor(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the cent in edi
DECOMP_FUNC(00285E70) {
    decomp::CG_Item(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the cent in eax
DECOMP_FUNC(0028A250) {
    decomp::CG_AddCEntity(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028A760) {
    decomp::CG_AddPacketEntities();
    decomp::ReturnCdecl(ctx);
}

// the cent in esi (edi is handed on to CG_EntityEvent)
DECOMP_FUNC(0028A510) {
    decomp::CG_CheckEvents(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the cent in esi (ebx and edi are handed on to CG_EntityPreEvent)
DECOMP_FUNC(0028A9E0) {
    decomp::CG_CheckEntityPreEvents(ctx.esi, ctx.ebx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the flags in eax, the old flags in edx, the old player state's events in ecx, the new one's in edi
DECOMP_FUNC(0028A440) {
    decomp::CG_CheckPlayerstateEvents(ctx.eax, ctx.edx, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the local entity in eax
DECOMP_FUNC(0027EF60) {
    decomp::CG_AddTracerLocalEntity(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00282040) {
    decomp::CG_AddLocalEntities();
    decomp::ReturnCdecl(ctx);
}

// the tag's hash in eax, the DObj in ecx; the cent and out on the stack; the answer in eax
DECOMP_FUNC(00284D00) {
    ctx.eax = decomp::CG_DObjGetWorldTagMatrix(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the cent in esi
DECOMP_FUNC(00288510) {
    decomp::CG_UpdateFlashSound(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00275A30) {
    decomp::CG_InitLocalEntities();
    decomp::ReturnCdecl(ctx);
}

// the local entity in edi
DECOMP_FUNC(00279530) {
    decomp::CG_AddNearCulledLocalEntity(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002795D0) {
    ctx.eax = decomp::CG_AllocLocalEntity();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279380) {
    decomp::CG_BuildSolidList();
    decomp::ReturnCdecl(ctx);
}

// the latest sequence in esi
DECOMP_FUNC(002884E0) {
    decomp::CG_ExecuteNewServerCommands(int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

// the DObj in esi
DECOMP_FUNC(0027F860) {
    decomp::CG_DObjEnsureSkeleton(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the tag in eax, the DObj in edi, out on the stack; the answer in eax
DECOMP_FUNC(0027F920) {
    ctx.eax = decomp::CG_DObjGetTagMatrix(ctx.eax, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00285D50) {
    decomp::CG_RegisterItemVisuals(int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// stdcall: out on the stack, the quaternion in edx, the origin in ecx, the scale on the stack; out back in eax
DECOMP_FUNC(0001C360) {
    ctx.eax = decomp::FxTransform_Init(decomp::Arg(ctx, 0), ctx.edx, ctx.ecx, decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
    ctx.esp += 8;
}

// the snapshot in eax
DECOMP_FUNC(0028AAA0) {
    decomp::CG_SetNextSnap(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028ABD0) {
    decomp::CG_TransitionSnapshot();
    decomp::ReturnCdecl(ctx);
}

// the snapshot or 0 in eax
DECOMP_FUNC(0027C4F0) {
    ctx.eax = decomp::CG_ReadNextSnapshot();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028B220) {
    decomp::CG_ProcessSnapshots();
    decomp::ReturnCdecl(ctx);
}

// point, pass entity and mask on the stack; the contents in eax
DECOMP_FUNC(00281FA0) {
    ctx.eax = decomp::CG_PointContents(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// start, mins, maxs, end, skip, mask, capsule and the trace on the stack
DECOMP_FUNC(00286950) {
    decomp::CG_ClipMoveToEntities(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                  int32_t(decomp::Arg(ctx, 4)), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6),
                                  decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

// result, start, mins, maxs, end, skip and mask on the stack
DECOMP_FUNC(00286C60) {
    decomp::CG_Trace(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                     decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// the mask in eax, the end in ecx; result, start, mins, maxs and skip on the stack
DECOMP_FUNC(00286D00) {
    decomp::CG_TracePoint(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                          decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the item in ecx
DECOMP_FUNC(0027CD20) {
    decomp::CG_ItemPickup(int32_t(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// out in edi; the entity's handle and the tag's name on the stack; 1 in eax
DECOMP_FUNC(002860F0) {
    ctx.eax = decomp::CG_GetEntityEyePosition(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the end in eax, the start in esi; the shooter's handle on the stack
DECOMP_FUNC(00288620) {
    decomp::CG_BulletWhizBy(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the end in eax, the start in ecx; the weapon on the stack
DECOMP_FUNC(0027A000) {
    decomp::CG_SpawnTracer(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// grab_angles on the stack
DECOMP_FUNC(00287D60) {
    decomp::CG_InterpolatePlayerState(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028ACC0) {
    decomp::CG_PredictPlayerState();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002766D0) {
    decomp::CG_KickWeapon();
    decomp::ReturnCdecl(ctx);
}

// the name in ebx
DECOMP_FUNC(00285E00) {
    decomp::CG_SetViewHandsModel(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00286340) {
    decomp::CG_CalcLinkedViewOrigin(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// yaw in eax, pitch in ecx, the damage on the stack (its slot reused by the game)
DECOMP_FUNC(0027EB80) {
    decomp::CG_DamageFeedback(ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
