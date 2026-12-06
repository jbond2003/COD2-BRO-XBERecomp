// The common engine's small container helpers, most of them the C++ library's code built into the game: the red-black
// tree of std::map and std::set (rotations, an iterator stepped forward or back, a subtree's first and last node; the
// trees differ only in where a node keeps its "is the head" byte), bit sets of 256 and 512 bits and their iterators,
// a handle table's reset, a key list's search, word copies, a 32-byte hash compare, a vector of strings' size, a 64-bit
// mask's words unpacked, small vector helpers (a test for zero, a copy, a scale) and the identity matrix, the library's
// word fills and copies, and a box grown by a point lane by lane; the dynamic arrays' push, resizes and filled
// allocation, the pointer vector's push and resize, std::list's clear and head node and a range of std::string
// destroyed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <algorithm>
#include <cmath>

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

// a 16-byte load into an SSE register (movaps)
void Load(X86Xmm& x, uint32_t addr) {
    for (int i = 0; i < 4; i++) x.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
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

// Vec3_IsNonZero: 1 when any of a vector's three floats differs from 0.0 (0x00922eb8) or is not a number, else 0;
// xmm0 the zero and xmm1 the last float read (movss loads), as the game leaves them
uint32_t Vec3_IsNonZero(X86Context& c, uint32_t v) {
    const float zero = g(0x00922EB8);
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = zero;
    for (uint32_t i = 0; i < 3; i++) {
        const float x = at<float>(v, i * 4);
        c.xmm[1].f[0] = x;
        if (!(x == zero)) return 1;
    }
    return 0;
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

// HandleBits512_Invert: a 512-bit set's every bit inverted from src into dst; ecx 0 (rep movsd), as the game leaves
// it
void HandleBits512_Invert(X86Context& c, uint32_t dst, uint32_t src) {
    InvertWords(dst, src, 16);
    c.ecx = 0;
}

// std::copy_backward of words: [first, last) copied to end at dest, the last word first; returns the copy's start.
// ecx first (when anything is copied), as the game leaves it
uint32_t std_CopyBackward4_2(X86Context& c, uint32_t first, uint32_t last, uint32_t dest) {
    if (first == last) return dest;
    while (last != first) {
        last -= 4;
        dest -= 4;
        at<uint32_t>(dest, 0) = at<uint32_t>(last, 0);
    }
    c.ecx = last;
    return dest;
}

// HashStr_Equals: whether two 32-byte hashes match, word by word; in al, eax's other bytes from the place reached in
// a. ecx b - a and edx the words that matched, as the game leaves them
uint32_t HashStr_Equals(X86Context& c, uint32_t a, uint32_t b) {
    c.ecx = b - a;
    for (uint32_t i = 0; i < 8; i++) {
        c.edx = i;
        if (at<uint32_t>(a, i * 4) != at<uint32_t>(a + c.ecx, i * 4)) return (a + i * 4) & ~0xFFu;
    }
    c.edx = 8;
    return LowByte(a + 32, 1);
}

// Array48_GetOrFirst: an array's element (48 bytes each, count +0, data +4) by index, the first when the index is out
// of range (unsigned); edx the data, as the game leaves it
uint32_t Array48_GetOrFirst(X86Context& c, uint32_t index, uint32_t array) {
    if (index >= at<uint32_t>(array, 0)) index = 0;
    c.edx = at<uint32_t>(array, 4);
    return index * 48 + c.edx;
}

// std_vector_string_Size: the number of strings (28 bytes each) in a vector (first +4, last +8): 0 when it has none
// allocated; else the bytes divided by 28 (the game's multiply by 0x92492493). ecx the bytes and edx the quotient
// before its sign is added, as the game leaves them
uint32_t std_vector_string_Size(X86Context& c, uint32_t v) {
    const uint32_t first = at<uint32_t>(v, 4);
    if (!first) return 0;
    const int32_t bytes = Wrap(at<uint32_t>(v, 8) - first);
    const int64_t prod = int64_t(int32_t(0x92492493u)) * bytes;
    const int32_t q = Wrap(uint32_t(uint64_t(prod) >> 32) + uint32_t(bytes)) >> 4;
    c.ecx = uint32_t(bytes);
    c.edx = uint32_t(q);
    return uint32_t(q) + (uint32_t(q) >> 31);
}

// Matrix_Identity: a 4x4 matrix set from the constant rows at 0x0082e160, 0x0082e170 and 0x0082e180 each scaled by the
// float at 0x0082e140 (one SSE multiply per lane), and the row at 0x0082e290 copied as the last. eax the last row,
// ecx and edx its last two words, xmm0 the third row and xmm1 the scale in every lane, as the game leaves them
void Matrix_Identity(X86Context& c, uint32_t out) {
    const float s = g(0x0082E140);
    const uint32_t rows[3] = {0x0082E160, 0x0082E170, 0x0082E180};
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t i = 0; i < 4; i++) {
            const float v = at<float>(rows[r], i * 4) * s;
            at<float>(out, r * 0x10 + i * 4) = v;
            c.xmm[0].f[i] = v;
        }
    }
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(out, 0x30 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
        c.xmm[1].f[i] = s;
    }
    c.eax = out + 0x30;
    c.ecx = title_global<uint32_t>(0x0082E298);
    c.edx = title_global<uint32_t>(0x0082E29C);
}


// Vec3A_CopyXYZ: an aligned vector's x, y and z copied from src, its fourth word kept. eax dst, ecx src's fourth word,
// edx its z, xmm0 the kept word and xmm1 src's four words, as the game leaves them
void Vec3A_CopyXYZ(X86Context& c, uint32_t dst, uint32_t src) {
    const uint32_t w = at<uint32_t>(dst, 0xC);
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].u[0] = w;
    for (uint32_t i = 0; i < 4; i++) c.xmm[1].u[i] = at<uint32_t>(src, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dst, i * 4) = c.xmm[1].u[i];
    at<uint32_t>(dst, 0xC) = w;
    c.eax = dst, c.ecx = c.xmm[1].u[3], c.edx = c.xmm[1].u[2];
}

// Vec3_Scale: out set to the vector (x, y, z, passed by value) times s; the game also writes s back into its own
// argument slot. eax and ecx out, edx z * s and xmm0 z * s, as the game leaves them
void Vec3_Scale(X86Context& c, uint32_t args) {
    const uint32_t out = at<uint32_t>(args, 0);
    const float s = at<float>(args, 0x10);
    at<float>(args, 0x10) = s;
    const float x = at<float>(args, 4) * s;
    const float y = at<float>(args, 8) * s;
    const float z = at<float>(args, 0xC) * s;
    at<float>(out, 0) = x;
    at<float>(out, 4) = y;
    at<float>(out, 8) = z;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = z;
    c.eax = c.ecx = out, c.edx = Bits(z);
}

// Vec3A_Normalize (and its copy Vec3A_NormalizeDup, with its own constants): the aligned four-float vector v times
// one over its length into out (all four lanes; the length from x, y, z), the length's reciprocal square root refined
// by one Newton step (r * (half - r * r * len2) * scale, constants at half, scale); a length of exactly zero (zero)
// gives the lanes of fallback as the factor instead. abs is the mask of the sign bits cleared from the squares. eax
// out, ecx and edx the factor's third and fourth lanes, xmm0..xmm4 as the game leaves them
struct NormalizeConsts {
    uint32_t abs, half, scale, fallback;
};
void Vec3A_Normalize(X86Context& c, uint32_t out, uint32_t v, const NormalizeConsts& k) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    X86Xmm& x3 = c.xmm[3];
    X86Xmm& x4 = c.xmm[4];
    for (int i = 0; i < 4; i++) x2.u[i] = at<uint32_t>(v, uint32_t(i) * 4);
    for (int i = 0; i < 4; i++) x0.f[i] = x2.f[i] * x2.f[i];
    const uint32_t sq1 = x0.u[1], sq2 = x0.u[2];
    for (int i = 0; i < 4; i++) x1.u[i] = sq2, x3.u[i] = sq1;
    const float sum = x0.f[0] + x3.f[0];
    x0.f[0] = sum + x1.f[0];
    for (int i = 1; i < 4; i++) x1.u[i] = 0;
    x1.u[0] = x0.u[0];
    uint32_t factor[4];
    if (x1.f[0] == g(0x0083EAFC)) {
        for (int i = 0; i < 4; i++) factor[i] = at<uint32_t>(k.fallback, uint32_t(i) * 4);
    } else {
        for (int i = 0; i < 4; i++) x1.u[i] = ~at<uint32_t>(k.abs, uint32_t(i) * 4) & x0.u[i];
        for (int i = 0; i < 4; i++) x3.u[i] = at<uint32_t>(k.scale, uint32_t(i) * 4);
        const float r = 1.0f / std::sqrt(x1.f[0]);
        x0 = x1;
        x0.f[0] = r;
        x4 = x0;
        const float rr = r * r;
        x4.f[0] = rr * x1.f[0];
        for (int i = 0; i < 4; i++) x1.u[i] = at<uint32_t>(k.half, uint32_t(i) * 4);
        const float d = x1.f[0] - x4.f[0];
        const float dr = d * r;
        x1.f[0] = dr * x3.f[0];
        for (int i = 0; i < 4; i++) factor[i] = x1.u[i];
    }
    for (int i = 0; i < 4; i++) x0.u[i] = factor[i], x1.u[i] = factor[0];
    for (int i = 0; i < 4; i++) x2.f[i] = x2.f[i] * x1.f[i];
    for (int i = 0; i < 4; i++) at<uint32_t>(out, uint32_t(i) * 4) = x2.u[i];
    c.eax = out, c.ecx = factor[2], c.edx = factor[3];
}

// BitMask64_Unpack: for each set bit of a 64-bit mask (low word, high word) the next word from src written to out at
// that bit's place; the game steps src in its own argument slot (args +0xc). eax 0 and ecx:edx the bit past the last
// one looked at, as the game leaves them
void BitMask64_Unpack(X86Context& c, uint32_t args) {
    uint32_t out = at<uint32_t>(args, 0);
    uint64_t mask = uint64_t(at<uint32_t>(args, 4)) | uint64_t(at<uint32_t>(args, 8)) << 32;
    uint64_t bit = 1;
    while (mask) {
        if (mask & bit) {
            mask &= ~bit;
            const uint32_t src = at<uint32_t>(args, 0xC);
            at<uint32_t>(out, 0) = at<uint32_t>(src, 0);
            at<uint32_t>(args, 0xC) = src + 4;
        }
        bit <<= 1;
        out += 4;
    }
    c.eax = 0, c.ecx = uint32_t(bit), c.edx = uint32_t(bit >> 32);
}

// std::fill of words: [first, last) set to *value. eax and ecx last, edx value when anything is filled
void std_Fill4(X86Context& c, uint32_t first, uint32_t last, uint32_t value) {
    c.eax = first, c.ecx = last;
    if (first == last) return;
    c.edx = value;
    for (; c.eax != last; c.eax += 4) at<uint32_t>(c.eax, 0) = at<uint32_t>(value, 0);
}

// std::copy_backward of words (first, last and dest on the stack): returns the copy's start in eax; ecx first and edx
// first too when anything is copied, else ecx last and edx first
uint32_t std_CopyBackward4(X86Context& c, uint32_t first, uint32_t last, uint32_t dest) {
    c.ecx = last, c.edx = first;
    while (c.ecx != first) {
        const uint32_t v = at<uint32_t>(c.ecx, uint32_t(-4));
        c.ecx -= 4;
        dest -= 4;
        at<uint32_t>(dest, 0) = v;
    }
    return dest;
}

// std::uninitialized_copy of words: [first, last) to dest (no stores through a null dest, which still moves on);
// returns dest's end. ecx last and edx last
uint32_t std_UninitializedCopy4(X86Context& c, uint32_t first, uint32_t last, uint32_t dest) {
    c.ecx = first, c.edx = last;
    while (c.ecx != last) {
        if (dest != 0) at<uint32_t>(dest, 0) = at<uint32_t>(c.ecx, 0);
        c.ecx += 4;
        dest += 4;
    }
    return dest;
}

// std::uninitialized_fill_n of words: count words at dest set to *value (no stores through a null dest); returns
// dest's end, or 0 for no words. ecx 0 and edx value when anything is filled
uint32_t std_UninitializedFillN4(X86Context& c, uint32_t dest, uint32_t count, uint32_t value) {
    if (count == 0) return 0;
    c.edx = value;
    for (c.ecx = count; c.ecx != 0; c.ecx--) {
        if (dest != 0) at<uint32_t>(dest, 0) = at<uint32_t>(value, 0);
        dest += 4;
    }
    return dest;
}

// Bounds_AddPointSplit: mins (ecx) = minps(mins, p) and maxs (eax) = maxps(maxs, p) for the point p (all three 16
// bytes, aligned) lane by lane, as the SSE instructions do (p's lane when either is NaN or they are equal); xmm0 p and
// xmm1 the new maxs, as the game leaves them
void Bounds_AddPointSplit(X86Context& c, uint32_t mins, uint32_t maxs, uint32_t p) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    Load(x0, p);
    Load(x1, mins);
    for (int i = 0; i < 4; i++) if (!(x1.f[i] < x0.f[i])) x1.u[i] = x0.u[i];
    for (int i = 0; i < 4; i++) at<uint32_t>(mins, uint32_t(i) * 4) = x1.u[i];
    Load(x0, p);
    Load(x1, maxs);
    for (int i = 0; i < 4; i++) if (!(x1.f[i] > x0.f[i])) x1.u[i] = x0.u[i];
    for (int i = 0; i < 4; i++) at<uint32_t>(maxs, uint32_t(i) * 4) = x1.u[i];
    c.edx = p;
}


// ---- the dynamic arrays (data +0, capacity +4, count +8): grown, resized and pushed onto ----
namespace {

constexpr uint32_t kScrAlloc = 0x002FB3D0;          // Scr_Alloc(size, alignment): the small heap, else the script heap
constexpr uint32_t kScrFree = 0x002F5E10;           // Scr_Free(block)
constexpr uint32_t kAllocIntsZeroed = 0x0001B660;   // DynArray_AllocIntsZeroed(ecx; count, ...)
constexpr uint32_t kAllocIntFill = 0x0017AC00;      // DynArray_AllocInt_FillUndefined(ecx; count)
constexpr uint32_t kSmallHeap = 0x0095F4A4;         // the script small heap's address
constexpr uint32_t kScriptHeap = 0x0095F4A0;        // the script heap's address
constexpr uint32_t kSmallHeapOwns = 0x00044960;     // SmallHeap_Owns(ecx; block)
constexpr uint32_t kSmallHeapFree = 0x00044910;     // SmallHeap_Free(ecx; block)
constexpr uint32_t kHeapFreeIn = 0x00042E30;        // Heap_FreeIn(ecx heap; block)
constexpr uint32_t kMemAlignedAlloc = 0x00093950;   // Mem_AlignedAlloc(size, alignment, flags)
constexpr uint32_t kMemAlignedFree = 0x000939B0;
constexpr uint32_t kUndefinedInt = 0x00922EC0;      // the value new int slots get
constexpr uint32_t kUndefinedByte = 0x00922ED0;     // the value new byte slots get

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them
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

uint32_t WithLowByte(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// the first min(count, n) words (or bytes) of an array copied to dest (the game's loop: ecx left at the bound, edx
// or dl at the last value copied); eax the index at the end
void CopyHead(X86Context& c, uint32_t array, uint32_t dest, uint32_t n, uint32_t size) {
    uint32_t i = 0;
    for (;;) {
        c.ecx = std::min(at<uint32_t>(array, 8), n);
        if (i >= c.ecx) break;
        if (size == 4) {
            c.edx = at<uint32_t>(at<uint32_t>(array, 0), i * 4);
            at<uint32_t>(dest, i * 4) = c.edx;
        } else {
            c.edx = WithLowByte(c.edx, at<uint8_t>(at<uint32_t>(array, 0), i));
            at<uint8_t>(dest, i) = uint8_t(c.edx);
        }
        i++;
    }
    c.eax = i;
}

// the array's old data given back to Scr_Free (when there is any), then the new data and capacity set
void ReplaceData(X86Context& c, uint32_t array, uint32_t data, uint32_t capacity) {
    c.eax = at<uint32_t>(array, 0);
    if (c.eax != 0) CallScratch(kScrFree, {}, {c.eax});
    at<uint32_t>(array, 4) = capacity;
    at<uint32_t>(array, 0) = data;
}

// DynArray_PushBack: a word added at the end (the value read through a pointer), the array grown to count + 4 first
// when full (its old data back to the small heap or the script heap)
void DynArray_PushBack(X86Context& c, uint32_t array, uint32_t value_ptr) {
    if (at<uint32_t>(array, 8) >= at<uint32_t>(array, 4)) {
        const uint32_t count = at<uint32_t>(array, 8);
        const uint32_t data = CallScratch(kAllocIntsZeroed, {{&X86Context::ecx, array}}, {count + 4, count + 1});
        for (uint32_t i = 0; i < at<uint32_t>(array, 8); i++) {
            at<uint32_t>(data, i * 4) = at<uint32_t>(at<uint32_t>(array, 0), i * 4);
        }
        if (const uint32_t old = at<uint32_t>(array, 0); old != 0) {
            if ((CallScratch(kSmallHeapOwns, {{&X86Context::ecx, title_global<uint32_t>(kSmallHeap)}}, {old}) & 0xFF) != 0) {
                CallScratch(kSmallHeapFree, {{&X86Context::ecx, title_global<uint32_t>(kSmallHeap)}}, {old});
            } else {
                CallScratch(kHeapFreeIn, {{&X86Context::ecx, title_global<uint32_t>(kScriptHeap)}}, {old});
            }
        }
        at<uint32_t>(array, 0) = data;
        at<uint32_t>(array, 4) = count + 4;
    }
    c.eax = at<uint32_t>(array, 8);
    c.edx = at<uint32_t>(value_ptr, 0);
    c.ecx = at<uint32_t>(array, 0);
    at<uint32_t>(c.ecx, c.eax * 4) = c.edx;
    at<uint32_t>(array, 8)++;
}

// DynArray_ResizeInt: the count set to n: new slots set to the undefined value; past the capacity, new data of the
// given capacity (filled), the old words copied over and the old data freed
void DynArray_ResizeInt(X86Context& c, uint32_t array, uint32_t n, uint32_t capacity) {
    if (n > at<uint32_t>(array, 4)) {
        const uint32_t data = CallScratch(kAllocIntFill, {{&X86Context::ecx, array}}, {capacity});
        CopyHead(c, array, data, n, 4);
        ReplaceData(c, array, data, capacity);
    } else {
        c.eax = at<uint32_t>(array, 8);
        if (n > c.eax) {
            c.eax = at<uint32_t>(array, 0) + c.eax * 4;
            c.ecx = at<uint32_t>(array, 0) + n * 4;
            for (; c.eax != c.ecx; c.eax += 4) {
                c.edx = title_global<uint32_t>(kUndefinedInt);
                at<uint32_t>(c.eax, 0) = c.edx;
            }
        }
    }
    at<uint32_t>(array, 8) = n;
}

// DynArray_ResizeBytes: the same for a byte array: new data from Scr_Alloc, all of it set to the undefined byte
void DynArray_ResizeBytes(X86Context& c, uint32_t array, uint32_t n, uint32_t capacity) {
    if (n > at<uint32_t>(array, 4)) {
        const uint32_t data = CallScratch(kScrAlloc, {}, {capacity, 4});
        c.ecx = data + capacity;
        for (c.eax = data; c.eax != c.ecx; c.eax++) {
            c.edx = WithLowByte(c.edx, title_global<uint8_t>(kUndefinedByte));
            at<uint8_t>(c.eax, 0) = uint8_t(c.edx);
        }
        CopyHead(c, array, data, n, 1);
        ReplaceData(c, array, data, capacity);
    } else {
        c.eax = at<uint32_t>(array, 8);
        if (n > c.eax) {
            c.eax += at<uint32_t>(array, 0);
            c.ecx = at<uint32_t>(array, 0) + n;
            for (; c.eax != c.ecx; c.eax++) {
                c.edx = WithLowByte(c.edx, title_global<uint8_t>(kUndefinedByte));
                at<uint8_t>(c.eax, 0) = uint8_t(c.edx);
            }
        }
    }
    at<uint32_t>(array, 8) = n;
}

// DynArray_ResizeBytesNoFill: the count set to n, new data (unfilled) past the capacity; within it, the old count is
// left in the first argument's slot (the game's reuse of it)
void DynArray_ResizeBytesNoFill(X86Context& c, uint32_t array, uint32_t n, uint32_t capacity, uint32_t esp0) {
    if (n <= at<uint32_t>(array, 4)) {
        c.eax = at<uint32_t>(array, 8);
        at<uint32_t>(array, 8) = n;
        kernel::W32(esp0 + 4, c.eax);
        return;
    }
    const uint32_t data = CallScratch(kScrAlloc, {}, {capacity, 4});
    CopyHead(c, array, data, n, 1);
    ReplaceData(c, array, data, capacity);
    at<uint32_t>(array, 8) = n;
}

// DynArray_AllocInt_FillUndefined: count words from Scr_Alloc, each set to the undefined value
uint32_t DynArray_AllocInt_FillUndefined(X86Context& c, uint32_t count) {
    const uint32_t data = CallScratch(kScrAlloc, {}, {count * 4, 4});
    c.edx = data + count * 4;
    for (c.ecx = data; c.ecx != c.edx; c.ecx += 4) at<uint32_t>(c.ecx, 0) = title_global<uint32_t>(kUndefinedInt);
    return data;
}

// a pointer vector (data +0, capacity +4, count +8, signed) given new data of a capacity from Mem_AlignedAlloc, its
// pointers copied over and the old data freed
void PtrVector_Grow(X86Context& c, uint32_t vec, uint32_t capacity) {
    const uint32_t data = CallScratch(kMemAlignedAlloc, {}, {capacity * 4, 4, 0});
    c.eax = 0;
    for (int32_t i = 0; i < int32_t(at<uint32_t>(vec, 8)); i++) {
        c.edx = at<uint32_t>(at<uint32_t>(vec, 0), uint32_t(i) * 4);
        at<uint32_t>(data, uint32_t(i) * 4) = c.edx;
        c.eax = uint32_t(i + 1);
    }
    c.ecx = at<uint32_t>(vec, 8);
    c.eax = at<uint32_t>(vec, 0);
    if (c.eax != 0) {
        CallScratch(kMemAlignedFree, {}, {c.eax});
        at<uint32_t>(vec, 0) = 0;
    }
    at<uint32_t>(vec, 0) = data;
    at<uint32_t>(vec, 4) = capacity;
}

// PtrVector_PushBack: a pointer added at the end (read through a pointer); a full vector grown by 1 while it holds
// up to 3, else by 4
void PtrVector_PushBack(X86Context& c, uint32_t vec, uint32_t value_ptr) {
    const int32_t count = int32_t(at<uint32_t>(vec, 8));
    if (count >= int32_t(at<uint32_t>(vec, 4))) PtrVector_Grow(c, vec, uint32_t(count > 3 ? count + 4 : count + 1));
    c.eax = at<uint32_t>(vec, 8);
    c.edx = at<uint32_t>(value_ptr, 0);
    c.ecx = at<uint32_t>(vec, 0);
    at<uint32_t>(c.ecx, c.eax * 4) = c.edx;
    at<uint32_t>(vec, 8)++;
}

// PtrVector_Resize: the count set to n, the vector grown to exactly n past its capacity (ecx: the old count when it
// fits, else as it was)
void PtrVector_Resize(X86Context& c, uint32_t vec, uint32_t n) {
    if (int32_t(n) <= int32_t(at<uint32_t>(vec, 4))) {
        c.eax = at<uint32_t>(vec, 8);
        at<uint32_t>(vec, 8) = n;
        c.ecx = c.eax;
        return;
    }
    const uint32_t ecx = c.ecx;
    PtrVector_Grow(c, vec, n);
    at<uint32_t>(vec, 8) = n;
    c.ecx = ecx;
}

}  // namespace
}  // namespace decomp

// the array in ecx, the value's pointer on the stack (removed by the function)
DECOMP_FUNC(00015B50) {
    decomp::DynArray_PushBack(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the array in ecx; the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(0017B9A0) {
    decomp::DynArray_ResizeInt(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

DECOMP_FUNC(0017BAA0) {
    decomp::DynArray_ResizeBytes(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

DECOMP_FUNC(0017BF40) {
    decomp::DynArray_ResizeBytesNoFill(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the count on the stack (removed by the function); ecx not used
DECOMP_FUNC(0017AC00) {
    ctx.eax = decomp::DynArray_AllocInt_FillUndefined(ctx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the vector in esi, the value's pointer on the stack (removed by the function)
DECOMP_FUNC(000138C0) {
    decomp::PtrVector_PushBack(ctx, ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the vector in esi, the count in ebx
DECOMP_FUNC(00013970) {
    decomp::PtrVector_Resize(ctx, ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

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

// the vector in ecx
DECOMP_FUNC(00013E30) {
    ctx.eax = decomp::Vec3_IsNonZero(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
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

// dst in eax, src in edx
DECOMP_FUNC(00020990) {
    decomp::HandleBits512_Invert(ctx, ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// first in edx, last in ecx, the destination's end in eax
DECOMP_FUNC(0001B640) {
    ctx.eax = decomp::std_CopyBackward4_2(ctx, ctx.edx, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// a in ecx, b on the stack (removed by the callee)
DECOMP_FUNC(0001B8F0) {
    ctx.eax = decomp::HashStr_Equals(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the index in eax, the array in ecx
DECOMP_FUNC(0001EDB0) {
    ctx.eax = decomp::Array48_GetOrFirst(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx
DECOMP_FUNC(0001F340) {
    ctx.eax = decomp::std_vector_string_Size(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the matrix on the stack
DECOMP_FUNC(0001C140) {
    decomp::Matrix_Identity(ctx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
// dst in ecx, src on the stack (removed by the callee)
DECOMP_FUNC(0002B950) {
    decomp::Vec3A_CopyXYZ(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// out, x, y, z and the scale on the stack
DECOMP_FUNC(0011FD80) {
    decomp::Vec3_Scale(ctx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// out, the mask's low and high words and src on the stack
DECOMP_FUNC(000C3B40) {
    decomp::BitMask64_Unpack(ctx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// out and v on the stack
DECOMP_FUNC(00029AA0) {
    decomp::Vec3A_Normalize(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), {0x0082E620, 0x0082E660, 0x0082E670, 0x0082E6A0});
    decomp::ReturnCdecl(ctx);
}

// Vec3A_NormalizeDup: out and v on the stack
DECOMP_FUNC(000B88C0) {
    decomp::Vec3A_Normalize(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), {0x007CD5F0, 0x007CD630, 0x007CD640, 0x007CD670});
    decomp::ReturnCdecl(ctx);
}

// std_Fill4: first, last and the value's address on the stack
DECOMP_FUNC(0017B630) {
    decomp::std_Fill4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_CopyBackward4: first, last and dest on the stack
DECOMP_FUNC(0017B650) {
    ctx.eax = decomp::std_CopyBackward4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_UninitializedCopy4: first, last and dest on the stack
DECOMP_FUNC(0017BBB0) {
    ctx.eax = decomp::std_UninitializedCopy4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_UninitializedFillN4: dest, the count and the value's address on the stack
DECOMP_FUNC(0017C180) {
    ctx.eax = decomp::std_UninitializedFillN4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_vector_UfillN4: std_UninitializedFillN4 of dest, the count and the value's address on the stack (removed by the
// function); returns dest + count words whatever it returned
DECOMP_FUNC(0017CBE0) {
    using decomp::Arg;
    ctx.ecx = Arg(ctx, 2);  // the game's last mov ecx before the call: kept when nothing is filled
    decomp::std_UninitializedFillN4(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.eax = Arg(ctx, 0) + Arg(ctx, 1) * 4;
    ctx.esp += 0x10;
}

// Bounds_AddPointSplit: mins in ecx, maxs in eax, the point on the stack
DECOMP_FUNC(0029EA20) {
    decomp::Bounds_AddPointSplit(ctx, ctx.ecx, ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// ---- std::list's clear and head node, and a range of std::string destroyed ----
namespace {

constexpr uint32_t kZFree = 0x000428D0;

// std_list_Clear: a list's nodes (head +4, size +8) freed, the head linked to itself and the size 0; eax and ecx
// left at the head
void std_list_Clear(X86Context& c, uint32_t list) {
    c.ecx = at<uint32_t>(list, 4);
    c.eax = at<uint32_t>(c.ecx, 0);
    at<uint32_t>(c.ecx, 0) = c.ecx;
    c.ecx = at<uint32_t>(list, 4);
    at<uint32_t>(c.ecx, 4) = c.ecx;
    at<uint32_t>(list, 8) = 0;
    if (c.eax == at<uint32_t>(list, 4)) return;
    do {
        const uint32_t next = at<uint32_t>(c.eax, 0);
        CallScratch(kZFree, {}, {c.eax});
        c.ecx = at<uint32_t>(list, 4);
        c.eax = next;
    } while (c.eax != c.ecx);
}

// std_list_BuyHead: a list's head node (0x18 bytes from Scr_Alloc) linked to itself
uint32_t std_list_BuyHead(X86Context& c) {
    const uint32_t node = CallScratch(kScrAlloc, {}, {0x18, 4});
    if (node != 0) at<uint32_t>(node, 0) = node;
    c.ecx = node + 4;
    if (c.ecx != 0) at<uint32_t>(c.ecx, 0) = node;
    return node;
}

// std_string_DestroyRange: each std::string (0x1c bytes) in [first, last) freed when it had a buffer of its own
// (capacity +0x18 at least 16) and made empty (capacity 15, size +0x14 0, text +4 "")
void std_string_DestroyRange(X86Context& c, uint32_t first, uint32_t last) {
    for (uint32_t s = first; s != last; s += 0x1C) {
        if (at<uint32_t>(s, 0x18) >= 0x10) {
            c.eax = at<uint32_t>(s, 4);
            CallScratch(kZFree, {}, {c.eax});
        }
        at<uint32_t>(s, 0x18) = 0x0F;
        at<uint32_t>(s, 0x14) = 0;
        at<uint8_t>(s, 4) = 0;
    }
}

}  // namespace
}  // namespace decomp

// the list in esi
DECOMP_FUNC(00015810) {
    decomp::std_list_Clear(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// std_list_Clear_2: the same, the list in ecx
DECOMP_FUNC(00028B00) {
    decomp::std_list_Clear(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0017BC80) {
    ctx.eax = decomp::std_list_BuyHead(ctx);
    decomp::ReturnCdecl(ctx);
}

// the first string in eax, the end in edi
DECOMP_FUNC(00023510) {
    decomp::std_string_DestroyRange(ctx, ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}
