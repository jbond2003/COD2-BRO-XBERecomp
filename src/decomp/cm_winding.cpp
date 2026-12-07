// A winding checked (q3map's CheckWinding as this game has it): its points, area and range, each point on its plane,
// each edge long enough and every other point inside the edge's plane, an error for each that fails.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kComError = 0x002938F0;    // Com_Error(code, format, ...)
constexpr uint32_t kWindingArea = 0x002B2260;  // WindingArea(edi winding): xmm0
constexpr uint32_t kWindingPlane = 0x002B2340;  // WindingPlane(esi winding, edi normal, &dist)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;      // __CIsqrt: st0 in and out

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

float F(uint32_t a) { return kernel::G<float>(a); }

// Com_Error(ERR_DROP, format, a float as a double), the double pushed the way fld/fstp does
void ErrorWithFloat(uint32_t format, float v) {
    X86Context& c = *t_ctx;
    c.esp -= 8;
    kernel::G<double>(c.esp) = double(v);
    Raw(kComError, {1, format});
    c.esp += 8;
}

// sqrt through the game's C library of a float loaded on the x87 stack, the result stored as a float
float Sqrt(float v) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(v));
    Raw(kCrtSqrt, {});
    const float r = float(X87_ST(0));
    x87_pop(ctx);
    return r;
}

}  // namespace

// CheckWinding (the winding in eax): an error (Com_Error, ERR_DROP) for fewer than 3 points, an area under 1, a
// coordinate out of range, a point off the winding's plane, an edge shorter than ON_EPSILON or a point outside an
// edge's plane. eax, ecx, edx and xmm0 to xmm6 are left as the game leaves them (each step below is the game's
// instruction on the register named, a load clearing the upper lanes, arithmetic keeping them).
void CheckWinding(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    auto& x = c.xmm;
    const auto Ld = [&](int r, float v) { x[r].u[1] = x[r].u[2] = x[r].u[3] = 0, x[r].f[0] = v; };
    // the game's frame: ebp pushed, esp aligned to 8, 0x3c bytes of locals, ebx, esi, edi pushed
    const uint32_t base = (((esp0 - 4) & ~7u) - 0x3C) - 0xC;
    c.esp = base;
    const uint32_t w = c.eax;
    c.esi = w;
    c.eax = kernel::R32(w);
    if (int32_t(c.eax) < 3) Raw(kComError, {1, 0x00833E44, c.eax});  // "CheckWinding: %i points"
    c.edi = w;
    Raw(kWindingArea, {});
    const float area = x[0].f[0];
    Ld(1, g(0x0083EB20));
    if (x[1].f[0] > area) ErrorWithFloat(0x00833E2C, area);  // "CheckWinding: %f area"
    const uint32_t normal = base + 0x24, dist_at = base + 0x18;
    c.edi = normal;
    Raw(kWindingPlane, {dist_at});
    const float n0 = F(normal), n1 = F(normal + 4), n2 = F(normal + 8), dist = F(dist_at);
    c.eax = kernel::R32(w);
    uint32_t i = 0;
    if (int32_t(c.eax) > 0) {
        c.edi = w + 4;
        do {
            // the point's coordinates in range
            for (c.eax = 0; int32_t(c.eax) < 3; c.eax++) {
                const float v = F(c.edi + c.eax * 4);
                Ld(0, v);
                bool bad = v > g(0x0083EC04);
                if (!bad) {
                    Ld(0, g(0x0083EC00));
                    bad = x[0].f[0] > v;
                }
                if (bad) ErrorWithFloat(0x00833E10, v);  // "CheckFace: BOGUS_RANGE: %f"
            }
            // on the plane
            const float p0 = F(c.edi), p1 = F(c.edi + 4), p2 = F(c.edi + 8);
            c.ebx = i;
            c.ecx = kernel::R32(w);
            Ld(0, p2);
            x[0].f[0] = x[0].f[0] * n2;
            Ld(1, p1);
            x[1].f[0] = x[1].f[0] * n1;
            c.ebx++;
            c.eax = c.ebx == c.ecx ? 1 : 0;
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            Ld(1, n0);
            x[1].f[0] = x[1].f[0] * p0;
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            x[0].f[0] = x[0].f[0] - dist;
            Ld(1, g(0x0083EBFC));
            c.eax--;
            c.eax &= c.ebx;
            if (x[1].f[0] > x[0].f[0] || x[0].f[0] > g(0x0083EBF8))
                Raw(kComError, {1, 0x00833DF0});  // "CheckWinding: point off plane"
            // the edge to the next point and its length (compared on the x87 stack)
            c.ecx = c.eax * 3;
            const uint32_t next = w + c.ecx * 4 + 4;
            Ld(2, F(next + 8));
            x[2].f[0] = x[2].f[0] - p2;
            Ld(1, F(next + 4));
            x[1].f[0] = x[1].f[0] - p1;
            Ld(0, F(next));
            x[0].f[0] = x[0].f[0] - p0;
            c.eax = next;
            const float d0 = x[0].f[0], d1 = x[1].f[0], d2 = x[2].f[0];
            x[3] = x[2];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[2] = x[1];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[1] = x[0];
            x[3].f[0] = x[3].f[0] + x[2].f[0];
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[3].f[0] = x[3].f[0] + x[1].f[0];
            if (g(0x0083EBF8) > Sqrt(x[3].f[0])) Raw(kComError, {1, 0x00833DD0});  // "CheckWinding: degenerate edge"
            // the edge's plane: the edge crossed with the normal, normalized
            Ld(4, d2);
            Ld(2, d1);
            Ld(5, n2);
            Ld(6, n1);
            Ld(3, d0);
            x[1] = x[2];
            x[1].f[0] = x[1].f[0] * x[5].f[0];
            x[0] = x[4];
            x[0].f[0] = x[0].f[0] * x[6].f[0];
            x[0].f[0] = x[0].f[0] - x[1].f[0];
            x[1] = x[3];
            x[1].f[0] = x[1].f[0] * x[5].f[0];
            Ld(5, n0);
            x[3].f[0] = x[3].f[0] * x[6].f[0];
            x[2].f[0] = x[2].f[0] * x[5].f[0];
            x[2].f[0] = x[2].f[0] - x[3].f[0];
            x[3] = x[2];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[4].f[0] = x[4].f[0] * x[5].f[0];
            x[1].f[0] = x[1].f[0] - x[4].f[0];
            const float e2 = x[2].f[0];
            x[2] = x[1];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            const float e1 = x[1].f[0];
            x[1] = x[0];
            x[3].f[0] = x[3].f[0] + x[2].f[0];
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[3].f[0] = x[3].f[0] + x[1].f[0];
            const float e0 = x[0].f[0];
            const float len = Sqrt(x[3].f[0]);
            const double zero = g(0x0083EAFC);
            const bool unordered = std::isnan(len) || std::isnan(zero);
            const uint32_t zf = unordered || len == zero, cf = unordered || len < zero;
            c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(unordered) << 2 | 2u | cf) << 8);  // lahf
            if (!(zf && !unordered)) {
                Ld(0, g(0x0083EB20));
                x[0].f[0] = x[0].f[0] / len;
                x[3] = x[0];
                x[3].f[0] = x[3].f[0] * e0;
                x[2] = x[0];
                x[2].f[0] = x[2].f[0] * e1;
                x[0].f[0] = x[0].f[0] * e2;
            } else {
                x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
                x[2] = x[0];
                x[3] = x[0];
            }
            // the edge's distance, ON_EPSILON out
            Ld(1, p2);
            Ld(4, p1);
            c.ecx = kernel::R32(w);
            x[4].f[0] = x[4].f[0] * x[2].f[0];
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + x[4].f[0];
            x[4] = x[3];
            x[4].f[0] = x[4].f[0] * p0;
            x[1].f[0] = x[1].f[0] + x[4].f[0];
            x[1].f[0] = x[1].f[0] + g(0x0083EBF8);
            c.eax = 0;
            x[4] = x[1];
            // every other point inside the edge's plane
            if (int32_t(c.ecx) > 0) {
                c.ecx = w + 8;
                do {
                    if (c.eax != i) {
                        Ld(1, F(c.ecx + 4));
                        Ld(5, F(c.ecx - 4));
                        x[5].f[0] = x[5].f[0] * x[3].f[0];
                        x[1].f[0] = x[1].f[0] * x[0].f[0];
                        x[1].f[0] = x[1].f[0] + x[5].f[0];
                        x[5] = x[2];
                        x[5].f[0] = x[5].f[0] * F(c.ecx);
                        x[1].f[0] = x[1].f[0] + x[5].f[0];
                        if (x[1].f[0] > x[4].f[0]) Raw(kComError, {1, 0x00833DB4});  // "CheckWinding: non-convex"
                    }
                    c.edx = kernel::R32(w);
                    c.eax++;
                    c.ecx += 0xC;
                } while (int32_t(c.eax) < int32_t(c.edx));
            }
            c.eax = kernel::R32(w);
            c.edi += 0xC;
            i = c.ebx;
        } while (int32_t(c.ebx) < int32_t(c.eax));
    }
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

}  // namespace decomp

// the winding in eax
DECOMP_FUNC(002BAC30) { decomp::CheckWinding(ctx); }
