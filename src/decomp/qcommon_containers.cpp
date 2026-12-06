// The common engine's small container helpers, most of them the C++ library's code built into the game: the red-black
// tree of std::map and std::set (rotations, an iterator stepped forward or back, a subtree's first and last node; the
// trees differ only in where a node keeps its "is the head" byte), bit sets of 256 and 512 bits and their iterators,
// a handle table's reset, a key list's search, word copies, a 32-byte hash compare, a vector of strings' size, a 64-bit
// mask's words unpacked, and small vector helpers (a test for zero, a copy, a scale) and the identity matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a tree node: left +0, parent +4, right +8; its "is the head" byte at nil (0x29, 0x2d or 0x65 by the tree)
uint8_t IsNil(uint32_t node, uint32_t nil) { return at<uint8_t>(node, nil); }

// a register's low byte replaced, as a byte load into cl or dl leaves it
uint32_t LowByte(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// _Lrotate: node x turned left under its right child y (tree's head at tree +4, the root the head's parent). eax y and
// edx the place the parent link was written (the head, or x's parent), as the game leaves them
void TreeLrotate(X86Context& c, uint32_t x, uint32_t tree, uint32_t nil) {
    const uint32_t y = at<uint32_t>(x, 8);
    at<uint32_t>(x, 8) = at<uint32_t>(y, 0);
    uint32_t edx = at<uint32_t>(y, 0);
    if (!IsNil(edx, nil)) at<uint32_t>(edx, 4) = x;
    at<uint32_t>(y, 4) = at<uint32_t>(x, 4);
    edx = at<uint32_t>(tree, 4);
    if (x == at<uint32_t>(edx, 4)) {
        at<uint32_t>(edx, 4) = y;
    } else {
        edx = at<uint32_t>(x, 4);
        if (x == at<uint32_t>(edx, 0)) at<uint32_t>(edx, 0) = y;
        else at<uint32_t>(edx, 8) = y;
    }
    at<uint32_t>(y, 0) = x;
    at<uint32_t>(x, 4) = y;
    c.eax = y, c.ecx = x, c.edx = edx;
}

// _Rrotate: node x turned right under its left child y; registers as TreeLrotate
void TreeRrotate(X86Context& c, uint32_t x, uint32_t tree, uint32_t nil) {
    const uint32_t y = at<uint32_t>(x, 0);
    at<uint32_t>(x, 0) = at<uint32_t>(y, 8);
    uint32_t edx = at<uint32_t>(y, 8);
    if (!IsNil(edx, nil)) at<uint32_t>(edx, 4) = x;
    at<uint32_t>(y, 4) = at<uint32_t>(x, 4);
    edx = at<uint32_t>(tree, 4);
    if (x == at<uint32_t>(edx, 4)) {
        at<uint32_t>(edx, 4) = y;
    } else {
        edx = at<uint32_t>(x, 4);
        if (x == at<uint32_t>(edx, 8)) at<uint32_t>(edx, 8) = y;
        else at<uint32_t>(edx, 0) = y;
    }
    at<uint32_t>(y, 8) = x;
    at<uint32_t>(x, 4) = y;
    c.eax = y, c.ecx = x, c.edx = edx;
}

// _Max (link +8) and _Min (link +0): the last or first node of the subtree at node; edx's low byte the head byte
// that stopped it, as the game leaves it
void TreeEnd(X86Context& c, uint32_t node, uint32_t link, uint32_t nil) {
    uint32_t next = at<uint32_t>(node, link);
    while (!IsNil(next, nil)) {
        node = next;
        next = at<uint32_t>(node, link);
    }
    c.eax = node, c.ecx = next, c.edx = LowByte(c.edx, IsNil(next, nil));
}

}  // namespace

}  // namespace decomp

// the tree's rotations: the node in ecx, the tree on the stack (removed by the callee)
#define TREE_ROTATE(addr, fn, nil)                       \
    DECOMP_FUNC(addr) {                                  \
        decomp::fn(ctx, ctx.ecx, decomp::Arg(ctx, 0), nil); \
        ctx.esp += 8;                                    \
    }
TREE_ROTATE(00021330, TreeLrotate, 0x29)
TREE_ROTATE(00021940, TreeLrotate, 0x65)
TREE_ROTATE(00021E20, TreeLrotate, 0x2D)
TREE_ROTATE(00021390, TreeRrotate, 0x29)
TREE_ROTATE(000219A0, TreeRrotate, 0x65)
TREE_ROTATE(00021E80, TreeRrotate, 0x2D)
#undef TREE_ROTATE

// a subtree's last (link +8) or first (link +0) node: the node in eax
#define TREE_END(addr, link, nil)                    \
    DECOMP_FUNC(addr) {                              \
        decomp::TreeEnd(ctx, ctx.eax, link, nil);    \
        decomp::ReturnCdecl(ctx);                    \
    }
TREE_END(000225E0, 8, 0x65)
TREE_END(00022620, 8, 0x2D)
TREE_END(00022600, 0, 0x65)
TREE_END(00022640, 0, 0x2D)
#undef TREE_END

