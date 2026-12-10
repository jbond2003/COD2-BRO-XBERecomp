// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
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

// Actor_TurnTowardAnglesClamped (002057B0): the actor's (esi) desired yaw and pitch turned toward the target angles
// (+0x140, or +0x12C when that is clear), each difference wrapped to [-180, 180] (fmod) and clamped to 0.8 of the
// turn limit argument, then set through 0x2053B0 (in: ESI)
void Actor_TurnTowardAnglesClamped(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.ecx = R32(c.esi + 0x140u);
    c.eax = c.esi + 0x140u;
    c.esp = c.esp - 0x10u;
    ua = c.ecx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (ua == 0) {
        c.edi = c.esi + 0x12Cu;
    }
    c.ecx = R32(c.edi + 0x4u);
    c.eax = R32(c.esi + 0x100u);
    W32(c.esp + 0x4u, c.ecx);
    x87_push(c, double(F(c.esp + 0x4u)));
    W32(c.esp + 0x8u, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }
    CallAt(c, 0x0033ACDA, 0x002057F0);
    FstpF(c, c.esp + 0x8u);
    x87_push(c, double(F(c.esp + 0x8u)));
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(0x83EB60u)));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    x87_push(c, double(F(c.esp + 0x4u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);
    }
    LoadSS(c, 1, R32(0x83EBD0u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);
    }
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x18u)));
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBC0u);
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    W32(c.esp + 0x4u, c.xmm[2].u[0]);
    if (fa > fb) {
        c.xmm[0] = c.xmm[2];
        goto loc_00205866;
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0C4u);
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00205866;
    c.xmm[0] = c.xmm[1];
loc_00205866:
    c.eax = R32(c.edi + 0x8u);
    c.edx = R32(c.esi + 0x104u);
    LoadSS(c, 1, R32(c.esi + 0x100u));
    W32(c.esp + 0x18u, c.eax);
    x87_push(c, double(F(c.esp + 0x18u)));
    W32(c.esp + 0x8u, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    CallAt(c, 0x0033ACDA, 0x0020589C);
    FstpF(c, c.esp + 0x18u);
    x87_push(c, double(F(c.esp + 0x18u)));
    c.edi = Pop(c);
    FstpF(c, c.esp + 0x14u);
    x87_push(c, double(F(0x83EB60u)));
    LoadSS(c, 0, R32(c.esp + 0x14u));
    x87_push(c, double(F(c.esp + 0x14u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);
    }
    LoadSS(c, 1, R32(0x83EBD0u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);
    }
    LoadSS(c, 1, R32(c.esp));
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    if (fa <= fb) {
        LoadSS(c, 1, R32(c.esp + 0x8u));
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0C4u);
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00205905;
    }
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
loc_00205905:
    x87_push(c, double(F(c.esp + 0x14u)));
    LoadSS(c, 0, R32(c.esp + 0xCu));
    { uint32_t ea = (uint32_t)(c.esi + 0x104u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    FstpF(c, c.esp + 0x14u);
    c.ecx = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x10u;
    W32(c.esp + 0x4u, c.ecx);
    c.eax = c.esi;
    return Jump(c, 0x002053B0);
}

// Actor_SightTraceToPoint (0020A140): a sight trace from one point (ecx) to another (eax), mask 0x200C061, ignoring
// the actor's entity: none past the sight range (0x985FD0, squared); clear when the fraction is 1 or the hit is the
// target (in: EAX, ECX)
void Actor_SightTraceToPoint(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x84u;
    LoadSS(c, 2, R32(c.eax + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    Push(c, c.ebx);
    c.xmm[1] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    Push(c, c.esi);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    fa = c.xmm[3].f[0]; fb = F(0x985FD0u);
    Push(c, c.edi);
    if (fa > fb) goto loc_0020A2C8;
    c.esi = R32(0x82E294u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 0, R32(c.ecx));
    c.ebx = R32(0x82E298u);
    c.edi = R32(0x82E29Cu);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.edx = 0u;
    Push(c, 0x0u);
    W32(c.esp + 0x24u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    W32(c.esp + 0x8Cu, c.edx);
    W32(c.esp + 0x90u, c.edx);
    c.edx = R32(0x82E290u);
    Push(c, 0x0u);
    W32(c.esp + 0x24u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, 0x0u);
    W32(c.esp + 0x34u, c.edx);
    W32(c.esp + 0x38u, c.esi);
    W32(c.esp + 0x44u, c.edx);
    W32(c.esp + 0x48u, c.esi);
    c.esi = R32(c.ebp + 0x8u);
    c.edx = R32(c.esi);
    c.edx = R32(c.edx + 0x224u);
    Push(c, 0x200C061u);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    Push(c, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.eax));
    c.eax = c.esp + 0x5Cu;
    Push(c, c.eax);
    c.ecx = c.esp + 0x40u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x54u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);
    W32(c.esp + 0x38u, c.xmm[1].u[0]);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, c.edx);
    c.eax = c.esp + 0x78u;
    W32(c.esp + 0x50u, c.ebx);
    W32(c.esp + 0x60u, c.ebx);
    Push(c, c.eax);
    c.ebx = c.esp + 0x3Cu;
    W32(c.esp + 0x58u, c.edi);
    W32(c.esp + 0x68u, c.edi);
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002E9AF0, 0x0020A275);
    LoadSS(c, 0, R32(c.esp + 0x9Cu));
    c.esp = c.esp + 0x2Cu;
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Du)));
        if ((c.eax & 0xFF) != 0) goto loc_0020A2C8;
        c.eax = c.esp + 0x80u;
        CallAt(c, 0x00013860, 0x0020A2A5);
        c.eax = R32(c.eax + 0x244u);
        if (c.eax == 0) goto loc_0020A2C8;
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.eax + 0x4u);
        if (c.edx == R32(c.ecx + 0x4u)) goto loc_0020A2C8;
    }
    c.eax = 0x1u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
loc_0020A2C8:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Actor_PathTracePassed (0020A5D0): a path trace from ecx to edx (mask 0x280D003, 0x2E9840) for the actor (esi),
// counted at +0xFC: none when the distance is past the limit (xmm4, when not 0) or past the sight range; 1.0 in xmm0
// when it passed, else 0 (in: XMM4, ECX, EDX, ESI)
void Actor_PathTracePassed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x48u;
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.ebx);
    Push(c, c.edi);
    if (EvenParity(ua & ub)) {
        LoadSS(c, 3, R32(c.ecx + 0x4u));
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edx + 0x4u);
        LoadSS(c, 2, R32(c.ecx));
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx);
        LoadSS(c, 1, R32(c.ecx + 0x8u));
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x8u);
        c.xmm[5] = c.xmm[3];
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];
        c.xmm[3] = c.xmm[2];
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];
        if (c.xmm[1].f[0] > c.xmm[4].f[0]) goto loc_0020A724;
        if (c.xmm[1].f[0] > F(0x985FD0u)) goto loc_0020A724;
    }
    W32(c.esi + 0xFCu, R32(c.esi + 0xFCu) + 1u);
    c.eax = R32(0x82E290u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 0, R32(c.ecx));
    c.ebx = R32(0x82E298u);
    c.edi = R32(0x82E294u);
    W32(c.esp + 0x30u, c.eax);
    W32(c.esp + 0x20u, c.eax);
    c.eax = R32(0x82E298u);
    W32(c.esp + 0x18u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.ecx = R32(c.ebp + 0x8u);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.edx + 0x8u));
    Push(c, 0x0u);
    W32(c.esp + 0x2Cu, c.eax);
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x224u);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, 0x280D003u);
    W32(c.esp + 0x20u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.edx + 0x4u));
    Push(c, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.edx));
    Push(c, c.eax);
    W32(c.esp + 0x48u, c.ebx);
    c.ebx = R32(0x82E29Cu);
    c.edx = c.esp + 0x30u;
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    W32(c.esp + 0x28u, c.xmm[1].u[0]);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    W32(c.esp + 0x48u, c.edi);
    W32(c.esp + 0x50u, c.ebx);
    W32(c.esp + 0x38u, c.edi);
    W32(c.esp + 0x40u, c.ebx);
    Push(c, c.eax);
    c.eax = c.esp + 0x58u;
    c.ebx = c.esp + 0x48u;
    c.edi = c.esp + 0x28u;
    W32(0x94CBA0u, 0x0u);
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002E9840, 0x0020A70E);
    c.eax = R32(c.esp + 0x24u);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x18u;
    if (c.eax != 0) goto loc_0020A724;
    LoadSS(c, 0, R32(0x83EB20u));
loc_0020A724:
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Path_TrimToVisiblePoint (0020C6D0): one step of Actor_TrimPathFromEye: the next path point (or the goal +0x3CC,
// raised 64) traced from the eye (0x20A5D0); visible: the path dropped up to it (0x1FED20) or cleared at the end
// (0x1FFDB0); returns 1 when the walk goes on (ret 0xC) (in: ECX, EAX)
void Path_TrimToVisiblePoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x14u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.esi = c.eax;
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x380u)));
    if (int16_t((c.eax & 0xFFFF)) <= 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c, 0xC);
    }
    c.edx = R32(c.ebp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.ebp);
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.ebx = c.ebx + c.edx;
    c.eax = c.eax - 1u;
    c.ecx = 0u;
    SetLow8(c.ecx, (c.ebx == c.eax) ? 1u : 0u);
    c.eax = c.ecx;
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);
    if (ua == 0) {
        c.edx = c.ebx;
        c.edx = uint32_t(int32_t(c.edx) * int32_t(0x1Cu));
        LoadSS(c, 0, R32(c.edx + c.edi * 1));
        c.eax = c.edx + c.edi * 1;
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x4u));
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x8u));
        goto loc_0020C75C;
    }
    LoadSS(c, 0, R32(c.edi + 0x3CCu));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x3D0u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x3D4u));
loc_0020C75C:
    c.eax = R32(c.esp + 0x24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);
    c.ecx = R32(c.esp + 0x28u);
    Push(c, c.eax);
    c.edx = c.esp + 0x14u;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    CallAt(c, 0x0020A5D0, 0x0020C77C);
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020C7C1;
    if (R32(c.ebp + 0x4u) != 0xFFFFFFFEu) goto loc_0020C7AC;
    c.eax = R32(c.esp + 0x20u);
    if (c.eax != 0) goto loc_0020C7AC;
    W32(c.ebp, c.ebx);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    W32(c.ebp + 0x4u, c.eax);
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0xC);
loc_0020C7AC:
    c.eax = c.ebx;
    c.esi = c.edi;
    CallAt(c, 0x001FED20, 0x0020C7B5);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0xC);
loc_0020C7C1:
    c.ecx = R32(c.ebp + 0x4u);
    c.eax = 0x1u;
    if (c.ecx == c.eax) {
        c.eax = R32(c.ebp);
        c.esi = c.edi;
        CallAt(c, 0x001FED20, 0x0020C7D7);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c, 0xC);
    }
    if (c.ebx == 0) {
        c.edi = c.esi;
        CallAt(c, 0x001FFDB0, 0x0020C7EE);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c, 0xC);
    }
    ua = c.ebx; ub = c.eax;
    W32(c.ebp, c.ebx);
    if (ua == ub) {
        W32(c.ebp + 0x4u, 0xFFFFFFFFu);
    }
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0xC);
}

// Actor_IsSafeFromGrenade (0020C9C0): 1 when the point (ecx) is out of the grenade's reach: farther from the actor's
// grenade (+0x1310, origin +0x2C0) than 1.2 times its radius (+0x364), or blocked from it by a trace (mask 0x11,
// both 36 units up); 0 without a grenade (in: EDX, ECX)
void Actor_IsSafeFromGrenade(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x44u;
    c.eax = R32(c.edx + 0x1310u);
    ua = c.eax;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    W32(c.esp + 0xCu, 0x0u);
    if (ua == 0) {
        c.eax = 0u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edx + 0x1310u);
    LoadSS(c, 3, R32(c.ecx + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x2C8u);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2C4u);
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x2C0u);
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x364u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830F60u);
    c.xmm[4] = c.xmm[3];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[3].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {
        c.eax = 0x1u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edx + 0x1310u);
    LoadSS(c, 2, R32(c.eax + 0x2C0u));
    LoadSS(c, 0, R32(c.eax + 0x2C8u));
    LoadSS(c, 4, R32(c.eax + 0x2C4u));
    c.eax = R32(0x82E290u);
    LoadSS(c, 3, R32(c.ecx));
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 6, R32(c.ecx + 0x4u));
    c.ecx = R32(0x82E294u);
    LoadSS(c, 5, R32(0x83F01Cu));
    c.edi = R32(0x82E29Cu);
    c.esi = R32(0x82E298u);
    W32(c.esp + 0x30u, c.eax);
    W32(c.esp + 0x20u, c.eax);
    c.eax = 0u;
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.ecx);
    W32(c.esp + 0x28u, c.ecx);
    c.ecx = R32(c.edx);
    c.ecx = R32(c.ecx + 0x224u);
    Push(c, 0x11u);
    Push(c, c.eax);
    W32(c.esp + 0x28u, c.xmm[3].u[0]);
    W32(c.esp + 0x20u, c.xmm[6].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];
    W32(c.esp + 0x28u, c.xmm[1].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp + 0x30u;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    W32(c.esp + 0x30u, c.xmm[2].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x28u, c.xmm[4].u[0]);
    W32(c.esp + 0x24u, c.xmm[2].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    W32(c.esp + 0x50u, c.edi);
    W32(c.esp + 0x40u, c.edi);
    Push(c, c.eax);
    c.eax = c.esp + 0x58u;
    c.ebx = c.esp + 0x48u;
    c.edi = c.esp + 0x28u;
    W32(c.esp + 0x50u, c.esi);
    W32(c.esp + 0x40u, c.esi);
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002E9840, 0x0020CB39);
    c.ecx = R32(c.esp + 0x24u);
    c.esp = c.esp + 0x18u;
    c.edi = Pop(c);
    c.eax = 0u;
    ua = c.ecx;
    c.esi = Pop(c);
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_CanSeePointFrom (0020EB50): the sight check behind Actor_CanSeePointIgnoringEnt and
// Actor_CanSeePointDefault: from a vehicle or turret the actor uses (+0x136C, its owner the actor's entity) through
// 0x25CCD0, else from the eye origin (+0x1B4, refreshed by Actor_RefreshEyeOrigin) through 0x20A2E0 (ret 0x10) (in:
// EAX)
void Actor_CanSeePointFrom(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x34u;
    Push(c, c.ebx);
    c.ebx = R32(c.ebp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.edx = R32(c.edi + 0x136Cu);
    if (c.edx == 0) goto loc_0020EBE4;
    c.ecx = R32(c.edx + 0x1A0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020EB94;
    c.ecx = c.ecx >> 12u;
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020EB94;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_0020EB94:
    if (c.esi != R32(c.edi)) goto loc_0020EBE4;
    LoadSS(c, 1, R32(c.ebx + 0x8u));
    LoadSS(c, 0, R32(c.ebx));
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x24u;
    Push(c, c.ecx);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ebx + 0x4u));
    c.eax = c.esp + 0x38u;
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x0025CCD0, 0x0020EBDD);
    c.esp = c.esp + 0x10u;
    if (c.eax != 0) goto loc_0020EC13;
loc_0020EBE4:
    CallAt(c, 0x002061B0, 0x0020EBE9);
    LoadSS(c, 0, R32(c.edi + 0x1B4u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1B8u));
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1BCu));
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
loc_0020EC13:
    c.edx = R32(c.ebp + 0x14u);
    c.eax = R32(c.ebp + 0x10u);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    c.eax = c.ebx;
    c.ecx = c.edi;
    W32(c.esp + 0x2Cu, 0x0u);
    CallAt(c, 0x0020A2E0, 0x0020EC3A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x10);
}

// Actor_GrenadeThrowVelocity (0020FC20): the launch velocity (edx) to throw a grenade from eax to ecx at speed 600
// under g_gravity (0x94D450): high (esi set) or low arc, 0 when out of reach; then checked by 0x20CB50 (ret 4) (in:
// ECX, EAX, ESI, EDX)
void Actor_GrenadeThrowVelocity(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x8u;
    LoadSS(c, 4, R32(0x94D450u));
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);
    LoadSS(c, 3, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 0, R32(0x830F64u));
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);
    c.xmm[5] = c.xmm[4];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    c.xmm[5] = c.xmm[1];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];
    c.xmm[6] = c.xmm[3];
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];
    c.xmm[6] = c.xmm[2];
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];
    c.xmm[4] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    fa = c.xmm[4].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);
    if (fa > fb) {
        c.eax = 0u;
        c.esp = c.esp + 0x8u;
        return Ret(c, 0x4);
    }
    ua = c.esi;
    x87_push(c, double(F(c.esp)));
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    if (ua != 0) {
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
        goto loc_0020FCB5;
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }
loc_0020FCB5:
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    LoadSS(c, 0, R32(0x83EB20u));
    Push(c, c.ecx);
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    Push(c, c.ecx);
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }
    FstpF(c, c.esp + 0x10u);
    LoadSS(c, 4, R32(c.esp + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];
    c.xmm[5] = c.xmm[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];
    W32(c.edx, c.xmm[5].u[0]);
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(0x94D450u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    CallAt(c, 0x0020CB50, 0x0020FD19);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// Actor_GrenadeAimWithScatter (00211B00): the grenade target: the enemy's eye point pulled down toward its origin
// (0.75), the throw velocity from the eye (0x20FE20), and a random scatter (the title's rand, 0x8D5A70) scaled by
// the distance and the actor's accuracy (+0xD4, 1.2 minus it) (in: EAX, EBX, EDI)
void Actor_GrenadeAimWithScatter(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.ecx = c.ebx;
    CallAt(c, 0x002066E0, 0x00211B10);
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.ecx = R32(c.eax);
    c.edx = R32(c.ecx + 0x140u);
    W32(c.edi, c.edx);
    c.ecx = R32(c.eax);
    c.edx = R32(c.ecx + 0x144u);
    W32(c.edi + 0x4u, c.edx);
    c.eax = R32(c.eax);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.edi + 0x8u, c.ecx);
    c.edx = R32(c.esi + 0x4u);
    c.eax = R32(c.edx + 0x3Cu);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x002066E0, 0x00211B45);
    x87_push(c, double(F(c.edi)));
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB58u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x8u);
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    FstpF(c, c.esp + 0xCu);
    x87_push(c, double(F(c.edi + 0x4u)));
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    FstpF(c, c.esp + 0x10u);
    x87_push(c, double(F(c.esp + 0x14u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.esp + 0x10u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    x87_push(c, double(F(c.esp + 0xCu)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    CallAt(c, 0x0033ACF4, 0x00211BA0);
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(c.esp + 0x4u)));
    LoadSS(c, 2, R32(0x830F60u));
    c.edx = R32(c.esi + 0x4u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0xD4u);
    c.eax = R32(c.esp + 0x28u);
    c.edx = R32(c.edx + 0x3Cu);
    FstpF(c, c.esp + 0x4u);
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x4u);
    c.ecx = c.esp + 0x8u;
    W32(c.esp + 0x4u, c.xmm[2].u[0]);
    CallAt(c, 0x0020FE20, 0x00211BDB);
    c.eax = R32(0x8D5A70u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    LoadSS(c, 2, R32(0x8DB498u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x4u);
    c.eax = c.eax + 0x269EC3u;
    c.ecx = c.eax;
    c.ecx = c.ecx >> 17u;
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    if (int32_t(ua) < 0) {
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    }
    LoadSS(c, 3, R32(0x83EB20u));
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    FstpF(c, c.esp + 0x1Cu);
    LoadSS(c, 4, R32(0x83EBC8u));
    c.eax = c.eax + 0x269EC3u;
    c.xmm[1] = c.xmm[3];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x1Cu);
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    ua = c.eax;
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.xmm[0] = c.xmm[1];
    W32(c.esp + 0x1Cu, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    if (int32_t(ua) < 0) {
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    }
    c.xmm[1] = X86Xmm{};
    FstpF(c, c.esp + 0x1Cu);
    c.edx = R32(c.esp + 0x20u);
    c.eax = R32(c.esp + 0x24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    W32(c.edx, c.xmm[3].u[0]);
    W32(c.eax, c.xmm[2].u[0]);
    c.esi = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Actor_PointVisibilityCached (00211FA0): the actor's (ecx) visibility of its enemy: the cached value (+0x838) while
// it is fresh (+0x83C plus the age edx past level.time) and its bounds (+0x828, +0x82C) cover the arguments; else
// 0x210D10 for an enemy sentient with an entity, or the sight check (0x20EB50) to its point (ret 8) (in: ECX, EDX)
void Actor_PointVisibilityCached(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x83Cu);
    ua = c.eax;
    c.xmm[0] = X86Xmm{};
    Push(c, c.ebx);
    if (ua == 0) goto loc_00211FEF;
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_00211FEF;
    LoadSS(c, 1, R32(c.ecx + 0x838u));
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00211FEF;
    LoadSS(c, 1, R32(c.ecx + 0x828u));
    if (!(c.xmm[1].f[0] >= F(c.esp + 0x8u))) goto loc_00211FEF;
    LoadSS(c, 1, R32(c.ecx + 0x82Cu));
    if (!(c.xmm[1].f[0] >= F(c.esp + 0xCu))) goto loc_00211FEF;
    LoadSS(c, 0, R32(c.ecx + 0x838u));
    c.ebx = Pop(c);
    return Ret(c, 0x8);
loc_00211FEF:
    c.edx = R32(c.ecx + 0x4u);
    c.ebx = R32(c.edx + 0x8u);
    if (c.ebx != 0) {
        c.eax = R32(c.esp + 0xCu);
        c.edx = R32(c.esp + 0x8u);
        Push(c, c.eax);
        Push(c, c.edx);
        c.eax = c.ecx;
        CallAt(c, 0x00210D10, 0x0021200A);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    LoadSS(c, 1, R32(c.edx + 0xCu));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212059;
    LoadSS(c, 1, R32(c.edx + 0x10u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212059;
    LoadSS(c, 1, R32(c.edx + 0x14u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212059;
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.eax = c.esp;
    W32(c.eax, 0x0u);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x4u);
    c.eax = c.eax + 0xCu;
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = c.ecx;
    CallAt(c, 0x0020EB50, 0x00212059);
loc_00212059:
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Path_LookaheadMoveDelta (00212670): the move for this frame along the lookahead direction (+0x39C): 0 for no time;
// the lookahead refreshed (0x212450), the speed scaled by the cube root of the turn dot (at least 1e-6, at least
// 0.6), the length kept within the lookahead distance (+0x3B0) (ret 0xC) (in: ESI, EDI)
void Path_LookaheadMoveDelta(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.xmm[0] = X86Xmm{};
    LoadSS(c, 1, R32(c.esp + 0x8u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.eax = R32(c.esp + 0xCu);
        Push(c, 0x0u);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0xCu);
        c.ecx = c.esi;
        CallAt(c, 0x00212450, 0x00212698);
        LoadSS(c, 0, R32(c.esi + 0x3A8u));
        LoadSS(c, 1, R32(c.esi + 0x3ACu));
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x3A0u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x39Cu);
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        LoadSS(c, 1, R32(0x83F02Cu));
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        if (fa > fb) {
            W32(c.esp + 0xCu, c.xmm[1].u[0]);
        }
        x87_push(c, double(F(c.esp + 0xCu)));
        LoadSS(c, 0, R32(0x83EBA4u));
        { x87_push(c, 0.693147180559945309417); }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }
        { uint32_t ea = (uint32_t)(0x83F248u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
        { x87_push(c, 1.44269504088896340736); }
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }
        { double v = ST(c, 0); x87_push(c, v); }
        { ST(c, 0) = x87_round(c, ST(c, 0)); }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
        { ST(c, 0) = std::exp2(ST(c, 0)) - 1.0; }
        { x87_push(c, 1.0); }
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
        { ST(c, 0) = std::ldexp(ST(c, 0), (int)std::trunc(ST(c, 1))); }
        { ST(c, 1) = ST(c, 0); x87_pop(c); }
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }
        x87_push(c, double(F(0x83EBA4u)));
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);
        { ST(c, 0) = ST(c, 0); x87_pop(c); }
        if (da <= db) {
            LoadSS(c, 0, R32(c.esp + 0xCu));
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);
        if (c.xmm[0].f[0] > F(c.esi + 0x3B0u)) {
            LoadSS(c, 0, R32(c.esi + 0x3B0u));
        }
        LoadSS(c, 1, R32(c.esi + 0x39Cu));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        W32(c.edi, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(c.esi + 0x3A0u));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        W32(c.edi + 0x4u, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(c.esi + 0x3A4u));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        W32(c.edi + 0x8u, c.xmm[1].u[0]);
        return Ret(c, 0xC);
    }
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    W32(c.edi, c.xmm[0].u[0]);
    return Ret(c, 0xC);
}

// Path_SetLookaheadFromPoint (00212780): the lookahead direction (+0x39C) from the point (edi) to the lookahead
// point (+0x3CC), normalized in 2D with its length at +0x3B0 and the slope at +0x3A4, the lookahead index (+0x388)
// the last point, then refreshed (0x212450) (ret 4) (in: ESI, EDI)
void Path_SetLookaheadFromPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);
    LoadSS(c, 0, R32(c.esi + 0x3CCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);
    W32(c.esi + 0x39Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x3D0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);
    W32(c.esi + 0x3A0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x3D4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
    W32(c.esi + 0x3A4u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(c.esi + 0x39Cu));
    LoadSS(c, 0, R32(c.esi + 0x3A0u));
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    W32(c.esp, c.xmm[2].u[0]);
    x87_push(c, double(F(c.esp)));
    CallAt(c, 0x0033ACF4, 0x002127EE);
    FstpF(c, c.esp);
    x87_push(c, double(F(c.esp)));
    FstpF(c, c.esp);
    x87_push(c, double(F(0x83EAFCu)));
    LoadSS(c, 1, R32(c.esp));
    x87_push(c, double(F(c.esp)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    SetHigh8(c.eax, LahfOf(da, db));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EB20u));
        LoadSS(c, 2, R32(c.esi + 0x39Cu));
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
        W32(c.esi + 0x39Cu, c.xmm[2].u[0]);
        LoadSS(c, 2, R32(c.esi + 0x3A0u));
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
        W32(c.esi + 0x3A0u, c.xmm[2].u[0]);
    }
    c.xmm[2] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esi + 0x3B0u, c.xmm[1].u[0]);
    if (EvenParity(ua & ub)) {
        LoadSS(c, 0, R32(c.esi + 0x3A4u));
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
        goto loc_00212868;
    }
    c.xmm[0] = c.xmm[2];
loc_00212868:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x380u)));
    c.ecx = R32(c.esp + 0x8u);
    SetLow16(c.eax, (c.eax & 0xFFFF) - 1u);
    Push(c, c.ecx);
    W16(c.esi + 0x388u, uint16_t((c.eax & 0xFFFF)));
    Push(c, 0x0u);
    c.eax = c.edi;
    c.ecx = c.esi;
    W32(c.esi + 0x3A4u, c.xmm[0].u[0]);
    W32(c.esi + 0x3B8u, c.xmm[2].u[0]);
    CallAt(c, 0x00212450, 0x00212898);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// Path_FindPathBetweenPoints (002192C0): a path between two points: the nodes near each (0x2EA820, radius 192, up to
// 64) found for both, then the route between them (Path_RouteBetweenInsidePlanes); 0 when either has none (ret 0x18)
// (in: EAX, EBX)
void Path_FindPathBetweenPoints(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x208u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x220u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x220u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.ecx = c.esp + 0x24u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x002192FA);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);
    if (ua != 0) {
        c.esi = R32(c.esp + 0x220u);
        c.edx = c.esp + 0x10u;
        Push(c, c.edx);
        Push(c, c.ebx);
        Push(c, c.ebp);
        Push(c, c.edi);
        c.eax = c.esp + 0x24u;
        Push(c, 0x43400000u);
        Push(c, c.eax);
        c.eax = 0xFFFFFFFEu;
        c.ecx = 0x40u;
        CallAt(c, 0x002EA820, 0x0021932D);
        c.esp = c.esp + 0x18u;
        if (c.eax != 0) goto loc_00219342;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x208u;
    return Ret(c, 0x18);
loc_00219342:
    c.ecx = R32(c.esp + 0x22Cu);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x224u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x228u);
    Push(c, c.edx);
    c.ecx = c.edi;
    c.edi = R32(c.esp + 0x20u);
    Push(c, c.eax);
    c.edx = c.ebx;
    c.esi = c.ebp;
    CallAt(c, 0x00219180, 0x0021937A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x208u;
    return Ret(c, 0x18);
}

// Actor_FindPathToPoint (00219A70): the actor's (ebp) path to a point: an existing path kept when it already ends
// there (0x1FCE60); else cleared, the boundary planes taken when asked (0x1FA6E0), the start node
// (Sentient_CachedNearestNode, radius 192) and the route searched from it (ret 0x14)
void Actor_FindPathToPoint(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x38u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    if (int16_t(uint32_t(R16(c.ebp + 0x740u))) > int16_t((c.edi & 0xFFFF))) {
        c.eax = R32(c.esp + 0x48u);
        c.ecx = R32(c.esp + 0x44u);
        c.esi = c.ebp + 0x3C0u;
        Push(c, c.eax);
        c.eax = c.esi;
        CallAt(c, 0x001FCE60, 0x00219A9B);
        if (c.eax == 0) goto loc_00219B77;
        Push(c, c.ebx);
        c.ebx = R32(c.ebp);
        c.ebx = c.ebx + 0x140u;
        CallAt(c, 0x001FEE70, 0x00219AB2);
        W16(c.esi + 0x380u, uint16_t((c.edi & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.edi & 0xFFFF)));
        W32(c.ebp + 0x7C4u, c.edi);
        c.ebx = Pop(c);
    }
    if (R32(c.esp + 0x4Cu) != c.edi) {
        c.esi = c.esp + 0xCu;
        c.edx = c.esp + 0x1Cu;
        c.ecx = c.ebp;
        CallAt(c, 0x001FA6E0, 0x00219ADC);
        c.esi = c.eax;
        goto loc_00219AE2;
    }
    c.esi = 0u;
loc_00219AE2:
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x4u);
    Push(c, 0x43400000u);
    Push(c, 0x1u);
    Push(c, c.esi);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    c.edx = c.esp + 0x30u;
    Push(c, c.edx);
    CallAt(c, 0x002095C0, 0x00219AFD);
    if (c.eax == 0) goto loc_00219B77;
    ua = c.esi;
    c.edx = R32(c.esp + 0x50u);
    c.ecx = R32(c.ebp + 0x4u);
    Push(c, c.edx);
    if (ua != 0) {
        Push(c, c.esi);
        c.edx = c.esp + 0x14u;
        Push(c, c.edx);
        c.edx = R32(c.ecx + 0x1Cu);
        Push(c, 0x45C80000u);
        Push(c, c.edx);
        c.edx = c.ecx + 0xCu;
        Push(c, c.edx);
        c.edx = R32(c.ebp);
        c.edx = c.edx + 0x140u;
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = R32(c.ecx + 0x4u);
        c.ecx = R32(c.esp + 0x64u);
        Push(c, c.eax);
        c.ebp = c.ebp + 0x3C0u;
        Push(c, c.ebp);
        c.eax = c.esp + 0x44u;
        CallAt(c, 0x00218A40, 0x00219B43);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x30u;
        return Ret(c, 0x14);
    }
    c.edx = R32(c.ecx + 0x1Cu);
    Push(c, 0x45C80000u);
    Push(c, c.edx);
    c.edx = R32(c.ebp);
    c.edx = c.edx + 0x140u;
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x5Cu);
    c.ebp = c.ebp + 0x3C0u;
    c.edi = c.ecx + 0xCu;
    Push(c, c.ebp);
    CallAt(c, 0x00218B30, 0x00219B77);
loc_00219B77:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
}

// Actor_FindPathNearPoint (00219B80): the actor's (ebp) path cleared and a new one to near a point: inside its
// boundary planes when asked and it has some (Path_RouteNearPointInsidePlanes), else Path_RouteNearPoint (ret 0x14)
void Actor_FindPathNearPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x3Cu);
    c.ebx = R32(c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ebp + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    c.esi = c.edi;
    CallAt(c, 0x001FEE70, 0x00219BA1);
    c.eax = R32(c.esp + 0x50u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    W16(c.edi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.edi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.ebp + 0x7C4u, c.ebx);
    if (ua == ub) goto loc_00219C07;
    c.esi = c.esp + 0x10u;
    c.edx = c.esp + 0x20u;
    c.ecx = c.ebp;
    CallAt(c, 0x001FA6E0, 0x00219BCE);
    c.ecx = c.eax;
    if (c.ecx == c.ebx) goto loc_00219C07;
    c.eax = R32(c.esp + 0x54u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x50u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x50u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    Push(c, c.edx);
    c.edx = R32(c.ebp + 0x4u);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.edx);
    Push(c, c.edi);
    c.eax = c.eax + 0x140u;
    c.edi = c.ecx;
    c.ebx = c.esi;
    CallAt(c, 0x00218DB0, 0x00219BFD);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
loc_00219C07:
    c.eax = R32(c.esp + 0x54u);
    c.ecx = R32(c.esp + 0x4Cu);
    c.edx = R32(c.esp + 0x48u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0x4u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, c.edx);
    c.eax = c.eax + 0x140u;
    Push(c, c.edi);
    CallAt(c, 0x00218E50, 0x00219C2B);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
}

// Actor_Exposed_PickCoverOrReacquire (0021D300): the exposed state's choice: the enemy refreshed (Actor_UpdateSight,
// Actor_SelectEnemy), 5 without one; mode 1 looks for cover (Actor_FindNearbyCoverNode, 1 when found); else the last
// check time (+0x81C) set and the reacquire step chosen by visibility (+0x28 = 0xC8 seen or 0xCA not, timers
// +0x2C/+0x34) (in: ECX, EDX)
void Actor_Exposed_PickCoverOrReacquire(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    ua = c.ecx;
    Push(c, c.edi);
    c.edi = c.edx;
    if (ua != 0) goto loc_0021D330;
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x0021D316);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0021D31E);
    c.ecx = R32(c.esi + 0x4u);
    c.eax = R32(c.ecx + 0x3Cu);
    if (c.eax != 0) goto loc_0021D330;
    c.edi = Pop(c);
    c.eax = 0x5u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021D330:
    if (c.edi != 0x1u) {
        c.eax = 0u;
        c.ecx = c.esi;
        CallAt(c, 0x0021C9D0, 0x0021D33E);
        if (c.eax == 0) goto loc_0021D356;
        c.edi = Pop(c);
        c.eax = 0x1u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edx = R32(0x98540Cu);
    W32(c.esi + 0x81Cu, c.edx);
loc_0021D356:
    c.eax = R32(c.esi + 0x830u);
    Push(c, c.eax);
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    CallAt(c, 0x00212190, 0x0021D368);
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(c.esi + 0x28u, 0xC8u);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 1u;
        W32(c.esi + 0x2Cu, c.ecx);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 0x1F5u;
        c.edi = Pop(c);
        W32(c.esi + 0x34u, c.edx);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    W32(c.esi + 0x28u, 0xCAu);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.esi + 0x2Cu, c.eax);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x1F5u;
    c.edi = Pop(c);
    W32(c.esi + 0x34u, c.ecx);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_StartExposedStand (0021D3C0): the actor's (edi) path cleared, state +0x12C 3 and the stand anim script
// (0x987A98, mode 4); a make-way request (+0x1390) ended when its partner is close (30) and stopped, else
// Actor_FindNearbyActor; then cover or the visibility state by how long ago the enemy was seen (in: EDI)
void Actor_StartExposedStand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    Push(c, c.esi);
    c.esi = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x0021D3D5);
    c.ebx = 0u;
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    c.edx = R32(c.edi + 0x1390u);
    ua = c.edx; ub = c.ebx;
    c.esi = 0x987A98u;
    W32(c.edi + 0x7C4u, c.ebx);
    W32(c.edi + 0x12Cu, 0x3u);
    W32(c.edi + 0x254u, c.esi);
    W32(c.edi + 0x27Cu, 0x4u);
    W8(c.edi + 0x285u, uint8_t((c.ebx & 0xFF)));
    if (ua == ub) goto loc_0021D4B3;
    c.ecx = R32(c.edx + 0x240u);
    if (c.ecx == c.ebx) goto loc_0021D4AC;
    LoadSS(c, 1, R32(c.ecx + 0x2A0u));
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021D4B3;
    LoadSS(c, 1, R32(c.ecx + 0x2A4u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021D4B3;
    if (c.ecx == c.ebx) goto loc_0021D4AC;
    c.eax = R32(c.edi);
    if (R32(c.ecx + 0x1390u) != c.eax) goto loc_0021D4AC;
    LoadSS(c, 1, R32(c.edx + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);
    LoadSS(c, 0, R32(c.edx + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EE3Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0021D4AC;
    W32(c.ecx + 0x1390u, c.ebx);
    W32(c.edi + 0x1390u, c.ebx);
    goto loc_0021D4B3;
loc_0021D4AC:
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021D4B3);
loc_0021D4B3:
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    Push(c, 0x7D0u);
    c.esi = c.edi;
    CallAt(c, 0x00212190, 0x0021D4C5);
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = 0x1u;
    if (EvenParity(ua & ub)) goto loc_0021D546;
    c.eax = R32(c.edi + 0x4u);
    if (R32(c.eax + 0x4u) != 0x2u) goto loc_0021D53D;
    c.ecx = R32(c.eax + 0x3Cu);
    c.ecx = c.ecx - R32(0x985378u);
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = R32(0x98540Cu);
    c.ecx = c.eax + c.eax * 4;
    c.ecx = c.ecx << 4u;
    c.edx = c.edx - R32(c.ecx + c.edi * 1 + 0x85Cu);
    if (int32_t(c.edx) >= int32_t(0x2710u)) goto loc_0021D53D;
    c.eax = 0u;
    c.ecx = c.edi;
    CallAt(c, 0x0021C9D0, 0x0021D51E);
    if (c.eax != 0) {
        c.esi = c.ebx;
        c.eax = c.edi;
        CallAt(c, 0x00200110, 0x0021D52B);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = 0x1u;
    c.esi = c.edi;
    CallAt(c, 0x00201380, 0x0021D53A);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_0021D53D:
    c.eax = c.ebx;
    c.esi = c.edi;
    CallAt(c, 0x00201380, 0x0021D546);
loc_0021D546:
    c.eax = c.eax | 0xFFFFFFFFu;
    c.ecx = c.edi;
    CallAt(c, 0x0021C9D0, 0x0021D550);
    if (c.eax != 0) {
        c.eax = R32(c.edi + 0xA0u);
        W32(c.edi + c.eax * 8 + 0x38u, c.ebx);
        c.ecx = R32(c.edi + 0xA0u);
        W32(c.edi + c.ecx * 8 + 0x3Cu, c.ebx);
        W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);
        c.eax = c.edi;
        CallAt(c, 0x001FD860, 0x0021D575);
        c.edx = R32(c.edi + 0xBCu);
        W32(c.edi + c.edx * 4 + 0xA4u, c.ebx);
    }
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Live_SetPlayerStateFlag (00221920): a state flag (ebx) set or cleared (the byte argument) in a local player's word
// (+0x6C of the player ecx, player 0 when +0x4470 is 1) of the session (esi); when it changed, sent to the online
// service (0xD3EE3 with the session handle +0x14 and +0x4410/+0x4414), and for flag 0x10 the matching notification
// (0xD4ACA, 3, set or not) (ret 4) (in: ESI, EAX, EBX)
void Live_SetPlayerStateFlag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(c.esi + 0x4470u) == 0x1u) {
        c.ecx = 0u;
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));
    ua = (c.eax & 0xFF);
    Push(c, c.edi);
    if (ua != 0) {
        c.eax = c.ecx;
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
        c.edx = c.eax + c.esi * 1 + 0x6Cu;
        c.eax = R32(c.edx);
        c.edi = c.eax;
        c.edi = c.edi & c.ebx;
        if (c.edi == c.ebx) goto loc_002219D0;
        Push(c, 0x0u);
        c.eax = c.eax | c.ebx;
        Push(c, 0x0u);
        W32(c.edx, c.eax);
        c.edx = R32(c.esi + 0x4414u);
        Push(c, c.edx);
        c.edx = R32(c.esi + 0x4410u);
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = R32(c.esi + 0x14u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x000D3EE3, 0x0022196F);
        if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_002219D0;
        c.ecx = R32(c.esi + 0x14u);
        Push(c, 0x1u);
        Push(c, 0x3u);
        Push(c, c.ecx);
        CallAt(c, 0x000D4ACA, 0x00221981);
        c.edi = Pop(c);
        return Ret(c, 0x4);
    }
    c.edx = c.ecx;
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0xFE8u));
    c.edi = R32(c.edx + c.esi * 1 + 0x6Cu);
    ua = c.ebx; ub = c.edi;
    c.edx = c.edx + c.esi * 1 + 0x6Cu;
    if ((ua & ub) == 0) goto loc_002219D0;
    Push(c, 0x0u);
    c.eax = c.ebx;
    c.eax = ~c.eax;
    c.eax = c.eax & c.edi;
    Push(c, 0x0u);
    W32(c.edx, c.eax);
    c.edx = R32(c.esi + 0x4414u);
    Push(c, c.edx);
    c.edx = R32(c.esi + 0x4410u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esi + 0x14u);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000D3EE3, 0x002219BE);
    if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_002219D0;
    c.ecx = R32(c.esi + 0x14u);
    Push(c, 0x0u);
    Push(c, 0x3u);
    Push(c, c.ecx);
    CallAt(c, 0x000D4ACA, 0x002219D0);
loc_002219D0:
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// SP_props_skyportal (0024F9A0): the props_skyportal spawn function: the fov (default 90), fog color, fog near and
// fog far spawn keys read and formatted ("%.2f %.2f %.2f %.1f %i ...") into a config string (in: ECX)
void SP_props_skyportal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x24u;
    SetLow8(c.ecx, uint32_t(R8(0x98BC94u)));
    Push(c, c.ebx);
    c.eax = 0x1u;
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ecx = R32(0x98BC94u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x83AF3Cu;
        W32(0x98BC94u, c.ecx);
        CallAt(c, 0x00292FE0, 0x0024F9D3);
        W32(0x98BC90u, c.eax);
    }
    c.edx = R32(0x98BC90u);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    Push(c, 0x42B40000u);
    CallAt(c, 0x00249DA0, 0x0024F9ED);
    c.xmm[0] = X86Xmm{};
    c.ebx = R32(0x98BC94u);
    c.esp = c.esp + 0x8u;
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83AF30u;
        W32(0x98BC94u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024FA23);
        W32(0x98BC8Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x83AF28u;
        W32(0x98BC94u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024FA40);
        W32(0x98BC88u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {
        c.ebx = c.ebx | 0x8u;
        c.edx = 0x83AF20u;
        W32(0x98BC94u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024FA5D);
        W32(0x98BC84u, c.eax);
    }
    c.eax = R32(0x98BC8Cu);
    c.ecx = c.esp + 0x24u;
    c.edi = c.esp + 0x18u;
    CallAt(c, 0x00249CD0, 0x0024FA74);
    c.edx = R32(0x98BC88u);
    Push(c, 0x0u);
    c.edi = c.esp + 0x14u;
    c.esi = c.eax;
    CallAt(c, 0x00249D40, 0x0024FA87);
    c.edx = R32(0x98BC84u);
    Push(c, 0x12Cu);
    c.edi = c.esp + 0x14u;
    c.esi = c.esi + c.eax;
    CallAt(c, 0x00249D40, 0x0024FA9D);
    x87_push(c, double(F(c.esp + 0x34u)));
    c.ecx = R32(c.esp + 0x14u);
    c.edx = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.esp = c.esp - 0x18u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    c.esi = c.esi + c.eax;
    x87_push(c, double(F(c.esp + 0x48u)));
    c.eax = R32(c.ebp + 0x8u);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.esp + 0x44u)));
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, c.esi);
    x87_push(c, double(F(c.esp + 0x38u)));
    c.esp = c.esp - 0x20u;
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.eax + 0x148u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.eax + 0x144u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.eax + 0x140u)));
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, 0x83AEF4u);
    CallAt(c, 0x002A93D0, 0x0024FAFC);
    Push(c, c.eax);
    Push(c, 0xAu);
    CallAt(c, 0x002BFD80, 0x0024FB04);
    c.esp = c.esp + 0x50u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Player_SetVehicleHudConfigstrings (0024FEF0): the player's (eax) vehicle HUD config strings: 13 the vehicle's name
// (or "none"), 14 its health fraction (at most 1), 15 its weapon's name; "none" when the player has no vehicle with
// a driver (in: EAX)
void Player_SetVehicleHudConfigstrings(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x23Cu);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x5F4u);
    if (c.esi == 0) goto loc_0024FFEB;
    c.eax = R32(c.esi + 0x240u);
    if (c.eax == 0) goto loc_0024FFEB;
    c.ecx = R32(c.eax + 0x2D0u);
    if (c.ecx == 0) goto loc_0024FFEB;
    c.ecx = R32(c.eax + 0xECu);
    if (c.ecx == 0) goto loc_0024FFEB;
    c.ecx = c.ecx + 0x6u;
    if (c.ecx == 0) goto loc_0024FFEB;
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0024FFEB;
    c.eax = R32(c.eax + 0xECu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_0024FF53;
    }
    c.eax = 0u;
loc_0024FF53:
    Push(c, c.eax);
    Push(c, 0x82DDD4u);
    CallAt(c, 0x002A93D0, 0x0024FF5E);
    Push(c, c.eax);
    Push(c, 0xDu);
    CallAt(c, 0x002BFD80, 0x0024FF66);
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x354u)));
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x350u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83EB20u));
    c.esp = c.esp + 0x10u;
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    if (fa > fb) {
        W32(c.esp + 0x4u, c.xmm[1].u[0]);
    }
    x87_push(c, double(F(c.esp + 0x4u)));
    c.esp = c.esp - 0x8u;
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, 0x8325B4u);
    CallAt(c, 0x002A93D0, 0x0024FFAA);
    Push(c, c.eax);
    Push(c, 0xEu);
    CallAt(c, 0x002BFD80, 0x0024FFB2);
    c.edx = R32(c.esi + 0x240u);
    c.esi = R32(c.edx + 0xF0u);
    CallAt(c, 0x002ACB00, 0x0024FFC3);
    c.ecx = R32(0x95F4D8u);
    c.eax = (c.eax & 0xFF);
    c.eax = R32(c.ecx + c.eax * 4);
    c.edx = R32(c.eax + 0x10u);
    Push(c, c.edx);
    Push(c, 0x82DDD4u);
    CallAt(c, 0x002A93D0, 0x0024FFDD);
    Push(c, c.eax);
    Push(c, 0xFu);
    CallAt(c, 0x002BFD80, 0x0024FFE5);
    c.esp = c.esp + 0x24u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0024FFEB:
    Push(c, 0x832430u);
    Push(c, 0x82DDD4u);
    CallAt(c, 0x002A93D0, 0x0024FFFA);
    Push(c, c.eax);
    Push(c, 0xDu);
    CallAt(c, 0x002BFD80, 0x00250002);
    c.esp = c.esp + 0x10u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_SpawnLightColor (00258220): the light (default 100) and color (default 1 1 1) spawn keys packed into a colour
// word (each channel times 255, the light times 0.25, at most 255) for the entity (in: ESI)
void G_SpawnLightColor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(0x98E440u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x83B07Cu;
        W32(0x98E440u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00258243);
        W32(0x98E43Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B074u;
        W32(0x98E440u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00258260);
        W32(0x98E438u, c.eax);
    }
    c.edx = R32(0x98E43Cu);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x42C80000u);
    CallAt(c, 0x00249DA0, 0x0025827A);
    LoadSS(c, 0, R32(0x83EB20u));
    c.ebx = c.eax;
    c.eax = R32(0x98E438u);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp + 0x18u;
    c.edi = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x00249CD0, 0x002582AB);
    if (c.ebx == 0) {
        if (c.eax == 0) goto loc_00258343;
    }
    LoadSS(c, 1, R32(c.esp + 0x18u));
    LoadSS(c, 0, R32(0x83EB8Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edi = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.edi) > int32_t(0xFFu)) {
        c.edi = 0xFFu;
    }
    LoadSS(c, 1, R32(c.esp + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.edx) > int32_t(0xFFu)) {
        c.edx = 0xFFu;
    }
    LoadSS(c, 1, R32(c.esp + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.ecx) > int32_t(0xFFu)) {
        c.ecx = 0xFFu;
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    if (int32_t(c.eax) > int32_t(0xFFu)) {
        c.eax = 0xFFu;
    }
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.ecx;
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.edx;
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.edi;
    W32(c.esi + 0xA8u, c.eax);
loc_00258343:
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x40u;
    W32(c.esi + 0x33Cu, 0x5u);
    if ((ua & ub) == 0) {
        W32(c.esi + 0x330u, 0x1u);
    }
    c.edi = c.esi;
    W8(c.esi + 0x298u, uint8_t(0x7u));
    W32(c.esi + 0xD4u, 0x80u);
    W8(c.esi, uint8_t(0x4u));
    CallAt(c, 0x002D7FE0, 0x0025837B);
    LoadSS(c, 0, R32(c.esi + 0x2FCu));
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esi + 0x14u, 0x0u);
    c.ecx = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.ecx);
    c.edx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.edx);
    c.eax = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.eax);
    SetHigh8(c.eax, LahfOf(fa, fb));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = Pop(c);
    c.ebx = Pop(c);
    if (!EvenParity(ua & ub)) {
        LoadSS(c, 0, R32(0x83EB90u));
        W32(c.esi + 0x2FCu, c.xmm[0].u[0]);
    }
    c.eax = uint32_t(sse_cvtt(F(c.esi + 0x2FCu)));
    ua = c.eax;
    W32(c.esi + 0x40u, c.eax);
    if (int32_t(ua) <= 0) {
        W32(c.esi + 0x40u, 0x1u);
    }
    c.eax = R32(c.esi + 0x40u);
    W32(c.esi + 0x324u, c.eax);
    W32(c.esi + 0x320u, c.eax);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// G_VehicleGetScriptTagOrigin (0025A810): the origin of a vehicle's script tag (the index argument, name hash
// 0x9886F8): the bone of the entity's model (DObj_GetBoneIndex), "Script vehicle [%s] needs [%s]" when missing; the
// tag's position copied out, scaled for a type-2 vehicle (in: EBX)
void G_VehicleGetScriptTagOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    c.eax = R32(c.ebx + 0x248u);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
    c.eax = R32(c.ebx + 0x22Cu);
    c.edx = R32(c.ecx * 4 + 0x950A28u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax;
    W32(c.esp + 0xCu, c.edx);
    if (ua != 0) {
        c.ecx = R32(c.ebp + 0x8u);
        c.esi = R32(c.ecx * 4 + 0x9886F8u);
        CallAt(c, 0x0023AEA0, 0x0025A84E);
        c.esi = c.eax;
        if (int32_t(c.esi) < 0) goto loc_0025A885;
        c.edi = c.ebx;
        CallAt(c, 0x002D7210, 0x0025A85B);
        c.eax = R32(c.ebx + 0x22Cu);
        c.ecx = R32(c.eax + 0x20u);
        if (c.ecx != 0) goto loc_0025A871;
        c.eax = 0u;
        goto loc_0025A87C;
    }
    c.esi = c.esi | 0xFFFFFFFFu;
    goto loc_0025A885;
loc_0025A871:
    c.edx = uint32_t(R8(c.eax + 0x60u));
    c.edx = c.edx << 6u;
    c.eax = c.edx + c.ecx * 1 + 0x30u;
loc_0025A87C:
    c.edi = c.esi;
    c.edi = c.edi << 6u;
    c.edi = c.edi + c.eax;
    if (c.edi != 0) goto loc_0025A8B1;
loc_0025A885:
    c.eax = R32(c.ebx + 0x264u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_0025A896;
    }
    c.eax = 0u;
loc_0025A896:
    c.ecx = R32(c.ebp + 0x8u);
    c.edx = R32(c.ecx * 4 + 0x8DAEA0u);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, 0x83A0ECu);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0025A8AE);
    c.esp = c.esp + 0x10u;
loc_0025A8B1:
    c.ecx = R32(c.edi + 0x30u);
    c.eax = R32(c.ebp + 0xCu);
    W32(c.eax, c.ecx);
    c.edx = R32(c.edi + 0x34u);
    W32(c.eax + 0x4u, c.edx);
    c.ecx = R32(c.edi + 0x38u);
    W32(c.eax + 0x8u, c.ecx);
    if (uint32_t(R8(c.ebx + 0x297u)) != 0x2u) goto loc_0025A94B;
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.ecx = R32(c.esp + 0xCu);
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }
    c.xmm[1] = c.xmm[0];
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }
    c.xmm[2] = c.xmm[0];
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.ecx + 0x1B0u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x10u));
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0025A94B;
    x87_push(c, double(F(c.esp + 0x10u)));
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    FstpF(c, c.esp + 0xCu);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }
    c.xmm[1] = c.xmm[0];
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 1, R32(c.ecx + 0x1B0u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBA8u);
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
loc_0025A94B:
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// SP_func_pendulum (0025ABE0): the func_pendulum spawn function: speed (default 30), dmg (2) and phase spawn keys,
// the brush model set, the swing period from the length (at least 8) and g_gravity, the trajectory set from the
// angles
void SP_func_pendulum(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    c.ebx = R32(0x98E920u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833A44u;
        W32(0x98E920u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AC04);
        W32(0x98E91Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B060u;
        W32(0x98E920u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AC21);
        W32(0x98E918u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x83B050u;
        W32(0x98E920u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AC3E);
        W32(0x98E914u, c.eax);
    }
    c.edx = R32(0x98E91Cu);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, 0x41F00000u);
    CallAt(c, 0x00249DA0, 0x0025AC58);
    c.esi = R32(c.esp + 0x20u);
    c.edx = R32(0x98E918u);
    c.edi = c.esi + 0x358u;
    Push(c, 0x2u);
    CallAt(c, 0x00249D40, 0x0025AC6F);
    c.edx = R32(0x98E914u);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x0025AC81);
    c.esp = c.esp + 0x14u;
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AC8B);
    x87_push(c, double(F(c.esi + 0xE8u)));
    { ST(c, 0) = std::fabs(ST(c, 0)); }
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<float>(ea) = (float)ST(c, 0); }
    x87_push(c, double(F(0x83ED78u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        LoadSS(c, 0, R32(0x83ED78u));
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
    }
    x87_push(c, double(F(c.esp + 0x18u)));
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    { uint32_t ea = (uint32_t)(0x83F118u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(0x83EB9Cu)));
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }
    CallAt(c, 0x001F0BF4, 0x0025ACD6);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    c.edi = c.eax;
    W32(c.esi + 0x1Cu, c.edi);
    CallAt(c, 0x002583F0, 0x0025ACE2);
    c.edx = R32(c.esi + 0x140u);
    c.ecx = R32(c.esi + 0x148u);
    W32(c.esi + 0x20u, c.edx);
    c.eax = R32(c.esi + 0x144u);
    W32(c.esi + 0x28u, c.ecx);
    c.ecx = R32(c.esi + 0x158u);
    W32(c.esi + 0x24u, c.eax);
    c.edx = R32(c.esi + 0x150u);
    W32(c.esi + 0x44u, c.edx);
    c.eax = R32(c.esi + 0x154u);
    c.xmm[0].f[0] = float(int32_t(c.edi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);
    W32(c.esi + 0x40u, c.edi);
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    LoadSS(c, 0, R32(c.esp + 0x10u));
    c.edi = Pop(c);
    W32(c.esi + 0x48u, c.eax);
    W32(c.esi + 0x4Cu, c.ecx);
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x38u, 0x4u);
    W32(c.esi + 0x58u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// SP_func_static (0025AF90): the func_static spawn function: the brush model set and the entity initialised
// (0x2583F0), its origin kept as the base position; spawnflag 1 unlinks it; a health key (unless spawnflag 0x10)
// makes it take damage (+0x29C); spawnflags 2 or 4 make it damageable with 9999 health, the scale +0x38C times 1000
// (1000 when unset) and +0x370 4 when unset
void SP_func_static(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AF9D);
    CallAt(c, 0x002583F0, 0x0025AFA2);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A0u)));
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    c.ebx = 0x1u;
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    W32(c.esi + 0x28u, c.edx);
    W32(c.esi + 0x33Cu, 0xBu);
    if ((ua & ub) != 0) {
        c.eax = c.esi + 0xD0u;
        W32(c.eax, 0x0u);
        CallAt(c, 0x002AACB0, 0x0025AFE7);
    }
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_0025B037;
    if ((uint32_t(R8(0x98E93Cu)) & (c.ebx & 0xFF)) == 0) {
        c.eax = R32(0x98E93Cu);
        c.eax = c.eax | c.ebx;
        c.edx = 0x8367C8u;
        W32(0x98E93Cu, c.eax);
        CallAt(c, 0x00292FE0, 0x0025B00E);
        W32(0x98E938u, c.eax);
    }
    c.edx = R32(0x98E938u);
    Push(c, c.edi);
    Push(c, 0x0u);
    c.edi = c.esp + 0x14u;
    CallAt(c, 0x00249D40, 0x0025B025);
    c.eax = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x4u;
    ua = c.eax;
    c.edi = Pop(c);
    if (ua == 0) goto loc_0025B037;
    W32(c.esi + 0x29Cu, c.ebx);
loc_0025B037:
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x6u) == 0) goto loc_0025B09B;
    LoadSS(c, 0, R32(c.esi + 0x38Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EB9Cu));
        goto loc_0025B06F;
    }
    LoadSS(c, 0, R32(c.esi + 0x38Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);
loc_0025B06F:
    c.eax = R32(c.esi + 0x370u);
    ua = c.eax;
    W32(c.esi + 0x38Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x29Cu, c.ebx);
    W32(c.esi + 0x350u, 0x270Fu);
    if (ua != 0) goto loc_0025B09B;
    W32(c.esi + 0x370u, 0x4u);
loc_0025B09B:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_VehiclePopOut (0025BA30): the player (argument) popped out of the vehicle it uses ("G_VehiclePopOut: Popout
// disabled" unless flag 0x100000): unlinked, moved to the vehicle's tag_player or tag_popout (by flag 0x400000), and
// linked to it; an error when the tag is missing or the link fails
void G_VehiclePopOut(X86Context& c) {
    c.esp = c.esp - 0x40u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x48u);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x23Cu);
    Push(c, 0x839FB0u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0025BA4B);
    c.eax = R32(c.edi + 0xC0u);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0x100000u) == 0) goto loc_0025BB56;
    c.edx = R32(c.ebp + 0x1A0u);
    if (c.edx == 0) goto loc_0025BB56;
    Push(c, c.ebx);
    c.ecx = c.edx;
    Push(c, c.esi);
    c.ecx = c.ecx & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0025BA96;
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.ebx) goto loc_0025BA96;
    c.esi = R32(c.ecx * 8 + 0x97A968u);
loc_0025BA96:
    c.ecx = R32(c.esi + 0x1A0u);
    if (c.ecx == 0) goto loc_0025BB54;
    if ((R32(c.esi + 0x134u) & 0x200000u) != 0) goto loc_0025BB54;
    if ((c.eax & 0x400000u) != 0) {
        c.eax = c.eax & 0xFFBFFFFFu;
        W32(c.edi + 0xC0u, c.eax);
        c.eax = R32(c.esi + 0x248u);
        c.ebx = R32(c.eax + 0x2B0u);
        c.edi = 0x838A54u;
        goto loc_0025BAF5;
    }
    c.eax = c.eax | 0x400000u;
    W32(c.edi + 0xC0u, c.eax);
    c.ecx = R32(c.esi + 0x248u);
    c.ebx = R32(c.ecx + 0x2B8u);
    c.edi = 0x839FD4u;
loc_0025BAF5:
    if (int32_t(c.ebx) < 0) {
        Push(c, c.edi);
        Push(c, 0x839F70u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x0025BB06);
        c.esp = c.esp + 0xCu;
    }
    c.eax = c.ebp;
    CallAt(c, 0x002B7900, 0x0025BB10);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    Push(c, c.ebx);
    Push(c, c.esi);
    CallAt(c, 0x002E3780, 0x0025BB1C);
    c.ecx = c.esp + 0x4Cu;
    c.eax = c.ebp;
    CallAt(c, 0x0024EEC0, 0x0025BB27);
    Push(c, 0x82EEC0u);
    Push(c, 0x82EEC0u);
    Push(c, c.esi);
    SetLow8(c.eax, 0u);
    c.ecx = c.edi;
    c.edx = c.ebp;
    CallAt(c, 0x002E44B0, 0x0025BB3D);
    c.esp = c.esp + 0x18u;
    if (c.eax != 0) goto loc_0025BB54;
    Push(c, c.edi);
    Push(c, 0x839F3Cu);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0025BB51);
    c.esp = c.esp + 0xCu;
loc_0025BB54:
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0025BB56:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// Matrix33_Inverse (00294E80): the inverse of a 3x3 matrix (eax) into ecx: the cofactors divided by the determinant
// (in: EAX, ECX)
void Matrix33_Inverse(X86Context& c) {
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x1Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.ecx, c.xmm[1].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x8u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x14u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x10u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0xCu);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x14u, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x18u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    LoadSS(c, 3, R32(c.eax + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);
    return Ret(c);
}

// FS_CopyFile (00297DF0): Q3's FS_CopyFile: journal.dat and journaldata.dat skipped; the source read whole ("Short
// read in FS_Copyfiles()") and written to the destination ("Short write in FS_Copyfiles()") (in: ECX, EAX)
void FS_CopyFile(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    Push(c, 0x838094u);
    Push(c, c.edi);
    c.esi = c.eax;
    CallAt(c, 0x001EFB10, 0x00297E01);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) goto loc_00297EE5;
    Push(c, 0x838084u);
    Push(c, c.edi);
    CallAt(c, 0x001EFB10, 0x00297E17);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) goto loc_00297EE5;
    Push(c, 0x838080u);
    Push(c, c.edi);
    CallAt(c, 0x001EFFB3, 0x00297E2D);
    c.edi = c.eax;
    c.esp = c.esp + 0x8u;
    if (c.edi == 0) goto loc_00297EE5;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, 0x2u);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x001F06FB, 0x00297E46);
    Push(c, c.edi);
    CallAt(c, 0x001F062B, 0x00297E4C);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.edi);
    c.ebx = c.eax;
    CallAt(c, 0x001F06FB, 0x00297E58);
    Push(c, c.ebx);
    CallAt(c, 0x00042C10, 0x00297E5E);
    Push(c, c.edi);
    Push(c, c.ebx);
    c.ebp = c.eax;
    Push(c, 0x1u);
    Push(c, c.ebp);
    CallAt(c, 0x001F019A, 0x00297E6A);
    c.esp = c.esp + 0x30u;
    if (c.eax != c.ebx) {
        Push(c, 0x838060u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x00297E7D);
        c.esp = c.esp + 0x8u;
    }
    Push(c, c.edi);
    CallAt(c, 0x001F0790, 0x00297E86);
    c.esp = c.esp + 0x4u;
    CallAt(c, 0x00295EB0, 0x00297E8E);
    if (c.eax == 0) {
        Push(c, 0x83805Cu);
        Push(c, c.esi);
        CallAt(c, 0x001EFFB3, 0x00297E9D);
        c.esi = c.eax;
        c.esp = c.esp + 0x8u;
        if (c.esi != 0) goto loc_00297EB4;
    }
    Push(c, c.ebp);
    CallAt(c, 0x000428D0, 0x00297EAC);
    c.esp = c.esp + 0x4u;
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_00297EB4:
    Push(c, c.esi);
    Push(c, c.ebx);
    Push(c, 0x1u);
    Push(c, c.ebp);
    CallAt(c, 0x001F047D, 0x00297EBE);
    c.esp = c.esp + 0x10u;
    if (c.eax != c.ebx) {
        Push(c, 0x83803Cu);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x00297ED1);
        c.esp = c.esp + 0x8u;
    }
    Push(c, c.esi);
    CallAt(c, 0x001F0790, 0x00297EDA);
    Push(c, c.ebp);
    CallAt(c, 0x000428D0, 0x00297EE0);
    c.esp = c.esp + 0x8u;
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_00297EE5:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// AngleVectors (002A29A0): Q3's AngleVectors: the forward (ebx), right and up vectors of the angles (degrees)
// through FastSinCos, each out pointer optional (in: EBX, EDI, ESI)
void AngleVectors(X86Context& c) {
    c.esp = c.esp - 0x14u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x1Cu);
    x87_push(c, double(F(c.ebp + 0x4u)));
    c.ecx = c.esp + 0xCu;
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    FstpF(c, c.esp + 0x1Cu);
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.eax);
    c.eax = c.esp + 0xCu;
    CallAt(c, 0x000110F0, 0x002A29C7);
    x87_push(c, double(F(c.ebp)));
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.eax = c.esp + 0x8u;
    FstpF(c, c.esp + 0x20u);
    c.ecx = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x000110F0, 0x002A29E6);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);
    W32(c.ebx, c.xmm[1].u[0]);
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    x87_push(c, double(F(c.ebp + 0x8u)));
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.ecx = c.esp + 0x1Cu;
    c.eax = c.esp + 0x24u;
    FstpF(c, c.esp + 0x24u);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    CallAt(c, 0x000110F0, 0x002A2A31);
    LoadSS(c, 1, R32(c.esp + 0x28u));
    LoadSS(c, 6, R32(c.esp + 0x10u));
    LoadSS(c, 2, R32(c.esp + 0x20u));
    LoadSS(c, 4, R32(c.esp + 0x14u));
    LoadSS(c, 3, R32(c.esp + 0x18u));
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];
    c.xmm[5] = c.xmm[2];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];
    LoadSS(c, 7, R32(0x83EB34u));
    W32(c.edi, c.xmm[5].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.xmm[5] = c.xmm[2];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[7].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];
    W32(c.edi + 0x4u, c.xmm[5].u[0]);
    LoadSS(c, 5, R32(c.esp + 0x1Cu));
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[7].f[0];
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];
    c.xmm[6] = c.xmm[0];
    c.xmm[7] = c.xmm[1];
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];
    W32(c.esi, c.xmm[6].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.esp = c.esp + 0xCu;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.esi + 0x4u, c.xmm[0].u[0]);
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];
    W32(c.esi + 0x8u, c.xmm[2].u[0]);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// FXCmd_Type8WithName (002A5DB0): an effects command of kind 8 with its name (copied, 0x7F at most) and transform,
// unless effects are off (0x96D958)
void FXCmd_Type8WithName(X86Context& c) {
    c.eax = R32(0x96D958u);
    c.esp = c.esp - 0x84u;
    if (c.eax != 0) {
        c.eax = 0u;
        c.esp = c.esp + 0x84u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x88u);
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A5DE2);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    c.edi = R32(c.eax + 0xCu);
    c.ecx = R32(c.esp + 0x98u);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    c.edi = c.edi & 0xFFFFFFFEu;
    W32(c.eax + 0xCu, c.edi);
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x8u);
    CallAt(c, 0x001EED80, 0x002A5E12);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x100u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFEFFu);
    c.edi = c.eax + 0xA8u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x1Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x200u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);
    c.ecx = R32(c.esp + 0xA8u);
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0x128u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D5E0, 0x002A5E6F);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A5E85);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x0011D640, 0x002A5E8E);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.esp + 0xA0u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A5ED1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// S_SetListenerFromViewEntity (002DDD70): the sound listener placed at the view entity's (0x95F534) origin with the
// axes of its angles (AnglesToAxis, 0xC65C0, 0xC6640)
void S_SetListenerFromViewEntity(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x88u;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x4u);
    c.ecx = c.eax + 0x140u;
    c.edx = R32(c.ecx);
    W32(c.esp + 0x48u, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.esp + 0x4Cu, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.ecx = R32(c.ecx + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    W32(c.esp + 0x58u, c.edx);
    c.edx = c.esp + 0x6Cu;
    Push(c, c.edx);
    c.eax = c.eax + 0x150u;
    Push(c, c.eax);
    c.esi = c.esp + 0x8Cu;
    c.edi = c.esp + 0x18u;
    W32(c.esp + 0x64u, c.ecx);
    CallAt(c, 0x002A2AF0, 0x002DDDC2);
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);
    W32(c.esp + 0x80u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);
    W32(c.esp + 0x88u, c.xmm[0].u[0]);
    W32(c.esp + 0x84u, c.xmm[1].u[0]);
    c.eax = c.esp + 0x80u;
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    c.ecx = c.esi;
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.esp + 0x58u));
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x5Cu));
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x60u));
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x38u));
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x3Cu));
    W32(c.esp + 0x50u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x40u));
    W32(c.esp + 0x54u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    c.edx = c.esp + 0x2Cu;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    Push(c, c.edx);
    W32(c.esp + 0x44u, c.xmm[0].u[0]);
    CallAt(c, 0x000C65C0, 0x002DDE87);
    c.eax = c.esp + 0x3Cu;
    Push(c, c.eax);
    c.ecx = c.esp + 0x54u;
    Push(c, c.ecx);
    CallAt(c, 0x000C6640, 0x002DDE96);
    c.esp = c.esp + 0x14u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Console_Key (002F2930): Q3's Console_Key, cut down: ctrl-L (L with a modifier, 0x934750) adds "clear" to the
// command buffer; enter (0x0D, 0xBF) adds the edit line as a command (a backslash put in front unless the client is
// in state 2, a leading slash or backslash dropped), clears the field and updates the screen when disconnected
// (0x2F1E60); tab, 0xA3, 0xA4, 0xCD and 0xCE do nothing, nor 0xA5 and 0xA6 with a modifier; other keys go to the
// edit field (0x2C78D0) (in: EAX)
void Console_Key(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x100u;
    if (c.eax == 0x6Cu) {
        if ((uint32_t(R8(0x934750u)) & 0x3u) == 0) goto loc_002F29B1;
        c.eax = 0x83457Cu;
        CallAt(c, 0x002AABB0, 0x002F294E);
        c.esp = c.esp + 0x100u;
        return Ret(c);
    }
    if (c.eax == 0xDu) goto loc_002F29C6;
    if (c.eax == 0xBFu) goto loc_002F29C6;
    if (c.eax == 0x9u) goto loc_002F2AC6;
    if (c.eax == 0xA4u) goto loc_002F2AC6;
    if (c.eax == 0xA3u) goto loc_002F2AC6;
    if (c.eax == 0xCEu) goto loc_002F2AC6;
    if (c.eax == 0xCDu) goto loc_002F2AC6;
    if (c.eax != 0xA5u) {
        if (c.eax != 0xA6u) goto loc_002F29B1;
    }
    if ((uint32_t(R8(0x934750u)) & 0x3u) != 0) goto loc_002F2AC6;
loc_002F29B1:
    Push(c, c.eax);
    c.eax = 0x92E830u;
    CallAt(c, 0x002C78D0, 0x002F29BC);
    c.esp = c.esp + 0x4u;
    c.esp = c.esp + 0x100u;
    return Ret(c);
loc_002F29C6:
    c.eax = R32(0x92BDF0u);
    Push(c, c.esi);
    ua = c.eax; ub = 0x2u;
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));
    Push(c, c.edi);
    c.esi = 0x100u;
    if (ua == ub) goto loc_002F2A2B;
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002F2A7A;
    if ((c.eax & 0xFF) == 0x2Fu) goto loc_002F2A2B;
    Push(c, 0xFFu);
    c.eax = c.esp + 0xCu;
    Push(c, 0x92E84Cu);
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x002F29FC);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, 0x834578u);
    c.edi = 0x92E84Cu;
    W8(c.esp + 0x11Bu, uint8_t(0x0u));
    CallAt(c, 0x002A9460, 0x002F2A18);
    c.eax = R32(0x92E830u);
    c.esp = c.esp + 0x14u;
    c.eax = c.eax + 1u;
    W32(0x92E830u, c.eax);
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));
loc_002F2A2B:
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002F2A7A;
    if ((c.eax & 0xFF) == 0x2Fu) goto loc_002F2A7A;
    Push(c, 0x4u);
    Push(c, 0x82AC38u);
    Push(c, 0x92E84Cu);
    CallAt(c, 0x001F1486, 0x002F2A44);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002F2A6A;
    Push(c, 0x4u);
    Push(c, 0x834570u);
    Push(c, 0x92E84Cu);
    CallAt(c, 0x001F1486, 0x002F2A5C);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002F2A6A;
    c.eax = 0x92E84Cu;
    goto loc_002F2A7F;
loc_002F2A6A:
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));
    if ((c.eax & 0xFF) == 0) goto loc_002F2AC4;
    c.eax = 0x92E84Cu;
    goto loc_002F2A7F;
loc_002F2A7A:
    c.eax = 0x92E84Du;
loc_002F2A7F:
    CallAt(c, 0x002AABB0, 0x002F2A84);
    c.eax = 0x82D288u;
    CallAt(c, 0x002AABB0, 0x002F2A8E);
    c.eax = 0u;
    c.ecx = 0x40u;
    c.edi = 0x92E84Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x92E830u, c.eax);
    W32(0x92E834u, c.eax);
    c.eax = R32(0x92BDF0u);
    ua = c.eax;
    W32(0x92E838u, c.esi);
    W32(0x92E848u, 0x1u);
    if (ua != 0) goto loc_002F2AC4;
    CallAt(c, 0x002F1E60, 0x002F2AC4);
loc_002F2AC4:
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002F2AC6:
    c.esp = c.esp + 0x100u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002057B0) { decomp::Actor_TurnTowardAnglesClamped(ctx); }
DECOMP_FUNC(0020A140) { decomp::Actor_SightTraceToPoint(ctx); }
DECOMP_FUNC(0020A5D0) { decomp::Actor_PathTracePassed(ctx); }
DECOMP_FUNC(0020C6D0) { decomp::Path_TrimToVisiblePoint(ctx); }
DECOMP_FUNC(0020C9C0) { decomp::Actor_IsSafeFromGrenade(ctx); }
DECOMP_FUNC(0020EB50) { decomp::Actor_CanSeePointFrom(ctx); }
DECOMP_FUNC(0020FC20) { decomp::Actor_GrenadeThrowVelocity(ctx); }
DECOMP_FUNC(00211B00) { decomp::Actor_GrenadeAimWithScatter(ctx); }
DECOMP_FUNC(00211FA0) { decomp::Actor_PointVisibilityCached(ctx); }
DECOMP_FUNC(00212670) { decomp::Path_LookaheadMoveDelta(ctx); }
DECOMP_FUNC(00212780) { decomp::Path_SetLookaheadFromPoint(ctx); }
DECOMP_FUNC(002192C0) { decomp::Path_FindPathBetweenPoints(ctx); }
DECOMP_FUNC(00219A70) { decomp::Actor_FindPathToPoint(ctx); }
DECOMP_FUNC(00219B80) { decomp::Actor_FindPathNearPoint(ctx); }
DECOMP_FUNC(0021D300) { decomp::Actor_Exposed_PickCoverOrReacquire(ctx); }
DECOMP_FUNC(0021D3C0) { decomp::Actor_StartExposedStand(ctx); }
DECOMP_FUNC(00221920) { decomp::Live_SetPlayerStateFlag(ctx); }
DECOMP_FUNC(0024F9A0) { decomp::SP_props_skyportal(ctx); }
DECOMP_FUNC(0024FEF0) { decomp::Player_SetVehicleHudConfigstrings(ctx); }
DECOMP_FUNC(00258220) { decomp::G_SpawnLightColor(ctx); }
DECOMP_FUNC(0025A810) { decomp::G_VehicleGetScriptTagOrigin(ctx); }
DECOMP_FUNC(0025ABE0) { decomp::SP_func_pendulum(ctx); }
DECOMP_FUNC(0025AF90) { decomp::SP_func_static(ctx); }
DECOMP_FUNC(0025BA30) { decomp::G_VehiclePopOut(ctx); }
DECOMP_FUNC(00294E80) { decomp::Matrix33_Inverse(ctx); }
DECOMP_FUNC(00297DF0) { decomp::FS_CopyFile(ctx); }
DECOMP_FUNC(002A29A0) { decomp::AngleVectors(ctx); }
DECOMP_FUNC(002A5DB0) { decomp::FXCmd_Type8WithName(ctx); }
DECOMP_FUNC(002DDD70) { decomp::S_SetListenerFromViewEntity(ctx); }
DECOMP_FUNC(002F2930) { decomp::Console_Key(ctx); }
