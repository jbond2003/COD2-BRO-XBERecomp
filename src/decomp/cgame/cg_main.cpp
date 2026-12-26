// cgame / cg_main: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <optional>

// ---- from cg_com_small3.cpp ----
// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_Error (00277630): Com_Error (ERR_DROP) with the formatted text.
void CG_Error(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.esp = c.esp - 0x400u;
    c.eax = c.esp + 0x408u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x0027764D);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x00277659);
    c.esp = c.esp + 0x414u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00277630) { decomp::CG_Error(ctx); }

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
constexpr uint32_t kAddRefEntityToScene = 0x00238820;  // R_AddRefEntityToScene(esi refEntity, -1)
constexpr uint32_t kError = 0x00277630;               // CG_Error(format, ...)
constexpr uint32_t kEntityEvent = 0x00289790;         // CG_EntityEvent(eax event, ecx cent, ebx 1 for the player's)
constexpr uint32_t kEntityPreEvent = 0x0028A5E0;      // CG_EntityPreEvent(eax event, ecx cent)

// how far to start in the queue: from the handled count, not past the sequence and at most 4 back
int32_t EventStart(uint32_t cent, uint32_t handled) {
    const int32_t sequence = at<int32_t>(cent, 0xB0);
    if (Wrap(uint32_t(sequence) - at<uint32_t>(cent, handled)) < 0) at<int32_t>(cent, handled) = 0;
    if (Wrap(uint32_t(sequence) - at<uint32_t>(cent, handled)) > 4)
        at<int32_t>(cent, handled) = Wrap(uint32_t(sequence) - 4);
    return at<int32_t>(cent, handled);
}
}  // namespace
void CG_CheckEvents(uint32_t cent, uint32_t edi);
void CG_CheckEntityPreEvents(uint32_t cent, uint32_t ebx, uint32_t edi);
void CG_CheckPlayerstateEvents(uint32_t flags, uint32_t old_flags, uint32_t ops, uint32_t ps);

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

// a solid entity's cent from its handle in cg_solidEntities, 0 when the handle is stale or out of range
uint32_t SolidEntityCent(uint32_t i) {
    const uint32_t handle = title_global<uint32_t>(0x00974810 + i * 4);
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(kEntities + 4 + uint32_t(index) * 8)) return 0;
    return title_global<uint32_t>(kEntities + uint32_t(index) * 8);
}
}  // namespace
void CG_SetNextSnap(uint32_t snap);
void CG_TransitionSnapshot();
uint32_t CG_ReadNextSnapshot();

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

}  // namespace

DECOMP_FUNC(00275A30) {
    decomp::CG_InitLocalEntities();
    decomp::ReturnCdecl(ctx);
}

// the local entity in edi
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// a local entity that disappears once the view comes nearer than its distance (+0x34) to its origin (+0x78): freed
// then, else its refEntity (+0x3c) is added to the scene
static void CG_AddNearCulledLocalEntity(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.edi + 0x78u)));  // 00279530 fld [edi+0x78]
    Push(c, c.esi);  // 00279533 push esi
    { uint32_t ea = (uint32_t)(0x972BB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00279534 fsub [0x00972BB0]
    c.esi = c.edi + 0x3Cu;  // 0027953A lea esi, [edi+0x3C]
    x87_push(c, double(F(c.esi + 0x40u)));  // 0027953D fld [esi+0x40]
    { uint32_t ea = (uint32_t)(0x972BB4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00279540 fsub [0x00972BB4]
    x87_push(c, double(F(c.esi + 0x44u)));  // 00279546 fld [esi+0x44]
    { uint32_t ea = (uint32_t)(0x972BB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00279549 fsub [0x00972BB8]
    { double v = ST(c, 0); x87_push(c, v); }  // 0027954F fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00279551 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00279553 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00279555 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00279557 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 00279559 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027955B fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0027955D faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027955F fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00279561 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00279563 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00279565 fstp st0
    x87_push(c, double(F(c.edi + 0x34u)));  // 00279567 fld [edi+0x34]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027956A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027956C fstp st0
    if (da > db) {  // 0027956E jbe 0x002795A2
        if (R32(c.edi) == 0x0u) {  // 00279573 jnz 0x00279582
            Push(c, 0x839910u);  // 00279575 push 0x839910
            CallAt(c, 0x00277630, 0x0027957F);  // 0027957A call 0x00277630
            c.esp = c.esp + 0x4u;  // 0027957F add esp, 0x04
        }
        c.ecx = R32(c.edi + 0x4u);  // 00279582 mov ecx, [edi+0x04]
        c.eax = R32(c.edi);  // 00279585 mov eax, [edi]
        W32(c.eax + 0x4u, c.ecx);  // 00279587 mov [eax+0x04], ecx
        c.edx = R32(c.edi + 0x4u);  // 0027958A mov edx, [edi+0x04]
        c.eax = R32(c.edi);  // 0027958D mov eax, [edi]
        c.ecx = R32(0x94C9D8u);  // 0027958F mov ecx, [0x0094C9D8]
        W32(c.edx, c.eax);  // 00279595 mov [edx], eax
        W32(c.edi + 0x4u, c.ecx);  // 00279597 mov [edi+0x04], ecx
        W32(0x94C9D8u, c.edi);  // 0027959A mov [0x0094C9D8], edi
        c.esi = Pop(c);  // 002795A0 pop esi
        return Ret(c);  // 002795A1 ret
    }
    Push(c, 0xFFFFFFFFu);  // 002795A2 push 0xFFFFFFFF
    CallAt(c, 0x00238820, 0x002795A9);  // 002795A4 call 0x00238820
    c.esp = c.esp + 0x4u;  // 002795A9 add esp, 0x04
    c.esi = Pop(c);  // 002795AC pop esi
    return Ret(c);  // 002795AD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00279530) { decomp::exact::CG_AddNearCulledLocalEntity(ctx); }

DECOMP_FUNC(002795D0) {
    ctx.eax = decomp::CG_AllocLocalEntity();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void CG_BuildSolidList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00279380 push esi
    Push(c, c.edi);  // 00279381 push edi
    c.edi = R32(0x97D36Cu);  // 00279382 mov edi, [0x0097D36C]
    c.esi = 0u;  // 00279388 xor esi, esi
    c.edx = 0x97D370u;  // 0027938A mov edx, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 0027938F lea edi, [edi*4+0x97D370]
    ua = c.edi; ub = c.edx;
    W32(0x94AF98u, c.esi);  // 00279398 mov [0x0094AF98], esi
    if (ua == ub) goto loc_002793E6;  // 0027939E jz 0x002793E6
loc_002793A0:
    c.eax = R32(c.edx);  // 002793A0 mov eax, [edx]
    if (c.eax == 0) goto loc_002793D9;  // 002793A4 jz 0x002793D9
    c.ecx = R32(c.eax + 0xACu);  // 002793A6 mov ecx, [eax+0xAC]
    if (c.ecx == 0xFFFFFFu) {  // 002793B2 jnz 0x002793BA
        if ((uint32_t(R8(c.eax + 0x10u)) & 0x2u) != 0) goto loc_002793D9;  // 002793B8 jnz 0x002793D9
    }
    if (uint32_t(R8(c.eax)) == 0x2u) goto loc_002793D9;  // 002793BD jz 0x002793D9
    if (c.ecx == 0) goto loc_002793D9;  // 002793C1 jz 0x002793D9
    if (int32_t(c.esi) >= int32_t(0x400u)) goto loc_002793D9;  // 002793C9 jnl 0x002793D9
    c.eax = R32(c.eax + 0x224u);  // 002793CB mov eax, [eax+0x224]
    W32(c.esi * 4 + 0x974810u, c.eax);  // 002793D1 mov [esi*4+0x974810], eax
    c.esi = c.esi + 1u;  // 002793D8 inc esi
loc_002793D9:
    c.edx = c.edx + 0x4u;  // 002793D9 add edx, 0x04
    if (c.edx != c.edi) goto loc_002793A0;  // 002793DE jnz 0x002793A0
    W32(0x94AF98u, c.esi);  // 002793E0 mov [0x0094AF98], esi
loc_002793E6:
    c.edi = Pop(c);  // 002793E6 pop edi
    c.esi = Pop(c);  // 002793E7 pop esi
    return Ret(c);  // 002793E8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00279380) { decomp::exact::CG_BuildSolidList(ctx); }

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

namespace decomp::exact {
// Q3's CG_ProcessSnapshots: the client's latest snapshot number (0x96016c; going back is an error) and time
// (0x960168 into 0x971aa0); the first snapshot read and set up when there is none; then the interpolation fraction,
// the next snapshot read when there is none after the current one (server time going back is an error), and
// transitions while cg.time is past the next one (or before the current one)
static void CG_ProcessSnapshots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x960168u);  // 0028B220 mov eax, [0x00960168]
    Push(c, c.esi);  // 0028B225 push esi
    c.esi = R32(0x96016Cu);  // 0028B226 mov esi, [0x0096016C]
    W32(0x971AA0u, c.eax);  // 0028B22C mov [0x00971AA0], eax
    c.eax = R32(0x971A9Cu);  // 0028B231 mov eax, [0x00971A9C]
    if (c.esi != c.eax) {  // 0028B238 jz 0x0028B24F
        if (int32_t(c.esi) < int32_t(c.eax)) {  // 0028B23A jnl 0x0028B249
            Push(c, 0x838A94u);  // 0028B23C push 0x838A94
            CallAt(c, 0x00277630, 0x0028B246);  // 0028B241 call 0x00277630
            c.esp = c.esp + 0x4u;  // 0028B246 add esp, 0x04
        }
        W32(0x971A9Cu, c.esi);  // 0028B249 mov [0x00971A9C], esi
    }
    c.edx = R32(0x971AA8u);  // 0028B24F mov edx, [0x00971AA8]
    if (c.edx == 0) {  // 0028B257 jnz 0x0028B272
        CallAt(c, 0x0027C4F0, 0x0028B25E);  // 0028B259 call 0x0027C4F0
        c.esi = c.eax;  // 0028B25E mov esi, eax
        CallAt(c, 0x0027E2F0, 0x0028B265);  // 0028B260 call 0x0027E2F0
        c.eax = c.esi;  // 0028B265 mov eax, esi
        CallAt(c, 0x0028AAA0, 0x0028B26C);  // 0028B267 call 0x0028AAA0
        c.esi = Pop(c);  // 0028B26C pop esi
        return Jump(c, 0x0028ABD0);  // 0028B26D jmp 0x0028ABD0
    }
    c.ecx = R32(0x971AACu);  // 0028B272 mov ecx, [0x00971AAC]
    c.eax = R32(c.ecx + 0x4u);  // 0028B278 mov eax, [ecx+0x04]
    c.esi = R32(c.edx + 0x4u);  // 0028B27B mov esi, [edx+0x04]
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0028B27E sub eax, esi
    c.ecx = R32(0x97253Cu);  // 0028B280 mov ecx, [0x0097253C]
    if (ua == ub) {  // 0028B286 jnz 0x0028B295
        c.xmm[0] = X86Xmm{};  // 0028B288 xorps xmm0, xmm0
        W32(0x972530u, c.xmm[0].u[0]);  // 0028B28B movss [0x00972530], xmm0
        goto loc_0028B2C0;  // 0028B293 jmp 0x0028B2C0
    }
    Push(c, c.edi);  // 0028B295 push edi
    c.edi = c.ecx;  // 0028B296 mov edi, ecx
    c.edi = c.edi - c.esi;  // 0028B298 sub edi, esi
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0028B29A cvtsi2ss xmm0, edi
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0028B29E cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0028B2A2 divss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 0028B2A6 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(0x972530u, c.xmm[0].u[0]);  // 0028B2AC movss [0x00972530], xmm0
    c.edi = Pop(c);  // 0028B2B4 pop edi
    if (!(fa > fb)) goto loc_0028B2C0;  // 0028B2B5 jbe 0x0028B2C0
    W32(0x972530u, c.xmm[1].u[0]);  // 0028B2B7 movss [0x00972530], xmm1
loc_0028B2C0:
    if (R32(0x971AACu) == c.edx) {  // 0028B2C6 jnz 0x0028B300
        CallAt(c, 0x0027C4F0, 0x0028B2CD);  // 0028B2C8 call 0x0027C4F0
        c.esi = c.eax;  // 0028B2CD mov esi, eax
        if (c.esi == 0) goto loc_0028B327;  // 0028B2D1 jz 0x0028B327
        c.eax = R32(0x971AA8u);  // 0028B2D3 mov eax, [0x00971AA8]
        c.edx = R32(c.esi + 0x4u);  // 0028B2D8 mov edx, [esi+0x04]
        ua = c.edx; ub = R32(c.eax + 0x4u);
        c.edx = c.edx - R32(c.eax + 0x4u);  // 0028B2DB sub edx, [eax+0x04]
        if (int32_t(ua - ub) < 0) {  // 0028B2DE jns 0x0028B2ED
            Push(c, 0x838A64u);  // 0028B2E0 push 0x838A64
            CallAt(c, 0x00277630, 0x0028B2EA);  // 0028B2E5 call 0x00277630
            c.esp = c.esp + 0x4u;  // 0028B2EA add esp, 0x04
        }
        c.eax = c.esi;  // 0028B2ED mov eax, esi
        CallAt(c, 0x0028AAA0, 0x0028B2F4);  // 0028B2EF call 0x0028AAA0
        c.ecx = R32(0x97253Cu);  // 0028B2F4 mov ecx, [0x0097253C]
        c.edx = R32(0x971AA8u);  // 0028B2FA mov edx, [0x00971AA8]
    }
    c.esi = R32(c.edx + 0x4u);  // 0028B300 mov esi, [edx+0x04]
    c.eax = c.ecx;  // 0028B303 mov eax, ecx
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0028B305 sub eax, esi
    if (int32_t(ua - ub) >= 0) {  // 0028B307 js 0x0028B314
        c.edx = R32(0x971AACu);  // 0028B309 mov edx, [0x00971AAC]
        ua = c.ecx; ub = R32(c.edx + 0x4u);
        c.ecx = c.ecx - R32(c.edx + 0x4u);  // 0028B30F sub ecx, [edx+0x04]
        if (int32_t(ua - ub) < 0) goto loc_0028B327;  // 0028B312 js 0x0028B327
    }
    CallAt(c, 0x0028ABD0, 0x0028B319);  // 0028B314 call 0x0028ABD0
    c.ecx = R32(0x97253Cu);  // 0028B319 mov ecx, [0x0097253C]
    c.edx = R32(0x971AA8u);  // 0028B31F mov edx, [0x00971AA8]
    goto loc_0028B2C0;  // 0028B325 jmp 0x0028B2C0
loc_0028B327:
    c.esi = Pop(c);  // 0028B327 pop esi
    return Ret(c);  // 0028B328 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028B220) { decomp::exact::CG_ProcessSnapshots(ctx); }

// start, mins, maxs, end, skip, mask, capsule and the trace on the stack
DECOMP_FUNC(00286950) {
    decomp::CG_ClipMoveToEntities(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                  int32_t(decomp::Arg(ctx, 4)), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6),
                                  decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

// result, start, mins, maxs, end, skip and mask on the stack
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
// Q3's CG_Trace: the world and the solid entities, entity boxes as capsules
static void CG_Trace(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00286C60 push ebp
    c.ebp = c.esp;  // 00286C61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00286C63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 00286C66 sub esp, 0x44
    Push(c, c.ebx);  // 00286C69 push ebx
    c.ebx = R32(c.ebp + 0x18u);  // 00286C6A mov ebx, [ebp+0x18]
    Push(c, c.esi);  // 00286C6D push esi
    c.esi = R32(c.ebp + 0x20u);  // 00286C6E mov esi, [ebp+0x20]
    Push(c, c.edi);  // 00286C71 push edi
    c.edi = R32(c.ebp + 0x10u);  // 00286C72 mov edi, [ebp+0x10]
    c.eax = 0u;  // 00286C75 xor eax, eax
    Push(c, c.eax);  // 00286C77 push eax
    Push(c, c.esi);  // 00286C78 push esi
    Push(c, c.eax);  // 00286C79 push eax
    Push(c, c.edi);  // 00286C7A push edi
    W32(c.esp + 0x50u, c.eax);  // 00286C7B mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.eax);  // 00286C7F mov [esp+0x54], eax
    c.eax = R32(c.ebp + 0xCu);  // 00286C83 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00286C86 push ebx
    Push(c, c.eax);  // 00286C87 push eax
    c.ecx = c.esp + 0x28u;  // 00286C88 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00286C8C push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 00286C8D mov ecx, [ebp+0x14]
    c.eax = 0u;  // 00286C90 xor eax, eax
    CallAt(c, 0x002E5030, 0x00286C97);  // 00286C92 call 0x002E5030
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00286C97 fld [esp+0x4C]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00286C9B fld [0x0083EB10]
    c.esp = c.esp + 0x1Cu;  // 00286CA1 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00286CA4 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00286CA6 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00286CA8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00286CAC jnp 0x00286CBF
        c.edx = R32(0x95F534u);  // 00286CAE mov edx, [0x0095F534]
        c.eax = R32(c.edx + 0x8u);  // 00286CB4 mov eax, [edx+0x08]
        c.eax = R32(c.eax + 0x224u);  // 00286CB7 mov eax, [eax+0x224]
        goto loc_00286CC1;  // 00286CBD jmp 0x00286CC1
    }
    c.eax = 0u;  // 00286CBF xor eax, eax
loc_00286CC1:
    c.edx = R32(c.ebp + 0x1Cu);  // 00286CC1 mov edx, [ebp+0x1C]
    c.ecx = c.esp + 0x10u;  // 00286CC4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00286CC8 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 00286CC9 mov ecx, [ebp+0x0C]
    Push(c, 0x1u);  // 00286CCC push 0x01
    Push(c, c.esi);  // 00286CCE push esi
    Push(c, c.edx);  // 00286CCF push edx
    W32(c.esp + 0x50u, c.eax);  // 00286CD0 mov [esp+0x50], eax
    c.eax = R32(c.ebp + 0x14u);  // 00286CD4 mov eax, [ebp+0x14]
    Push(c, c.ebx);  // 00286CD7 push ebx
    Push(c, c.eax);  // 00286CD8 push eax
    Push(c, c.edi);  // 00286CD9 push edi
    Push(c, c.ecx);  // 00286CDA push ecx
    CallAt(c, 0x00286950, 0x00286CE0);  // 00286CDB call 0x00286950
    c.edi = R32(c.ebp + 0x8u);  // 00286CE0 mov edi, [ebp+0x08]
    c.esp = c.esp + 0x20u;  // 00286CE3 add esp, 0x20
    c.ecx = 0x10u;  // 00286CE6 mov ecx, 0x10
    c.esi = c.esp + 0x10u;  // 00286CEB lea esi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 00286CEF rep movsd
    c.edi = Pop(c);  // 00286CF1 pop edi
    c.esi = Pop(c);  // 00286CF2 pop esi
    c.ebx = Pop(c);  // 00286CF3 pop ebx
    c.esp = c.ebp;  // 00286CF4 mov esp, ebp
    c.ebp = Pop(c);  // 00286CF6 pop ebp
    return Ret(c);  // 00286CF7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00286C60) { decomp::exact::CG_Trace(ctx); }

// the mask in eax, the end in ecx; result, start, mins, maxs and skip on the stack
DECOMP_FUNC(00286D00) {
    decomp::CG_TracePoint(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                          decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the item in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void CG_ItemPickup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.ecx;  // 0027CD20 mov eax, ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 0027CD22 imul eax, eax, 0x34
    ua = R32(c.eax + 0x96BD34u); ub = 0x1u;
    W32(0x972ECCu, c.ecx);  // 0027CD2C mov [0x00972ECC], ecx
    c.ecx = R32(0x97253Cu);  // 0027CD32 mov ecx, [0x0097253C]
    Push(c, c.esi);  // 0027CD38 push esi
    c.esi = R32(c.eax + 0x96BD38u);  // 0027CD39 mov esi, [eax+0x96BD38]
    W32(0x972ED0u, c.ecx);  // 0027CD3F mov [0x00972ED0], ecx
    W32(0x972ED4u, c.ecx);  // 0027CD45 mov [0x00972ED4], ecx
    if (ua != ub) goto loc_0027CDB4;  // 0027CD4B jnz 0x0027CDB4
    c.eax = R32(0x947FA4u);  // 0027CD4D mov eax, [0x00947FA4]
    if (c.eax != 0) goto loc_0027CDB4;  // 0027CD54 jnz 0x0027CDB4
    Push(c, c.ebx);  // 0027CD56 push ebx
    Push(c, c.ecx);  // 0027CD57 push ecx
    Push(c, 0x82DED4u);  // 0027CD58 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027CD62);  // 0027CD5D call 0x002A93D0
    Push(c, 0x1u);  // 0027CD62 push 0x01
    Push(c, c.eax);  // 0027CD64 push eax
    c.eax = R32(0x94C230u);  // 0027CD65 mov eax, [0x0094C230]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 0027CD6A imul eax, eax, 0x2C
    c.ecx = R32(c.eax + 0x940A10u);  // 0027CD6D mov ecx, [eax+0x940A10]
    Push(c, c.ecx);  // 0027CD73 push ecx
    CallAt(c, 0x0029C030, 0x0027CD79);  // 0027CD74 call 0x0029C030
    c.ebx = 0x94C230u;  // 0027CD79 mov ebx, 0x94C230
    CallAt(c, 0x00296EC0, 0x0027CD83);  // 0027CD7E call 0x00296EC0
    Push(c, c.esi);  // 0027CD83 push esi
    Push(c, 0x82DED4u);  // 0027CD84 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027CD8E);  // 0027CD89 call 0x002A93D0
    c.edx = R32(0x947F98u);  // 0027CD8E mov edx, [0x00947F98]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 0027CD94 imul edx, edx, 0x2C
    Push(c, 0x1u);  // 0027CD97 push 0x01
    Push(c, c.eax);  // 0027CD99 push eax
    c.eax = R32(c.edx + 0x940A10u);  // 0027CD9A mov eax, [edx+0x940A10]
    Push(c, c.eax);  // 0027CDA0 push eax
    CallAt(c, 0x0029C030, 0x0027CDA6);  // 0027CDA1 call 0x0029C030
    c.esp = c.esp + 0x28u;  // 0027CDA6 add esp, 0x28
    c.ebx = 0x947F98u;  // 0027CDA9 mov ebx, 0x947F98
    CallAt(c, 0x00296EC0, 0x0027CDB3);  // 0027CDAE call 0x00296EC0
    c.ebx = Pop(c);  // 0027CDB3 pop ebx
loc_0027CDB4:
    c.esi = Pop(c);  // 0027CDB4 pop esi
    return Ret(c);  // 0027CDB5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027CD20) { decomp::exact::CG_ItemPickup(ctx); }

namespace decomp::exact {
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// CG_PredictPlayerState: the local player's state (cg.predictedPlayerState 0x972550) run forward from the latest
// snapshot through the user commands not yet acknowledged (Pmove 0x2e5530 on pm 0x9746d0), the error from a moving
// platform decayed (cg_errorDecay 0x94b9c8), then the damage feedback, ammo check and the state's transition
static void CG_PredictPlayerState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0028ACC0 push ebp
    c.ebp = c.esp;  // 0028ACC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0028ACC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 0028ACC6 sub esp, 0xB4
    c.eax = R32(0x972AD0u);  // 0028ACCC mov eax, [0x00972AD0]
    ua = c.eax;
    Push(c, c.ebx);  // 0028ACD3 push ebx
    Push(c, c.esi);  // 0028ACD4 push esi
    Push(c, c.edi);  // 0028ACD5 push edi
    if (ua == 0) {  // 0028ACD6 jnz 0x0028AD0B
        c.esi = R32(0x971AA8u);  // 0028ACD8 mov esi, [0x00971AA8]
        W32(0x972AD0u, 0x1u);  // 0028ACDE mov dword ptr [0x00972AD0], 0x01
        c.esi = c.esi + 0x10u;  // 0028ACE8 add esi, 0x10
        c.ecx = 0x148u;  // 0028ACEB mov ecx, 0x148
        c.edi = 0x972550u;  // 0028ACF0 mov edi, 0x972550
        x86_rep_movs(c, kernel::g_base, 4);  // 0028ACF5 rep movsd
        c.eax = R32(0x9725D0u);  // 0028ACF7 mov eax, [0x009725D0]
        c.ecx = R32(0x95F4D8u);  // 0028ACFC mov ecx, [0x0095F4D8]
        c.edx = R32(c.ecx + c.eax * 4);  // 0028AD02 mov edx, [ecx+eax*4]
        W32(0x972ACCu, c.edx);  // 0028AD05 mov [0x00972ACC], edx
    }
    c.eax = R32(0x94B66Cu);  // 0028AD0B mov eax, [0x0094B66C]
    if (c.eax != 0) {  // 0028AD12 jz 0x0028AD25
        Push(c, 0x1u);  // 0028AD14 push 0x01
        CallAt(c, 0x00287D60, 0x0028AD1B);  // 0028AD16 call 0x00287D60
        c.esp = c.esp + 0x4u;  // 0028AD1B add esp, 0x04
        c.edi = Pop(c);  // 0028AD1E pop edi
        c.esi = Pop(c);  // 0028AD1F pop esi
        c.ebx = Pop(c);  // 0028AD20 pop ebx
        c.esp = c.ebp;  // 0028AD21 mov esp, ebp
        c.ebp = Pop(c);  // 0028AD23 pop ebp
        return Ret(c);  // 0028AD24 ret
    }
    c.ebx = R32(0x972574u);  // 0028AD25 mov ebx, [0x00972574]
    c.eax = 0x286C60u;  // 0028AD2B mov eax, 0x286C60
    W32(0x974800u, c.eax);  // 0028AD30 mov [0x00974800], eax
    W32(0x974804u, c.eax);  // 0028AD35 mov [0x00974804], eax
    W32(0x974808u, c.eax);  // 0028AD3A mov [0x00974808], eax
    c.eax = 0u;  // 0028AD3F xor eax, eax
    ua = c.ebx; ub = 0x4u;
    c.ebx = R32(0x9622ACu);  // 0028AD44 mov ebx, [0x009622AC]
    SetLow8(c.eax, (int32_t(ua) < int32_t(ub)) ? 1u : 0u);  // 0028AD4A setl al
    c.edx = c.esp + 0x94u;  // 0028AD4D lea edx, [esp+0x94]
    W32(0x9746D0u, 0x972550u);  // 0028AD54 mov dword ptr [0x009746D0], 0x972550
    W32(0x97480Cu, 0x281FA0u);  // 0028AD5E mov dword ptr [0x0097480C], 0x281FA0
    W32(c.esp + 0x1Cu, c.ebx);  // 0028AD68 mov [esp+0x1C], ebx
    c.eax = c.eax - 1u;  // 0028AD6C dec eax
    c.eax = c.eax & 0xFDFF4000u;  // 0028AD6D and eax, 0xFDFF4000
    c.eax = c.eax + 0x381C011u;  // 0028AD72 add eax, 0x381C011
    W32(0x97472Cu, c.eax);  // 0028AD77 mov [0x0097472C], eax
    c.eax = c.ebx;  // 0028AD7C mov eax, ebx
    CallAt(c, 0x002AC630, 0x0028AD83);  // 0028AD7E call 0x002AC630
    if (c.eax == 0) goto loc_0028B20D;  // 0028AD85 jz 0x0028B20D
    c.ecx = R32(0x972570u);  // 0028AD8B mov ecx, [0x00972570]
    LoadSS(c, 0, R32(0x972550u));  // 0028AD91 movss xmm0, dword ptr [0x00972550]
    c.edx = R32(0x972610u);  // 0028AD99 mov edx, [0x00972610]
    W32(c.esp + 0x30u, c.ecx);  // 0028AD9F mov [esp+0x30], ecx
    c.ecx = 0xFu;  // 0028ADA3 mov ecx, 0x0F
    c.esi = 0x972614u;  // 0028ADA8 mov esi, 0x972614
    c.edi = c.esp + 0x58u;  // 0028ADAD lea edi, [esp+0x58]
    x86_rep_movs(c, kernel::g_base, 4);  // 0028ADB1 rep movsd
    c.esi = R32(0x971AACu);  // 0028ADB3 mov esi, [0x00971AAC]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0028ADB9 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x972554u));  // 0028ADBF movss xmm0, dword ptr [0x00972554]
    c.esi = c.esi + 0x10u;  // 0028ADC7 add esi, 0x10
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0028ADCA movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x972558u));  // 0028ADD0 movss xmm0, dword ptr [0x00972558]
    c.ecx = 0x148u;  // 0028ADD8 mov ecx, 0x148
    c.edi = 0x972550u;  // 0028ADDD mov edi, 0x972550
    x86_rep_movs(c, kernel::g_base, 4);  // 0028ADE2 rep movsd
    c.eax = R32(0x971AACu);  // 0028ADE4 mov eax, [0x00971AAC]
    c.ecx = R32(c.eax + 0x4u);  // 0028ADE9 mov ecx, [eax+0x04]
    c.eax = R32(0x972574u);  // 0028ADEC mov eax, [0x00972574]
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0028ADF4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 0028ADFA mov [esp+0x2C], edx
    W32(0x972544u, c.ecx);  // 0028ADFE mov [0x00972544], ecx
    if (ua != ub) {  // 0028AE04 jz 0x0028AE0B
        if (c.eax != 0x5u) goto loc_0028AE15;  // 0028AE09 jnz 0x0028AE15
    }
    Push(c, 0x0u);  // 0028AE0B push 0x00
    CallAt(c, 0x00287D60, 0x0028AE12);  // 0028AE0D call 0x00287D60
    c.esp = c.esp + 0x4u;  // 0028AE12 add esp, 0x04
loc_0028AE15:
    c.eax = R32(0x95F4D8u);  // 0028AE15 mov eax, [0x0095F4D8]
    c.edx = R32(0x9725D0u);  // 0028AE1A mov edx, [0x009725D0]
    c.ecx = R32(c.eax + c.edx * 4);  // 0028AE20 mov ecx, [eax+edx*4]
    c.eax = R32(0x948AE4u);  // 0028AE23 mov eax, [0x00948AE4]
    ua = c.eax; ub = 0x8u;
    W32(0x972ACCu, c.ecx);  // 0028AE2B mov [0x00972ACC], ecx
    if (int32_t(ua) < int32_t(ub)) {  // 0028AE31 jnl 0x0028AE62
        c.edx = R32(0x948AD8u);  // 0028AE33 mov edx, [0x00948AD8]
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 0028AE39 imul edx, edx, 0x2C
        c.eax = R32(c.edx + 0x940A10u);  // 0028AE3C mov eax, [edx+0x940A10]
        Push(c, 0x1u);  // 0028AE42 push 0x01
        Push(c, 0x839454u);  // 0028AE44 push 0x839454
        Push(c, c.eax);  // 0028AE49 push eax
        CallAt(c, 0x0029C030, 0x0028AE4F);  // 0028AE4A call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0028AE4F add esp, 0x0C
        c.ebx = 0x948AD8u;  // 0028AE52 mov ebx, 0x948AD8
        CallAt(c, 0x00296EC0, 0x0028AE5C);  // 0028AE57 call 0x00296EC0
        c.ebx = R32(c.esp + 0x1Cu);  // 0028AE5C mov ebx, [esp+0x1C]
        goto loc_0028AE79;  // 0028AE60 jmp 0x0028AE79
    }
    if (int32_t(c.eax) <= int32_t(0x21u)) goto loc_0028AE79;  // 0028AE65 jle 0x0028AE79
    Push(c, 0x948AD8u);  // 0028AE67 push 0x948AD8
    c.eax = 0x838CA4u;  // 0028AE6C mov eax, 0x838CA4
    CallAt(c, 0x0029FE40, 0x0028AE76);  // 0028AE71 call 0x0029FE40
    c.esp = c.esp + 0x4u;  // 0028AE76 add esp, 0x04
loc_0028AE79:
    c.eax = R32(c.esp + 0x1Cu);  // 0028AE79 mov eax, [esp+0x1C]
    c.ecx = R32(0x94BE4Cu);  // 0028AE7D mov ecx, [0x0094BE4C]
    c.edx = R32(0x948AE4u);  // 0028AE83 mov edx, [0x00948AE4]
    c.ebx = c.ebx + 0xFFFFFFC1u;  // 0028AE89 add ebx, 0xFFFFFFC1
    ua = c.ebx; ub = c.eax;
    W32(0x9747F8u, c.ecx);  // 0028AE8E mov [0x009747F8], ecx
    W32(0x9747FCu, c.edx);  // 0028AE94 mov [0x009747FC], edx
    W32(c.esp + 0xCu, 0x0u);  // 0028AE9A mov dword ptr [esp+0x0C], 0x00
    if (int32_t(ua) > int32_t(ub)) goto loc_0028B20D;  // 0028AEA2 jnle 0x0028B20D
    goto loc_0028AEB0;  // 0028AEA8 jmp 0x0028AEB0
loc_0028AEB0:
    c.eax = R32(0x9622ACu);  // 0028AEB0 mov eax, [0x009622AC]
    if (int32_t(c.ebx) > int32_t(c.eax)) {  // 0028AEB7 jle 0x0028AECA
        Push(c, c.eax);  // 0028AEB9 push eax
        Push(c, c.ebx);  // 0028AEBA push ebx
        Push(c, 0x835374u);  // 0028AEBB push 0x835374
        Push(c, 0x1u);  // 0028AEC0 push 0x01
        CallAt(c, 0x002938F0, 0x0028AEC7);  // 0028AEC2 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 0028AEC7 add esp, 0x10
    }
    c.eax = R32(0x9622ACu);  // 0028AECA mov eax, [0x009622AC]
    c.eax = c.eax + 0xFFFFFFC0u;  // 0028AECF add eax, 0xFFFFFFC0
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_0028B169;  // 0028AED4 jle 0x0028B169
    if (int32_t(c.ebx) <= 0) goto loc_0028B169;  // 0028AEDC jle 0x0028B169
    c.esi = c.ebx;  // 0028AEE2 mov esi, ebx
    c.esi = c.esi & 0x3Fu;  // 0028AEE4 and esi, 0x3F
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 0028AEE7 imul esi, esi, 0x2C
    c.esi = c.esi + 0x9617ACu;  // 0028AEEA add esi, 0x9617AC
    c.ecx = 0xBu;  // 0028AEF0 mov ecx, 0x0B
    c.edi = 0x9746D4u;  // 0028AEF5 mov edi, 0x9746D4
    x86_rep_movs(c, kernel::g_base, 4);  // 0028AEFA rep movsd
    c.eax = R32(0x9747F8u);  // 0028AEFC mov eax, [0x009747F8]
    if (c.eax != 0) {  // 0028AF03 jz 0x0028AF21
        c.eax = R32(0x9746D0u);  // 0028AF05 mov eax, [0x009746D0]
        Push(c, 0x286C60u);  // 0028AF0A push 0x286C60
        Push(c, 0x974700u);  // 0028AF0F push 0x974700
        Push(c, 0x9746D4u);  // 0028AF14 push 0x9746D4
        CallAt(c, 0x002E5530, 0x0028AF1E);  // 0028AF19 call 0x002E5530
        c.esp = c.esp + 0xCu;  // 0028AF1E add esp, 0x0C
    }
    c.eax = R32(0x9746D4u);  // 0028AF21 mov eax, [0x009746D4]
    if (int32_t(c.eax) <= int32_t(R32(0x972570u))) goto loc_0028B169;  // 0028AF2C jle 0x0028B169
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x94u))) goto loc_0028B169;  // 0028AF39 jnle 0x0028B169
    c.eax = c.ebx - 0x1u;  // 0028AF3F lea eax, [ebx-0x01]
    c.edx = 0x974700u;  // 0028AF42 mov edx, 0x974700
    CallAt(c, 0x002AC630, 0x0028AF4C);  // 0028AF47 call 0x002AC630
    if (c.eax == 0) goto loc_0028B169;  // 0028AF4E jz 0x0028B169
    c.ecx = R32(0x972570u);  // 0028AF54 mov ecx, [0x00972570]
    if (c.ecx != R32(c.esp + 0x30u)) goto loc_0028B0B5;  // 0028AF5E jnz 0x0028B0B5
    c.eax = R32(0x972540u);  // 0028AF64 mov eax, [0x00972540]
    c.ecx = R32(0x972544u);  // 0028AF69 mov ecx, [0x00972544]
    c.edx = c.esp + 0x34u;  // 0028AF6F lea edx, [esp+0x34]
    Push(c, c.edx);  // 0028AF73 push edx
    c.edx = R32(0x9725B0u);  // 0028AF74 mov edx, [0x009725B0]
    Push(c, c.eax);  // 0028AF7A push eax
    Push(c, c.ecx);  // 0028AF7B push ecx
    Push(c, c.edx);  // 0028AF7C push edx
    Push(c, 0x972550u);  // 0028AF7D push 0x972550
    c.esi = c.esp + 0x54u;  // 0028AF82 lea esi, [esp+0x54]
    CallAt(c, 0x0027FAC0, 0x0028AF8B);  // 0028AF86 call 0x0027FAC0
    x87_push(c, double(F(c.esp + 0x34u)));  // 0028AF8B fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0028AF8F fsub [esp+0x54]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0028AF93 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 0028AF99 mulss xmm0, [0x0083EBD8]
    c.ecx = R32(0x9725A8u);  // 0028AFA1 mov ecx, [0x009725A8]
    FstpF(c, c.esp + 0x24u);  // 0028AFA7 fstp [esp+0x24]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0028AFAB cvttss2si eax, xmm0
    x87_push(c, double(F(c.esp + 0x38u)));  // 0028AFAF fld [esp+0x38]
    c.eax = c.eax & 0xFFFFu;  // 0028AFB3 and eax, 0xFFFF
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0028AFB8 fsub [esp+0x58]
    c.ecx = c.ecx + c.eax;  // 0028AFBC add ecx, eax
    c.esp = c.esp + 0x14u;  // 0028AFBE add esp, 0x14
    W32(0x9725A8u, c.ecx);  // 0028AFC1 mov [0x009725A8], ecx
    FstpF(c, c.esp + 0x14u);  // 0028AFC7 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x28u)));  // 0028AFCB fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0028AFCF fsub [esp+0x48]
    FstpF(c, c.esp + 0x18u);  // 0028AFD3 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0028AFD7 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0028AFDB fmul [esp+0x18]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0028AFDF fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0028AFE3 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0028AFE7 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x10u)));  // 0028AFE9 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0028AFED fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0028AFF1 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x0028AFF8);  // 0028AFF3 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 0028AFF8 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0028AFFC fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 0028B000 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EBF8u)));  // 0028B004 fld [0x0083EBF8]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0028B00A fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0028B00E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0028B010 fstp st0
    if (!(da > db)) goto loc_0028B0B5;  // 0028B012 jbe 0x0028B0B5
    c.eax = R32(0x94B9CCu);  // 0028B018 mov eax, [0x0094B9CC]
    if (c.eax != 0) {  // 0028B01F jz 0x0028B076
        c.ecx = R32(0x97253Cu);  // 0028B021 mov ecx, [0x0097253C]
        c.eax = R32(0x972AD4u);  // 0028B027 mov eax, [0x00972AD4]
        LoadSS(c, 1, R32(0x94B9C8u));  // 0028B02C movss xmm1, dword ptr [0x0094B9C8]
        c.ecx = c.ecx - c.eax;  // 0028B034 sub ecx, eax
        c.xmm[0] = c.xmm[1];  // 0028B036 movaps xmm0, xmm1
        c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0028B039 cvtsi2ss xmm2, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0028B03D subss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0028B041 divss xmm0, xmm1
        c.xmm[1] = X86Xmm{};  // 0028B045 xorps xmm1, xmm1
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0028B04B jbe 0x0028B050
            c.xmm[0] = c.xmm[1];  // 0028B04D movaps xmm0, xmm1
        }
        LoadSS(c, 3, R32(0x972AD8u));  // 0028B050 movss xmm3, dword ptr [0x00972AD8]
        LoadSS(c, 2, R32(0x972ADCu));  // 0028B058 movss xmm2, dword ptr [0x00972ADC]
        LoadSS(c, 1, R32(0x972AE0u));  // 0028B060 movss xmm1, dword ptr [0x00972AE0]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0028B068 mulss xmm3, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0028B06C mulss xmm2, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0028B070 mulss xmm1, xmm0
        goto loc_0028B07F;  // 0028B074 jmp 0x0028B07F
    }
    c.xmm[1] = X86Xmm{};  // 0028B076 xorps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 0028B079 movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 0028B07C movaps xmm3, xmm1
loc_0028B07F:
    c.edx = R32(0x972540u);  // 0028B07F mov edx, [0x00972540]
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.esp + 0x10u);  // 0028B085 addss xmm3, [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x14u);  // 0028B08B addss xmm2, [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x18u);  // 0028B091 addss xmm1, [esp+0x18]
    W32(0x972AD8u, c.xmm[3].u[0]);  // 0028B097 movss [0x00972AD8], xmm3
    W32(0x972ADCu, c.xmm[2].u[0]);  // 0028B09F movss [0x00972ADC], xmm2
    W32(0x972AE0u, c.xmm[1].u[0]);  // 0028B0A7 movss [0x00972AE0], xmm1
    W32(0x972AD4u, c.edx);  // 0028B0AF mov [0x00972AD4], edx
loc_0028B0B5:
    c.eax = R32(0x9747F8u);  // 0028B0B5 mov eax, [0x009747F8]
    ua = c.eax;
    c.eax = R32(0x9746D4u);  // 0028B0BC mov eax, [0x009746D4]
    if (ua != 0) {  // 0028B0C1 jz 0x0028B0D8
        c.ecx = R32(0x948AE4u);  // 0028B0C3 mov ecx, [0x00948AE4]
        c.eax = c.eax + c.ecx * 1 - 0x1u;  // 0028B0C9 lea eax, [eax+ecx*1-0x01]
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0028B0CD cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x28B0CE, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x28B0CE, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x28B0CE, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0028B0CE idiv ecx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 0028B0D0 imul eax, ecx
        W32(0x9746D4u, c.eax);  // 0028B0D3 mov [0x009746D4], eax
    }
    c.ecx = R32(0x94A974u);  // 0028B0D8 mov ecx, [0x0094A974]
    if (c.ecx == 0) goto loc_0028B145;  // 0028B0E0 jz 0x0028B145
    SetLow8(c.ecx, uint32_t(R8(0x9746D9u)));  // 0028B0E2 mov cl, byte ptr [0x009746D9]
    c.edx = R32(0x97470Cu);  // 0028B0E8 mov edx, [0x0097470C]
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0xC0u);  // 0028B0EE and cl, 0xC0
    W8(0x9746D9u, uint8_t((c.ecx & 0xFF)));  // 0028B0F1 mov byte ptr [0x009746D9], cl
    c.ecx = R32(0x974708u);  // 0028B0F7 mov ecx, [0x00974708]
    W32(0x9746DCu, c.ecx);  // 0028B0FD mov [0x009746DC], ecx
    c.ecx = R32(0x974710u);  // 0028B103 mov ecx, [0x00974710]
    W32(0x9746E4u, c.ecx);  // 0028B109 mov [0x009746E4], ecx
    c.ecx = R32(0x972570u);  // 0028B10F mov ecx, [0x00972570]
    c.eax = c.eax - c.ecx;  // 0028B115 sub eax, ecx
    ua = c.eax; ub = 0x1u;
    W8(0x9746D8u, uint8_t(0x0u));  // 0028B11A mov byte ptr [0x009746D8], 0x00
    W8(0x9746E8u, uint8_t(0x0u));  // 0028B121 mov byte ptr [0x009746E8], 0x00
    W8(0x9746E9u, uint8_t(0x0u));  // 0028B128 mov byte ptr [0x009746E9], 0x00
    W8(0x9746EAu, uint8_t(0x0u));  // 0028B12F mov byte ptr [0x009746EA], 0x00
    W32(0x9746E0u, c.edx);  // 0028B136 mov [0x009746E0], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0028B145;  // 0028B13C jle 0x0028B145
    c.ecx = c.ecx + 1u;  // 0028B13E inc ecx
    W32(0x9746D4u, c.ecx);  // 0028B13F mov [0x009746D4], ecx
loc_0028B145:
    c.eax = R32(0x9746D0u);  // 0028B145 mov eax, [0x009746D0]
    Push(c, 0x286C60u);  // 0028B14A push 0x286C60
    Push(c, 0x974700u);  // 0028B14F push 0x974700
    Push(c, 0x9746D4u);  // 0028B154 push 0x9746D4
    CallAt(c, 0x002E5530, 0x0028B15E);  // 0028B159 call 0x002E5530
    c.esp = c.esp + 0xCu;  // 0028B15E add esp, 0x0C
    W32(c.esp + 0xCu, 0x1u);  // 0028B161 mov dword ptr [esp+0x0C], 0x01
loc_0028B169:
    c.eax = R32(c.esp + 0x1Cu);  // 0028B169 mov eax, [esp+0x1C]
    c.ebx = c.ebx + 1u;  // 0028B16D inc ebx
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_0028AEB0;  // 0028B170 jle 0x0028AEB0
    c.eax = R32(c.esp + 0xCu);  // 0028B176 mov eax, [esp+0x0C]
    if (c.eax == 0) goto loc_0028B20D;  // 0028B17C jz 0x0028B20D
    c.eax = R32(0x97253Cu);  // 0028B182 mov eax, [0x0097253C]
    c.ecx = R32(0x972544u);  // 0028B187 mov ecx, [0x00972544]
    c.edx = c.esp + 0x34u;  // 0028B18D lea edx, [esp+0x34]
    Push(c, c.edx);  // 0028B191 push edx
    c.edx = R32(0x9725B0u);  // 0028B192 mov edx, [0x009725B0]
    Push(c, c.eax);  // 0028B198 push eax
    Push(c, c.ecx);  // 0028B199 push ecx
    Push(c, c.edx);  // 0028B19A push edx
    Push(c, 0x972550u);  // 0028B19B push 0x972550
    c.esi = 0x972550u;  // 0028B1A0 mov esi, 0x972550
    CallAt(c, 0x0027FAC0, 0x0028B1AA);  // 0028B1A5 call 0x0027FAC0
    c.eax = R32(0x97263Cu);  // 0028B1AA mov eax, [0x0097263C]
    c.ecx = R32(c.esp + 0x94u);  // 0028B1AF mov ecx, [esp+0x94]
    c.esi = R32(0x972610u);  // 0028B1B6 mov esi, [0x00972610]
    c.esp = c.esp + 0x14u;  // 0028B1BC add esp, 0x14
    if (c.eax == c.ecx) goto loc_0028B1E0;  // 0028B1C1 jz 0x0028B1E0
    c.eax = R32(0x972648u);  // 0028B1C3 mov eax, [0x00972648]
    if (c.eax == 0) goto loc_0028B1E0;  // 0028B1CA jz 0x0028B1E0
    c.ecx = R32(0x972644u);  // 0028B1CC mov ecx, [0x00972644]
    Push(c, c.eax);  // 0028B1D2 push eax
    c.eax = R32(0x972640u);  // 0028B1D3 mov eax, [0x00972640]
    CallAt(c, 0x0027EB80, 0x0028B1DD);  // 0028B1D8 call 0x0027EB80
    c.esp = c.esp + 0x4u;  // 0028B1DD add esp, 0x04
loc_0028B1E0:
    CallAt(c, 0x002793F0, 0x0028B1E5);  // 0028B1E0 call 0x002793F0
    c.edx = R32(c.esp + 0x2Cu);  // 0028B1E5 mov edx, [esp+0x2C]
    c.eax = c.esi;  // 0028B1E9 mov eax, esi
    c.ecx = c.esp + 0x58u;  // 0028B1EB lea ecx, [esp+0x58]
    c.edi = 0x972614u;  // 0028B1EF mov edi, 0x972614
    CallAt(c, 0x0028A440, 0x0028B1F9);  // 0028B1F4 call 0x0028A440
    c.ecx = R32(0x9725D0u);  // 0028B1F9 mov ecx, [0x009725D0]
    c.edx = R32(0x95F4D8u);  // 0028B1FF mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 0028B205 mov eax, [edx+ecx*4]
    W32(0x972ACCu, c.eax);  // 0028B208 mov [0x00972ACC], eax
loc_0028B20D:
    c.edi = Pop(c);  // 0028B20D pop edi
    c.esi = Pop(c);  // 0028B20E pop esi
    c.ebx = Pop(c);  // 0028B20F pop ebx
    c.esp = c.ebp;  // 0028B210 mov esp, ebp
    c.ebp = Pop(c);  // 0028B212 pop ebp
    return Ret(c);  // 0028B213 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028ACC0) { decomp::exact::CG_PredictPlayerState(ctx); }

// ---- from cg_events.cpp ----
// The client game's entity events: what an entity's or the player state's event does on the client (effects at the
// entity, landing and falling view dips, stance, step smoothing, pickups, weapon sounds and firing, impacts).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kClientNum = 0x009725CC;   // the entity the player's view follows
constexpr uint32_t kWeaponDefs = 0x0095F4D8;  // bg_weaponDefs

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

}  // namespace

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
}  // namespace

// the event in eax, the cent in ecx, ebx not 0 for a player state event. The body runs in the game's own frame: ebp,
// esi and edi pushed where the game pushes them, esi the event and edi the cent there, as the game's code has them.
namespace decomp::exact {
static void CG_EntityEvent(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00289790 push ebp
    c.ebp = c.esp;  // 00289791 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00289793 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD8u;  // 00289796 sub esp, 0xD8
    Push(c, c.esi);  // 0028979C push esi
    c.esi = c.eax;  // 0028979D mov esi, eax
    ua = c.esi;
    Push(c, c.edi);  // 002897A1 push edi
    c.edi = c.ecx;  // 002897A2 mov edi, ecx
    if (ua == 0) goto loc_0028A197;  // 002897A4 jz 0x0028A197
    ua = c.ebx;
    c.eax = uint32_t(R8(c.edi + 0x4u));  // 002897AC movzx eax, byte ptr [edi+0x04]
    c.edx = R32(c.edi + 0x224u);  // 002897B0 mov edx, [edi+0x224]
    W32(c.esp + 0x38u, c.eax);  // 002897B6 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.edx);  // 002897BA mov [esp+0x3C], edx
    if (ua != 0) goto loc_00289B22;  // 002897BE jnz 0x00289B22
    if (int32_t(c.esi) < int32_t(0x1u)) goto loc_00289859;  // 002897C7 jl 0x00289859
    if (int32_t(c.esi) >= int32_t(0x18u)) goto loc_00289859;  // 002897D0 jnl 0x00289859
    c.ecx = R32(0x82E294u);  // 002897D6 mov ecx, [0x0082E294]
    c.eax = R32(0x82E290u);  // 002897DC mov eax, [0x0082E290]
    c.edx = R32(0x82E298u);  // 002897E1 mov edx, [0x0082E298]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002897E7 movups xmm0, [edi+0x20]
    W32(c.esp + 0x14u, c.ecx);  // 002897EB mov [esp+0x14], ecx
    c.esi = c.esi - 1u;  // 002897EF dec esi
    Push(c, c.esi);  // 002897F0 push esi
    c.ecx = c.esp + 0x54u;  // 002897F1 lea ecx, [esp+0x54]
    W32(c.esp + 0x14u, c.eax);  // 002897F5 mov [esp+0x14], eax
    c.eax = R32(0x82E29Cu);  // 002897F9 mov eax, [0x0082E29C]
    W32(c.esp + 0x1Cu, c.edx);  // 002897FE mov [esp+0x1C], edx
    Push(c, c.ecx);  // 00289802 push ecx
    c.ecx = c.esp + 0x18u;  // 00289803 lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 00289807 lea edx, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028980B movaps [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.eax);  // 00289810 mov [esp+0x24], eax
    CallAt(c, 0x0001C360, 0x00289819);  // 00289814 call 0x0001C360
    Push(c, c.eax);  // 00289819 push eax
    Push(c, 0x1u);  // 0028981A push 0x01
    c.eax = c.edi;  // 0028981C mov eax, edi
    CallAt(c, 0x002A6C40, 0x00289823);  // 0028981E call 0x002A6C40
    c.edx = R32(0x82E290u);  // 00289823 mov edx, [0x0082E290]
    c.eax = R32(0x82E294u);  // 00289829 mov eax, [0x0082E294]
    c.ecx = R32(0x82E298u);  // 0028982E mov ecx, [0x0082E298]
    c.esp = c.esp + 0x8u;  // 00289834 add esp, 0x08
    W32(c.esp + 0x10u, c.edx);  // 00289837 mov [esp+0x10], edx
    c.edx = R32(0x82E29Cu);  // 0028983B mov edx, [0x0082E29C]
    W32(c.esp + 0x14u, c.eax);  // 00289841 mov [esp+0x14], eax
    Push(c, 0xFFFFFFFFu);  // 00289845 push 0xFFFFFFFF
    c.eax = c.esp + 0x54u;  // 00289847 lea eax, [esp+0x54]
    W32(c.esp + 0x1Cu, c.ecx);  // 0028984B mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 0028984F mov [esp+0x20], edx
    Push(c, c.eax);  // 00289853 push eax
    goto loc_00289B02;  // 00289854 jmp 0x00289B02
loc_00289859:
    if (int32_t(c.esi) < int32_t(0x46u)) goto loc_0028990B;  // 0028985C jl 0x0028990B
    if (int32_t(c.esi) >= int32_t(0x5Du)) goto loc_0028990B;  // 00289865 jnl 0x0028990B
    c.ecx = R32(0x82E290u);  // 0028986B mov ecx, [0x0082E290]
    c.edx = R32(0x82E294u);  // 00289871 mov edx, [0x0082E294]
    c.eax = R32(0x82E298u);  // 00289877 mov eax, [0x0082E298]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028987C movups xmm0, [edi+0x20]
    W32(c.esp + 0x10u, c.ecx);  // 00289880 mov [esp+0x10], ecx
    c.ecx = R32(0x82E29Cu);  // 00289884 mov ecx, [0x0082E29C]
    W32(c.esp + 0x14u, c.edx);  // 0028988A mov [esp+0x14], edx
    c.esi = c.esi + 0xFFFFFFBAu;  // 0028988E add esi, 0xFFFFFFBA
    Push(c, c.esi);  // 00289891 push esi
    c.edx = c.esp + 0x54u;  // 00289892 lea edx, [esp+0x54]
    W32(c.esp + 0x20u, c.ecx);  // 00289896 mov [esp+0x20], ecx
    Push(c, c.edx);  // 0028989A push edx
    c.ecx = c.esp + 0x18u;  // 0028989B lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 0028989F lea edx, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002898A3 movaps [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.eax);  // 002898A8 mov [esp+0x20], eax
    CallAt(c, 0x0001C360, 0x002898B1);  // 002898AC call 0x0001C360
    Push(c, c.eax);  // 002898B1 push eax
    Push(c, 0x0u);  // 002898B2 push 0x00
    c.eax = c.edi;  // 002898B4 mov eax, edi
    CallAt(c, 0x002A6C40, 0x002898BB);  // 002898B6 call 0x002A6C40
    c.ecx = R32(0x82E294u);  // 002898BB mov ecx, [0x0082E294]
    c.eax = R32(0x82E290u);  // 002898C1 mov eax, [0x0082E290]
    c.edx = R32(0x82E298u);  // 002898C6 mov edx, [0x0082E298]
    c.esp = c.esp + 0x8u;  // 002898CC add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 002898CF mov [esp+0x14], ecx
    Push(c, 0xFFFFFFFFu);  // 002898D3 push 0xFFFFFFFF
    c.ecx = c.esp + 0x54u;  // 002898D5 lea ecx, [esp+0x54]
    W32(c.esp + 0x14u, c.eax);  // 002898D9 mov [esp+0x14], eax
    c.eax = R32(0x82E29Cu);  // 002898DD mov eax, [0x0082E29C]
    W32(c.esp + 0x1Cu, c.edx);  // 002898E2 mov [esp+0x1C], edx
    Push(c, c.ecx);  // 002898E6 push ecx
    c.ecx = c.esp + 0x18u;  // 002898E7 lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 002898EB lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 002898EF mov [esp+0x24], eax
    CallAt(c, 0x0001C360, 0x002898F8);  // 002898F3 call 0x0001C360
    Push(c, c.eax);  // 002898F8 push eax
    Push(c, 0x0u);  // 002898F9 push 0x00
    c.eax = c.edi;  // 002898FB mov eax, edi
    CallAt(c, 0x002A6B70, 0x00289902);  // 002898FD call 0x002A6B70
    c.esp = c.esp + 0x8u;  // 00289902 add esp, 0x08
    c.edi = Pop(c);  // 00289905 pop edi
    c.esi = Pop(c);  // 00289906 pop esi
    c.esp = c.ebp;  // 00289907 mov esp, ebp
    c.ebp = Pop(c);  // 00289909 pop ebp
    return Ret(c);  // 0028990A ret
loc_0028990B:
    if (int32_t(c.esi) >= int32_t(0x18u)) {  // 0028990E jl 0x002899BE
        if (int32_t(c.esi) >= int32_t(0x2Fu)) goto loc_002899C7;  // 00289917 jnl 0x002899C7
        c.edx = R32(0x82E290u);  // 0028991D mov edx, [0x0082E290]
        c.eax = R32(0x82E294u);  // 00289923 mov eax, [0x0082E294]
        c.ecx = R32(0x82E298u);  // 00289928 mov ecx, [0x0082E298]
        { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028992E movups xmm0, [edi+0x20]
        W32(c.esp + 0x10u, c.edx);  // 00289932 mov [esp+0x10], edx
        c.edx = R32(0x82E29Cu);  // 00289936 mov edx, [0x0082E29C]
        W32(c.esp + 0x14u, c.eax);  // 0028993C mov [esp+0x14], eax
        c.esi = c.esi + 0xFFFFFFE8u;  // 00289940 add esi, 0xFFFFFFE8
        Push(c, c.esi);  // 00289943 push esi
        c.eax = c.esp + 0x54u;  // 00289944 lea eax, [esp+0x54]
        W32(c.esp + 0x1Cu, c.ecx);  // 00289948 mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 0028994C mov [esp+0x20], edx
        Push(c, c.eax);  // 00289950 push eax
        c.ecx = c.esp + 0x18u;  // 00289951 lea ecx, [esp+0x18]
        c.edx = c.esp + 0x28u;  // 00289955 lea edx, [esp+0x28]
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00289959 movaps [esp+0x28], xmm0
        CallAt(c, 0x0001C360, 0x00289963);  // 0028995E call 0x0001C360
        Push(c, c.eax);  // 00289963 push eax
        Push(c, 0x2u);  // 00289964 push 0x02
        c.eax = c.edi;  // 00289966 mov eax, edi
        CallAt(c, 0x002A6C40, 0x0028996D);  // 00289968 call 0x002A6C40
        c.ecx = R32(0x82E290u);  // 0028996D mov ecx, [0x0082E290]
        c.edx = R32(0x82E294u);  // 00289973 mov edx, [0x0082E294]
        c.eax = R32(0x82E298u);  // 00289979 mov eax, [0x0082E298]
        c.esp = c.esp + 0x8u;  // 0028997E add esp, 0x08
        W32(c.esp + 0x10u, c.ecx);  // 00289981 mov [esp+0x10], ecx
        c.ecx = R32(0x82E29Cu);  // 00289985 mov ecx, [0x0082E29C]
        W32(c.esp + 0x14u, c.edx);  // 0028998B mov [esp+0x14], edx
        Push(c, 0xFFFFFFFFu);  // 0028998F push 0xFFFFFFFF
        c.edx = c.esp + 0x54u;  // 00289991 lea edx, [esp+0x54]
        W32(c.esp + 0x20u, c.ecx);  // 00289995 mov [esp+0x20], ecx
        Push(c, c.edx);  // 00289999 push edx
        c.ecx = c.esp + 0x18u;  // 0028999A lea ecx, [esp+0x18]
        c.edx = c.esp + 0x28u;  // 0028999E lea edx, [esp+0x28]
        W32(c.esp + 0x20u, c.eax);  // 002899A2 mov [esp+0x20], eax
        CallAt(c, 0x0001C360, 0x002899AB);  // 002899A6 call 0x0001C360
        Push(c, c.eax);  // 002899AB push eax
        Push(c, 0x2u);  // 002899AC push 0x02
        c.eax = c.edi;  // 002899AE mov eax, edi
        CallAt(c, 0x002A6B70, 0x002899B5);  // 002899B0 call 0x002A6B70
        c.esp = c.esp + 0x8u;  // 002899B5 add esp, 0x08
        c.edi = Pop(c);  // 002899B8 pop edi
        c.esi = Pop(c);  // 002899B9 pop esi
        c.esp = c.ebp;  // 002899BA mov esp, ebp
        c.ebp = Pop(c);  // 002899BC pop ebp
        return Ret(c);  // 002899BD ret
    }
    if (int32_t(c.esi) < int32_t(0x2Fu)) goto loc_00289A70;  // 002899C1 jl 0x00289A70
loc_002899C7:
    if (int32_t(c.esi) >= int32_t(0x46u)) goto loc_00289A79;  // 002899CA jnl 0x00289A79
    c.ecx = R32(0x82E294u);  // 002899D0 mov ecx, [0x0082E294]
    c.eax = R32(0x82E290u);  // 002899D6 mov eax, [0x0082E290]
    c.edx = R32(0x82E298u);  // 002899DB mov edx, [0x0082E298]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002899E1 movups xmm0, [edi+0x20]
    W32(c.esp + 0x14u, c.ecx);  // 002899E5 mov [esp+0x14], ecx
    c.esi = c.esi + 0xFFFFFFD1u;  // 002899E9 add esi, 0xFFFFFFD1
    Push(c, c.esi);  // 002899EC push esi
    c.ecx = c.esp + 0x54u;  // 002899ED lea ecx, [esp+0x54]
    W32(c.esp + 0x14u, c.eax);  // 002899F1 mov [esp+0x14], eax
    c.eax = R32(0x82E29Cu);  // 002899F5 mov eax, [0x0082E29C]
    W32(c.esp + 0x1Cu, c.edx);  // 002899FA mov [esp+0x1C], edx
    Push(c, c.ecx);  // 002899FE push ecx
    c.ecx = c.esp + 0x18u;  // 002899FF lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 00289A03 lea edx, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00289A07 movaps [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.eax);  // 00289A0C mov [esp+0x24], eax
    CallAt(c, 0x0001C360, 0x00289A15);  // 00289A10 call 0x0001C360
    Push(c, c.eax);  // 00289A15 push eax
    Push(c, 0x3u);  // 00289A16 push 0x03
    c.eax = c.edi;  // 00289A18 mov eax, edi
    CallAt(c, 0x002A6C40, 0x00289A1F);  // 00289A1A call 0x002A6C40
    c.edx = R32(0x82E290u);  // 00289A1F mov edx, [0x0082E290]
    c.eax = R32(0x82E294u);  // 00289A25 mov eax, [0x0082E294]
    c.ecx = R32(0x82E298u);  // 00289A2A mov ecx, [0x0082E298]
    c.esp = c.esp + 0x8u;  // 00289A30 add esp, 0x08
    W32(c.esp + 0x10u, c.edx);  // 00289A33 mov [esp+0x10], edx
    c.edx = R32(0x82E29Cu);  // 00289A37 mov edx, [0x0082E29C]
    W32(c.esp + 0x14u, c.eax);  // 00289A3D mov [esp+0x14], eax
    Push(c, 0xFFFFFFFFu);  // 00289A41 push 0xFFFFFFFF
    c.eax = c.esp + 0x54u;  // 00289A43 lea eax, [esp+0x54]
    W32(c.esp + 0x1Cu, c.ecx);  // 00289A47 mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 00289A4B mov [esp+0x20], edx
    Push(c, c.eax);  // 00289A4F push eax
    c.ecx = c.esp + 0x18u;  // 00289A50 lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 00289A54 lea edx, [esp+0x28]
    CallAt(c, 0x0001C360, 0x00289A5D);  // 00289A58 call 0x0001C360
    Push(c, c.eax);  // 00289A5D push eax
    Push(c, 0x3u);  // 00289A5E push 0x03
    c.eax = c.edi;  // 00289A60 mov eax, edi
    CallAt(c, 0x002A6B70, 0x00289A67);  // 00289A62 call 0x002A6B70
    c.esp = c.esp + 0x8u;  // 00289A67 add esp, 0x08
    c.edi = Pop(c);  // 00289A6A pop edi
    c.esi = Pop(c);  // 00289A6B pop esi
    c.esp = c.ebp;  // 00289A6C mov esp, ebp
    c.ebp = Pop(c);  // 00289A6E pop ebp
    return Ret(c);  // 00289A6F ret
loc_00289A70:
    if (int32_t(c.esi) < int32_t(0x46u)) goto loc_00289C0E;  // 00289A73 jl 0x00289C0E
loc_00289A79:
    if (int32_t(c.esi) >= int32_t(0x5Du)) goto loc_00289C0E;  // 00289A7C jnl 0x00289C0E
    c.ecx = R32(0x82E290u);  // 00289A82 mov ecx, [0x0082E290]
    c.edx = R32(0x82E294u);  // 00289A88 mov edx, [0x0082E294]
    c.eax = R32(0x82E298u);  // 00289A8E mov eax, [0x0082E298]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00289A93 movups xmm0, [edi+0x20]
    W32(c.esp + 0x10u, c.ecx);  // 00289A97 mov [esp+0x10], ecx
    c.ecx = R32(0x82E29Cu);  // 00289A9B mov ecx, [0x0082E29C]
    W32(c.esp + 0x14u, c.edx);  // 00289AA1 mov [esp+0x14], edx
    c.esi = c.esi + 0xFFFFFFBAu;  // 00289AA5 add esi, 0xFFFFFFBA
    Push(c, c.esi);  // 00289AA8 push esi
    c.edx = c.esp + 0x54u;  // 00289AA9 lea edx, [esp+0x54]
    W32(c.esp + 0x20u, c.ecx);  // 00289AAD mov [esp+0x20], ecx
    Push(c, c.edx);  // 00289AB1 push edx
    c.ecx = c.esp + 0x18u;  // 00289AB2 lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 00289AB6 lea edx, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00289ABA movaps [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.eax);  // 00289ABF mov [esp+0x20], eax
    CallAt(c, 0x0001C360, 0x00289AC8);  // 00289AC3 call 0x0001C360
    Push(c, c.eax);  // 00289AC8 push eax
    Push(c, 0x1u);  // 00289AC9 push 0x01
    c.eax = c.edi;  // 00289ACB mov eax, edi
    CallAt(c, 0x002A6C40, 0x00289AD2);  // 00289ACD call 0x002A6C40
    c.eax = R32(0x82E290u);  // 00289AD2 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 00289AD7 mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 00289ADD mov edx, [0x0082E298]
    c.esp = c.esp + 0x8u;  // 00289AE3 add esp, 0x08
    W32(c.esp + 0x10u, c.eax);  // 00289AE6 mov [esp+0x10], eax
    c.eax = R32(0x82E29Cu);  // 00289AEA mov eax, [0x0082E29C]
    W32(c.esp + 0x14u, c.ecx);  // 00289AEF mov [esp+0x14], ecx
    Push(c, 0xFFFFFFFFu);  // 00289AF3 push 0xFFFFFFFF
    c.ecx = c.esp + 0x54u;  // 00289AF5 lea ecx, [esp+0x54]
    W32(c.esp + 0x1Cu, c.edx);  // 00289AF9 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 00289AFD mov [esp+0x20], eax
    Push(c, c.ecx);  // 00289B01 push ecx
loc_00289B02:
    c.ecx = c.esp + 0x18u;  // 00289B02 lea ecx, [esp+0x18]
    c.edx = c.esp + 0x28u;  // 00289B06 lea edx, [esp+0x28]
    CallAt(c, 0x0001C360, 0x00289B0F);  // 00289B0A call 0x0001C360
    Push(c, c.eax);  // 00289B0F push eax
    Push(c, 0x1u);  // 00289B10 push 0x01
    c.eax = c.edi;  // 00289B12 mov eax, edi
    CallAt(c, 0x002A6B70, 0x00289B19);  // 00289B14 call 0x002A6B70
    c.esp = c.esp + 0x8u;  // 00289B19 add esp, 0x08
    c.edi = Pop(c);  // 00289B1C pop edi
    c.esi = Pop(c);  // 00289B1D pop esi
    c.esp = c.ebp;  // 00289B1E mov esp, ebp
    c.ebp = Pop(c);  // 00289B20 pop ebp
    return Ret(c);  // 00289B21 ret
loc_00289B22:
    if (int32_t(c.esi) >= int32_t(0x5Du)) {  // 00289B25 jl 0x00289B5D
        if (int32_t(c.esi) >= int32_t(0x74u)) goto loc_00289B66;  // 00289B2A jnl 0x00289B66
        if (c.edx != R32(0x9725CCu)) goto loc_0028A197;  // 00289B32 jnz 0x0028A197
        c.xmm[1] = X86Xmm{};  // 00289B38 xorps xmm1, xmm1
        c.edx = R32(0x97253Cu);  // 00289B3B mov edx, [0x0097253C]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00289B41 cvtsi2ss xmm0, eax
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00289B45 subss xmm1, xmm0
        W32(0x972AF0u, c.xmm[1].u[0]);  // 00289B49 movss [0x00972AF0], xmm1
        W32(0x972AF4u, c.edx);  // 00289B51 mov [0x00972AF4], edx
        c.edi = Pop(c);  // 00289B57 pop edi
        c.esi = Pop(c);  // 00289B58 pop esi
        c.esp = c.ebp;  // 00289B59 mov esp, ebp
        c.ebp = Pop(c);  // 00289B5B pop ebp
        return Ret(c);  // 00289B5C ret
    }
    if (int32_t(c.esi) < int32_t(0x74u)) goto loc_00289C0E;  // 00289B60 jl 0x00289C0E
loc_00289B66:
    if (int32_t(c.esi) >= int32_t(0x8Bu)) goto loc_00289C0E;  // 00289B6C jnl 0x00289C0E
    if (c.edx != R32(0x9725CCu)) goto loc_0028A197;  // 00289B78 jnz 0x0028A197
    LoadSS(c, 1, R32(0x934BE0u));  // 00289B7E movss xmm1, dword ptr [0x00934BE0]
    LoadSS(c, 0, R32(0x92BD68u));  // 00289B86 movss xmm0, dword ptr [0x0092BD68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00289B8E subss xmm0, xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00289B92 cvtsi2ss xmm2, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EB94u);  // 00289B96 mulss xmm2, [0x0083EB94]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00289B9E mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00289BA2 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83ECCCu));  // 00289BA6 movss xmm1, dword ptr [0x0083ECCC]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_0028A197;  // 00289BB1 jnb 0x0028A197
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00289BB7 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE7Cu);  // 00289BBB mulss xmm0, [0x0083EE7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB20u);  // 00289BC3 addss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83100Cu);  // 00289BCB mulss xmm0, [0x0083100C]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00289BD3 cvttss2si eax, xmm0
    if (int32_t(c.eax) > int32_t(0x18u)) {  // 00289BDA jle 0x00289BE3
        c.eax = 0x18u;  // 00289BDC mov eax, 0x18
        goto loc_00289BEB;  // 00289BE1 jmp 0x00289BEB
    }
    if (int32_t(c.eax) <= 0) goto loc_0028A197;  // 00289BE5 jle 0x0028A197
loc_00289BEB:
    c.xmm[1] = X86Xmm{};  // 00289BEB xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00289BEE cvtsi2ss xmm0, eax
    c.eax = R32(0x97253Cu);  // 00289BF2 mov eax, [0x0097253C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00289BF7 subss xmm1, xmm0
    W32(0x972AF0u, c.xmm[1].u[0]);  // 00289BFB movss [0x00972AF0], xmm1
    W32(0x972AF4u, c.eax);  // 00289C03 mov [0x00972AF4], eax
    c.edi = Pop(c);  // 00289C08 pop edi
    c.esi = Pop(c);  // 00289C09 pop esi
    c.esp = c.ebp;  // 00289C0A mov esp, ebp
    c.ebp = Pop(c);  // 00289C0C pop ebp
    return Ret(c);  // 00289C0D ret
loc_00289C0E:
    c.ecx = c.esi - 0x8Bu;  // 00289C0E lea ecx, [esi-0x8B]
    if (c.ecx > 0x3Bu) goto loc_0028A197;  // 00289C17 jnbe 0x0028A197
    c.ecx = uint32_t(R8(c.ecx + 0x28A208u));  // 00289C1D movzx ecx, byte ptr [ecx+0x28A208]
    switch (R32(c.ecx * 4 + 0x28A1A0u)) {  // 00289C24 jmp [ecx*4+0x28A1A0]
    case 0x289C2Bu: goto loc_00289C2B;
    case 0x289C4Cu: goto loc_00289C4C;
    case 0x289C71u: goto loc_00289C71;
    case 0x289C96u: goto loc_00289C96;
    case 0x289CBBu: goto loc_00289CBB;
    case 0x289D53u: goto loc_00289D53;
    case 0x289E1Du: goto loc_00289E1D;
    case 0x289DC6u: goto loc_00289DC6;
    case 0x289DF1u: goto loc_00289DF1;
    case 0x289E3Au: goto loc_00289E3A;
    case 0x289E5Cu: goto loc_00289E5C;
    case 0x289E87u: goto loc_00289E87;
    case 0x289EB2u: goto loc_00289EB2;
    case 0x289F30u: goto loc_00289F30;
    case 0x289F5Bu: goto loc_00289F5B;
    case 0x289F74u: goto loc_00289F74;
    case 0x289F95u: goto loc_00289F95;
    case 0x289F13u: goto loc_00289F13;
    case 0x289EC1u: goto loc_00289EC1;
    case 0x289EEAu: goto loc_00289EEA;
    case 0x28A13Du: goto loc_0028A13D;
    case 0x28A050u: goto loc_0028A050;
    case 0x28A09Eu: goto loc_0028A09E;
    case 0x28A18Cu: goto loc_0028A18C;
    case 0x289FB6u: goto loc_00289FB6;
    case 0x28A197u: goto loc_0028A197;
    default: return Jump(c, R32(c.ecx * 4 + 0x28A1A0u));
    }
loc_00289C2B:
    if (c.ebx != 0) goto loc_0028A197;  // 00289C2D jnz 0x0028A197
    Push(c, c.ebx);  // 00289C33 push ebx
    Push(c, 0xFFFFFFFFu);  // 00289C34 push 0xFFFFFFFF
    Push(c, c.ebx);  // 00289C36 push ebx
    Push(c, 0x8399B8u);  // 00289C37 push 0x8399B8
    c.ecx = c.edi;  // 00289C3C mov ecx, edi
    CallAt(c, 0x002A6990, 0x00289C43);  // 00289C3E call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00289C43 add esp, 0x10
    c.edi = Pop(c);  // 00289C46 pop edi
    c.esi = Pop(c);  // 00289C47 pop esi
    c.esp = c.ebp;  // 00289C48 mov esp, ebp
    c.ebp = Pop(c);  // 00289C4A pop ebp
    return Ret(c);  // 00289C4B ret
loc_00289C4C:
    c.eax = R32(0x94BDBCu);  // 00289C4C mov eax, [0x0094BDBC]
    if (c.eax != 0) goto loc_0028A197;  // 00289C53 jnz 0x0028A197
    Push(c, 0x948778u);  // 00289C59 push 0x948778
    c.eax = 0x82E098u;  // 00289C5E mov eax, 0x82E098
    CallAt(c, 0x0029FE40, 0x00289C68);  // 00289C63 call 0x0029FE40
    c.esp = c.esp + 0x4u;  // 00289C68 add esp, 0x04
    c.edi = Pop(c);  // 00289C6B pop edi
    c.esi = Pop(c);  // 00289C6C pop esi
    c.esp = c.ebp;  // 00289C6D mov esp, ebp
    c.ebp = Pop(c);  // 00289C6F pop ebp
    return Ret(c);  // 00289C70 ret
loc_00289C71:
    c.eax = R32(0x94BDBCu);  // 00289C71 mov eax, [0x0094BDBC]
    if (c.eax != 0) goto loc_0028A197;  // 00289C78 jnz 0x0028A197
    Push(c, 0x948778u);  // 00289C7E push 0x948778
    c.eax = 0x82E058u;  // 00289C83 mov eax, 0x82E058
    CallAt(c, 0x0029FE40, 0x00289C8D);  // 00289C88 call 0x0029FE40
    c.esp = c.esp + 0x4u;  // 00289C8D add esp, 0x04
    c.edi = Pop(c);  // 00289C90 pop edi
    c.esi = Pop(c);  // 00289C91 pop esi
    c.esp = c.ebp;  // 00289C92 mov esp, ebp
    c.ebp = Pop(c);  // 00289C94 pop ebp
    return Ret(c);  // 00289C95 ret
loc_00289C96:
    c.eax = R32(0x94BDBCu);  // 00289C96 mov eax, [0x0094BDBC]
    if (c.eax != 0) goto loc_0028A197;  // 00289C9D jnz 0x0028A197
    Push(c, 0x948778u);  // 00289CA3 push 0x948778
    c.eax = 0x8351BCu;  // 00289CA8 mov eax, 0x8351BC
    CallAt(c, 0x0029FE40, 0x00289CB2);  // 00289CAD call 0x0029FE40
    c.esp = c.esp + 0x4u;  // 00289CB2 add esp, 0x04
    c.edi = Pop(c);  // 00289CB5 pop edi
    c.esi = Pop(c);  // 00289CB6 pop esi
    c.esp = c.ebp;  // 00289CB7 mov esp, ebp
    c.ebp = Pop(c);  // 00289CB9 pop ebp
    return Ret(c);  // 00289CBA ret
loc_00289CBB:
    if (c.edx != R32(0x9725CCu)) goto loc_0028A197;  // 00289CC1 jnz 0x0028A197
    c.ecx = R32(0x94B66Cu);  // 00289CC7 mov ecx, [0x0094B66C]
    if (c.ecx != 0) goto loc_0028A197;  // 00289CCF jnz 0x0028A197
    c.edx = R32(0x97253Cu);  // 00289CD5 mov edx, [0x0097253C]
    c.edi = R32(0x972AECu);  // 00289CDB mov edi, [0x00972AEC]
    c.ecx = c.edx;  // 00289CE1 mov ecx, edx
    c.ecx = c.ecx - c.edi;  // 00289CE3 sub ecx, edi
    if (int32_t(c.ecx) < int32_t(0x64u)) {  // 00289CE8 jnl 0x00289D0F
        c.esi = 0x64u;  // 00289CEA mov esi, 0x64
        c.esi = c.esi - c.ecx;  // 00289CEF sub esi, ecx
        c.xmm[1].f[0] = float(int32_t(c.esi));  // 00289CF1 cvtsi2ss xmm1, esi
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x972AE8u);  // 00289CF5 mulss xmm1, [0x00972AE8]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB94u);  // 00289CFD mulss xmm1, [0x0083EB94]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EC18u);  // 00289D05 mulss xmm1, [0x0083EC18]
        goto loc_00289D12;  // 00289D0D jmp 0x00289D12
    }
    c.xmm[1] = X86Xmm{};  // 00289D0F xorps xmm1, xmm1
loc_00289D12:
    c.eax = c.eax + 0xFFFFFF80u;  // 00289D12 add eax, 0xFFFFFF80
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00289D15 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00289D19 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EF04u));  // 00289D1D movss xmm1, dword ptr [0x0083EF04]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(0x972AE8u, c.xmm[0].u[0]);  // 00289D28 movss [0x00972AE8], xmm0
    if (!(fa > fb)) {  // 00289D30 jnbe 0x00289D3F
        LoadSS(c, 1, R32(0x83F238u));  // 00289D32 movss xmm1, dword ptr [0x0083F238]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00289D47;  // 00289D3D jbe 0x00289D47
    }
    W32(0x972AE8u, c.xmm[1].u[0]);  // 00289D3F movss [0x00972AE8], xmm1
loc_00289D47:
    W32(0x972AECu, c.edx);  // 00289D47 mov [0x00972AEC], edx
    c.edi = Pop(c);  // 00289D4D pop edi
    c.esi = Pop(c);  // 00289D4E pop esi
    c.esp = c.ebp;  // 00289D4F mov esp, ebp
    c.ebp = Pop(c);  // 00289D51 pop ebp
    return Ret(c);  // 00289D52 ret
loc_00289D53:
    if (c.ebx != 0) goto loc_0028A197;  // 00289D55 jnz 0x0028A197
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_0028A197;  // 00289D5E jl 0x0028A197
    if (int32_t(c.eax) >= int32_t(0x88u)) goto loc_0028A197;  // 00289D69 jnl 0x0028A197
    if (c.esi == 0x94u) {  // 00289D75 jnz 0x00289D82
        Push(c, c.ebx);  // 00289D77 push ebx
        Push(c, 0xFFFFFFFFu);  // 00289D78 push 0xFFFFFFFF
        Push(c, c.ebx);  // 00289D7A push ebx
        Push(c, 0x8399A8u);  // 00289D7B push 0x8399A8
        goto loc_00289D95;  // 00289D80 jmp 0x00289D95
    }
    if (c.esi != 0x96u) goto loc_00289DA7;  // 00289D88 jnz 0x00289DA7
    Push(c, 0x0u);  // 00289D8A push 0x00
    Push(c, 0xFFFFFFFFu);  // 00289D8C push 0xFFFFFFFF
    Push(c, 0x0u);  // 00289D8E push 0x00
    Push(c, 0x83999Cu);  // 00289D90 push 0x83999C
loc_00289D95:
    c.ecx = c.edi;  // 00289D95 mov ecx, edi
    CallAt(c, 0x002A6990, 0x00289D9C);  // 00289D97 call 0x002A6990
    c.edx = R32(c.esp + 0x4Cu);  // 00289D9C mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x48u);  // 00289DA0 mov eax, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 00289DA4 add esp, 0x10
loc_00289DA7:
    c.ecx = R32(0x971AA8u);  // 00289DA7 mov ecx, [0x00971AA8]
    if (c.edx != R32(c.ecx + 0x8Cu)) goto loc_0028A197;  // 00289DB3 jnz 0x0028A197
    c.ecx = c.eax;  // 00289DB9 mov ecx, eax
    CallAt(c, 0x0027CD20, 0x00289DC0);  // 00289DBB call 0x0027CD20
    c.edi = Pop(c);  // 00289DC0 pop edi
    c.esi = Pop(c);  // 00289DC1 pop esi
    c.esp = c.ebp;  // 00289DC2 mov esp, ebp
    c.ebp = Pop(c);  // 00289DC4 pop ebp
    return Ret(c);  // 00289DC5 ret
loc_00289DC6:
    if (c.ebx != 0) goto loc_0028A197;  // 00289DC8 jnz 0x0028A197
    c.edx = uint32_t(R8(c.edi + 0x3u));  // 00289DCE movzx edx, byte ptr [edi+0x03]
    c.eax = R32(0x95F4D8u);  // 00289DD2 mov eax, [0x0095F4D8]
    c.ecx = R32(c.eax + c.edx * 4);  // 00289DD7 mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx + 0x8u);  // 00289DDA mov edx, [ecx+0x08]
    Push(c, c.ebx);  // 00289DDD push ebx
    Push(c, 0x10u);  // 00289DDE push 0x10
    Push(c, c.edx);  // 00289DE0 push edx
    c.eax = c.edi;  // 00289DE1 mov eax, edi
    CallAt(c, 0x002A63D0, 0x00289DE8);  // 00289DE3 call 0x002A63D0
    c.esp = c.esp + 0xCu;  // 00289DE8 add esp, 0x0C
    c.edi = Pop(c);  // 00289DEB pop edi
    c.esi = Pop(c);  // 00289DEC pop esi
    c.esp = c.ebp;  // 00289DED mov esp, ebp
    c.ebp = Pop(c);  // 00289DEF pop ebp
    return Ret(c);  // 00289DF0 ret
loc_00289DF1:
    if (c.ebx != 0) goto loc_0028A197;  // 00289DF3 jnz 0x0028A197
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 00289DF9 movzx eax, byte ptr [edi+0x03]
    c.ecx = R32(0x95F4D8u);  // 00289DFD mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 00289E03 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x8u);  // 00289E06 mov eax, [edx+0x08]
    Push(c, c.ebx);  // 00289E09 push ebx
    Push(c, 0x11u);  // 00289E0A push 0x11
    Push(c, c.eax);  // 00289E0C push eax
    c.eax = c.edi;  // 00289E0D mov eax, edi
    CallAt(c, 0x002A63D0, 0x00289E14);  // 00289E0F call 0x002A63D0
    c.esp = c.esp + 0xCu;  // 00289E14 add esp, 0x0C
    c.edi = Pop(c);  // 00289E17 pop edi
    c.esi = Pop(c);  // 00289E18 pop esi
    c.esp = c.ebp;  // 00289E19 mov esp, ebp
    c.ebp = Pop(c);  // 00289E1B pop ebp
    return Ret(c);  // 00289E1C ret
loc_00289E1D:
    c.ecx = R32(0x971AA8u);  // 00289E1D mov ecx, [0x00971AA8]
    if (c.edx != R32(c.ecx + 0x8Cu)) goto loc_0028A197;  // 00289E29 jnz 0x0028A197
    CallAt(c, 0x0027DF30, 0x00289E34);  // 00289E2F call 0x0027DF30
    c.edi = Pop(c);  // 00289E34 pop edi
    c.esi = Pop(c);  // 00289E35 pop esi
    c.esp = c.ebp;  // 00289E36 mov esp, ebp
    c.ebp = Pop(c);  // 00289E38 pop ebp
    return Ret(c);  // 00289E39 ret
loc_00289E3A:
    Push(c, 0x13u);  // 00289E3A push 0x13
loc_00289E3C:
    c.edx = uint32_t(R8(c.edi + 0x3u));  // 00289E3C movzx edx, byte ptr [edi+0x03]
    c.eax = R32(0x95F4D8u);  // 00289E40 mov eax, [0x0095F4D8]
    c.ecx = R32(c.eax + c.edx * 4);  // 00289E45 mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx + 0x8u);  // 00289E48 mov edx, [ecx+0x08]
    Push(c, c.edx);  // 00289E4B push edx
    c.eax = c.edi;  // 00289E4C mov eax, edi
    CallAt(c, 0x002A62D0, 0x00289E53);  // 00289E4E call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 00289E53 add esp, 0x08
    c.edi = Pop(c);  // 00289E56 pop edi
    c.esi = Pop(c);  // 00289E57 pop esi
    c.esp = c.ebp;  // 00289E58 mov esp, ebp
    c.ebp = Pop(c);  // 00289E5A pop ebp
    return Ret(c);  // 00289E5B ret
loc_00289E5C:
    if (c.ebx != 0) goto loc_0028A197;  // 00289E5E jnz 0x0028A197
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 00289E64 movzx eax, byte ptr [edi+0x03]
    c.ecx = R32(0x95F4D8u);  // 00289E68 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 00289E6E mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x8u);  // 00289E71 mov eax, [edx+0x08]
    Push(c, 0x12u);  // 00289E74 push 0x12
    Push(c, c.eax);  // 00289E76 push eax
    c.eax = c.edi;  // 00289E77 mov eax, edi
    CallAt(c, 0x002A62D0, 0x00289E7E);  // 00289E79 call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 00289E7E add esp, 0x08
    c.edi = Pop(c);  // 00289E81 pop edi
    c.esi = Pop(c);  // 00289E82 pop esi
    c.esp = c.ebp;  // 00289E83 mov esp, ebp
    c.ebp = Pop(c);  // 00289E85 pop ebp
    return Ret(c);  // 00289E86 ret
loc_00289E87:
    if (c.ebx != 0) goto loc_0028A197;  // 00289E89 jnz 0x0028A197
    c.ecx = uint32_t(R8(c.edi + 0x3u));  // 00289E8F movzx ecx, byte ptr [edi+0x03]
    c.edx = R32(0x95F4D8u);  // 00289E93 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00289E99 mov eax, [edx+ecx*4]
    c.ecx = R32(c.eax + 0x8u);  // 00289E9C mov ecx, [eax+0x08]
    Push(c, 0x15u);  // 00289E9F push 0x15
    Push(c, c.ecx);  // 00289EA1 push ecx
    c.eax = c.edi;  // 00289EA2 mov eax, edi
    CallAt(c, 0x002A62D0, 0x00289EA9);  // 00289EA4 call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 00289EA9 add esp, 0x08
    c.edi = Pop(c);  // 00289EAC pop edi
    c.esi = Pop(c);  // 00289EAD pop esi
    c.esp = c.ebp;  // 00289EAE mov esp, ebp
    c.ebp = Pop(c);  // 00289EB0 pop ebp
    return Ret(c);  // 00289EB1 ret
loc_00289EB2:
    if (c.ebx != 0) goto loc_0028A197;  // 00289EB4 jnz 0x0028A197
    Push(c, 0x16u);  // 00289EBA push 0x16
    goto loc_00289E3C;  // 00289EBC jmp 0x00289E3C
loc_00289EC1:
    if (c.ebx == 0) goto loc_0028A197;  // 00289EC3 jz 0x0028A197
    Push(c, 0x0u);  // 00289EC9 push 0x00
    Push(c, c.esi);  // 00289ECB push esi
    c.eax = c.edi;  // 00289ECC mov eax, edi
    c.ecx = c.edi;  // 00289ECE mov ecx, edi
    CallAt(c, 0x002893B0, 0x00289ED5);  // 00289ED0 call 0x002893B0
    Push(c, 0x1u);  // 00289ED5 push 0x01
    Push(c, c.esi);  // 00289ED7 push esi
    c.eax = c.edi;  // 00289ED8 mov eax, edi
    c.ecx = c.edi;  // 00289EDA mov ecx, edi
    CallAt(c, 0x002893B0, 0x00289EE1);  // 00289EDC call 0x002893B0
    c.esp = c.esp + 0x10u;  // 00289EE1 add esp, 0x10
    c.edi = Pop(c);  // 00289EE4 pop edi
    c.esi = Pop(c);  // 00289EE5 pop esi
    c.esp = c.ebp;  // 00289EE6 mov esp, ebp
    c.ebp = Pop(c);  // 00289EE8 pop ebp
    return Ret(c);  // 00289EE9 ret
loc_00289EEA:
    if (c.ebx == 0) goto loc_0028A197;  // 00289EEC jz 0x0028A197
    Push(c, 0x2u);  // 00289EF2 push 0x02
    Push(c, c.esi);  // 00289EF4 push esi
    c.eax = c.edi;  // 00289EF5 mov eax, edi
    c.ecx = c.edi;  // 00289EF7 mov ecx, edi
    CallAt(c, 0x002893B0, 0x00289EFE);  // 00289EF9 call 0x002893B0
    Push(c, 0x3u);  // 00289EFE push 0x03
    Push(c, c.esi);  // 00289F00 push esi
    c.eax = c.edi;  // 00289F01 mov eax, edi
    c.ecx = c.edi;  // 00289F03 mov ecx, edi
    CallAt(c, 0x002893B0, 0x00289F0A);  // 00289F05 call 0x002893B0
    c.esp = c.esp + 0x10u;  // 00289F0A add esp, 0x10
    c.edi = Pop(c);  // 00289F0D pop edi
    c.esi = Pop(c);  // 00289F0E pop esi
    c.esp = c.ebp;  // 00289F0F mov esp, ebp
    c.ebp = Pop(c);  // 00289F11 pop ebp
    return Ret(c);  // 00289F12 ret
loc_00289F13:
    if (c.ebx == 0) goto loc_0028A197;  // 00289F15 jz 0x0028A197
    Push(c, 0x0u);  // 00289F1B push 0x00
    Push(c, c.esi);  // 00289F1D push esi
    c.eax = c.edi;  // 00289F1E mov eax, edi
    c.ecx = c.edi;  // 00289F20 mov ecx, edi
    CallAt(c, 0x002893B0, 0x00289F27);  // 00289F22 call 0x002893B0
    c.esp = c.esp + 0x8u;  // 00289F27 add esp, 0x08
    c.edi = Pop(c);  // 00289F2A pop edi
    c.esi = Pop(c);  // 00289F2B pop esi
    c.esp = c.ebp;  // 00289F2C mov esp, ebp
    c.ebp = Pop(c);  // 00289F2E pop ebp
    return Ret(c);  // 00289F2F ret
loc_00289F30:
    if (c.ebx == 0) goto loc_0028A197;  // 00289F32 jz 0x0028A197
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 00289F38 movzx eax, byte ptr [edi+0x03]
    c.ecx = R32(0x95F4D8u);  // 00289F3C mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 00289F42 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x8u);  // 00289F45 mov eax, [edx+0x08]
    Push(c, 0xDu);  // 00289F48 push 0x0D
    Push(c, c.eax);  // 00289F4A push eax
    c.eax = c.edi;  // 00289F4B mov eax, edi
    CallAt(c, 0x002A62D0, 0x00289F52);  // 00289F4D call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 00289F52 add esp, 0x08
    c.edi = Pop(c);  // 00289F55 pop edi
    c.esi = Pop(c);  // 00289F56 pop esi
    c.esp = c.ebp;  // 00289F57 mov esp, ebp
    c.ebp = Pop(c);  // 00289F59 pop ebp
    return Ret(c);  // 00289F5A ret
loc_00289F5B:
    if (c.ebx == 0) goto loc_0028A197;  // 00289F5D jz 0x0028A197
    Push(c, c.esi);  // 00289F63 push esi
    c.eax = c.edi;  // 00289F64 mov eax, edi
    CallAt(c, 0x002887F0, 0x00289F6B);  // 00289F66 call 0x002887F0
    c.esp = c.esp + 0x4u;  // 00289F6B add esp, 0x04
    c.edi = Pop(c);  // 00289F6E pop edi
    c.esi = Pop(c);  // 00289F6F pop esi
    c.esp = c.ebp;  // 00289F70 mov esp, ebp
    c.ebp = Pop(c);  // 00289F72 pop ebp
    return Ret(c);  // 00289F73 ret
loc_00289F74:
    if (c.ebx != 0) goto loc_0028A197;  // 00289F76 jnz 0x0028A197
    Push(c, c.ebx);  // 00289F7C push ebx
    Push(c, 0xFFFFFFFFu);  // 00289F7D push 0xFFFFFFFF
    Push(c, c.ebx);  // 00289F7F push ebx
    Push(c, 0x839990u);  // 00289F80 push 0x839990
    c.ecx = c.edi;  // 00289F85 mov ecx, edi
    CallAt(c, 0x002A6990, 0x00289F8C);  // 00289F87 call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00289F8C add esp, 0x10
    c.edi = Pop(c);  // 00289F8F pop edi
    c.esi = Pop(c);  // 00289F90 pop esi
    c.esp = c.ebp;  // 00289F91 mov esp, ebp
    c.ebp = Pop(c);  // 00289F93 pop ebp
    return Ret(c);  // 00289F94 ret
loc_00289F95:
    if (c.ebx != 0) goto loc_0028A197;  // 00289F97 jnz 0x0028A197
    Push(c, c.ebx);  // 00289F9D push ebx
    Push(c, 0xFFFFFFFFu);  // 00289F9E push 0xFFFFFFFF
    Push(c, c.ebx);  // 00289FA0 push ebx
    Push(c, 0x839984u);  // 00289FA1 push 0x839984
    c.ecx = c.edi;  // 00289FA6 mov ecx, edi
    CallAt(c, 0x002A6990, 0x00289FAD);  // 00289FA8 call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00289FAD add esp, 0x10
    c.edi = Pop(c);  // 00289FB0 pop edi
    c.esi = Pop(c);  // 00289FB1 pop esi
    c.esp = c.ebp;  // 00289FB2 mov esp, ebp
    c.ebp = Pop(c);  // 00289FB4 pop ebp
    return Ret(c);  // 00289FB5 ret
loc_00289FB6:
    if (c.ebx != 0) goto loc_0028A197;  // 00289FB8 jnz 0x0028A197
    c.xmm[0] = X86Xmm{};  // 00289FBE xorps xmm0, xmm0
    c.eax = R32(c.edi + 0x148u);  // 00289FC1 mov eax, [edi+0x148]
    c.ecx = R32(c.edi + 0x140u);  // 00289FC7 mov ecx, [edi+0x140]
    c.edx = R32(c.edi + 0x144u);  // 00289FCD mov edx, [edi+0x144]
    W32(c.esp + 0x20u, c.ecx);  // 00289FD3 mov [esp+0x20], ecx
    c.ecx = R32(c.edi + 0x14Cu);  // 00289FD7 mov ecx, [edi+0x14C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00289FDD movss [esp+0x14], xmm0
    W32(c.esp + 0x28u, c.eax);  // 00289FE3 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x14u);  // 00289FE7 mov eax, [esp+0x14]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00289FEB movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00289FF1 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x24u, c.edx);  // 00289FF9 mov [esp+0x24], edx
    c.edx = R32(c.esp + 0x10u);  // 00289FFD mov edx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ecx);  // 0028A001 mov [esp+0x2C], ecx
    W32(c.esp + 0x44u, c.eax);  // 0028A005 mov [esp+0x44], eax
    c.eax = uint32_t(R8(c.edi + 0x2u));  // 0028A009 movzx eax, byte ptr [edi+0x02]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028A00D movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0028A013 mov ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.edx);  // 0028A017 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0028A01B mov edx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ecx);  // 0028A01F mov [esp+0x48], ecx
    Push(c, c.eax);  // 0028A023 push eax
    c.ecx = c.esp + 0x54u;  // 0028A024 lea ecx, [esp+0x54]
    W32(c.esp + 0x50u, c.edx);  // 0028A028 mov [esp+0x50], edx
    Push(c, c.ecx);  // 0028A02C push ecx
    c.ecx = c.esp + 0x48u;  // 0028A02D lea ecx, [esp+0x48]
    c.edx = c.esp + 0x28u;  // 0028A031 lea edx, [esp+0x28]
    CallAt(c, 0x0001C360, 0x0028A03A);  // 0028A035 call 0x0001C360
    Push(c, c.eax);  // 0028A03A push eax
    Push(c, 0x839978u);  // 0028A03B push 0x839978
    c.eax = c.edi;  // 0028A040 mov eax, edi
    CallAt(c, 0x002A5FD0, 0x0028A047);  // 0028A042 call 0x002A5FD0
    c.esp = c.esp + 0x8u;  // 0028A047 add esp, 0x08
    c.edi = Pop(c);  // 0028A04A pop edi
    c.esi = Pop(c);  // 0028A04B pop esi
    c.esp = c.ebp;  // 0028A04C mov esp, ebp
    c.ebp = Pop(c);  // 0028A04E pop ebp
    return Ret(c);  // 0028A04F ret
loc_0028A050:
    c.ecx = c.esp + 0x10u;  // 0028A050 lea ecx, [esp+0x10]
    CallAt(c, 0x00295B40, 0x0028A059);  // 0028A054 call 0x00295B40
    if (c.ebx != 0) goto loc_0028A197;  // 0028A05B jnz 0x0028A197
    c.edx = uint32_t(R8(c.edi + 0x3u));  // 0028A061 movzx edx, byte ptr [edi+0x03]
    c.ecx = uint32_t(R8(c.edi + 0x5u));  // 0028A065 movzx ecx, byte ptr [edi+0x05]
    c.eax = R32(0x95F4D8u);  // 0028A069 mov eax, [0x0095F4D8]
    c.esi = R32(c.eax + c.edx * 4);  // 0028A06E mov esi, [eax+edx*4]
    Push(c, c.ecx);  // 0028A071 push ecx
    c.edx = c.esp + 0x84u;  // 0028A072 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0028A079 push edx
    c.ecx = c.esp + 0x18u;  // 0028A07A lea ecx, [esp+0x18]
    c.edx = c.edi + 0x140u;  // 0028A07E lea edx, [edi+0x140]
    CallAt(c, 0x0001C360, 0x0028A089);  // 0028A084 call 0x0001C360
    Push(c, c.eax);  // 0028A089 push eax
    c.eax = R32(c.esi + 0x8u);  // 0028A08A mov eax, [esi+0x08]
    Push(c, c.eax);  // 0028A08D push eax
    c.eax = c.edi;  // 0028A08E mov eax, edi
    CallAt(c, 0x002A60E0, 0x0028A095);  // 0028A090 call 0x002A60E0
    c.esp = c.esp + 0x8u;  // 0028A095 add esp, 0x08
    c.edi = Pop(c);  // 0028A098 pop edi
    c.esi = Pop(c);  // 0028A099 pop esi
    c.esp = c.ebp;  // 0028A09A mov esp, ebp
    c.ebp = Pop(c);  // 0028A09C pop ebp
    return Ret(c);  // 0028A09D ret
loc_0028A09E:
    c.ecx = c.esp + 0x10u;  // 0028A09E lea ecx, [esp+0x10]
    CallAt(c, 0x00295B40, 0x0028A0A7);  // 0028A0A2 call 0x00295B40
    if (uint32_t(R8(c.edi + 0x5u)) == 0x8u) goto loc_0028A197;  // 0028A0AB jz 0x0028A197
    ua = c.ebx;
    c.ecx = R32(c.edi + 0x140u);  // 0028A0B3 mov ecx, [edi+0x140]
    c.edx = R32(c.edi + 0x144u);  // 0028A0B9 mov edx, [edi+0x144]
    c.eax = R32(c.edi + 0x148u);  // 0028A0BF mov eax, [edi+0x148]
    W32(c.esp + 0x40u, c.ecx);  // 0028A0C5 mov [esp+0x40], ecx
    c.ecx = R32(c.edi + 0x14Cu);  // 0028A0C9 mov ecx, [edi+0x14C]
    W32(c.esp + 0x44u, c.edx);  // 0028A0CF mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x10u);  // 0028A0D3 mov edx, [esp+0x10]
    W32(c.esp + 0x48u, c.eax);  // 0028A0D7 mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x14u);  // 0028A0DB mov eax, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ecx);  // 0028A0DF mov [esp+0x4C], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0028A0E3 mov ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.edx);  // 0028A0E7 mov [esp+0x20], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0028A0EB mov edx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 0028A0EF mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 0028A0F3 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0028A0F7 mov [esp+0x2C], edx
    if (ua != 0) goto loc_0028A197;  // 0028A0FB jnz 0x0028A197
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 0028A101 movzx eax, byte ptr [edi+0x03]
    c.edx = uint32_t(R8(c.edi + 0x2u));  // 0028A105 movzx edx, byte ptr [edi+0x02]
    c.ecx = R32(0x95F4D8u);  // 0028A109 mov ecx, [0x0095F4D8]
    c.esi = R32(c.ecx + c.eax * 4);  // 0028A10F mov esi, [ecx+eax*4]
    Push(c, c.edx);  // 0028A112 push edx
    c.eax = c.esp + 0xB4u;  // 0028A113 lea eax, [esp+0xB4]
    Push(c, c.eax);  // 0028A11A push eax
    c.ecx = c.esp + 0x28u;  // 0028A11B lea ecx, [esp+0x28]
    c.edx = c.esp + 0x48u;  // 0028A11F lea edx, [esp+0x48]
    CallAt(c, 0x0001C360, 0x0028A128);  // 0028A123 call 0x0001C360
    c.ecx = R32(c.esi + 0x8u);  // 0028A128 mov ecx, [esi+0x08]
    Push(c, c.eax);  // 0028A12B push eax
    Push(c, c.ecx);  // 0028A12C push ecx
    c.eax = c.edi;  // 0028A12D mov eax, edi
    CallAt(c, 0x002A5FD0, 0x0028A134);  // 0028A12F call 0x002A5FD0
    c.esp = c.esp + 0x8u;  // 0028A134 add esp, 0x08
    c.edi = Pop(c);  // 0028A137 pop edi
    c.esi = Pop(c);  // 0028A138 pop esi
    c.esp = c.ebp;  // 0028A139 mov esp, ebp
    c.ebp = Pop(c);  // 0028A13B pop ebp
    return Ret(c);  // 0028A13C ret
loc_0028A13D:
    LoadSS(c, 1, R32(c.edi + 0x28u));  // 0028A13D movss xmm1, dword ptr [edi+0x28]
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 0028A142 movss xmm0, dword ptr [edi+0x20]
    c.esi = uint32_t(R8(c.edi + 0x3u));  // 0028A147 movzx esi, byte ptr [edi+0x03]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0028A14B movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.edi + 0x24u));  // 0028A151 movss xmm1, dword ptr [edi+0x24]
    c.edi = c.edi + 0x80u;  // 0028A156 add edi, 0x80
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0028A15C movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0028A162 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0028A168 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028A16E movaps xmm0, [esp+0x20]
    c.edx = c.esp + 0x20u;  // 0028A173 lea edx, [esp+0x20]
    Push(c, c.edi);  // 0028A177 push edi
    Push(c, c.edx);  // 0028A178 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028A179 movaps [esp+0x28], xmm0
    CallAt(c, 0x0027AB40, 0x0028A183);  // 0028A17E call 0x0027AB40
    c.esp = c.esp + 0x8u;  // 0028A183 add esp, 0x08
    c.edi = Pop(c);  // 0028A186 pop edi
    c.esi = Pop(c);  // 0028A187 pop esi
    c.esp = c.ebp;  // 0028A188 mov esp, ebp
    c.ebp = Pop(c);  // 0028A18A pop ebp
    return Ret(c);  // 0028A18B ret
loc_0028A18C:
    Push(c, c.eax);  // 0028A18C push eax
    c.eax = c.edi;  // 0028A18D mov eax, edi
    CallAt(c, 0x0024BCE0, 0x0028A194);  // 0028A18F call 0x0024BCE0
    c.esp = c.esp + 0x4u;  // 0028A194 add esp, 0x04
loc_0028A197:
    c.edi = Pop(c);  // 0028A197 pop edi
    c.esi = Pop(c);  // 0028A198 pop esi
    c.esp = c.ebp;  // 0028A199 mov esp, ebp
    c.ebp = Pop(c);  // 0028A19B pop ebp
    return Ret(c);  // 0028A19C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00289790) { decomp::exact::CG_EntityEvent(ctx); }

// the event in eax, the cent in ecx; the game's frame: 0x0c bytes, then esi and edi pushed (esi the cent and edi the
// event there)
namespace decomp::exact {
static void CG_EntityPreEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 0028A5E0 sub esp, 0x0C
    Push(c, c.esi);  // 0028A5E3 push esi
    Push(c, c.edi);  // 0028A5E4 push edi
    c.edi = c.eax;  // 0028A5E5 mov edi, eax
    c.eax = c.edi - 0xA3u;  // 0028A5E7 lea eax, [edi-0xA3]
    ua = c.eax; ub = 0x21u;
    c.esi = c.ecx;  // 0028A5F0 mov esi, ecx
    if (ua > ub) goto loc_0028A703;  // 0028A5F2 jnbe 0x0028A703
    c.eax = uint32_t(R8(c.eax + 0x28A730u));  // 0028A5F8 movzx eax, byte ptr [eax+0x28A730]
    switch (R32(c.eax * 4 + 0x28A70Cu)) {  // 0028A5FF jmp [eax*4+0x28A70C]
    case 0x28A606u: goto loc_0028A606;
    case 0x28A703u: goto loc_0028A703;
    default: return Jump(c, R32(c.eax * 4 + 0x28A70Cu));
    }
loc_0028A606:
    c.ecx = uint32_t(R8(c.esi + 0x3u));  // 0028A606 movzx ecx, byte ptr [esi+0x03]
    c.eax = R32(c.esi + 0x8u);  // 0028A60A mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0028A60D push ecx
    c.esi = c.esi + 0x60u;  // 0028A60E add esi, 0x60
    Push(c, c.esi);  // 0028A611 push esi
    Push(c, c.eax);  // 0028A612 push eax
    c.eax = R32(0x8DA6E0u);  // 0028A613 mov eax, [0x008DA6E0]
    CallAt(c, 0x00289270, 0x0028A61D);  // 0028A618 call 0x00289270
    c.esp = c.esp + 0xCu;  // 0028A61D add esp, 0x0C
    c.edi = Pop(c);  // 0028A620 pop edi
    c.esi = Pop(c);  // 0028A621 pop esi
    c.esp = c.esp + 0xCu;  // 0028A622 add esp, 0x0C
    return Ret(c);  // 0028A625 ret
loc_0028A703:
    c.edi = Pop(c);  // 0028A703 pop edi
    c.esi = Pop(c);  // 0028A704 pop esi
    c.esp = c.esp + 0xCu;  // 0028A705 add esp, 0x0C
    return Ret(c);  // 0028A708 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A5E0) { decomp::exact::CG_EntityPreEvent(ctx); }

// the entity state in eax, the cent in ecx; the event and which barrel on the stack. The game's frame: ecx, ebp, esi,
// edi and ebx pushed (its calls are made from below them)
namespace decomp::exact {
static void CG_FireWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002893B0 push ecx
    Push(c, c.ebp);  // 002893B1 push ebp
    Push(c, c.esi);  // 002893B2 push esi
    Push(c, c.edi);  // 002893B3 push edi
    c.edi = c.eax;  // 002893B4 mov edi, eax
    ua = uint32_t(R8(c.edi)); ub = 0xEu;
    c.esi = c.ecx;  // 002893B9 mov esi, ecx
    if (ua != ub) goto loc_002893D5;  // 002893BB jnz 0x002893D5
    if (R32(c.esp + 0x14u) != 0xA4u) goto loc_002893D5;  // 002893C5 jnz 0x002893D5
    c.eax = R32(c.esi + 0x248u);  // 002893C7 mov eax, [esi+0x248]
    c.ebp = R32(c.eax + 0x1A4u);  // 002893CD mov ebp, [eax+0x1A4]
    goto loc_002893D9;  // 002893D3 jmp 0x002893D9
loc_002893D5:
    c.ebp = uint32_t(R8(c.edi + 0x3u));  // 002893D5 movzx ebp, byte ptr [edi+0x03]
loc_002893D9:
    if (c.ebp == 0) goto loc_00289535;  // 002893DB jz 0x00289535
    if (int32_t(c.ebp) > int32_t(R32(0x95F4D4u))) {  // 002893E7 jle 0x002893FB
        Push(c, 0x838738u);  // 002893E9 push 0x838738
        CallAt(c, 0x00277630, 0x002893F3);  // 002893EE call 0x00277630
        c.esp = c.esp + 0x4u;  // 002893F3 add esp, 0x04
        c.edi = Pop(c);  // 002893F6 pop edi
        c.esi = Pop(c);  // 002893F7 pop esi
        c.ebp = Pop(c);  // 002893F8 pop ebp
        c.ecx = Pop(c);  // 002893F9 pop ecx
        return Ret(c);  // 002893FA ret
    }
    c.ecx = R32(0x95F4D8u);  // 002893FB mov ecx, [0x0095F4D8]
    c.edx = R32(0x971AA8u);  // 00289401 mov edx, [0x00971AA8]
    c.eax = R32(c.edx + 0x8Cu);  // 00289407 mov eax, [edx+0x8C]
    Push(c, c.ebx);  // 0028940D push ebx
    c.ebx = R32(c.ecx + c.ebp * 4);  // 0028940E mov ebx, [ecx+ebp*4]
    if (R32(c.esi + 0x224u) == c.eax) {  // 00289417 jnz 0x0028941E
        CallAt(c, 0x002766D0, 0x0028941E);  // 00289419 call 0x002766D0
    }
    SetLow8(c.ecx, uint32_t(R8(c.edi)));  // 0028941E mov cl, byte ptr [edi]
    ua = (c.ecx & 0xFF); ub = 0xAu;
    c.eax = R32(0x95F534u);  // 00289423 mov eax, [0x0095F534]
    c.edx = R32(c.eax + 0x4u);  // 00289428 mov edx, [eax+0x04]
    if (ua != ub) {  // 0028942B jz 0x00289432
        if ((c.ecx & 0xFF) != 0xEu) goto loc_0028944D;  // 00289430 jnz 0x0028944D
    }
    c.eax = R32(c.esi + 0x224u);  // 00289432 mov eax, [esi+0x224]
    c.edi = R32(0x971AA8u);  // 00289438 mov edi, [0x00971AA8]
    if (R32(c.edi + 0x478u) != c.eax) goto loc_0028944D;  // 00289444 jnz 0x0028944D
    c.edi = 0x1u;  // 00289446 mov edi, 0x01
    goto loc_0028944F;  // 0028944B jmp 0x0028944F
loc_0028944D:
    c.edi = 0u;  // 0028944D xor edi, edi
loc_0028944F:
    if (c.esi != c.edx) {  // 00289451 jz 0x00289465
        if (c.edi != 0) goto loc_0028946A;  // 00289455 jnz 0x0028946A
        c.eax = R32(c.edx + 0x3CCu);  // 00289457 mov eax, [edx+0x3CC]
        if (c.eax == 0) goto loc_0028946A;  // 0028945F jz 0x0028946A
        if (R32(c.eax) != c.esi) goto loc_0028946A;  // 00289463 jnz 0x0028946A
    }
    c.edi = 0x1u;  // 00289465 mov edi, 0x01
loc_0028946A:
    ua = (c.ecx & 0xFF); ub = 0xEu;
    c.edx = R32(c.esp + 0x1Cu);  // 0028946D mov edx, [esp+0x1C]
    c.eax = R32(c.edx * 4 + 0x8DA6E0u);  // 00289471 mov eax, [edx*4+0x8DA6E0]
    W32(c.esp + 0x10u, c.eax);  // 00289478 mov [esp+0x10], eax
    if (ua != ub) goto loc_00289490;  // 0028947C jnz 0x00289490
    if (R32(c.esp + 0x18u) != 0xA4u) goto loc_00289490;  // 00289486 jnz 0x00289490
    W32(c.esp + 0x10u, 0x83872Cu);  // 00289488 mov dword ptr [esp+0x10], 0x83872C
loc_00289490:
    if ((c.ecx & 0xFF) >= 0x11u) goto loc_00289512;  // 00289493 jnb 0x00289512
    c.ecx = c.edi;  // 0028949C mov ecx, edi
    c.eax = c.ebp;  // 0028949E mov eax, ebp
    CallAt(c, 0x00288DC0, 0x002894A5);  // 002894A0 call 0x00288DC0
    if (c.edi != 0) {  // 002894A7 jz 0x002894B9
        c.ecx = R32(c.ebx + 0x8u);  // 002894A9 mov ecx, [ebx+0x08]
        Push(c, 0x28u);  // 002894AC push 0x28
        Push(c, c.ecx);  // 002894AE push ecx
        c.eax = c.esi;  // 002894AF mov eax, esi
        CallAt(c, 0x002A62D0, 0x002894B6);  // 002894B1 call 0x002A62D0
        c.esp = c.esp + 0x8u;  // 002894B6 add esp, 0x08
    }
    if (R32(c.esp + 0x18u) == 0xA6u) {  // 002894C1 jnz 0x002894E5
        if (c.edi != 0) {  // 002894C5 jz 0x002894DF
            c.edx = R32(c.esp + 0x1Cu);  // 002894C7 mov edx, [esp+0x1C]
            c.eax = R32(c.ebx + 0x8u);  // 002894CB mov eax, [ebx+0x08]
            Push(c, c.edx);  // 002894CE push edx
            Push(c, 0xFFFFFFFFu);  // 002894CF push 0xFFFFFFFF
            Push(c, 0x9u);  // 002894D1 push 0x09
            Push(c, c.eax);  // 002894D3 push eax
            Push(c, c.esi);  // 002894D4 push esi
            CallAt(c, 0x002A6600, 0x002894DA);  // 002894D5 call 0x002A6600
            c.esp = c.esp + 0x14u;  // 002894DA add esp, 0x14
            goto loc_00289512;  // 002894DD jmp 0x00289512
        }
        Push(c, 0xFFFFFFFFu);  // 002894DF push 0xFFFFFFFF
        Push(c, 0xAu);  // 002894E1 push 0x0A
        goto loc_00289505;  // 002894E3 jmp 0x00289505
    }
    if (c.edi != 0) {  // 002894E7 jz 0x00289501
        c.edx = R32(c.esp + 0x1Cu);  // 002894E9 mov edx, [esp+0x1C]
        c.eax = R32(c.ebx + 0x8u);  // 002894ED mov eax, [ebx+0x08]
        Push(c, c.edx);  // 002894F0 push edx
        Push(c, 0x0u);  // 002894F1 push 0x00
        Push(c, 0x7u);  // 002894F3 push 0x07
        Push(c, c.eax);  // 002894F5 push eax
        Push(c, c.esi);  // 002894F6 push esi
        CallAt(c, 0x002A6600, 0x002894FC);  // 002894F7 call 0x002A6600
        c.esp = c.esp + 0x14u;  // 002894FC add esp, 0x14
        goto loc_00289512;  // 002894FF jmp 0x00289512
    }
    Push(c, 0x1u);  // 00289501 push 0x01
    Push(c, 0x8u);  // 00289503 push 0x08
loc_00289505:
    c.ecx = R32(c.ebx + 0x8u);  // 00289505 mov ecx, [ebx+0x08]
    Push(c, c.ecx);  // 00289508 push ecx
    Push(c, c.esi);  // 00289509 push esi
    CallAt(c, 0x002A64E0, 0x0028950F);  // 0028950A call 0x002A64E0
    c.esp = c.esp + 0x10u;  // 0028950F add esp, 0x10
loc_00289512:
    c.edx = R32(0x95F4D8u);  // 00289512 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ebp * 4);  // 00289518 mov eax, [edx+ebp*4]
    c.ecx = R32(c.eax + 0x6D8u);  // 0028951B mov ecx, [eax+0x6D8]
    ua = c.ecx;
    c.ebx = Pop(c);  // 00289523 pop ebx
    if (ua != 0) goto loc_00289535;  // 00289524 jnz 0x00289535
    c.ecx = R32(c.esp + 0x14u);  // 00289526 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0028952A push ecx
    c.eax = c.esi;  // 0028952B mov eax, esi
    CallAt(c, 0x002887F0, 0x00289532);  // 0028952D call 0x002887F0
    c.esp = c.esp + 0x4u;  // 00289532 add esp, 0x04
loc_00289535:
    c.edi = Pop(c);  // 00289535 pop edi
    c.esi = Pop(c);  // 00289536 pop esi
    c.ebp = Pop(c);  // 00289537 pop ebp
    c.ecx = Pop(c);  // 00289538 pop ecx
    return Ret(c);  // 00289539 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002893B0) { decomp::exact::CG_FireWeapon(ctx); }

// the direction in eax, the cent in ecx, the weapon in edi; the start and extra on the stack. The game's frame:
// ebp pushed, aligned to 16, 0x48 bytes, ebx and esi pushed
namespace decomp::exact {
static void CG_Bullet(X86Context& c) {
    Push(c, c.ebp);  // 0028A370 push ebp
    c.ebp = c.esp;  // 0028A371 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0028A373 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 0028A376 sub esp, 0x48
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028A379 movups xmm0, [eax]
    Push(c, c.ebx);  // 0028A37C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0028A37D mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0028A380 push esi
    c.esi = c.ecx;  // 0028A381 mov esi, ecx
    c.ecx = c.ebx;  // 0028A383 mov ecx, ebx
    c.edx = R32(c.ecx);  // 0028A385 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0028A387 mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0028A38A mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 0028A38E mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 0028A391 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 0028A395 mov eax, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028A398 movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 0028A39D mov ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edx);  // 0028A3A1 mov [esp+0x28], edx
    c.edx = R32(c.esp + 0x14u);  // 0028A3A5 mov edx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.eax);  // 0028A3A9 mov [esp+0x2C], eax
    c.eax = R32(c.esp + 0x18u);  // 0028A3AD mov eax, [esp+0x18]
    W32(c.esp + 0x30u, c.ecx);  // 0028A3B1 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0028A3B5 mov ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.edx);  // 0028A3B9 mov [esp+0x34], edx
    c.edx = R32(c.ebp + 0xCu);  // 0028A3BD mov edx, [ebp+0x0C]
    W32(c.esp + 0x38u, c.eax);  // 0028A3C0 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 0028A3C4 mov [esp+0x3C], ecx
    c.ecx = R32(0x95F4D8u);  // 0028A3C8 mov ecx, [0x0095F4D8]
    W32(c.esp + 0x40u, c.edx);  // 0028A3CE mov [esp+0x40], edx
    c.edx = R32(c.ecx + c.edi * 4);  // 0028A3D2 mov edx, [ecx+edi*4]
    c.eax = c.esp + 0x20u;  // 0028A3D5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0028A3D9 push eax
    c.eax = R32(c.edx + 0xA8u);  // 0028A3DA mov eax, [edx+0xA8]
    Push(c, c.eax);  // 0028A3E0 push eax
    c.eax = c.esi;  // 0028A3E1 mov eax, esi
    CallAt(c, 0x002A61F0, 0x0028A3E8);  // 0028A3E3 call 0x002A61F0
    c.eax = R32(c.esi + 0x248u);  // 0028A3E8 mov eax, [esi+0x248]
    c.esp = c.esp + 0x8u;  // 0028A3EE add esp, 0x08
    if (c.eax == 0) goto loc_0028A417;  // 0028A3F3 jz 0x0028A417
    if (R32(c.eax + 0x1A4u) == c.edi) {  // 0028A3FB jnz 0x0028A404
        c.eax = 0x838714u;  // 0028A3FD mov eax, 0x838714
        goto loc_0028A41C;  // 0028A402 jmp 0x0028A41C
    }
    if (c.eax == 0) goto loc_0028A417;  // 0028A406 jz 0x0028A417
    c.ecx = R32(c.eax + 0x188u);  // 0028A408 mov ecx, [eax+0x188]
    c.eax = R32(c.ecx * 4 + 0x8DA6E0u);  // 0028A40E mov eax, [ecx*4+0x8DA6E0]
    goto loc_0028A41C;  // 0028A415 jmp 0x0028A41C
loc_0028A417:
    c.eax = R32(0x8DA6E0u);  // 0028A417 mov eax, [0x008DA6E0]
loc_0028A41C:
    c.esi = R32(c.esi + 0x224u);  // 0028A41C mov esi, [esi+0x224]
    Push(c, c.edi);  // 0028A422 push edi
    Push(c, c.ebx);  // 0028A423 push ebx
    Push(c, c.esi);  // 0028A424 push esi
    CallAt(c, 0x00289270, 0x0028A42A);  // 0028A425 call 0x00289270
    c.esp = c.esp + 0xCu;  // 0028A42A add esp, 0x0C
    c.esi = Pop(c);  // 0028A42D pop esi
    c.ebx = Pop(c);  // 0028A42E pop ebx
    c.esp = c.ebp;  // 0028A42F mov esp, ebp
    c.ebp = Pop(c);  // 0028A431 pop ebp
    return Ret(c);  // 0028A432 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A370) { decomp::exact::CG_Bullet(ctx); }

// ---- from cg_hud.cpp ----
// The client game's HUD, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. His side anchoring for wide screens is
// left out: this port's ultrawide HUD (src/game/ultrawide.cpp) places these texts where the game draws them.
namespace decomp {
namespace {

constexpr uint32_t kCvarGet = 0x0029C2D0;        // Cvar_Get(name, default, flags)
constexpr uint32_t kLocHashKey = 0x00024440;     // Loc_HashKey(eax text)
constexpr uint32_t kZoneFindByHash = 0x002984F0;  // Zone_FindByHash(eax zone, key)
constexpr uint32_t kVa = 0x002A93D0;             // va(format, ...)
constexpr uint32_t kGetHudElemText = 0x0027CC80;   // CG_GetHudElemText(eax index)
constexpr uint32_t kSubstituteLabel = 0x00275B60;  // HudElem_SubstituteLabel(edx size, edi layout, buffer)
constexpr uint32_t kLocCountChars = 0x002C0120;    // Loc_CountChars(edx text)
constexpr uint32_t kTextWidth = 0x0023FC70;        // RE_TextWidth(text, font, scale, 0, 0)
constexpr uint32_t kTextHeightFn = 0x00928574;     // the renderer's text height, a function pointer
constexpr uint32_t kEmpty = 0x0082DFEB;            // ""
constexpr uint32_t kAlignedText = 0x00277700;      // CG_DrawHudElemAlignedText
constexpr uint32_t kDrawMaterial = 0x0027F040;     // CG_DrawHudElemMaterial
constexpr uint32_t kLoadingIcon = 0x002960A0;      // SCR_UpdateLoadingIcon
constexpr uint32_t kRegisterShader = 0x0023EC30;   // RE_RegisterShader(edx name)
constexpr uint32_t kDrawRotatedPic = 0x0027CF40;   // CG_DrawRotatedPic(x, y, w, h, shader; xmm0 angle)
constexpr uint32_t kSetColorFn = 0x0092852C;       // the renderer's SetColor, a function pointer
constexpr uint32_t kStretchPicFn = 0x00928530;     // the renderer's DrawStretchPic, a function pointer
constexpr uint32_t kDrawTextFn = 0x00928578;     // the renderer's text draw, a function pointer

// (x, y, font 4, scale 1/3, colour, text, 16, 0, style 3)
void DrawText(float x, float y, const float color[4], uint32_t text) {
    GuestArray<float, 4> c({color[0], color[1], color[2], color[3]});
    Call(title_global<uint32_t>(kDrawTextFn),
         {Bits(x), Bits(y), 4, Bits(0x1.555556p-2f), c.addr(), text, Bits(16.0f), 0, 3});
}
}  // namespace

// a timer element's value in ms (+0x5c its end or start time against cg.time 0x0097253c): types 4, 6, 8 count down
// (+999, +99 or exact, for the display's rounding), 5, 7, 9 count up; never below 0
int32_t HudElem_GetTimerValue(uint32_t elem) {
    const uint32_t now = title_global<uint32_t>(0x0097253C);
    const uint32_t time = at<uint32_t>(elem, 0x5C);
    int32_t value;
    switch (at<uint32_t>(elem, 0)) {
    case 4: value = Wrap(time - now + 999); break;
    case 6: value = Wrap(time - now + 99); break;
    case 8: value = Wrap(time - now); break;
    case 5:
    case 7:
    case 9: value = Wrap(now - time); break;
    default: return 0;
    }
    return value >= 0 ? value : 0;
}

// the timer as text, "m:ss" or "h:mm:ss"
uint32_t HudElem_FormatTimer(uint32_t elem) {
    const int32_t seconds = HudElem_GetTimerValue(elem) / 1000;
    const int32_t hours = seconds / 3600;
    const int32_t rest = seconds - hours * 3600;
    const int32_t minutes = rest / 60;
    const int32_t secs = rest - minutes * 60;
    if (hours) return Call(kVa, {0x00839968, uint32_t(hours), uint32_t(minutes), uint32_t(secs)});  // "%i:%02i:%02i"
    return Call(kVa, {0x00839960, uint32_t(minutes), uint32_t(secs)});                           // "%i:%02i"
}

// the timer as text with tenths, "m:ss.t" or "h:mm:ss.t"
uint32_t HudElem_FormatTenthsTimer(uint32_t elem) {
    const int32_t total = HudElem_GetTimerValue(elem) / 100;
    const int32_t hours = total / 36000;
    const int32_t rest = total - hours * 36000;
    const int32_t minutes = rest / 600;
    const int32_t rest2 = rest - minutes * 600;
    const int32_t secs = rest2 / 10;
    const int32_t tenths = rest2 - secs * 10;
    if (hours)
        return Call(kVa, {0x00839950, uint32_t(hours), uint32_t(minutes), uint32_t(secs), uint32_t(tenths)});  // "%i:%02i:%02i.%i"
    return Call(kVa, {0x00839944, uint32_t(minutes), uint32_t(secs), uint32_t(tenths)});  // "%i:%02i.%i"
}

// HUD element types: 1 label, 2 value, 4-7 timers are text; 3 a material, 8 and 9 clocks have a size
bool HudElemIsText(int32_t type) { return type == 1 || type == 2 || (type >= 4 && type <= 7); }
bool HudElemIsSized(int32_t type) { return type == 3 || type == 8 || type == 9; }

// a size field of the element, or the layout's font height (+0x28) when it is 0
float HudElemSize(uint32_t elem, uint32_t offset, uint32_t layout) {
    const int32_t v = at<int32_t>(elem, offset);
    return v ? float(v) : at<float>(layout, 0x28);
}

// a size scaling from its old value (from_offset) to its new one (to_offset) over +0x48 ms from +0x44
float HudElemScaledSize(uint32_t elem, uint32_t to_offset, uint32_t from_offset, uint32_t layout) {
    const float to = HudElemSize(elem, to_offset, layout);
    const int32_t duration = at<int32_t>(elem, 0x48);
    if (duration <= 0) return to;
    const int32_t t = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(elem, 0x44));
    if (t >= duration) return to;
    const float from = HudElemSize(elem, from_offset, layout);
    const float step = g(0x0083EB20) / float(duration) * float(t);  // each step rounded as the game does
    const float change = step * (to - from);
    return change + from;
}

// the element's width: a text's (layout +0x1c) or its size, plus the label's width (layout +0x14)
float HudElem_GetWidth(uint32_t elem, uint32_t layout) {
    const int32_t type = at<int32_t>(elem, 0);
    if (HudElemIsText(type)) return at<float>(layout, 0x1C) + at<float>(layout, 0x14);
    if (!HudElemIsSized(type)) return 0.0f;
    return at<float>(layout, 0x14) + HudElemScaledSize(elem, 0x30, 0x3C, layout);
}

// the element's height: a text's font height or its size; never below the font height when it has a label (+0x10)
float HudElem_GetHeight(uint32_t elem, uint32_t layout) {
    const int32_t type = at<int32_t>(elem, 0);
    const float font_height = at<float>(layout, 0x28);
    float height;
    if (HudElemIsText(type))
        height = font_height;
    else if (HudElemIsSized(type))
        height = HudElemScaledSize(elem, 0x34, 0x40, layout);
    else
        return 0.0f;
    if (at<uint32_t>(layout, 0x10) && font_height > height) return font_height;
    return height;
}
namespace {

// a text's width: printable characters times the fixed width, or the font's measure
float LayoutTextWidth(uint32_t layout, uint32_t text, float zero) {
    const float fixed = at<float>(layout, 0x2C);
    if (!(fixed == zero)) return float(int32_t(CallReg(&X86Context::edx, text, kLocCountChars, {}))) * fixed;
    return float(int32_t(Call(kTextWidth, {text, at<uint32_t>(layout, 0x20), at<uint32_t>(layout, 0x24), 0, 0})));
}

// a position moving from +from to +to over +0x58 ms from +0x54, then aligned by +align (1 centred, 2 right / bottom)
float LayoutPosition(uint32_t elem, uint32_t to, uint32_t from, uint32_t align, float extent, float one, float half) {
    const int32_t move = at<int32_t>(elem, 0x58);
    float v;
    int32_t t;
    if (move > 0 && (t = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(elem, 0x54))) < move) {
        const float per_ms = one / float(move);
        const float moved = float(Wrap((at<uint32_t>(elem, to) - at<uint32_t>(elem, from)) * uint32_t(t))) * per_ms;
        v = moved + float(at<int32_t>(elem, from));
    } else {
        v = float(at<int32_t>(elem, to));
    }
    switch (at<int32_t>(elem, align)) {
    case 1: v = v - extent * half; break;
    case 2: v = v - extent; break;
    default: break;
    }
    return v;
}
}  // namespace

// a HUD element's layout: its font, label and value texts with their widths, size, position and colour
void CG_DrawHudElemText(uint32_t layout, uint32_t elem, uint32_t buffer, uint32_t size) {
    const float font_scale = at<float>(elem, 0x0C);
    switch (at<int32_t>(elem, 0x10)) {
    case 0: {
        at<int32_t>(layout, 0x20) = 0;
        const float scale = font_scale * g(0x0083EC24);
        at<float>(layout, 0x24) = scale;
        at<float>(layout, 0x28) = float(int32_t(Call(title_global<uint32_t>(kTextHeightFn), {0, Bits(scale)})));
        at<float>(layout, 0x2C) = 0.0f;
        break;
    }
    case 1:
        at<int32_t>(layout, 0x20) = 4;
        at<float>(layout, 0x24) = font_scale * g(0x0083ED74);
        at<float>(layout, 0x28) = g(0x0083EBB8);
        at<float>(layout, 0x2C) = g(0x0083EBB8);
        break;
    case 2:
        at<int32_t>(layout, 0x20) = 5;
        at<float>(layout, 0x24) = font_scale * g(0x0083ED74);
        at<float>(layout, 0x28) = g(0x0083EBB8);
        at<float>(layout, 0x2C) = g(0x0083ED78);
        break;
    default: break;
    }
    const uint32_t label = at<uint32_t>(elem, 0x2C);
    at<uint32_t>(layout, 0x10) = label ? CallEax(kGetHudElemText, label, {}) : kEmpty;
    uint32_t value = kEmpty;
    switch (at<int32_t>(elem, 0)) {
    case 1:
        if (at<uint32_t>(elem, 0x68)) value = CallEax(kGetHudElemText, at<uint32_t>(elem, 0x68), {});
        break;
    case 2: {
        const uint64_t number = std::bit_cast<uint64_t>(double(at<float>(elem, 0x64)));
        value = Call(kVa, {0x008324D4, uint32_t(number), uint32_t(number >> 32)});  // "%g"
        break;
    }
    case 4:
    case 5: value = CallReg(&X86Context::ecx, elem, 0x002778E0, {}); break;  // HudElem_FormatTimer
    case 6:
    case 7: value = CallReg(&X86Context::ecx, elem, 0x00277850, {}); break;  // HudElem_FormatTenthsTimer
    default: break;
    }
    at<uint32_t>(layout, 0x18) = value;
    if (at<char>(at<uint32_t>(layout, 0x10), 0) && at<char>(at<uint32_t>(layout, 0x18), 0))
        CallRegs(kSubstituteLabel, {{&X86Context::edx, size}, {&X86Context::edi, layout}}, {buffer});
    const uint32_t label_text = at<uint32_t>(layout, 0x10);
    at<float>(layout, 0x14) = at<char>(label_text, 0) ? LayoutTextWidth(layout, label_text, g(0x0083EAFC)) : 0.0f;
    const uint32_t value_text = at<uint32_t>(layout, 0x18);
    at<float>(layout, 0x1C) = at<char>(value_text, 0) ? LayoutTextWidth(layout, value_text, 0.0f) : 0.0f;
    const float w = HudElem_GetWidth(elem, layout);
    at<float>(layout, 0x08) = w;
    const float h = HudElem_GetHeight(elem, layout);
    at<float>(layout, 0x0C) = h;
    const float one = g(0x0083EB20), half = g(0x0083EB24);
    at<float>(layout, 0x00) = LayoutPosition(elem, 0x04, 0x4C, 0x14, w, one, half);
    at<float>(layout, 0x04) = LayoutPosition(elem, 0x08, 0x50, 0x18, h, one, half);
    // the colour from the bytes +0x1c, fading from +0x20 over +0x28 ms from +0x24
    const float to_unit = g(0x0083EB30);  // 1/255
    const int32_t fade = at<int32_t>(elem, 0x28);
    int32_t t;
    if (fade > 0 && (t = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(elem, 0x24))) < fade && t >= 0) {
        const float frac = float(t) / float(fade);
        for (uint32_t i = 0; i < 4; i++) {
            const int32_t to = at<uint8_t>(elem, 0x1C + i), from = at<uint8_t>(elem, 0x20 + i);
            const float moved = float(to - from) * frac;
            const float c = moved + float(from);
            at<float>(layout, 0x30 + i * 4) = c * to_unit;
        }
    } else {
        for (uint32_t i = 0; i < 4; i++) at<float>(layout, 0x30 + i * 4) = float(at<uint8_t>(elem, 0x1C + i)) * to_unit;
    }
}

// a clock element (types 8 and 9): its material (+0x38) as the face, and "<material name>needle" turned by the timer
// (a full turn per +0x60 ms, else 65536 / 1.09227 ms), sized like a material element and aligned by +0x18
void CG_DrawHudElemClock(uint32_t elem, uint32_t layout) {
    const uint32_t material = at<uint32_t>(elem, 0x38);
    if (!material) return;
    GuestArray<char, 0x80> name({});
    char* n = static_cast<char*>(kernel::HostPtr(name.addr()));
    const char* source = static_cast<const char*>(kernel::HostPtr(material + 0x58));
    uint32_t len = 0;
    while ((n[len] = source[len]) != 0) len++;
    std::memcpy(n + len, kernel::HostPtr(0x0083993C), 7);  // "needle"
    const uint32_t needle = CallReg(&X86Context::edx, name.addr(), kRegisterShader, {});
    const float value = float(HudElem_GetTimerValue(elem));
    const int32_t period = at<int32_t>(elem, 0x60);
    int32_t turn;
    if (period) {
        const float turns = value * g(0x0083EBCC) / float(period);
        turn = sse_cvtt(turns * g(0x0083EBD8)) & 0xFFFF;
    } else {
        turn = sse_cvtt(value * g(0x0083F06C)) & 0xFFFF;
    }
    const float angle = float(turn) * g(0x0083EBD4);
    const float w = HudElemScaledSize(elem, 0x30, 0x3C, layout);
    const float h = HudElemScaledSize(elem, 0x34, 0x40, layout);
    const float x = at<float>(layout, 0x00), top = at<float>(layout, 0x04), box_h = at<float>(layout, 0x0C);
    float y;
    switch (at<int32_t>(elem, 0x18)) {
    case 0: y = top; break;
    case 1: {
        const float space = (box_h - h) * g(0x0083EB24);
        y = space + top;
        break;
    }
    case 2: y = (box_h + top) - h; break;
    default: y = 0.0f; break;
    }
    const uint32_t set_color = title_global<uint32_t>(kSetColorFn);
    Call(set_color, {layout + 0x30});
    const float xs = g(0x009758B8), ys = g(0x009758BC);
    Call(title_global<uint32_t>(kStretchPicFn), {Bits(xs * x), Bits(ys * y), Bits(xs * w), Bits(ys * h), 0, 0,
                                                 Bits(1.0f), Bits(1.0f), material});
    t_ctx->xmm[0].f[0] = angle;  // CG_DrawRotatedPic takes the angle in xmm0
    Call(kDrawRotatedPic, {Bits(x), Bits(y), Bits(w), Bits(h), needle});
    Call(set_color, {0});
}

// one script HUD element on screen: its layout (CG_DrawHudElemText), then the label and the value text, its material
// or its clock; an element at sort -777 ([0x0083ebb4]) also turns the loading icon while the game is not paused
void CG_DrawHudElem(uint32_t elem) {
    GuestArray<uint8_t, 0x2040> frame({});  // the layout (0x40 bytes), then the text buffer (0x2000)
    const uint32_t layout = frame.addr(), buffer = frame.addr() + 0x40;
    CG_DrawHudElemText(layout, elem, buffer, 0x2000);
    const auto aligned_text = [&](uint32_t text) {  // CG_DrawHudElemAlignedText(eax layout, text, elem)
        CallRegs(kAlignedText, {{&X86Context::eax, layout}, {&X86Context::esi, elem}, {&X86Context::ebx, elem}},
                 {text, elem});
    };
    const uint32_t label = at<uint32_t>(layout, 0x10);
    if (at<char>(label, 0)) {
        aligned_text(label);
        at<float>(layout, 0x00) = at<float>(layout, 0x00) + at<float>(layout, 0x14);
    }
    switch (at<int32_t>(elem, 0)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
        if (at<char>(at<uint32_t>(layout, 0x18), 0)) aligned_text(at<uint32_t>(layout, 0x18));
        break;
    case 3:  // CG_DrawHudElemMaterial(esi elem, ebx layout)
        CallRegs(kDrawMaterial, {{&X86Context::esi, elem}, {&X86Context::ebx, layout}}, {});
        break;
    case 8:
    case 9: CG_DrawHudElemClock(elem, layout); break;
    default: break;
    }
    const uint32_t paused = Call(kCvarGet, {0x0082CA00, 0x0082E098, 0});  // "cl_paused", "0"
    if (at<float>(elem, 0x6C) == g(0x0083EBB4) && !at<uint32_t>(paused, 0x20)) Call(kLoadingIcon, {0});
}

void CG_FillRect(uint32_t color, float x, float y, float w, float h);  // cgame.cpp

// HUD notices: the timed message configstring (0x00975810, green, fading with its timer 0x0095f65c / 3) unless
// letterboxed, "Quad Speed" while 0x0095bd54 > 190, and "INGAME_CHECKPOINT_REACHED" (localized) while the checkpoint
// timer (+0x34c of 0x0095f4e0) runs; the timers count down by the frame time 0x008ddaa0.
void CG_DrawCheckpointReached() {
    const uint32_t letterbox = Call(kCvarGet, {0x00835390, 0x0082e098, 0});
    const float one = g(0x0083eb20);
    float& message_time = title_global<float>(0x0095f65c);
    const float t = message_time;
    if (t > 0.0f && !at<uint32_t>(letterbox, 0x20)) {
        const float color[4] = {0.0f, one, 0.0f, t / g(0x0083ec9c)};
        message_time = t - g(0x008ddaa0);
        const uint32_t string = title_global<uint32_t>(0x00975810);
        DrawText(30.0f, 314.0f, color, string ? string + 6 : 0);
    }
    if (title_global<int32_t>(0x0095bd54) > 0xbe) {
        const float white[4] = {one, one, one, one};
        DrawText(500.0f, 64.0f, white, 0x00839ab8);
    }
    const uint32_t game = title_global<uint32_t>(0x0095f4e0);
    float& checkpoint = at<float>(game, 0x34c);
    if (checkpoint > 0.0f) {
        const float color[4] = {one, one, 0.0f, checkpoint / g(0x0083ece8)};
        checkpoint = checkpoint - g(0x008ddaa0);
        uint32_t text = 0x00839a9c;
        const uint32_t zone = title_global<uint32_t>(0x0095f5d8);
        const uint32_t key = CallEax(kLocHashKey, text, {});
        const uint32_t entry = CallEax(kZoneFindByHash, zone, {key});
        if (entry) {
            text = at<uint32_t>(entry, 8);
            if (!text) text = 0x008379b4;
        }
        DrawText(50.0f, 64.0f, color, text);
    }
}
}  // namespace

DECOMP_FUNC(0027BD90) {
    decomp::CG_DrawCheckpointReached();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h, colour, fraction on the stack; flags in ebx, background colour in ecx, full colour in edx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a bar filled to fraction (flags: 4 vertical, 1 filled from the far end, 2 centred; 0x10 a background in back_color,
// or white at 0.25 without one, with the bar inset by 2, or 6 / 12 with 0x20, not at all with 0x40; 0x100 the fill
// blended towards full_color by fraction; without 8 every alpha times the HUD alpha 0x0094b5d8)
static void CG_DrawBar(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 00279900 sub esp, 0x30
    c.eax = R32(c.esp + 0x44u);  // 00279903 mov eax, [esp+0x44]
    LoadSS(c, 4, R32(c.eax));  // 00279907 movss xmm4, dword ptr [eax]
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 0027990B movss xmm5, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00279910 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 3, R32(c.eax + 0xCu));  // 00279915 movss xmm3, dword ptr [eax+0x0C]
    LoadSS(c, 0, R32(0x83EB20u));  // 0027991A movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(0x83EC24u));  // 00279922 movss xmm2, dword ptr [0x0083EC24]
    c.eax = c.ebx;  // 0027992A mov eax, ebx
    c.eax = c.eax & 0x10u;  // 0027992C and eax, 0x10
    ua = c.eax;
    W32(c.esp, c.xmm[0].u[0]);  // 0027992F movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00279934 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027993A movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00279940 movss [esp+0x0C], xmm2
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 00279946 movss [esp+0x10], xmm4
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0027994C movss [esp+0x14], xmm5
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00279952 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 00279958 movss [esp+0x1C], xmm3
    if (ua == 0) goto loc_0027998E;  // 0027995E jz 0x0027998E
    if (c.ecx == 0) goto loc_0027998E;  // 00279962 jz 0x0027998E
    LoadSS(c, 1, R32(c.ecx));  // 00279964 movss xmm1, dword ptr [ecx]
    LoadSS(c, 2, R32(c.ecx + 0xCu));  // 00279968 movss xmm2, dword ptr [ecx+0x0C]
    W32(c.esp, c.xmm[1].u[0]);  // 0027996D movss [esp], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00279972 movss xmm1, dword ptr [ecx+0x04]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00279977 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0027997D movss xmm1, dword ptr [ecx+0x08]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00279982 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00279988 movss [esp+0x0C], xmm2
loc_0027998E:
    if (((c.ebx & 0xFF) & 0x8u) == 0) {  // 00279991 jnz 0x002799CF
        ua = c.edx;
        LoadSS(c, 1, R32(0x94B5D8u));  // 00279995 movss xmm1, dword ptr [0x0094B5D8]
        c.xmm[6] = c.xmm[1];  // 0027999D movaps xmm6, xmm1
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 002799A0 mulss xmm6, xmm3
        c.xmm[3] = c.xmm[6];  // 002799A4 movaps xmm3, xmm6
        W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002799A7 movss [esp+0x1C], xmm3
        if (ua != 0) {  // 002799AD jz 0x002799C5
            LoadSS(c, 6, R32(c.edx + 0xCu));  // 002799AF movss xmm6, dword ptr [edx+0x0C]
            c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 002799B4 mulss xmm6, xmm1
            W32(c.edx + 0xCu, c.xmm[6].u[0]);  // 002799B8 movss [edx+0x0C], xmm6
            LoadSS(c, 1, R32(0x94B5D8u));  // 002799BD movss xmm1, dword ptr [0x0094B5D8]
        }
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002799C5 mulss xmm1, xmm2
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002799C9 movss [esp+0x0C], xmm1
    }
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 002799CF movss xmm2, dword ptr [esp+0x48]
    Push(c, c.esi);  // 002799D5 push esi
    c.esi = c.ebx;  // 002799D6 mov esi, ebx
    c.esi = c.esi & 0x100u;  // 002799D8 and esi, 0x100
    if (c.esi != 0) {  // 002799DE jz 0x00279A4D
        LoadSS(c, 6, R32(c.edx));  // 002799E0 movss xmm6, dword ptr [edx]
        c.xmm[1] = c.xmm[0];  // 002799E4 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002799E7 subss xmm1, xmm2
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002799EB mulss xmm6, xmm2
        c.xmm[7] = c.xmm[1];  // 002799EF movaps xmm7, xmm1
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 002799F2 mulss xmm7, xmm4
        LoadSS(c, 4, R32(c.edx + 0x4u));  // 002799F6 movss xmm4, dword ptr [edx+0x04]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002799FB mulss xmm4, xmm2
        c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002799FF addss xmm6, xmm7
        W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 00279A03 movss [esp+0x24], xmm6
        c.xmm[6] = c.xmm[1];  // 00279A09 movaps xmm6, xmm1
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[5].f[0];  // 00279A0C mulss xmm6, xmm5
        c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 00279A10 addss xmm4, xmm6
        W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 00279A14 movss [esp+0x28], xmm4
        LoadSS(c, 4, R32(c.edx + 0x8u));  // 00279A1A movss xmm4, dword ptr [edx+0x08]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00279A1F mulss xmm4, xmm2
        c.xmm[5] = c.xmm[1];  // 00279A23 movaps xmm5, xmm1
        c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x1Cu);  // 00279A26 mulss xmm5, [esp+0x1C]
        c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[5].f[0];  // 00279A2C addss xmm4, xmm5
        W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 00279A30 movss [esp+0x2C], xmm4
        LoadSS(c, 4, R32(c.edx + 0xCu));  // 00279A36 movss xmm4, dword ptr [edx+0x0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00279A3B mulss xmm4, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00279A3F mulss xmm1, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00279A43 addss xmm4, xmm1
        W32(c.esp + 0x30u, c.xmm[4].u[0]);  // 00279A47 movss [esp+0x30], xmm4
    }
    if (c.eax == 0) goto loc_00279B0D;  // 00279A4F jz 0x00279B0D
    c.eax = R32(c.esp + 0x44u);  // 00279A55 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x40u);  // 00279A59 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x3Cu);  // 00279A5D mov edx, [esp+0x3C]
    Push(c, c.eax);  // 00279A61 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 00279A62 mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 00279A66 push ecx
    Push(c, c.edx);  // 00279A67 push edx
    Push(c, c.eax);  // 00279A68 push eax
    c.eax = c.esp + 0x14u;  // 00279A69 lea eax, [esp+0x14]
    CallAt(c, 0x00277BD0, 0x00279A72);  // 00279A6D call 0x00277BD0
    LoadSS(c, 4, R32(c.esp + 0x4Cu));  // 00279A72 movss xmm4, dword ptr [esp+0x4C]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00279A78 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 00279A7E movss xmm3, dword ptr [esp+0x50]
    LoadSS(c, 5, R32(c.esp + 0x48u));  // 00279A84 movss xmm5, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 00279A8A movss xmm2, dword ptr [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 00279A90 add esp, 0x10
    if (((c.ebx & 0xFF) & 0x40u) != 0) goto loc_00279AB9;  // 00279A96 jnz 0x00279AB9
    if (((c.ebx & 0xFF) & 0x20u) == 0) goto loc_00279AD9;  // 00279A9B jz 0x00279AD9
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x83ECD0u);  // 00279A9D addss xmm4, [0x0083ECD0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83ECCCu);  // 00279AA5 subss xmm1, [0x0083ECCC]
    W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 00279AAD movss [esp+0x3C], xmm4
loc_00279AB3:
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00279AB3 movss [esp+0x44], xmm1
loc_00279AB9:
    LoadSS(c, 0, R32(0x83EB20u));  // 00279AB9 movss xmm0, dword ptr [0x0083EB20]
loc_00279AC1:
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_00279B74;  // 00279AC4 jz 0x00279B74
    if (((c.ebx & 0xFF) & 0x1u) == 0) goto loc_00279B27;  // 00279ACD jz 0x00279B27
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00279ACF subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00279AD3 mulss xmm0, xmm1
    goto loc_00279B3C;  // 00279AD7 jmp 0x00279B3C
loc_00279AD9:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00279AD9 movss xmm0, dword ptr [0x0083EBA8]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[0].f[0];  // 00279AE1 addss xmm5, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00279AE5 addss xmm4, xmm0
    LoadSS(c, 0, R32(0x83100Cu));  // 00279AE9 movss xmm0, dword ptr [0x0083100C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00279AF1 subss xmm3, xmm0
    W32(c.esp + 0x38u, c.xmm[5].u[0]);  // 00279AF5 movss [esp+0x38], xmm5
    W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 00279AFB movss [esp+0x3C], xmm4
    W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 00279B01 movss [esp+0x40], xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00279B07 subss xmm1, xmm0
    goto loc_00279AB3;  // 00279B0B jmp 0x00279AB3
loc_00279B0D:
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00279B0D movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 3, R32(c.esp + 0x40u));  // 00279B13 movss xmm3, dword ptr [esp+0x40]
    LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 00279B19 movss xmm4, dword ptr [esp+0x3C]
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 00279B1F movss xmm5, dword ptr [esp+0x38]
    goto loc_00279AC1;  // 00279B25 jmp 0x00279AC1
loc_00279B27:
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_00279B46;  // 00279B2A jz 0x00279B46
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00279B2C subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00279B30 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00279B34 mulss xmm0, [0x0083EB24]
loc_00279B3C:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00279B3C addss xmm0, xmm4
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00279B40 movss [esp+0x3C], xmm0
loc_00279B46:
    ua = c.esi;
    c.edx = R32(c.esp + 0x3Cu);  // 00279B48 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x38u);  // 00279B4C mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00279B50 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00279B51 mov ecx, [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00279B55 mulss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 00279B59 movss [esp], xmm1
    Push(c, c.ecx);  // 00279B5E push ecx
    Push(c, c.edx);  // 00279B5F push edx
    Push(c, c.eax);  // 00279B60 push eax
    if (ua == 0) goto loc_00279BC3;  // 00279B61 jz 0x00279BC3
    c.eax = c.esp + 0x34u;  // 00279B63 lea eax, [esp+0x34]
    CallAt(c, 0x00277BD0, 0x00279B6C);  // 00279B67 call 0x00277BD0
    c.esp = c.esp + 0x10u;  // 00279B6C add esp, 0x10
    c.esi = Pop(c);  // 00279B6F pop esi
    c.esp = c.esp + 0x30u;  // 00279B70 add esp, 0x30
    return Ret(c);  // 00279B73 ret
loc_00279B74:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 00279B77 jz 0x00279B83
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00279B79 subss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00279B7D mulss xmm0, xmm3
        goto loc_00279B98;  // 00279B81 jmp 0x00279B98
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_00279BA2;  // 00279B86 jz 0x00279BA2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00279B88 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00279B8C mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00279B90 mulss xmm0, [0x0083EB24]
loc_00279B98:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 00279B98 addss xmm0, xmm5
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00279B9C movss [esp+0x38], xmm0
loc_00279BA2:
    ua = c.esi;
    c.ecx = R32(c.esp + 0x44u);  // 00279BA4 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 00279BA8 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x38u);  // 00279BAC mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00279BB0 push ecx
    Push(c, c.ecx);  // 00279BB1 push ecx
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00279BB2 mulss xmm3, xmm2
    W32(c.esp, c.xmm[3].u[0]);  // 00279BB6 movss [esp], xmm3
    Push(c, c.edx);  // 00279BBB push edx
    Push(c, c.eax);  // 00279BBC push eax
    c.eax = c.esp + 0x34u;  // 00279BBD lea eax, [esp+0x34]
    if (ua != 0) goto loc_00279BC7;  // 00279BC1 jnz 0x00279BC7
loc_00279BC3:
    c.eax = c.esp + 0x24u;  // 00279BC3 lea eax, [esp+0x24]
loc_00279BC7:
    CallAt(c, 0x00277BD0, 0x00279BCC);  // 00279BC7 call 0x00277BD0
    c.esp = c.esp + 0x10u;  // 00279BCC add esp, 0x10
    c.esi = Pop(c);  // 00279BCF pop esi
    c.esp = c.esp + 0x30u;  // 00279BD0 add esp, 0x30
    return Ret(c);  // 00279BD3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00279900) { decomp::exact::CG_DrawBar(ctx); }

// the element in ecx; the value or text in eax
DECOMP_FUNC(00275D00) {
    ctx.eax = uint32_t(decomp::HudElem_GetTimerValue(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002778E0) {
    ctx.eax = decomp::HudElem_FormatTimer(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277850) {
    ctx.eax = decomp::HudElem_FormatTenthsTimer(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax, its layout in esi; the size in xmm0
namespace decomp::exact {
static void HudElem_GetWidth(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax);  // 00279750 mov ecx, [eax]
    c.ecx = c.ecx - 1u;  // 00279752 dec ecx
    if (c.ecx > 0x8u) goto loc_002797E4;  // 00279756 jnbe 0x002797E4
    c.ecx = uint32_t(R8(c.ecx + 0x2797F0u));  // 0027975C movzx ecx, byte ptr [ecx+0x2797F0]
    switch (R32(c.ecx * 4 + 0x2797E8u)) {  // 00279763 jmp [ecx*4+0x2797E8]
    case 0x27976Au: goto loc_0027976A;
    case 0x279775u: goto loc_00279775;
    default: return Jump(c, R32(c.ecx * 4 + 0x2797E8u));
    }
loc_0027976A:
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 0027976A movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x14u);  // 0027976F addss xmm0, [esi+0x14]
    return Ret(c);  // 00279774 ret
loc_00279775:
    c.ecx = R32(c.eax + 0x30u);  // 00279775 mov ecx, [eax+0x30]
    ua = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027977A cvtsi2ss xmm0, ecx
    if (ua == 0) {  // 0027977E jnz 0x00279785
        LoadSS(c, 0, R32(c.esi + 0x28u));  // 00279780 movss xmm0, dword ptr [esi+0x28]
    }
    c.edx = R32(c.eax + 0x48u);  // 00279785 mov edx, [eax+0x48]
    if (int32_t(c.edx) <= 0) goto loc_002797D7;  // 0027978A jle 0x002797D7
    c.ecx = R32(0x97253Cu);  // 0027978C mov ecx, [0x0097253C]
    c.ecx = c.ecx - R32(c.eax + 0x44u);  // 00279792 sub ecx, [eax+0x44]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_002797D7;  // 00279797 jnl 0x002797D7
    c.eax = R32(c.eax + 0x3Cu);  // 00279799 mov eax, [eax+0x3C]
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0027979E cvtsi2ss xmm2, eax
    if (ua == 0) {  // 002797A2 jnz 0x002797A9
        LoadSS(c, 2, R32(c.esi + 0x28u));  // 002797A4 movss xmm2, dword ptr [esi+0x28]
    }
    LoadSS(c, 1, R32(0x83EB20u));  // 002797A9 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002797B1 cvtsi2ss xmm3, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 002797B5 divss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002797B9 subss xmm0, xmm2
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002797BD cvtsi2ss xmm3, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002797C1 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002797C5 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002797C9 movss xmm0, dword ptr [esi+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 002797CE addss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002797D2 addss xmm0, xmm1
    return Ret(c);  // 002797D6 ret
loc_002797D7:
    c.xmm[1] = c.xmm[0];  // 002797D7 movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002797DA movss xmm0, dword ptr [esi+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002797DF addss xmm0, xmm1
    return Ret(c);  // 002797E3 ret
loc_002797E4:
    c.xmm[0] = X86Xmm{};  // 002797E4 xorps xmm0, xmm0
    return Ret(c);  // 002797E7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00279750) { decomp::exact::HudElem_GetWidth(ctx); }

namespace decomp::exact {
static void HudElem_GetHeight(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax);  // 002796A0 mov ecx, [eax]
    c.ecx = c.ecx - 1u;  // 002796A2 dec ecx
    if (c.ecx > 0x8u) goto loc_00279733;  // 002796A6 jnbe 0x00279733
    c.ecx = uint32_t(R8(c.ecx + 0x279740u));  // 002796AC movzx ecx, byte ptr [ecx+0x279740]
    switch (R32(c.ecx * 4 + 0x279738u)) {  // 002796B3 jmp [ecx*4+0x279738]
    case 0x2796BAu: goto loc_002796BA;
    case 0x2796C1u: goto loc_002796C1;
    default: return Jump(c, R32(c.ecx * 4 + 0x279738u));
    }
loc_002796BA:
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 002796BA movss xmm0, dword ptr [esi+0x28]
    goto loc_0027971E;  // 002796BF jmp 0x0027971E
loc_002796C1:
    c.ecx = R32(c.eax + 0x34u);  // 002796C1 mov ecx, [eax+0x34]
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002796C6 cvtsi2ss xmm1, ecx
    if (ua == 0) {  // 002796CA jnz 0x002796D1
        LoadSS(c, 1, R32(c.esi + 0x28u));  // 002796CC movss xmm1, dword ptr [esi+0x28]
    }
    c.edx = R32(c.eax + 0x48u);  // 002796D1 mov edx, [eax+0x48]
    if (int32_t(c.edx) <= 0) goto loc_0027971B;  // 002796D6 jle 0x0027971B
    c.ecx = R32(0x97253Cu);  // 002796D8 mov ecx, [0x0097253C]
    c.ecx = c.ecx - R32(c.eax + 0x44u);  // 002796DE sub ecx, [eax+0x44]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_0027971B;  // 002796E3 jnl 0x0027971B
    c.eax = R32(c.eax + 0x40u);  // 002796E5 mov eax, [eax+0x40]
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 002796EA cvtsi2ss xmm2, eax
    if (ua == 0) {  // 002796EE jnz 0x002796F5
        LoadSS(c, 2, R32(c.esi + 0x28u));  // 002796F0 movss xmm2, dword ptr [esi+0x28]
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002796F5 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002796FD cvtsi2ss xmm3, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 00279701 divss xmm0, xmm3
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 00279705 cvtsi2ss xmm3, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00279709 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027970D subss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00279711 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00279715 addss xmm0, xmm2
    goto loc_0027971E;  // 00279719 jmp 0x0027971E
loc_0027971B:
    c.xmm[0] = c.xmm[1];  // 0027971B movaps xmm0, xmm1
loc_0027971E:
    c.eax = R32(c.esi + 0x10u);  // 0027971E mov eax, [esi+0x10]
    if (c.eax == 0) goto loc_00279736;  // 00279723 jz 0x00279736
    LoadSS(c, 1, R32(c.esi + 0x28u));  // 00279725 movss xmm1, dword ptr [esi+0x28]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00279736;  // 0027972D jbe 0x00279736
    c.xmm[0] = c.xmm[1];  // 0027972F movaps xmm0, xmm1
    return Ret(c);  // 00279732 ret
loc_00279733:
    c.xmm[0] = X86Xmm{};  // 00279733 xorps xmm0, xmm0
loc_00279736:
    return Ret(c);  // 00279736 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002796A0) { decomp::exact::HudElem_GetHeight(ctx); }

// the layout in eax, the element in ebx; the label buffer and its size on the stack
namespace decomp::exact {
static void CG_DrawHudElemText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0027F460 push ecx
    Push(c, c.esi);  // 0027F461 push esi
    c.esi = c.eax;  // 0027F462 mov esi, eax
    c.eax = R32(c.ebx + 0x10u);  // 0027F464 mov eax, [ebx+0x10]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0027F467 sub eax, 0x00
    Push(c, c.edi);  // 0027F46A push edi
    if (ua != ub) {  // 0027F46B jz 0x0027F4CF
        c.eax = c.eax - 1u;  // 0027F46D dec eax
        if (c.eax != 0) {  // 0027F46E jz 0x0027F4A7
            c.eax = c.eax - 1u;  // 0027F470 dec eax
            if (c.eax != 0) goto loc_0027F50F;  // 0027F471 jnz 0x0027F50F
            W32(c.esi + 0x20u, 0x5u);  // 0027F477 mov dword ptr [esi+0x20], 0x05
            LoadSS(c, 0, R32(c.ebx + 0xCu));  // 0027F47E movss xmm0, dword ptr [ebx+0x0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED74u);  // 0027F483 mulss xmm0, [0x0083ED74]
            W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0027F48B movss [esi+0x24], xmm0
            LoadSS(c, 0, R32(0x83EBB8u));  // 0027F490 movss xmm0, dword ptr [0x0083EBB8]
            W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0027F498 movss [esi+0x28], xmm0
            LoadSS(c, 0, R32(0x83ED78u));  // 0027F49D movss xmm0, dword ptr [0x0083ED78]
            goto loc_0027F50A;  // 0027F4A5 jmp 0x0027F50A
        }
        W32(c.esi + 0x20u, 0x4u);  // 0027F4A7 mov dword ptr [esi+0x20], 0x04
        LoadSS(c, 0, R32(c.ebx + 0xCu));  // 0027F4AE movss xmm0, dword ptr [ebx+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED74u);  // 0027F4B3 mulss xmm0, [0x0083ED74]
        W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0027F4BB movss [esi+0x24], xmm0
        LoadSS(c, 0, R32(0x83EBB8u));  // 0027F4C0 movss xmm0, dword ptr [0x0083EBB8]
        W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0027F4C8 movss [esi+0x28], xmm0
        goto loc_0027F50A;  // 0027F4CD jmp 0x0027F50A
    }
    W32(c.esi + 0x20u, 0x0u);  // 0027F4CF mov dword ptr [esi+0x20], 0x00
    LoadSS(c, 0, R32(c.ebx + 0xCu));  // 0027F4D6 movss xmm0, dword ptr [ebx+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);  // 0027F4DB mulss xmm0, [0x0083EC24]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027F4E3 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0027F4E9 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0027F4ED push eax
    Push(c, 0x0u);  // 0027F4EE push 0x00
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0027F4F0 movss [esi+0x24], xmm0
    CallAt(c, R32(0x928574u), 0x0027F4FB);  // 0027F4F5 call [0x00928574]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F4FB cvtsi2ss xmm0, eax
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0027F4FF movss [esi+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 0027F504 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 0027F507 add esp, 0x08
loc_0027F50A:
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0027F50A movss [esi+0x2C], xmm0
loc_0027F50F:
    c.eax = R32(c.ebx + 0x2Cu);  // 0027F50F mov eax, [ebx+0x2C]
    ua = c.eax;
    c.edi = 0x82DFEBu;  // 0027F514 mov edi, 0x82DFEB
    if (ua != 0) {  // 0027F519 jz 0x0027F525
        CallAt(c, 0x0027CC80, 0x0027F520);  // 0027F51B call 0x0027CC80
        W32(c.esi + 0x10u, c.eax);  // 0027F520 mov [esi+0x10], eax
        goto loc_0027F528;  // 0027F523 jmp 0x0027F528
    }
    W32(c.esi + 0x10u, c.edi);  // 0027F525 mov [esi+0x10], edi
loc_0027F528:
    c.eax = R32(c.ebx);  // 0027F528 mov eax, [ebx]
    c.eax = c.eax - 1u;  // 0027F52A dec eax
    if (c.eax > 0x6u) goto loc_0027F57B;  // 0027F52E jnbe 0x0027F57B
    switch (R32(c.eax * 4 + 0x27F83Cu)) {  // 0027F530 jmp [eax*4+0x27F83C]
    case 0x27F537u: goto loc_0027F537;
    case 0x27F560u: goto loc_0027F560;
    case 0x27F57Bu: goto loc_0027F57B;
    case 0x27F548u: goto loc_0027F548;
    case 0x27F554u: goto loc_0027F554;
    default: return Jump(c, R32(c.eax * 4 + 0x27F83Cu));
    }
loc_0027F537:
    c.eax = R32(c.ebx + 0x68u);  // 0027F537 mov eax, [ebx+0x68]
    if (c.eax == 0) goto loc_0027F57B;  // 0027F53C jz 0x0027F57B
    CallAt(c, 0x0027CC80, 0x0027F543);  // 0027F53E call 0x0027CC80
    W32(c.esi + 0x18u, c.eax);  // 0027F543 mov [esi+0x18], eax
    goto loc_0027F57E;  // 0027F546 jmp 0x0027F57E
loc_0027F548:
    c.ecx = c.ebx;  // 0027F548 mov ecx, ebx
    CallAt(c, 0x002778E0, 0x0027F54F);  // 0027F54A call 0x002778E0
    W32(c.esi + 0x18u, c.eax);  // 0027F54F mov [esi+0x18], eax
    goto loc_0027F57E;  // 0027F552 jmp 0x0027F57E
loc_0027F554:
    c.ecx = c.ebx;  // 0027F554 mov ecx, ebx
    CallAt(c, 0x00277850, 0x0027F55B);  // 0027F556 call 0x00277850
    W32(c.esi + 0x18u, c.eax);  // 0027F55B mov [esi+0x18], eax
    goto loc_0027F57E;  // 0027F55E jmp 0x0027F57E
loc_0027F560:
    x87_push(c, double(F(c.ebx + 0x64u)));  // 0027F560 fld [ebx+0x64]
    c.esp = c.esp - 0x8u;  // 0027F563 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0027F566 fstp [esp]
    Push(c, 0x8324D4u);  // 0027F569 push 0x8324D4
    CallAt(c, 0x002A93D0, 0x0027F573);  // 0027F56E call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 0027F573 add esp, 0x0C
    W32(c.esi + 0x18u, c.eax);  // 0027F576 mov [esi+0x18], eax
    goto loc_0027F57E;  // 0027F579 jmp 0x0027F57E
loc_0027F57B:
    W32(c.esi + 0x18u, c.edi);  // 0027F57B mov [esi+0x18], edi
loc_0027F57E:
    c.ecx = R32(c.esi + 0x10u);  // 0027F57E mov ecx, [esi+0x10]
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0027F5A1;  // 0027F584 jz 0x0027F5A1
    c.edx = R32(c.esi + 0x18u);  // 0027F586 mov edx, [esi+0x18]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0027F5A1;  // 0027F58C jz 0x0027F5A1
    c.eax = R32(c.esp + 0x10u);  // 0027F58E mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0027F592 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0027F596 push eax
    c.edi = c.esi;  // 0027F597 mov edi, esi
    CallAt(c, 0x00275B60, 0x0027F59E);  // 0027F599 call 0x00275B60
    c.esp = c.esp + 0x4u;  // 0027F59E add esp, 0x04
loc_0027F5A1:
    c.edx = R32(c.esi + 0x10u);  // 0027F5A1 mov edx, [esi+0x10]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 0027F5A7 jz 0x0027F5F6
        LoadSS(c, 0, R32(c.esi + 0x2Cu));  // 0027F5A9 movss xmm0, dword ptr [esi+0x2C]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027F5B5 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027F5B9 jnp 0x0027F5D3
            CallAt(c, 0x002C0120, 0x0027F5C0);  // 0027F5BB call 0x002C0120
            c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F5C0 cvtsi2ss xmm0, eax
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2Cu);  // 0027F5C4 mulss xmm0, [esi+0x2C]
            W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0027F5C9 movss [esi+0x14], xmm0
            c.xmm[0] = X86Xmm{};  // 0027F5CE xorps xmm0, xmm0
            goto loc_0027F5FE;  // 0027F5D1 jmp 0x0027F5FE
        }
        c.ecx = R32(c.esi + 0x24u);  // 0027F5D3 mov ecx, [esi+0x24]
        c.eax = R32(c.esi + 0x20u);  // 0027F5D6 mov eax, [esi+0x20]
        Push(c, 0x0u);  // 0027F5D9 push 0x00
        Push(c, 0x0u);  // 0027F5DB push 0x00
        Push(c, c.ecx);  // 0027F5DD push ecx
        Push(c, c.eax);  // 0027F5DE push eax
        Push(c, c.edx);  // 0027F5DF push edx
        CallAt(c, 0x0023FC70, 0x0027F5E5);  // 0027F5E0 call 0x0023FC70
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F5E5 cvtsi2ss xmm0, eax
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0027F5E9 movss [esi+0x14], xmm0
        c.xmm[0] = X86Xmm{};  // 0027F5EE xorps xmm0, xmm0
        c.esp = c.esp + 0x14u;  // 0027F5F1 add esp, 0x14
        goto loc_0027F5FE;  // 0027F5F4 jmp 0x0027F5FE
    }
    c.xmm[0] = X86Xmm{};  // 0027F5F6 xorps xmm0, xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0027F5F9 movss [esi+0x14], xmm0
loc_0027F5FE:
    c.edx = R32(c.esi + 0x18u);  // 0027F5FE mov edx, [esi+0x18]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0027F63D;  // 0027F604 jz 0x0027F63D
    LoadSS(c, 1, R32(c.esi + 0x2Cu));  // 0027F606 movss xmm1, dword ptr [esi+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0027F60E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027F612 jnp 0x0027F624
        CallAt(c, 0x002C0120, 0x0027F619);  // 0027F614 call 0x002C0120
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F619 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2Cu);  // 0027F61D mulss xmm0, [esi+0x2C]
        goto loc_0027F63D;  // 0027F622 jmp 0x0027F63D
    }
    c.ecx = R32(c.esi + 0x24u);  // 0027F624 mov ecx, [esi+0x24]
    c.eax = R32(c.esi + 0x20u);  // 0027F627 mov eax, [esi+0x20]
    Push(c, 0x0u);  // 0027F62A push 0x00
    Push(c, 0x0u);  // 0027F62C push 0x00
    Push(c, c.ecx);  // 0027F62E push ecx
    Push(c, c.eax);  // 0027F62F push eax
    Push(c, c.edx);  // 0027F630 push edx
    CallAt(c, 0x0023FC70, 0x0027F636);  // 0027F631 call 0x0023FC70
    c.esp = c.esp + 0x14u;  // 0027F636 add esp, 0x14
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F639 cvtsi2ss xmm0, eax
loc_0027F63D:
    c.eax = c.ebx;  // 0027F63D mov eax, ebx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 0027F63F movss [esi+0x1C], xmm0
    CallAt(c, 0x00279750, 0x0027F649);  // 0027F644 call 0x00279750
    c.xmm[4] = c.xmm[0];  // 0027F649 movaps xmm4, xmm0
    c.eax = c.ebx;  // 0027F64C mov eax, ebx
    W32(c.esi + 0x8u, c.xmm[4].u[0]);  // 0027F64E movss [esi+0x08], xmm4
    CallAt(c, 0x002796A0, 0x0027F658);  // 0027F653 call 0x002796A0
    LoadSS(c, 3, R32(0x83EB20u));  // 0027F658 movss xmm3, dword ptr [0x0083EB20]
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0027F660 movss [esi+0x0C], xmm0
    c.ecx = R32(c.ebx + 0x58u);  // 0027F665 mov ecx, [ebx+0x58]
    if (int32_t(c.ecx) <= 0) goto loc_0027F6A0;  // 0027F66A jle 0x0027F6A0
    c.eax = R32(0x97253Cu);  // 0027F66C mov eax, [0x0097253C]
    c.eax = c.eax - R32(c.ebx + 0x54u);  // 0027F671 sub eax, [ebx+0x54]
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0027F6A0;  // 0027F676 jnl 0x0027F6A0
    c.edx = R32(c.ebx + 0x4Cu);  // 0027F678 mov edx, [ebx+0x4C]
    c.edi = R32(c.ebx + 0x4u);  // 0027F67B mov edi, [ebx+0x04]
    c.edi = c.edi - c.edx;  // 0027F67E sub edi, edx
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.eax));  // 0027F680 imul edi, eax
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0027F683 cvtsi2ss xmm2, ecx
    c.xmm[5] = c.xmm[3];  // 0027F687 movaps xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] / c.xmm[2].f[0];  // 0027F68A divss xmm5, xmm2
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 0027F68E cvtsi2ss xmm1, edi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 0027F692 mulss xmm1, xmm5
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 0027F696 cvtsi2ss xmm2, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0027F69A addss xmm1, xmm2
    goto loc_0027F6A5;  // 0027F69E jmp 0x0027F6A5
loc_0027F6A0:
    c.xmm[1].f[0] = float(int32_t(R32(c.ebx + 0x4u)));  // 0027F6A0 cvtsi2ss xmm1, [ebx+0x04]
loc_0027F6A5:
    c.eax = R32(c.ebx + 0x14u);  // 0027F6A5 mov eax, [ebx+0x14]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0027F6A8 sub eax, 0x00
    LoadSS(c, 2, R32(0x83EB24u));  // 0027F6AB movss xmm2, dword ptr [0x0083EB24]
    if (ua == ub) goto loc_0027F6C5;  // 0027F6B3 jz 0x0027F6C5
    c.eax = c.eax - 1u;  // 0027F6B5 dec eax
    if (c.eax != 0) {  // 0027F6B6 jz 0x0027F6BD
        c.eax = c.eax - 1u;  // 0027F6B8 dec eax
        if (c.eax != 0) goto loc_0027F6C5;  // 0027F6B9 jnz 0x0027F6C5
        goto loc_0027F6C1;  // 0027F6BB jmp 0x0027F6C1
    }
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0027F6BD mulss xmm4, xmm2
loc_0027F6C1:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0027F6C1 subss xmm1, xmm4
loc_0027F6C5:
    W32(c.esi, c.xmm[1].u[0]);  // 0027F6C5 movss [esi], xmm1
    c.ecx = R32(c.ebx + 0x58u);  // 0027F6C9 mov ecx, [ebx+0x58]
    if (int32_t(c.ecx) <= 0) goto loc_0027F701;  // 0027F6CE jle 0x0027F701
    c.eax = R32(0x97253Cu);  // 0027F6D0 mov eax, [0x0097253C]
    c.eax = c.eax - R32(c.ebx + 0x54u);  // 0027F6D5 sub eax, [ebx+0x54]
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0027F701;  // 0027F6DA jnl 0x0027F701
    c.edx = R32(c.ebx + 0x50u);  // 0027F6DC mov edx, [ebx+0x50]
    c.edi = R32(c.ebx + 0x8u);  // 0027F6DF mov edi, [ebx+0x08]
    c.edi = c.edi - c.edx;  // 0027F6E2 sub edi, edx
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.eax));  // 0027F6E4 imul edi, eax
    c.xmm[4].f[0] = float(int32_t(c.ecx));  // 0027F6E7 cvtsi2ss xmm4, ecx
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 0027F6EB divss xmm3, xmm4
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 0027F6EF cvtsi2ss xmm1, edi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027F6F3 mulss xmm1, xmm3
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 0027F6F7 cvtsi2ss xmm3, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 0027F6FB addss xmm1, xmm3
    goto loc_0027F706;  // 0027F6FF jmp 0x0027F706
loc_0027F701:
    c.xmm[1].f[0] = float(int32_t(R32(c.ebx + 0x8u)));  // 0027F701 cvtsi2ss xmm1, [ebx+0x08]
loc_0027F706:
    c.eax = R32(c.ebx + 0x18u);  // 0027F706 mov eax, [ebx+0x18]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0027F709 sub eax, 0x00
    if (ua == ub) goto loc_0027F71E;  // 0027F70C jz 0x0027F71E
    c.eax = c.eax - 1u;  // 0027F70E dec eax
    if (c.eax != 0) {  // 0027F70F jz 0x0027F716
        c.eax = c.eax - 1u;  // 0027F711 dec eax
        if (c.eax != 0) goto loc_0027F71E;  // 0027F712 jnz 0x0027F71E
        goto loc_0027F71A;  // 0027F714 jmp 0x0027F71A
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0027F716 mulss xmm0, xmm2
loc_0027F71A:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027F71A subss xmm1, xmm0
loc_0027F71E:
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 0027F71E movss [esi+0x04], xmm1
    c.ecx = R32(c.ebx + 0x28u);  // 0027F723 mov ecx, [ebx+0x28]
    if (int32_t(c.ecx) <= 0) goto loc_0027F7EA;  // 0027F728 jle 0x0027F7EA
    c.eax = R32(0x97253Cu);  // 0027F72E mov eax, [0x0097253C]
    c.eax = c.eax - R32(c.ebx + 0x24u);  // 0027F733 sub eax, [ebx+0x24]
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0027F7EA;  // 0027F738 jnl 0x0027F7EA
    if (int32_t(c.eax) < 0) goto loc_0027F7EA;  // 0027F740 jl 0x0027F7EA
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0027F746 cvtsi2ss xmm1, ecx
    c.ecx = uint32_t(R8(c.ebx + 0x1Cu));  // 0027F74A movzx ecx, byte ptr [ebx+0x1C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F74E cvtsi2ss xmm0, eax
    c.eax = uint32_t(R8(c.ebx + 0x20u));  // 0027F752 movzx eax, byte ptr [ebx+0x20]
    c.ecx = c.ecx - c.eax;  // 0027F756 sub ecx, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0027F758 divss xmm0, xmm1
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027F75C cvtsi2ss xmm1, eax
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0027F760 cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0027F764 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0027F768 addss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB30u));  // 0027F76C movss xmm1, dword ptr [0x0083EB30]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0027F774 mulss xmm2, xmm1
    W32(c.esi + 0x30u, c.xmm[2].u[0]);  // 0027F778 movss [esi+0x30], xmm2
    c.eax = uint32_t(R8(c.ebx + 0x21u));  // 0027F77D movzx eax, byte ptr [ebx+0x21]
    c.edx = uint32_t(R8(c.ebx + 0x1Du));  // 0027F781 movzx edx, byte ptr [ebx+0x1D]
    c.edx = c.edx - c.eax;  // 0027F785 sub edx, eax
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 0027F787 cvtsi2ss xmm2, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0027F78B mulss xmm2, xmm0
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 0027F78F cvtsi2ss xmm3, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 0027F793 addss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0027F797 mulss xmm2, xmm1
    W32(c.esi + 0x34u, c.xmm[2].u[0]);  // 0027F79B movss [esi+0x34], xmm2
    c.eax = uint32_t(R8(c.ebx + 0x22u));  // 0027F7A0 movzx eax, byte ptr [ebx+0x22]
    c.ecx = uint32_t(R8(c.ebx + 0x1Eu));  // 0027F7A4 movzx ecx, byte ptr [ebx+0x1E]
    c.ecx = c.ecx - c.eax;  // 0027F7A8 sub ecx, eax
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0027F7AA cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0027F7AE mulss xmm2, xmm0
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 0027F7B2 cvtsi2ss xmm3, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 0027F7B6 addss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0027F7BA mulss xmm2, xmm1
    W32(c.esi + 0x38u, c.xmm[2].u[0]);  // 0027F7BE movss [esi+0x38], xmm2
    c.eax = uint32_t(R8(c.ebx + 0x23u));  // 0027F7C3 movzx eax, byte ptr [ebx+0x23]
    c.edx = uint32_t(R8(c.ebx + 0x1Fu));  // 0027F7C7 movzx edx, byte ptr [ebx+0x1F]
    c.edx = c.edx - c.eax;  // 0027F7CB sub edx, eax
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 0027F7CD cvtsi2ss xmm2, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0027F7D1 mulss xmm2, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F7D5 cvtsi2ss xmm0, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0027F7D9 addss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0027F7DD mulss xmm2, xmm1
    c.edi = Pop(c);  // 0027F7E1 pop edi
    W32(c.esi + 0x3Cu, c.xmm[2].u[0]);  // 0027F7E2 movss [esi+0x3C], xmm2
    c.esi = Pop(c);  // 0027F7E7 pop esi
    c.ecx = Pop(c);  // 0027F7E8 pop ecx
    return Ret(c);  // 0027F7E9 ret
loc_0027F7EA:
    c.eax = uint32_t(R8(c.ebx + 0x1Cu));  // 0027F7EA movzx eax, byte ptr [ebx+0x1C]
    LoadSS(c, 0, R32(0x83EB30u));  // 0027F7EE movss xmm0, dword ptr [0x0083EB30]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027F7F6 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027F7FA mulss xmm1, xmm0
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 0027F7FE movss [esi+0x30], xmm1
    c.ecx = uint32_t(R8(c.ebx + 0x1Du));  // 0027F803 movzx ecx, byte ptr [ebx+0x1D]
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0027F807 cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027F80B mulss xmm1, xmm0
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 0027F80F movss [esi+0x34], xmm1
    c.edx = uint32_t(R8(c.ebx + 0x1Eu));  // 0027F814 movzx edx, byte ptr [ebx+0x1E]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0027F818 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027F81C mulss xmm1, xmm0
    W32(c.esi + 0x38u, c.xmm[1].u[0]);  // 0027F820 movss [esi+0x38], xmm1
    c.eax = uint32_t(R8(c.ebx + 0x1Fu));  // 0027F825 movzx eax, byte ptr [ebx+0x1F]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027F829 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027F82D mulss xmm1, xmm0
    c.edi = Pop(c);  // 0027F831 pop edi
    W32(c.esi + 0x3Cu, c.xmm[1].u[0]);  // 0027F832 movss [esi+0x3C], xmm1
    c.esi = Pop(c);  // 0027F837 pop esi
    c.ecx = Pop(c);  // 0027F838 pop ecx
    return Ret(c);  // 0027F839 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027F460) { decomp::exact::CG_DrawHudElemText(ctx); }

// the element in ecx
DECOMP_FUNC(002820F0) {
    decomp::CG_DrawHudElem(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax, its layout in ebx
namespace decomp::exact {
static void CG_DrawHudElemClock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xA4u;  // 0027F1F0 sub esp, 0xA4
    Push(c, c.esi);  // 0027F1F6 push esi
    c.esi = c.eax;  // 0027F1F7 mov esi, eax
    c.eax = R32(c.esi + 0x38u);  // 0027F1F9 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_0027F452;  // 0027F1FE jz 0x0027F452
    W32(c.esp + 0x14u, c.eax);  // 0027F204 mov [esp+0x14], eax
    c.eax = c.eax + 0x58u;  // 0027F208 add eax, 0x58
    c.edx = c.esp + 0x28u;  // 0027F20B lea edx, [esp+0x28]
    c.edx = c.edx - c.eax;  // 0027F20F sub edx, eax
loc_0027F211:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027F211 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 0027F213 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 0027F216 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0027F211;  // 0027F219 jnz 0x0027F211
    Push(c, c.ebp);  // 0027F21B push ebp
    Push(c, c.edi);  // 0027F21C push edi
    c.edi = c.esp + 0x30u;  // 0027F21D lea edi, [esp+0x30]
    c.edi = c.edi - 1u;  // 0027F221 dec edi
loc_0027F222:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0027F222 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0027F225 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0027F222;  // 0027F228 jnz 0x0027F222
    c.eax = R32(0x83993Cu);  // 0027F22A mov eax, [0x0083993C]
    SetLow16(c.ecx, uint32_t(R16(0x839940u)));  // 0027F22F mov cx, word ptr [0x00839940]
    SetLow8(c.edx, uint32_t(R8(0x839942u)));  // 0027F236 mov dl, byte ptr [0x00839942]
    W32(c.edi, c.eax);  // 0027F23C mov [edi], eax
    W16(c.edi + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 0027F23E mov word ptr [edi+0x04], cx
    W8(c.edi + 0x6u, uint8_t((c.edx & 0xFF)));  // 0027F242 mov byte ptr [edi+0x06], dl
    c.edx = c.esp + 0x30u;  // 0027F245 lea edx, [esp+0x30]
    CallAt(c, 0x0023EC30, 0x0027F24E);  // 0027F249 call 0x0023EC30
    c.ecx = c.esi;  // 0027F24E mov ecx, esi
    c.ebp = c.eax;  // 0027F250 mov ebp, eax
    CallAt(c, 0x00275D00, 0x0027F257);  // 0027F252 call 0x00275D00
    c.ecx = R32(c.esi + 0x60u);  // 0027F257 mov ecx, [esi+0x60]
    ua = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F25C cvtsi2ss xmm0, eax
    if (ua != 0) {  // 0027F260 jz 0x0027F289
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBCCu);  // 0027F262 mulss xmm0, [0x0083EBCC]
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0027F26A cvtsi2ss xmm1, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0027F26E divss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 0027F272 mulss xmm0, [0x0083EBD8]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027F27A cvttss2si eax, xmm0
        c.eax = c.eax & 0xFFFFu;  // 0027F27E and eax, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F283 cvtsi2ss xmm0, eax
        goto loc_0027F29F;  // 0027F287 jmp 0x0027F29F
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F06Cu);  // 0027F289 mulss xmm0, [0x0083F06C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027F291 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 0027F295 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027F29B cvtsi2ss xmm0, ecx
loc_0027F29F:
    c.eax = R32(c.esi + 0x30u);  // 0027F29F mov eax, [esi+0x30]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 0027F2A4 mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027F2AC movss [esp+0x18], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027F2B2 cvtsi2ss xmm0, eax
    if (ua == 0) {  // 0027F2B6 jnz 0x0027F2BD
        LoadSS(c, 0, R32(c.ebx + 0x28u));  // 0027F2B8 movss xmm0, dword ptr [ebx+0x28]
    }
    c.edx = R32(c.esi + 0x48u);  // 0027F2BD mov edx, [esi+0x48]
    ua = c.edx;
    LoadSS(c, 1, R32(0x83EB20u));  // 0027F2C2 movss xmm1, dword ptr [0x0083EB20]
    c.eax = R32(0x97253Cu);  // 0027F2CA mov eax, [0x0097253C]
    if (int32_t(ua) <= 0) goto loc_0027F30B;  // 0027F2CF jle 0x0027F30B
    c.edi = R32(c.esi + 0x44u);  // 0027F2D1 mov edi, [esi+0x44]
    c.ecx = c.eax;  // 0027F2D4 mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0027F2D6 sub ecx, edi
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_0027F30B;  // 0027F2DA jnl 0x0027F30B
    c.edi = R32(c.esi + 0x3Cu);  // 0027F2DC mov edi, [esi+0x3C]
    ua = c.edi;
    c.xmm[3].f[0] = float(int32_t(c.edi));  // 0027F2E1 cvtsi2ss xmm3, edi
    if (ua == 0) {  // 0027F2E5 jnz 0x0027F2EC
        LoadSS(c, 3, R32(c.ebx + 0x28u));  // 0027F2E7 movss xmm3, dword ptr [ebx+0x28]
    }
    c.xmm[4].f[0] = float(int32_t(c.edx));  // 0027F2EC cvtsi2ss xmm4, edx
    c.xmm[2] = c.xmm[1];  // 0027F2F0 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[4].f[0];  // 0027F2F3 divss xmm2, xmm4
    c.xmm[4].f[0] = float(int32_t(c.ecx));  // 0027F2F7 cvtsi2ss xmm4, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027F2FB subss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 0027F2FF mulss xmm2, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0027F303 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0027F307 addss xmm0, xmm3
loc_0027F30B:
    c.ecx = R32(c.esi + 0x34u);  // 0027F30B mov ecx, [esi+0x34]
    ua = c.ecx;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027F310 movss [esp+0x14], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027F316 cvtsi2ss xmm0, ecx
    if (ua == 0) {  // 0027F31A jnz 0x0027F321
        LoadSS(c, 0, R32(c.ebx + 0x28u));  // 0027F31C movss xmm0, dword ptr [ebx+0x28]
    }
    if (int32_t(c.edx) <= 0) goto loc_0027F358;  // 0027F323 jle 0x0027F358
    c.eax = c.eax - R32(c.esi + 0x44u);  // 0027F325 sub eax, [esi+0x44]
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_0027F358;  // 0027F32A jnl 0x0027F358
    c.ecx = R32(c.esi + 0x40u);  // 0027F32C mov ecx, [esi+0x40]
    ua = c.ecx;
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0027F331 cvtsi2ss xmm2, ecx
    if (ua == 0) {  // 0027F335 jnz 0x0027F33C
        LoadSS(c, 2, R32(c.ebx + 0x28u));  // 0027F337 movss xmm2, dword ptr [ebx+0x28]
    }
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 0027F33C cvtsi2ss xmm3, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 0027F340 divss xmm1, xmm3
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 0027F344 cvtsi2ss xmm3, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0027F348 subss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027F34C mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0027F350 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0027F354 addss xmm0, xmm2
loc_0027F358:
    c.esi = R32(c.esi + 0x18u);  // 0027F358 mov esi, [esi+0x18]
    ua = c.esi; ub = 0x0u;
    c.esi = c.esi - 0x0u;  // 0027F35B sub esi, 0x00
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027F35E movss [esp+0x10], xmm0
    if (ua != ub) {  // 0027F364 jz 0x0027F3A5
        c.esi = c.esi - 1u;  // 0027F366 dec esi
        if (c.esi != 0) {  // 0027F367 jz 0x0027F387
            c.esi = c.esi - 1u;  // 0027F369 dec esi
            if (c.esi != 0) {  // 0027F36A jz 0x0027F371
                c.xmm[0] = X86Xmm{};  // 0027F36C xorps xmm0, xmm0
                goto loc_0027F3AA;  // 0027F36F jmp 0x0027F3AA
            }
            LoadSS(c, 1, R32(c.ebx + 0xCu));  // 0027F371 movss xmm1, dword ptr [ebx+0x0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx + 0x4u);  // 0027F376 addss xmm1, [ebx+0x04]
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027F37B subss xmm1, xmm0
            W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027F37F movss [esp+0x0C], xmm1
            goto loc_0027F3B0;  // 0027F385 jmp 0x0027F3B0
        }
        LoadSS(c, 1, R32(c.ebx + 0xCu));  // 0027F387 movss xmm1, dword ptr [ebx+0x0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027F38C subss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 0027F390 mulss xmm1, [0x0083EB24]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx + 0x4u);  // 0027F398 addss xmm1, [ebx+0x04]
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027F39D movss [esp+0x0C], xmm1
        goto loc_0027F3B0;  // 0027F3A3 jmp 0x0027F3B0
    }
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0027F3A5 movss xmm0, dword ptr [ebx+0x04]
loc_0027F3AA:
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027F3AA movss [esp+0x0C], xmm0
loc_0027F3B0:
    c.edx = c.ebx + 0x30u;  // 0027F3B0 lea edx, [ebx+0x30]
    Push(c, c.edx);  // 0027F3B3 push edx
    CallAt(c, R32(0x92852Cu), 0x0027F3BA);  // 0027F3B4 call [0x0092852C]
    x87_push(c, double(F(0x9758BCu)));  // 0027F3BA fld [0x009758BC]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027F3C0 fmul [esp+0x10]
    c.eax = R32(c.esp + 0x20u);  // 0027F3C4 mov eax, [esp+0x20]
    LoadSS(c, 0, R32(c.ebx));  // 0027F3C8 movss xmm0, dword ptr [ebx]
    LoadSS(c, 1, R32(0x9758B8u));  // 0027F3CC movss xmm1, dword ptr [0x009758B8]
    FstpF(c, c.esp + 0x24u);  // 0027F3D4 fstp [esp+0x24]
    Push(c, c.eax);  // 0027F3D8 push eax
    x87_push(c, double(F(0x9758B8u)));  // 0027F3D9 fld [0x009758B8]
    c.eax = R32(c.esp + 0x28u);  // 0027F3DF mov eax, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027F3E3 fmul [esp+0x1C]
    Push(c, 0x3F800000u);  // 0027F3E7 push 0x3F800000
    Push(c, 0x3F800000u);  // 0027F3EC push 0x3F800000
    Push(c, 0x0u);  // 0027F3F1 push 0x00
    FstpF(c, c.esp + 0x40u);  // 0027F3F3 fstp [esp+0x40]
    Push(c, 0x0u);  // 0027F3F7 push 0x00
    x87_push(c, double(F(0x9758BCu)));  // 0027F3F9 fld [0x009758BC]
    c.edx = R32(c.esp + 0x44u);  // 0027F3FF mov edx, [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027F403 fmul [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027F407 mulss xmm1, xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0027F40B movss [esp+0x40], xmm1
    FstpF(c, c.esp + 0x3Cu);  // 0027F411 fstp [esp+0x3C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0027F415 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0027F419 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 0027F41A mov ecx, [esp+0x44]
    Push(c, c.edx);  // 0027F41E push edx
    Push(c, c.eax);  // 0027F41F push eax
    Push(c, c.ecx);  // 0027F420 push ecx
    CallAt(c, R32(0x928530u), 0x0027F427);  // 0027F421 call [0x00928530]
    c.edx = R32(c.esp + 0x38u);  // 0027F427 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0027F42B mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x34u);  // 0027F42F mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0027F433 movss xmm0, dword ptr [esp+0x40]
    Push(c, c.ebp);  // 0027F439 push ebp
    Push(c, c.edx);  // 0027F43A push edx
    c.edx = R32(c.ebx);  // 0027F43B mov edx, [ebx]
    Push(c, c.eax);  // 0027F43D push eax
    Push(c, c.ecx);  // 0027F43E push ecx
    Push(c, c.edx);  // 0027F43F push edx
    CallAt(c, 0x0027CF40, 0x0027F445);  // 0027F440 call 0x0027CF40
    Push(c, 0x0u);  // 0027F445 push 0x00
    CallAt(c, R32(0x92852Cu), 0x0027F44D);  // 0027F447 call [0x0092852C]
    c.esp = c.esp + 0x40u;  // 0027F44D add esp, 0x40
    c.edi = Pop(c);  // 0027F450 pop edi
    c.ebp = Pop(c);  // 0027F451 pop ebp
loc_0027F452:
    c.esi = Pop(c);  // 0027F452 pop esi
    c.esp = c.esp + 0xA4u;  // 0027F453 add esp, 0xA4
    return Ret(c);  // 0027F459 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027F1F0) { decomp::exact::CG_DrawHudElemClock(ctx); }

// ---- from cg_main.cpp ----
// The client game's setup and commands: config strings and server info, cvars, console commands and the scores
// toggle, and the status label.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kConfigStrings = 0x009606B8;     // cgs.gameState: a pointer per config string, its text 6 bytes in
constexpr uint32_t kPrintf = 0x00277660;            // CG_Printf(format, ...)
constexpr uint32_t kCvarUpdate = 0x00296EC0;        // Cvar_Update(ebx vmCvar)
constexpr uint32_t kInfoValueForKey = 0x002B8F50;   // Info_ValueForKey(ecx info, edi key)
constexpr uint32_t kAtof = 0x001EF056;              // atof(text): the result on the x87 stack

// a config string's text, 0 (the guest's address 0) when it is out of range or unset
uint32_t ConfigStringAt(uint32_t slot) {
    if (slot < kConfigStrings || slot >= kConfigStrings + 0x1000) return 0;
    const uint32_t p = title_global<uint32_t>(slot);
    return p != 0 ? p + 6 : 0;
}

// atof of a text, the x87 result taken off and kept as a float
float Atof(uint32_t text) {
    X86Context& ctx = *t_ctx;
    Call(kAtof, {text});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return v;
}

// the n-th command word copied into the argument buffer 0x98b958 (255 bytes, terminated), as CG_Argv inlined does
void ArgvToBuffer(uint32_t n) {
    const uint32_t word =
        title_global<uint32_t>(0x00934248) > n ? title_global<uint32_t>(0x0092DF90 + n * 4) : 0x0082DFEB;
    Call(0x001EED80, {0x0098B958, word, 0xFF});  // strncpy
    title_global<uint8_t>(0x0098BA57) = 0;
}

// a config string's asset (a non-empty text) precached through the import at 0x9284f8 (text, 5)
void PrecacheAsset(uint32_t text) {
    if (at<uint8_t>(text, 0) != 0) Call(title_global<uint32_t>(0x009284F8), {text, 5});
}

// a jump to another function in place of a return (the frame popped): it runs on the caller's return address
uint32_t TailJump(uint32_t entry, uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = entry + 4;
    const uint32_t r = CallRegsFrom(title_global<uint32_t>(entry), fn, regs, {});
    c.esp = saved;
    return r;
}
}  // namespace

// "+scores" released: the scores (0x973a78) hidden, the time noted (0x973a7c)
void CG_ScoresUp_f() {
    if (title_global<uint32_t>(0x00973A78) == 0) return;
    title_global<uint32_t>(0x00973A78) = 0;
    title_global<uint32_t>(0x00973A7C) = title_global<uint32_t>(kTime);
}

// CG_Argv: the n-th word of the command line (or "") copied into 0x98b958 (255 bytes, terminated)
uint32_t CG_Argv(uint32_t n) {
    const uint32_t word =
        n >= title_global<uint32_t>(0x00934248) ? 0x0082DFEB : title_global<uint32_t>(0x0092DF90 + n * 4);
    Call(0x001EED80, {0x0098B958, word, 0xFF});  // strncpy
    title_global<uint8_t>(0x0098BA57) = 0;
    return 0x0098B958;
}

// config string 11 as a number into 0x9730a4
void CG_ParseConfigStringFloat11() { title_global<float>(0x009730A4) = Atof(ConfigStringAt(kConfigStrings + 11 * 4)); }

// config string 9 as a number, handed to the import at 0x928520
void CG_ParseConfigStringFloat9() {
    const uint32_t entry = t_ctx->esp;
    StackDepth local(4);
    const float v = Atof(ConfigStringAt(kConfigStrings + 9 * 4));
    title_global<float>(entry - 4) = v;
    StackDepth atof_argument(4);  // left pushed: the import's call sits under it
    Call(title_global<uint32_t>(0x00928520), {Bits(v)});
}

// one config string's asset precached (index in eax, 0..0x3ff)
void CG_PrecacheConfigStringAsset(int32_t index) {
    PrecacheAsset(index >= 0 && index < 0x400 ? ConfigStringAt(kConfigStrings + uint32_t(index) * 4) : 0);
}

// the assets of config strings 0x2d4..0x3d3 precached
void CG_PrecacheConfigStringAssets() {
    StackDepth push_esi(4);
    for (uint32_t slot = 0x00961208; slot < 0x00961604; slot += 4) PrecacheAsset(ConfigStringAt(slot));
}

// Cvar_Update for every vmCvar of cgameCvarTable (0x8d9d60, 0x89 entries of 16 bytes)
void CG_UpdateCvars() {
    StackDepth pushes(12);
    for (uint32_t i = 0; i < 0x89; i++) {
        const uint32_t vm_cvar = title_global<uint32_t>(0x008D9D60 + i * 0x10);
        if (vm_cvar != 0) CallReg(&X86Context::ebx, vm_cvar, kCvarUpdate, {});
    }
}

// the server info (config string 0): its map name ("mapname", 0x835230) into cgs.mapname (0x9758c4, "maps/%s.d3dbsp")
void CG_ParseServerinfo() {
    const uint32_t info = ConfigStringAt(kConfigStrings);
    StackDepth pushes(8);
    const uint32_t name = CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00835230}}, {});
    CallRegs(0x002A9460,  // Com_sprintf(edi buffer, esi size; format, ...)
             {{&X86Context::esi, 0x80}, {&X86Context::edi, 0x009758C4}}, {0x00835224, name});
}

// config string 3's value of key 0x838d28 as a number (key 0x838d2c is looked up first and dropped)
int32_t CG_ParseInfoValueT() {
    const uint32_t info = ConfigStringAt(kConfigStrings + 3 * 4);
    StackDepth pushes(8);
    CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D2C}, {&X86Context::esi, info}},
             {});
    const uint32_t text = CallRegs(
        kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D28}, {&X86Context::esi, info}}, {});
    return int32_t(CallRegs(0x001EEB81, {{&X86Context::esi, info}, {&X86Context::edi, 0x00838D28}}, {text}));  // atoi
}

// the client game's console commands (the table at 0x82f420: name, function) and five more names with no function
// registered (Cmd_AddCommand)
void CG_InitConsoleCommands() {
    if (title_global<uint32_t>(0x0082F420) != 0) {
        StackDepth push_esi(4);
        for (uint32_t e = 0x0082F420; title_global<uint32_t>(e) != 0; e += 8)
            Call(0x002BA5C0, {title_global<uint32_t>(e), 0});
    }
    const uint32_t names[] = {0x00839AF4, 0x00839AE8, 0x00839AD8, 0x00839ACC, 0x00839AC4};
    for (uint32_t i = 0; i < 5; i++) {
        StackDepth earlier_arguments(i * 8);  // popped only at the end
        Call(0x002BA5C0, {names[i], 0});
    }
}

// CG_ConsoleCommand: the command word (or "") into the argument buffer and the table's function of that name run;
// whether there was one
uint32_t CG_ConsoleCommand() {
    StackDepth pushes(8);  // esi, edi
    ArgvToBuffer(0);
    for (uint32_t e = 0x0082F420, i = 0; title_global<uint32_t>(e) != 0; e += 8, i++) {
        const uint32_t name = title_global<uint32_t>(e);
        if (Call(0x000441C0, {0x0098B958, name, 0x1869F}) == 0) {  // Q_stricmpn
            CallRegs(title_global<uint32_t>(0x0082F424 + i * 8), {{&X86Context::esi, e}, {&X86Context::edi, i}}, {});
            return 1;
        }
    }
    return 0;
}

// "fade r g b a seconds": a screen fade (target 0x9730b8, start 0x9730c0, duration 0x9730c4) to alpha a / 255
// (0x83eb30) over the seconds; with no duration the current alpha (0x9730bc) is set at once. The colour is read and
// dropped.
void CG_Fade_f() {
    if (title_global<int32_t>(0x00934248) < 6) return;
    StackDepth pushes(8);  // ebx, esi
    int32_t alpha = 0, seconds = 0;
    for (uint32_t n = 1; n <= 5; n++) {
        ArgvToBuffer(n);
        StackDepth strncpy_arguments(12);  // still pushed for atoi
        const int32_t v = int32_t(Call(0x001EEB81, {0x0098B958}));  // atoi
        if (n == 4) alpha = v;
        if (n == 5) seconds = v;
    }
    const int32_t duration = Wrap(uint32_t(seconds) * 1000);
    const uint32_t time = title_global<uint32_t>(kTime);
    float target = float(alpha);
    target = target * g(0x0083EB30);
    title_global<int32_t>(0x009730C4) = duration;
    title_global<float>(0x009730B8) = target;
    title_global<uint32_t>(0x009730C0) = time;
    if (Wrap(uint32_t(duration) + time) <= int32_t(time)) title_global<float>(0x009730BC) = target;
}

// the items named in config string 8 (a hex digit per four items, item 1 first) registered once each: the world model
// (cg_items 0x949a98) and, for a weapon, the weapon. The string is copied to the game's local first.
void CG_RegisterItems() {
    const uint32_t entry = t_ctx->esp;
    const uint32_t local = entry - 0x104;
    for (uint32_t from = ConfigStringAt(kConfigStrings + 8 * 4), to = local;; from++, to++) {
        const uint8_t c = at<uint8_t>(from, 0);
        at<uint8_t>(to, 0) = c;
        if (c == 0) break;
    }
    StackDepth frame_depth(0x110);  // local, ebx, esi, edi
    for (uint32_t i = 1, item = 0x0096BD10 + 0x34; item + 0x24 < 0x0096D8D4; i++, item += 0x34) {
        int32_t digit = int8_t(at<uint8_t>(local, i >> 2));
        digit = digit <= 0x39 ? digit - 0x30 : digit - 0x57;
        if (!(digit & (1 << (i & 3)))) continue;
        const uint32_t info = 0x00949A98 + i * 8;
        if (at<uint8_t>(info, 0) != 0) continue;
        at<uint32_t>(info, 0) = 0;
        at<uint32_t>(info, 4) = CallRegs(0x0023EC30,  // R_RegisterModel(edx name)
                                         {{&X86Context::edx, at<uint32_t>(item, 0x14)}, {&X86Context::ebx, i},
                                          {&X86Context::esi, item + 0x24}, {&X86Context::edi, info}},
                                         {});
        if (at<uint32_t>(item, 0x24) == 1)
            CallRegs(0x002832B0, {{&X86Context::ebx, i}, {&X86Context::esi, item + 0x24}, {&X86Context::edi, info}},
                     {at<uint32_t>(item, 0x28)});  // CG_RegisterWeapon
        at<uint8_t>(info, 0) = 1;
    }
}

// the hashes of the server commands' names (0x94c500, 21 of them)
void CG_InitServerCommandHashes() {
    static constexpr uint32_t names[21] = {0x00838C58, 0x00838C50, 0x00838C4C, 0x008352E8, 0x00838C44, 0x008325C0,
                                           0x008325BC, 0x00838C34, 0x00838C24, 0x00838C14, 0x00838C00, 0x008352D8,
                                           0x00838BF4, 0x00838BEC, 0x00838BE4, 0x00838BD8, 0x00838BCC, 0x00838BC8,
                                           0x00838BC4, 0x00838BB8, 0x00831D88};
    for (uint32_t i = 0; i < 21; i++) title_global<uint32_t>(0x0094C500 + i * 4) = 0;
    StackDepth push_edi(4);
    for (uint32_t i = 0; i < 21; i++)  // Com_HashKey
        title_global<uint32_t>(0x0094C500 + i * 4) = CallReg(&X86Context::edx, names[i], 0x00292FE0, {});
}

// a localized string: the string table's text for a reference (the localization cvar 0x929b4c on, two characters or
// more); a reference with none is copied into 0x98bd20 between the missing-text markers (0x833404.., 0x8333fc..) when
// 0x949984 is set, with a warning naming it when 0x9491a4 is set, or as it is
uint32_t CG_TranslateString(uint32_t text, uint32_t context) {
    StackDepth push_esi(4);
    uint32_t r = text;
    const uint32_t loc = title_global<uint32_t>(0x00929B4C);
    if (loc != 0 && at<uint32_t>(loc, 0x20) != 0 && at<uint8_t>(text, 0) != 0 && at<uint8_t>(text, 1) != 0)
        r = CallRegs(0x0029D5F0, {{&X86Context::esi, text}, {&X86Context::eax, (loc & ~0xFFu) | at<uint8_t>(text, 1)},
                                  {&X86Context::ecx, at<uint32_t>(loc, 0x20)}},
                     {});  // SEH_StringEd_GetString
    if (r != 0) return r;
    constexpr uint32_t out = 0x0098BD20;
    if (title_global<uint32_t>(0x00949984) == 0) {
        for (uint32_t i = 0;; i++) {
            const uint8_t c = at<uint8_t>(text, i);
            at<uint8_t>(out, i) = c;
            if (c == 0) break;
        }
        return out;
    }
    if (title_global<uint32_t>(0x009491A4) != 0) Call(0x002938F0, {7, 0x00838D04, context, text});  // a warning
    for (uint32_t i = 0; i < 16; i += 4) title_global<uint32_t>(out + i) = title_global<uint32_t>(0x00833404 + i);
    title_global<uint8_t>(out + 16) = title_global<uint8_t>(0x00833414);
    uint32_t end = out;
    while (at<uint8_t>(end, 0) != 0) end++;
    uint32_t len = 0;
    while (at<uint8_t>(text, len) != 0) len++;
    for (uint32_t i = 0; i <= len; i++) at<uint8_t>(end, i) = at<uint8_t>(text, i);
    end = out;
    while (at<uint8_t>(end, 0) != 0) end++;
    at<uint32_t>(end, 0) = title_global<uint32_t>(0x008333FC);
    at<uint16_t>(end, 4) = title_global<uint16_t>(0x00833400);
    return out;
}

// the graphics of a level: the renderer's world and shaders, seven models (0x975c4c..0x975c64), the items (cg_items
// 0x949a98 and 0x975fa8 cleared first) and the models named in config strings 0x21.. until an empty one (0x975948),
// with the loading screen updated (0x2f1e60) between the steps
void CG_RegisterGraphics() {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(12);  // ecx (the local), esi, edi
    title_global<uint32_t>(entry - 4) = t_ctx->ecx;
    Call(0x0023B800, {});
    Call(0x0023B6D0, {});
    Call(0x00094170, {});
    Call(0x00236AA0, {});
    Call(0x002F1E60, {});
    static constexpr uint32_t models[7][2] = {{0x00838DAC, 0x00975C4C}, {0x00838D9C, 0x00975C58},
                                              {0x00838D80, 0x00975C5C}, {0x00838D64, 0x00975C60},
                                              {0x00838D4C, 0x00975C64}, {0x00838D3C, 0x00975C50},
                                              {0x00838D30, 0x00975C54}};
    for (const auto& m : models)
        title_global<uint32_t>(m[1]) = CallReg(&X86Context::edx, m[0], 0x0023EC30, {});  // R_RegisterModel
    Call(0x002F1E60, {});
    for (uint32_t i = 0; i < 0x200; i++) title_global<uint32_t>(0x00949A98 + i * 4) = 0;
    for (uint32_t i = 0; i < 0x119C; i++) title_global<uint32_t>(0x00975FA8 + i * 4) = 0;
    CallRegs(0x002F1E60, {{&X86Context::eax, 0}, {&X86Context::ecx, 0}, {&X86Context::edi, 0x00975FA8 + 0x119C * 4}},
             {});
    Call(0x00286290, {});  // CG_RegisterItems
    Call(0x002F1E60, {});
    Call(0x002F1E60, {});
    const uint32_t local = entry - 4;
    for (uint32_t index = 0x21; index < 0xA0; index++) {
        const uint32_t text = ConfigStringAt(kConfigStrings + index * 4);
        if (at<uint8_t>(text, 0) == 0) break;
        CallRegs(0x00241F40,
                 {{&X86Context::eax, text}, {&X86Context::ecx, local},
                  {&X86Context::edx, title_global<uint32_t>(0x0095F6AC)}, {&X86Context::esi, index},
                  {&X86Context::edi, (index - 0x21) * 4}},
                 {title_global<uint32_t>(0x0095F6AC), local, at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34)});
        title_global<uint32_t>(0x00975948 + (index - 0x21) * 4) = title_global<uint32_t>(local);
    }
    Call(0x002F1E60, {});
}

// the client game's state cleared for a new level (flag in eax: a full restart, with 0x95f5a0's 2 cleared and
// 0x2cdf00 run): cg (0x971a80, 0x2010 bytes) zeroed, the local entities and the config strings 0x10..0x1f set up,
// config strings 9 and 11 parsed, a handle (0x9600f4) checked, the cvar 0x948388 set to "" and updated, and the
// pending entity numbers (0x972aec, 0x972af4) reset
void CG_ClearState(uint32_t flag) {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(16);  // ecx (the local), ebx, esi, edi
    CallReg(&X86Context::esi, flag, 0x002774A0, {});  // CG_InitServerCommandHashes
    if (flag != 0) {
        if (title_global<uint32_t>(0x0095F5A0) == 2) title_global<uint32_t>(0x0095F5A0) = 0;
        CallReg(&X86Context::esi, flag, 0x002CDF00, {});
    }
    for (uint32_t i = 0; i < 0x804; i++) title_global<uint32_t>(0x00971A80 + i * 4) = 0;
    title_global<uint32_t>(0x00971AA4) = flag;
    title_global<uint32_t>(0x00973A68) = 0;
    title_global<uint32_t>(0x00973A6C) = 0;
    CallRegs(0x00275A30, {{&X86Context::eax, 0}, {&X86Context::ecx, 0}, {&X86Context::esi, flag},
                          {&X86Context::edi, 0x00971A80 + 0x804 * 4}},
             {});  // CG_InitLocalEntities
    for (uint32_t i = 0x10; i < 0x20; i++)
        CallRegs(0x0027ADE0, {{&X86Context::eax, i}, {&X86Context::esi, i}}, {});
    {
        const float v = Atof(ConfigStringAt(kConfigStrings + 9 * 4));
        title_global<float>(entry - 4) = v;
        StackDepth atof_argument(4);
        Call(title_global<uint32_t>(0x00928520), {Bits(v)});
    }
    title_global<float>(0x009730A4) = Atof(ConfigStringAt(kConfigStrings + 11 * 4));
    const uint32_t handle = title_global<uint32_t>(0x009600F4);
    const uint32_t slot = handle & 0xFFF;
    if (!(slot < 0x200 && (handle >> 12) == title_global<uint32_t>(0x00962864 + slot * 8) &&
          title_global<uint32_t>(0x00962860 + slot * 8) != 0)) {
        CallRegs(0x002C8D60, {{&X86Context::eax, slot}, {&X86Context::ebx, title_global<uint32_t>(0x0095F4C4)}}, {});
        Call(0x002C8C20, {title_global<uint32_t>(0x0095F4C4)});  // pops its argument
    }
    const uint32_t info = ConfigStringAt(kConfigStrings + 3 * 4);
    CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D2C}, {&X86Context::esi, info}},
             {});
    const uint32_t text = CallRegs(
        kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D28}, {&X86Context::esi, info}}, {});
    {
        StackDepth atoi_argument(4);  // popped with Cvar_Set2's
        at<uint32_t>(t_ctx->esp, 0) = text;
        CallRegs(0x001EEB81, {{&X86Context::esi, info}, {&X86Context::edi, 0x00838D28}}, {});  // atoi, dropped
        const uint32_t cvar = title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(0x00948388) * 0x2C);
        Call(0x0029C030, {cvar, 0x0082E098, 1});  // Cvar_Set2(name, "", force)
    }
    CallReg(&X86Context::ebx, 0x00948388, kCvarUpdate, {});
    title_global<int32_t>(0x00972AF4) = -1;
    title_global<int32_t>(0x00972AEC) = -1;
    title_global<uint32_t>(0x00972C40) = 1;
}

// the save game: for each client (1..0x95f4d4, records of 0xc4 bytes from 0x9760ec) its byte at +4 and dword at +0,
// then 0x972f00 (0x60 bytes) and 0x97300c (0x90 bytes), through the save writer (0x2a84e0: edx the interface
// 0x95f50c; 0x14, data, size)
void CG_WriteSaveState() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    constexpr uint32_t kSaveWrite = 0x002A84E0;
    title_global<uint32_t>(entry - 4) = ctx.edi;
    StackDepth push_edi(4);
    if (title_global<int32_t>(0x0095F4D4) >= 1) {
        title_global<uint32_t>(entry - 8) = ctx.esi;
        StackDepth push_esi(4);
        uint32_t record = 0x009760EC;
        for (uint32_t i = 1; int32_t(i) <= title_global<int32_t>(0x0095F4D4); i++, record += 0xC4) {
            CallRegs(kSaveWrite, {{&X86Context::eax, record + 4}, {&X86Context::edx, title_global<uint32_t>(0x0095F50C)},
                                  {&X86Context::esi, record}, {&X86Context::edi, i}},
                     {0x14, record + 4, 1});
            StackDepth first_arguments(12);  // both calls' arguments are popped together
            CallRegs(kSaveWrite, {{&X86Context::edx, title_global<uint32_t>(0x0095F50C)}, {&X86Context::esi, record},
                                  {&X86Context::edi, i}},
                     {0x14, record, 4});
        }
    }
    CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F50C), kSaveWrite, {0x14, 0x00972F00, 0x60});
    StackDepth first_arguments(12);
    CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F50C), kSaveWrite, {0x14, 0x0097300C, 0x90});
}

// the save game copied to hunk memory (0x42c20: size, name, file, line): for each client whether its entity (+0x40
// of its record) is in use (the byte at +4) and its dword at +0, then 0x972f00 (0x60 bytes) and 0x97300c (0x90 bytes)
void CG_CopySaveState() {
    constexpr uint32_t kAlloc = 0x00042C20;
    StackDepth pushes(8);  // esi, edi
    uint32_t record = 0x009760F0;
    for (uint32_t i = 1; int32_t(i) <= title_global<int32_t>(0x0095F4D4); i++, record += 0xC4) {
        const uint32_t e = title_global<uint32_t>(record - 0x84);
        title_global<uint8_t>(record) = (e != 0 && at<uint32_t>(e, 0) != 0) ? 1 : 0;
        const uint32_t p = CallRegs(kAlloc, {{&X86Context::eax, e}, {&X86Context::esi, record}, {&X86Context::edi, i}},
                                    {1, 0x0083534C, 0x00835354, 0x88});
        at<uint8_t>(p, 0) = title_global<uint8_t>(record);
        StackDepth first_arguments(16);
        const uint32_t q =
            CallRegs(kAlloc, {{&X86Context::esi, record}, {&X86Context::edi, i}}, {4, 0x0083534C, 0x00835354, 0x88});
        at<uint32_t>(q, 0) = title_global<uint32_t>(record - 4);
    }
    const uint32_t p = Call(kAlloc, {0x60, 0x0083534C, 0x00835354, 0x88});
    for (uint32_t i = 0; i < 0x60; i += 4) at<uint32_t>(p, i) = title_global<uint32_t>(0x00972F00 + i);
    StackDepth first_arguments(16);
    const uint32_t q = CallRegs(kAlloc, {{&X86Context::ecx, 0}, {&X86Context::esi, 0x00972F60}, {&X86Context::edi, p + 0x60}},
                                {0x90, 0x0083534C, 0x00835354, 0x88});
    for (uint32_t i = 0; i < 0x90; i += 4) at<uint32_t>(q, i) = title_global<uint32_t>(0x0097300C + i);
}

// a config string changed (index in eax): the parts of the client game that read it updated
void CG_ConfigStringModified(int32_t index) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame(0x94);  // 0x90 of locals, esi
    const uint32_t text = index >= 0 && index < 0x400 ? ConfigStringAt(kConfigStrings + uint32_t(index) * 4) : 0;
    const uint32_t i = uint32_t(index);
    const auto call = [&](uint32_t fn, uint32_t eax) { CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::esi, i}}, {}); };
    if (index == 8) return call(0x00286290, text);  // CG_RegisterItems
    if (index == 3) return call(0x0027AF30, text);  // CG_ParseInfoValueT
    if (index == 0) return call(0x0027ADA0, text);  // CG_ParseServerinfo
    if (index == 9) return call(0x0027AD70, text);  // CG_ParseConfigStringFloat9
    if (index >= 0x20 && index < 0xA0) {
        const uint32_t local = entry - 0x90;
        const uint32_t r = CallRegs(0x00243FB0,
                                    {{&X86Context::eax, text},
                                     {&X86Context::ecx, at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34)},
                                     {&X86Context::edx, local}, {&X86Context::esi, i}},
                                    {local, text, at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34), 7});
        title_global<uint32_t>(0x009758C4 + i * 4) = at<uint32_t>(r, 0);
        return;
    }
    if (index >= 0xE0 && index < 0x130) return;
    if (index >= 0x230 && index < 0x232) {
        if (at<uint8_t>(text, 0) == 0) return;
        const uint32_t r = CallRegs(0x0027C8F0, {{&X86Context::eax, text}, {&X86Context::esi, i}}, {});
        if (r == 0) return;
        CallRegs(0x002770F0, {{&X86Context::eax, r}, {&X86Context::esi, 0x00975B44 + (i - 0x230) * 0x7C}}, {});
        return;
    }
    if (index >= 0x10 && index < 0x20) return call(0x0027ADE0, i);
    if (index >= 0x272 && index < 0x273) return;
    if (index >= 0x2D3 && index < 0x3D3) return call(0x0027AD40, i);  // CG_PrecacheConfigStringAsset
    if (index == 0xB) return call(0x0027ABB0, text);                  // CG_ParseConfigStringFloat11
    if (index != 0xC) return;
    // config string 12 copied to the local at entry-0x80 and read as four numbers (dropped)
    const uint32_t buffer = entry - 0x80;
    for (uint32_t from = ConfigStringAt(kConfigStrings + 12 * 4), to = buffer;; from++, to++) {
        const uint8_t c = at<uint8_t>(from, 0);
        at<uint8_t>(to, 0) = c;
        if (c == 0) break;
    }
    CallRegs(0x001F07E1,
             {{&X86Context::eax, entry - 0x88}, {&X86Context::ecx, entry - 0x8C}, {&X86Context::edx, buffer},
              {&X86Context::esi, i}},
             {buffer, 0x00838C64, entry - 0x8C, entry - 0x88, entry - 0x84, entry - 0x90});  // sscanf
}

// vmMain: the client game's entry from the engine, a command and up to six arguments
int32_t CG_vmMain(const X86Context& caller) {
    uint32_t args[7];
    for (uint32_t n = 0; n < 7; n++) args[n] = Arg(caller, n);
    const uint32_t cmd = args[0];
    const auto arg = [&](uint32_t n) { return args[n]; };
    StackDepth push_esi(4);
    const auto call = [&](uint32_t fn, uint32_t eax) { CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::esi, 0}}, {}); };
    switch (cmd) {
    case 0: call(0x0028B7C0, cmd); return 0;  // CG_Init
    case 1: call(0x0027CC30, cmd); return 0;  // CG_Shutdown
    case 2: return int32_t(CallRegs(0x00279DD0, {{&X86Context::eax, cmd}, {&X86Context::esi, 0}}, {}));  // CG_ConsoleCommand
    case 3:  // CG_DrawActiveFrame
        CallRegs(0x0028B340, {{&X86Context::eax, arg(2)}, {&X86Context::ecx, arg(1)}, {&X86Context::edx, arg(4)},
                              {&X86Context::esi, 0}},
                 {arg(4), arg(5), arg(6)});
        return 0;
    case 8: return title_global<uint32_t>(0x00975944 + arg(1) * 4) != 0 ? 1 : 0;
    case 9:
        CallRegs(0x0027F8E0, {{&X86Context::eax, arg(2)}, {&X86Context::ecx, arg(1)}, {&X86Context::edx, arg(3)},
                              {&X86Context::esi, 0}},
                 {arg(1), arg(2), arg(3)});
        return 0;
    case 11: {
        X86Context& ctx = *t_ctx;
        const float scale = float(int32_t(arg(4)));
        ctx.xmm[0].f[0] = at<float>(arg(1), 0);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        StackDepth slot(4);  // push ecx, then the scale stored over it
        title_global<float>(ctx.esp) = scale;
        CallRegs(0x0027FE10, {{&X86Context::eax, arg(3)}, {&X86Context::ecx, arg(1)}, {&X86Context::edx, arg(2)},
                              {&X86Context::esi, 0}},
                 {arg(2)});
        return 0;
    }
    case 12: return 1;
    case 13: call(0x00276B90, cmd); return 0;  // CG_SaveViewModelAnimTrees
    case 14: call(0x00285DA0, cmd); return 0;
    case 15: call(0x00278CB0, cmd); return 0;  // CG_CopySaveState
    case 16: call(0x00276B10, cmd); return 0;  // CG_WriteSaveState
    case 17:
    case 18: return 0;
    case 19:
        at<float>(arg(1), 0) = g(0x00972BB0);
        at<float>(arg(1), 4) = g(0x00972BB4);
        at<float>(arg(1), 8) = g(0x00972BB8);
        t_ctx->xmm[0] = X86Xmm{};
        t_ctx->xmm[0].f[0] = g(0x00972BB8);
        return 0;
    case 20: call(0x0027CAD0, 1); return 0;          // CG_ClearState(1)
    case 21: call(0x002867A0, arg(1)); return 0;     // CG_ConfigStringModified
    case 22:
        title_global<uint32_t>(kTime) = arg(1);
        title_global<uint32_t>(0x00972540) = arg(1);
        return 0;
    case 4: case 5: case 7: case 23: case 24: return 0;
    default:
        Call(0x00277630, {0x00838DBC, cmd});  // CG_Error: "vmMain: unknown command %i"
        return -1;
    }
}

// a server command (its words in the command buffer): "cs" a config string changed, game and bold game messages,
// "print", "snd_fade", "scr_fade", "cp", "object_update"/"object_complete", the dead and victory screens,
// "clientLevelShot", "saveshot", "mu_play"/"mu_stop"; others but "ls" and the popups reported as unknown. Its result
// is the eax of a function it jumps to in place of returning, else none
std::optional<uint32_t> CG_ServerCommand() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    constexpr uint32_t kArgv = 0x002794B0, kAtoi = 0x001EEB81, kGameMessage = 0x002D03C0;
    const auto hash = [](uint32_t slot) { return title_global<uint32_t>(slot); };
    std::optional<StackDepth> push_ecx(std::in_place, 4);
    ArgvToBuffer(0);
    if (title_global<uint8_t>(0x0098B958) == 0) return std::nullopt;
    std::optional<StackDepth> push_edi(std::in_place, 4);
    const uint32_t h = CallReg(&X86Context::edx, 0x0098B958, 0x00292FE0, {});  // Com_HashKey
    if (h == hash(0x0094C50C)) {  // "cs": CG_ConfigStringModified(atoi(argv 1))
        push_edi.reset();
        push_ecx.reset();
        ArgvToBuffer(1);
        int32_t index;
        {
            StackDepth strncpy_arguments(12);
            index = int32_t(Call(kAtoi, {0x0098B958}));
        }
        return TailJump(entry, 0x002867A0, {{&X86Context::eax, uint32_t(index)}});
    }
    if (h == hash(0x0094C518)) {  // "gmb"
        Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838BA4, 0});
        return std::nullopt;
    }
    if (h == hash(0x0094C510)) {  // "print"
        const uint32_t text = Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838B94, 0});
        StackDepth first_arguments(12);
        Call(kPrintf, {0x008325CC, text});
        return std::nullopt;
    }
    if (h == hash(0x0094C53C)) {  // "snd_fade"
        const float v = Atof(CallEax(kArgv, 1, {}));
        title_global<float>(entry - 4) = v;
        StackDepth atof_argument(4);
        Call(0x000C5390, {Bits(v)});
        return std::nullopt;
    }
    StackDepth push_esi(4);
    if (h == hash(0x0094C540)) {  // "scr_fade": CG_SetFade(eax argv 3, ecx argv 2, argv 1 * 255)
        const int32_t a3 = int32_t(Call(kAtoi, {CallEax(kArgv, 3, {})}));
        StackDepth a3_argument(4);
        const int32_t a2 = int32_t(CallRegs(kAtoi, {{&X86Context::esi, uint32_t(a3)}}, {CallEax(kArgv, 2, {})}));
        StackDepth a2_argument(4);
        const uint32_t a1 = CallRegs(kArgv, {{&X86Context::eax, 1}, {&X86Context::esi, uint32_t(a3)}, {&X86Context::edi, uint32_t(a2)}}, {});
        CallRegs(kAtof, {{&X86Context::esi, uint32_t(a3)}, {&X86Context::edi, uint32_t(a2)}}, {a1});
        StackDepth a1_argument(4);
        X87_ST(0) = X87(X87_ST(0) * double(g(0x0083EB8C)));
        const uint32_t alpha = CallRegs(0x001F0BF4, {{&X86Context::esi, uint32_t(a3)}, {&X86Context::edi, uint32_t(a2)}}, {});  // _ftol
        CallRegs(0x002765B0, {{&X86Context::eax, uint32_t(a3)}, {&X86Context::ecx, uint32_t(a2)}, {&X86Context::esi, uint32_t(a3)},
                              {&X86Context::edi, uint32_t(a2)}},
                 {alpha});
        return std::nullopt;
    }
    if (h == hash(0x0094C508)) {  // "cp": a centre print
        CallRegs(0x002800A0, {{&X86Context::eax, 0}}, {CallEax(kArgv, 1, {}), 0x43B40000, 8});
        return std::nullopt;
    }
    if (h == hash(0x0094C514)) {  // "gm"
        Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838B84, 0});
        return std::nullopt;
    }
    if (h == hash(0x0094C51C) || h == hash(0x0094C520)) {  // "object_update", "object_complete"
        const uint32_t text = Call(kGameMessage, {CallEax(kArgv, 1, {}), 0x00838B84, 0});
        CallReg(&X86Context::esi, text, 0x002775F0, {});
        return std::nullopt;
    }
    if (h == hash(0x0094C524) || h == hash(0x0094C528)) {  // "opendeadscreen", "openvictoryscreen"
        return TailJump(entry, 0x000C53B0, {});
    }
    if (h == hash(0x0094C52C)) {  // "clientLevelShot"
        title_global<uint32_t>(0x00971A88) = 1;
        return std::nullopt;
    }
    if (h == hash(0x0094C530)) {  // "saveshot": "screenshotHigh savegame <name>"
        const uint32_t text = Call(0x002A93D0, {0x00838B68, CallEax(kArgv, 1, {})});  // va
        uint32_t length = 0;
        if (text != 0) {
            while (at<uint8_t>(text, length) != 0) length++;
            title_global<uint32_t>(entry - 4) = length;
        }
        if (text == 0 || length == 0) return TailJump(entry, 0x002C62B0, {});
        StackDepth push_ebx(4);
        CallRegs(0x002C6140, {{&X86Context::eax, text}, {&X86Context::ebx, text}, {&X86Context::ecx, length},
                              {&X86Context::esi, text + 1}},
                 {});
        return std::nullopt;
    }
    if (h == hash(0x0094C534)) {  // "mu_play" (the callee pops its argument)
        const uint32_t music = title_global<uint32_t>(0x0095F4CC);
        const uint32_t name = CallRegs(kArgv, {{&X86Context::eax, 1}, {&X86Context::esi, music}}, {});
        CallRegs(0x002CE520, {{&X86Context::eax, music}, {&X86Context::esi, music}}, {name});
        return std::nullopt;
    }
    if (h == hash(0x0094C538))  // "mu_stop", then reported as unknown unless its hash is also one of the three below
        CallReg(&X86Context::esi, title_global<uint32_t>(0x0095F4CC), 0x002C8BC0, {});
    if (h != hash(0x0094C548) && h != hash(0x0094C54C) && h != hash(0x0094C550))
        Call(kPrintf, {0x00838B44, 0x0098B958});
    return std::nullopt;
}

// the first snapshot of a level (in eax): cg.snap and the times set from it, the client entities' +0x418 cleared; when
// 0x94a974 is set, a fade in from black and the loading screen's menu closed (its kind by 0x8dce48), and for a menu
// system of kind 6 the in-game menus reset, the free sound handles' 0x2c3400 run, and a jump to 0x2d57c0 in place of
// the return (its eax is the result then)
std::optional<uint32_t> CG_SetInitialSnapshot(uint32_t snap) {
    const uint32_t entry = t_ctx->esp;
    constexpr uint32_t kCvarSet = 0x0029C030;
    const auto vcall = [](uint32_t object, uint32_t slot, uint32_t arg) {  // a thiscall through the object's table
        CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), {arg});
    };
    std::optional<StackDepth> push_ebx(std::in_place, 4);
    title_global<uint32_t>(0x00971AA8) = snap;
    title_global<uint32_t>(0x00971AA4) = 1;
    title_global<uint32_t>(0x00971A84) = at<uint32_t>(snap, 0x8C);
    const uint32_t time = at<uint32_t>(snap, 4);
    title_global<uint32_t>(kTime) = time;
    title_global<uint32_t>(0x00972540) = time;
    const uint32_t end = 0x0097D370 + title_global<uint32_t>(0x0097D36C) * 4;
    for (uint32_t p = 0x0097D370; p != end; p += 4)
        if (title_global<uint32_t>(p) != 0) at<uint32_t>(title_global<uint32_t>(p), 0x418) = 0;
    if (title_global<uint32_t>(0x0094A974) == 0) return std::nullopt;
    std::optional<StackDepth> push_esi(std::in_place, 4);
    const float one = g(0x0083EB20);
    title_global<float>(0x009730B8) = one;
    title_global<uint32_t>(0x009730C0) = title_global<uint32_t>(kTime);
    title_global<uint32_t>(0x009730C4) = 0;
    title_global<float>(0x009730BC) = one;
    Call(kCvarSet, {0x0082CA00, 0x0082E058, 1});
    const int32_t kind = title_global<int32_t>(0x008DCE48);
    title_global<uint32_t>(0x0092BDF4) = 2;
    title_global<uint8_t>(0x008D50DD) = 1;
    const uint32_t menus = at<uint32_t>(title_global<uint32_t>(0x0095F8FC), 4);
    if (kind <= 0) {
        const uint32_t m = at<uint32_t>(menus, 0x14);
        at<uint8_t>(m, 0x38) = 1;
        if (title_global<uint8_t>(0x0093FCD0) != 0) vcall(m, 0x60, 0);
        vcall(at<uint32_t>(m, 0x58), 0x6C, 0x0082BCD4);
    } else {
        // 2.0 pushed for the menu's set-up call, which pops it
        const uint32_t slot = kind <= 5 ? 0x0C : kind <= 8 ? 0x10 : 0x08;
        const uint32_t setup = kind <= 5 ? 0x003134E0 : kind <= 8 ? 0x00313240 : 0x00313790;
        const uint32_t m = at<uint32_t>(menus, slot);
        at<uint8_t>(m, 0x38) = 1;
        CallReg(&X86Context::eax, m, setup, {0x40000000});
        if (title_global<uint8_t>(0x0093FCD0) != 0) vcall(m, 0x60, 0);
        vcall(at<uint32_t>(m, kind <= 5 ? 0x124 : kind <= 8 ? 0xA8 : 0x10C), 0x6C, 0x0082BCD4);
    }
    const uint32_t system = title_global<uint32_t>(0x0095F8FC);
    if (at<uint32_t>(system, 0x0C) != 6) return std::nullopt;
    const uint32_t m = at<uint32_t>(at<uint32_t>(system, 4), 0x18);
    at<uint8_t>(m, 0x5C) = 1;
    {
        StackDepth push_edi(4);
        vcall(at<uint32_t>(at<uint32_t>(m, 4), 0), 0x34, 0x0082DFEB);
        title_global<uint32_t>(0x008D9D48) = 1;
        at<uint8_t>(m, 0x54) = 0;
        Call(kCvarSet, {0x0082CA00, 0x0082E098, 1});
        StackDepth first_arguments(12);
        CallEax(0x002AABB0, 0x0082BC74, {});
        Call(kCvarSet, {0x0082BC68, 0x0082E098, 1});
    }
    {
        StackDepth push_edi(4);
        title_global<uint8_t>(0x0095F919) = 0;
        uint32_t handle = title_global<uint32_t>(0x0095F4C4);
        for (uint32_t n = 0x200; n != 0; n--, handle += 0x30)
            if (at<uint8_t>(handle, 8) == 0)
                CallRegs(0x002C3400, {{&X86Context::esi, n}, {&X86Context::edi, handle}}, {});
        CallEax(0x002B6BA0, title_global<uint32_t>(0x0095F4C4), {});
    }
    const uint32_t flags = title_global<uint32_t>(0x0092BDF4) & ~2u;
    title_global<uint32_t>(0x0092BDF4) = flags;
    push_esi.reset();
    push_ebx.reset();
    return TailJump(entry, 0x002D57C0, {{&X86Context::eax, flags}});
}
namespace {

constexpr uint32_t kDrawStretchPic = 0x00928530;  // the renderer's DrawStretchPic (import slot)
constexpr uint32_t kDrawRotatedPic_cg_main = 0x00928538;  // the renderer's rotated stretch pic (import slot)
constexpr uint32_t kDrawText = 0x00928578;        // the renderer's text draw (import slot)
constexpr uint32_t kFadeColor = 0x0098AD68;       // the fade colour CG_FadeColor and the white flash fill (rgba)

void SetXmm(uint32_t reg, float lane0) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[reg].u[0] = Bits(lane0);
    ctx.xmm[reg].u[1] = 0;
    ctx.xmm[reg].u[2] = 0;
    ctx.xmm[reg].u[3] = 0;
}

// the white fade colour (1, 1, 1, alpha 0x94b5d8 times `fraction`) into 0x98ad68
void FillFadeColor(float one, float fraction) {
    const float alpha = fraction * g(0x0094B5D8);
    title_global<float>(kFadeColor + 8) = one;
    title_global<float>(kFadeColor + 4) = one;
    title_global<float>(kFadeColor) = one;
    title_global<float>(kFadeColor + 0xC) = alpha;
}

// the fraction left of the last 100 ms (`left` ms of them): left / 100 (0x83eb94) under 100, else 1 (in `one`'s
// register, as the game moves it)
float LastTenthFraction(int32_t left, float one, uint32_t reg) {
    if (left < 100) {
        const float n = float(left);
        const float fraction = n * g(0x0083EB94);
        t_ctx->xmm[reg].u[0] = Bits(fraction);
        return fraction;
    }
    SetXmm(reg, one);
    return one;
}
}  // namespace

// the fade (CG_SetFade; ecx start time, eax duration, the target alpha in 1/255 on the stack): times kept at
// 0x9730c0/0x9730c4, the target alpha (x 0x83eb30) at 0x9730b8 and, when the fade is already over, at 0x9730bc too
void CG_SetFade(uint32_t start, uint32_t duration, int32_t alpha) {
    X86Context& ctx = *t_ctx;
    const float a = float(alpha);
    const float target = a * g(0x0083EB30);
    ctx.xmm[0].u[0] = Bits(target);
    title_global<uint32_t>(0x009730C0) = start;
    title_global<uint32_t>(0x009730C4) = duration;
    const uint32_t end = start + duration;
    ctx.ecx = end;
    title_global<float>(0x009730B8) = target;
    if (!(Wrap(end) > Wrap(title_global<uint32_t>(kTime)))) title_global<float>(0x009730BC) = target;
}

// CG_R_DrawStretchPic (the material in eax, eight stack words): the renderer's stretch pic with the words, then the
// material
uint32_t CG_R_DrawStretchPic(uint32_t material, uint32_t args) {
    return Call(title_global<uint32_t>(kDrawStretchPic),
                {at<uint32_t>(args, 0), at<uint32_t>(args, 4), at<uint32_t>(args, 8), at<uint32_t>(args, 0xC),
                 at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14), at<uint32_t>(args, 0x18), at<uint32_t>(args, 0x1C),
                 material});
}

// CG_DrawPic (the material in eax; x, y, w, h): the rectangle scaled to the screen (0x9758b8 x, 0x9758bc y), texture
// coordinates 0..1
uint32_t CG_DrawPic(uint32_t material, float x, float y, float w, float h) {
    const float sy = g(0x009758BC);
    const float y_h = sy * h;
    const float y_y = sy * y;
    const float sx = g(0x009758B8);
    const float x_w = sx * w;
    const float x_x = sx * x;
    SetXmm(0, y_y);
    SetXmm(1, x_x);
    SetXmm(2, x_w);
    return Call(title_global<uint32_t>(kDrawStretchPic),
                {Bits(x_x), Bits(y_y), Bits(x_w), Bits(y_h), 0, 0, 0x3F800000, 0x3F800000, material});
}

// CG_StretchPicRotate (the material in eax, nine stack words): the renderer's rotated pic with the words, then the
// material
uint32_t CG_StretchPicRotate(uint32_t material, uint32_t args) {
    return Call(title_global<uint32_t>(kDrawRotatedPic_cg_main),
                {at<uint32_t>(args, 0), at<uint32_t>(args, 4), at<uint32_t>(args, 8), at<uint32_t>(args, 0xC),
                 at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14), at<uint32_t>(args, 0x18), at<uint32_t>(args, 0x1C),
                 at<uint32_t>(args, 0x20), material});
}

// CG_FadeColor (edx start time, ecx total ms): 0 when not started or over; else the white fade colour 0x98ad68 with
// the alpha falling over the last 100 ms
uint32_t CG_FadeColor(uint32_t start, uint32_t total) {
    X86Context& ctx = *t_ctx;
    if (start == 0) return 0;
    const uint32_t t = title_global<uint32_t>(kTime) - start;
    if (!(Wrap(t) < Wrap(total))) return 0;
    const float one = g(0x0083EB20);
    const uint32_t left = total - t;
    ctx.ecx = left;
    const float fraction = LastTenthFraction(Wrap(left), one, 1);
    FillFadeColor(one, fraction);
    SetXmm(0, fraction * g(0x0094B5D8));
    return kFadeColor;
}

// CG_DrawWhiteStringFont5 / 4 (eax and three stack words: x, y, alpha): white text (colour 1, 1, 1, alpha in the
// frame) at scale 1/3 (0x3eaaaaab), y moved by 0x83ebb8 - 0x83eba8, font 5 (size 8, style 0) or 4 (size 16, style 3)
uint32_t CG_DrawWhiteString(uint32_t text, uint32_t x, float y, uint32_t alpha, uint32_t font, uint32_t size,
                            uint32_t style) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x10);
    const uint32_t color = ctx.esp;
    const float one = g(0x0083EB20);
    at<float>(color, 0) = one;
    at<float>(color, 4) = one;
    at<float>(color, 8) = one;
    at<uint32_t>(color, 0xC) = alpha;
    const float moved = y + g(0x0083EBB8);
    const float top = moved - g(0x0083EBA8);
    SetXmm(0, top);
    return Call(title_global<uint32_t>(kDrawText), {x, Bits(top), font, 0x3EAAAAAB, color, text, size, 0, style});
}

// CG_UpdateWhiteFlashColor (and its copy): while a flash (0x973a78 on, started at 0x973a7c) is in its first 100 ms,
// the white fade colour 0x98ad68 with the alpha falling over them. eax as the game leaves it
void CG_UpdateWhiteFlashColor() {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x00973A78);
    if (ctx.eax == 0) return;
    const uint32_t start = title_global<uint32_t>(0x00973A7C);
    ctx.ecx = start;
    if (start == 0) return;
    ctx.eax = title_global<uint32_t>(kTime) - start;
    if (!(Wrap(ctx.eax) < 100)) return;
    const float one = g(0x0083EB20);
    SetXmm(1, one);
    ctx.ecx = 100 - ctx.eax;
    const float fraction = LastTenthFraction(Wrap(ctx.ecx), one, 0);
    const float alpha = fraction * g(0x0094B5D8);
    ctx.xmm[0].u[0] = Bits(alpha);
    FillFadeColor(one, fraction);
}

// CG_DrawShellShockBlur: while shell shock (0x973a4c start, 0x973a50 length) is on and the blur cvar (0x949354) set,
// the renderer's blur (import 0x928550) and 0x973a64 = 1; else 0x973a64 = 0 (left alone when the cvar is off). eax as
// the game leaves it
void CG_DrawShellShockBlur() {
    X86Context& ctx = *t_ctx;
    ctx.edx = 0;
    ctx.eax = title_global<uint32_t>(0x00949354);
    if (ctx.eax == 0) return;
    ctx.eax = title_global<uint32_t>(0x00973A4C);
    if (ctx.eax != 0) {
        const uint32_t length = title_global<uint32_t>(0x00973A50);
        ctx.ecx = length;
        if (Wrap(length) > 0) {
            ctx.eax = ctx.eax - title_global<uint32_t>(kTime) + length;
            if (Wrap(ctx.eax) > 0) {
                ctx.eax = Call(title_global<uint32_t>(0x00928550), {});
                title_global<uint32_t>(0x00973A64) = 1;
                return;
            }
        }
    }
    title_global<uint32_t>(0x00973A64) = 0;
}

// CG_DrawObjectives: unless the scoreboard (0x94c7a4 with 0x94bf6c) shows or the game state (0x972574) is 4 or more,
// while the objectives fade (0x973a78 on, 0x973a7c start) runs: CG_DrawObjectiveList (0x27e630; eax the colour, the
// alpha 1 - the fade's alpha, or 1 with the colour 0x82eb9c when CG_FadeColor gives none). 1 when drawn, else 0
uint32_t CG_DrawObjectives() {
    X86Context& ctx = *t_ctx;
    StackDepth push_ecx(4);
    const uint32_t slot = ctx.esp;
    kernel::W32(slot, ctx.ecx);
    const bool scores = title_global<uint32_t>(0x0094C7A4) != 0 && title_global<uint32_t>(0x0094BF6C) != 0;
    if (scores || Wrap(title_global<uint32_t>(0x00972574)) >= 4 || title_global<uint32_t>(0x00973A78) == 0) return 0;
    uint32_t color =
        CallRegs(0x00275E50, {{&X86Context::edx, title_global<uint32_t>(0x00973A7C)}, {&X86Context::ecx, 100}}, {});
    float alpha = g(0x0083EB20);
    if (color == 0) {
        color = 0x0082EB9C;
    } else {
        alpha = alpha - at<float>(color, 0xC);
        at<float>(color, 0xC) = alpha;
    }
    ctx.xmm[0].u[0] = Bits(alpha), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    at<float>(slot, 0) = alpha;
    CallEax(0x0027E630, color, {Bits(alpha)});
    return 1;
}

// CG_DrawDamageBlend: while damage shows (0x971aa8 set, 0x972f7c ahead of the time), the red blend (colour 0x83eca0,
// 0, 0, alpha) over -10, -10, 650 x 490 through 0x277bd0: alpha = min(0x83ece8, |ms left x 0x83ec1c x 0x972f80|) (x87,
// a NaN kept) x 0x83eca0 x 0x83ed28. eax as the game leaves it
uint32_t CG_DrawDamageBlend() {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x14);
    const uint32_t L = ctx.esp;
    if (title_global<uint32_t>(0x00971AA8) == 0) return 0;
    const uint32_t until = title_global<uint32_t>(0x00972F7C);
    const uint32_t now = title_global<uint32_t>(kTime);
    ctx.ecx = now;
    if (!(Wrap(until) > Wrap(now))) return until;
    float blend = g(0x0083ECE8);
    at<uint32_t>(L, 0) = until - now;
    x87_push(ctx, double(int32_t(at<uint32_t>(L, 0))));
    X87_ST(0) = X87(X87_ST(0) * double(g(0x0083EC1C)));
    X87_ST(0) = X87(X87_ST(0) * double(g(0x00972F80)));
    X87_ST(0) = std::fabs(X87_ST(0));
    at<float>(L, 0) = float(X87_ST(0));
    x87_pop(ctx);
    x87_push(ctx, double(g(0x0083ECE8)));
    x87_push(ctx, double(at<float>(L, 0)));
    const double v = X87_ST(0), cap = X87_ST(1);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!(v > cap)) blend = at<float>(L, 0);
    const float red = g(0x0083ECA0);
    const float scaled = blend * red;
    const float alpha = scaled * g(0x0083ED28);
    ctx.xmm[0].u[0] = Bits(alpha), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = Bits(red), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[2].u[i] = 0;
    at<float>(L, 4) = red;
    at<uint32_t>(L, 8) = 0;
    at<uint32_t>(L, 0xC) = 0;
    at<float>(L, 0x10) = alpha;
    return CallEax(0x00277BD0, L + 4, {0xC1200000, 0xC1200000, 0x44228000, 0x43F50000});
}
namespace {

void SetXmmFull(uint32_t reg, float lane0) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[reg].u[0] = Bits(lane0);
    ctx.xmm[reg].u[1] = 0;
    ctx.xmm[reg].u[2] = 0;
    ctx.xmm[reg].u[3] = 0;
}
}  // namespace

// CG_DrawTextScaled (eax: style 3 when set; ecx: the colour, or white in the frame; edx: 0 to scale to the screen;
// xmm1: the size; the stack: x, y, text, max chars, font... as the renderer's text draw takes them): y moved down by
// size x 0x83ebc0, scale size x 0x83ebbc; unscaled (edx 0) x, y, the fourth word and the scale divided by the screen
// scale (0x9758b8, 0x9758bc) in place. The adjusted words are written back over the caller's arguments, as the game
// does
uint32_t CG_DrawTextScaled(uint32_t style, uint32_t color, uint32_t keep_scale) {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x14);
    const uint32_t L = ctx.esp;
    const uint32_t A = L + 0x18;  // the stack arguments
    const X86Xmm size = ctx.xmm[1];
    const float one = g(0x0083EB20);
    X86Xmm x2 = size, x1 = size, x3;
    const float drop = std::bit_cast<float>(size.u[0]) * g(0x0083EBC0);
    const float scale = std::bit_cast<float>(size.u[0]) * g(0x0083EBBC);
    const float y = drop + at<float>(A, 4);
    x2.u[0] = Bits(y);
    x1.u[0] = Bits(scale);
    x3 = x1;
    at<float>(L, 4) = one;
    at<float>(L, 8) = one;
    at<float>(L, 0xC) = one;
    at<float>(L, 0x10) = one;
    at<float>(A, 4) = y;
    at<float>(L, 0) = scale;
    SetXmmFull(0, one);
    if (keep_scale == 0) {
        const float inv_x = one / g(0x009758B8);
        const float inv_y = one / g(0x009758BC);
        const float new_x = inv_x * at<float>(A, 0);
        const float new_w = inv_x * at<float>(A, 0xC);
        at<float>(A, 0) = new_x;
        const float new_y = inv_y * y;
        const float new_scale = inv_y * scale;
        at<float>(A, 4) = new_y;
        at<float>(A, 0xC) = new_w;
        at<float>(L, 0) = new_scale;
        SetXmmFull(0, new_scale);
        SetXmmFull(1, new_w);
        SetXmmFull(4, new_y);
    } else {
        ctx.xmm[1] = x1;
    }
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    if (color == 0) color = L + 4;
    return Call(title_global<uint32_t>(kDrawText),
                {at<uint32_t>(A, 0), at<uint32_t>(A, 4), 5, at<uint32_t>(L, 0), color, at<uint32_t>(A, 8),
                 at<uint32_t>(A, 0xC), at<uint32_t>(A, 0x10), style != 0 ? 3u : 0u});
}

// CG_DrawFlashFade: the screen fade (0x9730bc toward 0x9730b8 at (now - last frame 0x98ad54) / duration 0x9730c4 per
// frame, frames over 500 ms apart skipped; jumped to the target once the fade 0x9730c0 + 0x9730c4 is over), then, when
// above 0x83ed20, a black full-screen quad of that alpha (0x975c3c, 0x83ec0c x 0x83ec08 virtual units). eax as the game
// leaves it
uint32_t CG_DrawFlashFade() {
    X86Context& ctx = *t_ctx;
    StackDepth frame(0x10);
    const uint32_t L = ctx.esp;
    uint32_t last = title_global<uint32_t>(0x0098AD54);
    const uint32_t now = title_global<uint32_t>(kTime);
    if (Wrap(last) > Wrap(now)) {
        last = 0;
        title_global<uint32_t>(0x0098AD54) = 0;
    }
    const uint32_t duration = title_global<uint32_t>(0x009730C4);
    uint32_t eax = title_global<uint32_t>(0x009730C0) + duration;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x2 = ctx.xmm[2];
    if (Wrap(eax) < Wrap(now)) {
        SetXmmFull(0, g(0x009730B8));
        title_global<uint32_t>(0x009730BC) = x0.u[0];
    } else {
        const float current = g(0x009730BC);
        const float target = g(0x009730B8);
        SetXmmFull(0, current);
        SetXmmFull(1, target);
        // lahf after the ucomiss: ah = the flags (zf, pf, cf, bit 1 set); only kept when the two are equal
        if (current == target) eax = (eax & 0xFFFF00FFu) | (0x42u << 8);
        if (!(current == target)) {
            eax = now - last;
            title_global<uint32_t>(0x0098AD54) = now;
            if (Wrap(eax) < 500 && Wrap(eax) > 0) {
                const float d = float(Wrap(duration));
                ctx.xmm[3].u[0] = Bits(d);
                const float n = float(Wrap(eax));
                const float step = n / d;
                x2.u[0] = Bits(step);
                float value;
                bool clamp;
                if (current > target) {
                    value = current - step;
                    x0.u[0] = Bits(value);
                    clamp = target > value;
                } else {
                    value = step + current;
                    x2.u[0] = Bits(value);
                    x0 = x2;
                    clamp = value > target;
                }
                title_global<float>(0x009730BC) = value;
                if (clamp) {
                    SetXmmFull(0, target);
                    title_global<float>(0x009730BC) = target;
                }
            }
        }
    }
    const double cap = double(g(0x0083ED20));
    const double alpha = double(g(0x009730BC));
    x87_push(ctx, cap);
    x87_push(ctx, alpha);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!(alpha > cap)) return eax;
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    at<uint32_t>(L, 0) = 0;
    at<uint32_t>(L, 4) = 0;
    at<uint32_t>(L, 8) = 0;
    at<uint32_t>(L, 0xC) = x0.u[0];
    // each call gets the eax the one before left (the renderer's colour call can hand it back)
    ctx.eax = eax;
    ctx.eax = Call(title_global<uint32_t>(0x0092852C), {L});
    const uint32_t material = title_global<uint32_t>(0x00975C3C);
    const float sy = g(0x009758BC);
    const float h = sy * g(0x0083EC08);
    const float sx = g(0x009758B8);
    const float w = sx * g(0x0083EC0C);
    const float zero = 0.0f;
    const float y = sy * zero;
    const float x = sx * zero;
    SetXmmFull(0, y);
    SetXmmFull(1, x);
    SetXmmFull(2, zero);
    ctx.eax = Call(title_global<uint32_t>(kDrawStretchPic),
                   {Bits(x), Bits(y), Bits(w), Bits(h), 0, 0, 0, 0x3F800000, material});
    StackDepth args(0x24);
    return Call(title_global<uint32_t>(0x0092852C), {0});
}

namespace {
// CG_DrawStatusLabel: the status label (config string 0x9606ec) drawn when it is set and not 0x832430 (stricmp
// 0x1f1443): its colour from config string 0x9606f0's number (atof) clamped to 0..1, red to yellow up to the double
// 0.5 (0x83ecb0), yellow to green above it (the scale 0x83eba8), drawn at 345, 217, scale 1/3, style 3 by the text
// draw pointer 0x928578; below it at 345, 235 in white with the alpha 0x83ed28, config string 0x9606f4's text through
// 0x27b9f0 (eax the text, the default 0x83521c). The colour is a local of the game's frame
uint32_t CG_DrawStatusLabel() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t cs = title_global<uint32_t>(0x009606EC);
    if (cs == 0) return cs;
    ctx.esp = entry - 0x18;  // sub esp 0x14, push esi
    auto done = [&](uint32_t eax) {
        ctx.esp = entry;
        return eax;
    };
    const uint32_t label = cs + 6;
    if (label == 0 || title_global<uint8_t>(label) == 0) return done(cs);
    uint32_t eax = Call(0x001F1443, {label, 0x00832430});
    if (eax == 0) return done(eax);
    const uint32_t value = title_global<uint32_t>(0x009606F0);
    const float number = Atof(value != 0 ? value + 6 : 0);
    const uint32_t f = entry - 0x14, color = entry - 0x10;
    title_global<float>(f) = number;
    const float one = g(0x0083EB20);
    title_global<float>(color + 0x0C) = one;
    title_global<float>(color + 0x08) = 0.0f;
    float v;
    if (double(number) > double(one)) {
        v = one;
        title_global<float>(f) = v;
    } else {
        v = number;
        if (0.0f > v) {
            v = 0.0f;
            title_global<float>(f) = v;
        }
    }
    if (double(title_global<float>(f)) > title_global<double>(0x0083ECB0)) {
        float r = one - v;
        r = r * g(0x0083EBA8);
        title_global<float>(color) = r;
        title_global<float>(color + 4) = one;
    } else {
        title_global<float>(color) = one;
        title_global<float>(color + 4) = v * g(0x0083EBA8);
    }
    const uint32_t draw = title_global<uint32_t>(0x00928578);
    Call(draw, {0x43AC8000, 0x43590000, 0, 0x3EAAAAAB, color, label, 0, 0, 3});
    const uint32_t name = title_global<uint32_t>(0x009606F4);
    const uint32_t text = CallRegs(0x0027B9F0, {{&X86Context::eax, name != 0 ? name + 6 : 0}, {&X86Context::esi, label}}, {0x0083521C});
    {
        StackDepth argument(4);  // the default stays on the stack
        title_global<float>(color) = g(0x0083EB20);
        title_global<float>(color + 4) = g(0x0083EB20);
        title_global<float>(color + 8) = g(0x0083EB20);
        title_global<float>(color + 0x0C) = g(0x0083ED28);
        eax = CallRegs(draw, {{&X86Context::esi, label}}, {0x43AC8000, 0x436B0000, 0, 0x3EAAAAAB, color, text, 0, 0, 3});
    }
    return done(eax);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002766A0) {
    decomp::CG_ScoresUp_f();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// "+scores" pressed: the scores shown, with the time, when the cvar 0x835390 is 0 or 0x93fcd8's +0x20 is set
static void CG_ScoresDown_f(X86Context& c) {
    Push(c, 0x0u);  // 0027AF70 push 0x00
    Push(c, 0x82E098u);  // 0027AF72 push 0x82E098
    Push(c, 0x835390u);  // 0027AF77 push 0x835390
    CallAt(c, 0x0029C2D0, 0x0027AF81);  // 0027AF7C call 0x0029C2D0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 0027AF81 movss xmm0, dword ptr [eax+0x1C]
    c.esp = c.esp + 0xCu;  // 0027AF86 add esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027AF90 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027AF94 jnp 0x0027AFA2
        c.eax = R32(0x93FCD8u);  // 0027AF96 mov eax, [0x0093FCD8]
        c.ecx = R32(c.eax + 0x20u);  // 0027AF9B mov ecx, [eax+0x20]
        if (c.ecx == 0) goto loc_0027AFC1;  // 0027AFA0 jz 0x0027AFC1
    }
    c.eax = R32(0x973A78u);  // 0027AFA2 mov eax, [0x00973A78]
    if (c.eax != 0) goto loc_0027AFC1;  // 0027AFA9 jnz 0x0027AFC1
    c.ecx = R32(0x97253Cu);  // 0027AFAB mov ecx, [0x0097253C]
    W32(0x973A78u, 0x1u);  // 0027AFB1 mov dword ptr [0x00973A78], 0x01
    W32(0x973A7Cu, c.ecx);  // 0027AFBB mov [0x00973A7C], ecx
loc_0027AFC1:
    return Ret(c);  // 0027AFC1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027AF70) { decomp::exact::CG_ScoresDown_f(ctx); }

namespace decomp::exact {
// "viewpos": the view origin (0x972bb0) and yaw (0x972bf4) printed as whole numbers
static void CG_Viewpos_f(X86Context& c) {
    c.eax = uint32_t(sse_cvtt(F(0x972BF4u)));  // 00279FB0 cvttss2si eax, [0x00972BF4]
    c.ecx = uint32_t(sse_cvtt(F(0x972BB8u)));  // 00279FB8 cvttss2si ecx, [0x00972BB8]
    c.edx = uint32_t(sse_cvtt(F(0x972BB4u)));  // 00279FC0 cvttss2si edx, [0x00972BB4]
    Push(c, c.eax);  // 00279FC8 push eax
    c.eax = uint32_t(sse_cvtt(F(0x972BB0u)));  // 00279FC9 cvttss2si eax, [0x00972BB0]
    Push(c, c.ecx);  // 00279FD1 push ecx
    Push(c, c.edx);  // 00279FD2 push edx
    Push(c, c.eax);  // 00279FD3 push eax
    Push(c, 0x839C0Cu);  // 00279FD4 push 0x839C0C
    CallAt(c, 0x00277660, 0x00279FDE);  // 00279FD9 call 0x00277660
    c.esp = c.esp + 0x14u;  // 00279FDE add esp, 0x14
    return Ret(c);  // 00279FE1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00279FB0) { decomp::exact::CG_Viewpos_f(ctx); }

// n in eax; the word in eax
DECOMP_FUNC(002794B0) {
    ctx.eax = decomp::CG_Argv(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_ParseConfigStringFloat11(X86Context& c) {
    c.eax = R32(0x9606E4u);  // 0027ABB0 mov eax, [0x009606E4]
    if (c.eax != 0) {  // 0027ABB7 jz 0x0027ABCC
        c.eax = c.eax + 0x6u;  // 0027ABB9 add eax, 0x06
        Push(c, c.eax);  // 0027ABBC push eax
        CallAt(c, 0x001EF056, 0x0027ABC2);  // 0027ABBD call 0x001EF056
        FstpF(c, 0x9730A4u);  // 0027ABC2 fstp [0x009730A4]
        c.esp = c.esp + 0x4u;  // 0027ABC8 add esp, 0x04
        return Ret(c);  // 0027ABCB ret
    }
    c.eax = 0u;  // 0027ABCC xor eax, eax
    Push(c, c.eax);  // 0027ABCE push eax
    CallAt(c, 0x001EF056, 0x0027ABD4);  // 0027ABCF call 0x001EF056
    FstpF(c, 0x9730A4u);  // 0027ABD4 fstp [0x009730A4]
    c.esp = c.esp + 0x4u;  // 0027ABDA add esp, 0x04
    return Ret(c);  // 0027ABDD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027ABB0) { decomp::exact::CG_ParseConfigStringFloat11(ctx); }

namespace decomp::exact {
static void CG_ParseConfigStringFloat9(X86Context& c) {
    Push(c, c.ecx);  // 0027AD70 push ecx
    c.eax = R32(0x9606DCu);  // 0027AD71 mov eax, [0x009606DC]
    if (c.eax != 0) {  // 0027AD78 jz 0x0027AD7F
        c.eax = c.eax + 0x6u;  // 0027AD7A add eax, 0x06
        goto loc_0027AD81;  // 0027AD7D jmp 0x0027AD81
    }
    c.eax = 0u;  // 0027AD7F xor eax, eax
loc_0027AD81:
    Push(c, c.eax);  // 0027AD81 push eax
    CallAt(c, 0x001EF056, 0x0027AD87);  // 0027AD82 call 0x001EF056
    FstpF(c, c.esp + 0x4u);  // 0027AD87 fstp [esp+0x04]
    c.eax = R32(c.esp + 0x4u);  // 0027AD8B mov eax, [esp+0x04]
    Push(c, c.eax);  // 0027AD8F push eax
    CallAt(c, R32(0x928520u), 0x0027AD96);  // 0027AD90 call [0x00928520]
    c.esp = c.esp + 0xCu;  // 0027AD96 add esp, 0x0C
    return Ret(c);  // 0027AD99 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027AD70) { decomp::exact::CG_ParseConfigStringFloat9(ctx); }

// the index in eax
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void CG_PrecacheConfigStringAsset(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_0027AD5B;  // 0027AD42 jl 0x0027AD5B
    if (int32_t(c.eax) >= int32_t(0x400u)) goto loc_0027AD5B;  // 0027AD49 jnl 0x0027AD5B
    c.eax = R32(c.eax * 4 + 0x9606B8u);  // 0027AD4B mov eax, [eax*4+0x9606B8]
    if (c.eax == 0) goto loc_0027AD5B;  // 0027AD54 jz 0x0027AD5B
    c.eax = c.eax + 0x6u;  // 0027AD56 add eax, 0x06
    goto loc_0027AD5D;  // 0027AD59 jmp 0x0027AD5D
loc_0027AD5B:
    c.eax = 0u;  // 0027AD5B xor eax, eax
loc_0027AD5D:
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0027AD60 jz 0x0027AD6E
        Push(c, 0x5u);  // 0027AD62 push 0x05
        Push(c, c.eax);  // 0027AD64 push eax
        CallAt(c, R32(0x9284F8u), 0x0027AD6B);  // 0027AD65 call [0x009284F8]
        c.esp = c.esp + 0x8u;  // 0027AD6B add esp, 0x08
    }
    return Ret(c);  // 0027AD6E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027AD40) { decomp::exact::CG_PrecacheConfigStringAsset(ctx); }

DECOMP_FUNC(0027B9A0) {
    decomp::CG_PrecacheConfigStringAssets();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279500) {
    decomp::CG_UpdateCvars();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_ParseServerinfo(X86Context& c) {
    c.eax = R32(0x9606B8u);  // 0027ADA0 mov eax, [0x009606B8]
    if (c.eax != 0) {  // 0027ADA7 jz 0x0027ADAE
        c.ecx = c.eax + 0x6u;  // 0027ADA9 lea ecx, [eax+0x06]
        goto loc_0027ADB0;  // 0027ADAC jmp 0x0027ADB0
    }
    c.ecx = 0u;  // 0027ADAE xor ecx, ecx
loc_0027ADB0:
    Push(c, c.esi);  // 0027ADB0 push esi
    Push(c, c.edi);  // 0027ADB1 push edi
    c.edi = 0x835230u;  // 0027ADB2 mov edi, 0x835230
    CallAt(c, 0x002B8F50, 0x0027ADBC);  // 0027ADB7 call 0x002B8F50
    Push(c, c.eax);  // 0027ADBC push eax
    Push(c, 0x835224u);  // 0027ADBD push 0x835224
    c.esi = 0x80u;  // 0027ADC2 mov esi, 0x80
    c.edi = 0x9758C4u;  // 0027ADC7 mov edi, 0x9758C4
    CallAt(c, 0x002A9460, 0x0027ADD1);  // 0027ADCC call 0x002A9460
    c.esp = c.esp + 0x8u;  // 0027ADD1 add esp, 0x08
    c.edi = Pop(c);  // 0027ADD4 pop edi
    c.esi = Pop(c);  // 0027ADD5 pop esi
    return Ret(c);  // 0027ADD6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027ADA0) { decomp::exact::CG_ParseServerinfo(ctx); }

// the number in eax
namespace decomp::exact {
static void CG_ParseInfoValueT(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x9606C4u);  // 0027AF30 mov eax, [0x009606C4]
    ua = c.eax;
    Push(c, c.esi);  // 0027AF37 push esi
    Push(c, c.edi);  // 0027AF38 push edi
    if (ua != 0) {  // 0027AF39 jz 0x0027AF40
        c.esi = c.eax + 0x6u;  // 0027AF3B lea esi, [eax+0x06]
        goto loc_0027AF42;  // 0027AF3E jmp 0x0027AF42
    }
    c.esi = 0u;  // 0027AF40 xor esi, esi
loc_0027AF42:
    c.edi = 0x838D2Cu;  // 0027AF42 mov edi, 0x838D2C
    c.ecx = c.esi;  // 0027AF47 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x0027AF4E);  // 0027AF49 call 0x002B8F50
    c.edi = 0x838D28u;  // 0027AF4E mov edi, 0x838D28
    c.ecx = c.esi;  // 0027AF53 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x0027AF5A);  // 0027AF55 call 0x002B8F50
    Push(c, c.eax);  // 0027AF5A push eax
    CallAt(c, 0x001EEB81, 0x0027AF60);  // 0027AF5B call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 0027AF60 add esp, 0x04
    c.edi = Pop(c);  // 0027AF63 pop edi
    c.esi = Pop(c);  // 0027AF64 pop esi
    return Ret(c);  // 0027AF65 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027AF30) { decomp::exact::CG_ParseInfoValueT(ctx); }

DECOMP_FUNC(0027ACB0) {
    decomp::CG_InitConsoleCommands();
    decomp::ReturnCdecl(ctx);
}

// whether the command was one of the client game's, in eax
DECOMP_FUNC(00279DD0) {
    ctx.eax = decomp::CG_ConsoleCommand();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279E50) {
    decomp::CG_Fade_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00286290) {
    decomp::CG_RegisterItems();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002774A0) {
    decomp::CG_InitServerCommandHashes();
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the context on the stack; the translated text in eax
DECOMP_FUNC(0027B9F0) {
    ctx.eax = decomp::CG_TranslateString(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028B6A0) {
    decomp::CG_RegisterGraphics();
    decomp::ReturnCdecl(ctx);
}

// the flag in eax
DECOMP_FUNC(0027CAD0) {
    decomp::CG_ClearState(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276B10) {
    decomp::CG_WriteSaveState();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_CopySaveState(X86Context& c) {
    c.eax = R32(0x95F4D4u);  // 00278CB0 mov eax, [0x0095F4D4]
    Push(c, c.esi);  // 00278CB5 push esi
    Push(c, c.edi);  // 00278CB6 push edi
    c.edi = 0x1u;  // 00278CB7 mov edi, 0x01
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00278D24;  // 00278CBE jl 0x00278D24
    c.esi = 0x9760F0u;  // 00278CC0 mov esi, 0x9760F0
loc_00278CC5:
    c.eax = R32(c.esi - 0x84u);  // 00278CC5 mov eax, [esi-0x84]
    if (c.eax == 0) goto loc_00278CD9;  // 00278CCD jz 0x00278CD9
    if (R32(c.eax) == 0x0u) goto loc_00278CD9;  // 00278CD2 jz 0x00278CD9
    W8(c.esi, uint8_t(0x1u));  // 00278CD4 mov byte ptr [esi], 0x01
    goto loc_00278CDC;  // 00278CD7 jmp 0x00278CDC
loc_00278CD9:
    W8(c.esi, uint8_t(0x0u));  // 00278CD9 mov byte ptr [esi], 0x00
loc_00278CDC:
    Push(c, 0x88u);  // 00278CDC push 0x88
    Push(c, 0x835354u);  // 00278CE1 push 0x835354
    Push(c, 0x83534Cu);  // 00278CE6 push 0x83534C
    Push(c, 0x1u);  // 00278CEB push 0x01
    CallAt(c, 0x00042C20, 0x00278CF2);  // 00278CED call 0x00042C20
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 00278CF2 mov cl, byte ptr [esi]
    Push(c, 0x88u);  // 00278CF4 push 0x88
    Push(c, 0x835354u);  // 00278CF9 push 0x835354
    Push(c, 0x83534Cu);  // 00278CFE push 0x83534C
    Push(c, 0x4u);  // 00278D03 push 0x04
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00278D05 mov byte ptr [eax], cl
    CallAt(c, 0x00042C20, 0x00278D0C);  // 00278D07 call 0x00042C20
    c.edx = R32(c.esi - 0x4u);  // 00278D0C mov edx, [esi-0x04]
    c.esp = c.esp + 0x20u;  // 00278D0F add esp, 0x20
    W32(c.eax, c.edx);  // 00278D12 mov [eax], edx
    c.eax = R32(0x95F4D4u);  // 00278D14 mov eax, [0x0095F4D4]
    c.edi = c.edi + 1u;  // 00278D19 inc edi
    c.esi = c.esi + 0xC4u;  // 00278D1A add esi, 0xC4
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_00278CC5;  // 00278D22 jle 0x00278CC5
loc_00278D24:
    Push(c, 0x88u);  // 00278D24 push 0x88
    Push(c, 0x835354u);  // 00278D29 push 0x835354
    Push(c, 0x83534Cu);  // 00278D2E push 0x83534C
    Push(c, 0x60u);  // 00278D33 push 0x60
    CallAt(c, 0x00042C20, 0x00278D3A);  // 00278D35 call 0x00042C20
    Push(c, 0x88u);  // 00278D3A push 0x88
    Push(c, 0x835354u);  // 00278D3F push 0x835354
    c.edi = c.eax;  // 00278D44 mov edi, eax
    Push(c, 0x83534Cu);  // 00278D46 push 0x83534C
    c.ecx = 0x18u;  // 00278D4B mov ecx, 0x18
    c.esi = 0x972F00u;  // 00278D50 mov esi, 0x972F00
    Push(c, 0x90u);  // 00278D55 push 0x90
    x86_rep_movs(c, kernel::g_base, 4);  // 00278D5A rep movsd
    CallAt(c, 0x00042C20, 0x00278D61);  // 00278D5C call 0x00042C20
    c.esp = c.esp + 0x20u;  // 00278D61 add esp, 0x20
    c.ecx = 0x24u;  // 00278D64 mov ecx, 0x24
    c.esi = 0x97300Cu;  // 00278D69 mov esi, 0x97300C
    c.edi = c.eax;  // 00278D6E mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00278D70 rep movsd
    c.edi = Pop(c);  // 00278D72 pop edi
    c.esi = Pop(c);  // 00278D73 pop esi
    return Ret(c);  // 00278D74 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00278CB0) { decomp::exact::CG_CopySaveState(ctx); }

// the index in eax
DECOMP_FUNC(002867A0) {
    decomp::CG_ConfigStringModified(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the command and its arguments on the stack; the result in eax
DECOMP_FUNC(0028B960) {
    ctx.eax = uint32_t(decomp::CG_vmMain(ctx));
    decomp::ReturnCdecl(ctx);
}

// the result in eax only when it jumps to another function in place of returning
DECOMP_FUNC(00287AB0) {
    if (const auto r = decomp::CG_ServerCommand()) ctx.eax = *r;
    decomp::ReturnCdecl(ctx);
}

// the snapshot in eax; the result in eax only when it jumps to another function in place of returning
DECOMP_FUNC(0027E2F0) {
    if (const auto r = decomp::CG_SetInitialSnapshot(ctx.eax)) ctx.eax = *r;
    decomp::ReturnCdecl(ctx);
}

// ecx start, eax duration, the alpha on the stack; cdecl
DECOMP_FUNC(002765B0) {
    decomp::CG_SetFade(ctx.ecx, ctx.eax, int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the material in eax, eight stack words; cdecl
DECOMP_FUNC(00234B50) {
    ctx.eax = decomp::CG_R_DrawStretchPic(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the material in eax; x, y, w, h; cdecl
DECOMP_FUNC(002779E0) {
    ctx.eax = decomp::CG_DrawPic(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                                 decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the material in eax, nine stack words; cdecl
DECOMP_FUNC(002757D0) {
    ctx.eax = decomp::CG_StretchPicRotate(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// edx start time, ecx total; the colour or 0 in eax
DECOMP_FUNC(00275E50) {
    ctx.eax = decomp::CG_FadeColor(ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the text in eax; x, y, alpha; cdecl
DECOMP_FUNC(00275F40) {
    ctx.eax = decomp::CG_DrawWhiteString(ctx.eax, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2), 5,
                                         0x41000000, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00275FF0) {
    ctx.eax = decomp::CG_DrawWhiteString(ctx.eax, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2), 4,
                                         0x41800000, 3);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002764C0) {
    decomp::CG_UpdateWhiteFlashColor();
    decomp::ReturnCdecl(ctx);
}

// the same code again
DECOMP_FUNC(00276530) {
    decomp::CG_UpdateWhiteFlashColor();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277C50) {
    decomp::CG_DrawShellShockBlur();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_ShellShockFile_f(X86Context& c) {
    c.eax = R32(0x934248u);  // 0027D730 mov eax, [0x00934248]
    c.esp = c.esp - 0x80u;  // 0027D735 sub esp, 0x80
    if (c.eax != 0x2u) {  // 0027D73E jz 0x0027D754
        Push(c, 0x839BB8u);  // 0027D740 push 0x839BB8
        CallAt(c, 0x00277660, 0x0027D74A);  // 0027D745 call 0x00277660
        c.esp = c.esp + 0x4u;  // 0027D74A add esp, 0x04
        c.esp = c.esp + 0x80u;  // 0027D74D add esp, 0x80
        return Ret(c);  // 0027D753 ret
    }
    c.eax = R32(0x92DF94u);  // 0027D754 mov eax, [0x0092DF94]
    Push(c, 0x7Fu);  // 0027D759 push 0x7F
    Push(c, c.eax);  // 0027D75B push eax
    c.ecx = c.esp + 0x8u;  // 0027D75C lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0027D760 push ecx
    CallAt(c, 0x001EED80, 0x0027D766);  // 0027D761 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0027D766 add esp, 0x0C
    c.eax = c.esp;  // 0027D769 lea eax, [esp]
    W8(c.esp + 0x7Fu, uint8_t(0x0u));  // 0027D76C mov byte ptr [esp+0x7F], 0x00
    CallAt(c, 0x0027C8F0, 0x0027D776);  // 0027D771 call 0x0027C8F0
    c.esp = c.esp + 0x80u;  // 0027D776 add esp, 0x80
    return Ret(c);  // 0027D77C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027D730) { decomp::exact::CG_ShellShockFile_f(ctx); }

namespace decomp::exact {
// CG_ShellShockLoad_f / CG_ShellShockSave_f: with one argument (0x934248 == 2), its text (0x92df94; at most 127
// characters, in the frame) to CG_ShellShock_LoadParams (0x27c8f0, eax) or CG_ShellShock_SaveParams (0x27c990,
// stack); else the usage line (0x839bb8 / 0x839b94) printed. eax as they leave it
static void CG_ShellShockFile_f_0027D6D0(X86Context& c) {
    c.eax = R32(0x934248u);  // 0027D6D0 mov eax, [0x00934248]
    c.esp = c.esp - 0x80u;  // 0027D6D5 sub esp, 0x80
    if (c.eax != 0x2u) {  // 0027D6DE jz 0x0027D6F4
        Push(c, 0x839B94u);  // 0027D6E0 push 0x839B94
        CallAt(c, 0x00277660, 0x0027D6EA);  // 0027D6E5 call 0x00277660
        c.esp = c.esp + 0x4u;  // 0027D6EA add esp, 0x04
        c.esp = c.esp + 0x80u;  // 0027D6ED add esp, 0x80
        return Ret(c);  // 0027D6F3 ret
    }
    c.eax = R32(0x92DF94u);  // 0027D6F4 mov eax, [0x0092DF94]
    Push(c, 0x7Fu);  // 0027D6F9 push 0x7F
    Push(c, c.eax);  // 0027D6FB push eax
    c.ecx = c.esp + 0x8u;  // 0027D6FC lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0027D700 push ecx
    CallAt(c, 0x001EED80, 0x0027D706);  // 0027D701 call 0x001EED80
    c.edx = c.esp + 0xCu;  // 0027D706 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0027D70A push edx
    W8(c.esp + 0x8Fu, uint8_t(0x0u));  // 0027D70B mov byte ptr [esp+0x8F], 0x00
    CallAt(c, 0x0027C990, 0x0027D718);  // 0027D713 call 0x0027C990
    c.esp = c.esp + 0x10u;  // 0027D718 add esp, 0x10
    c.esp = c.esp + 0x80u;  // 0027D71B add esp, 0x80
    return Ret(c);  // 0027D721 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027D6D0) { decomp::exact::CG_ShellShockFile_f_0027D6D0(ctx); }

DECOMP_FUNC(00281F30) {
    ctx.eax = decomp::CG_DrawObjectives();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002780A0) {
    ctx.eax = decomp::CG_DrawDamageBlend();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h, fraction; cdecl
namespace decomp::exact {
// CG_DrawProgressBar (x, y, w, h, fraction): the frame (colour 0x83eb24 x3, alpha 0x83066c) over the box, then the
// bar (white, the same alpha) inset by 0x83eba8 at the top left and 0x83100c at the far sides, its width times the
// fraction; both through 0x277bd0 (the colour in eax). eax as the second leaves it
static void CG_DrawProgressBar(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0027ABE0 sub esp, 0x20
    c.eax = R32(c.esp + 0x30u);  // 0027ABE3 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 0027ABE7 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x83EB20u));  // 0027ABEB movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x28u);  // 0027ABF3 mov edx, [esp+0x28]
    LoadSS(c, 1, R32(0x83066Cu));  // 0027ABF7 movss xmm1, dword ptr [0x0083066C]
    Push(c, c.eax);  // 0027ABFF push eax
    c.eax = R32(c.esp + 0x28u);  // 0027AC00 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0027AC04 push ecx
    Push(c, c.edx);  // 0027AC05 push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027AC06 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0027AC0C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027AC12 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0027AC18 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.eax);  // 0027AC20 push eax
    c.eax = c.esp + 0x10u;  // 0027AC21 lea eax, [esp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0027AC25 movss [esp+0x2C], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027AC2B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027AC31 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027AC37 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0027AC3D movss [esp+0x1C], xmm1
    CallAt(c, 0x00277BD0, 0x0027AC48);  // 0027AC43 call 0x00277BD0
    LoadSS(c, 0, R32(0x83100Cu));  // 0027AC48 movss xmm0, dword ptr [0x0083100C]
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0027AC50 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027AC56 subss xmm1, xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027AC5A movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0027AC60 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027AC66 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x44u);  // 0027AC6A mulss xmm1, [esp+0x44]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0027AC70 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0027AC78 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0027AC7E movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0027AC84 addss xmm1, xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0027AC88 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0027AC8E movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0027AC94 addss xmm1, xmm0
    c.eax = c.esp + 0x20u;  // 0027AC98 lea eax, [esp+0x20]
    W32(c.esp, c.xmm[1].u[0]);  // 0027AC9C movss [esp], xmm1
    CallAt(c, 0x00277BD0, 0x0027ACA6);  // 0027ACA1 call 0x00277BD0
    c.esp = c.esp + 0x30u;  // 0027ACA6 add esp, 0x30
    return Ret(c);  // 0027ACA9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027ABE0) { decomp::exact::CG_DrawProgressBar(ctx); }

// eax style, ecx colour, edx keep scale, xmm1 size, five stack words; cdecl
DECOMP_FUNC(00276060) {
    ctx.eax = decomp::CG_DrawTextScaled(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// CG_ShellShock_f ([name] duration): with a name (3 words, 0x92df98) its parameters loaded first (CG_ShellShock_
// LoadParams, 0x27c8f0; nothing more when that fails); with 2 or 3 words: the duration (atof of 0x92df94, x 0x83eb9c)
// through 0x2770f0 (esi 0x975b44), the start time 0x973a70 and the length (the duration + 0x83eb24, _ftol) 0x973a74;
// else the usage line 0x839bdc. eax as the game leaves it
static void CG_ShellShock_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 0027D780 mov eax, [0x00934248]
    c.esp = c.esp - 0x104u;  // 0027D785 sub esp, 0x104
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 0027D78B sub eax, 0x02
    if (ua != ub) {  // 0027D78E jz 0x0027D7D4
        c.eax = c.eax - 1u;  // 0027D790 dec eax
        if (c.eax != 0) {  // 0027D791 jz 0x0027D7A7
            Push(c, 0x839BDCu);  // 0027D793 push 0x839BDC
            CallAt(c, 0x00277660, 0x0027D79D);  // 0027D798 call 0x00277660
            c.esp = c.esp + 0x4u;  // 0027D79D add esp, 0x04
            c.esp = c.esp + 0x104u;  // 0027D7A0 add esp, 0x104
            return Ret(c);  // 0027D7A6 ret
        }
        c.eax = R32(0x92DF98u);  // 0027D7A7 mov eax, [0x0092DF98]
        Push(c, 0xFFu);  // 0027D7AC push 0xFF
        Push(c, c.eax);  // 0027D7B1 push eax
        c.ecx = c.esp + 0xCu;  // 0027D7B2 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0027D7B6 push ecx
        CallAt(c, 0x001EED80, 0x0027D7BC);  // 0027D7B7 call 0x001EED80
        c.esp = c.esp + 0xCu;  // 0027D7BC add esp, 0x0C
        c.eax = c.esp + 0x4u;  // 0027D7BF lea eax, [esp+0x04]
        W8(c.esp + 0x103u, uint8_t(0x0u));  // 0027D7C3 mov byte ptr [esp+0x103], 0x00
        CallAt(c, 0x0027C8F0, 0x0027D7D0);  // 0027D7CB call 0x0027C8F0
        if (c.eax == 0) goto loc_0027D842;  // 0027D7D2 jz 0x0027D842
    }
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 0027D7DB mov eax, 0x82DFEB
    if (ua > ub) {  // 0027D7E0 jbe 0x0027D7E7
        c.eax = R32(0x92DF94u);  // 0027D7E2 mov eax, [0x0092DF94]
    }
    Push(c, c.esi);  // 0027D7E7 push esi
    Push(c, 0xFFu);  // 0027D7E8 push 0xFF
    Push(c, c.eax);  // 0027D7ED push eax
    c.edx = c.esp + 0x10u;  // 0027D7EE lea edx, [esp+0x10]
    Push(c, c.edx);  // 0027D7F2 push edx
    CallAt(c, 0x001EED80, 0x0027D7F8);  // 0027D7F3 call 0x001EED80
    c.eax = c.esp + 0x14u;  // 0027D7F8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0027D7FC push eax
    W8(c.esp + 0x117u, uint8_t(0x0u));  // 0027D7FD mov byte ptr [esp+0x117], 0x00
    CallAt(c, 0x001EF056, 0x0027D80A);  // 0027D805 call 0x001EF056
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027D80A fmul [0x0083EB9C]
    c.esp = c.esp + 0x10u;  // 0027D810 add esp, 0x10
    c.esi = 0x975B44u;  // 0027D813 mov esi, 0x975B44
    FstpF(c, c.esp + 0x4u);  // 0027D818 fstp [esp+0x04]
    CallAt(c, 0x002770F0, 0x0027D821);  // 0027D81C call 0x002770F0
    x87_push(c, double(F(c.esp + 0x4u)));  // 0027D821 fld [esp+0x04]
    c.ecx = R32(0x97253Cu);  // 0027D825 mov ecx, [0x0097253C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0027D82B fadd [0x0083EB24]
    W32(0x973A70u, c.ecx);  // 0027D831 mov [0x00973A70], ecx
    CallAt(c, 0x001F0BF4, 0x0027D83C);  // 0027D837 call 0x001F0BF4
    W32(0x973A74u, c.eax);  // 0027D83C mov [0x00973A74], eax
    c.esi = Pop(c);  // 0027D841 pop esi
loc_0027D842:
    c.esp = c.esp + 0x104u;  // 0027D842 add esp, 0x104
    return Ret(c);  // 0027D848 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027D780) { decomp::exact::CG_ShellShock_f(ctx); }

DECOMP_FUNC(00278150) {
    ctx.eax = decomp::CG_DrawFlashFade();
    decomp::ReturnCdecl(ctx);
}

// esi the corners, xmm0 the angle; x, y, material, word; cdecl
namespace decomp::exact {
// CG_DrawRotatedQuadPic (esi: four corners, x y pairs; xmm0: the angle in degrees; x, y, the material and a word on
// the stack): the corners turned by the angle (x 0x83ed00 x 0x83ecfc, sine and cosine from 0x110f0), scaled to the
// screen (0x9758b8, 0x9758bc) and moved to x, y, then drawn by the renderer's quad (0x92853c)
static void CG_DrawRotatedQuadPic(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 0027CDC0 sub esp, 0x28
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED00u);  // 0027CDC3 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECFCu);  // 0027CDCB mulss xmm0, [0x0083ECFC]
    Push(c, c.ecx);  // 0027CDD3 push ecx
    c.ecx = c.esp + 0x4u;  // 0027CDD4 lea ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 0027CDD8 lea eax, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 0027CDDC movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0027CDE6);  // 0027CDE1 call 0x000110F0
    LoadSS(c, 4, R32(0x9758B8u));  // 0027CDE6 movss xmm4, dword ptr [0x009758B8]
    LoadSS(c, 5, R32(0x9758BCu));  // 0027CDEE movss xmm5, dword ptr [0x009758BC]
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 0027CDF6 movss xmm3, dword ptr [esp+0x08]
    LoadSS(c, 6, R32(c.esp + 0x4u));  // 0027CDFC movss xmm6, dword ptr [esp+0x04]
    c.xmm[1] = c.xmm[4];  // 0027CE02 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027CE05 mulss xmm1, xmm3
    c.xmm[2] = c.xmm[5];  // 0027CE09 movaps xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0027CE0C mulss xmm2, xmm3
    c.xmm[0] = c.xmm[4];  // 0027CE10 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 0027CE13 mulss xmm0, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x30u);  // 0027CE17 mulss xmm4, [esp+0x30]
    c.xmm[3] = c.xmm[5];  // 0027CE1D movaps xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[6].f[0];  // 0027CE20 mulss xmm3, xmm6
    LoadSS(c, 6, R32(c.esi));  // 0027CE24 movss xmm6, dword ptr [esi]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0027CE28 mulss xmm6, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x34u);  // 0027CE2C mulss xmm5, [esp+0x34]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[4].f[0];  // 0027CE32 addss xmm6, xmm4
    c.xmm[7] = c.xmm[1];  // 0027CE36 movaps xmm7, xmm1
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esi + 0x4u);  // 0027CE39 mulss xmm7, [esi+0x04]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0027CE3E subss xmm6, xmm7
    W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 0027CE42 movss [esp+0x0C], xmm6
    LoadSS(c, 6, R32(c.esi));  // 0027CE48 movss xmm6, dword ptr [esi]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 0027CE4C mulss xmm6, xmm2
    c.eax = R32(c.esp + 0x3Cu);  // 0027CE50 mov eax, [esp+0x3C]
    c.xmm[7] = c.xmm[3];  // 0027CE54 movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esi + 0x4u);  // 0027CE57 mulss xmm7, [esi+0x04]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 0027CE5C addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esi + 0xCu));  // 0027CE60 movss xmm7, dword ptr [esi+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 0027CE65 addss xmm6, xmm5
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 0027CE69 movss [esp+0x10], xmm6
    LoadSS(c, 6, R32(c.esi + 0x8u));  // 0027CE6F movss xmm6, dword ptr [esi+0x08]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0027CE74 mulss xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[4].f[0];  // 0027CE78 addss xmm6, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 0027CE7C mulss xmm7, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0027CE80 subss xmm6, xmm7
    LoadSS(c, 7, R32(c.esi + 0x8u));  // 0027CE84 movss xmm7, dword ptr [esi+0x08]
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 0027CE89 movss [esp+0x14], xmm6
    LoadSS(c, 6, R32(c.esi + 0xCu));  // 0027CE8F movss xmm6, dword ptr [esi+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0027CE94 mulss xmm6, xmm3
    c.ecx = R32(c.esp + 0x38u);  // 0027CE98 mov ecx, [esp+0x38]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[2].f[0];  // 0027CE9C mulss xmm7, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 0027CEA0 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esi + 0x14u));  // 0027CEA4 movss xmm7, dword ptr [esi+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 0027CEA9 addss xmm6, xmm5
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 0027CEAD movss [esp+0x18], xmm6
    LoadSS(c, 6, R32(c.esi + 0x10u));  // 0027CEB3 movss xmm6, dword ptr [esi+0x10]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0027CEB8 mulss xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[4].f[0];  // 0027CEBC addss xmm6, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 0027CEC0 mulss xmm7, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0027CEC4 subss xmm6, xmm7
    LoadSS(c, 7, R32(c.esi + 0x10u));  // 0027CEC8 movss xmm7, dword ptr [esi+0x10]
    W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 0027CECD movss [esp+0x1C], xmm6
    LoadSS(c, 6, R32(c.esi + 0x14u));  // 0027CED3 movss xmm6, dword ptr [esi+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0027CED8 mulss xmm6, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[2].f[0];  // 0027CEDC mulss xmm7, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 0027CEE0 addss xmm6, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 0027CEE4 addss xmm6, xmm5
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 0027CEE8 movss [esp+0x20], xmm6
    LoadSS(c, 6, R32(c.esi + 0x18u));  // 0027CEEE movss xmm6, dword ptr [esi+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0027CEF3 mulss xmm6, xmm0
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 0027CEF7 movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0027CEFC mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x18u));  // 0027CF00 movss xmm1, dword ptr [esi+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[4].f[0];  // 0027CF05 addss xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 0027CF09 subss xmm6, xmm0
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 0027CF0D movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0027CF12 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0027CF16 mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0027CF1A addss xmm0, xmm1
    Push(c, c.eax);  // 0027CF1E push eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 0027CF1F addss xmm0, xmm5
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 0027CF23 movss [esp+0x28], xmm6
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027CF29 movss [esp+0x2C], xmm0
    Push(c, c.ecx);  // 0027CF2F push ecx
    c.edx = c.esp + 0x14u;  // 0027CF30 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0027CF34 push edx
    CallAt(c, R32(0x92853Cu), 0x0027CF3B);  // 0027CF35 call [0x0092853C]
    c.esp = c.esp + 0x38u;  // 0027CF3B add esp, 0x38
    return Ret(c);  // 0027CF3E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027CDC0) { decomp::exact::CG_DrawRotatedQuadPic(ctx); }

DECOMP_FUNC(0027D180) {
    ctx.eax = decomp::CG_DrawStatusLabel();
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_misc.cpp ----
// Small client game pieces, decompiled: the view direction icon drawn on the screen, a HUD element's material drawn
// and a controller rumble stopped.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kSetColor = 0x0092852C;        // the renderer's SetColor (a function pointer)
}  // namespace

// CG_DrawViewDirIcon: while the HUD flags (0x97257C) have 0x1000000 and not 0x2000000, the view direction icon
// (shader 0x975C48) drawn at the view direction's screen position (CG_ProjectViewDirToScreen 0x27FF20) scaled by
// 0x9725D8 and the icon's size (0x9758B8 by 0x9758BC, times 0x83EC84), placed from the screen's centre (0x972B98,
// 0x972B9C less the size, by 0x83EB24) and its corner (0x972B90, 0x972B94)
void CG_DrawViewDirIcon() {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const float scale = g(0x009725D8);
    if (!(flags & 0x1000000) || (flags & 0x2000000)) return;
    GuestArray<float, 2> pos({0.0f, 0.0f});  // y, x
    CallRegs(0x0027FF20, {{&X86Context::esi, pos.addr()}, {&X86Context::edi, pos.addr() + 4}}, {});
    const float size_x = g(0x009758B8), size_y = g(0x009758BC);
    float x = at<float>(pos.addr(), 4) * scale;
    x = x * size_x;
    float y = at<float>(pos.addr(), 0) * scale;
    y = y * size_y;
    const float w = size_x * g(0x0083EC84);
    const float h = size_y * g(0x0083EC84);
    Call(title_global<uint32_t>(kSetColor), {0});
    const float half = g(0x0083EB24);
    float sy = float(title_global<int32_t>(0x00972B9C)) - h;
    sy = sy * half;
    sy = sy + float(title_global<int32_t>(0x00972B94));
    sy = sy + y;
    float sx = float(title_global<int32_t>(0x00972B98)) - w;
    sx = sx * half;
    sx = sx + float(title_global<int32_t>(0x00972B90));
    sx = sx + x;
    Call(title_global<uint32_t>(kDrawStretchPic), {Bits(sx), Bits(sy), Bits(w), Bits(h), 0, 0, 0x3F800000,
                                                   0x3F800000, title_global<uint32_t>(0x00975C48)});
}

// a HUD element's size from its start (+0x3c or +0x40) to its end (+0x30 or +0x34) over the scale time (+0x48 ms
// from +0x44); a size of 0 is the draw info's default (+0x28)
float ElemSize(uint32_t elem, uint32_t draw, uint32_t to_field, uint32_t from_field, int32_t now) {
    const int32_t to_i = at<int32_t>(elem, to_field);
    const float to = to_i != 0 ? float(to_i) : at<float>(draw, 0x28);
    const int32_t duration = at<int32_t>(elem, 0x48);
    const int32_t t = Wrap(uint32_t(now) - at<uint32_t>(elem, 0x44));
    if (duration <= 0 || t >= duration) return to;
    const int32_t from_i = at<int32_t>(elem, from_field);
    const float from = from_i != 0 ? float(from_i) : at<float>(draw, 0x28);
    float f = g(0x0083EB20) / float(duration);
    f = f * float(t);
    f = f * (to - from);
    return f + from;
}

// CG_DrawHudElemMaterial: a HUD element's material (+0x38) drawn, unless hidden by 0x93FCD8 or without one: its
// width and height scaled in over time (ElemSize), x from the draw info's left (+4) and width (+0xc) by the
// alignment (+0x18: 0 left, 1 centre, 2 right, else 0; the game places by the height), its colour (+0x30);
// rotated (0x27CF40, the angle +0x78 in xmm0) unless the angle is exactly 0x83EAFC (0x2779E0, the material in eax)
void CG_DrawHudElemMaterial(uint32_t elem, uint32_t draw) {
    if (at<uint32_t>(title_global<uint32_t>(0x0093FCD8), 0x20) != 0 || at<uint32_t>(elem, 0x38) == 0) return;
    const int32_t now = title_global<int32_t>(0x0097253C);
    const float width = ElemSize(elem, draw, 0x30, 0x3C, now);
    const float height = ElemSize(elem, draw, 0x34, 0x40, now);
    float x;
    switch (at<int32_t>(elem, 0x18)) {
    case 0: x = at<float>(draw, 4); break;
    case 1: x = (at<float>(draw, 0xC) - height) * g(0x0083EB24); x = x + at<float>(draw, 4); break;
    case 2: x = at<float>(draw, 0xC) + at<float>(draw, 4); x = x - height; break;
    default: x = 0.0f; break;
    }
    Call(title_global<uint32_t>(kSetColor), {draw + 0x30});
    const float angle = at<float>(elem, 0x78);
    if (angle == g(0x0083EAFC)) {
        CallEax(0x002779E0, at<uint32_t>(elem, 0x38), {at<uint32_t>(draw, 0), Bits(x), Bits(width), Bits(height)});
    } else {
        t_ctx->xmm[0].u[0] = Bits(angle);
        Call(0x0027CF40, {at<uint32_t>(draw, 0), Bits(x), Bits(width), Bits(height), at<uint32_t>(elem, 0x38)});
    }
    Call(title_global<uint32_t>(kSetColor), {0});
}

// Rumble_Stop: in each of the rumble's two lists (+8 and +0x18: the first node, the list's own end node at +4, the
// count before), the first node of that id (+8) unlinked and counted out, its alias (+0x28) released (0x11D640) and
// the node freed to the pool 0x95F5C8 (0x44910); a node whose next is 0 is the end and is not looked at
void Rumble_Stop(uint32_t rumble, uint32_t id) {
    for (uint32_t list = rumble + 8; list != rumble + 0x28; list += 0x10) {
        uint32_t node = at<uint32_t>(list, 0);
        uint32_t next = node != 0 ? at<uint32_t>(node, 0) : 0;
        if (node == list + 4 || next == 0) continue;
        while (at<uint32_t>(node, 8) != id) {
            node = next;
            next = at<uint32_t>(next, 0);
            if (next == 0) break;
        }
        if (next == 0) continue;
        at<uint32_t>(at<uint32_t>(node, 0), 4) = at<uint32_t>(node, 4);
        at<uint32_t>(at<uint32_t>(node, 4), 0) = at<uint32_t>(node, 0);
        at<uint32_t>(node, 0) = 0;
        at<uint32_t>(node, 4) = 0;
        at<uint32_t>(list, -4u)--;
        CallReg(&X86Context::ecx, node + 0x28, 0x0011D640, {});
        CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F5C8), 0x00044910, {node});
    }
}
}  // namespace

DECOMP_FUNC(002824F0) {
    decomp::CG_DrawViewDirIcon();
    decomp::ReturnCdecl(ctx);
}

// the element in esi, the draw info in ebx
DECOMP_FUNC(0027F040) {
    decomp::CG_DrawHudElemMaterial(ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the rumble in eax, the id on the stack (ret 4); eax 0 after
DECOMP_FUNC(00298CA0) {
    decomp::Rumble_Stop(ctx.eax, decomp::Arg(ctx, 0));
    ctx.eax = 0;
    ctx.esp += 4 + 4;
}

// ---- from cg_setup.cpp ----
// The client game's leftovers, decompiled: the ammo HUD set up from its panel, the bomber map drawn, the effects
// restarted, and the client game shut down.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

}  // namespace
}  // namespace

namespace decomp::exact {
// CG_FxRestart_f: the effect pool set up again, the effects cleared, the particle system reset and the effects'
// lights freed; eax the last call's
static void CG_FxRestart_f(X86Context& c) {
    CallAt(c, 0x0023B800, 0x0027AD25);  // 0027AD20 call 0x0023B800
    CallAt(c, 0x0023B6D0, 0x0027AD2A);  // 0027AD25 call 0x0023B6D0
    CallAt(c, 0x00094170, 0x0027AD2F);  // 0027AD2A call 0x00094170
    return Jump(c, 0x00236AA0);  // 0027AD2F jmp 0x00236AA0
}
}  // namespace decomp::exact
DECOMP_FUNC(0027AD20) { decomp::exact::CG_FxRestart_f(ctx); }

namespace decomp::exact {
static void CG_Shutdown(X86Context& c) {
    Push(c, 0x0u);  // 0027CC30 push 0x00
    CallAt(c, 0x000C5390, 0x0027CC37);  // 0027CC32 call 0x000C5390
    c.esp = c.esp + 0x4u;  // 0027CC37 add esp, 0x04
    CallAt(c, 0x0027C290, 0x0027CC3F);  // 0027CC3A call 0x0027C290
    if (R32(0x95F5A0u) == 0x2u) {  // 0027CC46 jnz 0x0027CC6A
        c.eax = R32(0x95F59Cu);  // 0027CC48 mov eax, [0x0095F59C]
        Push(c, c.eax);  // 0027CC4D push eax
        CallAt(c, 0x000428D0, 0x0027CC53);  // 0027CC4E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0027CC53 add esp, 0x04
        W32(0x95F59Cu, 0x0u);  // 0027CC56 mov dword ptr [0x0095F59C], 0x00
        W32(0x95F5A0u, 0x0u);  // 0027CC60 mov dword ptr [0x0095F5A0], 0x00
    }
    c.ecx = 0x9099A8u;  // 0027CC6A mov ecx, 0x9099A8
    return Jump(c, 0x00095300);  // 0027CC6F jmp 0x00095300
}
}  // namespace decomp::exact
DECOMP_FUNC(0027CC30) { decomp::exact::CG_Shutdown(ctx); }

// ---- from cg_small5.cpp ----
// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_ClearSceneCallback (002758A0): the scene callback 2 cleared and the two blend values (0x973A5C, 0x973A60)
// zeroed
void CG_ClearSceneCallback(X86Context& c) {
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x2u);
    CallAt(c, 0x0005E5C0, 0x002758AB);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0xCu;
    W32(0x973A5Cu, c.xmm[0].u[0]);
    W32(0x973A60u, c.xmm[0].u[0]);
    return Ret(c);
}

// CubicInterpolate (002758D0): the cubic interpolation of xmm1..xmm4 by xmm5 (in: XMM1, XMM2, XMM3, XMM4, XMM5)
void CubicInterpolate(X86Context& c) {
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    c.xmm[0] = c.xmm[4];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    return Ret(c);
}

// CG_ResetHudIndexes (00275950): 0x972AF4 and 0x972AEC set to -1 and 0x972C40 to 1 (in: EAX)
void CG_ResetHudIndexes(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;
    W32(0x972AF4u, c.eax);
    W32(0x972AECu, c.eax);
    W32(0x972C40u, 0x1u);
    return Ret(c);
}

// CG_SetTime (00275A00): the client time (0x97253C) and its copy (0x972540) set to eax (in: EAX)
void CG_SetTime(X86Context& c) {
    W32(0x97253Cu, c.eax);
    W32(0x972540u, c.eax);
    return Ret(c);
}

// CG_HudAlignX (00275B10): the x position of a HUD element by its alignment (+0x18): left, centre (half the width
// less the argument) or right (in: EAX, ECX)
void CG_HudAlignX(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.eax + 0x18u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax != 0) {
                c.xmm[0] = X86Xmm{};
                return Ret(c);
            }
            LoadSS(c, 0, R32(c.ecx + 0xCu));
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);
            return Ret(c);
        }
        LoadSS(c, 0, R32(c.ecx + 0xCu));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    return Ret(c);
}

// CG_HudLerpY (00275C00): the element's y lerped over its move time (+0x54, +0x58) from +0x50 to +8, then aligned by
// +0x18 against the height (edi+0xC) (in: EAX, EDI)
void CG_HudLerpY(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x58u);
    ua = c.edx;
    Push(c, c.ebx);
    if (int32_t(ua) <= 0) goto loc_00275C44;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x54u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00275C44;
    c.ebx = R32(c.eax + 0x8u);
    LoadSS(c, 2, R32(0x83EB20u));
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x50u);
    c.ebx = c.ebx - c.esi;
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.ecx));
    c.xmm[1].f[0] = float(int32_t(c.edx));
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];
    c.xmm[0].f[0] = float(int32_t(c.ebx));
    c.xmm[1].f[0] = float(int32_t(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.esi = Pop(c);
    goto loc_00275C49;
loc_00275C44:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x8u)));
loc_00275C49:
    c.eax = R32(c.eax + 0x18u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    c.ebx = Pop(c);
    if (ua == ub) goto loc_00275C6F;
    c.eax = c.eax - 1u;
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) goto loc_00275C6F;
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xCu);
        return Ret(c);
    }
    LoadSS(c, 1, R32(c.edi + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_00275C6F:
    return Ret(c);
}

// CG_HudLerpX (00275C70): the element's x lerped over its move time from +0x4C to +4, then aligned by +0x14 against
// the width (edi+8) (in: EAX, EDI)
void CG_HudLerpX(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x58u);
    ua = c.edx;
    Push(c, c.ebx);
    if (int32_t(ua) <= 0) goto loc_00275CB4;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x54u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00275CB4;
    c.ebx = R32(c.eax + 0x4u);
    LoadSS(c, 2, R32(0x83EB20u));
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x4Cu);
    c.ebx = c.ebx - c.esi;
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.ecx));
    c.xmm[1].f[0] = float(int32_t(c.edx));
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];
    c.xmm[0].f[0] = float(int32_t(c.ebx));
    c.xmm[1].f[0] = float(int32_t(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.esi = Pop(c);
    goto loc_00275CB9;
loc_00275CB4:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x4u)));
loc_00275CB9:
    c.eax = R32(c.eax + 0x14u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    c.ebx = Pop(c);
    if (ua == ub) goto loc_00275CDF;
    c.eax = c.eax - 1u;
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) goto loc_00275CDF;
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
        return Ret(c);
    }
    LoadSS(c, 1, R32(c.edi + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_00275CDF:
    return Ret(c);
}

// CG_HudWidthOrDefault (00275CE0): eax as a float, or the argument's +0x28 when 0 (in: EAX)
void CG_HudWidthOrDefault(X86Context& c) {
    if (c.eax != 0) {
        c.xmm[0].f[0] = float(int32_t(c.eax));
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0x28u));
    return Ret(c);
}

// CG_UpdateFrameInterpolation (00275DB0): the interpolation fraction (0x972530) of the time between the two
// snapshots, 0 when they match, never below 0
void CG_UpdateFrameInterpolation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x971AA8u);
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(0x971AACu);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;
    if (ua == ub) {
        c.xmm[0] = X86Xmm{};
        W32(0x972530u, c.xmm[0].u[0]);
        return Ret(c);
    }
    c.edx = R32(0x97253Cu);
    c.edx = c.edx - c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(0x972530u, c.xmm[0].u[0]);
    if (fa > fb) {
        W32(0x972530u, c.xmm[1].u[0]);
    }
    return Ret(c);
}

// CG_ScaleXY (00276130): the x (ecx) and y (eax) scaled by the screen scales 0x9758B8 and 0x9758BC (in: ECX, EAX)
void CG_ScaleXY(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ScaleRect (00276160): x, y, width and height (esi, edx, ecx, eax) scaled by the screen scales (in: ESI, EDX,
// ECX, EAX)
void CG_ScaleRect(X86Context& c) {
    LoadSS(c, 0, R32(c.esi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758B8u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);
    W32(c.eax, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_GetViewOrigin (00276F40): the view origin (0x972BB0) copied to eax (in: EAX)
void CG_GetViewOrigin(X86Context& c) {
    LoadSS(c, 0, R32(0x972BB0u));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972BB4u));
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972BB8u));
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_ResetBlur (002770C0): the blur scale (0x973A58) 1.0 and the two blur values cleared
void CG_ResetBlur(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    W32(0x973A58u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(0x961778u, c.xmm[0].u[0]);
    W32(0x96177Cu, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_FreeLocalEntity_cg_small5 (00277690): the local entity (esi) unlinked from the active list and put on the free list
// (0x94C9D8); an error when not active (in: ESI)
void CG_FreeLocalEntity_cg_small5(X86Context& c) {
    if (R32(c.esi) == 0x0u) {
        Push(c, 0x839910u);
        CallAt(c, 0x00277630, 0x0027769F);
        c.esp = c.esp + 0x4u;
    }
    c.ecx = R32(c.esi + 0x4u);
    c.eax = R32(c.esi);
    W32(c.eax + 0x4u, c.ecx);
    c.edx = R32(c.esi + 0x4u);
    c.eax = R32(c.esi);
    c.ecx = R32(0x94C9D8u);
    W32(c.edx, c.eax);
    W32(c.esi + 0x4u, c.ecx);
    W32(0x94C9D8u, c.esi);
    return Ret(c);
}

// CG_HudLerpHeight (00277790): the element's height (+0x34, the default +0x28 for 0) lerped from +0x40 over its
// scale time (+0x44, +0x48) (in: EAX, ESI)
void CG_HudLerpHeight(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x34u);
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    if (ua == 0) {
        LoadSS(c, 1, R32(c.esi + 0x28u));
    }
    c.edx = R32(c.eax + 0x48u);
    if (int32_t(c.edx) <= 0) goto loc_002777E9;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x44u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_002777E9;
    c.eax = R32(c.eax + 0x40u);
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));
    if (ua == 0) {
        LoadSS(c, 2, R32(c.esi + 0x28u));
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[3].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[3].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
loc_002777E9:
    c.xmm[0] = c.xmm[1];
    return Ret(c);
}

// CG_HudLerpWidth (002777F0): the element's width (+0x30, the default +0x28 for 0) lerped from +0x3C over its scale
// time (in: EAX, ESI)
void CG_HudLerpWidth(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x30u);
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    if (ua == 0) {
        LoadSS(c, 1, R32(c.esi + 0x28u));
    }
    c.edx = R32(c.eax + 0x48u);
    if (int32_t(c.edx) <= 0) goto loc_00277849;
    c.ecx = R32(0x97253Cu);
    c.ecx = c.ecx - R32(c.eax + 0x44u);
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00277849;
    c.eax = R32(c.eax + 0x3Cu);
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));
    if (ua == 0) {
        LoadSS(c, 2, R32(c.esi + 0x28u));
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[3].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[3].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
loc_00277849:
    c.xmm[0] = c.xmm[1];
    return Ret(c);
}

// CG_ApplyBobOffset (00278AB0): the bob offsets (0x972C24, 0x972C28) taken from y and added to z of the vector at
// eax (in: EAX)
void CG_ApplyBobOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972C24u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x972C28u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// CG_AddRefEntity (002795B0): the entity's refEntity (+0x3C) added to the scene (in: EAX)
void CG_AddRefEntity(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, 0xFFFFFFFFu);
    c.esi = c.esi + 0x3Cu;
    CallAt(c, 0x00238820, 0x002795BD);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
}

// CG_CopyLerpOrigin (002798E0): the origin (+0x140) copied to +0x60 (in: EAX)
void CG_CopyLerpOrigin(X86Context& c) {
    c.ecx = R32(c.eax + 0x140u);
    W32(c.eax + 0x60u, c.ecx);
    c.edx = R32(c.eax + 0x144u);
    W32(c.eax + 0x64u, c.edx);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.eax + 0x68u, c.ecx);
    return Ret(c);
}

// CG_ResetShellShock (0027C890): the shell shock sound stopped, the blur reset, the scene callback cleared and
// 0x961770 zeroed
void CG_ResetShellShock(X86Context& c) {
    CallAt(c, 0x0027B860, 0x0027C895);
    LoadSS(c, 0, R32(0x83EB20u));
    Push(c, 0x0u);
    W32(0x973A58u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    Push(c, 0x0u);
    Push(c, 0x2u);
    W32(0x961778u, c.xmm[0].u[0]);
    W32(0x96177Cu, c.xmm[0].u[0]);
    CallAt(c, 0x0005E5C0, 0x0027C8C3);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0xCu;
    W32(0x973A5Cu, c.xmm[0].u[0]);
    W32(0x973A60u, c.xmm[0].u[0]);
    W32(0x961770u, 0x0u);
    return Ret(c);
}

// CG_TranslateCgame (0027CCD0): CG_TranslateString of "cgame"
void CG_TranslateCgame(X86Context& c) {
    Push(c, 0x83521Cu);
    CallAt(c, 0x0027B9F0, 0x0027CCDA);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// CG_CenterPrintInt (00282CF0): CG_CenterPrint with the argument as a float, ecx and 0
void CG_CenterPrintInt(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.ecx);
    c.eax = 0u;
    CallAt(c, 0x002800A0, 0x00282D05);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

}  // namespace
}  // namespace
namespace decomp::exact {
// CG_IsFlag14Set (00275030): bit 20 of 0x972610
static void CG_IsFlag14Set(X86Context& c) {
    c.eax = R32(0x972610u);  // 00275030 mov eax, [0x00972610]
    c.eax = c.eax >> 20u;  // 00275035 shr eax, 0x14
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 00275038 and al, 0x01
    return Ret(c);  // 0027503A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00275030) { decomp::exact::CG_IsFlag14Set(ctx); }
namespace decomp::exact {
// CG_AddViewOffset (00275740): the view offset (0x972FCC) added to the vector at eax (in: EAX)
static void CG_AddViewOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));  // 00275740 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FCCu);  // 00275744 addss xmm0, [0x00972FCC]
    W32(c.eax, c.xmm[0].u[0]);  // 0027574C movss [eax], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00275750 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FD0u);  // 00275755 addss xmm0, [0x00972FD0]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0027575D movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00275762 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972FD4u);  // 00275767 addss xmm0, [0x00972FD4]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0027576F movss [eax+0x08], xmm0
    return Ret(c);  // 00275774 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00275740) { decomp::exact::CG_AddViewOffset(ctx); }
DECOMP_FUNC(002758A0) { decomp::CG_ClearSceneCallback(ctx); }
DECOMP_FUNC(002758D0) { decomp::CubicInterpolate(ctx); }
DECOMP_FUNC(00275950) { decomp::CG_ResetHudIndexes(ctx); }
DECOMP_FUNC(00275A00) { decomp::CG_SetTime(ctx); }
DECOMP_FUNC(00275B10) { decomp::CG_HudAlignX(ctx); }
DECOMP_FUNC(00275C00) { decomp::CG_HudLerpY(ctx); }
DECOMP_FUNC(00275C70) { decomp::CG_HudLerpX(ctx); }
DECOMP_FUNC(00275CE0) { decomp::CG_HudWidthOrDefault(ctx); }
DECOMP_FUNC(00275DB0) { decomp::CG_UpdateFrameInterpolation(ctx); }
DECOMP_FUNC(00276130) { decomp::CG_ScaleXY(ctx); }
DECOMP_FUNC(00276160) { decomp::CG_ScaleRect(ctx); }
DECOMP_FUNC(00276F40) { decomp::CG_GetViewOrigin(ctx); }
DECOMP_FUNC(002770C0) { decomp::CG_ResetBlur(ctx); }
DECOMP_FUNC(00277690) { decomp::CG_FreeLocalEntity_cg_small5(ctx); }
DECOMP_FUNC(00277790) { decomp::CG_HudLerpHeight(ctx); }
DECOMP_FUNC(002777F0) { decomp::CG_HudLerpWidth(ctx); }
DECOMP_FUNC(00278AB0) { decomp::CG_ApplyBobOffset(ctx); }
DECOMP_FUNC(002795B0) { decomp::CG_AddRefEntity(ctx); }
DECOMP_FUNC(002798E0) { decomp::CG_CopyLerpOrigin(ctx); }
DECOMP_FUNC(0027C890) { decomp::CG_ResetShellShock(ctx); }
DECOMP_FUNC(0027CCD0) { decomp::CG_TranslateCgame(ctx); }
DECOMP_FUNC(00282CF0) { decomp::CG_CenterPrintInt(ctx); }
namespace decomp::exact {
// CG_EntityEvent10 (0028A310): for an entity of type 10 (first byte), 0x288DF0 with dl 0; others nothing (in: EAX)
static void CG_EntityEvent10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0028A310 push edi
    c.edi = c.eax;  // 0028A311 mov edi, eax
    c.eax = uint32_t(R8(c.edi));  // 0028A313 movzx eax, byte ptr [edi]
    ua = c.eax; ub = 0xAu;
    c.eax = c.eax - 0xAu;  // 0028A316 sub eax, 0x0A
    if (ua != ub) {  // 0028A319 jz 0x0028A31E
        c.eax = c.eax - 1u;  // 0028A31B dec eax
        c.edi = Pop(c);  // 0028A31C pop edi
        return Ret(c);  // 0028A31D ret
    }
    SetLow8(c.edx, 0u);  // 0028A31E xor dl, dl
    CallAt(c, 0x00288DF0, 0x0028A325);  // 0028A320 call 0x00288DF0
    c.edi = Pop(c);  // 0028A325 pop edi
    return Ret(c);  // 0028A326 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A310) { decomp::exact::CG_EntityEvent10(ctx); }
namespace decomp::exact {
// CG_AddPacketEntity (0028A330): for an entity type below 0x11: its lerp positions calculated, then on into
// CG_AddCEntity (in: ESI)
static void CG_AddPacketEntity(X86Context& c) {
    if (uint32_t(R8(c.esi)) < 0x11u) {  // 0028A333 jnb 0x0028A345
        Push(c, c.esi);  // 0028A335 push esi
        CallAt(c, 0x002821E0, 0x0028A33B);  // 0028A336 call 0x002821E0
        c.esp = c.esp + 0x4u;  // 0028A33B add esp, 0x04
        c.eax = c.esi;  // 0028A33E mov eax, esi
        return Jump(c, 0x0028A250);  // 0028A340 jmp 0x0028A250
    }
    return Ret(c);  // 0028A345 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A330) { decomp::exact::CG_AddPacketEntity(ctx); }
namespace decomp::exact {
// CG_BulletTracer (0028A350): CG_BulletTracerAndWhizBy with the argument, ecx, eax and the client number 0x8DA6E0
static void CG_BulletTracer(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0028A350 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0028A354 push eax
    c.eax = R32(0x8DA6E0u);  // 0028A355 mov eax, [0x008DA6E0]
    Push(c, c.ecx);  // 0028A35A push ecx
    Push(c, c.edx);  // 0028A35B push edx
    CallAt(c, 0x00289270, 0x0028A361);  // 0028A35C call 0x00289270
    c.esp = c.esp + 0xCu;  // 0028A361 add esp, 0x0C
    return Ret(c);  // 0028A364 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A350) { decomp::exact::CG_BulletTracer(ctx); }
namespace decomp::exact {
// CG_ForceCheckEvents (0028A980): +0x418 set to 1, then CG_CheckEvents (in: EAX)
static void CG_ForceCheckEvents(X86Context& c) {
    Push(c, c.esi);  // 0028A980 push esi
    c.esi = c.eax;  // 0028A981 mov esi, eax
    W32(c.esi + 0x418u, 0x1u);  // 0028A983 mov dword ptr [esi+0x418], 0x01
    CallAt(c, 0x0028A510, 0x0028A992);  // 0028A98D call 0x0028A510
    c.esi = Pop(c);  // 0028A992 pop esi
    return Ret(c);  // 0028A993 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A980) { decomp::exact::CG_ForceCheckEvents(ctx); }
namespace decomp::exact {
// CG_TransitionPlayerState (0028A9A0): damage feedback when the damage count (+0x28) changed and is set (+0x2C,
// +0x30, +0x34), the ammo check, then the playerstate events (in: ESI, EAX)
static void CG_TransitionPlayerState(X86Context& c) {
    c.ecx = R32(c.esi + 0x28u);  // 0028A9A0 mov ecx, [esi+0x28]
    Push(c, c.edi);  // 0028A9A3 push edi
    c.edi = c.eax;  // 0028A9A4 mov edi, eax
    c.eax = R32(c.edi + 0x28u);  // 0028A9A6 mov eax, [edi+0x28]
    if (c.eax == c.ecx) goto loc_0028A9C3;  // 0028A9AB jz 0x0028A9C3
    c.eax = R32(c.edi + 0x34u);  // 0028A9AD mov eax, [edi+0x34]
    if (c.eax == 0) goto loc_0028A9C3;  // 0028A9B2 jz 0x0028A9C3
    c.ecx = R32(c.edi + 0x30u);  // 0028A9B4 mov ecx, [edi+0x30]
    Push(c, c.eax);  // 0028A9B7 push eax
    c.eax = R32(c.edi + 0x2Cu);  // 0028A9B8 mov eax, [edi+0x2C]
    CallAt(c, 0x0027EB80, 0x0028A9C0);  // 0028A9BB call 0x0027EB80
    c.esp = c.esp + 0x4u;  // 0028A9C0 add esp, 0x04
loc_0028A9C3:
    CallAt(c, 0x002793F0, 0x0028A9C8);  // 0028A9C3 call 0x002793F0
    c.edx = R32(c.esp + 0xCu);  // 0028A9C8 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0028A9CC mov eax, [esp+0x08]
    c.ecx = c.esi;  // 0028A9D0 mov ecx, esi
    CallAt(c, 0x0028A440, 0x0028A9D7);  // 0028A9D2 call 0x0028A440
    c.edi = Pop(c);  // 0028A9D7 pop edi
    return Ret(c);  // 0028A9D8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A9A0) { decomp::exact::CG_TransitionPlayerState(ctx); }
namespace decomp::exact {
// Copy16From0C (0028BD70): the 16 bytes at ecx+0xC copied to eax (in: ECX, EAX)
static void Copy16From0C(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0028BD70 add ecx, 0x0C
    Push(c, c.esi);  // 0028BD73 push esi
    c.esi = R32(c.ecx);  // 0028BD74 mov esi, [ecx]
    c.edx = c.eax;  // 0028BD76 mov edx, eax
    W32(c.edx, c.esi);  // 0028BD78 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0028BD7A mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0028BD7D mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 0028BD80 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 0028BD83 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 0028BD86 mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0028BD89 mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 0028BD8C pop esi
    return Ret(c);  // 0028BD8D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BD70) { decomp::exact::Copy16From0C(ctx); }
namespace decomp::exact {
// MemContext_Register (0028BF40): the object's vtable (eax) set to 0x838220's and the object added to the list of up
// to 20 at 0x9719FC (in: EAX)
static void MemContext_Register(X86Context& c) {
    W32(c.eax, 0x838220u);  // 0028BF40 mov dword ptr [eax], 0x838220
    c.ecx = R32(0x9719F8u);  // 0028BF46 mov ecx, [0x009719F8]
    if (int32_t(c.ecx) < int32_t(0x14u)) {  // 0028BF4F jnl 0x0028BF5E
        W32(c.ecx * 4 + 0x9719FCu, c.eax);  // 0028BF51 mov [ecx*4+0x9719FC], eax
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0028BF58 inc [0x009719F8]
    }
    return Ret(c);  // 0028BF5E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BF40) { decomp::exact::MemContext_Register(ctx); }

// ---- from cg_view.cpp ----
// The client game's view: camera shakes, shell shock, the view's place and angles. Adapted from cg_view.cpp of
// SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his.
// Each function was checked against the game's own code; where his version adds a feature of his engine, this one
// keeps the game's behaviour.
namespace decomp {
namespace {
constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kSinCos = 0x000110F0;       // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kAngleVectors = 0x002A2AF0;  // AngleVectors(angles, forward, edi right, esi up)

// the same for a value on the x87 stack (at the game's precision), the answer as the game's code has it there
double CrtSqrtX87(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(kCrtSqrt, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// a sound handle's object (the sound table 0x00962860: 0x200 slots of {object, serial}); 0 when it is not live
uint32_t SoundObject(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x200 || (handle >> 12) != title_global<uint32_t>(0x00962864 + slot * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + slot * 8);
}

// atan(x) for x from 0 to 1 as the game's inlined atan2 takes it: a series below 0.5, else from asin of
// sqrt((1 - x) / 2), through the C library's square root; quarter: whether to take it from pi/2
float AtanSeries(float x, bool quarter) {
    if (g(0x0083EB24) > x) {
        const float x2 = x * x;
        const float x3 = x2 * x;
        const float t0 = x3 * g(0x0083EE9C);
        const float x5 = x3 * x2;
        const float t1 = x5 * g(0x0083EE98);
        const float x7 = x5 * x2;
        const float t2 = x7 * g(0x0083EE94);
        float r = t1 + t2;
        r = t0 + r;
        r = r + x;
        return quarter ? g(0x0083ED0C) - r : r;
    }
    float h = float(X87(X87(double(g(0x0083EB20)) - double(x)) * double(g(0x0083EB24))));
    h = std::fabs(h);
    const float z = float(CrtSqrtX87(double(h)));
    const float z2 = z * z;
    const float z3 = z2 * z;
    const float twice = z * g(0x0083EBA8);
    const float t0 = z3 * g(0x0083EE90);
    const float z5 = z3 * z2;
    const float t1 = z5 * g(0x0083ED2C);
    const float z7 = z5 * z2;
    float r = z7 * g(0x0083EE8C);
    r = r - t1;
    r = r - t0;
    r = r - twice;
    r = r + g(0x0083EE88);
    return quarter ? g(0x0083ED0C) - r : r;
}

// atan2(y, x) in the game's inlined series with the C library's square roots (CG_OffsetViewForward,
// CG_OffsetThirdPersonView): 0 when |x| + |y| is 0
float Atan2Crt(float y, float x) {
    const float across = std::fabs(x);
    const float up = std::fabs(y);
    if (title_global<double>(0x0083ED20) == X87(double(across) + double(up))) return 0.0f;
    const double xx = X87(double(x) * double(x));
    const double yy = X87(double(y) * double(y));
    const float r = float(CrtSqrtX87(X87(xx + yy)));
    const float inverse = float(X87(double(g(0x0083EB20)) / double(r)));
    float angle;
    if (up > across)
        angle = AtanSeries(inverse * across, true);
    else
        angle = AtanSeries(inverse * up, false);
    if (0.0f > x) angle = g(0x0083ED00) - angle;
    if (0.0f > y) angle = 0.0f - angle;
    return angle;
}
}  // namespace
void CG_OffsetThirdPersonView();;

// the bob's size: the stance's bob scale (stand, crouch or prone cvar) times the speed, at most cap
float BobAmplitude(float speed, float cap) {
    const int32_t stance = title_global<int32_t>(0x009725F8);
    float scale;
    if (stance == title_global<int32_t>(0x00972970))
        scale = g(0x0094AA90);
    else if (stance == title_global<int32_t>(0x00972974))
        scale = g(0x00947E80);
    else
        scale = g(0x0094A6A0);
    const float amplitude = scale * speed;
    return amplitude > cap ? cap : amplitude;
}

// the view bob's up and down at this point of the bob cycle (x87, as the game returns it)
double CG_BobCycleLateral(float cycle, float speed, float cap) {
    const float amplitude = BobAmplitude(speed, cap);
    double v = X87(double(cycle) * double(g(0x0083100C)));
    v = X87(v + double(g(0x0083ED0C)));
    v = std::sin(v);
    v = X87(v * double(g(0x0083ECA0)));
    const double w = std::sin(X87(double(cycle) + double(cycle)));
    v = X87(v + w);
    v = X87(v * double(amplitude));
    return X87(v * double(g(0x0083EB58)));
}
double CG_BobCycleVertical(float cycle, float speed, float cap);

// the gun's bob angles (0x00972fcc, fd0, fd4) at this point of the bob cycle: the lateral bob negated, the pitch the
// cycle's sine times the stance's bob amplitude, negated, the roll only on the cycle's downward half; all damped
// toward the player's 0x644 by 0x009725d8 when that is set
void CG_CalcWeaponBob() {
    const float cap = g(0x0094BA58);
    double c = X87(double(g(0x0094BC98)) * double(g(0x0083ED00)));
    c = X87(c + double(g(0x00973A80)));
    float cycle = float(X87(c + double(g(0x0083EDAC))));
    const float speed = float(X87(double(g(0x0094B308)) * double(g(0x00973A84))));
    title_global<float>(0x00972FCC) = float(X87(CG_BobCycleLateral(cycle, speed, cap) * double(g(0x0083EB34))));
    float pitch_scale = BobAmplitude(speed, cap);
    const double pitch = std::sin(double(cycle));
    cycle = cycle - g(0x0083EE4C);
    const float roll_speed = g(0x0094A450) * speed;
    title_global<float>(0x00972FD0) = float(X87(X87(pitch * double(pitch_scale)) * double(g(0x0083EB34))));
    const float roll_scale = BobAmplitude(roll_speed, cap);
    const double sine = std::sin(double(cycle));
    const float sine_f = float(sine);
    float roll = 0.0f;
    if (double(g(0x0083EAFC)) > X87(sine * double(roll_scale))) roll = sine_f * roll_scale;
    title_global<float>(0x00972FD4) = roll;
    const float damp = g(0x009725D8);
    if (!(damp == 0.0f)) {
        const float one = g(0x0083EB20);
        float f = one - at<float>(title_global<uint32_t>(0x00972ACC), 0x644);
        f = f * damp;
        f = one - f;
        title_global<float>(0x00972FCC) = title_global<float>(0x00972FCC) * f;
        title_global<float>(0x00972FD0) = title_global<float>(0x00972FD0) * f;
        title_global<float>(0x00972FD4) = roll * f;
    }
}
void CG_StepOffset();
void CG_StopShellShockSound();

// the shell shock's sounds (ebx params): the looping sound 0x00973a68 started when its volume is not 0 and faded out
// with the effect's end, the second one 0x00973a6c set up once and played when the effect has run out
void CG_UpdateShellShockSound(uint32_t params, int32_t elapsed, int32_t duration) {
    if (!at<uint32_t>(params, 0x14)) {
        CG_StopShellShockSound();
        return;
    }
    const int32_t fade_in = at<int32_t>(params, 0x1C);
    const int32_t left = Wrap(uint32_t(at<int32_t>(params, 0x5C)) - uint32_t(elapsed) + uint32_t(fade_in) +
                              uint32_t(duration));
    float frac = g(0x0083EB20);
    bool divide = true;
    float num = 0.0f, den = 0.0f;
    if (left < fade_in) {
        num = float(left);
        den = float(fade_in);
    } else if (elapsed < at<int32_t>(params, 0x18)) {
        num = float(elapsed);
        den = float(at<int32_t>(params, 0x18));
    } else {
        divide = false;
    }
    if (divide) {
        frac = num / den;
        if (0.0f > frac) frac = 0.0f;
    }
    // (the game blends ten values from params+0x34 by frac into its frame here and never reads them)
    const int32_t fade_out = at<int32_t>(params, 0x60);
    const int32_t remaining = Wrap(uint32_t(at<int32_t>(params, 0x64)) - uint32_t(elapsed) + uint32_t(fade_out) +
                                   uint32_t(duration));
    if (remaining > 0) {
        float out = frac;  // as the game has it: with no fade out time the blend above stands in for it
        if (fade_out != 0) {
            const float part = float(remaining) / float(fade_out);
            out = g(0x0083EB20) - part;
            if (0.0f > out) out = 0.0f;
        }
        const float volume = g(0x0083EB20) - out;
        const uint32_t loop = title_global<uint32_t>(0x00973A68);
        uint32_t sound = loop ? SoundObject(loop) : 0;
        bool set_volume = sound != 0;
        if (!set_volume && volume != 0.0f) {
            GuestArray<uint32_t, 4> first({title_global<uint32_t>(0x0082E110), title_global<uint32_t>(0x0082E114),
                                           title_global<uint32_t>(0x0082E118), title_global<uint32_t>(0x0082E11C)});
            GuestArray<uint32_t, 4> second({title_global<uint32_t>(0x0082E290), title_global<uint32_t>(0x0082E294),
                                            title_global<uint32_t>(0x0082E298), title_global<uint32_t>(0x0082E29C)});
            GuestArray<uint32_t, 1> handle({0});
            const uint32_t alias = Call(0x000C5810, {0x00838B0C});
            uint32_t started = 0;
            if (alias != 0xFFFFFFFFu) {
                const uint32_t m1 = Bits(-1.0f);
                CallRegs(0x002C30A0, {{&X86Context::eax, alias}, {&X86Context::ecx, title_global<uint32_t>(0x0095F4C4)},
                                      {&X86Context::esi, 0}, {&X86Context::edi, title_global<uint32_t>(0x0095F4C4)}},
                         {handle.addr(), 0, 1, 0, second.addr(), first.addr(), m1, m1, m1, m1});
                started = at<uint32_t>(handle.addr(), 0);
            }
            title_global<uint32_t>(0x00973A68) = started;
            sound = SoundObject(started);
            set_volume = sound != 0;
        }
        if (set_volume) {
            const uint32_t voice = at<uint32_t>(sound, 0);
            if (voice != 0xFFFFFFFFu) {
                const float level = at<float>(sound, 0x1C) * volume;
                Call(0x000C44F0, {voice, 0, Bits(level)});
                at<float>(sound, 0x10) = volume;
            }
        }
        if (!title_global<uint32_t>(0x00973A6C)) {
            GuestArray<uint32_t, 1> handle({0});
            const uint32_t result = CallEax(0x00025F70, title_global<uint32_t>(0x0095F4C4),
                                            {handle.addr(), 0x00838B00, 0, 1});
            title_global<uint32_t>(0x00973A6C) = at<uint32_t>(result, 0);
        }
    }
    const uint32_t after = title_global<uint32_t>(0x00973A6C);
    const int32_t end = Wrap(uint32_t(at<int32_t>(params, 0x64)) - uint32_t(elapsed) +
                             title_global<uint32_t>(0x0097253C) + uint32_t(duration));
    if (title_global<int32_t>(0x0097253C) < end) {
        if (title_global<uint32_t>(0x00973A54)) title_global<uint32_t>(0x00973A54) = 0;
        return;
    }
    if (uint32_t(end) == title_global<uint32_t>(0x00973A54)) return;
    title_global<uint32_t>(0x00973A54) = uint32_t(end);
    if (!after) return;
    const uint32_t sound = SoundObject(after);
    if (sound && at<uint32_t>(sound, 0) != 0xFFFFFFFFu) Call(0x000C3FF0, {at<uint32_t>(sound, 0)});
}
void CG_OffsetThirdPersonView();
}  // namespace

// the cycle and speed on the stack, the cap in xmm1; the answer on the x87 stack
DECOMP_FUNC(00276D50) {
    x87_push(ctx, decomp::CG_BobCycleLateral(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.xmm[1].f[0]));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276D00) {
    x87_push(ctx, decomp::CG_BobCycleVertical(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.xmm[1].f[0]));
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_StepOffset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x97253Cu);  // 00278E50 mov ecx, [0x0097253C]
    c.edx = R32(0x972AECu);  // 00278E56 mov edx, [0x00972AEC]
    c.eax = c.ecx;  // 00278E5C mov eax, ecx
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 00278E5E sub eax, edx
    if (int32_t(ua - ub) < 0) {  // 00278E60 jns 0x00278E68
        W32(0x972AECu, c.ecx);  // 00278E62 mov [0x00972AEC], ecx
    }
    if (int32_t(c.eax) < int32_t(0x64u)) {  // 00278E6B jnl 0x00278E9C
        LoadSS(c, 1, R32(0x972BB8u));  // 00278E6D movss xmm1, dword ptr [0x00972BB8]
        c.ecx = 0x64u;  // 00278E75 mov ecx, 0x64
        c.ecx = c.ecx - c.eax;  // 00278E7A sub ecx, eax
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00278E7C cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x972AE8u);  // 00278E80 mulss xmm0, [0x00972AE8]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);  // 00278E88 mulss xmm0, [0x0083EB94]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00278E90 subss xmm1, xmm0
        W32(0x972BB8u, c.xmm[1].u[0]);  // 00278E94 movss [0x00972BB8], xmm1
    }
    return Ret(c);  // 00278E9C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00278E50) { decomp::exact::CG_StepOffset(ctx); }

namespace decomp::exact {
static void CG_UpdateShellShockSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0027C5C0 push ebp
    c.ebp = c.esp;  // 0027C5C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027C5C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 0027C5C6 sub esp, 0x58
    c.eax = R32(c.ebx + 0x14u);  // 0027C5C9 mov eax, [ebx+0x14]
    ua = c.eax;
    Push(c, c.esi);  // 0027C5CE push esi
    Push(c, c.edi);  // 0027C5CF push edi
    if (ua == 0) {  // 0027C5D0 jnz 0x0027C5DD
        CallAt(c, 0x0027B860, 0x0027C5D7);  // 0027C5D2 call 0x0027B860
        c.edi = Pop(c);  // 0027C5D7 pop edi
        c.esi = Pop(c);  // 0027C5D8 pop esi
        c.esp = c.ebp;  // 0027C5D9 mov esp, ebp
        c.ebp = Pop(c);  // 0027C5DB pop ebp
        return Ret(c);  // 0027C5DC ret
    }
    c.eax = R32(c.ebx + 0x5Cu);  // 0027C5DD mov eax, [ebx+0x5C]
    c.edi = R32(c.ebp + 0x8u);  // 0027C5E0 mov edi, [ebp+0x08]
    c.ecx = R32(c.ebx + 0x1Cu);  // 0027C5E3 mov ecx, [ebx+0x1C]
    c.edx = R32(c.ebp + 0xCu);  // 0027C5E6 mov edx, [ebp+0x0C]
    LoadSS(c, 1, R32(0x83EB20u));  // 0027C5E9 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[2] = X86Xmm{};  // 0027C5F1 xorps xmm2, xmm2
    c.eax = c.eax - c.edi;  // 0027C5F4 sub eax, edi
    c.eax = c.eax + c.ecx;  // 0027C5F6 add eax, ecx
    c.eax = c.eax + c.edx;  // 0027C5F8 add eax, edx
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0027C72B;  // 0027C5FC jnl 0x0027C72B
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027C602 cvtsi2ss xmm0, eax
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 0027C606 cvtsi2ss xmm3, ecx
loc_0027C60A:
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 0027C60A divss xmm0, xmm3
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0027C616;  // 0027C611 jbe 0x0027C616
    c.xmm[0] = c.xmm[2];  // 0027C613 movaps xmm0, xmm2
loc_0027C616:
    c.eax = 0u;  // 0027C616 xor eax, eax
    c.ecx = c.ebx + 0x34u;  // 0027C618 lea ecx, [ebx+0x34]
    goto loc_0027C620;  // 0027C61B jmp 0x0027C620
loc_0027C620:
    LoadSS(c, 3, R32(c.ecx));  // 0027C620 movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0027C624 subss xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0027C628 mulss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 0027C62C addss xmm3, xmm1
    W32(c.esp + c.eax * 4 + 0x38u, c.xmm[3].u[0]);  // 0027C630 movss [esp+eax*4+0x38], xmm3
    c.eax = c.eax + 1u;  // 0027C636 inc eax
    c.ecx = c.ecx + 0x4u;  // 0027C637 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0xAu)) goto loc_0027C620;  // 0027C63D jl 0x0027C620
    c.eax = R32(c.ebx + 0x64u);  // 0027C63F mov eax, [ebx+0x64]
    c.ecx = R32(c.ebx + 0x60u);  // 0027C642 mov ecx, [ebx+0x60]
    c.eax = c.eax - c.edi;  // 0027C645 sub eax, edi
    c.eax = c.eax + c.ecx;  // 0027C647 add eax, ecx
    c.eax = c.eax + c.edx;  // 0027C649 add eax, edx
    if (int32_t(c.eax) <= 0) goto loc_0027C80B;  // 0027C64D jle 0x0027C80B
    if (c.ecx == 0) goto loc_0027C672;  // 0027C655 jz 0x0027C672
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027C657 cvtsi2ss xmm0, ecx
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 0027C65B cvtsi2ss xmm3, eax
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 0027C65F divss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 0027C663 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027C666 subss xmm0, xmm3
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0027C672;  // 0027C66D jbe 0x0027C672
    c.xmm[0] = c.xmm[2];  // 0027C66F movaps xmm0, xmm2
loc_0027C672:
    c.ecx = R32(0x973A68u);  // 0027C672 mov ecx, [0x00973A68]
    ua = c.ecx;
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027C67A subss xmm1, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0027C67E movss [esp+0x08], xmm1
    if (ua == 0) goto loc_0027C6B3;  // 0027C684 jz 0x0027C6B3
    c.eax = c.ecx;  // 0027C686 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C688 and eax, 0xFFF
    c.esi = 0u;  // 0027C68D xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0027C6AB;  // 0027C694 jnl 0x0027C6AB
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0027C696 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0027C69D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027C6AB;  // 0027C6A2 jnz 0x0027C6AB
    c.esi = R32(c.eax * 8 + 0x962860u);  // 0027C6A4 mov esi, [eax*8+0x962860]
loc_0027C6AB:
    if (c.esi != 0) goto loc_0027C7B2;  // 0027C6AD jnz 0x0027C7B2
loc_0027C6B3:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0027C6B6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027C7DE;  // 0027C6BA jnp 0x0027C7DE
    c.eax = R32(0x82E110u);  // 0027C6C0 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0027C6C5 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0027C6CB mov edx, [0x0082E118]
    c.edi = R32(0x95F4C4u);  // 0027C6D1 mov edi, [0x0095F4C4]
    W32(c.esp + 0x10u, c.eax);  // 0027C6D7 mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 0027C6DB mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 0027C6E0 mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 0027C6E4 mov ecx, [0x0082E290]
    W32(c.esp + 0x18u, c.edx);  // 0027C6EA mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0027C6EE mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0027C6F4 mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0027C6F8 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0027C6FD mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0027C701 mov ecx, [0x0082E29C]
    Push(c, 0x838B0Cu);  // 0027C707 push 0x838B0C
    W32(c.esp + 0x28u, c.edx);  // 0027C70C mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0027C710 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0027C714 mov [esp+0x30], ecx
    c.esi = 0u;  // 0027C718 xor esi, esi
    CallAt(c, 0x000C5810, 0x0027C71F);  // 0027C71A call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0027C71F add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_0027C747;  // 0027C725 jnz 0x0027C747
    c.ecx = 0u;  // 0027C727 xor ecx, ecx
    goto loc_0027C77A;  // 0027C729 jmp 0x0027C77A
loc_0027C72B:
    c.eax = R32(c.ebx + 0x18u);  // 0027C72B mov eax, [ebx+0x18]
    if (int32_t(c.edi) < int32_t(c.eax)) {  // 0027C730 jnl 0x0027C73F
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 0027C732 cvtsi2ss xmm0, edi
        c.xmm[3].f[0] = float(int32_t(c.eax));  // 0027C736 cvtsi2ss xmm3, eax
        goto loc_0027C60A;  // 0027C73A jmp 0x0027C60A
    }
    c.xmm[0] = c.xmm[1];  // 0027C73F movaps xmm0, xmm1
    goto loc_0027C616;  // 0027C742 jmp 0x0027C616
loc_0027C747:
    Push(c, 0xBF800000u);  // 0027C747 push 0xBF800000
    Push(c, 0xBF800000u);  // 0027C74C push 0xBF800000
    Push(c, 0xBF800000u);  // 0027C751 push 0xBF800000
    Push(c, 0xBF800000u);  // 0027C756 push 0xBF800000
    c.edx = c.esp + 0x20u;  // 0027C75B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0027C75F push edx
    c.ecx = c.esp + 0x34u;  // 0027C760 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0027C764 push ecx
    Push(c, 0x0u);  // 0027C765 push 0x00
    Push(c, 0x1u);  // 0027C767 push 0x01
    Push(c, c.esi);  // 0027C769 push esi
    c.edx = c.esp + 0x30u;  // 0027C76A lea edx, [esp+0x30]
    Push(c, c.edx);  // 0027C76E push edx
    c.ecx = c.edi;  // 0027C76F mov ecx, edi
    CallAt(c, 0x002C30A0, 0x0027C776);  // 0027C771 call 0x002C30A0
    c.ecx = R32(c.esp + 0xCu);  // 0027C776 mov ecx, [esp+0x0C]
loc_0027C77A:
    c.eax = c.ecx;  // 0027C77A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C77C and eax, 0xFFF
    c.esi = 0u;  // 0027C781 xor esi, esi
    ua = c.eax; ub = 0x200u;
    W32(0x973A68u, c.ecx);  // 0027C788 mov [0x00973A68], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0027C7A5;  // 0027C78E jnl 0x0027C7A5
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0027C790 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0027C797 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027C7A5;  // 0027C79C jnz 0x0027C7A5
    c.esi = R32(c.eax * 8 + 0x962860u);  // 0027C79E mov esi, [eax*8+0x962860]
loc_0027C7A5:
    ua = c.esi;
    c.edi = R32(c.ebp + 0x8u);  // 0027C7A7 mov edi, [ebp+0x08]
    if (ua == 0) goto loc_0027C7DE;  // 0027C7AA jz 0x0027C7DE
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0027C7AC movss xmm1, dword ptr [esp+0x08]
loc_0027C7B2:
    c.eax = R32(c.esi);  // 0027C7B2 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_0027C7DE;  // 0027C7B7 jz 0x0027C7DE
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 0027C7B9 movss xmm0, dword ptr [esi+0x1C]
    Push(c, c.ecx);  // 0027C7BE push ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0027C7BF mulss xmm0, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0027C7C3 movss [esp], xmm0
    Push(c, 0x0u);  // 0027C7C8 push 0x00
    Push(c, c.eax);  // 0027C7CA push eax
    CallAt(c, 0x000C44F0, 0x0027C7D0);  // 0027C7CB call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0027C7D0 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0027C7D6 add esp, 0x0C
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 0027C7D9 movss [esi+0x10], xmm0
loc_0027C7DE:
    c.ecx = R32(0x973A6Cu);  // 0027C7DE mov ecx, [0x00973A6C]
    if (c.ecx != 0) goto loc_0027C811;  // 0027C7E6 jnz 0x0027C811
    c.eax = 0u;  // 0027C7E8 xor eax, eax
    Push(c, 0x1u);  // 0027C7EA push 0x01
    Push(c, c.eax);  // 0027C7EC push eax
    Push(c, 0x838B00u);  // 0027C7ED push 0x838B00
    c.eax = c.esp + 0x18u;  // 0027C7F2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0027C7F6 push eax
    c.eax = R32(0x95F4C4u);  // 0027C7F7 mov eax, [0x0095F4C4]
    CallAt(c, 0x00025F70, 0x0027C801);  // 0027C7FC call 0x00025F70
    c.ecx = R32(c.eax);  // 0027C801 mov ecx, [eax]
    W32(0x973A6Cu, c.ecx);  // 0027C803 mov [0x00973A6C], ecx
    goto loc_0027C811;  // 0027C809 jmp 0x0027C811
loc_0027C80B:
    c.ecx = R32(0x973A6Cu);  // 0027C80B mov ecx, [0x00973A6C]
loc_0027C811:
    c.eax = R32(c.ebx + 0x64u);  // 0027C811 mov eax, [ebx+0x64]
    c.edx = R32(0x97253Cu);  // 0027C814 mov edx, [0x0097253C]
    c.eax = c.eax - c.edi;  // 0027C81A sub eax, edi
    c.edi = R32(c.ebp + 0xCu);  // 0027C81C mov edi, [ebp+0x0C]
    c.eax = c.eax + c.edx;  // 0027C81F add eax, edx
    c.eax = c.eax + c.edi;  // 0027C821 add eax, edi
    if (int32_t(c.edx) < int32_t(c.eax)) {  // 0027C825 jnl 0x0027C840
        c.eax = R32(0x973A54u);  // 0027C827 mov eax, [0x00973A54]
        if (c.eax == 0) goto loc_0027C888;  // 0027C82E jz 0x0027C888
        W32(0x973A54u, 0x0u);  // 0027C830 mov dword ptr [0x00973A54], 0x00
        c.edi = Pop(c);  // 0027C83A pop edi
        c.esi = Pop(c);  // 0027C83B pop esi
        c.esp = c.ebp;  // 0027C83C mov esp, ebp
        c.ebp = Pop(c);  // 0027C83E pop ebp
        return Ret(c);  // 0027C83F ret
    }
    if (c.eax == R32(0x973A54u)) goto loc_0027C888;  // 0027C846 jz 0x0027C888
    ua = c.ecx;
    W32(0x973A54u, c.eax);  // 0027C84A mov [0x00973A54], eax
    if (ua == 0) goto loc_0027C888;  // 0027C84F jz 0x0027C888
    c.eax = c.ecx;  // 0027C851 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C853 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0027C888;  // 0027C85D jnl 0x0027C888
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0027C85F mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0027C866 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027C888;  // 0027C86B jnz 0x0027C888
    c.eax = R32(c.eax * 8 + 0x962860u);  // 0027C86D mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_0027C888;  // 0027C876 jz 0x0027C888
    c.eax = R32(c.eax);  // 0027C878 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) goto loc_0027C888;  // 0027C87D jz 0x0027C888
    Push(c, c.eax);  // 0027C87F push eax
    CallAt(c, 0x000C3FF0, 0x0027C885);  // 0027C880 call 0x000C3FF0
    c.esp = c.esp + 0x4u;  // 0027C885 add esp, 0x04
loc_0027C888:
    c.edi = Pop(c);  // 0027C888 pop edi
    c.esi = Pop(c);  // 0027C889 pop esi
    c.esp = c.ebp;  // 0027C88A mov esp, ebp
    c.ebp = Pop(c);  // 0027C88C pop ebp
    return Ret(c);  // 0027C88D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C5C0) { decomp::exact::CG_UpdateShellShockSound(ctx); }

DECOMP_FUNC(002873E0) {
    decomp::CG_OffsetThirdPersonView();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00278AE0) {
    decomp::CG_CalcWeaponBob();
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_weapcycle.cpp ----
// The weapon chosen next: by the pad's slots or by number (CG_CycleWeapon), and when the weapon in hand is out of
// ammo (CG_OutOfAmmoChange).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them.
namespace decomp {
namespace {

constexpr uint32_t kSnapValid = 0x00971AA8;    // cg.snap (nothing without one)
constexpr uint32_t kWeapon = 0x00947FA4;       // the weapon selected
constexpr uint32_t kWeaponCount = 0x0095F4D4;  // bg_numWeapons
                                               // next weapon of its group, +0x9c its class, +0x98 its type, +0xa0)
constexpr uint32_t kWeaponBits = 0x00972940;   // the player's weapons, a bit each
constexpr uint32_t kSlots_cg_weapcycle = 0x00972948;        // the pad's slot weapons (bytes)
constexpr uint32_t kAmmo = 0x00972660;         // ammo by ammo index
constexpr uint32_t kClip = 0x009727D0;         // ammo in clip by clip index
constexpr uint32_t kPs_cg_weapcycle = 0x00972550;           // the player state
constexpr uint32_t kIsOffhand = 0x002B5400;    // (edi ps; weapon, 1): an offhand/grenade weapon
constexpr uint32_t kIsAltWeapon = 0x002B52B0;  // (esi ps, ecx weapon)
constexpr uint32_t kSelectWeapon = 0x002CDE20;  // CG_SelectWeapon(esi weapon)
constexpr uint32_t kFallback1 = 0x0027BFB0;    // (eax, stack)
constexpr uint32_t kFallback2 = 0x0027C060;    // (eax)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R(uint32_t a) { return kernel::R32(a); }

// the weapon has ammo (in its clip plus its stock); the sum in reg
bool HasAmmo(X86Context& c, uint32_t def, uint32_t X86Context::*a, uint32_t X86Context::*b) {
    c.*a = R(def + 0x5A0);
    c.*b = R(def + 0x598);
    c.*a = R(c.*a * 4 + kClip);
    c.*a += R(c.*b * 4 + kAmmo);
    return c.*a != 0;
}

// the weapon's bit in the player's weapons (ecx, edx and eax as the game's bit test leaves them)
bool Owned(X86Context& c, uint32_t w) {
    c.ecx = w & 0x1F;
    c.edx = 1u << c.ecx;
    c.eax = uint32_t(int32_t(w) >> 5);
    return (R(c.eax * 4 + kWeaponBits) & c.edx) != 0;
}

void IDiv(X86Context& c, uint32_t divisor) {
    const int32_t n = int32_t(c.eax), d = int32_t(divisor);
    c.edx = uint32_t(n % d);
    c.eax = uint32_t(n / d);
}
}  // namespace

// CG_CycleWeapon (forward on the stack: 1 forward, 0 back; then the "with ammo only" flag): with the weapon in hand
// in one of the pad's 6 slots (0x972948), the next filled slot that way (the fifth skipped while 0x929cd0 is on, an
// empty weapon skipped with the flag) is selected, else the two fallbacks; otherwise the next weapon by number that
// the player has, is first of its group, not an offhand or alternate one, with ammo when asked and not of class 4
// while 0x929cd0 is on, else the fallbacks and, when the weapon in hand is not owned, none.
void CG_CycleWeapon(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi, ebp0 = c.ebp;
    const uint32_t forward = R(esp0 + 4), ammo_only = R(esp0 + 8);
    const uint32_t l = esp0 - 8;  // two locals: the slot count, the weapon count
    const auto done = [&] {
        c.ebx = ebx0, c.esi = esi0, c.edi = edi0, c.ebp = ebp0;
        c.esp = esp0 + 4;
    };
    c.eax = R(kSnapValid);
    if (c.eax == 0) {
        c.esp = esp0 + 4;
        return;
    }
    c.eax = forward;
    if (c.eax != 0) {
        c.ebp = 1;
        kernel::W32(l, c.ebp);
        kernel::W32(l + 4, c.ebp);
    } else {
        c.eax = R(kWeaponCount);
        c.ebp = 0xFFFFFFFFu;
        kernel::W32(l, 6);
        kernel::W32(l + 4, c.eax);
    }
    c.ebx = R(kWeapon);
    c.esp = esp0 - 0x18;
    c.edi = kPs_cg_weapcycle;
    c.edi = Raw(kIsOffhand, {c.ebx, 1});
    if (c.edi == 0) {
        c.ecx = c.ebx;
        c.esi = kPs_cg_weapcycle;
        c.edi = Raw(kIsAltWeapon, {});
    }
    c.eax = R(0x009725E0);
    if (c.eax != 0) {
        c.esi = R(0x0095F5B4);
        Raw(0x0029B620, {c.eax});
        c.ebx = R(kWeapon);
    }
    if (c.edi != 0) {
        // by the pad's slots
        c.eax = c.edi + c.ebp + 5;
        c.ecx = 6;
        IDiv(c, c.ecx);
        c.eax = R(l);
        c.edx++;
        if (c.edx != c.eax) {
            c.esi = R(0x00929CD0);
            c.ecx = R(kWeaponDefs);
            do {
                c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(c.edx + kSlots_cg_weapcycle);
                if (uint8_t(c.eax) != 0) {
                    c.edi = R(c.esi + 0x20);
                    if (!(c.edi != 0 && c.edx == 4)) {
                        c.edi = ammo_only;
                        bool take = c.edi == 0;
                        if (!take) {
                            c.eax = uint32_t(int32_t(int8_t(c.eax)));
                            c.eax = R(c.ecx + c.eax * 4);
                            take = HasAmmo(c, c.eax, &X86Context::edi, &X86Context::eax);
                        }
                        if (take) {
                            c.esi = uint32_t(int32_t(kernel::G<int8_t>(c.edx + kSlots_cg_weapcycle)));
                            Raw(kSelectWeapon, {});
                            done();
                            return;
                        }
                    }
                }
                c.eax = c.edx + c.ebp + 5;
                c.edi = 6;
                IDiv(c, c.edi);
                c.eax = R(l);
                c.edx++;
            } while (c.edx != c.eax);
        }
        c.ebx = ammo_only;
        c.eax = forward;
        if (Raw(kFallback1, {c.ebx}) != 0) {
            done();
            return;
        }
        c.eax = forward;
        Raw(kFallback2, {});
    } else {
        // by number
        c.ecx = R(kWeaponCount);
        c.edx = c.ecx + c.ebp - 1;
        c.ebp = R(kWeaponDefs);
        const uint32_t step = c.edx;
        for (;;) {
            c.eax = step;
            c.eax += c.ebx;
            IDiv(c, R(kWeaponCount));
            c.eax = R(l + 4);
            c.edx++;
            c.ebx = c.edx;
            if (c.ebx == c.eax) break;
            if (!Owned(c, c.ebx)) continue;
            // the first of its group: none of the group before it is the weapon in hand
            c.eax = R(R(c.ebp + c.ebx * 4) + 0x718);
            bool skip = false;
            while (c.eax != 0) {
                if (c.eax == R(kWeapon)) {
                    skip = true;
                    break;
                }
                if (c.eax == c.ebx) break;
                c.ecx = R(c.ebp + c.eax * 4);
                c.eax = R(c.ecx + 0x718);
            }
            if (skip) continue;
            c.edi = kPs_cg_weapcycle;
            if (Raw(kIsOffhand, {c.ebx, 1}) != 0) continue;
            c.ecx = c.ebx;
            c.esi = c.edi;
            if (Raw(kIsAltWeapon, {}) != 0) continue;
            c.eax = ammo_only;
            if (c.eax != 0) {
                c.eax = R(c.ebp + c.ebx * 4);
                c.edx = R(c.eax + 0x5A0);
                c.eax = R(c.eax + 0x598);
                c.ecx = R(c.edx * 4 + kClip);
                c.ecx += R(c.eax * 4 + kAmmo);
                if (c.ecx == 0) continue;
            }
            c.edx = R(0x00929CD0);
            c.eax = R(c.edx + 0x20);
            if (c.eax != 0) {
                c.eax = R(c.ebp + c.ebx * 4);
                if (R(c.eax + 0x9C) == 4) continue;
            }
            c.esi = c.ebx;
            Raw(kSelectWeapon, {});
            done();
            return;
        }
        c.esi = forward;
        c.ebx = ammo_only;
        c.eax = c.esi;
        if (Raw(kFallback2, {}) != 0) {
            done();
            return;
        }
        c.eax = c.esi;
        Raw(kFallback1, {c.ebx});
    }
    // none selected when the weapon in hand is not owned
    if (!Owned(c, R(kWeapon))) {
        c.esi = 0;
        Raw(kSelectWeapon, {});
    }
    done();
}

// CG_OutOfAmmoChange: the weapon in hand is out of ammo: with an alternate class (+0xa0 of the weapon in hand,
// 0x972acc) the first owned weapon of its class with ammo (not of type 5), else for an offhand weapon the first of the
// pad's slots 1 to 4 with ammo (the fourth skipped while 0x929cd0 is on), else the remembered weapon (0x9725e4) when
// it is an offhand one with ammo, else CG_CycleWeapon(1, 1).
void CG_OutOfAmmoChange(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    const auto done = [&] {
        c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
        c.esp = esp0 + 4;
    };
    c.eax = R(kSnapValid);
    if (c.eax == 0) {
        c.esp = esp0 + 4;
        return;
    }
    const uint32_t e = esp0 - 0x1C;  // the game's esp: 0x10 of locals, then ebx, esi, edi
    c.edx = R(0x00972ACC);
    c.eax = R(c.edx + 0xA0);
    c.ebx = R(kWeaponDefs);
    c.esp = e;
    if (c.eax != 0) {
        c.edi = R(kWeaponCount);
        for (c.esi = 1; int32_t(c.esi) <= int32_t(c.edi); c.esi++) {
            c.ecx = c.esi & 0x1F;
            c.eax = 1u << c.ecx;
            c.ecx = uint32_t(int32_t(c.esi) >> 5);
            if ((R(c.ecx * 4 + kWeaponBits) & c.eax) == 0) continue;
            c.eax = R(c.ebx + c.esi * 4);
            c.ecx = R(c.eax + 0xA0);
            if (c.ecx == 0) continue;
            if (R(c.eax + 0x98) == 5) continue;
            c.eax = R(c.eax + 0x9C);
            if (c.eax != R(c.edx + 0x9C)) continue;
            c.eax = R(c.ebx + c.esi * 4);
            if (HasAmmo(c, c.eax, &X86Context::ecx, &X86Context::eax)) {
                Raw(kSelectWeapon, {});
                done();
                return;
            }
        }
    }
    c.edx = R(c.edx);
    c.edi = kPs_cg_weapcycle;
    if (Raw(kIsOffhand, {c.edx, 1}) != 0) {
        c.esi = R(0x00929CD0);
        const uint32_t list = e + 0xC;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(list + i * 4, i + 1);
        for (c.edx = 0; c.edx < 4; c.edx++) {
            c.ecx = R(list + c.edx * 4);
            c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(c.ecx + kSlots_cg_weapcycle);
            if (uint8_t(c.eax) == 0) continue;
            c.edi = R(c.esi + 0x20);
            if (c.edi != 0 && c.ecx == 4) continue;
            c.eax = uint32_t(int32_t(int8_t(c.eax)));
            c.eax = R(c.ebx + c.eax * 4);
            if (HasAmmo(c, c.eax, &X86Context::edi, &X86Context::eax)) {
                c.esi = uint32_t(int32_t(kernel::G<int8_t>(c.ecx + kSlots_cg_weapcycle)));
                Raw(kSelectWeapon, {});
                done();
                return;
            }
        }
    }
    c.esi = R(0x009725E4);
    c.edi = kPs_cg_weapcycle;
    if (Raw(kIsOffhand, {c.esi, 1}) != 0) {
        c.eax = R(c.ebx + c.esi * 4);
        c.ecx = R(c.eax + 0x5A0);
        c.edx = R(c.eax + 0x598);
        c.eax = R(c.ecx * 4 + kClip);
        c.eax += R(c.edx * 4 + kAmmo);
        if (c.eax != 0) {
            Raw(kSelectWeapon, {});
            done();
            return;
        }
    }
    Raw(0x0027DCB0, {1, 1});
    done();
}
}  // namespace

// forward and the ammo flag on the stack
namespace decomp::exact {
static void CG_CycleWeapon(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x971AA8u);  // 0027DCB0 mov eax, [0x00971AA8]
    c.esp = c.esp - 0x8u;  // 0027DCB5 sub esp, 0x08
    if (c.eax == 0) goto loc_0027DED8;  // 0027DCBA jz 0x0027DED8
    c.eax = R32(c.esp + 0xCu);  // 0027DCC0 mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.ebp);  // 0027DCC6 push ebp
    if (ua != 0) {  // 0027DCC7 jz 0x0027DCD8
        c.ebp = 0x1u;  // 0027DCC9 mov ebp, 0x01
        W32(c.esp + 0x4u, c.ebp);  // 0027DCCE mov [esp+0x04], ebp
        W32(c.esp + 0x8u, c.ebp);  // 0027DCD2 mov [esp+0x08], ebp
        goto loc_0027DCEC;  // 0027DCD6 jmp 0x0027DCEC
    }
    c.eax = R32(0x95F4D4u);  // 0027DCD8 mov eax, [0x0095F4D4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0027DCDD or ebp, 0xFFFFFFFF
    W32(c.esp + 0x4u, 0x6u);  // 0027DCE0 mov dword ptr [esp+0x04], 0x06
    W32(c.esp + 0x8u, c.eax);  // 0027DCE8 mov [esp+0x08], eax
loc_0027DCEC:
    Push(c, c.ebx);  // 0027DCEC push ebx
    c.ebx = R32(0x947FA4u);  // 0027DCED mov ebx, [0x00947FA4]
    Push(c, c.esi);  // 0027DCF3 push esi
    Push(c, c.edi);  // 0027DCF4 push edi
    Push(c, 0x1u);  // 0027DCF5 push 0x01
    Push(c, c.ebx);  // 0027DCF7 push ebx
    c.edi = 0x972550u;  // 0027DCF8 mov edi, 0x972550
    CallAt(c, 0x002B5400, 0x0027DD02);  // 0027DCFD call 0x002B5400
    c.edi = c.eax;  // 0027DD02 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0027DD04 add esp, 0x08
    if (c.edi == 0) {  // 0027DD09 jnz 0x0027DD19
        c.ecx = c.ebx;  // 0027DD0B mov ecx, ebx
        c.esi = 0x972550u;  // 0027DD0D mov esi, 0x972550
        CallAt(c, 0x002B52B0, 0x0027DD17);  // 0027DD12 call 0x002B52B0
        c.edi = c.eax;  // 0027DD17 mov edi, eax
    }
    c.eax = R32(0x9725E0u);  // 0027DD19 mov eax, [0x009725E0]
    if (c.eax != 0) {  // 0027DD20 jz 0x0027DD34
        c.esi = R32(0x95F5B4u);  // 0027DD22 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 0027DD28 push eax
        CallAt(c, 0x0029B620, 0x0027DD2E);  // 0027DD29 call 0x0029B620
        c.ebx = R32(0x947FA4u);  // 0027DD2E mov ebx, [0x00947FA4]
    }
    if (c.edi == 0) goto loc_0027DDF0;  // 0027DD36 jz 0x0027DDF0
    c.eax = c.edi + c.ebp * 1 + 0x5u;  // 0027DD3C lea eax, [edi+ebp*1+0x05]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0027DD40 cdq
    c.ecx = 0x6u;  // 0027DD41 mov ecx, 0x06
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x27DD46, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x27DD46, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x27DD46, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0027DD46 idiv ecx
    c.eax = R32(c.esp + 0x10u);  // 0027DD48 mov eax, [esp+0x10]
    c.edx = c.edx + 1u;  // 0027DD4C inc edx
    if (c.edx == c.eax) goto loc_0027DDB5;  // 0027DD4F jz 0x0027DDB5
    c.esi = R32(0x929CD0u);  // 0027DD51 mov esi, [0x00929CD0]
    c.ecx = R32(0x95F4D8u);  // 0027DD57 mov ecx, [0x0095F4D8]
    c.ecx = c.ecx;  // 0027DD5D lea ecx, [ecx]
loc_0027DD60:
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x972948u)));  // 0027DD60 mov al, byte ptr [edx+0x972948]
    if ((c.eax & 0xFF) == 0) goto loc_0027DDA0;  // 0027DD68 jz 0x0027DDA0
    c.edi = R32(c.esi + 0x20u);  // 0027DD6A mov edi, [esi+0x20]
    if (c.edi != 0) {  // 0027DD6F jz 0x0027DD76
        if (c.edx == 0x4u) goto loc_0027DDA0;  // 0027DD74 jz 0x0027DDA0
    }
    c.edi = R32(c.esp + 0x20u);  // 0027DD76 mov edi, [esp+0x20]
    if (c.edi == 0) goto loc_0027DDDC;  // 0027DD7C jz 0x0027DDDC
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0027DD7E movsx eax, al
    c.eax = R32(c.ecx + c.eax * 4);  // 0027DD81 mov eax, [ecx+eax*4]
    c.edi = R32(c.eax + 0x5A0u);  // 0027DD84 mov edi, [eax+0x5A0]
    c.eax = R32(c.eax + 0x598u);  // 0027DD8A mov eax, [eax+0x598]
    c.edi = R32(c.edi * 4 + 0x9727D0u);  // 0027DD90 mov edi, [edi*4+0x9727D0]
    c.edi = c.edi + R32(c.eax * 4 + 0x972660u);  // 0027DD97 add edi, [eax*4+0x972660]
    if (c.edi != 0) goto loc_0027DDDC;  // 0027DD9E jnz 0x0027DDDC
loc_0027DDA0:
    c.eax = c.edx + c.ebp * 1 + 0x5u;  // 0027DDA0 lea eax, [edx+ebp*1+0x05]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0027DDA4 cdq
    c.edi = 0x6u;  // 0027DDA5 mov edi, 0x06
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.edi; if (!d) x86_trap(c, 0x27DDAA, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x27DDAA, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x27DDAA, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0027DDAA idiv edi
    c.eax = R32(c.esp + 0x10u);  // 0027DDAC mov eax, [esp+0x10]
    c.edx = c.edx + 1u;  // 0027DDB0 inc edx
    if (c.edx != c.eax) goto loc_0027DD60;  // 0027DDB3 jnz 0x0027DD60
loc_0027DDB5:
    c.ebx = R32(c.esp + 0x20u);  // 0027DDB5 mov ebx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0027DDB9 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 0027DDBD push ebx
    CallAt(c, 0x0027BFB0, 0x0027DDC3);  // 0027DDBE call 0x0027BFB0
    c.esp = c.esp + 0x4u;  // 0027DDC3 add esp, 0x04
    if (c.eax != 0) goto loc_0027DED4;  // 0027DDC8 jnz 0x0027DED4
    c.eax = R32(c.esp + 0x1Cu);  // 0027DDCE mov eax, [esp+0x1C]
    CallAt(c, 0x0027C060, 0x0027DDD7);  // 0027DDD2 call 0x0027C060
    goto loc_0027DEFA;  // 0027DDD7 jmp 0x0027DEFA
loc_0027DDDC:
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + 0x972948u)))));  // 0027DDDC movsx esi, byte ptr [edx+0x972948]
    CallAt(c, 0x002CDE20, 0x0027DDE8);  // 0027DDE3 call 0x002CDE20
    c.edi = Pop(c);  // 0027DDE8 pop edi
    c.esi = Pop(c);  // 0027DDE9 pop esi
    c.ebx = Pop(c);  // 0027DDEA pop ebx
    c.ebp = Pop(c);  // 0027DDEB pop ebp
    c.esp = c.esp + 0x8u;  // 0027DDEC add esp, 0x08
    return Ret(c);  // 0027DDEF ret
loc_0027DDF0:
    c.ecx = R32(0x95F4D4u);  // 0027DDF0 mov ecx, [0x0095F4D4]
    c.edx = c.ecx + c.ebp * 1 - 0x1u;  // 0027DDF6 lea edx, [ecx+ebp*1-0x01]
    c.ebp = R32(0x95F4D8u);  // 0027DDFA mov ebp, [0x0095F4D8]
    W32(c.esp + 0x10u, c.edx);  // 0027DE00 mov [esp+0x10], edx
loc_0027DE04:
    c.eax = R32(c.esp + 0x10u);  // 0027DE04 mov eax, [esp+0x10]
    c.eax = c.eax + c.ebx;  // 0027DE08 add eax, ebx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0027DE0A cdq
    { uint32_t ea = (uint32_t)(0x95F4D4u); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x27DE0B, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x27DE0B, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x27DE0B, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0027DE0B idiv [0x0095F4D4]
    c.eax = R32(c.esp + 0x14u);  // 0027DE11 mov eax, [esp+0x14]
    c.edx = c.edx + 1u;  // 0027DE15 inc edx
    c.ebx = c.edx;  // 0027DE16 mov ebx, edx
    if (c.ebx == c.eax) goto loc_0027DEDC;  // 0027DE1A jz 0x0027DEDC
    c.ecx = c.ebx;  // 0027DE20 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 0027DE22 and ecx, 0x1F
    c.edx = 0x1u;  // 0027DE25 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0027DE2A shl edx, cl
    c.eax = c.ebx;  // 0027DE2C mov eax, ebx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0027DE2E sar eax, 0x05
    if ((R32(c.eax * 4 + 0x972940u) & c.edx) == 0) goto loc_0027DE04;  // 0027DE38 jz 0x0027DE04
    c.eax = R32(c.ebp + c.ebx * 4);  // 0027DE3A mov eax, [ebp+ebx*4]
    c.eax = R32(c.eax + 0x718u);  // 0027DE3E mov eax, [eax+0x718]
    if (c.eax == 0) goto loc_0027DE62;  // 0027DE46 jz 0x0027DE62
loc_0027DE48:
    if (c.eax == R32(0x947FA4u)) goto loc_0027DE04;  // 0027DE4E jz 0x0027DE04
    if (c.eax == c.ebx) goto loc_0027DE62;  // 0027DE52 jz 0x0027DE62
    c.ecx = R32(c.ebp + c.eax * 4);  // 0027DE54 mov ecx, [ebp+eax*4]
    c.eax = R32(c.ecx + 0x718u);  // 0027DE58 mov eax, [ecx+0x718]
    if (c.eax != 0) goto loc_0027DE48;  // 0027DE60 jnz 0x0027DE48
loc_0027DE62:
    Push(c, 0x1u);  // 0027DE62 push 0x01
    Push(c, c.ebx);  // 0027DE64 push ebx
    c.edi = 0x972550u;  // 0027DE65 mov edi, 0x972550
    CallAt(c, 0x002B5400, 0x0027DE6F);  // 0027DE6A call 0x002B5400
    c.esp = c.esp + 0x8u;  // 0027DE6F add esp, 0x08
    if (c.eax != 0) goto loc_0027DE04;  // 0027DE74 jnz 0x0027DE04
    c.ecx = c.ebx;  // 0027DE76 mov ecx, ebx
    c.esi = c.edi;  // 0027DE78 mov esi, edi
    CallAt(c, 0x002B52B0, 0x0027DE7F);  // 0027DE7A call 0x002B52B0
    if (c.eax != 0) goto loc_0027DE04;  // 0027DE81 jnz 0x0027DE04
    c.eax = R32(c.esp + 0x20u);  // 0027DE83 mov eax, [esp+0x20]
    if (c.eax != 0) {  // 0027DE89 jz 0x0027DEAF
        c.eax = R32(c.ebp + c.ebx * 4);  // 0027DE8B mov eax, [ebp+ebx*4]
        c.edx = R32(c.eax + 0x5A0u);  // 0027DE8F mov edx, [eax+0x5A0]
        c.eax = R32(c.eax + 0x598u);  // 0027DE95 mov eax, [eax+0x598]
        c.ecx = R32(c.edx * 4 + 0x9727D0u);  // 0027DE9B mov ecx, [edx*4+0x9727D0]
        c.ecx = c.ecx + R32(c.eax * 4 + 0x972660u);  // 0027DEA2 add ecx, [eax*4+0x972660]
        if (c.ecx == 0) goto loc_0027DE04;  // 0027DEA9 jz 0x0027DE04
    }
    c.edx = R32(0x929CD0u);  // 0027DEAF mov edx, [0x00929CD0]
    c.eax = R32(c.edx + 0x20u);  // 0027DEB5 mov eax, [edx+0x20]
    if (c.eax != 0) {  // 0027DEBA jz 0x0027DECD
        c.eax = R32(c.ebp + c.ebx * 4);  // 0027DEBC mov eax, [ebp+ebx*4]
        if (R32(c.eax + 0x9Cu) == 0x4u) goto loc_0027DE04;  // 0027DEC7 jz 0x0027DE04
    }
    c.esi = c.ebx;  // 0027DECD mov esi, ebx
    CallAt(c, 0x002CDE20, 0x0027DED4);  // 0027DECF call 0x002CDE20
loc_0027DED4:
    c.edi = Pop(c);  // 0027DED4 pop edi
    c.esi = Pop(c);  // 0027DED5 pop esi
    c.ebx = Pop(c);  // 0027DED6 pop ebx
    c.ebp = Pop(c);  // 0027DED7 pop ebp
loc_0027DED8:
    c.esp = c.esp + 0x8u;  // 0027DED8 add esp, 0x08
    return Ret(c);  // 0027DEDB ret
loc_0027DEDC:
    c.esi = R32(c.esp + 0x1Cu);  // 0027DEDC mov esi, [esp+0x1C]
    c.ebx = R32(c.esp + 0x20u);  // 0027DEE0 mov ebx, [esp+0x20]
    c.eax = c.esi;  // 0027DEE4 mov eax, esi
    CallAt(c, 0x0027C060, 0x0027DEEB);  // 0027DEE6 call 0x0027C060
    if (c.eax != 0) goto loc_0027DED4;  // 0027DEED jnz 0x0027DED4
    Push(c, c.ebx);  // 0027DEEF push ebx
    c.eax = c.esi;  // 0027DEF0 mov eax, esi
    CallAt(c, 0x0027BFB0, 0x0027DEF7);  // 0027DEF2 call 0x0027BFB0
    c.esp = c.esp + 0x4u;  // 0027DEF7 add esp, 0x04
loc_0027DEFA:
    c.eax = R32(0x947FA4u);  // 0027DEFA mov eax, [0x00947FA4]
    c.ecx = c.eax;  // 0027DEFF mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0027DF01 and ecx, 0x1F
    c.edx = 0x1u;  // 0027DF04 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0027DF09 shl edx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0027DF0B sar eax, 0x05
    if ((R32(c.eax * 4 + 0x972940u) & c.edx) != 0) goto loc_0027DED4;  // 0027DF15 jnz 0x0027DED4
    c.esi = 0u;  // 0027DF17 xor esi, esi
    CallAt(c, 0x002CDE20, 0x0027DF1E);  // 0027DF19 call 0x002CDE20
    c.edi = Pop(c);  // 0027DF1E pop edi
    c.esi = Pop(c);  // 0027DF1F pop esi
    c.ebx = Pop(c);  // 0027DF20 pop ebx
    c.ebp = Pop(c);  // 0027DF21 pop ebp
    c.esp = c.esp + 0x8u;  // 0027DF22 add esp, 0x08
    return Ret(c);  // 0027DF25 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027DCB0) { decomp::exact::CG_CycleWeapon(ctx); }

namespace decomp::exact {
static void CG_OutOfAmmoChange(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x971AA8u);  // 0027DF30 mov eax, [0x00971AA8]
    c.esp = c.esp - 0x10u;  // 0027DF35 sub esp, 0x10
    if (c.eax == 0) goto loc_0027E09E;  // 0027DF3A jz 0x0027E09E
    c.edx = R32(0x972ACCu);  // 0027DF40 mov edx, [0x00972ACC]
    c.eax = R32(c.edx + 0xA0u);  // 0027DF46 mov eax, [edx+0xA0]
    ua = c.eax;
    Push(c, c.ebx);  // 0027DF4E push ebx
    c.ebx = R32(0x95F4D8u);  // 0027DF4F mov ebx, [0x0095F4D8]
    Push(c, c.esi);  // 0027DF55 push esi
    Push(c, c.edi);  // 0027DF56 push edi
    if (ua == 0) goto loc_0027DFD6;  // 0027DF57 jz 0x0027DFD6
    c.edi = R32(0x95F4D4u);  // 0027DF59 mov edi, [0x0095F4D4]
    c.esi = 0x1u;  // 0027DF5F mov esi, 0x01
    if (int32_t(c.edi) < int32_t(c.esi)) goto loc_0027DFD6;  // 0027DF66 jl 0x0027DFD6
    goto loc_0027DF70;  // 0027DF68 jmp 0x0027DF70
loc_0027DF70:
    c.ecx = c.esi;  // 0027DF70 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0027DF72 and ecx, 0x1F
    c.eax = 0x1u;  // 0027DF75 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0027DF7A shl eax, cl
    c.ecx = c.esi;  // 0027DF7C mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0027DF7E sar ecx, 0x05
    if ((R32(c.ecx * 4 + 0x972940u) & c.eax) == 0) goto loc_0027DFD1;  // 0027DF88 jz 0x0027DFD1
    c.eax = R32(c.ebx + c.esi * 4);  // 0027DF8A mov eax, [ebx+esi*4]
    c.ecx = R32(c.eax + 0xA0u);  // 0027DF8D mov ecx, [eax+0xA0]
    if (c.ecx == 0) goto loc_0027DFD1;  // 0027DF95 jz 0x0027DFD1
    if (R32(c.eax + 0x98u) == 0x5u) goto loc_0027DFD1;  // 0027DF9E jz 0x0027DFD1
    c.eax = R32(c.eax + 0x9Cu);  // 0027DFA0 mov eax, [eax+0x9C]
    if (c.eax != R32(c.edx + 0x9Cu)) goto loc_0027DFD1;  // 0027DFAC jnz 0x0027DFD1
    c.eax = R32(c.ebx + c.esi * 4);  // 0027DFAE mov eax, [ebx+esi*4]
    c.ecx = R32(c.eax + 0x5A0u);  // 0027DFB1 mov ecx, [eax+0x5A0]
    c.eax = R32(c.eax + 0x598u);  // 0027DFB7 mov eax, [eax+0x598]
    c.ecx = R32(c.ecx * 4 + 0x9727D0u);  // 0027DFBD mov ecx, [ecx*4+0x9727D0]
    c.ecx = c.ecx + R32(c.eax * 4 + 0x972660u);  // 0027DFC4 add ecx, [eax*4+0x972660]
    if (c.ecx != 0) goto loc_0027E0A2;  // 0027DFCB jnz 0x0027E0A2
loc_0027DFD1:
    c.esi = c.esi + 1u;  // 0027DFD1 inc esi
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_0027DF70;  // 0027DFD4 jle 0x0027DF70
loc_0027DFD6:
    c.edx = R32(c.edx);  // 0027DFD6 mov edx, [edx]
    Push(c, 0x1u);  // 0027DFD8 push 0x01
    Push(c, c.edx);  // 0027DFDA push edx
    c.edi = 0x972550u;  // 0027DFDB mov edi, 0x972550
    CallAt(c, 0x002B5400, 0x0027DFE5);  // 0027DFE0 call 0x002B5400
    c.esp = c.esp + 0x8u;  // 0027DFE5 add esp, 0x08
    if (c.eax == 0) goto loc_0027E056;  // 0027DFEA jz 0x0027E056
    c.esi = R32(0x929CD0u);  // 0027DFEC mov esi, [0x00929CD0]
    W32(c.esp + 0xCu, 0x1u);  // 0027DFF2 mov dword ptr [esp+0x0C], 0x01
    W32(c.esp + 0x10u, 0x2u);  // 0027DFFA mov dword ptr [esp+0x10], 0x02
    W32(c.esp + 0x14u, 0x3u);  // 0027E002 mov dword ptr [esp+0x14], 0x03
    W32(c.esp + 0x18u, 0x4u);  // 0027E00A mov dword ptr [esp+0x18], 0x04
    c.edx = 0u;  // 0027E012 xor edx, edx
loc_0027E014:
    c.ecx = R32(c.esp + c.edx * 4 + 0xCu);  // 0027E014 mov ecx, [esp+edx*4+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x972948u)));  // 0027E018 mov al, byte ptr [ecx+0x972948]
    if ((c.eax & 0xFF) == 0) goto loc_0027E050;  // 0027E020 jz 0x0027E050
    c.edi = R32(c.esi + 0x20u);  // 0027E022 mov edi, [esi+0x20]
    if (c.edi != 0) {  // 0027E027 jz 0x0027E02E
        if (c.ecx == 0x4u) goto loc_0027E050;  // 0027E02C jz 0x0027E050
    }
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0027E02E movsx eax, al
    c.eax = R32(c.ebx + c.eax * 4);  // 0027E031 mov eax, [ebx+eax*4]
    c.edi = R32(c.eax + 0x5A0u);  // 0027E034 mov edi, [eax+0x5A0]
    c.eax = R32(c.eax + 0x598u);  // 0027E03A mov eax, [eax+0x598]
    c.edi = R32(c.edi * 4 + 0x9727D0u);  // 0027E040 mov edi, [edi*4+0x9727D0]
    c.edi = c.edi + R32(c.eax * 4 + 0x972660u);  // 0027E047 add edi, [eax*4+0x972660]
    if (c.edi != 0) goto loc_0027E0AE;  // 0027E04E jnz 0x0027E0AE
loc_0027E050:
    c.edx = c.edx + 1u;  // 0027E050 inc edx
    if (c.edx < 0x4u) goto loc_0027E014;  // 0027E054 jb 0x0027E014
loc_0027E056:
    c.esi = R32(0x9725E4u);  // 0027E056 mov esi, [0x009725E4]
    Push(c, 0x1u);  // 0027E05C push 0x01
    Push(c, c.esi);  // 0027E05E push esi
    c.edi = 0x972550u;  // 0027E05F mov edi, 0x972550
    CallAt(c, 0x002B5400, 0x0027E069);  // 0027E064 call 0x002B5400
    c.esp = c.esp + 0x8u;  // 0027E069 add esp, 0x08
    if (c.eax != 0) {  // 0027E06E jz 0x0027E08F
        c.eax = R32(c.ebx + c.esi * 4);  // 0027E070 mov eax, [ebx+esi*4]
        c.ecx = R32(c.eax + 0x5A0u);  // 0027E073 mov ecx, [eax+0x5A0]
        c.edx = R32(c.eax + 0x598u);  // 0027E079 mov edx, [eax+0x598]
        c.eax = R32(c.ecx * 4 + 0x9727D0u);  // 0027E07F mov eax, [ecx*4+0x9727D0]
        c.eax = c.eax + R32(c.edx * 4 + 0x972660u);  // 0027E086 add eax, [edx*4+0x972660]
        if (c.eax != 0) goto loc_0027E0B5;  // 0027E08D jnz 0x0027E0B5
    }
    Push(c, 0x1u);  // 0027E08F push 0x01
    Push(c, 0x1u);  // 0027E091 push 0x01
    CallAt(c, 0x0027DCB0, 0x0027E098);  // 0027E093 call 0x0027DCB0
    c.esp = c.esp + 0x8u;  // 0027E098 add esp, 0x08
    c.edi = Pop(c);  // 0027E09B pop edi
    c.esi = Pop(c);  // 0027E09C pop esi
    c.ebx = Pop(c);  // 0027E09D pop ebx
loc_0027E09E:
    c.esp = c.esp + 0x10u;  // 0027E09E add esp, 0x10
    return Ret(c);  // 0027E0A1 ret
loc_0027E0A2:
    CallAt(c, 0x002CDE20, 0x0027E0A7);  // 0027E0A2 call 0x002CDE20
    c.edi = Pop(c);  // 0027E0A7 pop edi
    c.esi = Pop(c);  // 0027E0A8 pop esi
    c.ebx = Pop(c);  // 0027E0A9 pop ebx
    c.esp = c.esp + 0x10u;  // 0027E0AA add esp, 0x10
    return Ret(c);  // 0027E0AD ret
loc_0027E0AE:
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x972948u)))));  // 0027E0AE movsx esi, byte ptr [ecx+0x972948]
loc_0027E0B5:
    CallAt(c, 0x002CDE20, 0x0027E0BA);  // 0027E0B5 call 0x002CDE20
    c.edi = Pop(c);  // 0027E0BA pop edi
    c.esi = Pop(c);  // 0027E0BB pop esi
    c.ebx = Pop(c);  // 0027E0BC pop ebx
    c.esp = c.esp + 0x10u;  // 0027E0BD add esp, 0x10
    return Ret(c);  // 0027E0C0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027DF30) { decomp::exact::CG_OutOfAmmoChange(ctx); }

// ---- from cgame.cpp ----
// The client game's view and drawing helpers, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom
// engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. Each function was checked against
// the game's own code; where his version adds a feature of his engine, this one keeps the game's behaviour.
namespace decomp {
namespace {

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on); the regs set first
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}
constexpr uint32_t kCvarSet2 = 0x0029C030;    // Cvar_Set2(name, value, force)
constexpr uint32_t kStretchPic = 0x00928530;  // the renderer's DrawStretchPic, a function pointer
constexpr uint32_t kAtol = 0x001EEB81;
constexpr uint32_t kStrncpy = 0x001EED80;
constexpr uint32_t kSscanf = 0x001F07E1;
constexpr uint32_t kScriptStringEquals = 0x0011D7C0;  // (string, text)
constexpr uint32_t kScriptStringAssign = 0x0011DD20;  // thiscall (ecx string, text)

constexpr uint32_t kStricmp = 0x001F1443;          // _stricmp
constexpr uint32_t kTranslateString = 0x0027B9F0;  // CG_TranslateString(eax text, context)
constexpr uint32_t kComError = 0x002938F0;         // Com_Error(code, format, ...)
constexpr uint32_t kDrawQuadFn = 0x0092853C;       // the renderer's quad draw (vertices, texture corners, material)

constexpr uint32_t kViewSize = 0x0094C1A0;  // vmCvar cg_viewsize: handle +0, integer +0xC

void SetViewSize(int32_t delta) {
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kViewSize + 0xC) + delta)});  // "%i"
    Call(kCvarSet2, {0x0083428C, text, 1});  // "cg_viewsize"
}
}  // namespace

// "sizedown" / "sizeup": cg_viewsize 10 smaller or bigger
void CG_SizeDown_f() { SetViewSize(-10); }
void CG_SizeUp_f() { SetViewSize(10); }

// Q3's CG_CalcVrect: cg_viewsize kept in 30..100 (the cvar set back and its copy updated), the refdef that percentage
// of the screen (0x0097589c x 0x009758a0), centred; its height times 0.85 ([0x0083f008]) while letterboxed
// (0x0094ad64); even sizes.
void CG_CalcVrect() {
    int32_t size = title_global<int32_t>(kViewSize + 0xC);
    const auto clamp_to = [](uint32_t text, int32_t value) {
        const uint32_t name = title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(kViewSize) * 0x2C);
        Call(kCvarSet2, {name, text, 1});
        CallReg(&X86Context::ebx, kViewSize, kCvarUpdate, {});
        return value;
    };
    if (size < 30)
        size = clamp_to(0x00838A60, 30);  // "30"
    else if (size > 100)
        size = clamp_to(0x00834298, 100);  // "100"
    int32_t height_size = size;
    if (title_global<uint32_t>(0x0094AD64)) height_size = sse_cvtt(float(size) * g(0x0083F008));
    const int32_t width = title_global<int32_t>(0x0097589C), height = title_global<int32_t>(0x009758A0);
    const int32_t w = (width * size / 100) & ~1;
    const int32_t h = (height * height_size / 100) & ~1;
    title_global<int32_t>(0x00972B90) = (width - w) / 2;
    title_global<int32_t>(0x00972B94) = (height - h) / 2;
    title_global<int32_t>(0x00972B98) = w;
    title_global<int32_t>(0x00972B9C) = h;
}

// a rectangle of one colour in 640x480 HUD units, scaled to the screen by 0x009758b8 / 0x009758bc
void CG_FillRect(uint32_t color, float x, float y, float w, float h) {
    const uint32_t set_color = title_global<uint32_t>(kSetColor);
    Call(set_color, {color});
    const float sx = g(0x009758B8), sy = g(0x009758BC);
    Call(title_global<uint32_t>(kStretchPic), {Bits(x * sx), Bits(y * sy), Bits(w * sx), Bits(h * sy), 0, 0, 0,
                                               Bits(1.0f), title_global<uint32_t>(0x00975C3C)});  // white
    Call(set_color, {0});
}

// the black-out (cg.blackout alpha 0x00972f70, over 0x0083ed20) over the whole screen while 0x00971aa8 is set
void CG_DrawScreenBlackout() {
    const float alpha = g(0x00972F70);
    if (g(0x0083ED20) >= alpha || !title_global<uint32_t>(0x00971AA8)) return;
    GuestArray<float, 4> color({0.0f, 0.0f, 0.0f, alpha});
    CG_FillRect(color.addr(), 0.0f, 0.0f, 640.0f, 480.0f);
}

// the script's screen fade: from the colour 0x00972e8c to the colour 0x00972e9c, at rate 0x00972e88 per millisecond
// left until 0x00972e84 (cg.time 0x0097253c); at the end the fade colour stays, or the fade stops if it is clear
void CG_ScreenFade() {
    CG_DrawScreenBlackout();
    const float rate = g(0x00972E88);
    if (rate == 0.0f) return;
    float* current = &title_global<float>(0x00972E8C);
    const float* target = &title_global<float>(0x00972E9C);
    const int32_t left = Wrap(title_global<uint32_t>(0x00972E84) - title_global<uint32_t>(0x0097253C));
    if (left <= 0) {
        for (int i = 0; i < 4; i++) current[i] = target[i];
        if (current[3] == 0.0f) {
            title_global<float>(0x00972E88) = 0.0f;
            return;
        }
        CG_FillRect(0x00972E8C, 0.0f, 0.0f, 640.0f, 480.0f);
        return;
    }
    const float f = float(left) * rate;
    const float inv = g(0x0083EB20) - f;
    float color[4];
    for (int i = 0; i < 4; i++) {
        const float to = target[i] * inv;  // two steps, as the game rounds them (never fused)
        const float from = current[i] * f;
        color[i] = to + from;
    }
    if (color[3] == 0.0f) return;
    GuestArray<float, 4> c({color[0], color[1], color[2], color[3]});
    CG_FillRect(c.addr(), 0.0f, 0.0f, g(0x0083EC0C), g(0x0083EC08));  // 640 x 480
}

// the objective message (the ScriptString 0x00975810) shown for 3 s ([0x0083ec9c], timer 0x0095f65c); the same text
// while it still shows does not start it again
void CG_SetObjectiveMessage(uint32_t text) {
    float& timer = title_global<float>(0x0095F65C);
    if (!(0.0f >= timer) && (Call(kScriptStringEquals, {0x00975810, text}) & 0xFF)) return;
    timer = g(0x0083EC9C);
    CallReg(&X86Context::ecx, 0x00975810, kScriptStringAssign, {text});
}

// objective configstring index into the objective record 0x00972748 + index * 0x98: "state" (+0; turning 4 stamps
// +0x10 with cg.time), "str" (+0x18, up to 0x7f characters), "org" (+4, three floats) and "ring" (+0x14; a change
// stamps +0x10); an empty string or state 0 clears the record (+0x10 = -1)
void CG_ParseObjective(int32_t index) {
    uint32_t text = 0;  // an index out of range reads address 0, as the game does
    if (index >= 0 && index < 0x400) {
        const uint32_t string = title_global<uint32_t>(0x009606B8 + uint32_t(index) * 4);
        if (string) text = string + 6;
    }
    const uint32_t objective = 0x00972748 + uint32_t(index) * 0x98;
    int32_t& state = at<int32_t>(objective, 0);
    const auto value_for = [text](uint32_t key) {
        return CallRegs(kInfoValueForKey, {{&X86Context::ecx, text}, {&X86Context::edi, key}}, {});
    };
    const auto number = [](uint32_t v) { return at<char>(v, 0) ? int32_t(Call(kAtol, {v})) : 0; };
    bool clear;
    if (!at<char>(text, 0)) {
        state = 0;
        clear = true;
    } else {
        const int32_t old_state = state;
        state = number(value_for(0x00831B30));  // "state"
        if (old_state != 4 && state == 4) at<int32_t>(objective, 0x10) = title_global<int32_t>(0x0097253C);
        clear = state == 0;
    }
    if (clear) {
        at<float>(objective, 0x0C) = 0.0f;
        at<float>(objective, 0x08) = 0.0f;
        at<float>(objective, 0x04) = 0.0f;
        at<uint8_t>(objective, 0x18) = 0;
        at<int32_t>(objective, 0x10) = -1;
        at<int32_t>(objective, 0x14) = 0;
        return;
    }
    uint32_t v = value_for(0x00831A78);  // "str"
    if (!at<char>(v, 0)) {
        at<uint8_t>(objective, 0x18) = 0;
    } else {
        Call(kStrncpy, {objective + 0x18, v, 0x7F});
        at<uint8_t>(objective, 0x18 + 0x7F) = 0;
    }
    v = value_for(0x00831A2C);  // "org"
    if (!at<char>(v, 0)) {
        at<float>(objective, 0x0C) = 0.0f;
        at<float>(objective, 0x08) = 0.0f;
        at<float>(objective, 0x04) = 0.0f;
    } else {
        Call(kSscanf, {v, 0x00838C70, objective + 4, objective + 8, objective + 0x0C});  // "%f %f %f"
    }
    const int32_t old_ring = at<int32_t>(objective, 0x14);
    const int32_t ring = number(value_for(0x00831A24));  // "ring"
    at<int32_t>(objective, 0x14) = ring;
    if (old_ring != ring) at<int32_t>(objective, 0x10) = title_global<int32_t>(0x0097253C);
}


// whether the player has the weapon: its bit in the weapon bits 0x972940 (the index's sign kept in the word index)
uint32_t CG_HasWeapon(int32_t weapon) {
    return (title_global<uint32_t>(0x00972940 + uint32_t(weapon >> 5) * 4) & (1u << (weapon & 0x1F))) != 0 ? 1 : 0;
}

// a HUD element's text: "" for index 0, else its config string (0x293 on, the text past its 6-byte header; address 0
// when out of range or unset) translated (0x27b9f0, eax the text, with the context 0x838cfc)
uint32_t CG_GetHudElemText(int32_t index) {
    if (index == 0) return 0x0082DFEB;
    const int32_t slot = Wrap(uint32_t(index) + 0x293);
    uint32_t text = 0;
    if (slot >= 0 && slot < 0x400) {
        const uint32_t string = title_global<uint32_t>(0x009606B8 + uint32_t(slot) * 4);
        if (string != 0) text = string + 6;
    }
    return CallEax(kTranslateString, text, {0x00838CFC});
}

// every weapon in use (bg_lastWeaponIndex 0x95f4d4 of them, 0xc4 bytes each from 0x97606c, +0x84 set) must have its
// view model's anim tree (+0): a Com_Error (ERR_DROP) otherwise
void CG_SaveViewModelAnimTrees() {
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    if (count < 1) return;
    uint32_t model = 0x0097606C;
    for (int32_t i = count; i != 0; i--, model += 0xC4)
        if (at<uint8_t>(model, 0x84) && at<uint32_t>(model, 0) == 0) Call(kComError, {1, 0x008387F8});
}

// CG_DrawRotatedPic (xmm0: the angle in degrees): the rectangle x, y, w, h (640x480 units, scaled to the screen by
// 0x9758b8 / 0x9758bc) turned about its centre (sine and cosine from 0x110f0 of the angle x 0x83ed00 x 0x83ecfc) and
// drawn by the renderer's quad (0x92853c) with the texture corners 0x839a3c. The locals sit where the game has them.
uint32_t CG_DrawRotatedPic(float x, float y, float w, float h, uint32_t shader, float angle_deg) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x44;  // the game's esp after its sub esp, 0x40 and push ecx
    const float a0 = angle_deg * g(0x0083ED00);
    const float angle = a0 * g(0x0083ECFC);
    {
        StackDepth frame(0x40);  // the pushed ecx is the angle argument
        CallRegs(kSinCos, {{&X86Context::ecx, L + 4}, {&X86Context::eax, L + 8}}, {Bits(angle)});
    }
    const float sx = g(0x009758B8), sy = g(0x009758BC), half = g(0x0083EB24);
    const float s = at<float>(L, 8), c = at<float>(L, 4);
    const float sxw = sx * w;
    const float hw = sxw * half;
    const float sxx = sx * x;
    const float cx = sxx + hw;
    const float syh = sy * h;
    const float hh = syh * half;
    const float syy = sy * y;
    const float cy = syy + hh;
    const float ws = hw * s;
    const float wc = hw * c;
    const float hs = hh * s;
    const float hc = hh * c;
    const float m1 = g(0x0083EB34);
    const float wc1 = wc * g(0x0083EB20);
    const float left = cx - wc1;
    const float wsn = ws * m1;
    const float right = wc + cx;
    const float hcn = hc * m1;
    const float hsn = hs * m1;
    at<float>(L, 0x0C) = cx;
    at<float>(L, 0x18) = ws;
    at<float>(L, 0x20) = hc;
    const float v1a = hsn + hcn;
    const float v3a = hs + hcn;
    const float v5a = hc + hs;
    const float v7a = hc + hsn;
    at<float>(L, 0x24) = left - wsn;
    at<float>(L, 0x28) = v1a + cy;
    at<float>(L, 0x2C) = right - wsn;
    at<float>(L, 0x30) = v3a + cy;
    at<float>(L, 0x34) = right - ws;
    at<float>(L, 0x38) = v5a + cy;
    at<float>(L, 0x3C) = left - ws;
    const float last = v7a + cy;
    at<float>(L, 0x40) = last;
    ctx.xmm[0].u[0] = Bits(last), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    StackDepth frame(0x44);
    return CallEax(title_global<uint32_t>(kDrawQuadFn), shader, {L + 0x24, 0x00839A3C, shader});
}
namespace {

constexpr uint32_t kSnapshot = 0x00971AA8;      // cg.snap
constexpr uint32_t kHudElems = 0x0094CC88;      // the 16 client HUD elements, 0x7c bytes each
constexpr uint32_t kCycleWeapon = 0x0027DCB0;   // CG_CycleWeapon(forward, 0)
constexpr uint32_t kSetVmCvar = 0x0029FE40;     // the vmCvar (argument) set to the text in eax
constexpr uint32_t kArgv_cgame = 0x002794B0;          // CG_Argv(eax index)

// whether a weapon command may run: a snapshot, no 0x4000 in ps flags (0x0097257c) and none of mask in the weapon
// state (0x00972610)
bool WeaponCommandAllowed(uint32_t mask) {
    if (title_global<uint32_t>(kSnapshot) == 0) return false;
    if (title_global<uint32_t>(0x0097257C) & 0x4000) return false;
    return (title_global<uint32_t>(0x00972610) & mask) == 0;
}

// weapon switches wait cg_weaponCycleDelay (0x0094abb4) since the last one (the vmCvar 0x0094c230, its value +0xc)
bool WeaponCycleReady() {
    return Wrap(uint32_t(title_global<int32_t>(kTime)) - title_global<uint32_t>(0x0094C23C)) >=
           title_global<int32_t>(0x0094ABB4);
}

// "prevweap" / "nextweap"
void CycleCommand(uint32_t forward) {
    if (!WeaponCommandAllowed(0x100000) || !WeaponCycleReady()) return;
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kTime))});  // "%i"
    CallEax(kSetVmCvar, text, {0x0094C230});
    Call(kCycleWeapon, {forward, 0});
}
}  // namespace

void CG_PrevWeapon_f() { CycleCommand(0); }
void CG_NextWeapon_f() { CycleCommand(1); }

// the grenades the player carries: clip (0x009727d0 by def +0x5a0) and stock (0x00972660 by def +0x598) of each
// weapon he has whose class (def +0x98) is 5
uint32_t CG_GetGrenadeAmmoCount() {
    uint32_t total = 0;
    const int32_t last = title_global<int32_t>(0x0095F4D4);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (int32_t weapon = 1; weapon <= last; weapon++) {
        if (!CG_HasWeapon(weapon)) continue;
        const uint32_t def = at<uint32_t>(defs, uint32_t(weapon) * 4);
        if (at<int32_t>(def, 0x98) != 5) continue;
        total += title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                 title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4);
    }
    return total;
}

// whether the view weapon's anims 4..22 (the tree's anim indices, esi +0x18) are all done and the ADS fraction
// (0x009725d8) is not between 0.01 and 0.99: an anim (0x00965d00 + index * 0x30) still runs when its time +0 has not
// passed +4, is not 1 and its frame +8 is not past +0xa. Not done: the weapon's +0x80 (edi) set to -1. eax: the
// last anim index read with the answer in its low byte (as the game's code leaves it); ecx and edx as well
uint32_t CG_ViewWeaponAnimsFinished(uint32_t tree, uint32_t weapon, uint32_t& ecx, uint32_t& edx) {
    const float one = g(0x0083EB20);
    uint32_t eax = 0;
    for (edx = 4; edx < 0x17; edx++) {
        eax = at<uint16_t>(tree, 0x18 + edx * 2);
        if (eax == 0) continue;
        ecx = 0x00965D00 + eax * 0x30;
        const float now = at<float>(ecx, 0);
        if (at<float>(ecx, 4) > now) continue;
        if (now == one) {
            eax = (eax & 0xFFFF00FFu) | 0x4200;  // lahf after ucomiss: equal
            continue;
        }
        eax = at<uint16_t>(ecx, 8);
        if (at<int16_t>(ecx, 8) <= at<int16_t>(ecx, 0xA)) {
            at<int32_t>(weapon, 0x80) = -1;
            return eax & ~0xFFu;
        }
    }
    const float ads = g(0x009725D8);
    if (ads > g(0x0083EB94) && g(0x0083ED08) > ads) {
        at<int32_t>(weapon, 0x80) = -1;
        return eax & ~0xFFu;
    }
    return (eax & ~0xFFu) | 1;
}

// the weapon def of what the player holds: in a vehicle or turret (weapon state 0x6000) the def of the entity
// (handle 0x009729b8 into the entity table 0x0097a968, 0x540 of them) and its weapon byte +3; on a turret
// (0x100000) the turret's entity (0x0095f534 +4 +0x1a0, a handle); else the weapon 0x009725d0. 0 without an entity
uint32_t CG_GetCurrentWeaponDef() {
    const uint32_t flags = title_global<uint32_t>(0x00972610);
    uint32_t ent;
    if (flags & 0x6000) {
        const uint32_t handle = title_global<uint32_t>(0x009729B8);
        const uint32_t index = handle & 0xFFF;
        if (int32_t(index) >= 0x540) return 0;
        if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return 0;
        ent = title_global<uint32_t>(0x0097A968 + index * 8);
    } else if (flags & 0x100000) {
        const uint32_t turret = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
        if (turret == 0) return 0;
        ent = CallEax(0x00013860, turret + 0x1A0, {});  // G_EntHandleToEnt
    } else {
        return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), title_global<uint32_t>(0x009725D0) * 4);
    }
    if (ent == 0) return 0;
    return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), uint32_t(at<uint8_t>(ent, 3)) * 4);
}

// how far the ADS overlay shows (into *out): the ADS fraction (0x009725d8) past the weapon's (0x00972acc) overlay
// start, over its length (+0x62c zoomed in 0x00972a74, else +0x630); 1 when that is over 0.01. Only for a weapon
// with an overlay (+0x634 text or +0x638 material) and while aiming
uint32_t CG_GetAdsOverlayFraction(uint32_t out) {
    float f = g(0x009725D8);
    at<float>(out, 0) = 0.0f;
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    if (at<uint8_t>(at<uint32_t>(weapon, 0x634), 0) == 0 && at<uint32_t>(weapon, 0x638) == 0) return 0;
    if (f == 0.0f) return 0;
    const uint32_t field = title_global<uint32_t>(0x00972A74) != 0 ? 0x62C : 0x630;
    float start = g(0x0083EB20);
    start = start - at<float>(weapon, field);
    f = f - start;
    at<float>(out, 0) = f;
    if (f > 0.0f) {
        f = f / at<float>(title_global<uint32_t>(0x00972ACC), field);
        at<float>(out, 0) = f;
    }
    return !(g(0x0083EB94) >= at<float>(out, 0)) ? 1 : 0;
}

// a HUD element's defaults: in use, colour white (+0xc 1.0), font -1 (+0x1c), everything else that is drawn cleared
void HudElem_SetDefaults(uint32_t elem) {
    at<uint32_t>(elem, 0x0C) = title_global<uint32_t>(0x0083EB20);
    at<uint32_t>(elem, 0x00) = 1;
    for (uint32_t off : {0x04u, 0x08u, 0x10u, 0x14u, 0x18u}) at<uint32_t>(elem, off) = 0;
    at<int32_t>(elem, 0x1C) = -1;
    for (uint32_t off = 0x20; off <= 0x48; off += 4) at<uint32_t>(elem, off) = 0;
    at<float>(elem, 0x6C) = 0.0f;
    at<uint32_t>(elem, 0x5C) = 0;
    at<uint32_t>(elem, 0x60) = 0;
    at<float>(elem, 0x64) = 0.0f;
    at<uint32_t>(elem, 0x68) = 0;
}

// the first free client HUD element set to its defaults: its index, -1 when all 16 are in use
int32_t HudElem_Alloc() {
    for (int32_t i = 0; i < 16; i++) {
        const uint32_t elem = kHudElems + uint32_t(i) * 0x7C;
        if (at<uint32_t>(elem, 0) == 0) {
            HudElem_SetDefaults(elem);
            return i;
        }
    }
    return -1;
}

// every client HUD element freed and cleared
void HudElem_ClearAll() {
    for (uint32_t i = 0; i < 16; i++)
        if (at<uint32_t>(kHudElems, i * 0x7C) != 0) at<uint32_t>(kHudElems, i * 0x7C) = 0;
    std::memset(&title_global<uint8_t>(kHudElems), 0, 16 * 0x7C);
}

// the client HUD elements in use, sorted (qsort by 0x00275ab0, on the stack as the game's) and drawn in that order.
// eax: as the last call left it (each draw gets the one before's)
uint32_t CG_DrawHudElems() {
    GuestArray<uint32_t, 16> elems({});
    uint32_t n = 0;
    for (uint32_t elem = kHudElems; elem < kHudElems + 16 * 0x7C; elem += 0x7C)
        if (at<uint32_t>(elem, 0) != 0) at<uint32_t>(elems.addr(), n++ * 4) = elem;
    uint32_t eax = Call(0x001EF880, {elems.addr(), n, 4, 0x00275AB0});
    for (uint32_t i = 0; i < n; i++)
        eax = CallRegs(0x002820F0, {{&X86Context::eax, eax}, {&X86Context::ecx, at<uint32_t>(elems.addr(), i * 4)}}, {});
    return eax;
}

// whether the rumble with that id plays on either motor: the two lists of the rumble system (rumble +8 + 16 * motor,
// the end sentinel 4 past the head; each node +0 next, +8 id). eax with the answer in its low byte, ecx and edx as
// the game's code leaves them
uint32_t Rumble_IsActive(uint32_t rumble, uint32_t id, uint32_t& ecx, uint32_t& edx) {
    uint32_t eax = 0;
    edx = rumble + 8;
    for (int motor = 0; motor < 2; motor++, edx += 0x10) {
        ecx = at<uint32_t>(edx, 0);
        eax = ecx != 0 ? at<uint32_t>(ecx, 0) : 0;
        if (ecx == edx + 4 || eax == 0) continue;
        do {
            if (at<uint32_t>(ecx, 8) == id) return (eax & ~0xFFu) | 1;
            ecx = eax;
            eax = at<uint32_t>(eax, 0);
        } while (eax != 0);
    }
    return eax & ~0xFFu;
}

// CG_SelectWeapon: unless weapon changes are locked (0x0095f91f), cg_weaponCycleDelay's stamp (the vmCvar 0x0094c230)
// set to cg.time; then, for a weapon other than the current one (0x00947fa4), the weapon vmCvar (0x00947f98) set to
// it and, unless it is the current weapon's alternate (def +0x718), the vmCvar 0x0094a3b8 set to "0". eax: 1 when it
// was selected
uint32_t CG_SelectWeapon(uint32_t weapon) {
    if (title_global<uint8_t>(0x0095F91F) != 0) return 0;
    const auto set_vm_cvar = [](uint32_t vm, uint32_t text) {
        Call(kCvarSet2, {title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(vm) * 0x2C), text, 1});
        CallReg(&X86Context::ebx, vm, kCvarUpdate, {});
    };
    set_vm_cvar(0x0094C230, Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kTime))}));  // "%i"
    const uint32_t current = title_global<uint32_t>(0x00947FA4);
    if (current == weapon) return 0;
    const bool alternate =
        weapon != 0 && weapon == at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), current * 4), 0x718);
    set_vm_cvar(0x00947F98, Call(kVa, {0x0082DED4, weapon}));
    if (!alternate) set_vm_cvar(0x0094A3B8, 0x0082E058);  // "0"
    return 1;
}

// whether none of the view weapon's four blend anims (the tree's indices +0x2a, +0x2c, +0x30, +0x2e) has weight
// (anim +0x14, 0x00965d00 + index * 0x30). eax: as the game's code leaves it, the answer in its low byte (the high word
// from the eax it was given until an index is read, lahf's flags in its second byte); xmm1 the last weight read
uint32_t CG_ViewWeaponAnimsInactive(uint32_t tree, uint32_t eax, uint32_t& ecx, uint32_t& edx, X86Xmm& xmm1) {
    static constexpr uint32_t kSlots[4] = {0x2A, 0x2C, 0x30, 0x2E};
    for (int i = 0; i < 4; i++) {
        const uint32_t index = at<uint16_t>(tree, kSlots[i]);
        eax = (eax & 0xFFFF0000u) | index;
        if (index == 0) continue;
        const uint32_t anim = index * 0x30;
        if (i == 0 || i == 2) eax = anim;
        else eax = index;
        if (i == 1) edx = anim;
        if (i == 3) ecx = anim;
        const float weight = title_global<float>(0x00965D14 + anim);
        xmm1 = X86Xmm{};
        xmm1.f[0] = weight;
        const uint32_t ah = std::isnan(weight) ? 0x47 : weight < 0.0f ? 0x03 : weight > 0.0f ? 0x02 : 0x42;
        eax = (eax & 0xFFFF00FFu) | (ah << 8);
        if (ah != 0x42) return eax & ~0xFFu;
    }
    return (eax & ~0xFFu) | 1;
}

// seconds as whole milliseconds the game's way: x87 seconds * 1000 (0x83eb9c) at the game's precision, the CRT's
// rounding (0x1ef3fd) on the double, then _ftol
int32_t HudElem_SecondsToMs(float seconds) {
    const double ms = X87(double(seconds) * double(g(0x0083EB9C)));
    const uint64_t b = std::bit_cast<uint64_t>(ms);
    CallLeave(0x001EF3FD, {}, {uint32_t(b), uint32_t(b >> 32)});
    return int32_t(CallLeave(0x001F0BF4, {}, {}));
}

// HudElem_SetTimerKind: hud element index (0x94cc88, 0x7c bytes each) becomes a timer of a kind running for seconds:
// its fields cleared, the kind at +0, its time (+0x5c) cg.time 0x98540c plus the milliseconds. A time not above 0
// formats "time %g should be > 0" (unless kind 5) and goes on. The game keeps the milliseconds in its kind argument's
// slot (kind_slot). eax the time, ecx and edx as the calls leave them
void HudElem_SetTimerKind(uint32_t index, int32_t kind, float seconds, uint32_t kind_slot) {
    const uint32_t e = 0x0094CC88 + index * 0x7C;
    const int32_t ms = HudElem_SecondsToMs(seconds);
    kernel::W32(kind_slot, uint32_t(ms));
    if (ms <= 0 && kind != 5) {
        const double s = X87(double(ms) * double(g(0x0083EB4C)));
        const uint64_t b = std::bit_cast<uint64_t>(s);
        CallLeave(kVa, {}, {0x008323F4, uint32_t(b), uint32_t(b >> 32)});
    }
    for (uint32_t o : {0x30u, 0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x60u, 0x68u}) at<uint32_t>(e, o) = 0;
    at<int32_t>(e, 0) = kind;
    at<float>(e, 0x64) = 0.0f;
    const uint32_t time = title_global<uint32_t>(0x0098540C) + uint32_t(ms);
    at<uint32_t>(e, 0x5C) = time;
    t_ctx->eax = time;
}

// HudElem_SetShaderTimer: hud element index becomes a timer of a kind drawn with a shader (RE_RegisterShader of name,
// +0x38) of width and height (+0x30, +0x34): it runs for seconds (its time +0x5c, cg.time 0x98540c plus them) and
// fades over fade seconds (+0x60); its other fields cleared. eax, ecx, edx and xmm0 as the game leaves them
void HudElem_SetShaderTimer(uint32_t index, int32_t kind, uint32_t name, float seconds, float fade, uint32_t width,
                            uint32_t height) {
    const uint32_t e = 0x0094CC88 + index * 0x7C;
    const int32_t ms = HudElem_SecondsToMs(seconds);
    const int32_t fade_ms = HudElem_SecondsToMs(fade);
    const uint32_t shader = CallReg(&X86Context::edx, name, 0x0023EC30, {});
    for (uint32_t o : {0x3Cu, 0x40u, 0x44u, 0x48u, 0x68u}) at<uint32_t>(e, o) = 0;
    at<int32_t>(e, 0) = kind;
    at<uint32_t>(e, 0x38) = shader;
    at<int32_t>(e, 0x60) = fade_ms;
    at<float>(e, 0x64) = 0.0f;
    const uint32_t time = title_global<uint32_t>(0x0098540C) + uint32_t(ms);
    at<uint32_t>(e, 0x5C) = time;
    at<uint32_t>(e, 0x30) = width;
    at<uint32_t>(e, 0x34) = height;
    X86Context& c = *t_ctx;
    c.eax = width, c.ecx = height, c.edx = time;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
}

// HudElem_SubstituteLabel: a hud element's label (layout edi: +0x10 the text, +0x18 the value text) with its value put
// in place of the first "%s", into buffer (at most size - 1 characters, edx); the value text becomes the buffer, the
// text "", and the label's x offset (+0x14) is added into +0x1c and cleared. eax the length, ecx where the text was
// left off, xmm0 zero
uint32_t HudElem_SubstituteLabel(uint32_t size, uint32_t layout, uint32_t buffer) {
    const int32_t max = int32_t(size - 1);
    int32_t n = 0;
    uint32_t src = 0;
    if (max > 0) {
        for (;;) {
            const uint32_t text = at<uint32_t>(layout, 0x10);
            const uint8_t ch = at<uint8_t>(text, src);
            if (ch == 0) break;
            if (ch == '%' && at<uint8_t>(text, src + 1) == 's') {
                src += 2;
                break;
            }
            n++;
            at<uint8_t>(buffer, src) = ch;
            src++;
            if (n >= max) break;
        }
    }
    if (n < max) {
        for (uint32_t i = 0; n < max; i++) {
            const uint8_t ch = at<uint8_t>(at<uint32_t>(layout, 0x18), i);
            if (ch == 0) break;
            at<uint8_t>(buffer, uint32_t(n)) = ch;
            n++;
        }
        while (n < max) {
            const uint8_t ch = at<uint8_t>(at<uint32_t>(layout, 0x10), src);
            if (ch == 0) break;
            at<uint8_t>(buffer, uint32_t(n)) = ch;
            n++;
            src++;
        }
    }
    at<uint8_t>(buffer, uint32_t(n)) = 0;
    const float x = at<float>(layout, 0x1C) + at<float>(layout, 0x14);
    at<uint32_t>(layout, 0x18) = buffer;
    at<float>(layout, 0x1C) = x;
    at<uint32_t>(layout, 0x10) = 0x0082DFEB;
    at<float>(layout, 0x14) = 0.0f;
    X86Context& ctx = *t_ctx;
    ctx.ecx = src;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    return uint32_t(n);
}

// CG_CheckAmmo: the low ammo warning state (0x972eb4) from the player state (0x971aa8): the reserve ammo (+0x120 by
// each owned weapon's def +0x598; the weapons +0x400) of weapons 1 to the count (0x95f4d4) summed, 1000 each: 0 at 5000
// or more, 1 for some, 2 for none. The game skips it all when no weapon is owned, +0x404 is 0 and two words of its
// stack (a local never written and its return address) are 0, so in practice never: stack is the entry esp
void CG_CheckAmmo(uint32_t stack) {
    const uint32_t ps = title_global<uint32_t>(0x00971AA8);
    const uint32_t weapons = at<uint32_t>(ps, 0x400);
    if (weapons == 0 && at<uint32_t>(ps, 0x404) == 0 && kernel::R32(stack - 4) == 0 && kernel::R32(stack) == 0) return;
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    uint32_t sum = 0;
    for (int32_t i = 1; i < count; i++) {
        if (!(weapons & (1u << (i & 31)))) continue;
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(i) * 4);
        sum += at<uint32_t>(ps, 0x120 + at<uint32_t>(def, 0x598) * 4) * 1000u;
        if (Wrap(sum) >= 5000) {
            title_global<uint32_t>(0x00972EB4) = 0;
            return;
        }
    }
    title_global<uint32_t>(0x00972EB4) = sum != 0 ? 1 : 2;
}

// CG_DrawHudElemAlignedText: a hud element's text drawn (the renderer's text draw 0x928578) unless paused (0x95f919):
// the layout (eax: +0 x, +4 the left edge, +0xc the width, +0x20 font, +0x24 scale, +0x28 y base, +0x2c its last
// argument, +0x30 the colour) placed by the element's alignment (+0x18: 0 left, 1 centred, 2 right) from its +0x28
void CG_DrawHudElemAlignedText(uint32_t layout, uint32_t text, uint32_t elem) {
    if (title_global<uint8_t>(0x0095F919) != 0) return;
    const float base = at<float>(layout, 0x28);
    float offset;
    switch (at<uint32_t>(elem, 0x18)) {
    case 0: offset = at<float>(layout, 4); break;
    case 1:
        offset = at<float>(layout, 0x0C) - base;
        offset = offset * g(0x0083EB24);
        offset = offset + at<float>(layout, 4);
        break;
    case 2:
        offset = at<float>(layout, 0x0C) + at<float>(layout, 4);
        offset = offset - base;
        break;
    default: offset = 0.0f; break;
    }
    const float y = at<float>(layout, 0x28) + offset;
    t_ctx->eax = Call(title_global<uint32_t>(0x00928578),
                      {at<uint32_t>(layout, 0), Bits(y), at<uint32_t>(layout, 0x20), at<uint32_t>(layout, 0x24), layout + 0x30,
                       text, at<uint32_t>(layout, 0x2C), 0, 3});
}

// CG_ShareWeaponTagBModels: a weapon model's (esi) tags (+0x10 the count, +0x14 12-byte entries, the name first) and
// their brush models (+0x28 the count, +0x2c the models): the model of the last tag named "tag_b" (_stricmp) is given
// to every tag whose name starts with "tag_b" (_strnicmp, 5) and has none. An index past either count reads entry 0.
// eax the tag count
uint32_t CG_ShareWeaponTagBModels(uint32_t info) {
    const auto tag_name = [info](uint32_t i) {
        return at<uint32_t>(at<uint32_t>(info, 0x14), (i < at<uint32_t>(info, 0x10) ? i : 0) * 12);
    };
    const auto bmodel = [info](uint32_t i) -> uint32_t& {
        return at<uint32_t>(at<uint32_t>(info, 0x2C), (i < at<uint32_t>(info, 0x28) ? i : 0) * 4);
    };
    uint32_t shared = 0;
    for (int32_t i = 0; i < at<int32_t>(info, 0x10); i++) {
        if (Call(kStricmp, {tag_name(uint32_t(i)), 0x0083898C}) == 0) shared = bmodel(uint32_t(i));
    }
    if (shared == 0) return at<uint32_t>(info, 0x10);
    for (int32_t i = 0; i < at<int32_t>(info, 0x10); i++) {
        if (Call(0x001F1486, {tag_name(uint32_t(i)), 0x0083898C, 5}) != 0) continue;
        if (bmodel(uint32_t(i)) == 0) bmodel(uint32_t(i)) = shared;
    }
    return at<uint32_t>(info, 0x10);
}
}  // namespace

// the text in esi
DECOMP_FUNC(002775F0) {
    decomp::CG_SetObjectiveMessage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the index in eax
DECOMP_FUNC(0027ADE0) {
    decomp::CG_ParseObjective(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_DrawScreenBlackout(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(0x972F70u)));  // 00277E70 fld [0x00972F70]
    c.esp = c.esp - 0x10u;  // 00277E76 sub esp, 0x10
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00277E79 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00277E7F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00277E81 fstp st0
    if (da >= db) goto loc_00277ECB;  // 00277E83 jnb 0x00277ECB
    c.eax = R32(0x971AA8u);  // 00277E85 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_00277ECB;  // 00277E8C jz 0x00277ECB
    c.xmm[0] = X86Xmm{};  // 00277E8E xorps xmm0, xmm0
    Push(c, 0x43F00000u);  // 00277E91 push 0x43F00000
    Push(c, 0x44200000u);  // 00277E96 push 0x44200000
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00277E9B movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00277EA1 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00277EA7 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x972F70u));  // 00277EAD movss xmm0, dword ptr [0x00972F70]
    Push(c, 0x0u);  // 00277EB5 push 0x00
    Push(c, 0x0u);  // 00277EB7 push 0x00
    c.eax = c.esp + 0x10u;  // 00277EB9 lea eax, [esp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00277EBD movss [esp+0x1C], xmm0
    CallAt(c, 0x00277BD0, 0x00277EC8);  // 00277EC3 call 0x00277BD0
    c.esp = c.esp + 0x10u;  // 00277EC8 add esp, 0x10
loc_00277ECB:
    c.esp = c.esp + 0x10u;  // 00277ECB add esp, 0x10
    return Ret(c);  // 00277ECE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00277E70) { decomp::exact::CG_DrawScreenBlackout(ctx); }

DECOMP_FUNC(00277ED0) {
    decomp::CG_ScreenFade();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_SizeDown_f(X86Context& c) {
    c.eax = R32(0x94C1ACu);  // 0027BF50 mov eax, [0x0094C1AC]
    c.eax = c.eax + 0xFFFFFFF6u;  // 0027BF55 add eax, 0xFFFFFFF6
    Push(c, c.eax);  // 0027BF58 push eax
    Push(c, 0x82DED4u);  // 0027BF59 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027BF63);  // 0027BF5E call 0x002A93D0
    Push(c, 0x1u);  // 0027BF63 push 0x01
    Push(c, c.eax);  // 0027BF65 push eax
    Push(c, 0x83428Cu);  // 0027BF66 push 0x83428C
    CallAt(c, 0x0029C030, 0x0027BF70);  // 0027BF6B call 0x0029C030
    c.esp = c.esp + 0x14u;  // 0027BF70 add esp, 0x14
    return Ret(c);  // 0027BF73 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027BF50) { decomp::exact::CG_SizeDown_f(ctx); }

namespace decomp::exact {
static void CG_SizeUp_f(X86Context& c) {
    c.eax = R32(0x94C1ACu);  // 0027BF80 mov eax, [0x0094C1AC]
    c.eax = c.eax + 0xAu;  // 0027BF85 add eax, 0x0A
    Push(c, c.eax);  // 0027BF88 push eax
    Push(c, 0x82DED4u);  // 0027BF89 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027BF93);  // 0027BF8E call 0x002A93D0
    Push(c, 0x1u);  // 0027BF93 push 0x01
    Push(c, c.eax);  // 0027BF95 push eax
    Push(c, 0x83428Cu);  // 0027BF96 push 0x83428C
    CallAt(c, 0x0029C030, 0x0027BFA0);  // 0027BF9B call 0x0029C030
    c.esp = c.esp + 0x14u;  // 0027BFA0 add esp, 0x14
    return Ret(c);  // 0027BFA3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027BF80) { decomp::exact::CG_SizeUp_f(ctx); }

DECOMP_FUNC(0027C3F0) {
    decomp::CG_CalcVrect();
    decomp::ReturnCdecl(ctx);
}

// colour in eax, then x, y, w, h
DECOMP_FUNC(00277BD0) {
    decomp::CG_FillRect(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the weapon in edx; the answer in eax
DECOMP_FUNC(00276900) {
    ctx.eax = decomp::CG_HasWeapon(int32_t(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the slot in eax
namespace decomp::exact {
// the weapon slot (0..6) whose name (the table 0x8d23a8) the text is, ignoring case; 0 when none is
static void CG_WeaponSlotFromName(X86Context& c) {
    Push(c, c.esi);  // 002ACB40 push esi
    c.esi = 0u;  // 002ACB41 xor esi, esi
loc_002ACB43:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002ACB43 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002ACB4A push eax
    Push(c, c.edi);  // 002ACB4B push edi
    CallAt(c, 0x001F1443, 0x002ACB51);  // 002ACB4C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002ACB51 add esp, 0x08
    if (c.eax != 0) {  // 002ACB56 jz 0x002ACB62
        c.esi = c.esi + 1u;  // 002ACB58 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002ACB43;  // 002ACB5C jl 0x002ACB43
        c.eax = 0u;  // 002ACB5E xor eax, eax
        c.esi = Pop(c);  // 002ACB60 pop esi
        return Ret(c);  // 002ACB61 ret
    }
    c.eax = c.esi;  // 002ACB62 mov eax, esi
    c.esi = Pop(c);  // 002ACB64 pop esi
    return Ret(c);  // 002ACB65 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002ACB40) { decomp::exact::CG_WeaponSlotFromName(ctx); }

// the index in eax; the text in eax
DECOMP_FUNC(0027CC80) {
    ctx.eax = decomp::CG_GetHudElemText(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276B90) {
    decomp::CG_SaveViewModelAnimTrees();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h and the material on the stack, the angle in xmm0; eax as the renderer's quad left it
namespace decomp::exact {
static void CG_DrawRotatedPic(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 0027CF40 sub esp, 0x40
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED00u);  // 0027CF43 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECFCu);  // 0027CF4B mulss xmm0, [0x0083ECFC]
    Push(c, c.ecx);  // 0027CF53 push ecx
    c.ecx = c.esp + 0x4u;  // 0027CF54 lea ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 0027CF58 lea eax, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 0027CF5C movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0027CF66);  // 0027CF61 call 0x000110F0
    LoadSS(c, 2, R32(0x9758B8u));  // 0027CF66 movss xmm2, dword ptr [0x009758B8]
    LoadSS(c, 3, R32(0x9758BCu));  // 0027CF6E movss xmm3, dword ptr [0x009758BC]
    LoadSS(c, 4, R32(0x83EB24u));  // 0027CF76 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 6, R32(c.esp + 0x8u));  // 0027CF7E movss xmm6, dword ptr [esp+0x08]
    c.xmm[0] = c.xmm[2];  // 0027CF84 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x50u);  // 0027CF87 mulss xmm0, [esp+0x50]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x48u);  // 0027CF8D mulss xmm2, [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0027CF93 mulss xmm0, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0027CF97 addss xmm2, xmm0
    c.eax = R32(c.esp + 0x58u);  // 0027CF9B mov eax, [esp+0x58]
    c.xmm[1] = c.xmm[3];  // 0027CF9F movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x54u);  // 0027CFA2 mulss xmm1, [esp+0x54]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x4Cu);  // 0027CFA8 mulss xmm3, [esp+0x4C]
    c.xmm[7] = c.xmm[2];  // 0027CFAE movaps xmm7, xmm2
    c.xmm[2] = c.xmm[0];  // 0027CFB1 movaps xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 0027CFB4 mulss xmm0, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 0027CFB8 mulss xmm1, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 0027CFBC addss xmm3, xmm1
    c.xmm[4] = c.xmm[3];  // 0027CFC0 movaps xmm4, xmm3
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 0027CFC3 movss xmm3, dword ptr [esp+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0027CFC9 mulss xmm2, xmm3
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027CFCD movss [esp+0x18], xmm0
    c.xmm[5] = c.xmm[1];  // 0027CFD3 movaps xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[6].f[0];  // 0027CFD6 mulss xmm5, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027CFDA mulss xmm1, xmm3
    c.xmm[6] = c.xmm[2];  // 0027CFDE movaps xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(0x83EB20u);  // 0027CFE1 mulss xmm6, [0x0083EB20]
    c.xmm[3] = c.xmm[7];  // 0027CFE9 movaps xmm3, xmm7
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 0027CFEC subss xmm3, xmm6
    c.xmm[6] = c.xmm[0];  // 0027CFF0 movaps xmm6, xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 0027CFF3 movss xmm0, dword ptr [0x0083EB34]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0027CFFB mulss xmm6, xmm0
    W32(c.esp + 0xCu, c.xmm[7].u[0]);  // 0027CFFF movss [esp+0x0C], xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0xCu);  // 0027D005 addss xmm2, [esp+0x0C]
    c.xmm[7] = c.xmm[3];  // 0027D00B movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 0027D00E subss xmm7, xmm6
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0027D012 movss [esp+0x20], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027D018 mulss xmm1, xmm0
    W32(c.esp + 0x24u, c.xmm[7].u[0]);  // 0027D01C movss [esp+0x24], xmm7
    c.xmm[7] = c.xmm[5];  // 0027D022 movaps xmm7, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 0027D025 mulss xmm7, xmm0
    c.xmm[0] = c.xmm[7];  // 0027D029 movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0027D02C addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0027D030 addss xmm0, xmm4
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027D034 movss [esp+0x28], xmm0
    c.xmm[0] = c.xmm[2];  // 0027D03A movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0027D03D subss xmm0, xmm6
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027D041 movss [esp+0x2C], xmm0
    c.xmm[0] = c.xmm[5];  // 0027D047 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0027D04A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0027D04E movss xmm1, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0027D054 addss xmm0, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0027D058 subss xmm2, xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027D05C movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0027D062 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0027D068 movss [esp+0x34], xmm2
    Push(c, c.eax);  // 0027D06E push eax
    c.xmm[2] = c.xmm[0];  // 0027D06F movaps xmm2, xmm0
    c.ecx = c.esp + 0x28u;  // 0027D072 lea ecx, [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[5].f[0];  // 0027D076 addss xmm2, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0027D07A addss xmm0, xmm7
    Push(c, 0x839A3Cu);  // 0027D07E push 0x839A3C
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 0027D083 addss xmm2, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0027D087 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0027D08B addss xmm0, xmm4
    Push(c, c.ecx);  // 0027D08F push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0027D090 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 0027D096 movss [esp+0x48], xmm3
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0027D09C movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92853Cu), 0x0027D0A8);  // 0027D0A2 call [0x0092853C]
    c.esp = c.esp + 0x50u;  // 0027D0A8 add esp, 0x50
    return Ret(c);  // 0027D0AB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027CF40) { decomp::exact::CG_DrawRotatedPic(ctx); }

namespace decomp::exact {
static void CG_PrevWeapon_f(X86Context& c) {
    c.eax = R32(0x971AA8u);  // 0027E0D0 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027E127;  // 0027E0D7 jz 0x0027E127
    c.eax = R32(0x97257Cu);  // 0027E0D9 mov eax, [0x0097257C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027E127;  // 0027E0E1 jnz 0x0027E127
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_0027E127;  // 0027E0ED jnz 0x0027E127
    c.eax = R32(0x97253Cu);  // 0027E0EF mov eax, [0x0097253C]
    c.edx = R32(0x94C23Cu);  // 0027E0F4 mov edx, [0x0094C23C]
    c.ecx = c.eax;  // 0027E0FA mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 0027E0FC sub ecx, edx
    if (int32_t(c.ecx) < int32_t(R32(0x94ABB4u))) goto loc_0027E127;  // 0027E104 jl 0x0027E127
    Push(c, c.eax);  // 0027E106 push eax
    Push(c, 0x82DED4u);  // 0027E107 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027E111);  // 0027E10C call 0x002A93D0
    Push(c, 0x94C230u);  // 0027E111 push 0x94C230
    CallAt(c, 0x0029FE40, 0x0027E11B);  // 0027E116 call 0x0029FE40
    Push(c, 0x0u);  // 0027E11B push 0x00
    Push(c, 0x0u);  // 0027E11D push 0x00
    CallAt(c, 0x0027DCB0, 0x0027E124);  // 0027E11F call 0x0027DCB0
    c.esp = c.esp + 0x14u;  // 0027E124 add esp, 0x14
loc_0027E127:
    return Ret(c);  // 0027E127 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027E0D0) { decomp::exact::CG_PrevWeapon_f(ctx); }

namespace decomp::exact {
static void CG_NextWeapon_f(X86Context& c) {
    c.eax = R32(0x971AA8u);  // 0027E130 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027E187;  // 0027E137 jz 0x0027E187
    c.eax = R32(0x97257Cu);  // 0027E139 mov eax, [0x0097257C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027E187;  // 0027E141 jnz 0x0027E187
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_0027E187;  // 0027E14D jnz 0x0027E187
    c.eax = R32(0x97253Cu);  // 0027E14F mov eax, [0x0097253C]
    c.edx = R32(0x94C23Cu);  // 0027E154 mov edx, [0x0094C23C]
    c.ecx = c.eax;  // 0027E15A mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 0027E15C sub ecx, edx
    if (int32_t(c.ecx) < int32_t(R32(0x94ABB4u))) goto loc_0027E187;  // 0027E164 jl 0x0027E187
    Push(c, c.eax);  // 0027E166 push eax
    Push(c, 0x82DED4u);  // 0027E167 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027E171);  // 0027E16C call 0x002A93D0
    Push(c, 0x94C230u);  // 0027E171 push 0x94C230
    CallAt(c, 0x0029FE40, 0x0027E17B);  // 0027E176 call 0x0029FE40
    Push(c, 0x0u);  // 0027E17B push 0x00
    Push(c, 0x1u);  // 0027E17D push 0x01
    CallAt(c, 0x0027DCB0, 0x0027E184);  // 0027E17F call 0x0027DCB0
    c.esp = c.esp + 0x14u;  // 0027E184 add esp, 0x14
loc_0027E187:
    return Ret(c);  // 0027E187 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027E130) { decomp::exact::CG_NextWeapon_f(ctx); }

namespace decomp::exact {
// "weapon <name or number>": the weapon of that name (its hash looked up), else the number, selected
static void CG_Weapon_f(X86Context& c) {
    c.eax = R32(0x971AA8u);  // 0027C220 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027C28B;  // 0027C227 jz 0x0027C28B
    c.eax = R32(0x97257Cu);  // 0027C229 mov eax, [0x0097257C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027C28B;  // 0027C231 jnz 0x0027C28B
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_0027C28B;  // 0027C23D jnz 0x0027C28B
    Push(c, c.esi);  // 0027C23F push esi
    c.eax = 0x1u;  // 0027C240 mov eax, 0x01
    CallAt(c, 0x002794B0, 0x0027C24A);  // 0027C245 call 0x002794B0
    if (c.eax == 0) goto loc_0027C263;  // 0027C24C jz 0x0027C263
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0027C263;  // 0027C251 jz 0x0027C263
    c.edx = c.eax;  // 0027C253 mov edx, eax
    CallAt(c, 0x00292FE0, 0x0027C25A);  // 0027C255 call 0x00292FE0
    c.esi = c.eax;  // 0027C25A mov esi, eax
    CallAt(c, 0x002ACB00, 0x0027C261);  // 0027C25C call 0x002ACB00
    goto loc_0027C265;  // 0027C261 jmp 0x0027C265
loc_0027C263:
    SetLow8(c.eax, 0u);  // 0027C263 xor al, al
loc_0027C265:
    c.eax = (c.eax & 0xFF);  // 0027C265 movzx eax, al
    if (c.eax == 0) {  // 0027C26A jnz 0x0027C283
        c.eax = 0x1u;  // 0027C26C mov eax, 0x01
        CallAt(c, 0x002794B0, 0x0027C276);  // 0027C271 call 0x002794B0
        Push(c, c.eax);  // 0027C276 push eax
        CallAt(c, 0x001EEB81, 0x0027C27C);  // 0027C277 call 0x001EEB81
        c.esp = c.esp + 0x4u;  // 0027C27C add esp, 0x04
        if (c.eax == 0) goto loc_0027C28A;  // 0027C281 jz 0x0027C28A
    }
    c.esi = c.eax;  // 0027C283 mov esi, eax
    CallAt(c, 0x002CDE20, 0x0027C28A);  // 0027C285 call 0x002CDE20
loc_0027C28A:
    c.esi = Pop(c);  // 0027C28A pop esi
loc_0027C28B:
    return Ret(c);  // 0027C28B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C220) { decomp::exact::CG_Weapon_f(ctx); }

namespace decomp::exact {
// "weapalt": the current weapon's (0x00947fa4) alternate (def +0x718) if the player has it; without one a message
static void CG_AltWeapon_f(X86Context& c) {
    c.eax = R32(0x971AA8u);  // 0027E190 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027E206;  // 0027E197 jz 0x0027E206
    c.eax = R32(0x97257Cu);  // 0027E199 mov eax, [0x0097257C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027E206;  // 0027E1A1 jnz 0x0027E206
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_0027E206;  // 0027E1AD jnz 0x0027E206
    c.eax = R32(0x97253Cu);  // 0027E1AF mov eax, [0x0097253C]
    c.edx = R32(0x94C23Cu);  // 0027E1B4 mov edx, [0x0094C23C]
    c.ecx = R32(0x94ABB4u);  // 0027E1BA mov ecx, [0x0094ABB4]
    c.eax = c.eax - c.edx;  // 0027E1C0 sub eax, edx
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0027E206;  // 0027E1C4 jl 0x0027E206
    c.ecx = R32(0x947FA4u);  // 0027E1C6 mov ecx, [0x00947FA4]
    c.edx = R32(0x95F4D8u);  // 0027E1CC mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 0027E1D2 mov eax, [edx+ecx*4]
    Push(c, c.esi);  // 0027E1D5 push esi
    c.esi = R32(c.eax + 0x718u);  // 0027E1D6 mov esi, [eax+0x718]
    if (c.esi == 0) {  // 0027E1DE jnz 0x0027E1F5
        Push(c, c.esi);  // 0027E1E0 push esi
        Push(c, 0x838B84u);  // 0027E1E1 push 0x838B84
        Push(c, 0x838794u);  // 0027E1E6 push 0x838794
        CallAt(c, 0x002D03C0, 0x0027E1F0);  // 0027E1EB call 0x002D03C0
        c.esp = c.esp + 0xCu;  // 0027E1F0 add esp, 0x0C
        c.esi = Pop(c);  // 0027E1F3 pop esi
        return Ret(c);  // 0027E1F4 ret
    }
    c.edx = c.esi;  // 0027E1F5 mov edx, esi
    CallAt(c, 0x00276900, 0x0027E1FC);  // 0027E1F7 call 0x00276900
    if (c.eax != 0) {  // 0027E1FE jz 0x0027E205
        CallAt(c, 0x002CDE20, 0x0027E205);  // 0027E200 call 0x002CDE20
    }
    c.esi = Pop(c);  // 0027E205 pop esi
loc_0027E206:
    return Ret(c);  // 0027E206 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027E190) { decomp::exact::CG_AltWeapon_f(ctx); }

// the count in eax
DECOMP_FUNC(0027A240) {
    ctx.eax = decomp::CG_GetGrenadeAmmoCount();
    decomp::ReturnCdecl(ctx);
}

// the anim tree in esi, the weapon in edi; the answer in al
DECOMP_FUNC(00276C70) {
    ctx.eax = decomp::CG_ViewWeaponAnimsFinished(ctx.esi, ctx.edi, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the def in eax
DECOMP_FUNC(002BC750) {
    ctx.eax = decomp::CG_GetCurrentWeaponDef();
    decomp::ReturnCdecl(ctx);
}

// the fraction's float in ecx; the answer in eax
DECOMP_FUNC(002765F0) {
    ctx.eax = decomp::CG_GetAdsOverlayFraction(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax (ecx 0 and xmm0 cleared after, as the game's code leaves them)
DECOMP_FUNC(002F6080) {
    decomp::HudElem_SetDefaults(ctx.eax);
    ctx.ecx = 0;
    ctx.xmm[0] = X86Xmm{};
    decomp::ReturnCdecl(ctx);
}

// the index in eax (ecx the element or past the last, edx 0, xmm0 cleared when one was found)
DECOMP_FUNC(002F6160) {
    const int32_t index = decomp::HudElem_Alloc();
    ctx.eax = uint32_t(index), ctx.edx = 0;
    if (index >= 0) {
        ctx.ecx = 0x0094CC88 + uint32_t(index) * 0x7C;
        ctx.xmm[0] = X86Xmm{};
    } else {
        ctx.ecx = 16 * 0x7C;
    }
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024AD30) {
    decomp::HudElem_ClearAll();
    ctx.eax = 0, ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00284B90) {
    ctx.eax = decomp::CG_DrawHudElems();
    decomp::ReturnCdecl(ctx);
}

// the rumble system in edx, the id on the stack (ret 4); the answer in al
DECOMP_FUNC(00298C50) {
    ctx.eax = decomp::Rumble_IsActive(ctx.edx, decomp::Arg(ctx, 0), ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// the weapon in esi; eax 1 when selected
DECOMP_FUNC(002CDE20) {
    ctx.eax = decomp::CG_SelectWeapon(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the anim tree in ecx; the answer in al
DECOMP_FUNC(00276BD0) {
    ctx.eax = decomp::CG_ViewWeaponAnimsInactive(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx, ctx.xmm[1]);
    ctx.xmm[0] = X86Xmm{};
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// "weaponslot <name or 1..6>": the weapon in that inventory slot (0x00972948), if the player has it
static void CG_WeaponSlot_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x971AA8u);  // 0027C170 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027C21C;  // 0027C177 jz 0x0027C21C
    c.eax = R32(0x97257Cu);  // 0027C17D mov eax, [0x0097257C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027C21C;  // 0027C185 jnz 0x0027C21C
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_0027C21C;  // 0027C195 jnz 0x0027C21C
    c.eax = R32(0x97253Cu);  // 0027C19B mov eax, [0x0097253C]
    c.edx = R32(0x94ABB4u);  // 0027C1A0 mov edx, [0x0094ABB4]
    Push(c, c.esi);  // 0027C1A6 push esi
    c.esi = R32(0x94C23Cu);  // 0027C1A7 mov esi, [0x0094C23C]
    c.ecx = c.eax;  // 0027C1AD mov ecx, eax
    c.ecx = c.ecx - c.esi;  // 0027C1AF sub ecx, esi
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0027C21B;  // 0027C1B3 jl 0x0027C21B
    Push(c, c.edi);  // 0027C1B5 push edi
    Push(c, c.eax);  // 0027C1B6 push eax
    Push(c, 0x82DED4u);  // 0027C1B7 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027C1C1);  // 0027C1BC call 0x002A93D0
    Push(c, 0x94C230u);  // 0027C1C1 push 0x94C230
    CallAt(c, 0x0029FE40, 0x0027C1CB);  // 0027C1C6 call 0x0029FE40
    c.esp = c.esp + 0xCu;  // 0027C1CB add esp, 0x0C
    c.eax = 0x1u;  // 0027C1CE mov eax, 0x01
    CallAt(c, 0x002794B0, 0x0027C1D8);  // 0027C1D3 call 0x002794B0
    c.edi = c.eax;  // 0027C1D8 mov edi, eax
    CallAt(c, 0x002ACB40, 0x0027C1DF);  // 0027C1DA call 0x002ACB40
    ua = c.eax;
    c.edi = Pop(c);  // 0027C1E1 pop edi
    if (ua == 0) {  // 0027C1E2 jnz 0x0027C1F9
        c.eax = 0x1u;  // 0027C1E4 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x0027C1EE);  // 0027C1E9 call 0x002794B0
        Push(c, c.eax);  // 0027C1EE push eax
        CallAt(c, 0x001EEB81, 0x0027C1F4);  // 0027C1EF call 0x001EEB81
        c.esp = c.esp + 0x4u;  // 0027C1F4 add esp, 0x04
    }
    if (int32_t(c.eax) <= 0) goto loc_0027C21B;  // 0027C1F9 jle 0x0027C21B
    if (int32_t(c.eax) >= int32_t(0x7u)) goto loc_0027C21B;  // 0027C1FE jnl 0x0027C21B
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x972948u)))));  // 0027C200 movsx esi, byte ptr [eax+0x972948]
    if (c.esi == 0) goto loc_0027C21B;  // 0027C209 jz 0x0027C21B
    c.edx = c.esi;  // 0027C20B mov edx, esi
    CallAt(c, 0x00276900, 0x0027C212);  // 0027C20D call 0x00276900
    if (c.eax == 0) goto loc_0027C21B;  // 0027C214 jz 0x0027C21B
    CallAt(c, 0x002CDE20, 0x0027C21B);  // 0027C216 call 0x002CDE20
loc_0027C21B:
    c.esi = Pop(c);  // 0027C21B pop esi
loc_0027C21C:
    return Ret(c);  // 0027C21C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C170) { decomp::exact::CG_WeaponSlot_f(ctx); }

// forward in eax, need_ammo in ebx; eax 1 when a weapon was selected
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void CG_CycleWeaponSlot(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.ebp);  // 0027C062 push ebp
    Push(c, c.esi);  // 0027C063 push esi
    Push(c, c.edi);  // 0027C064 push edi
    if (ua != 0) {  // 0027C065 jz 0x0027C070
        c.esi = 0x1u;  // 0027C067 mov esi, 0x01
        c.ecx = c.esi;  // 0027C06C mov ecx, esi
        goto loc_0027C078;  // 0027C06E jmp 0x0027C078
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 0027C070 or esi, 0xFFFFFFFF
    c.ecx = 0x6u;  // 0027C073 mov ecx, 0x06
loc_0027C078:
    c.edi = R32(0x929CD0u);  // 0027C078 mov edi, [0x00929CD0]
    c.edx = R32(0x95F4D8u);  // 0027C07E mov edx, [0x0095F4D8]
loc_0027C084:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x972948u)));  // 0027C084 mov al, byte ptr [ecx+0x972948]
    if ((c.eax & 0xFF) == 0) goto loc_0027C0C0;  // 0027C08C jz 0x0027C0C0
    c.ebp = R32(c.edi + 0x20u);  // 0027C08E mov ebp, [edi+0x20]
    if (c.ebp != 0) {  // 0027C093 jz 0x0027C09A
        if (c.ecx == 0x4u) goto loc_0027C0C0;  // 0027C098 jz 0x0027C0C0
    }
    if (c.ebx == 0) goto loc_0027C0CF;  // 0027C09C jz 0x0027C0CF
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0027C09E movsx eax, al
    c.eax = R32(c.edx + c.eax * 4);  // 0027C0A1 mov eax, [edx+eax*4]
    c.ebp = R32(c.eax + 0x5A0u);  // 0027C0A4 mov ebp, [eax+0x5A0]
    c.eax = R32(c.eax + 0x598u);  // 0027C0AA mov eax, [eax+0x598]
    c.ebp = R32(c.ebp * 4 + 0x9727D0u);  // 0027C0B0 mov ebp, [ebp*4+0x9727D0]
    c.ebp = c.ebp + R32(c.eax * 4 + 0x972660u);  // 0027C0B7 add ebp, [eax*4+0x972660]
    if (c.ebp != 0) goto loc_0027C0CF;  // 0027C0BE jnz 0x0027C0CF
loc_0027C0C0:
    c.ecx = c.ecx + c.esi;  // 0027C0C0 add ecx, esi
    if (c.ecx != 0) {  // 0027C0C2 jz 0x0027C0C9
        if (c.ecx != 0x7u) goto loc_0027C084;  // 0027C0C7 jnz 0x0027C084
    }
    c.edi = Pop(c);  // 0027C0C9 pop edi
    c.esi = Pop(c);  // 0027C0CA pop esi
    c.eax = 0u;  // 0027C0CB xor eax, eax
    c.ebp = Pop(c);  // 0027C0CD pop ebp
    return Ret(c);  // 0027C0CE ret
loc_0027C0CF:
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x972948u)))));  // 0027C0CF movsx esi, byte ptr [ecx+0x972948]
    CallAt(c, 0x002CDE20, 0x0027C0DB);  // 0027C0D6 call 0x002CDE20
    c.edi = Pop(c);  // 0027C0DB pop edi
    c.esi = Pop(c);  // 0027C0DC pop esi
    c.eax = 0x1u;  // 0027C0DD mov eax, 0x01
    c.ebp = Pop(c);  // 0027C0E2 pop ebp
    return Ret(c);  // 0027C0E3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C060) { decomp::exact::CG_CycleWeaponSlot(ctx); }

namespace decomp::exact {
// the view model anim trees of every weapon in use (0x0097606c, 0xc4 bytes each, +0x84 set) registered (0x002832b0)
// and started (0x002c3ae0 of the tree's first word); a weapon without one is a Com_Error (ERR_DROP). eax: the weapon
// count as last read
static void CG_LoadViewModelAnimTrees(X86Context& c) {
    c.eax = R32(0x95F4D4u);  // 00285DA0 mov eax, [0x0095F4D4]
    Push(c, c.edi);  // 00285DA5 push edi
    c.edi = 0x1u;  // 00285DA6 mov edi, 0x01
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00285DFD;  // 00285DAD jl 0x00285DFD
    Push(c, c.esi);  // 00285DAF push esi
    c.esi = 0x97606Cu;  // 00285DB0 mov esi, 0x97606C
loc_00285DB5:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x84u)));  // 00285DB5 mov al, byte ptr [esi+0x84]
    if ((c.eax & 0xFF) != 0) {  // 00285DBD jz 0x00285DEC
        Push(c, c.edi);  // 00285DBF push edi
        CallAt(c, 0x002832B0, 0x00285DC5);  // 00285DC0 call 0x002832B0
        c.eax = R32(c.esi);  // 00285DC5 mov eax, [esi]
        c.esp = c.esp + 0x4u;  // 00285DC7 add esp, 0x04
        if (c.eax == 0) {  // 00285DCC jnz 0x00285DDD
            Push(c, 0x8387C4u);  // 00285DCE push 0x8387C4
            Push(c, 0x1u);  // 00285DD3 push 0x01
            CallAt(c, 0x002938F0, 0x00285DDA);  // 00285DD5 call 0x002938F0
            c.esp = c.esp + 0x8u;  // 00285DDA add esp, 0x08
        }
        c.eax = R32(c.esi);  // 00285DDD mov eax, [esi]
        c.ecx = R32(c.eax);  // 00285DDF mov ecx, [eax]
        Push(c, 0x0u);  // 00285DE1 push 0x00
        Push(c, c.ecx);  // 00285DE3 push ecx
        CallAt(c, 0x002C3AE0, 0x00285DE9);  // 00285DE4 call 0x002C3AE0
        c.esp = c.esp + 0x8u;  // 00285DE9 add esp, 0x08
    }
    c.eax = R32(0x95F4D4u);  // 00285DEC mov eax, [0x0095F4D4]
    c.edi = c.edi + 1u;  // 00285DF1 inc edi
    c.esi = c.esi + 0xC4u;  // 00285DF2 add esi, 0xC4
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_00285DB5;  // 00285DFA jle 0x00285DB5
    c.esi = Pop(c);  // 00285DFC pop esi
loc_00285DFD:
    c.edi = Pop(c);  // 00285DFD pop edi
    return Ret(c);  // 00285DFE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00285DA0) { decomp::exact::CG_LoadViewModelAnimTrees(ctx); }

// the index in eax; kind and seconds on the stack
DECOMP_FUNC(002FB500) {
    decomp::HudElem_SetTimerKind(ctx.eax, int32_t(decomp::Arg(ctx, 0)), decomp::ArgF(ctx, 1), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; kind, name, seconds, fade, width and height on the stack
DECOMP_FUNC(00301D30) {
    using decomp::Arg;
    decomp::HudElem_SetShaderTimer(ctx.eax, int32_t(Arg(ctx, 0)), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                   Arg(ctx, 4), Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// forward in eax; need ammo on the stack
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void CG_CycleOwnedWeapon(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.ebx);  // 0027BFB2 push ebx
    Push(c, c.ebp);  // 0027BFB3 push ebp
    Push(c, c.esi);  // 0027BFB4 push esi
    Push(c, c.edi);  // 0027BFB5 push edi
    if (ua != 0) {  // 0027BFB6 jz 0x0027BFC1
        c.ebp = 0x1u;  // 0027BFB8 mov ebp, 0x01
        c.ebx = c.ebp;  // 0027BFBD mov ebx, ebp
        goto loc_0027BFD0;  // 0027BFBF jmp 0x0027BFD0
    }
    c.ebx = R32(0x95F4D4u);  // 0027BFC1 mov ebx, [0x0095F4D4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0027BFC7 or ebp, 0xFFFFFFFF
    c.ebx = c.ebx;  // 0027BFCA lea ebx, [ebx]
loc_0027BFD0:
    c.ecx = c.ebx;  // 0027BFD0 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 0027BFD2 and ecx, 0x1F
    c.eax = 0x1u;  // 0027BFD5 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0027BFDA shl eax, cl
    c.ecx = c.ebx;  // 0027BFDC mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0027BFDE sar ecx, 0x05
    if ((R32(c.ecx * 4 + 0x972940u) & c.eax) == 0) goto loc_0027C049;  // 0027BFE8 jz 0x0027C049
    Push(c, 0x1u);  // 0027BFEA push 0x01
    Push(c, c.ebx);  // 0027BFEC push ebx
    c.edi = 0x972550u;  // 0027BFED mov edi, 0x972550
    CallAt(c, 0x002B5400, 0x0027BFF7);  // 0027BFF2 call 0x002B5400
    c.esp = c.esp + 0x8u;  // 0027BFF7 add esp, 0x08
    if (c.eax != 0) goto loc_0027C049;  // 0027BFFC jnz 0x0027C049
    c.ecx = c.ebx;  // 0027BFFE mov ecx, ebx
    c.esi = c.edi;  // 0027C000 mov esi, edi
    CallAt(c, 0x002B52B0, 0x0027C007);  // 0027C002 call 0x002B52B0
    if (c.eax != 0) goto loc_0027C049;  // 0027C009 jnz 0x0027C049
    c.eax = R32(c.esp + 0x14u);  // 0027C00B mov eax, [esp+0x14]
    if (c.eax != 0) {  // 0027C011 jz 0x0027C038
        c.edx = R32(0x95F4D8u);  // 0027C013 mov edx, [0x0095F4D8]
        c.eax = R32(c.edx + c.ebx * 4);  // 0027C019 mov eax, [edx+ebx*4]
        c.ecx = R32(c.eax + 0x5A0u);  // 0027C01C mov ecx, [eax+0x5A0]
        c.edx = R32(c.eax + 0x598u);  // 0027C022 mov edx, [eax+0x598]
        c.eax = R32(c.ecx * 4 + 0x9727D0u);  // 0027C028 mov eax, [ecx*4+0x9727D0]
        c.eax = c.eax + R32(c.edx * 4 + 0x972660u);  // 0027C02F add eax, [edx*4+0x972660]
        if (c.eax == 0) goto loc_0027BFD0;  // 0027C036 jz 0x0027BFD0
    }
    c.esi = c.ebx;  // 0027C038 mov esi, ebx
    CallAt(c, 0x002CDE20, 0x0027C03F);  // 0027C03A call 0x002CDE20
    c.edi = Pop(c);  // 0027C03F pop edi
    c.esi = Pop(c);  // 0027C040 pop esi
    c.ebp = Pop(c);  // 0027C041 pop ebp
    c.eax = 0x1u;  // 0027C042 mov eax, 0x01
    c.ebx = Pop(c);  // 0027C047 pop ebx
    return Ret(c);  // 0027C048 ret
loc_0027C049:
    c.ebx = c.ebx + c.ebp;  // 0027C049 add ebx, ebp
    if (c.ebx != 0) {  // 0027C04B jz 0x0027C059
        if (c.ebx != R32(0x95F4D4u)) goto loc_0027BFD0;  // 0027C053 jnz 0x0027BFD0
    }
    c.edi = Pop(c);  // 0027C059 pop edi
    c.esi = Pop(c);  // 0027C05A pop esi
    c.ebp = Pop(c);  // 0027C05B pop ebp
    c.eax = 0u;  // 0027C05C xor eax, eax
    c.ebx = Pop(c);  // 0027C05E pop ebx
    return Ret(c);  // 0027C05F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027BFB0) { decomp::exact::CG_CycleOwnedWeapon(ctx); }

// the size in edx, the layout in edi, the buffer on the stack
DECOMP_FUNC(00275B60) {
    ctx.eax = decomp::HudElem_SubstituteLabel(ctx.edx, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// no arguments (the game reads two words of its stack, see above)
DECOMP_FUNC(002793F0) {
    decomp::CG_CheckAmmo(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the layout in eax; the text and the element on the stack
DECOMP_FUNC(00277700) {
    decomp::CG_DrawHudElemAlignedText(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the weapon model in esi
DECOMP_FUNC(00278D80) {
    ctx.eax = decomp::CG_ShareWeaponTagBModels(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// AtExit_ReleaseScriptString_975810: at exit, the HUD's objective message (a script string at 0x975810) released by
// the game's jmp to ScriptString_Release (ecx the string), at the caller's depth: its return address in the dead
// return slot, put back after; eax, ecx and edx as the release leaves them
DECOMP_FUNC(00379B20) {
    const uint32_t return_slot = kernel::R32(ctx.esp);
    ctx.esp += 4;
    decomp::CallLeave(0x0011D640, {{&X86Context::ecx, 0x00975810}}, {});
    ctx.esp -= 4;
    kernel::W32(ctx.esp, return_slot);
    decomp::ReturnCdecl(ctx);
}

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_TimeSeconds (002A7D80): the client time (0x97253C) in seconds, in xmm0
void CG_TimeSeconds(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    return Ret(c);
}

// Table_GetWord4D8 (002ACC00): entry ecx of the table at 0x95F4D8 (in: ECX)
void Table_GetWord4D8(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.eax = R32(c.eax + c.ecx * 4);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A7D80) { decomp::CG_TimeSeconds(ctx); }
DECOMP_FUNC(002ACC00) { decomp::Table_GetWord4D8(ctx); }

// ---- from loc_text.cpp ----
// The localized text's character count, decompiled: the characters a string draws, a double-byte character of the
// Asian languages counted once and colour codes not at all; and the localization cvars made at start up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

bool In(uint8_t v, uint8_t lo, uint8_t hi) { return v >= lo && v <= hi; }

// Loc_CountChars: the characters of a string (edx) drawn: with double-byte text on (0x93e750) and the language
// (0x93f7fc's +0x20) 8 to 11 (GB2312, Big5, Shift-JIS, KS X 1001), a lead and trail byte in that encoding's ranges
// count as one; "^" and a digit (a colour code) and line ends are not counted. ecx the last character (or the
// colour digit), edx the string's end
int32_t Loc_CountChars(uint32_t text) {
    X86Context& c = *t_ctx;
    int32_t count = 0;
    if (text == 0 || kernel::G<uint8_t>(text) == 0) return 0;
    const uint32_t language_cvar = title_global<uint32_t>(0x0093F7FC);
    const uint32_t double_byte = title_global<uint32_t>(0x0093E750);
    uint32_t p = text;
    uint32_t ch = c.ecx;
    do {
        const uint8_t a = kernel::G<uint8_t>(p);
        const uint8_t b = kernel::G<uint8_t>(p + 1);
        bool pair = false;
        if (double_byte != 0) {
            switch (at<uint32_t>(language_cvar, 0x20)) {
            case 8: pair = In(a, 0xB0, 0xC8) && b > 0xA0 && b < 0xFF; break;
            case 9: pair = (In(a, 0xA1, 0xC6) || In(a, 0xC9, 0xF9)) && (In(b, 0x40, 0x7E) || In(b, 0xA1, 0xFE)); break;
            case 10: pair = (In(a, 0x81, 0x9F) || In(a, 0xE0, 0xEF)) && (In(b, 0x40, 0x7E) || In(b, 0x80, 0xFC)); break;
            case 11: pair = In(a, 0xA1, 0xF7) && b > 0xA0 && b < 0xFF; break;
            default: break;
            }
        }
        if (pair) {
            ch = (uint32_t(a) << 8) + b;
            p += 2;
        } else {
            ch = a;
            p += 1;
        }
        if (ch == 0x5E) {
            const int8_t next = kernel::G<int8_t>(p);
            if (p != 0) ch = uint8_t(next);
            if (p != 0 && next != 0x5E && next >= 0x30 && next <= 0x39) {
                p++;
                continue;
            }
            count++;
        } else if (ch != 0x0A && ch != 0x0D) {
            count++;
        }
    } while (kernel::G<uint8_t>(p) != 0);
    c.ecx = ch;
    c.edx = p;
    return count;
}
}  // namespace
}  // namespace

// the string in edx
DECOMP_FUNC(002C0120) {
    ctx.eax = uint32_t(decomp::Loc_CountChars(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_EmptyUnused_275780 (00275780)
void CG_EmptyUnused_275780(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275880 (00275880)
void CG_EmptyUnused_275880(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275890 (00275890)
void CG_EmptyUnused_275890(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275910 (00275910)
void CG_EmptyUnused_275910(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275920 (00275920)
void CG_EmptyUnused_275920(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275930 (00275930)
void CG_EmptyUnused_275930(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275940 (00275940)
void CG_EmptyUnused_275940(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275980 (00275980)
void CG_EmptyUnused_275980(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275990 (00275990)
void CG_EmptyUnused_275990(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2759B0 (002759B0)
void CG_EmptyUnused_2759B0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2759E0 (002759E0)
void CG_EmptyUnused_2759E0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2759F0 (002759F0)
void CG_EmptyUnused_2759F0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275D70 (00275D70)
void CG_EmptyUnused_275D70(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275D80 (00275D80)
void CG_EmptyUnused_275D80(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275D90 (00275D90)
void CG_EmptyUnused_275D90(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275DA0 (00275DA0)
void CG_EmptyUnused_275DA0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E00 (00275E00)
void CG_EmptyUnused_275E00(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E10 (00275E10)
void CG_EmptyUnused_275E10(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E20 (00275E20)
void CG_EmptyUnused_275E20(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E30 (00275E30)
void CG_EmptyUnused_275E30(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E40 (00275E40)
void CG_EmptyUnused_275E40(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275EC0 (00275EC0)
void CG_EmptyUnused_275EC0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_276490 (00276490)
void CG_EmptyUnused_276490(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2764A0 (002764A0)
void CG_EmptyUnused_2764A0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2764B0 (002764B0)
void CG_EmptyUnused_2764B0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2765A0 (002765A0)
void CG_EmptyUnused_2765A0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2766C0 (002766C0)
void CG_EmptyUnused_2766C0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_277960 (00277960)
void CG_EmptyUnused_277960(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_279FF0 (00279FF0)
void CG_EmptyUnused_279FF0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2AD870 (002AD870)
void CG_EmptyUnused_2AD870(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2AD880 (002AD880)
void CG_EmptyUnused_2AD880(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2AD890 (002AD890)
void CG_EmptyUnused_2AD890(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00275780) { decomp::CG_EmptyUnused_275780(ctx); }
DECOMP_FUNC(00275880) { decomp::CG_EmptyUnused_275880(ctx); }
DECOMP_FUNC(00275890) { decomp::CG_EmptyUnused_275890(ctx); }
DECOMP_FUNC(00275910) { decomp::CG_EmptyUnused_275910(ctx); }
DECOMP_FUNC(00275920) { decomp::CG_EmptyUnused_275920(ctx); }
DECOMP_FUNC(00275930) { decomp::CG_EmptyUnused_275930(ctx); }
DECOMP_FUNC(00275940) { decomp::CG_EmptyUnused_275940(ctx); }
DECOMP_FUNC(00275980) { decomp::CG_EmptyUnused_275980(ctx); }
DECOMP_FUNC(00275990) { decomp::CG_EmptyUnused_275990(ctx); }
DECOMP_FUNC(002759B0) { decomp::CG_EmptyUnused_2759B0(ctx); }
DECOMP_FUNC(002759E0) { decomp::CG_EmptyUnused_2759E0(ctx); }
DECOMP_FUNC(002759F0) { decomp::CG_EmptyUnused_2759F0(ctx); }
DECOMP_FUNC(00275D70) { decomp::CG_EmptyUnused_275D70(ctx); }
DECOMP_FUNC(00275D80) { decomp::CG_EmptyUnused_275D80(ctx); }
DECOMP_FUNC(00275D90) { decomp::CG_EmptyUnused_275D90(ctx); }
DECOMP_FUNC(00275DA0) { decomp::CG_EmptyUnused_275DA0(ctx); }
DECOMP_FUNC(00275E00) { decomp::CG_EmptyUnused_275E00(ctx); }
DECOMP_FUNC(00275E10) { decomp::CG_EmptyUnused_275E10(ctx); }
DECOMP_FUNC(00275E20) { decomp::CG_EmptyUnused_275E20(ctx); }
DECOMP_FUNC(00275E30) { decomp::CG_EmptyUnused_275E30(ctx); }
DECOMP_FUNC(00275E40) { decomp::CG_EmptyUnused_275E40(ctx); }
DECOMP_FUNC(00275EC0) { decomp::CG_EmptyUnused_275EC0(ctx); }
DECOMP_FUNC(00276490) { decomp::CG_EmptyUnused_276490(ctx); }
DECOMP_FUNC(002764A0) { decomp::CG_EmptyUnused_2764A0(ctx); }
DECOMP_FUNC(002764B0) { decomp::CG_EmptyUnused_2764B0(ctx); }
DECOMP_FUNC(002765A0) { decomp::CG_EmptyUnused_2765A0(ctx); }
DECOMP_FUNC(002766C0) { decomp::CG_EmptyUnused_2766C0(ctx); }
DECOMP_FUNC(00277960) { decomp::CG_EmptyUnused_277960(ctx); }
DECOMP_FUNC(00279FF0) { decomp::CG_EmptyUnused_279FF0(ctx); }
namespace decomp::exact {
// CG_EmptyUnused_28BB20 (0028BB20)
static void CG_EmptyUnused_28BB20(X86Context& c) {
    return Ret(c);  // 0028BB20 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BB20) { decomp::exact::CG_EmptyUnused_28BB20(ctx); }
namespace decomp::exact {
// CG_EmptyUnused_28BB30 (0028BB30)
static void CG_EmptyUnused_28BB30(X86Context& c) {
    return Ret(c);  // 0028BB30 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BB30) { decomp::exact::CG_EmptyUnused_28BB30(ctx); }
namespace decomp::exact {
// CG_EmptyUnused_28BB40 (0028BB40)
static void CG_EmptyUnused_28BB40(X86Context& c) {
    return Ret(c);  // 0028BB40 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BB40) { decomp::exact::CG_EmptyUnused_28BB40(ctx); }
DECOMP_FUNC(002AD870) { decomp::CG_EmptyUnused_2AD870(ctx); }
DECOMP_FUNC(002AD880) { decomp::CG_EmptyUnused_2AD880(ctx); }
DECOMP_FUNC(002AD890) { decomp::CG_EmptyUnused_2AD890(ctx); }

// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// CG_CallRendererExport1A (00275850): a jump through renderer export slot 0x1A (0x928550; an empty function in this
// game)
void CG_CallRendererExport1A(X86Context& c) {
    return Jump(c, R32(0x928550u));
}

// CG_CallSetFarCullDist (00275860): a jump to the renderer's SetFarCullDist through its export table (0x928520, slot
// 0xE)
void CG_CallSetFarCullDist(X86Context& c) {
    return Jump(c, R32(0x928520u));
}

// CG_DrawFrontBufferBlend (00277CA0): the front-buffer blend: the last frame drawn as a full-screen quad (offsets
// 0x8FEFCC/0x8FEFC8, blend mode 0x8FEFC4) in the colour 0x8FEFD0, its alpha (0x95F648, at most 0x8FEFE0) falling by
// the frame time each frame; blend modes 5 and 6 scale the colour by it too (in: EBX)
void CG_DrawFrontBufferBlend(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x95F648u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);
    c.xmm[2] = X86Xmm{};
    c.esp = c.esp - 0x6Cu;
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(0x95F648u, c.xmm[0].u[0]);
    if (fa > fb) {
        W32(0x95F648u, c.xmm[2].u[0]);
        c.esp = c.esp + 0x6Cu;
        return Ret(c);
    }
    LoadSS(c, 1, R32(0x8FEFE0u));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        c.xmm[0] = c.xmm[1];
        W32(0x95F648u, c.xmm[0].u[0]);
    }
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_00277E63;
    x87_push(c, double(F(0x8FEFD8u)));
    Push(c, c.ebx);
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    Push(c, c.esi);
    CallAt(c, 0x001F0BF4, 0x00277D03);
    x87_push(c, double(F(0x8FEFD4u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    SetLow8(c.ebx, (c.eax & 0xFF));
    CallAt(c, 0x001F0BF4, 0x00277D16);
    x87_push(c, double(F(0x8FEFD0u)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));
    CallAt(c, 0x001F0BF4, 0x00277D2B);
    x87_push(c, double(F(0x8FEFDCu)));
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));
    CallAt(c, 0x001F0BF4, 0x00277D40);
    c.eax = (c.eax & 0xFF);
    W32(c.esp + 0xCu, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277D56);
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));
    c.eax = R32(0x8D5124u);
    if (c.eax != 0x5u) {
        if (c.eax != 0x6u) goto loc_00277DB9;
    }
    c.ecx = (c.ebx & 0xFF);
    W32(c.esp + 0xCu, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277D7F);
    c.edx = uint32_t(R8(c.esp + 0x9u));
    W32(c.esp + 0xCu, c.edx);
    SetLow8(c.ebx, (c.eax & 0xFF));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277D99);
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));
    c.eax = uint32_t(R8(c.esp + 0xAu));
    W32(c.esp + 0xCu, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x00277DB5);
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));
loc_00277DB9:
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    CallAt(c, 0x0005DDB0, 0x00277DC3);
    c.eax = uint32_t(R8(c.esp + 0xDu));
    c.ecx = uint32_t(R8(c.esp + 0xEu));
    c.edx = 0u;
    SetHigh8(c.edx, uint32_t(R8(c.esp + 0xFu)));
    SetLow8(c.edx, (c.ebx & 0xFF));
    c.edx = c.edx << 8u;
    c.edx = c.edx | c.eax;
    c.edx = c.edx << 8u;
    c.esi = c.edx;
    c.esi = c.esi | c.ecx;
    c.edx = c.esp + 0x14u;
    Push(c, c.esi);
    Push(c, c.edx);
    CallAt(c, 0x0005DEB0, 0x00277DEC);
    c.eax = R32(0x8FEFC4u);
    Push(c, c.esi);
    Push(c, c.eax);
    c.ecx = c.esp + 0x24u;
    Push(c, c.ecx);
    CallAt(c, 0x0005DE40, 0x00277DFD);
    CallAt(c, 0x00064650, 0x00277E02);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x8FEFC8u);
    c.esp = c.esp + 0x14u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x00064640, 0x00277E1B);
    c.edx = R32(0x8FEFC8u);
    Push(c, c.ecx);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x8FEFCCu);
    c.eax = R32(0x8FEFCCu);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.edx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    CallAt(c, 0x0005DED0, 0x00277E44);
    CallAt(c, 0x0006AAB0, 0x00277E49);
    Push(c, c.eax);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    CallAt(c, 0x0005DE20, 0x00277E54);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    CallAt(c, 0x0005E270, 0x00277E5E);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_00277E63:
    c.esp = c.esp + 0x6Cu;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(00275850) { decomp::CG_CallRendererExport1A(ctx); }
DECOMP_FUNC(00275860) { decomp::CG_CallSetFarCullDist(ctx); }
DECOMP_FUNC(00277CA0) { decomp::CG_DrawFrontBufferBlend(ctx); }
namespace decomp::exact {
// CG_EntityPreEvent_FireWeaponTags01 (0028A626): a case of CG_EntityPreEvent (0x28A5E0): CG_FireWeapon (0x2893B0)
// for the weapon's tags 0 and 1 (in: ESI)
static void CG_EntityPreEvent_FireWeaponTags01(X86Context& c) {
    Push(c, 0x0u);  // 0028A626 push 0x00
    Push(c, c.edi);  // 0028A628 push edi
    c.eax = c.esi;  // 0028A629 mov eax, esi
    c.ecx = c.esi;  // 0028A62B mov ecx, esi
    CallAt(c, 0x002893B0, 0x0028A632);  // 0028A62D call 0x002893B0
    Push(c, 0x1u);  // 0028A632 push 0x01
    Push(c, c.edi);  // 0028A634 push edi
    c.eax = c.esi;  // 0028A635 mov eax, esi
    c.ecx = c.esi;  // 0028A637 mov ecx, esi
    CallAt(c, 0x002893B0, 0x0028A63E);  // 0028A639 call 0x002893B0
    c.esp = c.esp + 0x10u;  // 0028A63E add esp, 0x10
    c.edi = Pop(c);  // 0028A641 pop edi
    c.esi = Pop(c);  // 0028A642 pop esi
    c.esp = c.esp + 0xCu;  // 0028A643 add esp, 0x0C
    return Ret(c);  // 0028A646 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A626) { decomp::exact::CG_EntityPreEvent_FireWeaponTags01(ctx); }
namespace decomp::exact {
// CG_EntityPreEvent_FireWeaponTags23 (0028A647): a case of CG_EntityPreEvent: CG_FireWeapon for the weapon's tags 2
// and 3 (in: ESI)
static void CG_EntityPreEvent_FireWeaponTags23(X86Context& c) {
    Push(c, 0x2u);  // 0028A647 push 0x02
    Push(c, c.edi);  // 0028A649 push edi
    c.eax = c.esi;  // 0028A64A mov eax, esi
    c.ecx = c.esi;  // 0028A64C mov ecx, esi
    CallAt(c, 0x002893B0, 0x0028A653);  // 0028A64E call 0x002893B0
    Push(c, 0x3u);  // 0028A653 push 0x03
    Push(c, c.edi);  // 0028A655 push edi
    c.eax = c.esi;  // 0028A656 mov eax, esi
    c.ecx = c.esi;  // 0028A658 mov ecx, esi
    CallAt(c, 0x002893B0, 0x0028A65F);  // 0028A65A call 0x002893B0
    c.esp = c.esp + 0x10u;  // 0028A65F add esp, 0x10
    c.edi = Pop(c);  // 0028A662 pop edi
    c.esi = Pop(c);  // 0028A663 pop esi
    c.esp = c.esp + 0xCu;  // 0028A664 add esp, 0x0C
    return Ret(c);  // 0028A667 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A647) { decomp::exact::CG_EntityPreEvent_FireWeaponTags23(ctx); }
namespace decomp::exact {
// CG_EntityPreEvent_FireWeaponTag0 (0028A668): a case of CG_EntityPreEvent: CG_FireWeapon for the weapon's tag 0
// (in: ESI)
static void CG_EntityPreEvent_FireWeaponTag0(X86Context& c) {
    Push(c, 0x0u);  // 0028A668 push 0x00
    Push(c, c.edi);  // 0028A66A push edi
    c.eax = c.esi;  // 0028A66B mov eax, esi
    c.ecx = c.esi;  // 0028A66D mov ecx, esi
    CallAt(c, 0x002893B0, 0x0028A674);  // 0028A66F call 0x002893B0
    c.esp = c.esp + 0x8u;  // 0028A674 add esp, 0x08
    c.edi = Pop(c);  // 0028A677 pop edi
    c.esi = Pop(c);  // 0028A678 pop esi
    c.esp = c.esp + 0xCu;  // 0028A679 add esp, 0x0C
    return Ret(c);  // 0028A67C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A668) { decomp::exact::CG_EntityPreEvent_FireWeaponTag0(ctx); }
namespace decomp::exact {
// CG_EntityPreEvent_WeaponSound (0028A67D): a case of CG_EntityPreEvent: the sound at +8 of the entity's weapon def
// (byte +3, the table at 0x95F4D8) played (FXCmd_PlayWeaponSound, value 0xD) (in: ESI)
static void CG_EntityPreEvent_WeaponSound(X86Context& c) {
    c.edx = uint32_t(R8(c.esi + 0x3u));  // 0028A67D movzx edx, byte ptr [esi+0x03]
    c.eax = R32(0x95F4D8u);  // 0028A681 mov eax, [0x0095F4D8]
    c.ecx = R32(c.eax + c.edx * 4);  // 0028A686 mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx + 0x8u);  // 0028A689 mov edx, [ecx+0x08]
    Push(c, 0xDu);  // 0028A68C push 0x0D
    Push(c, c.edx);  // 0028A68E push edx
    c.eax = c.esi;  // 0028A68F mov eax, esi
    CallAt(c, 0x002A62D0, 0x0028A696);  // 0028A691 call 0x002A62D0
    c.esp = c.esp + 0x8u;  // 0028A696 add esp, 0x08
    c.edi = Pop(c);  // 0028A699 pop edi
    c.esi = Pop(c);  // 0028A69A pop esi
    c.esp = c.esp + 0xCu;  // 0028A69B add esp, 0x0C
    return Ret(c);  // 0028A69E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A67D) { decomp::exact::CG_EntityPreEvent_WeaponSound(ctx); }
namespace decomp::exact {
// CG_EntityPreEvent_FireEmpty (0028A69F): a case of CG_EntityPreEvent: the empty-weapon click (CG_FireWeaponEmpty)
// (in: ESI)
static void CG_EntityPreEvent_FireEmpty(X86Context& c) {
    Push(c, c.edi);  // 0028A69F push edi
    c.eax = c.esi;  // 0028A6A0 mov eax, esi
    CallAt(c, 0x002887F0, 0x0028A6A7);  // 0028A6A2 call 0x002887F0
    c.esp = c.esp + 0x4u;  // 0028A6A7 add esp, 0x04
    c.edi = Pop(c);  // 0028A6AA pop edi
    c.esi = Pop(c);  // 0028A6AB pop esi
    c.esp = c.esp + 0xCu;  // 0028A6AC add esp, 0x0C
    return Ret(c);  // 0028A6AF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A69F) { decomp::exact::CG_EntityPreEvent_FireEmpty(ctx); }
namespace decomp::exact {
// CG_EntityPreEvent_BulletImpact (0028A6DA): a case of CG_EntityPreEvent: the direction of byte +4 read (0x295B40)
// and a bullet impact made at the entity's origin (0x28A370) with its bytes +2 and +3 (in: ESI)
static void CG_EntityPreEvent_BulletImpact(X86Context& c) {
    c.eax = uint32_t(R8(c.esi + 0x4u));  // 0028A6DA movzx eax, byte ptr [esi+0x04]
    c.ecx = c.esp + 0x8u;  // 0028A6DE lea ecx, [esp+0x08]
    CallAt(c, 0x00295B40, 0x0028A6E7);  // 0028A6E2 call 0x00295B40
    c.edx = uint32_t(R8(c.esi + 0x2u));  // 0028A6E7 movzx edx, byte ptr [esi+0x02]
    c.edi = uint32_t(R8(c.esi + 0x3u));  // 0028A6EB movzx edi, byte ptr [esi+0x03]
    Push(c, c.edx);  // 0028A6EF push edx
    c.eax = c.esi + 0x140u;  // 0028A6F0 lea eax, [esi+0x140]
    Push(c, c.eax);  // 0028A6F6 push eax
    c.eax = c.ecx;  // 0028A6F7 mov eax, ecx
    c.ecx = c.esi;  // 0028A6F9 mov ecx, esi
    CallAt(c, 0x0028A370, 0x0028A700);  // 0028A6FB call 0x0028A370
    c.esp = c.esp + 0x8u;  // 0028A700 add esp, 0x08
    c.edi = Pop(c);  // 0028A703 pop edi
    c.esi = Pop(c);  // 0028A704 pop esi
    c.esp = c.esp + 0xCu;  // 0028A705 add esp, 0x0C
    return Ret(c);  // 0028A708 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A6DA) { decomp::exact::CG_EntityPreEvent_BulletImpact(ctx); }

// ---- from a3_r14.cpp ----
// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_ShellShock_SaveParams (0027C990): the shell shock cvars written to scripts/<name>.shock (cdecl name)
void CG_ShellShock_SaveParams(X86Context& c) {
    c.eax = 0x10004u;
    CallAt(c, 0x001F0FB0, 0x0027C99A);
    Push(c, 0x10000u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x1Cu);
    Push(c, 0x8DA5F0u);
    CallAt(c, 0x0029C4F0, 0x0027C9B0);
    c.esp = c.esp + 0x10u;
    if (c.eax != 0) {
        c.ecx = R32(c.esp + 0x10008u);
        Push(c, c.ecx);
        Push(c, 0x838B30u);
        CallAt(c, 0x002A93D0, 0x0027C9C9);
        Push(c, 0x1u);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x002A1B30, 0x0027C9D6);
        c.esp = c.esp + 0x14u;
        if (int32_t(c.eax) >= 0) goto loc_0027C9E6;
    }
    c.eax = 0u;
    c.esp = c.esp + 0x10004u;
    return Ret(c);
loc_0027C9E6:
    c.eax = c.esp + 0x4u;
    c.edx = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_0027C9F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0027C9F0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x4u);
    c.eax = c.eax - c.edx;
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    CallAt(c, 0x00297A60, 0x0027CA0A);
    Push(c, c.esi);
    CallAt(c, 0x00297D70, 0x0027CA10);
    c.esp = c.esp + 0x10u;
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x10004u;
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// CG_FreeWeaponModels (0027C290): the DObj of every weapon view model freed (shutdown)
static void CG_FreeWeaponModels(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F4D4u);  // 0027C290 mov eax, [0x0095F4D4]
    Push(c, c.ebp);  // 0027C295 push ebp
    c.ebp = 0x1u;  // 0027C296 mov ebp, 0x01
    if (int32_t(c.eax) < int32_t(c.ebp)) goto loc_0027C3EA;  // 0027C29D jl 0x0027C3EA
    Push(c, c.ebx);  // 0027C2A3 push ebx
    Push(c, c.esi);  // 0027C2A4 push esi
    Push(c, c.edi);  // 0027C2A5 push edi
    c.ebx = 0x97606Cu;  // 0027C2A6 mov ebx, 0x97606C
    goto loc_0027C2B0;  // 0027C2AB jmp 0x0027C2B0
loc_0027C2B0:
    c.edx = R32(c.ebx);  // 0027C2B0 mov edx, [ebx]
    if (c.edx == 0) {  // 0027C2B4 jnz 0x0027C2BA
        c.ecx = 0u;  // 0027C2B6 xor ecx, ecx
        goto loc_0027C2C0;  // 0027C2B8 jmp 0x0027C2C0
    }
    c.ecx = R32(c.edx + 0x8Cu);  // 0027C2BA mov ecx, [edx+0x8C]
loc_0027C2C0:
    c.eax = c.ecx;  // 0027C2C0 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C2C2 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C3D3;  // 0027C2CC jnl 0x0027C3D3
    c.esi = R32(c.eax * 8 + 0x98141Cu);  // 0027C2D2 mov esi, [eax*8+0x98141C]
    c.ecx = c.ecx >> 12u;  // 0027C2D9 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0027C3D3;  // 0027C2DE jnz 0x0027C3D3
    c.ecx = R32(c.eax * 8 + 0x981418u);  // 0027C2E4 mov ecx, [eax*8+0x981418]
    if (c.ecx == 0) goto loc_0027C3D3;  // 0027C2ED jz 0x0027C3D3
    if (c.edx == 0) {  // 0027C2F5 jnz 0x0027C2FB
        c.ecx = 0u;  // 0027C2F7 xor ecx, ecx
        goto loc_0027C301;  // 0027C2F9 jmp 0x0027C301
    }
    c.ecx = R32(c.edx + 0x8Cu);  // 0027C2FB mov ecx, [edx+0x8C]
loc_0027C301:
    c.eax = c.ecx;  // 0027C301 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C303 and eax, 0xFFF
    c.edi = 0u;  // 0027C308 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C326;  // 0027C30F jnl 0x0027C326
    c.edx = R32(c.eax * 8 + 0x98141Cu);  // 0027C311 mov edx, [eax*8+0x98141C]
    c.ecx = c.ecx >> 12u;  // 0027C318 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027C326;  // 0027C31D jnz 0x0027C326
    c.edi = R32(c.eax * 8 + 0x981418u);  // 0027C31F mov edi, [eax*8+0x981418]
loc_0027C326:
    Push(c, 0x1u);  // 0027C326 push 0x01
    CallAt(c, 0x00240CE0, 0x0027C32D);  // 0027C328 call 0x00240CE0
    c.edx = R32(c.ebx);  // 0027C32D mov edx, [ebx]
    c.esp = c.esp + 0x4u;  // 0027C32F add esp, 0x04
    if (c.edx == 0) {  // 0027C334 jnz 0x0027C33A
        c.ecx = 0u;  // 0027C336 xor ecx, ecx
        goto loc_0027C340;  // 0027C338 jmp 0x0027C340
    }
    c.ecx = R32(c.edx + 0x8Cu);  // 0027C33A mov ecx, [edx+0x8C]
loc_0027C340:
    c.eax = c.ecx;  // 0027C340 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C342 and eax, 0xFFF
    c.edi = 0u;  // 0027C347 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C365;  // 0027C34E jnl 0x0027C365
    c.esi = R32(c.eax * 8 + 0x98141Cu);  // 0027C350 mov esi, [eax*8+0x98141C]
    c.ecx = c.ecx >> 12u;  // 0027C357 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0027C365;  // 0027C35C jnz 0x0027C365
    c.edi = R32(c.eax * 8 + 0x981418u);  // 0027C35E mov edi, [eax*8+0x981418]
loc_0027C365:
    if (c.edx == 0) {  // 0027C367 jnz 0x0027C36D
        c.ecx = 0u;  // 0027C369 xor ecx, ecx
        goto loc_0027C373;  // 0027C36B jmp 0x0027C373
    }
    c.ecx = R32(c.edx + 0x8Cu);  // 0027C36D mov ecx, [edx+0x8C]
loc_0027C373:
    c.eax = c.ecx;  // 0027C373 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027C375 and eax, 0xFFF
    c.edx = 0u;  // 0027C37A xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C398;  // 0027C381 jnl 0x0027C398
    c.esi = R32(c.eax * 8 + 0x98141Cu);  // 0027C383 mov esi, [eax*8+0x98141C]
    c.ecx = c.ecx >> 12u;  // 0027C38A shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0027C398;  // 0027C38F jnz 0x0027C398
    c.edx = R32(c.eax * 8 + 0x981418u);  // 0027C391 mov edx, [eax*8+0x981418]
loc_0027C398:
    ua = c.edi;
    c.esi = R32(c.edx + 0x34u);  // 0027C39A mov esi, [edx+0x34]
    if (ua == 0) goto loc_0027C3D3;  // 0027C39D jz 0x0027C3D3
    Push(c, c.edi);  // 0027C39F push edi
    CallAt(c, 0x0023CEA0, 0x0027C3A5);  // 0027C3A0 call 0x0023CEA0
    if (c.esi == 0xFFFFFFFFu) goto loc_0027C3CA;  // 0027C3A8 jz 0x0027C3CA
    if (int32_t(c.esi) < 0) goto loc_0027C3BE;  // 0027C3AC jl 0x0027C3BE
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_0027C3BE;  // 0027C3B1 jnl 0x0027C3BE
    c.eax = R32(0x95F638u);  // 0027C3B3 mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 0027C3B8 mov ecx, [eax+esi*4+0x38]
    goto loc_0027C3C0;  // 0027C3BC jmp 0x0027C3C0
loc_0027C3BE:
    c.ecx = 0u;  // 0027C3BE xor ecx, ecx
loc_0027C3C0:
    Push(c, c.edi);  // 0027C3C0 push edi
    CallAt(c, 0x0028BFC0, 0x0027C3C6);  // 0027C3C1 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_0027C3D3;  // 0027C3C8 jnz 0x0027C3D3
loc_0027C3CA:
    Push(c, c.edi);  // 0027C3CA push edi
    CallAt(c, 0x000428D0, 0x0027C3D0);  // 0027C3CB call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0027C3D0 add esp, 0x04
loc_0027C3D3:
    c.eax = R32(0x95F4D4u);  // 0027C3D3 mov eax, [0x0095F4D4]
    c.ebp = c.ebp + 1u;  // 0027C3D8 inc ebp
    c.ebx = c.ebx + 0xC4u;  // 0027C3D9 add ebx, 0xC4
    if (int32_t(c.ebp) <= int32_t(c.eax)) goto loc_0027C2B0;  // 0027C3E1 jle 0x0027C2B0
    c.edi = Pop(c);  // 0027C3E7 pop edi
    c.esi = Pop(c);  // 0027C3E8 pop esi
    c.ebx = Pop(c);  // 0027C3E9 pop ebx
loc_0027C3EA:
    c.ebp = Pop(c);  // 0027C3EA pop ebp
    return Ret(c);  // 0027C3EB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C290) { decomp::exact::CG_FreeWeaponModels(ctx); }
namespace decomp::exact {
// CG_ShellShock_LoadParams (0027C8F0): scripts/<name>.shock (name in eax) read into the shell shock cvars; 0 when it
// is missing
static void CG_ShellShock_LoadParams(X86Context& c) {
    Push(c, c.ecx);  // 0027C8F0 push ecx
    Push(c, c.ebp);  // 0027C8F1 push ebp
    Push(c, c.edi);  // 0027C8F2 push edi
    Push(c, c.eax);  // 0027C8F3 push eax
    Push(c, 0x838B30u);  // 0027C8F4 push 0x838B30
    CallAt(c, 0x002A93D0, 0x0027C8FE);  // 0027C8F9 call 0x002A93D0
    Push(c, 0x0u);  // 0027C8FE push 0x00
    c.ecx = c.esp + 0x14u;  // 0027C900 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0027C904 mov ebp, eax
    Push(c, c.ecx);  // 0027C906 push ecx
    Push(c, c.ebp);  // 0027C907 push ebp
    CallAt(c, 0x002A1B30, 0x0027C90D);  // 0027C908 call 0x002A1B30
    c.edi = c.eax;  // 0027C90D mov edi, eax
    c.esp = c.esp + 0x14u;  // 0027C90F add esp, 0x14
    if (int32_t(c.edi) < 0) {  // 0027C914 jnl 0x0027C92A
        Push(c, c.ebp);  // 0027C916 push ebp
        Push(c, 0x838B18u);  // 0027C917 push 0x838B18
        CallAt(c, 0x00277660, 0x0027C921);  // 0027C91C call 0x00277660
        c.esp = c.esp + 0x8u;  // 0027C921 add esp, 0x08
        c.edi = Pop(c);  // 0027C924 pop edi
        c.eax = 0u;  // 0027C925 xor eax, eax
        c.ebp = Pop(c);  // 0027C927 pop ebp
        c.ecx = Pop(c);  // 0027C928 pop ecx
        return Ret(c);  // 0027C929 ret
    }
    Push(c, c.ebx);  // 0027C92A push ebx
    Push(c, c.esi);  // 0027C92B push esi
    c.ebx = c.edi + 0x1u;  // 0027C92C lea ebx, [edi+0x01]
    Push(c, c.ebx);  // 0027C92F push ebx
    CallAt(c, 0x00042C10, 0x0027C935);  // 0027C930 call 0x00042C10
    Push(c, c.ebx);  // 0027C935 push ebx
    c.esi = c.eax;  // 0027C936 mov esi, eax
    Push(c, 0x0u);  // 0027C938 push 0x00
    Push(c, c.esi);  // 0027C93A push esi
    CallAt(c, 0x002971A0, 0x0027C940);  // 0027C93B call 0x002971A0
    c.ebx = R32(c.esp + 0x20u);  // 0027C940 mov ebx, [esp+0x20]
    Push(c, c.ebx);  // 0027C944 push ebx
    Push(c, c.edi);  // 0027C945 push edi
    Push(c, c.esi);  // 0027C946 push esi
    CallAt(c, 0x00297AF0, 0x0027C94C);  // 0027C947 call 0x00297AF0
    Push(c, c.ebx);  // 0027C94C push ebx
    W8(c.esi + c.edi * 1, uint8_t(0x0u));  // 0027C94D mov byte ptr [esi+edi*1], 0x00
    CallAt(c, 0x00297D70, 0x0027C956);  // 0027C951 call 0x00297D70
    Push(c, c.ebp);  // 0027C956 push ebp
    Push(c, c.esi);  // 0027C957 push esi
    Push(c, 0x1Cu);  // 0027C958 push 0x1C
    Push(c, 0x8DA5F0u);  // 0027C95A push 0x8DA5F0
    CallAt(c, 0x0029E700, 0x0027C964);  // 0027C95F call 0x0029E700
    Push(c, c.esi);  // 0027C964 push esi
    c.edi = c.eax;  // 0027C965 mov edi, eax
    CallAt(c, 0x000428D0, 0x0027C96C);  // 0027C967 call 0x000428D0
    c.esp = c.esp + 0x34u;  // 0027C96C add esp, 0x34
    c.esi = 0u;  // 0027C96F xor esi, esi
loc_0027C971:
    c.ebx = R32(c.esi + 0x8DA660u);  // 0027C971 mov ebx, [esi+0x8DA660]
    CallAt(c, 0x00296EC0, 0x0027C97C);  // 0027C977 call 0x00296EC0
    c.esi = c.esi + 0x4u;  // 0027C97C add esi, 0x04
    if (c.esi < 0x70u) goto loc_0027C971;  // 0027C982 jb 0x0027C971
    c.esi = Pop(c);  // 0027C984 pop esi
    c.ebx = Pop(c);  // 0027C985 pop ebx
    c.eax = c.edi;  // 0027C986 mov eax, edi
    c.edi = Pop(c);  // 0027C988 pop edi
    c.ebp = Pop(c);  // 0027C989 pop ebp
    c.ecx = Pop(c);  // 0027C98A pop ecx
    return Ret(c);  // 0027C98B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027C8F0) { decomp::exact::CG_ShellShock_LoadParams(ctx); }
DECOMP_FUNC(0027C990) { decomp::CG_ShellShock_SaveParams(ctx); }

// ---- from a3_r8.cpp ----
// Small renderer, physics, game and client game helpers in 0x220000-0x29FFFF (batch r8),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r8.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_LerpEntityAngles (00279800): an entity's (eax) angles from +0x44 to +0x50 taken the short way round and
// interpolated by the frame fraction (0x972530) into +0x70 (in: EAX)
void CG_LerpEntityAngles(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax + 0x50u));
    LoadSS(c, 1, R32(c.eax + 0x44u));
    LoadSS(c, 3, R32(0x83EB60u));
    LoadSS(c, 2, R32(0x972530u));
    c.xmm[4] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 4, R32(0x83EBCCu));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    LoadSS(c, 5, R32(0x83EBD0u));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x70u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x54u));
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x74u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x58u));
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    c.xmm[6] = c.xmm[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];
    if (c.xmm[5].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + 0x78u, c.xmm[0].u[0]);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00279800) { decomp::CG_LerpEntityAngles(ctx); }

// ---- from cg_small6.cpp ----
// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_cg_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// CG_ReturnOne_275790 (00275790): returns 1
void CG_ReturnOne_275790(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_SetGlobal8DA6D0 (00275870): eax stored at 0x8DA6D0 (in: EAX)
void CG_SetGlobal8DA6D0(X86Context& c) {
    W32(0x8DA6D0u, c.eax);
    return Ret(c);
}

// CG_ReturnOne_275970 (00275970): returns 1
void CG_ReturnOne_275970(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_ReturnZero_2759A0 (002759A0): returns 0
void CG_ReturnZero_2759A0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_2759C0 (002759C0): returns 0
void CG_ReturnZero_2759C0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_2759D0 (002759D0): returns 0
void CG_ReturnZero_2759D0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_275A10 (00275A10): returns 0
void CG_ReturnZero_275A10(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_275A20 (00275A20): returns 0
void CG_ReturnZero_275A20(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_CompareByDistance (00275AB0): a sort compare of two entries by their float +0x6C (0x83EBB4 read as 0): -1, 1 or
// 0
void CG_CompareByDistance(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax);
    c.edx = R32(c.esp + 0x8u);
    c.eax = R32(c.edx);
    LoadSS(c, 0, R32(c.ecx + 0x6Cu));
    LoadSS(c, 3, R32(0x83EBB4u));
    LoadSS(c, 1, R32(c.eax + 0x6Cu));
    c.xmm[2] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[0] = c.xmm[2];
    }
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[1] = c.xmm[2];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {
        c.eax = 0xFFFFFFFFu;
        return Ret(c);
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}

// CG_ScaleTowards (00276AB0): a value moved from xmm3 towards xmm0 by the frame time (0x972534 times 0x83EB4C) and
// the argument, kept when the step overshoots the gap (x87 compare against 0x83EB88) (in: XMM0, XMM3)
void CG_ScaleTowards(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);
    c.xmm[1].f[0] = float(int32_t(R32(0x972534u)));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB4Cu);
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    W32(c.esp, c.xmm[2].u[0]);
    x87_push(c, double(F(c.esp)));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);
    { ST_cg_small6(c, 0) = std::fabs(ST_cg_small6(c, 0)); }
    x87_push(c, double(F(0x83EB88u)));
    W32(c.esp + 0x8u, c.xmm[1].u[0]);
    { double v = ST_cg_small6(c, 1); x87_push(c, v); }
    da = ST_cg_small6(c, 0); db = ST_cg_small6(c, 1); x87_pop(c);
    { ST_cg_small6(c, 0) = ST_cg_small6(c, 0); x87_pop(c); }
    if (da > db) {
        x87_push(c, double(F(c.esp + 0x8u)));
        { ST_cg_small6(c, 0) = std::fabs(ST_cg_small6(c, 0)); }
        da = ST_cg_small6(c, 0); db = ST_cg_small6(c, 1); x87_pop(c);
        { ST_cg_small6(c, 0) = ST_cg_small6(c, 0); x87_pop(c); }
        if (da > db) goto loc_00276B07;
        c.xmm[0] = c.xmm[1];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
        c.ecx = Pop(c);
        return Ret(c);
    }
    { ST_cg_small6(c, 0) = ST_cg_small6(c, 0); x87_pop(c); }
loc_00276B07:
    c.ecx = Pop(c);
    return Ret(c);
}

// CG_ClearFirstWord_2794F0 (002794F0): the word at eax cleared (in: EAX)
void CG_ClearFirstWord_2794F0(X86Context& c) {
    W32(c.eax, 0x0u);
    return Ret(c);
}

// CG_SelectWeaponSlot (0027C0F0): when allowed (0x971AA8, no blocking flags, the switch delay past), the time set in
// a cvar and the weapon of slot esi (1..6) selected when the player has it (CG_HasWeapon, CG_SelectWeapon) (in: EAX)
void CG_SelectWeaponSlot(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x971AA8u);
    if (c.eax == 0) goto loc_0027C16C;
    c.eax = R32(0x97257Cu);
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027C16C;
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_0027C16C;
    c.eax = R32(0x97253Cu);
    c.edx = R32(0x94C23Cu);
    c.ecx = c.eax;
    c.ecx = c.ecx - c.edx;
    if (int32_t(c.ecx) < int32_t(R32(0x94ABB4u))) goto loc_0027C16C;
    Push(c, c.eax);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x0027C134);
    Push(c, 0x94C230u);
    CallAt(c, 0x0029FE40, 0x0027C13E);
    c.esp = c.esp + 0xCu;
    if (int32_t(c.esi) <= 0) goto loc_0027C16C;
    if (int32_t(c.esi) >= int32_t(0x7u)) goto loc_0027C16C;
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x972948u)))));
    if (c.esi == 0) goto loc_0027C16C;
    c.edx = c.esi;
    CallAt(c, 0x00276900, 0x0027C15C);
    if (c.eax == 0) goto loc_0027C16C;
    CallAt(c, 0x002CDE20, 0x0027C165);
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);
    c.esi = Pop(c);
    return Ret(c);
loc_0027C16C:
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// CG_TextWidth (0027CCE0): a text's width: its character count times its fixed width (+0x2C), or measured
// (RE_TextWidth) when that is 0 (in: ESI)
void CG_TextWidth(X86Context& c) {
    LoadSS(c, 0, R32(c.esi + 0x2Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        CallAt(c, 0x002C0120, 0x0027CCF7);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2Cu);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0x24u);
    c.ecx = R32(c.esi + 0x20u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0023FC70, 0x0027CD13);
    c.esp = c.esp + 0x14u;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    return Ret(c);
}

// CG_EnsureSkeleton (0027F8A0): when the model (esi) has no skeleton (+0x20) one is allocated and made
// (Z_MallocDebug, DObj_CreateSkeleton) (in: ESI)
void CG_EnsureSkeleton(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);
    if (c.eax == 0) {
        c.eax = uint32_t(R8(c.esi + 0x2Fu));
        Push(c, 0x21Cu);
        c.eax = c.eax << 6u;
        Push(c, 0x835354u);
        c.eax = c.eax + 0x30u;
        Push(c, 0x83534Cu);
        Push(c, c.eax);
        CallAt(c, 0x00042C20, 0x0027F8C6);
        Push(c, c.eax);
        Push(c, c.esi);
        CallAt(c, 0x00240C00, 0x0027F8CD);
        c.esp = c.esp + 0x18u;
    }
    return Ret(c);
}

}  // namespace
}  // namespace

namespace decomp::exact {
// CG_PlayerRespawned (002726B0): the player of a handle (checked against its serial): its view copied back, the
// camera from 0x927E8C, the time kept, the client reset (0x271C30), and the head entity updated or the held entity
// freed
static void CG_PlayerRespawned(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002726B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002726B4 mov eax, ecx
    Push(c, c.ebx);  // 002726B6 push ebx
    c.eax = c.eax & 0xFFFu;  // 002726B7 and eax, 0xFFF
    c.ebx = 0u;  // 002726BC xor ebx, ebx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002726DA;  // 002726C3 jnl 0x002726DA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002726C5 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002726CC shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002726DA;  // 002726D1 jnz 0x002726DA
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002726D3 mov ebx, [eax*8+0x97A968]
loc_002726DA:
    c.eax = R32(c.ebx + 0x23Cu);  // 002726DA mov eax, [ebx+0x23C]
    Push(c, c.esi);  // 002726E0 push esi
    Push(c, c.edi);  // 002726E1 push edi
    c.esi = c.eax + 0x524u;  // 002726E2 lea esi, [eax+0x524]
    c.edi = c.eax + 0x550u;  // 002726E8 lea edi, [eax+0x550]
    c.ecx = 0xBu;  // 002726EE mov ecx, 0x0B
    x86_rep_movs(c, kernel::g_base, 4);  // 002726F3 rep movsd
    c.esi = R32(0x927E8Cu);  // 002726F5 mov esi, [0x00927E8C]
    c.edi = R32(c.ebx + 0x23Cu);  // 002726FB mov edi, [ebx+0x23C]
    c.esi = c.esi + 0x30u;  // 00272701 add esi, 0x30
    c.edi = c.edi + 0x524u;  // 00272704 add edi, 0x524
    c.ecx = 0xBu;  // 0027270A mov ecx, 0x0B
    x86_rep_movs(c, kernel::g_base, 4);  // 0027270F rep movsd
    c.eax = R32(c.ebx + 0x23Cu);  // 00272711 mov eax, [ebx+0x23C]
    c.ecx = R32(0x98540Cu);  // 00272717 mov ecx, [0x0098540C]
    Push(c, c.ebx);  // 0027271D push ebx
    W32(c.eax + 0x590u, c.ecx);  // 0027271E mov [eax+0x590], ecx
    CallAt(c, 0x00271C30, 0x00272729);  // 00272724 call 0x00271C30
    c.edx = R32(c.ebx + 0x23Cu);  // 00272729 mov edx, [ebx+0x23C]
    LoadSS(c, 0, R32(c.edx + 0x4Cu));  // 0027272F movss xmm0, dword ptr [edx+0x4C]
    c.esp = c.esp + 0x4u;  // 00272734 add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027273E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = Pop(c);  // 00272742 pop edi
    c.esi = Pop(c);  // 00272743 pop esi
    if (EvenParity(ua & ub)) {  // 00272744 jnp 0x0027274E
        c.eax = c.ebx;  // 00272746 mov eax, ebx
        c.ebx = Pop(c);  // 00272748 pop ebx
        return Jump(c, 0x0025B530);  // 00272749 jmp 0x0025B530
    }
    c.edx = c.ebx;  // 0027274E mov edx, ebx
    c.ebx = Pop(c);  // 00272750 pop ebx
    return Jump(c, 0x0024D320);  // 00272751 jmp 0x0024D320
}
}  // namespace decomp::exact
DECOMP_FUNC(002726B0) { decomp::exact::CG_PlayerRespawned(ctx); }
DECOMP_FUNC(00275790) { decomp::CG_ReturnOne_275790(ctx); }
DECOMP_FUNC(00275870) { decomp::CG_SetGlobal8DA6D0(ctx); }
DECOMP_FUNC(00275970) { decomp::CG_ReturnOne_275970(ctx); }
DECOMP_FUNC(002759A0) { decomp::CG_ReturnZero_2759A0(ctx); }
DECOMP_FUNC(002759C0) { decomp::CG_ReturnZero_2759C0(ctx); }
DECOMP_FUNC(002759D0) { decomp::CG_ReturnZero_2759D0(ctx); }
DECOMP_FUNC(00275A10) { decomp::CG_ReturnZero_275A10(ctx); }
DECOMP_FUNC(00275A20) { decomp::CG_ReturnZero_275A20(ctx); }
DECOMP_FUNC(00275AB0) { decomp::CG_CompareByDistance(ctx); }
DECOMP_FUNC(00276AB0) { decomp::CG_ScaleTowards(ctx); }
DECOMP_FUNC(002794F0) { decomp::CG_ClearFirstWord_2794F0(ctx); }
DECOMP_FUNC(0027C0F0) { decomp::CG_SelectWeaponSlot(ctx); }
DECOMP_FUNC(0027CCE0) { decomp::CG_TextWidth(ctx); }
DECOMP_FUNC(0027F8A0) { decomp::CG_EnsureSkeleton(ctx); }
namespace decomp::exact {
// CG_ShakeCameraPart (0028A6B0): the run-on part of an explosion event: the camera shaken (CG_StartShakeCamera) with
// the event's values, then its frame popped (in: ESI)
static void CG_ShakeCameraPart(X86Context& c) {
    c.eax = R32(c.esi + 0x94u);  // 0028A6B0 mov eax, [esi+0x94]
    c.ecx = R32(c.esi + 0xA0u);  // 0028A6B6 mov ecx, [esi+0xA0]
    LoadSS(c, 0, R32(c.esi + 0x90u));  // 0028A6BC movss xmm0, dword ptr [esi+0x90]
    Push(c, c.eax);  // 0028A6C4 push eax
    c.eax = c.esi + 0x140u;  // 0028A6C5 lea eax, [esi+0x140]
    Push(c, c.ecx);  // 0028A6CB push ecx
    CallAt(c, 0x0027FE10, 0x0028A6D1);  // 0028A6CC call 0x0027FE10
    c.esp = c.esp + 0x8u;  // 0028A6D1 add esp, 0x08
    c.edi = Pop(c);  // 0028A6D4 pop edi
    c.esi = Pop(c);  // 0028A6D5 pop esi
    c.esp = c.esp + 0xCu;  // 0028A6D6 add esp, 0x0C
    return Ret(c);  // 0028A6D9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028A6B0) { decomp::exact::CG_ShakeCameraPart(ctx); }
namespace decomp::exact {
// CG_PredictPlayerStateThunk (0028B330): a jump to CG_PredictPlayerState
static void CG_PredictPlayerStateThunk(X86Context& c) {
    return Jump(c, 0x0028ACC0);  // 0028B330 jmp 0x0028ACC0
}
}  // namespace decomp::exact
DECOMP_FUNC(0028B330) { decomp::exact::CG_PredictPlayerStateThunk(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// CG_VMCallIfActive (002A8730): when the client game is active (0x964CD4 2) its VM called (VM_Call, 0x0C); else 0
void CG_VMCallIfActive(X86Context& c) {
    if (R32(0x964CD4u) != 0x2u) {
        c.eax = 0u;
        return Ret(c);
    }
    c.edx = R32(0x95F50Cu);
    Push(c, 0xCu);
    CallAt(c, 0x002A84E0, 0x002A8749);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// CG_ReturnZero_2A8770 (002A8770): returns 0
void CG_ReturnZero_2A8770(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnZero_2A8780 (002A8780): returns 0
void CG_ReturnZero_2A8780(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// CG_ReturnOne_2A87E0 (002A87E0): returns 1
void CG_ReturnOne_2A87E0(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_ReturnOne_2A87F0 (002A87F0): returns 1
void CG_ReturnOne_2A87F0(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// CG_VMCall14 (002AC5B0): the client game VM (0x95F50C) called (VM_Call 0x14) with ecx and eax
void CG_VMCall14(X86Context& c) {
    c.edx = R32(0x95F50Cu);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, 0x14u);
    CallAt(c, 0x002A84E0, 0x002AC5BF);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// CG_GetWeaponSlotName (002ACB30): the name of weapon slot eax (0x8D23A8) (in: EAX)
void CG_GetWeaponSlotName(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D23A8u);
    return Ret(c);
}

// CG_VMConsoleCommand (002B8670): when the client game is active, the command tokenized (Cmd_TokenizeString) and its
// VM called (VM_Call 5) with the client's number
void CG_VMConsoleCommand(X86Context& c) {
    if (R32(0x964CD4u) == 0x2u) {
        c.eax = R32(c.esp + 0x8u);
        Push(c, 0x0u);
        CallAt(c, 0x002AA8B0, 0x002B8684);
        c.eax = R32(c.esp + 0x8u);
        c.ecx = R32(c.eax + 0x164u);
        c.edx = R32(0x95F50Cu);
        c.esp = c.esp + 0x4u;
        W32(c.esp + 0x8u, c.ecx);
        W32(c.esp + 0x4u, 0x5u);
        return Jump(c, 0x002A84E0);
    }
    return Ret(c);
}

// CG_StampEntityTime_2BE270 (002BE270): the client entity's (CG_GetEntityRefEntity) +0xFC set to the time (0x985414)
void CG_StampEntityTime_2BE270(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002BE275);
    c.ecx = R32(0x985414u);
    W32(c.eax + 0xFCu, c.ecx);
    return Ret(c);
}

// CG_SetEntityByteEE (002BE590): the client entity's (CG_GetEntityRefEntity) +0xEE set to the argument byte
void CG_SetEntityByteEE(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002BE595);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));
    W8(c.eax + 0xEEu, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002A8730) { decomp::CG_VMCallIfActive(ctx); }
DECOMP_FUNC(002A8770) { decomp::CG_ReturnZero_2A8770(ctx); }
DECOMP_FUNC(002A8780) { decomp::CG_ReturnZero_2A8780(ctx); }
DECOMP_FUNC(002A87E0) { decomp::CG_ReturnOne_2A87E0(ctx); }
DECOMP_FUNC(002A87F0) { decomp::CG_ReturnOne_2A87F0(ctx); }
DECOMP_FUNC(002AC5B0) { decomp::CG_VMCall14(ctx); }
DECOMP_FUNC(002ACB30) { decomp::CG_GetWeaponSlotName(ctx); }
DECOMP_FUNC(002B8670) { decomp::CG_VMConsoleCommand(ctx); }
DECOMP_FUNC(002BE270) { decomp::CG_StampEntityTime_2BE270(ctx); }
DECOMP_FUNC(002BE590) { decomp::CG_SetEntityByteEE(ctx); }
namespace decomp::exact {
// CG_StampEntityTime_2BFCF0 (002BFCF0): the client entity's (CG_GetEntityRefEntity) +0xFC set to the time (0x985414)
static void CG_StampEntityTime_2BFCF0(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002BFCF5);  // 002BFCF0 call 0x002BE200
    c.ecx = R32(0x985414u);  // 002BFCF5 mov ecx, [0x00985414]
    W32(c.eax + 0xFCu, c.ecx);  // 002BFCFB mov [eax+0xFC], ecx
    return Ret(c);  // 002BFD01 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFCF0) { decomp::exact::CG_StampEntityTime_2BFCF0(ctx); }
namespace decomp::exact {
// CG_VMDrawFrame (002BFF00): the client game VM called (VM_Call 0) with the time (Com_Milliseconds), edx, ecx and
// 0x964CD0, and the client's +0x164 cleared
static void CG_VMDrawFrame(X86Context& c) {
    c.eax = R32(0x964CD0u);  // 002BFF00 mov eax, [0x00964CD0]
    Push(c, c.eax);  // 002BFF05 push eax
    Push(c, c.ecx);  // 002BFF06 push ecx
    Push(c, c.edx);  // 002BFF07 push edx
    CallAt(c, 0x0029C6B0, 0x002BFF0D);  // 002BFF08 call 0x0029C6B0
    c.edx = R32(0x95F50Cu);  // 002BFF0D mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002BFF13 push eax
    Push(c, 0x0u);  // 002BFF14 push 0x00
    CallAt(c, 0x002A84E0, 0x002BFF1B);  // 002BFF16 call 0x002A84E0
    c.ecx = R32(0x927E8Cu);  // 002BFF1B mov ecx, [0x00927E8C]
    c.esp = c.esp + 0x14u;  // 002BFF21 add esp, 0x14
    W32(c.ecx + 0x164u, 0x0u);  // 002BFF24 mov dword ptr [ecx+0x164], 0x00
    return Ret(c);  // 002BFF2E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFF00) { decomp::exact::CG_VMDrawFrame(ctx); }
namespace decomp::exact {
// CG_GetEntityLerp (002C3920): the client entity's (CG_GetEntityRefEntity) +0x80
static void CG_GetEntityLerp(X86Context& c) {
    CallAt(c, 0x002BE200, 0x002C3925);  // 002C3920 call 0x002BE200
    c.eax = c.eax + 0x80u;  // 002C3925 add eax, 0x80
    return Ret(c);  // 002C392A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C3920) { decomp::exact::CG_GetEntityLerp(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// NameMap_InsertHashed (00301DD0): a name's hash (String_HashNoCaseSigned) inserted with its value (NameMap_Insert); eax the hash, 0 for no name
void NameMap_InsertHashed(X86Context& c) {
    if (c.edi != 0) {  // 00301DD2 jz 0x00301DEB
        Push(c, c.esi);  // 00301DD4 push esi
        Push(c, c.edi);  // 00301DD5 push edi
        CallAt(c, 0x002F5470, 0x00301DDB);  // 00301DD6 call 0x002F5470
        c.esi = c.eax;  // 00301DDB mov esi, eax
        Push(c, c.edi);  // 00301DDD push edi
        Push(c, c.esi);  // 00301DDE push esi
        CallAt(c, 0x00300B30, 0x00301DE4);  // 00301DDF call 0x00300B30
        c.esp = c.esp + 0xCu;  // 00301DE4 add esp, 0x0C
        c.eax = c.esi;  // 00301DE7 mov eax, esi
        c.esi = Pop(c);  // 00301DE9 pop esi
        return Ret(c);  // 00301DEA ret
    }
    c.eax = 0u;  // 00301DEB xor eax, eax
    return Ret(c);  // 00301DED ret
}
}  // namespace
DECOMP_FUNC(00301DD0) { decomp::NameMap_InsertHashed(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: the view weapon.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CG_AddViewWeapon (00289540): adds the view weapon to the scene: its position from bob, sway and the ADS fraction
void CG_AddViewWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 00289540 sub esp, 0x14
    c.eax = R32(0x972548u);  // 00289543 mov eax, [0x00972548]
    ua = c.eax;
    Push(c, c.ebp);  // 0028954A push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0028954B mov ebp, [esp+0x1C]
    W32(c.esp + 0x8u, 0x1u);  // 0028954F mov dword ptr [esp+0x08], 0x01
    if (ua != 0) goto loc_00289788;  // 00289557 jnz 0x00289788
    c.eax = R32(0x949864u);  // 0028955D mov eax, [0x00949864]
    if (c.eax == 0x2u) goto loc_00289580;  // 00289565 jz 0x00289580
    if (c.eax != 0) {  // 00289569 jz 0x00289578
        c.ecx = c.esp + 0x4u;  // 0028956B lea ecx, [esp+0x04]
        CallAt(c, 0x002765F0, 0x00289574);  // 0028956F call 0x002765F0
        if (c.eax == 0) goto loc_00289580;  // 00289576 jz 0x00289580
    }
    W32(c.esp + 0x8u, 0x0u);  // 00289578 mov dword ptr [esp+0x08], 0x00
loc_00289580:
    if ((R32(c.ebp + 0xC0u) & 0x106000u) != 0) goto loc_00289788;  // 0028958A jnz 0x00289788
    c.eax = R32(c.ebp + 0x80u);  // 00289590 mov eax, [ebp+0x80]
    if (int32_t(c.eax) <= 0) goto loc_0028974D;  // 00289598 jle 0x0028974D
    Push(c, c.ebx);  // 0028959E push ebx
    Push(c, c.esi);  // 0028959F push esi
    Push(c, c.edi);  // 002895A0 push edi
    Push(c, c.eax);  // 002895A1 push eax
    CallAt(c, 0x002832B0, 0x002895A7);  // 002895A2 call 0x002832B0
    c.ebx = R32(c.ebp + 0x80u);  // 002895A7 mov ebx, [ebp+0x80]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0xC4u));  // 002895AD imul ebx, ebx, 0xC4
    c.esp = c.esp + 0x4u;  // 002895B3 add esp, 0x04
    c.ebx = c.ebx + 0x975FA8u;  // 002895B6 add ebx, 0x975FA8
    CallAt(c, 0x00278AE0, 0x002895C1);  // 002895BC call 0x00278AE0
    CallAt(c, 0x0027A2B0, 0x002895C6);  // 002895C1 call 0x0027A2B0
    c.eax = R32(0x95F534u);  // 002895C6 mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x4u);  // 002895CB mov esi, [eax+0x04]
    CallAt(c, 0x002BE200, 0x002895D3);  // 002895CE call 0x002BE200
    c.esi = c.eax;  // 002895D3 mov esi, eax
    c.esi = c.esi + 0x80u;  // 002895D5 add esi, 0x80
    c.edi = c.esi + 0x3Cu;  // 002895DB lea edi, [esi+0x3C]
    c.eax = c.edi;  // 002895DE mov eax, edi
    CallAt(c, 0x00282D10, 0x002895E5);  // 002895E0 call 0x00282D10
    ua = uint32_t(R8(0x97257Cu)); ub = 0x20u;
    c.xmm[0] = X86Xmm{};  // 002895EC xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002895EF movss [esp+0x10], xmm0
    if ((ua & ub) == 0) goto loc_0028962C;  // 002895F5 jz 0x0028962C
    c.ecx = R32(0x9725D0u);  // 002895F7 mov ecx, [0x009725D0]
    c.edx = R32(0x95F4D8u);  // 002895FD mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00289603 mov eax, [edx+ecx*4]
    if (R32(c.eax + 0x98u) != 0x3u) goto loc_0028962C;  // 0028960D jnz 0x0028962C
    c.ecx = R32(0x8FEF70u);  // 0028960F mov ecx, [0x008FEF70]
    LoadSS(c, 0, R32(0x8FEF70u));  // 00289615 movss xmm0, dword ptr [0x008FEF70]
    Push(c, c.ecx);  // 0028961D push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0028961E movss [esp+0x14], xmm0
    CallAt(c, 0x002803D0, 0x00289629);  // 00289624 call 0x002803D0
    c.esp = c.esp + 0x4u;  // 00289629 add esp, 0x04
loc_0028962C:
    LoadSS(c, 0, R32(0x949500u));  // 0028962C movss xmm0, dword ptr [0x00949500]
    LoadSS(c, 1, R32(0x947D60u));  // 00289634 movss xmm1, dword ptr [0x00947D60]
    LoadSS(c, 2, R32(0x9489C0u));  // 0028963C movss xmm2, dword ptr [0x009489C0]
    LoadSS(c, 3, R32(0x972BC0u));  // 00289644 movss xmm3, dword ptr [0x00972BC0]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0028964C mulss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.edi);  // 00289650 addss xmm3, [edi]
    W32(c.edi, c.xmm[3].u[0]);  // 00289654 movss [edi], xmm3
    LoadSS(c, 3, R32(0x972BC4u));  // 00289658 movss xmm3, dword ptr [0x00972BC4]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 00289660 mulss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.esi + 0x40u);  // 00289664 addss xmm3, [esi+0x40]
    W32(c.esi + 0x40u, c.xmm[3].u[0]);  // 00289669 movss [esi+0x40], xmm3
    LoadSS(c, 3, R32(0x972BC8u));  // 0028966E movss xmm3, dword ptr [0x00972BC8]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 00289676 mulss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.esi + 0x44u);  // 0028967A addss xmm3, [esi+0x44]
    W32(c.esi + 0x44u, c.xmm[3].u[0]);  // 0028967F movss [esi+0x44], xmm3
    LoadSS(c, 0, R32(0x972BCCu));  // 00289684 movss xmm0, dword ptr [0x00972BCC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0028968C mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi);  // 00289690 addss xmm0, [edi]
    W32(c.edi, c.xmm[0].u[0]);  // 00289694 movss [edi], xmm0
    LoadSS(c, 0, R32(0x972BD0u));  // 00289698 movss xmm0, dword ptr [0x00972BD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002896A0 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x40u);  // 002896A4 addss xmm0, [esi+0x40]
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 002896A9 movss [esi+0x40], xmm0
    LoadSS(c, 0, R32(0x972BD4u));  // 002896AE movss xmm0, dword ptr [0x00972BD4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002896B6 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002896BA addss xmm0, xmm3
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 002896BE movss [esi+0x44], xmm0
    LoadSS(c, 0, R32(0x972BD8u));  // 002896C3 movss xmm0, dword ptr [0x00972BD8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002896CB mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi);  // 002896CF addss xmm0, [edi]
    W32(c.edi, c.xmm[0].u[0]);  // 002896D3 movss [edi], xmm0
    LoadSS(c, 0, R32(0x972BDCu));  // 002896D7 movss xmm0, dword ptr [0x00972BDC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002896DF mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x40u);  // 002896E3 addss xmm0, [esi+0x40]
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 002896E8 movss [esi+0x40], xmm0
    LoadSS(c, 0, R32(0x972BE0u));  // 002896ED movss xmm0, dword ptr [0x00972BE0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002896F5 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x44u);  // 002896F9 addss xmm0, [esi+0x44]
    c.eax = c.esp + 0x18u;  // 002896FE lea eax, [esp+0x18]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00289702 movss [esi+0x44], xmm0
    CallAt(c, 0x00285AF0, 0x0028970C);  // 00289707 call 0x00285AF0
    c.edx = c.esi + 0x14u;  // 0028970C lea edx, [esi+0x14]
    Push(c, c.edx);  // 0028970F push edx
    c.eax = c.esp + 0x1Cu;  // 00289710 lea eax, [esp+0x1C]
    CallAt(c, 0x002A45B0, 0x00289719);  // 00289714 call 0x002A45B0
    Push(c, c.ebx);  // 00289719 push ebx
    Push(c, c.ebp);  // 0028971A push ebp
    CallAt(c, 0x002840E0, 0x00289720);  // 0028971B call 0x002840E0
    c.eax = R32(c.esp + 0x1Cu);  // 00289720 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00289724 mov ecx, [esp+0x20]
    c.edx = R32(0x95F534u);  // 00289728 mov edx, [0x0095F534]
    Push(c, c.eax);  // 0028972E push eax
    Push(c, c.ecx);  // 0028972F push ecx
    W32(c.esi + 0x4u, 0xCu);  // 00289730 mov dword ptr [esi+0x04], 0x0C
    c.eax = R32(c.edx + 0x4u);  // 00289737 mov eax, [edx+0x04]
    Push(c, c.esi);  // 0028973A push esi
    c.ecx = c.ebp;  // 0028973B mov ecx, ebp
    CallAt(c, 0x00288850, 0x00289742);  // 0028973D call 0x00288850
    c.esp = c.esp + 0x18u;  // 00289742 add esp, 0x18
    c.edi = Pop(c);  // 00289745 pop edi
    c.esi = Pop(c);  // 00289746 pop esi
    c.ebx = Pop(c);  // 00289747 pop ebx
    c.ebp = Pop(c);  // 00289748 pop ebp
    c.esp = c.esp + 0x14u;  // 00289749 add esp, 0x14
    return Ret(c);  // 0028974C ret
loc_0028974D:
    LoadSS(c, 0, R32(0x972BF0u));  // 0028974D movss xmm0, dword ptr [0x00972BF0]
    W32(0x972FA0u, c.xmm[0].u[0]);  // 00289755 movss [0x00972FA0], xmm0
    LoadSS(c, 0, R32(0x972BF4u));  // 0028975D movss xmm0, dword ptr [0x00972BF4]
    W32(0x972FA4u, c.xmm[0].u[0]);  // 00289765 movss [0x00972FA4], xmm0
    c.xmm[0] = X86Xmm{};  // 0028976D xorps xmm0, xmm0
    W32(0x972FA8u, c.xmm[0].u[0]);  // 00289770 movss [0x00972FA8], xmm0
    W32(0x972FACu, c.xmm[0].u[0]);  // 00289778 movss [0x00972FAC], xmm0
    W32(0x972FB0u, c.xmm[0].u[0]);  // 00289780 movss [0x00972FB0], xmm0
loc_00289788:
    c.ebp = Pop(c);  // 00289788 pop ebp
    c.esp = c.esp + 0x14u;  // 00289789 add esp, 0x14
    return Ret(c);  // 0028978C ret
}
}  // namespace decomp

DECOMP_FUNC(00289540) { decomp::CG_AddViewWeapon(ctx); }

// ---- a3 large ----
// Agent 3, the large functions of 0x1E0000 and above (300+ instructions), one at a time.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked in play and with hand-written cases (tools/decomp/tests/a3_large.h) and the branch search (autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CG_OffsetAltTankCamView (00286DA0): the view origin (0x972BB0) of a player in a tank (0x9481E4 set, the
// snapshot's player type 0x972A38 of 2 with flag 0x100000 of 0x972610): the vehicle (the handle 0x9729B8, 0x13860)
// posed (0x2821E0) and its tag 0x838A48 (registered once into 0x98EE68) in the world (0x2E6420). When "0x9725D8 is
// 0" matches "the vehicle's +2 is not 1", the third-person view: the predicted origin's delta (0x9725A4.. scaled,
// 0x9725EC..) to 0x961798 when 0x98AD49 was set, which is cleared; the view angles (0x972BF0, roll 0) to axes
// (0x2A4610), the forward flattened (0x297770) and the view pulled back from the tag by the zoom (0x972BF0's
// distance and 0x8FEFA0..0x8FEFB0), raised by the def's +0x1C0 plus 0x95F66C. Otherwise the view sits at the tag
// 0x838A34 (into 0x98EE64) or, without it, the tag 0x838A28 (into 0x98EE60) pushed by its axes; the delta the
// other way when 0x98AD49 was clear, which is set. Then a trace (0x286D00, mask 0xE231) from the vehicle's raised
// origin keeps the view out of the world; when its fraction is not 0x83EB10 a second trace from a point raised by
// the shortfall gives the end.
void CG_OffsetAltTankCamView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00286DA0 push ebp
    c.ebp = c.esp;  // 00286DA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00286DA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 00286DA6 sub esp, 0xB4
    c.xmm[0] = X86Xmm{};  // 00286DAC xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x8FEFB0u));  // 00286DAF movss xmm1, dword ptr [0x008FEFB0]
    c.eax = R32(0x9481E4u);  // 00286DB7 mov eax, [0x009481E4]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00286DBE subss xmm0, xmm1
    Push(c, c.ebx);  // 00286DC2 push ebx
    Push(c, c.esi);  // 00286DC3 push esi
    Push(c, c.edi);  // 00286DC4 push edi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00286DC5 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00286DC9 movaps [esp+0x60], xmm0
    c.xmm[0].u[0] = c.xmm[1].u[0];  // 00286DCE movss xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00286DD2 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00286DD6 movaps [esp+0x70], xmm0
    if (ua == 0) goto loc_002873D4;  // 00286DDB jz 0x002873D4
    if (R32(0x972A38u) != 0x2u) goto loc_002873D4;  // 00286DE8 jnz 0x002873D4
    if ((R32(0x972610u) & 0x100000u) == 0) goto loc_002873D4;  // 00286DF8 jz 0x002873D4
    c.eax = 0x9729B8u;  // 00286DFE mov eax, 0x9729B8
    CallAt(c, 0x00013860, 0x00286E08);  // 00286E03 call 0x00013860
    if (c.eax == 0) goto loc_002873D4;  // 00286E0A jz 0x002873D4
    c.eax = 0x9729B8u;  // 00286E10 mov eax, 0x9729B8
    CallAt(c, 0x00013860, 0x00286E1A);  // 00286E15 call 0x00013860
    c.edi = c.eax;  // 00286E1A mov edi, eax
    Push(c, c.edi);  // 00286E1C push edi
    CallAt(c, 0x002821E0, 0x00286E22);  // 00286E1D call 0x002821E0
    SetLow8(c.eax, uint32_t(R8(0x98EE6Cu)));  // 00286E22 mov al, byte ptr [0x0098EE6C]
    c.esp = c.esp + 0x4u;  // 00286E27 add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 00286E2C jnz 0x00286E4A
        c.eax = R32(0x98EE6Cu);  // 00286E2E mov eax, [0x0098EE6C]
        c.eax = c.eax | 0x1u;  // 00286E33 or eax, 0x01
        c.edx = 0x838A48u;  // 00286E36 mov edx, 0x838A48
        W32(0x98EE6Cu, c.eax);  // 00286E3B mov [0x0098EE6C], eax
        CallAt(c, 0x00292FE0, 0x00286E45);  // 00286E40 call 0x00292FE0
        W32(0x98EE68u, c.eax);  // 00286E45 mov [0x0098EE68], eax
    }
    c.esi = R32(0x98EE68u);  // 00286E4A mov esi, [0x0098EE68]
    c.eax = c.esp + 0x80u;  // 00286E50 lea eax, [esp+0x80]
    Push(c, c.eax);  // 00286E57 push eax
    CallAt(c, 0x002E6420, 0x00286E5D);  // 00286E58 call 0x002E6420
    c.esp = c.esp + 0x4u;  // 00286E5D add esp, 0x04
    if (c.eax == 0) goto loc_002873D4;  // 00286E62 jz 0x002873D4
    c.ecx = R32(c.edi + 0x248u);  // 00286E68 mov ecx, [edi+0x248]
    LoadSS(c, 0, R32(0x9725D8u));  // 00286E6E movss xmm0, dword ptr [0x009725D8]
    c.xmm[4] = X86Xmm{};  // 00286E76 xorps xmm4, xmm4
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));  // 00286E79 movsx edx, word ptr [ecx+0x178]
    c.ebx = R32(c.edx * 4 + 0x950A28u);  // 00286E80 mov ebx, [edx*4+0x950A28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 00286E8A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00286E8E jp 0x00286E97
        c.eax = 0x1u;  // 00286E90 mov eax, 0x01
        goto loc_00286E99;  // 00286E95 jmp 0x00286E99
    }
    c.eax = 0u;  // 00286E97 xor eax, eax
loc_00286E99:
    SetLow8(c.edx, uint32_t(R8(c.edi + 0x2u)));  // 00286E99 mov dl, byte ptr [edi+0x02]
    c.ecx = 0u;  // 00286E9C xor ecx, ecx
    SetLow8(c.ecx, ((c.edx & 0xFF) != 0x1u) ? 1u : 0u);  // 00286EA1 setnz cl
    if (c.eax != c.ecx) goto loc_002870D5;  // 00286EA6 jnz 0x002870D5
    SetLow8(c.eax, uint32_t(R8(0x98AD49u)));  // 00286EAC mov al, byte ptr [0x0098AD49]
    if ((c.eax & 0xFF) != 0) {  // 00286EB3 jz 0x00286F25
        LoadSS(c, 0, R32(0x83EBD4u));  // 00286EB5 movss xmm0, dword ptr [0x0083EBD4]
        c.xmm[1].f[0] = float(int32_t(R32(0x9725A4u)));  // 00286EBD cvtsi2ss xmm1, [0x009725A4]
        c.xmm[2].f[0] = float(int32_t(R32(0x9725A8u)));  // 00286EC5 cvtsi2ss xmm2, [0x009725A8]
        c.xmm[3].f[0] = float(int32_t(R32(0x9725ACu)));  // 00286ECD cvtsi2ss xmm3, [0x009725AC]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00286ED5 mulss xmm2, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00286ED9 mulss xmm1, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 00286EDD mulss xmm3, xmm0
        LoadSS(c, 0, R32(0x9725ECu));  // 00286EE1 movss xmm0, dword ptr [0x009725EC]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00286EE9 subss xmm0, xmm1
        LoadSS(c, 1, R32(0x9725F0u));  // 00286EED movss xmm1, dword ptr [0x009725F0]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EAF4u);  // 00286EF5 addss xmm0, [0x0083EAF4]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00286EFD subss xmm1, xmm2
        LoadSS(c, 2, R32(0x9725F4u));  // 00286F01 movss xmm2, dword ptr [0x009725F4]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00286F09 subss xmm2, xmm3
        W32(0x961798u, c.xmm[0].u[0]);  // 00286F0D movss [0x00961798], xmm0
        W32(0x96179Cu, c.xmm[1].u[0]);  // 00286F15 movss [0x0096179C], xmm1
        W32(0x9617A0u, c.xmm[2].u[0]);  // 00286F1D movss [0x009617A0], xmm2
    }
    c.edx = c.esp + 0x20u;  // 00286F25 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00286F29 push edx
    c.eax = 0x972BF0u;  // 00286F2A mov eax, 0x972BF0
    W8(0x98AD49u, uint8_t(0x0u));  // 00286F2F mov byte ptr [0x0098AD49], 0x00
    W32(0x972BF8u, c.xmm[4].u[0]);  // 00286F36 movss [0x00972BF8], xmm4
    CallAt(c, 0x002A4610, 0x00286F43);  // 00286F3E call 0x002A4610
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00286F43 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00286F49 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00286F4F movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00286F55 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 00286F5B xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 00286F5E add esp, 0x04
    c.esi = c.esp + 0x10u;  // 00286F61 lea esi, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00286F65 movss [esp+0x18], xmm0
    CallAt(c, 0x00297770, 0x00286F70);  // 00286F6B call 0x00297770
    LoadSS(c, 2, R32(0x972BF0u));  // 00286F70 movss xmm2, dword ptr [0x00972BF0]
    LoadSS(c, 0, R32(0x8FEFACu));  // 00286F78 movss xmm0, dword ptr [0x008FEFAC]
    c.xmm[1] = X86Xmm{};  // 00286F80 xorps xmm1, xmm1
    LoadSS(c, 3, R32(0x83EBA8u));  // 00286F83 movss xmm3, dword ptr [0x0083EBA8]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00286F8B addss xmm2, xmm0
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) goto loc_00286FA3;  // 00286F92 jnbe 0x00286FA3
    c.xmm[1] = c.xmm[0];  // 00286F94 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00286F97 mulss xmm1, xmm3
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_00286FA3;  // 00286F9E jnbe 0x00286FA3
    c.xmm[1] = c.xmm[2];  // 00286FA0 movaps xmm1, xmm2
loc_00286FA3:
    LoadSS(c, 2, R32(0x8FEFA8u));  // 00286FA3 movss xmm2, dword ptr [0x008FEFA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00286FAB mulss xmm0, xmm3
    LoadSS(c, 3, R32(0x8FEFA4u));  // 00286FAF movss xmm3, dword ptr [0x008FEFA4]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00286FB7 divss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00286FBB movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00286FBE mulss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00286FC2 mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00286FC6 subss xmm0, xmm3
    c.xmm[5] = c.xmm[0];  // 00286FCA movaps xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x10u);  // 00286FCD mulss xmm5, [esp+0x10]
    c.xmm[5].f[0] = c.xmm[5].f[0] + F(c.esp + 0xB0u);  // 00286FD3 addss xmm5, [esp+0xB0]
    c.xmm[6] = c.xmm[0];  // 00286FDC movaps xmm6, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 00286FDF mulss xmm0, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xB8u);  // 00286FE5 addss xmm0, [esp+0xB8]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x14u);  // 00286FEE mulss xmm6, [esp+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esp + 0xB4u);  // 00286FF4 addss xmm6, [esp+0xB4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00286FFD movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8FEFA0u));  // 00287003 movss xmm0, dword ptr [0x008FEFA0]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0028700E jbe 0x00287019
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00287010 divss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 00287014 movaps xmm0, xmm1
        goto loc_00287021;  // 00287017 jmp 0x00287021
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00287019 movss xmm0, dword ptr [0x0083EB20]
loc_00287021:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8DA6DCu);  // 00287021 mulss xmm0, [0x008DA6DC]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 00287029 movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0028702F movss xmm2, dword ptr [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 00287035 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x20u);  // 00287038 mulss xmm1, [esp+0x20]
    c.xmm[4] = c.xmm[0];  // 0028703E movaps xmm4, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 00287041 mulss xmm0, [esp+0x28]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x24u);  // 00287047 mulss xmm4, [esp+0x24]
    c.xmm[7] = c.xmm[0];  // 0028704D movaps xmm7, xmm0
    LoadSS(c, 0, R32(0x95F668u));  // 00287050 movss xmm0, dword ptr [0x0095F668]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00287058 mulss xmm2, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0028705C mulss xmm3, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 00287060 addss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 00287064 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 00287068 movss xmm4, dword ptr [esp+0x34]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0028706E mulss xmm4, xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1C0u));  // 00287072 movss xmm0, dword ptr [ebx+0x1C0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95F66Cu);  // 0028707A addss xmm0, [0x0095F66C]
    c.xmm[1] = c.xmm[0];  // 00287082 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x38u);  // 00287085 mulss xmm1, [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0028708B addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0028708F movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x3Cu);  // 00287092 mulss xmm2, [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x40u);  // 00287098 mulss xmm0, [esp+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0028709E addss xmm4, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 002870A2 addss xmm2, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002870A6 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x18u);  // 002870AA addss xmm0, [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];  // 002870B0 addss xmm1, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 002870B4 addss xmm2, xmm6
    W32(0x972BB0u, c.xmm[1].u[0]);  // 002870B8 movss [0x00972BB0], xmm1
    W32(0x972BB4u, c.xmm[2].u[0]);  // 002870C0 movss [0x00972BB4], xmm2
    W32(0x972BB8u, c.xmm[0].u[0]);  // 002870C8 movss [0x00972BB8], xmm0
    goto loc_002872B3;  // 002870D0 jmp 0x002872B3
loc_002870D5:
    if ((uint32_t(R8(0x98EE6Cu)) & 0x2u) == 0) {  // 002870DC jnz 0x002870FA
        c.eax = R32(0x98EE6Cu);  // 002870DE mov eax, [0x0098EE6C]
        c.eax = c.eax | 0x2u;  // 002870E3 or eax, 0x02
        c.edx = 0x838A34u;  // 002870E6 mov edx, 0x838A34
        W32(0x98EE6Cu, c.eax);  // 002870EB mov [0x0098EE6C], eax
        CallAt(c, 0x00292FE0, 0x002870F5);  // 002870F0 call 0x00292FE0
        W32(0x98EE64u, c.eax);  // 002870F5 mov [0x0098EE64], eax
    }
    c.esi = R32(0x98EE64u);  // 002870FA mov esi, [0x0098EE64]
    c.eax = c.esp + 0x20u;  // 00287100 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00287104 push eax
    CallAt(c, 0x002E6420, 0x0028710A);  // 00287105 call 0x002E6420
    c.esp = c.esp + 0x4u;  // 0028710A add esp, 0x04
    if (c.eax != 0) {  // 0028710F jz 0x00287138
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 00287111 movss xmm0, dword ptr [esp+0x50]
        W32(0x972BB0u, c.xmm[0].u[0]);  // 00287117 movss [0x00972BB0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 0028711F movss xmm0, dword ptr [esp+0x54]
        W32(0x972BB4u, c.xmm[0].u[0]);  // 00287125 movss [0x00972BB4], xmm0
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 0028712D movss xmm0, dword ptr [esp+0x58]
        goto loc_0028722B;  // 00287133 jmp 0x0028722B
    }
    SetLow8(c.ecx, uint32_t(R8(0x98EE6Cu)));  // 00287138 mov cl, byte ptr [0x0098EE6C]
    c.eax = 0x4u;  // 0028713E mov eax, 0x04
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 00287145 jnz 0x00287164
        c.ecx = R32(0x98EE6Cu);  // 00287147 mov ecx, [0x0098EE6C]
        c.ecx = c.ecx | c.eax;  // 0028714D or ecx, eax
        c.edx = 0x838A28u;  // 0028714F mov edx, 0x838A28
        W32(0x98EE6Cu, c.ecx);  // 00287154 mov [0x0098EE6C], ecx
        CallAt(c, 0x00292FE0, 0x0028715F);  // 0028715A call 0x00292FE0
        W32(0x98EE60u, c.eax);  // 0028715F mov [0x0098EE60], eax
    }
    c.esi = R32(0x98EE60u);  // 00287164 mov esi, [0x0098EE60]
    c.ecx = c.esp + 0x20u;  // 0028716A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0028716E push ecx
    CallAt(c, 0x002E6420, 0x00287174);  // 0028716F call 0x002E6420
    c.esp = c.esp + 0x4u;  // 00287174 add esp, 0x04
    if (c.eax == 0) goto loc_002873D4;  // 00287179 jz 0x002873D4
    LoadSS(c, 3, R32(0x83EE38u));  // 0028717F movss xmm3, dword ptr [0x0083EE38]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00287187 movss xmm0, dword ptr [esp+0x20]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0028718D movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00287193 movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 00287199 movss xmm4, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0028719F mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x50u);  // 002871A3 addss xmm0, [esp+0x50]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002871A9 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x54u);  // 002871AD addss xmm1, [esp+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002871B3 mulss xmm2, xmm3
    LoadSS(c, 3, R32(0x83EC9Cu));  // 002871B7 movss xmm3, dword ptr [0x0083EC9C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x58u);  // 002871BF addss xmm2, [esp+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002871C5 mulss xmm4, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002871C9 subss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 002871CD movss xmm4, dword ptr [esp+0x34]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002871D3 mulss xmm4, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002871D7 subss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 002871DB movss xmm4, dword ptr [esp+0x38]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002871E1 mulss xmm4, xmm3
    LoadSS(c, 3, R32(0x83EB98u));  // 002871E5 movss xmm3, dword ptr [0x0083EB98]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002871ED subss xmm2, xmm4
    LoadSS(c, 4, R32(c.esp + 0x40u));  // 002871F1 movss xmm4, dword ptr [esp+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002871F7 mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 002871FB addss xmm4, xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002871FF movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00287205 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00287209 addss xmm0, xmm1
    W32(0x972BB4u, c.xmm[0].u[0]);  // 0028720D movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00287215 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0028721B mulss xmm0, xmm3
    W32(0x972BB0u, c.xmm[4].u[0]);  // 0028721F movss [0x00972BB0], xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00287227 addss xmm0, xmm2
loc_0028722B:
    ua = uint32_t(R8(0x98AD49u)); ub = 0x1u;
    W32(0x972BB8u, c.xmm[0].u[0]);  // 00287232 movss [0x00972BB8], xmm0
    if (ua != ub) {  // 0028723A jz 0x002872AC
        LoadSS(c, 0, R32(0x83EBD4u));  // 0028723C movss xmm0, dword ptr [0x0083EBD4]
        c.xmm[1].f[0] = float(int32_t(R32(0x9725A4u)));  // 00287244 cvtsi2ss xmm1, [0x009725A4]
        c.xmm[2].f[0] = float(int32_t(R32(0x9725A8u)));  // 0028724C cvtsi2ss xmm2, [0x009725A8]
        c.xmm[3].f[0] = float(int32_t(R32(0x9725ACu)));  // 00287254 cvtsi2ss xmm3, [0x009725AC]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0028725C mulss xmm2, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00287260 mulss xmm1, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 00287264 mulss xmm3, xmm0
        LoadSS(c, 0, R32(0x9725ECu));  // 00287268 movss xmm0, dword ptr [0x009725EC]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00287270 subss xmm0, xmm1
        LoadSS(c, 1, R32(0x9725F0u));  // 00287274 movss xmm1, dword ptr [0x009725F0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EAF4u);  // 0028727C subss xmm0, [0x0083EAF4]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00287284 subss xmm1, xmm2
        LoadSS(c, 2, R32(0x9725F4u));  // 00287288 movss xmm2, dword ptr [0x009725F4]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00287290 subss xmm2, xmm3
        W32(0x961798u, c.xmm[0].u[0]);  // 00287294 movss [0x00961798], xmm0
        W32(0x96179Cu, c.xmm[1].u[0]);  // 0028729C movss [0x0096179C], xmm1
        W32(0x9617A0u, c.xmm[2].u[0]);  // 002872A4 movss [0x009617A0], xmm2
    }
    W8(0x98AD49u, uint8_t(0x1u));  // 002872AC mov byte ptr [0x0098AD49], 0x01
loc_002872B3:
    c.edx = R32(0x9729B8u);  // 002872B3 mov edx, [0x009729B8]
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002872B9 movss xmm0, dword ptr [esp+0xB0]
    Push(c, c.edx);  // 002872C2 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002872C3 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB8u));  // 002872C9 movss xmm0, dword ptr [esp+0xB8]
    c.eax = c.esp + 0x74u;  // 002872D2 lea eax, [esp+0x74]
    Push(c, c.eax);  // 002872D6 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002872D7 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1C0u));  // 002872DD movss xmm0, dword ptr [ebx+0x1C0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95F66Cu);  // 002872E5 addss xmm0, [0x0095F66C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83066Cu);  // 002872ED mulss xmm0, [0x0083066C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xC0u);  // 002872F5 addss xmm0, [esp+0xC0]
    c.ecx = c.esp + 0x68u;  // 002872FE lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00287302 push ecx
    c.edx = c.esp + 0x1Cu;  // 00287303 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00287307 push edx
    c.eax = c.esp + 0x30u;  // 00287308 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0028730C push eax
    c.eax = 0xE231u;  // 0028730D mov eax, 0xE231
    c.ecx = 0x972BB0u;  // 00287312 mov ecx, 0x972BB0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00287317 movss [esp+0x2C], xmm0
    CallAt(c, 0x00286D00, 0x00287322);  // 0028731D call 0x00286D00
    x87_push(c, double(F(c.esp + 0x54u)));  // 00287322 fld [esp+0x54]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00287326 fld [0x0083EB10]
    c.esp = c.esp + 0x14u;  // 0028732C add esp, 0x14
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0028732F fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00287331 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00287333 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002873D4;  // 00287337 jnp 0x002873D4
    c.ecx = R32(0x9729B8u);  // 0028733D mov ecx, [0x009729B8]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00287343 movss xmm0, dword ptr [esp+0x20]
    Push(c, c.ecx);  // 00287349 push ecx
    W32(0x972BB0u, c.xmm[0].u[0]);  // 0028734A movss [0x00972BB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00287352 movss xmm0, dword ptr [esp+0x28]
    c.edx = c.esp + 0x74u;  // 00287358 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0028735C push edx
    W32(0x972BB4u, c.xmm[0].u[0]);  // 0028735D movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00287365 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0028736D subss xmm0, [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEACu);  // 00287373 mulss xmm0, [0x0083EEAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x30u);  // 0028737B addss xmm0, [esp+0x30]
    c.eax = c.esp + 0x68u;  // 00287381 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00287385 push eax
    c.ecx = c.esp + 0x1Cu;  // 00287386 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0028738A push ecx
    c.edx = c.esp + 0x30u;  // 0028738B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0028738F push edx
    c.eax = 0xE231u;  // 00287390 mov eax, 0xE231
    c.ecx = 0x972BB0u;  // 00287395 mov ecx, 0x972BB0
    W32(0x972BB8u, c.xmm[0].u[0]);  // 0028739A movss [0x00972BB8], xmm0
    CallAt(c, 0x00286D00, 0x002873A7);  // 002873A2 call 0x00286D00
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002873A7 movss xmm0, dword ptr [esp+0x34]
    W32(0x972BB0u, c.xmm[0].u[0]);  // 002873AD movss [0x00972BB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002873B5 movss xmm0, dword ptr [esp+0x38]
    W32(0x972BB4u, c.xmm[0].u[0]);  // 002873BB movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002873C3 movss xmm0, dword ptr [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 002873C9 add esp, 0x14
    W32(0x972BB8u, c.xmm[0].u[0]);  // 002873CC movss [0x00972BB8], xmm0
loc_002873D4:
    c.edi = Pop(c);  // 002873D4 pop edi
    c.esi = Pop(c);  // 002873D5 pop esi
    c.ebx = Pop(c);  // 002873D6 pop ebx
    c.esp = c.ebp;  // 002873D7 mov esp, ebp
    c.ebp = Pop(c);  // 002873D9 pop ebp
    return Ret(c);  // 002873DA ret
}
}  // namespace decomp

DECOMP_FUNC(00286DA0) { decomp::CG_OffsetAltTankCamView(ctx); }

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

// CG_DrawActive (00286BC0): draws the active 3D view and the intro screen
void CG_DrawActive(X86Context& c) {
    uint32_t ua = 0;
    goto loc_00286BC0;
loc_00279650:
    c.eax = R32(0x971AA4u);  // 00279650 mov eax, [0x00971AA4]
    if (c.eax != 0) goto loc_00279692;  // 00279657 jnz 0x00279692
    c.eax = R32(0x98AD4Cu);  // 00279659 mov eax, [0x0098AD4C]
    if (c.eax != 0) goto loc_00279692;  // 00279660 jnz 0x00279692
    CallAt(c, 0x002B1CA0, 0x00279667);  // 00279662 call 0x002B1CA0
    c.ecx = R32(0x98AD50u);  // 00279667 mov ecx, [0x0098AD50]
    if (int32_t(c.ecx) <= int32_t(c.eax)) {  // 0027966F jnle 0x00279678
        c.edx = c.eax - 0x64u;  // 00279671 lea edx, [eax-0x64]
        if (int32_t(c.ecx) > int32_t(c.edx)) goto loc_00279692;  // 00279676 jnle 0x00279692
    }
    W32(0x98AD50u, c.eax);  // 00279678 mov [0x0098AD50], eax
    W32(0x98AD4Cu, 0x1u);  // 0027967D mov dword ptr [0x0098AD4C], 0x01
    CallAt(c, 0x002F1E60, 0x0027968C);  // 00279687 call 0x002F1E60
    W32(0x98AD4Cu, R32(0x98AD4Cu) - 1u);  // 0027968C dec [0x0098AD4C]
loc_00279692:
    return Ret(c);  // 00279692 ret
loc_00285F80:
    c.eax = R32(0x971A88u);  // 00285F80 mov eax, [0x00971A88]
    if (c.eax != 0) goto loc_002860E3;  // 00285F87 jnz 0x002860E3
    c.eax = R32(0x971A8Cu);  // 00285F8D mov eax, [0x00971A8C]
    if (c.eax != 0) goto loc_002860E3;  // 00285F94 jnz 0x002860E3
    Push(c, 0x1u);  // 00285F9A push 0x01
    CallAt(c, 0x00062FC0, 0x00285FA1);  // 00285F9C call 0x00062FC0
    c.eax = R32(0x973008u);  // 00285FA1 mov eax, [0x00973008]
    c.esp = c.esp + 0x4u;  // 00285FA6 add esp, 0x04
    if (c.eax == 0) {  // 00285FAB jnz 0x00285FB6
        c.eax = R32(0x949474u);  // 00285FAD mov eax, [0x00949474]
        if (c.eax != 0) goto loc_00285FBB;  // 00285FB4 jnz 0x00285FBB
    }
    return Jump(c, 0x00278150);  // 00285FB6 jmp 0x00278150
loc_00285FBB:
    SetLow8(c.eax, uint32_t(R8(0x8DCE6Au)));  // 00285FBB mov al, byte ptr [0x008DCE6A]
    if ((c.eax & 0xFF) == 0) goto loc_00285FDB;  // 00285FC2 jz 0x00285FDB
    SetLow8(c.eax, uint32_t(R8(0x95F91Fu)));  // 00285FC4 mov al, byte ptr [0x0095F91F]
    if ((c.eax & 0xFF) != 0) goto loc_00285FDB;  // 00285FCB jnz 0x00285FDB
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 00285FCD mov al, byte ptr [0x0095F919]
    if ((c.eax & 0xFF) != 0) goto loc_00285FF3;  // 00285FD4 jnz 0x00285FF3
    CallAt(c, 0x0027D180, 0x00285FDB);  // 00285FD6 call 0x0027D180
loc_00285FDB:
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 00285FDB mov al, byte ptr [0x0095F919]
    if ((c.eax & 0xFF) != 0) goto loc_00285FF3;  // 00285FE2 jnz 0x00285FF3
    CallAt(c, 0x00277ED0, 0x00285FE9);  // 00285FE4 call 0x00277ED0
    CallAt(c, 0x002780A0, 0x00285FEE);  // 00285FE9 call 0x002780A0
    CallAt(c, 0x00282340, 0x00285FF3);  // 00285FEE call 0x00282340
loc_00285FF3:
    Push(c, 0x0u);  // 00285FF3 push 0x00
    Push(c, 0x82E098u);  // 00285FF5 push 0x82E098
    Push(c, 0x8344F4u);  // 00285FFA push 0x8344F4
    CallAt(c, 0x0029C2D0, 0x00286004);  // 00285FFF call 0x0029C2D0
    c.ecx = R32(c.eax + 0x20u);  // 00286004 mov ecx, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 00286007 add esp, 0x0C
    if (c.ecx == 0) goto loc_0028605A;  // 0028600C jz 0x0028605A
    c.eax = R32(0x971AA8u);  // 0028600E mov eax, [0x00971AA8]
    if (int32_t(R32(c.eax + 0x34u)) >= int32_t(0x4u)) goto loc_0028603E;  // 00286017 jnl 0x0028603E
    CallAt(c, 0x00285260, 0x0028601E);  // 00286019 call 0x00285260
    SetLow8(c.eax, uint32_t(R8(0x8DCE6Au)));  // 0028601E mov al, byte ptr [0x008DCE6A]
    if ((c.eax & 0xFF) == 0) goto loc_0028603E;  // 00286025 jz 0x0028603E
    SetLow8(c.eax, uint32_t(R8(0x95F91Fu)));  // 00286027 mov al, byte ptr [0x0095F91F]
    if ((c.eax & 0xFF) != 0) goto loc_0028603E;  // 0028602E jnz 0x0028603E
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 00286030 mov al, byte ptr [0x0095F919]
    if ((c.eax & 0xFF) != 0) goto loc_0028603E;  // 00286037 jnz 0x0028603E
    CallAt(c, 0x002824F0, 0x0028603E);  // 00286039 call 0x002824F0
loc_0028603E:
    c.ecx = R32(0x971AA8u);  // 0028603E mov ecx, [0x00971AA8]
    if (int32_t(R32(c.ecx + 0x34u)) >= int32_t(0x4u)) goto loc_002860A4;  // 00286048 jnl 0x002860A4
    c.eax = R32(0x948C94u);  // 0028604A mov eax, [0x00948C94]
    if (c.eax == 0) goto loc_002860A4;  // 00286051 jz 0x002860A4
    CallAt(c, 0x00284B90, 0x00286058);  // 00286053 call 0x00284B90
    goto loc_002860A4;  // 00286058 jmp 0x002860A4
loc_0028605A:
    c.edx = R32(0x971AA8u);  // 0028605A mov edx, [0x00971AA8]
    if (int32_t(R32(c.edx + 0x34u)) >= int32_t(0x4u)) goto loc_00286074;  // 00286064 jnl 0x00286074
    c.eax = R32(0x948C94u);  // 00286066 mov eax, [0x00948C94]
    if (c.eax == 0) goto loc_00286074;  // 0028606D jz 0x00286074
    CallAt(c, 0x00284B90, 0x00286074);  // 0028606F call 0x00284B90
loc_00286074:
    c.eax = R32(0x971AA8u);  // 00286074 mov eax, [0x00971AA8]
    if (int32_t(R32(c.eax + 0x34u)) >= int32_t(0x4u)) goto loc_002860A4;  // 0028607D jnl 0x002860A4
    CallAt(c, 0x00285260, 0x00286084);  // 0028607F call 0x00285260
    SetLow8(c.eax, uint32_t(R8(0x8DCE6Au)));  // 00286084 mov al, byte ptr [0x008DCE6A]
    if ((c.eax & 0xFF) == 0) goto loc_002860A4;  // 0028608B jz 0x002860A4
    SetLow8(c.eax, uint32_t(R8(0x95F91Fu)));  // 0028608D mov al, byte ptr [0x0095F91F]
    if ((c.eax & 0xFF) != 0) goto loc_002860A4;  // 00286094 jnz 0x002860A4
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 00286096 mov al, byte ptr [0x0095F919]
    if ((c.eax & 0xFF) != 0) goto loc_002860B7;  // 0028609D jnz 0x002860B7
    CallAt(c, 0x002824F0, 0x002860A4);  // 0028609F call 0x002824F0
loc_002860A4:
    SetLow8(c.eax, uint32_t(R8(0x95F919u)));  // 002860A4 mov al, byte ptr [0x0095F919]
    if ((c.eax & 0xFF) != 0) goto loc_002860B7;  // 002860AB jnz 0x002860B7
    CallAt(c, 0x00277CA0, 0x002860B2);  // 002860AD call 0x00277CA0
    CallAt(c, 0x002761B0, 0x002860B7);  // 002860B2 call 0x002761B0
loc_002860B7:
    CallAt(c, 0x0027BD90, 0x002860BC);  // 002860B7 call 0x0027BD90
    CallAt(c, 0x00281F30, 0x002860C1);  // 002860BC call 0x00281F30
    if (c.eax == 0) {  // 002860C3 jnz 0x002860CA
        CallAt(c, 0x0027D450, 0x002860CA);  // 002860C5 call 0x0027D450
    }
    CallAt(c, 0x00276530, 0x002860CF);  // 002860CA call 0x00276530
    CallAt(c, 0x002764C0, 0x002860D4);  // 002860CF call 0x002764C0
    CallAt(c, 0x0030FCA0, 0x002860D9);  // 002860D4 call 0x0030FCA0
    CallAt(c, 0x00278150, 0x002860DE);  // 002860D9 call 0x00278150
    return Jump(c, 0x0005E730);  // 002860DE jmp 0x0005E730
loc_002860E3:
    return Ret(c);  // 002860E3 ret
loc_00286BC0:
    c.eax = R32(0x971AA8u);  // 00286BC0 mov eax, [0x00971AA8]
    if (c.eax == 0) {  // 00286BC7 jnz 0x00286BCE
        goto loc_00279650;  // 00286BC9 jmp 0x00279650
    }
    c.ecx = R32(0x972BE8u);  // 00286BCE mov ecx, [0x00972BE8]
    c.eax = R32(0x9493E4u);  // 00286BD4 mov eax, [0x009493E4]
    c.ecx = c.ecx | 0x10u;  // 00286BD9 or ecx, 0x10
    ua = c.eax;
    W32(0x972BE8u, c.ecx);  // 00286BDE mov [0x00972BE8], ecx
    if (ua == 0) {  // 00286BE4 jnz 0x00286BF0
        c.eax = c.ecx;  // 00286BE6 mov eax, ecx
        c.eax = c.eax & 0xFFFFFFEFu;  // 00286BE8 and eax, 0xFFFFFFEF
        W32(0x972BE8u, c.eax);  // 00286BEB mov [0x00972BE8], eax
    }
    Push(c, 0x972B90u);  // 00286BF0 push 0x972B90
    CallAt(c, R32(0x928524u), 0x00286BFB);  // 00286BF5 call [0x00928524]
    c.esp = c.esp + 0x4u;  // 00286BFB add esp, 0x04
    CallAt(c, 0x00277C50, 0x00286C03);  // 00286BFE call 0x00277C50
    c.eax = R32(0x8D9D48u);  // 00286C03 mov eax, [0x008D9D48]
    if (c.eax != 0) {  // 00286C0A jz 0x00286C11
        goto loc_00285F80;  // 00286C0C jmp 0x00285F80
    }
    return Ret(c);  // 00286C11 ret
}

// CG_Init (0028B7C0): initialises the client game for a map
void CG_Init(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0028B7C0 push ecx
    Push(c, c.esi);  // 0028B7C1 push esi
    Push(c, c.edi);  // 0028B7C2 push edi
    c.eax = 0u;  // 0028B7C3 xor eax, eax
    c.ecx = 0x1E3u;  // 0028B7C5 mov ecx, 0x1E3
    c.edi = 0x975818u;  // 0028B7CA mov edi, 0x975818
    x86_rep_stos(c, kernel::g_base, 4);  // 0028B7CF rep stosd
    c.ecx = 0x119Cu;  // 0028B7D1 mov ecx, 0x119C
    c.edi = 0x975FA8u;  // 0028B7D6 mov edi, 0x975FA8
    x86_rep_stos(c, kernel::g_base, 4);  // 0028B7DB rep stosd
    c.ecx = 0x200u;  // 0028B7DD mov ecx, 0x200
    c.edi = 0x949A98u;  // 0028B7E2 mov edi, 0x949A98
    c.edx = 0x838CF4u;  // 0028B7E7 mov edx, 0x838CF4
    x86_rep_stos(c, kernel::g_base, 4);  // 0028B7EC rep stosd
    CallAt(c, 0x0023EC30, 0x0028B7F3);  // 0028B7EE call 0x0023EC30
    c.edx = 0x838CE8u;  // 0028B7F3 mov edx, 0x838CE8
    W32(0x975C3Cu, c.eax);  // 0028B7F8 mov [0x00975C3C], eax
    CallAt(c, 0x0023EC30, 0x0028B802);  // 0028B7FD call 0x0023EC30
    c.edx = 0x838CDCu;  // 0028B802 mov edx, 0x838CDC
    W32(0x975C40u, c.eax);  // 0028B807 mov [0x00975C40], eax
    CallAt(c, 0x0023EC30, 0x0028B811);  // 0028B80C call 0x0023EC30
    c.edx = 0x838CCCu;  // 0028B811 mov edx, 0x838CCC
    W32(0x975C44u, c.eax);  // 0028B816 mov [0x00975C44], eax
    CallAt(c, 0x0023EC30, 0x0028B820);  // 0028B81B call 0x0023EC30
    W32(0x975C48u, c.eax);  // 0028B820 mov [0x00975C48], eax
    CallAt(c, 0x0027BB10, 0x0028B82A);  // 0028B825 call 0x0027BB10
    CallAt(c, 0x0027ACB0, 0x0028B82F);  // 0028B82A call 0x0027ACB0
    c.eax = R32(0x9606C0u);  // 0028B82F mov eax, [0x009606C0]
    ua = c.eax;
    c.ecx = 0x28u;  // 0028B836 mov ecx, 0x28
    c.esi = 0x92BEB8u;  // 0028B83B mov esi, 0x92BEB8
    c.edi = 0x975818u;  // 0028B840 mov edi, 0x975818
    x86_rep_movs(c, kernel::g_base, 4);  // 0028B845 rep movsd
    c.xmm[0].f[0] = float(int32_t(R32(0x97589Cu)));  // 0028B847 cvtsi2ss xmm0, [0x0097589C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC14u);  // 0028B84F mulss xmm0, [0x0083EC14]
    W32(0x9758B8u, c.xmm[0].u[0]);  // 0028B857 movss [0x009758B8], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x9758A0u)));  // 0028B85F cvtsi2ss xmm0, [0x009758A0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC10u);  // 0028B867 mulss xmm0, [0x0083EC10]
    W32(0x9758BCu, c.xmm[0].u[0]);  // 0028B86F movss [0x009758BC], xmm0
    if (ua != 0) {  // 0028B877 jz 0x0028B87E
        c.eax = c.eax + 0x6u;  // 0028B879 add eax, 0x06
        goto loc_0028B880;  // 0028B87C jmp 0x0028B880
    }
    c.eax = 0u;  // 0028B87E xor eax, eax
loc_0028B880:
    c.edi = 0x83366Cu;  // 0028B880 mov edi, 0x83366C
    c.esi = c.eax;  // 0028B885 mov esi, eax
    c.ecx = 0x7u;  // 0028B887 mov ecx, 0x07
    c.edx = 0u;  // 0028B88C xor edx, edx
    // repe cmpsb: [esi] against [edi] while equal (ecx the bytes left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint8_t a = R8(c.esi), b = R8(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFFu : 1u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFFu : 1u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua != 0) {  // 0028B890 jz 0x0028B8A5
        Push(c, c.eax);  // 0028B892 push eax
        Push(c, 0x83366Cu);  // 0028B893 push 0x83366C
        Push(c, 0x838CA8u);  // 0028B898 push 0x838CA8
        CallAt(c, 0x00277630, 0x0028B8A2);  // 0028B89D call 0x00277630
        c.esp = c.esp + 0xCu;  // 0028B8A2 add esp, 0x0C
    }
    c.eax = R32(0x9606B8u);  // 0028B8A5 mov eax, [0x009606B8]
    if (c.eax != 0) {  // 0028B8AC jz 0x0028B8B3
        c.ecx = c.eax + 0x6u;  // 0028B8AE lea ecx, [eax+0x06]
        goto loc_0028B8B5;  // 0028B8B1 jmp 0x0028B8B5
    }
    c.ecx = 0u;  // 0028B8B3 xor ecx, ecx
loc_0028B8B5:
    c.edi = 0x835230u;  // 0028B8B5 mov edi, 0x835230
    CallAt(c, 0x002B8F50, 0x0028B8BF);  // 0028B8BA call 0x002B8F50
    Push(c, c.eax);  // 0028B8BF push eax
    Push(c, 0x835224u);  // 0028B8C0 push 0x835224
    c.esi = 0x80u;  // 0028B8C5 mov esi, 0x80
    c.edi = 0x9758C4u;  // 0028B8CA mov edi, 0x9758C4
    CallAt(c, 0x002A9460, 0x0028B8D4);  // 0028B8CF call 0x002A9460
    CallAt(c, 0x002CDF00, 0x0028B8D9);  // 0028B8D4 call 0x002CDF00
    CallAt(c, 0x002F1E60, 0x0028B8DE);  // 0028B8D9 call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B8E3);  // 0028B8DE call 0x002F1E60
    c.eax = 0u;  // 0028B8E3 xor eax, eax
    c.ecx = 0x18u;  // 0028B8E5 mov ecx, 0x18
    c.edi = 0x972B90u;  // 0028B8EA mov edi, 0x972B90
    x86_rep_stos(c, kernel::g_base, 4);  // 0028B8EF rep stosd
    CallAt(c, R32(0x928514u), 0x0028B8F7);  // 0028B8F1 call [0x00928514]
    CallAt(c, 0x002F1E60, 0x0028B8FC);  // 0028B8F7 call 0x002F1E60
    c.eax = c.esp + 0x10u;  // 0028B8FC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0028B900 push eax
    Push(c, 0x9758C4u);  // 0028B901 push 0x9758C4
    CallAt(c, R32(0x9284FCu), 0x0028B90C);  // 0028B906 call [0x009284FC]
    c.ecx = R32(c.esp + 0x18u);  // 0028B90C mov ecx, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0028B910 add esp, 0x10
    W32(0x964CD0u, c.ecx);  // 0028B913 mov [0x00964CD0], ecx
    CallAt(c, 0x002F1E60, 0x0028B91E);  // 0028B919 call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B923);  // 0028B91E call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B928);  // 0028B923 call 0x002F1E60
    CallAt(c, 0x0028B6A0, 0x0028B92D);  // 0028B928 call 0x0028B6A0
    CallAt(c, 0x002F1E60, 0x0028B932);  // 0028B92D call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B937);  // 0028B932 call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B93C);  // 0028B937 call 0x002F1E60
    CallAt(c, 0x0027B9A0, 0x0028B941);  // 0028B93C call 0x0027B9A0
    CallAt(c, 0x002F1E60, 0x0028B946);  // 0028B941 call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B94B);  // 0028B946 call 0x002F1E60
    c.eax = 0u;  // 0028B94B xor eax, eax
    CallAt(c, 0x0027CAD0, 0x0028B952);  // 0028B94D call 0x0027CAD0
    c.edi = Pop(c);  // 0028B952 pop edi
    c.esi = Pop(c);  // 0028B953 pop esi
    c.ecx = Pop(c);  // 0028B954 pop ecx
    return Ret(c);  // 0028B955 ret
}
}  // namespace decomp

DECOMP_FUNC(00286BC0) { decomp::CG_DrawActive(ctx); }
DECOMP_FUNC(0028B7C0) { decomp::CG_Init(ctx); }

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

// CG_DrawFrontBufferFade (002761B0): draws the full screen fade
void CG_DrawFrontBufferFade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x6Cu;  // 002761B0 sub esp, 0x6C
    Push(c, c.ebp);  // 002761B3 push ebp
    c.ebp = R32(0x973A4Cu);  // 002761B4 mov ebp, [0x00973A4C]
    Push(c, c.edi);  // 002761BA push edi
    c.edi = R32(0x97253Cu);  // 002761BB mov edi, [0x0097253C]
    c.eax = c.edi;  // 002761C1 mov eax, edi
    ua = c.eax; ub = c.ebp;
    c.eax = c.eax - c.ebp;  // 002761C3 sub eax, ebp
    if (int32_t(ua - ub) < 0) goto loc_00276485;  // 002761C5 js 0x00276485
    Push(c, c.esi);  // 002761CB push esi
    c.esi = R32(0x973A50u);  // 002761CC mov esi, [0x00973A50]
    if (int32_t(c.eax) > int32_t(c.esi)) goto loc_00276484;  // 002761D4 jnle 0x00276484
    c.ecx = R32(0x973A64u);  // 002761DA mov ecx, [0x00973A64]
    if (c.ecx == 0) goto loc_00276484;  // 002761E2 jz 0x00276484
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 002761E8 cvtsi2ss xmm0, esi
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 002761EC cvtsi2ss xmm2, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 002761F0 divss xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002761F4 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = c.xmm[0];  // 002761FC movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002761FF subss xmm1, xmm2
    LoadSS(c, 2, R32(0x8D5114u));  // 00276203 movss xmm2, dword ptr [0x008D5114]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027620E movss [esp+0x10], xmm1
    c.xmm[1] = X86Xmm{};  // 00276214 xorps xmm1, xmm1
    if (fa > fb) {  // 00276217 jbe 0x00276223
        W32(0x8D5114u, c.xmm[0].u[0]);  // 00276219 movss [0x008D5114], xmm0
        goto loc_00276230;  // 00276221 jmp 0x00276230
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00276230;  // 00276226 jbe 0x00276230
    W32(0x8D5114u, c.xmm[1].u[0]);  // 00276228 movss [0x008D5114], xmm1
loc_00276230:
    LoadSS(c, 2, R32(0x8D5118u));  // 00276230 movss xmm2, dword ptr [0x008D5118]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0027623B jbe 0x00276247
        W32(0x8D5118u, c.xmm[0].u[0]);  // 0027623D movss [0x008D5118], xmm0
        goto loc_00276254;  // 00276245 jmp 0x00276254
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00276254;  // 0027624A jbe 0x00276254
    W32(0x8D5118u, c.xmm[1].u[0]);  // 0027624C movss [0x008D5118], xmm1
loc_00276254:
    LoadSS(c, 2, R32(0x8D511Cu));  // 00276254 movss xmm2, dword ptr [0x008D511C]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0027625F jbe 0x0027626B
        W32(0x8D511Cu, c.xmm[0].u[0]);  // 00276261 movss [0x008D511C], xmm0
        goto loc_00276278;  // 00276269 jmp 0x00276278
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00276278;  // 0027626E jbe 0x00276278
    W32(0x8D511Cu, c.xmm[1].u[0]);  // 00276270 movss [0x008D511C], xmm1
loc_00276278:
    LoadSS(c, 2, R32(0x8D5120u));  // 00276278 movss xmm2, dword ptr [0x008D5120]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 00276283 jbe 0x0027628F
        W32(0x8D5120u, c.xmm[0].u[0]);  // 00276285 movss [0x008D5120], xmm0
        goto loc_0027629C;  // 0027628D jmp 0x0027629C
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0027629C;  // 00276292 jbe 0x0027629C
    W32(0x8D5120u, c.xmm[1].u[0]);  // 00276294 movss [0x008D5120], xmm1
loc_0027629C:
    x87_push(c, double(F(0x8D5114u)));  // 0027629C fld [0x008D5114]
    Push(c, c.ebx);  // 002762A2 push ebx
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002762A3 fmul [0x0083EB8C]
    CallAt(c, 0x001F0BF4, 0x002762AE);  // 002762A9 call 0x001F0BF4
    x87_push(c, double(F(0x8D5118u)));  // 002762AE fld [0x008D5118]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002762B4 fmul [0x0083EB8C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 002762BA mov bl, al
    CallAt(c, 0x001F0BF4, 0x002762C1);  // 002762BC call 0x001F0BF4
    x87_push(c, double(F(0x8D511Cu)));  // 002762C1 fld [0x008D511C]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002762C7 fmul [0x0083EB8C]
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 002762CD mov byte ptr [esp+0x11], al
    CallAt(c, 0x001F0BF4, 0x002762D6);  // 002762D1 call 0x001F0BF4
    x87_push(c, double(F(0x8D5120u)));  // 002762D6 fld [0x008D5120]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002762DC fmul [0x0083EB8C]
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 002762E2 mov byte ptr [esp+0x12], al
    CallAt(c, 0x001F0BF4, 0x002762EB);  // 002762E6 call 0x001F0BF4
    LoadSS(c, 1, R32(0x8FEFC0u));  // 002762EB movss xmm1, dword ptr [0x008FEFC0]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002762F3 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 002762FC mov byte ptr [esp+0x13], al
    if (fa > fb) {  // 00276300 jbe 0x0027631B
        LoadSS(c, 2, R32(0x83EB20u));  // 00276302 movss xmm2, dword ptr [0x0083EB20]
        c.eax = 0u;  // 0027630A xor eax, eax
        W32(0x95F644u, c.eax);  // 0027630C mov [0x0095F644], eax
        W32(0x8D9D4Cu, c.xmm[2].u[0]);  // 00276311 movss [0x008D9D4C], xmm2
        goto loc_00276320;  // 00276319 jmp 0x00276320
    }
    c.eax = R32(0x95F644u);  // 0027631B mov eax, [0x0095F644]
loc_00276320:
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00276323 jbe 0x00276334
        if (c.eax != 0) goto loc_00276338;  // 00276327 jnz 0x00276338
        c.eax = c.esi;  // 00276329 mov eax, esi
        c.eax = c.eax - c.edi;  // 0027632B sub eax, edi
        c.eax = c.eax + c.ebp;  // 0027632D add eax, ebp
        W32(0x95F644u, c.eax);  // 0027632F mov [0x0095F644], eax
    }
    if (c.eax == 0) goto loc_00276350;  // 00276336 jz 0x00276350
loc_00276338:
    c.esi = c.esi - c.edi;  // 00276338 sub esi, edi
    c.esi = c.esi + c.ebp;  // 0027633A add esi, ebp
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0027633C cvtsi2ss xmm0, esi
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00276340 cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00276344 divss xmm0, xmm1
    W32(0x8D9D4Cu, c.xmm[0].u[0]);  // 00276348 movss [0x008D9D4C], xmm0
loc_00276350:
    c.eax = c.esp + 0x18u;  // 00276350 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00276354 push eax
    CallAt(c, 0x0005DDB0, 0x0027635A);  // 00276355 call 0x0005DDB0
    c.ecx = (c.ebx & 0xFF);  // 0027635A movzx ecx, bl
    W32(c.esp + 0x18u, c.ecx);  // 0027635D mov [esp+0x18], ecx
    c.esp = c.esp + 0x4u;  // 00276361 add esp, 0x04
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00276364 fild [esp+0x14]
    { uint32_t ea = (uint32_t)(0x8D9D4Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 00276368 fmul [0x008D9D4C]
    CallAt(c, 0x001F0BF4, 0x00276373);  // 0027636E call 0x001F0BF4
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00276373 mov bl, al
    c.eax = R32(0x8D5124u);  // 00276375 mov eax, [0x008D5124]
    if (c.eax != 0x5u) {  // 0027637D jz 0x00276384
        if (c.eax != 0x6u) goto loc_002763D6;  // 00276382 jnz 0x002763D6
    }
    c.edx = uint32_t(R8(c.esp + 0x11u));  // 00276384 movzx edx, byte ptr [esp+0x11]
    W32(c.esp + 0x14u, c.edx);  // 00276389 mov [esp+0x14], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027638D fild [esp+0x14]
    { uint32_t ea = (uint32_t)(0x8D9D4Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 00276391 fmul [0x008D9D4C]
    CallAt(c, 0x001F0BF4, 0x0027639C);  // 00276397 call 0x001F0BF4
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 0027639C mov byte ptr [esp+0x11], al
    c.eax = uint32_t(R8(c.esp + 0x12u));  // 002763A0 movzx eax, byte ptr [esp+0x12]
    W32(c.esp + 0x14u, c.eax);  // 002763A5 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002763A9 fild [esp+0x14]
    { uint32_t ea = (uint32_t)(0x8D9D4Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002763AD fmul [0x008D9D4C]
    CallAt(c, 0x001F0BF4, 0x002763B8);  // 002763B3 call 0x001F0BF4
    c.ecx = uint32_t(R8(c.esp + 0x13u));  // 002763B8 movzx ecx, byte ptr [esp+0x13]
    W32(c.esp + 0x14u, c.ecx);  // 002763BD mov [esp+0x14], ecx
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 002763C1 mov byte ptr [esp+0x12], al
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002763C5 fild [esp+0x14]
    { uint32_t ea = (uint32_t)(0x8D9D4Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 002763C9 fmul [0x008D9D4C]
    CallAt(c, 0x001F0BF4, 0x002763D4);  // 002763CF call 0x001F0BF4
    goto loc_002763DA;  // 002763D4 jmp 0x002763DA
loc_002763D6:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002763D6 mov al, byte ptr [esp+0x13]
loc_002763DA:
    c.ecx = uint32_t(R8(c.esp + 0x12u));  // 002763DA movzx ecx, byte ptr [esp+0x12]
    c.edx = 0u;  // 002763DF xor edx, edx
    SetHigh8(c.edx, (c.ebx & 0xFF));  // 002763E1 mov dh, bl
    c.eax = (c.eax & 0xFF);  // 002763E3 movzx eax, al
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x11u)));  // 002763E6 mov dl, byte ptr [esp+0x11]
    c.edx = c.edx << 8u;  // 002763EA shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 002763ED or edx, ecx
    c.edx = c.edx << 8u;  // 002763EF shl edx, 0x08
    c.esi = c.edx;  // 002763F2 mov esi, edx
    c.esi = c.esi | c.eax;  // 002763F4 or esi, eax
    c.ecx = c.esp + 0x18u;  // 002763F6 lea ecx, [esp+0x18]
    Push(c, c.esi);  // 002763FA push esi
    Push(c, c.ecx);  // 002763FB push ecx
    CallAt(c, 0x0005DEB0, 0x00276401);  // 002763FC call 0x0005DEB0
    c.edx = R32(0x8D5124u);  // 00276401 mov edx, [0x008D5124]
    Push(c, c.esi);  // 00276407 push esi
    Push(c, c.edx);  // 00276408 push edx
    c.eax = c.esp + 0x28u;  // 00276409 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0027640D push eax
    CallAt(c, 0x0005DE40, 0x00276413);  // 0027640E call 0x0005DE40
    CallAt(c, 0x00064650, 0x00276418);  // 00276413 call 0x00064650
    c.eax = c.eax + R32(0x8FEFB8u);  // 00276418 add eax, [0x008FEFB8]
    c.esp = c.esp + 0x10u;  // 0027641E add esp, 0x10
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00276421 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00276425 movss [esp], xmm0
    CallAt(c, 0x00064640, 0x0027642F);  // 0027642A call 0x00064640
    c.ecx = c.eax;  // 0027642F mov ecx, eax
    c.eax = R32(0x8FEFBCu);  // 00276431 mov eax, [0x008FEFBC]
    c.esp = c.esp - 0xCu;  // 00276436 sub esp, 0x0C
    c.ecx = c.ecx + c.eax;  // 00276439 add ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027643B cvtsi2ss xmm0, ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027643F movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x8FEFB8u)));  // 00276445 cvtsi2ss xmm0, [0x008FEFB8]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027644D movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00276453 cvtsi2ss xmm0, eax
    c.edx = c.esp + 0x28u;  // 00276457 lea edx, [esp+0x28]
    W32(c.esp, c.xmm[0].u[0]);  // 0027645B movss [esp], xmm0
    Push(c, c.edx);  // 00276460 push edx
    CallAt(c, 0x0005DED0, 0x00276466);  // 00276461 call 0x0005DED0
    CallAt(c, 0x0006AAB0, 0x0027646B);  // 00276466 call 0x0006AAB0
    Push(c, c.eax);  // 0027646B push eax
    c.eax = c.esp + 0x30u;  // 0027646C lea eax, [esp+0x30]
    Push(c, c.eax);  // 00276470 push eax
    CallAt(c, 0x0005DE20, 0x00276476);  // 00276471 call 0x0005DE20
    c.ecx = c.esp + 0x34u;  // 00276476 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0027647A push ecx
    CallAt(c, 0x0005E270, 0x00276480);  // 0027647B call 0x0005E270
    c.esp = c.esp + 0x20u;  // 00276480 add esp, 0x20
    c.ebx = Pop(c);  // 00276483 pop ebx
loc_00276484:
    c.esi = Pop(c);  // 00276484 pop esi
loc_00276485:
    c.edi = Pop(c);  // 00276485 pop edi
    c.ebp = Pop(c);  // 00276486 pop ebp
    c.esp = c.esp + 0x6Cu;  // 00276487 add esp, 0x6C
    return Ret(c);  // 0027648A ret
}

// CG_DrawActiveFrame (0028B340): the client game's frame: updates and draws everything
void CG_DrawActiveFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0028B340 push ebp
    c.ebp = c.esp;  // 0028B341 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0028B343 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 0028B346 sub esp, 0x58
    ua = c.eax; ub = 0x2u;
    Push(c, c.esi);  // 0028B34C push esi
    Push(c, c.edi);  // 0028B34D push edi
    if (ua != ub) {  // 0028B34E jz 0x0028B35C
        c.edx = R32(0x97253Cu);  // 0028B350 mov edx, [0x0097253C]
        W32(0x972540u, c.edx);  // 0028B356 mov [0x00972540], edx
    }
    ua = c.eax; ub = 0x2u;
    c.edx = R32(c.ebp + 0x8u);  // 0028B35F mov edx, [ebp+0x08]
    W32(0x971A8Cu, c.edx);  // 0028B362 mov [0x00971A8C], edx
    c.edx = R32(c.ebp + 0xCu);  // 0028B368 mov edx, [ebp+0x0C]
    W32(0x97253Cu, c.ecx);  // 0028B36B mov [0x0097253C], ecx
    W32(0x971A90u, c.edx);  // 0028B371 mov [0x00971A90], edx
    if (ua == ub) goto loc_0028B39A;  // 0028B377 jz 0x0028B39A
    c.edx = R32(0x972540u);  // 0028B379 mov edx, [0x00972540]
    c.eax = c.ecx;  // 0028B37F mov eax, ecx
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 0028B381 sub eax, edx
    W32(0x972534u, c.eax);  // 0028B383 mov [0x00972534], eax
    if (int32_t(ua - ub) >= 0) goto loc_0028B39A;  // 0028B388 jns 0x0028B39A
    W32(0x972534u, 0x0u);  // 0028B38A mov dword ptr [0x00972534], 0x00
    W32(0x972540u, c.ecx);  // 0028B394 mov [0x00972540], ecx
loc_0028B39A:
    c.ecx = R32(c.ebp + 0x10u);  // 0028B39A mov ecx, [ebp+0x10]
    W32(0x972538u, c.ecx);  // 0028B39D mov [0x00972538], ecx
    CallAt(c, 0x00279500, 0x0028B3A8);  // 0028B3A3 call 0x00279500
    CallAt(c, R32(0x928514u), 0x0028B3AE);  // 0028B3A8 call [0x00928514]
    CallAt(c, 0x0028B220, 0x0028B3B3);  // 0028B3AE call 0x0028B220
    c.eax = R32(0x94A974u);  // 0028B3B3 mov eax, [0x0094A974]
    if (c.eax != 0) goto loc_0028B698;  // 0028B3BA jnz 0x0028B698
    W32(0x971A80u, R32(0x971A80u) + 1u);  // 0028B3C0 inc [0x00971A80]
    CallAt(c, 0x0028ACC0, 0x0028B3CB);  // 0028B3C6 call 0x0028ACC0
    c.ecx = R32(0x971AA8u);  // 0028B3CB mov ecx, [0x00971AA8]
    c.eax = R32(c.ecx + 0x504u);  // 0028B3D1 mov eax, [ecx+0x504]
    if (c.eax == 0) {  // 0028B3D9 jnz 0x0028B3F9
        c.edx = R32(0x973A70u);  // 0028B3DB mov edx, [0x00973A70]
        c.ecx = R32(0x973A74u);  // 0028B3E1 mov ecx, [0x00973A74]
        c.eax = 0x975B44u;  // 0028B3E7 mov eax, 0x975B44
        W32(0x973A48u, c.eax);  // 0028B3EC mov [0x00973A48], eax
        W32(0x973A4Cu, c.edx);  // 0028B3F1 mov [0x00973A4C], edx
        goto loc_0028B418;  // 0028B3F7 jmp 0x0028B418
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 0028B3F9 imul eax, eax, 0x7C
    c.eax = c.eax + 0x975B44u;  // 0028B3FC add eax, 0x975B44
    W32(0x973A48u, c.eax);  // 0028B401 mov [0x00973A48], eax
    c.edx = R32(c.ecx + 0x508u);  // 0028B406 mov edx, [ecx+0x508]
    W32(0x973A4Cu, c.edx);  // 0028B40C mov [0x00973A4C], edx
    c.ecx = R32(c.ecx + 0x50Cu);  // 0028B412 mov ecx, [ecx+0x50C]
loc_0028B418:
    Push(c, c.eax);  // 0028B418 push eax
    c.esi = c.ecx;  // 0028B419 mov esi, ecx
    c.eax = c.edx;  // 0028B41B mov eax, edx
    W32(0x973A50u, c.ecx);  // 0028B41D mov [0x00973A50], ecx
    CallAt(c, 0x0027E540, 0x0028B428);  // 0028B423 call 0x0027E540
    c.edx = R32(0x948394u);  // 0028B428 mov edx, [0x00948394]
    c.esp = c.esp + 0x4u;  // 0028B42E add esp, 0x04
    W32(0x972548u, c.edx);  // 0028B431 mov [0x00972548], edx
    CallAt(c, 0x002880A0, 0x0028B43C);  // 0028B437 call 0x002880A0
    c.eax = R32(0x971A8Cu);  // 0028B43C mov eax, [0x00971A8C]
    if (c.eax == 0) {  // 0028B443 jnz 0x0028B49D
        CallAt(c, 0x0027FC40, 0x0028B44A);  // 0028B445 call 0x0027FC40
        Push(c, 0x972BC0u);  // 0028B44A push 0x972BC0
        Push(c, 0x972BF0u);  // 0028B44F push 0x972BF0
        c.esi = 0x972BD8u;  // 0028B454 mov esi, 0x972BD8
        c.edi = c.esp + 0x1Cu;  // 0028B459 lea edi, [esp+0x1C]
        CallAt(c, 0x002A2AF0, 0x0028B462);  // 0028B45D call 0x002A2AF0
        c.xmm[0] = X86Xmm{};  // 0028B462 xorps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 0028B465 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 0028B468 subss xmm1, [esp+0x1C]
        W32(0x972BCCu, c.xmm[1].u[0]);  // 0028B46E movss [0x00972BCC], xmm1
        c.xmm[1] = c.xmm[0];  // 0028B476 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 0028B479 subss xmm1, [esp+0x20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0028B47F subss xmm0, [esp+0x24]
        c.esp = c.esp + 0x8u;  // 0028B485 add esp, 0x08
        W32(0x972BD0u, c.xmm[1].u[0]);  // 0028B488 movss [0x00972BD0], xmm1
        W32(0x972BD4u, c.xmm[0].u[0]);  // 0028B490 movss [0x00972BD4], xmm0
        CallAt(c, 0x00278FA0, 0x0028B49D);  // 0028B498 call 0x00278FA0
    }
    CallAt(c, 0x0027AFD0, 0x0028B4A2);  // 0028B49D call 0x0027AFD0
    c.eax = R32(0x8DA6D4u);  // 0028B4A2 mov eax, [0x008DA6D4]
    if (c.eax != 0) {  // 0028B4A9 jz 0x0028B4B8
        Push(c, 0x972550u);  // 0028B4AB push 0x972550
        CallAt(c, 0x00289540, 0x0028B4B5);  // 0028B4B0 call 0x00289540
        c.esp = c.esp + 0x4u;  // 0028B4B5 add esp, 0x04
    }
    c.eax = R32(0x97253Cu);  // 0028B4B8 mov eax, [0x0097253C]
    LoadSS(c, 1, R32(0x973A58u));  // 0028B4BD movss xmm1, dword ptr [0x00973A58]
    fa = c.xmm[1].f[0]; fb = F(0x83EAFCu);
    LoadSS(c, 0, R32(0x972C38u));  // 0028B4CC movss xmm0, dword ptr [0x00972C38]
    W32(0x972BE4u, c.eax);  // 0028B4D4 mov [0x00972BE4], eax
    SetHigh8(c.eax, LahfOf_a3r10(fa, fb));  // 0028B4D9 lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0028B4DD jnp 0x0028B4E6
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0028B4DF mulss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 0028B4E3 movaps xmm0, xmm1
    }
    c.ecx = R32(0x947FA4u);  // 0028B4E6 mov ecx, [0x00947FA4]
    W32(0x961774u, c.xmm[0].u[0]);  // 0028B4EC movss [0x00961774], xmm0
    LoadSS(c, 0, R32(0x972FA0u));  // 0028B4F4 movss xmm0, dword ptr [0x00972FA0]
    W32(0x961784u, c.xmm[0].u[0]);  // 0028B4FC movss [0x00961784], xmm0
    LoadSS(c, 0, R32(0x972FA4u));  // 0028B504 movss xmm0, dword ptr [0x00972FA4]
    W32(0x961788u, c.xmm[0].u[0]);  // 0028B50C movss [0x00961788], xmm0
    LoadSS(c, 0, R32(0x972FA8u));  // 0028B514 movss xmm0, dword ptr [0x00972FA8]
    W32(0x96178Cu, c.xmm[0].u[0]);  // 0028B51C movss [0x0096178C], xmm0
    LoadSS(c, 0, R32(0x972FACu));  // 0028B524 movss xmm0, dword ptr [0x00972FAC]
    W32(0x961790u, c.xmm[0].u[0]);  // 0028B52C movss [0x00961790], xmm0
    LoadSS(c, 0, R32(0x972FB0u));  // 0028B534 movss xmm0, dword ptr [0x00972FB0]
    W32(0x961768u, c.ecx);  // 0028B53C mov [0x00961768], ecx
    W32(0x96176Cu, 0x0u);  // 0028B542 mov dword ptr [0x0096176C], 0x00
    W32(0x961794u, c.xmm[0].u[0]);  // 0028B54C movss [0x00961794], xmm0
    CallAt(c, 0x00286BC0, 0x0028B559);  // 0028B554 call 0x00286BC0
    LoadSS(c, 1, R32(0x972BB8u));  // 0028B559 movss xmm1, dword ptr [0x00972BB8]
    LoadSS(c, 0, R32(0x972BB0u));  // 0028B561 movss xmm0, dword ptr [0x00972BB0]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0028B569 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0028B56F movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0028B575 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x972BB4u));  // 0028B57B movss xmm1, dword ptr [0x00972BB4]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0028B583 movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028B589 movaps xmm0, [esp+0x30]
    LoadSS(c, 1, R32(0x972BC8u));  // 0028B58E movss xmm1, dword ptr [0x00972BC8]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028B596 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x972BC0u));  // 0028B59B movss xmm0, dword ptr [0x00972BC0]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0028B5A3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0028B5A9 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0028B5AF movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x972BC4u));  // 0028B5B5 movss xmm1, dword ptr [0x00972BC4]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0028B5BD movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028B5C3 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028B5C8 movaps [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 0028B5CD xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0028B5D0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x972BE0u);  // 0028B5D3 subss xmm1, [0x00972BE0]
    c.xmm[2] = c.xmm[0];  // 0028B5DB movaps xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BD8u);  // 0028B5DE subss xmm0, [0x00972BD8]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x972BDCu);  // 0028B5E6 subss xmm2, [0x00972BDC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0028B5EE movss [esp+0x30], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0028B5F4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0028B5FA movss [esp+0x38], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0028B600 movss [esp+0x34], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0028B606 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0028B60B movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0028B610 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0028B616 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0028B61C movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028B622 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0028B628 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0028B62E movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0028B634 movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0028B63A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0028B640 movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0028B646 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0028B64C movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0028B652 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0028B658 movss xmm0, dword ptr [esp+0x50]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0028B65E movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0028B664 movss xmm0, dword ptr [esp+0x54]
    c.edx = c.esp + 0x14u;  // 0028B66A lea edx, [esp+0x14]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0028B66E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0028B674 movss xmm0, dword ptr [esp+0x58]
    Push(c, c.edx);  // 0028B67A push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0028B67B movss [esp+0x2C], xmm0
    CallAt(c, 0x000C65C0, 0x0028B686);  // 0028B681 call 0x000C65C0
    c.eax = c.esp + 0x24u;  // 0028B686 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0028B68A push eax
    c.ecx = c.esp + 0x38u;  // 0028B68B lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0028B68F push ecx
    CallAt(c, 0x000C6640, 0x0028B695);  // 0028B690 call 0x000C6640
    c.esp = c.esp + 0xCu;  // 0028B695 add esp, 0x0C
loc_0028B698:
    c.edi = Pop(c);  // 0028B698 pop edi
    c.esi = Pop(c);  // 0028B699 pop esi
    c.esp = c.ebp;  // 0028B69A mov esp, ebp
    c.ebp = Pop(c);  // 0028B69C pop ebp
    return Ret(c);  // 0028B69D ret
}
}  // namespace decomp

DECOMP_FUNC(002761B0) { decomp::CG_DrawFrontBufferFade(ctx); }
DECOMP_FUNC(0028B340) { decomp::CG_DrawActiveFrame(ctx); }
