// A segment traced through a triangle mesh: the triangles of the mesh's box tree that meet the trace bounds, each
// crossed by the segment from the start to the nearest hit so far, the crossing point inside all three edges. Packed
// SSE as the game's code does it, lane by lane.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The mesh: +0x34 its vertices (16 bytes each), +0x3c each triangle's three vertex numbers (6 bits each in a dword),
// +0x40 the triangle count (a word, the box tree's root), +0x44 each triangle's plane (normal, distance; 16 bytes),
// +0x4c the box tree (two bytes per triangle, read by CM_BoxTreeStack_Next).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kBoxTreeStackNext = 0x0001BF40;  // (ecx tree; mins, maxs; eax, ebx, ebp read), a triangle or 0xffff
constexpr uint32_t kSignBound = 0x007CC4F0;  // the sign tests' bound (lane 0)
constexpr uint32_t kEpsilon = 0x007CC4D0;    // the box and edge tests' bounds (lanes 0 to 2)

// the packed operations, lane by lane as the game's instructions do them (a is the destination operand)
X86Xmm Load(uint32_t va) { return kernel::G<X86Xmm>(va); }
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
// shufps v, v, 0xc9: {y, z, x, w}
X86Xmm Yzx(const X86Xmm& a) { return X86Xmm{.f = {a.f[1], a.f[2], a.f[0], a.f[3]}}; }

// the three lane sum of a product, as the game adds them: (x + y) + z
float Sum3(const X86Xmm& m) {
    const float xy = m.f[0] + m.f[1];
    return xy + m.f[2];
}

// which side of an edge a point lies on, along the plane's normal: the game's edge * yzx(d) - yzx(edge) * d (d the
// point minus the edge's end), turned to {y, z, x}, times the plane, summed over x, y, z
float EdgeSide(const X86Xmm& edge, const X86Xmm& to_point, const X86Xmm& plane) {
    const X86Xmm r = Sub(Mul(edge, Yzx(to_point)), Mul(Yzx(edge), to_point));
    return Sum3(Mul(Yzx(r), plane));
}

// CM_BoxTreeStack_Next with the registers it reads (eax, ebx and ebp: the upper halves of its results) and edx as the
// game sets it, leaving eax, ecx and edx as it does; its return address is the game's
uint32_t NextTriangle(uint32_t ret, uint32_t mesh, uint32_t mins, uint32_t maxs, uint32_t eax, uint32_t edx,
                      uint32_t ebx, uint32_t ebp) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp -= 4;
    kernel::W32(c.esp, maxs);
    c.esp -= 4;
    kernel::W32(c.esp, mins);
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = eax, c.ecx = mesh, c.edx = edx, c.ebx = ebx, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, kBoxTreeStackNext);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

}  // namespace

// CM_TriMesh_TraceSegment (thiscall, no caller in the game): out (+0 the point, +0x10 the plane) starts as the end;
// each triangle from the box-tree walk of mins..maxs whose plane the segment from the start to out's point crosses
// (start and point distances da, db of opposite sign) nearer than *fraction (*fraction * (da - db) > da), whose
// vertex box meets mins..maxs, with the crossing point inside its three edges, sets *fraction = da / (da - db), out's
// point and plane. Returns 1 in al on a hit (eax's upper bytes as the walk leaves them); ecx and edx as the walk leaves
// them. ebp is the game's frame pointer (the walk keeps the upper half of its ebp).
uint32_t CM_TriMesh_TraceSegment(uint32_t mesh, uint32_t start, uint32_t end, uint32_t mins, uint32_t maxs,
                                 uint32_t fraction, uint32_t out, uint32_t ebx, uint32_t ebp) {
    const X86Xmm delta = Sub(Load(end), Load(start));
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, k * 4) = at<uint32_t>(end, k * 4);
    title_global<uint16_t>(0x0090A620) = 0;
    const uint16_t count = at<uint16_t>(mesh, 0x40);
    title_global<uint16_t>(0x0090A020) = 0;
    title_global<uint16_t>(0x0090A024) = 0;
    title_global<uint16_t>(0x0090A022) = count;
    title_global<uint16_t>(0x0090A620) = 3;
    ebx &= 0xFFFFFF00u;
    uint32_t eax = NextTriangle(0x000AE582, mesh, mins, maxs, (at<uint32_t>(end, 0x0C) & 0xFFFF0000u) | count, mins,
                                ebx, ebp);
    if (uint16_t(eax) == 0xFFFF) return eax & 0xFFFFFF00u;
    uint8_t hit = 0;
    const float bound = g(kSignBound);
    while (true) {
        const uint32_t tri = uint16_t(eax);
        const X86Xmm plane = Load(at<uint32_t>(mesh, 0x44) + tri * 16);
        ebx = plane.u[2];
        do {
            // the segment runs against the plane's normal
            if (bound <= Sum3(Mul(delta, plane))) break;
            const float da = Sum3(Mul(plane, Load(start))) + plane.f[3];
            const float db = Sum3(Mul(plane, Load(out))) + plane.f[3];
            if (bound <= db * da) break;
            const float denom = da - db;
            if (!(at<float>(fraction, 0) * denom > da)) break;
            // the triangle's vertex box against the trace bounds
            const uint32_t packed = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
            const uint32_t verts = at<uint32_t>(mesh, 0x34);
            const X86Xmm v0 = Load(verts + (packed & 0x3F) * 16);
            const X86Xmm v1 = Load(verts + ((packed >> 6) & 0x3F) * 16);
            const X86Xmm v2 = Load(verts + ((packed >> 12) & 0x3F) * 16);
            ebx = v1.u[2];
            const X86Xmm lo_mins = Load(mins), hi_maxs = Load(maxs);
            uint32_t mask = 0;
            for (uint32_t k = 0; k < 3; k++) {
                const float hi = sse_max(sse_max(v0.f[k], v1.f[k]), v2.f[k]);
                const float lo = sse_min(sse_min(v0.f[k], v1.f[k]), v2.f[k]);
                const float above = lo_mins.f[k] - hi;
                const float below = lo - hi_maxs.f[k];
                if (sse_max(below, above) < at<float>(kEpsilon, k * 4)) mask |= 1u << k;
            }
            if (mask != 7) break;
            // the crossing point, inside the three edges
            const float t = da / denom;
            X86Xmm point;
            for (uint32_t k = 0; k < 4; k++) {
                const float step = t * delta.f[k];
                point.f[k] = at<float>(start, k * 4) + step;
            }
            const float side01 = EdgeSide(Sub(v0, v1), Sub(point, v1), plane);
            const float side12 = EdgeSide(Sub(v1, v2), Sub(point, v2), plane);
            const float side20 = EdgeSide(Sub(v2, v0), Sub(point, v0), plane);
            if (side20 < at<float>(kEpsilon, 0) || side12 < at<float>(kEpsilon, 4) || side01 < at<float>(kEpsilon, 8))
                break;
            at<uint32_t>(fraction, 0) = std::bit_cast<uint32_t>(t);
            for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, 0x10 + k * 4) = plane.u[k];
            for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, k * 4) = point.u[k];
            hit = 1;
        } while (false);
        eax = NextTriangle(0x000AE94B, mesh, mins, maxs, mins, maxs, ebx, ebp);
        if (uint16_t(eax) == 0xFFFF) return (eax & 0xFFFFFF00u) | hit;
    }
}

}  // namespace decomp

// the mesh in ecx (thiscall); start, end, mins, maxs, an unused word, the fraction and out on the stack (the
// function pops them); the hit in al; ecx and edx as its box tree walk leaves them
DECOMP_FUNC(000AE500) {
    const uint32_t eax = decomp::CM_TriMesh_TraceSegment(
        ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
        decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), ctx.ebx, ctx.esp - 4);
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
    ctx.esp += 0x1C;
}

