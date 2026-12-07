// The server's traces: against the level's static models (the static model sector tree, its nodes split by an axis
// plane, each node's models tested by their bounds and then traced, and the wrapper that runs it from a start to an
// end and copies a closer hit back with its end position), and a box sight trace and a move through the entity sector
// tree, and a trace against a model object's models; and SV_Trace itself (the world, the static models, the entities).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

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

// the game's esp for the calls of a function with a frame of its own: its locals then sit where the game's do (the
// callees may read parts of the frame the game never wrote, which are then the same bytes)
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

// comiss: "below" is less or unordered
bool Below(float a, float b) { return a < b || std::isnan(a) || std::isnan(b); }

constexpr uint32_t kModelBoundsCull = 0x002C0F60;  // a box (eax mins, edi maxs) against a trace (esi start), xmm4 frac
constexpr uint32_t kTraceStaticModel = 0x002CC880;

}  // namespace

// SV_TraceStaticModel: a trace (tw: fraction +0x20; results its first 0x40 bytes) from start to end against one static
// model (its XModel +0x68, origin +0x90, axis +0xb8) for the contents mask. The model's skeleton is built on the
// stack (alloca: 64 bytes a bone of its first lod's skeleton, none when it has none), the segment taken into the
// model's space and traced (0x23d070) into a record on the frame that starts from the trace's fraction. On a hit
// (not below 0) the record's end position is start + (end - start) * fraction, its normal turned back into the world
// and normalized (__CIsqrt; left as it is when its length is exactly 0) and the record copied into the trace. The
// frame and the skeleton sit where the game's do, so the callees see the same stack
void SV_TraceStaticModel(uint32_t start, uint32_t model, uint32_t tw, uint32_t end, uint32_t mask, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ebp = (entry - 8) & ~15u;
    const uint32_t trace = ebp - 0x60, ls = ebp - 0x1C, le = ebp - 0x10;
    at<uint32_t>(ebp, -0x30) = 0;
    at<uint32_t>(ebp, -0x2C) = 0;
    at<uint32_t>(trace, 0x20) = at<uint32_t>(tw, 0x20);
    const uint32_t xmodel = at<uint32_t>(model, 0x68);
    uint32_t lod = 0;
    while (!at<uint32_t>(xmodel, 0x24 + lod * 4)) lod++;
    const uint32_t skel = at<uint32_t>(at<uint32_t>(xmodel, 0x24 + lod * 4), 8);
    const uint32_t bones = skel ? at<uint32_t>(skel, 0x10) : 0;
    const uint32_t size = ((bones << 6) + 3) & ~3u;
    const uint32_t buf = ebp - 0x70 - size;
    at<uint32_t>(ebp, -4) = buf;
    SetXmmLow(0, at<float>(tw, 0x20));
    {
        GameEsp game(buf);
        CallScratch(0x0023DF00, {}, {xmodel, buf, 0});
    }
    const float ox = at<float>(model, 0x90), oy = at<float>(model, 0x94), oz = at<float>(model, 0x98);
    // a point into the model's space: (m[6] dz + m[3] dy) + m[0] dx and so on
    auto local = [&](uint32_t p, uint32_t out) {
        const float dx = at<float>(p, 0) - ox, dy = at<float>(p, 4) - oy, dz = at<float>(p, 8) - oz;
        for (uint32_t i = 0; i < 3; i++) {
            float a = at<float>(model, 0xD0 + i * 4) * dz;
            const float b = at<float>(model, 0xC4 + i * 4) * dy;
            a = a + b;
            const float c = at<float>(model, 0xB8 + i * 4) * dx;
            at<float>(out, i * 4) = a + c;
        }
    };
    local(start, ls);
    local(end, le);
    {
        // the registers as the game's last point leaves them
        const float dx = at<float>(end, 0) - ox, dy = at<float>(end, 4) - oy;
        SetXmmLow(0, dx);
        SetXmmLow(1, at<float>(model, 0xC0) * dx);
        SetXmmLow(2, at<float>(model, 0xCC) * dy);
        SetXmmLow(3, at<float>(le, 8));
        SetXmmLow(4, at<float>(model, 0xBC) * dx);
    }
    uint32_t hit;
    {
        GameEsp game(buf - 0xC);
        hit = CallScratch(0x0023D070, {}, {xmodel, trace, buf, ls, le, mask});
    }
    if (int32_t(hit) < 0) return;
    const float frac = at<float>(trace, 0x20);
    for (uint32_t i = 0; i < 3; i++) {
        float v = at<float>(end, i * 4) - at<float>(start, i * 4);
        v = v * frac;
        at<float>(trace, i * 4) = v + at<float>(start, i * 4);
    }
    const float nx = at<float>(trace, 0x10), ny = at<float>(trace, 0x14), nz = at<float>(trace, 0x18);
    float w[3];
    for (uint32_t i = 0; i < 3; i++) {
        float a = at<float>(model, 0xBC + i * 12) * ny;
        const float b = at<float>(model, 0xC0 + i * 12) * nz;
        a = a + b;
        const float c = at<float>(model, 0xB8 + i * 12) * nx;
        w[i] = a + c;
    }
    float sq = w[2] * w[2];
    const float yy = w[1] * w[1];
    sq = sq + yy;
    const float xx = w[0] * w[0];
    sq = sq + xx;
    at<float>(ebp, -8) = w[2];
    at<float>(ebp, -0xC) = w[1];
    at<float>(ebp, -0x10) = w[0];
    at<uint32_t>(ebp, -0x30) = 0;
    x87_push(ctx, double(sq));
    {
        GameEsp game(buf);
        CallScratch(0x0033ACF4, {}, {});
    }
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(ebp, -4) = len;
    x87_push(ctx, double(g(0x0083EAFC)));
    x87_push(ctx, double(len));
    const float zero = g(0x0083EAFC);
    x87_pop(ctx);
    x87_pop(ctx);
    const uint32_t ah = (len != len || zero != zero) ? 0x47 : len == zero ? 0x42 : len < zero ? 0x03 : 0x02;
    ctx.eax = (ctx.eax & ~0xFF00u) | (ah << 8);
    float r[3] = {w[0], w[1], w[2]};
    if (ah != 0x42) {
        const float inv = g(0x0083EB20) / len;
        r[0] = inv * w[0];
        r[1] = inv * w[1];
        r[2] = inv * w[2];
    }
    for (int i = 0; i < 6; i++) ctx.xmm[i].u[1] = ctx.xmm[i].u[2] = ctx.xmm[i].u[3] = 0;
    ctx.xmm[1].f[0] = r[0], ctx.xmm[2].f[0] = r[1], ctx.xmm[0].f[0] = r[2];
    ctx.xmm[3].f[0] = sq, ctx.xmm[4].f[0] = nz, ctx.xmm[5].f[0] = nx;
    at<float>(trace, 0x10) = r[0];
    at<float>(trace, 0x14) = r[1];
    at<float>(trace, 0x18) = r[2];
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(tw, i) = at<uint32_t>(trace, i);
    ctx.ecx = 0;
}

// SV_TraceStaticModels_r: a trace (tw: fraction +0x20, contents mask +0x40, start +0x50, end +0x60) through the static
// model sector tree from node (axis +0, contents +4, the split +0xc, models +0x14, children +0x1c/+0x20) for the
// segment p1..p2 with fractions f1, f2. Nothing once f1 reaches the trace's fraction or the node's contents miss the
// mask. A segment on one side goes down that side; one that crosses is split there (the middle point packed, its
// fraction in single precision) and goes down the near side, then the far side. Then the node's models (linked by
// +0xdc, their contents in the record at +0x68): one whose bounds (+0xa0, +0xac) the trace can reach is traced
// (SV_TraceStaticModel). Its calls and the frames below them go where the game's do
void SV_TraceStaticModels_r(uint32_t tw, uint32_t node, float f1, float f2, uint32_t p1, uint32_t p2, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x50;
    SetXmmLow(2, f1);
    if (!Below(f1, at<float>(tw, 0x20))) return;
    ctx.eax = at<uint32_t>(node, 4);
    if (!(at<uint32_t>(tw, 0x40) & ctx.eax)) return;
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    ctx.eax = axis, ctx.ecx = p1;
    const float d1 = at<float>(p1 + axis, 0) - at<float>(node, 0xC);
    const float d2 = at<float>(p2 + axis, 0) - at<float>(node, 0xC);
    SetXmmLow(1, d1);
    SetXmmLow(0, d2);
    for (int i = 0; i < 4; i++) ctx.xmm[3].u[i] = 0;
    // a call of this function as the game makes it: its arguments and return address written where the game pushes
    // them, the registers it is given set
    auto recurse = [&](uint32_t at_esp, uint32_t child, float a, float b, uint32_t q1, uint32_t q2, uint32_t ret) {
        const uint32_t args[6] = {tw, child, Bits(a), Bits(b), q1, q2};
        for (uint32_t i = 0; i < 6; i++) kernel::W32(at_esp + i * 4, args[i]);
        kernel::W32(at_esp - 4, ret);
        SV_TraceStaticModels_r(tw, child, a, b, q1, q2, at_esp - 4);
    };
    if (!Below(d1, 0.0f) && !Below(d2, 0.0f)) {
        ctx.eax = at<uint32_t>(node, 0x1C), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(S - 0x18, ctx.eax, f1, f2, p1, p2, 0x002D519D);
    } else if (!Below(0.0f, d1) && !Below(0.0f, d2)) {
        ctx.eax = at<uint32_t>(node, 0x20), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(S - 0x18, ctx.eax, f1, f2, p1, p2, 0x002D51C3);
    } else {
        const float diff = d1 - d2;
        const float frac = d1 / diff;
        float mid_f = f2 - f1;
        mid_f = mid_f * frac;
        mid_f = mid_f + f1;
        at<float>(S, 0x1C) = mid_f;
        const uint32_t mid = S + 0x20;
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(mid, i * 4) = at<uint32_t>(p1, i * 4);
        for (int i = 0; i < 4; i++) {
            const float delta = at<float>(p2, uint32_t(i) * 4) - at<float>(p1, uint32_t(i) * 4);
            const float step = frac * delta;
            const float m = at<float>(mid, uint32_t(i) * 4) + step;
            ctx.xmm[0].f[i] = step, ctx.xmm[2].f[i] = m, ctx.xmm[4].f[i] = at<float>(p1, uint32_t(i) * 4);
        }
        for (int i = 0; i < 4; i++) at<float>(mid, uint32_t(i) * 4) = ctx.xmm[2].f[i];
        const uint32_t side = (0.0f > d1) ? 1u : 0u;
        at<uint32_t>(S, 0x18) = side;
        ctx.eax = side, ctx.ecx = at<uint32_t>(node, 0x1C + side * 4), ctx.edx = Bits(f1);
        recurse(S - 0x18, ctx.ecx, f1, mid_f, p1, mid, 0x002D5261);
        ctx.edx = 8 - side;
        ctx.eax = at<uint32_t>(node, (8 - side) * 4), ctx.ecx = Bits(mid_f);
        recurse(S - 0x30, ctx.eax, mid_f, f2, mid, p2, 0x002D5285);
    }
    GameEsp game(S);
    for (uint32_t model = at<uint32_t>(node, 0x14); model; model = at<uint32_t>(model, 0xDC)) {
        at<uint32_t>(S, 0x18) = model;
        ctx.ecx = at<uint32_t>(model, 0x68);
        ctx.eax = at<uint32_t>(tw, 0x40);
        if (!(at<uint32_t>(ctx.ecx, 0x40) & ctx.eax)) continue;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x30, i) = at<uint32_t>(model, 0xAC + i);
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x40, i) = at<uint32_t>(model, 0xA0 + i);
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(model, 0xA0 + uint32_t(i) * 4);
        SetXmmLow(4, at<float>(tw, 0x20));
        const uint32_t culled = CallScratch(kModelBoundsCull, {{&X86Context::eax, S + 0x40}, {&X86Context::ebx, tw}, {&X86Context::esi, tw + 0x60},
                                                               {&X86Context::edi, S + 0x30}}, {tw + 0x50});
        if (!culled) {
            ctx.eax = at<uint32_t>(tw, 0x40);
            CallScratch(kTraceStaticModel, {{&X86Context::eax, tw + 0x50}, {&X86Context::ecx, model}, {&X86Context::ebx, tw},
                                            {&X86Context::esi, tw + 0x60}, {&X86Context::edi, S + 0x30}},
                        {tw, tw + 0x60, ctx.eax});
        }
    }
    at<uint32_t>(S, 0x18) = 0;
}

// SV_TraceStaticModels: a trace (results: fraction +0x20) from start to end against the static models: a trace record
// on the frame (cleared, the results' fraction, the contents mask +0x40, the start +0x50 and end +0x60 copied, their
// fourth words never written) run through the tree from its root (0x935664) over 0..its fraction; when it hit
// closer, its end position (start + (end - start) * fraction, single precision) set and its first 0x40 bytes copied
// into the results
void SV_TraceStaticModels(uint32_t start, uint32_t results, uint32_t end, uint32_t mask, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x80;
    const uint32_t tw = S + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(tw, i) = 0;
    at<uint32_t>(tw, 0x20) = at<uint32_t>(results, 0x20);
    at<uint32_t>(tw, 0x40) = mask;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(tw + 0x50, i) = at<uint32_t>(start, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(tw + 0x60, i) = at<uint32_t>(end, i);
    SetXmmLow(0, at<float>(end, 8));
    {
        GameEsp game(S);
        CallScratch(0x002D5130, {{&X86Context::eax, S + 0x60}, {&X86Context::ecx, at<uint32_t>(tw, 0x20)},
                                 {&X86Context::edx, tw}, {&X86Context::ebx, end}, {&X86Context::esi, start},
                                 {&X86Context::edi, results}, {&X86Context::ebp, entry - 4}},
                    {tw, 0x00935664, 0, at<uint32_t>(tw, 0x20), S + 0x60, S + 0x70});
    }
    const float hit = at<float>(results, 0x20);
    const float frac = at<float>(tw, 0x20);
    SetXmmLow(0, hit);
    SetXmmLow(3, frac);
    if (hit > frac) {
        float x = at<float>(end, 0) - at<float>(start, 0);
        float y = at<float>(end, 4) - at<float>(start, 4);
        float z = at<float>(end, 8) - at<float>(start, 8);
        x = x * frac;
        x = x + at<float>(start, 0);
        y = y * frac;
        y = y + at<float>(start, 4);
        z = z * frac;
        z = z + at<float>(start, 8);
        SetXmmLow(0, x);
        SetXmmLow(1, y);
        SetXmmLow(2, z);
        at<float>(tw, 0) = x;
        at<float>(tw, 4) = y;
        at<float>(tw, 8) = z;
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(tw, i);
        ctx.ecx = 0;
    }
}


constexpr uint32_t kBoxSightClipToEntity = 0x002E78B0;  // SV_BoxSightClipToEntity(eax clip, ecx entity record)

// SV_SectorBoxSightTrace_r: a box sight trace (clip: its half sizes +0x20, the contents mask +0x60) through the sector
// tree from node (axis +0, contents +8, the split +0xc, entities +0x10, children +0x1c/+0x20) for the segment p1..p2
// with fractions f1, f2, as Q3's SV_ClipMoveToEntities_r splits a box: a segment at least the half size off the
// split on one side goes down that side alone; else the near side gets the segment up to the far edge of the box
// (its fraction clamped to 1) and the far side the rest from the near edge (clamped to 0), with the points packed;
// then the node's entities (their link +0xe0). -1 on the first hit, else 0. Its calls and the frames below them go
// where the game's do
uint32_t SV_SectorBoxSightTrace_r(uint32_t clip, uint32_t node, float f1, float f2, uint32_t p1, uint32_t p2,
                                  uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x40;
    ctx.ecx = at<uint32_t>(clip, 0x60);
    if (!(at<uint32_t>(node, 8) & ctx.ecx)) return 0;
    auto recurse = [&](uint32_t child, float a, float b, uint32_t q1, uint32_t q2, uint32_t ret) {
        const uint32_t args[6] = {clip, child, Bits(a), Bits(b), q1, q2};
        for (uint32_t i = 0; i < 6; i++) kernel::W32(S - 0x18 + i * 4, args[i]);
        kernel::W32(S - 0x1C, ret);
        return SV_SectorBoxSightTrace_r(clip, child, a, b, q1, q2, S - 0x1C);
    };
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    const float d1 = at<float>(p1 + axis, 0) - at<float>(node, 0xC);
    const float ext = at<float>(clip + axis, 0x20);
    const float d2 = at<float>(p2 + axis, 0) - at<float>(node, 0xC);
    SetXmmLow(0, d1);
    SetXmmLow(1, ext);
    SetXmmLow(2, d2);
    uint32_t r;
    if (!Below(d1, ext) && !Below(d2, ext)) {
        ctx.eax = clip, ctx.ecx = Bits(f1), ctx.edx = at<uint32_t>(node, 0x1C);
        r = recurse(ctx.edx, f1, f2, p1, p2, 0x002E86D2);
        if (r) return r;
    } else if (const float neg = 0.0f - ext; !Below(neg, d1) && !Below(neg, d2)) {
        ctx.eax = clip, ctx.ecx = at<uint32_t>(node, 0x20), ctx.edx = Bits(f1);
        r = recurse(ctx.ecx, f1, f2, p1, p2, 0x002E86D2);
        if (r) return r;
    } else {
        float frac1, frac2;
        uint32_t side;
        bool clamp = true;
        if (d2 > d1) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float t = ext + d1;
            frac2 = t * idist;
            const float u = d1 - ext;
            frac1 = u * idist;
            side = 1;
        } else if (d1 > d2) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float u = d1 - ext;
            const float t = ext + d1;
            frac2 = u * idist;
            frac1 = t * idist;
            side = 0;
        } else {
            frac1 = g(0x0083EB20);
            frac2 = 0.0f;
            side = 0;
            clamp = false;
        }
        at<uint32_t>(S, 0x18) = side;
        at<float>(S, 0x14) = frac2;
        if (clamp && frac1 > g(0x0083EB20)) frac1 = g(0x0083EB20);
        const uint32_t mid = S + 0x30;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac1 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        const float span = f2 - f1;
        at<float>(S, 0x1C) = span;
        float mid_f = span * frac1;
        mid_f = mid_f + f1;
        ctx.eax = clip, ctx.ecx = side, ctx.edx = at<uint32_t>(node, 0x1C + side * 4);
        r = recurse(ctx.edx, f1, mid_f, p1, mid, 0x002E87A5);
        if (r) return r;
        frac2 = at<float>(S, 0x14);
        if (0.0f > frac2) {
            frac2 = 0.0f;
            at<float>(S, 0x14) = frac2;
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac2 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        float mid_f2 = at<float>(S, 0x1C) * frac2;
        mid_f2 = mid_f2 + f1;
        ctx.eax = 8 - side, ctx.ecx = at<uint32_t>(node, (8 - side) * 4), ctx.edx = clip;
        r = recurse(ctx.ecx, mid_f2, f2, mid, p2, 0x002E883A);
        if (r) return r;
    }
    GameEsp game(S);
    for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
        r = CallScratch(kBoxSightClipToEntity, {{&X86Context::eax, clip}, {&X86Context::ecx, e}, {&X86Context::ebx, p2},
                                                {&X86Context::esi, clip}, {&X86Context::edi, e}}, {});
        if (r) return r;
    }
    return 0;
}


constexpr uint32_t kClipMoveToEntity = 0x002E80B0;  // SV_ClipMoveToEntity(eax clip, ecx entity record)

// SV_ClipMoveToEntities_r: a move (clip: its half sizes +0x20, the trace's fraction +0x70, the contents mask +0x98)
// through the sector tree from node, split as SV_SectorBoxSightTrace_r splits a box sight trace, but each side's
// result not looked at, and nothing once f1 reaches the trace's fraction; then each of the node's entities clipped
// (SV_ClipMoveToEntity). Its calls and the frames below them go where the game's do
void SV_ClipMoveToEntities_r(uint32_t clip, uint32_t node, float f1, float f2, uint32_t p1, uint32_t p2,
                             uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x40;
    SetXmmLow(5, f1);
    if (!Below(f1, at<float>(clip, 0x70))) return;
    ctx.eax = at<uint32_t>(clip, 0x98);
    if (!(at<uint32_t>(node, 8) & ctx.eax)) return;
    auto recurse = [&](uint32_t child, float a, float b, uint32_t q1, uint32_t q2, uint32_t ret) {
        const uint32_t args[6] = {clip, child, Bits(a), Bits(b), q1, q2};
        for (uint32_t i = 0; i < 6; i++) kernel::W32(S - 0x18 + i * 4, args[i]);
        kernel::W32(S - 0x1C, ret);
        SV_ClipMoveToEntities_r(clip, child, a, b, q1, q2, S - 0x1C);
        SetXmmLow(5, f1);
    };
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    const float d1 = at<float>(p1 + axis, 0) - at<float>(node, 0xC);
    const float ext = at<float>(clip + axis, 0x20);
    const float d2 = at<float>(p2 + axis, 0) - at<float>(node, 0xC);
    SetXmmLow(0, d1);
    SetXmmLow(1, ext);
    SetXmmLow(2, d2);
    if (!Below(d1, ext) && !Below(d2, ext)) {
        ctx.eax = at<uint32_t>(node, 0x1C), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(ctx.eax, f1, f2, p1, p2, 0x002E8AAF);
    } else if (const float neg = 0.0f - ext; !Below(neg, d1) && !Below(neg, d2)) {
        ctx.eax = at<uint32_t>(node, 0x20), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(ctx.eax, f1, f2, p1, p2, 0x002E8AAF);
    } else {
        float frac1, frac2;
        uint32_t side;
        bool clamp = true;
        if (d2 > d1) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float t = ext + d1;
            frac2 = t * idist;
            const float u = d1 - ext;
            frac1 = u * idist;
            side = 1;
        } else if (d1 > d2) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float u = d1 - ext;
            const float t = ext + d1;
            frac2 = u * idist;
            frac1 = t * idist;
            side = 0;
        } else {
            frac1 = g(0x0083EB20);
            frac2 = 0.0f;
            side = 0;
            clamp = false;
        }
        at<uint32_t>(S, 0x18) = side;
        at<float>(S, 0x14) = frac2;
        if (clamp && frac1 > g(0x0083EB20)) frac1 = g(0x0083EB20);
        const uint32_t mid = S + 0x30;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac1 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        const float span = f2 - f1;
        at<float>(S, 0x1C) = span;
        float mid_f = span * frac1;
        mid_f = mid_f + f1;
        ctx.eax = side, ctx.ecx = at<uint32_t>(node, 0x1C + side * 4), ctx.edx = Bits(f1);
        recurse(ctx.ecx, f1, mid_f, p1, mid, 0x002E8A22);
        frac2 = at<float>(S, 0x14);
        if (0.0f > frac2) {
            frac2 = 0.0f;
            at<float>(S, 0x14) = frac2;
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac2 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        float mid_f2 = at<float>(S, 0x1C) * frac2;
        mid_f2 = mid_f2 + f1;
        ctx.eax = side, ctx.ecx = 8 - side, ctx.edx = at<uint32_t>(node, (8 - side) * 4);
        recurse(ctx.edx, mid_f2, f2, mid, p2, 0x002E8AAF);
    }
    GameEsp game(S);
    for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
        CallScratch(kClipMoveToEntity, {{&X86Context::eax, clip}, {&X86Context::ecx, e}, {&X86Context::ebx, clip},
                                        {&X86Context::esi, p1}, {&X86Context::edi, e}}, {});
    }
}


// SV_TraceDObjModels: a trace against a model object's models (count the byte +0x2e, their records from +0x38): each
// model's first level of detail (the first non-zero of +0x24..) traced (0x23d070) into a trace record on the frame
// (its fraction from the results, the rest cleared as the game clears it, other words never written) with the bone
// matrices (+0x20, from the byte +0x60's set of 64-byte matrices, 0x30 on; each model's bone count +0x10 of its
// record moves them on); a hit bone (the answer, not below 0) gives its part's index (+0x14, 12-byte entries, the
// first when out of range) to the results +0x14. The results then get the record's fraction, hit word and normal;
// their +0x18 and two bytes +0x1c/+0x1d are cleared first. The answer the hit word (eax)
uint32_t SV_TraceDObjModels(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t results, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x60;
    const uint32_t tr = S + 0x20;
    at<uint32_t>(S, 0x50) = 0;
    at<uint32_t>(S, 0x54) = 0;
    uint32_t mats = 0;
    if (at<uint32_t>(obj, 0x20)) {
        ctx.edx = uint32_t(at<uint8_t>(obj, 0x60)) << 6;
        mats = ctx.edx + at<uint32_t>(obj, 0x20) + 0x30;
    }
    at<uint32_t>(results, 0x14) = 0;
    at<uint32_t>(results, 0x18) = 0;
    at<uint8_t>(results, 0x1C) = 0;
    at<uint8_t>(results, 0x1D) = 0;
    at<uint32_t>(S, 0x40) = at<uint32_t>(results, 0);
    at<uint32_t>(S, 0x44) = 0;
    at<float>(S, 0x38) = 0.0f;
    at<float>(S, 0x34) = 0.0f;
    at<float>(S, 0x30) = 0.0f;
    at<uint32_t>(S, 0x1C) = 0;
    ctx.ecx = obj;
    if (at<uint8_t>(obj, 0x2E)) {
        at<uint32_t>(S, 0x18) = obj + 0x38;
        GameEsp game(S);
        for (int32_t i = 0;;) {
            const uint32_t model = at<uint32_t>(at<uint32_t>(S, 0x18), 0);
            uint32_t k = 0;
            while (!at<uint32_t>(model + 0x24 + k * 4, 0)) k++;
            const uint32_t lod = at<uint32_t>(model + k * 4, 0x24);
            const uint32_t rec = at<uint32_t>(lod, 8);
            uint32_t hit = CallScratch(0x0023D070, {{&X86Context::eax, model}, {&X86Context::ecx, tr},
                                                    {&X86Context::edx, a1}, {&X86Context::ebx, results},
                                                    {&X86Context::esi, rec}, {&X86Context::edi, mats}},
                                       {model, tr, mats, a1, a2, a3});
            if (int32_t(hit) >= 0) {
                if (hit >= at<uint32_t>(rec, 0x10)) hit = 0;
                ctx.ecx = at<uint32_t>(at<uint32_t>(rec, 0x14) + hit * 12, 4);
                at<uint32_t>(results, 0x14) = ctx.ecx;
            }
            mats += at<uint32_t>(rec, 0x10) << 6;
            at<uint32_t>(S, 0x18) += 4;
            ctx.ecx = obj;
            ctx.edx = at<uint8_t>(obj, 0x2E);
            i++;
            at<uint32_t>(S, 0x1C) = uint32_t(i);
            if (!(i < int32_t(ctx.edx))) break;
        }
    }
    at<uint32_t>(results, 0) = at<uint32_t>(S, 0x40);
    const uint32_t word = at<uint32_t>(S, 0x44);
    at<uint32_t>(results, 8) = at<uint32_t>(S, 0x30);
    at<uint32_t>(results, 0xC) = at<uint32_t>(S, 0x34);
    at<uint32_t>(results, 4) = word;
    at<uint32_t>(results, 0x10) = at<uint32_t>(S, 0x38);
    SetXmmLow(0, at<float>(S, 0x38));
    return word;
}

}  // namespace decomp

// the trace, the node, the two fractions, start and end on the stack
DECOMP_FUNC(002D5130) {
    using decomp::Arg;
    decomp::SV_TraceStaticModels_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4),
                                   Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the start in eax; the results, the end and the contents mask on the stack
DECOMP_FUNC(002DB3E0) {
    using decomp::Arg;
    decomp::SV_TraceStaticModels(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// clip, node, the two fractions, start and end on the stack; the answer in eax
DECOMP_FUNC(002E8650) {
    using decomp::Arg;
    ctx.eax = decomp::SV_SectorBoxSightTrace_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                               Arg(ctx, 4), Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// clip, node, the two fractions, start and end on the stack
DECOMP_FUNC(002E88D0) {
    using decomp::Arg;
    decomp::SV_ClipMoveToEntities_r(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4),
                                    Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the model object, three values for the traces and the results on the stack; the answer in eax
DECOMP_FUNC(0023DA30) {
    using decomp::Arg;
    ctx.eax = decomp::SV_TraceDObjModels(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the start in eax, the static model in ecx; the trace, the end and the contents mask on the stack
DECOMP_FUNC(002CC880) {
    using decomp::Arg;
    decomp::SV_TraceStaticModel(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {
namespace {

// a call made the way SV_Trace's are: the registers as the caller set them, its arguments pushed from the game's esp
// with the game's own return address under them; eax, ecx and edx come back as the callee leaves them
uint32_t CallFromFrame(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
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
    c.esp = saved;
    return c.eax;
}

X86Xmm LoadXmm(uint32_t addr) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = at<uint32_t>(addr, i * 4);
    return v;
}

void StoreXmm(uint32_t addr, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(addr, i * 4) = v.u[i];
}

X86Xmm Splat(float f) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.f[i] = f;
    return v;
}

constexpr uint32_t kBoxTrace = 0x002E5030;               // CM_BoxTrace(eax model 0, ecx maxs; trace, start, ...)
constexpr uint32_t kEntHandleToEnt = 0x00013860;         // the entity of the handle at eax
constexpr uint32_t kPointTraceToEntities = 0x002E84D0;   // SV_PointTraceToEntities_r(clip, node, f1, f2, p1, p2)
constexpr uint32_t kClipMoveToEntities = 0x002E88D0;     // SV_ClipMoveToEntities_r(clip, node, f1, f2, p1, p2)
constexpr uint32_t kEntitySectors = 0x00935664;          // the root of the entity sector tree

}  // namespace

// SV_Trace (start in ebx; results, mins, maxs, end, the pass entity's handle, the contents mask, the capsule flag,
// two words for the point clip, the static models flag, a float for the point clip): Q3's SV_Trace. CM_BoxTrace
// against the world into a 0x40-byte trace on the frame (+0xd0, cleared), its entity number (+0x30) the world's
// (0x0095f534 +8, +0x224) unless the fraction is 1. A fraction of 0 is the answer; with the static models flag the
// static models are traced too (0x002db3e0) and again a fraction of 0 is the answer. Then the entities: a box of no
// size ((maxs - mins) summed over x, y, z is 0) through the point walk with a point clip on the frame (+0x30: start,
// end, the trace, the pass entity, its owner (+0x1a0 of its entity when the handle is live), the mask and the extra
// words); any other box through the move walk with a move clip (+0x30: -half size, half size, half size + 0x0082e640,
// the centered start and end, the trace, pass, owner, mask, capsule), where a nearer entity hit than the world's
// moves endpos to start + frac * (end - start). The clip's trace is the answer. The frame, the calls and the
// registers are the game's (the frame at the game's esp, so the callees see the same stack)
void SV_Trace(uint32_t start, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    auto arg = [&](uint32_t i) { return kernel::R32(entry + 4 + i * 4); };  // [ebp+8+4i]
    const uint32_t caller_ebp = ctx.ebp, caller_esi = ctx.esi, caller_edi = ctx.edi;
    const uint32_t ebp = entry - 4;
    kernel::W32(ebp, caller_ebp);
    const uint32_t A = AlignedFrame(entry) - 0x110;  // esp after the prologue's pushes
    kernel::W32(A + 4, caller_esi);
    kernel::W32(A, caller_edi);
    ctx.ebp = ebp;
    const uint32_t trace = A + 0xD0;
    auto answer = [&](uint32_t from) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(arg(0), i) = at<uint32_t>(from, i);
        ctx.ecx = 0;
        ctx.esi = caller_esi, ctx.edi = caller_edi, ctx.ebp = caller_ebp;
    };

    const uint32_t maxs = arg(2), mins = arg(1);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(trace, i) = 0;
    ctx.esi = maxs, ctx.edi = mins;
    ctx.eax = 0, ctx.ecx = maxs, ctx.edx = arg(3);
    CallFromFrame(A, 0x002E9B35, kBoxTrace, {trace, start, arg(3), mins, 0, arg(5), arg(6)});
    float frac = at<float>(trace, 0x20);
    SetXmmLow(0, frac);
    if (frac == g(0x0083EB20)) {
        ctx.eax = 0;
    } else {
        ctx.ecx = title_global<uint32_t>(0x0095F534);
        ctx.edx = at<uint32_t>(ctx.ecx, 8);
        ctx.eax = at<uint32_t>(ctx.edx, 0x224);
    }
    at<uint32_t>(trace, 0x30) = ctx.eax;
    // each fraction compare's lahf leaves its flags in ah: 0x42 (zf, and the always-set bit) for an equal one
    if (frac == g(0x0083EAFC)) {
        ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
        return answer(trace);
    }
    if (arg(9)) {
        ctx.ecx = arg(3), ctx.edx = trace, ctx.eax = start;
        CallFromFrame(A, 0x002E9B93, 0x002DB3E0, {trace, arg(3), arg(5)});
        frac = at<float>(trace, 0x20);
        SetXmmLow(0, frac);
        if (frac == g(0x0083EAFC)) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            return answer(trace);
        }
    }

    float size = at<float>(maxs, 0) - at<float>(mins, 0);
    size = size + at<float>(maxs, 4);
    size = size - at<float>(mins, 4);
    size = size + at<float>(maxs, 8);
    size = size - at<float>(mins, 8);
    SetXmmLow(0, size);
    ctx.eax = arg(5);
    ctx.esi = A + 0x110;  // the end of the rep movsd copying the trace into the clip
    ctx.ecx = 0;

    // the pass entity's owner into the clip (+0x94 / +0xc4) when its handle is live; the registers as the game leaves
    // them
    auto owner = [&](uint32_t slot, uint32_t ret, bool into_ecx) {
        const uint32_t pass = ctx.ecx;
        ctx.eax = pass & 0xFFF;
        if (int32_t(ctx.eax) >= 0x540) return;
        ctx.edx = title_global<uint32_t>(0x0097A96C + ctx.eax * 8);
        ctx.ecx = pass >> 12;
        if (ctx.ecx != ctx.edx) return;
        ctx.ecx = title_global<uint32_t>(0x0097A968 + ctx.eax * 8);
        if (!ctx.ecx) return;
        ctx.eax = entry + 0x14;  // [ebp+0x18], the handle argument
        CallFromFrame(A, ret, kEntHandleToEnt, {});
        const uint32_t o = at<uint32_t>(ctx.eax, 0x1A0);
        if (into_ecx) ctx.ecx = o; else ctx.eax = o;
        at<uint32_t>(A, slot) = o;
    };

    if (size == g(0x0083EAFC)) {
        // a point: the point clip at +0x30 (start, end, the trace +0x20, pass +0x60, owner, mask, two words, a float)
        SetXmmLow(0, std::bit_cast<float>(arg(10)));
        at<uint32_t>(A, 0x94) = 0;
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(A + 0x50, i) = at<uint32_t>(trace, i);
        ctx.edi = A + 0x90;
        at<uint32_t>(A, 0x98) = ctx.eax;
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(A + 0x30, i) = at<uint32_t>(start, i);
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(A + 0x40, i) = at<uint32_t>(arg(3), i);
        at<uint32_t>(A, 0xA4) = arg(8);
        ctx.ecx = arg(4);
        at<uint32_t>(A, 0x90) = ctx.ecx;
        ctx.edx = arg(7);
        at<uint32_t>(A, 0x9C) = ctx.edx;
        at<uint32_t>(A, 0xA0) = arg(10);
        owner(0x94, 0x002E9CAB, true);
        ctx.ecx = at<uint32_t>(A, 0x70);
        ctx.eax = ctx.edx = A + 0x30;
        CallFromFrame(A, 0x002E9CD6, kPointTraceToEntities, {A + 0x30, kEntitySectors, 0, ctx.ecx, A + 0x30, A + 0x40});
        return answer(A + 0x50);
    }

    // a box: the move clip at +0x30
    ctx.edx = arg(6);
    at<uint32_t>(A, 0xC4) = 0;
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(A + 0x80, i) = at<uint32_t>(trace, i);
    ctx.edi = A + 0xC0;
    ctx.ecx = arg(4);
    at<uint32_t>(A, 0xC8) = ctx.eax;
    at<uint32_t>(A, 0xC0) = ctx.ecx;
    at<uint32_t>(A, 0xCC) = ctx.edx;
    owner(0xC4, 0x002E9D4B, false);

    const uint32_t end = arg(3);
    X86Xmm* x = ctx.xmm;
    ctx.ecx = arg(1);
    x[1] = LoadXmm(ctx.ecx);
    ctx.eax = arg(2);
    x[0] = LoadXmm(ctx.eax);
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a - b; }
    x[1] = Splat(g(0x0083EB24));
    x[2] = LoadXmm(0x0082E0B0);
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a * b; }  // half size
    StoreXmm(A + 0x50, x[0]);
    StoreXmm(A + 0x40, x[0]);
    ctx.esi = end;
    StoreXmm(A + 0x20, LoadXmm(ctx.ecx));  // mins
    StoreXmm(A + 0x10, LoadXmm(ctx.eax));  // maxs
    for (int i = 0; i < 4; i++) x[2].u[i] = x[2].u[i] ^ x[0].u[i];
    StoreXmm(A + 0x30, x[2]);  // -half size
    x[2] = LoadXmm(0x0082E640);
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[2].f[i]; x[0].f[i] = a + b; }
    x[2] = LoadXmm(A + 0x20);
    StoreXmm(A + 0x50, x[0]);
    x[0] = LoadXmm(A + 0x10);
    StoreXmm(A + 0x10, LoadXmm(start));
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[2].f[i]; x[0].f[i] = a + b; }
    for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a * b; }  // the center's offset
    x[1] = LoadXmm(A + 0x10);
    StoreXmm(A + 0x10, LoadXmm(end));
    ctx.eax = at<uint32_t>(A, 0xA0);
    ctx.edx = A + 0x60;
    for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[0].f[i]; x[1].f[i] = a + b; }
    StoreXmm(A + 0x60, x[1]);
    x[1] = LoadXmm(A + 0x10);
    ctx.ecx = A + 0x30;
    for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[0].f[i]; x[1].f[i] = a + b; }
    StoreXmm(A + 0x70, x[1]);
    CallFromFrame(A, 0x002E9E7C, kClipMoveToEntities, {A + 0x30, kEntitySectors, 0, ctx.eax, A + 0x60, A + 0x70});
    SetXmmLow(0, at<float>(A, 0xA0));
    SetXmmLow(1, at<float>(A, 0xF0));
    if (x[1].f[0] > x[0].f[0]) {
        x[2] = LoadXmm(start);
        x[1] = LoadXmm(ctx.esi);
        ctx.eax = at<uint32_t>(start, 4);
        ctx.edx = at<uint32_t>(start, 0xC);
        StoreXmm(A + 0x10, LoadXmm(start));
        for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[2].f[i]; x[1].f[i] = a - b; }
        x[0] = Splat(x[0].f[0]);
        for (int i = 0; i < 4; i++) { float a = x[0].f[i], b = x[1].f[i]; x[0].f[i] = a * b; }
        x[1] = LoadXmm(A + 0x10);
        for (int i = 0; i < 4; i++) { float a = x[1].f[i], b = x[0].f[i]; x[1].f[i] = a + b; }
        StoreXmm(A + 0x80, x[1]);
    }
    answer(A + 0x80);
}

}  // namespace decomp

// the start in ebx; results, mins, maxs, end, the pass entity, the contents mask, the capsule flag and four more
// words on the stack
DECOMP_FUNC(002E9AF0) {
    decomp::SV_Trace(ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

