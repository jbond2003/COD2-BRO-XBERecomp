// A segment against the candidate brushes and mesh triangles a trace gathered (CM_TraceSegmentThroughCandidates):
// the brushes first (CM_ClipSegmentToBrush), then each candidate triangle's plane, crossing point and edges, the
// nearest hit setting the fraction, the surface flags and contents. Packed SSE as the game's code does it, lane by lane.
// Also the ray's walk through the world's quad trees for the nearest hit (CM_TraceRayThroughWorldTrees): per tree the
// cells the ray crosses, per cell its brushes and meshes, the nearest hit shrinking the box searched.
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

constexpr uint32_t kSegmentOverlapsBox = 0x002C0D80;    // (eax start, edx end, ecx box min; box max), al
constexpr uint32_t kQuadTreeTraceLeafs_r = 0x002C6BF0;  // (tree, node, start, end, center, half size)
constexpr uint32_t kTraceBoxThroughBrush = 0x002CBCA0;  // (eax trace work; brush), a hit in al
constexpr uint32_t kWorldTrees = 0x0095F4FC;  // +0x0c the number of quad trees, +0x10 their pointers
constexpr uint32_t kClipMap = 0x0095F6B8;     // the clip map: +0x60 the check count
constexpr uint32_t kCellCount = 0x00960030;   // the cells CM_QuadTreeTraceLeafs_r listed
constexpr uint32_t kCells = 0x00960034;       // and where (0x30 bytes each: leaf, +0x10 center, +0x20 half size)
constexpr uint32_t kCellBuffer = 0x009638C0;
constexpr uint32_t kBoxBounds = 0x0082E3C0;   // the box overlap tests' bounds (lanes 0 to 2)
constexpr uint32_t kCellBounds = 0x0082E680;  // the hit-inside-the-cell test's bounds (lanes 0 and 1)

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

X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
// minps / maxps: the second operand when the compare fails (a NaN in either)
X86Xmm Min(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
X86Xmm Max(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
X86Xmm Splat(float f) { return X86Xmm{.f = {f, f, f, f}}; }
// cmpps a, [va], 1 then movmskps: bit i set where a.f[i] < the constant's lane i
uint32_t LessMask(const X86Xmm& a, uint32_t va) {
    const X86Xmm c = Load(va);
    uint32_t m = 0;
    for (int i = 0; i < 4; i++) m |= uint32_t(a.f[i] < c.f[i]) << i;
    return m;
}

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

// the registers a call into the game's code gets and leaves (eax, ecx and edx as the callee leaves them)
struct Regs {
    uint32_t eax, ecx, edx, ebx, esi, edi;
};

// a call made from the game's frame: the arguments pushed below `esp`, then the game's return address `ret`, with the
// registers the game has there; ebx, esi, edi, ebp and esp put back after it
uint32_t GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args, Regs& r,
                  uint32_t ebp) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = r.eax, c.ecx = r.ecx, c.edx = r.edx, c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    r.eax = c.eax, r.ecx = c.ecx, r.edx = c.edx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return r.eax;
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

// CM_TraceRayThroughWorldTrees (cdecl): a ray through the world's quad trees for the nearest hit. Returns 0 (al) for
// a ray shorter than 0x0083eb4c (squared). *out (32 bytes: point, normal) starts as the end, and the search box as
// the ray's bounds. Each tree whose bounds meet the box and the segment (CM_SegmentOverlapsBox) lists its cells
// (CM_QuadTreeTraceLeafs_r into 0x009638c0); in each cell, each object not yet marked with the clip map's check count
// and in the trace's content mask (+0xf8) is marked; an object box outside the search box ends the cell unless
// 0x0082e6a0 <= (search max - object min).x, one the segment misses is passed. Objects from the tree's split (+0x30)
// on are brushes (+0x3c, 0x40 bytes): CM_TraceBoxThroughBrush, its point start + (end - start) * fraction (+0x120)
// nearer than the best so far taking *out (point, the trace's plane +0x110), the flags and the search box, a hit
// counted unless the normal equals 0x0082e110 in x, y and z; a fraction then exactly 0 returns 1. Those below the
// split are meshes (+0x34, 0x50 bytes) traced by their vtable's slot 5 (thiscall), a nearer hit taking *out whole.
// After a cell, with a hit, a hit inside the cell's x and y ends the tree. Returns the hit flag in al; eax, ecx and
// edx as the game's code leaves them.
void CM_TraceRayThroughWorldTrees(uint32_t tw, uint32_t start, uint32_t end, uint32_t out, uint32_t surface_flags,
                                  uint32_t contents, uint32_t ebp, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    X86Context& c = *t_ctx;
    // the game's esp past its pushes of ebx, esi and edi (ebp aligned down to 16, less 0x124 and 0xc)
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0x130u;
    kernel::W32(ebp, c.ebp);
    kernel::W32(frame + 8, c.ebx);
    kernel::W32(frame + 4, c.esi);
    kernel::W32(frame, c.edi);
    const uint32_t box_max = frame + 0xD0, box_min = frame + 0x100;  // an object's box, for CM_SegmentOverlapsBox
    const uint32_t mesh_hit = frame + 0x110, mesh_unused = frame + 0x40;  // a mesh trace's out (32 bytes) and flag

    const X86Xmm d = Sub(Load(end), Load(start));
    float best = Sum3(Mul(d, d));
    if (g(0x0083EB4C) > best) {
        eax &= 0xFFFFFF00u;
        return;
    }
    for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(out, k) = at<uint32_t>(end, k);
    uint32_t header = title_global<uint32_t>(kWorldTrees);
    int32_t tree_count = at<int32_t>(header, 0x0C);
    const uint32_t cm = title_global<uint32_t>(kClipMap);
    X86Xmm lo = Min(Load(start), Load(end)), hi = Max(Load(start), Load(end));
    uint8_t hit = 0;
    if (tree_count <= 0) {
        eax = (uint32_t(tree_count) & 0xFFFFFF00u) | hit;
        ecx = cm, edx = header;
        return;
    }
    int32_t t = 0;
    for (uint32_t slot = 0x10;; slot += 4) {
        const uint32_t tree = at<uint32_t>(title_global<uint32_t>(kWorldTrees), slot);
        Regs r{start, tree + 0x40, end, start, end, tree};
        if ((LessMask(Max(Sub(Load(tree + 0x40), hi), Sub(lo, Load(tree + 0x50))), kBoxBounds) & 7) == 7 &&
            (GameCall(frame, 0x002D3910, kSegmentOverlapsBox, {tree + 0x50}, r, ebp) & 0xFF)) {
            title_global<uint32_t>(kCellCount) = 0;
            title_global<uint32_t>(kCells) = kCellBuffer;
            const uint32_t half_size = at<uint32_t>(tree, 0x20);
            r = Regs{half_size, tree + 0x10, r.edx, start, end, tree};
            GameCall(frame, 0x002D3941, kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, half_size}, r, ebp);
            for (uint32_t j = 0, cell = 0; j < title_global<uint32_t>(kCellCount); j++, cell += 0x30) {
                const uint32_t rec = title_global<uint32_t>(kCells) + cell;
                const float half = at<float>(rec, 0x20);
                const uint32_t center = rec + 0x10;
                const uint32_t leaf = at<uint32_t>(rec, 0);
                const int32_t n = at<int32_t>(leaf, 0);
                for (int32_t i = 0; i < n; i++) {
                    const uint32_t index = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(i) * 2);
                    const uint32_t object = int32_t(index) < at<int32_t>(tree, 0x30)
                                                ? index * 80 + at<uint32_t>(tree, 0x34)
                                                : ((index - at<uint32_t>(tree, 0x30)) << 6) + at<uint32_t>(tree, 0x3C);
                    const uint32_t check = at<uint32_t>(cm, 0x60);
                    if (at<uint32_t>(object, 0x0C) == check) continue;
                    if (!(at<uint32_t>(object, 8) & at<uint32_t>(tw, 0xF8))) continue;
                    const X86Xmm oc = Load(object + 0x10), oh = Load(object + 0x20);
                    at<uint32_t>(object, 0x0C) = check;
                    const X86Xmm omin = Sub(oc, oh), omax = Add(oc, oh);
                    kernel::G<X86Xmm>(box_max) = omax;
                    kernel::G<X86Xmm>(box_min) = omin;
                    if ((LessMask(Max(Sub(omin, hi), Sub(lo, omax)), kBoxBounds) & 7) != 7) {
                        // outside the search box: the cell ends unless the box's min x is within reach
                        const X86Xmm reach = Sub(hi, omin);
                        if (!(g(0x0082E6A0) <= reach.f[0])) break;
                        continue;
                    }
                    r = Regs{start, box_min, end, object, index, tree};
                    if (!(GameCall(frame, 0x002D3AE4, kSegmentOverlapsBox, {box_max}, r, ebp) & 0xFF)) continue;
                    const uint32_t split = at<uint32_t>(tree, 0x30);
                    if (index >= split) {
                        // a brush
                        const uint32_t brushes = at<uint32_t>(tree, 0x3C);
                        const uint32_t brush = ((index - split) << 6) + brushes;
                        r = Regs{tw, brushes, r.edx, object, tw, tree};
                        if (GameCall(frame, 0x002D3B0F, kTraceBoxThroughBrush, {brush}, r, ebp) & 0xFF) {
                            const X86Xmm ts = Load(tw), te = Load(tw + 0x10);
                            const X86Xmm step = Mul(Sub(te, ts), Splat(at<float>(tw, 0x120)));
                            r.ecx = tw, r.edx = at<uint32_t>(tw, 8), r.eax = at<uint32_t>(tw, 0x0C);
                            const X86Xmm p = Add(ts, step);
                            const X86Xmm back = Sub(ts, p);
                            const float dist = Sum3(Mul(back, back));
                            if (best > dist) {
                                for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(out, k) = p.u[k / 4];
                                for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(out, 0x10 + k) = at<uint32_t>(tw, 0x110 + k);
                                const X86Xmm o = Load(out);
                                const uint32_t flags = at<uint32_t>(object, 4);
                                best = dist;
                                const X86Xmm s = Load(start);
                                at<uint32_t>(surface_flags, 0) = flags;
                                r.ecx = at<uint32_t>(object, 8);
                                r.edx = contents;
                                lo = Min(s, o), hi = Max(s, o);
                                at<uint32_t>(contents, 0) = r.ecx;
                                const X86Xmm normal = Load(out + 0x10), zero = Load(0x0082E110);
                                r.eax = 0;
                                for (int k = 0; k < 4; k++) r.eax |= uint32_t(normal.f[k] == zero.f[k]) << k;
                                r.eax &= 7;
                                if (r.eax != 7) hit = 1;
                            }
                        }
                        // an exact 0 fraction ends the trace (eax's ah from lahf after the equal compare: 0x42)
                        if (at<float>(tw, 0x120) == g(0x0083EAFC)) {
                            eax = (r.eax & 0xFFFF0000u) | 0x4201u;
                            ecx = r.ecx, edx = r.edx;
                            return;
                        }
                        continue;
                    }
                    // a mesh, through its vtable's slot 5 (thiscall)
                    const uint32_t mesh = index * 80 + at<uint32_t>(tree, 0x34);
                    at<uint32_t>(mesh_unused, 0) = 0;
                    const uint32_t vtable = at<uint32_t>(mesh, 0);
                    r = Regs{end, mesh, vtable, object, start, tree};
                    if (!(GameCall(frame, 0x002D3C98, at<uint32_t>(vtable, 0x14),
                                   {start, end, mesh_hit, mesh_unused, 0}, r, ebp) &
                          0xFF))
                        continue;
                    const X86Xmm back = Sub(Load(start), Load(mesh_hit));
                    const float dist = Sum3(Mul(back, back));
                    if (!(best > dist)) continue;
                    for (uint32_t k = 0; k < 32; k += 4) at<uint32_t>(out, k) = at<uint32_t>(mesh_hit, k);
                    const X86Xmm o = Load(out);
                    const uint32_t flags = at<uint32_t>(object, 4);
                    best = dist;
                    const X86Xmm s = Load(start);
                    at<uint32_t>(surface_flags, 0) = flags;
                    at<uint32_t>(contents, 0) = at<uint32_t>(object, 8);
                    lo = Min(s, o), hi = Max(s, o);
                    hit = 1;
                }
                if (hit) {
                    // the hit inside this cell's x and y ends the tree
                    const X86Xmm cv = Load(center), hs = Splat(half);
                    const X86Xmm cell_lo = Sub(cv, hs), cell_hi = Add(cv, hs);
                    const X86Xmm o = Load(out);
                    if ((LessMask(Max(Sub(cell_lo, o), Sub(o, cell_hi)), kCellBounds) & 3) == 3) break;
                }
            }
        }
        t++;
        header = title_global<uint32_t>(kWorldTrees);
        tree_count = at<int32_t>(header, 0x0C);
        if (!(t < tree_count)) break;
    }
    eax = (uint32_t(t) & 0xFFFFFF00u) | hit;
    ecx = header, edx = uint32_t(tree_count);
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


// trace work, start, end, out (point and normal), surface flags and contents (out) on the stack; the hit in al, eax,
// ecx and edx as the game's code leaves them
DECOMP_FUNC(002D37F0) {
    uint32_t eax = ctx.eax, ecx = ctx.ecx, edx = ctx.edx;
    decomp::CM_TraceRayThroughWorldTrees(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                         decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), ctx.esp - 4,
                                         eax, ecx, edx);
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
    decomp::ReturnCdecl(ctx);
}
