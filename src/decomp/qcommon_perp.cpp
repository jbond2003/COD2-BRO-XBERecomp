// PerpendicularVector: a unit vector perpendicular to a given one.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm and x87 included), as the game's instructions do it.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it
void Raw(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

float F(uint32_t a) { return kernel::G<float>(a); }
void Ld(X86Context& c, int r, float v) {
    c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0;
    c.xmm[r].f[0] = v;
}

}  // namespace

// PerpendicularVector (src in eax, dst in esi): the axis of src's smallest absolute coordinate (the first of equal
// ones; compared on the x87 stack) projected onto the plane normal to src (tempvec - src * (src . tempvec) /
// (src . src)), then normalized (left as is when its length is 0). eax comes back with the last lahf's flags in ah.
void PerpendicularVector(X86Context& c) {
    X86Context& ctx = c;
    auto& x = c.xmm;
    const uint32_t esp0 = c.esp;
    const uint32_t l = esp0 - 0x20;  // the game's locals
    c.esp = l;
    const uint32_t src = c.eax, dst = c.esi;
    // the smallest coordinate
    c.edx = kernel::R32(src);
    Ld(c, 1, g(0x0083EB20));
    c.ecx = 0;
    float minelem = x[1].f[0];
    if (double(g(0x0083EB20)) > std::fabs(double(F(src)))) {
        c.ecx = c.edx;
        c.ecx = 0;
        minelem = std::fabs(F(src));
    }
    c.edx = kernel::R32(src + 4);
    if (double(minelem) > std::fabs(double(F(src + 4)))) {
        c.ecx = 1;
        minelem = std::fabs(F(src + 4));
    }
    c.edx = kernel::R32(src + 8);
    if (double(minelem) > std::fabs(double(F(src + 8)))) c.ecx = 2;
    // the axis projected onto the plane
    const uint32_t temp = l + 0x14;
    Ld(c, 3, F(src + 4));
    x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    Ld(c, 2, F(src + 8));
    kernel::W32(temp + 8, 0);
    kernel::W32(temp + 4, 0);
    kernel::W32(temp, 0);
    Ld(c, 0, F(src));
    x[0].f[0] = x[0].f[0] * x[0].f[0];
    x[4] = x[3];
    x[4].f[0] = x[4].f[0] * x[3].f[0];
    x[0].f[0] = x[0].f[0] + x[4].f[0];
    Ld(c, 4, F(src + 8));
    x[3] = x[2];
    x[3].f[0] = x[3].f[0] * x[2].f[0];
    x[0].f[0] = x[0].f[0] + x[3].f[0];
    Ld(c, 3, F(src + 4));
    kernel::G<float>(temp + c.ecx * 4) = x[1].f[0];
    Ld(c, 5, F(temp + 4));
    Ld(c, 6, F(temp + 8));
    Ld(c, 7, F(temp));
    x[1].f[0] = x[1].f[0] / x[0].f[0];
    Ld(c, 0, F(src + 4));
    x[0].f[0] = x[0].f[0] * x[5].f[0];
    x[2].f[0] = x[2].f[0] * x[6].f[0];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    Ld(c, 2, F(src));
    x[2].f[0] = x[2].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    Ld(c, 2, F(src));
    x[0].f[0] = x[0].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] * x[1].f[0];
    x[4].f[0] = x[4].f[0] * x[1].f[0];
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[4].f[0] = x[4].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[7].f[0] = x[7].f[0] - x[2].f[0];
    x[6].f[0] = x[6].f[0] - x[4].f[0];
    x[5].f[0] = x[5].f[0] - x[3].f[0];
    x[0] = x[7];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[1] = x[6];
    x[1].f[0] = x[1].f[0] * x[6].f[0];
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    x[1] = x[5];
    x[1].f[0] = x[1].f[0] * x[5].f[0];
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    const float d0 = x[7].f[0], d1 = x[5].f[0], d2 = x[6].f[0];
    kernel::G<float>(dst) = d0;
    kernel::G<float>(dst + 4) = d1;
    kernel::G<float>(dst + 8) = d2;
    // normalized
    x87_push(ctx, double(x[0].f[0]));
    Raw(0x0033ACF4);  // __CIsqrt
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    const double zero = g(0x0083EAFC);
    const bool u = std::isnan(len) || std::isnan(zero);
    const uint32_t zf = u || len == zero, cf = u || len < zero;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    if (!(zf && !u)) {
        Ld(c, 0, g(0x0083EB20));
        x[0].f[0] = x[0].f[0] / len;
        Ld(c, 1, d0);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst) = x[1].f[0];
        Ld(c, 1, d1);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst + 4) = x[1].f[0];
        Ld(c, 1, d2);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst + 8) = x[1].f[0];
    }
    c.esp = esp0 + 4;
}

}  // namespace decomp

// src in eax, dst in esi
DECOMP_FUNC(0029A230) { decomp::PerpendicularVector(ctx); }
