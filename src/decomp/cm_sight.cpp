// The capsule (or box) sight trace's walk through the world's quad trees (CM_SightTraceThroughWorldTrees): any hit
// ends it. Per tree whose bounds meet the trace's, the cells the trace crosses (CM_QuadTreeTraceLeafs_r); per cell
// first its brushes (box or capsule through brush), then, with the trace lowered to its lower sphere, its meshes'
// triangles (the sphere against each triangle). Packed SSE as the game's code does it, in the game's own 16-byte
// aligned frame (every slot written as the game writes it), each call made from the game's esp with its return
// address and registers, the xmm registers as the game has them at each call and exit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The trace work (edi): +0 start, +0x10 end, +0x50 the box's extent used as the sphere radius for a box trace, +0xf8
// the content mask, +0x120 the fraction, +0x150 the extents around both ends, +0x160 a capsule flag, +0x164 the
// capsule's radius, +0x168 its half height. A quad tree: +0x20 its half size, +0x30 the split (objects below it are
// meshes at +0x34, 0x50 bytes each; from it on brushes at +0x3c, 0x40 bytes each), +0x40 its min, +0x50 its max. An
// object: a vtable (slot 8: its kind, 9 a brush), +8 its contents, +0xc the check count it was last seen with, +0x10
// its center, +0x20 its half size; a mesh also +0x34 its vertices, +0x3c each triangle's three vertex numbers (6 bits
// each), +0x40 its box tree, +0x44 each triangle's plane (normal, distance).
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kQuadTreeTraceLeafs_r = 0x002C6BF0;      // (tree, node, start, end, center, half size)
constexpr uint32_t kTraceBoxThroughBrush = 0x002CBCA0;      // (eax trace work; brush), a hit lowers the fraction
constexpr uint32_t kTraceCapsuleThroughBrush = 0x002CB890;  // (ecx trace work; brush)
constexpr uint32_t kBoxTreeStack_Next = 0x0001BF40;         // (ecx box tree; mins, maxs; pops them), the next triangle in ax
constexpr uint32_t kCapsuleSphereHitsTriangle = 0x002DAE30;  // (ecx corner 0, edx start; end, dir, radius, corners 1
                                                             // and 2, plane, start-solid flag), a hit in al
constexpr uint32_t kWorldTrees = 0x0095F4FC;  // +0x0c the number of quad trees, +0x10 their pointers
constexpr uint32_t kClipMap = 0x0095F6B8;     // the clip map: +0x60 the check count
constexpr uint32_t kCellCount = 0x00960030;   // the cells CM_QuadTreeTraceLeafs_r listed
constexpr uint32_t kCells = 0x00960034;       // and where (0x30 bytes each: the leaf first)
constexpr uint32_t kCellBuffer = 0x009638C0;
constexpr uint32_t kBoxBounds = 0x0082E3C0;   // the box overlap tests' bounds (lanes 0 to 2)
constexpr uint32_t kMinReach = 0x0082E6A0;    // lane 0: how far an object's box may start past the trace's in x
constexpr uint32_t kOne = 0x0083EB20;         // 1
constexpr uint32_t kRadiusPad = 0x0083EB4C;   // added to the radius for the meshes
constexpr uint32_t kBoxTreeWalk = 0x0090A020;  // the box tree walk's stack (words): its root at +2
constexpr uint32_t kBoxTreeDepth = 0x0090A620;

X86Xmm Load(uint32_t va) { return kernel::G<X86Xmm>(va); }
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] / b.f[i];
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
// cmpps a, b, 1: all ones in each lane where a < b
X86Xmm Less(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = sse_cmp(a.f[i], b.f[i], 1);
    return r;
}
// movmskps
uint32_t Signs(const X86Xmm& a) { return a.u[0] >> 31 | (a.u[1] >> 31) << 1 | (a.u[2] >> 31) << 2 | (a.u[3] >> 31) << 3; }
// shufps of one register with itself picking one lane: that lane in all four
X86Xmm Lane(const X86Xmm& a, int i) { return X86Xmm{.u = {a.u[i], a.u[i], a.u[i], a.u[i]}}; }
// a movss load: the float in lane 0, the others 0
X86Xmm Scalar(uint32_t bits) { return X86Xmm{.u = {bits, 0, 0, 0}}; }
// lane 0 replaced by the three lane sum, as the game adds them: (x + y) + z
X86Xmm Dot(const X86Xmm& m) {
    X86Xmm r = m;
    const float xy = m.f[0] + m.f[1];
    r.f[0] = xy + m.f[2];
    return r;
}

// the registers a call into the game's code gets and leaves (eax, ecx and edx as the callee leaves them)
struct Regs {
    uint32_t eax, ecx, edx, ebx, esi, edi;
};

// a call made from the game's frame: the arguments pushed below `esp`, then the game's return address `ret`, with the
// registers the game has there (xmm registers as they are); ebx, esi, edi, ebp and esp put back after it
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

// the i-th object of a leaf of a tree: a mesh below the tree's split, a brush from it on; `base` its array
uint32_t LeafObject(uint32_t tree, uint32_t leaf, uint32_t i, uint32_t& base) {
    const uint32_t index = at<uint16_t>(at<uint32_t>(leaf, 4), i * 2);
    const int32_t split = at<int32_t>(tree, 0x30);
    if (int32_t(index) < split) {
        base = at<uint32_t>(tree, 0x34);
        return index * 80 + base;
    }
    base = at<uint32_t>(tree, 0x3C);
    return ((index - uint32_t(split)) << 6) + base;
}

}  // namespace

// CM_SightTraceThroughWorldTrees (trace work in edi): whether anything in the world blocks the trace; the answer in
// al. The trace's box: min(start, end) - extents (+0x150) to max(start, end) + extents. Each tree whose box overlaps it
// (max(tree min - box max, box min - tree max) below 0x0082e3c0 in x, y and z) lists its cells (CM_QuadTreeTraceLeafs_r
// into 0x009638c0, from copies of start and end). In each cell:
// - each brush (the object's kind 9) not yet marked with the clip map's check count and in the content mask is marked;
//   one whose box (center +- half size) misses the trace's box ends the cell's brushes unless 0x0082e6a0 <= (box max -
//   center + half size).x; one that meets it is traced (CM_TraceCapsuleThroughBrush with the capsule flag +0x160, else
//   CM_TraceBoxThroughBrush), and a fraction then below 1 answers 1.
// - then the start's and end's z lowered by the half height (+0x168) less the radius (+0x164 for a capsule, else
//   +0x50), the radius R grown by 0x0083eb4c, the trace's box rebuilt with R and its unit direction taken; each mesh
//   (other kinds) not yet marked and in the mask is marked, one whose box misses ends the cell's meshes as above, one
//   that meets it has its triangles in the box walked (CM_BoxTreeStack_Next from its box tree +0x40): a triangle whose
//   plane has both ends beyond R (R - distance below each end's dot with the normal) or whose corners' box misses the
//   trace's box is passed, the others go to CM_CapsuleSphereHitsTriangle, a hit answering 1 (z put back first).
//   The z put back after the cell.
// Else 0. eax, ecx, edx and xmm0 to xmm4 as the game's code leaves them on each exit.
void CM_SightTraceThroughWorldTrees(uint32_t tw, uint32_t ebp) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // the game's frame: ebp aligned down to 16, 0x1f8 bytes of locals, then ebx and esi pushed
    const uint32_t f = (ebp & 0xFFFFFFF0u) - 0x200u;
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(f + 4, ctx.ebx);
    kernel::W32(f, ctx.esi);
    auto slot = [f](uint32_t off) -> uint32_t& { return at<uint32_t>(f, off); };
    auto vec = [f](uint32_t off) -> X86Xmm& { return kernel::G<X86Xmm>(f + off); };
    const uint32_t start = f + 0xB0, end = f + 0xA0;  // copies of the work's start and end, for the cell walk
    // the trace's box at +0x1a0 (min) and +0x1b0 (max), the lowered sphere's box at +0x110 and +0xf0
    const uint32_t lo2 = f + 0x110, hi2 = f + 0xF0;
    const uint32_t start2 = f + 0x80;  // the lowered start (the lowered end at +0x50)
    const uint32_t dir = f + 0x1F0;                     // the lowered trace's unit direction
    const uint32_t v0 = f + 0x40, v1 = f + 0x90, v2 = f + 0xD0, plane = f + 0xC0;  // a triangle's corners and plane

    const X86Xmm ext = Load(tw + 0x150);
    vec(0xB0) = Load(tw);
    vec(0xA0) = Load(tw + 0x10);
    slot(0x2C) = title_global<uint32_t>(kClipMap);
    vec(0x40) = ext;
    uint32_t header = title_global<uint32_t>(kWorldTrees);
    const X86Xmm s = vec(0xB0), e = vec(0xA0);
    vec(0x1A0) = Sub(Min(s, e), ext);
    const int32_t first_count = at<int32_t>(header, 0x0C);
    x[0] = vec(0x40);
    x[1] = Add(Max(s, e), x[0]);
    vec(0x1B0) = x[1];
    x[2] = e, x[3] = ext;
    slot(0x38) = 0;
    if (first_count <= 0) {
        ctx.eax = uint32_t(first_count) & 0xFFFFFF00u;
        ctx.ecx = at<uint32_t>(tw, 0x15C), ctx.edx = at<uint32_t>(tw, 0x154);
        return;
    }

    slot(0x20) = 0x10;
    for (;;) {
        const uint32_t tree = at<uint32_t>(header, slot(0x20));
        x[1] = Sub(vec(0x1A0), Load(tree + 0x50));
        x[0] = Less(Max(Sub(Load(tree + 0x40), vec(0x1B0)), x[1]), Load(kBoxBounds));
        slot(0x6C) = tree;
        if ((Signs(x[0]) & 7) == 7) {
            title_global<uint32_t>(kCellCount) = 0;
            title_global<uint32_t>(kCells) = kCellBuffer;
            Regs r{end, start, tree + 0x10, tree, header, tw};
            GameCall(f, 0x002E18A3, kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, at<uint32_t>(tree, 0x20)},
                     r, ebp);
            slot(0x24) = 0;
            if (title_global<uint32_t>(kCellCount) != 0) {
                slot(0x18) = 0;
                do {
                    const uint32_t leaf = at<uint32_t>(title_global<uint32_t>(kCells), slot(0x18));
                    const int32_t n = at<int32_t>(leaf, 0);
                    slot(0x3C) = leaf;
                    slot(0x14) = uint32_t(n);
                    slot(0x10) = 0;

                    // the cell's brushes
                    for (int32_t i = 0; i < n; i = int32_t(slot(0x10))) {
                        uint32_t objects;
                        const uint32_t object = LeafObject(tree, slot(0x3C), uint32_t(i), objects);
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{objects, object, vtable, tree, object, tw};
                        const uint32_t kind = GameCall(f, 0x002E1915, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x2C), 0x60);
                        if (kind == 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) {
                            x[0] = vec(0x1A0);
                            at<uint32_t>(object, 0x0C) = check;
                            const X86Xmm oc = Load(object + 0x10);
                            vec(0x140) = oc;
                            const X86Xmm oh = Load(object + 0x20);
                            vec(0x180) = oh;
                            x[1] = oc;
                            x[3] = Sub(x[0], oc);
                            x[0] = vec(0x1B0);
                            x[2] = oh;
                            x[4] = Less(Max(Sub(oc, x[0]), x[3]), oh);
                            if ((Signs(x[4]) & 7) != 7) {
                                // the box misses: the cell's brushes end unless the box's min x is within reach
                                vec(0x100) = Load(object + 0x20);
                                x[0] = Add(Sub(x[0], oc), vec(0x100));
                                vec(0x70) = x[0];
                                x[1] = Load(kMinReach);
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                            } else {
                                const uint32_t capsule = at<uint32_t>(tw, 0x160);
                                r = Regs{capsule ? capsule : tw, capsule ? tw : 7u, at<uint32_t>(object, 0x2C), tree,
                                         object, tw};
                                if (capsule)
                                    GameCall(f, 0x002E1A4D, kTraceCapsuleThroughBrush, {object}, r, ebp);
                                else
                                    GameCall(f, 0x002E1A44, kTraceBoxThroughBrush, {object}, r, ebp);
                                x[0] = Scalar(title_global<uint32_t>(kOne));
                                if (x[0].f[0] > at<float>(tw, 0x120)) {
                                    ctx.eax = (r.eax & 0xFFFFFF00u) | 1, ctx.ecx = r.ecx, ctx.edx = r.edx;
                                    return;
                                }
                            }
                        }
                        slot(0x10) = uint32_t(i + 1);
                    }

                    // the lowered sphere: z down by the half height less the radius
                    const uint32_t radius = at<uint32_t>(tw, 0x160) ? at<uint32_t>(tw, 0x164) : at<uint32_t>(tw, 0x50);
                    x[1] = Scalar(radius);
                    slot(0x30) = at<uint32_t>(tw, 8);
                    slot(0x28) = at<uint32_t>(tw, 0x18);
                    x[0] = Scalar(at<uint32_t>(tw, 0x168));
                    x[0].f[0] = x[0].f[0] - x[1].f[0];
                    x[2] = Scalar(at<uint32_t>(tw, 8));
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    at<float>(tw, 8) = x[2].f[0];
                    x[2] = Scalar(at<uint32_t>(tw, 0x18));
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    x[1].f[0] = x[1].f[0] + g(kRadiusPad);
                    at<float>(tw, 0x18) = x[2].f[0];
                    vec(0x80) = Load(tw);
                    const X86Xmm s2 = vec(0x80);
                    x[0] = x[1];
                    const X86Xmm rr = Lane(x[0], 0);
                    vec(0x150) = rr;
                    slot(0x34) = x[0].u[0];
                    vec(0x50) = Load(tw + 0x10);
                    const X86Xmm e2 = vec(0x50);
                    vec(0x110) = Sub(Min(s2, e2), rr);
                    vec(0xF0) = Add(Max(s2, e2), rr);
                    const X86Xmm d = Sub(e2, s2);
                    x[0] = Dot(Mul(d, d));
                    x[2] = Lane(Mul(d, d), 2);
                    x[3] = Lane(Mul(d, d), 1);
                    vec(0x1E0) = x[0];
                    const float len = float(X87(std::sqrt(double(at<float>(f, 0x1E0)))));
                    at<float>(f, 0x10) = len;
                    x[0] = Lane(Scalar(Bits(len)), 0);
                    x[2] = x[0];
                    x[1] = Div(d, x[2]);
                    vec(0x1F0) = x[1];
                    slot(0x10) = 0;

                    // the cell's meshes, triangle by triangle
                    for (int32_t i = 0; i < int32_t(slot(0x14)); i = int32_t(slot(0x10))) {
                        uint32_t objects;
                        const uint32_t object = LeafObject(tree, slot(0x3C), uint32_t(i), objects);
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{objects, object, vtable, tree, object, tw};
                        const uint32_t kind = GameCall(f, 0x002E1C17, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x2C), 0x60);
                        if (kind != 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) {
                            x[0] = vec(0x110);
                            at<uint32_t>(object, 0x0C) = check;
                            const X86Xmm oc = Load(object + 0x10);
                            vec(0x170) = oc;
                            const X86Xmm oh = Load(object + 0x20);
                            vec(0x120) = oh;
                            x[1] = oc;
                            x[3] = Sub(x[0], oc);
                            x[0] = vec(0xF0);
                            x[2] = oh;
                            x[4] = Less(Max(Sub(oc, x[0]), x[3]), oh);
                            if ((Signs(x[4]) & 7) != 7) {
                                vec(0x190) = Load(object + 0x20);
                                x[0] = Add(Sub(x[0], oc), vec(0x190));
                                vec(0x70) = x[0];
                                x[1] = Load(kMinReach);
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                            } else {
                                // the mesh's triangles in the sphere's box, from its box tree's root
                                title_global<uint16_t>(kBoxTreeWalk + 2) = at<uint16_t>(object, 0x40);
                                title_global<uint16_t>(kBoxTreeWalk) = 0;
                                title_global<uint16_t>(kBoxTreeWalk + 4) = 0;
                                title_global<uint16_t>(kBoxTreeDepth) = 3;
                                r = Regs{lo2, object, hi2, tree, object, tw};
                                GameCall(f, 0x002E1D75, kBoxTreeStack_Next, {lo2, hi2}, r, ebp);
                                if ((r.eax & 0xFFFF) != 0xFFFF) {
                                    x[1] = Lane(Scalar(slot(0x34)), 0);
                                    vec(0x70) = x[1];
                                    for (;;) {
                                        const uint32_t tri = r.eax & 0xFFFF;
                                        const uint32_t rec = at<uint32_t>(object, 0x44) + tri * 16;
                                        vec(0xC0) = Load(rec);
                                        vec(0xE0) = Load(rec);
                                        uint32_t ebx = at<uint32_t>(rec, 8), edx;
                                        x[1] = Sub(x[1], Lane(vec(0xC0), 3));
                                        // the distances of the lowered end and start along the normal
                                        x[2] = vec(0xE0);
                                        x[0] = Mul(x[2], vec(0x50));
                                        x[2] = Mul(x[2], vec(0x80));
                                        x[4] = Lane(x[0], 1);
                                        x[0] = Dot(x[0]);
                                        vec(0x1C0) = x[0];
                                        x[3] = Lane(x[2], 1);
                                        x[0] = Dot(x[2]);
                                        x[2] = Lane(x[2], 2);
                                        vec(0x1D0) = x[0];
                                        slot(0x16C) = 0;
                                        slot(0x168) = 0;
                                        slot(0x164) = vec(0x1C0).u[0];
                                        slot(0x160) = vec(0x1D0).u[0];
                                        x[0] = vec(0x160);
                                        x[1] = Less(Lane(x[1], 0), x[0]);
                                        edx = Signs(x[1]) & 3;
                                        if (edx != 3) {
                                            // the triangle's corners' box against the sphere's
                                            const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), tri * 4);
                                            const uint32_t verts = at<uint32_t>(object, 0x34);
                                            vec(0x40) = Load(verts + (packed & 0x3F) * 16);
                                            vec(0x90) = Load(verts + ((packed >> 6) & 0x3F) * 16);
                                            ebx = at<uint32_t>(v1, 8);
                                            vec(0xD0) = Load(verts + ((packed >> 12) & 0x3F) * 16);
                                            edx = at<uint32_t>(v2, 0x0C);
                                            const X86Xmm a = vec(0x40), b = vec(0x90), c = vec(0xD0);
                                            x[4] = c;
                                            x[3] = Max(a, Max(b, c));
                                            x[0] = Load(kBoxBounds);
                                            x[1] = Sub(vec(0x110), x[3]);
                                            x[2] = Less(Max(Sub(Min(a, Min(b, c)), vec(0xF0)), x[1]), x[0]);
                                            if ((Signs(x[2]) & 7) == 7) {
                                                vec(0x130) = vec(0x50);
                                                r = Regs{slot(0x34), v0, start2, ebx, object, tw};
                                                GameCall(f, 0x002E200B, kCapsuleSphereHitsTriangle,
                                                         {f + 0x130, dir, slot(0x34), v1, v2, plane, f + 0x1F}, r, ebp);
                                                if (r.eax & 0xFF) {
                                                    at<uint32_t>(tw, 8) = slot(0x30);
                                                    x[0] = Scalar(slot(0x28));
                                                    at<uint32_t>(tw, 0x18) = x[0].u[0];
                                                    ctx.eax = (r.eax & 0xFFFFFF00u) | 1, ctx.ecx = r.ecx, ctx.edx = r.edx;
                                                    return;
                                                }
                                                edx = r.edx;
                                            }
                                        }
                                        r = Regs{hi2, object, edx, ebx, object, tw};
                                        GameCall(f, 0x002E202D, kBoxTreeStack_Next, {lo2, hi2}, r, ebp);
                                        if ((r.eax & 0xFFFF) == 0xFFFF) break;
                                        x[1] = vec(0x70);
                                    }
                                }
                            }
                        }
                        slot(0x10) = uint32_t(i + 1);
                    }

                    // the z put back
                    x[0] = Scalar(slot(0x30));
                    at<uint32_t>(tw, 8) = x[0].u[0];
                    x[0] = Scalar(slot(0x28));
                    at<uint32_t>(tw, 0x18) = x[0].u[0];
                    slot(0x24) = slot(0x24) + 1;
                    slot(0x18) = slot(0x18) + 0x30;
                } while (slot(0x24) < title_global<uint32_t>(kCellCount));
                header = title_global<uint32_t>(kWorldTrees);
            }
        }
        const uint32_t t = slot(0x38) + 1, next = slot(0x20) + 4;
        const int32_t count = at<int32_t>(header, 0x0C);
        slot(0x38) = t;
        slot(0x20) = next;
        if (!(int32_t(t) < count)) {
            ctx.eax = t & 0xFFFFFF00u, ctx.ecx = uint32_t(count), ctx.edx = next;
            return;
        }
    }
}

}  // namespace decomp

// the trace work in edi; the answer in al; eax, ecx, edx and xmm0 to xmm4 as the game's code leaves them, ebx, esi,
// edi and ebp kept
DECOMP_FUNC(002E1740) {
    const uint32_t entry = ctx.esp;
    const uint32_t saved[3] = {ctx.ebx, ctx.esi, ctx.ebp};
    decomp::CM_SightTraceThroughWorldTrees(ctx.edi, ctx.esp - 4);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.ebp = saved[2], ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}
