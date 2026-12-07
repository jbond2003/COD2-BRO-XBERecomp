// The walk of a segment through a quad tree of the world (CM_QuadTreeTraceLeafs_r): the cells it crosses, listed in
// order from its start for CM_TraceRayThroughWorldTrees. Packed SSE as the game's code does it, in the game's own
// 16-byte aligned frame, each recursive call made through the game's entry at its own esp, with its arguments, return
// address and registers, so the frames on the guest stack are the game's.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A quad tree: +4 its child numbers (int16 per node; a number above 0 is the first of a node's four children, one at
// most 0 is a leaf, -n the n-th leaf record of 8 bytes at +0xc). The cells listed: 0x00960030 their count, 0x00960034
// where (0x30 bytes each: the leaf, +0x10 the cell's center, +0x20 its half size).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kQuadTreeTraceLeafs_r = 0x002C6BF0;  // (tree, node, start, end, center, half size)
constexpr uint32_t kCellCount = 0x00960030;
constexpr uint32_t kCells = 0x00960034;
constexpr uint32_t kQuadrantOffsets = 0x0095FF30;  // per quadrant, the child's center from the parent's, in half sizes
constexpr uint32_t kHalf = 0x0083EB24;             // 0.5
constexpr uint32_t kOne = 0x0083EB20;              // 1

X86Xmm Load(uint32_t va) { return kernel::G<X86Xmm>(va); }
void Store(uint32_t va, const X86Xmm& v) { kernel::G<X86Xmm>(va) = v; }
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
X86Xmm Splat(float f) { return X86Xmm{.f = {f, f, f, f}}; }
// a movss load: the float in lane 0, the others 0
X86Xmm Scalar(float f) { return X86Xmm{.f = {f, 0.0f, 0.0f, 0.0f}}; }
// cmpps a, b, 1: all ones in each lane where a < b
X86Xmm LessMask(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = sse_cmp(a.f[i], b.f[i], 1);
    return r;
}

// the quadrant of a point about a center: bit 1 its x beyond the center's (not p.x <= c.x, so a NaN counts as
// beyond), bit 0 its y beyond (c.y < p.y)
uint32_t Quadrant(const X86Xmm& c, const X86Xmm& p) {
    return uint32_t(!(p.f[0] <= c.f[0])) << 1 | uint32_t(c.f[1] < p.f[1]);
}

// a child cell's offset from its parent's center: the quadrant's direction times the child's half size (lanes)
X86Xmm Offset(uint32_t quadrant, const X86Xmm& half) { return Mul(Load(kQuadrantOffsets + quadrant * 16), half); }

// the registers the game has at one of its recursive calls
struct Regs {
    uint32_t eax, ecx, edx, ebx, esi, edi;
};

// one recursive call, made as the game makes it from its esp `esp`: the six arguments pushed below it, then the
// game's return address `ret`, with the game's registers and ebp (xmm registers set by the caller beforehand). eax,
// ecx, edx and the xmm registers come back as the callee leaves them; ebx, esi, edi and ebp as given (the callee
// restores them).
void Child(uint32_t esp, uint32_t ret, uint32_t tree, uint32_t node, uint32_t start, uint32_t end, uint32_t center,
           uint32_t half, const Regs& r, uint32_t ebp) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (uint32_t v : {half, center, end, start, node, tree}) {
        c.esp -= 4;
        kernel::W32(c.esp, v);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = r.eax, c.ecx = r.ecx, c.edx = r.edx, c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi, c.ebp = ebp;
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, kQuadTreeTraceLeafs_r);
}

}  // namespace

// CM_QuadTreeTraceLeafs_r (cdecl): the cells of a quad tree the segment start -> end crosses, from the start. A leaf
// (child number at most 0) appends {its leaf record (+0xc base - number * 8), center, half size} to the cell list and
// returns the new count in eax (ecx the leaf record, edx the old count * 0x30, xmm0 the half size in lane 0). A node
// writes its first child's number into its own node argument and its half size times 0x0083eb24 (0.5) into its own
// half size argument, then gives each part of the segment to the child of its quadrant (child number + quadrant;
// center + 0x0095ff30[quadrant] * the new half size): the part ends where the segment crosses the center's y
// (packed divide, lane 1) when only y differs, its x (scalar divide) when only x differs, and when both differ at the
// nearer crossing t1, then the farther t2 = (ty + tx) - t1 when it is below 0x0083eb20 (1), into the quadrant across
// x when t1 == tx, else across y. eax, ecx, edx and the xmm registers as the last call leaves them. `ebp` is the
// game's frame pointer (the entry esp less 4).
void CM_QuadTreeTraceLeafs_r(uint32_t tree, uint32_t node, uint32_t start, uint32_t end, uint32_t center,
                             uint32_t half_bits, uint32_t ebp) {
    X86Context& ctx = *t_ctx;
    // the game's frame: ebp aligned down to 16, 0x64 bytes of locals, then ebx, esi and edi pushed
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0x70u;
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(frame + 8, ctx.ebx);
    kernel::W32(frame + 4, ctx.esi);
    kernel::W32(frame, ctx.edi);

    const int32_t child = at<int16_t>(at<uint32_t>(tree, 4), node * 2);
    if (child <= 0) {
        uint32_t record = title_global<uint32_t>(kCells) + title_global<uint32_t>(kCellCount) * 0x30;
        for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(record, 0x10 + k) = at<uint32_t>(center, k);
        record = title_global<uint32_t>(kCells) + title_global<uint32_t>(kCellCount) * 0x30;
        at<uint32_t>(record, 0x20) = half_bits;
        const int32_t number = at<int16_t>(at<uint32_t>(tree, 4), node * 2);
        const uint32_t leaf = at<uint32_t>(tree, 0x0C) - (uint32_t(number) << 3);
        const uint32_t count = title_global<uint32_t>(kCellCount);
        at<uint32_t>(title_global<uint32_t>(kCells), count * 0x30) = leaf;
        const uint32_t next = title_global<uint32_t>(kCellCount) + 1;
        title_global<uint32_t>(kCellCount) = next;
        ctx.eax = next, ctx.ecx = leaf, ctx.edx = count * 0x30;
        ctx.xmm[0] = X86Xmm{.u = {half_bits, 0, 0, 0}};
        return;
    }

    // the quadrants of the start and the end; the compares leave their scratch at frame + 0x40
    const uint32_t first = uint32_t(child);
    const X86Xmm c = Load(center), s = Load(start);
    kernel::W32(ebp + 0x0C, first);
    const uint32_t q1 = Quadrant(c, s);
    const float h = std::bit_cast<float>(half_bits) * g(kHalf);
    kernel::W32(ebp + 0x1C, Bits(h));
    const X86Xmm e = Load(end);
    const uint32_t q2 = Quadrant(c, e);
    Store(frame + 0x40, X86Xmm{.u = {sse_cmp(e.f[0], c.f[0], 2), c.u[1], c.u[2], c.u[3]}});
    const X86Xmm hh = Splat(h);

    if (q1 == q2) {
        // the whole segment in one child
        Store(frame + 0x20, c);
        const X86Xmm off = Offset(q1, hh);
        const X86Xmm cc = Add(c, off);
        Store(frame + 0x60, cc);
        ctx.xmm[0] = off, ctx.xmm[1] = cc, ctx.xmm[2] = s, ctx.xmm[3] = hh, ctx.xmm[4] = LessMask(c, e);
        Child(frame, 0x002C6D0D, tree, first + q1, start, end, frame + 0x60, Bits(h),
              Regs{first, tree, end, q2, center, first + q1}, ebp);
        return;
    }

    const X86Xmm d = Sub(e, s);
    const uint32_t mid = frame + 0x40;  // the crossing point
    if (!((q1 ^ q2) & 2) || !((q1 ^ q2) & 1)) {
        // one crossing, of the center's y (packed divide, lane 1) or of its x (scalar divide)
        const bool y = !((q1 ^ q2) & 2);
        const float dx = e.f[0] - s.f[0];
        float t;
        if (y) {
            const float num = c.f[1] - s.f[1];
            t = num / d.f[1];
        } else {
            const float num = c.f[0] - s.f[0];
            t = num / dx;
        }
        const X86Xmm p = Add(s, Mul(d, Splat(t)));
        Store(frame + 0x20, c);
        Store(mid, p);
        Store(frame + 0x50, hh);
        const X86Xmm off = Offset(q1, hh);
        const X86Xmm cc = Add(c, off);
        Store(frame + 0x60, cc);
        if (y) {
            ctx.xmm[0] = cc, ctx.xmm[1] = off, ctx.xmm[3] = Scalar(h), ctx.xmm[4] = LessMask(c, e);
        } else {
            ctx.xmm[0] = off, ctx.xmm[1] = cc, ctx.xmm[3] = hh;
            ctx.xmm[4] = X86Xmm{.f = {dx, e.f[1], e.f[2], e.f[3]}};
        }
        ctx.xmm[2] = s;
        Child(frame, y ? 0x002C6DCFu : 0x002C6EA8u, tree, first + q1, start, mid, frame + 0x60, Bits(h),
              Regs{tree, mid, first, q2, center, first + q1}, ebp);

        // the rest, from the crossing point to the end
        const X86Xmm c2 = Load(center);
        Store(frame + 0x20, c2);
        const X86Xmm off2 = Mul(Load(kQuadrantOffsets + q2 * 16), Load(frame + 0x50));
        const uint32_t n = kernel::R32(ebp + 0x0C);
        const X86Xmm cc2 = Add(c2, off2);
        Store(frame + 0x60, cc2);
        ctx.xmm[0] = off2, ctx.xmm[1] = cc2;
        Child(frame - 0x18, 0x002C6F07, tree, n + q2, mid, kernel::R32(ebp + 0x14), frame + 0x60,
              kernel::R32(ebp + 0x1C), Regs{mid, n, tree, n + q2, center, n + q1}, ebp);
        return;
    }

    // both cross: first to the nearer crossing t1
    const float dx = e.f[0] - s.f[0];
    const float tx = (c.f[0] - s.f[0]) / dx;
    const float ty = (c.f[1] - s.f[1]) / d.f[1];
    Store(frame + 0x50, X86Xmm{.f = {tx, c.f[1], c.f[2], c.f[3]}});
    const float t1 = ty > tx ? tx : ty;  // comiss: an unordered compare takes ty
    at<float>(frame, 0x18) = t1;
    const float sum = ty + tx;
    const float t2 = sum - t1;
    at<float>(frame, 0x1C) = t2;
    const X86Xmm p1 = Add(s, Mul(d, Splat(t1)));
    Store(mid, p1);
    Store(frame + 0x20, c);
    Store(frame + 0x30, hh);
    const X86Xmm off = Offset(q1, hh);
    const X86Xmm cc = Add(c, off);
    Store(frame + 0x60, cc);
    ctx.xmm[0] = off, ctx.xmm[1] = cc, ctx.xmm[2] = Scalar(t1), ctx.xmm[3] = hh, ctx.xmm[4] = Scalar(tx);
    ctx.xmm[5] = Load(frame + 0x50);
    Child(frame, 0x002C6FFB, tree, first + q1, start, mid, frame + 0x60, Bits(h),
          Regs{first, first + q1, tree, q2, center, q1}, ebp);

    const uint32_t n = kernel::R32(ebp + 0x0C);
    const uint32_t hb = kernel::R32(ebp + 0x1C);
    if (!(g(kOne) > at<float>(frame, 0x1C))) {
        // the farther crossing past the end: the rest in the end's quadrant
        const X86Xmm c2 = Load(center);
        Store(frame + 0x20, c2);
        const X86Xmm off2 = Mul(Load(kQuadrantOffsets + q2 * 16), Load(frame + 0x30));
        const X86Xmm cc2 = Add(c2, off2);
        Store(frame + 0x60, cc2);
        ctx.xmm[0] = off2, ctx.xmm[1] = cc2;
        Child(frame, 0x002C7196, tree, n + q2, mid, kernel::R32(ebp + 0x14), frame + 0x60, hb,
              Regs{tree, mid, n, n + q2, center, q1}, ebp);
        return;
    }
    // then to the farther crossing t2, in the quadrant across x when the two crossings are equal, else across y
    const uint32_t mid2 = frame + 0x60;
    const X86Xmm s2 = Load(start);
    const X86Xmm d2 = Sub(Load(end), s2);
    const X86Xmm p2 = Add(s2, Mul(d2, Splat(at<float>(frame, 0x1C))));
    Store(mid2, p2);
    const uint32_t qm = at<float>(frame, 0x18) == at<float>(frame, 0x50) ? q1 ^ 2 : q1 ^ 1;
    const X86Xmm c2 = Load(center);
    Store(frame + 0x20, c2);
    const X86Xmm offm = Mul(Load(kQuadrantOffsets + qm * 16), Load(frame + 0x30));
    const X86Xmm ccm = Add(c2, offm);
    Store(frame + 0x50, ccm);
    ctx.xmm[0] = offm, ctx.xmm[1] = ccm, ctx.xmm[2] = s2;
    Child(frame, 0x002C70D1, tree, n + qm, mid, mid2, frame + 0x50, hb, Regs{tree, mid, n, q2, center, hb}, ebp);

    // the rest, from t2 to the end
    const X86Xmm c3 = Load(center);
    const X86Xmm off3 = Mul(Load(kQuadrantOffsets + q2 * 16), Load(frame + 0x30));
    Store(frame + 0x20, c3);
    const uint32_t n3 = kernel::R32(ebp + 0x0C);
    const X86Xmm cc3 = Add(c3, off3);
    Store(frame + 0x50, cc3);
    ctx.xmm[0] = off3, ctx.xmm[1] = cc3;
    Child(frame - 0x18, 0x002C7130, tree, n3 + q2, mid2, kernel::R32(ebp + 0x14), frame + 0x50, hb,
          Regs{n3, tree, mid2, n3 + q2, center, hb}, ebp);
}

}  // namespace decomp

// tree, node, start, end, center and half size on the stack; eax, ecx, edx and the xmm registers as the game's code
// leaves them; ebx, esi, edi and ebp kept
DECOMP_FUNC(002C6BF0) {
    const uint32_t entry = ctx.esp;
    const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
    decomp::CM_QuadTreeTraceLeafs_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), ctx.esp - 4);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3], ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}
