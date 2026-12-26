// The MMX instructions of the game's video decoder, on the eight-byte registers of X86Context: one small function an
// instruction, named after what it does to the lanes (W: four words, D: two double words, B: eight bytes; S: signed
// saturation, US: unsigned saturation). A file using them says `using namespace decomp::mmx;`.
#pragma once
#include "decomp/decomp.h"

namespace decomp::mmx {

inline uint64_t R64(uint32_t a) { return kernel::G<uint64_t>(a); }           // movq mm, [a]
inline void W64(uint32_t a, uint64_t v) { kernel::G<uint64_t>(a) = v; }      // movq [a], mm

inline int32_t Word(uint64_t v, int i) { return int16_t(v >> (16 * i)); }    // lane i, signed
inline int32_t Dword(uint64_t v, int i) { return int32_t(v >> (32 * i)); }
inline uint64_t ToWord(int32_t v, int i) { return uint64_t(uint16_t(v)) << (16 * i); }
inline uint64_t ToDword(int64_t v, int i) { return uint64_t(uint32_t(v)) << (32 * i); }
inline int32_t Clamp(int32_t v, int32_t low, int32_t high) { return v < low ? low : v > high ? high : v; }

inline uint64_t AddD(uint64_t a, uint64_t b) { return ToDword(int64_t(Dword(a, 0)) + Dword(b, 0), 0) | ToDword(int64_t(Dword(a, 1)) + Dword(b, 1), 1); }  // paddd
inline uint64_t SubD(uint64_t a, uint64_t b) { return ToDword(int64_t(Dword(a, 0)) - Dword(b, 0), 0) | ToDword(int64_t(Dword(a, 1)) - Dword(b, 1), 1); }  // psubd
inline uint64_t SarD(uint64_t a, int n) { return ToDword(Dword(a, 0) >> n, 0) | ToDword(Dword(a, 1) >> n, 1); }  // psrad, n < 32

inline uint64_t AddSW(uint64_t a, uint64_t b) {  // paddsw
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= ToWord(Clamp(Word(a, i) + Word(b, i), -0x8000, 0x7FFF), i);
    return r;
}
inline uint64_t SubSW(uint64_t a, uint64_t b) {  // psubsw
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= ToWord(Clamp(Word(a, i) - Word(b, i), -0x8000, 0x7FFF), i);
    return r;
}
inline uint64_t SubUSB(uint64_t a, uint64_t b) {  // psubusb
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t x = a >> i & 0xFF, y = b >> i & 0xFF;
        if (x > y) r |= (x - y) << i;
    }
    return r;
}
inline uint64_t MulHW(uint64_t a, uint64_t b) {  // pmulhw: the high word of each product
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= ToWord((Word(a, i) * Word(b, i)) >> 16, i);
    return r;
}
inline uint64_t MaddWD(uint64_t a, uint64_t b) {  // pmaddwd: products of the words added in pairs
    uint64_t r = 0;
    for (int i = 0; i < 2; i++)
        r |= ToDword(int64_t(Word(a, 2 * i)) * Word(b, 2 * i) + int64_t(Word(a, 2 * i + 1)) * Word(b, 2 * i + 1), i);
    return r;
}
inline uint64_t ShlW(uint64_t a, int n) {  // psllw, n < 16
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= ToWord(Word(a, i) * (1 << n), i);
    return r;
}
inline uint64_t ShrW(uint64_t a, int n) {  // psrlw, n < 16
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 16) r |= ((a >> i & 0xFFFF) >> n) << i;
    return r;
}
inline uint64_t SarW(uint64_t a, int n) {  // psraw, n < 16
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= ToWord(Word(a, i) >> n, i);
    return r;
}
inline uint64_t PackSSDW(uint64_t a, uint64_t b) {  // packssdw: a's two double words, then b's, as signed words
    const auto w = [](int32_t v) { return Clamp(v, -0x8000, 0x7FFF); };
    return ToWord(w(Dword(a, 0)), 0) | ToWord(w(Dword(a, 1)), 1) | ToWord(w(Dword(b, 0)), 2) | ToWord(w(Dword(b, 1)), 3);
}
inline uint64_t PackUSWB(uint64_t a, uint64_t b) {  // packuswb: a's four words, then b's, as unsigned bytes
    uint64_t r = 0;
    for (int i = 0; i < 4; i++)
        r |= uint64_t(Clamp(Word(a, i), 0, 255)) << (8 * i) | uint64_t(Clamp(Word(b, i), 0, 255)) << (8 * i + 32);
    return r;
}
inline uint64_t UnpackLBW(uint64_t a, uint64_t b) {  // punpcklbw: the low four bytes of a and b in turn
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= (a >> (8 * i) & 0xFF) << (16 * i) | (b >> (8 * i) & 0xFF) << (16 * i + 8);
    return r;
}
inline uint64_t UnpackHBW(uint64_t a, uint64_t b) { return UnpackLBW(a >> 32, b >> 32); }  // punpckhbw
inline uint64_t ShufW(uint64_t a, uint32_t order) {  // pshufw: word i of the result is word (order >> 2i) & 3 of a
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= (a >> (16 * (order >> (2 * i) & 3)) & 0xFFFF) << (16 * i);
    return r;
}

}  // namespace decomp::mmx
