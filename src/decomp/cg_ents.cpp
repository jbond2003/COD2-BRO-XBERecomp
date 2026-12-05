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
