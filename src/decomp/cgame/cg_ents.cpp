// cgame / cg_ents: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from cg_ents.cpp ----
// The client game's entities: each frame's packet entities placed (their positions and angles lerped, moved with the
// movers they ride) and added to the scene by type, their render records, and the local entities.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
void CG_BuildSolidList();
void CG_ExecuteNewServerCommands(int32_t latest);
void CG_DObjEnsureSkeleton(uint32_t obj);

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
    t_ctx->xmm[0] = X86Xmm{};
    t_ctx->xmm[0].u[0] = title_global<uint32_t>(0x00972530);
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
        t_ctx->xmm[0] = X86Xmm{};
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
}  // namespace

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
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
static void CG_SetLightingOrigin(X86Context& c) {
    Push(c, c.esi);  // 0027BC90 push esi
    c.esi = c.eax;  // 0027BC91 mov esi, eax
    c.eax = R32(c.esi + 0x10u);  // 0027BC93 mov eax, [esi+0x10]
    if (int8_t(((c.eax >> 8) & 0xFF)) >= 0) goto loc_0027BD4D;  // 0027BC98 jns 0x0027BD4D
    CallAt(c, 0x002BE200, 0x0027BCA3);  // 0027BC9E call 0x002BE200
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 0027BCA3 movss xmm0, dword ptr [eax+0x88]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027BCB2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027BD16;  // 0027BCB6 jp 0x0027BD16
    CallAt(c, 0x002BE200, 0x0027BCBD);  // 0027BCB8 call 0x002BE200
    LoadSS(c, 0, R32(c.eax + 0x8Cu));  // 0027BCBD movss xmm0, dword ptr [eax+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027BCCC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027BD16;  // 0027BCD0 jp 0x0027BD16
    CallAt(c, 0x002BE200, 0x0027BCD7);  // 0027BCD2 call 0x002BE200
    LoadSS(c, 0, R32(c.eax + 0x90u));  // 0027BCD7 movss xmm0, dword ptr [eax+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027BCE6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027BD16;  // 0027BCEA jp 0x0027BD16
    CallAt(c, 0x002BE200, 0x0027BCF1);  // 0027BCEC call 0x002BE200
    c.ecx = R32(c.esi + 0x60u);  // 0027BCF1 mov ecx, [esi+0x60]
    W32(c.eax + 0x88u, c.ecx);  // 0027BCF4 mov [eax+0x88], ecx
    CallAt(c, 0x002BE200, 0x0027BCFF);  // 0027BCFA call 0x002BE200
    c.edx = R32(c.esi + 0x64u);  // 0027BCFF mov edx, [esi+0x64]
    W32(c.eax + 0x8Cu, c.edx);  // 0027BD02 mov [eax+0x8C], edx
    CallAt(c, 0x002BE200, 0x0027BD0D);  // 0027BD08 call 0x002BE200
    c.ecx = R32(c.esi + 0x68u);  // 0027BD0D mov ecx, [esi+0x68]
    W32(c.eax + 0x90u, c.ecx);  // 0027BD10 mov [eax+0x90], ecx
loc_0027BD16:
    CallAt(c, 0x002BE200, 0x0027BD1B);  // 0027BD16 call 0x002BE200
    c.edx = R32(c.eax + 0x88u);  // 0027BD1B mov edx, [eax+0x88]
    W32(c.edi + 0x8u, c.edx);  // 0027BD21 mov [edi+0x08], edx
    CallAt(c, 0x002BE200, 0x0027BD29);  // 0027BD24 call 0x002BE200
    c.eax = R32(c.eax + 0x8Cu);  // 0027BD29 mov eax, [eax+0x8C]
    W32(c.edi + 0xCu, c.eax);  // 0027BD2F mov [edi+0x0C], eax
    CallAt(c, 0x002BE200, 0x0027BD37);  // 0027BD32 call 0x002BE200
    c.ecx = R32(c.eax + 0x90u);  // 0027BD37 mov ecx, [eax+0x90]
    c.eax = R32(c.edi + 0x4u);  // 0027BD3D mov eax, [edi+0x04]
    c.eax = c.eax | 0x80u;  // 0027BD40 or eax, 0x80
    W32(c.edi + 0x10u, c.ecx);  // 0027BD45 mov [edi+0x10], ecx
    W32(c.edi + 0x4u, c.eax);  // 0027BD48 mov [edi+0x04], eax
    c.esi = Pop(c);  // 0027BD4B pop esi
    return Ret(c);  // 0027BD4C ret
loc_0027BD4D:
    c.eax = R32(c.esi + 0x250u);  // 0027BD4D mov eax, [esi+0x250]
    if (c.eax != 0) {  // 0027BD55 jz 0x0027BD87
        CallAt(c, 0x002BE200, 0x0027BD5C);  // 0027BD57 call 0x002BE200
        c.xmm[0] = X86Xmm{};  // 0027BD5C xorps xmm0, xmm0
        W32(c.eax + 0x90u, c.xmm[0].u[0]);  // 0027BD5F movss [eax+0x90], xmm0
        CallAt(c, 0x002BE200, 0x0027BD6C);  // 0027BD67 call 0x002BE200
        c.xmm[0] = X86Xmm{};  // 0027BD6C xorps xmm0, xmm0
        W32(c.eax + 0x8Cu, c.xmm[0].u[0]);  // 0027BD6F movss [eax+0x8C], xmm0
        CallAt(c, 0x002BE200, 0x0027BD7C);  // 0027BD77 call 0x002BE200
        c.xmm[0] = X86Xmm{};  // 0027BD7C xorps xmm0, xmm0
        W32(c.eax + 0x88u, c.xmm[0].u[0]);  // 0027BD7F movss [eax+0x88], xmm0
    }
    c.esi = Pop(c);  // 0027BD87 pop esi
    return Ret(c);  // 0027BD88 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027BC90) { decomp::exact::CG_SetLightingOrigin(ctx); }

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

namespace decomp::exact {
static void CG_Mover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00284EC0 sub esp, 0x10
    Push(c, c.ebp);  // 00284EC3 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00284EC4 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 00284EC8 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_00284F93;  // 00284ECD js 0x00284F93
    ua = R32(c.ebp + 0xACu); ub = 0xFFFFFFu;
    c.eax = R32(c.ebp + 0x22Cu);  // 00284EDD mov eax, [ebp+0x22C]
    W32(c.esp + 0x4u, c.eax);  // 00284EE3 mov [esp+0x04], eax
    if (ua != ub) {  // 00284EE7 jz 0x00284EF1
        if (c.eax == 0) goto loc_00284F93;  // 00284EEB jz 0x00284F93
    }
    Push(c, c.ebx);  // 00284EF1 push ebx
    Push(c, c.esi);  // 00284EF2 push esi
    Push(c, c.edi);  // 00284EF3 push edi
    c.esi = c.ebp;  // 00284EF4 mov esi, ebp
    CallAt(c, 0x002BE200, 0x00284EFB);  // 00284EF6 call 0x002BE200
    c.ebx = c.eax;  // 00284EFB mov ebx, eax
    c.eax = R32(c.ebp + 0x60u);  // 00284EFD mov eax, [ebp+0x60]
    c.ebx = c.ebx + 0x80u;  // 00284F00 add ebx, 0x80
    W32(c.ebx + 0x3Cu, c.eax);  // 00284F06 mov [ebx+0x3C], eax
    c.ecx = R32(c.ebp + 0x64u);  // 00284F09 mov ecx, [ebp+0x64]
    W32(c.ebx + 0x40u, c.ecx);  // 00284F0C mov [ebx+0x40], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00284F0F mov edx, [ebp+0x68]
    W32(c.ebx + 0x44u, c.edx);  // 00284F12 mov [ebx+0x44], edx
    c.eax = R32(c.ebp + 0x60u);  // 00284F15 mov eax, [ebp+0x60]
    W32(c.ebx + 0x48u, c.eax);  // 00284F18 mov [ebx+0x48], eax
    c.ecx = R32(c.ebp + 0x64u);  // 00284F1B mov ecx, [ebp+0x64]
    c.eax = c.ebx + 0x14u;  // 00284F1E lea eax, [ebx+0x14]
    Push(c, c.eax);  // 00284F21 push eax
    W32(c.esp + 0x28u, c.eax);  // 00284F22 mov [esp+0x28], eax
    c.esi = c.eax + 0x18u;  // 00284F26 lea esi, [eax+0x18]
    W32(c.ebx + 0x4Cu, c.ecx);  // 00284F29 mov [ebx+0x4C], ecx
    c.edx = R32(c.ebp + 0x68u);  // 00284F2C mov edx, [ebp+0x68]
    c.eax = c.ebp + 0x70u;  // 00284F2F lea eax, [ebp+0x70]
    Push(c, c.eax);  // 00284F32 push eax
    c.edi = c.esp + 0x1Cu;  // 00284F33 lea edi, [esp+0x1C]
    W32(c.ebx + 0x50u, c.edx);  // 00284F37 mov [ebx+0x50], edx
    CallAt(c, 0x002A2AF0, 0x00284F3F);  // 00284F3A call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00284F3F xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 00284F42 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x18u);  // 00284F46 mov ecx, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 00284F4A movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00284F4D subss xmm1, [esp+0x1C]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 00284F53 movss [eax+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 00284F58 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00284F5B subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00284F61 subss xmm0, [esp+0x24]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 00284F67 movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00284F6C movss [eax+0x14], xmm0
    Push(c, 0xFFFFFFFFu);  // 00284F71 push 0xFFFFFFFF
    c.esi = c.ebx;  // 00284F73 mov esi, ebx
    W32(c.ebx + 0x4u, 0x40u);  // 00284F75 mov dword ptr [ebx+0x04], 0x40
    W32(c.ebx + 0x54u, c.ecx);  // 00284F7C mov [ebx+0x54], ecx
    W32(c.ebx + 0x58u, c.ebp);  // 00284F7F mov [ebx+0x58], ebp
    W32(c.ebx, 0x1u);  // 00284F82 mov dword ptr [ebx], 0x01
    CallAt(c, 0x00238820, 0x00284F8D);  // 00284F88 call 0x00238820
    c.esp = c.esp + 0xCu;  // 00284F8D add esp, 0x0C
    c.edi = Pop(c);  // 00284F90 pop edi
    c.esi = Pop(c);  // 00284F91 pop esi
    c.ebx = Pop(c);  // 00284F92 pop ebx
loc_00284F93:
    c.ebp = Pop(c);  // 00284F93 pop ebp
    c.esp = c.esp + 0x10u;  // 00284F94 add esp, 0x10
    return Ret(c);  // 00284F97 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00284EC0) { decomp::exact::CG_Mover(ctx); }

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

namespace decomp::exact {
// an actor: lit from above its origin, flag 0x20 too with entity flag 0x100; then its weapon's flash sound
static void CG_Actor(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 00289170 sub esp, 0x10
    Push(c, c.ebp);  // 00289173 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00289174 mov ebp, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 00289178 mov al, byte ptr [ebp+0x10]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_0028926A;  // 0028917D js 0x0028926A
    c.eax = R32(c.ebp + 0x22Cu);  // 00289183 mov eax, [ebp+0x22C]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 0028918B mov [esp+0x04], eax
    if (ua == 0) goto loc_0028926A;  // 0028918F jz 0x0028926A
    Push(c, c.ebx);  // 00289195 push ebx
    Push(c, c.esi);  // 00289196 push esi
    Push(c, c.edi);  // 00289197 push edi
    c.esi = c.ebp;  // 00289198 mov esi, ebp
    CallAt(c, 0x002BE200, 0x0028919F);  // 0028919A call 0x002BE200
    LoadSS(c, 0, R32(c.ebp + 0x68u));  // 0028919F movss xmm0, dword ptr [ebp+0x68]
    LoadSS(c, 1, R32(c.ebp + 0x60u));  // 002891A4 movss xmm1, dword ptr [ebp+0x60]
    LoadSS(c, 2, R32(c.ebp + 0x64u));  // 002891A9 movss xmm2, dword ptr [ebp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);  // 002891AE addss xmm0, [0x0083EEAC]
    c.ebx = c.eax;  // 002891B6 mov ebx, eax
    c.eax = R32(c.ebp + 0x60u);  // 002891B8 mov eax, [ebp+0x60]
    c.ebx = c.ebx + 0x80u;  // 002891BB add ebx, 0x80
    W32(c.ebx + 0x3Cu, c.eax);  // 002891C1 mov [ebx+0x3C], eax
    c.ecx = R32(c.ebp + 0x64u);  // 002891C4 mov ecx, [ebp+0x64]
    W32(c.ebx + 0x40u, c.ecx);  // 002891C7 mov [ebx+0x40], ecx
    c.edx = R32(c.ebp + 0x68u);  // 002891CA mov edx, [ebp+0x68]
    W32(c.ebx + 0x48u, c.eax);  // 002891CD mov [ebx+0x48], eax
    c.eax = c.ebx + 0x14u;  // 002891D0 lea eax, [ebx+0x14]
    Push(c, c.eax);  // 002891D3 push eax
    W32(c.esp + 0x28u, c.eax);  // 002891D4 mov [esp+0x28], eax
    c.esi = c.eax + 0x18u;  // 002891D8 lea esi, [eax+0x18]
    c.eax = c.ebp + 0x70u;  // 002891DB lea eax, [ebp+0x70]
    Push(c, c.eax);  // 002891DE push eax
    c.edi = c.esp + 0x1Cu;  // 002891DF lea edi, [esp+0x1C]
    W32(c.ebx + 0x44u, c.edx);  // 002891E3 mov [ebx+0x44], edx
    W32(c.ebx + 0x8u, c.xmm[1].u[0]);  // 002891E6 movss [ebx+0x08], xmm1
    W32(c.ebx + 0xCu, c.xmm[2].u[0]);  // 002891EB movss [ebx+0x0C], xmm2
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 002891F0 movss [ebx+0x10], xmm0
    W32(c.ebx + 0x4u, 0x80u);  // 002891F5 mov dword ptr [ebx+0x04], 0x80
    W32(c.ebx + 0x4Cu, c.ecx);  // 002891FC mov [ebx+0x4C], ecx
    W32(c.ebx + 0x50u, c.edx);  // 002891FF mov [ebx+0x50], edx
    CallAt(c, 0x002A2AF0, 0x00289207);  // 00289202 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00289207 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 0028920A mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x18u);  // 0028920E mov ecx, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 00289212 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 00289215 subss xmm1, [esp+0x1C]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 0028921B movss [eax+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 00289220 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00289223 subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00289229 subss xmm0, [esp+0x24]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0028922F movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00289234 movss [eax+0x14], xmm0
    W32(c.ebx, 0x1u);  // 00289239 mov dword ptr [ebx], 0x01
    W32(c.ebx + 0x54u, c.ecx);  // 0028923F mov [ebx+0x54], ecx
    W32(c.ebx + 0x58u, c.ebp);  // 00289242 mov [ebx+0x58], ebp
    c.eax = R32(c.ebp + 0x10u);  // 00289245 mov eax, [ebp+0x10]
    c.esp = c.esp + 0x8u;  // 00289248 add esp, 0x08
    if ((((c.eax >> 8) & 0xFF) & 0x1u) != 0) {  // 0028924E jz 0x00289254
        W32(c.ebx + 0x4u, R32(c.ebx + 0x4u) | 0x20u);  // 00289250 or dword ptr [ebx+0x04], 0x20
    }
    Push(c, 0xFFFFFFFFu);  // 00289254 push 0xFFFFFFFF
    c.esi = c.ebx;  // 00289256 mov esi, ebx
    CallAt(c, 0x00238820, 0x0028925D);  // 00289258 call 0x00238820
    c.esp = c.esp + 0x4u;  // 0028925D add esp, 0x04
    c.esi = c.ebp;  // 00289260 mov esi, ebp
    CallAt(c, 0x00288510, 0x00289267);  // 00289262 call 0x00288510
    c.edi = Pop(c);  // 00289267 pop edi
    c.esi = Pop(c);  // 00289268 pop esi
    c.ebx = Pop(c);  // 00289269 pop ebx
loc_0028926A:
    c.ebp = Pop(c);  // 0028926A pop ebp
    c.esp = c.esp + 0x10u;  // 0028926B add esp, 0x10
    return Ret(c);  // 0028926E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00289170) { decomp::exact::CG_Actor(ctx); }

// the cent in edi
DECOMP_FUNC(00285E70) {
    decomp::CG_Item(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the cent in eax
namespace decomp::exact {
// Q3's CG_AddCEntity: the cent added by its type (+0): 0 general, 2 item, 3 missile, 4 mover, 5 portal, 7 script
// mover, 10 mounted gun, 11 and 13 actor, 14 and 15 vehicle; others below 16 nothing, 16 and up an error
static void CG_AddCEntity(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0028A250;
loc_0027BB70:
    Push(c, c.ebx);  // 0027BB70 push ebx
    Push(c, c.esi);  // 0027BB71 push esi
    Push(c, c.edi);  // 0027BB72 push edi
    c.esi = c.eax;  // 0027BB73 mov esi, eax
    CallAt(c, 0x002BE200, 0x0027BB7A);  // 0027BB75 call 0x002BE200
    c.edi = c.eax;  // 0027BB7A mov edi, eax
    c.eax = R32(c.esi + 0x60u);  // 0027BB7C mov eax, [esi+0x60]
    c.edi = c.edi + 0x80u;  // 0027BB7F add edi, 0x80
    W32(c.edi + 0x3Cu, c.eax);  // 0027BB85 mov [edi+0x3C], eax
    c.ecx = R32(c.esi + 0x64u);  // 0027BB88 mov ecx, [esi+0x64]
    W32(c.edi + 0x40u, c.ecx);  // 0027BB8B mov [edi+0x40], ecx
    c.edx = R32(c.esi + 0x68u);  // 0027BB8E mov edx, [esi+0x68]
    W32(c.edi + 0x44u, c.edx);  // 0027BB91 mov [edi+0x44], edx
    c.eax = R32(c.esi + 0x80u);  // 0027BB94 mov eax, [esi+0x80]
    W32(c.edi + 0x48u, c.eax);  // 0027BB9A mov [edi+0x48], eax
    c.ecx = R32(c.esi + 0x84u);  // 0027BB9D mov ecx, [esi+0x84]
    W32(c.edi + 0x4Cu, c.ecx);  // 0027BBA3 mov [edi+0x4C], ecx
    c.edx = R32(c.esi + 0x88u);  // 0027BBA6 mov edx, [esi+0x88]
    W32(c.edi + 0x50u, c.edx);  // 0027BBAC mov [edi+0x50], edx
    c.eax = uint32_t(R8(c.esi + 0x4u));  // 0027BBAF movzx eax, byte ptr [esi+0x04]
    ua = c.eax;
    c.ebx = c.edi + 0x14u;  // 0027BBB5 lea ebx, [edi+0x14]
    if (int32_t(ua) < 0) goto loc_0027BBE3;  // 0027BBB8 jl 0x0027BBE3
    if (int32_t(c.eax) >= int32_t(0xA2u)) goto loc_0027BBE3;  // 0027BBBF jnl 0x0027BBE3
    c.eax = c.eax + c.eax * 2;  // 0027BBC1 lea eax, [eax+eax*2]
    c.eax = c.eax << 2u;  // 0027BBC4 shl eax, 0x02
    c.ecx = R32(c.eax + 0x8D52D8u);  // 0027BBC7 mov ecx, [eax+0x8D52D8]
    W32(c.ebx, c.ecx);  // 0027BBCD mov [ebx], ecx
    c.edx = R32(c.eax + 0x8D52DCu);  // 0027BBCF mov edx, [eax+0x8D52DC]
    W32(c.ebx + 0x4u, c.edx);  // 0027BBD5 mov [ebx+0x04], edx
    c.eax = R32(c.eax + 0x8D52E0u);  // 0027BBD8 mov eax, [eax+0x8D52E0]
    W32(c.ebx + 0x8u, c.eax);  // 0027BBDE mov [ebx+0x08], eax
    goto loc_0027BBF4;  // 0027BBE1 jmp 0x0027BBF4
loc_0027BBE3:
    c.xmm[0] = X86Xmm{};  // 0027BBE3 xorps xmm0, xmm0
    W32(c.ebx, c.xmm[0].u[0]);  // 0027BBE6 movss [ebx], xmm0
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 0027BBEA movss [ebx+0x04], xmm0
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0027BBEF movss [ebx+0x08], xmm0
loc_0027BBF4:
    c.esi = c.edi + 0x20u;  // 0027BBF4 lea esi, [edi+0x20]
    c.eax = c.ebx;  // 0027BBF7 mov eax, ebx
    CallAt(c, 0x0029A230, 0x0027BBFE);  // 0027BBF9 call 0x0029A230
    c.xmm[0] = X86Xmm{};  // 0027BBFE xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0027BC01 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 0027BC04 subss xmm1, [esi]
    W32(c.esi, c.xmm[1].u[0]);  // 0027BC08 movss [esi], xmm1
    c.xmm[1] = c.xmm[0];  // 0027BC0C movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x28u);  // 0027BC0F subss xmm0, [edi+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x24u);  // 0027BC14 subss xmm1, [edi+0x24]
    W32(c.edi + 0x28u, c.xmm[0].u[0]);  // 0027BC19 movss [edi+0x28], xmm0
    W32(c.edi + 0x24u, c.xmm[1].u[0]);  // 0027BC1E movss [edi+0x24], xmm1
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0027BC23 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x4u);  // 0027BC28 mulss xmm0, [ebx+0x04]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 0027BC2D movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x8u);  // 0027BC32 mulss xmm1, [ebx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027BC37 subss xmm0, xmm1
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 0027BC3B movss [edi+0x2C], xmm0
    LoadSS(c, 0, R32(c.esi));  // 0027BC40 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x8u);  // 0027BC44 mulss xmm0, [ebx+0x08]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0027BC49 movss xmm1, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx);  // 0027BC4E mulss xmm1, [ebx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027BC52 subss xmm0, xmm1
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0027BC56 movss [edi+0x30], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0027BC5B movss xmm0, dword ptr [esi+0x04]
    LoadSS(c, 1, R32(c.esi));  // 0027BC60 movss xmm1, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx);  // 0027BC64 mulss xmm0, [ebx]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x4u);  // 0027BC68 mulss xmm1, [ebx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027BC6D subss xmm0, xmm1
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 0027BC71 movss [edi+0x34], xmm0
    Push(c, 0xFFFFFFFFu);  // 0027BC76 push 0xFFFFFFFF
    c.esi = c.edi;  // 0027BC78 mov esi, edi
    W32(c.edi, 0xBu);  // 0027BC7A mov dword ptr [edi], 0x0B
    CallAt(c, 0x00238820, 0x0027BC85);  // 0027BC80 call 0x00238820
    c.esp = c.esp + 0x4u;  // 0027BC85 add esp, 0x04
    c.edi = Pop(c);  // 0027BC88 pop edi
    c.esi = Pop(c);  // 0027BC89 pop esi
    c.ebx = Pop(c);  // 0027BC8A pop ebx
    return Ret(c);  // 0027BC8B ret
loc_0028A250:
    c.ecx = uint32_t(R8(c.eax));  // 0028A250 movzx ecx, byte ptr [eax]
    if (c.ecx > 0xFu) goto loc_0028A2B4;  // 0028A256 jnbe 0x0028A2B4
    switch (R32(c.ecx * 4 + 0x28A2C4u)) {  // 0028A258 jmp [ecx*4+0x28A2C4]
    case 0x28A269u: goto loc_0028A269;
    case 0x28A2C2u: goto loc_0028A2C2;
    case 0x28A27Du: goto loc_0028A27D;
    case 0x28A287u: goto loc_0028A287;
    case 0x28A291u: goto loc_0028A291;
    case 0x28A2AFu: goto loc_0028A2AF;
    case 0x28A29Bu: goto loc_0028A29B;
    case 0x28A25Fu: goto loc_0028A25F;
    case 0x28A273u: goto loc_0028A273;
    case 0x28A2A5u: goto loc_0028A2A5;
    default: return Jump(c, R32(c.ecx * 4 + 0x28A2C4u));
    }
loc_0028A25F:
    Push(c, c.eax);  // 0028A25F push eax
    CallAt(c, 0x002850A0, 0x0028A265);  // 0028A260 call 0x002850A0
    c.esp = c.esp + 0x4u;  // 0028A265 add esp, 0x04
    return Ret(c);  // 0028A268 ret
loc_0028A269:
    Push(c, c.eax);  // 0028A269 push eax
    CallAt(c, 0x00285190, 0x0028A26F);  // 0028A26A call 0x00285190
    c.esp = c.esp + 0x4u;  // 0028A26F add esp, 0x04
    return Ret(c);  // 0028A272 ret
loc_0028A273:
    Push(c, c.eax);  // 0028A273 push eax
    CallAt(c, 0x00289170, 0x0028A279);  // 0028A274 call 0x00289170
    c.esp = c.esp + 0x4u;  // 0028A279 add esp, 0x04
    return Ret(c);  // 0028A27C ret
loc_0028A27D:
    Push(c, c.edi);  // 0028A27D push edi
    c.edi = c.eax;  // 0028A27E mov edi, eax
    CallAt(c, 0x00285E70, 0x0028A285);  // 0028A280 call 0x00285E70
    c.edi = Pop(c);  // 0028A285 pop edi
    return Ret(c);  // 0028A286 ret
loc_0028A287:
    Push(c, c.eax);  // 0028A287 push eax
    CallAt(c, 0x00284FA0, 0x0028A28D);  // 0028A288 call 0x00284FA0
    c.esp = c.esp + 0x4u;  // 0028A28D add esp, 0x04
    return Ret(c);  // 0028A290 ret
loc_0028A291:
    Push(c, c.eax);  // 0028A291 push eax
    CallAt(c, 0x00284EC0, 0x0028A297);  // 0028A292 call 0x00284EC0
    c.esp = c.esp + 0x4u;  // 0028A297 add esp, 0x04
    return Ret(c);  // 0028A29A ret
loc_0028A29B:
    Push(c, c.eax);  // 0028A29B push eax
    CallAt(c, 0x00284DB0, 0x0028A2A1);  // 0028A29C call 0x00284DB0
    c.esp = c.esp + 0x4u;  // 0028A2A1 add esp, 0x04
    return Ret(c);  // 0028A2A4 ret
loc_0028A2A5:
    Push(c, c.eax);  // 0028A2A5 push eax
    CallAt(c, 0x00284BF0, 0x0028A2AB);  // 0028A2A6 call 0x00284BF0
    c.esp = c.esp + 0x4u;  // 0028A2AB add esp, 0x04
    return Ret(c);  // 0028A2AE ret
loc_0028A2AF:
    goto loc_0027BB70;  // 0028A2AF jmp 0x0027BB70
loc_0028A2B4:
    Push(c, c.ecx);  // 0028A2B4 push ecx
    Push(c, 0x8399C4u);  // 0028A2B5 push 0x8399C4
    CallAt(c, 0x00277630, 0x0028A2BF);  // 0028A2BA call 0x00277630
    c.esp = c.esp + 0x8u;  // 0028A2BF add esp, 0x08
loc_0028A2C2:
    return Ret(c);  // 0028A2C2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A250) { decomp::exact::CG_AddCEntity(ctx); }

namespace decomp::exact {
// Q3's CG_AddPacketEntities: the frame counter 0x0093fc28 (never 0), the three auto-rotate axes (yaw 360 degrees
// every 4096, 2048 and 1024 ms: angles 0x00972af8, 0x00972b28, 0x00972b58, each followed by its axis), then the
// player's cent and every entity whose render record was used this frame (+0xfc is 0x00985414), lerped and added
// (types below 0x11)
static void CG_AddPacketEntities(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x93FC28u);  // 0028A760 mov eax, [0x0093FC28]
    c.esp = c.esp - 0xCu;  // 0028A765 sub esp, 0x0C
    c.eax = c.eax + 1u;  // 0028A768 inc eax
    ua = c.eax;
    W32(0x93FC28u, c.eax);  // 0028A769 mov [0x0093FC28], eax
    if (ua == 0) {  // 0028A76E jnz 0x0028A77A
        W32(0x93FC28u, 0x1u);  // 0028A770 mov dword ptr [0x0093FC28], 0x01
    }
    c.eax = R32(0x97253Cu);  // 0028A77A mov eax, [0x0097253C]
    c.xmm[0] = X86Xmm{};  // 0028A77F xorps xmm0, xmm0
    c.ecx = c.eax;  // 0028A782 mov ecx, eax
    c.edx = c.eax;  // 0028A784 mov edx, eax
    c.ecx = c.ecx & 0xFFFu;  // 0028A786 and ecx, 0xFFF
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x168u));  // 0028A78C imul ecx, ecx, 0x168
    c.edx = c.edx & 0x7FFu;  // 0028A792 and edx, 0x7FF
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x168u));  // 0028A798 imul edx, edx, 0x168
    c.eax = c.eax & 0x3FFu;  // 0028A79E and eax, 0x3FF
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x168u));  // 0028A7A3 imul eax, eax, 0x168
    Push(c, c.ebx);  // 0028A7A9 push ebx
    Push(c, c.esi);  // 0028A7AA push esi
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0028A7AB cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83F244u);  // 0028A7AF divss xmm1, [0x0083F244]
    W32(0x972AFCu, c.xmm[1].u[0]);  // 0028A7B7 movss [0x00972AFC], xmm1
    Push(c, c.edi);  // 0028A7BF push edi
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0028A7C0 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83EB7Cu);  // 0028A7C4 divss xmm1, [0x0083EB7C]
    W32(0x972B2Cu, c.xmm[1].u[0]);  // 0028A7CC movss [0x00972B2C], xmm1
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0028A7D4 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83EFF8u);  // 0028A7D8 divss xmm1, [0x0083EFF8]
    Push(c, 0x972B04u);  // 0028A7E0 push 0x972B04
    Push(c, 0x972AF8u);  // 0028A7E5 push 0x972AF8
    c.esi = 0x972B1Cu;  // 0028A7EA mov esi, 0x972B1C
    c.edi = c.esp + 0x14u;  // 0028A7EF lea edi, [esp+0x14]
    W32(0x9730A0u, c.xmm[0].u[0]);  // 0028A7F3 movss [0x009730A0], xmm0
    W32(0x972AF8u, c.xmm[0].u[0]);  // 0028A7FB movss [0x00972AF8], xmm0
    W32(0x972B00u, c.xmm[0].u[0]);  // 0028A803 movss [0x00972B00], xmm0
    W32(0x972B28u, c.xmm[0].u[0]);  // 0028A80B movss [0x00972B28], xmm0
    W32(0x972B30u, c.xmm[0].u[0]);  // 0028A813 movss [0x00972B30], xmm0
    W32(0x972B58u, c.xmm[0].u[0]);  // 0028A81B movss [0x00972B58], xmm0
    W32(0x972B5Cu, c.xmm[1].u[0]);  // 0028A823 movss [0x00972B5C], xmm1
    W32(0x972B60u, c.xmm[0].u[0]);  // 0028A82B movss [0x00972B60], xmm0
    CallAt(c, 0x002A2AF0, 0x0028A838);  // 0028A833 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 0028A838 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0028A83B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 0028A83E subss xmm1, [esp+0x14]
    W32(0x972B10u, c.xmm[1].u[0]);  // 0028A844 movss [0x00972B10], xmm1
    c.xmm[1] = c.xmm[0];  // 0028A84C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 0028A84F subss xmm1, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0028A855 subss xmm0, [esp+0x1C]
    Push(c, 0x972B34u);  // 0028A85B push 0x972B34
    Push(c, 0x972B28u);  // 0028A860 push 0x972B28
    c.esi = 0x972B4Cu;  // 0028A865 mov esi, 0x972B4C
    c.edi = c.esp + 0x1Cu;  // 0028A86A lea edi, [esp+0x1C]
    W32(0x972B14u, c.xmm[1].u[0]);  // 0028A86E movss [0x00972B14], xmm1
    W32(0x972B18u, c.xmm[0].u[0]);  // 0028A876 movss [0x00972B18], xmm0
    CallAt(c, 0x002A2AF0, 0x0028A883);  // 0028A87E call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 0028A883 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0028A886 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 0028A889 subss xmm1, [esp+0x1C]
    W32(0x972B40u, c.xmm[1].u[0]);  // 0028A88F movss [0x00972B40], xmm1
    c.xmm[1] = c.xmm[0];  // 0028A897 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 0028A89A subss xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0028A8A0 subss xmm0, [esp+0x24]
    Push(c, 0x972B64u);  // 0028A8A6 push 0x972B64
    Push(c, 0x972B58u);  // 0028A8AB push 0x972B58
    c.esi = 0x972B7Cu;  // 0028A8B0 mov esi, 0x972B7C
    c.edi = c.esp + 0x24u;  // 0028A8B5 lea edi, [esp+0x24]
    W32(0x972B44u, c.xmm[1].u[0]);  // 0028A8B9 movss [0x00972B44], xmm1
    W32(0x972B48u, c.xmm[0].u[0]);  // 0028A8C1 movss [0x00972B48], xmm0
    CallAt(c, 0x002A2AF0, 0x0028A8CE);  // 0028A8C9 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 0028A8CE xorps xmm0, xmm0
    c.eax = R32(0x95F534u);  // 0028A8D1 mov eax, [0x0095F534]
    c.xmm[1] = c.xmm[0];  // 0028A8D6 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 0028A8D9 subss xmm1, [esp+0x24]
    W32(0x972B70u, c.xmm[1].u[0]);  // 0028A8DF movss [0x00972B70], xmm1
    c.xmm[1] = c.xmm[0];  // 0028A8E7 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x28u);  // 0028A8EA subss xmm1, [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0028A8F0 subss xmm0, [esp+0x2C]
    W32(0x972B74u, c.xmm[1].u[0]);  // 0028A8F6 movss [0x00972B74], xmm1
    W32(0x972B78u, c.xmm[0].u[0]);  // 0028A8FE movss [0x00972B78], xmm0
    c.esi = R32(c.eax + 0x4u);  // 0028A906 mov esi, [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0028A909 mov al, byte ptr [esi]
    c.esp = c.esp + 0x18u;  // 0028A90B add esp, 0x18
    if ((c.eax & 0xFF) < 0x11u) {  // 0028A910 jnb 0x0028A922
        Push(c, c.esi);  // 0028A912 push esi
        CallAt(c, 0x002821E0, 0x0028A918);  // 0028A913 call 0x002821E0
        c.esp = c.esp + 0x4u;  // 0028A918 add esp, 0x04
        c.eax = c.esi;  // 0028A91B mov eax, esi
        CallAt(c, 0x0028A250, 0x0028A922);  // 0028A91D call 0x0028A250
    }
    c.ebx = R32(0x97D36Cu);  // 0028A922 mov ebx, [0x0097D36C]
    c.edi = 0x97D370u;  // 0028A928 mov edi, 0x97D370
    c.ebx = c.ebx * 4 + 0x97D370u;  // 0028A92D lea ebx, [ebx*4+0x97D370]
    if (c.ebx == c.edi) goto loc_0028A977;  // 0028A936 jz 0x0028A977
loc_0028A938:
    c.esi = R32(c.edi);  // 0028A938 mov esi, [edi]
    if (c.esi == 0) goto loc_0028A970;  // 0028A93C jz 0x0028A970
    c.eax = R32(c.esi + 0x250u);  // 0028A93E mov eax, [esi+0x250]
    if (c.eax == 0) goto loc_0028A970;  // 0028A946 jz 0x0028A970
    c.ecx = R32(c.eax + 0xFCu);  // 0028A948 mov ecx, [eax+0xFC]
    SetLow8(c.eax, (c.ecx == R32(0x985414u)) ? 1u : 0u);  // 0028A954 setz al
    if ((c.eax & 0xFF) == 0) goto loc_0028A970;  // 0028A959 jz 0x0028A970
    if (uint32_t(R8(c.esi)) >= 0x11u) goto loc_0028A970;  // 0028A95E jnb 0x0028A970
    Push(c, c.esi);  // 0028A960 push esi
    CallAt(c, 0x002821E0, 0x0028A966);  // 0028A961 call 0x002821E0
    c.esp = c.esp + 0x4u;  // 0028A966 add esp, 0x04
    c.eax = c.esi;  // 0028A969 mov eax, esi
    CallAt(c, 0x0028A250, 0x0028A970);  // 0028A96B call 0x0028A250
loc_0028A970:
    c.edi = c.edi + 0x4u;  // 0028A970 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0028A938;  // 0028A975 jnz 0x0028A938
loc_0028A977:
    c.edi = Pop(c);  // 0028A977 pop edi
    c.esi = Pop(c);  // 0028A978 pop esi
    c.ebx = Pop(c);  // 0028A979 pop ebx
    c.esp = c.esp + 0xCu;  // 0028A97A add esp, 0x0C
    return Ret(c);  // 0028A97D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A760) { decomp::exact::CG_AddPacketEntities(ctx); }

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
namespace decomp::exact {
static void CG_CheckPlayerstateEvents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 0028A440 sub esp, 0x18
    Push(c, c.ebp);  // 0028A443 push ebp
    Push(c, c.esi);  // 0028A444 push esi
    c.eax = c.eax ^ c.edx;  // 0028A445 xor eax, edx
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 0028A449 jz 0x0028A45D
        c.eax = 0u;  // 0028A44B xor eax, eax
        c.ecx = 0u;  // 0028A44D xor ecx, ecx
        W32(c.esp + 0x10u, c.ecx);  // 0028A44F mov [esp+0x10], ecx
        W32(c.esp + 0x14u, c.ecx);  // 0028A453 mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.ecx);  // 0028A457 mov [esp+0x18], ecx
        goto loc_0028A479;  // 0028A45B jmp 0x0028A479
    }
    c.eax = R32(c.ecx);  // 0028A45D mov eax, [ecx]
    c.ecx = c.ecx + 0x4u;  // 0028A45F add ecx, 0x04
    c.edx = R32(c.ecx);  // 0028A462 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0028A464 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0028A468 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0028A46B mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0028A46F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0028A472 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0028A475 mov [esp+0x18], edx
loc_0028A479:
    c.edx = R32(0x95F534u);  // 0028A479 mov edx, [0x0095F534]
    c.ebp = R32(c.edx + 0x4u);  // 0028A47F mov ebp, [edx+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0028A482 mov [esp+0x1C], ecx
    c.ecx = R32(c.edi);  // 0028A486 mov ecx, [edi]
    c.esi = c.ecx - 0x4u;  // 0028A488 lea esi, [ecx-0x04]
    if (c.esi == c.ecx) goto loc_0028A4FC;  // 0028A48D jz 0x0028A4FC
    c.ecx = c.esi;  // 0028A48F mov ecx, esi
    c.ecx = c.ecx - c.eax;  // 0028A491 sub ecx, eax
    c.eax = c.eax - c.esi;  // 0028A493 sub eax, esi
    W32(c.esp + 0x8u, c.ecx);  // 0028A495 mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.eax);  // 0028A499 mov [esp+0x0C], eax
    Push(c, c.ebx);  // 0028A49D push ebx
    c.edi = c.edi;  // 0028A49E mov edi, edi
loc_0028A4A0:
    if (int32_t(c.ecx) < 0) {  // 0028A4A2 jnl 0x0028A4BB
        if (int32_t(c.eax) >= int32_t(0x4u)) goto loc_0028A4E6;  // 0028A4A7 jnl 0x0028A4E6
        c.eax = c.esi;  // 0028A4A9 mov eax, esi
        c.eax = c.eax & 0x3u;  // 0028A4AB and eax, 0x03
        c.eax = c.eax << 2u;  // 0028A4AE shl eax, 0x02
        c.edx = R32(c.eax + c.edi * 1 + 0x4u);  // 0028A4B1 mov edx, [eax+edi*1+0x04]
        if (c.edx == R32(c.esp + c.eax * 1 + 0x14u)) goto loc_0028A4E6;  // 0028A4B9 jz 0x0028A4E6
    }
    c.ecx = c.esi;  // 0028A4BB mov ecx, esi
    c.ecx = c.ecx & 0x3u;  // 0028A4BD and ecx, 0x03
    c.eax = R32(c.edi + c.ecx * 4 + 0x4u);  // 0028A4C0 mov eax, [edi+ecx*4+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.edi + c.ecx * 4 + 0x14u)));  // 0028A4C4 mov cl, byte ptr [edi+ecx*4+0x14]
    W8(c.ebp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0028A4C8 mov byte ptr [ebp+0x04], cl
    c.ebx = 0x1u;  // 0028A4CB mov ebx, 0x01
    c.ecx = c.ebp;  // 0028A4D0 mov ecx, ebp
    CallAt(c, 0x00289790, 0x0028A4D7);  // 0028A4D2 call 0x00289790
    c.eax = R32(0x972AE4u);  // 0028A4D7 mov eax, [0x00972AE4]
    c.ecx = R32(c.esp + 0xCu);  // 0028A4DC mov ecx, [esp+0x0C]
    c.eax = c.eax + 1u;  // 0028A4E0 inc eax
    W32(0x972AE4u, c.eax);  // 0028A4E1 mov [0x00972AE4], eax
loc_0028A4E6:
    c.eax = R32(c.esp + 0x10u);  // 0028A4E6 mov eax, [esp+0x10]
    c.edx = R32(c.edi);  // 0028A4EA mov edx, [edi]
    c.esi = c.esi + 1u;  // 0028A4EC inc esi
    c.ecx = c.ecx + 1u;  // 0028A4ED inc ecx
    c.eax = c.eax - 1u;  // 0028A4EE dec eax
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0xCu, c.ecx);  // 0028A4F1 mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.eax);  // 0028A4F5 mov [esp+0x10], eax
    if (ua != ub) goto loc_0028A4A0;  // 0028A4F9 jnz 0x0028A4A0
    c.ebx = Pop(c);  // 0028A4FB pop ebx
loc_0028A4FC:
    c.esi = Pop(c);  // 0028A4FC pop esi
    c.ebp = Pop(c);  // 0028A4FD pop ebp
    c.esp = c.esp + 0x18u;  // 0028A4FE add esp, 0x18
    return Ret(c);  // 0028A501 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A440) { decomp::exact::CG_CheckPlayerstateEvents(ctx); }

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

// the tag in eax, the DObj in edi, out on the stack; the answer in eax
DECOMP_FUNC(0027F920) {
    ctx.eax = decomp::CG_DObjGetTagMatrix(ctx.eax, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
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
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void CG_ReadNextSnapshot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x971A98u);  // 0027C4F0 mov ecx, [0x00971A98]
    c.eax = R32(0x971A9Cu);  // 0027C4F6 mov eax, [0x00971A9C]
    c.edx = c.ecx + 0x3E8u;  // 0027C4FB lea edx, [ecx+0x3E8]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 0027C503 jle 0x0027C51F
        Push(c, c.ecx);  // 0027C505 push ecx
        Push(c, c.eax);  // 0027C506 push eax
        Push(c, 0x838AC4u);  // 0027C507 push 0x838AC4
        CallAt(c, 0x00277660, 0x0027C511);  // 0027C50C call 0x00277660
        c.ecx = R32(0x971A98u);  // 0027C511 mov ecx, [0x00971A98]
        c.eax = R32(0x971A9Cu);  // 0027C517 mov eax, [0x00971A9C]
        c.esp = c.esp + 0xCu;  // 0027C51C add esp, 0x0C
    }
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 0027C521 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0027C566;  // 0027C522 jnl 0x0027C566
    goto loc_0027C530;  // 0027C524 jmp 0x0027C530
loc_0027C530:
    ua = R32(0x971AA8u); ub = 0x971AB0u;
    c.esi = 0x971FF0u;  // 0027C53A mov esi, 0x971FF0
    if (ua != ub) {  // 0027C53F jz 0x0027C546
        c.esi = 0x971AB0u;  // 0027C541 mov esi, 0x971AB0
    }
    c.ecx = c.ecx + 1u;  // 0027C546 inc ecx
    c.edx = c.esi;  // 0027C547 mov edx, esi
    W32(0x971A98u, c.ecx);  // 0027C549 mov [0x00971A98], ecx
    CallAt(c, 0x002AC510, 0x0027C554);  // 0027C54F call 0x002AC510
    if (c.eax != 0) goto loc_0027C56A;  // 0027C556 jnz 0x0027C56A
    c.ecx = R32(0x971A98u);  // 0027C558 mov ecx, [0x00971A98]
    if (int32_t(c.ecx) < int32_t(R32(0x971A9Cu))) goto loc_0027C530;  // 0027C564 jl 0x0027C530
loc_0027C566:
    c.eax = 0u;  // 0027C566 xor eax, eax
    c.esi = Pop(c);  // 0027C568 pop esi
    return Ret(c);  // 0027C569 ret
loc_0027C56A:
    c.eax = R32(0x971AA8u);  // 0027C56A mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027C5B9;  // 0027C571 jz 0x0027C5B9
    c.ecx = R32(0x947FA4u);  // 0027C573 mov ecx, [0x00947FA4]
    if (c.ecx != 0) goto loc_0027C5B9;  // 0027C57B jnz 0x0027C5B9
    c.eax = R32(c.eax + 0x90u);  // 0027C57D mov eax, [eax+0x90]
    if (c.eax == 0) goto loc_0027C5B9;  // 0027C585 jz 0x0027C5B9
    Push(c, c.eax);  // 0027C587 push eax
    Push(c, 0x82DED4u);  // 0027C588 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027C592);  // 0027C58D call 0x002A93D0
    Push(c, 0x947F98u);  // 0027C592 push 0x947F98
    CallAt(c, 0x0029FE40, 0x0027C59C);  // 0027C597 call 0x0029FE40
    c.eax = R32(0x97253Cu);  // 0027C59C mov eax, [0x0097253C]
    Push(c, c.eax);  // 0027C5A1 push eax
    Push(c, 0x82DED4u);  // 0027C5A2 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027C5AC);  // 0027C5A7 call 0x002A93D0
    Push(c, 0x94C230u);  // 0027C5AC push 0x94C230
    CallAt(c, 0x0029FE40, 0x0027C5B6);  // 0027C5B1 call 0x0029FE40
    c.esp = c.esp + 0x18u;  // 0027C5B6 add esp, 0x18
loc_0027C5B9:
    c.eax = c.esi;  // 0027C5B9 mov eax, esi
    c.esi = Pop(c);  // 0027C5BB pop esi
    return Ret(c);  // 0027C5BC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C4F0) { decomp::exact::CG_ReadNextSnapshot(ctx); }

// point, pass entity and mask on the stack; the contents in eax
DECOMP_FUNC(00281FA0) {
    ctx.eax = decomp::CG_PointContents(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)), decomp::Arg(ctx, 2));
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
namespace decomp::exact {
static void CG_DamageFeedback(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x58u;  // 0027EB80 sub esp, 0x58
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x5Cu)));  // 0027EB83 cvtsi2ss xmm1, [esp+0x5C]
    LoadSS(c, 2, R32(0x83ECE8u));  // 0027EB89 movss xmm2, dword ptr [0x0083ECE8]
    c.xmm[0] = c.xmm[1];  // 0027EB91 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x94B938u);  // 0027EB94 mulss xmm0, [0x0094B938]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0027EB9F movss [esp+0x14], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0027EBA5 movss [esp+0x5C], xmm0
    if (!(fa > fb)) {  // 0027EBAB jnbe 0x0027EBBA
        LoadSS(c, 2, R32(0x94A4F0u));  // 0027EBAD movss xmm2, dword ptr [0x0094A4F0]
        if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0027EBC3;  // 0027EBB8 jbe 0x0027EBC3
    }
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0027EBBA movss [esp+0x5C], xmm2
    c.xmm[0] = c.xmm[2];  // 0027EBC0 movaps xmm0, xmm2
loc_0027EBC3:
    Push(c, c.ebx);  // 0027EBC3 push ebx
    Push(c, c.esi);  // 0027EBC4 push esi
    c.ebx = 0u;  // 0027EBC5 xor ebx, ebx
    ua = c.eax; ub = 0xFFu;
    Push(c, c.edi);  // 0027EBCC push edi
    if (ua != ub) goto loc_0027EBEF;  // 0027EBCD jnz 0x0027EBEF
    if (c.ecx != c.eax) goto loc_0027EBEF;  // 0027EBD1 jnz 0x0027EBEF
    c.xmm[2] = X86Xmm{};  // 0027EBD3 xorps xmm2, xmm2
    W32(0x972F84u, c.xmm[2].u[0]);  // 0027EBD6 movss [0x00972F84], xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0027EBDE subss xmm2, xmm0
    W32(0x972F80u, c.xmm[2].u[0]);  // 0027EBE2 movss [0x00972F80], xmm2
    goto loc_0027EE29;  // 0027EBEA jmp 0x0027EE29
loc_0027EBEF:
    LoadSS(c, 1, R32(0x83EB8Cu));  // 0027EBEF movss xmm1, dword ptr [0x0083EB8C]
    LoadSS(c, 2, R32(0x83EBCCu));  // 0027EBF7 movss xmm2, dword ptr [0x0083EBCC]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027EBFF cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0027EC03 divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0027EC07 mulss xmm0, xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027EC0B movss [esp+0x0C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027EC11 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0027EC15 divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0027EC19 mulss xmm0, xmm2
    Push(c, c.ecx);  // 0027EC1D push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0027EC1E movss [esp+0x20], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);  // 0027EC24 mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x14u;  // 0027EC2C lea ecx, [esp+0x14]
    c.eax = c.esp + 0x18u;  // 0027EC30 lea eax, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 0027EC34 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0027EC3E);  // 0027EC39 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0027EC3E movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);  // 0027EC44 mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x10u;  // 0027EC4C lea ecx, [esp+0x10]
    c.eax = c.esp + 0x1Cu;  // 0027EC50 lea eax, [esp+0x1C]
    W32(c.esp, c.xmm[0].u[0]);  // 0027EC54 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0027EC5E);  // 0027EC59 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0027EC5E movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 5, R32(0x972BD4u));  // 0027EC64 movss xmm5, dword ptr [0x00972BD4]
    c.ecx = R32(0x972F0Cu);  // 0027EC6C mov ecx, [0x00972F0C]
    c.edx = R32(0x972F00u);  // 0027EC72 mov edx, [0x00972F00]
    c.xmm[2] = c.xmm[0];  // 0027EC78 movaps xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 0027EC7B mulss xmm0, [esp+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x14u);  // 0027EC81 mulss xmm2, [esp+0x14]
    c.xmm[3] = c.xmm[0];  // 0027EC87 movaps xmm3, xmm0
    c.xmm[0] = X86Xmm{};  // 0027EC8A xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0027EC8D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027EC90 subss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0027EC94 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0027EC97 subss xmm2, xmm3
    c.xmm[4] = c.xmm[0];  // 0027EC9B movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x1Cu);  // 0027EC9E subss xmm4, [esp+0x1C]
    c.xmm[3] = c.xmm[0];  // 0027ECA4 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0027ECA7 subss xmm3, xmm4
    LoadSS(c, 4, R32(0x972BD0u));  // 0027ECAB movss xmm4, dword ptr [0x00972BD0]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 0027ECB3 mulss xmm5, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0027ECB7 mulss xmm4, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[4].f[0];  // 0027ECBB addss xmm5, xmm4
    LoadSS(c, 4, R32(0x972BCCu));  // 0027ECBF movss xmm4, dword ptr [0x00972BCC]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0027ECC7 mulss xmm4, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[4].f[0];  // 0027ECCB addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x6Cu));  // 0027ECCF movss xmm4, dword ptr [esp+0x6C]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0027ECD5 mulss xmm5, xmm4
    W32(0x972F84u, c.xmm[5].u[0]);  // 0027ECD9 movss [0x00972F84], xmm5
    LoadSS(c, 5, R32(0x972BC8u));  // 0027ECE1 movss xmm5, dword ptr [0x00972BC8]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 0027ECE9 mulss xmm5, xmm3
    LoadSS(c, 3, R32(0x972BC4u));  // 0027ECED movss xmm3, dword ptr [0x00972BC4]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0027ECF5 mulss xmm3, xmm2
    LoadSS(c, 2, R32(0x972BC0u));  // 0027ECF9 movss xmm2, dword ptr [0x00972BC0]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[3].f[0];  // 0027ED01 addss xmm5, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0027ED05 mulss xmm2, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[2].f[0];  // 0027ED09 addss xmm5, xmm2
    c.esp = c.esp + 0x4u;  // 0027ED0D add esp, 0x04
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0027ED10 mulss xmm5, xmm4
    c.eax = 0u;  // 0027ED14 xor eax, eax
    ua = c.ecx; ub = c.edx;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0027ED18 subss xmm0, xmm5
    W32(0x972F80u, c.xmm[0].u[0]);  // 0027ED1C movss [0x00972F80], xmm0
    if (int32_t(ua) < int32_t(ub)) {  // 0027ED24 jnl 0x0027ED2B
        c.eax = 0x1u;  // 0027ED26 mov eax, 0x01
    }
    c.ecx = R32(0x972F18u);  // 0027ED2B mov ecx, [0x00972F18]
    c.edx = c.eax + c.eax * 2;  // 0027ED31 lea edx, [eax+eax*2]
    if (int32_t(c.ecx) < int32_t(R32(c.edx * 4 + 0x972F00u))) {  // 0027ED3B jnl 0x0027ED42
        c.eax = 0x2u;  // 0027ED3D mov eax, 0x02
    }
    c.ecx = R32(0x972F24u);  // 0027ED42 mov ecx, [0x00972F24]
    c.edx = c.eax + c.eax * 2;  // 0027ED48 lea edx, [eax+eax*2]
    if (int32_t(c.ecx) < int32_t(R32(c.edx * 4 + 0x972F00u))) {  // 0027ED52 jnl 0x0027ED59
        c.eax = 0x3u;  // 0027ED54 mov eax, 0x03
    }
    c.ecx = R32(0x972F30u);  // 0027ED59 mov ecx, [0x00972F30]
    c.edx = c.eax + c.eax * 2;  // 0027ED5F lea edx, [eax+eax*2]
    if (int32_t(c.ecx) < int32_t(R32(c.edx * 4 + 0x972F00u))) {  // 0027ED69 jnl 0x0027ED70
        c.eax = 0x4u;  // 0027ED6B mov eax, 0x04
    }
    c.ecx = R32(0x972F3Cu);  // 0027ED70 mov ecx, [0x00972F3C]
    c.edx = c.eax + c.eax * 2;  // 0027ED76 lea edx, [eax+eax*2]
    if (int32_t(c.ecx) < int32_t(R32(c.edx * 4 + 0x972F00u))) {  // 0027ED80 jnl 0x0027ED87
        c.eax = 0x5u;  // 0027ED82 mov eax, 0x05
    }
    c.ecx = R32(0x972F48u);  // 0027ED87 mov ecx, [0x00972F48]
    c.edx = c.eax + c.eax * 2;  // 0027ED8D lea edx, [eax+eax*2]
    if (int32_t(c.ecx) < int32_t(R32(c.edx * 4 + 0x972F00u))) {  // 0027ED97 jnl 0x0027ED9E
        c.eax = 0x6u;  // 0027ED99 mov eax, 0x06
    }
    c.ecx = R32(0x972F54u);  // 0027ED9E mov ecx, [0x00972F54]
    c.edx = c.eax + c.eax * 2;  // 0027EDA4 lea edx, [eax+eax*2]
    if (int32_t(c.ecx) < int32_t(R32(c.edx * 4 + 0x972F00u))) {  // 0027EDAE jnl 0x0027EDB5
        c.eax = 0x7u;  // 0027EDB0 mov eax, 0x07
    }
    c.edx = R32(0x971AA8u);  // 0027EDB5 mov edx, [0x00971AA8]
    c.ecx = R32(0x94BFFCu);  // 0027EDBB mov ecx, [0x0094BFFC]
    c.esi = c.eax + c.eax * 2;  // 0027EDC1 lea esi, [eax+eax*2]
    c.eax = R32(c.edx + 0x4u);  // 0027EDC4 mov eax, [edx+0x04]
    c.esi = c.esi << 2u;  // 0027EDC7 shl esi, 0x02
    W32(c.esi + 0x972F00u, c.eax);  // 0027EDCA mov [esi+0x972F00], eax
    W32(c.esi + 0x972F04u, c.ecx);  // 0027EDD0 mov [esi+0x972F04], ecx
    CallAt(c, 0x001EFCC0, 0x0027EDDB);  // 0027EDD6 call 0x001EFCC0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0027EDDB movss xmm1, dword ptr [esp+0x20]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027EDE1 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 0027EDE5 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB24u);  // 0027EDED subss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB5Cu);  // 0027EDF5 mulss xmm0, [0x0083EB5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1Cu);  // 0027EDFD addss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 0027EE03 mulss xmm0, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027EE0B cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 0027EE0F and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0027EE15 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 0027EE19 mulss xmm0, [0x0083EBD4]
    W32(c.esi + 0x972F08u, c.xmm[0].u[0]);  // 0027EE21 movss [esi+0x972F08], xmm0
loc_0027EE29:
    c.eax = R32(0x97253Cu);  // 0027EE29 mov eax, [0x0097253C]
    c.ecx = R32(0x971AA8u);  // 0027EE2E mov ecx, [0x00971AA8]
    LoadSS(c, 2, R32(0x83EC44u));  // 0027EE34 movss xmm2, dword ptr [0x0083EC44]
    c.eax = c.eax + 0x1F4u;  // 0027EE3C add eax, 0x1F4
    W32(0x972F7Cu, c.eax);  // 0027EE41 mov [0x00972F7C], eax
    c.edx = R32(c.ecx + 0x4u);  // 0027EE46 mov edx, [ecx+0x04]
    c.xmm[0] = c.xmm[1];  // 0027EE49 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0027EE4C mulss xmm0, [0x00830670]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(0x972F60u, c.edx);  // 0027EE57 mov [0x00972F60], edx
    if (fa > fb) {  // 0027EE5D jbe 0x0027EE67
        W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0027EE5F movss [esp+0x68], xmm2
        goto loc_0027EE80;  // 0027EE65 jmp 0x0027EE80
    }
    LoadSS(c, 3, R32(0x83EB20u));  // 0027EE67 movss xmm3, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x68u, c.xmm[3].u[0]);  // 0027EE72 movss [esp+0x68], xmm3
    if (fa > fb) goto loc_0027EE80;  // 0027EE78 jnbe 0x0027EE80
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0027EE7A movss [esp+0x68], xmm0
loc_0027EE80:
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB88u);  // 0027EE80 mulss xmm1, [0x0083EB88]
    LoadSS(c, 0, R32(0x83F068u));  // 0027EE88 movss xmm0, dword ptr [0x0083F068]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027EE93 jbe 0x0027EE9D
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027EE95 movss [esp+0x0C], xmm0
        goto loc_0027EEAE;  // 0027EE9B jmp 0x0027EEAE
    }
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0027EEA0 movss [esp+0x0C], xmm2
    if (fa > fb) goto loc_0027EEAE;  // 0027EEA6 jnbe 0x0027EEAE
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027EEA8 movss [esp+0x0C], xmm1
loc_0027EEAE:
    c.esi = c.esp + 0x3Cu;  // 0027EEAE lea esi, [esp+0x3C]
    c.edi = 0x2u;  // 0027EEB2 mov edi, 0x02
loc_0027EEB7:
    Push(c, c.ebx);  // 0027EEB7 push ebx
    c.ecx = c.esi;  // 0027EEB8 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0027EEBF);  // 0027EEBA call 0x0011D5D0
    c.esi = c.esi + 0x20u;  // 0027EEBF add esi, 0x20
    c.edi = c.edi - 1u;  // 0027EEC2 dec edi
    if (c.edi != 0) goto loc_0027EEB7;  // 0027EEC3 jnz 0x0027EEB7
    c.xmm[0] = X86Xmm{};  // 0027EEC5 xorps xmm0, xmm0
    c.eax = R32(0x95F5C4u);  // 0027EEC8 mov eax, [0x0095F5C4]
    ua = c.eax; ub = c.ebx;
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0027EECF movss xmm1, dword ptr [esp+0x68]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027EED5 movss [esp+0x28], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027EEDB movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0027EEE1 movss [esp+0x38], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0027EEE7 movss [esp+0x48], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0027EEED movss [esp+0x50], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0027EEF3 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0027EEF9 movss xmm0, dword ptr [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0027EEFF mov byte ptr [esp+0x24], bl
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0027EF03 mov byte ptr [esp+0x40], bl
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0027EF07 mov byte ptr [esp+0x44], bl
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0027EF0B mov byte ptr [esp+0x60], bl
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0027EF0F movss [esp+0x2C], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0027EF15 movss [esp+0x34], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0027EF1B movss [esp+0x4C], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0027EF21 movss [esp+0x54], xmm0
    if (ua != ub) {  // 0027EF27 jz 0x0027EF3D
        Push(c, 0x3F800000u);  // 0027EF29 push 0x3F800000
        c.ecx = c.esp + 0x6Cu;  // 0027EF2E lea ecx, [esp+0x6C]
        Push(c, c.ecx);  // 0027EF32 push ecx
        Push(c, c.eax);  // 0027EF33 push eax
        c.ecx = c.esp + 0x30u;  // 0027EF34 lea ecx, [esp+0x30]
        CallAt(c, 0x0029B1F0, 0x0027EF3D);  // 0027EF38 call 0x0029B1F0
    }
    c.esi = c.esp + 0x7Cu;  // 0027EF3D lea esi, [esp+0x7C]
    c.edi = 0x2u;  // 0027EF41 mov edi, 0x02
loc_0027EF46:
    c.esi = c.esi - 0x20u;  // 0027EF46 sub esi, 0x20
    c.ecx = c.esi;  // 0027EF49 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0027EF50);  // 0027EF4B call 0x0011D640
    c.edi = c.edi - 1u;  // 0027EF50 dec edi
    if (c.edi != 0) goto loc_0027EF46;  // 0027EF51 jnz 0x0027EF46
    c.edi = Pop(c);  // 0027EF53 pop edi
    c.esi = Pop(c);  // 0027EF54 pop esi
    c.ebx = Pop(c);  // 0027EF55 pop ebx
    c.esp = c.esp + 0x58u;  // 0027EF56 add esp, 0x58
    return Ret(c);  // 0027EF59 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027EB80) { decomp::exact::CG_DamageFeedback(ctx); }

// ---- from cg_events.cpp ----
// The client game's entity events: what an entity's or the player state's event does on the client (effects at the
// entity, landing and falling view dips, stance, step smoothing, pickups, weapon sounds and firing, impacts).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kWeaponDefs = 0x0095F4D8;  // bg_weaponDefs
constexpr uint32_t kPlayWeaponSound = 0x002A62D0;  // (eax cent; sound, kind)
}  // namespace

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
}  // namespace

// the cent in eax, the event on the stack
DECOMP_FUNC(002887F0) {
    decomp::CG_FireWeaponEmpty(ctx.eax, int32_t(decomp::Arg(ctx, 0)), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player's own in ecx, the cent in esi
namespace decomp::exact {
// a weapon's fire sound (kind 1 for the player's own, else 2) and the FX command type 9 kind 2, on the cent
static void CG_PlayWeaponFireSound(X86Context& c) {
    uint32_t ua = 0;
    ua = c.ecx;
    c.ecx = R32(0x95F4D8u);  // 00288DC2 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 00288DC8 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x8u);  // 00288DCB mov eax, [edx+0x08]
    if (ua != 0) {  // 00288DCE jz 0x00288DD4
        Push(c, 0x1u);  // 00288DD0 push 0x01
        goto loc_00288DD6;  // 00288DD2 jmp 0x00288DD6
    }
    Push(c, 0x2u);  // 00288DD4 push 0x02
loc_00288DD6:
    Push(c, c.eax);  // 00288DD6 push eax
    c.eax = c.esi;  // 00288DD7 mov eax, esi
    CallAt(c, 0x002A62D0, 0x00288DDE);  // 00288DD9 call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 00288DDE add esp, 0x08
    Push(c, 0x2u);  // 00288DE1 push 0x02
    c.eax = c.esi;  // 00288DE3 mov eax, esi
    CallAt(c, 0x002A5BB0, 0x00288DEA);  // 00288DE5 call 0x002A5BB0
    c.ecx = Pop(c);  // 00288DEA pop ecx
    return Ret(c);  // 00288DEB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00288DC0) { decomp::exact::CG_PlayWeaponFireSound(ctx); }

// the weapon in esi; two points on the stack
DECOMP_FUNC(0027AB40) {
    const uint32_t entry = ctx.esp;
    const uint32_t a = decomp::Arg(ctx, 0), b = decomp::Arg(ctx, 1);
    ctx.esp = entry - 4;
    decomp::CG_MaybeSpawnTracer(ctx.esi, a, b);
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// the tag in eax; the shooter's entity handle, end and weapon on the stack. The game's frame: ebp pushed, aligned to
// 16, 0x24 bytes, ebx, esi and edi pushed
namespace decomp::exact {
static void CG_BulletTracerAndWhizBy(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00289270 push ebp
    c.ebp = c.esp;  // 00289271 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00289273 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00289276 sub esp, 0x24
    c.xmm[0] = X86Xmm{};  // 00289279 xorps xmm0, xmm0
    fa = c.xmm[0].f[0]; fb = F(0x94A8E0u);
    Push(c, c.ebx);  // 00289283 push ebx
    Push(c, c.esi);  // 00289284 push esi
    Push(c, c.edi);  // 00289285 push edi
    if (fa >= fb) goto loc_002893A7;  // 00289286 jnb 0x002893A7
    c.ebx = R32(c.ebp + 0x8u);  // 0028928C mov ebx, [ebp+0x08]
    Push(c, c.eax);  // 0028928F push eax
    Push(c, c.ebx);  // 00289290 push ebx
    c.edi = c.esp + 0x1Cu;  // 00289291 lea edi, [esp+0x1C]
    CallAt(c, 0x002860F0, 0x0028929A);  // 00289295 call 0x002860F0
    c.esp = c.esp + 0x8u;  // 0028929A add esp, 0x08
    if (c.eax == 0) goto loc_002893A7;  // 0028929F jz 0x002893A7
    c.eax = c.ebx;  // 002892A5 mov eax, ebx
    c.eax = c.eax & 0xFFFu;  // 002892A7 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002893A7;  // 002892B1 jnl 0x002893A7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002892B7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ebx;  // 002892BE mov ecx, ebx
    c.ecx = c.ecx >> 12u;  // 002892C0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002893A7;  // 002892C5 jnz 0x002893A7
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002892CB mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002893A7;  // 002892D4 jz 0x002893A7
    c.edx = R32(0x95F534u);  // 002892DA mov edx, [0x0095F534]
    if (c.esi == R32(c.edx + 0x4u)) goto loc_0028938C;  // 002892E3 jz 0x0028938C
    c.eax = R32(0x95F4D8u);  // 002892E9 mov eax, [0x0095F4D8]
    c.edi = R32(c.ebp + 0x10u);  // 002892EE mov edi, [ebp+0x10]
    c.eax = R32(c.eax + c.edi * 4);  // 002892F1 mov eax, [eax+edi*4]
    ua = c.eax;
    LoadSS(c, 0, R32(0x94A8E0u));  // 002892F6 movss xmm0, dword ptr [0x0094A8E0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002892FE movss [esp+0x10], xmm0
    if (ua == 0) goto loc_00289324;  // 00289304 jz 0x00289324
    c.eax = R32(c.eax + 0xA8u);  // 00289306 mov eax, [eax+0xA8]
    if (c.eax != 0x3u) {  // 0028930F jz 0x00289316
        if (c.eax != 0x4u) goto loc_00289324;  // 00289314 jnz 0x00289324
    }
    LoadSS(c, 0, R32(0x83ED28u));  // 00289316 movss xmm0, dword ptr [0x0083ED28]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028931E movss [esp+0x10], xmm0
loc_00289324:
    CallAt(c, 0x001EFCC0, 0x00289329);  // 00289324 call 0x001EFCC0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00289329 cdq
    c.ecx = 0x64u;  // 0028932A mov ecx, 0x64
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x28932F, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x28932F, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x28932F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0028932F idiv ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00289331 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB90u);  // 00289337 mulss xmm0, [0x0083EB90]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0028933F cvtsi2ss xmm1, edx
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0028938C;  // 00289346 jbe 0x0028938C
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00289348 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0028934E movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 00289354 mov eax, [ebp+0x0C]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00289357 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0028935D movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00289363 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00289369 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0028936F movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00289375 movaps xmm0, [esp+0x20]
    Push(c, c.edi);  // 0028937A push edi
    c.ecx = c.esp + 0x24u;  // 0028937B lea ecx, [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028937F movaps [esp+0x24], xmm0
    CallAt(c, 0x0027A000, 0x00289389);  // 00289384 call 0x0027A000
    c.esp = c.esp + 0x4u;  // 00289389 add esp, 0x04
loc_0028938C:
    c.edx = R32(0x95F534u);  // 0028938C mov edx, [0x0095F534]
    if (c.esi == R32(c.edx + 0x4u)) goto loc_002893A7;  // 00289395 jz 0x002893A7
    c.eax = R32(c.ebp + 0xCu);  // 00289397 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 0028939A push ebx
    c.esi = c.esp + 0x18u;  // 0028939B lea esi, [esp+0x18]
    CallAt(c, 0x00288620, 0x002893A4);  // 0028939F call 0x00288620
    c.esp = c.esp + 0x4u;  // 002893A4 add esp, 0x04
loc_002893A7:
    c.edi = Pop(c);  // 002893A7 pop edi
    c.esi = Pop(c);  // 002893A8 pop esi
    c.ebx = Pop(c);  // 002893A9 pop ebx
    c.esp = c.ebp;  // 002893AA mov esp, ebp
    c.ebp = Pop(c);  // 002893AC pop ebp
    return Ret(c);  // 002893AD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00289270) { decomp::exact::CG_BulletTracerAndWhizBy(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: turret turn effects.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// Turret_UpdateTurnFxAndBones (00288DF0): updates a turret's turn effects and bone rotations
void Turret_UpdateTurnFxAndBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x14u;  // 00288DF0 sub esp, 0x14
    ua = (c.edx & 0xFF);
    Push(c, c.esi);  // 00288DF5 push esi
    if (ua != 0) goto loc_00288E3C;  // 00288DF6 jnz 0x00288E3C
    c.ecx = R32(c.edi + 0x1A0u);  // 00288DF8 mov ecx, [edi+0x1A0]
    c.eax = c.ecx;  // 00288DFE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00288E00 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00288E3C;  // 00288E0A jnl 0x00288E3C
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00288E0C mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00288E13 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00288E3C;  // 00288E18 jnz 0x00288E3C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00288E1A mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00288E3C;  // 00288E23 jz 0x00288E3C
    if (uint32_t(R8(c.eax + 0x297u)) != 0x1u) goto loc_00288E3C;  // 00288E2C jnz 0x00288E3C
    c.ecx = R32(c.eax + 0x350u);  // 00288E2E mov ecx, [eax+0x350]
    if (int32_t(c.ecx) > 0) goto loc_002890D0;  // 00288E36 jnle 0x002890D0
loc_00288E3C:
    ua = (c.edx & 0xFF);
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 00288E3E movzx eax, byte ptr [edi+0x03]
    c.ecx = R32(0x95F4D8u);  // 00288E42 mov ecx, [0x0095F4D8]
    Push(c, c.ebx);  // 00288E48 push ebx
    Push(c, c.ebp);  // 00288E49 push ebp
    c.ebp = R32(c.ecx + c.eax * 4);  // 00288E4A mov ebp, [ecx+eax*4]
    if (ua == 0) goto loc_00288F36;  // 00288E4D jz 0x00288F36
    x87_push(c, double(F(0x95F64Cu)));  // 00288E53 fld [0x0095F64C]
    { uint32_t ea = (uint32_t)(c.edi + 0x90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00288E59 fsub [edi+0x90]
    FstpF(c, c.esp + 0xCu);  // 00288E5F fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00288E63 fld [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00288E67 fabs
    FstpF(c, c.esp + 0xCu);  // 00288E69 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00288E6D fld [esp+0x0C]
    FstpF(c, c.esp + 0x10u);  // 00288E71 fstp [esp+0x10]
    x87_push(c, double(F(0x95F650u)));  // 00288E75 fld [0x0095F650]
    { uint32_t ea = (uint32_t)(c.edi + 0x94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00288E7B fsub [edi+0x94]
    FstpF(c, c.esp + 0xCu);  // 00288E81 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00288E85 fld [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00288E89 fabs
    FstpF(c, c.esp + 0xCu);  // 00288E8B fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00288E8F fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00288E93 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EBF8u)));  // 00288E97 fld [0x0083EBF8]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00288E9D fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00288EA1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00288EA3 fstp st0
    if (da > db) goto loc_002890D5;  // 00288EA5 jnbe 0x002890D5
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00288EAB movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[0].f[0] > F(0x83EBF8u)) goto loc_002890D5;  // 00288EB8 jnbe 0x002890D5
    c.eax = R32(0x95F654u);  // 00288EBE mov eax, [0x0095F654]
    if (c.eax == 0x2u) {  // 00288EC6 jnz 0x00288ED7
        W32(0x95F654u, 0x1u);  // 00288EC8 mov dword ptr [0x0095F654], 0x01
        goto loc_00289124;  // 00288ED2 jmp 0x00289124
    }
    if (c.eax != 0x1u) goto loc_002890EF;  // 00288EDA jnz 0x002890EF
    W32(0x95F654u, 0x0u);  // 00288EE0 mov dword ptr [0x0095F654], 0x00
loc_00288EEA:
    c.eax = R32(0x8D9D50u);  // 00288EEA mov eax, [0x008D9D50]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00288EEF or ebx, 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 00288EF4 jz 0x00288F08
        c.esi = R32(0x95F5B4u);  // 00288EF6 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00288EFC push eax
        CallAt(c, 0x0029B620, 0x00288F02);  // 00288EFD call 0x0029B620
        W32(0x8D9D50u, c.ebx);  // 00288F02 mov [0x008D9D50], ebx
    }
    if (R32(0x8D9D54u) == c.ebx) goto loc_00288F16;  // 00288F0E jz 0x00288F16
    W32(0x8D9D54u, c.ebx);  // 00288F10 mov [0x008D9D54], ebx
loc_00288F16:
    LoadSS(c, 0, R32(c.edi + 0x90u));  // 00288F16 movss xmm0, dword ptr [edi+0x90]
    W32(0x95F64Cu, c.xmm[0].u[0]);  // 00288F1E movss [0x0095F64C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x94u));  // 00288F26 movss xmm0, dword ptr [edi+0x94]
    W32(0x95F650u, c.xmm[0].u[0]);  // 00288F2E movss [0x0095F650], xmm0
loc_00288F36:
    LoadSS(c, 0, R32(c.edi + 0x90u));  // 00288F36 movss xmm0, dword ptr [edi+0x90]
    c.ebx = R32(0x98F1E4u);  // 00288F3E mov ebx, [0x0098F1E4]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00288F47 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.edi + 0x94u));  // 00288F4D movss xmm0, dword ptr [edi+0x94]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00288F55 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 00288F5B xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00288F5E movss [esp+0x1C], xmm0
    if ((ua & ub) == 0) {  // 00288F64 jnz 0x00288F7E
        c.ebx = c.ebx | 0x1u;  // 00288F66 or ebx, 0x01
        c.edx = 0x839A18u;  // 00288F69 mov edx, 0x839A18
        W32(0x98F1E4u, c.ebx);  // 00288F6E mov [0x0098F1E4], ebx
        CallAt(c, 0x00292FE0, 0x00288F79);  // 00288F74 call 0x00292FE0
        W32(0x98F1E0u, c.eax);  // 00288F79 mov [0x0098F1E0], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 00288F81 jnz 0x00288F9B
        c.ebx = c.ebx | 0x2u;  // 00288F83 or ebx, 0x02
        c.edx = 0x839A04u;  // 00288F86 mov edx, 0x839A04
        W32(0x98F1E4u, c.ebx);  // 00288F8B mov [0x0098F1E4], ebx
        CallAt(c, 0x00292FE0, 0x00288F96);  // 00288F91 call 0x00292FE0
        W32(0x98F1DCu, c.eax);  // 00288F96 mov [0x0098F1DC], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 00288F9E jnz 0x00288FB8
        c.ebx = c.ebx | 0x4u;  // 00288FA0 or ebx, 0x04
        c.edx = 0x8399F0u;  // 00288FA3 mov edx, 0x8399F0
        W32(0x98F1E4u, c.ebx);  // 00288FA8 mov [0x0098F1E4], ebx
        CallAt(c, 0x00292FE0, 0x00288FB3);  // 00288FAE call 0x00292FE0
        W32(0x98F1D8u, c.eax);  // 00288FB3 mov [0x0098F1D8], eax
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {  // 00288FBB jnz 0x00288FD5
        c.ebx = c.ebx | 0x8u;  // 00288FBD or ebx, 0x08
        c.edx = 0x8399DCu;  // 00288FC0 mov edx, 0x8399DC
        W32(0x98F1E4u, c.ebx);  // 00288FC5 mov [0x0098F1E4], ebx
        CallAt(c, 0x00292FE0, 0x00288FD0);  // 00288FCB call 0x00292FE0
        W32(0x98F1D4u, c.eax);  // 00288FD0 mov [0x0098F1D4], eax
    }
    c.eax = R32(c.edi + 0x22Cu);  // 00288FD5 mov eax, [edi+0x22C]
    ua = c.eax;
    c.ebp = Pop(c);  // 00288FDD pop ebp
    c.ebx = Pop(c);  // 00288FDE pop ebx
    if (ua == 0) goto loc_00289009;  // 00288FDF jz 0x00289009
    c.esi = R32(0x98F1E0u);  // 00288FE1 mov esi, [0x0098F1E0]
    CallAt(c, 0x0023AEA0, 0x00288FEC);  // 00288FE7 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_00289009;  // 00288FEE jl 0x00289009
    Push(c, 0x0u);  // 00288FF0 push 0x00
    Push(c, c.eax);  // 00288FF2 push eax
    c.ecx = c.esp + 0x14u;  // 00288FF3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00288FF7 push ecx
    Push(c, 0x82EEC0u);  // 00288FF8 push 0x82EEC0
    Push(c, c.edi);  // 00288FFD push edi
    CallAt(c, 0x002DE420, 0x00289003);  // 00288FFE call 0x002DE420
    c.xmm[0] = X86Xmm{};  // 00289003 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 00289006 add esp, 0x14
loc_00289009:
    c.eax = R32(c.edi + 0x22Cu);  // 00289009 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0028903B;  // 00289011 jz 0x0028903B
    c.esi = R32(0x98F1DCu);  // 00289013 mov esi, [0x0098F1DC]
    CallAt(c, 0x0023AEA0, 0x0028901E);  // 00289019 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0028903B;  // 00289020 jl 0x0028903B
    Push(c, 0x0u);  // 00289022 push 0x00
    Push(c, c.eax);  // 00289024 push eax
    c.edx = c.esp + 0x14u;  // 00289025 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00289029 push edx
    Push(c, 0x82EEC0u);  // 0028902A push 0x82EEC0
    Push(c, c.edi);  // 0028902F push edi
    CallAt(c, 0x002DE420, 0x00289035);  // 00289030 call 0x002DE420
    c.xmm[0] = X86Xmm{};  // 00289035 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 00289038 add esp, 0x14
loc_0028903B:
    c.eax = R32(c.edi + 0x22Cu);  // 0028903B mov eax, [edi+0x22C]
    ua = c.eax;
    LoadSS(c, 1, R32(c.edi + 0x94u));  // 00289043 movss xmm1, dword ptr [edi+0x94]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0028904B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00289051 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00289057 movss [esp+0x14], xmm0
    if (ua == 0) goto loc_00289087;  // 0028905D jz 0x00289087
    c.esi = R32(0x98F1D8u);  // 0028905F mov esi, [0x0098F1D8]
    CallAt(c, 0x0023AEA0, 0x0028906A);  // 00289065 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_00289087;  // 0028906C jl 0x00289087
    Push(c, 0x0u);  // 0028906E push 0x00
    Push(c, c.eax);  // 00289070 push eax
    c.eax = c.esp + 0x14u;  // 00289071 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00289075 push eax
    Push(c, 0x82EEC0u);  // 00289076 push 0x82EEC0
    Push(c, c.edi);  // 0028907B push edi
    CallAt(c, 0x002DE420, 0x00289081);  // 0028907C call 0x002DE420
    c.xmm[0] = X86Xmm{};  // 00289081 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 00289084 add esp, 0x14
loc_00289087:
    c.eax = R32(c.edi + 0x22Cu);  // 00289087 mov eax, [edi+0x22C]
    ua = c.eax;
    LoadSS(c, 1, R32(c.edi + 0x90u));  // 0028908F movss xmm1, dword ptr [edi+0x90]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00289097 movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028909D movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002890A3 movss [esp+0x14], xmm0
    if (ua == 0) goto loc_002890D0;  // 002890A9 jz 0x002890D0
    c.esi = R32(0x98F1D4u);  // 002890AB mov esi, [0x0098F1D4]
    CallAt(c, 0x0023AEA0, 0x002890B6);  // 002890B1 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_002890D0;  // 002890B8 jl 0x002890D0
    Push(c, 0x0u);  // 002890BA push 0x00
    Push(c, c.eax);  // 002890BC push eax
    c.ecx = c.esp + 0x14u;  // 002890BD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002890C1 push ecx
    Push(c, 0x82EEC0u);  // 002890C2 push 0x82EEC0
    Push(c, c.edi);  // 002890C7 push edi
    CallAt(c, 0x002DE420, 0x002890CD);  // 002890C8 call 0x002DE420
    c.esp = c.esp + 0x14u;  // 002890CD add esp, 0x14
loc_002890D0:
    c.esi = Pop(c);  // 002890D0 pop esi
    c.esp = c.esp + 0x14u;  // 002890D1 add esp, 0x14
    return Ret(c);  // 002890D4 ret
loc_002890D5:
    c.eax = R32(0x95F654u);  // 002890D5 mov eax, [0x0095F654]
    if (c.eax != 0) {  // 002890DC jz 0x002890E3
        if (c.eax != 0x1u) goto loc_002890EF;  // 002890E1 jnz 0x002890EF
    }
    W32(0x95F654u, 0x2u);  // 002890E3 mov dword ptr [0x0095F654], 0x02
    goto loc_002890F4;  // 002890ED jmp 0x002890F4
loc_002890EF:
    if (c.eax != 0x2u) goto loc_0028911B;  // 002890F2 jnz 0x0028911B
loc_002890F4:
    if (R32(0x8D9D50u) != 0xFFFFFFFFu) goto loc_00288F16;  // 002890FB jnz 0x00288F16
    c.edx = R32(c.ebp + 0x8u);  // 00289101 mov edx, [ebp+0x08]
    Push(c, 0x22u);  // 00289104 push 0x22
    Push(c, c.edx);  // 00289106 push edx
    c.eax = c.edi;  // 00289107 mov eax, edi
    CallAt(c, 0x002A5EE0, 0x0028910E);  // 00289109 call 0x002A5EE0
    c.esp = c.esp + 0x8u;  // 0028910E add esp, 0x08
    W32(0x8D9D50u, c.eax);  // 00289111 mov [0x008D9D50], eax
    goto loc_00288F16;  // 00289116 jmp 0x00288F16
loc_0028911B:
    if (c.eax != 0x1u) goto loc_00288EEA;  // 0028911E jnz 0x00288EEA
loc_00289124:
    c.eax = R32(0x8D9D50u);  // 00289124 mov eax, [0x008D9D50]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00289129 or ebx, 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 0028912E jz 0x00289142
        c.esi = R32(0x95F5B4u);  // 00289130 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00289136 push eax
        CallAt(c, 0x0029B620, 0x0028913C);  // 00289137 call 0x0029B620
        W32(0x8D9D50u, c.ebx);  // 0028913C mov [0x008D9D50], ebx
    }
    if (R32(0x8D9D54u) != c.ebx) goto loc_00288F16;  // 00289148 jnz 0x00288F16
    c.eax = R32(c.ebp + 0x8u);  // 0028914E mov eax, [ebp+0x08]
    Push(c, 0x23u);  // 00289151 push 0x23
    Push(c, c.eax);  // 00289153 push eax
    c.eax = c.edi;  // 00289154 mov eax, edi
    CallAt(c, 0x002A5EE0, 0x0028915B);  // 00289156 call 0x002A5EE0
    c.esp = c.esp + 0x8u;  // 0028915B add esp, 0x08
    W32(0x8D9D54u, c.eax);  // 0028915E mov [0x008D9D54], eax
    goto loc_00288F16;  // 00289163 jmp 0x00288F16
}
}  // namespace decomp

DECOMP_FUNC(00288DF0) { decomp::Turret_UpdateTurnFxAndBones(ctx); }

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
}  // namespace

// CG_AddPlayerWeapon (00288850): adds a player's weapon to the scene
void CG_AddPlayerWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x74u;  // 00288850 sub esp, 0x74
    Push(c, c.ebp);  // 00288853 push ebp
    Push(c, c.esi);  // 00288854 push esi
    Push(c, c.edi);  // 00288855 push edi
    c.esi = c.eax;  // 00288856 mov esi, eax
    c.eax = 0u;  // 00288858 xor eax, eax
    c.edi = c.ecx;  // 0028885A mov edi, ecx
    c.ebp = R32(c.edi + 0x80u);  // 0028885C mov ebp, [edi+0x80]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 00288864 setnz al
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 00288869 mov [esp+0x0C], eax
    if (ua != 0) {  // 0028886D jz 0x0028887C
        c.eax = R32(0x973008u);  // 0028886F mov eax, [0x00973008]
        if (c.eax != 0) goto loc_00288D71;  // 00288876 jnz 0x00288D71
    }
    if ((R32(c.esi + 0x10u) & 0x106000u) != 0) goto loc_00288D71;  // 00288883 jnz 0x00288D71
    Push(c, c.ebx);  // 00288889 push ebx
    Push(c, c.ebp);  // 0028888A push ebp
    CallAt(c, 0x002832B0, 0x00288890);  // 0028888B call 0x002832B0
    c.ebp = uint32_t(uint32_t(c.ebp) * uint32_t(0xC4u));  // 00288890 imul ebp, ebp, 0xC4
    c.esp = c.esp + 0x4u;  // 00288896 add esp, 0x04
    c.ebp = c.ebp + 0x975FA8u;  // 00288899 add ebp, 0x975FA8
    CallAt(c, 0x00288510, 0x002888A4);  // 0028889F call 0x00288510
    CallAt(c, 0x002BE200, 0x002888A9);  // 002888A4 call 0x002BE200
    c.ebx = c.eax;  // 002888A9 mov ebx, eax
    c.eax = R32(c.esp + 0x88u);  // 002888AB mov eax, [esp+0x88]
    c.ecx = R32(c.eax + 0x8u);  // 002888B2 mov ecx, [eax+0x08]
    c.ebx = c.ebx + 0x80u;  // 002888B5 add ebx, 0x80
    c.esi = c.ebx + 0x8u;  // 002888BB lea esi, [ebx+0x08]
    W32(c.esi, c.ecx);  // 002888BE mov [esi], ecx
    c.edx = R32(c.eax + 0xCu);  // 002888C0 mov edx, [eax+0x0C]
    W32(c.ebx + 0xCu, c.edx);  // 002888C3 mov [ebx+0x0C], edx
    c.ecx = R32(c.eax + 0x10u);  // 002888C6 mov ecx, [eax+0x10]
    W32(c.ebx + 0x10u, c.ecx);  // 002888C9 mov [ebx+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 002888CC mov edx, [eax+0x04]
    c.eax = R32(c.esp + 0x10u);  // 002888CF mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.ebx + 0x4u, c.edx);  // 002888D5 mov [ebx+0x04], edx
    if (ua == 0) goto loc_00288D70;  // 002888D8 jz 0x00288D70
    if (R32(c.ebp) == 0x0u) goto loc_00288D70;  // 002888E2 jz 0x00288D70
    W32(c.ebx, 0x1u);  // 002888E8 mov dword ptr [ebx], 0x01
    c.eax = R32(c.ebp);  // 002888EE mov eax, [ebp]
    W32(c.ebx + 0x54u, c.eax);  // 002888F1 mov [ebx+0x54], eax
    W32(c.ebx + 0x4u, 0x8Cu);  // 002888F4 mov dword ptr [ebx+0x04], 0x8C
    c.ecx = R32(c.edi);  // 002888FB mov ecx, [edi]
    W32(c.esi, c.ecx);  // 002888FD mov [esi], ecx
    c.edx = R32(c.edi + 0x4u);  // 002888FF mov edx, [edi+0x04]
    W32(c.ebx + 0xCu, c.edx);  // 00288902 mov [ebx+0x0C], edx
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00288905 movss xmm0, dword ptr [edi+0x08]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0028890A movss [ebx+0x10], xmm0
    LoadSS(c, 1, R32(c.edi + 0xACu));  // 0028890F movss xmm1, dword ptr [edi+0xAC]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00288917 addss xmm1, xmm0
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 0028891B movss [ebx+0x10], xmm1
    c.eax = R32(c.edi + 0xA0u);  // 00288920 mov eax, [edi+0xA0]
    LoadSS(c, 1, R32(c.edi + 0x4Cu));  // 00288926 movss xmm1, dword ptr [edi+0x4C]
    Push(c, 0x41A00000u);  // 0028892B push 0x41A00000
    Push(c, 0x41800000u);  // 00288930 push 0x41800000
    Push(c, c.eax);  // 00288935 push eax
    CallAt(c, 0x002D9CC0, 0x0028893B);  // 00288936 call 0x002D9CC0
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 0028893B cvtsi2ss xmm0, [0x00972534]
    c.edi = R32(c.ebp);  // 00288943 mov edi, [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00288946 mulss xmm0, [0x0083EB4C]
    c.esp = c.esp + 0xCu;  // 0028894E add esp, 0x0C
    CallAt(c, 0x002CF530, 0x00288956);  // 00288951 call 0x002CF530
    c.eax = R32(c.ebp + 0x80u);  // 00288956 mov eax, [ebp+0x80]
    if (c.eax > 0x17u) goto loc_00288A5F;  // 0028895F jnbe 0x00288A5F
    c.ecx = uint32_t(R8(c.eax + 0x288D9Cu));  // 00288965 movzx ecx, byte ptr [eax+0x288D9C]
    switch (R32(c.ecx * 4 + 0x288D78u)) {  // 0028896C jmp [ecx*4+0x288D78]
    case 0x288999u: goto loc_00288999;
    case 0x2889BFu: goto loc_002889BF;
    case 0x2889C9u: goto loc_002889C9;
    case 0x2889EFu: goto loc_002889EF;
    case 0x288A12u: goto loc_00288A12;
    case 0x288A19u: goto loc_00288A19;
    case 0x288A3Cu: goto loc_00288A3C;
    case 0x288973u: goto loc_00288973;
    case 0x288A5Fu: goto loc_00288A5F;
    default: return Jump(c, R32(c.ecx * 4 + 0x288D78u));
    }
loc_00288973:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 00288973 cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 0028897B mulss xmm0, [0x0083EB4C]
    c.edx = R32(c.ebp);  // 00288983 mov edx, [ebp]
    Push(c, 0x1u);  // 00288986 push 0x01
    Push(c, c.ecx);  // 00288988 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00288989 movss [esp], xmm0
    Push(c, c.edx);  // 0028898E push edx
    c.esi = 0x3u;  // 0028898F mov esi, 0x03
    goto loc_00288A7D;  // 00288994 jmp 0x00288A7D
loc_00288999:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 00288999 cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002889A1 mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.ebp);  // 002889A9 mov eax, [ebp]
    Push(c, 0x1u);  // 002889AC push 0x01
    Push(c, c.ecx);  // 002889AE push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002889AF movss [esp], xmm0
    Push(c, c.eax);  // 002889B4 push eax
    c.esi = 0x1u;  // 002889B5 mov esi, 0x01
    goto loc_00288A7D;  // 002889BA jmp 0x00288A7D
loc_002889BF:
    c.esi = 0x7u;  // 002889BF mov esi, 0x07
    goto loc_00288A61;  // 002889C4 jmp 0x00288A61
loc_002889C9:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 002889C9 cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002889D1 mulss xmm0, [0x0083EB4C]
    c.edx = R32(c.ebp);  // 002889D9 mov edx, [ebp]
    Push(c, 0x1u);  // 002889DC push 0x01
    Push(c, c.ecx);  // 002889DE push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002889DF movss [esp], xmm0
    Push(c, c.edx);  // 002889E4 push edx
    c.esi = 0x8u;  // 002889E5 mov esi, 0x08
    goto loc_00288A7D;  // 002889EA jmp 0x00288A7D
loc_002889EF:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 002889EF cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002889F7 mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.ebp);  // 002889FF mov eax, [ebp]
    Push(c, 0x1u);  // 00288A02 push 0x01
    Push(c, c.ecx);  // 00288A04 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00288A05 movss [esp], xmm0
    Push(c, c.eax);  // 00288A0A push eax
    c.esi = 0xEu;  // 00288A0B mov esi, 0x0E
    goto loc_00288A7D;  // 00288A10 jmp 0x00288A7D
loc_00288A12:
    c.esi = 0xDu;  // 00288A12 mov esi, 0x0D
    goto loc_00288A61;  // 00288A17 jmp 0x00288A61
loc_00288A19:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 00288A19 cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00288A21 mulss xmm0, [0x0083EB4C]
    c.edx = R32(c.ebp);  // 00288A29 mov edx, [ebp]
    Push(c, 0x1u);  // 00288A2C push 0x01
    Push(c, c.ecx);  // 00288A2E push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00288A2F movss [esp], xmm0
    Push(c, c.edx);  // 00288A34 push edx
    c.esi = 0x9u;  // 00288A35 mov esi, 0x09
    goto loc_00288A7D;  // 00288A3A jmp 0x00288A7D
loc_00288A3C:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 00288A3C cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00288A44 mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.ebp);  // 00288A4C mov eax, [ebp]
    Push(c, 0x1u);  // 00288A4F push 0x01
    Push(c, c.ecx);  // 00288A51 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00288A52 movss [esp], xmm0
    Push(c, c.eax);  // 00288A57 push eax
    c.esi = 0xAu;  // 00288A58 mov esi, 0x0A
    goto loc_00288A7D;  // 00288A5D jmp 0x00288A7D
loc_00288A5F:
    c.esi = 0u;  // 00288A5F xor esi, esi
loc_00288A61:
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 00288A61 cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00288A69 mulss xmm0, [0x0083EB4C]
    Push(c, 0x1u);  // 00288A71 push 0x01
    Push(c, c.ecx);  // 00288A73 push ecx
    c.ecx = R32(c.ebp);  // 00288A74 mov ecx, [ebp]
    W32(c.esp, c.xmm[0].u[0]);  // 00288A77 movss [esp], xmm0
    Push(c, c.ecx);  // 00288A7C push ecx
loc_00288A7D:
    CallAt(c, 0x002D7F20, 0x00288A82);  // 00288A7D call 0x002D7F20
    c.edx = R32(c.ebp);  // 00288A82 mov edx, [ebp]
    c.esp = c.esp + 0xCu;  // 00288A85 add esp, 0x0C
    Push(c, c.edx);  // 00288A88 push edx
    CallAt(c, 0x002DF880, 0x00288A8E);  // 00288A89 call 0x002DF880
    c.eax = R32(c.esp + 0x8Cu);  // 00288A8E mov eax, [esp+0x8C]
    c.ecx = R32(c.eax + 0x3Cu);  // 00288A95 mov ecx, [eax+0x3C]
    W32(c.ebx + 0x3Cu, c.ecx);  // 00288A98 mov [ebx+0x3C], ecx
    c.edx = R32(c.eax + 0x40u);  // 00288A9B mov edx, [eax+0x40]
    W32(c.ebx + 0x40u, c.edx);  // 00288A9E mov [ebx+0x40], edx
    c.ecx = R32(c.eax + 0x44u);  // 00288AA1 mov ecx, [eax+0x44]
    W32(c.ebx + 0x44u, c.ecx);  // 00288AA4 mov [ebx+0x44], ecx
    c.edi = c.ebx + 0x14u;  // 00288AA7 lea edi, [ebx+0x14]
    c.ecx = c.eax + 0x14u;  // 00288AAA lea ecx, [eax+0x14]
    c.esp = c.esp + 0x4u;  // 00288AAD add esp, 0x04
    c.eax = c.edi;  // 00288AB0 mov eax, edi
    CallAt(c, 0x00294190, 0x00288AB7);  // 00288AB2 call 0x00294190
    LoadSS(c, 0, R32(0x949500u));  // 00288AB7 movss xmm0, dword ptr [0x00949500]
    LoadSS(c, 2, R32(c.esp + 0x90u));  // 00288ABF movss xmm2, dword ptr [esp+0x90]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00288AC8 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x972BC0u);  // 00288ACC mulss xmm0, [0x00972BC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x3Cu);  // 00288AD4 addss xmm0, [ebx+0x3C]
    W32(c.ebx + 0x3Cu, c.xmm[0].u[0]);  // 00288AD9 movss [ebx+0x3C], xmm0
    LoadSS(c, 1, R32(0x972BCCu));  // 00288ADE movss xmm1, dword ptr [0x00972BCC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x947D60u);  // 00288AE6 mulss xmm1, [0x00947D60]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00288AEE addss xmm1, xmm0
    W32(c.ebx + 0x3Cu, c.xmm[1].u[0]);  // 00288AF2 movss [ebx+0x3C], xmm1
    LoadSS(c, 0, R32(0x972BD8u));  // 00288AF7 movss xmm0, dword ptr [0x00972BD8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9489C0u);  // 00288AFF mulss xmm0, [0x009489C0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00288B07 addss xmm0, xmm1
    W32(c.ebx + 0x3Cu, c.xmm[0].u[0]);  // 00288B0B movss [ebx+0x3C], xmm0
    LoadSS(c, 0, R32(0x949500u));  // 00288B10 movss xmm0, dword ptr [0x00949500]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00288B18 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x972BC4u);  // 00288B1C mulss xmm0, [0x00972BC4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x40u);  // 00288B24 addss xmm0, [ebx+0x40]
    W32(c.ebx + 0x40u, c.xmm[0].u[0]);  // 00288B29 movss [ebx+0x40], xmm0
    LoadSS(c, 1, R32(0x972BD0u));  // 00288B2E movss xmm1, dword ptr [0x00972BD0]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x947D60u);  // 00288B36 mulss xmm1, [0x00947D60]
    c.eax = R32(c.esp + 0x8Cu);  // 00288B3E mov eax, [esp+0x8C]
    ua = c.eax;
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00288B47 addss xmm1, xmm0
    W32(c.ebx + 0x40u, c.xmm[1].u[0]);  // 00288B4B movss [ebx+0x40], xmm1
    LoadSS(c, 0, R32(0x972BDCu));  // 00288B50 movss xmm0, dword ptr [0x00972BDC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9489C0u);  // 00288B58 mulss xmm0, [0x009489C0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00288B60 addss xmm0, xmm1
    W32(c.ebx + 0x40u, c.xmm[0].u[0]);  // 00288B64 movss [ebx+0x40], xmm0
    LoadSS(c, 0, R32(0x949500u));  // 00288B69 movss xmm0, dword ptr [0x00949500]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00288B71 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x972BC8u);  // 00288B75 mulss xmm0, [0x00972BC8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x44u);  // 00288B7D addss xmm0, [ebx+0x44]
    W32(c.ebx + 0x44u, c.xmm[0].u[0]);  // 00288B82 movss [ebx+0x44], xmm0
    LoadSS(c, 1, R32(0x972BD4u));  // 00288B87 movss xmm1, dword ptr [0x00972BD4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x947D60u);  // 00288B8F mulss xmm1, [0x00947D60]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00288B97 addss xmm1, xmm0
    W32(c.ebx + 0x44u, c.xmm[1].u[0]);  // 00288B9B movss [ebx+0x44], xmm1
    LoadSS(c, 0, R32(0x972BE0u));  // 00288BA0 movss xmm0, dword ptr [0x00972BE0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9489C0u);  // 00288BA8 mulss xmm0, [0x009489C0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00288BB0 addss xmm0, xmm1
    W32(c.ebx + 0x44u, c.xmm[0].u[0]);  // 00288BB4 movss [ebx+0x44], xmm0
    if (ua != 0) {  // 00288BB9 jz 0x00288BC4
        Push(c, c.ebx);  // 00288BBB push ebx
        CallAt(c, 0x002387E0, 0x00288BC1);  // 00288BBC call 0x002387E0
        c.esp = c.esp + 0x4u;  // 00288BC1 add esp, 0x04
    }
    LoadSS(c, 0, R32(c.ebx + 0x3Cu));  // 00288BC4 movss xmm0, dword ptr [ebx+0x3C]
    ua = uint32_t(R8(0x98F1D0u)); ub = 0x1u;
    W32(0x972FD8u, c.xmm[0].u[0]);  // 00288BD0 movss [0x00972FD8], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x40u));  // 00288BD8 movss xmm0, dword ptr [ebx+0x40]
    W32(0x972FDCu, c.xmm[0].u[0]);  // 00288BDD movss [0x00972FDC], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x44u));  // 00288BE5 movss xmm0, dword ptr [ebx+0x44]
    W32(0x972FE0u, c.xmm[0].u[0]);  // 00288BEA movss [0x00972FE0], xmm0
    LoadSS(c, 0, R32(c.edi));  // 00288BF2 movss xmm0, dword ptr [edi]
    W32(0x972FE4u, c.xmm[0].u[0]);  // 00288BF6 movss [0x00972FE4], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00288BFE movss xmm0, dword ptr [edi+0x04]
    W32(0x972FE8u, c.xmm[0].u[0]);  // 00288C03 movss [0x00972FE8], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00288C0B movss xmm0, dword ptr [edi+0x08]
    W32(0x972FECu, c.xmm[0].u[0]);  // 00288C10 movss [0x00972FEC], xmm0
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 00288C18 movss xmm0, dword ptr [edi+0x0C]
    W32(0x972FF0u, c.xmm[0].u[0]);  // 00288C1D movss [0x00972FF0], xmm0
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 00288C25 movss xmm0, dword ptr [edi+0x10]
    W32(0x972FF4u, c.xmm[0].u[0]);  // 00288C2A movss [0x00972FF4], xmm0
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 00288C32 movss xmm0, dword ptr [edi+0x14]
    W32(0x972FF8u, c.xmm[0].u[0]);  // 00288C37 movss [0x00972FF8], xmm0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 00288C3F movss xmm0, dword ptr [edi+0x18]
    W32(0x972FFCu, c.xmm[0].u[0]);  // 00288C44 movss [0x00972FFC], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 00288C4C movss xmm0, dword ptr [edi+0x1C]
    W32(0x973000u, c.xmm[0].u[0]);  // 00288C51 movss [0x00973000], xmm0
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 00288C59 movss xmm0, dword ptr [edi+0x20]
    W32(0x973004u, c.xmm[0].u[0]);  // 00288C5E movss [0x00973004], xmm0
    if ((ua & ub) == 0) {  // 00288C66 jnz 0x00288C84
        c.eax = R32(0x98F1D0u);  // 00288C68 mov eax, [0x0098F1D0]
        c.eax = c.eax | 0x1u;  // 00288C6D or eax, 0x01
        c.edx = 0x8387B8u;  // 00288C70 mov edx, 0x8387B8
        W32(0x98F1D0u, c.eax);  // 00288C75 mov [0x0098F1D0], eax
        CallAt(c, 0x00292FE0, 0x00288C7F);  // 00288C7A call 0x00292FE0
        W32(0x98F1CCu, c.eax);  // 00288C7F mov [0x0098F1CC], eax
    }
    c.ebp = R32(c.ebp);  // 00288C84 mov ebp, [ebp]
    c.esi = R32(0x98F1CCu);  // 00288C87 mov esi, [0x0098F1CC]
    c.eax = c.ebp;  // 00288C8D mov eax, ebp
    CallAt(c, 0x0023AEA0, 0x00288C94);  // 00288C8F call 0x0023AEA0
    if (int32_t(c.eax) <= int32_t(0xFFFFFFFFu)) goto loc_00288D70;  // 00288C97 jle 0x00288D70
    c.edx = R32(c.ebp + 0x20u);  // 00288C9D mov edx, [ebp+0x20]
    if (c.edx != 0) {  // 00288CA2 jz 0x00288CAF
        c.ecx = uint32_t(R8(c.ebp + 0x60u));  // 00288CA4 movzx ecx, byte ptr [ebp+0x60]
        c.ecx = c.ecx << 6u;  // 00288CA8 shl ecx, 0x06
        c.edx = c.ecx + c.edx * 1 + 0x30u;  // 00288CAB lea edx, [ecx+edx*1+0x30]
    }
    LoadSS(c, 0, R32(c.edi));  // 00288CAF movss xmm0, dword ptr [edi]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00288CB3 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x18u));  // 00288CB9 movss xmm0, dword ptr [ebx+0x18]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00288CBE movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1Cu));  // 00288CC4 movss xmm0, dword ptr [ebx+0x1C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00288CC9 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x20u));  // 00288CCF movss xmm0, dword ptr [ebx+0x20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00288CD4 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x24u));  // 00288CDA movss xmm0, dword ptr [ebx+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00288CDF movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x28u));  // 00288CE5 movss xmm0, dword ptr [ebx+0x28]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00288CEA movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x2Cu));  // 00288CF0 movss xmm0, dword ptr [ebx+0x2C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00288CF5 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x30u));  // 00288CFB movss xmm0, dword ptr [ebx+0x30]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00288D00 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x34u));  // 00288D06 movss xmm0, dword ptr [ebx+0x34]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00288D0B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x3Cu));  // 00288D11 movss xmm0, dword ptr [ebx+0x3C]
    c.ecx = c.eax;  // 00288D16 mov ecx, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00288D18 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x40u));  // 00288D1E movss xmm0, dword ptr [ebx+0x40]
    c.ecx = c.ecx << 6u;  // 00288D23 shl ecx, 0x06
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00288D26 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x44u));  // 00288D2C movss xmm0, dword ptr [ebx+0x44]
    c.ecx = c.ecx + c.edx;  // 00288D31 add ecx, edx
    c.edx = c.esp + 0x44u;  // 00288D33 lea edx, [esp+0x44]
    c.eax = c.esp + 0x14u;  // 00288D37 lea eax, [esp+0x14]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00288D3B movss [esp+0x40], xmm0
    CallAt(c, 0x00295060, 0x00288D46);  // 00288D41 call 0x00295060
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 00288D46 movss xmm0, dword ptr [esp+0x74]
    W32(0x94A4D8u, c.xmm[0].u[0]);  // 00288D4C movss [0x0094A4D8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00288D54 movss xmm0, dword ptr [esp+0x78]
    W32(0x94A4DCu, c.xmm[0].u[0]);  // 00288D5A movss [0x0094A4DC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 00288D62 movss xmm0, dword ptr [esp+0x7C]
    W32(0x94A4E0u, c.xmm[0].u[0]);  // 00288D68 movss [0x0094A4E0], xmm0
loc_00288D70:
    c.ebx = Pop(c);  // 00288D70 pop ebx
loc_00288D71:
    c.edi = Pop(c);  // 00288D71 pop edi
    c.esi = Pop(c);  // 00288D72 pop esi
    c.ebp = Pop(c);  // 00288D73 pop ebp
    c.esp = c.esp + 0x74u;  // 00288D74 add esp, 0x74
    return Ret(c);  // 00288D77 ret
}
}  // namespace decomp

DECOMP_FUNC(00288850) { decomp::CG_AddPlayerWeapon(ctx); }
