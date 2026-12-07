// A segment against the candidate brushes and mesh triangles a trace gathered (CM_TraceSegmentThroughCandidates):
// the brushes first (CM_ClipSegmentToBrush), then each candidate triangle's plane, crossing point and edges, the
// nearest hit setting the fraction, the surface flags and contents. Packed SSE as the game's code does it, lane by lane.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The brush candidates: +0x800 an array of brush pointers, +0x804 their count; a brush has its surface flags at +4 and
// contents at +8. The triangle candidates: +0x1000 an array of {mesh, triangle} pairs, +0x1004 their count. A mesh has
// its surface flags at +4, contents at +8, vertices at +0x34 (16 bytes each), each triangle's three vertex numbers at
// +0x3c (6 bits each in a dword) and each triangle's plane (normal, distance; 16 bytes) at +0x44.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kClipSegmentToBrush = 0x002CC0E0;  // (start, end, brush, fraction in/out), a hit in al
constexpr uint32_t kMinLength = 0x0082E6A0;   // the shortest segment, and the bound of the end's plane distance (lane 0)
constexpr uint32_t kEdgeBounds = 0x0082E680;  // the edge tests' bounds (lanes 0 to 3)
constexpr uint32_t kHitMesh = 0x0094CB9C;     // the mesh of the last triangle hit
constexpr uint32_t kHitTriangle = 0x009507E0;  // the last triangle hit, -1 for a brush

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
X86Xmm MulS(const X86Xmm& a, float s) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * s;
    return r;
}
// shufps v, v, 0xc9: {y, z, x, w}
X86Xmm Yzx(const X86Xmm& a) { return X86Xmm{.f = {a.f[1], a.f[2], a.f[0], a.f[3]}}; }

// the three lane sum, as the game adds them: (x + y) + z
float Sum3(const X86Xmm& m) {
    const float xy = m.f[0] + m.f[1];
    return xy + m.f[2];
}

// which side of an edge a point lies on, along the plane's normal: edge * yzx(d) - yzx(edge) * d (d the point minus
// the edge's end), turned to {y, z, x}, times the plane, summed over x, y, z
float EdgeSide(const X86Xmm& edge, const X86Xmm& to_point, const X86Xmm& plane) {
    const X86Xmm r = Sub(Mul(edge, Yzx(to_point)), Mul(Yzx(edge), to_point));
    return Sum3(Mul(Yzx(r), plane));
}

// CM_ClipSegmentToBrush called from the game's frame (`esp`, its return address 0x2d2beb) with the registers the
// game has there; returns eax, and ecx and edx as the callee leaves them
uint32_t ClipSegmentToBrush(uint32_t esp, uint32_t start, uint32_t end, uint32_t brush, uint32_t fraction,
                            uint32_t brushes, uint32_t i, uint32_t ebp, uint32_t& ecx, uint32_t& edx) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = esp;
    for (uint32_t v : {fraction, brush, end, start}) {
        c.esp -= 4;
        kernel::W32(c.esp, v);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0x002D2BEBu);
    c.eax = end, c.ecx = start, c.edx = brushes, c.ebx = fraction, c.esi = brush, c.edi = i, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, kClipSegmentToBrush);
    }
    ecx = c.ecx, edx = c.edx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

}  // namespace

// CM_TraceSegmentThroughCandidates (cdecl): nothing for a segment shorter than the bound (its squared length below
// 0x0082e6a0). Each candidate brush the segment clips (CM_ClipSegmentToBrush, which lowers *fraction) sets the surface
// flags and contents from the brush and the hit triangle to -1; a fraction then exactly 0x0083eafc (0) ends the trace.
// Then each candidate triangle whose plane has the start in front (above 0x0083ed50) and the end behind (at most
// 0x0082e6a0), whose crossing point is nearer the start than the segment is long and inside the three edges, and whose
// fraction ((start - crossing) . plane - 0x0083ec68) / (da - db) is below *fraction sets *fraction, the surface flags
// and contents from the mesh, the hit mesh and triangle. Returns eax, ecx and edx as the game's code leaves them.
void CM_TraceSegmentThroughCandidates(uint32_t triangles, uint32_t brushes, uint32_t start, uint32_t end,
                                      uint32_t fraction, uint32_t surface_flags, uint32_t contents, uint32_t ebp,
                                      uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    // the game's esp past its pushes of ebx, esi and edi (ebp aligned down to 16, less 0xa4 and 0xc)
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0xB0u;
    const X86Xmm sq = [&] {
        const X86Xmm d = Sub(Load(end), Load(start));
        return Mul(d, d);
    }();
    const float len2 = Sum3(sq);
    const bool long_enough = g(kMinLength) <= len2;
    edx = (uint32_t(long_enough) | (sq.u[1] >> 31) << 1 | (sq.u[2] >> 31) << 2 | (sq.u[3] >> 31) << 3) ^ 0xFFu;
    if (!long_enough) {
        eax = start, ecx = end;
        return;
    }
    ecx = end;
    const int32_t brush_count = at<int32_t>(brushes, 0x804);
    for (int32_t i = 0; i < brush_count; i++) {
        const uint32_t brush = at<uint32_t>(at<uint32_t>(brushes, 0x800), uint32_t(i) * 4);
        const uint32_t hit = ClipSegmentToBrush(frame, start, end, brush, fraction, at<uint32_t>(brushes, 0x800),
                                                uint32_t(i), ebp, ecx, edx);
        if ((hit & 0xFF) == 0) continue;
        at<uint32_t>(surface_flags, 0) = at<uint32_t>(brush, 4);
        ecx = at<uint32_t>(brush, 8);
        at<uint32_t>(contents, 0) = ecx;
        edx = contents;
        const float f = at<float>(fraction, 0), zero = g(0x0083EAFC);
        title_global<uint32_t>(kHitTriangle) = 0xFFFFFFFFu;
        if (f == zero) {
            // eax the surface flags' address, lahf after the equal compare: ah 0x42
            eax = (surface_flags & 0xFFFF00FFu) | 0x4200u;
            return;
        }
    }
    const int32_t tri_count = at<int32_t>(triangles, 0x1004);
    eax = uint32_t(tri_count);
    for (int32_t j = 0; j < tri_count; j++) {
        const uint32_t entry = at<uint32_t>(triangles, 0x1000) + uint32_t(j) * 8;
        const uint32_t tri = at<uint32_t>(entry, 4);
        const uint32_t mesh = at<uint32_t>(entry, 0);
        ecx = entry, edx = mesh;
        const X86Xmm plane = Load(at<uint32_t>(mesh, 0x44) + tri * 16);
        const X86Xmm s = Load(start);
        const X86Xmm e = Load(end);
        const X86Xmm ps = Mul(plane, s);
        const float da = Sum3(ps) + plane.f[3];
        const float db = Sum3(Mul(plane, e)) + plane.f[3];
        // the start in front of the plane, the end behind it
        if (!(da > g(0x0083ED50))) continue;
        if (!(db <= g(kMinLength))) continue;
        // the crossing point (start * db - end * da) / (db - da), nearer the start than the segment is long
        const float denom = db - da;
        const X86Xmm num = Sub(MulS(s, db), MulS(e, da));
        X86Xmm cross;
        for (int k = 0; k < 4; k++) cross.f[k] = num.f[k] / denom;
        const X86Xmm back = Sub(s, cross);
        if (!(len2 > Sum3(Mul(back, back)))) continue;
        // inside the three edges
        const uint32_t packed = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
        const uint32_t verts = at<uint32_t>(mesh, 0x34);
        const X86Xmm v0 = Load(verts + (packed & 0x3F) * 16);
        const X86Xmm v1 = Load(verts + ((packed >> 6) & 0x3F) * 16);
        const X86Xmm v2 = Load(verts + ((packed >> 12) & 0x3F) * 16);
        const float side01 = EdgeSide(Sub(v0, v1), Sub(cross, v1), plane);
        const float side12 = EdgeSide(Sub(v1, v2), Sub(cross, v2), plane);
        const float side20 = EdgeSide(Sub(v2, v0), Sub(cross, v0), plane);
        edx = uint32_t(side20 < at<float>(kEdgeBounds, 0)) | uint32_t(side12 < at<float>(kEdgeBounds, 4)) << 1 |
              uint32_t(side01 < at<float>(kEdgeBounds, 8)) << 2 | uint32_t(side01 < at<float>(kEdgeBounds, 12)) << 3;
        if (edx & 7) continue;
        // nearer than the best so far
        const float pn = Sum3(Mul(back, plane));
        const float t_num = pn - g(0x0083EC68);
        const float t_den = da - db;
        const float t = t_num / t_den;
        if (!(at<float>(fraction, 0) > t)) continue;
        at<float>(fraction, 0) = t;
        at<uint32_t>(surface_flags, 0) = at<uint32_t>(at<uint32_t>(entry, 0), 4);
        edx = contents;
        at<uint32_t>(contents, 0) = at<uint32_t>(at<uint32_t>(entry, 0), 8);
        const uint32_t hit_mesh = at<uint32_t>(entry, 0);
        ecx = at<uint32_t>(entry, 4);
        title_global<uint32_t>(kHitMesh) = hit_mesh;
        title_global<uint32_t>(kHitTriangle) = ecx;
    }
}

}  // namespace decomp

// triangle candidates, brush candidates, start, end, fraction (in and out), surface flags and contents (out) on the
// stack; eax, ecx and edx as the game's code leaves them
DECOMP_FUNC(002D2B50) {
    uint32_t eax = 0, ecx = 0, edx = 0;
    decomp::CM_TraceSegmentThroughCandidates(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                             decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                             decomp::Arg(ctx, 6), ctx.esp - 4, eax, ecx, edx);
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
    decomp::ReturnCdecl(ctx);
}

