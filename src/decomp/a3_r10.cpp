// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Com_SplitTime (002A8890): a time in seconds (eax, at most 359999) split into days, hours, minutes and seconds,
// stored through the four arguments (seconds first) (in: EAX, EDX)
void Com_SplitTime(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (int32_t(c.esi) > int32_t(0x57E3Fu)) {
        c.esi = 0x57E3Fu;
    }
    c.eax = c.esi;
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.ecx = 0x15180u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A88A8, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88A8, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88A8, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.eax = 0xC22E4507u;
    c.ecx = c.edx;
    c.esi = c.esi - c.ecx;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.esi;
    c.edx = uint32_t(int32_t(c.edx) >> 16u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = R32(c.esp + 0x14u);
    W32(c.edx, c.eax);
    c.eax = c.ecx;
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.esi = 0xE10u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2A88CF, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88CF, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88CF, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.eax = 0x91A2B3C5u;
    c.esi = c.edx;
    c.ecx = c.ecx - c.esi;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.ecx;
    c.ecx = R32(c.esp + 0x10u);
    c.edx = uint32_t(int32_t(c.edx) >> 11u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    W32(c.ecx, c.eax);
    c.eax = c.esi;
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.ecx = 0x3Cu;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A88F6, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88F6, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88F6, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.eax = 0x88888889u;
    c.ecx = c.edx;
    c.esi = c.esi - c.ecx;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = c.edx + c.esi;
    c.edx = uint32_t(int32_t(c.edx) >> 5u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = R32(c.esp + 0xCu);
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0x8u);
    W32(c.eax, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// QuatMultiplyAlt (002AE610): a quaternion product of eax and the argument stored at edx, with the signs the game
// uses (its w is aw*bw - ax*bx + az*bz + ay*by), no caller found in the game's code or data (ret 4) (in: EAX, EDX)
void QuatMultiplyAlt(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 4, R32(c.eax + 0x8u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ecx + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];
    LoadSS(c, 3, R32(c.eax));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx + 0x8u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    LoadSS(c, 3, R32(c.eax));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx + 0x4u);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ecx + 0x8u);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.ecx));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.eax + 0x4u);
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];
    W32(c.edx + 0xCu, c.xmm[0].u[0]);
    W32(c.edx, c.xmm[1].u[0]);
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    W32(c.edx + 0x8u, c.xmm[3].u[0]);
    return Ret(c, 0x4);
}

// CL_SceneFX_f (002AFCB0): the SceneFX command: the scene's effect value (+0x1A0 of 0x95F4F8) toggled between 0 and
// 500 with no argument or -1, set to 500 with 1, or to the number given
void CL_SceneFX_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);
    c.eax = R32(0x934248u);
    ua = c.eax; ub = 0x1u;
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_002AFD34;
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DF94u);
    }
    Push(c, c.esi);
    c.esi = R32(0x95F4F8u);
    Push(c, c.eax);
    CallAt(c, 0x001EF056, 0x002AFCD4);
    FstpF(c, c.esp + 0x8u);
    x87_push(c, double(F(0x83EB34u)));
    c.esp = c.esp + 0x4u;
    x87_push(c, double(F(c.esp + 0x4u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    SetHigh8(c.eax, LahfOf(da, db));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 1, R32(c.esi + 0x1A0u));
        c.xmm[0] = X86Xmm{};
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AFD21;
        W32(c.esi + 0x1A0u, c.xmm[0].u[0]);
        c.esi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AFD29;
loc_002AFD21:
    LoadSS(c, 0, R32(0x83EBECu));
loc_002AFD29:
    W32(c.esi + 0x1A0u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_002AFD34:
    c.ecx = R32(0x95F4F8u);
    LoadSS(c, 1, R32(c.ecx + 0x1A0u));
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EBECu));
    }
    W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);
    c.ecx = Pop(c);
    return Ret(c);
}

// DebugDraw_Shutdown (002B2E80): the debug draw queues' six arrays freed (Z_Free) and their state block (0x92BF60,
// 11 words) cleared
void DebugDraw_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x92BF78u);
    Push(c, c.esi);
    c.esi = 0u;
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2E92);
        c.esp = c.esp + 0x4u;
        W32(0x92BF78u, c.esi);
    }
    c.eax = R32(0x92BF7Cu);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EAA);
        c.esp = c.esp + 0x4u;
        W32(0x92BF7Cu, c.esi);
    }
    c.eax = R32(0x92BF80u);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EC2);
        c.esp = c.esp + 0x4u;
        W32(0x92BF80u, c.esi);
    }
    c.eax = R32(0x92BF84u);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EDA);
        c.esp = c.esp + 0x4u;
        W32(0x92BF84u, c.esi);
    }
    c.eax = R32(0x92BF68u);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EF2);
        c.esp = c.esp + 0x4u;
        W32(0x92BF68u, c.esi);
    }
    c.eax = R32(0x92BF6Cu);
    ua = c.eax; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2F0B);
        c.esp = c.esp + 0x4u;
    }
    Push(c, c.edi);
    c.ecx = 0xBu;
    c.eax = 0u;
    c.edi = 0x92BF60u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// Vec2_TimeToLeaveBox (002BA830): the time a point (edx) moving along ecx takes to leave the box around esi of half
// size xmm1 on x and y (the sooner of the two; the largest float on an axis it does not move on), plus 1; when
// negative 150, or 16 when 0x95BF0C is clear (in: ECX, EDX, XMM1, ESI)
void Vec2_TimeToLeaveBox(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[4] = X86Xmm{};
    LoadSS(c, 3, R32(0x82EED0u));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[2] = c.xmm[3];
        goto loc_002BA86F;
    }
    LoadSS(c, 0, R32(c.ecx));
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    LoadSS(c, 0, R32(c.edx));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        goto loc_002BA864;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_002BA864:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx);
    c.xmm[2] = c.xmm[0];
loc_002BA86F:
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.xmm[0] = c.xmm[3];
        goto loc_002BA8A5;
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    LoadSS(c, 0, R32(c.edx + 0x4u));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        goto loc_002BA89B;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
loc_002BA89B:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x4u);
loc_002BA8A5:
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0] = c.xmm[2];
    }
    if (c.xmm[0].f[0] >= c.xmm[4].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB20u);
        return Ret(c);
    }
    c.eax = R32(0x95BF0Cu);
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EBF0u));
    if (ua == 0) {
        LoadSS(c, 0, R32(0x83EBB8u));
    }
    return Ret(c);
}

// SV_RestartGameProgs (002C4F50): Q3's SV_RestartGameProgs: the saved game buffer (0x965CE0, size 0x965CE4) copied
// into a new block, the game told to shut down (VM_Call 1) and started again (VM_Call 0 with the time), and the
// client game's +0x164 cleared
void SV_RestartGameProgs(X86Context& c) {
    c.eax = R32(0x965CE4u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    c.esi = c.eax;
    CallAt(c, 0x00042C10, 0x002C4F65);
    Push(c, c.esi);
    c.ebx = c.eax;
    Push(c, 0x0u);
    Push(c, c.ebx);
    CallAt(c, 0x002971A0, 0x002C4F70);
    c.ecx = R32(0x965CE4u);
    c.esi = R32(0x965CE0u);
    c.edx = R32(0x95F50Cu);
    c.eax = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.ebx;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x3u;
    Push(c, c.ebp);
    x86_rep_movs(c, kernel::g_base, 1);
    Push(c, 0x1u);
    W32(0x965CE0u, c.ebx);
    CallAt(c, 0x002A84E0, 0x002C4FA0);
    c.ecx = R32(0x964CD0u);
    c.esp = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, c.ebp);
    Push(c, 0x1u);
    CallAt(c, 0x0029C6B0, 0x002C4FB2);
    c.edx = R32(0x95F50Cu);
    Push(c, c.eax);
    Push(c, 0x0u);
    CallAt(c, 0x002A84E0, 0x002C4FC0);
    c.edx = R32(0x927E8Cu);
    c.esp = c.esp + 0x14u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    W32(c.edx + 0x164u, 0x0u);
    c.ebx = Pop(c);
    return Ret(c);
}

// ChopWinding (002C7550): Q3's ChopWinding: a winding (esi) clipped by the plane of the arguments (0x2C1690, epsilon
// 0.1), the original and the back part freed (with the warning when already freed), the front part returned (in:
// ESI)
void ChopWinding(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);
    LoadSS(c, 1, R32(0x83EBF8u));
    c.esp = c.esp - 0x8u;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    c.ecx = c.esp + 0x4u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x002C1690, 0x002C7575);
    c.eax = R32(c.esi);
    c.esp = c.esp + 0x14u;
    if (c.eax == 0xDEADDEADu) {
        Push(c, 0x833ED0u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x002C758D);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(0x927B28u);
    c.ecx = c.ecx - 1u;
    Push(c, c.esi);
    W32(c.esi, 0xDEADDEADu);
    W32(0x927B28u, c.ecx);
    CallAt(c, 0x000428D0, 0x002C75A9);
    c.eax = R32(c.esp + 0x8u);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        if (R32(c.eax) == 0xDEADDEADu) {
            Push(c, 0x833ED0u);
            Push(c, 0x0u);
            CallAt(c, 0x002938F0, 0x002C75C8);
            c.esp = c.esp + 0x8u;
        }
        c.edx = R32(0x927B28u);
        c.edx = c.edx - 1u;
        Push(c, c.eax);
        W32(c.eax, 0xDEADDEADu);
        W32(0x927B28u, c.edx);
        CallAt(c, 0x000428D0, 0x002C75E4);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// CL_InitRef (002F10D0): Q3's CL_InitRef: the renderer's import table (0x22 words of client functions) passed to
// GetRefAPI (0x247980, version 14); an error when that fails, the 0x28 words of exports kept at 0x9284E8, and
// cl_paused set to 0x82E098
void CL_InitRef(X86Context& c) {
    c.esp = c.esp - 0x88u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.eax = c.esp + 0x8u;
    c.edx = 0xEu;
    W32(c.esp + 0x34u, 0x2BA5C0u);
    W32(c.esp + 0x38u, 0x2B1DC0u);
    W32(c.esp + 0x3Cu, 0x2AAAC0u);
    W32(c.esp + 0x40u, 0x2AAAA0u);
    W32(c.esp + 0x44u, 0x2C63A0u);
    W32(c.esp + 0x8u, 0x2AB760u);
    W32(c.esp + 0xCu, 0x2938F0u);
    W32(c.esp + 0x10u, 0x2B3250u);
    W32(c.esp + 0x14u, c.edi);
    W32(c.esp + 0x18u, c.edi);
    W32(c.esp + 0x1Cu, c.edi);
    W32(c.esp + 0x20u, c.edi);
    W32(c.esp + 0x24u, c.edi);
    W32(c.esp + 0x54u, 0x2A1FD0u);
    W32(c.esp + 0x58u, 0x297A30u);
    W32(c.esp + 0x60u, 0x2979F0u);
    W32(c.esp + 0x5Cu, 0x2A1FB0u);
    W32(c.esp + 0x68u, 0x29D4A0u);
    W32(c.esp + 0x6Cu, 0x2A1B30u);
    W32(c.esp + 0x70u, 0x297D70u);
    W32(c.esp + 0x74u, 0x297AF0u);
    W32(c.esp + 0x78u, 0x297A60u);
    W32(c.esp + 0x7Cu, 0x2AAC90u);
    W32(c.esp + 0x28u, 0x29C2D0u);
    W32(c.esp + 0x2Cu, 0x299710u);
    W32(c.esp + 0x30u, 0x29E6E0u);
    W32(c.esp + 0x48u, 0x29C4F0u);
    W32(c.esp + 0x4Cu, 0x29E700u);
    W32(c.esp + 0x80u, 0x2AB710u);
    W32(c.esp + 0x84u, 0x27F8E0u);
    W32(c.esp + 0x88u, 0x2AB470u);
    W32(c.esp + 0x8Cu, 0x2BB7C0u);
    CallAt(c, 0x00247980, 0x002F11E0);
    if (c.eax == c.edi) {
        Push(c, 0x834438u);
        Push(c, c.edi);
        CallAt(c, 0x002938F0, 0x002F11EF);
        c.esp = c.esp + 0x8u;
    }
    Push(c, 0x1u);
    c.esi = c.eax;
    Push(c, 0x82E098u);
    c.ecx = 0x28u;
    c.edi = 0x9284E8u;
    Push(c, 0x82CA00u);
    x86_rep_movs(c, kernel::g_base, 4);
    CallAt(c, 0x0029C030, 0x002F1211);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x88u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A8890) { decomp::Com_SplitTime(ctx); }
DECOMP_FUNC(002AE610) { decomp::QuatMultiplyAlt(ctx); }
DECOMP_FUNC(002AFCB0) { decomp::CL_SceneFX_f(ctx); }
DECOMP_FUNC(002B2E80) { decomp::DebugDraw_Shutdown(ctx); }
DECOMP_FUNC(002BA830) { decomp::Vec2_TimeToLeaveBox(ctx); }
DECOMP_FUNC(002C4F50) { decomp::SV_RestartGameProgs(ctx); }
DECOMP_FUNC(002C7550) { decomp::ChopWinding(ctx); }
DECOMP_FUNC(002F10D0) { decomp::CL_InitRef(ctx); }
