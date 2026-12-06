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

// _Dec: the iterator at it stepped back: from the head to the last node (its right); else the last node of the left
// subtree, or up past the parents whose left child it came from. eax and ecx as the game leaves them
void TreeDec(X86Context& c, uint32_t it, uint32_t nil) {
    uint32_t eax = at<uint32_t>(it, 0);
    uint32_t ecx = LowByte(c.ecx, IsNil(eax, nil));
    if (ecx & 0xFF) {
        eax = at<uint32_t>(eax, 8);
        at<uint32_t>(it, 0) = eax;
    } else if (ecx = at<uint32_t>(eax, 0); !IsNil(ecx, nil)) {
        for (eax = at<uint32_t>(ecx, 8); !IsNil(eax, nil); eax = at<uint32_t>(ecx, 8)) ecx = eax;
        at<uint32_t>(it, 0) = ecx;
    } else {
        eax = at<uint32_t>(eax, 4);
        ecx = LowByte(ecx, IsNil(eax, nil));
        if (!(ecx & 0xFF)) {
            for (;;) {
                ecx = at<uint32_t>(it, 0);
                if (ecx != at<uint32_t>(eax, 0)) break;
                at<uint32_t>(it, 0) = eax;
                eax = at<uint32_t>(eax, 4);
                ecx = LowByte(ecx, IsNil(eax, nil));
                if (ecx & 0xFF) break;
            }
            ecx = LowByte(ecx, IsNil(eax, nil));
            if (!(ecx & 0xFF)) at<uint32_t>(it, 0) = eax;
        }
    }
    c.eax = eax, c.ecx = ecx;
}

// _Inc: the iterator at it stepped forward (nothing at the head): the first node of the right subtree, or up past the
// parents whose right child it came from. eax and ecx as the game leaves them
void TreeInc(X86Context& c, uint32_t it, uint32_t nil) {
    uint32_t eax = at<uint32_t>(it, 0);
    uint32_t ecx = LowByte(c.ecx, IsNil(eax, nil));
    if (!(ecx & 0xFF)) {
        if (ecx = at<uint32_t>(eax, 8); !IsNil(ecx, nil)) {
            for (eax = at<uint32_t>(ecx, 0); !IsNil(eax, nil); eax = at<uint32_t>(ecx, 0)) ecx = eax;
            at<uint32_t>(it, 0) = ecx;
        } else {
            eax = at<uint32_t>(eax, 4);
            ecx = LowByte(ecx, IsNil(eax, nil));
            if (!(ecx & 0xFF)) {
                for (;;) {
                    ecx = at<uint32_t>(it, 0);
                    if (ecx != at<uint32_t>(eax, 8)) break;
                    at<uint32_t>(it, 0) = eax;
                    eax = at<uint32_t>(eax, 4);
                    ecx = LowByte(ecx, IsNil(eax, nil));
                    if (ecx & 0xFF) break;
                }
            }
            at<uint32_t>(it, 0) = eax;
        }
    }
    c.eax = eax, c.ecx = ecx;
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

// a bit set's iterator (it: the words +0, the word being read +4, its index +8, the bit found +0xc) moved to the next
// set bit, over words 0..last; -1 in +8 and +0xc at the end (and nothing when +8 is already -1). Returns the bit's
// number (or 0 at the end, -1 when already there); ecx the bit (or -1), as the game leaves it
uint32_t BitIterNext(X86Context& c, uint32_t it, int32_t last) {
    c.ecx = 0xFFFFFFFFu;
    if (at<uint32_t>(it, 8) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    if (at<uint32_t>(it, 4) == 0) {
        for (int32_t i = at<int32_t>(it, 8); i < last; i = at<int32_t>(it, 8)) {
            const uint32_t words = at<uint32_t>(it, 0);
            at<uint32_t>(it, 8) = uint32_t(i + 1);
            const uint32_t w = at<uint32_t>(words, uint32_t(i + 1) * 4);
            at<uint32_t>(it, 4) = w;
            if (w) break;
        }
    }
    const uint32_t word = at<uint32_t>(it, 4);
    if (!word) {
        at<uint32_t>(it, 0xC) = 0xFFFFFFFFu;
        at<uint32_t>(it, 8) = 0xFFFFFFFFu;
        return 0;
    }
    const uint32_t bit = uint32_t(std::countr_zero(word));
    c.ecx = bit;
    const uint32_t rest = at<uint32_t>(it, 4) & ~(1u << bit);
    const uint32_t n = (at<uint32_t>(it, 8) << 5) + bit;
    at<uint32_t>(it, 4) = rest;
    at<uint32_t>(it, 0xC) = n;
    return n;
}

// count words of src inverted into dst (all read before any is written)
void InvertWords(uint32_t dst, uint32_t src, uint32_t count) {
    uint32_t w[16];
    for (uint32_t i = 0; i < count; i++) w[i] = ~at<uint32_t>(src, i * 4);
    for (uint32_t i = 0; i < count; i++) at<uint32_t>(dst, i * 4) = w[i];
}

}  // namespace

// KeyList_Contains: whether a list (its first node at list +0x10, its end the sentinel at list +0x14; a node's next
// at +0, its key at +8) holds the key at *key. The game stops before the last node (the one whose next is 0), and an
// empty list or a lone node is "no". Returns in al (eax's other bytes as the next link leaves them); edx as the game
// leaves it
uint32_t KeyList_Contains(X86Context& c, uint32_t list, uint32_t key) {
    uint32_t node = at<uint32_t>(list, 0x10);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    c.edx = list + 0x14;
    bool found = false;
    if (node != list + 0x14 && next) {
        c.edx = at<uint32_t>(key, 0);
        for (;;) {
            if (at<uint32_t>(node, 8) == c.edx) {
                found = true;
                break;
            }
            node = next;
            next = at<uint32_t>(next, 0);
            if (!next) break;
        }
    }
    c.ecx = found ? node : 0;
    return LowByte(next, found);
}

// HandleTable256_Init: a table of 256 handles reset: its 256 slots (+0x20, 8 bytes each) set to 0 and 1, the count
// +0x820 to 0 and its 256-bit free mask (+0) all set; ecx the last mask word and edx its index, as the game leaves
// them
void HandleTable256_Init(X86Context& c, uint32_t table) {
    for (uint32_t i = 0; i < 8; i++) at<uint32_t>(table, i * 4) = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        at<uint32_t>(table, 0x20 + i * 8) = 0;
        at<uint32_t>(table, 0x24 + i * 8) = 1;
    }
    at<uint32_t>(table, 0x820) = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        c.ecx = at<uint32_t>(table, (i >> 5) * 4) | (1u << (i & 0x1F));
        at<uint32_t>(table, (i >> 5) * 4) = c.ecx;
    }
    c.edx = 7;
}

// BitSet256_Complement: a 256-bit set's every bit inverted from src into dst; ecx 0 (rep movsd) and edx the second
// word inverted, as the game leaves them
void BitSet256_Complement(X86Context& c, uint32_t dst, uint32_t src) {
    c.edx = ~at<uint32_t>(src, 4);
    InvertWords(dst, src, 8);
    c.ecx = 0;
}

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

// the iterator steps: the iterator in edx
#define TREE_STEP(addr, fn, nil)          \
    DECOMP_FUNC(addr) {                   \
        decomp::fn(ctx, ctx.edx, nil);    \
        decomp::ReturnCdecl(ctx);         \
    }
TREE_STEP(00022500, TreeDec, 0x29)
TREE_STEP(00022660, TreeDec, 0x2D)
TREE_STEP(00022720, TreeDec, 0x65)
TREE_STEP(000226C0, TreeInc, 0x2D)
TREE_STEP(00022780, TreeInc, 0x65)
#undef TREE_STEP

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

// BitSet256_NextSet (words 0..7) and BitIter_Next (words 0..15): the iterator in edx
DECOMP_FUNC(000152B0) {
    ctx.eax = decomp::BitIterNext(ctx, ctx.edx, 7);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00021480) {
    ctx.eax = decomp::BitIterNext(ctx, ctx.edx, 15);
    decomp::ReturnCdecl(ctx);
}

// the list in edx, the key's address on the stack (removed by the callee)
DECOMP_FUNC(00013DF0) {
    ctx.eax = decomp::KeyList_Contains(ctx, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the table in eax
DECOMP_FUNC(00014780) {
    decomp::HandleTable256_Init(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// dst in eax, src in ecx
DECOMP_FUNC(00015190) {
    decomp::BitSet256_Complement(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

