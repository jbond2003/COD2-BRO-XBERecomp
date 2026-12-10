// Small actor, game and online helpers in 0x200000-0x22FFFF (batch r7),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r7.h, autotest.py) and in play where reached.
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

// G_StartEntityAnimBlend (00204EC0): the anim blend of an entity's object (esi, its entity at +0): the entity's anim
// tree made when missing (0x2C4A00 over the anims at 0x987A90), the goal weights of the two anims (+0x214, +0x218,
// from the arguments) cleared, the first anim (+0x210) set to full weight (0x2CF090), the blend values (+0x220,
// +0x224) cleared, the start time (+0x21C) set and the blend marked running (+0x204) (in: ESI)
void G_StartEntityAnimBlend(X86Context& c) {
    c.eax = R32(c.esi);
    c.ecx = R32(c.eax + 0x254u);
    if (c.ecx == 0) {
        c.ecx = R32(0x987A90u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x002C4A00, 0x00204ED9);
        c.edx = R32(c.esi);
        c.esp = c.esp + 0x8u;
        W32(c.edx + 0x254u, c.eax);
    }
    c.eax = R32(c.esi);
    c.ecx = R32(c.esp + 0x4u);
    c.edx = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x254u);
    c.eax = R32(c.esp + 0xCu);
    W32(c.esi + 0x214u, c.eax);
    c.eax = (c.eax & 0xFFFF);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.edi);
    W32(c.esi + 0x210u, c.ecx);
    W32(c.esi + 0x218u, c.edx);
    CallAt(c, 0x002C3E60, 0x00204F17);
    c.eax = R32(c.esi + 0x218u);
    c.ecx = (c.eax & 0xFFFF);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x002C3E60, 0x00204F29);
    c.eax = uint32_t(R16(c.esi + 0x210u));
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, c.edi);
    CallAt(c, 0x002CF090, 0x00204F48);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x220u, c.xmm[0].u[0]);
    W32(c.esi + 0x224u, c.xmm[0].u[0]);
    c.edx = R32(0x98540Cu);
    c.esp = c.esp + 0x34u;
    W32(c.esi + 0x21Cu, c.edx);
    W32(c.esi + 0x204u, 0x1u);
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_TurnToMoveHistory (002052C0): an actor (ecx) with a path, in state 1 (with bit 0 of +0x77C set, only once
// +0x770 reaches 60) or 7, turned (Actor_SetOrientFromDir) towards its summed move history (Actor_SumMoveHistory)
// when that is not zero, in state 7 only when it is more than about 25 degrees from the yaw at ebx+0xC (cosine 0.9)
// (in: ECX, EAX)
void Actor_TurnToMoveHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;
    ua = uint32_t(R16(c.ecx + 0x740u)); ub = 0x0u;
    Push(c, c.ebx);
    c.ebx = c.eax;
    if (int16_t(ua) <= int16_t(ub)) goto loc_0020539D;
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x278u);
    if (c.esi != 0x1u) {
        if (c.esi != 0x7u) goto loc_0020539C;
        if (c.esi != 0x1u) goto loc_0020530C;
    }
    if ((uint32_t(R8(c.ecx + 0x77Cu)) & 0x1u) == 0) goto loc_0020530C;
    LoadSS(c, 0, R32(0x83EB3Cu));
    if (c.xmm[0].f[0] > F(c.ecx + 0x770u)) goto loc_0020539C;
loc_0020530C:
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x001FBAF0, 0x00205315);
    LoadSS(c, 1, R32(c.esp + 0x10u));
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 1, R32(c.esp + 0x14u));
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020539C;
    }
    if (c.esi == 0x7u) {
        c.esi = c.esp + 0x10u;
        CallAt(c, 0x00297700, 0x00205344);
        LoadSS(c, 0, R32(c.ebx + 0xCu));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
        W32(c.esp + 0x8u, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.eax);
        c.ecx = c.esp + 0x10u;
        c.eax = c.esp + 0xCu;
        CallAt(c, 0x000110F0, 0x00205369);
        LoadSS(c, 0, R32(c.esp + 0xCu));
        LoadSS(c, 1, R32(c.esp + 0x10u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);
        c.esp = c.esp + 0x4u;
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        if (c.xmm[0].f[0] >= F(0x83EC18u)) goto loc_0020539C;
    }
    Push(c, 0x0u);
    c.esi = c.esp + 0x14u;
    CallAt(c, 0x00204850, 0x0020539C);
loc_0020539C:
    c.esi = Pop(c);
loc_0020539D:
    c.ebx = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Actor_CheckGoalRadius (0020D030): whether an entity (edx) has left an actor's (ecx) goal (+0x1350, squared radius
// +0x135C): 0 when more than twice the radius away or within a quarter of it, 1 between the radius and twice it, and
// in between 1 when a trace from 36 above the entity to the goal (0x20A5D0) is blocked at its start (in: ECX, EDX)
void Actor_CheckGoalRadius(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    c.esi = c.ecx;
    LoadSS(c, 2, R32(c.esi + 0x1354u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x48u);
    LoadSS(c, 1, R32(c.esi + 0x1350u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x44u);
    LoadSS(c, 0, R32(c.esi + 0x1358u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x4Cu);
    c.ecx = c.esi + 0x1350u;
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.esi + 0x135Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EBA8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_0020D0FB;
    if (c.xmm[0].f[0] > F(c.esi + 0x135Cu)) goto loc_0020D102;
    LoadSS(c, 1, R32(c.esi + 0x135Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EC24u);
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0020D0FB;
    LoadSS(c, 0, R32(c.edx + 0x44u));
    c.xmm[4] = X86Xmm{};
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x48u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F01Cu);
    Push(c, c.ecx);
    c.eax = c.esp;
    c.edx = c.esp + 0x8u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.eax, 0x0u);
    CallAt(c, 0x0020A5D0, 0x0020D0EE);
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D102;
loc_0020D0FB:
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_0020D102:
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_GrenadeLobVelocity (0020FB40): the velocity (into ecx) to lob a grenade from eax to edx: 0 when (the
// distance + the height) times the gravity factor (0x94D450) is past 360000; else the launch vector worked out and
// checked along its path (0x20CB50 with the argument) (ret 4) (in: EDX, EAX, ECX)
void Actor_GrenadeLobVelocity(X86Context& c) {
    c.esp = c.esp - 0x10u;
    x87_push(c, double(F(c.edx)));
    LoadSS(c, 1, R32(c.edx + 0x8u));
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(c.edx + 0x4u)));
    { uint32_t ea = (uint32_t)(c.eax + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    FstpF(c, c.esp + 0x8u);
    x87_push(c, double(F(c.esp + 0xCu)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.esp + 0x8u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    x87_push(c, double(F(c.esp + 0x4u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    FstpF(c, c.esp);
    LoadSS(c, 0, R32(c.esp));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x94D450u);
    if (c.xmm[0].f[0] > F(0x830F64u)) {
        c.eax = 0u;
        c.esp = c.esp + 0x10u;
        return Ret(c, 0x4);
    }
    x87_push(c, double(F(c.esp)));
    LoadSS(c, 0, R32(0x83EB20u));
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }
    Push(c, c.edx);
    Push(c, c.ecx);
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    FstpF(c, c.esp + 0x8u);
    LoadSS(c, 2, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0xCu);
    W32(c.ecx, c.xmm[3].u[0]);
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 1, R32(0x94D450u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.esp + 0x1Cu);
    Push(c, c.ecx);
    CallAt(c, 0x0020CB50, 0x0020FC13);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x4);
}

// Actor_RollChanceByEnemyDistance (00211CB0): a chance from the distance between an actor (esi+4) and its enemy
// (0x20FE20, scaled by the argument and kept at esi+0xE4) rolled (rand): 1 when the roll is under it; 0 when the
// chance is under 0.02 (in: EAX)
void Actor_RollChanceByEnemyDistance(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x002066E0, 0x00211CC5);
    c.ecx = R32(c.esi + 0x4u);
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    LoadSS(c, 2, R32(c.eax + 0x148u));
    c.edx = R32(c.ecx + 0x3Cu);
    c.eax = R32(c.edx);
    LoadSS(c, 5, R32(c.eax + 0x148u));
    LoadSS(c, 4, R32(c.eax + 0x144u));
    LoadSS(c, 3, R32(c.eax + 0x140u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];
    W32(c.esp + 0x10u, c.xmm[2].u[0]);
    x87_push(c, double(F(c.esp + 0x10u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    x87_push(c, double(F(c.esp + 0xCu)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    c.eax = R32(c.esp + 0x18u);
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    c.ecx = R32(c.esp + 0x1Cu);
    x87_push(c, double(F(c.esp + 0x8u)));
    c.eax = R32(c.eax + 0x3Cu);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    FstpF(c, c.esp + 0x4u);
    LoadSS(c, 2, R32(c.esp + 0x4u));
    CallAt(c, 0x0020FE20, 0x00211D55);
    LoadSS(c, 1, R32(0x830670u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x20u);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0xE4u, c.xmm[0].u[0]);
    CallAt(c, 0x001EFCC0, 0x00211D7E);
    LoadSS(c, 1, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBE0u);
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.esi = Pop(c);
    if (fa > fb) {
        c.eax = 0x1u;
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Actor_PickGrenadeEscapePoint (002128A0): when the actor's (esi) grenade escape point (+0x2C0) is not set (all
// zero): one looked for (0x26E810, with the time left of +0x328) with the avoid flags of +0x2A8 cleared for the
// search; found, it is kept (and +0x3C0 set), else the actor's own origin (in: ESI)
void Actor_PickGrenadeEscapePoint(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 1, R32(c.esi + 0x2C0u));
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp - 0x10u;
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212986;
    LoadSS(c, 1, R32(c.esi + 0x2C4u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212986;
    LoadSS(c, 1, R32(c.esi + 0x2C8u));
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212986;
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x2A8u);
    c.ecx = c.esp + 0x4u;
    Push(c, c.ecx);
    c.eax = c.edi;
    c.eax = c.eax & 0xFDFF3FFFu;
    W32(c.esi + 0x2A8u, c.eax);
    c.eax = R32(c.esi + 0x328u);
    Push(c, 0x1u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.eax = c.eax - R32(0x98540Cu);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x0026E810, 0x00212919);
    c.esp = c.esp + 0x10u;
    ua = c.eax;
    W32(c.esi + 0x3C0u, c.eax);
    if (ua == 0) {
        c.ecx = R32(c.esi + 0x140u);
        W32(c.esi + 0x2C0u, c.ecx);
        c.edx = R32(c.esi + 0x144u);
        W32(c.esi + 0x2C4u, c.edx);
        c.eax = R32(c.esi + 0x148u);
        W32(c.esi + 0x2C8u, c.eax);
        W32(c.esi + 0x2A8u, c.edi);
        c.edi = Pop(c);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.esi + 0x2C0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.esi + 0x2C4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.esi + 0x2C8u, c.xmm[0].u[0]);
    W32(c.esi + 0x2A8u, c.edi);
    c.edi = Pop(c);
loc_00212986:
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Actor_TickMoveTimer (00218790): the actor move state (0x95F450): when on (+0x20) in mode 2 its timer (+0x24)
// raised by +0x50; at 500 ms the move's entity (handle +0x44) told (0x214A90 with the bit of its team) and the timer
// kept modulo 500; else the timer cleared
void Actor_TickMoveTimer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F450u);
    c.ecx = R32(c.eax + 0x20u);
    c.edx = R32(c.eax + 0x24u);
    c.esp = c.esp - 0x14u;
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.ecx; ub = c.edi;
    W32(c.eax + 0x24u, c.edi);
    if (ua == ub) goto loc_00218849;
    c.ecx = R32(c.eax + 0x48u);
    if (c.ecx != 0x1u) {
        if (c.ecx != 0x2u) goto loc_00218849;
    }
    c.ecx = R32(c.eax + 0x50u);
    c.ecx = c.ecx + c.edx;
    ua = c.ecx; ub = 0x1F4u;
    W32(c.eax + 0x24u, c.ecx);
    if (int32_t(ua) < int32_t(ub)) goto loc_00218849;
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x44u);
    c.ecx = c.esi;
    c.ecx = c.ecx & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002187FA;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);
    c.esi = c.esi >> 12u;
    ua = c.esi; ub = c.ebx;
    c.ebx = Pop(c);
    if (ua != ub) goto loc_002187FA;
    c.edx = R32(c.ecx * 8 + 0x97A968u);
loc_002187FA:
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x244u);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edi);
    W32(c.esp + 0x14u, 0x2u);
    W32(c.esp + 0x18u, 0x1u);
    W32(c.esp + 0x1Cu, c.edi);
    W32(c.esp + 0x20u, c.edi);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x10u);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x2u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x00218834);
    c.ecx = R32(0x95F450u);
    c.eax = R32(c.ecx + 0x24u);
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.esi = 0x1F4u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x218843, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x218843, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x218843, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.esi = Pop(c);
    W32(c.ecx + 0x24u, c.edx);
loc_00218849:
    c.edi = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Actor_SeekCoverKeepPath (0021D250): an actor (ecx) with an enemy (+4, +0x3C) and no cover (+0xBC): its path saved,
// a cover node nearby looked for (Actor_FindNearbyCoverNode); found, state 1 (Actor_SetState); else with no path
// left the saved path put back (0x1FBD60) (in: ECX)
void Actor_SeekCoverKeepPath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x3E4u;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    ua = c.ecx;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) goto loc_0021D2EF;
    c.eax = R32(c.ebx + 0xBCu);
    if (c.eax != 0) goto loc_0021D2EF;
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x0002BE40, 0x0021D282);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x742u)))));
    c.eax = c.ebx + 0x3C0u;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1Cu));
    c.edx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.esi = c.eax;
    c.edi = c.esp + 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.esi = c.eax + 0x380u;
    c.ecx = 0x17u;
    c.edi = c.esp + 0x390u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x0021C9D0, 0x0021D2C3);
    if (c.eax != 0) {
        c.esi = 0x1u;
        c.eax = c.ebx;
        CallAt(c, 0x00200110, 0x0021D2D3);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (int16_t(uint32_t(R16(c.ebx + 0x740u))) > int16_t(0x0u)) goto loc_0021D2EF;
    c.eax = c.esp + 0x10u;
    c.edx = c.ebx;
    CallAt(c, 0x001FBD60, 0x0021D2EF);
loc_0021D2EF:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Live_LaunchMultiplayer (00222820): the session record (0x8DD130, 0x27 words) cleared and filled from the argument
// (0x55 bytes), marked set (0x8DD1CE), the player's address (+0x34 of the player record) copied in twice, converted
// (0x1E7911) and the command load_mp_exe run (ret 4) (in: ECX)
void Live_LaunchMultiplayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    c.ebp = c.ecx;
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x27u;
    c.edi = 0x8DD130u;
    x86_rep_stos(c, kernel::g_base, 4);
    W8(0x8DD1CEu, uint8_t(0x1u));
    c.ecx = 0x15u;
    c.edi = 0x8DD130u;
    x86_rep_movs(c, kernel::g_base, 4);
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }
    ua = R32(c.ebp + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ebp + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
    c.eax = c.eax + c.ebp * 1 + 0x34u;
    c.ecx = R32(c.eax);
    W32(0x8DD188u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    W32(0x8DD18Cu, c.edx);
    c.eax = R32(c.eax + 0x8u);
    Push(c, 0x8DD194u);
    W32(0x8DD190u, c.eax);
    CallAt(c, 0x001E7911, 0x0022288A);
    ua = R32(c.ebp + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ebp + 0x44D0u);
    if (ua == ub) {
        c.eax = 0u;
    }
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xFE8u));
    c.ecx = c.eax + c.ebp * 1 + 0x34u;
    c.eax = R32(0x8DCF18u);
    c.edx = c.eax + c.eax * 2;
    c.eax = c.edx * 4 + 0x8DD19Cu;
    c.edx = R32(c.ecx);
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.ecx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.ecx);
    c.eax = 0x82C51Cu;
    CallAt(c, 0x002B1EB0, 0x002228CE);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Sys_GetEvent (00222F20): the next queued event (64 at 0x95E800, 0x18 bytes) copied to edi; else an empty one
// stamped with the time (Sys_Milliseconds); edi returned (in: EDI)
void Sys_GetEvent(X86Context& c) {
    c.eax = R32(0x95EE04u);
    c.ecx = R32(0x95E7F4u);
    c.esp = c.esp - 0x18u;
    if (int32_t(c.ecx) > int32_t(c.eax)) {
        c.eax = c.eax + 1u;
        W32(0x95EE04u, c.eax);
        c.eax = c.eax - 1u;
        c.eax = c.eax & 0x3Fu;
        c.eax = c.eax + c.eax * 2;
        c.ecx = c.eax * 8 + 0x95E800u;
        c.eax = R32(c.ecx);
        c.edx = c.edi;
        W32(c.edx, c.eax);
        c.eax = R32(c.ecx + 0x4u);
        W32(c.edx + 0x4u, c.eax);
        c.eax = R32(c.ecx + 0x8u);
        W32(c.edx + 0x8u, c.eax);
        c.eax = R32(c.ecx + 0xCu);
        W32(c.edx + 0xCu, c.eax);
        c.eax = R32(c.ecx + 0x10u);
        W32(c.edx + 0x10u, c.eax);
        c.ecx = R32(c.ecx + 0x14u);
        W32(c.edx + 0x14u, c.ecx);
        c.eax = c.edi;
        c.esp = c.esp + 0x18u;
        return Ret(c);
    }
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = 0u;
    W32(c.esp + 0xCu, c.esi);
    c.ebx = c.esi;
    c.ebp = c.esi;
    CallAt(c, 0x002B1CA0, 0x00222F82);
    c.edx = c.edi;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.esi);
    W32(c.edx + 0x8u, c.ebx);
    W32(c.edx + 0xCu, c.ebp);
    c.eax = c.esi;
    W32(c.edx + 0x10u, c.eax);
    W32(c.edx + 0x14u, c.esi);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.eax = c.edi;
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00204EC0) { decomp::G_StartEntityAnimBlend(ctx); }
DECOMP_FUNC(002052C0) { decomp::Actor_TurnToMoveHistory(ctx); }
DECOMP_FUNC(0020D030) { decomp::Actor_CheckGoalRadius(ctx); }
DECOMP_FUNC(0020FB40) { decomp::Actor_GrenadeLobVelocity(ctx); }
DECOMP_FUNC(00211CB0) { decomp::Actor_RollChanceByEnemyDistance(ctx); }
DECOMP_FUNC(002128A0) { decomp::Actor_PickGrenadeEscapePoint(ctx); }
DECOMP_FUNC(00218790) { decomp::Actor_TickMoveTimer(ctx); }
DECOMP_FUNC(0021D250) { decomp::Actor_SeekCoverKeepPath(ctx); }
DECOMP_FUNC(00222820) { decomp::Live_LaunchMultiplayer(ctx); }
DECOMP_FUNC(00222F20) { decomp::Sys_GetEvent(ctx); }
