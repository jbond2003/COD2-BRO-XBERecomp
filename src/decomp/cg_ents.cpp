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
