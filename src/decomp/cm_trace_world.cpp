// The box or capsule trace's walk through the world's quad trees (CM_TraceThroughWorldTrees): the nearest hit lowers
// the fraction. Per tree whose bounds meet the trace's, the cells the trace crosses (CM_QuadTreeTraceLeafs_r); per
// cell first its brushes (box or capsule through brush, a start inside one ending the trace), then, with the trace
// lowered to its lower sphere, its meshes' triangles (the sphere against each triangle, the nearest hit setting the
// fraction, plane, surface flags and contents). Packed SSE as the game's code does it, in the game's own 16-byte
// aligned frame (every slot written as the game writes it), each call made from the game's esp with its return
// address and registers, the xmm and x87 registers as the game has them at each call and exit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The trace work (edi): +0 start, +0x10 end, +0x50 the box's extent used as the sphere radius for a box trace, +0xf8
// the content mask, +0x110 the hit plane, +0x120 the fraction, +0x124 the surface flags, +0x128 the contents, +0x13d
// start solid, +0x150 the extents around both ends, +0x160 a capsule flag, +0x164 the capsule's radius, +0x168 its
// half height. A quad tree: +0x20 its half size, +0x30 the split (objects below it are meshes at +0x34, 0x50 bytes
// each; from it on brushes at +0x3c, 0x40 bytes each), +0x40 its min, +0x50 its max. An object: a vtable (slot 8: its
// kind, 9 a brush), +4 its surface flags, +8 its contents, +0xc the check count it was last seen with, +0x10 its
// center, +0x20 its half size; a mesh also +0x34 its vertices, +0x3c each triangle's three vertex numbers (6 bits
// each), +0x40 its box tree, +0x44 each triangle's plane (normal, distance).
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kQuadTreeTraceLeafs_r = 0x002C6BF0;       // (tree, node, start, end, center, half size)
constexpr uint32_t kTraceBoxThroughBrush = 0x002CBCA0;       // (eax trace work; brush), a hit lowers the fraction
constexpr uint32_t kTraceCapsuleThroughBrush = 0x002CB890;   // (ecx trace work; brush)
constexpr uint32_t kBoxTreeStack_Next = 0x0001BF40;          // (ecx box tree; mins, maxs; pops them), the next triangle in ax
constexpr uint32_t kCapsuleSphereHitsTriangle = 0x002DAE30;  // (ecx corner 0, edx start; end (the hit put there), dir,
                                                             // radius, corners 1 and 2, plane, start-solid flag), al
constexpr uint32_t kWorldTrees = 0x0095F4FC;  // +0x0c the number of quad trees, +0x10 their pointers
constexpr uint32_t kClipMap = 0x0095F6B8;     // the clip map: +0x60 the check count
constexpr uint32_t kCellCount = 0x00960030;   // the cells CM_QuadTreeTraceLeafs_r listed
constexpr uint32_t kCells = 0x00960034;       // and where (0x30 bytes each: the leaf first)
constexpr uint32_t kCellBuffer = 0x009638C0;
constexpr uint32_t kBoxBounds = 0x0082E3C0;   // the box overlap tests' bounds (lanes 0 to 2)
constexpr uint32_t kMinReach = 0x0082E6A0;    // lane 0: how far an object's box may start past the trace's in x
constexpr uint32_t kZero = 0x0083EAFC;        // 0: a brush's fraction that ends the trace
constexpr uint32_t kZeros = 0x0082E680;       // 0 (four lanes): a square length not taken the root of
constexpr uint32_t kHalves = 0x0082E670;      // 0.5 (four lanes), the Newton step's
constexpr uint32_t kThrees = 0x0082E660;      // 3 (four lanes)
constexpr uint32_t kEpsilon = 0x0083EFFC;     // 0.00001: a mesh hit this near the start is a start inside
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

// fld of a float, fsqrt (at the game's x87 precision): the root stays on the x87 stack until Fstp
void FldSqrt(float v) {
    X86Context& c = *t_ctx;
    x87_push(c, double(v));
    c.st[c.top] = x87_prec(c, std::sqrt(c.st[c.top]));
}
float Fstp() {
    X86Context& c = *t_ctx;
    const float v = float(c.st[c.top]);
    x87_pop(c);
    return v;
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

}  // namespace

// CM_TraceThroughWorldTrees (trace work in edi): the world's brushes and meshes against a box or capsule trace, the
// nearest hit lowering the fraction (+0x120); whether a mesh was hit in al. The trace's length (x87 root of the
// squared start to end) kept; its box: min(start, end) - extents (+0x150) to max(start, end) + extents. Each tree whose
// box overlaps it (max(tree min - box max, box min - tree max) below 0x0082e3c0 in x, y and z) lists its cells
// (CM_QuadTreeTraceLeafs_r into 0x009638c0, from copies of start and end). In each cell:
// - each brush (the object's kind 9) not yet marked with the clip map's check count and in the content mask is marked;
//   one whose box (center +- half size) misses the trace's box ends the cell's brushes unless 0x0082e6a0 <= (box max -
//   center + half size).x; one that meets it is traced (CM_TraceCapsuleThroughBrush with the capsule flag +0x160, else
//   CM_TraceBoxThroughBrush), and a fraction then 0 (0x0083eafc) ends the trace with the brush's surface flags and
//   contents (+0x124, +0x128), answering 1.
// - then the start's and end's z lowered by the half height (+0x168) less the radius r (+0x164 for a capsule, else
//   +0x50), the lowered box min(start, end) -+ r; each mesh (other kinds) not yet marked and in the mask is marked, one
//   whose box misses ends the cell's meshes as above; for one that meets it the lowered start and end are copied, the
//   unit direction taken, the triangles in the box (+- r) walked (CM_BoxTreeStack_Next from its box tree +0x40): with
//   R = r + 0x0083eb4c, a triangle whose plane has the start and the end each more than R above it, or whose corners'
//   box misses the box of start and end +- R, is passed; the others go to CM_CapsuleSphereHitsTriangle, which puts a
//   hit at the end copy. A hit that starts inside (its flag) or whose distance from the start over the trace's length
//   (rsqrtss and one Newton step; a 0 or NaN square kept) is at most 0x0083effc ends the trace: the plane (+0x110),
//   fraction 0, start solid (+0x13d), flags and contents, z put back, 1. One beyond the fraction is passed; a nearer
//   one sets the fraction (less 0x0083effc), the plane, flags and contents, the answer 1, and the direction from the
//   start to the hit.
//   The z put back after the cell.
// eax, ecx, edx, xmm0 to xmm6 and the x87 stack as the game's code leaves them on each exit.
void CM_TraceThroughWorldTrees(uint32_t tw, uint32_t ebp) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // the game's frame: ebp aligned down to 16, 0x288 bytes of locals, then ebx and esi pushed
    const uint32_t f = (ebp & 0xFFFFFFF0u) - 0x290u;
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(f + 4, ctx.ebx);
    kernel::W32(f, ctx.esi);
    auto slot = [f](uint32_t off) -> uint32_t& { return at<uint32_t>(f, off); };
    auto vec = [f](uint32_t off) -> X86Xmm& { return kernel::G<X86Xmm>(f + off); };
    auto hit = [f]() -> uint8_t& { return at<uint8_t>(f, 0x0A); };  // a mesh hit
    // copies of the work's start and end for the cell walk (+0xe0, +0xc0); the trace's box (+0x200 min, +0x1f0 max);
    // per mesh: the lowered start and end (+0xa0, +0x90; a hit put at the end), its direction (+0x1d0), the box the
    // triangles are walked in (+0x150, +0x1e0); a triangle's corners (+0xb0, +0xf0, +0x100) and plane (+0xd0, +0x10)
    const uint32_t start = f + 0xE0, end = f + 0xC0;
    const uint32_t lo = f + 0x150, hi = f + 0x1E0;
    const uint32_t mstart = f + 0xA0, mend = f + 0x90, dir = f + 0x1D0;
    const uint32_t v0 = f + 0xB0, v1 = f + 0xF0, v2 = f + 0x100, plane = f + 0xD0;

    vec(0xE0) = Load(tw);
    x[1] = vec(0xE0);
    vec(0xC0) = Load(tw + 0x10);
    x[2] = vec(0xC0);
    x[0] = Mul(Sub(x[2], x[1]), Sub(x[2], x[1]));
    x[3] = Lane(x[0], 2);
    x[4] = Lane(x[0], 1);
    x[0] = Dot(x[0]);
    vec(0x150) = x[0];
    FldSqrt(at<float>(f, 0x150));
    slot(0x48) = title_global<uint32_t>(kClipMap);
    x[3] = Load(tw + 0x150);
    vec(0x60) = Load(tw + 0x150);
    uint32_t header = title_global<uint32_t>(kWorldTrees);
    vec(0x200) = Sub(Min(x[1], x[2]), x[3]);
    const int32_t first_count = at<int32_t>(header, 0x0C);
    x[0] = vec(0x60);
    x[1] = Add(Max(x[1], x[2]), x[0]);
    hit() = 0;
    vec(0x1F0) = x[1];
    slot(0x50) = 0;
    at<float>(f, 0x8C) = Fstp();
    if (first_count <= 0) {
        ctx.eax = (uint32_t(first_count) & 0xFFFFFF00u) | hit();
        ctx.ecx = at<uint32_t>(tw, 0x15C), ctx.edx = at<uint32_t>(tw, 0x154);
        return;
    }

    slot(0x38) = 0x10;
    for (;;) {
        const uint32_t tree = at<uint32_t>(header, slot(0x38));
        x[0] = Load(tree + 0x50);
        x[1] = Sub(vec(0x200), x[0]);
        x[0] = Sub(Load(tree + 0x40), vec(0x1F0));
        x[0] = Less(Max(x[0], x[1]), Load(kBoxBounds));
        slot(0x0C) = tree;
        if ((Signs(x[0]) & 7) == 7) {
            title_global<uint32_t>(kCellCount) = 0;
            title_global<uint32_t>(kCells) = kCellBuffer;
            Regs r{end, start, tree + 0x10, header, tree, tw};
            GameCall(f, 0x002E0683, kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, at<uint32_t>(tree, 0x20)},
                     r, ebp);
            slot(0x54) = 0;
            if (title_global<uint32_t>(kCellCount) != 0) {
                slot(0x2C) = 0;
                do {
                    const uint32_t leaf = at<uint32_t>(title_global<uint32_t>(kCells), slot(0x2C));
                    const int32_t n = at<int32_t>(leaf, 0);
                    slot(0x4C) = leaf;
                    slot(0x44) = uint32_t(n);

                    // the cell's brushes
                    for (uint32_t i = 0; int32_t(i) < n;) {
                        const uint32_t index = at<uint16_t>(at<uint32_t>(slot(0x4C), 4), i * 2);
                        const int32_t split = at<int32_t>(tree, 0x30);
                        uint32_t object, eax;
                        if (int32_t(index) < split) {
                            object = index * 80 + at<uint32_t>(tree, 0x34);
                            eax = tree;
                        } else {
                            object = ((index - uint32_t(split)) << 6) + at<uint32_t>(tree, 0x3C);
                            eax = object;
                        }
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{eax, object, vtable, i, object, tw};
                        const uint32_t kind = GameCall(f, 0x002E0706, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x48), 0x60);
                        if (kind == 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) {
                            x[0] = vec(0x200);
                            at<uint32_t>(object, 0x0C) = check;
                            vec(0x120) = Load(object + 0x10);
                            x[1] = vec(0x120);
                            vec(0x180) = Load(object + 0x20);
                            x[3] = Sub(x[0], x[1]);
                            x[0] = vec(0x1F0);
                            x[2] = vec(0x180);
                            x[4] = Less(Max(Sub(x[1], x[0]), x[3]), x[2]);
                            if ((Signs(x[4]) & 7) != 7) {
                                // the box misses: the cell's brushes end unless the box's min x is within reach
                                vec(0x130) = Load(object + 0x20);
                                x[0] = Sub(x[0], x[1]);
                                x[1] = vec(0x130);
                                x[0] = Add(x[0], x[1]);
                                x[1] = Load(kMinReach);
                                vec(0x70) = x[0];
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                            } else {
                                const uint32_t capsule = at<uint32_t>(tw, 0x160);
                                const uint32_t edx = at<uint32_t>(object, 0x2C);
                                if (capsule) {
                                    r = Regs{capsule, tw, edx, i, object, tw};
                                    GameCall(f, 0x002E083E, kTraceCapsuleThroughBrush, {object}, r, ebp);
                                } else {
                                    r = Regs{tw, 7, edx, i, object, tw};
                                    GameCall(f, 0x002E0835, kTraceBoxThroughBrush, {object}, r, ebp);
                                }
                                x[0] = Scalar(at<uint32_t>(tw, 0x120));
                                if (x[0].f[0] == g(kZero)) {
                                    // started inside the brush: its flags and contents, and the answer 1 (ah from lahf)
                                    at<uint32_t>(tw, 0x124) = at<uint32_t>(object, 4);
                                    at<uint32_t>(tw, 0x128) = at<uint32_t>(object, 8);
                                    ctx.eax = (r.eax & 0xFFFF0000u) | 0x4201u;
                                    ctx.ecx = at<uint32_t>(object, 4), ctx.edx = at<uint32_t>(object, 8);
                                    return;
                                }
                            }
                        }
                        i++;
                    }

                    // the lowered sphere: z down by the half height less the radius
                    x[1] = Scalar(at<uint32_t>(tw, 0x164));
                    slot(0x40) = x[1].u[0];
                    if (!at<uint32_t>(tw, 0x160)) {
                        x[0] = Scalar(at<uint32_t>(tw, 0x50));
                        slot(0x40) = x[0].u[0];
                        x[1] = x[0];
                    }
                    x[0] = Scalar(at<uint32_t>(tw, 8));
                    x[2] = Scalar(at<uint32_t>(tw, 8));
                    slot(0x30) = x[0].u[0];
                    x[0] = Scalar(at<uint32_t>(tw, 0x18));
                    slot(0x34) = x[0].u[0];
                    x[0] = Scalar(at<uint32_t>(tw, 0x168));
                    x[0].f[0] = x[0].f[0] - x[1].f[0];
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    at<float>(tw, 8) = x[2].f[0];
                    x[2] = Scalar(at<uint32_t>(tw, 0x18));
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    at<float>(tw, 0x18) = x[2].f[0];
                    vec(0x190) = Load(tw);
                    vec(0x1C0) = Load(tw + 0x10);
                    vec(0x1A0) = Lane(x[1], 0);
                    x[1] = vec(0x190);
                    x[2] = vec(0x1A0);
                    x[3] = vec(0x1C0);
                    x[0] = Sub(Min(x[1], x[3]), x[2]);
                    x[1] = Add(Max(x[1], x[3]), x[2]);
                    vec(0x250) = x[2];
                    vec(0x270) = x[0];
                    vec(0x230) = x[1];
                    slot(0x5C) = 0;

                    // the cell's meshes, triangle by triangle
                    for (uint32_t i = 0; int32_t(i) < n;) {
                        const uint32_t indices = at<uint32_t>(slot(0x4C), 4);
                        const uint32_t index = at<uint16_t>(indices, i * 2);
                        const int32_t split = at<int32_t>(tree, 0x30);
                        uint32_t object;
                        if (int32_t(index) < split)
                            object = index * 80 + at<uint32_t>(tree, 0x34);
                        else
                            object = ((index - uint32_t(split)) << 6) + at<uint32_t>(tree, 0x3C);
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{vtable, object, indices, i, object, tw};
                        const uint32_t kind = GameCall(f, 0x002E09D2, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x48), 0x60);
                        if (kind != 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(object, 8) & at<uint32_t>(tw, 0xF8))) {
                            x[0] = vec(0x270);
                            at<uint32_t>(object, 0x0C) = check;
                            vec(0x1B0) = Load(object + 0x10);
                            x[1] = vec(0x1B0);
                            vec(0x170) = Load(object + 0x20);
                            x[3] = Sub(x[0], x[1]);
                            x[0] = vec(0x230);
                            x[2] = vec(0x170);
                            x[4] = Less(Max(Sub(x[1], x[0]), x[3]), x[2]);
                            if ((Signs(x[4]) & 7) != 7) {
                                x[0] = Sub(x[0], x[1]);
                                vec(0x140) = Load(object + 0x20);
                                x[1] = vec(0x140);
                                x[0] = Add(x[0], x[1]);
                                x[1] = Load(kMinReach);
                                vec(0x70) = x[0];
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                                slot(0x5C) = ++i;
                                continue;
                            }

                            // the lowered start and end, the direction, the box the triangles are walked in
                            vec(0xA0) = Load(tw);
                            vec(0x90) = Load(tw + 0x10);
                            x[3] = vec(0xA0);
                            x[2] = vec(0x90);
                            x[1] = Sub(x[2], x[3]);
                            x[0] = Mul(x[1], x[1]);
                            x[4] = Lane(x[0], 2);
                            x[5] = Lane(x[0], 1);
                            x[0] = Dot(x[0]);
                            vec(0x210) = x[0];
                            FldSqrt(at<float>(f, 0x210));
                            title_global<uint16_t>(kBoxTreeWalk + 2) = at<uint16_t>(object, 0x40);
                            title_global<uint16_t>(kBoxTreeWalk) = 0;
                            title_global<uint16_t>(kBoxTreeWalk + 4) = 0;
                            title_global<uint16_t>(kBoxTreeDepth) = 3;
                            at<float>(f, 0x3C) = Fstp();
                            x[0] = Lane(Scalar(slot(0x3C)), 0);
                            x[4] = x[0];
                            x[1] = Div(x[1], x[4]);
                            vec(0x1D0) = x[1];
                            x[1] = vec(0x250);
                            x[0] = Sub(Min(x[3], x[2]), x[1]);
                            vec(0x150) = x[0];
                            x[0] = Add(Max(x[3], x[2]), x[1]);
                            vec(0x1E0) = x[0];
                            r = Regs{hi, object, at<uint32_t>(tw, 0x1C), i, object, tw};
                            GameCall(f, 0x002E0C0E, kBoxTreeStack_Next, {lo, hi}, r, ebp);
                            if ((r.eax & 0xFFFF) != 0xFFFF) {
                                x[2] = Scalar(slot(0x40));
                                x[2].f[0] = x[2].f[0] + g(kRadiusPad);
                                slot(0x58) = x[2].u[0];
                                uint32_t ebx;
                                for (;;) {
                                    const uint32_t tri = r.eax & 0xFFFF;
                                    const uint32_t rec = at<uint32_t>(object, 0x44) + tri * 16;
                                    x[1] = vec(0xA0);
                                    vec(0xD0) = Load(rec);
                                    ebx = at<uint32_t>(rec, 8);
                                    vec(0x10) = Load(rec);
                                    // the start's and end's heights above the triangle's plane
                                    x[4] = vec(0x10);
                                    x[0] = Mul(x[4], x[1]);
                                    x[3] = Lane(x[0], 2);
                                    x[5] = Lane(x[0], 1);
                                    x[0] = Dot(x[0]);
                                    x[5] = vec(0x90);
                                    x[3] = Lane(vec(0xD0), 3);
                                    x[0] = Add(x[0], x[3]);
                                    vec(0x220) = x[0];
                                    x[4] = Mul(x[4], x[5]);
                                    x[0] = x[4];
                                    x[6] = Lane(x[0], 1);
                                    x[4] = Lane(x[0], 2);
                                    x[0] = Dot(x[0]);
                                    x[0] = Add(x[0], x[3]);
                                    vec(0x240) = x[0];
                                    x[0] = Scalar(slot(0x220));
                                    bool above = false;
                                    if (x[0].f[0] > x[2].f[0]) {
                                        x[0] = Scalar(slot(0x240));
                                        above = x[0].f[0] > x[2].f[0];
                                    }
                                    if (!above) {
                                        // the triangle's corners' box against the box of start and end +- R
                                        const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), tri * 4);
                                        const uint32_t verts = at<uint32_t>(object, 0x34);
                                        vec(0xB0) = Load(verts + (packed & 0x3F) * 16);
                                        vec(0xF0) = Load(verts + ((packed >> 6) & 0x3F) * 16);
                                        ebx = at<uint32_t>(v1, 8);
                                        x[3] = vec(0xF0);
                                        vec(0x100) = Load(verts + ((packed >> 12) & 0x3F) * 16);
                                        vec(0x160) = Lane(x[2], 0);
                                        x[2] = vec(0x160);
                                        x[0] = Sub(Min(x[1], x[5]), x[2]);
                                        x[1] = Max(x[1], x[5]);
                                        x[5] = vec(0xB0);
                                        x[1] = Add(x[1], x[2]);
                                        x[4] = x[3];
                                        x[6] = vec(0x100);
                                        x[2] = x[5];
                                        x[3] = Max(x[3], x[6]);
                                        x[4] = Min(x[4], x[6]);
                                        x[2] = Min(x[2], x[4]);
                                        x[5] = Max(x[5], x[3]);
                                        x[3] = Load(kBoxBounds);
                                        x[2] = Sub(x[2], x[1]);
                                        x[0] = Sub(x[0], x[5]);
                                        x[2] = Less(Max(x[2], x[0]), x[3]);
                                        if ((Signs(x[2]) & 7) == 7) {
                                            r = Regs{dir, v0, mstart, ebx, object, tw};
                                            GameCall(f, 0x002E0E8B, kCapsuleSphereHitsTriangle,
                                                     {mend, dir, slot(0x58), v1, v2, plane, f + 0x0B}, r, ebp);
                                            bool inside = false;
                                            if (r.eax & 0xFF) inside = at<uint8_t>(f, 0x0B) != 0;
                                            bool nearer = false;
                                            if ((r.eax & 0xFF) && !inside) {
                                                // the hit's distance from the start over the trace's length
                                                x[1] = Sub(vec(0x90), vec(0xA0));
                                                x[0] = Mul(x[1], x[1]);
                                                x[2] = Lane(x[0], 2);
                                                x[3] = Lane(x[0], 1);
                                                x[0] = Dot(x[0]);
                                                x[2] = Load(kZeros);
                                                vec(0x110) = x[0];
                                                const float sq = x[0].f[0], zero = x[2].f[0];
                                                if (sq == zero || sq != sq || zero != zero) {
                                                    vec(0x60) = vec(0x110);
                                                    x[0] = vec(0x60);
                                                } else {
                                                    x[3] = Load(kHalves);
                                                    vec(0x70) = x[0];
                                                    x[2].f[0] = 1.0f / std::sqrt(x[0].f[0]);
                                                    at<float>(f, 0x70) = x[2].f[0];
                                                    x[2] = vec(0x70);
                                                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                                                    x[4] = x[0];
                                                    x[4].f[0] = x[4].f[0] * x[2].f[0];
                                                    x[2] = Load(kThrees);
                                                    x[2].f[0] = x[2].f[0] - x[4].f[0];
                                                    x[2].f[0] = x[2].f[0] * x[0].f[0];
                                                    x[0] = x[2];
                                                    x[0].f[0] = x[0].f[0] * x[3].f[0];
                                                    vec(0x60) = x[0];
                                                }
                                                x[2] = Lane(Scalar(slot(0x8C)), 0);
                                                x[0].f[0] = x[0].f[0] / x[2].f[0];
                                                x[2] = Scalar(title_global<uint32_t>(kEpsilon));
                                                vec(0x260) = x[0];
                                                x[0] = Scalar(slot(0x260));
                                                if (x[2].f[0] >= x[0].f[0])
                                                    inside = true;
                                                else
                                                    nearer = !(x[0].f[0] > at<float>(tw, 0x120));
                                            }
                                            if (inside) {
                                                // a start inside: fraction 0, start solid, z put back, the answer 1
                                                x[0] = X86Xmm{};
                                                kernel::G<X86Xmm>(tw + 0x110) = vec(0x10);
                                                at<float>(tw, 0x120) = x[0].f[0];
                                                x[0] = Scalar(slot(0x30));
                                                at<uint8_t>(tw, 0x13D) = 1;
                                                at<uint32_t>(tw, 0x124) = at<uint32_t>(object, 4);
                                                at<uint32_t>(tw, 0x128) = at<uint32_t>(object, 8);
                                                at<uint32_t>(tw, 8) = x[0].u[0];
                                                x[0] = Scalar(slot(0x34));
                                                at<uint32_t>(tw, 0x18) = x[0].u[0];
                                                ctx.eax = ((tw + 0x110) & 0xFFFFFF00u) | 1;
                                                ctx.ecx = at<uint32_t>(object, 4), ctx.edx = at<uint32_t>(object, 8);
                                                return;
                                            }
                                            if (nearer) {
                                                // the nearer hit: fraction, plane, flags and contents, the new direction
                                                x[0].f[0] = x[0].f[0] - x[2].f[0];
                                                at<float>(tw, 0x120) = x[0].f[0];
                                                x[0] = Mul(x[1], x[1]);
                                                x[2] = Lane(x[0], 2);
                                                x[3] = Lane(x[0], 1);
                                                x[0] = Dot(x[0]);
                                                vec(0x280) = x[0];
                                                FldSqrt(at<float>(f, 0x280));
                                                kernel::G<X86Xmm>(tw + 0x110) = vec(0x10);
                                                at<uint32_t>(tw, 0x124) = at<uint32_t>(object, 4);
                                                at<uint32_t>(tw, 0x128) = at<uint32_t>(object, 8);
                                                hit() = 1;
                                                at<float>(f, 0x3C) = Fstp();
                                                x[0] = Lane(Scalar(slot(0x3C)), 0);
                                                x[2] = x[0];
                                                x[1] = Div(x[1], x[2]);
                                                vec(0x1D0) = x[1];
                                            }
                                        }
                                    }
                                    r = Regs{lo, object, hi, ebx, object, tw};
                                    GameCall(f, 0x002E103E, kBoxTreeStack_Next, {lo, hi}, r, ebp);
                                    if ((r.eax & 0xFFFF) == 0xFFFF) break;
                                    x[2] = Scalar(slot(0x58));
                                }
                                i = slot(0x5C);
                            }
                        }
                        slot(0x5C) = ++i;
                        if (!(int32_t(i) < int32_t(slot(0x44)))) break;
                    }

                    // the z put back
                    x[0] = Scalar(slot(0x30));
                    at<uint32_t>(tw, 8) = x[0].u[0];
                    x[0] = Scalar(slot(0x34));
                    at<uint32_t>(tw, 0x18) = x[0].u[0];
                    slot(0x54) = slot(0x54) + 1;
                    slot(0x2C) = slot(0x2C) + 0x30;
                } while (slot(0x54) < title_global<uint32_t>(kCellCount));
                header = title_global<uint32_t>(kWorldTrees);
            }
        }
        const uint32_t t = slot(0x50) + 1, next = slot(0x38) + 4;
        const int32_t count = at<int32_t>(header, 0x0C);
        slot(0x50) = t;
        slot(0x38) = next;
        if (!(int32_t(t) < count)) {
            ctx.eax = (t & 0xFFFFFF00u) | hit();
            ctx.ecx = uint32_t(count), ctx.edx = next;
            return;
        }
    }
}

}  // namespace decomp

// the trace work in edi; whether a mesh was hit in al; eax, ecx, edx, the xmm registers and the x87 stack as the
// game's code leaves them, ebx, esi, edi and ebp kept
DECOMP_FUNC(002E04E0) {
    const uint32_t entry = ctx.esp;
    const uint32_t saved[3] = {ctx.ebx, ctx.esi, ctx.ebp};
    decomp::CM_TraceThroughWorldTrees(ctx.edi, ctx.esp - 4);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.ebp = saved[2], ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}
