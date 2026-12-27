// The adds, multiplies, subtracts and divides of SSE and x87 with the CPU's choice of NaN. When both operands are NaN
// one of them comes out: for SSE the first, for x87 the one with the larger significand. The host compiler treats + and
// * as commutable, so a plain a + b may give either.
#pragma once

#include <cstdint>
#include <cstring>

#include "kernel/kernel.h"
#include "x86_recomp_shared.h"

namespace decomp::regs {

// addss, mulss
inline float AddSS(float a, float b) {
    __asm__("addss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float MulSS(float a, float b) {
    __asm__("mulss %1, %0" : "+x"(a) : "x"(b));
    return a;
}

// addps, mulps: a = a op b in all four lanes
using V4 [[gnu::vector_size(16)]] = float;
inline void AddPS(X86Xmm& a, const X86Xmm& b) {
    V4 x, y;
    std::memcpy(&x, &a, 16), std::memcpy(&y, &b, 16);
    __asm__("addps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
}
inline void MulPS(X86Xmm& a, const X86Xmm& b) {
    V4 x, y;
    std::memcpy(&x, &a, 16), std::memcpy(&y, &b, 16);
    __asm__("mulps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
}

// a signaling NaN in memory: an x87 instruction that reads it as its operand prefers the quiet NaN in the register
inline bool IsSNaN(uint32_t w) { return (w & 0x7FC00000u) == 0x7F800000u && (w & 0x3FFFFFu); }
inline bool IsSNaN(uint64_t w) { return (w & 0x7FF8000000000000u) == 0x7FF0000000000000u && (w & 0x7FFFFFFFFFFFFu); }
// fld of a float or a double in memory: the CPU makes a signaling NaN quiet. A plain double(float) that is stored as a float
// again is folded away by the host compiler, and the NaN stays signaling
inline double LdF(uint32_t ea) {
    uint32_t w = kernel::G<uint32_t>(ea);
    if (IsSNaN(w)) w |= 0x400000u;
    float f;
    std::memcpy(&f, &w, 4);
    return double(f);
}
inline double LdD(uint32_t ea) {
    uint64_t w = kernel::G<uint64_t>(ea);
    if (IsSNaN(w)) w |= uint64_t(1) << 51;
    double d;
    std::memcpy(&d, &w, 8);
    return d;
}
// the NaN of two that comes out: the larger significand, of two equal ones the positive one
inline double X87NaN(double d, double s, bool snan) {
    if (snan) return d;
    uint64_t a, b;
    std::memcpy(&a, &d, 8), std::memcpy(&b, &s, 8);
    const uint64_t m = (uint64_t(1) << 52) - 1;
    if ((a & m) != (b & m)) return (a & m) > (b & m) ? d : s;
    return a >> 63 ? s : d;
}
inline bool BothNaN(double d, double s) { return d != d && s != s; }
// fadd, fmul, fsub, fsubr, fdiv, fdivr of the register d and the operand s (snan: s is a signaling NaN in memory)
inline double X87Add(double d, double s, bool snan = false) { return BothNaN(d, s) ? X87NaN(d, s, snan) : d + s; }
inline double X87Mul(double d, double s, bool snan = false) { return BothNaN(d, s) ? X87NaN(d, s, snan) : d * s; }
inline double X87Sub(double d, double s, bool snan = false) { return BothNaN(d, s) ? X87NaN(d, s, snan) : d - s; }
inline double X87SubR(double d, double s, bool snan = false) { return BothNaN(d, s) ? X87NaN(d, s, snan) : s - d; }
inline double X87Div(double d, double s, bool snan = false) { return BothNaN(d, s) ? X87NaN(d, s, snan) : d / s; }
inline double X87DivR(double d, double s, bool snan = false) { return BothNaN(d, s) ? X87NaN(d, s, snan) : s / d; }

}  // namespace decomp::regs
namespace decomp {
using regs::AddPS, regs::AddSS, regs::IsSNaN, regs::LdD, regs::LdF, regs::MulPS, regs::MulSS;
using regs::X87Add, regs::X87Div, regs::X87DivR, regs::X87Mul, regs::X87Sub, regs::X87SubR;
}  // namespace decomp
