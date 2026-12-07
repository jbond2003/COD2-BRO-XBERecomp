// The server's world queries (Q3's sv_world.c): an entity's clip against a box trace, a sight trace or a box sight
// trace, a move clipped against one entity, the sector tree walked by a sight trace, an entity's sight trace and
// whether it can be seen from a point, the radius of a box, and the entities a point sees added to a snapshot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kClipHandleForEntity = 0x002CF830;  // SV_ClipHandleForEntity(ecx entity)
constexpr uint32_t kTransformedBoxTrace = 0x002E70C0;  // CM_TransformedBoxTrace(eax origin, ecx maxs; results, ...)
constexpr uint32_t kTransformedSightTrace = 0x002E6DC0;  // CM_TransformedSightTrace(eax origin, ecx end; ...)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kIdentityRow = 0x0082E290;  // the row (0, 0, 0, 1) the game copies for an entity without a model
constexpr uint32_t kAngleEpsilon = 0x008FEF08;  // below it (absolute) a flattened entity's pitch and roll read 0

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the entity's handle (its clip model, else a box), the call leaving ecx and edx as it does
uint32_t ClipHandle(uint32_t ent) { return CallScratch(kClipHandleForEntity, {{&X86Context::ecx, ent}}, {}); }

// whether a trace passes through the entity: it is the pass entity (+0x224 its number), or the pass entity owns it
// (+0x1a0 its owner), or both have the same owner (other); ecx as the game's compares leave it
bool SkipsEntity(uint32_t ent, uint32_t pass, uint32_t other) {
    if (!pass) return false;
    if (at<uint32_t>(ent, 0x224) == pass) return true;
    const uint32_t owner = at<uint32_t>(ent, 0x1A0);
    t_ctx->ecx = owner;
    if (owner == pass) return true;
    return owner == other && other != 0;
}

// the entity's angles (+0x150), or the identity row for an entity without a clip model (+0xdc)
void EntityAngles(uint32_t ent, uint32_t out) {
    const uint32_t src = at<uint32_t>(ent, 0xDC) ? ent + 0x150 : kIdentityRow;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(src, i);
}

void IdentityRow(uint32_t out) {
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = title_global<uint32_t>(kIdentityRow + i);
}

// the game's esp for the calls of a function with a frame of its own: its locals then sit where the game's do (the
// callee may leave parts of a results block on the stack unwritten, which the game then copies)
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// an aligned frame's base as the game makes it (push ebp; and esp, -16) from the entry esp (the return address)
uint32_t AlignedFrame(uint32_t entry) { return (entry - 4) & ~15u; }

void SetXmmLow(int r, float v) {
    t_ctx->xmm[r].f[0] = v;
    t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0;
}

// |x| through the x87 (fabs) and stored back as a float
float AbsX87(float x) { return float(std::fabs(double(x))); }

}  // namespace

// RadiusFromBounds: the length of the box's farthest corner: on each axis the larger of |mins| and |maxs| (maxs's
// when they are equal or not numbers), the squares summed z, y, x in single precision, its root through the C
// library's square root, stored as a float; the answer on the x87 stack
float RadiusFromBounds(uint32_t maxs, uint32_t mins) {
    float corner[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float a = AbsX87(at<float>(mins, i * 4));
        const float b = AbsX87(at<float>(maxs, i * 4));
        corner[i] = a > b ? a : b;
    }
    float sum = corner[2] * corner[2];
    const float y2 = corner[1] * corner[1];
    sum = sum + y2;
    const float x2 = corner[0] * corner[0];
    sum = sum + x2;
    SetXmmLow(0, x2);
    SetXmmLow(1, corner[1]);
    SetXmmLow(2, corner[0]);
    SetXmmLow(3, sum);
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(sum));
    // the game's ecx and edx then: the two z words read last
    CallScratch(kCrtSqrt, {{&X86Context::ecx, at<uint32_t>(mins, 8)}, {&X86Context::edx, at<uint32_t>(maxs, 8)}}, {});
    const float root = float(ctx.st[ctx.top & 7]);
    x87_pop(ctx);
    return root;
}

// SV_ClipToEntity: whether a box trace from the identity row through the entity (its clip model or a box of its
// bounds, its origin +0x140 and angles +0x150) starts in it: CM_TransformedBoxTrace with the results' fraction 1 and
// +0x30, +0x34 cleared; the answer is the results' startsolid byte (+0x3d)
uint32_t SV_ClipToEntity(uint32_t ent, uint32_t mins, uint32_t maxs, uint32_t capsule, uint32_t entry) {
    const uint32_t base = AlignedFrame(entry);
    GameEsp esp(base - 0x70);
    uint32_t model = at<uint32_t>(ent, 0xDC);
    if (!model) {
        const uint32_t flag = (at<uint32_t>(ent, 0xD4) & 0x200) ? 1u : 0u;
        model = CallScratch(0x002CCC50,
                            {{&X86Context::eax, ent + 0xF0}, {&X86Context::ecx, ent + 0xE0}, {&X86Context::edx, flag}},
                            {ent + 0xE0, at<uint32_t>(ent, 0x134)});
    }
    const uint32_t start = base - 0x60, end = base - 0x50, results = base - 0x40;
    IdentityRow(start);
    IdentityRow(end);
    at<uint32_t>(results, 0x30) = 0;
    at<uint32_t>(results, 0x34) = 0;
    at<float>(results, 0x20) = g(0x0083EB20);
    SetXmmLow(0, g(0x0083EB20));
    CallScratch(kTransformedBoxTrace,
                {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, maxs}, {&X86Context::edx, results}},
                {results, end, start, mins, model, 0xFFFFFFFFu, ent + 0x150, capsule});
    return at<uint8_t>(results, 0x3D);
}

// SV_SightClipToEntity: a sight trace (clip: start +0, end +0x10, mins +0x10 as the game passes it, the pass
// entities +0x20/+0x24 and their owners +0x28/+0x2c, the contents mask +0x30) against the entity whose record
// (+0xd0 into it) is given: 0 when its contents (+0x64 of the record) miss the mask or it is passed through, else
// -1 when CM_TransformedSightTrace hits it
uint32_t SV_SightClipToEntity(uint32_t rec, uint32_t clip, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = rec - 0xD0;
    ctx.ecx = at<uint32_t>(clip, 0x30);
    if (!(ctx.ecx & at<uint32_t>(rec, 0x64))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x20), at<uint32_t>(clip, 0x28))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x24), at<uint32_t>(clip, 0x2C))) return 0;
    const uint32_t base = AlignedFrame(entry);
    GameEsp esp(base - 0x40);
    const uint32_t handle = ClipHandle(ent);
    const uint32_t row = base - 0x30, angles = base - 0x20, row2 = base - 0x10;
    EntityAngles(ent, angles);
    IdentityRow(row);
    IdentityRow(row2);
    const uint32_t hit = CallScratch(kTransformedSightTrace,
                                     {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, clip + 0x10},
                                      {&X86Context::edx, row}},
                                     {0, clip, row2, row, handle, at<uint32_t>(clip, 0x30), angles, 0});
    return hit ? 0xFFFFFFFFu : 0;
}

// SV_BoxSightClipToEntity: the same for a box sight trace (clip: mins +0, maxs +0x10, start +0x30, end +0x40, the
// pass entities +0x50/+0x54 and owners +0x58/+0x5c, the contents mask +0x60 and the capsule flag +0x64)
uint32_t SV_BoxSightClipToEntity(uint32_t clip, uint32_t rec) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = rec - 0xD0;
    ctx.ecx = at<uint32_t>(clip, 0x60);
    if (!(ctx.ecx & at<uint32_t>(rec, 0x64))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x50), at<uint32_t>(clip, 0x58))) return 0;
    if (SkipsEntity(ent, at<uint32_t>(clip, 0x54), at<uint32_t>(clip, 0x5C))) return 0;
    const uint32_t handle = ClipHandle(ent);
    GuestArray<uint32_t, 4> angles({});
    EntityAngles(ent, angles.addr());
    const uint32_t hit = CallScratch(kTransformedSightTrace,
                                     {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, clip + 0x40},
                                      {&X86Context::edx, at<uint32_t>(clip, 0x60)}},
                                     {0, clip + 0x30, clip, clip + 0x10, handle, at<uint32_t>(clip, 0x60),
                                      angles.addr(), at<uint32_t>(clip, 0x64)});
    return hit ? 0xFFFFFFFFu : 0;
}

// SV_ClipMoveToEntity: a move (clip: mins +0, maxs +0x10, start +0x30, end +0x40, the pass entity +0x90 and its
// owner +0x94, contents mask +0x98, capsule flag +0x9c, the trace so far +0x50 with its fraction +0x70 and its
// allsolid and startsolid bytes +0x8c, +0x8d) clipped against the entity whose record (+0xd0 into it) is given. A
// flattened entity (contents 0x800000) has its pitch and roll read as 0 below 0x008fef08. A closer hit replaces the
// trace (its entity number +0x30 the entity's +0x224); the solid bytes are or'ed either way. eax, ecx and edx as the
// game leaves them
void SV_ClipMoveToEntity(uint32_t clip, uint32_t rec, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t base = AlignedFrame(entry);
    at<uint32_t>(base, uint32_t(-0x10)) = 0;
    at<uint32_t>(base, uint32_t(-0x0C)) = 0;
    const uint32_t ent = rec - 0xD0;
    ctx.ecx = at<uint32_t>(rec, 0x64);
    ctx.eax = at<uint32_t>(clip, 0x98);
    if (!(ctx.ecx & ctx.eax)) return;
    const uint32_t pass = at<uint32_t>(clip, 0x90);
    if (pass) {
        ctx.eax = pass;
        if (at<uint32_t>(ent, 0x224) == pass) return;
        ctx.ecx = at<uint32_t>(ent, 0x1A0);
        if (ctx.ecx == pass) return;
        ctx.eax = at<uint32_t>(clip, 0x94);
        if (ctx.ecx == ctx.eax && ctx.eax != 0) return;
    }
    GameEsp esp(base - 0x60);
    const uint32_t handle = ClipHandle(ent);
    const uint32_t angles = base - 0x50, results = base - 0x40;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(angles, i) = at<uint32_t>(ent, 0x150 + i);
    if (at<uint32_t>(ent, 0x134) & 0x800000) {
        if (double(g(kAngleEpsilon)) > std::fabs(double(at<float>(angles, 8)))) at<float>(angles, 8) = 0.0f;
        if (double(g(kAngleEpsilon)) > std::fabs(double(at<float>(angles, 0)))) at<float>(angles, 0) = 0.0f;
    }
    if (!at<uint32_t>(ent, 0xDC)) IdentityRow(angles);
    at<float>(results, 0x20) = at<float>(clip, 0x70);
    SetXmmLow(0, at<float>(clip, 0x70));
    CallScratch(kTransformedBoxTrace,
                {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, clip + 0x10}, {&X86Context::edx, results}},
                {results, clip + 0x30, clip + 0x40, clip, handle, at<uint32_t>(clip, 0x98), angles,
                 at<uint32_t>(clip, 0x9C)});
    const float fraction = at<float>(results, 0x20);
    SetXmmLow(0, fraction);
    if (!(fraction < at<float>(clip, 0x70)) && !std::isnan(fraction) && !std::isnan(at<float>(clip, 0x70))) {
        const uint8_t all = uint8_t(at<uint8_t>(clip, 0x8C) | at<uint8_t>(results, 0x3C));
        const uint8_t start = uint8_t(at<uint8_t>(clip, 0x8D) | at<uint8_t>(results, 0x3D));
        at<uint8_t>(clip, 0x8C) = all;
        at<uint8_t>(clip, 0x8D) = start;
        ctx.eax = (ctx.eax & ~0xFFu) | start;
        ctx.ecx = (ctx.ecx & ~0xFFu) | at<uint8_t>(results, 0x3D);
        return;
    }
    const uint8_t all8 = at<uint8_t>(clip, 0x8C), start8 = at<uint8_t>(clip, 0x8D);
    at<uint8_t>(results, 0x3C) = uint8_t(at<uint8_t>(results, 0x3C) | all8);
    at<uint8_t>(results, 0x3D) = uint8_t(at<uint8_t>(results, 0x3D) | start8);
    at<uint32_t>(results, 0x30) = at<uint32_t>(ent, 0x224);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(clip, 0x50 + i) = at<uint32_t>(results, i);
    ctx.edx = (ctx.edx & ~0xFFu) | all8;
    ctx.eax = (ctx.eax & ~0xFFu) | start8;
    ctx.ecx = 0;
}

// SV_SectorSightTrace_r: a sight trace (clip as in SV_SightClipToEntity) through the sector tree from node (axis +0,
// contents +8, the split +0xc, entities +0x10, children +0x1c/+0x20), for the segment start..end with fractions f1,
// f2: a segment on one side goes down that side; one that crosses is split there (the middle point and fraction in
// single precision, the point packed) and goes down the near side first, then the far side; then the node's own
// entities (their link +0xe0). -1 on the first hit, else 0; eax, ecx and edx as the game leaves them
uint32_t SV_SectorSightTrace_r(uint32_t clip, uint32_t node, float f1, float f2, uint32_t start, uint32_t end,
                               uint32_t entry) {
    X86Context& ctx = *t_ctx;
    ctx.ecx = at<uint32_t>(node, 8);
    if (!(ctx.ecx & at<uint32_t>(clip, 0x30))) return 0;
    // the game's frame (from the entry esp): its esp after the prologue, the middle point at +0x20; its calls (and so
    // the frames below them, whose addresses the traces keep) go where the game's do
    const uint32_t game_esp = AlignedFrame(entry) - 0x30;
    GameEsp esp(game_esp);
    auto recurse = [&](uint32_t child, float a, float b, uint32_t p1, uint32_t p2, uint32_t ret) {
        const uint32_t args[6] = {clip, child, Bits(a), Bits(b), p1, p2};
        for (uint32_t i = 0; i < 6; i++) at<uint32_t>(game_esp - 0x18 + i * 4, 0) = args[i];
        at<uint32_t>(game_esp - 0x1C, 0) = ret;
        return SV_SectorSightTrace_r(clip, child, a, b, p1, p2, game_esp - 0x1C);
    };
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    const float d1 = at<float>(start + axis, 0) - at<float>(node, 0xC);
    const float d2 = at<float>(end + axis, 0) - at<float>(node, 0xC);
    // comiss: "below" is less or unordered
    auto below = [](float a, float b) { return a < b || std::isnan(a) || std::isnan(b); };
    SetXmmLow(1, d1);
    SetXmmLow(0, d2);
    for (int i = 0; i < 4; i++) ctx.xmm[3].u[i] = 0;
    uint32_t r;
    if (!below(d1, 0.0f) && !below(d2, 0.0f)) {
        ctx.eax = at<uint32_t>(node, 0x1C), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        r = recurse(ctx.eax, f1, f2, start, end, 0x002E83C1);
        if (r) return r;
    } else if (!below(0.0f, d1) && !below(0.0f, d2)) {
        ctx.eax = at<uint32_t>(node, 0x20), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        r = recurse(ctx.eax, f1, f2, start, end, 0x002E83C1);
        if (r) return r;
    } else {
        const float diff = d1 - d2;
        const float frac = d1 / diff;
        const float span = f2 - f1;
        const float scaled = span * frac;
        const float mid_f = scaled + f1;
        const uint32_t mid = game_esp + 0x20;
        for (int i = 0; i < 4; i++) {
            const float delta = at<float>(end, i * 4) - at<float>(start, i * 4);
            const float step = frac * delta;
            const float m = at<float>(start, i * 4) + step;
            at<float>(mid, uint32_t(i) * 4) = m;
            ctx.xmm[0].f[i] = step, ctx.xmm[2].f[i] = m, ctx.xmm[4].f[i] = at<float>(start, i * 4);
        }
        const uint32_t side = (0.0f > d1) ? 1u : 0u;
        at<uint32_t>(game_esp, 0x18) = side;
        at<float>(game_esp, 0x1C) = mid_f;
        ctx.eax = at<uint32_t>(node, 0x1C + side * 4), ctx.ecx = Bits(f1), ctx.edx = side;
        r = recurse(ctx.eax, f1, mid_f, start, mid, 0x002E846E);
        if (r) return r;
        ctx.edx = at<uint32_t>(node, (8 - side) * 4), ctx.eax = Bits(mid_f), ctx.ecx = 8 - side;
        r = recurse(ctx.edx, mid_f, f2, mid, end, 0x002E8499);
        if (r) return r;
    }
    for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
        at<uint32_t>(game_esp - 4, 0) = 0x002E84AE;
        r = SV_SightClipToEntity(e, clip, game_esp - 4);
        if (r) return r;
    }
    return 0;
}


// the entity of an entity handle: the table at 0x0097a968 (0x540 slots of {entity, serial}), the handle's low 12
// bits the slot and the rest its serial; 0 for a stale handle. ecx and edx as the game's lookup leaves them
uint32_t EntityFromHandle(uint32_t handle) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = handle & 0xFFF;
    ctx.ecx = handle;
    if (int32_t(slot) >= 0x540) return 0;
    ctx.edx = title_global<uint32_t>(0x0097A96C + slot * 8);
    ctx.ecx = handle >> 12;
    if (ctx.ecx != ctx.edx) return 0;
    return title_global<uint32_t>(0x0097A968 + slot * 8);
}

// SV_EntitySightTrace: whether a sight trace (start, mins, end in edi, maxs in ebx) is blocked by the entity of a
// handle: 0 when the entity's contents (+0x134) miss the mask or its bounds (+0x100 absmin, +0x110 absmax) miss the
// trace's box (the start and end's packed min plus mins less 0x0082e640, their max plus maxs plus it); else -1 when
// CM_TransformedSightTrace hits it, 0 when not
uint32_t SV_EntitySightTrace(uint32_t start, uint32_t mins, uint32_t handle, uint32_t mask, uint32_t capsule,
                             uint32_t end, uint32_t maxs) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = EntityFromHandle(handle);
    if (!(at<uint32_t>(ent, 0x134) & mask)) return 0;
    const uint32_t pad = 0x0082E640;
    float lo[4], hi[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float a = at<float>(start, i * 4), b = at<float>(end, i * 4);
        float mn = a < b ? a : b;  // minps: the second when unordered or equal
        float mx = a > b ? a : b;  // maxps
        mn = mn + at<float>(mins, i * 4);
        mn = mn - title_global<float>(pad + i * 4);
        mx = mx + at<float>(maxs, i * 4);
        mx = mx + title_global<float>(pad + i * 4);
        lo[i] = mn, hi[i] = mx;
    }
    ctx.edx = maxs;
    ctx.eax = at<uint32_t>(maxs, 8);
    ctx.ecx = at<uint32_t>(maxs, 0xC);
    for (uint32_t i = 0; i < 3; i++) {
        SetXmmLow(0, at<float>(ent, 0x100 + i * 4));
        if (at<float>(ent, 0x100 + i * 4) > hi[i]) return 0;
    }
    for (uint32_t i = 0; i < 3; i++) {
        SetXmmLow(0, lo[i]);
        if (lo[i] > at<float>(ent, 0x110 + i * 4)) return 0;
    }
    const uint32_t model = ClipHandle(ent);
    GuestArray<uint32_t, 4> row({});
    const uint32_t angles = at<uint32_t>(ent, 0xDC) ? ent + 0x150 : row.addr();
    if (!at<uint32_t>(ent, 0xDC)) IdentityRow(row.addr());
    const uint32_t hit = CallScratch(kTransformedSightTrace,
                                     {{&X86Context::eax, ent + 0x140}, {&X86Context::ecx, end},
                                      {&X86Context::edx, start}},
                                     {0, start, mins, maxs, model, mask, angles, capsule});
    return hit ? 0xFFFFFFFFu : 0;
}

// SV_EntityVisibleFromPoint: whether the entity of a handle can be seen from a point (Q3's PVS test of
// SV_AddEntitiesVisibleFromPoint): not when it is unlinked (+0xd0) or hidden (+0xd4 bit 1); always when broadcast
// (+0xd4 bit 0x20), when +0x1a8 is set or when it has no clusters (+0x1b4); else the point's leaf, area, cluster
// and PVS row: not when neither of the entity's areas (+0x1fc, +0x200) is connected to the point's; then visible
// when one of its clusters (+0x1b8) is in the row; else when it has a last cluster (+0x1f8), the clusters from the
// last one looked at up to it searched, read as Q3 does (not visible when the first in the row is the last one)
uint32_t SV_EntityVisibleFromPoint(uint32_t point, uint32_t handle) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = EntityFromHandle(handle);
    ctx.eax = at<uint32_t>(ent, 0xD0);
    if (!ctx.eax) return 0;
    ctx.eax = at<uint32_t>(ent, 0xD4);
    if (ctx.eax & 1) return 0;
    if (ctx.eax & 0x20) return 1;
    if (at<uint32_t>(ent, 0x1A8)) return 1;
    if (!at<uint32_t>(ent, 0x1B4)) return 1;
    // CM_PointLeafnum, CM_LeafArea, CM_LeafCluster, CM_ClusterPVS, CM_AreasConnected: register calls, the leaf kept
    // in edx across CM_LeafArea as the game's code has it
    const uint32_t leaf = CallScratch(0x002C1060, {{&X86Context::eax, 0}, {&X86Context::edx, point}}, {});
    const uint32_t area = CallScratch(0x002AB2E0, {{&X86Context::edx, leaf}}, {});
    const uint32_t cluster = CallScratch(0x002AB300, {{&X86Context::eax, ctx.edx}}, {});
    const uint32_t row = CallScratch(0x002AAF90, {{&X86Context::ecx, cluster}}, {});
    if (!CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x1FC)}, {&X86Context::edx, area}}, {}) &&
        !CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x200)}, {&X86Context::edx, area}}, {}))
        return 0;
    auto in_row = [&](uint32_t c) {
        ctx.edx = 1u << (c & 7);
        ctx.ecx = (uint32_t(int32_t(c) >> 3) & ~0xFFu) | at<uint8_t>(row + uint32_t(int32_t(c) >> 3), 0);
        return (at<uint8_t>(row + uint32_t(int32_t(c) >> 3), 0) & uint8_t(ctx.edx)) != 0;
    };
    uint32_t c = 0;
    int32_t i = 0;
    const int32_t count = int32_t(at<uint32_t>(ent, 0x1B4));
    ctx.ecx = uint32_t(count);
    for (; i < int32_t(at<uint32_t>(ent, 0x1B4)); i++) {
        c = at<uint32_t>(ent, 0x1B8 + uint32_t(i) * 4);
        if (in_row(c)) break;
        ctx.ecx = at<uint32_t>(ent, 0x1B4);
    }
    if (uint32_t(i) != at<uint32_t>(ent, 0x1B4)) return 1;
    const int32_t last = int32_t(at<uint32_t>(ent, 0x1F8));
    if (!last) return 0;
    int32_t l = int32_t(c);
    if (l > last) return 1;
    for (; l <= last; l++)
        if (in_row(uint32_t(l))) break;
    return l != last ? 1u : 0u;
}

// SV_AddEntitiesVisibleFromPoint: with entities linked (0x00964cd4), the leaf's area (a short) and cluster from the
// clip map (0x0095f6b8: leaf count +8, leaves +0xc of 16 bytes, cluster count +0x58), the cluster's visibility row
// (0x0093565c + its size 0x00935658 times the cluster when the map has them (0x00935660), else the first). Each
// linked entity (0x0097d370, count 0x0097d36c) that is in use (+0xd0), not flagged 1, wanted by the client (flag
// 0x800: owned by it (+0xd8); flag 0x2000: not; not the client's own entity +0x224) is sent (its server entity's
// snapshot number +0xfc set to 0x00985414): at once with flag 0x20 or no clusters; else when one of its two areas
// (+0x1fc, +0x200) is connected and one of its clusters (+0x1b8, count +0x1b4) is visible, or past them the clusters
// up to +0x1f8 hold no visible one before its last; with its areas not connected or nothing found that way, only
// when it is broadcast (+0x1a8), then flagged 0x80 in +0x10. eax, ecx and edx as the game leaves them
void SV_AddEntitiesVisibleFromPoint(uint32_t leaf, uint32_t client, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x00964CD4);
    if (!ctx.eax) return;
    const uint32_t cm = title_global<uint32_t>(0x0095F6B8);
    const uint32_t row = (leaf < at<uint32_t>(cm, 8) ? leaf : 0) << 4;
    const int32_t area = at<int16_t>(row + at<uint32_t>(cm, 0xC), 8);
    ctx.edx = at<uint32_t>(cm, 0xC);
    const int32_t cluster = at<int32_t>(row + ctx.edx, 4);
    uint32_t pvs = title_global<uint32_t>(0x0093565C);
    if (cluster >= 0 && cluster < at<int32_t>(cm, 0x58) && title_global<uint32_t>(0x00935660))
        pvs = title_global<uint32_t>(0x00935658) * uint32_t(cluster) + title_global<uint32_t>(0x0093565C);
    const uint32_t first = 0x0097D370;
    const uint32_t end = title_global<uint32_t>(0x0097D36C) * 4 + first;
    ctx.eax = first, ctx.ecx = end;
    if (end == first) return;
    GameEsp game(entry - 0x1C);
    // the cluster's bit as the game tests it: edx the mask, ecx the byte index with the row's byte in its low byte
    auto visible = [&](uint32_t c) {
        ctx.edx = 1u << (c & 7);
        ctx.ecx = (uint32_t(int32_t(c) >> 3) & ~0xFFu) | at<uint8_t>(uint32_t(int32_t(c) >> 3) + pvs, 0);
        return (ctx.ecx & ctx.edx & 0xFF) != 0;
    };
    auto send = [&](uint32_t ent) {
        const uint32_t sv_ent = CallScratch(0x002BE200, {{&X86Context::esi, ent}}, {});
        at<uint32_t>(sv_ent, 0xFC) = title_global<uint32_t>(0x00985414);
    };
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t ent = at<uint32_t>(p, 0);
        if (!ent || !at<uint32_t>(ent, 0xD0)) continue;
        const uint32_t flags = at<uint32_t>(ent, 0xD4);
        if (flags & 1) continue;
        if ((flags & 0x800) && at<uint32_t>(ent, 0xD8) != client) continue;
        if ((flags & 0x2000) && at<uint32_t>(ent, 0xD8) == client) continue;
        if (at<uint32_t>(ent, 0x224) == client) continue;
        bool add = true;
        const int32_t count = at<int32_t>(ent, 0x1B4);
        if (!(flags & 0x20) && count) {
            bool connected = CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x1FC)}, {&X86Context::edx, uint32_t(area)}}, {}) != 0;
            if (!connected)
                connected = CallScratch(0x002AAEC0, {{&X86Context::ecx, at<uint32_t>(ent, 0x200)}, {&X86Context::edx, uint32_t(area)}}, {}) != 0;
            add = false;
            bool broadcast = !connected;
            if (connected) {
                uint32_t c = 0;
                int32_t i = 0;
                if (count > 0) {
                    for (;;) {
                        c = at<uint32_t>(ent, 0x1B8 + uint32_t(i) * 4);
                        if (visible(c)) break;
                        ctx.ecx = at<uint32_t>(ent, 0x1B4);
                        i++;
                        if (i >= int32_t(ctx.ecx)) break;
                    }
                }
                if (i != at<int32_t>(ent, 0x1B4)) {
                    add = true;
                } else {
                    const int32_t last = at<int32_t>(ent, 0x1F8);
                    if (!last) {
                        broadcast = true;
                    } else if (int32_t(c) > last) {
                        add = true;
                    } else {
                        do {
                            if (visible(c)) break;
                            c++;
                        } while (int32_t(c) <= last);
                        if (int32_t(c) != last) add = true;
                        else broadcast = true;
                    }
                }
            }
            if (broadcast) {
                if (!at<uint32_t>(ent, 0x1A8)) continue;
                at<uint32_t>(ent, 0x10) |= 0x80;
                send(ent);
                ctx.edx = title_global<uint32_t>(0x00985414);
                continue;
            }
            if (!add) continue;
        }
        send(ent);
        ctx.ecx = title_global<uint32_t>(0x00985414);
    }
    ctx.eax = end, ctx.ecx = end;
}

}  // namespace decomp

// maxs in eax, mins in ecx; the radius on the x87 stack
DECOMP_FUNC(00299F00) {
    x87_push(ctx, double(decomp::RadiusFromBounds(ctx.eax, ctx.ecx)));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi; mins, maxs and the capsule flag on the stack; the answer in eax
DECOMP_FUNC(002E8270) {
    ctx.eax = decomp::SV_ClipToEntity(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity's record in eax, the clip in edi; the answer in eax
DECOMP_FUNC(002E7770) {
    ctx.eax = decomp::SV_SightClipToEntity(ctx.eax, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the clip in eax, the entity's record in ecx; the answer in eax
DECOMP_FUNC(002E78B0) {
    ctx.eax = decomp::SV_BoxSightClipToEntity(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the clip in eax, the entity's record in ecx
DECOMP_FUNC(002E80B0) {
    decomp::SV_ClipMoveToEntity(ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// clip, node, the two fractions, start and end on the stack; the answer in eax
DECOMP_FUNC(002E8350) {
    using decomp::Arg;
    ctx.eax = decomp::SV_SectorSightTrace_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                            Arg(ctx, 4), Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// start, mins, the entity's handle, the contents mask and the capsule flag on the stack, end in edi, maxs in ebx; the
// answer in eax
DECOMP_FUNC(002E75D0) {
    using decomp::Arg;
    ctx.eax = decomp::SV_EntitySightTrace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), ctx.edi,
                                          ctx.ebx);
    decomp::ReturnCdecl(ctx);
}


// the point and the entity's handle on the stack; the answer in eax
DECOMP_FUNC(002CA1A0) {
    ctx.eax = decomp::SV_EntityVisibleFromPoint(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the leaf in edx; the client's entity number on the stack
DECOMP_FUNC(002C4C50) {
    decomp::SV_AddEntitiesVisibleFromPoint(ctx.edx, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}
