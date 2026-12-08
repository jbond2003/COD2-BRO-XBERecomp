// A winding merged into a convex hull on a plane (q3map's AddWindingToConvexHull as this game has it).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kChkStk = 0x001F0FB0;       // _chkstk (eax the frame size)
constexpr uint32_t kCopyWinding = 0x002BB370;  // CopyWinding(ebx winding): eax the copy
constexpr uint32_t kMemcpy = 0x00293AB0;       // memcpy(dst, src, size)
constexpr uint32_t kMemset = 0x002971A0;       // memset(dst, value, size)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;      // __CIsqrt: st0 in and out
constexpr uint32_t kComError = 0x002938F0;     // Com_Error(code, format, ...)
constexpr uint32_t kFree = 0x000428D0;         // free(p)
constexpr uint32_t kMalloc = 0x00042C10;       // malloc(size)
constexpr uint32_t kWindingCount = 0x00927B28;  // c_active_windings
constexpr uint32_t kWindingPeak = 0x00929B00;   // c_peak_windings
constexpr uint32_t kFreed = 0xDEADDEADu;        // the first word of a freed winding

// the frame, from esp after the four pushes (S)
constexpr uint32_t kNumNew = 0x10;      // newHullPoints used
constexpr uint32_t kCopyFrom = 0x14;    // the hull point being copied
constexpr uint32_t kLenSq = 0x18;       // the edge's length squared, then its length
constexpr uint32_t kLen = 0x1C;         // the edge's length; later the unrolled loop's counter
constexpr uint32_t kPoint = 0x20;       // &w->p[i]
constexpr uint32_t kI = 0x24;           // i
constexpr uint32_t kUnrolledEnd = 0x28;  // the unrolled copy loop's end (a multiple of 4)
constexpr uint32_t kStart = 0x2C;       // the first hull point after the point's visible run
constexpr uint32_t kEdge = 0x30;        // the edge, x y z (not normalized)
constexpr uint32_t kSide = 0x3C;        // int hullSide[128]
constexpr uint32_t kHull = 0x23C;       // hullPoints[128][3]
constexpr uint32_t kNew = 0x83C;        // newHullPoints[128][3]
constexpr uint32_t kDirs = 0xE3C;       // hullDirs[128][3]
constexpr uint32_t kArgW = 0x1440;      // the arguments: w, hull, normal
constexpr uint32_t kArgHull = 0x1444;
constexpr uint32_t kArgNormal = 0x1448;

// cdq; idiv esi
void Idiv(X86Context& c) {
    const int64_t n = int32_t(c.eax);
    const int64_t d = int32_t(c.esi);
    c.eax = uint32_t(n / d);
    c.edx = uint32_t(n % d);
}

}  // namespace

// AddWindingToConvexHull(w, &hull, normal): a hull not yet made becomes a copy of w. Otherwise each point of w outside
// the hull (outside an edge's plane, the edge crossed with the normal) replaces the run of hull edges it sees with
// two edges through it. The old hull is freed and a new one allocated with the points. Each step below is the game's
// instruction on the register named (a movss load clearing the upper lanes, arithmetic keeping them), so eax, ecx,
// edx, xmm0 to xmm4 and the x87 stack are left as the game leaves them, and every call is made at the game's esp,
// with its return address and registers.
void AddWindingToConvexHull(X86Context& ctx) {
    X86Context& c = ctx;
    auto& x = c.xmm;
    const auto Mul = [&](int r, float v) { x[r].f[0] = x[r].f[0] * v; };
    const auto Sub = [&](int r, float v) { x[r].f[0] = x[r].f[0] - v; };
    const auto Add = [&](int r, float v) { x[r].f[0] = x[r].f[0] + v; };
    const auto Side = [&](uint32_t S, uint32_t k) { return R32(S + k * 4 + kSide); };

    c.eax = 0x142C;
    CallAt(c, kChkStk, 0x002C10EA);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x143C);  // hull
    c.eax = R32(c.edi);
    if (c.eax == 0) {
        // no hull yet: a copy of w
        c.ebx = R32(c.esp + 0x1438);
        CallAt(c, kCopyWinding, 0x002C1105);
        W32(c.edi, c.eax);
        c.edi = Pop(c);
        c.ebx = Pop(c);
        c.esp += 0x142C;
        Ret(c);
        return;
    }
    Push(c, c.ebp);
    Push(c, c.esi);
    const uint32_t S = c.esp;

    // the hull's points into hullPoints
    c.esi = R32(c.eax);
    c.ecx = c.esi * 12;
    Push(c, c.ecx);
    c.eax += 4;
    Push(c, c.eax);
    c.edx = S + kHull;
    Push(c, c.edx);
    CallAt(c, kMemcpy, 0x002C112C);
    c.ebp = R32(S + kArgW);
    c.eax = R32(c.ebp);
    c.esp += 0xC;
    W32(S + kI, 0);
    if (int32_t(c.eax) > 0) {
        c.ebp += 4;
        W32(S + kPoint, c.ebp);
        do {
            // each hull edge's plane: the edge, normalized, crossed with the normal (hullDirs)
            c.eax = 0;
            if (int32_t(c.esi) > 0) {
                c.edi = 0;
                do {
                    c.ebx = c.eax + 1;
                    c.eax = c.ebx;
                    Idiv(c);
                    c.eax = c.edx * 12;
                    LoadSS(c, 2, R32(S + c.eax + kHull + 8));
                    Sub(2, F(S + c.edi + kHull + 8));
                    LoadSS(c, 1, R32(S + c.eax + kHull + 4));
                    Sub(1, F(S + c.edi + kHull + 4));
                    LoadSS(c, 0, R32(S + c.eax + kHull));
                    Sub(0, F(S + c.edi + kHull));
                    x[3] = x[2];
                    Mul(3, x[2].f[0]);
                    W32(S + kEdge + 8, x[2].u[0]);
                    x[2] = x[1];
                    Mul(2, x[1].f[0]);
                    W32(S + kEdge + 4, x[1].u[0]);
                    x[1] = x[0];
                    Add(3, x[2].f[0]);
                    Mul(1, x[0].f[0]);
                    Add(3, x[1].f[0]);
                    W32(S + kLenSq, x[3].u[0]);
                    x87_push(ctx, double(F(S + kLenSq)));
                    W32(S + kEdge, x[0].u[0]);
                    CallAt(c, kCrtSqrt, 0x002C11E2);
                    kernel::G<float>(S + kLen) = float(X87_ST(0));
                    x87_pop(ctx);
                    x87_push(ctx, double(F(S + kLen)));
                    kernel::G<float>(S + kLenSq) = float(X87_ST(0));
                    x87_pop(ctx);
                    // fld 0; fld len; fucomip; fstp st0; lahf; test ah, 0x44; jnp
                    x87_push(ctx, double(F(0x0083EAFC)));
                    x87_push(ctx, double(F(S + kLenSq)));
                    const double a = X87_ST(0), b = X87_ST(1);
                    const bool u = a != a || b != b;
                    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
                    x87_pop(ctx);
                    x87_pop(ctx);
                    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
                    if (!(zf && !pf)) {
                        LoadSS(c, 0, R32(0x0083EB20));
                        x[0].f[0] = x[0].f[0] / F(S + kLenSq);
                        x[2] = x[0];
                        Mul(2, F(S + kEdge));
                        x[1] = x[0];
                        Mul(1, F(S + kEdge + 4));
                        Mul(0, F(S + kEdge + 8));
                    } else {
                        x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
                        x[1] = x[0];
                        x[2] = x[0];
                    }
                    c.eax = R32(S + kArgNormal);
                    LoadSS(c, 3, R32(c.eax + 4));
                    LoadSS(c, 4, R32(c.eax + 8));
                    Mul(3, x[0].f[0]);
                    Mul(4, x[1].f[0]);
                    Sub(3, x[4].f[0]);
                    LoadSS(c, 4, R32(c.eax));
                    Mul(4, x[0].f[0]);
                    LoadSS(c, 0, R32(c.eax));
                    W32(S + c.edi + kDirs, x[3].u[0]);
                    LoadSS(c, 3, R32(c.eax + 8));
                    Mul(0, x[1].f[0]);
                    LoadSS(c, 1, R32(c.eax + 4));
                    Mul(3, x[2].f[0]);
                    Mul(1, x[2].f[0]);
                    Sub(3, x[4].f[0]);
                    Sub(0, x[1].f[0]);
                    W32(S + c.edi + kDirs + 4, x[3].u[0]);
                    W32(S + c.edi + kDirs + 8, x[0].u[0]);
                    c.eax = c.ebx;
                    c.edi += 12;
                } while (int32_t(c.eax) < int32_t(c.esi));
            }

            // which hull edges the point is outside of (hullSide), and whether it is outside the hull at all (edx)
            c.edi = 0;
            c.edx = 0;
            c.ecx = 0;
            if (int32_t(c.esi) <= 0) goto next_point;
            c.eax = 0;
            do {
                LoadSS(c, 3, R32(c.ebp + 8));
                Sub(3, F(S + c.eax + kHull + 8));
                LoadSS(c, 0, R32(S + c.eax + kDirs + 8));
                LoadSS(c, 2, R32(c.ebp + 4));
                Sub(2, F(S + c.eax + kHull + 4));
                LoadSS(c, 1, R32(c.ebp));
                Sub(1, F(S + c.eax + kHull));
                Mul(0, x[3].f[0]);
                LoadSS(c, 3, R32(S + c.eax + kDirs + 4));
                Mul(3, x[2].f[0]);
                LoadSS(c, 2, R32(S + c.eax + kDirs));
                Add(0, x[3].f[0]);
                Mul(2, x[1].f[0]);
                Add(0, x[2].f[0]);
                const float d = x[0].f[0];
                const float on = F(0x0083EBF8), back = F(0x0083EBFC);
                if (!(d != d || on != on || d < on)) c.edx = 1;  // comiss; jb
                if (!(d != d || back != back || d < back))
                    W32(S + c.ecx * 4 + kSide, 1);
                else
                    W32(S + c.ecx * 4 + kSide, c.edi);
                c.ecx++;
                c.eax += 12;
            } while (int32_t(c.ecx) < int32_t(c.esi));
            if (c.edx == c.edi) goto next_point;

            // the end of the run of edges the point sees: side[j] == 0 and side[j + 1] != 0
            c.ecx = 0;
            do {
                c.eax = c.ecx;
                Idiv(c);
                if (Side(S, c.edx) == c.edi) {
                    c.eax = c.ecx + 1;
                    Idiv(c);
                    if (Side(S, c.edx) != c.edi) break;
                }
                c.ecx++;
            } while (int32_t(c.ecx) < int32_t(c.esi));
            if (c.ecx == c.esi) goto next_point;
            c.eax = c.ecx + 1;
            Idiv(c);  // edx: start

            // the new hull: the point, then each hull point not between two edges it sees
            LoadSS(c, 0, R32(c.ebp));
            W32(S + kNew, x[0].u[0]);
            LoadSS(c, 0, R32(c.ebp + 4));
            W32(S + kNew + 4, x[0].u[0]);
            LoadSS(c, 0, R32(c.ebp + 8));
            c.ebx = 1;
            c.eax = 0;
            W32(S + kNew + 8, x[0].u[0]);
            W32(S + kNumNew, c.ebx);
            W32(S + kStart, c.edx);
            if (int32_t(c.esi) >= 4) {
                // four at a time
                c.eax = ((c.esi - 4) >> 2) + 1;
                W32(S + kLen, c.eax);
                c.eax <<= 2;
                c.ebx = S + 0x850;
                c.edi = S + 0x84C;
                c.ecx = S + 0x848;
                c.ebp = c.edx + 2;
                W32(S + kUnrolledEnd, c.eax);
                do {
                    // hull point m + 1 (m = ebp - 2 + k) kept unless edges m and m + 1 both see the point; the
                    // first test of each block after a copy reuses the copy's remainder
                    bool reuse = false;
                    for (uint32_t k = 0; k < 4; k++) {
                        const uint32_t m = c.ebp - 2 + k;
                        bool keep;
                        if (reuse) {
                            c.eax = Side(S, c.edx);
                            keep = c.eax == 0;
                        } else {
                            c.eax = m;
                            Idiv(c);
                            c.eax = Side(S, c.edx);
                            keep = c.eax == 0;
                        }
                        if (!keep) {
                            c.eax = m + 1;
                            Idiv(c);
                            c.eax = Side(S, c.edx);
                            keep = c.eax == 0;
                        }
                        reuse = false;
                        if (!keep) continue;
                        c.eax = m + 1;
                        Idiv(c);
                        c.ecx += 12;
                        c.edi += 12;
                        if (k < 3) {
                            c.ebx += 12;
                            c.eax = S + c.edx * 12 + kHull;
                            W32(S + kCopyFrom, c.eax);
                            W32(c.ecx - 12, R32(c.eax));
                            W32(c.edi - 12, R32(R32(S + kCopyFrom) + 4));
                            W32(c.ebx - 12, R32(R32(S + kCopyFrom) + 8));
                            W32(S + kNumNew, R32(S + kNumNew) + 1);
                            c.eax = Side(S, c.edx);
                            reuse = true;
                        } else {
                            c.eax = c.edx * 3;
                            c.edx = R32(S + c.eax * 4 + kHull);
                            c.eax = S + c.eax * 4 + kHull;
                            W32(c.ecx - 12, c.edx);
                            c.edx = R32(c.eax + 4);
                            c.eax = R32(c.eax + 8);
                            W32(c.edi - 12, c.edx);
                            c.edx = R32(S + kNumNew) + 1;
                            W32(c.ebx, c.eax);
                            W32(S + kNumNew, c.edx);
                            c.ebx += 12;
                        }
                    }
                    c.eax = R32(S + kLen);
                    c.ebp += 4;
                    c.eax--;
                    W32(S + kLen, c.eax);
                } while (c.eax != 0);
                c.ebx = R32(S + kNumNew);
                c.eax = R32(S + kUnrolledEnd);
                c.edx = R32(S + kStart);
                c.ebp = R32(S + kPoint);
            }
            // the rest one at a time
            if (int32_t(c.eax) < int32_t(c.esi)) {
                c.ecx = S + c.ebx * 12 + kNew + 4;
                c.ebp = c.esi - c.eax;
                c.edi = c.eax + c.edx + 1;
                do {
                    c.eax = c.edi - 1;
                    Idiv(c);
                    c.eax = Side(S, c.edx);
                    bool keep = c.eax == 0;
                    if (!keep) {
                        c.eax = c.edi;
                        Idiv(c);
                        c.eax = Side(S, c.edx);
                        keep = c.eax == 0;
                    }
                    if (keep) {
                        c.eax = c.edi;
                        Idiv(c);
                        c.ebx++;
                        c.ecx += 12;
                        c.eax = c.edx * 3;
                        c.edx = R32(S + c.eax * 4 + kHull);
                        c.eax = S + c.eax * 4 + kHull;
                        W32(c.ecx - 0x10, c.edx);
                        c.edx = R32(c.eax + 4);
                        c.eax = R32(c.eax + 8);
                        W32(c.ecx - 12, c.edx);
                        W32(c.ecx - 8, c.eax);
                    }
                    c.edi++;
                    c.ebp--;
                } while (c.ebp != 0);
                c.ebp = R32(S + kPoint);
            }
            // newHullPoints into hullPoints
            c.ecx = c.ebx * 12;
            Push(c, c.ecx);
            c.edx = S + kNew;
            Push(c, c.edx);
            c.eax = S + kHull;
            Push(c, c.eax);
            c.esi = c.ebx;
            CallAt(c, kMemcpy, 0x002C15CA);
            c.esp += 0xC;

        next_point:
            c.eax = R32(S + kI);
            c.ecx = R32(S + kArgW);
            c.edx = R32(c.ecx);
            c.eax++;
            c.ebp += 12;
            W32(S + kI, c.eax);
            W32(S + kPoint, c.ebp);
        } while (int32_t(c.eax) < int32_t(c.edx));
        c.edi = R32(S + kArgHull);
    }

    // FreeWinding(*hull) inline
    c.eax = R32(c.edi);
    if (R32(c.eax) == kFreed) {
        Push(c, 0x00833ED0);  // "FreeWinding: freed a freed winding"
        Push(c, 0);
        CallAt(c, kComError, 0x002C160B);
        c.esp += 8;
    }
    c.ebp = R32(kWindingCount);
    c.ebp--;
    Push(c, c.eax);
    W32(c.eax, kFreed);
    W32(kWindingCount, c.ebp);
    CallAt(c, kFree, 0x002C1627);
    // AllocWinding(numHullPoints) inline, the points copied in
    c.eax = R32(kWindingCount);
    c.ecx = R32(kWindingPeak);
    c.esp += 4;
    c.eax++;
    W32(kWindingCount, c.eax);
    if (int32_t(c.eax) > int32_t(c.ecx)) W32(kWindingPeak, c.eax);
    c.edi = c.esi * 12;
    c.ebp = c.edi + 4;
    Push(c, c.ebp);
    CallAt(c, kMalloc, 0x002C1653);
    Push(c, c.ebp);
    c.ebx = c.eax;
    Push(c, 0);
    Push(c, c.ebx);
    CallAt(c, kMemset, 0x002C165E);
    c.edx = R32(S + kArgHull);
    W32(c.ebx, c.esi);
    Push(c, c.edi);
    c.eax = S + kHull;
    W32(c.edx, c.ebx);
    Push(c, c.eax);
    c.ebx += 4;
    Push(c, c.ebx);
    CallAt(c, kMemcpy, 0x002C167B);
    c.esp += 0x1C;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp += 0x142C;
    Ret(c);
}

}  // namespace decomp

// cdecl (w, &hull, normal)
DECOMP_FUNC(002C10E0) { decomp::AddWindingToConvexHull(ctx); }
