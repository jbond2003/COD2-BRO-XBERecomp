// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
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

// Actor_Pain (00204930): the actor's pain: the attacker remembered, the yaw to it, and the pain state pushed through
// its state table
void Actor_Pain(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    W32(c.eax + 0x374u, c.ebx);
    c.ecx = R32(c.ebx + 0x224u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x240u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00204984;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00204984;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_00204984;
    c.eax = R32(c.ebx + 0x244u);
    if (c.eax == 0) goto loc_00204984;
    c.ecx = c.esi;
    CallAt(c, 0x001FB3F0, 0x00204984);
loc_00204984:
    c.eax = R32(c.esi + 0x4u);
    if (R32(c.eax + 0x34u) != 0x1u) {
        c.ecx = R32(c.esp + 0x14u);
        Push(c, c.ebp);
        c.ebp = R32(c.esp + 0x20u);
        Push(c, c.edi);
        c.edi = R32(c.esp + 0x28u);
        W32(c.esi + 0x22Cu, c.ecx);
        c.ecx = c.edi;
        W32(c.esi + 0x228u, c.ebp);
        CallAt(c, 0x002A1830, 0x002049B2);
        c.edx = R32(c.esp + 0x14u);
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x154u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.eax = c.eax & 0xFFFFu;
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);
        if (c.xmm[0].f[0] > F(0x83EB60u)) {
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);
        }
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        W32(c.esi + 0x230u, c.ecx);
        c.edx = R32(c.edi);
        W32(c.esi + 0x234u, c.edx);
        c.eax = R32(c.edi + 0x4u);
        W32(c.esi + 0x238u, c.eax);
        c.ecx = R32(c.edi + 0x8u);
        c.eax = R32(c.esi + 0x20u);
        W32(c.esi + 0x23Cu, c.ecx);
        c.ecx = R32(c.esp + 0x2Cu);
        c.edx = R32(c.ecx * 4 + 0x95C0B0u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x24u);
        Push(c, c.edi);
        W32(c.esi + 0x240u, c.edx);
        c.edx = R32(c.esp + 0x24u);
        c.eax = R32(c.esi + c.eax * 4 + 0x8u);
        Push(c, c.ebp);
        Push(c, c.ecx);
        Push(c, c.edx);
        c.eax = c.eax + c.eax * 8;
        c.edx = c.ebx;
        c.ecx = c.esi;
        CallAt(c, R32(c.eax * 4 + 0x830C44u), 0x00204A43);
        c.edi = 0x8u;
        CallAt(c, 0x00202770, 0x00204A4D);
        c.edi = Pop(c);
        c.ebp = Pop(c);
    }
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// BadPlace_Alloc (00205B20): a bad place by name: an existing one of that name freed, a free slot found and its name
// assigned (in: ECX, EAX)
void BadPlace_Alloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = c.ecx;
    c.esi = c.eax;
    c.eax = R32(c.ebx);
    ua = c.eax;
    Push(c, c.edi);
    if (ua == 0) goto loc_00205B37;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_00205B37;
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00205B41;
loc_00205B37:
    CallAt(c, 0x001FB4E0, 0x00205B3C);
    CallAt(c, 0x00205760, 0x00205B41);
loc_00205B41:
    ua = c.esi;
    c.eax = R32(0x98540Cu);
    c.edi = c.eax + c.esi * 1;
    if (int32_t(ua) <= 0) {
        c.eax = R32(c.ebx);
        if (c.eax == 0) goto loc_00205B8F;
        c.eax = c.eax + 0x6u;
        if (c.eax == 0) goto loc_00205B8F;
        if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00205B8F;
        c.edi = 0x7FFFFFFFu;
    }
    c.ecx = 0u;
    c.eax = 0x98A578u;
    c.esp = c.esp;
loc_00205B70:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00205B95;
    c.eax = c.eax + 0x28u;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.eax) < int32_t(0x98AA78u)) goto loc_00205B70;
    Push(c, 0x20u);
    Push(c, 0x83D354u);
    CallAt(c, 0x002A93D0, 0x00205B8C);
    c.esp = c.esp + 0x8u;
loc_00205B8F:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_00205B95:
    c.esi = c.ecx + c.ecx * 4;
    c.esi = c.esi << 3u;
    Push(c, c.ebx);
    c.ecx = c.esi + 0x98A574u;
    CallAt(c, 0x0011D600, 0x00205BA7);
    c.eax = c.esi + 0x98A570u;
    W32(c.eax, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_UpdateAnimScript (00205DD0): the actor's anim script run for the frame through its state's function; state
// transitions merged, anims advanced (in: ESI)
void Actor_UpdateAnimScript(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x27Cu);
    ua = R32(c.esi + 0x278u); ub = c.eax;
    Push(c, c.ebx);
    Push(c, c.edi);
    if (ua == ub) goto loc_00205DFB;
    ua = c.eax; ub = 0x1u;
    W32(c.esi + 0x278u, c.eax);
    if (ua != ub) goto loc_00205DFB;
    c.eax = c.esi;
    CallAt(c, 0x001FBC50, 0x00205DF2);
    c.eax = R32(c.esi);
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFFFFF3u);
loc_00205DFB:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x285u)));
    W8(c.esi + 0x284u, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x26Cu)));
    c.ebx = 0u;
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {
        c.ecx = R32(c.esi + 0x250u);
        if (c.ecx == R32(c.esi + 0x254u)) goto loc_00205EC9;
    }
    c.eax = R32(c.esi);
    W8(c.esi + 0x26Cu, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x140u, c.ebx);
    W32(c.esi + 0x1324u, c.ebx);
    W32(c.esi + 0x280u, c.ebx);
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFEFFFFu);
    c.edx = R32(c.esi + 0xBCu);
    if (R32(c.esi + c.edx * 4 + 0xA4u) == 0x9u) {
        c.eax = R32(c.esi + 0xA0u);
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
        c.ecx = R32(c.esi + 0xA0u);
        W32(c.esi + c.ecx * 8 + 0x3Cu, c.ebx);
        c.ecx = R32(c.esi + 0xA0u);
        c.ecx = c.ecx + 1u;
        c.eax = c.esi;
        W32(c.esi + 0xA0u, c.ecx);
        CallAt(c, 0x001FD860, 0x00205E85);
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
    }
    c.edi = c.esi;
    CallAt(c, 0x00202C40, 0x00205E92);
    c.eax = R32(c.esi + 0x254u);
    W32(c.esi + 0x250u, c.eax);
    if (R32(c.eax + 0x8u) != c.ebx) {
        c.edx = R32(c.esi);
        Push(c, c.ecx);
        c.ecx = R32(c.edx + 0x224u);
        c.eax = c.esp;
        W32(c.eax, c.ecx);
        c.edx = R32(c.esi + 0x254u);
        CallAt(c, R32(c.edx + 0x8u), 0x00205EB9);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x24Cu, c.eax);
    }
    c.edi = R32(c.esi);
    CallAt(c, 0x0025B4D0, 0x00205EC9);
loc_00205EC9:
    c.eax = R32(c.esi + 0x254u);
    c.ecx = R32(c.esi + 0x27Cu);
    c.edi = Pop(c);
    W32(c.esi + 0x254u, c.ebx);
    W32(c.esi + 0x27Cu, c.ebx);
    W32(c.esi + 0x270u, c.eax);
    W32(c.esi + 0x274u, c.ecx);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_MeleeAttack (0020FD20): the actor's melee: the fire origin and the eye, the direction to the target and the
// melee trace (in: EAX, EBX)
void Actor_MeleeAttack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x4Cu;
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(0x98540Cu);
    ua = R32(c.edi + 0xE8u); ub = c.eax;
    c.ebp = R32(c.edi);
    if (ua == ub) goto loc_0020FE15;
    c.ecx = R32(0x95F4D8u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(0x95F4D4u);
    W32(c.edi + 0xE8u, c.eax);
    c.eax = 0u;
    if (int32_t(c.esi) < 0) goto loc_0020FD6D;
    c.edx = R32(c.edi + 0xF0u);
    c.ebx = c.ebx;
loc_0020FD60:
    c.ebx = R32(c.ecx + c.eax * 4);
    if (c.edx == R32(c.ebx + 0x4u)) goto loc_0020FD6F;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0020FD60;
loc_0020FD6D:
    SetLow8(c.eax, 0u);
loc_0020FD6F:
    c.ebx = (c.eax & 0xFF);
    c.eax = R32(c.ecx + c.ebx * 4);
    W32(c.esp + 0x58u, c.eax);
    c.esi = c.esp + 0x1Cu;
    c.eax = c.edi;
    CallAt(c, 0x002076E0, 0x0020FD84);
    CallAt(c, 0x002061B0, 0x0020FD89);
    LoadSS(c, 0, R32(c.edi + 0x1B4u));
    c.ecx = R32(c.edi + 0x4u);
    c.eax = R32(c.ecx + 0x3Cu);
    ua = c.eax;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1B8u));
    W32(c.esp + 0x44u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1BCu));
    W32(c.esp + 0x48u, c.xmm[0].u[0]);
    if (ua != 0) {
        c.ecx = c.esp + 0x10u;
        CallAt(c, 0x002066E0, 0x0020FDC6);
        LoadSS(c, 0, R32(c.esp + 0x10u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);
        W32(c.esp + 0x20u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);
        W32(c.esp + 0x24u, c.xmm[0].u[0]);
        CallAt(c, 0x00297770, 0x0020FE01);
    }
    W8(c.ebp + 0x3u, uint8_t((c.ebx & 0xFF)));
    c.edx = R32(c.edi);
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    CallAt(c, 0x00265C10, 0x0020FE10);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0020FE15:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x4Cu;
    return Ret(c);
}

// Path_StartAwayFromGrenadeInsidePlanes (00218EE0): the A* search away from a grenade inside the boundary planes,
// from each start node in turn (in: EAX, EDX, ECX, EDI)
void Path_StartAwayFromGrenadeInsidePlanes(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x28u;
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x3Cu));
    c.xmm[1] = c.xmm[0];
    c.eax = 0u;
    ua = c.edx;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x38u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, 0x0u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    W32(c.esp + 0x20u, c.edx);
    W32(c.esp + 0x24u, c.ecx);
    W32(c.esp + 0x28u, c.edi);
    if (int32_t(ua) <= 0) goto loc_00218F64;
    c.ecx = c.ecx;
loc_00218F40:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x48u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x44u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.edi + c.eax * 4)) goto loc_00218F91;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00218F40;
loc_00218F64:
    c.ecx = R32(c.esp + 0x44u);
    c.edx = R32(c.esp + 0x3Cu);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x38u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x38u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.esi);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x00217A30, 0x00218F87);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x28u;
    return Ret(c, 0x18);
loc_00218F91:
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x28u;
    return Ret(c, 0x18);
}

// Path_RouteBetweenInsidePlanes (00219180): the A* search between two nodes inside the boundary planes, from each
// start node in turn (in: EDX, EDI, ECX, ESI)
void Path_RouteBetweenInsidePlanes(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;
    c.eax = 0u;
    ua = c.edx;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x20u);
    W32(c.esp + 0x4u, c.edi);
    W32(c.esp + 0x8u, c.edx);
    W32(c.esp + 0xCu, c.ecx);
    W32(c.esp + 0x10u, c.esi);
    if (int32_t(ua) <= 0) goto loc_002191C4;
    c.edi = c.edi;
loc_002191A0:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x48u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x44u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.esi + c.eax * 4)) goto loc_00219224;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002191A0;
loc_002191C4:
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_002191F4;
    c.ebx = c.ebx;
loc_002191D0:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + 0x48u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edi + 0x44u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.esi + c.eax * 4)) goto loc_00219224;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002191D0;
loc_002191F4:
    c.ecx = R32(c.esp + 0x2Cu);
    c.edx = R32(c.esp + 0x28u);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, 0x1u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x28u);
    Push(c, c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00218170, 0x0021921A);
    c.esp = c.esp + 0x20u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x18);
loc_00219224:
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x18);
}

// Actor_Grenade_Flee (0021AE00): grenade reaction: flee along the path, walk, run or stand, combat when safe (in:
// EAX)
void Actor_Grenade_Flee(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) {
        c.ecx = R32(c.edi);
        c.ecx = c.ecx + 0x140u;
        c.edx = c.edi;
        CallAt(c, 0x0020C9C0, 0x0021AE1D);
        if (c.eax != 0) {
            W32(c.edi + 0x28u, 0x25Bu);
            c.eax = R32(0x98540Cu);
            c.eax = c.eax + 1u;
            W32(c.edi + 0x2Cu, c.eax);
            c.ecx = R32(0x98540Cu);
            c.ecx = c.ecx + 0x1F5u;
            W32(c.edi + 0x34u, c.ecx);
            c.ecx = c.edi;
            CallAt(c, 0x00205010, 0x0021AE47);
            c.edi = Pop(c);
            c.eax = 0u;
            c.esi = Pop(c);
            return Ret(c);
        }
        W32(c.edi + 0x28u, 0x25Au);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 1u;
        W32(c.edi + 0x2Cu, c.edx);
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 0x1F5u;
        W32(c.edi + 0x34u, c.eax);
        c.esi = 0x987BC8u;
        c.eax = c.edi;
        W32(c.edi + 0x12Cu, 0x1u);
        CallAt(c, 0x00203DE0, 0x0021AE80);
        c.edi = Pop(c);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(0x98540Cu);
    c.ecx = R32(c.edi + 0x1318u);
    ua = c.ecx; ub = c.eax;
    c.eax = c.edi;
    if (int32_t(ua) >= int32_t(ub)) goto loc_0021AF09;
    Push(c, 0x0u);
    W32(c.edi + 0x12Cu, 0x4u);
    W8(c.edi + 0x7DFu, uint8_t(0x0u));
    W32(c.edi + 0x7C0u, 0x0u);
    CallAt(c, 0x00214C80, 0x0021AEB8);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua == ub) goto loc_0021AEFB;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021AEED;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021AECF;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021AECF);
loc_0021AECF:
    c.eax = R32(c.edi + 0x1390u);
    if (c.eax == 0) {
        c.eax = R32(c.edi + 0x7C8u);
        if (c.eax == 0) goto loc_0021AF13;
    }
    CallAt(c, 0x001FFDB0, 0x0021AEE8);
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021AEED:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021AEF9);
    goto loc_0021AECF;
loc_0021AEFB:
    Push(c, 0x987BB8u);
    // 0x21AF00 on is a function of its own (mov eax, edi; call 0x201A10; back to 0x21AECF): the game falls into it
    return Jump(c, 0x0021AF00);
loc_0021AF09:
    c.esi = 0x987BB8u;
    CallAt(c, 0x00203DE0, 0x0021AF13);
loc_0021AF13:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_Exposed_ReacquirePathTrim (0021F920): exposed state: combat when it can, else the path trimmed from the eye
// and walked or run (in: EDI)
void Actor_Exposed_ReacquirePathTrim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.edi;
    CallAt(c, 0x0021E7C0, 0x0021F927);
    if ((c.eax & 0xFF) != 0) goto loc_0021F9C9;
    Push(c, c.esi);
    c.esi = c.edi;
    CallAt(c, 0x0020D110, 0x0021F937);
    if (c.eax != 0) goto loc_0021F9C8;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t((c.eax & 0xFFFF))) goto loc_0021F9AE;
    Push(c, c.eax);
    c.eax = c.edi;
    W32(c.edi + 0x12Cu, 0x4u);
    CallAt(c, 0x00214C80, 0x0021F95A);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua == ub) goto loc_0021F9A0;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021F992;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021F971;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021F971);
loc_0021F971:
    W32(c.edi + 0x28u, 0xD3u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.edi + 0x2Cu, c.eax);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x1F5u;
    W32(c.edi + 0x34u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
loc_0021F992:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021F99E);
    goto loc_0021F971;
loc_0021F9A0:
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A10, 0x0021F9AC);
    goto loc_0021F971;
loc_0021F9AE:
    W32(c.edi + 0x28u, R32(c.edi + 0x28u) + 1u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    W32(c.edi + 0x34u, c.eax);
loc_0021F9C8:
    c.esi = Pop(c);
loc_0021F9C9:
    return Ret(c);
}

// G_GrenadeLandedNotifyActors (002207F0): a grenade's landing spot updated and every actor of the teams told to
// update its reaction (in: EAX)
void G_GrenadeLandedNotifyActors(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    if (ua != 0) {
        if ((R32(c.eax + 0x134u) & 0x200C000u) == 0) goto loc_00220861;
    }
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    W32(c.ebx + 0x2C8u, c.xmm[0].u[0]);
    W32(c.ebx + 0x2C4u, c.xmm[0].u[0]);
    Push(c, c.edi);
    c.esi = c.ebx;
    W32(c.ebx + 0x2C0u, c.xmm[0].u[0]);
    CallAt(c, 0x002128A0, 0x00220829);
    c.esi = c.esi | 0xFFFFFFFFu;
    CallAt(c, 0x001FC0C0, 0x00220831);
    c.edi = c.eax;
    if (c.edi == 0) goto loc_0022085F;
loc_00220837:
    if (R32(c.edi + 0x1310u) != c.ebx) goto loc_0022084F;
    if (R32(c.edi + 0xA4u) != 0x6u) goto loc_0022084F;
    c.esi = c.edi;
    CallAt(c, 0x0021F6D0, 0x0022084F);
loc_0022084F:
    c.esi = c.esi | 0xFFFFFFFFu;
    c.eax = c.edi;
    CallAt(c, 0x001FC060, 0x00220859);
    c.edi = c.eax;
    if (c.edi != 0) goto loc_00220837;
loc_0022085F:
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_00220861:
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// PhysRagdoll_SetBoundsAndMinMass (00225010): (EAX bounds, ECX ragdoll): the bounds copied to +0x100 and +0x120 set
// to the smallest body mass value (+0x30 of each body) (in: EAX, ECX, EDI)
void PhysRagdoll_SetBoundsAndMinMass(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.eax);
    c.edx = c.ecx + 0x100u;
    W32(c.edx, c.esi);
    c.esi = R32(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.eax + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.eax = R32(c.eax + 0xCu);
    W32(c.edx + 0xCu, c.eax);
    c.edx = R32(c.ecx + 0xA0u);
    c.eax = R32(c.ecx + 0x80u);
    W32(c.ecx + 0x120u, c.edx);
    c.edx = R32(c.ecx + 0x84u);
    c.edx = c.edx << 6u;
    c.edx = c.edx + c.eax;
    if (c.edx == c.eax) goto loc_0022506E;
    c.edi = c.edi;
loc_00225050:
    LoadSS(c, 0, R32(c.ecx + 0x120u));
    if (c.xmm[0].f[0] > F(c.eax + 0x30u)) {
        c.esi = R32(c.eax + 0x30u);
        W32(c.ecx + 0x120u, c.esi);
    }
    c.eax = c.eax + 0x40u;
    if (c.eax != c.edx) goto loc_00225050;
loc_0022506E:
    c.esi = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateJointMotors (002255D0): (ESI ragdoll): each of its eight joints' motor set by the ragdoll's flags
// (+0x504) and the joint's flags (in: ESI, EBX)
void Ragdoll_UpdateJointMotors(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.esi + 0x4A0u;
    c.ebp = 0x8u;
    SetLow8(c.ebx, 0x10u);
loc_002255E0:
    c.ecx = R32(c.edi);
    if (c.ecx == 0) goto loc_0022569A;
    c.eax = R32(c.esi + 0x504u);
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00225609;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & 0x20u) == 0) goto loc_00225609;
    c.eax = R32(c.esi + 0x4CCu);
    Push(c, c.eax);
    goto loc_00225695;
loc_00225609:
    if (((c.eax & 0xFF) & 0x2u) == 0) goto loc_0022561F;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & 0x40u) == 0) goto loc_0022561F;
    c.edx = R32(c.esi + 0x4D0u);
    Push(c, c.edx);
    goto loc_00225695;
loc_0022561F:
    if (((c.eax & 0xFF) & 0x4u) == 0) goto loc_0022564F;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & (c.ebx & 0xFF)) == 0) goto loc_0022564F;
    c.eax = R32(c.esi + 0x4C8u);
    LoadSS(c, 0, R32(c.esi + 0x4C4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x4D8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000B6390, 0x0022564D);
    goto loc_0022569A;
loc_0022564F:
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_00225686;
    if ((uint32_t(R8(c.ecx + 0xA4u)) & (c.ebx & 0xFF)) == 0) goto loc_00225686;
    c.edx = R32(c.esi + 0x4C8u);
    LoadSS(c, 0, R32(c.esi + 0x4C4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x4D8u);
    c.xmm[1] = X86Xmm{};
    Push(c, c.edx);
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.esp, c.xmm[1].u[0]);
    CallAt(c, 0x000B6390, 0x00225684);
    goto loc_0022569A;
loc_00225686:
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) != 0) {
        c.eax = R32(c.esi + 0x4D4u);
        Push(c, c.eax);
        goto loc_00225695;
    }
    Push(c, 0x0u);
loc_00225695:
    CallAt(c, 0x000B63C0, 0x0022569A);
loc_0022569A:
    c.edi = c.edi + 0x4u;
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002255E0;
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Phys_RemoveEntity (00225AE0): an entity's physics bodies destroyed and their pool slots freed (in: ECX, EDI)
void Phys_RemoveEntity(X86Context& c) {
    c.eax = R32(0x8FCDE4u);
    Push(c, c.ebx);
    c.ebx = 0u;
    if (int32_t(c.eax) <= 0) goto loc_00225B2A;
    Push(c, c.esi);
    c.ecx = c.ecx;
loc_00225AF0:
    c.esi = R32(c.ebx * 4 + 0x8FCCF0u);
    if (R32(c.esi + 0x4u) == c.edi) {
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) & 0xFFBFFFFFu);
        c.eax = R32(c.esi + 0x8u);
        Push(c, c.eax);
        CallAt(c, 0x000B56E0, 0x00225B0F);
        c.esp = c.esp + 0x4u;
        c.eax = c.esi;
        c.ecx = 0x8FB490u;
        CallAt(c, 0x0002B150, 0x00225B1E);
        goto loc_00225B21;
    }
    c.ebx = c.ebx + 1u;
loc_00225B21:
    if (int32_t(c.ebx) < int32_t(R32(0x8FCDE4u))) goto loc_00225AF0;
    c.esi = Pop(c);
loc_00225B2A:
    c.ebx = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateSettle (00225C80): the ragdoll's rest state updated and its settle time counted (in: ECX, EDI)
void Ragdoll_UpdateSettle(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
loc_00225C85:
    c.eax = R32(c.edi + 0x58u);
    c.esi = R32(c.ebx + c.eax * 1);
    if (c.esi != 0) {
        Push(c, 0x41A00000u);
        c.ecx = c.esi;
        CallAt(c, 0x000B7550, 0x00225C9B);
        W32(c.esi + 0x30u, R32(c.esi + 0x30u) | 0x800u);
    }
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.ebx) < int32_t(0x28u)) goto loc_00225C85;
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    c.ecx = c.edi;
    CallAt(c, 0x000B3730, 0x00225CB6);
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x470u)));
    ua = (c.eax & 0xFF);
    W8(c.edi + 0x1D3Cu, uint8_t(0x0u));
    if (ua == 0) goto loc_00225D91;
    LoadSS(c, 1, R32(c.edi + 0x1D38u));
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x10u);
    LoadSS(c, 0, R32(0x83EB20u));
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x1D38u, c.xmm[1].u[0]);
    if (fa >= fb) {
        W8(c.edi + 0x1D3Cu, uint8_t(0x1u));
    }
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[2] = X86Xmm{};
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {
        W32(c.esp + 0x10u, c.xmm[2].u[0]);
        goto loc_00225D24;
    }
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (fa > fb) goto loc_00225D24;
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
loc_00225D24:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x989240u);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    c.esi = 0u;
    c.ebx = c.ebx;
loc_00225D40:
    c.edx = R32(c.edi + 0x28u);
    c.eax = R32(c.esi + c.edx * 1);
    ua = c.eax;
    c.ecx = R32(c.edi + 0x58u);
    c.ecx = R32(c.esi + c.ecx * 1);
    if (ua != 0) {
        LoadSS(c, 0, R32(c.esp + 0x8u));
        W32(c.eax + 0x134u, c.xmm[0].u[0]);
    }
    if (c.ecx != 0) {
        LoadSS(c, 0, R32(c.esp + 0x10u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC30u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB5Cu);
        Push(c, c.ecx);
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x000B7550, 0x00225D83);
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_00225D40;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
loc_00225D91:
    c.xmm[0] = X86Xmm{};
    c.esi = Pop(c);
    W32(c.edi + 0x1D38u, c.xmm[0].u[0]);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// PhysRagdoll_RemoveCapsule (00226120): a capsule found by id removed from the ragdoll with its pairs
void PhysRagdoll_RemoveCapsule(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    Push(c, c.esi);
    c.ecx = c.ebp;
    CallAt(c, 0x00224FC0, 0x00226130);
    c.esi = c.eax;
    ua = c.esi;
    W32(c.esp + 0xCu, c.esi);
    if (ua == 0) goto loc_002261F2;
    c.ecx = c.ebp + 0x10u;
    CallAt(c, 0x0002AF10, 0x00226146);
    c.eax = R32(c.ebp + 0xCC4u);
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);
    if (int32_t(ua) <= 0) goto loc_002261F2;
    c.eax = c.ebp + 0xC88u;
    Push(c, c.ebx);
    W32(c.esp + 0x18u, c.eax);
    Push(c, c.edi);
loc_00226168:
    c.ecx = R32(c.esp + 0x1Cu);
    c.ecx = R32(c.ecx);
    if (R32(c.ecx) != c.esi) {
        if (R32(c.ecx + 0x4u) != c.esi) goto loc_002261CC;
    }
    c.edi = R32(c.ebp + 0xCC0u);
    c.eax = c.ebp + 0xC50u;
    c.ecx = c.ecx - c.edi;
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);
    c.ebx = c.ecx;
    c.ecx = R32(c.eax + 0x74u);
    ua = c.ecx; ub = 0x1u;
    c.edx = R32(c.eax + c.ebx * 4 + 0x54u);
    if (ua == ub) {
        CallAt(c, 0x0002B500, 0x0022619B);
        goto loc_002261E0;
    }
    c.ecx = c.ecx - 1u;
    W32(c.eax + 0x74u, c.ecx);
    c.esi = R32(c.eax + c.ecx * 4 + 0x38u);
    c.ecx = c.esi;
    c.ecx = c.ecx - c.edi;
    c.edi = R32(c.eax + c.edx * 4 + 0x38u);
    W32(c.eax + c.edx * 4 + 0x38u, c.esi);
    c.esi = R32(c.eax + 0x74u);
    W32(c.eax + c.esi * 4 + 0x38u, c.edi);
    c.esi = R32(c.eax + 0x74u);
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);
    W32(c.eax + c.ebx * 4 + 0x54u, c.esi);
    c.esi = R32(c.esp + 0x14u);
    W32(c.eax + c.ecx * 4 + 0x54u, c.edx);
    goto loc_002261E0;
loc_002261CC:
    c.ecx = R32(c.esp + 0x10u);
    c.eax = R32(c.esp + 0x1Cu);
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0x4u;
    W32(c.esp + 0x10u, c.ecx);
    W32(c.esp + 0x1Cu, c.eax);
loc_002261E0:
    c.edx = R32(c.esp + 0x10u);
    if (int32_t(c.edx) < int32_t(R32(c.ebp + 0xCC4u))) goto loc_00226168;
    c.edi = Pop(c);
    c.ebx = Pop(c);
loc_002261F2:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// PhysRagdoll_Construct (00226310): (ESI ragdoll): its two arrays of eight 0x40-byte matrices built and its fields
// cleared; returns it (in: ESI)
void PhysRagdoll_Construct(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = c.esi + 0x20u;
    c.ebx = 0x8u;
    c.ebx = c.ebx;
loc_00226320:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.edi);
    CallAt(c, 0x00011240, 0x0022632F);
    c.edi = c.edi + 0x40u;
    c.ebx = c.ebx - 1u;
    if (c.ebx != 0) goto loc_00226320;
    c.edi = c.esi + 0x220u;
    c.ebx = 0x8u;
loc_00226340:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.edi);
    CallAt(c, 0x00011240, 0x0022634F);
    c.edi = c.edi + 0x40u;
    c.ebx = c.ebx - 1u;
    if (c.ebx != 0) goto loc_00226340;
    c.eax = 0u;
    W32(c.esi + 0x420u, c.eax);
    W32(c.esi + 0x440u, c.eax);
    W32(c.esi + 0x44Cu, c.eax);
    W32(c.esi + 0x450u, c.eax);
    c.edx = c.eax;
    c.edx = c.edx | 0x1u;
    W32(c.esi + 0x450u, c.edx);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFFFFFBu;
    W32(c.esi + 0x450u, c.ecx);
    W32(c.esi + 0x4A0u, c.eax);
    W32(c.esi + 0x4A4u, c.eax);
    W32(c.esi + 0x4A8u, c.eax);
    W32(c.esi + 0x4ACu, c.eax);
    W32(c.esi + 0x4B0u, c.eax);
    W32(c.esi + 0x4B4u, c.eax);
    W32(c.esi + 0x4B8u, c.eax);
    W32(c.esi + 0x4BCu, c.eax);
    c.edi = Pop(c);
    W32(c.esi + 0x4C0u, c.eax);
    c.eax = c.esi;
    c.ebx = Pop(c);
    return Ret(c);
}

// RagdollBodyDefs_Construct (002264F0): (EBX defs): its two arrays of ten 0x40-byte matrices built and its counts
// cleared; returns it (in: EBX)
void RagdollBodyDefs_Construct(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.ebx + 0x10u;
    c.edi = 0xAu;
    c.ebx = c.ebx;
loc_00226500:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.esi);
    CallAt(c, 0x00011240, 0x0022650F);
    c.esi = c.esi + 0x40u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00226500;
    c.esi = c.ebx + 0x290u;
    c.edi = 0xAu;
loc_00226520:
    Push(c, 0x1B920u);
    Push(c, 0x3u);
    Push(c, 0x10u);
    Push(c, c.esi);
    CallAt(c, 0x00011240, 0x0022652F);
    c.esi = c.esi + 0x40u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00226520;
    c.edi = Pop(c);
    W32(c.ebx, 0x0u);
    W32(c.ebx + 0x568u, 0x0u);
    c.eax = c.ebx;
    c.esi = Pop(c);
    return Ret(c);
}

// PhysRagdoll_GetBoundingSphere (00229930): the sphere round all the ragdoll's capsules (in: EAX)
void PhysRagdoll_GetBoundingSphere(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x14u;
    Push(c, c.ebx);
    c.ebx = R32(c.ebp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax;
    c.eax = R32(c.ebp + 0x8u);
    c.ecx = R32(c.esi + 0xBF0u);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x0002A910, 0x00229951);
    c.eax = R32(c.esi + 0xC44u);
    c.esp = c.esp + 0x8u;
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_00229995;
    c.esi = c.esi + 0xBF4u;
    c.edi = c.eax - 0x1u;
loc_00229968:
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = R32(c.esi);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x0002A910, 0x00229979);
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(c.ebp + 0x8u);
    Push(c, c.eax);
    c.edx = c.ebx;
    c.eax = c.esp + 0x1Cu;
    CallAt(c, 0x0002A230, 0x0022998C);
    c.esp = c.esp + 0xCu;
    c.esi = c.esi + 0x4u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00229968;
loc_00229995:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// PhysRagdoll_ComputeBounds (00229C90): the ragdoll's bounding sphere merged from its bodies (in: ECX, EDI)
void PhysRagdoll_ComputeBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = R32(c.edi + 0x80u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ecx = c.eax + 0x20u;
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    c.ebx = c.edi + 0x90u;
    c.edx = c.ebx;
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.edx + 0xCu, c.ecx);
    c.edx = R32(c.eax + 0x30u);
    c.eax = R32(c.edi + 0x84u);
    ua = c.eax; ub = 0x1u;
    c.ebp = c.edi + 0xA0u;
    W32(c.ebp, c.edx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_00229D0A;
    c.eax = c.eax - 1u;
    c.esi = 0x40u;
    W32(c.esp + 0xCu, c.eax);
    c.esp = c.esp;
loc_00229CE0:
    c.eax = R32(c.edi + 0x80u);
    c.ecx = R32(c.eax + c.esi * 1 + 0x30u);
    c.eax = c.eax + c.esi;
    Push(c, c.ecx);
    c.eax = c.eax + 0x20u;
    c.edx = c.ebp;
    c.ecx = c.ebx;
    CallAt(c, 0x0002A230, 0x00229CF9);
    c.eax = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x4u;
    c.esi = c.esi + 0x40u;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);
    if (ua != 0) goto loc_00229CE0;
loc_00229D0A:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateAll (00230350): every active ragdoll updated (in: ECX)
void Ragdoll_UpdateAll(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x8F0464u);
    c.esi = 0x8F02E0u;
    c.edi = c.edi * 4 + 0x8F02E0u;
    if (c.edi == c.esi) goto loc_00230381;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x10u);
    c.ecx = c.ecx;
loc_00230370:
    c.eax = R32(c.esi);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x002301F0, 0x00230379);
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_00230370;
    c.ebx = Pop(c);
loc_00230381:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Ragdoll_UpdateAllFromEntities (00230390): each ragdoll's launch target updated from its entity's matrix
void Ragdoll_UpdateAllFromEntities(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x44u;
    Push(c, c.ebx);
    c.ebx = R32(0x8F0464u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0x8F02E0u;
    c.ebx = c.ebx * 4 + 0x8F02E0u;
    if (c.ebx == c.edi) goto loc_002303E2;
loc_002303B2:
    c.esi = R32(c.edi);
    c.ecx = R32(c.esi);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE120, 0x002303C1);
    LoadSS(c, 0, R32(c.ebp + 0x8u));
    Push(c, c.esi);
    CallAt(c, 0x0022C760, 0x002303CC);
    c.ecx = R32(c.esi + 0x568u);
    if (c.ecx != 0) {
        CallAt(c, 0x000B31F0, 0x002303DB);
    }
    c.edi = c.edi + 0x4u;
    if (c.edi != c.ebx) goto loc_002303B2;
loc_002303E2:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// PhysRagdoll_Collide (00231770): the ragdoll's capsules collided with the world and with each other (in: EBX)
void PhysRagdoll_Collide(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    c.eax = R32(c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    W32(0x95F6F0u, c.eax);
    Push(c, c.edx);
    c.eax = c.ebx;
    CallAt(c, 0x00229930, 0x00231793);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    CallAt(c, 0x0022D7D0, 0x002317A2);
    c.edx = R32(c.ebx + 0xC44u);
    c.eax = c.ebx + c.edx * 4 + 0xBF0u;
    c.edi = c.ebx + 0xBF0u;
    c.esp = c.esp + 0x8u;
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);
    if (ua == ub) goto loc_002317E0;
loc_002317C0:
    c.esi = R32(c.edi);
    c.eax = c.esi;
    CallAt(c, 0x0002A340, 0x002317C9);
    Push(c, c.esi);
    CallAt(c, 0x0002A5D0, 0x002317CF);
    Push(c, c.esi);
    CallAt(c, 0x0002A620, 0x002317D5);
    c.eax = R32(c.esp + 0xCu);
    c.edi = c.edi + 0x4u;
    if (c.edi != c.eax) goto loc_002317C0;
loc_002317E0:
    c.eax = R32(c.ebx + 0xCC4u);
    c.esi = c.ebx + 0xC88u;
    c.edi = c.ebx + c.eax * 4 + 0xC88u;
    if (c.edi == c.esi) goto loc_00231806;
loc_002317F7:
    c.ecx = R32(c.esi);
    Push(c, c.ecx);
    CallAt(c, 0x00229D20, 0x002317FF);
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002317F7;
loc_00231806:
    c.eax = c.ebx;
    CallAt(c, 0x0002AB10, 0x0023180D);
    c.edi = Pop(c);
    W32(0x95F6F0u, 0x0u);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Ragdoll_CollideAll (00233B80): every active ragdoll collided
void Ragdoll_CollideAll(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x8F0464u);
    c.esi = 0x8F02E0u;
    c.edi = c.edi * 4 + 0x8F02E0u;
    if (c.edi == c.esi) goto loc_00233BBF;
    Push(c, c.ebx);
    c.esp = c.esp;
loc_00233BA0:
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x568u);
    if (c.eax != 0) {
        c.ebx = c.eax + 0x1010u;
        CallAt(c, 0x00231770, 0x00233BB7);
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_00233BA0;
    c.ebx = Pop(c);
loc_00233BBF:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// R_UnlinkEntityFromCells (00236D30): an entity's cell links unlinked and freed
void R_UnlinkEntityFromCells(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F6B8u);
    if (c.ecx == 0) goto loc_00236DB2;
    c.eax = R32(c.ecx + 0x18u);
    Push(c, c.ebp);
    c.ebp = 0u;
    if (int32_t(c.eax) == 0) goto loc_00236DB1;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
loc_00236D47:
    ua = c.ebp; ub = R32(c.ecx + 0x18u);
    c.eax = c.ebp;
    if (ua >= ub) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x1Cu);
    c.edi = c.eax + c.eax * 4;
    c.edi = c.edi << 4u;
    c.esi = R32(c.edi + c.edx * 1 + 0x34u);
    c.edi = c.edi + c.edx;
    c.ebx = 0u;
    if (c.esi == 0) goto loc_00236DA6;
loc_00236D65:
    c.ecx = R32(c.esi);
    c.edx = R32(c.esp + 0x14u);
    c.eax = 0u;
    if (R32(c.ecx + 0xE0u) == c.edx) {
        ua = c.ebx;
        c.eax = c.esi;
        if (ua != 0) {
            c.ecx = R32(c.esi + 0x4u);
            W32(c.ebx + 0x4u, c.ecx);
            goto loc_00236D8D;
        }
        c.edx = R32(c.esi + 0x4u);
        W32(c.edi + 0x34u, c.edx);
        goto loc_00236D8D;
    }
    c.ebx = c.esi;
loc_00236D8D:
    c.ecx = R32(0x95F6D4u);
    c.esi = R32(c.esi + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00044910, 0x00236D9C);
    if (c.esi != 0) goto loc_00236D65;
    c.ecx = R32(0x95F6B8u);
loc_00236DA6:
    c.eax = R32(c.ecx + 0x18u);
    c.ebp = c.ebp + 1u;
    if (c.ebp < c.eax) goto loc_00236D47;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_00236DB1:
    c.ebp = Pop(c);
loc_00236DB2:
    return Ret(c);
}

// FX_FreeEffectList (0023B7B0): each effect of a list released and the list freed
void FX_FreeEffectList(X86Context& c) {
    c.ecx = R32(0x95F6E4u);
    if (c.ecx == 0) goto loc_0023B7F3;
    c.eax = R32(c.ecx - 0x4u);
    Push(c, c.ebx);
    c.ebx = c.ecx - 0x4u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));
    c.esi = c.esi + c.ecx;
    c.eax = c.eax - 1u;
    if (int32_t(c.eax) < 0) goto loc_0023B7DE;
    Push(c, c.edi);
    c.edi = c.eax + 0x1u;
loc_0023B7D0:
    c.esi = c.esi - 0x1Cu;
    c.ecx = c.esi;
    CallAt(c, 0x00029560, 0x0023B7DA);
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_0023B7D0;
    c.edi = Pop(c);
loc_0023B7DE:
    Push(c, c.ebx);
    CallAt(c, 0x000428D0, 0x0023B7E4);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    W32(0x95F6E4u, 0x0u);
    c.ebx = Pop(c);
loc_0023B7F3:
    return Ret(c);
}

// R_VisitCell_r (00245930): a cell visited: its models and surfaces added, its portals culled and the cells through
// them visited (in: ECX)
void R_VisitCell_r(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x18u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x18u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x14u);
    Push(c, c.edi);
    Push(c, c.ebx);
    Push(c, c.ebp);
    CallAt(c, 0x0023FEE0, 0x00245948);
    c.esp = c.esp + 0x8u;
    c.eax = c.esi;
    CallAt(c, 0x00243FD0, 0x00245952);
    c.edi = R32(c.esi + 0x20u);
    c.esi = R32(c.esi + 0x24u);
    if (c.esi == 0) goto loc_00245A0C;
    W32(c.esp + 0x18u, c.esi);
loc_00245964:
    c.eax = R32(c.edi + 0x20u);
    if (c.eax != 0) goto loc_002459FA;
    LoadSS(c, 0, R32(c.edi + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E248u);
    LoadSS(c, 1, R32(c.edi + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E244u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.edi));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E240u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.edi + 0xCu)) goto loc_002459FA;
    c.ecx = c.ebx;
    c.edx = c.ebp;
    c.eax = c.edi;
    CallAt(c, 0x00235E30, 0x002459AE);
    if (c.eax != 0) goto loc_002459FA;
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.eax = c.esp + 0x18u;
    c.ecx = c.ebp;
    c.edx = c.edi;
    CallAt(c, 0x0023CB30, 0x002459C5);
    c.esi = c.eax;
    c.eax = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_002459FA;
    c.ecx = R32(c.esp + 0x28u);
    c.edx = R32(c.edi + 0x14u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.edx);
    W32(c.edi + 0x20u, 0x1u);
    CallAt(c, 0x00245930, 0x002459EA);
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x002459F0);
    c.esp = c.esp + 0x18u;
    W32(c.edi + 0x20u, 0x0u);
loc_002459FA:
    c.eax = R32(c.esp + 0x18u);
    c.edi = c.edi + 0x24u;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);
    if (ua != 0) goto loc_00245964;
loc_00245A0C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// SpawnVarBlocks_Free (00249010): the spawn var blocks' script strings released and the blocks freed
void SpawnVarBlocks_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    c.eax = 0u;
    ua = uint32_t(R16(c.ebp + 0x2u)); ub = (c.eax & 0xFFFF);
    W32(c.esp + 0x8u, c.eax);
    if (int16_t(ua) <= int16_t(ub)) goto loc_00249078;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ebx = c.ebp + 0x8u;
    goto loc_00249030;
loc_00249030:
    c.esi = R32(c.ebx);
    c.edi = 0x80u;
loc_00249037:
    c.ecx = c.esi + 0x10u;
    CallAt(c, 0x0011D640, 0x0024903F);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D640, 0x00249047);
    c.ecx = c.esi;
    CallAt(c, 0x0011D640, 0x0024904E);
    c.esi = c.esi + 0x40u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00249037;
    c.eax = R32(c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x0024905C);
    c.eax = R32(c.esp + 0x18u);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x2u)))));
    c.esp = c.esp + 0x4u;
    c.eax = c.eax + 1u;
    c.ebx = c.ebx + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_00249030;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
loc_00249078:
    W16(c.ebp, uint16_t((c.eax & 0xFFFF)));
    W16(c.ebp + 0x2u, uint16_t((c.eax & 0xFFFF)));
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.eax = c.ebp + 0x8u;
    c.edx = 0u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.edx);
    W32(c.eax + 0x14u, c.edx);
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x1Cu, c.edx);
    W32(c.eax + 0x20u, c.edx);
    W32(c.eax + 0x24u, c.edx);
    W32(c.eax + 0x28u, c.edx);
    W32(c.eax + 0x2Cu, c.edx);
    W32(c.eax + 0x30u, c.edx);
    W32(c.eax + 0x34u, c.edx);
    W32(c.eax + 0x38u, c.edx);
    W32(c.eax + 0x3Cu, c.edx);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// G_SetSpawnVarsFromList (00249B90): the spawn vars set from a key and value list (in: ECX)
void G_SetSpawnVarsFromList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(0x985420u, 0x0u);
    W32(0x985624u, 0x0u);
    c.edx = R32(c.ecx);
    c.eax = 0u;
    if (int32_t(c.edx) == 0) goto loc_00249BF5;
    Push(c, c.esi);
    c.ecx = c.ecx;
loc_00249BB0:
    ua = c.eax; ub = c.edx;
    c.esi = c.eax;
    if (ua >= ub) {
        c.esi = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.edx = R32(c.edx + c.esi * 8);
    c.esi = R32(0x985420u);
    W32(c.esi * 8 + 0x985424u, c.edx);
    ua = c.eax; ub = R32(c.ecx);
    c.edx = c.eax;
    if (ua >= ub) {
        c.edx = 0u;
    }
    c.esi = R32(c.ecx + 0x4u);
    c.edx = R32(c.esi + c.edx * 8 + 0x4u);
    c.esi = R32(0x985420u);
    W32(c.esi * 8 + 0x985428u, c.edx);
    W32(0x985420u, R32(0x985420u) + 1u);
    c.edx = R32(c.ecx);
    c.eax = c.eax + 1u;
    if (c.eax < c.edx) goto loc_00249BB0;
    c.esi = Pop(c);
loc_00249BF5:
    return Ret(c);
}

// G_SpawnVector (00249CD0): a spawn var read as a vector (three floats), or the default (in: ECX, EAX)
void G_SpawnVector(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x985420u);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_00249CEE;
loc_00249CE0:
    if (c.esi == R32(c.eax * 8 + 0x985424u)) goto loc_00249D17;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00249CE0;
loc_00249CEE:
    c.eax = R32(c.esp + 0x4u);
    SetLow8(c.edx, 0u);
loc_00249CF4:
    c.esi = (c.edx & 0xFF);
    if (c.esi == 0) goto loc_00249D22;
    c.edx = c.ecx + 0x8u;
    Push(c, c.edx);
    c.edx = c.ecx + 0x4u;
    Push(c, c.edx);
    Push(c, c.ecx);
    Push(c, 0x838C70u);
    Push(c, c.eax);
    CallAt(c, 0x001F07E1, 0x00249D0F);
    c.esp = c.esp + 0x14u;
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_00249D17:
    c.eax = R32(c.eax * 8 + 0x985428u);
    SetLow8(c.edx, 0x1u);
    goto loc_00249CF4;
loc_00249D22:
    c.eax = R32(c.edi);
    W32(c.ecx, c.eax);
    c.edx = R32(c.edi + 0x4u);
    W32(c.ecx + 0x4u, c.edx);
    c.eax = R32(c.edi + 0x8u);
    W32(c.ecx + 0x8u, c.eax);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_ParseTeamField (00249FD0): (stack: name, out, size): a team name matched against the six team names; an error for
// a wrong size or an unknown name
void G_ParseTeamField(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);
    if (c.eax != 0x8u) {
        Push(c, c.eax);
        Push(c, 0x83A178u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x00249FE6);
        c.esp = c.esp + 0xCu;
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10u);
    c.esi = 0u;
loc_00249FF4:
    c.eax = R32(c.esi * 4 + 0x8DAE88u);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x001F1443, 0x0024A002);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        c.esi = c.esi + 1u;
        if (int32_t(c.esi) < int32_t(0x6u)) goto loc_00249FF4;
        goto loc_0024A019;
    }
    c.ecx = R32(c.esp + 0xCu);
    W16(c.ecx + 0x20u, uint16_t((c.esi & 0xFFFF)));
loc_0024A019:
    if (c.esi == 0x6u) {
        Push(c, c.edi);
        Push(c, 0x83A194u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x0024A02B);
        c.esp = c.esp + 0xCu;
    }
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}

// G_FlushEntityListChanges (0024C9F0): the entity list's queued adds and removes applied
void G_FlushEntityListChanges(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x987A80u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = 0u;
    ua = c.eax;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_0024CA64;
    c.edx = R32(0x984CECu);
    Push(c, c.ebx);
    c.ebx = R32(0x984CF4u);
    goto loc_0024CA10;
loc_0024CA10:
    c.ecx = c.ebx;
    c.eax = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_0024CA59;
    c.edi = 0x1u;
    c.ecx = c.ecx;
loc_0024CA20:
    c.esi = R32(0x987A78u);
    c.esi = R32(c.esi + c.ebp * 4);
    if (R32(c.edx + c.eax * 4) != c.esi) goto loc_0024CA53;
    if (int32_t(c.edi) < int32_t(c.ecx)) {
        c.esi = R32(c.edx + c.ecx * 4 - 0x4u);
        W32(c.edx + c.eax * 4, c.esi);
        c.ebx = R32(0x984CF4u);
        c.edx = R32(0x984CECu);
        c.eax = c.eax - 1u;
        c.edi = c.edi - 1u;
    }
    c.ecx = c.ecx - 1u;
    if (c.ebx == 0) goto loc_0024CA53;
    c.ebx = c.ebx - 1u;
    W32(0x984CF4u, c.ebx);
loc_0024CA53:
    c.eax = c.eax + 1u;
    c.edi = c.edi + 1u;
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0024CA20;
loc_0024CA59:
    c.eax = R32(0x987A80u);
    c.ebp = c.ebp + 1u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0024CA10;
    c.ebx = Pop(c);
loc_0024CA64:
    c.eax = R32(0x97A648u);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_0024CA8D;
loc_0024CA70:
    c.eax = R32(0x97A640u);
    c.ecx = c.eax + c.edi * 4;
    Push(c, c.ecx);
    c.esi = 0x984CECu;
    CallAt(c, 0x000280F0, 0x0024CA83);
    c.eax = R32(0x97A648u);
    c.edi = c.edi + 1u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0024CA70;
loc_0024CA8D:
    Push(c, 0x0u);
    c.edi = 0x97A640u;
    CallAt(c, 0x00028470, 0x0024CA99);
    Push(c, 0x0u);
    c.edi = 0x987A78u;
    CallAt(c, 0x00028470, 0x0024CAA5);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_QueueEntityRemove (0024CB10): an entity queued for removal from the list
void G_QueueEntityRemove(X86Context& c) {
    c.edx = R32(0x987A80u);
    Push(c, c.esi);
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_0024CB31;
    c.esi = R32(c.esp + 0x8u);
    c.ecx = R32(0x987A78u);
loc_0024CB27:
    if (R32(c.ecx + c.eax * 4) == c.esi) goto loc_0024CB42;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0024CB27;
loc_0024CB31:
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.esi = 0x97A640u;
    CallAt(c, 0x000280F0, 0x0024CB40);
loc_0024CB40:
    c.esi = Pop(c);
    return Ret(c);
loc_0024CB42:
    c.esi = c.eax + 0x1u;
    if (int32_t(c.esi) < int32_t(c.edx)) {
        c.edx = R32(c.ecx + c.edx * 4 - 0x4u);
        W32(c.ecx + c.eax * 4, c.edx);
        c.edx = R32(0x987A80u);
    }
    if (c.edx == 0) goto loc_0024CB40;
    c.edx = c.edx - 1u;
    W32(0x987A80u, c.edx);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ParseSkillFields (0024E980): the skill field table's names hashed (no case) and the fields parsed from a string
// (an error when it fails) (in: ECX)
void G_ParseSkillFields(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(0x83EB20u));
    c.esp = c.esp - 0xE4u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    c.ebx = 0x8FEC40u;
    c.edi = c.esp + 0x14u;
    c.ecx = c.ecx;
loc_0024E9A0:
    c.eax = R32(c.ebx);
    c.ecx = 0u;
    ua = c.eax;
    W32(c.esi + 0x94CC38u, c.xmm[0].u[0]);
    W32(c.edi - 0x4u, c.eax);
    W32(c.edi, c.esi);
    W32(c.edi + 0x4u, 0x6u);
    if (ua == 0) goto loc_0024E9E7;
    c.edx = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.eax)));
    if ((c.eax & 0xFF) == 0) goto loc_0024E9E7;
loc_0024E9C4:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0024E9CE;
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0024E9CE;
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);
loc_0024E9CE:
    c.ebp = c.ecx;
    c.ebp = c.ebp >> 27u;
    c.ecx = c.ecx << 5u;
    c.ebp = c.ebp | c.ecx;
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));
    c.ebp = c.ebp ^ c.eax;
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));
    c.edx = c.edx + 1u;
    ua = (c.eax & 0xFF);
    c.ecx = c.ebp;
    if (ua != 0) goto loc_0024E9C4;
loc_0024E9E7:
    W32(c.esi + 0x95C0B0u, c.ecx);
    c.ebx = c.ebx + 0x10u;
    c.edi = c.edi + 0xCu;
    c.esi = c.esi + 0x4u;
    if (int32_t(c.ebx) < int32_t(0x8FED70u)) goto loc_0024E9A0;
    c.ecx = R32(c.esp + 0xFCu);
    c.xmm[0] = X86Xmm{};
    Push(c, 0x248C40u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, 0x13u);
    Push(c, 0x94CC38u);
    c.edx = c.esp + 0x28u;
    W32(0x94CC80u, c.xmm[0].u[0]);
    CallAt(c, 0x002B8DC0, 0x0024EA2A);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    if (ua == 0) {
        c.edx = R32(c.esp + 0xE8u);
        Push(c, c.edx);
        Push(c, 0x83B9B8u);
        CallAt(c, 0x00248AF0, 0x0024EA47);
        c.esp = c.esp + 0x8u;
    }
    c.esp = c.esp + 0xE4u;
    return Ret(c);
}

// G_FreeAnimTrees (0024FE10): the anim trees' notetracks and memory freed
void G_FreeAnimTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x927098u);
    Push(c, c.esi);
    c.esi = 0x1u;
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0024FE31;
loc_0024FE20:
    c.eax = c.esi;
    CallAt(c, 0x002F6840, 0x0024FE27);
    c.eax = R32(0x927098u);
    c.esi = c.esi + 1u;
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0024FE20;
loc_0024FE31:
    ua = R32(0x95F5A0u); ub = 0x1u;
    c.esi = Pop(c);
    if (ua == ub) {
        c.eax = R32(0x95F59Cu);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0024FE46);
        c.esp = c.esp + 0x4u;
        c.eax = 0u;
        W32(0x95F59Cu, c.eax);
        W32(0x95F5A0u, c.eax);
    }
    return Ret(c);
}

// SaveRegisteredItems (00250010): the registered items written to their config string
void SaveRegisteredItems(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x104u;
    Push(c, c.esi);
    c.edx = 0u;
    c.eax = 0u;
    Push(c, c.edi);
    W32(0x986004u, 0x0u);
    c.ecx = 0u;
    c.esi = 0x950230u;
    c.ecx = c.ecx;
loc_00250030:
    if (R32(c.esi) != 0x0u) {
        c.edi = 0x1u;
        c.edi = c.edi << (c.ecx & 31);
        c.eax = c.eax + c.edi;
    }
    c.ecx = c.ecx + 1u;
    if (c.ecx == 0x4u) {
        SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(0xAu)) ? 1u : 0u);
        SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xD9u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));
        W8(c.esp + c.edx * 1 + 0x8u, uint8_t((c.ecx & 0xFF)));
        c.edx = c.edx + 1u;
        c.eax = 0u;
        c.ecx = 0u;
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x950450u)) goto loc_00250030;
    ua = c.ecx;
    c.edi = Pop(c);
    c.esi = Pop(c);
    if (ua != 0) {
        SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(0xAu)) ? 1u : 0u);
        SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xD9u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));
        W8(c.esp + c.edx * 1, uint8_t((c.ecx & 0xFF)));
        c.edx = c.edx + 1u;
    }
    W8(c.esp + c.edx * 1, uint8_t(0x0u));
    c.edx = c.esp;
    Push(c, c.edx);
    Push(c, 0x8u);
    CallAt(c, 0x002BFD80, 0x00250091);
    c.esp = c.esp + 0x10Cu;
    return Ret(c);
}

// ClientThink_RunPendingTouch (00250960): the client's pending touch run and notified
void ClientThink_RunPendingTouch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.ebx + 0x23Cu);
    c.eax = R32(c.esi + 0x628u);
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.ecx = c.eax;
    c.ecx = c.ecx & 0xFFFu;
    ua = c.ecx; ub = 0x540u;
    Push(c, c.edi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_00250A08;
    c.edx = R32(c.ecx * 8 + 0x97A96Cu);
    c.eax = c.eax >> 12u;
    if (c.eax != c.edx) goto loc_00250A08;
    c.edi = R32(c.ecx * 8 + 0x97A968u);
    if (c.edi == 0) goto loc_00250A08;
    c.eax = c.edi;
    CallAt(c, 0x00248E10, 0x002509AA);
    if (c.eax == 0) goto loc_00250A08;
    c.eax = R32(0x98540Cu);
    c.edx = R32(c.esi + 0x62Cu);
    c.ecx = R32(0x95BC34u);
    c.eax = c.eax - c.edx;
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00250A08;
    W32(c.esi + 0x628u, 0x0u);
    c.ecx = R32(0x97A814u);
    Push(c, c.ecx);
    c.eax = c.ebx;
    CallAt(c, 0x0024F570, 0x002509DD);
    c.eax = R32(c.edi + 0x338u);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_00250A08;
    Push(c, 0x0u);
    Push(c, c.ebx);
    Push(c, c.edi);
    W8(c.edi + 0x297u, uint8_t(0x1u));
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x002509FC);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
loc_00250A08:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// ClientImpacts (00250BF0): the entities the client ran into touched and notified (in: ECX)
void ClientImpacts(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = c.eax;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    if (int32_t(ua) <= 0) goto loc_00250CC7;
    Push(c, c.esi);
    Push(c, c.edi);
loc_00250C07:
    c.edx = R32(c.esp + 0x20u);
    c.eax = 0u;
    if (int32_t(c.ebx) <= 0) goto loc_00250C1E;
    c.ecx = R32(c.edx + c.ebx * 4);
loc_00250C14:
    if (R32(c.edx + c.eax * 4) == c.ecx) goto loc_00250C1E;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_00250C14;
loc_00250C1E:
    if (c.eax != c.ebx) goto loc_00250CB8;
    c.ecx = R32(c.edx + c.ebx * 4);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250C4E;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00250C4E;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_00250C4E:
    c.edx = R32(0x97A814u);
    c.eax = R32(c.esi + 0x224u);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edi = c.ebp;
    W32(c.esp + 0x18u, c.eax);
    CallAt(c, 0x000265A0, 0x00250C6B);
    c.edx = R32(0x97A814u);
    c.eax = R32(c.ebp + 0x224u);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edi = c.esi;
    W32(c.esp + 0x18u, c.eax);
    CallAt(c, 0x000265A0, 0x00250C88);
    c.eax = R32(c.ebp + 0x338u);
    if (c.eax != 0) {
        Push(c, 0x1u);
        Push(c, c.esi);
        Push(c, c.ebp);
        CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x00250C9D);
        c.esp = c.esp + 0xCu;
    }
    c.eax = R32(c.esi + 0x338u);
    if (c.eax == 0) goto loc_00250CB8;
    Push(c, 0x1u);
    Push(c, c.ebp);
    Push(c, c.esi);
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x00250CB5);
    c.esp = c.esp + 0xCu;
loc_00250CB8:
    c.eax = R32(c.esp + 0x1Cu);
    c.ebx = c.ebx + 1u;
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00250C07;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_00250CC7:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_FindSpawnFunc (00251140): a spawn function found by class name in the hash map, built on first use
void G_FindSpawnFunc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x14u;
    c.eax = R32(0x9885E0u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
    ua = c.eax;
    Push(c, c.edi);
    c.edi = 0x9885E0u;
    if (ua == 0) goto loc_002511AC;
    c.esp = c.esp;
loc_00251160:
    c.ecx = c.edi;
    c.eax = c.esp + 0xCu;
    c.esi = 0x983E1Cu;
    CallAt(c, 0x000289C0, 0x00251170);
    c.eax = R32(c.esp + 0xCu);
    if (c.eax == R32(0x983E24u)) {
        c.eax = R32(c.edi);
        c.ecx = c.esp + 0x10u;
        Push(c, c.ecx);
        c.edx = c.esp + 0x1Cu;
        Push(c, c.edx);
        W32(c.esp + 0x18u, c.eax);
        W32(c.esp + 0x1Cu, 0x0u);
        CallAt(c, 0x00028780, 0x00251199);
        c.eax = R32(c.eax);
        W32(c.esp + 0xCu, c.eax);
    }
    c.edi = c.edi + 0x8u;
    W32(c.eax + 0xCu, c.ebx);
    c.eax = R32(c.edi);
    c.ebx = c.ebx + 1u;
    if (c.eax != 0) goto loc_00251160;
loc_002511AC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_InitAnimTrees (00251240): the anim trees set up and the anim scripts initialised
void G_InitAnimTrees(X86Context& c) {
    c.eax = R32(0x95F49Cu);
    Push(c, c.esi);
    CallAt(c, R32(c.eax + 0x868u), 0x0025124C);
    c.ecx = R32(0x95F524u);
    c.edx = R32(c.ecx + 0x4u);
    c.eax = R32(c.edx);
    W32(0x927098u, c.eax);
    CallAt(c, 0x0024A070, 0x00251261);
    CallAt(c, 0x0024ABB0, 0x00251266);
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    Push(c, 0x24A050u);
    CallAt(c, 0x002FE200, 0x00251275);
    Push(c, 0x83A894u);
    CallAt(c, 0x002F5790, 0x0025127F);
    c.esi = c.eax;
    c.esp = c.esp + 0xCu;
    if (c.esi == 0) {
        Push(c, 0x83A894u);
        Push(c, 0x83A8A4u);
        CallAt(c, 0x00248AF0, 0x00251297);
        c.esp = c.esp + 0x8u;
    }
    W32(0x987A90u, c.esi);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ShutdownGame (002513C0): the game shut down: entities, anim trees, vehicle defs and memory freed
void G_ShutdownGame(X86Context& c) {
    c.eax = R32(0x95F534u);
    Push(c, c.eax);
    CallAt(c, 0x002C3870, 0x002513CB);
    c.eax = R32(0x95F694u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002513DA);
        c.esp = c.esp + 0x4u;
        W32(0x95F694u, 0x0u);
        W16(0x986000u, uint16_t(0x0u));
    }
    c.eax = R32(0x95F690u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002513FF);
        c.esp = c.esp + 0x4u;
        W32(0x95F690u, 0x0u);
    }
    CallAt(c, 0x00249E70, 0x00251411);
    c.eax = R32(c.esp + 0x4u);
    if (c.eax != 0) goto loc_00251435;
    c.eax = 0x9881C8u;
    c.edi = c.edi;
loc_00251420:
    W32(c.eax, 0x0u);
    c.eax = c.eax + 0x1Cu;
    if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_00251420;
    return Jump(c, 0x0024FE10);
loc_00251435:
    return Ret(c);
}

// G_DObjAdvanceAnimsUntilDone (0025B4D0): the entity's anims advanced until done (in: EDI, ECX)
void G_DObjAdvanceAnimsUntilDone(X86Context& c) {
    Push(c, c.esi);
loc_0025B4D1:
    if (c.edi == 0) goto loc_0025B512;
    if ((R32(c.edi + 0x2A4u) & 0x10000u) != 0) goto loc_0025B512;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025B512;
    c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    Push(c, 0x1u);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.eax);
    c.esi = 0u;
    CallAt(c, 0x002D7F20, 0x0025B50B);
    c.esp = c.esp + 0xCu;
    if ((c.eax & 0xFF) != 0) goto loc_0025B4D1;
loc_0025B512:
    c.esi = Pop(c);
    return Ret(c);
}

// SelectInitialSpawnPoint (0025B6B0): the first spawn point that would not telefrag, else any (in: EAX)
void SelectInitialSpawnPoint(X86Context& c) {
    c.edx = R32(0x97D36Cu);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97A700u);
    c.ebx = c.eax;
    c.esi = 0u;
    c.edx = c.edx * 4 + 0x97D370u;
    c.eax = 0x97D370u;
loc_0025B6D4:
    if (c.eax == c.edx) goto loc_0025B709;
loc_0025B6D8:
    c.ecx = R32(c.eax);
    if (c.ecx == 0) goto loc_0025B6EC;
    c.ecx = R32(c.ecx + 0x260u);
    if (c.ecx == 0) goto loc_0025B6EC;
    if (c.ecx == c.edi) goto loc_0025B6F5;
loc_0025B6EC:
    c.eax = c.eax + 0x4u;
    if (c.eax != c.edx) goto loc_0025B6D8;
    goto loc_0025B709;
loc_0025B6F5:
    if (c.eax == c.edx) goto loc_0025B709;
    c.esi = R32(c.eax);
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2A0u)));
    c.eax = c.eax + 0x4u;
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_0025B6D4;
loc_0025B709:
    if (c.esi == 0) goto loc_0025B762;
    c.edi = c.esi + 0x140u;
    c.edx = c.edi;
    CallAt(c, 0x00253A10, 0x0025B71A);
    if ((c.eax & 0xFF) != 0) goto loc_0025B762;
    c.eax = R32(c.edi);
    W32(c.ebx, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.ebx + 0x4u, c.ecx);
    LoadSS(c, 0, R32(c.esi + 0x148u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEF8u);
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    c.edx = R32(c.esi + 0x150u);
    W32(c.ebp, c.edx);
    c.eax = R32(c.esi + 0x154u);
    W32(c.ebp + 0x4u, c.eax);
    c.ecx = R32(c.esi + 0x158u);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    W32(c.ebp + 0x8u, c.ecx);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_0025B762:
    Push(c, c.ebx);
    c.ebx = c.ebp;
    c.eax = 0x82EEC0u;
    CallAt(c, 0x00259000, 0x0025B76F);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Vehicle_UpdateWheelBones (0025B8A0): the vehicle's wheel bones turned (in: ECX)
void Vehicle_UpdateWheelBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    c.xmm[0] = X86Xmm{};
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = uint32_t(R16(c.ecx + 0x20u)); ub = 0x1u;
    Push(c, c.ebp);
    c.ebp = R32(c.eax + 0x248u);
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);
    Push(c, c.esi);
    c.esi = 0u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.ebx = c.ebx + c.ebx * 1 + 0x4u;
    if (int32_t(c.ebx) <= 0) goto loc_0025B93E;
    Push(c, c.edi);
    c.edi = c.ebp + 0x2DCu;
loc_0025B8E0:
    c.eax = R32(c.edi);
    if (int32_t(c.eax) <= 0) goto loc_0025B935;
    LoadSS(c, 1, R32(c.ebp + 0x270u));
    ua = c.esi; ub = R32(0x95F658u);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ebp + 0x1C4u));
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    if (ua == ub) goto loc_0025B918;
    if (c.esi == R32(0x8D9D58u)) goto loc_0025B918;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
loc_0025B918:
    c.ecx = R32(c.esp + 0x2Cu);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    c.eax = c.esp + 0x28u;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE420, 0x0025B92F);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025B935:
    c.esi = c.esi + 1u;
    c.edi = c.edi + 0x4u;
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0025B8E0;
    c.edi = Pop(c);
loc_0025B93E:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Door_UpdatePaths (0025DFC0): the paths through a door connected or cut by its state (in: EAX)
void Door_UpdatePaths(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x2A4u);
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) == 0) goto loc_0025DFE6;
    c.ecx = uint32_t(R8(c.eax + 0x298u));
    ua = c.ecx; ub = 0x7u;
    c.ecx = c.ecx - 0x7u;
    if (ua == ub) goto loc_0025DFE7;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0025DFF1;
loc_0025DFDA:
    Push(c, c.eax);
    c.eax = R32(0x95F4F4u);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x0025DFE6);
loc_0025DFE6:
    return Ret(c);
loc_0025DFE7:
    c.ecx = R32(c.eax + 0x3B4u);
    if (c.ecx != 0) goto loc_0025DFDA;
loc_0025DFF1:
    Push(c, c.esi);
    c.esi = R32(0x95F4F4u);
    CallAt(c, 0x002C5EF0, 0x0025DFFD);
    c.esi = Pop(c);
    return Ret(c);
}

// Door_StartRotate (00262040): a door starts rotating: trajectory, area portal, paths and link (in: EBX)
void Door_StartRotate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(c.ebx + 0x2F4u));
    W32(c.ebx + 0x32Cu, 0x15u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x154u);
    W32(c.ebx + 0x154u, c.xmm[0].u[0]);
    c.eax = R32(0x98540Cu);
    W8(c.ebx + 0x298u, uint8_t(0x8u));
    W32(c.ebx + 0x18u, c.eax);
    W32(c.ebx + 0x3Cu, c.eax);
    c.eax = R32(c.ebx + 0x150u);
    W32(c.ebx + 0x44u, c.eax);
    c.ecx = R32(c.ebx + 0x154u);
    W32(c.ebx + 0x48u, c.ecx);
    c.edx = R32(c.ebx + 0x158u);
    Push(c, c.edi);
    W32(c.ebx + 0x4Cu, c.edx);
    W32(c.ebx + 0x38u, 0x0u);
    c.eax = R32(0x98540Cu);
    c.ecx = c.ebx + 0x140u;
    c.edi = c.ebx + 0x14u;
    CallAt(c, 0x002D62C0, 0x002620AA);
    if ((uint32_t(R8(c.ebx + 0xD4u)) & 0x1u) != 0) {
        c.eax = R32(c.ebx + 0x134u);
        if (c.eax == 0) goto loc_002620C4;
    }
    c.edi = c.ebx;
    CallAt(c, 0x002D7FE0, 0x002620C4);
loc_002620C4:
    c.eax = R32(c.ebx + 0x2A4u);
    if ((((c.eax >> 8) & 0xFF) & 0x10u) == 0) goto loc_002620EA;
    c.eax = uint32_t(R8(c.ebx + 0x298u));
    ua = c.eax; ub = 0x7u;
    c.eax = c.eax - 0x7u;
    if (ua == ub) goto loc_00262115;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0026211F;
loc_002620DE:
    c.eax = R32(0x95F4F4u);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x002620EA);
loc_002620EA:
    c.eax = R32(c.ebx + 0x380u);
    if (c.eax != c.ebx) {
        if (c.eax != 0) goto loc_00262113;
    }
    c.edi = R32(c.ebx + 0x200u);
    if (c.edi == 0xFFFFFFFFu) goto loc_00262113;
    c.edx = R32(c.ebx + 0x1FCu);
    Push(c, 0x1u);
    CallAt(c, 0x002BAB30, 0x00262110);
    c.esp = c.esp + 0x4u;
loc_00262113:
    c.edi = Pop(c);
    return Ret(c);
loc_00262115:
    c.eax = R32(c.ebx + 0x3B4u);
    if (c.eax != 0) goto loc_002620DE;
loc_0026211F:
    Push(c, c.esi);
    c.esi = R32(0x95F4F4u);
    c.eax = c.ebx;
    CallAt(c, 0x002C5EF0, 0x0026212D);
    c.esi = Pop(c);
    goto loc_002620EA;
}

// Mover_ReverseTeam (00262B40): each mover of a team set to its reversed state (in: EDI, EBX)
void Mover_ReverseTeam(X86Context& c) {
    uint32_t ua = 0;
    ua = c.edi;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = c.edi;
    if (ua == 0) goto loc_00262B92;
    c.esp = c.esp;
loc_00262B50:
    LoadSS(c, 0, R32(c.esi + 0x2F4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);
    W32(c.esi + 0x2F4u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x2A4u);
    c.eax = 0x100u;
    if ((c.eax & c.ecx) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | c.eax);
    }
    c.eax = c.ebx;
    c.edx = c.ebp;
    c.ecx = c.esi;
    CallAt(c, 0x0025E000, 0x00262B88);
    c.esi = R32(c.esi + 0x37Cu);
    if (c.esi != 0) goto loc_00262B50;
loc_00262B92:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// MatchTeam (00262BA0): each mover of a team set to the leader's state (in: EDI)
void MatchTeam(X86Context& c) {
    uint32_t ua = 0;
    ua = c.edi;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.edi;
    if (ua == 0) goto loc_00262BDB;
loc_00262BB1:
    c.ecx = R32(c.edi + 0x2A4u);
    c.eax = 0x100u;
    if ((c.eax & c.ecx) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | c.eax);
    }
    c.eax = c.ebx;
    c.edx = c.ebp;
    c.ecx = c.esi;
    CallAt(c, 0x0025E000, 0x00262BD1);
    c.esi = R32(c.esi + 0x37Cu);
    if (c.esi != 0) goto loc_00262BB1;
loc_00262BDB:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_turret (00262D70): spawn of a turret: its info parsed by name
void SP_turret(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x98F128u)) & 0x1u) == 0) {
        c.eax = R32(0x98F128u);
        c.eax = c.eax | 0x1u;
        c.edx = 0x83B278u;
        W32(0x98F128u, c.eax);
        CallAt(c, 0x00292FE0, 0x00262D90);
        W32(0x98F124u, c.eax);
        goto loc_00262D9C;
    }
    c.eax = R32(0x98F124u);
loc_00262D9C:
    c.edx = R32(0x985420u);
    c.ecx = 0u;
    ua = c.edx;
    Push(c, c.esi);
    if (int32_t(ua) <= 0) goto loc_00262DBE;
    c.esp = c.esp;
loc_00262DB0:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00262DE1;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00262DB0;
loc_00262DBE:
    Push(c, 0x83B164u);
    Push(c, 0x1u);
    c.ecx = 0x82DFEBu;
    CallAt(c, 0x002938F0, 0x00262DCF);
    c.esi = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x8u;
    Push(c, c.ecx);
    CallAt(c, 0x0025E9B0, 0x00262DDC);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_00262DE1:
    c.ecx = R32(c.ecx * 8 + 0x985428u);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x0025E9B0, 0x00262DF2);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
}

// G_CallSpawnByClassname (00269CB0): an entity spawned by its class name: item, actor or spawn function
void G_CallSpawnByClassname(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x983E28u);
    c.esp = c.esp - 0x8u;
    if (c.eax == 0) {
        CallAt(c, 0x00251140, 0x00269CC1);
    }
    c.eax = R32(c.edi + 0x260u);
    Push(c, c.esi);
    W32(c.esp + 0x4u, c.eax);
    c.ecx = c.esp + 0x4u;
    c.eax = c.esp + 0x8u;
    c.esi = 0x983E1Cu;
    CallAt(c, 0x000289C0, 0x00269CDE);
    c.eax = R32(c.esp + 0x8u);
    if (c.eax != R32(0x983E24u)) {
        c.ecx = R32(c.eax + 0xCu);
        Push(c, c.edi);
        CallAt(c, R32(c.ecx * 8 + 0x9885E4u), 0x00269CF5);
        c.esp = c.esp + 0x4u;
        c.esi = c.edi;
        CallAt(c, 0x002FB310, 0x00269CFF);
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x25Cu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_00269D15;
    }
    c.eax = 0u;
loc_00269D15:
    Push(c, 0x6u);
    Push(c, 0x839DC8u);
    Push(c, c.eax);
    CallAt(c, 0x001EEAF0, 0x00269D22);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.eax = c.edi;
        CallAt(c, 0x002106F0, 0x00269D30);
        c.esi = c.edi;
        CallAt(c, 0x002FB310, 0x00269D37);
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = R32(0x96BD48u);
    ua = c.eax;
    c.esi = 0x96BD44u;
    if (ua == 0) goto loc_00269D71;
    c.eax = R32(c.edi + 0x260u);
loc_00269D50:
    if (R32(c.esi) != c.eax) {
        c.ecx = R32(c.esi + 0x38u);
        c.esi = c.esi + 0x34u;
        if (c.ecx != 0) goto loc_00269D50;
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = c.edi;
    CallAt(c, 0x0025F7C0, 0x00269D6A);
    c.esi = c.edi;
    CallAt(c, 0x002FB310, 0x00269D71);
loc_00269D71:
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// SP_script_vehicle (00269D80): spawn of script_vehicle: its def, physics state, origin and angles
void SP_script_vehicle(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x98F208u)) & 0x1u) == 0) {
        c.eax = R32(0x98F208u);
        c.eax = c.eax | 0x1u;
        c.edx = 0x839F30u;
        W32(0x98F208u, c.eax);
        CallAt(c, 0x00292FE0, 0x00269DA0);
        W32(0x98F204u, c.eax);
        goto loc_00269DAC;
    }
    c.eax = R32(0x98F204u);
loc_00269DAC:
    c.edx = R32(0x985420u);
    Push(c, c.esi);
    c.ecx = 0u;
    ua = c.edx;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_00269DCE;
    c.ebx = c.ebx;
loc_00269DC0:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00269E27;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00269DC0;
loc_00269DCE:
    c.ecx = 0u;
loc_00269DD0:
    c.esi = R32(c.esp + 0xCu);
    Push(c, 0x1u);
    Push(c, c.ecx);
    c.eax = c.esi;
    CallAt(c, 0x00260330, 0x00269DDE);
    c.eax = R32(c.esi + 0x248u);
    c.edi = c.eax + 0xC0u;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
    c.ecx = R32(c.eax * 4 + 0x950A28u);
    c.esp = c.esp + 0x8u;
    if (uint32_t(R16(c.ecx + 0x20u)) != 0x2u) goto loc_00269E24;
    c.ecx = c.esi;
    CallAt(c, 0x0024BEC0, 0x00269E09);
    if ((R32(c.esi + 0x2A4u) & 0x400000u) != 0) goto loc_00269E24;
    c.edx = c.edi + 0x20u;
    Push(c, c.edx);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00255220, 0x00269E21);
    c.esp = c.esp + 0x8u;
loc_00269E24:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_00269E27:
    c.ecx = R32(c.ecx * 8 + 0x985428u);
    goto loc_00269DD0;
}

// Touch_DoorTrigger (00271210): a door trigger touched: the door team used
void Touch_DoorTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.ecx = R32(c.edx + 0x2B0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00271243;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_00271243;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax != 0) goto loc_00271266;
loc_00271243:
    W32(c.edx + 0x338u, 0x0u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x64u;
    W32(c.edx + 0x328u, c.eax);
    W32(c.edx + 0x32Cu, 0xCu);
loc_00271265:
    return Ret(c);
loc_00271266:
    c.ecx = R32(c.eax + 0x3B4u);
    if (c.ecx != 0) goto loc_00271265;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x298u)));
    if ((c.ecx & 0xFF) == 0) goto loc_00271284;
    if ((c.ecx & 0xFF) == 0x7u) goto loc_00271284;
    if ((c.ecx & 0xFF) != 0xAu) goto loc_00271265;
loc_00271284:
    c.ecx = R32(c.esp + 0x8u);
    W32(c.esp + 0xCu, c.ecx);
    W32(c.esp + 0x8u, c.edx);
    W32(c.esp + 0x4u, c.eax);
    return Jump(c, 0x00270990);
}

// MemContext_FreeSlot (0028BB50): (ECX context, stack slot): the slot unlinked from the context's list, its count
// lowered and its object freed through the vtable (ret 4) (in: ECX, EBX)
void MemContext_FreeSlot(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.esi = c.ecx;
    c.eax = R32(c.esi + c.edi * 4 + 0x4u);
    if (c.eax == 0) goto loc_0028BBBD;
    c.eax = R32(c.esi + 0x1CCu);
    if (c.eax == c.edi) goto loc_0028BB82;
    c.ebx = c.ebx;
loc_0028BB70:
    c.ecx = c.eax;
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    if (c.eax != c.edi) goto loc_0028BB70;
    if (c.ecx != 0xFFFFFFFFu) goto loc_0028BB91;
loc_0028BB82:
    c.ecx = R32(c.esi + c.eax * 4 + 0x4u);
    c.edx = R32(c.ecx + 0x3Cu);
    W32(c.esi + 0x1CCu, c.edx);
    goto loc_0028BB9F;
loc_0028BB91:
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x3Cu);
    W32(c.ecx + 0x3Cu, c.edx);
loc_0028BB9F:
    W32(c.esi + 0x1D0u, R32(c.esi + 0x1D0u) - 1u);
    c.eax = R32(c.esi + c.edi * 4 + 0x4u);
    if (c.eax == 0) goto loc_0028BBBD;
    c.edx = R32(c.esi);
    Push(c, c.eax);
    c.ecx = c.esi;
    CallAt(c, R32(c.edx + 0x8u), 0x0028BBB5);
    W32(c.esi + c.edi * 4 + 0x4u, 0x0u);
loc_0028BBBD:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// MemContext_FindOwner (0028C380): (stack context, EBX owner): the first object of the context's list owned by EBX,
// else 0 (ret 4) (in: EBX)
void MemContext_FindOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);
    c.edx = R32(c.eax + 0x1CCu);
    ua = c.edx; ub = 0xFFFFFFFFu;
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == ub) goto loc_0028C3C9;
loc_0028C392:
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.ecx + c.edx * 4 + 0x4u);
    c.esi = R32(c.edx + 0x10u);
    c.ecx = 0u;
    if (int32_t(c.esi) == 0) goto loc_0028C3C1;
    c.edi = c.esi;
loc_0028C3A5:
    ua = c.ecx; ub = c.edi;
    c.eax = c.ecx;
    if (ua >= ub) {
        c.eax = 0u;
    }
    c.ebp = R32(c.edx + 0x14u);
    c.eax = R32(c.ebp + c.eax * 4);
    c.ebp = R32(c.eax + 0x24u);
    if (R32(c.ebp + 0x28u) == c.ebx) goto loc_0028C3CB;
    c.ecx = c.ecx + 1u;
    if (c.ecx < c.esi) goto loc_0028C3A5;
loc_0028C3C1:
    c.edx = R32(c.edx + 0x3Cu);
    if (c.edx != 0xFFFFFFFFu) goto loc_0028C392;
loc_0028C3C9:
    c.eax = 0u;
loc_0028C3CB:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Str_StripLineComments (002A99A0): (ECX text): "//" comments taken out of the text up to each line end (in: ECX,
// EDX, EAX, EBX)
void Str_StripLineComments(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.ecx;
    c.esi = c.ecx;
    if (ua == 0) goto loc_002A9A23;
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    if ((c.edx & 0xFF) == 0) goto loc_002A9A23;
    SetLow8(c.eax, 0x2Fu);
    Push(c, c.ebx);
loc_002A99B3:
    if ((c.edx & 0xFF) == 0xDu) goto loc_002A9A17;
    if ((c.edx & 0xFF) == 0xAu) goto loc_002A9A17;
    if ((c.edx & 0xFF) != (c.eax & 0xFF)) goto loc_002A9A17;
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));
    if ((c.ebx & 0xFF) != (c.eax & 0xFF)) goto loc_002A99DF;
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    if ((c.edx & 0xFF) == 0) goto loc_002A9A1C;
    c.edi = c.edi;
loc_002A99D0:
    if ((c.edx & 0xFF) == 0xAu) goto loc_002A9A1C;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002A99D0;
    goto loc_002A9A1C;
loc_002A99DF:
    if ((c.ebx & 0xFF) != 0x2Au) goto loc_002A9A17;
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    if ((c.edx & 0xFF) == 0) goto loc_002A9A1C;
    c.ebx = c.ebx;
loc_002A99F0:
    if ((c.edx & 0xFF) == 0x2Au) {
        if (uint32_t(R8(c.ecx + 0x1u)) == (c.eax & 0xFF)) goto loc_002A9A0D;
    }
    if ((c.edx & 0xFF) == 0xAu) {
        W8(c.esi, uint8_t((c.edx & 0xFF)));
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
    }
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002A99F0;
    goto loc_002A9A1C;
loc_002A9A0D:
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002A9A1C;
    c.ecx = c.ecx + 0x2u;
    goto loc_002A9A1C;
loc_002A9A17:
    W8(c.esi, uint8_t((c.edx & 0xFF)));
    c.esi = c.esi + 1u;
    c.edi = c.edi + 1u;
    c.ecx = c.ecx + 1u;
loc_002A9A1C:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    if ((c.edx & 0xFF) != 0) goto loc_002A99B3;
    c.ebx = Pop(c);
loc_002A9A23:
    c.eax = c.edi;
    c.edi = Pop(c);
    W8(c.esi, uint8_t(0x0u));
    c.esi = Pop(c);
    return Ret(c);
}

// PathNodeTree_Link_r (002A9DB0): a path node linked into the node tree, down its branches (in: ECX)
void PathNodeTree_Link_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x14u);
    c.esi = R32(c.edi);
    c.eax = c.esi + 0x10u;
    W32(c.edi, c.eax);
    ua = R32(c.esi); ub = 0x0u;
    c.ebx = c.ecx;
    if (int32_t(ua) >= int32_t(ub)) {
        Push(c, c.ebp);
        c.ebp = R32(c.esp + 0x14u);
        Push(c, c.edi);
        Push(c, c.ebp);
        CallAt(c, 0x002A9DB0, 0x002A9DD1);
        Push(c, c.edi);
        Push(c, c.ebp);
        c.ecx = c.ebx;
        W32(c.esi + 0x8u, c.eax);
        CallAt(c, 0x002A9DB0, 0x002A9DDD);
        c.ebp = Pop(c);
        W32(c.esi + 0xCu, c.eax);
        c.edi = Pop(c);
        c.eax = c.esi;
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    c.ecx = R32(c.esi + 0x8u);
    c.edx = R32(c.esp + 0x10u);
    c.eax = c.edx + c.ecx * 4;
    W32(c.esi + 0x8u, c.eax);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Winding_PointPlaneSides (002AB0B0): (EAX planes, EBX point): the point's side against each plane counted (front,
// back, on) (in: EAX, EBX)
void Winding_PointPlaneSides(X86Context& c) {
    c.edx = R32(c.eax);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.esi = 0u;
    c.ecx = 0u;
    if (int32_t(c.edx) <= 0) goto loc_002AB13C;
    LoadSS(c, 2, R32(0x83EBFCu));
    LoadSS(c, 3, R32(0x83EBF8u));
    c.eax = c.eax + 0x8u;
loc_002AB0D1:
    LoadSS(c, 0, R32(c.eax - 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx);
    LoadSS(c, 4, R32(c.eax + 0x4u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {
        if (c.edi != 0) goto loc_002AB12B;
        c.esi = 0x1u;
        goto loc_002AB117;
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002AB117;
    if (c.esi != 0) goto loc_002AB12B;
    c.edi = 0x1u;
loc_002AB117:
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0xCu;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002AB0D1;
    if (c.esi == 0) goto loc_002AB133;
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AB12B:
    c.edi = Pop(c);
    c.eax = 0xFFFFFFFEu;
    c.esi = Pop(c);
    return Ret(c);
loc_002AB133:
    if (c.edi == 0) goto loc_002AB13C;
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AB13C:
    c.edi = Pop(c);
    c.eax = 0x2u;
    c.esi = Pop(c);
    return Ret(c);
}

// Rumble_InitState (002AE840): (ECX state): its defaults set, the rumble table's scale filled and five channels
// cleared (in: ECX)
void Rumble_InitState(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED58u));
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    W32(c.ecx + 0x8u, 0x1u);
    if (uint32_t(R16(0x8D5138u)) == 0xFFFFu) goto loc_002AE88E;
    LoadSS(c, 0, R32(0x83ED54u));
    c.eax = 0x8D5138u;
    goto loc_002AE880;
loc_002AE880:
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
    c.eax = c.eax + 0x20u;
    if (uint32_t(R16(c.eax)) != 0xFFFFu) goto loc_002AE880;
loc_002AE88E:
    c.eax = 0u;
    W32(c.ecx + 0x48u, c.eax);
    W32(c.ecx + 0x88u, c.eax);
    W32(c.ecx + 0xC8u, c.eax);
    W32(c.ecx + 0x108u, c.eax);
    W32(c.ecx + 0x148u, c.eax);
    return Ret(c);
}

// Ent_HasBlockingPart (002AFC00): (ESI entity): whether any of its parts is set, when the level asks for it (in: ESI,
// EDX)
void Ent_HasBlockingPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x194u);
    if (c.eax == 0) goto loc_002AFC7D;
    c.ecx = R32(0x95F4E0u);
    ua = uint32_t(R8(c.ecx)); ub = 0x0u;
    Push(c, c.edi);
    if (ua == ub) goto loc_002AFC57;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x390u)));
    if ((c.edx & 0xFF) == 0) goto loc_002AFC57;
    c.edx = R32(c.eax);
    c.ecx = 0u;
    if (int32_t(c.edx) == 0) goto loc_002AFC7C;
loc_002AFC28:
    ua = c.ecx; ub = R32(c.eax);
    c.edx = c.ecx;
    if (ua >= ub) {
        c.edx = 0u;
    }
    c.edi = R32(c.eax + 0x4u);
    if (uint32_t(R8(c.edx + c.edi * 1)) == 0x1u) {
        ua = c.ecx; ub = R32(c.eax);
        c.edx = c.ecx;
        if (ua >= ub) {
            c.edx = 0u;
        }
        c.eax = R32(c.eax + 0x4u);
        W8(c.edx + c.eax * 1, uint8_t(0x0u));
    }
    c.eax = R32(c.esi + 0x194u);
    c.edx = R32(c.eax);
    c.ecx = c.ecx + 1u;
    if (c.ecx < c.edx) goto loc_002AFC28;
    c.edi = Pop(c);
    return Ret(c);
loc_002AFC57:
    c.edx = R32(c.eax);
    c.ecx = 0u;
    if (int32_t(c.edx) == 0) goto loc_002AFC7C;
loc_002AFC60:
    ua = c.ecx; ub = R32(c.eax);
    c.edx = c.ecx;
    if (ua >= ub) {
        c.edx = 0u;
    }
    c.eax = R32(c.eax + 0x4u);
    W8(c.edx + c.eax * 1, uint8_t(0x0u));
    c.eax = R32(c.esi + 0x194u);
    c.edx = R32(c.eax);
    c.ecx = c.ecx + 1u;
    if (c.ecx < c.edx) goto loc_002AFC60;
loc_002AFC7C:
    c.edi = Pop(c);
loc_002AFC7D:
    return Ret(c);
}

// PathNode_ReleaseClaimsBy (002B0600): every path node claim held by a sentient released (in: EBX)
void PathNode_ReleaseClaimsBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    c.eax = R32(c.ebp + 0x194u);
    if (c.eax == 0) goto loc_002B0662;
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002B0661;
    c.edx = c.ebp + 0x8u;
    Push(c, c.esi);
    c.ecx = c.ecx;
loc_002B0620:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_002B064F;
    c.eax = R32(c.eax + 0x4u);
    if (int32_t(c.eax) <= 0) goto loc_002B064F;
    c.ecx = 0u;
    c.esi = c.eax;
loc_002B0631:
    c.eax = R32(c.edx);
    c.eax = R32(c.eax + 0x10u);
    ua = R32(c.eax + c.ecx * 1 + 0x4u); ub = c.ebx;
    c.eax = c.eax + c.ecx * 1 + 0x4u;
    if (ua == ub) {
        W32(c.eax, 0x0u);
    }
    c.ecx = c.ecx + 0x80u;
    c.esi = c.esi - 1u;
    if (c.esi != 0) goto loc_002B0631;
loc_002B064F:
    c.ecx = R32(c.ebp + 0x194u);
    c.eax = R32(c.ecx + 0xCu);
    c.edi = c.edi + 1u;
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002B0620;
    c.esi = Pop(c);
loc_002B0661:
    c.edi = Pop(c);
loc_002B0662:
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_First (002B0760): the first path node of a type (in: ECX)
void PathNode_First(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    c.eax = R32(c.ebx + 0x194u);
    c.edx = R32(c.eax + 0xCu);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.edx;
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) <= 0) goto loc_002B07BD;
    c.ebx = c.ebx + 0x8u;
loc_002B0780:
    c.ecx = R32(c.ebx);
    if (c.ecx == 0) goto loc_002B07B5;
    c.esi = R32(c.ecx + 0x4u);
    c.eax = 0u;
    if (int32_t(c.esi) <= 0) goto loc_002B07B5;
    c.edx = R32(c.ecx + 0x10u);
    c.edx = c.edx + 0x28u;
loc_002B0795:
    c.ecx = R32(c.edx);
    c.ebp = 0x1u;
    c.ebp = c.ebp << (c.ecx & 31);
    c.ecx = R32(c.esp + 0x1Cu);
    if ((c.ecx & c.ebp) != 0) goto loc_002B07C7;
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B0795;
    c.edx = R32(c.esp + 0x10u);
loc_002B07B5:
    c.edi = c.edi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002B0780;
loc_002B07BD:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
loc_002B07C7:
    c.edx = R32(c.esp + 0x18u);
    c.ecx = R32(c.edx + c.edi * 4 + 0x8u);
    c.edx = R32(c.ecx + 0x10u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax << 7u;
    c.ebp = Pop(c);
    c.eax = c.eax + c.edx;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
}

// PathNode_FindSortedIndex (002B07E0): a path node's index in the sorted list (in: ECX, EBX)
void PathNode_FindSortedIndex(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.ecx + 0x194u);
    c.edx = R32(c.ecx + 0x8u);
    c.eax = 0u;
    ua = c.edx;
    Push(c, c.esi);
    if (int32_t(ua) <= 0) goto loc_002B080D;
    c.esi = R32(c.esp + 0x8u);
    SetLow16(c.esi, uint32_t(R16(c.esi)));
    c.ecx = R32(c.ecx + 0x14u);
    c.ebx = c.ebx;
loc_002B0800:
    if ((c.esi & 0xFFFF) == uint32_t(R16(c.ecx))) goto loc_002B0810;
    c.eax = c.eax + 1u;
    c.ecx = c.ecx + 0x2u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002B0800;
loc_002B080D:
    c.eax = c.eax | 0xFFFFFFFFu;
loc_002B0810:
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_ResetAllRuntimeState (002B0B90): every path node's runtime state reset (in: ECX)
void PathNode_ResetAllRuntimeState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.eax + 0x194u);
    c.edx = R32(c.ecx + 0xCu);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.edx; ub = c.edi;
    W32(c.esp + 0x4u, c.edi);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B0BFF;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = c.eax + 0x8u;
    c.ebx = 0xFFFFFFFEu;
loc_002B0BB4:
    c.ecx = R32(c.ebp);
    if (c.ecx == c.edi) goto loc_002B0BE3;
    c.esi = R32(c.ecx + 0x4u);
    c.edx = 0u;
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_002B0BE3;
    c.esi = 0u;
loc_002B0BC6:
    c.eax = R32(c.ecx + 0x10u);
    c.eax = c.eax + c.esi;
    W32(c.eax + 0x8u, c.edi);
    W32(c.eax + 0x68u, c.ebx);
    c.eax = R32(c.ecx + 0x4u);
    c.edx = c.edx + 1u;
    c.esi = c.esi + 0x80u;
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002B0BC6;
    c.eax = R32(c.esp + 0x18u);
loc_002B0BE3:
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.eax + 0x194u);
    c.esi = R32(c.edx + 0xCu);
    c.ecx = c.ecx + 1u;
    c.ebp = c.ebp + 0x4u;
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x10u, c.ecx);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B0BB4;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_002B0BFF:
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// PathNodeBlock_ResetLinkState (002B0DD0): a block of path nodes' link state reset (in: EAX, ESI)
void PathNodeBlock_ResetLinkState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x194u);
    Push(c, c.ebx);
    c.ebx = 0u;
    if (c.ecx == c.ebx) goto loc_002B0E73;
    c.ecx = R32(c.esp + 0x8u);
    c.ecx = R32(c.eax + c.ecx * 4 + 0x8u);
    ua = R32(c.ecx + 0x4u); ub = c.ebx;
    W32(c.esp + 0x8u, c.ebx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B0E73;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.edx = 0u;
    Push(c, c.edi);
    goto loc_002B0E00;
loc_002B0E00:
    c.eax = R32(c.ecx + 0x10u);
    SetLow16(c.esi, uint32_t(R16(c.eax + c.edx * 1 + 0x62u)));
    c.eax = c.eax + c.edx;
    W16(c.eax + 0x24u, uint16_t((c.esi & 0xFFFF)));
    c.eax = R32(c.ecx + 0x10u);
    c.esi = c.edx + c.eax * 1;
    c.edi = 0u;
    if (int16_t(uint32_t(R16(c.esi + 0x62u))) <= int16_t((c.ebx & 0xFFFF))) goto loc_002B0E5A;
    c.eax = 0u;
    c.edi = c.edi;
loc_002B0E20:
    c.esi = R32(c.esi + 0x64u);
    W8(c.esi + c.eax * 1 + 0x4u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.esi = R32(c.edx + c.esi * 1 + 0x64u);
    W8(c.esi + c.eax * 1 + 0x5u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.esi = R32(c.edx + c.esi * 1 + 0x64u);
    W8(c.esi + c.eax * 1 + 0x6u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.esi = R32(c.edx + c.esi * 1 + 0x64u);
    W8(c.esi + c.eax * 1 + 0x7u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + c.edx * 1 + 0x62u)))));
    c.esi = c.esi + c.edx;
    c.edi = c.edi + 1u;
    c.eax = c.eax + 0xCu;
    if (int32_t(c.edi) < int32_t(c.ebp)) goto loc_002B0E20;
loc_002B0E5A:
    c.eax = R32(c.esp + 0x14u);
    c.esi = R32(c.ecx + 0x4u);
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B0E00;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
loc_002B0E73:
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_ListInCylinder (002B1060): the path nodes in a cylinder listed from the tree (in: EDI, ECX)
void PathNode_ListInCylinder(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x194u);
    if (c.eax == 0) goto loc_002B1137;
    c.edx = R32(c.eax + 0x4u);
    if (c.edx == 0) goto loc_002B1137;
    LoadSS(c, 0, R32(c.ecx));
    c.edx = R32(c.esp + 0xCu);
    W32(0x929B24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(0x929B28u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.ecx = R32(c.esp + 0x14u);
    W32(0x929B2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(0x929B3Cu, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(0x929B30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(0x929B34u, c.xmm[1].u[0]);
    W32(0x929B44u, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.xmm[1] = c.xmm[0];
    c.esi = 0u;
    ua = c.ecx;
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(0x929B38u, c.xmm[1].u[0]);
    W32(0x929B40u, c.edx);
    W32(0x929B48u, 0x0u);
    if (int32_t(ua) <= 0) goto loc_002B112E;
    Push(c, c.ebx);
    c.ebx = c.edi + 0x8u;
loc_002B1107:
    c.eax = R32(c.ebx);
    if (c.eax == 0) goto loc_002B111C;
    c.eax = R32(c.eax + 0x18u);
    if (c.eax == 0) goto loc_002B111C;
    Push(c, c.eax);
    c.ecx = c.edi;
    CallAt(c, 0x002A9E00, 0x002B111C);
loc_002B111C:
    c.edx = R32(c.edi + 0x194u);
    c.eax = R32(c.edx + 0xCu);
    c.esi = c.esi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002B1107;
    c.ebx = Pop(c);
loc_002B112E:
    c.eax = R32(0x929B48u);
    c.esi = Pop(c);
    return Ret(c, 0x14);
loc_002B1137:
    c.eax = 0u;
    return Ret(c, 0x14);
}

// PathNode_IsSentientClaimed (002B12A0): whether a sentient of the teams has claimed a node
void PathNode_IsSentientClaimed(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0x4u;
    CallAt(c, 0x001FA570, 0x002B12AC);
    if (c.eax == 0) goto loc_002B12CB;
    c.ecx = R32(c.esp + 0xCu);
    SetLow16(c.esi, uint32_t(R16(c.ecx)));
loc_002B12B7:
    if ((c.esi & 0xFFFF) == uint32_t(R16(c.eax + 0x50u))) goto loc_002B12D0;
    c.edi = 0x4u;
    CallAt(c, 0x001FA510, 0x002B12C7);
    if (c.eax != 0) goto loc_002B12B7;
loc_002B12CB:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_002B12D0:
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}

// Cmd_ExecuteRegisteredCommand (002B1EB0): a registered command found by name and run (in: EAX)
void Cmd_ExecuteRegisteredCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);
    W32(0x927F50u, c.eax);
    CallAt(c, 0x002AA8B0, 0x002B1EBC);
    c.eax = R32(0x934248u);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_002B1F2D;
    c.eax = R32(0x9284E4u);
    ua = c.eax;
    Push(c, c.edi);
    c.edi = 0x9284E4u;
    if (ua == 0) goto loc_002B1F2C;
    c.ecx = R32(0x92DF90u);
    Push(c, c.esi);
    c.edi = c.edi;
loc_002B1EE0:
    ua = c.ecx;
    c.esi = R32(c.edi);
    c.eax = R32(c.esi + 0x4u);
    if (ua == 0) goto loc_002B1F06;
    if (c.eax == 0) goto loc_002B1F06;
    Push(c, 0x1869Fu);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x000441C0, 0x002B1EF9);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B1F10;
    c.ecx = R32(0x92DF90u);
loc_002B1F06:
    ua = R32(c.esi); ub = 0x0u;
    c.edi = c.esi;
    if (ua != ub) goto loc_002B1EE0;
    c.esi = Pop(c);
    c.edi = Pop(c);
    return Ret(c);
loc_002B1F10:
    c.eax = R32(c.esi);
    W32(c.edi, c.eax);
    c.ecx = R32(0x9284E4u);
    W32(c.esi, c.ecx);
    W32(0x9284E4u, c.esi);
    c.esi = R32(c.esi + 0x8u);
    if (c.esi != 0) {
        CallAt(c, c.esi, 0x002B1F2B);
    }
    c.esi = Pop(c);
loc_002B1F2C:
    c.edi = Pop(c);
loc_002B1F2D:
    return Ret(c);
}

// Persistent_SetValue (002B49A0): a persistent value set, added or erased (in: ECX, EDX, EBX)
void Persistent_SetValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x14u);
    c.eax = R32(c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.ecx = R32(c.edi + 0x568u);
    c.edi = c.edi + 0x560u;
    W32(c.esp + 0x10u, c.eax);
    c.eax = R32(c.edi);
    c.ecx = c.ecx + c.ecx * 2;
    c.esi = c.eax;
    c.ecx = c.esi + c.ecx * 4;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.edx);
    W32(c.esp + 0x14u, c.ebx);
    if (ua == ub) goto loc_002B49F2;
loc_002B49D5:
    if (R32(c.eax) != c.edx) {
        c.eax = c.eax + 0xCu;
        if (c.eax != c.ecx) goto loc_002B49D5;
        goto loc_002B49F2;
    }
    c.ecx = R32(c.eax + 0x8u);
    c.edx = c.ecx + c.ecx * 2;
    c.ecx = c.eax + c.edx * 4;
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x0001EFD0, 0x002B49F2);
loc_002B49F2:
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    CallAt(c, 0x0001EF30, 0x002B49FC);
    c.esi = 0x1u;
    if (c.ebx <= c.esi) goto loc_002B4A27;
    c.eax = 0u;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x14u, c.eax);
loc_002B4A10:
    c.eax = R32(c.ebp + c.esi * 4);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    W32(c.esp + 0x14u, c.eax);
    CallAt(c, 0x0001EF30, 0x002B4A22);
    c.esi = c.esi + 1u;
    if (c.esi < c.ebx) goto loc_002B4A10;
loc_002B4A27:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0x4);
}

// BG_FindItem (002B6A70): an item found by name (in: ECX, ESI)
void BG_FindItem(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.ebp = 0x1u;
    c.edi = 0x96BD48u;
    c.ecx = c.ecx;
loc_002B6A80:
    if (int32_t(c.ebp) <= int32_t(R32(0x95F4D4u))) {
        ua = c.esi;
        c.eax = R32(0x95F4D8u);
        c.ecx = R32(c.eax + c.ebp * 4);
        c.eax = R32(c.ecx + 0x8u);
        if (ua == 0) goto loc_002B6AFA;
        if (c.eax == 0) goto loc_002B6AFA;
        Push(c, 0x1869Fu);
        Push(c, c.eax);
        Push(c, c.esi);
        CallAt(c, 0x000441C0, 0x002B6AA7);
        c.esp = c.esp + 0xCu;
        if (c.eax != 0) goto loc_002B6AFA;
        c.eax = c.ebp;
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x34u));
        c.edi = Pop(c);
        c.ebp = Pop(c);
        c.eax = c.eax + 0x96BD10u;
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x18u);
    ua = c.eax;
    c.ebx = c.edi - 0x4u;
    if (ua == 0) goto loc_002B6ADD;
    if (c.esi == 0) goto loc_002B6ADD;
    Push(c, 0x1869Fu);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B6AD6);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B6B10;
loc_002B6ADD:
    c.eax = R32(c.edi);
    if (c.eax == 0) goto loc_002B6AFA;
    if (c.esi == 0) goto loc_002B6AFA;
    Push(c, 0x1869Fu);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B6AF3);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B6B10;
loc_002B6AFA:
    c.edi = c.edi + 0x34u;
    c.ebp = c.ebp + 1u;
    if (int32_t(c.edi) < int32_t(0x96D8B4u)) goto loc_002B6A80;
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002B6B10:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_EntUnlink (002B7900): an entity unlinked from the one it is linked to and its link freed (in: EAX)
void G_EntUnlink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x3CCu);
    c.edx = 0u;
    if (c.esi == c.edx) goto loc_002B7A26;
    c.ecx = R32(c.eax + 0x140u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x20u, c.ecx);
    c.ecx = R32(c.eax + 0x144u);
    W32(c.eax + 0x24u, c.ecx);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.eax + 0x28u, c.ecx);
    W32(c.eax + 0x14u, c.edx);
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x1Cu, c.edx);
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x140u);
    W32(c.eax + 0x140u, c.ecx);
    c.ecx = R32(c.eax + 0x144u);
    W32(c.eax + 0x144u, c.ecx);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.eax + 0x148u, c.ecx);
    c.ecx = R32(c.eax + 0x150u);
    W32(c.eax + 0x44u, c.ecx);
    c.ecx = R32(c.eax + 0x154u);
    W32(c.eax + 0x48u, c.ecx);
    c.ecx = R32(c.eax + 0x158u);
    W32(c.eax + 0x4Cu, c.ecx);
    W32(c.eax + 0x38u, c.edx);
    W32(c.eax + 0x3Cu, c.edx);
    W32(c.eax + 0x40u, c.edx);
    W32(c.eax + 0x58u, c.xmm[0].u[0]);
    W32(c.eax + 0x54u, c.xmm[0].u[0]);
    W32(c.eax + 0x50u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x150u);
    W32(c.eax + 0x150u, c.ecx);
    c.ecx = R32(c.eax + 0x154u);
    W32(c.eax + 0x154u, c.ecx);
    c.ecx = R32(c.eax + 0x158u);
    Push(c, c.ebx);
    W32(c.eax + 0x158u, c.ecx);
    c.ebx = R32(c.esi);
    c.ecx = R32(c.ebx + 0x3D0u);
    ua = c.ecx; ub = c.eax;
    Push(c, c.edi);
    if (ua == ub) goto loc_002B79F1;
loc_002B79D0:
    c.edi = c.ecx;
    c.ecx = R32(c.ecx + 0x3CCu);
    c.ecx = R32(c.ecx + 0x4u);
    if (c.ecx != c.eax) goto loc_002B79D0;
    if (c.edi == c.edx) goto loc_002B79F1;
    c.ecx = R32(c.edi + 0x3CCu);
    c.edi = R32(c.esi + 0x4u);
    W32(c.ecx + 0x4u, c.edi);
    goto loc_002B79FA;
loc_002B79F1:
    c.ecx = R32(c.esi + 0x4u);
    W32(c.ebx + 0x3D0u, c.ecx);
loc_002B79FA:
    if (R32(c.eax + 0x23Cu) == c.edx) goto loc_002B7A12;
    c.ebx = R32(c.ebx + 0x248u);
    if (c.ebx == c.edx) goto loc_002B7A12;
    W8(c.ebx + 0x238u, uint8_t((c.edx & 0xFF)));
loc_002B7A12:
    c.ecx = R32(0x95F598u);
    Push(c, c.esi);
    W32(c.eax + 0x3CCu, c.edx);
    CallAt(c, 0x00044910, 0x002B7A24);
    c.edi = Pop(c);
    c.ebx = Pop(c);
loc_002B7A26:
    c.esi = Pop(c);
    return Ret(c);
}

// SV_ClearServer (002B82D0): the server's state cleared: client frames and script strings released
void SV_ClearServer(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(0x927E8Cu);
    if (c.esi != 0) {
        CallAt(c, 0x002AF4F0, 0x002B82E7);
    }
    c.esi = 0x964CE0u;
    c.esp = c.esp;
loc_002B82F0:
    c.ecx = R32(c.esi);
    if (c.ecx != 0) {
        CallAt(c, 0x0011D5B0, 0x002B82FB);
        W32(c.esi, 0x0u);
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x965CE0u)) goto loc_002B82F0;
    Push(c, 0x406u);
    Push(c, 0x0u);
    Push(c, 0x964CD0u);
    W32(c.ebp - 0x8u, 0x1018u);
    W32(c.ebp - 0x4u, 0x0u);
    CallAt(c, 0x00293BE0, 0x002B832B);
    c.esp = c.esp + 0xCu;
    c.ecx = R32(c.ebp - 0x8u);
    c.eax = c.ecx;
    c.ecx = c.ecx & 0x3u;
    if (c.ecx == 0) goto loc_002B835E;
    c.eax = c.eax & 0xFFFFFFFCu;
    c.ebx = 0x964CD0u;
    c.ebx = c.ebx + c.eax;
    c.eax = R32(c.ebp - 0x4u);
    if (int32_t(c.ecx) >= int32_t(0x2u)) {
        W16(c.ebx, uint16_t((c.eax & 0xFFFF)));
        if (c.ecx == 0x2u) goto loc_002B835E;
        W8(c.ebx + 0x2u, uint8_t((c.eax & 0xFF)));
        goto loc_002B835E;
    }
    if (c.ecx == 0x0u) goto loc_002B835E;
    W8(c.ebx, uint8_t((c.eax & 0xFF)));
loc_002B835E:
    c.esi = Pop(c);
    W32(0x92F548u, 0x0u);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Loc_PopSemicolonToken (002B86B0): the text up to the next semicolon taken off a string (in: ECX, ESI)
void Loc_PopSemicolonToken(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(c.esi + 0x18u);
    ua = c.ebx; ub = 0x10u;
    c.edx = c.esi + 0x4u;
    if (ua >= ub) {
        c.eax = R32(c.edx);
        goto loc_002B86C3;
    }
    c.eax = c.edx;
loc_002B86C3:
    Push(c, c.edi);
    c.edi = c.eax + 0x1u;
loc_002B86C7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002B86C7;
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;
    W32(c.esp + 0x8u, c.eax);
    c.edi = Pop(c);
    if (ua == ub) {
        c.eax = 0u;
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    if (c.ebx >= 0x10u) {
        c.edx = R32(c.edx);
    }
    Push(c, 0x7Fu);
    Push(c, c.edx);
    Push(c, 0x98BB78u);
    CallAt(c, 0x001EED80, 0x002B86F0);
    Push(c, 0x3Bu);
    Push(c, 0x98BB78u);
    W8(0x98BBF7u, uint8_t(0x0u));
    CallAt(c, 0x001EF5E0, 0x002B8703);
    c.esp = c.esp + 0x14u;
    ua = c.eax;
    c.ecx = c.esi;
    if (ua != 0) {
        W8(c.eax, uint8_t(0x0u));
        c.eax = c.eax - 0x98BB78u;
        c.eax = c.eax + 1u;
        Push(c, c.eax);
        Push(c, 0x0u);
        CallAt(c, 0x00015110, 0x002B871D);
        c.eax = 0x98BB78u;
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    Push(c, 0xFFFFFFFFu);
    Push(c, 0x0u);
    CallAt(c, 0x00015110, 0x002B872E);
    c.eax = 0x98BB78u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// PathNode_ParseAllScriptKeys (002B99F0): every path node's script keys parsed (in: EDI)
void PathNode_ParseAllScriptKeys(X86Context& c) {
    c.eax = R32(c.edi + 0x194u);
    if (c.eax == 0) goto loc_002B9A29;
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.esi = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002B9A28;
    Push(c, c.ebx);
    c.ebx = c.edi + 0x8u;
loc_002B9A08:
    if (R32(c.ebx) != 0x0u) {
        c.ecx = c.esi;
        c.eax = c.edi;
        CallAt(c, 0x002B0E80, 0x002B9A16);
    }
    c.eax = R32(c.edi + 0x194u);
    c.ecx = R32(c.eax + 0xCu);
    c.esi = c.esi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002B9A08;
    c.ebx = Pop(c);
loc_002B9A28:
    c.esi = Pop(c);
loc_002B9A29:
    return Ret(c);
}

// PathNode_FindLinkTo (002C08C0): (EAX node, stack: node number): the node's link to that node, from its first link
// on, else none (ret 4) (in: EAX, ESI)
void PathNode_FindLinkTo(X86Context& c) {
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_002C0942;
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.esi);
    SetLow16(c.esi, uint32_t(R16(c.ecx)));
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x64u);
    c.ecx = c.edx + c.edx * 2;
    c.ecx = c.edi + c.ecx * 4;
    c.edi = c.edi;
loc_002C08E0:
    if ((c.esi & 0xFFFF) != uint32_t(R16(c.ecx))) {
        c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));
        c.edx = c.edx + 1u;
        c.ecx = c.ecx + 0xCu;
        if (int32_t(c.edx) < int32_t(c.edi)) goto loc_002C08E0;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c, 0x4);
    }
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) - 1u));
    if (uint32_t(R8(c.ecx + 0x2u)) == 0) {
        c.edx = c.ecx;
        c.esi = R32(c.edx);
        c.edi = R32(c.edx + 0x4u);
        Push(c, c.ebx);
        c.ebx = R32(c.edx + 0x8u);
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        Push(c, c.ebp);
        c.ebp = R32(c.eax + 0x64u);
        c.edx = c.edx + c.edx * 2;
        c.edx = c.ebp + c.edx * 4;
        c.ebp = R32(c.edx);
        W32(c.ecx, c.ebp);
        c.ebp = R32(c.edx + 0x4u);
        W32(c.ecx + 0x4u, c.ebp);
        c.edx = R32(c.edx + 0x8u);
        W32(c.ecx + 0x8u, c.edx);
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        c.edx = R32(c.eax + 0x64u);
        c.ecx = c.ecx + c.ecx * 2;
        c.ecx = c.edx + c.ecx * 4;
        W32(c.ecx, c.esi);
        W32(c.ecx + 0x4u, c.edi);
        W32(c.ecx + 0x8u, c.ebx);
        W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) + 1u));
        c.ebp = Pop(c);
        c.ebx = Pop(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002C0942:
    return Ret(c, 0x4);
}

// PathNode_ResolveAnimScripts (002C0950): a path node's anim script names resolved (in: EAX, ECX)
void PathNode_ResolveAnimScripts(X86Context& c) {
    c.esp = c.esp - 0x80u;
    Push(c, c.ebx);
    c.ebx = R32(c.eax + c.ecx * 4 + 0x8u);
    c.ecx = R32(c.ebx + 0x4u);
    c.eax = R32(c.ebx + 0x10u);
    Push(c, c.ebp);
    c.ebp = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002C09C5;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax + 0x3Cu;
    c.ecx = c.ecx;
loc_002C0970:
    c.eax = R32(c.edi);
    if (c.eax == 0) goto loc_002C09B5;
    if (c.eax != 0) {
        c.esi = c.eax + 0x6u;
        goto loc_002C0981;
    }
    c.esi = 0u;
loc_002C0981:
    c.edx = c.esi;
    CallAt(c, 0x00292FE0, 0x002C0988);
    c.edx = 0x927170u;
    c.ecx = 0u;
loc_002C0990:
    if (c.eax == R32(c.edx)) goto loc_002C09CE;
    c.ecx = c.ecx + 1u;
    c.edx = c.edx + 0x8u;
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_002C0990;
    Push(c, c.esi);
    c.edx = c.esp + 0x14u;
    Push(c, 0x832320u);
    Push(c, c.edx);
    CallAt(c, 0x001EE901, 0x002C09AD);
    c.esp = c.esp + 0xCu;
    c.edx = 0u;
loc_002C09B2:
    W32(c.edi + 0x4u, c.edx);
loc_002C09B5:
    c.eax = R32(c.ebx + 0x4u);
    c.ebp = c.ebp + 1u;
    c.edi = c.edi + 0x80u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002C0970;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002C09C5:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_002C09CE:
    c.edx = R32(c.edx + 0x4u);
    goto loc_002C09B2;
}

// LevelPersist_Free (002C1FF0): the level's persistent data freed (in: EAX)
void LevelPersist_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x580u);
    c.ebx = 0u;
    if (c.eax != c.ebx) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C2007);
        c.esp = c.esp + 0x4u;
    }
    c.esi = c.edi + 0x570u;
    W32(c.edi + 0x580u, c.ebx);
    W32(c.edi + 0x584u, c.ebx);
    W32(c.edi + 0x588u, c.ebx);
    CallAt(c, 0x00015810, 0x002C2027);
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x002C2030);
    W32(c.esi + 0x4u, c.ebx);
    c.eax = R32(c.edi + 0x560u);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.ebx) {
        Push(c, c.eax);
        CallAt(c, 0x000939B0, 0x002C2046);
        c.esp = c.esp + 0x4u;
        W32(c.edi + 0x560u, c.ebx);
    }
    Push(c, c.ebp);
    c.ecx = c.edi + 0x55Cu;
    CallAt(c, 0x0011D640, 0x002C205B);
    c.ecx = c.edi + 0x558u;
    CallAt(c, 0x0011D640, 0x002C2066);
    c.esi = c.edi + 0x554u;
    c.ebp = 0x10u;
loc_002C2071:
    c.esi = c.esi - 0x1Cu;
    c.ecx = c.esi;
    CallAt(c, 0x0011D640, 0x002C207B);
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002C2071;
    c.eax = R32(c.edi + 0x364u);
    ua = c.eax; ub = c.ebx;
    c.ebp = Pop(c);
    if (ua != ub) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C208F);
        c.esp = c.esp + 0x4u;
    }
    c.esi = c.edi + 0x354u;
    W32(c.edi + 0x364u, c.ebx);
    W32(c.edi + 0x368u, c.ebx);
    W32(c.edi + 0x36Cu, c.ebx);
    CallAt(c, 0x00015810, 0x002C20AF);
    c.ecx = R32(c.esi + 0x4u);
    Push(c, c.ecx);
    CallAt(c, 0x000428D0, 0x002C20B8);
    W32(c.esi + 0x4u, c.ebx);
    c.esi = c.edi + 0x20u;
    c.esp = c.esp + 0x4u;
    c.edi = 0x6u;
loc_002C20C6:
    c.esi = c.esi - 0x4u;
    c.ecx = c.esi;
    CallAt(c, 0x0011D640, 0x002C20D0);
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_002C20C6;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_FreeAllEntities (002C3870): every entity freed
void G_FreeAllEntities(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    c.ebx = 0u;
    if (c.edi == c.esi) goto loc_002C38AD;
loc_002C3890:
    c.eax = R32(c.esi);
    if (c.eax != c.ebx) {
        Push(c, c.ebx);
        Push(c, c.eax);
        W8(0x8D50D4u, uint8_t((c.ebx & 0xFF)));
        CallAt(c, 0x002BE420, 0x002C38A3);
        c.esp = c.esp + 0x8u;
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002C3890;
loc_002C38AD:
    c.edi = Pop(c);
    W32(c.ebp + 0x4u, c.ebx);
    c.esi = Pop(c);
    W32(c.ebp + 0x8u, c.ebx);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// G_FreeZoneEntities (002C38C0): (stack: zone): every entity of that zone freed (in: ECX)
void G_FreeZoneEntities(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_002C3918;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    c.ecx = c.ecx;
loc_002C38E0:
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_002C3910;
    c.ecx = R32(c.eax + 0x220u);
    if (c.ecx == 0xFFFFFFFFu) {
        c.ecx = R32(0x95F638u);
        c.ecx = R32(c.ecx + 0x34u);
    }
    if (c.ecx != c.ebp) goto loc_002C3910;
    Push(c, 0x0u);
    Push(c, c.eax);
    W8(0x8D50D4u, uint8_t(0x0u));
    CallAt(c, 0x002BE420, 0x002C390D);
    c.esp = c.esp + 0x8u;
loc_002C3910:
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002C38E0;
    c.ebp = Pop(c);
loc_002C3918:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// G_RelinkLinkedEntities (002C3960): (EAX entity): its vehicle tags cached and the tags of the entities linked to it
// looked up again (in: EAX)
void G_RelinkLinkedEntities(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x248u);
    if (c.eax != 0) {
        Push(c, c.esi);
        CallAt(c, 0x0024DC70, 0x002C3974);
        c.esp = c.esp + 0x4u;
    }
    c.ebx = R32(c.esi + 0x3D0u);
    if (c.ebx == 0) goto loc_002C3997;
loc_002C3981:
    c.eax = R32(c.ebx + 0x3CCu);
    c.esi = R32(c.eax + 0x4u);
    c.ecx = c.edi;
    CallAt(c, 0x002BE510, 0x002C3991);
    ua = c.esi;
    c.ebx = c.esi;
    if (ua != 0) goto loc_002C3981;
loc_002C3997:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Loc_FindEntryValue (002C5260): a localisation entry's value found by name (in: EDX, ECX)
void Loc_FindEntryValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
    c.eax = c.edx;
    Push(c, c.edi);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C5280:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5280;
    c.eax = c.eax - c.esi;
    Push(c, c.eax);
    Push(c, c.edx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5294);
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0xCu;
    c.edi = 0x95FEE8u;
    CallAt(c, 0x0001F2E0, 0x002C52A6);
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    if (ua >= ub) {
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C52BA);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp);
    if (c.eax != R32(0x95FEECu)) {
        c.eax = R32(c.eax + 0x60u);
        c.esp = c.esp + 0x20u;
        return Ret(c);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Loc_FindStringEntry (002C5310): a localisation string entry found by name (in: EDX, ECX)
void Loc_FindStringEntry(X86Context& c) {
    c.esp = c.esp - 0x20u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
    c.eax = c.edx;
    Push(c, c.edi);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C5330:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5330;
    c.eax = c.eax - c.esi;
    Push(c, c.eax);
    Push(c, c.edx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5344);
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0xCu;
    c.edi = 0x95FEE8u;
    CallAt(c, 0x0001F2E0, 0x002C5356);
    c.eax = R32(c.esp + 0x28u);
    c.esi = 0x10u;
    if (c.eax >= c.esi) {
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C536D);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp + 0xCu);
    if (c.eax == R32(0x95FEECu)) goto loc_002C53C0;
    c.ecx = R32(c.esp + 0x30u);
    if (c.ecx == 0) goto loc_002C53A7;
    c.ecx = R32(0x95FEF4u);
    if (c.ecx == 0) goto loc_002C53A7;
    if (R32(c.eax + 0x5Cu) >= c.esi) {
        c.eax = R32(c.eax + 0x48u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x20u;
        return Ret(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax + 0x48u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c);
loc_002C53A7:
    if (R32(c.eax + 0x40u) >= c.esi) {
        c.eax = R32(c.eax + 0x2Cu);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x20u;
        return Ret(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax + 0x2Cu;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c);
loc_002C53C0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c);
}

// Loc_FindFlagBit (002C5700): a localisation flag's bit found by name (in: EDX, ECX)
void Loc_FindFlagBit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x28u);
    Push(c, c.esi);
    c.ebx = 0u;
    c.eax = c.edx;
    Push(c, c.edi);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.eax + 0x1u;
loc_002C5722:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5722;
    c.eax = c.eax - c.esi;
    Push(c, c.eax);
    Push(c, c.edx);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5736);
    c.edi = c.ebp + 0x98u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x30u;
    CallAt(c, 0x0001F500, 0x002C5749);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002C575A);
        c.esp = c.esp + 0x4u;
    }
    c.ecx = R32(c.ebp + 0x9Cu);
    c.eax = R32(c.esp + 0x30u);
    ua = c.eax; ub = c.ecx;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    if (ua != ub) {
        c.eax = R32(c.eax + 0x28u);
        c.esp = c.esp + 0x1Cu;
        return Ret(c, 0x4);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0x4);
}

// Loc_ReplaceNewlineEscapes (002C5920): the "\n" escapes of a string replaced with new lines (in: EAX)
void Loc_ReplaceNewlineEscapes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    if ((uint32_t(R8(0x98BCF8u)) & 0x1u) == 0) {
        c.edx = R32(0x98BCF8u);
        c.edx = c.edx | 0x1u;
        Push(c, 0x379960u);
        W32(0x98BCF8u, c.edx);
        W32(0x98BCF4u, 0xFu);
        W32(0x98BCF0u, 0x0u);
        W8(0x98BCE0u, uint8_t(0x0u));
        CallAt(c, 0x001EED36, 0x002C5960);
        c.esp = c.esp + 0x4u;
    }
    c.eax = c.esi;
    c.edx = c.eax + 0x1u;
loc_002C5968:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5968;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = 0x98BCDCu;
    CallAt(c, 0x00015920, 0x002C597D);
    Push(c, 0x2u);
    Push(c, 0x82D278u);
    Push(c, 0x98BCDCu);
    c.eax = 0u;
    CallAt(c, 0x0001F950, 0x002C5990);
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.esi = 0x10u;
    if (ua == ub) goto loc_002C59DD;
    c.ebx = c.ebx;
loc_002C59A0:
    ua = R32(0x98BCF4u); ub = c.esi;
    c.ecx = R32(0x98BCE0u);
    if (ua < ub) {
        c.ecx = 0x98BCE0u;
    }
    W8(c.ecx + c.eax * 1, uint8_t(0xAu));
    Push(c, 0x1u);
    c.eax = c.eax + 1u;
    Push(c, c.eax);
    c.ecx = 0x98BCDCu;
    CallAt(c, 0x00015110, 0x002C59C5);
    Push(c, 0x2u);
    Push(c, 0x82D278u);
    Push(c, 0x98BCDCu);
    c.eax = 0u;
    CallAt(c, 0x0001F950, 0x002C59D8);
    if (c.eax != 0xFFFFFFFFu) goto loc_002C59A0;
loc_002C59DD:
    ua = R32(0x98BCF4u); ub = c.esi;
    c.eax = R32(0x98BCE0u);
    c.esi = Pop(c);
    if (ua < ub) {
        c.eax = 0x98BCE0u;
    }
    return Ret(c);
}

// Path_ConnectPathsForEntity (002C5EF0): the path links an entity blocked connected again (in: EAX, ECX, ESI, EBP)
void Path_ConnectPathsForEntity(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x410u)));
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x2A4u);
    c.edi = c.edi | 0x4000u;
    ua = (c.ecx & 0xFFFF);
    W32(c.eax + 0x2A4u, c.edi);
    if (ua == 0) goto loc_002C5FED;
    W16(c.eax + 0x410u, uint16_t(0x0u));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    c.eax = (c.ecx & 0xFFFF);
    c.eax = c.eax << 3u;
    c.edi = uint32_t(R16(c.edx + c.eax * 1 + 0x4u));
    W16(c.edx + c.edi * 8 + 0x6u, uint16_t(0x0u));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    c.edi = uint32_t(R16(c.edx + 0x4u));
    W16(c.edx + c.edi * 8 + 0x6u, uint16_t((c.ecx & 0xFFFF)));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x4u)));
    Push(c, c.ebp);
    SetLow16(c.ebp, uint32_t(R16(c.edx + c.eax * 1 + 0x4u)));
    W16(c.edx + 0x4u, uint16_t((c.ebp & 0xFFFF)));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 1 + 0x4u, uint16_t((c.edi & 0xFFFF)));
    c.edi = c.edi;
loc_002C5F70:
    c.eax = R32(c.esi + 0x194u);
    c.edi = (c.ecx & 0xFFFF);
    c.ecx = R32(c.eax + 0x10u);
    c.edi = c.edi << 3u;
    c.eax = 0u;
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.edi * 1)));
    c.edx = c.ecx + c.edi * 1;
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.eax = c.eax - 1u;
    c.ecx = (c.eax & 0xFFFF);
    c.eax = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.eax == 0) goto loc_002C5FD9;
    SetLow16(c.eax, uint32_t(R16(c.edx)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002C5FAA;
    }
    c.eax = 0u;
    goto loc_002C5FD0;
loc_002C5FAA:
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.eax = 0u;
        goto loc_002C5FD0;
    }
    c.ebp = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.ebp;
loc_002C5FD0:
    c.edx = c.edx + 0x2u;
    Push(c, c.edx);
    CallAt(c, 0x002C08C0, 0x002C5FD9);
loc_002C5FD9:
    c.edx = R32(c.esi + 0x194u);
    c.eax = R32(c.edx + 0x10u);
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.edi * 1 + 0x6u)));
    if ((c.ecx & 0xFFFF) != 0) goto loc_002C5F70;
    c.ebp = Pop(c);
loc_002C5FED:
    c.edi = Pop(c);
    return Ret(c);
}

// PathNode_ResolveAllAnimScripts (002C5FF0): every path node's anim script names resolved (in: EDI)
void PathNode_ResolveAllAnimScripts(X86Context& c) {
    c.eax = R32(c.edi + 0x194u);
    if (c.eax == 0) goto loc_002C6029;
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.esi = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002C6028;
    Push(c, c.ebx);
    c.ebx = c.edi + 0x8u;
loc_002C6008:
    if (R32(c.ebx) != 0x0u) {
        c.ecx = c.esi;
        c.eax = c.edi;
        CallAt(c, 0x002C0950, 0x002C6016);
    }
    c.eax = R32(c.edi + 0x194u);
    c.ecx = R32(c.eax + 0xCu);
    c.esi = c.esi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002C6008;
    c.ebx = Pop(c);
loc_002C6028:
    c.esi = Pop(c);
loc_002C6029:
    return Ret(c);
}

// GScr_SetEntFlag4000000 (002CEAD0): the entity flag 0x4000000 set and its anim tree nodes cleared
void GScr_SetEntFlag4000000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002CEB4B;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002CEB4B;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A968u);
    if (c.esi == 0) goto loc_002CEB4A;
    c.edx = R32(c.esi + 0x2A4u);
    c.eax = R32(c.esi + 0x22Cu);
    c.edx = c.edx | 0x4000000u;
    ua = c.eax;
    W32(c.esi + 0x2A4u, c.edx);
    if (ua == 0) goto loc_002CEB4A;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Eu)));
    Push(c, c.edi);
    c.edi = 0u;
    if (int8_t((c.ecx & 0xFF)) == 0) goto loc_002CEB49;
loc_002CEB22:
    c.eax = R32(c.esi + 0x22Cu);
    c.eax = R32(c.eax + c.edi * 4);
    if (c.eax != 0) {
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x002C3AE0, 0x002CEB37);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(c.esi + 0x22Cu);
    c.edx = uint32_t(R8(c.ecx + 0x2Eu));
    c.edi = c.edi + 1u;
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002CEB22;
loc_002CEB49:
    c.edi = Pop(c);
loc_002CEB4A:
    c.esi = Pop(c);
loc_002CEB4B:
    return Ret(c);
}

// G_FreeAllDObjs (002E8BB0): every entity's DObj freed (in: EBX)
void G_FreeAllDObjs(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_002E8BDC;
loc_002E8BC8:
    c.eax = R32(c.esi);
    if (c.eax != 0) {
        Push(c, c.ebx);
        Push(c, c.eax);
        CallAt(c, 0x002E8B40, 0x002E8BD5);
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002E8BC8;
loc_002E8BDC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Path_DisconnectAllEntities (002E9120): the paths through every entity cut
void Path_DisconnectAllEntities(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_002E9161;
loc_002E9138:
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_002E915A;
    c.ecx = R32(c.eax + 0x2A4u);
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) == 0) goto loc_002E915A;
    if ((((c.ecx >> 8) & 0xFF) & 0x20u) == 0) goto loc_002E915A;
    Push(c, c.eax);
    c.eax = R32(0x95F4F4u);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x002E915A);
loc_002E915A:
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002E9138;
loc_002E9161:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_EntDetachAll (002E91F0): every model attached to an entity detached
void G_EntDetachAll(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.ebp + 0x3DCu;
    c.edi = 0x7u;
loc_002E9202:
    c.ecx = c.esi;
    W32(c.esi - 0x4u, 0x0u);
    CallAt(c, 0x0011D660, 0x002E9210);
    c.esi = c.esi + 0x8u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_002E9202;
    Push(c, c.ebp);
    W8(c.ebp + 0x299u, uint8_t(0x0u));
    CallAt(c, 0x002E8BE0, 0x002E9223);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_EntDetach (002E9370): a model detached from an entity by name and tag (in: ECX, EDI)
void G_EntDetach(X86Context& c) {
    c.esp = c.esp - 0x24u;
    if (c.ecx != 0xFFFFFFFFu) goto loc_002E938B;
    c.ecx = R32(c.edi + 0x220u);
    if (c.ecx != 0xFFFFFFFFu) goto loc_002E938B;
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + 0x34u);
loc_002E938B:
    Push(c, c.esi);
    c.esi = 0u;
    c.eax = c.edi + 0x3D8u;
loc_002E9394:
    if (R32(c.eax) != 0x0u) {
        c.esi = c.esi + 1u;
        c.eax = c.eax + 0x8u;
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002E9394;
        c.eax = 0u;
        c.esi = Pop(c);
        c.esp = c.esp + 0x24u;
        return Ret(c);
    }
    c.edx = R32(0x95F6ACu);
    c.eax = R32(c.esp + 0x2Cu);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00241F40, 0x002E93BF);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, 0x1Fu);
    c.edx = c.esp + 0xCu;
    W32(c.edi + c.esi * 8 + 0x3D8u, c.eax);
    Push(c, c.edx);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    CallAt(c, 0x000442E0, 0x002E93E0);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    W8(c.esp + 0x3Bu, uint8_t((c.ecx & 0xFF)));
    CallAt(c, 0x001FA3B2, 0x002E93F2);
    c.esp = c.esp + 0x14u;
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.ecx = c.edi + c.esi * 8 + 0x3DCu;
    CallAt(c, 0x0011DD20, 0x002E9406);
    c.eax = R32(c.esp + 0x34u);
    if (c.eax != 0) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x299u)));
        SetLow8(c.edx, 0x1u);
        c.ecx = c.esi;
        SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));
        SetLow8(c.eax, (c.eax & 0xFF) | (c.edx & 0xFF));
        W8(c.edi + 0x299u, uint8_t((c.eax & 0xFF)));
    }
    Push(c, c.edi);
    CallAt(c, 0x002E8BE0, 0x002E9428);
    c.esp = c.esp + 0x4u;
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x24u;
    return Ret(c);
}

// G_SpawnEntitiesFromString (002EE4D0): the level's entities spawned: worldspawn, vehicle nodes and the rest
void G_SpawnEntitiesFromString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.eax = c.ebp + 0x4u;
    Push(c, c.edi);
    c.ebx = 0u;
    W32(c.esp + 0x14u, c.eax);
loc_002EE4E1:
    c.ecx = R32(c.esp + 0x14u);
    c.esi = R32(c.ecx);
    if (c.esi == 0) goto loc_002EE533;
    c.eax = R32(c.esi + 0xCu);
    if (c.eax != 0) {
        CallAt(c, 0x002C5E30, 0x002EE4F7);
    }
    c.eax = R32(c.esi + 0x10u);
    c.edi = 0u;
    if (int32_t(c.eax) == 0) goto loc_002EE512;
loc_002EE500:
    Push(c, c.ebx);
    c.ecx = c.edi;
    c.edx = c.ebp;
    CallAt(c, 0x002EDF30, 0x002EE50A);
    c.eax = R32(c.esi + 0x10u);
    c.edi = c.edi + 1u;
    if (c.edi < c.eax) goto loc_002EE500;
loc_002EE512:
    c.eax = R32(c.esi + 0x28u);
    c.edi = 0u;
    if (int32_t(c.eax) == 0) goto loc_002EE533;
    goto loc_002EE520;
loc_002EE520:
    c.edx = c.edi;
    c.ecx = c.ebx;
    c.eax = c.ebp;
    CallAt(c, 0x002B89F0, 0x002EE52B);
    c.eax = R32(c.esi + 0x28u);
    c.edi = c.edi + 1u;
    if (c.edi < c.eax) goto loc_002EE520;
loc_002EE533:
    c.ecx = R32(c.esp + 0x14u);
    c.ebx = c.ebx + 1u;
    c.ecx = c.ecx + 0x4u;
    ua = c.ebx; ub = 0x63u;
    W32(c.esp + 0x14u, c.ecx);
    if (int32_t(ua) < int32_t(ub)) goto loc_002EE4E1;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// VM_Call (002A84E0): a call into the game module through its entry point with up to the arguments given (in: EDX)
void VM_Call(X86Context& c) {
    c.esp = c.esp - 0x40u;
    Push(c, c.esi);
    c.esi = R32(0x95F514u);
    Push(c, c.edi);
    W32(0x95F514u, c.edx);
    c.eax = 0u;
    c.ecx = c.esp + 0x4Cu;
    goto loc_002A8500;
loc_002A8500:
    c.edi = R32(c.ecx + 0x4u);
    c.ecx = c.ecx + 0x4u;
    W32(c.esp + c.eax * 4 + 0x8u, c.edi);
    c.eax = c.eax + 1u;
    if (c.eax < 0x10u) goto loc_002A8500;
    c.eax = R32(c.esp + 0x44u);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x88u);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, R32(c.edx + 0x88u), 0x002A856E);
    c.esp = c.esp + 0x44u;
    c.edi = Pop(c);
    W32(0x95F514u, c.esi);
    c.esi = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// VM_DllSyscall (002A8580): a system call from the game module through the syscall pointer
void VM_DllSyscall(X86Context& c) {
    c.ecx = R32(0x95F514u);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    CallAt(c, R32(c.ecx), 0x002A858D);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00204930) { decomp::Actor_Pain(ctx); }
DECOMP_FUNC(00205B20) { decomp::BadPlace_Alloc(ctx); }
DECOMP_FUNC(00205DD0) { decomp::Actor_UpdateAnimScript(ctx); }
DECOMP_FUNC(0020FD20) { decomp::Actor_MeleeAttack(ctx); }
DECOMP_FUNC(00218EE0) { decomp::Path_StartAwayFromGrenadeInsidePlanes(ctx); }
DECOMP_FUNC(00219180) { decomp::Path_RouteBetweenInsidePlanes(ctx); }
DECOMP_FUNC(0021AE00) { decomp::Actor_Grenade_Flee(ctx); }
DECOMP_FUNC(0021F920) { decomp::Actor_Exposed_ReacquirePathTrim(ctx); }
DECOMP_FUNC(002207F0) { decomp::G_GrenadeLandedNotifyActors(ctx); }
DECOMP_FUNC(00225010) { decomp::PhysRagdoll_SetBoundsAndMinMass(ctx); }
DECOMP_FUNC(002255D0) { decomp::Ragdoll_UpdateJointMotors(ctx); }
DECOMP_FUNC(00225AE0) { decomp::Phys_RemoveEntity(ctx); }
DECOMP_FUNC(00225C80) { decomp::Ragdoll_UpdateSettle(ctx); }
DECOMP_FUNC(00226120) { decomp::PhysRagdoll_RemoveCapsule(ctx); }
DECOMP_FUNC(00226310) { decomp::PhysRagdoll_Construct(ctx); }
DECOMP_FUNC(002264F0) { decomp::RagdollBodyDefs_Construct(ctx); }
DECOMP_FUNC(00229930) { decomp::PhysRagdoll_GetBoundingSphere(ctx); }
DECOMP_FUNC(00229C90) { decomp::PhysRagdoll_ComputeBounds(ctx); }
DECOMP_FUNC(00230350) { decomp::Ragdoll_UpdateAll(ctx); }
DECOMP_FUNC(00230390) { decomp::Ragdoll_UpdateAllFromEntities(ctx); }
DECOMP_FUNC(00231770) { decomp::PhysRagdoll_Collide(ctx); }
DECOMP_FUNC(00233B80) { decomp::Ragdoll_CollideAll(ctx); }
DECOMP_FUNC(00236D30) { decomp::R_UnlinkEntityFromCells(ctx); }
DECOMP_FUNC(0023B7B0) { decomp::FX_FreeEffectList(ctx); }
DECOMP_FUNC(00245930) { decomp::R_VisitCell_r(ctx); }
DECOMP_FUNC(00249010) { decomp::SpawnVarBlocks_Free(ctx); }
DECOMP_FUNC(00249B90) { decomp::G_SetSpawnVarsFromList(ctx); }
DECOMP_FUNC(00249CD0) { decomp::G_SpawnVector(ctx); }
DECOMP_FUNC(00249FD0) { decomp::G_ParseTeamField(ctx); }
DECOMP_FUNC(0024C9F0) { decomp::G_FlushEntityListChanges(ctx); }
DECOMP_FUNC(0024CB10) { decomp::G_QueueEntityRemove(ctx); }
DECOMP_FUNC(0024E980) { decomp::G_ParseSkillFields(ctx); }
DECOMP_FUNC(0024FE10) { decomp::G_FreeAnimTrees(ctx); }
DECOMP_FUNC(00250010) { decomp::SaveRegisteredItems(ctx); }
DECOMP_FUNC(00250960) { decomp::ClientThink_RunPendingTouch(ctx); }
DECOMP_FUNC(00250BF0) { decomp::ClientImpacts(ctx); }
DECOMP_FUNC(00251140) { decomp::G_FindSpawnFunc(ctx); }
DECOMP_FUNC(00251240) { decomp::G_InitAnimTrees(ctx); }
DECOMP_FUNC(002513C0) { decomp::G_ShutdownGame(ctx); }
DECOMP_FUNC(0025B4D0) { decomp::G_DObjAdvanceAnimsUntilDone(ctx); }
DECOMP_FUNC(0025B6B0) { decomp::SelectInitialSpawnPoint(ctx); }
DECOMP_FUNC(0025B8A0) { decomp::Vehicle_UpdateWheelBones(ctx); }
DECOMP_FUNC(0025DFC0) { decomp::Door_UpdatePaths(ctx); }
DECOMP_FUNC(00262040) { decomp::Door_StartRotate(ctx); }
DECOMP_FUNC(00262B40) { decomp::Mover_ReverseTeam(ctx); }
DECOMP_FUNC(00262BA0) { decomp::MatchTeam(ctx); }
DECOMP_FUNC(00262D70) { decomp::SP_turret(ctx); }
DECOMP_FUNC(00269CB0) { decomp::G_CallSpawnByClassname(ctx); }
DECOMP_FUNC(00269D80) { decomp::SP_script_vehicle(ctx); }
DECOMP_FUNC(00271210) { decomp::Touch_DoorTrigger(ctx); }
DECOMP_FUNC(0028BB50) { decomp::MemContext_FreeSlot(ctx); }
DECOMP_FUNC(0028C380) { decomp::MemContext_FindOwner(ctx); }
DECOMP_FUNC(002A99A0) { decomp::Str_StripLineComments(ctx); }
DECOMP_FUNC(002A9DB0) { decomp::PathNodeTree_Link_r(ctx); }
DECOMP_FUNC(002AB0B0) { decomp::Winding_PointPlaneSides(ctx); }
DECOMP_FUNC(002AE840) { decomp::Rumble_InitState(ctx); }
DECOMP_FUNC(002AFC00) { decomp::Ent_HasBlockingPart(ctx); }
DECOMP_FUNC(002B0600) { decomp::PathNode_ReleaseClaimsBy(ctx); }
DECOMP_FUNC(002B0760) { decomp::PathNode_First(ctx); }
DECOMP_FUNC(002B07E0) { decomp::PathNode_FindSortedIndex(ctx); }
DECOMP_FUNC(002B0B90) { decomp::PathNode_ResetAllRuntimeState(ctx); }
DECOMP_FUNC(002B0DD0) { decomp::PathNodeBlock_ResetLinkState(ctx); }
DECOMP_FUNC(002B1060) { decomp::PathNode_ListInCylinder(ctx); }
DECOMP_FUNC(002B12A0) { decomp::PathNode_IsSentientClaimed(ctx); }
DECOMP_FUNC(002B1EB0) { decomp::Cmd_ExecuteRegisteredCommand(ctx); }
DECOMP_FUNC(002B49A0) { decomp::Persistent_SetValue(ctx); }
DECOMP_FUNC(002B6A70) { decomp::BG_FindItem(ctx); }
DECOMP_FUNC(002B7900) { decomp::G_EntUnlink(ctx); }
DECOMP_FUNC(002B82D0) { decomp::SV_ClearServer(ctx); }
DECOMP_FUNC(002B86B0) { decomp::Loc_PopSemicolonToken(ctx); }
DECOMP_FUNC(002B99F0) { decomp::PathNode_ParseAllScriptKeys(ctx); }
DECOMP_FUNC(002C08C0) { decomp::PathNode_FindLinkTo(ctx); }
DECOMP_FUNC(002C0950) { decomp::PathNode_ResolveAnimScripts(ctx); }
DECOMP_FUNC(002C1FF0) { decomp::LevelPersist_Free(ctx); }
DECOMP_FUNC(002C3870) { decomp::G_FreeAllEntities(ctx); }
DECOMP_FUNC(002C38C0) { decomp::G_FreeZoneEntities(ctx); }
DECOMP_FUNC(002C3960) { decomp::G_RelinkLinkedEntities(ctx); }
DECOMP_FUNC(002C5260) { decomp::Loc_FindEntryValue(ctx); }
DECOMP_FUNC(002C5310) { decomp::Loc_FindStringEntry(ctx); }
DECOMP_FUNC(002C5700) { decomp::Loc_FindFlagBit(ctx); }
DECOMP_FUNC(002C5920) { decomp::Loc_ReplaceNewlineEscapes(ctx); }
DECOMP_FUNC(002C5EF0) { decomp::Path_ConnectPathsForEntity(ctx); }
DECOMP_FUNC(002C5FF0) { decomp::PathNode_ResolveAllAnimScripts(ctx); }
DECOMP_FUNC(002CEAD0) { decomp::GScr_SetEntFlag4000000(ctx); }
DECOMP_FUNC(002E8BB0) { decomp::G_FreeAllDObjs(ctx); }
DECOMP_FUNC(002E9120) { decomp::Path_DisconnectAllEntities(ctx); }
DECOMP_FUNC(002E91F0) { decomp::G_EntDetachAll(ctx); }
DECOMP_FUNC(002E9370) { decomp::G_EntDetach(ctx); }
DECOMP_FUNC(002EE4D0) { decomp::G_SpawnEntitiesFromString(ctx); }
DECOMP_FUNC(002A84E0) { decomp::VM_Call(ctx); }
DECOMP_FUNC(002A8580) { decomp::VM_DllSyscall(ctx); }
