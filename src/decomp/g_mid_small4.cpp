// Mid-sized actor, game entity, vehicle, weapon, path node and localisation functions with drafts complete in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_mid_small4.h) and in play.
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

// Actor_Free (00206360): an actor freed: its claims, path, anims, turret and sentient released and its slot cleared
// (in: EAX)
void Actor_Free(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ebx = R32(c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00205EF0, 0x0020636C);
    c.edi = c.esi;
    CallAt(c, 0x00202C40, 0x00206373);
    c.eax = R32(c.esi + 0x1310u);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_002063A0;
    if (R32(c.eax + 0x378u) != c.ebx) goto loc_002063A0;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) == 0) goto loc_002063A0;
    Push(c, c.edi);
    Push(c, c.eax);
    CallAt(c, 0x002BE420, 0x00206397);
    c.esp = c.esp + 0x8u;
    W32(c.esi + 0x1310u, c.edi);
loc_002063A0:
    c.edx = R32(c.ebx + 0x224u);
    c.ecx = 0x985384u;
    Push(c, c.ebp);
    c.esp = c.esp;
loc_002063B0:
    c.eax = R32(c.ecx);
    if (c.eax == c.edi) goto loc_002063FC;
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.edi)) goto loc_002063FC;
    if (R32(c.eax + 0x74Cu) == c.edx) {
        W32(c.eax + 0x74Cu, c.edi);
    }
    if (R32(c.eax + 0x39Cu) == c.edx) {
        W32(c.eax + 0x39Cu, c.edi);
    }
    if (R32(c.eax + 0x1390u) == c.ebx) {
        W32(c.eax + 0x1390u, c.edi);
    }
    if (R32(c.eax + 0x7C8u) != c.esi) goto loc_002063FC;
    W32(c.eax + 0x7C8u, c.edi);
    W32(c.eax + 0x7CCu, c.edi);
loc_002063FC:
    c.ecx = c.ecx + 0x4u;
    if (int32_t(c.ecx) < int32_t(0x985404u)) goto loc_002063B0;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00200B50, 0x00206410);
    W32(c.ebx + 0x240u, c.edi);
    c.ebp = R32(c.esi + 0x4u);
    c.edx = R32(c.ebp);
    CallAt(c, 0x002B7780, 0x00206421);
    Push(c, c.ebp);
    CallAt(c, 0x00200B50, 0x00206427);
    c.ecx = R32(c.ebp);
    c.esp = c.esp + 0x8u;
    W32(c.ecx + 0x244u, c.edi);
    c.ebx = 0x82FDC4u;
loc_00206438:
    if (R32(c.ebx) == 0x10u) {
        c.edi = R32(c.ebx - 0x4u);
        c.ecx = R32(c.edi + c.ebp * 1);
        c.edi = c.edi + c.ebp;
        if (c.ecx != 0) {
            CallAt(c, 0x0011D5B0, 0x0020644E);
            W32(c.edi, 0x0u);
        }
        c.edi = 0u;
    }
    c.eax = R32(c.ebx + 0x8u);
    c.ebx = c.ebx + 0x8u;
    if (c.eax != c.edi) goto loc_00206438;
    c.eax = R32(0x95F420u);
    c.eax = c.eax - 1u;
    W32(c.ebp + 0x5Cu, c.eax);
    W32(0x95F420u, c.eax);
    W32(c.esi + 0x4u, c.edi);
    c.ebx = 0x82FB74u;
    c.ebp = Pop(c);
loc_00206477:
    if (R32(c.ebx) == 0x10u) {
        c.edi = R32(c.ebx - 0x4u);
        c.ecx = R32(c.edi + c.esi * 1);
        c.edi = c.edi + c.esi;
        if (c.ecx != 0) {
            CallAt(c, 0x0011D5B0, 0x0020648D);
            W32(c.edi, 0x0u);
        }
        c.edi = 0u;
    }
    c.eax = R32(c.ebx + 0x8u);
    c.ebx = c.ebx + 0x8u;
    if (c.eax != c.edi) goto loc_00206477;
    c.ecx = c.esi + 0x138Cu;
    CallAt(c, 0x0011D640, 0x002064AA);
    c.ecx = c.esi + 0x1388u;
    CallAt(c, 0x0011D640, 0x002064B5);
    c.ecx = c.esi + 0x1384u;
    CallAt(c, 0x0011D640, 0x002064C0);
    c.ecx = c.esi + 0x1320u;
    CallAt(c, 0x0011D640, 0x002064CB);
    c.ecx = c.esi + 0xF8u;
    CallAt(c, 0x0011D640, 0x002064D6);
    c.ecx = c.esi + 0xECu;
    CallAt(c, 0x0011D640, 0x002064E1);
    c.ecx = c.esi + 0xC8u;
    CallAt(c, 0x0011D640, 0x002064EC);
    c.eax = R32(0x95F44Cu);
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));
    c.ecx = R32(0x95F638u);
    c.eax = c.eax - 1u;
    W32(c.esi + 0x1360u, c.eax);
    W32(0x95F44Cu, c.eax);
    W32(c.edx * 4 + 0x985384u, c.edi);
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x220u);
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = R32(c.ecx + 0x34u);
        if (c.eax == 0xFFFFFFFFu) goto loc_00206543;
    }
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00206535;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00206535;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    goto loc_00206537;
loc_00206535:
    c.eax = 0u;
loc_00206537:
    Push(c, c.esi);
    c.ecx = c.eax;
    CallAt(c, 0x0028BFC0, 0x0020653F);
    if ((c.eax & 0xFF) != 0) goto loc_0020654C;
loc_00206543:
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x00206549);
    c.esp = c.esp + 0x4u;
loc_0020654C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Sentient_CachedNearestNode (002095C0): the sentient's nearest path node, found again only when it has moved or the
// cache is old (in: EDI, EAX)
void Sentient_CachedNearestNode(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5Au)));
    c.esp = c.esp - 0x210u;
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x224u);
    Push(c, c.esi);
    if (ua == 0) goto loc_002095F6;
    c.esi = c.edi + 0x58u;
    c.eax = c.esi;
    CallAt(c, 0x00014480, 0x002095E0);
    if ((c.eax & 0xFF) == 0) goto loc_002095F6;
    c.eax = c.esi;
    CallAt(c, 0x002B9F90, 0x002095EB);
    if (uint32_t(R16(c.eax + 0x24u)) != 0x0u) goto loc_002096AA;
loc_002095F6:
    c.eax = R32(c.edi);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    c.ecx = R32(c.esp + 0x230u);
    ua = c.ecx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    c.eax = 0xFFFFFFFEu;
    if (ua != 0) {
        c.eax = 0xFFFEFFFEu;
    }
    c.edx = R32(c.esp + 0x224u);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x224u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x238u);
    Push(c, c.edx);
    Push(c, c.ecx);
    c.edx = c.esp + 0x2Cu;
    Push(c, c.edx);
    c.ecx = 0x40u;
    c.esi = c.esp + 0x24u;
    W32(0x8DB4A0u, c.ebx);
    CallAt(c, 0x002EA820, 0x00209675);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    W32(0x8DB4A0u, c.ebx);
    SetLow8(c.ecx, 0x1u);
    if (ua != 0) {
        SetLow16(c.eax, uint32_t(R16(c.eax)));
        W16(c.edi + 0x58u, uint16_t((c.eax & 0xFFFF)));
        W8(c.edi + 0x5Bu, uint8_t(0x0u));
        goto loc_002096A7;
    }
    c.eax = R32(c.esp + 0x8u);
    if (c.eax != 0) {
        c.edx = R32(c.esp + 0x18u);
        SetLow16(c.eax, uint32_t(R16(c.edx)));
        W16(c.edi + 0x58u, uint16_t((c.eax & 0xFFFF)));
    }
    W8(c.edi + 0x5Bu, uint8_t((c.ecx & 0xFF)));
loc_002096A7:
    W8(c.edi + 0x5Au, uint8_t((c.ecx & 0xFF)));
loc_002096AA:
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x58u)));
    ua = (c.eax & 0xFFFF);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    if (ua == 0) goto loc_002096D6;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002096D6;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) goto loc_002096E1;
loc_002096D6:
    c.eax = 0u;
    c.esp = c.esp + 0x210u;
    return Ret(c, 0x18);
loc_002096E1:
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    c.esp = c.esp + 0x210u;
    return Ret(c, 0x18);
}

// Actor_CanSeePointFromBounds (00209FC0): whether the actor sees a point from the corners of its bounds (in: EAX,
// EBX)
void Actor_CanSeePointFromBounds(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x34u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.ebp + 0x8u);
    LoadSS(c, 0, R32(c.edi));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    LoadSS(c, 1, R32(c.edi + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.edi + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83F1C4u);
    if (c.xmm[3].f[0] > F(0x985FD0u)) goto loc_0020A124;
    c.esi = 0u;
    W32(c.esp + 0xCu, c.esi);
    goto loc_0020A030;
loc_0020A027:
    c.eax = R32(c.ebp + 0x8u);
    c.ebx = c.ebx;
loc_0020A030:
    LoadSS(c, 0, R32(0x98A560u));
    LoadSS(c, 1, R32(0x98A550u));
    c.ecx = R32(0x82E294u);
    c.edx = R32(0x82E298u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x830F80u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax);
    c.ebx = R32(0x82E29Cu);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x98A564u));
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x98A554u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x830F84u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x98A568u));
    W32(c.esp + 0x34u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x98A558u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x830F88u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x8u);
    c.eax = R32(0x82E290u);
    Push(c, 0x0u);
    W32(c.esp + 0x24u, c.eax);
    W32(c.esp + 0x14u, c.eax);
    c.eax = R32(c.ebp + 0x10u);
    Push(c, 0x1u);
    Push(c, c.eax);
    W32(c.esp + 0x30u, c.ecx);
    W32(c.esp + 0x20u, c.ecx);
    c.ecx = R32(c.ebp + 0xCu);
    W32(c.esp + 0x34u, c.edx);
    W32(c.esp + 0x24u, c.edx);
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    W32(c.esp + 0x40u, c.ebx);
    W32(c.esp + 0x30u, c.ebx);
    Push(c, c.eax);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.eax = c.esp + 0x48u;
    c.ebx = c.esp + 0x38u;
    W32(c.esp + 0x50u, c.xmm[1].u[0]);
    CallAt(c, 0x002E9840, 0x0020A10A);
    c.eax = R32(c.esp + 0x24u);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) goto loc_0020A12D;
    c.esi = c.esi + 0xCu;
    if (c.esi < 0x84u) goto loc_0020A027;
loc_0020A124:
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_0020A12D:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_DropToFloor (0020E5A0): the actor dropped to the floor under it by a trace (in: ESI)
void Actor_DropToFloor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x7Cu;
    Push(c, c.ebx);
    c.ebx = c.esi + 0x140u;
    c.eax = c.ebx;
    c.ecx = R32(c.eax);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.esp + 0x1Cu, c.edx);
    c.edx = c.esp + 0x10u;
    W32(c.esp + 0x18u, c.ecx);
    CallAt(c, 0x0023CC80, 0x0020E5D6);
    ua = c.eax;
    W32(c.esi + 0x458u, c.eax);
    if (int32_t(ua) < 0) {
        LoadSS(c, 0, R32(c.esp + 0x18u));
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB5Cu);
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        CallAt(c, 0x0023CC80, 0x0020E5F9);
        W32(c.esi + 0x458u, c.eax);
    }
    c.eax = R32(0x95BF0Cu);
    if (c.eax == 0) {
        c.eax = R32(c.esi + 0x458u);
        if (int32_t(c.eax) < 0) goto loc_0020E75D;
        c.ecx = R32(0x95F6B8u);
        if (c.eax >= R32(c.ecx + 0x18u)) {
            c.eax = 0u;
        }
        c.ecx = R32(c.ecx + 0x1Cu);
        c.eax = c.eax + c.eax * 4;
        c.eax = c.eax << 4u;
        c.edx = R32(c.eax + c.ecx * 1 + 0x3Cu);
        SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);
        if ((c.eax & 0xFF) == 0) goto loc_0020E75D;
    }
    LoadSS(c, 0, R32(c.ebx));
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x144u));
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x148u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EB20u);
    W32(c.esi + 0x148u, c.xmm[1].u[0]);
    c.eax = R32(0x98A564u);
    c.ecx = R32(0x98A568u);
    c.edx = R32(0x98A560u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);
    W32(c.esp + 0x24u, c.eax);
    c.eax = R32(0x98A550u);
    W32(c.esp + 0x10u, c.eax);
    c.eax = R32(0x98A55Cu);
    W32(c.esp + 0x1Cu, c.eax);
    c.eax = 0u;
    Push(c, c.eax);
    Push(c, c.eax);
    Push(c, c.eax);
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.ecx);
    c.ecx = R32(0x98A554u);
    W32(c.esp + 0x30u, c.edx);
    c.edx = R32(0x98A56Cu);
    Push(c, 0x1u);
    W32(c.esp + 0x40u, c.edx);
    c.edx = R32(0x98A558u);
    W32(c.esp + 0x28u, c.ecx);
    c.ecx = R32(0x8FF058u);
    Push(c, c.ecx);
    Push(c, c.eax);
    W32(c.esp + 0x34u, c.edx);
    c.edx = c.esp + 0x4Cu;
    Push(c, c.edx);
    c.eax = c.esp + 0x30u;
    W32(c.esp + 0x58u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x98A550u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x98A560u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x48u);
    Push(c, c.eax);
    c.ecx = c.esp + 0x44u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x68u;
    Push(c, c.edx);
    W32(c.esp + 0x44u, c.xmm[0].u[0]);
    CallAt(c, 0x002E9AF0, 0x0020E710);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA9u)));
    c.esp = c.esp + 0x2Cu;
    if ((c.eax & 0xFF) != 0) {
        c.eax = 0x1u;
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB20u));
    if (!(c.xmm[0].f[0] > F(c.esp + 0x60u))) goto loc_0020E75D;
    LoadSS(c, 0, R32(c.esp + 0x40u));
    W32(c.ebx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.esi + 0x144u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x48u));
    W32(c.esi + 0x148u, c.xmm[0].u[0]);
loc_0020E75D:
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_DropActorsToFloorAtInit (0020E9A0): every actor dropped to the floor when the level starts
void G_DropActorsToFloorAtInit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x2ABCu;
    CallAt(c, 0x001F0FB0, 0x0020E9AA);
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.esp + 0x1Cu;
    c.edx = 0x97A8C0u;
    CallAt(c, 0x00014CA0, 0x0020E9BB);
    c.ebx = 0u;
    W32(c.esp + 0xC4u, c.ebx);
    c.eax = c.esp + 0xC8u;
    c.ecx = 0x540u;
loc_0020E9D0:
    W32(c.eax, c.ebx);
    W32(c.eax + 0x4u, c.ebx);
    c.eax = c.eax + 0x8u;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0020E9D0;
    c.ecx = R32(c.esp + 0x1Cu);
    c.eax = c.esp + 0x1Cu;
    c.edi = c.edi | 0xFFFFFFFFu;
    c.edx = c.esp + 0xCu;
    c.esi = c.esp + 0xC8u;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x10u, c.ecx);
    W32(c.esp + 0x14u, c.ebx);
    W32(c.esp + 0x18u, c.edi);
    CallAt(c, 0x00014BD0, 0x0020EA06);
loc_0020EA06:
    c.eax = R32(c.esp + 0x18u);
    if (c.eax == c.edi) {
        if (R32(c.esp + 0x14u) == c.edi) goto loc_0020EA71;
    }
    c.edx = R32(c.eax * 8 + 0x97A968u);
    c.ecx = R32(c.edx + 0x224u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    ua = c.eax; ub = 0x540u;
    W32(c.esi, c.ecx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020EA46;
    c.ecx = c.ecx >> 12u;
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020EA46;
    c.edi = R32(c.eax * 8 + 0x97A968u);
loc_0020EA46:
    c.eax = R32(c.edi + 0x134u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(c.edx + 0x2A4u);
    c.esi = c.esi + 0x8u;
    if ((((c.eax >> 8) & 0xFF) & 0x10u) != 0) {
        W32(c.edx + 0x134u, c.ebx);
    }
    c.edx = c.esp + 0xCu;
    CallAt(c, 0x00014BD0, 0x0020EA6C);
    c.edi = c.edi | 0xFFFFFFFFu;
    goto loc_0020EA06;
loc_0020EA71:
    c.edx = R32(c.esp + 0x1Cu);
    c.ecx = c.esp + 0x1Cu;
    W32(c.esp + 0x10u, c.edx);
    c.edx = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.ecx);
    W32(c.esp + 0x14u, c.ebx);
    W32(c.esp + 0x18u, c.edi);
    CallAt(c, 0x00014BD0, 0x0020EA92);
    c.edi = 0xFFFFFFFEu;
loc_0020EA97:
    c.eax = R32(c.esp + 0x18u);
    if (c.eax == 0xFFFFFFFFu) {
        if (R32(c.esp + 0x14u) == c.eax) goto loc_0020EACC;
    }
    c.esi = R32(c.eax * 8 + 0x97A968u);
    if (uint32_t(R8(c.esi)) != 0xCu) goto loc_0020EAC1;
    CallAt(c, 0x0020E5A0, 0x0020EAB7);
    if (c.eax == 0) goto loc_0020EAC1;
    W32(c.esi + 0xD4u, R32(c.esi + 0xD4u) & c.edi);
loc_0020EAC1:
    c.edx = c.esp + 0xCu;
    CallAt(c, 0x00014BD0, 0x0020EACA);
    goto loc_0020EA97;
loc_0020EACC:
    c.eax = c.esp + 0xC4u;
    CallAt(c, 0x0002BF00, 0x0020EAD8);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x2ABCu;
    return Ret(c);
}

// Sentient_UpdateGoalEntity (00210AC0): the sentient's goal moved to its goal entity's position when it has moved
// (in: EAX)
void Sentient_UpdateGoalEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.eax = R32(c.ebx + 0x8u);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_00210BE4;
    c.edx = R32(c.eax + 0x244u);
    ua = c.edx; ub = c.edi;
    c.ecx = R32(c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x240u);
    if (ua == ub) goto loc_00210B77;
    if (c.esi == c.edi) goto loc_00210B77;
    c.ebp = R32(c.ebx + 0x4u);
    c.edx = R32(c.edx + 0x4u);
    W32(c.esp + 0x14u, c.edi);
    W32(c.esp + 0x18u, 0x2u);
    W32(c.esp + 0x1Cu, 0x1u);
    W32(c.esp + 0x20u, c.edi);
    W32(c.esp + 0x24u, c.edi);
    if (c.edx == R32(c.esp + c.ebp * 4 + 0x14u)) goto loc_00210B77;
    c.edx = R32(c.esi + 0x7B0u);
    c.esi = R32(c.esi + 0x7B4u);
    if (int32_t(c.edx) > int32_t(c.esi)) goto loc_00210B77;
    if (c.ebp != 0x4u) {
        Push(c, c.esi);
        Push(c, c.edx);
        c.esi = c.ebx;
        CallAt(c, 0x0020E770, 0x00210B3A);
    }
    c.esi = c.ebx + 0x50u;
    c.eax = c.esi;
    CallAt(c, 0x00014480, 0x00210B44);
    if ((c.eax & 0xFF) == 0) goto loc_00210BAF;
    c.eax = c.esi;
    CallAt(c, 0x002B9F90, 0x00210B4F);
    c.eax = R32(c.eax + 0x44u);
    W32(c.ebx + 0xCu, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x002B9F90, 0x00210B5C);
    c.ecx = R32(c.eax + 0x48u);
    c.eax = c.esi;
    W32(c.ebx + 0x10u, c.ecx);
    CallAt(c, 0x002B9F90, 0x00210B69);
    c.edx = R32(c.eax + 0x4Cu);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    W32(c.ebx + 0x14u, c.edx);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
loc_00210B77:
    c.edx = R32(c.eax + 0x23Cu);
    ua = c.edx; ub = c.edi;
    W16(c.esp + 0x10u, uint16_t((c.edi & 0xFFFF)));
    if (ua == ub) goto loc_00210BB7;
    c.ecx = c.edx;
    c.edx = R32(c.ecx);
    W32(c.ebx + 0xCu, c.edx);
    c.ecx = R32(c.eax + 0x23Cu);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.ebx + 0x10u, c.edx);
    c.eax = R32(c.eax + 0x23Cu);
    c.edx = R32(c.esp + 0x10u);
    c.ecx = R32(c.eax + 0x8u);
    Push(c, c.edx);
    W32(c.ebx + 0x14u, c.ecx);
    CallAt(c, 0x00200A00, 0x00210BAF);
loc_00210BAF:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
loc_00210BB7:
    c.eax = R32(c.ecx + 0x140u);
    W32(c.ebx + 0xCu, c.eax);
    c.edx = R32(c.ecx + 0x144u);
    W32(c.ebx + 0x10u, c.edx);
    c.eax = R32(c.ecx + 0x148u);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    W32(c.ebx + 0x14u, c.eax);
    CallAt(c, 0x00200A00, 0x00210BDC);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
loc_00210BE4:
    W16(c.esp + 0x8u, uint16_t((c.edi & 0xFFFF)));
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.edx);
    CallAt(c, 0x00200A00, 0x00210BF3);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Actor_CheckGrenadeThrow (002117C0): whether the actor throws a grenade at its enemy now
void Actor_CheckGrenadeThrow(X86Context& c) {
    c.esp = c.esp - 0x18u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x20u);
    c.eax = R32(c.ebp + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    if (c.ecx == 0) goto loc_002117F0;
    c.xmm[0] = X86Xmm{};
    if (c.xmm[0].f[0] >= F(0x94D450u)) goto loc_002117F0;
    c.eax = R32(c.ebp + 0x1310u);
    if (c.eax == 0) goto loc_00211802;
    c.eax = R32(c.esp + 0x38u);
    if (c.eax != 0) goto loc_00211802;
loc_002117F0:
    c.ecx = c.esp + 0x2Cu;
    CallAt(c, 0x0011D640, 0x002117F9);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x1C);
loc_00211802:
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    LoadSS(c, 2, R32(c.eax + 0x148u));
    Push(c, c.ebx);
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x001FDFD0, 0x00211826);
    LoadSS(c, 3, R32(c.esp + 0x14u));
    c.ecx = R32(c.ebp + 0x131Cu);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    Push(c, c.ebp);
    c.ebx = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.xmm[3].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x001FF030, 0x00211866);
    if (c.eax == 0) {
        c.ecx = c.esp + 0x30u;
        CallAt(c, 0x0011D640, 0x00211873);
        c.ebx = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c, 0x1C);
    }
    c.edx = R32(c.esp + 0x28u);
    c.ebx = R32(c.esp + 0x2Cu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x38u);
    Push(c, c.edi);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edi = c.esp + 0x18u;
    CallAt(c, 0x001FF110, 0x0021189A);
    c.eax = c.esp + 0x38u;
    Push(c, 0x984B90u);
    Push(c, c.eax);
    CallAt(c, 0x0011D820, 0x002118A9);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) != 0) {
        c.ecx = R32(c.esp + 0x40u);
        Push(c, c.ebp);
        c.edx = c.esp + 0x20u;
        c.eax = c.esi;
        CallAt(c, 0x0020FB40, 0x002118C0);
        goto loc_002118EC;
    }
    c.ecx = c.esp + 0x38u;
    Push(c, 0x984B94u);
    Push(c, c.ecx);
    CallAt(c, 0x0011D820, 0x002118D1);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_0021191C;
    c.edx = R32(c.esp + 0x40u);
    Push(c, c.ebp);
    c.esi = 0u;
loc_002118DF:
    c.eax = R32(c.esp + 0x40u);
    c.ecx = c.esp + 0x20u;
    CallAt(c, 0x0020FC20, 0x002118EC);
loc_002118EC:
    c.esi = c.eax;
    if (c.esi != 0) goto loc_00211907;
loc_002118F2:
    c.eax = R32(c.esp + 0x40u);
    c.esi = R32(c.esp + 0x3Cu);
    Push(c, c.eax);
    Push(c, c.ebp);
    c.edi = c.esp + 0x24u;
    CallAt(c, 0x0020F860, 0x00211905);
    c.esi = c.eax;
loc_00211907:
    c.ecx = c.esp + 0x38u;
    CallAt(c, 0x0011D640, 0x00211910);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x1C);
loc_0021191C:
    c.edx = c.esp + 0x38u;
    Push(c, 0x984B88u);
    Push(c, c.edx);
    CallAt(c, 0x0011D820, 0x0021192B);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) != 0) {
        c.edx = R32(c.esp + 0x40u);
        Push(c, c.ebp);
        c.esi = 0x1u;
        goto loc_002118DF;
    }
    c.eax = R32(c.esp + 0x38u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        Push(c, c.eax);
        Push(c, 0x83D068u);
        CallAt(c, 0x002A93D0, 0x00211954);
        c.esp = c.esp + 0x8u;
        goto loc_002118F2;
    }
    c.eax = 0u;
    Push(c, c.eax);
    Push(c, 0x83D068u);
    CallAt(c, 0x002A93D0, 0x00211966);
    c.esp = c.esp + 0x8u;
    goto loc_002118F2;
}

// Actor_BecomeCorpse (002133A0): the dead actor turned into a corpse entity (in: EAX)
void Actor_BecomeCorpse(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x240u);
    c.ecx = R32(c.eax + 0x19Cu);
    c.ebp = 0u;
    ua = c.ecx; ub = c.ebp;
    Push(c, c.edi);
    if (ua == ub) goto loc_002133EA;
    if (R32(c.eax + 0x198u) != c.ebp) goto loc_002133EA;
    c.edx = R32(c.eax + 0x1A0u);
    if (c.edx == c.ebp) goto loc_002135B8;
    if (int32_t(c.edx) >= int32_t(c.ebp)) goto loc_002135A8;
    c.ecx = c.ecx - c.edx;
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_002135B8;
    W32(c.eax + 0x19Cu, c.ebp);
loc_002133EA:
    c.ecx = 0u;
loc_002133EC:
    ua = c.ecx; ub = c.ebp;
    c.edx = R32(c.eax + 0x19Cu);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.eax + 0x1A0u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(c.eax + 0x1A4u);
    W32(c.esp + 0x1Cu, c.edx);
    c.edx = R32(c.eax + 0x1A8u);
    W32(c.esp + 0x20u, c.edx);
    c.edx = R32(c.eax + 0x1ACu);
    Push(c, c.ebx);
    c.ebx = R32(c.eax + 0x198u);
    W32(c.esp + 0x28u, c.edx);
    c.edi = 0x8u;
    if (ua != ub) goto loc_00213446;
    if (R32(c.eax + 0x278u) == c.edi) goto loc_00213446;
    ua = R32(c.esi + 0x3CCu); ub = c.ebp;
    W32(c.esp + 0x10u, 0x1u);
    if (ua == ub) goto loc_0021344A;
loc_00213446:
    W32(c.esp + 0x10u, c.ebp);
loc_0021344A:
    CallAt(c, 0x00206360, 0x0021344F);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x32Cu, 0x1u);
    W32(c.esi + 0x330u, c.ebp);
    W32(c.esi + 0x334u, c.ebp);
    W32(c.esi + 0x338u, c.ebp);
    W32(c.esi + 0x33Cu, c.ebp);
    W32(c.esi + 0x340u, c.ebp);
    W32(c.esi + 0x344u, c.ebp);
    W32(c.esi + 0x348u, 0x2u);
    W32(c.esi + 0x34Cu, c.ebp);
    W32(c.esi + 0x134u, 0x4000000u);
    W8(c.esi, uint8_t(0xDu));
    W32(c.esi + 0x2A8u, 0x820011u);
    W8(c.esi + 0x294u, uint8_t(0x1u));
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x14u, c.ebp);
    W32(c.esi + 0x28u, c.edx);
    W32(c.esi + 0x18u, c.ebp);
    W32(c.esi + 0x1Cu, c.ebp);
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    W32(c.esi + 0x30u, c.xmm[0].u[0]);
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x140u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x144u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x148u, c.edx);
    W32(c.esi + 0x14u, c.edi);
    CallAt(c, 0x00204C70, 0x0021350D);
    c.ecx = R32(0x97A684u);
    c.edi = c.eax;
    c.eax = R32(c.esi + 0x224u);
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x1Cu));
    c.edi = c.edi + 0x9881C8u;
    Push(c, c.ecx);
    W32(c.edi, c.eax);
    CallAt(c, 0x002B75C0, 0x0021352C);
    Push(c, c.esi);
    CallAt(c, 0x002E8BE0, 0x00213532);
    c.ecx = R32(c.esp + 0x1Cu);
    c.eax = c.edi + 0x4u;
    c.edx = c.eax;
    W32(c.edx, c.ebx);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esp + 0x20u);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    W32(c.edx + 0xCu, c.ecx);
    c.ecx = R32(c.esp + 0x28u);
    W32(c.edx + 0x10u, c.ecx);
    c.ecx = R32(c.esp + 0x2Cu);
    W32(c.edx + 0x14u, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x4u;
    ua = c.ecx; ub = c.ebp;
    c.ebx = Pop(c);
    if (ua != ub) {
        if (R32(c.eax) == c.ebp) {
            c.xmm[0] = X86Xmm{};
            c.edx = R32(0x98540Cu);
            W32(c.edi + 0x14u, c.xmm[0].u[0]);
            W32(c.edi + 0x18u, c.xmm[0].u[0]);
            W32(c.eax, 0x1u);
            W32(c.edi + 0x8u, c.edx);
            W32(c.edi + 0xCu, 0x1F4u);
        }
        Push(c, c.ebp);
        c.eax = c.esi;
        CallAt(c, 0x00211DB0, 0x00213597);
        c.esp = c.esp + 0x4u;
    }
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x002135A1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
loc_002135A8:
    c.edx = c.edx + c.ecx;
    if (int32_t(c.edx) >= int32_t(R32(0x98540Cu))) goto loc_002135B8;
    W32(c.eax + 0x1A0u, c.ebp);
loc_002135B8:
    c.ecx = 0x1u;
    goto loc_002133EC;
}

// Actor_UpdateSight (002135D0): the actor's sight of the sentients updated for the frame
void Actor_UpdateSight(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x124u;
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x134u);
    c.eax = R32(c.edi + 0x4u);
    c.ecx = R32(c.eax + 0x4u);
    c.ebp = 0u;
    c.esi = 0x1u;
    W32(c.esp + 0x14u, c.ebp);
    W32(c.esp + 0x18u, 0x2u);
    W32(c.esp + 0x1Cu, c.esi);
    W32(c.esp + 0x20u, c.ebp);
    W32(c.esp + 0x24u, c.ebp);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x14u);
    if (c.ecx == c.ebp) goto loc_002137CB;
    c.esi = c.esi << (c.ecx & 31);
    Push(c, c.ebx);
    CallAt(c, 0x001FA570, 0x00213619);
    c.ecx = c.eax;
    if (c.ecx == c.ebp) goto loc_00213745;
    c.ebx = R32(c.edi);
    LoadSS(c, 4, R32(0x83EB24u));
    LoadSS(c, 5, R32(0x83EAF4u));
    goto loc_00213640;
loc_00213637:
    c.edi = R32(c.esp + 0x138u);
    c.edi = c.edi;
loc_00213640:
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    LoadSS(c, 2, R32(c.eax + 0x148u));
    c.eax = R32(0x985378u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);
    c.edx = c.ecx;
    c.edx = c.edx - c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.xmm[3] = c.xmm[0];
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.edx = c.eax + c.eax * 4;
    c.eax = R32(0x98540Cu);
    c.edx = c.edx << 4u;
    c.eax = c.eax - R32(c.edx + c.edi * 1 + 0x858u);
    c.xmm[1] = c.xmm[3];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    c.edx = R32(c.esp + 0x14u);
    c.edx = uint32_t(int32_t(c.edx) >> 1u);
    c.eax = c.eax - 0x64u;
    c.edi = 0x5F3759DFu;
    c.edi = c.edi - c.edx;
    c.edx = c.eax;
    c.edx = uint32_t(int32_t(c.edx) >> 31u);
    W32(c.esp + 0x10u, c.edi);
    LoadSS(c, 1, R32(c.esp + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.edx = ~c.edx;
    c.edx = c.edx & c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2] = c.xmm[5];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.esp + c.ebp * 8 + 0x30u, c.xmm[2].u[0]);
    W32(c.esp + c.ebp * 8 + 0x2Cu, c.ecx);
    c.edi = c.esi;
    c.eax = c.ecx;
    c.ebp = c.ebp + 1u;
    CallAt(c, 0x001FA510, 0x0021371A);
    c.ecx = c.eax;
    if (c.ecx != 0) goto loc_00213637;
    if (int32_t(c.ebp) > int32_t(0x1u)) {
        Push(c, 0x1FA990u);
        Push(c, 0x8u);
        c.eax = c.esp + 0x34u;
        Push(c, c.ebp);
        Push(c, c.eax);
        CallAt(c, 0x001EF880, 0x0021373B);
        c.esp = c.esp + 0x10u;
    }
    c.edi = R32(c.esp + 0x138u);
loc_00213745:
    c.ecx = R32(c.edi + 0xFCu);
    c.esi = 0u;
    ua = c.ebp;
    W32(c.esp + 0x10u, c.ecx);
    if (int32_t(ua) <= 0) goto loc_002137CA;
    goto loc_00213760;
loc_00213760:
    c.ebx = R32(c.esp + c.esi * 8 + 0x2Cu);
    c.edx = R32(0x985378u);
    c.ecx = c.ebx;
    c.ecx = c.ecx - c.edx;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.eax = c.edx + c.edi * 1 + 0x850u;
    c.eax = R32(c.eax + 0x8u);
    if (c.eax != 0) {
        c.ecx = R32(0x98540Cu);
        c.eax = c.eax + 0x7D0u;
        if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002137B9;
    }
    c.eax = R32(c.edi + 0x82Cu);
    c.ecx = R32(c.edi + 0x828u);
    c.ebx = R32(c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.eax = c.edi;
    CallAt(c, 0x00210D10, 0x002137B9);
loc_002137B9:
    c.edx = R32(c.esp + 0x10u);
    if (R32(c.edi + 0xFCu) != c.edx) goto loc_002137CA;
    c.esi = c.esi + 1u;
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_00213760;
loc_002137CA:
    c.ebx = Pop(c);
loc_002137CB:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x124u;
    return Ret(c, 0x4);
}

// Actor_SelectEnemy (002185C0): the actor's best enemy chosen from those it knows
void Actor_SelectEnemy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x24u);
    c.eax = R32(c.ebx);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax != c.edi) {
        if ((R32(c.eax + 0x2A4u) & 0x10000000u) != 0) goto loc_00218782;
    }
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.esi);
    c.esi = 0x1u;
    W32(c.esp + 0x14u, c.edi);
    W32(c.esp + 0x18u, 0x2u);
    W32(c.esp + 0x1Cu, c.esi);
    W32(c.esp + 0x20u, c.edi);
    W32(c.esp + 0x24u, c.edi);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x14u);
    if (c.ecx == c.edi) goto loc_00218781;
    c.esi = c.esi << (c.ecx & 31);
    Push(c, c.ebp);
    W32(c.esp + 0x30u, 0x80000001u);
    W32(c.esp + 0x10u, c.edi);
    W32(c.esp + 0x14u, c.esi);
    CallAt(c, 0x001FA570, 0x00218629);
    c.ebp = c.eax;
    if (c.ebp == 0) goto loc_00218765;
loc_00218633:
    c.edi = R32(0x985378u);
    c.ecx = c.ebp;
    c.ecx = c.ecx - c.edi;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.ecx = R32(c.edx + c.ebx * 1 + 0x868u);
    ua = c.ecx;
    c.eax = c.edx + c.ebx * 1 + 0x850u;
    if (int32_t(ua) <= 0) goto loc_0021874C;
    c.ecx = R32(c.ebp);
    if ((uint32_t(R8(c.ecx + 0x2A4u)) & 0x2u) != 0) goto loc_0021874C;
    c.ecx = R32(c.ebp + 0x30u);
    if (c.ecx != 0) goto loc_0021874C;
    c.ecx = R32(c.ebx + 0x4u);
    if (R32(c.ecx + 0x4u) != 0x2u) goto loc_002186EA;
    if (c.ebp != R32(c.ecx + 0x3Cu)) goto loc_002186EA;
    c.ecx = R32(c.ebx);
    LoadSS(c, 2, R32(c.eax + 0x48u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x44u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x40u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x140u);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83ED4Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002186EA;
    c.esi = 0u;
    goto loc_00218708;
loc_002186EA:
    c.esi = R32(c.eax + 0x1Cu);
    c.ecx = R32(0x98540Cu);
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.esi) > int32_t(c.ecx)) ? 1u : 0u);
    c.esi = c.edx;
    if (c.esi == 0) goto loc_00218708;
    c.eax = R32(c.esp + 0x34u);
    if (c.eax == 0) goto loc_0021874C;
loc_00218708:
    Push(c, c.ebp);
    Push(c, c.ebx);
    CallAt(c, 0x002097B0, 0x0021870F);
    if (c.eax == 0x80000000u) goto loc_0021874C;
    if (int32_t(R32(c.esp + 0x30u)) < int32_t(c.eax)) goto loc_00218730;
    c.ecx = R32(c.esp + 0x34u);
    if (c.ecx != 0) {
        if (c.esi == 0) goto loc_00218730;
    }
    if (c.ebp != R32(c.ebx + 0x12A0u)) goto loc_0021874C;
loc_00218730:
    ua = c.ebp; ub = R32(c.ebx + 0x12A0u);
    W32(c.esp + 0x30u, 0x7FFFFFFEu);
    if (ua != ub) {
        W32(c.esp + 0x30u, c.eax);
    }
    W32(c.esp + 0x10u, c.ebp);
    W32(c.esp + 0x34u, c.esi);
loc_0021874C:
    c.edi = R32(c.esp + 0x14u);
    c.eax = c.ebp;
    CallAt(c, 0x001FA510, 0x00218757);
    c.ebp = c.eax;
    if (c.ebp != 0) goto loc_00218633;
    c.edi = R32(c.esp + 0x10u);
loc_00218765:
    c.ecx = R32(c.ebx + 0x4u);
    ua = c.edi; ub = R32(c.ecx + 0x3Cu);
    c.ebp = Pop(c);
    if (ua != ub) {
        W32(c.ebx + 0x818u, 0x0u);
    }
    Push(c, 0x1u);
    c.edx = c.edi;
    CallAt(c, 0x002184F0, 0x00218781);
loc_00218781:
    c.esi = Pop(c);
loc_00218782:
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0x8);
}

// Actor_FaceNearestEnemyRoute (002196D0): the actor turned towards the route to its nearest enemy
void Actor_FaceNearestEnemyRoute(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x20u;
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x30u);
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x4u);
    c.ebp = 0u;
    c.esi = 0x1u;
    W32(c.esp + 0x18u, c.ebp);
    W32(c.esp + 0x1Cu, 0x2u);
    W32(c.esp + 0x20u, c.esi);
    W32(c.esp + 0x24u, c.ebp);
    W32(c.esp + 0x28u, c.ebp);
    c.ecx = R32(c.esp + c.eax * 4 + 0x18u);
    if (c.ecx == c.ebp) goto loc_0021988F;
    LoadSS(c, 4, R32(0x82EED0u));
    c.esi = c.esi << (c.ecx & 31);
    CallAt(c, 0x001FA570, 0x0021971A);
    if (c.eax == c.ebp) goto loc_0021988F;
    LoadSS(c, 5, R32(0x83EC24u));
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    c.ecx = c.ecx;
loc_00219730:
    c.ecx = R32(c.eax);
    LoadSS(c, 0, R32(c.ecx + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);
    LoadSS(c, 2, R32(c.ecx + 0x148u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);
    LoadSS(c, 1, R32(c.ecx + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);
    c.edx = R32(c.ecx + 0x23Cu);
    ua = c.edx;
    c.xmm[3] = c.xmm[0];
    c.xmm[0] = c.xmm[2];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[1] = c.xmm[3];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (ua != 0) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    }
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {
        c.xmm[4] = c.xmm[0];
        c.ebp = c.eax;
    }
    c.edi = c.esi;
    CallAt(c, 0x001FA510, 0x002197A1);
    if (c.eax != 0) goto loc_00219730;
    if (c.ebp == 0) goto loc_0021988E;
    c.ecx = R32(c.esp + 0x34u);
    c.eax = R32(c.ecx + 0x4u);
    Push(c, c.ebp);
    Push(c, c.eax);
    c.ebx = 0u;
    CallAt(c, 0x00218890, 0x002197BD);
    if (c.eax == 0) goto loc_0021988E;
    c.edx = R32(c.esp + 0x34u);
    c.ecx = R32(c.edx);
    LoadSS(c, 2, R32(c.eax + 0x4Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x44u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x140u);
    W32(c.esp + 0x18u, c.xmm[2].u[0]);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB20u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (!(fa >= fb)) goto loc_0021988E;
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x10u;
    CallAt(c, 0x002A0850, 0x0021982C);
    LoadSS(c, 1, R32(0x83EBD8u));
    LoadSS(c, 0, R32(c.esp + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EAFCu);
    LoadSS(c, 2, R32(c.esp + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));
    LoadSS(c, 2, R32(0x83EBD4u));
    c.eax = c.eax & 0xFFFFu;
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[3].f[0] = float(int32_t(c.eax));
    c.eax = R32(c.esp + 0x38u);
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    W32(c.eax + 0x4u, c.xmm[3].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
loc_0021988E:
    c.ebx = Pop(c);
loc_0021988F:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c, 0x8);
}

// Actor_FindPathToNode (00219E60): the actor's path to a path node (in: EBX)
void Actor_FindPathToNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x61Cu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x624u);
    Push(c, c.edi);
    c.eax = c.esp + 0x60u;
    c.ecx = 0x20u;
    goto loc_00219E80;
loc_00219E80:
    W16(c.eax, uint16_t(0x0u));
    c.eax = c.eax + 0x1Cu;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_00219E80;
    c.edi = 0u;
    c.eax = 0u;
    ua = uint32_t(R16(c.ebx + 0x740u)); ub = (c.edi & 0xFFFF);
    W32(c.esp + 0x3D4u, c.edi);
    SetLow8(c.eax, (int16_t(ua) > int16_t(ub)) ? 1u : 0u);
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);
    if (ua != ub) {
        c.eax = R32(c.esp + 0x62Cu);
        Push(c, c.eax);
        c.ecx = c.ebp + 0x44u;
        c.eax = c.ebx + 0x3C0u;
        CallAt(c, 0x001FCE60, 0x00219EBE);
        if (c.eax == 0) {
            c.edi = Pop(c);
            c.eax = 0x1u;
            c.ebp = Pop(c);
            c.esp = c.esp + 0x61Cu;
            return Ret(c, 0x10);
        }
        c.ecx = c.esp + 0x48u;
        W32(c.esp + 0xCu, c.ecx);
        goto loc_00219EE6;
    }
    c.edx = c.ebx + 0x3C0u;
    W32(c.esp + 0xCu, c.edx);
loc_00219EE6:
    ua = R32(c.esp + 0x630u); ub = c.edi;
    Push(c, c.esi);
    if (ua != ub) {
        c.esi = c.esp + 0x1Cu;
        c.edx = c.esp + 0x2Cu;
        c.ecx = c.ebx;
        CallAt(c, 0x001FA6E0, 0x00219EFF);
        c.esi = c.eax;
        W32(c.esp + 0xCu, c.esi);
        goto loc_00219F0D;
    }
    W32(c.esp + 0xCu, c.edi);
    c.esi = c.edi;
loc_00219F0D:
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x4u);
    Push(c, 0x43400000u);
    Push(c, 0x1u);
    Push(c, c.esi);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    c.ecx = c.esp + 0x40u;
    Push(c, c.ecx);
    CallAt(c, 0x002095C0, 0x00219F28);
    c.edi = c.eax;
    if (c.edi != 0) goto loc_00219F3C;
loc_00219F2E:
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x61Cu;
    return Ret(c, 0x10);
loc_00219F3C:
    if ((uint32_t(R8(c.ebp + 0x2Cu)) & 0x1u) != 0) {
        c.edx = c.esp + 0x18u;
        Push(c, c.edx);
        Push(c, 0x0u);
        Push(c, 0x0u);
        Push(c, 0x0u);
        c.eax = c.esp + 0x438u;
        Push(c, 0x43400000u);
        Push(c, c.eax);
        c.esi = c.ebp + 0x44u;
        c.eax = 0xFFFFFFFEu;
        c.ecx = 0x40u;
        CallAt(c, 0x002EA820, 0x00219F6C);
        c.ebp = c.eax;
        c.esp = c.esp + 0x18u;
        if (c.ebp == 0) goto loc_00219F2E;
        c.esi = R32(c.esp + 0xCu);
    }
    c.eax = R32(c.esp + 0x14u);
    if (c.eax != 0) {
        c.edx = c.esp + 0x4Cu;
        c.eax = c.ebx;
        CallAt(c, 0x001FBDA0, 0x00219F8C);
    }
    c.eax = R32(c.ebx);
    c.eax = c.eax + 0x140u;
    if (c.esi != 0) {
        c.ecx = R32(c.esp + 0x638u);
        Push(c, c.ecx);
        c.ecx = R32(c.ebx + 0x4u);
        c.edx = c.ebp + 0x44u;
        Push(c, c.edx);
        c.edx = R32(c.ecx + 0x4u);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x1Cu);
        Push(c, c.edi);
        Push(c, c.edx);
        c.edx = c.esi;
        Push(c, c.eax);
        c.esi = c.esp + 0x34u;
        c.ecx = c.esp + 0x44u;
        c.edi = c.ebp;
        CallAt(c, 0x00219180, 0x00219FC2);
        goto loc_00219FF1;
    }
    c.edx = R32(c.esp + 0x638u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = R32(c.ebx + 0x4u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, 0x1u);
    W32(c.esp + 0x18u, c.ebp);
    c.ebp = c.ebp + 0x44u;
    Push(c, c.ebp);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x001FDA90, 0x00219FEE);
    c.esp = c.esp + 0x20u;
loc_00219FF1:
    c.ecx = R32(c.esp + 0x10u);
    if (int16_t(uint32_t(R16(c.ecx + 0x380u))) <= int16_t(0x0u)) goto loc_00219F2E;
    c.eax = R32(c.esp + 0x14u);
    if (c.eax != 0) {
        c.eax = c.esp + 0x4Cu;
        c.edx = c.ebx;
        CallAt(c, 0x001FBD60, 0x0021A016);
    }
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x61Cu;
    return Ret(c, 0x10);
}

// Actor_FindPath (0021A030): the actor's path to a point (in: EAX)
void Actor_FindPath(X86Context& c) {
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x3Cu);
    Push(c, c.esi);
    c.ebx = c.eax;
    c.eax = R32(c.ebp);
    c.ecx = R32(c.eax + 0x3CCu);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.ecx != c.edi) {
        c.esi = c.ebp + 0x3C0u;
        c.ebx = c.eax + 0x140u;
        CallAt(c, 0x001FEE70, 0x0021A05D);
        W16(c.esi + 0x380u, uint16_t((c.edi & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.edi & 0xFFFF)));
        W32(c.ebp + 0x7C4u, c.edi);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x30u;
        return Ret(c, 0x14);
    }
    c.eax = R32(c.ebp + 0x4u);
    W16(c.eax + 0x46u, uint16_t((c.edi & 0xFFFF)));
    if (int16_t(uint32_t(R16(c.ebp + 0x740u))) > int16_t((c.edi & 0xFFFF))) {
        c.ecx = R32(c.esp + 0x4Cu);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x4Cu);
        c.eax = c.ebp + 0x3C0u;
        CallAt(c, 0x001FCE60, 0x0021A09F);
        if (c.eax == 0) goto loc_0021A16A;
        c.edi = c.ebp;
        CallAt(c, 0x001FFDB0, 0x0021A0AE);
        c.edi = 0u;
    }
    if (R32(c.esp + 0x50u) != c.edi) {
        c.esi = c.esp + 0x10u;
        c.edx = c.esp + 0x20u;
        c.ecx = c.ebp;
        CallAt(c, 0x001FA6E0, 0x0021A0C5);
        c.esi = c.eax;
        goto loc_0021A0CB;
    }
    c.esi = 0u;
loc_0021A0CB:
    c.ecx = R32(c.ebp + 0x77Cu);
    c.eax = 0u;
    if ((((c.ecx >> 8) & 0xFF) & 0x1u) != 0) {
        c.eax = 0x1u;
    }
    if (c.ebx == c.edi) {
        c.edi = R32(c.ebp + 0x4u);
        Push(c, c.eax);
        Push(c, 0x43400000u);
        Push(c, 0x1u);
        Push(c, c.esi);
        c.edx = c.esp + 0x20u;
        Push(c, c.edx);
        c.eax = c.esp + 0x34u;
        Push(c, c.eax);
        CallAt(c, 0x002095C0, 0x0021A0FC);
        c.ebx = c.eax;
        if (c.ebx == 0) goto loc_0021A16A;
        c.edi = 0u;
    }
    if (c.esi != c.edi) {
        c.ecx = R32(c.esp + 0x54u);
        c.eax = R32(c.ebp);
        Push(c, c.ecx);
        c.ecx = R32(c.ebp + 0x4u);
        c.edx = c.esp + 0x24u;
        Push(c, c.edx);
        c.edx = R32(c.ecx + 0x4u);
        c.ecx = R32(c.esp + 0x50u);
        c.eax = c.eax + 0x140u;
        Push(c, c.eax);
        Push(c, c.ebx);
        Push(c, c.edx);
        c.ebp = c.ebp + 0x3C0u;
        Push(c, c.ebp);
        c.eax = c.esi;
        c.ebx = c.esp + 0x28u;
        CallAt(c, 0x00219230, 0x0021A139);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x30u;
        return Ret(c, 0x14);
    }
    c.ecx = R32(c.ebp);
    c.eax = R32(c.esp + 0x54u);
    c.edx = R32(c.ebp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x4u);
    c.ecx = c.ecx + 0x140u;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x58u);
    c.ebp = c.ebp + 0x3C0u;
    Push(c, c.ebp);
    CallAt(c, 0x0020C820, 0x0021A16A);
loc_0021A16A:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
}

// Actor_Grenade_TakeCover (0021AC70): grenade reaction: run to cover from the grenade (in: ECX, EDI, EAX)
void Actor_Grenade_TakeCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = uint32_t(R16(c.edi + 0x740u)); ub = (c.ebx & 0xFFFF);
    Push(c, c.esi);
    if (int16_t(ua) > int16_t(ub)) goto loc_0021AD6D;
    c.edx = R32(c.edi + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));
    if ((c.eax & 0xFFFF) != (c.ebx & 0xFFFF)) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021AC98;
    }
    c.eax = 0u;
    goto loc_0021ACC4;
loc_0021AC98:
    c.esi = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == c.ebx) {
        c.eax = 0u;
        goto loc_0021ACC4;
    }
    c.esi = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
loc_0021ACC4:
    c.edx = R32(c.edx + 0x3Cu);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = c.edi;
    CallAt(c, 0x002038B0, 0x0021ACD4);
    if (c.eax != 0) {
        c.eax = R32(c.esp + 0x8u);
        W32(c.edi + 0x820u, c.eax);
        goto loc_0021ACEA;
    }
    W32(c.edi + 0x820u, c.ebx);
loc_0021ACEA:
    if (R32(c.edi + 0x820u) == c.ebx) goto loc_0021AD32;
    c.ecx = R32(c.edi);
    c.ecx = c.ecx + 0x140u;
    c.edx = c.edi;
    CallAt(c, 0x0020C9C0, 0x0021AD01);
    if (c.eax == 0) goto loc_0021AD32;
    W32(c.edi + 0x28u, 0x25Cu);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    c.eax = c.edi;
    W32(c.edi + 0x34u, c.edx);
    CallAt(c, 0x00204F80, 0x0021AD2C);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021AD32:
    W32(c.edi + 0x28u, 0x25Au);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.edi + 0x2Cu, c.eax);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x1F5u;
    c.esi = 0x987BC8u;
    c.eax = c.edi;
    W32(c.edi + 0x34u, c.ecx);
    W32(c.edi + 0x12Cu, 0x1u);
    CallAt(c, 0x00203DE0, 0x0021AD67);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021AD6D:
    Push(c, c.ebx);
    c.eax = c.edi;
    W32(c.edi + 0x12Cu, 0x4u);
    W8(c.edi + 0x7DFu, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x7C0u, c.ebx);
    CallAt(c, 0x00214C80, 0x0021AD8B);
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;
    if (ua == ub) goto loc_0021ADEE;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021ADE0;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021ADA1;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021ADA1);
loc_0021ADA1:
    if (R32(c.edi + 0x1390u) == c.ebx) {
        if (R32(c.edi + 0x7C8u) == c.ebx) goto loc_0021ADDA;
    }
    c.ebx = R32(c.edi);
    c.esi = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x0021ADC4);
    c.eax = 0u;
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
    W32(c.edi + 0x7C4u, c.eax);
loc_0021ADDA:
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021ADE0:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021ADEC);
    goto loc_0021ADA1;
loc_0021ADEE:
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A10, 0x0021ADFA);
    goto loc_0021ADA1;
}

// Actor_Exposed_MoveToGoalStart (0021B220): exposed state: start moving to the goal (in: EDI, EAX)
void Actor_Exposed_MoveToGoalStart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R16(c.edi + 0x740u)); ub = 0x0u;
    Push(c, c.esi);
    if (int16_t(ua) <= int16_t(ub)) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x7DFu)));
        ua = (c.eax & 0xFF);
        W32(c.edi + 0x12Cu, 0x1u);
        if (ua == 0) {
            Push(c, 0x1u);
            Push(c, 0x1u);
            Push(c, 0x0u);
            c.eax = c.edi;
            CallAt(c, 0x0021A180, 0x0021B24C);
            if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021B338;
        }
        c.eax = c.edi;
        CallAt(c, 0x001FB5C0, 0x0021B261);
        c.eax = 0x1u;
        c.esi = c.edi;
        CallAt(c, 0x00201380, 0x0021B26D);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.esi = R32(c.edi + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));
    ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.esi + 0x50u));
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = c.esi + 0x50u;
    if (ua == ub) goto loc_0021B2B1;
    c.eax = c.ebp;
    CallAt(c, 0x00014480, 0x0021B28A);
    if ((c.eax & 0xFF) == 0) goto loc_0021B2B1;
    Push(c, c.esi);
    c.eax = c.ebp;
    CallAt(c, 0x002BA010, 0x0021B296);
    c.ebx = c.eax;
    CallAt(c, 0x002B1240, 0x0021B29D);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_0021B2B1;
    c.ecx = 0u;
    SetLow16(c.ecx, uint32_t(R16(c.ebp)));
    Push(c, c.ecx);
    Push(c, c.esi);
    CallAt(c, 0x00200960, 0x0021B2B1);
loc_0021B2B1:
    Push(c, 0x1u);
    c.eax = c.edi;
    W32(c.edi + 0x12Cu, 0x4u);
    W32(c.edi + 0x7C0u, 0x0u);
    CallAt(c, 0x00214C80, 0x0021B2CE);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua == ub) goto loc_0021B34D;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021B33F;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021B2E5;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021B2E5);
loc_0021B2E5:
    c.eax = R32(c.edi + 0x1390u);
    if (c.eax != 0) {
        c.ebx = R32(c.edi);
        c.esi = c.edi + 0x3C0u;
        c.ebx = c.ebx + 0x140u;
        CallAt(c, 0x001FEE70, 0x0021B302);
        c.eax = 0u;
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
        W32(c.edi + 0x7C4u, c.eax);
    }
    W32(c.edi + 0x28u, 0xD7u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    c.ebp = Pop(c);
    W32(c.edi + 0x34u, c.eax);
    c.ebx = Pop(c);
loc_0021B338:
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021B33F:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021B34B);
    goto loc_0021B2E5;
loc_0021B34D:
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A10, 0x0021B359);
    goto loc_0021B2E5;
}

// Actor_AnimScripted_Think (0021B6D0): the actor's think while a scripted anim plays (in: ECX)
void Actor_AnimScripted_Think(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    Push(c, c.edi);
    W32(c.esi + 0x13E8u, 0x83D384u);
    W32(c.esi + 0x254u, 0x987BA8u);
    W32(c.esi + 0x27Cu, 0x4u);
    W8(c.esi + 0x285u, uint8_t(0x1u));
    CallAt(c, 0x00205DD0, 0x0021B6FE);
    c.ecx = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021B865;
    c.edi = R32(c.eax * 8 + 0x8DD22Cu);
    c.edx = c.ecx;
    c.edx = c.edx >> 8u;
    if (c.edx != c.edi) goto loc_0021B865;
    c.edx = R32(c.eax * 8 + 0x8DD228u);
    if (c.edx == 0) goto loc_0021B865;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021B865;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_0021B865;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_0021B865;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax == 0) goto loc_0021B865;
    c.edi = R32(c.esi);
    CallAt(c, 0x00255050, 0x0021B786);
    c.eax = R32(c.edi + 0x3D4u);
    if (c.eax == 0) {
        c.eax = c.esi;
        CallAt(c, 0x002000E0, 0x0021B797);
        c.edi = Pop(c);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.esi + 0x12A0u);
    if (c.ecx != 0) {
        CallAt(c, 0x00200050, 0x0021B7AB);
    }
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x0021B7B1);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0021B7B9);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    LoadSS(c, 1, R32(c.edi + 0x150u));
    LoadSS(c, 2, R32(0x83EBD8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    LoadSS(c, 1, R32(0x83EBD4u));
    c.eax = c.eax & 0xFFFFu;
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[3].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    W32(c.esi + 0x134u, c.xmm[0].u[0]);
    W32(c.esi + 0x138u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];
    W32(c.esi + 0x130u, c.xmm[3].u[0]);
    W32(c.esi + 0x2A8u, c.xmm[0].u[0]);
    W32(c.esi + 0x2A4u, c.xmm[0].u[0]);
    W32(c.esi + 0x2A0u, c.xmm[0].u[0]);
    c.eax = R32(c.esi);
    W32(c.esi + 0x2CCu, c.xmm[0].u[0]);
    W32(c.esi + 0x2C8u, c.xmm[0].u[0]);
    W32(c.esi + 0x2C4u, c.xmm[0].u[0]);
    c.esi = c.eax + 0x140u;
    Push(c, c.eax);
    CallAt(c, 0x00207780, 0x0021B85D);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021B865:
    c.edx = R32(c.esi + 0xBCu);
    if (R32(c.esi + c.edx * 4 + 0xA4u) == 0xAu) {
        c.eax = R32(c.esi + 0xA0u);
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
        c.ecx = R32(c.esi + 0xA0u);
        W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);
        c.ecx = R32(c.esi + 0xA0u);
        c.ecx = c.ecx + 1u;
        c.eax = c.esi;
        W32(c.esi + 0xA0u, c.ecx);
        CallAt(c, 0x001FD860, 0x0021B8A5);
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
    }
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_UpdateBlockingPairs (0021BAE0): the pairs of actors that block each other updated (in: ESI)
void Actor_UpdateBlockingPairs(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.esi | 0xFFFFFFFFu;
    CallAt(c, 0x001FC0C0, 0x0021BAEF);
    c.ebx = c.eax;
    if (c.ebx == 0) goto loc_0021BBF1;
    LoadSS(c, 5, R32(0x830C1Cu));
    Push(c, c.edi);
loc_0021BB02:
    c.edi = R32(c.ebx);
    if (c.edi == 0) goto loc_0021BBDC;
    LoadSS(c, 3, R32(c.edi + 0x140u));
    LoadSS(c, 4, R32(c.edi + 0x144u));
    c.edx = 0x985384u;
loc_0021BB21:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021BB42;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021BB42;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021BB52;
loc_0021BB42:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021BB21;
    goto loc_0021BBDC;
loc_0021BB52:
    c.esi = c.eax;
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_0021BB98;
    if (c.eax == c.edi) goto loc_0021BB98;
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[2] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    c.xmm[0] = c.xmm[1];
    c.xmm[1] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) goto loc_0021BB98;
    Push(c, c.esi);
    c.ecx = c.ebp;
    CallAt(c, 0x001FD500, 0x0021BB98);
loc_0021BB98:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0021BBDC;
    c.edx = c.eax * 4 + 0x985384u;
    c.esp = c.esp;
loc_0021BBB0:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021BBD1;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021BBD1;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021BB52;
loc_0021BBD1:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021BBB0;
loc_0021BBDC:
    c.esi = c.esi | 0xFFFFFFFFu;
    c.eax = c.ebx;
    CallAt(c, 0x001FC060, 0x0021BBE6);
    c.ebx = c.eax;
    if (c.ebx != 0) goto loc_0021BB02;
    c.edi = Pop(c);
loc_0021BBF1:
    Push(c, c.ebp);
    CallAt(c, 0x0021B8B0, 0x0021BBF7);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Actor_ChooseIdleOrient (0021BC00): the direction the actor faces when idle (in: EAX)
void Actor_ChooseIdleOrient(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    if (c.eax == 0) {
        c.ecx = R32(c.esp + 0x20u);
        Push(c, c.ecx);
        Push(c, c.esi);
        CallAt(c, 0x002196D0, 0x0021BC1B);
        c.esi = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c, 0x4);
    }
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(0x985378u);
    c.eax = c.eax - c.ebp;
    c.ecx = c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.esi * 1 + 0x850u)));
    ua = (c.ecx & 0xFF);
    c.eax = c.edx + c.esi * 1 + 0x850u;
    Push(c, c.edi);
    if (ua != 0) goto loc_0021BD38;
    c.ecx = R32(0x98540Cu);
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x780u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ED04u);
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0021BD38;
    c.ecx = c.ecx - R32(c.eax + 0x8u);
    if (int32_t(c.ecx) <= int32_t(0x1F4u)) goto loc_0021BD38;
    c.edi = R32(c.esi + 0x4u);
    c.ebx = R32(c.edi + 0x3Cu);
    c.ecx = c.ebx;
    c.ecx = c.ecx - c.ebp;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    Push(c, c.ebx);
    c.eax = c.eax + c.esi * 1 + 0x850u;
    Push(c, c.edi);
    c.ebx = c.eax;
    CallAt(c, 0x00218890, 0x0021BCBF);
    if (c.eax == 0) goto loc_0021BD38;
    c.esi = R32(c.esi);
    LoadSS(c, 2, R32(c.eax + 0x4Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x44u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp + 0x18u, c.xmm[2].u[0]);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB20u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (!(fa >= fb)) goto loc_0021BE17;
    c.ebx = R32(c.esp + 0x2Cu);
    c.ecx = R32(c.ebx + 0x10u);
    Push(c, c.ecx);
    c.esi = c.esp + 0x14u;
    CallAt(c, 0x00204850, 0x0021BD2E);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x4);
loc_0021BD38:
    c.edx = R32(c.esi + 0x4u);
    c.eax = R32(c.edx + 0x3Cu);
    c.eax = R32(c.eax);
    c.esi = R32(c.esi);
    LoadSS(c, 2, R32(c.eax + 0x148u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp + 0x18u, c.xmm[2].u[0]);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB20u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (!(fa >= fb)) goto loc_0021BE17;
    c.ebx = R32(c.esp + 0x2Cu);
    LoadSS(c, 0, R32(c.ebx + 0x10u));
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x10u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    CallAt(c, 0x002A0850, 0x0021BDBB);
    LoadSS(c, 1, R32(0x83EBD8u));
    LoadSS(c, 0, R32(c.esp + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x2Cu);
    LoadSS(c, 2, R32(c.esp + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));
    LoadSS(c, 2, R32(0x83EBD4u));
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.eax & 0xFFFFu;
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[3].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    W32(c.ebx + 0x4u, c.xmm[3].u[0]);
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);
loc_0021BE17:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x4);
}

// Actor_Exposed_CheckMoveToGoal (0021C700): exposed state: whether to move to the goal now (in: ECX, EAX)
void Actor_Exposed_CheckMoveToGoal(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x28u);
    if (c.eax != 0xD7u) {
        if (c.eax != 0xD6u) goto loc_0021C772;
    }
    c.esi = R32(c.edi + 0x4u);
    Push(c, c.ebp);
    c.ebp = c.esi + 0x50u;
    c.eax = c.ebp;
    CallAt(c, 0x00014480, 0x0021C724);
    if ((c.eax & 0xFF) == 0) goto loc_0021C771;
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));
    if ((c.eax & 0xFFFF) == uint32_t(R16(c.ebp))) goto loc_0021C771;
    W16(c.esp + 0xCu, uint16_t(0x0u));
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.esi);
    CallAt(c, 0x00200960, 0x0021C744);
    W32(c.edi + 0x28u, 0xC8u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    W32(c.edi + 0x34u, c.eax);
    W32(c.edi + 0x7D0u, 0x0u);
    CallAt(c, 0x001FFDB0, 0x0021C771);
loc_0021C771:
    c.ebp = Pop(c);
loc_0021C772:
    c.eax = R32(0x98540Cu);
    if (int32_t(c.eax) <= int32_t(R32(c.edi + 0x7D0u))) goto loc_0021C807;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021C807;
    if (c.eax == R32(c.edi + 0x1360u)) {
        c.eax = c.eax + 0x32u;
        goto loc_0021C79F;
    }
    c.eax = c.eax + 0xBB7u;
loc_0021C79F:
    W32(c.edi + 0x7D0u, c.eax);
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x7DFu)));
    if ((c.eax & 0xFF) != 0) goto loc_0021C7CD;
    Push(c, 0x1u);
    Push(c, 0x1u);
    Push(c, 0x0u);
    c.eax = c.edi;
    CallAt(c, 0x0021A180, 0x0021C7BC);
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) goto loc_0021C7CD;
    c.eax = 0x1u;
    goto loc_0021C7CF;
loc_0021C7CD:
    c.eax = 0u;
loc_0021C7CF:
    c.eax = c.eax - 1u;
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) goto loc_0021C807;
        c.esi = 0x1u;
        c.eax = c.edi;
        CallAt(c, 0x00200110, 0x0021C7E1);
        c.edi = Pop(c);
        c.eax = c.esi;
        c.esi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    W32(c.edi + 0x28u, 0xD6u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
loc_0021C807:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_Grenade_ClaimBestCover (0021C810): the best cover node from a grenade claimed
void Actor_Grenade_ClaimBestCover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    c.eax = R32(c.ebp + 0x818u);
    ua = c.eax;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) goto loc_0021C995;
loc_0021C826:
    c.esi = R32(c.ebp + 0x818u);
    c.esi = c.esi - 1u;
    c.eax = c.esi;
    W32(c.ebp + 0x818u, c.esi);
    c.esi = R32(c.ebp + c.eax * 4 + 0x7F0u);
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x0021B390, 0x0021C844);
    if (c.eax != 0) goto loc_0021C99E;
    c.ebx = R32(c.ebp + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.esi)));
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ebx + 0x48u))) goto loc_0021C95F;
    if (uint32_t(R16(c.ebx + 0x48u)) == 0x0u) goto loc_0021C95F;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    ua = (c.eax & 0xFFFF);
    c.edi = R32(0x95F4F4u);
    if (ua == 0) goto loc_0021C8E4;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021C8E4;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0021C8E4;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);
    if (ua == 0) goto loc_0021C8E4;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021C8B7;
    }
    c.eax = 0u;
    goto loc_0021C8DD;
loc_0021C8B7:
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.ecx = (c.edx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.eax = 0u;
        goto loc_0021C8DD;
    }
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
loc_0021C8DD:
    c.edx = c.eax;
    CallAt(c, 0x002BA1C0, 0x0021C8E4);
loc_0021C8E4:
    W16(c.ebx + 0x48u, uint16_t(0x0u));
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_0021C95F;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021C95F;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0021C95F;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);
    if (ua == 0) goto loc_0021C95F;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021C934;
    }
    c.ecx = 0u;
    goto loc_0021C958;
loc_0021C934:
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.ecx = (c.edx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0021C958;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    c.ecx = c.eax;
loc_0021C958:
    c.eax = c.ebx;
    CallAt(c, 0x002BA360, 0x0021C95F);
loc_0021C95F:
    c.eax = R32(c.ebp + 0x4u);
    if (R32(c.esi + 0x4u) != c.eax) {
        c.edx = R32(c.eax + 0x4u);
        c.ecx = R32(0x98540Cu);
        if (int32_t(c.ecx) <= int32_t(R32(c.esi + c.edx * 4 + 0x8u))) goto loc_0021C987;
        if (int32_t(c.ecx) <= int32_t(R32(c.esi + 0x8u))) goto loc_0021C987;
    }
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002BA0D0, 0x0021C984);
    c.esp = c.esp + 0x4u;
loc_0021C987:
    c.eax = R32(c.ebp + 0x818u);
    if (c.eax != 0) goto loc_0021C826;
loc_0021C995:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_0021C99E:
    c.edx = R32(c.ebp + 0x4u);
    c.ecx = 0u;
    SetLow16(c.ecx, uint32_t(R16(c.esi)));
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00200960, 0x0021C9AD);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.ebp + 0x818u, 0x0u);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Actor_FindNearbyCoverNode (0021C9D0): a cover node near the actor (in: ECX, EAX)
void Actor_FindNearbyCoverNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.edx = R32(0x98540Cu);
    Push(c, c.ebx);
    c.ebx = c.ecx;
    ua = uint32_t(R16(c.ebx + 0x740u)); ub = 0x0u;
    Push(c, c.esi);
    c.esi = c.eax;
    if (int16_t(ua) > int16_t(ub)) goto loc_0021CA38;
    c.ecx = R32(c.ebx + 0x39Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0021CA20;
    Push(c, c.ebp);
    c.ebp = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.ebp;
    c.ebp = Pop(c);
    if (ua != ub) goto loc_0021CA20;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0021CA20;
    c.ecx = R32(c.eax + 0x244u);
    if (c.ecx != 0) goto loc_0021CA28;
loc_0021CA20:
    if (int32_t(c.edx) >= int32_t(R32(c.ebx + 0x7C0u))) goto loc_0021CA38;
loc_0021CA28:
    c.esi = Pop(c);
    W32(c.ebx + 0x818u, 0x0u);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021CA38:
    c.eax = R32(c.ebx + 0x818u);
    if (c.eax == 0) {
        if (c.esi == 0xFFFFFFFFu) goto loc_0021CB29;
        c.edx = c.edx - R32(c.ebx + 0x81Cu);
        if (int32_t(c.edx) < int32_t(c.esi)) goto loc_0021CB29;
        c.eax = R32(c.ebx);
        c.ecx = R32(c.eax + 0x140u);
        W32(c.ebx + 0x1350u, c.ecx);
        c.edx = R32(c.eax + 0x144u);
        W32(c.ebx + 0x1354u, c.edx);
        c.eax = R32(c.eax + 0x148u);
        Push(c, 0x201640u);
        W32(c.ebx + 0x1358u, c.eax);
        c.eax = R32(c.ebx + 0x4u);
        c.ecx = R32(c.eax + 0x18u);
        Push(c, 0x0u);
        Push(c, 0x42A00000u);
        c.eax = c.eax + 0xCu;
        Push(c, c.ecx);
        Push(c, c.eax);
        c.eax = 0x1FFCu;
        CallAt(c, 0x001FFE10, 0x0021CAA0);
        c.edx = R32(0x98540Cu);
    }
    c.eax = R32(c.ebx + 0x818u);
    ua = c.eax;
    W32(c.ebx + 0x81Cu, c.edx);
    if (ua == 0) goto loc_0021CB29;
    c.eax = c.eax - 1u;
    W32(c.ebx + 0x818u, c.eax);
    c.esi = R32(c.ebx + c.eax * 4 + 0x7F0u);
    Push(c, c.ebx);
    c.eax = c.esi;
    CallAt(c, 0x0021B390, 0x0021CACC);
    ua = c.eax;
    c.eax = R32(c.ebx + 0x4u);
    if (ua != 0) {
        c.edx = 0u;
        SetLow16(c.edx, uint32_t(R16(c.esi)));
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x00200960, 0x0021CADF);
        c.esi = Pop(c);
        W32(c.ebx + 0x818u, 0x0u);
        c.eax = 0x1u;
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    SetLow16(c.ecx, uint32_t(R16(c.esi)));
    if ((c.ecx & 0xFFFF) == uint32_t(R16(c.eax + 0x48u))) {
        W16(c.esp + 0x8u, uint16_t(0x0u));
        c.edx = R32(c.esp + 0x8u);
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x00200960, 0x0021CB0D);
    }
    c.ebx = R32(c.ebx + 0x4u);
    c.ecx = c.ebx;
    c.eax = c.esi;
    CallAt(c, 0x002B1210, 0x0021CB19);
    if (c.eax == 0) goto loc_0021CB29;
    c.eax = R32(c.ebx + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002BA0D0, 0x0021CB26);
    c.esp = c.esp + 0x4u;
loc_0021CB29:
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_Cover_FindBetterCover (0021D590): a better cover node than the actor's (in: ECX, EAX)
void Actor_Cover_FindBetterCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.ecx = R32(c.ebx + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x48u)));
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);
    if (ua == 0) goto loc_0021D6CD;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021D6CD;
    c.esi = R32(0x95F4F4u);
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.edx = (c.edx & 0xFFFF);
    c.edx = R32(c.esi + c.edx * 4 + 0x8u);
    if (c.edx == 0) goto loc_0021D6CD;
    c.esi = R32(c.edx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);
    if (ua == 0) goto loc_0021D6CD;
    c.eax = R32(c.ebx + 0x8u);
    if (R32(c.ebx + 0xA4u) != c.eax) goto loc_0021D6CD;
    if (c.eax != 0x1u) goto loc_0021D6CD;
    c.eax = R32(c.ecx + 0x3Cu);
    if (c.eax == 0) goto loc_0021D6CD;
    c.eax = R32(c.ecx + 0x18u);
    Push(c, c.edi);
    SetLow16(c.edi, uint32_t(R16(c.ecx + 0x48u)));
    Push(c, 0x201640u);
    Push(c, 0x201F60u);
    Push(c, 0x42A00000u);
    Push(c, c.eax);
    c.ecx = c.ecx + 0xCu;
    Push(c, c.ecx);
    c.eax = 0x1FFCu;
    CallAt(c, 0x001FFE10, 0x0021D62E);
    c.eax = R32(c.ebx + 0x818u);
    if (c.eax == 0) goto loc_0021D65C;
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x0021C9D0, 0x0021D641);
    if (c.eax != 0) goto loc_0021D65C;
loc_0021D645:
    c.eax = R32(c.ebx + 0x818u);
    if (c.eax == 0) goto loc_0021D65C;
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x0021C9D0, 0x0021D658);
    if (c.eax == 0) goto loc_0021D645;
loc_0021D65C:
    c.esi = R32(c.ebx + 0x4u);
    ua = uint32_t(R16(c.esi + 0x48u)); ub = (c.edi & 0xFFFF);
    c.eax = c.esi + 0x48u;
    c.edi = Pop(c);
    if (ua == ub) goto loc_0021D6A7;
    Push(c, 0x1u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x002BA010, 0x0021D674);
    Push(c, c.eax);
    CallAt(c, 0x00219E60, 0x0021D67A);
    if (c.eax == 0) goto loc_0021D69E;
    W32(c.ebx + 0x28u, 0x64u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.ebx + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.ebx + 0x34u, c.edx);
loc_0021D69E:
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021D6A7:
    CallAt(c, 0x002BA010, 0x0021D6AC);
    c.ecx = R32(c.esi + 0x3Cu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x00204610, 0x0021D6B7);
    c.eax = R32(c.ebx + 0x820u);
    if (c.eax != 0) goto loc_0021D69E;
    c.esi = 0x2u;
    c.eax = c.ebx;
    CallAt(c, 0x00200110, 0x0021D6CD);
loc_0021D6CD:
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_FinishSpawnAll (0021DFC0): the spawn of every new actor finished (in: ECX)
void Actor_FinishSpawnAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebp);
    c.ebp = R32(0x97D36Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0x97D370u;
    c.ebp = c.ebp * 4 + 0x97D370u;
    if (c.ebp == c.edi) goto loc_0021E085;
loc_0021DFE0:
    c.esi = R32(c.edi);
    if (c.esi == 0) goto loc_0021E07A;
    SetLow8(c.ecx, uint32_t(R8(c.esi)));
    if ((c.ecx & 0xFF) != 0xBu) {
        if ((c.ecx & 0xFF) != 0xCu) goto loc_0021E07A;
    }
    c.eax = R32(c.esi + 0x25Cu);
    if (c.eax != 0) {
        c.edx = c.eax + 0x6u;
        goto loc_0021E00B;
    }
    c.edx = 0u;
loc_0021E00B:
    if ((c.ecx & 0xFF) != 0xCu) goto loc_0021E07A;
    c.eax = R32(c.esi + 0x220u);
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = R32(0x95F638u);
        c.eax = R32(c.eax + 0x34u);
    }
    Push(c, 0x0u);
    W8(c.esp + 0x10u, uint8_t(0x0u));
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    c.ecx = R32(0x95F718u);
    c.edx = c.edx + 0x6u;
    Push(c, c.edx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    Push(c, c.ecx);
    c.edx = c.eax;
    CallAt(c, 0x0002BF80, 0x0021E046);
    c.edx = R32(c.esp + 0x10u);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax != 0) goto loc_0021E07A;
            W32(c.esi + 0x3B4u, 0x3u);
            goto loc_0021E07A;
        }
        W32(c.esi + 0x3B4u, 0x2u);
        goto loc_0021E07A;
    }
    W32(c.esi + 0x3B4u, 0x1u);
loc_0021E07A:
    c.edi = c.edi + 0x4u;
    if (c.edi != c.ebp) goto loc_0021DFE0;
loc_0021E085:
    c.edx = 0x985384u;
    c.ebx = c.ebx;
loc_0021E090:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021E0B1;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021E0B1;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021E0C3;
loc_0021E0B1:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021E090;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_0021E0C3:
    c.esi = c.eax;
    CallAt(c, 0x0021CCA0, 0x0021E0CA);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0021E10C;
    c.edx = c.eax * 4 + 0x985384u;
    c.edi = c.edi;
loc_0021E0E0:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021E101;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021E101;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021E0C3;
loc_0021E101:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021E0E0;
loc_0021E10C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Actor_Pain_Think (0021EBB0): the actor's think in pain (in: ECX, EDX)
void Actor_Pain_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.ecx = R32(c.edi + 0xC0u);
    W32(c.edi + 0x13E8u, 0x831F68u);
    c.eax = R32(0x98540Cu);
    c.ebx = 0u;
    ua = c.eax; ub = c.ecx;
    c.ebp = c.edx;
    if (int32_t(ua) <= int32_t(ub)) goto loc_0021EC49;
    c.ecx = R32(c.edi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021EC0E;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_0021EC0E;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == c.ebx) goto loc_0021EC0E;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax != c.ebx) goto loc_0021EC49;
loc_0021EC0E:
    c.ecx = R32(c.edi + 0xA0u);
    W32(c.edi + c.ecx * 8 + 0x38u, 0x3u);
    c.edx = R32(c.edi + 0xA0u);
    W32(c.edi + c.edx * 8 + 0x3Cu, c.ebx);
    c.ecx = R32(c.edi + 0xA0u);
    c.ecx = c.ecx + 1u;
    c.eax = c.edi;
    W32(c.edi + 0xA0u, c.ecx);
    CallAt(c, 0x001FD860, 0x0021EC3A);
    W32(c.edi + 0xBCu, R32(c.edi + 0xBCu) - 1u);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
loc_0021EC49:
    c.eax = R32(0x97A750u);
    Push(c, c.esi);
    c.esi = R32(c.edi);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0021EC57);
    c.ecx = R32(c.edi);
    if (R32(c.ecx + 0x374u) == c.ebx) goto loc_0021EC9C;
    c.edx = R32(0x98540Cu);
    c.edx = c.edx - R32(c.edi + 0xC0u);
    if (int32_t(c.edx) < int32_t(0x1F4u)) goto loc_0021EC9C;
    c.ecx = R32(c.edi + 0x4u);
    c.edx = R32(c.ecx);
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ebx);
    c.eax = c.edx + 0x140u;
    Push(c, c.eax);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x5u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x0021EC94);
    c.ecx = R32(c.edi);
    W32(c.ecx + 0x374u, c.ebx);
loc_0021EC9C:
    c.ecx = R32(c.edi + 0x12A0u);
    if (c.ecx != c.ebx) {
        c.esi = c.edi;
        CallAt(c, 0x00200050, 0x0021ECAD);
    }
    Push(c, c.edi);
    CallAt(c, 0x002135D0, 0x0021ECB3);
    Push(c, 0x1u);
    Push(c, c.edi);
    CallAt(c, 0x002185C0, 0x0021ECBB);
    c.esi = c.edi;
    W32(c.edi + 0x12Cu, 0x1u);
    W32(c.edi + 0x254u, 0x987B78u);
    W32(c.edi + 0x27Cu, 0x4u);
    W8(c.edi + 0x285u, uint8_t((c.ebx & 0xFF)));
    CallAt(c, 0x00205DD0, 0x0021ECE6);
    c.ebx = c.ebp;
    c.eax = c.edi;
    CallAt(c, 0x0021EA60, 0x0021ECEF);
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_Negotiation_Think (0021F010): the actor's think while it crosses a negotiation node (in: ECX, EDX)
void Actor_Negotiation_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.eax = R32(c.edi + 0x268u);
    ua = c.eax; ub = 0x1u;
    c.ebx = c.edx;
    c.ecx = 0x6u;
    if (ua == ub) {
        c.ecx = 0x4u;
        goto loc_0021F038;
    }
    if (c.eax != 0x3u) goto loc_0021F038;
    c.ecx = 0x5u;
loc_0021F038:
    c.eax = c.edi + 0x258u;
    W32(c.edi + 0x254u, c.eax);
    c.eax = R32(c.edi + 0x280u);
    if (c.eax != 0) {
        W32(c.edi + 0x27Cu, c.eax);
        goto loc_0021F05C;
    }
    W32(c.edi + 0x27Cu, c.ecx);
loc_0021F05C:
    c.esi = c.edi;
    W8(c.edi + 0x285u, uint8_t(0x1u));
    CallAt(c, 0x00205DD0, 0x0021F06A);
    c.ecx = R32(c.edi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F109;
    c.esi = R32(c.eax * 8 + 0x8DD22Cu);
    c.edx = c.ecx;
    c.edx = c.edx >> 8u;
    if (c.edx != c.esi) goto loc_0021F109;
    c.edx = R32(c.eax * 8 + 0x8DD228u);
    if (c.edx == 0) goto loc_0021F109;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F109;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_0021F109;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_0021F109;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax == 0) goto loc_0021F109;
    c.ecx = R32(c.edi + 0x12A0u);
    ua = c.ecx;
    W32(c.edi + 0x13E8u, 0x83CF54u);
    if (ua != 0) {
        c.esi = c.edi;
        CallAt(c, 0x00200050, 0x0021F0EE);
    }
    Push(c, c.edi);
    CallAt(c, 0x002135D0, 0x0021F0F4);
    Push(c, 0x1u);
    Push(c, c.edi);
    CallAt(c, 0x002185C0, 0x0021F0FC);
    c.eax = c.edi;
    CallAt(c, 0x0021EA60, 0x0021F103);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_0021F109:
    c.esi = c.edi + 0x3C0u;
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x001FE3C0, 0x0021F117);
    c.ebx = R32(c.edi);
    c.ebx = c.ebx + 0x140u;
    c.ebp = c.eax;
    CallAt(c, 0x001FEE70, 0x0021F126);
    c.ebx = 0u;
    Push(c, 0x1u);
    Push(c, c.ebx);
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    c.ecx = R32(c.edi + 0x77Cu);
    Push(c, c.ebx);
    c.eax = c.edi + 0x750u;
    Push(c, c.eax);
    c.ecx = c.ecx | 0x180u;
    Push(c, c.edi);
    c.eax = c.ebp;
    W32(c.edi + 0x7C4u, c.ebx);
    W32(c.edi + 0x77Cu, c.ecx);
    CallAt(c, 0x0021A030, 0x0021F161);
    c.ecx = R32(c.edi + 0x77Cu);
    c.edx = R32(c.edi + 0xA0u);
    c.ecx = c.ecx & 0xFFFFFEFFu;
    c.ecx = c.ecx | 0x80u;
    W32(c.edi + 0x77Cu, c.ecx);
    W32(c.edi + c.edx * 8 + 0x38u, 0x3u);
    c.eax = R32(c.edi + 0xA0u);
    W32(c.edi + c.eax * 8 + 0x3Cu, c.ebx);
    c.ecx = R32(c.edi + 0xA0u);
    c.ecx = c.ecx + 1u;
    c.eax = c.edi;
    W32(c.edi + 0xA0u, c.ecx);
    CallAt(c, 0x001FD860, 0x0021F1A5);
    c.eax = R32(c.edi + 0xBCu);
    c.eax = c.eax - 1u;
    c.ebp = Pop(c);
    W32(c.edi + 0xBCu, c.eax);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_Death_Think (00220050): the actor's think while it dies (in: ECX, EDX)
void Actor_Death_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x28u);
    Push(c, c.edi);
    c.edi = 0x190u;
    ua = c.eax; ub = c.edi;
    c.ebx = c.edx;
    W32(c.esi + 0x13E8u, 0x831F60u);
    if (ua != ub) goto loc_002200A2;
    c.eax = R32(0x98540Cu);
    c.eax = c.eax - R32(c.esi + 0x2Cu);
    if (int32_t(c.eax) < int32_t(0x2EEu)) goto loc_002200A2;
    Push(c, c.esi);
    CallAt(c, 0x00214BD0, 0x00220082);
    W32(c.esi + 0x28u, 0x191u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.esi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.esi + 0x34u, c.edx);
loc_002200A2:
    c.eax = R32(c.esi + 0x250u);
    c.edx = 0x987B48u;
    if (c.eax != c.edx) goto loc_00220103;
    c.ecx = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002200EF;
    Push(c, c.ebp);
    c.ebp = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    ua = c.ecx; ub = c.ebp;
    c.ebp = Pop(c);
    if (ua != ub) goto loc_002200EF;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_002200EF;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax != 0) goto loc_00220103;
loc_002200EF:
    if (R32(c.esi + 0x28u) != c.edi) goto loc_002200FA;
    Push(c, c.esi);
    CallAt(c, 0x00214BD0, 0x002200FA);
loc_002200FA:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x2u;
    c.ebx = Pop(c);
    return Ret(c);
loc_00220103:
    c.eax = R32(c.esi + 0x280u);
    ua = c.eax;
    W32(c.esi + 0x12Cu, 0x1u);
    W32(c.esi + 0x254u, c.edx);
    if (ua != 0) {
        W32(c.esi + 0x27Cu, c.eax);
        goto loc_0022012F;
    }
    W32(c.esi + 0x27Cu, 0x4u);
loc_0022012F:
    W8(c.esi + 0x285u, uint8_t(0x0u));
    CallAt(c, 0x00205DD0, 0x0022013B);
    c.eax = c.esi;
    CallAt(c, 0x0021EA60, 0x00220142);
    c.eax = R32(c.esi + 0x198u);
    if (c.eax != 0) {
        c.eax = R32(c.esi);
        Push(c, 0x1u);
        CallAt(c, 0x00211DB0, 0x00220155);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esi + 0x24u);
    c.ecx = R32(0x98540Cu);
    c.eax = c.eax + 0x1F4u;
    if (int32_t(c.ecx) >= int32_t(c.eax)) {
        c.ecx = R32(c.esi);
        W32(c.ecx + 0x134u, 0x4000000u);
        c.edi = R32(c.esi);
        CallAt(c, 0x002D7FE0, 0x0022017D);
        c.edx = R32(c.esi);
        c.eax = R32(c.edx + 0x238u);
        c.ecx = R32(c.eax + 0x568u);
        if (c.ecx != 0) goto loc_002200FA;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// RagdollBodyDef_Set (00225100): a ragdoll body def's bones, shape and sizes set (in: EAX)
void RagdollBodyDef_Set(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ecx = R32(c.esp + 0x58u);
    c.edx = R32(c.esp + 0x54u);
    c.esi = R32(c.esp + 0x50u);
    c.edi = R32(c.esp + 0x4Cu);
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    c.ebx = R32(c.esp + 0x14u);
    W32(c.eax, c.ebx);
    c.ebx = R32(c.esp + 0x18u);
    W32(c.eax + 0x4u, c.ebx);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp);
    LoadSS(c, 0, R32(c.esp + 0x2Cu));
    c.ebx = c.eax + 0x10u;
    W32(c.ebx, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp + 0x4u);
    W32(c.ebx + 0x4u, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp + 0x8u);
    W32(c.ebx + 0x8u, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    c.ebp = R32(c.ebp + 0xCu);
    W32(c.ebx + 0xCu, c.ebp);
    c.ebx = R32(c.esp + 0x28u);
    W32(c.eax + 0x38u, c.ebx);
    c.ebx = R32(c.esp + 0x38u);
    W32(c.eax + 0xB4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x30u));
    W32(c.eax + 0xDCu, c.ebx);
    c.ebx = R32(c.esp + 0x3Cu);
    W32(c.eax + 0xD0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x34u));
    W32(c.eax + 0xE0u, c.ebx);
    c.ebx = R32(c.esp + 0x40u);
    W32(c.eax + 0xD4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.eax + 0xECu, c.ebx);
    W32(c.eax + 0xF0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x48u));
    W32(c.eax + 0xF4u, c.xmm[0].u[0]);
    c.ebp = R32(c.edi);
    c.ebx = c.eax + 0x120u;
    W32(c.ebx, c.ebp);
    c.ebp = R32(c.edi + 0x4u);
    W32(c.ebx + 0x4u, c.ebp);
    c.ebp = R32(c.edi + 0x8u);
    W32(c.ebx + 0x8u, c.ebp);
    c.edi = R32(c.edi + 0xCu);
    W32(c.ebx + 0xCu, c.edi);
    c.ebx = R32(c.esi);
    c.edi = c.eax + 0x130u;
    W32(c.edi, c.ebx);
    c.ebx = R32(c.esi + 0x4u);
    W32(c.edi + 0x4u, c.ebx);
    c.ebx = R32(c.esi + 0x8u);
    W32(c.edi + 0x8u, c.ebx);
    c.esi = R32(c.esi + 0xCu);
    W32(c.edi + 0xCu, c.esi);
    c.edi = R32(c.edx);
    c.esi = c.eax + 0x140u;
    W32(c.esi, c.edi);
    c.edi = R32(c.edx + 0x4u);
    W32(c.esi + 0x4u, c.edi);
    c.edi = R32(c.edx + 0x8u);
    W32(c.esi + 0x8u, c.edi);
    c.edx = R32(c.edx + 0xCu);
    W32(c.esi + 0xCu, c.edx);
    c.edx = R32(c.ecx);
    c.eax = c.eax + 0x150u;
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.eax + 0x8u, c.edx);
    c.ecx = R32(c.ecx + 0xCu);
    c.ebp = Pop(c);
    W32(c.eax + 0xCu, c.ecx);
    c.ebx = Pop(c);
    return Ret(c, 0x48);
}

// FX_InitEffectPool (0023B800): the effect pool's free list built
void FX_InitEffectPool(X86Context& c) {
    c.eax = R32(0x95F6E4u);
    if (c.eax != 0) goto loc_0023B966;
    Push(c, c.esi);
    Push(c, 0x1A44u);
    CallAt(c, 0x00042C30, 0x0023B818);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        Push(c, 0x29650u);
        Push(c, 0xF0u);
        c.esi = c.eax + 0x4u;
        Push(c, 0x1Cu);
        Push(c, c.esi);
        W32(c.eax, 0xF0u);
        CallAt(c, 0x00011240, 0x0023B83A);
        goto loc_0023B83E;
    }
    c.esi = 0u;
loc_0023B83E:
    W32(0x95F6E4u, c.esi);
    W32(0x988810u, 0x0u);
    c.ecx = 0u;
    c.eax = c.esi + 0x1Cu;
    goto loc_0023B860;
loc_0023B860:
    W16(c.eax - 0x1Au, uint16_t((c.ecx & 0xFFFF)));
    W16(c.eax - 0x1Cu, uint16_t((c.ecx & 0xFFFF)));
    c.edx = R32(0x988810u);
    if (int32_t(c.edx) < int32_t(0xF0u)) {
        c.esi = R32(c.eax - 0x1Cu);
        W32(c.edx * 4 + 0x988814u, c.esi);
        W32(0x988810u, R32(0x988810u) + 1u);
    }
    c.edx = c.ecx + 0x1u;
    W16(c.eax + 0x2u, uint16_t((c.edx & 0xFFFF)));
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(0x988810u);
    if (int32_t(c.edx) < int32_t(0xF0u)) {
        c.esi = R32(c.eax);
        W32(c.edx * 4 + 0x988814u, c.esi);
        W32(0x988810u, R32(0x988810u) + 1u);
    }
    c.edx = c.ecx + 0x2u;
    W16(c.eax + 0x1Eu, uint16_t((c.edx & 0xFFFF)));
    W16(c.eax + 0x1Cu, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(0x988810u);
    if (int32_t(c.edx) < int32_t(0xF0u)) {
        c.esi = R32(c.eax + 0x1Cu);
        W32(c.edx * 4 + 0x988814u, c.esi);
        W32(0x988810u, R32(0x988810u) + 1u);
    }
    c.edx = c.ecx + 0x3u;
    W16(c.eax + 0x3Au, uint16_t((c.edx & 0xFFFF)));
    W16(c.eax + 0x38u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(0x988810u);
    if (int32_t(c.edx) < int32_t(0xF0u)) {
        c.esi = R32(c.eax + 0x38u);
        W32(c.edx * 4 + 0x988814u, c.esi);
        W32(0x988810u, R32(0x988810u) + 1u);
    }
    c.edx = c.ecx + 0x4u;
    W16(c.eax + 0x56u, uint16_t((c.edx & 0xFFFF)));
    W16(c.eax + 0x54u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(0x988810u);
    if (int32_t(c.edx) < int32_t(0xF0u)) {
        c.esi = R32(c.eax + 0x54u);
        W32(c.edx * 4 + 0x988814u, c.esi);
        W32(0x988810u, R32(0x988810u) + 1u);
    }
    c.edx = c.ecx + 0x5u;
    W16(c.eax + 0x72u, uint16_t((c.edx & 0xFFFF)));
    W16(c.eax + 0x70u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(0x988810u);
    if (int32_t(c.edx) < int32_t(0xF0u)) {
        c.esi = R32(c.eax + 0x70u);
        W32(c.edx * 4 + 0x988814u, c.esi);
        W32(0x988810u, R32(0x988810u) + 1u);
    }
    c.ecx = c.ecx + 0x6u;
    c.eax = c.eax + 0xA8u;
    if (int32_t(c.ecx) < int32_t(0xF0u)) goto loc_0023B860;
    c.esi = Pop(c);
loc_0023B966:
    return Ret(c);
}

// VehNode_FillUnsetValue0c (00247E60): each vehicle node without its value (+0xC) given the next set one's (in: EDI)
void VehNode_FillUnsetValue0c(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};
    c.edi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));
    c.ecx = R32(c.edi * 4 + 0x95C228u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
        return Ret(c);
    }
    c.eax = R32(c.ecx + 0x3Cu);
    LoadSS(c, 2, R32(0x83EB34u));
    c.eax = c.eax << 4u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(0x94D4D8u);
    c.xmm[3] = c.xmm[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4] = c.xmm[2];
    if (int32_t(ua) < 0) goto loc_00247EEE;
    c.eax = R32(c.eax * 4 + 0x95C228u);
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00247EEE;
    Push(c, c.ebx);
    c.edi = c.edi;
loc_00247EB0:
    LoadSS(c, 5, R32(c.eax + 0x38u));
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[1].f[0];
    c.xmm[1] = c.xmm[5];
    LoadSS(c, 5, R32(c.eax + 0xCu));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) {
        c.eax = R32(c.eax + 0x3Cu);
        c.eax = c.eax << 4u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00247EED;
        if (c.eax == c.edi) goto loc_00247EED;
        c.eax = R32(c.eax * 4 + 0x95C228u);
        c.ebx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_00247EB0;
        goto loc_00247EED;
    }
    LoadSS(c, 4, R32(c.eax + 0xCu));
loc_00247EED:
    c.ebx = Pop(c);
loc_00247EEE:
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00247F31;
loc_00247EF4:
    LoadSS(c, 5, R32(c.ecx + 0xCu));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) {
        c.eax = R32(c.ecx + 0x3Cu);
        c.eax = c.eax << 18u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00247F31;
        if (c.eax == c.edi) goto loc_00247F31;
        LoadSS(c, 5, R32(c.ecx + 0x38u));
        c.ecx = R32(c.eax * 4 + 0x95C228u);
        c.eax = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        ua = c.eax; ub = c.esi;
        c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[3].f[0];
        c.xmm[3] = c.xmm[5];
        if (int32_t(ua) < int32_t(ub)) goto loc_00247EF4;
        goto loc_00247F31;
    }
    LoadSS(c, 2, R32(c.ecx + 0xCu));
loc_00247F31:
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.esi = Pop(c);
    if (fa > fb) {
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00247F65;
        c.xmm[0] = c.xmm[2];
        return Ret(c);
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0] = c.xmm[4];
        return Ret(c);
    }
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00247F65;
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
loc_00247F65:
    return Ret(c);
}

// VehNode_FillUnsetValue08 (00247F70): each vehicle node without its value (+0x8) given the next set one's (in: EDI)
void VehNode_FillUnsetValue08(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};
    c.edi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));
    c.ecx = R32(c.edi * 4 + 0x95C228u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
        return Ret(c);
    }
    c.eax = R32(c.ecx + 0x3Cu);
    LoadSS(c, 2, R32(0x83EB34u));
    c.eax = c.eax << 4u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(0x94D4D8u);
    c.xmm[3] = c.xmm[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4] = c.xmm[2];
    if (int32_t(ua) < 0) goto loc_00247FFE;
    c.eax = R32(c.eax * 4 + 0x95C228u);
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00247FFE;
    Push(c, c.ebx);
    c.edi = c.edi;
loc_00247FC0:
    LoadSS(c, 5, R32(c.eax + 0x38u));
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[1].f[0];
    c.xmm[1] = c.xmm[5];
    LoadSS(c, 5, R32(c.eax + 0x8u));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) {
        c.eax = R32(c.eax + 0x3Cu);
        c.eax = c.eax << 4u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00247FFD;
        if (c.eax == c.edi) goto loc_00247FFD;
        c.eax = R32(c.eax * 4 + 0x95C228u);
        c.ebx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_00247FC0;
        goto loc_00247FFD;
    }
    LoadSS(c, 4, R32(c.eax + 0x8u));
loc_00247FFD:
    c.ebx = Pop(c);
loc_00247FFE:
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00248041;
loc_00248004:
    LoadSS(c, 5, R32(c.ecx + 0x8u));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) {
        c.eax = R32(c.ecx + 0x3Cu);
        c.eax = c.eax << 18u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00248041;
        if (c.eax == c.edi) goto loc_00248041;
        LoadSS(c, 5, R32(c.ecx + 0x38u));
        c.ecx = R32(c.eax * 4 + 0x95C228u);
        c.eax = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        ua = c.eax; ub = c.esi;
        c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[3].f[0];
        c.xmm[3] = c.xmm[5];
        if (int32_t(ua) < int32_t(ub)) goto loc_00248004;
        goto loc_00248041;
    }
    LoadSS(c, 2, R32(c.ecx + 0x8u));
loc_00248041:
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.esi = Pop(c);
    if (fa > fb) {
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00248075;
        c.xmm[0] = c.xmm[2];
        return Ret(c);
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0] = c.xmm[4];
        return Ret(c);
    }
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00248075;
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
loc_00248075:
    return Ret(c);
}

// G_ParseSpawnVarsField (00249160): a spawn var parsed into an entity field by its type (in: ECX, EDI)
void G_ParseSpawnVarsField(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    c.eax = R32(c.eax * 4 + 0x95C228u);
    W16(c.edi, uint16_t((c.ecx & 0xFFFF)));
    W16(c.edi + 0x2u, uint16_t(0x0u));
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.edi + 0x8u, c.ecx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.edi + 0xCu, c.edx);
    if ((R32(c.eax + 0x3Cu) & 0x30000000u) != 0) {
        LoadSS(c, 0, R32(0x83EB20u));
    }
    W32(c.edi + 0x10u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x14u);
    W32(c.edi + 0x14u, c.ecx);
    c.edx = R32(c.eax + 0x18u);
    W32(c.edi + 0x18u, c.edx);
    c.ecx = R32(c.eax + 0x1Cu);
    W32(c.edi + 0x1Cu, c.ecx);
    c.edx = R32(c.eax + 0x2Cu);
    W32(c.edi + 0x20u, c.edx);
    c.ecx = R32(c.eax + 0x30u);
    W32(c.edi + 0x24u, c.ecx);
    c.edx = R32(c.eax + 0x34u);
    W32(c.edi + 0x28u, c.edx);
    c.ecx = R32(c.eax + 0x14u);
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(c.eax + 0x18u);
    Push(c, c.esi);
    W32(c.edi + 0x30u, c.edx);
    c.eax = R32(c.eax + 0x1Cu);
    c.esi = c.edi + 0x38u;
    c.ecx = c.esi;
    W32(c.edi + 0x34u, c.eax);
    CallAt(c, 0x0011D660, 0x002491DE);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x002491E6);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    c.esi = c.edi + 0x78u;
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x00249265);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x0024926D);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// G_SpawnStructField (0024B1A0): a spawn var parsed into a struct field by its type (in: ECX, EAX)
void G_SpawnStructField(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    Push(c, c.esi);
    c.esi = c.ebp + 0x38u;
    Push(c, c.edi);
    c.ecx = c.esi;
    SetLow16(c.edi, (c.eax & 0xFFFF));
    CallAt(c, 0x0011D660, 0x0024B1B6);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x0024B1BE);
    c.eax = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.eax = c.eax & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.eax);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    c.ebx = c.ebp + 0x78u;
    c.ecx = c.ebx;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    CallAt(c, 0x0011D660, 0x0024B23A);
    c.ecx = c.ebx + 0x4u;
    CallAt(c, 0x0011D660, 0x0024B242);
    c.edx = R32(c.ebx + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.ebx + 0x3Cu, c.edx);
    W32(c.ebx + 0x1Cu, c.xmm[0].u[0]);
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);
    W32(c.ebx + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.ebx + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    c.eax = c.eax | 0xFFFFFFFu;
    ua = (c.edi & 0xFFFF);
    W32(c.ebx + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    W32(c.ebx + 0x34u, c.xmm[1].u[0]);
    W32(c.ebx + 0x38u, c.xmm[0].u[0]);
    W32(c.ebx + 0x3Cu, c.eax);
    if (int16_t(ua) < 0) goto loc_0024B346;
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x1Cu)));
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_0024B346;
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.edx = R32(c.eax * 4 + 0x95C228u);
    c.ecx = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));
    c.edi = R32(c.ecx * 4 + 0x95C228u);
    W32(c.esp + 0x18u, c.eax);
    W32(c.esp + 0x10u, c.edx);
    CallAt(c, 0x00248080, 0x0024B2EB);
    c.esi = c.ebx;
    CallAt(c, 0x00248080, 0x0024B2F2);
    c.eax = R32(c.ebp + 0x74u);
    c.esi = R32(c.esp + 0x18u);
    c.ecx = R32(c.ebp + 0x74u);
    c.eax = c.eax ^ c.esi;
    c.eax = c.eax & 0x3FFFu;
    c.ecx = c.ecx ^ c.eax;
    c.eax = R32(c.esp + 0x10u);
    W32(c.ebp + 0x74u, c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x14u);
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x18u);
    c.esi = c.ebp + 0x58u;
    W32(c.ebp + 0x5Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x1Cu);
    W32(c.ebp + 0x60u, c.xmm[0].u[0]);
    CallAt(c, 0x00297770, 0x0024B341);
    W32(c.ebp + 0x70u, c.xmm[0].u[0]);
loc_0024B346:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// VehPath_GetNodeAngles (0024B350): the angles along a vehicle path at a node (in: ECX)
void VehPath_GetNodeAngles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x20u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp)))));
    c.eax = R32(c.eax * 4 + 0x95C228u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x3Cu);
    c.edx = c.edi;
    c.edx = c.edx << 18u;
    if (int32_t(c.edx) < 0) {
        if ((c.edi & 0x30000000u) == 0) goto loc_0024B51B;
        c.edx = R32(c.eax + 0x2Cu);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x30u);
        W32(c.ecx + 0x4u, c.edx);
        c.eax = R32(c.eax + 0x34u);
        c.edi = Pop(c);
        W32(c.ecx + 0x8u, c.eax);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x3Cu);
    c.edx = c.esi;
    c.edx = c.edx << 18u;
    c.edx = uint32_t(int32_t(c.edx) >> 18u);
    ua = c.esi; ub = 0x30000000u;
    c.edx = R32(c.edx * 4 + 0x95C228u);
    if ((ua & ub) == 0) {
        if ((R32(c.edx + 0x3Cu) & 0x30000000u) == 0) goto loc_0024B51A;
    }
    c.esi = c.edi * 4;
    c.esi = uint32_t(int32_t(c.esi) >> 30u);
    if (c.esi != 0) {
        if ((R32(c.edx + 0x3Cu) & 0x30000000u) != 0) {
            LoadSS(c, 0, R32(c.eax + 0x2Cu));
            W32(c.esp + 0xCu, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.eax + 0x30u));
            W32(c.esp + 0x10u, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.eax + 0x34u));
            goto loc_0024B416;
        }
        if (c.esi != 0) goto loc_0024B439;
    }
    if ((R32(c.edx + 0x3Cu) & 0x30000000u) == 0) goto loc_0024B439;
    LoadSS(c, 0, R32(c.ecx));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
loc_0024B416:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x2Cu));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x30u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x34u));
    goto loc_0024B474;
loc_0024B439:
    LoadSS(c, 0, R32(c.eax + 0x2Cu));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x30u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x34u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
loc_0024B474:
    LoadSS(c, 2, R32(0x83EB60u));
    LoadSS(c, 5, R32(0x83EBCCu));
    LoadSS(c, 6, R32(0x83EBD0u));
    LoadSS(c, 3, R32(0x83EBD8u));
    LoadSS(c, 4, R32(0x83EBD4u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    c.eax = 0u;
    goto loc_0024B4B0;
loc_0024B4B0:
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x18u));
    LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0xCu));
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];
    if (c.xmm[7].f[0] > c.xmm[2].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    }
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[7].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + c.ecx * 1, c.xmm[0].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.edx = c.edx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    }
    W32(c.eax + c.ecx * 1, c.xmm[0].u[0]);
    c.eax = c.eax + 0x4u;
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_0024B4B0;
loc_0024B51A:
    c.esi = Pop(c);
loc_0024B51B:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// InitScriptMover (0024C3B0): a script mover set up: its trajectory and think
void InitScriptMover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(0x98B84Cu);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x83B07Cu;
        W32(0x98B84Cu, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024C3D3);
        W32(0x98B848u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B074u;
        W32(0x98B84Cu, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024C3F0);
        W32(0x98B844u, c.eax);
    }
    c.edx = R32(0x98B848u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x42C80000u);
    CallAt(c, 0x00249DA0, 0x0024C40A);
    LoadSS(c, 0, R32(0x83EB20u));
    c.ebx = c.eax;
    c.eax = R32(0x98B844u);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp + 0x18u;
    c.edi = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x00249CD0, 0x0024C43B);
    if (c.ebx == 0) {
        if (c.eax == 0) goto loc_0024C4D3;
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
loc_0024C4D3:
    W32(c.esi + 0x330u, 0x2u);
    W32(c.esi + 0xD4u, 0x80u);
    W8(c.esi, uint8_t(0x7u));
    c.ecx = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.ecx);
    c.edx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.edx);
    c.eax = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.eax);
    W32(c.esi + 0x14u, 0x0u);
    c.ecx = R32(c.esi + 0x150u);
    W32(c.esi + 0x44u, c.ecx);
    c.edx = R32(c.esi + 0x154u);
    W32(c.esi + 0x48u, c.edx);
    c.eax = R32(c.esi + 0x158u);
    W32(c.esi + 0x4Cu, c.eax);
    c.eax = R32(c.esi + 0x2A4u);
    c.eax = c.eax | 0x8000u;
    c.edi = Pop(c);
    W32(c.esi + 0x38u, 0x0u);
    W32(c.esi + 0x2A4u, c.eax);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// G_FindTeams (0024CBD0): the movers of each team linked together under a leader
void G_FindTeams(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC8u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.esp + 0x30u;
    c.edx = 0x97A8C0u;
    CallAt(c, 0x00014CA0, 0x0024CBE8);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.esp + 0x30u;
    c.edx = c.esp + 0x10u;
    W32(c.esp + 0x10u, c.eax);
    W32(c.esp + 0x14u, c.ecx);
    W32(c.esp + 0x18u, 0x0u);
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);
    CallAt(c, 0x00014BD0, 0x0024CC11);
    c.ebx = 0x10u;
    goto loc_0024CC20;
loc_0024CC20:
    c.ecx = R32(c.esp + 0x1Cu);
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.edx = R32(c.esp + 0x18u);
    if (ua == ub) {
        if (c.edx == 0xFFFFFFFFu) goto loc_0024CD57;
    }
    c.edi = R32(c.ecx * 8 + 0x97A968u);
    c.eax = R32(c.edi + 0x2F8u);
    ua = c.eax;
    c.ebp = c.edi + 0x2F8u;
    if (ua == 0) goto loc_0024CD49;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0024CD49;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024CD49;
    if ((uint32_t(R8(c.edi + 0x2A4u)) & (c.ebx & 0xFF)) != 0) goto loc_0024CD49;
    c.eax = R32(c.edi + 0x260u);
    if (c.eax == R32(0x97A6E8u)) {
        if ((uint32_t(R8(c.edi + 0x2A0u)) & 0x8u) == 0) goto loc_0024CD49;
    }
    c.eax = R32(c.esp + 0x10u);
    W32(c.esp + 0x20u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.edi + 0x380u, c.edi);
    W32(c.esp + 0x24u, c.eax);
    W32(c.esp + 0x28u, c.edx);
    W32(c.esp + 0x2Cu, c.ecx);
loc_0024CCA8:
    c.edx = c.esp + 0x20u;
    CallAt(c, 0x00014BD0, 0x0024CCB1);
    c.eax = R32(c.esp + 0x2Cu);
    if (c.eax == 0xFFFFFFFFu) {
        if (R32(c.esp + 0x28u) == c.eax) goto loc_0024CD49;
    }
    c.esi = R32(c.eax * 8 + 0x97A968u);
    c.eax = R32(c.esi + 0x2F8u);
    ua = c.eax;
    c.ecx = c.esi + 0x2F8u;
    if (ua == 0) goto loc_0024CCA8;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0024CCA8;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024CCA8;
    if ((uint32_t(R8(c.esi + 0x2A4u)) & (c.ebx & 0xFF)) != 0) goto loc_0024CCA8;
    Push(c, c.ecx);
    Push(c, c.ebp);
    CallAt(c, 0x0011D820, 0x0024CCF4);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_0024CCA8;
    c.ecx = R32(c.edi + 0x37Cu);
    W32(c.esi + 0x37Cu, c.ecx);
    W32(c.edi + 0x37Cu, c.esi);
    c.ecx = R32(c.esi + 0x2A4u);
    c.edx = R32(c.esi + 0x260u);
    c.ecx = c.ecx | c.ebx;
    W32(c.esi + 0x380u, c.edi);
    W32(c.esi + 0x2A4u, c.ecx);
    if (c.edx != R32(0x97A6E8u)) goto loc_0024CCA8;
    c.eax = c.esi + 0xD0u;
    W32(c.eax, 0x0u);
    CallAt(c, 0x002AACB0, 0x0024CD44);
    goto loc_0024CCA8;
loc_0024CD49:
    c.edx = c.esp + 0x10u;
    CallAt(c, 0x00014BD0, 0x0024CD52);
    goto loc_0024CC20;
loc_0024CD57:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xC8u;
    return Ret(c);
}

// Add_Ammo (0024E7A0): ammo added to a player's weapon, up to its maximum (in: EAX)
void Add_Ammo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;
    c.ecx = R32(0x95F4D8u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x18u);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.ecx + c.ebx * 4);
    c.edx = R32(c.eax + 0x5A0u);
    c.ebp = R32(c.eax + 0x598u);
    c.eax = R32(c.edi + 0x23Cu);
    c.esi = R32(c.eax + c.ebp * 4 + 0x110u);
    W32(c.esp + 0x10u, c.edx);
    c.edx = R32(c.eax + c.edx * 4 + 0x280u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(c.esp + 0x28u);
    W32(c.esp + 0x1Cu, c.esi);
    c.esi = c.esi + c.edx;
    W32(c.eax + c.ebp * 4 + 0x110u, c.esi);
    c.eax = R32(c.ecx + c.ebx * 4);
    c.ecx = R32(c.eax + 0x6ECu);
    ua = c.ecx;
    W32(c.esp + 0x14u, 0x0u);
    if (ua != 0) {
        c.esi = R32(c.edi + 0x23Cu);
        c.eax = c.ebx;
        CallAt(c, 0x002B5690, 0x0024E811);
        W32(c.esp + 0x14u, 0x1u);
    }
    c.eax = R32(c.esp + 0x2Cu);
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x14u);
        if (c.eax == 0) goto loc_0024E836;
    }
    c.esi = R32(c.edi + 0x23Cu);
    c.ecx = c.ebx;
    CallAt(c, 0x0024CF70, 0x0024E836);
loc_0024E836:
    c.eax = R32(c.edi + 0x240u);
    if (c.eax != 0) goto loc_0024E85B;
    c.eax = R32(c.esp + 0x14u);
    if (c.eax == 0) goto loc_0024E85B;
    c.ecx = R32(c.edi + 0x23Cu);
    W32(c.ecx + c.ebp * 4 + 0x110u, 0x0u);
    goto loc_0024E875;
loc_0024E85B:
    c.edx = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.ebp * 4 + 0x929818u);
    c.eax = c.edx + c.ebp * 4 + 0x110u;
    if (int32_t(R32(c.eax)) <= int32_t(c.ecx)) goto loc_0024E875;
    W32(c.eax, c.ecx);
loc_0024E875:
    c.ecx = R32(c.esp + 0x10u);
    c.eax = R32(c.edi + 0x23Cu);
    c.edx = R32(c.eax + c.ecx * 4 + 0x280u);
    c.eax = c.eax + c.ecx * 4 + 0x280u;
    c.ecx = R32(c.ecx * 4 + 0x935338u);
    if (int32_t(c.edx) > int32_t(c.ecx)) {
        W32(c.eax, c.ecx);
    }
    c.ecx = R32(0x95F4D8u);
    c.esi = R32(c.ecx + c.ebx * 4);
    c.eax = R32(c.esi + 0x5B0u);
    if (int32_t(c.eax) < 0) goto loc_0024E943;
    c.eax = c.ebx;
    c.ebx = R32(c.edi + 0x23Cu);
    CallAt(c, 0x002B5120, 0x0024E8BE);
    c.ebx = 0u;
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_0024E943;
    ua = R32(c.esi + 0x6ECu); ub = c.ebx;
    c.ecx = R32(c.edi + 0x23Cu);
    if (ua != ub) {
        c.edx = R32(c.esp + 0x10u);
        c.esi = R32(c.ecx + c.edx * 4 + 0x280u);
        c.ecx = c.ecx + c.edx * 4 + 0x280u;
        c.esi = c.esi + c.eax;
        W32(c.ecx, c.esi);
        c.eax = R32(c.edi + 0x23Cu);
        if (int32_t(R32(c.eax + c.edx * 4 + 0x280u)) > int32_t(c.ebx)) goto loc_0024E943;
        c.ecx = c.eax;
        c.eax = R32(c.esp + 0x24u);
        W32(c.ecx + c.edx * 4 + 0x280u, c.ebx);
        c.ecx = R32(c.edi + 0x23Cu);
        CallAt(c, 0x002B5530, 0x0024E90F);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.eax = 0u;
        c.ebx = Pop(c);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    c.edx = R32(c.ecx + c.ebp * 4 + 0x110u);
    c.ecx = c.ecx + c.ebp * 4 + 0x110u;
    c.edx = c.edx + c.eax;
    W32(c.ecx, c.edx);
    c.edx = R32(c.edi + 0x23Cu);
    if (int32_t(R32(c.edx + c.ebp * 4 + 0x110u)) >= int32_t(c.ebx)) goto loc_0024E943;
    c.eax = c.edx;
    W32(c.eax + c.ebp * 4 + 0x110u, c.ebx);
loc_0024E943:
    c.edi = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.esp + 0x10u);
    c.esi = R32(c.edi + c.ebp * 4 + 0x110u);
    c.eax = R32(c.edi + c.ecx * 4 + 0x280u);
    c.edx = R32(c.esp + 0x18u);
    c.ecx = R32(c.esp + 0x1Cu);
    c.edi = Pop(c);
    c.eax = c.eax + c.esi;
    c.esi = Pop(c);
    c.eax = c.eax - c.edx;
    c.ebp = Pop(c);
    c.eax = c.eax - c.ecx;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// G_ApplyDamage (00250170): damage applied to an entity through its damage callback (in: EAX, ECX, EBX)
void G_ApplyDamage(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;
    LoadSS(c, 0, R32(c.eax));
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.esi = R32(c.edi + 0x23Cu);
    ua = c.esi;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    W32(c.esp + 0x10u, c.ebx);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    if (ua != 0) {
        W32(c.esi + 0x5D4u, R32(c.esi + 0x5D4u) + c.ebx);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        W32(c.esi + 0x5D8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        W32(c.esi + 0x5DCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x1Cu));
        W32(c.esi + 0x5E0u, c.xmm[0].u[0]);
        W32(c.esi + 0x5E4u, 0x0u);
    }
    if (c.ebx == 0) goto loc_00250331;
    c.ecx = R32(c.edi + 0x350u);
    c.eax = R32(c.esp + 0x28u);
    c.ecx = c.ecx - c.ebx;
    W32(c.edi + 0x350u, c.ecx);
    c.ecx = R32(c.eax + 0x224u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.eax = c.esp + 0x14u;
    W32(c.esp + 0x10u, c.ecx);
    c.ecx = R32(0x97A67Cu);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x00026670, 0x0025021F);
    c.eax = R32(c.edi + 0x350u);
    if (int32_t(c.eax) <= 0) {
        if (c.esi != 0) {
            W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) | 0x20u);
        }
        if (int32_t(c.eax) < int32_t(0xFFFFFC19u)) {
            W32(c.edi + 0x350u, 0xFFFFFC19u);
        }
        ua = c.esi;
        c.esi = R32(c.esp + 0x28u);
        if (ua == 0) {
            c.ecx = R32(0x97A684u);
            c.edx = R32(c.esi + 0x224u);
            c.eax = c.esp + 0x10u;
            Push(c, c.eax);
            Push(c, c.ecx);
            W32(c.esp + 0x18u, c.edx);
            CallAt(c, 0x000265A0, 0x00250268);
        }
        c.eax = R32(c.edi + 0x344u);
        ua = c.eax;
        W32(c.edi + 0x374u, c.esi);
        if (ua == 0) goto loc_0025031B;
        c.edx = R32(c.esp + 0x38u);
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x38u);
        c.ecx = c.esp + 0x18u;
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x38u);
        Push(c, c.ebp);
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x34u);
        Push(c, c.ecx);
        Push(c, c.ebx);
        Push(c, c.esi);
        Push(c, c.edx);
        Push(c, c.edi);
        CallAt(c, R32(c.eax * 4 + 0x8DA88Cu), 0x002502A0);
        c.esp = c.esp + 0x24u;
        goto loc_0025031B;
    }
    c.eax = R32(c.edi + 0x340u);
    if (c.eax == 0) goto loc_0025031B;
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.edi + 0x390u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.edi + 0x394u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.edi + 0x398u, c.xmm[0].u[0]);
    c.eax = R32(c.ebp);
    W32(c.edi + 0x2E0u, c.eax);
    c.ecx = R32(c.ebp + 0x4u);
    W32(c.edi + 0x2E4u, c.ecx);
    c.edx = R32(c.ebp + 0x8u);
    c.ecx = R32(c.esp + 0x38u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x34u);
    W32(c.edi + 0x2E8u, c.edx);
    c.eax = R32(c.edi + 0x340u);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x30u);
    Push(c, c.ecx);
    Push(c, c.ebp);
    Push(c, c.ebx);
    Push(c, c.edx);
    Push(c, c.edi);
    CallAt(c, R32(c.eax * 4 + 0x8DA874u), 0x00250318);
    c.esp = c.esp + 0x1Cu;
loc_0025031B:
    c.eax = R32(c.edi + 0x23Cu);
    if (c.eax == 0) goto loc_00250331;
    c.ecx = R32(c.edi + 0x350u);
    W32(c.eax + 0x100u, c.ecx);
loc_00250331:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// ClientCommand (002507D0): a client's command run by name
void ClientCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x400u;
    c.eax = R32(c.esp + 0x404u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = 0u;
    c.edi = c.edi & 0xFFFu;
    ua = c.edi; ub = 0x540u;
    W16(c.esp + 0x406u, uint16_t((c.esi & 0xFFFF)));
    W8(c.esp + 0x8u, uint8_t(0x0u));
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025094D;
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.eax = R32(c.edi * 8 + 0x97A96Cu);
    c.ebx = c.ebx >> 12u;
    if (c.ebx != c.eax) goto loc_0025094C;
    Push(c, c.ebp);
    c.ebp = R32(c.edi * 8 + 0x97A968u);
    if (c.ebp == c.esi) goto loc_0025094B;
    if (R32(c.ebp + 0x23Cu) == c.esi) goto loc_0025094B;
    ua = R32(0x934248u); ub = c.esi;
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DF90u);
    }
    Push(c, 0x3FDu);
    Push(c, c.eax);
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x00250855);
    c.esp = c.esp + 0xCu;
    W8(c.esp + 0x40Du, uint8_t(0x0u));
loc_00250860:
    c.ecx = R32(c.esi * 8 + 0x8DDAE0u);
    Push(c, 0xFFFFFFFu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    CallAt(c, 0x000441C0, 0x00250877);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002508DC;
    c.esi = c.esi + 1u;
    if (c.esi < 0x12u) goto loc_00250860;
    c.esi = 0u;
    goto loc_00250890;
loc_00250890:
    c.eax = R32(c.esi * 8 + 0x8DDB70u);
    Push(c, 0xFFFFFFFu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    CallAt(c, 0x000441C0, 0x002508A7);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002508EE;
    c.esi = c.esi + 1u;
    if (c.esi < 0x10u) goto loc_00250890;
    c.eax = 0u;
    if (int32_t(c.edi) >= int32_t(0x540u)) goto loc_002508CE;
    if (c.ebx != R32(c.edi * 8 + 0x97A96Cu)) goto loc_002508CE;
    c.eax = R32(c.edi * 8 + 0x97A968u);
loc_002508CE:
    c.ecx = R32(c.eax + 0x224u);
    if (c.ecx != 0) goto loc_00250904;
    c.esi = 0u;
    goto loc_00250939;
loc_002508DC:
    CallAt(c, R32(c.esi * 8 + 0x8DDAE4u), 0x002508E3);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_002508EE:
    Push(c, c.ebp);
    CallAt(c, R32(c.esi * 8 + 0x8DDB74u), 0x002508F6);
    c.esp = c.esp + 0x4u;
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_00250904:
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250929;
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_00250929;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_00250929:
    c.eax = R32(c.edx + 0x23Cu);
    if (c.eax == 0) goto loc_0025094B;
    c.esi = R32(0x927E8Cu);
loc_00250939:
    Push(c, 0x83BAC4u);
    Push(c, 0x82DDD4u);
    CallAt(c, 0x002BFD10, 0x00250948);
    c.esp = c.esp + 0x8u;
loc_0025094B:
    c.ebp = Pop(c);
loc_0025094C:
    c.ebx = Pop(c);
loc_0025094D:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}

// G_ProcessCheckpointTriggers (00251F90): the checkpoint triggers the player touches processed (in: EDI)
void G_ProcessCheckpointTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    c.eax = R32(0x98706Cu);
    c.edx = 0u;
    ua = c.eax; ub = c.edx;
    W32(c.esp, c.edx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002520E1;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0x98606Cu;
    c.edi = c.edi;
loc_00251FB0:
    c.ecx = R32(c.esi);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    ua = c.eax; ub = 0x540u;
    c.ebp = c.esi;
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025208C;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edi) goto loc_0025208C;
    c.edi = R32(c.eax * 8 + 0x97A968u);
    if (c.edi == 0) goto loc_0025208C;
    c.eax = R32(c.edi + 0xC4u);
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0025208C;
    c.ecx = R32(c.esi + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025208C;
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.ebx) goto loc_0025208C;
    c.ebx = R32(c.eax * 8 + 0x97A968u);
    ua = c.ebx;
    W32(c.esp + 0x14u, c.ebx);
    if (ua == 0) goto loc_0025208C;
    c.ecx = R32(c.ebx + 0xC4u);
    if (c.ecx != R32(c.esi + 0xCu)) goto loc_0025208C;
    c.edx = c.edi + 0x264u;
    Push(c, 0x8353B8u);
    Push(c, c.edx);
    CallAt(c, 0x0011D7C0, 0x00252044);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_0025206D;
    c.eax = R32(c.edi + 0x26Cu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_0025205C;
    }
    c.eax = 0u;
loc_0025205C:
    c.ebx = R32(0x95F4E0u);
    Push(c, 0x0u);
    CallAt(c, 0x002CD750, 0x00252069);
    c.ebx = R32(c.esp + 0x14u);
loc_0025206D:
    c.edx = R32(0x97A818u);
    c.eax = R32(c.ebx + 0x224u);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edx);
    W32(c.esp + 0x1Cu, c.eax);
    CallAt(c, 0x000265A0, 0x00252088);
    c.edx = R32(c.esp + 0x10u);
loc_0025208C:
    c.eax = R32(0x98706Cu);
    c.eax = c.eax - 1u;
    W32(0x98706Cu, c.eax);
    c.eax = c.eax << 4u;
    c.eax = c.eax + 0x98606Cu;
    c.ecx = R32(c.eax);
    W32(c.ebp, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.ebp + 0x4u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.ebp + 0x8u, c.ecx);
    c.eax = R32(c.eax + 0xCu);
    c.edx = c.edx - 1u;
    c.esi = c.esi - 0x10u;
    W32(c.ebp + 0xCu, c.eax);
    c.eax = R32(0x98706Cu);
    c.edx = c.edx + 1u;
    c.esi = c.esi + 0x10u;
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) < int32_t(ub)) goto loc_00251FB0;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    W32(0x98706Cu, 0x0u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_002520E1:
    W32(0x98706Cu, c.edx);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_RegisterCvars (002530A0): the game's cvars registered from the table
void G_RegisterCvars(X86Context& c) {
    c.eax = R32(0x8DAE40u);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_0025310E;
    Push(c, c.esi);
    c.esi = 0x8DA8F0u;
loc_002530B3:
    c.eax = R32(c.esi + 0x4u);
    c.ecx = R32(c.esi);
    c.edx = R32(c.esi - 0x4u);
    c.ebx = R32(c.esi - 0x8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0029C2D0, 0x002530C6);
    c.esp = c.esp + 0xCu;
    if (c.ebx != 0) {
        c.eax = c.eax - 0x940A10u;
        c.ecx = c.eax;
        c.eax = 0x2E8BA2E9u;
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
        c.edx = uint32_t(int32_t(c.edx) >> 3u);
        c.eax = c.edx;
        c.eax = c.eax >> 31u;
        c.eax = c.eax + c.edx;
        W32(c.ebx, c.eax);
        W32(c.ebx + 0x4u, 0xFFFFFFFFu);
        CallAt(c, 0x00296EC0, 0x002530F3);
    }
    c.eax = R32(c.esi - 0x8u);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x4u);
        W32(c.esi + 0x8u, c.ecx);
    }
    c.eax = R32(0x8DAE40u);
    c.edi = c.edi + 1u;
    c.esi = c.esi + 0x18u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002530B3;
    c.esi = Pop(c);
loc_0025310E:
    c.edx = R32(0x948898u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x2Cu));
    c.eax = R32(c.edx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x0025312A);
    c.ebx = 0x948898u;
    CallAt(c, 0x00296EC0, 0x00253134);
    c.ecx = R32(0x9482F8u);
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x2Cu));
    c.edx = R32(c.ecx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.edx);
    CallAt(c, 0x0029C030, 0x00253150);
    c.ebx = 0x9482F8u;
    CallAt(c, 0x00296EC0, 0x0025315A);
    c.eax = R32(0x94B780u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x2Cu));
    c.ecx = R32(c.eax + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.ecx);
    CallAt(c, 0x0029C030, 0x00253175);
    c.ebx = 0x94B780u;
    CallAt(c, 0x00296EC0, 0x0025317F);
    c.edx = R32(0x948538u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x2Cu));
    c.eax = R32(c.edx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x0025319B);
    c.esp = c.esp + 0x30u;
    c.ebx = 0x948538u;
    CallAt(c, 0x00296EC0, 0x002531A8);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_UpdateMoverLink (002545E0): a mover's linked entities moved with it (in: ECX, EAX)
void G_UpdateMoverLink(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    c.xmm[2] = X86Xmm{};
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x8u);
    c.esi = R32(c.edi);
    if (c.esi == 0x9u) {
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {
            c.edx = R32(0x98540Cu);
            LoadSS(c, 0, R32(0x83EB9Cu));
            W32(c.edi + 0x4u, c.edx);
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
            c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
            W32(c.edi + 0x8u, c.edx);
            c.esi = R32(c.ecx);
            W32(c.edi + 0xCu, c.esi);
            c.esi = R32(c.ecx + 0x4u);
            W32(c.edi + 0x10u, c.esi);
            c.esi = R32(c.ecx + 0x8u);
            W32(c.edi + 0x14u, c.esi);
            LoadSS(c, 1, R32(c.eax));
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
            LoadSS(c, 2, R32(c.eax + 0x4u));
            LoadSS(c, 3, R32(c.eax + 0x8u));
            c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
            c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);
            c.xmm[4].f[0] = float(int32_t(c.edx));
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];
            c.xmm[4] = c.xmm[0];
            c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
            c.xmm[1] = c.xmm[0];
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
            W32(c.edi + 0x18u, c.xmm[4].u[0]);
            W32(c.edi + 0x20u, c.xmm[0].u[0]);
            W32(c.edi, 0x3u);
            W32(c.edi + 0x1Cu, c.xmm[1].u[0]);
            c.eax = 0u;
            c.edi = Pop(c);
            c.esi = Pop(c);
            c.esp = c.ebp;
            c.ebp = Pop(c);
            return Ret(c);
        }
        if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_00254693;
    }
    if (c.esi != 0x3u) goto loc_00254741;
loc_00254693:
    LoadSS(c, 0, R32(c.ebp + 0x10u));
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00254741;
    c.ecx = R32(0x98540Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);
    W32(c.edi + 0x4u, c.ecx);
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.edi + 0x8u, c.ecx);
    c.ecx = R32(c.eax);
    W32(c.edi + 0xCu, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.edi + 0x10u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.edi + 0x14u, c.ecx);
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);
    c.esi = c.esp + 0x10u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    CallAt(c, 0x00297770, 0x00254701);
    LoadSS(c, 3, R32(c.ebp + 0xCu));
    LoadSS(c, 0, R32(c.esp + 0x10u));
    LoadSS(c, 1, R32(c.esp + 0x14u));
    LoadSS(c, 2, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];
    W32(c.edi + 0x18u, c.xmm[0].u[0]);
    W32(c.edi + 0x20u, c.xmm[2].u[0]);
    W32(c.edi, 0xAu);
    W32(c.edi + 0x1Cu, c.xmm[1].u[0]);
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_00254741:
    if (c.esi == 0x5u) {
        LoadSS(c, 0, R32(c.edi + 0xCu));
        c.eax = R32(0x98540Cu);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.edi + 0x10u));
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.edi + 0x14u));
        c.ecx = c.esp + 0x10u;
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        CallAt(c, 0x002D62C0, 0x00254775);
        LoadSS(c, 0, R32(c.esp + 0x10u));
        W32(c.edi + 0xCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        W32(c.edi + 0x10u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        W32(c.edi + 0x14u, c.xmm[0].u[0]);
        goto loc_002547A9;
    }
    c.eax = R32(c.edx);
    W32(c.edi + 0xCu, c.eax);
    c.ecx = R32(c.edx + 0x4u);
    W32(c.edi + 0x10u, c.ecx);
    c.edx = R32(c.edx + 0x8u);
    W32(c.edi + 0x14u, c.edx);
loc_002547A9:
    c.eax = R32(0x98540Cu);
    W32(c.edi + 0x4u, c.eax);
    W32(c.edi, 0x0u);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Reached_ScriptMover (00255610): a script mover has reached its end: stopped and notified
void Reached_ScriptMover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x10u);
    c.eax = R32(c.esi + 0x14u);
    ua = c.eax;
    Push(c, c.edi);
    c.edi = c.esi + 0x14u;
    if (ua == 0) goto loc_00255697;
    c.eax = R32(c.esi + 0x1Cu);
    c.edx = R32(c.esi + 0x18u);
    c.ecx = R32(0x98540Cu);
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) > int32_t(c.ecx)) goto loc_00255697;
    c.ebp = R32(c.esi + 0x38Cu);
    LoadSS(c, 0, R32(c.esi + 0x2FCu));
    LoadSS(c, 1, R32(c.esi + 0x384u));
    c.ecx = c.esi + 0x2C0u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    c.edx = c.esi + 0x2E0u;
    c.eax = c.esi + 0x2D0u;
    Push(c, c.edi);
    c.ebx = c.esi + 0x140u;
    CallAt(c, 0x002545E0, 0x0025566F);
    c.ebp = c.eax;
    c.eax = R32(0x98540Cu);
    c.esp = c.esp + 0xCu;
    c.ecx = c.ebx;
    CallAt(c, 0x002D62C0, 0x00255680);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x00255687);
    if (c.ebp == 0) goto loc_00255697;
    c.ecx = R32(0x97A72Cu);
    Push(c, c.ecx);
    CallAt(c, 0x002B75C0, 0x00255697);
loc_00255697:
    c.eax = R32(c.esi + 0x38u);
    ua = c.eax;
    c.edi = c.esi + 0x38u;
    if (ua == 0) goto loc_002557BB;
    c.edx = R32(c.esi + 0x40u);
    c.ecx = R32(c.esi + 0x3Cu);
    c.eax = R32(0x98540Cu);
    c.edx = c.edx + c.ecx;
    if (int32_t(c.edx) > int32_t(c.eax)) goto loc_002557BB;
    c.ebp = R32(c.esi + 0x388u);
    LoadSS(c, 0, R32(c.esi + 0x300u));
    LoadSS(c, 1, R32(c.esi + 0x2F4u));
    c.ecx = c.esi + 0x310u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    c.edx = c.esi + 0x3A0u;
    c.eax = c.esi + 0x390u;
    Push(c, c.edi);
    c.ebx = c.esi + 0x150u;
    CallAt(c, 0x002545E0, 0x002556F5);
    c.ebp = c.eax;
    c.eax = R32(0x98540Cu);
    c.esp = c.esp + 0xCu;
    c.ecx = c.ebx;
    CallAt(c, 0x002D62C0, 0x00255706);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025570D);
    if (c.ebp == 0) goto loc_002557BB;
    LoadSS(c, 0, R32(c.ebx));
    LoadSS(c, 1, R32(0x83EBD8u));
    LoadSS(c, 2, R32(0x83EBD4u));
    LoadSS(c, 3, R32(0x83EB60u));
    LoadSS(c, 4, R32(0x83EBCCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.eax & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    W32(c.ebx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    W32(c.esi + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x158u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.edx = c.edx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    W32(c.esi + 0x158u, c.xmm[0].u[0]);
    c.eax = R32(0x97A77Cu);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x002557BB);
loc_002557BB:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Vehicle_InitRecord (0025A600): a vehicle's recorded path set up (in: ECX, EAX)
void Vehicle_InitRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = c.ecx;
    CallAt(c, 0x002492F0, 0x0025A613);
    c.ecx = c.esi;
    CallAt(c, 0x0024BFD0, 0x0025A61A);
    c.eax = R32(c.esi + 0x224u);
    LoadSS(c, 0, R32(0x83EB34u));
    LoadSS(c, 1, R32(0x83EF10u));
    c.ebx = 0u;
    W32(c.edi + 0x170u, c.eax);
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x8u)));
    W16(c.edi + 0x178u, uint16_t((c.eax & 0xFFFF)));
    c.eax = 0xFFFFFFFFu;
    W32(c.edi + 0x17Cu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W16(c.edi + 0x17Au, uint16_t((c.eax & 0xFFFF)));
    W32(c.edi + 0x180u, c.ebx);
    W32(c.edi + 0x188u, c.ebx);
    W32(c.edi + 0x18Cu, c.ebx);
    W32(c.edi + 0x190u, c.ebx);
    W32(c.edi + 0x194u, c.ebx);
    W32(c.edi + 0x1A8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1ACu, c.ebx);
    W32(c.edi + 0x1B0u, c.ebx);
    W32(c.edi + 0x1B4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1B8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);
    W32(c.edi + 0x1C4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1C0u, c.xmm[1].u[0]);
    W32(c.edi + 0x1C8u, c.ebx);
    W32(c.edi + 0x1CCu, c.ebx);
    W32(c.edi + 0x1D0u, c.xmm[0].u[0]);
    W32(c.edi + 0x1D4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1D8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1DCu, c.xmm[0].u[0]);
    W32(c.edi + 0x1E0u, c.xmm[0].u[0]);
    W32(c.edi + 0x1E4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1E8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1ECu, c.xmm[0].u[0]);
    W32(c.edi + 0x1F0u, c.xmm[0].u[0]);
    W32(c.edi + 0x1F4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1F8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1FCu, c.xmm[0].u[0]);
    W32(c.edi + 0x204u, c.ebx);
    W32(c.edi + 0x208u, c.ebx);
    c.ecx = c.esi + 0x150u;
    Push(c, c.ecx);
    c.edx = c.esi + 0x140u;
    W32(c.edi + 0x21Cu, c.eax);
    W32(c.edi + 0x220u, c.eax);
    W32(c.edi + 0x224u, c.eax);
    W32(c.edi + 0x228u, c.eax);
    W32(c.edi + 0x20Cu, c.eax);
    W32(c.edi + 0x210u, c.eax);
    W32(c.edi + 0x214u, c.eax);
    W32(c.edi + 0x218u, c.eax);
    W32(c.edi + 0x234u, c.eax);
    Push(c, c.edx);
    c.eax = c.esi;
    W32(c.edi + 0x23Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x240u, c.xmm[0].u[0]);
    W32(c.edi + 0x2F4u, c.ebx);
    W32(c.edi + 0x2FCu, c.ebx);
    W8(c.edi + 0x238u, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x300u, c.ebx);
    CallAt(c, 0x00255220, 0x0025A79F);
    c.esi = R32(c.esi + 0x22Cu);
    c.esp = c.esp + 0x8u;
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0xCu, c.esi);
    if (ua == ub) goto loc_0025A808;
    if (R32(c.esi + 0x20u) == c.ebx) goto loc_0025A808;
    SetLow8(c.ecx, uint32_t(R8(0x98E904u)));
    c.eax = 0x1u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98E904u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x83A444u;
        W32(0x98E904u, c.ecx);
        CallAt(c, 0x00292FE0, 0x0025A7DC);
        W32(0x98E900u, c.eax);
    }
    c.esi = R32(0x98E900u);
    c.eax = R32(c.esp + 0xCu);
    CallAt(c, 0x0023AEA0, 0x0025A7F0);
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025A808;
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.ecx + 0x20u);
    c.eax = c.eax << 6u;
    c.eax = R32(c.eax + c.edx * 1 + 0x68u);
    W32(c.edi + 0x1C0u, c.eax);
loc_0025A808:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// SP_func_bobbing (0025AD50): spawn of func_bobbing: its height, speed and phase (in: ECX)
void SP_func_bobbing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(0x98E934u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833A44u;
        W32(0x98E934u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AD72);
        W32(0x98E930u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B058u;
        W32(0x98E934u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AD8F);
        W32(0x98E92Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x83B050u;
        W32(0x98E934u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025ADAC);
        W32(0x98E928u, c.eax);
    }
    c.esi = R32(c.esp + 0x14u);
    c.edx = R32(0x98E930u);
    c.ebx = c.esi + 0x2FCu;
    Push(c, c.ebx);
    Push(c, 0x40800000u);
    CallAt(c, 0x00249DA0, 0x0025ADCC);
    c.edx = R32(0x98E92Cu);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    Push(c, 0x42000000u);
    CallAt(c, 0x00249DA0, 0x0025ADE1);
    SetLow8(c.ecx, uint32_t(R8(0x98E934u)));
    c.eax = 0x8u;
    c.esp = c.esp + 0x10u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98E934u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x83B060u;
        W32(0x98E934u, c.ecx);
        CallAt(c, 0x00292FE0, 0x0025AE0B);
        W32(0x98E924u, c.eax);
    }
    c.edx = R32(0x98E924u);
    c.edi = c.esi + 0x358u;
    Push(c, 0x2u);
    CallAt(c, 0x00249D40, 0x0025AE23);
    c.edx = R32(0x98E928u);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x0025AE35);
    c.esp = c.esp + 0xCu;
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AE3F);
    CallAt(c, 0x002583F0, 0x0025AE44);
    c.edx = R32(c.esi + 0x140u);
    LoadSS(c, 0, R32(c.ebx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);
    W32(c.esi + 0x20u, c.edx);
    c.eax = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.eax);
    c.ecx = R32(c.esi + 0x148u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);
    W32(c.esi + 0x1Cu, c.eax);
    c.eax = R32(c.esi + 0x2A0u);
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.esi + 0x28u, c.ecx);
    W32(c.esi + 0x18u, c.edx);
    W32(c.esi + 0x14u, 0x4u);
    if ((ua & ub) != 0) {
        c.edi = Pop(c);
        W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {
        c.edi = Pop(c);
        W32(c.esi + 0x30u, c.xmm[0].u[0]);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.edi = Pop(c);
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Vehicle_EnterPlayer (0025BB60): the player enters a vehicle (in: EDI, EAX)
void Vehicle_EnterPlayer(X86Context& c) {
    c.esp = c.esp - 0x90u;
    Push(c, c.ebx);
    c.ebx = R32(c.edi + 0x23Cu);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ebp = R32(c.esi + 0x248u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x178u)))));
    c.ecx = R32(c.eax * 4 + 0x950A28u);
    c.eax = R32(c.ebp + 0x2B0u);
    c.edx = c.esp + 0x5Cu;
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.esi);
    W32(c.esp + 0x18u, c.ecx);
    CallAt(c, 0x002E3780, 0x0025BB9B);
    c.edx = R32(c.ebp + 0x2C4u);
    c.ecx = c.esp + 0x28u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.esi);
    CallAt(c, 0x002E3780, 0x0025BBAD);
    c.eax = c.esp + 0x28u;
    c.ecx = c.esp + 0x34u;
    CallAt(c, 0x002A26A0, 0x0025BBBA);
    c.xmm[0] = X86Xmm{};
    c.ecx = c.esp + 0xA4u;
    c.eax = c.edi;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    CallAt(c, 0x0024EEC0, 0x0025BBD1);
    c.eax = c.esp + 0x28u;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x0025BBDC);
    Push(c, 0x82EEC0u);
    Push(c, 0x82EEC0u);
    Push(c, c.esi);
    SetLow8(c.eax, 0u);
    c.ecx = 0x838A54u;
    CallAt(c, 0x002E44B0, 0x0025BBF3);
    c.esp = c.esp + 0x24u;
    if (c.eax == 0) {
        Push(c, 0x83A064u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x0025BC06);
        c.esp = c.esp + 0x8u;
    }
    c.eax = R32(c.edi + 0x224u);
    c.ecx = R32(c.ebp + 0x1CCu);
    if (c.ecx == c.eax) {
        c.eax = 0u;
        W32(c.ebp + 0x1C8u, c.eax);
        W32(c.ebp + 0x1CCu, c.eax);
    }
    c.ebp = R32(c.esp + 0xCu);
    c.eax = R32(c.ebp + 0x3Cu);
    if (c.eax == 0) {
        W8(c.esi + 0x297u, uint8_t(0x2u));
        c.ecx = 0x1u;
        goto loc_0025BC50;
    }
    c.eax = R32(c.esi + 0x10u);
    c.eax = c.eax | 0x400u;
    c.ecx = 0x2u;
    W32(c.esi + 0x10u, c.eax);
loc_0025BC50:
    c.edx = R32(c.esi + 0x10u);
    c.eax = R32(c.esi + 0x224u);
    c.edx = c.edx | 0x100000u;
    W32(c.esi + 0x10u, c.edx);
    c.edx = R32(0x95F534u);
    W32(c.edi + 0x1A0u, c.eax);
    c.eax = R32(c.edi + 0x224u);
    W32(c.esi + 0x1A0u, c.eax);
    W32(c.ebx + 0x4E4u, c.ecx);
    c.ecx = R32(c.ebx + 0xC0u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x20u)))));
    c.ecx = c.ecx & 0xFFBFFFFFu;
    c.ecx = c.ecx | 0x300000u;
    W32(c.ebx + 0x4E8u, c.eax);
    W32(c.ebx + 0xC0u, c.ecx);
    if (c.edi == R32(c.edx + 0x4u)) {
        Push(c, 0x1u);
        Push(c, 0x82E058u);
        Push(c, 0x82C538u);
        W8(0x95F91Fu, uint8_t(0x0u));
        CallAt(c, 0x0029C030, 0x0025BCBF);
        c.esp = c.esp + 0xCu;
    }
    if (uint32_t(R16(c.ebp + 0x20u)) == 0x5u) {
        W32(c.ebx + 0x468u, 0x0u);
        goto loc_0025BCE1;
    }
    c.eax = R32(c.esi + 0x224u);
    W32(c.ebx + 0x468u, c.eax);
loc_0025BCE1:
    c.eax = R32(c.esi + 0x248u);
    W8(c.eax + 0x238u, uint8_t(0x1u));
    c.ecx = R32(0x97A83Cu);
    Push(c, c.ecx);
    CallAt(c, 0x002B75C0, 0x0025BCFA);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x90u;
    return Ret(c);
}

// turret_controller (0025C6A0): the turret aimed by its user's view
void turret_controller(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.ebx);
    c.ebx = R32(0x98EBA4u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x28u);
    LoadSS(c, 0, R32(c.edi + 0x94u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x90u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x839A18u;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C6ED);
        W32(0x98EBA0u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x839A04u;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C70A);
        W32(0x98EB9Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x8399F0u;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C727);
        W32(0x98EB98u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {
        c.ebx = c.ebx | 0x8u;
        c.edx = 0x8399DCu;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C744);
        W32(0x98EB94u, c.eax);
    }
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025C77B;
    c.esi = R32(0x98EBA0u);
    CallAt(c, 0x0023AEA0, 0x0025C75E);
    if (int32_t(c.eax) < 0) goto loc_0025C77B;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = c.esp + 0x20u;
    Push(c, c.eax);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C775);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025C77B:
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025C7AD;
    c.esi = R32(0x98EB9Cu);
    CallAt(c, 0x0023AEA0, 0x0025C790);
    if (int32_t(c.eax) < 0) goto loc_0025C7AD;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C7A7);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025C7AD:
    c.eax = R32(c.edi + 0x22Cu);
    ua = c.eax;
    LoadSS(c, 1, R32(c.esp + 0x1Cu));
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    if (ua == 0) goto loc_0025C7F7;
    c.esi = R32(0x98EB98u);
    CallAt(c, 0x0023AEA0, 0x0025C7DA);
    if (int32_t(c.eax) < 0) goto loc_0025C7F7;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C7F1);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025C7F7:
    c.eax = R32(c.edi + 0x22Cu);
    ua = c.eax;
    LoadSS(c, 1, R32(c.esp + 0x18u));
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    if (ua == 0) goto loc_0025C83E;
    c.esi = R32(0x98EB94u);
    CallAt(c, 0x0023AEA0, 0x0025C824);
    if (int32_t(c.eax) < 0) goto loc_0025C83E;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C83B);
    c.esp = c.esp + 0x14u;
loc_0025C83E:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Vehicle_UpdateTurretBones (0025C8D0): the vehicle's turret bones turned to its aim (in: EDI)
void Vehicle_UpdateTurretBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x248u);
    c.esp = c.esp - 0x24u;
    Push(c, c.ebp);
    c.ebp = R32(c.edi + 0x22Cu);
    if (c.ebp == 0) goto loc_0025CA54;
    c.ecx = R32(c.ebp + 0x20u);
    if (c.ecx == 0) goto loc_0025CA54;
    ua = c.eax;
    c.xmm[0] = X86Xmm{};
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    if (ua != 0) {
        LoadSS(c, 0, R32(c.eax + 0x250u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x258u));
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x260u));
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x264u));
        c.ecx = c.esp + 0x4u;
        c.eax = c.edi;
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        CallAt(c, 0x00249EB0, 0x0025C973);
    }
    Push(c, c.ebx);
    c.ebx = R32(0x98EBC4u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x83A0E0u;
        W32(0x98EBC4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C993);
        W32(0x98EBC0u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x838A48u;
        W32(0x98EBC4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C9B0);
        W32(0x98EBBCu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x838A28u;
        W32(0x98EBC4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C9CD);
        W32(0x98EBB8u, c.eax);
    }
    if (c.ebp == 0) goto loc_0025C9FA;
    c.esi = R32(0x98EBC0u);
    c.eax = c.ebp;
    CallAt(c, 0x0023AEA0, 0x0025C9E3);
    if (int32_t(c.eax) < 0) goto loc_0025C9FA;
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C9F7);
    c.esp = c.esp + 0x14u;
loc_0025C9FA:
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025CA26;
    c.esi = R32(0x98EBBCu);
    CallAt(c, 0x0023AEA0, 0x0025CA0F);
    if (int32_t(c.eax) < 0) goto loc_0025CA26;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025CA23);
    c.esp = c.esp + 0x14u;
loc_0025CA26:
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025CA52;
    c.esi = R32(0x98EBB8u);
    CallAt(c, 0x0023AEA0, 0x0025CA3B);
    if (int32_t(c.eax) < 0) goto loc_0025CA52;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.edx = c.esp + 0x2Cu;
    Push(c, c.edx);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025CA4F);
    c.esp = c.esp + 0x14u;
loc_0025CA52:
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0025CA54:
    c.ebp = Pop(c);
    c.esp = c.esp + 0x24u;
    return Ret(c);
}

// fire_grenadeCooked (0025E450): a cooked grenade thrown with its remaining fuse (in: ECX, EAX)
void fire_grenadeCooked(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    c.xmm[0] = X86Xmm{};
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(0x95F4D8u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = uint32_t(R8(c.esi + 0x3u));
    c.ebx = R32(c.ecx + c.eax * 4);
    c.eax = R32(c.esi + 0x220u);
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    if (ua == ub) {
        c.edx = R32(0x95F638u);
        c.eax = R32(c.edx + 0x34u);
    }
    CallAt(c, 0x002D7030, 0x0025E49E);
    c.ebp = c.eax;
    c.ecx = c.ebp + 0x25Cu;
    Push(c, 0x984BE8u);
    CallAt(c, 0x0011D600, 0x0025E4B0);
    c.eax = R32(c.ebp + 0x25Cu);
    if (c.eax != 0) {
        c.edx = c.eax + 0x6u;
        goto loc_0025E4C1;
    }
    c.edx = 0u;
loc_0025E4C1:
    CallAt(c, 0x00292FE0, 0x0025E4C6);
    c.ecx = R32(c.esp + 0x2Cu);
    W32(c.ebp + 0x260u, c.eax);
    c.edx = R32(c.ebx + 0x754u);
    c.eax = R32(0x98540Cu);
    W32(c.ebp + 0x32Cu, 0x9u);
    W8(c.ebp, uint8_t(0x3u));
    W32(c.ebp + 0xD4u, 0xA0u);
    c.eax = c.eax - c.edx;
    c.edx = c.eax + c.ecx * 1 + 0xFAu;
    c.ecx = R32(c.ebp + 0x10u);
    W32(c.ebp + 0x328u, c.edx);
    c.xmm[3] = X86Xmm{};
    c.ecx = c.ecx | 0x8000u;
    W32(c.ebp + 0x10u, c.ecx);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3u)));
    W8(c.ebp + 0x3u, uint8_t((c.eax & 0xFF)));
    c.eax = R32(c.esi + 0x224u);
    W32(c.ebp + 0x1A0u, c.eax);
    c.esi = R32(c.esi + 0x224u);
    W32(c.ebp + 0x2B0u, c.esi);
    c.ecx = R32(c.ebx + 0x5B8u);
    W32(c.ebp + 0x358u, c.ecx);
    c.edx = R32(c.ebx + 0x728u);
    W32(c.ebp + 0x35Cu, c.edx);
    c.eax = R32(c.ebx + 0x72Cu);
    W32(c.ebp + 0x360u, c.eax);
    c.ecx = R32(c.ebx + 0x724u);
    W32(c.ebp + 0x364u, c.ecx);
    W32(c.ebp + 0x368u, 0x5u);
    W32(c.ebp + 0x36Cu, 0x6u);
    W32(c.ebp + 0x2A8u, 0x280E091u);
    W32(c.ebp + 0x14u, 0x0u);
    LoadSS(c, 0, R32(c.edi));
    LoadSS(c, 1, R32(c.edi + 0x4u));
    LoadSS(c, 2, R32(c.edi + 0x8u));
    W32(c.ebp + 0x20u, c.xmm[0].u[0]);
    W32(c.ebp + 0x24u, c.xmm[1].u[0]);
    W32(c.ebp + 0x28u, c.xmm[2].u[0]);
    c.xmm[4].f[0] = float(int32_t(R32(c.ebx + 0x730u)));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];
    W32(c.ebp + 0x2Cu, c.xmm[4].u[0]);
    c.xmm[4].f[0] = float(int32_t(R32(c.ebx + 0x730u)));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];
    W32(c.ebp + 0x30u, c.xmm[4].u[0]);
    c.xmm[3].f[0] = float(int32_t(R32(c.ebx + 0x730u)));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EB34u);
    W32(c.ebp + 0x34u, c.xmm[3].u[0]);
    W32(c.ebp + 0x140u, c.xmm[0].u[0]);
    W32(c.ebp + 0x144u, c.xmm[1].u[0]);
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x10u;
    W32(c.ebp + 0x148u, c.xmm[2].u[0]);
    CallAt(c, 0x002A0850, 0x0025E5FD);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.ebp + 0x150u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.ebp + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    W32(c.ebp + 0x158u, c.xmm[0].u[0]);
    c.edx = R32(c.ebp + 0x150u);
    c.xmm[0] = X86Xmm{};
    W32(c.ebp + 0x44u, c.edx);
    c.eax = R32(c.ebp + 0x154u);
    W32(c.ebp + 0x48u, c.eax);
    c.ecx = R32(c.ebp + 0x158u);
    W32(c.ebp + 0x4Cu, c.ecx);
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);
    W32(c.ebp + 0x54u, c.xmm[0].u[0]);
    W32(c.ebp + 0x50u, c.xmm[0].u[0]);
    c.eax = 0u;
    W32(c.ebp + 0x38u, c.eax);
    W32(c.ebp + 0x3Cu, c.eax);
    W32(c.ebp + 0x40u, c.eax);
    c.edx = R32(c.ebp + 0x150u);
    W32(c.ebp + 0x150u, c.edx);
    c.eax = R32(c.ebp + 0x154u);
    W32(c.ebp + 0x154u, c.eax);
    c.ecx = R32(c.ebp + 0x158u);
    W32(c.ebp + 0x158u, c.ecx);
    c.ebx = R32(c.ebx + 0x738u);
    if (uint32_t(R8(c.ebx)) != 0x0u) {
        c.eax = R32(c.ebp + 0x220u);
        if (c.eax == 0xFFFFFFFFu) {
            c.edx = R32(0x95F638u);
            c.eax = R32(c.edx + 0x34u);
        }
        c.ecx = R32(0x95F6ACu);
        Push(c, c.eax);
        c.eax = c.esp + 0x30u;
        Push(c, c.eax);
        Push(c, c.ecx);
        c.eax = c.ebx;
        CallAt(c, 0x00241F40, 0x0025E6B6);
        c.edx = R32(c.eax);
        W32(c.ebp + 0x258u, c.edx);
    }
    Push(c, c.ebp);
    CallAt(c, 0x002E8BE0, 0x0025E6C4);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.ebp;
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// G_FreeLevelEntities (0025F650): the level's entities freed
void G_FreeLevelEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x8u);
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua != ub) {
        Push(c, c.ebx);
        Push(c, c.eax);
        CallAt(c, 0x002BE420, 0x0025F66B);
        c.esp = c.esp + 0x8u;
    }
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_0025F69B;
loc_0025F684:
    c.eax = R32(c.esi);
    if (c.eax != c.ebx) {
        Push(c, c.ebx);
        Push(c, c.eax);
        CallAt(c, 0x002BE420, 0x0025F691);
        c.esp = c.esp + 0x8u;
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_0025F684;
loc_0025F69B:
    CallAt(c, 0x00042460, 0x0025F6A0);
    c.ecx = R32(0x97D36Cu);
    c.eax = 0x97D370u;
    c.ecx = c.ecx * 4 + 0x97D370u;
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x10u, c.ecx);
    if (ua == ub) goto loc_0025F7A7;
    Push(c, c.ebp);
loc_0025F6C3:
    c.ebp = R32(c.eax);
    if (c.ebp == c.ebx) goto loc_0025F797;
    c.edi = R32(c.ebp + 0x22Cu);
    if (c.edi == c.ebx) goto loc_0025F797;
    Push(c, c.ebx);
    CallAt(c, 0x00240CE0, 0x0025F6E1);
    c.esi = R32(c.ebp + 0x238u);
    c.esp = c.esp + 0x4u;
    if (c.esi != c.ebx) {
        c.ecx = R32(c.esi + 0x568u);
        if (c.ecx != c.ebx) {
            c.edi = R32(c.esi);
            CallAt(c, 0x000B3690, 0x0025F6FF);
            Push(c, c.edi);
            CallAt(c, 0x0022C0F0, 0x0025F705);
            c.eax = R32(c.esi + 0x568u);
            c.ecx = 0x8F0470u;
            CallAt(c, 0x0002B0A0, 0x0025F715);
            c.ecx = R32(c.esi);
            W32(c.esi + 0x568u, c.ebx);
            W8(c.ecx + 0x294u, uint8_t((c.ebx & 0xFF)));
        }
        c.eax = c.esi;
        c.ecx = 0x8DFDE0u;
        CallAt(c, 0x0002AFB0, 0x0025F72F);
        W32(c.ebp + 0x238u, c.ebx);
    }
    c.edi = R32(c.ebp + 0x22Cu);
    ua = c.edi; ub = c.ebx;
    c.esi = R32(c.ebp + 0x220u);
    if (ua == ub) goto loc_0025F77A;
    Push(c, c.edi);
    CallAt(c, 0x0023CEA0, 0x0025F74B);
    if (c.esi == 0xFFFFFFFFu) goto loc_0025F771;
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0025F765;
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_0025F765;
    c.edx = R32(0x95F638u);
    c.ecx = R32(c.edx + c.esi * 4 + 0x38u);
    goto loc_0025F767;
loc_0025F765:
    c.ecx = 0u;
loc_0025F767:
    Push(c, c.edi);
    CallAt(c, 0x0028BFC0, 0x0025F76D);
    if ((c.eax & 0xFF) != 0) goto loc_0025F77A;
loc_0025F771:
    Push(c, c.edi);
    CallAt(c, 0x000428D0, 0x0025F777);
    c.esp = c.esp + 0x4u;
loc_0025F77A:
    W32(c.ebp + 0x22Cu, c.ebx);
    c.ebp = R32(c.ebp + 0x224u);
    Push(c, c.ebp);
    CallAt(c, 0x0024CAB0, 0x0025F78C);
    c.ecx = R32(c.esp + 0x18u);
    c.eax = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x4u;
loc_0025F797:
    c.eax = c.eax + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);
    if (ua != ub) goto loc_0025F6C3;
    c.ebp = Pop(c);
loc_0025F7A7:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Jump(c, 0x002CED30);
}

// LaunchItem (0025FB20): an item entity spawned and thrown with a velocity (in: EAX)
void LaunchItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x95F638u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x34u);
    if (c.edi == 0xFFFFFFFFu) goto loc_0025FB59;
    if (int32_t(c.edi) < 0) goto loc_0025FB45;
    if (int32_t(c.edi) >= int32_t(0x63u)) goto loc_0025FB45;
    c.eax = R32(c.eax + c.edi * 4 + 0x38u);
    goto loc_0025FB47;
loc_0025FB45:
    c.eax = 0u;
loc_0025FB47:
    Push(c, 0x460u);
    Push(c, 0x10u);
    c.ecx = c.eax;
    CallAt(c, 0x0028C0F0, 0x0025FB55);
    if (c.eax != 0) goto loc_0025FB6C;
loc_0025FB59:
    Push(c, 0x460u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x0025FB65);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_0025FB76;
loc_0025FB6C:
    Push(c, c.edi);
    CallAt(c, 0x002D6BA0, 0x0025FB72);
    c.edi = c.eax;
    goto loc_0025FB78;
loc_0025FB76:
    c.edi = 0u;
loc_0025FB78:
    W32(0x985374u, R32(0x985374u) + 1u);
    c.eax = R32(c.esp + 0x1Cu);
    c.ecx = c.esi;
    CallAt(c, 0x002532F0, 0x0025FB89);
    c.ecx = R32(c.edi + 0x224u);
    c.esi = c.esi << 5u;
    c.esi = c.esi + c.eax;
    W32(c.esi * 4 + 0x985E30u, c.ecx);
    c.ecx = c.ebp;
    c.ecx = c.ecx - 0x96BD10u;
    c.eax = 0x4EC4EC4Fu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    W8(c.edi, uint8_t(0x2u));
    W16(c.edi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = R32(c.ebp + 0x4u);
    c.esi = c.edi + 0x25Cu;
    Push(c, c.ecx);
    c.ecx = c.esi;
    CallAt(c, 0x0011DD20, 0x0025FBCC);
    c.esi = R32(c.esi);
    if (c.esi != 0) {
        c.edx = c.esi + 0x6u;
        goto loc_0025FBD9;
    }
    c.edx = 0u;
loc_0025FBD9:
    CallAt(c, 0x00292FE0, 0x0025FBDE);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.edi + 0x260u, c.eax);
    W32(c.edi + 0x3B0u, c.ebp);
    ua = R32(c.ebp + 0x24u); ub = 0x1u;
    W32(c.edi + 0xE0u, c.xmm[0].u[0]);
    W32(c.edi + 0xE4u, c.xmm[0].u[0]);
    if (ua == ub) {
        W32(c.edi + 0xE8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(0x83EB20u));
        W32(c.edi + 0xF0u, c.xmm[0].u[0]);
        W32(c.edi + 0xF4u, c.xmm[0].u[0]);
        goto loc_0025FC55;
    }
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0xE8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.edi + 0xF0u, c.xmm[0].u[0]);
    W32(c.edi + 0xF4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EBA8u));
loc_0025FC55:
    W32(c.edi + 0xF8u, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x10u);
    c.esi = R32(c.edi + 0xD4u);
    c.edx = c.edx | 0x10u;
    W32(c.edi + 0x10u, c.edx);
    c.edx = R32(0x95F534u);
    W32(c.edi + 0x134u, 0x407C0108u);
    c.esi = c.esi | 0x200u;
    W32(c.edi + 0xD4u, c.esi);
    c.eax = R32(c.edx + 0x4u);
    c.eax = R32(c.eax + 0x224u);
    W32(c.edi + 0x1A0u, c.eax);
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.ebp + 0xCu);
    c.edx = c.edi;
    CallAt(c, 0x002D7C60, 0x0025FCA5);
    Push(c, c.edi);
    CallAt(c, 0x002E8BE0, 0x0025FCAB);
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0x338u, 0x7u);
    c.ecx = R32(c.ebx);
    W32(c.edi + 0x20u, c.ecx);
    c.edx = R32(c.ebx + 0x4u);
    W32(c.edi + 0x24u, c.edx);
    c.eax = R32(c.ebx + 0x8u);
    W32(c.edi + 0x28u, c.eax);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = 0u;
    W32(c.edi + 0x14u, c.eax);
    W32(c.edi + 0x18u, c.eax);
    W32(c.edi + 0x1Cu, c.eax);
    c.ecx = R32(c.ebx);
    W32(c.edi + 0x140u, c.ecx);
    c.edx = R32(c.ebx + 0x4u);
    W32(c.edi + 0x144u, c.edx);
    c.eax = R32(c.ebx + 0x8u);
    W32(c.edi + 0x148u, c.eax);
    c.eax = R32(c.esp + 0x1Cu);
    W32(c.edi + 0x14u, 0x5u);
    c.ecx = R32(0x98540Cu);
    W32(c.edi + 0x18u, c.ecx);
    c.edx = R32(c.eax);
    W32(c.edi + 0x2Cu, c.edx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.edi + 0x30u, c.ecx);
    c.edx = R32(c.eax + 0x8u);
    c.esp = c.esp + 0x4u;
    W32(c.edi + 0x34u, c.edx);
    W32(c.edi + 0x2A4u, 0x40u);
    CallAt(c, 0x002D7FE0, 0x0025FD34);
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// Weapon_SpawnClusterGrenades (0025FD40): the cluster grenades of an explosion spawned
void Weapon_SpawnClusterGrenades(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.eax + 0x3Cu);
    c.eax = R32(0x8D5A70u);
    c.esp = c.esp - 0xD0u;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x754u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xE4u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    goto loc_0025FD70;
loc_0025FD70:
    c.edx = R32(c.esp + 0xE8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.edi = R32(c.edx + 0x3Cu);
    c.eax = c.eax + 0x269EC3u;
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x168u));
    c.eax = uint32_t(int32_t(c.eax) >> 15u);
    W32(c.esp + c.esi * 1 + 0x68u, c.eax);
    CallAt(c, 0x001EFCC0, 0x0025FD9F);
    c.xmm[1].f[0] = float(int32_t(R32(c.edi + 0x750u)));
    c.ecx = R32(c.edi + 0x758u);
    c.edx = R32(c.edi + 0x75Cu);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.esp + c.esi * 1 + 0x2Cu, c.eax);
    c.eax = R32(0x8D5A70u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.eax = c.eax + 0x269EC3u;
    c.edx = c.edx - c.ecx;
    c.edi = c.eax;
    c.edi = c.edi >> 17u;
    c.edx = uint32_t(int32_t(c.edx) * int32_t(c.edi));
    c.edx = uint32_t(int32_t(c.edx) >> 15u);
    c.edx = c.edx + c.ecx;
    W32(c.esp + c.esi * 1 + 0xA4u, c.edx);
    c.esi = c.esi + 0x4u;
    ua = c.esi; ub = 0x3Cu;
    W32(0x8D5A70u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_0025FD70;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    c.edi = R32(c.esp + 0x10u);
    c.esi = 0u;
    c.esp = c.esp;
loc_0025FE30:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + c.esi * 1 + 0x68u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x20u;
    c.eax = c.esp + 0x1Cu;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x0025FE51);
    Push(c, c.edi);
    c.ecx = c.esp + 0x18u;
    c.eax = c.esp + 0x1Cu;
    CallAt(c, 0x000110F0, 0x0025FE5F);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[3] = X86Xmm{};
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x1Cu);
    c.xmm[2] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x20u);
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x24u);
    c.xmm[4] = c.xmm[0];
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + c.esi * 1 + 0x34u)));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebp);
    c.xmm[2] = c.xmm[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ebp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0x8u);
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));
    W32(c.esp + 0x28u, c.xmm[1].u[0]);
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    c.ecx = R32(c.esp + 0xECu);
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.edx));
    Push(c, c.ebx);
    c.eax = c.esp + 0x2Cu;
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    CallAt(c, 0x0025E450, 0x0025FEE2);
    c.edx = R32(c.esp + c.esi * 1 + 0xB0u);
    c.esi = c.esi + 0x4u;
    c.esp = c.esp + 0xCu;
    c.ebx = c.ebx + c.edx;
    if (int32_t(c.esi) < int32_t(0x3Cu)) goto loc_0025FE30;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xD0u;
    return Ret(c);
}

// G_CallSpawn (00260220): an entity's spawn function called by its class name (in: EDI)
void G_CallSpawn(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x25Cu);
    c.esp = c.esp - 0x8u;
    if (c.eax == 0) goto loc_0026031D;
    if (c.eax == 0) goto loc_0026031D;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0026031D;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0026031D;
    c.eax = R32(0x983E28u);
    if (c.eax == 0) {
        CallAt(c, 0x00251140, 0x00260259);
    }
    c.eax = R32(c.edi + 0x260u);
    Push(c, c.esi);
    W32(c.esp + 0x4u, c.eax);
    c.ecx = c.esp + 0x4u;
    c.eax = c.esp + 0x8u;
    c.esi = 0x983E1Cu;
    CallAt(c, 0x000289C0, 0x00260276);
    c.eax = R32(c.esp + 0x8u);
    if (c.eax != R32(0x983E24u)) {
        c.ecx = R32(c.eax + 0xCu);
        Push(c, c.edi);
        CallAt(c, R32(c.ecx * 8 + 0x9885E4u), 0x0026028D);
        c.esp = c.esp + 0x4u;
        c.esi = c.edi;
        CallAt(c, 0x002FB310, 0x00260297);
        c.eax = 0x1u;
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x25Cu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_002602B2;
    }
    c.eax = 0u;
loc_002602B2:
    Push(c, 0x6u);
    Push(c, 0x839DC8u);
    Push(c, c.eax);
    CallAt(c, 0x001EEAF0, 0x002602BF);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) goto loc_002602DA;
    Push(c, 0x839D98u);
    CallAt(c, 0x00248AF0, 0x002602D0);
    c.esp = c.esp + 0x4u;
loc_002602D3:
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_002602DA:
    c.eax = R32(0x96BD48u);
    ua = c.eax;
    c.esi = 0x96BD44u;
    if (ua == 0) goto loc_002602D3;
    c.eax = R32(c.edi + 0x260u);
    c.edi = c.edi;
loc_002602F0:
    if (R32(c.esi) != c.eax) {
        c.ecx = R32(c.esi + 0x38u);
        c.esi = c.esi + 0x34u;
        if (c.ecx != 0) goto loc_002602F0;
        c.eax = 0u;
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = c.edi;
    CallAt(c, 0x0025F7C0, 0x0026030C);
    c.esi = c.edi;
    CallAt(c, 0x002FB310, 0x00260313);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_0026031D:
    c.eax = 0u;
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_FindUnstuckPosition (00261DF0): a position near the entity where it is not stuck (in: ESI)
void G_FindUnstuckPosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x88u;
    Push(c, c.ebx);
    Push(c, c.edi);
    W32(c.esp + 0x14u, 0x1u);
    c.edi = c.esi + 0xF0u;
    c.esp = c.esp;
loc_00261E10:
    c.xmm[3].f[0] = float(int32_t(R32(c.esp + 0x14u)));
    c.eax = 0u;
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);
    W32(c.esp + 0x10u, c.eax);
    goto loc_00261E30;
loc_00261E24:
    LoadSS(c, 3, R32(c.esp + 0x1Cu));
    c.eax = R32(c.esp + 0x10u);
    c.edi = c.edi;
loc_00261E30:
    LoadSS(c, 0, R32(c.eax + 0x82FE08u));
    LoadSS(c, 1, R32(c.eax + 0x82FE00u));
    LoadSS(c, 2, R32(c.eax + 0x82FE04u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x148u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x140u);
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esi + 0x144u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBB8u);
    W32(c.esp + 0x20u, c.xmm[1].u[0]);
    W32(c.esp + 0x24u, c.xmm[2].u[0]);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    W32(c.esp + 0x34u, c.xmm[2].u[0]);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    W32(c.esp + 0x18u, 0x0u);
    goto loc_00261EB0;
loc_00261EB0:
    c.ecx = R32(c.esi + 0x2A8u);
    c.eax = R32(c.esi + 0x224u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esp + 0x4Cu;
    Push(c, c.edx);
    Push(c, c.edi);
    c.eax = c.esi + 0xE0u;
    Push(c, c.eax);
    c.eax = c.esp + 0x78u;
    Push(c, c.eax);
    c.ebx = c.esp + 0x4Cu;
    CallAt(c, 0x002E9AF0, 0x00261EE3);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB9u)));
    c.esp = c.esp + 0x2Cu;
    if ((c.eax & 0xFF) != 0) {
        LoadSS(c, 1, R32(c.esp + 0x28u));
        LoadSS(c, 0, R32(0x83EBB8u));
        c.eax = R32(c.esp + 0x18u);
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
        W32(c.esp + 0x28u, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(c.esp + 0x38u));
        c.eax = c.eax + 0x10u;
        ua = c.eax; ub = 0x40u;
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
        W32(c.esp + 0x38u, c.xmm[1].u[0]);
        W32(c.esp + 0x18u, c.eax);
        if (int32_t(ua) <= int32_t(ub)) goto loc_00261EB0;
        goto loc_00261F98;
    }
    c.ecx = R32(c.esi + 0x2A8u);
    c.eax = R32(c.esi + 0x224u);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esp + 0x5Cu;
    Push(c, c.edx);
    W32(c.esp + 0x60u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    Push(c, c.edi);
    c.eax = c.esi + 0xE0u;
    Push(c, c.eax);
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x50u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x830C1Cu);
    c.eax = c.esp + 0x78u;
    Push(c, c.eax);
    c.ebx = c.esp + 0x4Cu;
    W32(c.esp + 0x74u, c.xmm[0].u[0]);
    CallAt(c, 0x002E9AF0, 0x00261F8A);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB9u)));
    c.esp = c.esp + 0x2Cu;
    if ((c.eax & 0xFF) == 0) goto loc_00261FCC;
loc_00261F98:
    c.eax = R32(c.esp + 0x10u);
    c.eax = c.eax + 0xCu;
    ua = c.eax; ub = 0x138u;
    W32(c.esp + 0x10u, c.eax);
    if (ua < ub) goto loc_00261E24;
    c.eax = R32(c.esp + 0x14u);
    c.eax = c.eax + 0x20u;
    ua = c.eax; ub = 0xA0u;
    W32(c.esp + 0x14u, c.eax);
    if (int32_t(ua) <= int32_t(ub)) goto loc_00261E10;
    c.eax = 0u;
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_00261FCC:
    LoadSS(c, 0, R32(c.esp + 0x50u));
    LoadSS(c, 1, R32(c.esp + 0x54u));
    LoadSS(c, 2, R32(c.esp + 0x58u));
    W32(c.esi + 0x140u, c.xmm[0].u[0]);
    W32(c.esi + 0x144u, c.xmm[1].u[0]);
    W32(c.esi + 0x148u, c.xmm[2].u[0]);
    c.eax = R32(c.esi + 0x23Cu);
    ua = c.eax;
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[1].u[0]);
    W32(c.esi + 0x28u, c.xmm[2].u[0]);
    if (ua != 0) {
        W32(c.eax, c.xmm[0].u[0]);
        c.ecx = R32(c.esi + 0x23Cu);
        W32(c.ecx + 0x4u, c.xmm[1].u[0]);
        c.edx = R32(c.esi + 0x23Cu);
        W32(c.edx + 0x8u, c.xmm[2].u[0]);
    }
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_EnterProne (00265900): the actor goes prone (in: EDI, EBX)
void Actor_EnterProne(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x1Cu;
    c.eax = R32(c.edi + 0x19Cu);
    Push(c, c.esi);
    c.esi = c.edi + 0x198u;
    c.edx = 0u;
    if (c.eax == c.edx) goto loc_00265942;
    if (R32(c.esi) != c.edx) goto loc_00265942;
    c.ecx = R32(c.esi + 0x8u);
    if (c.ecx == c.edx) goto loc_002659ED;
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_002659E0;
    c.eax = c.eax - c.ecx;
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_002659ED;
    W32(c.esi + 0x4u, c.edx);
loc_00265942:
    W32(c.esi, c.edx);
    c.edx = R32(0x98540Cu);
    Push(c, 0x42340000u);
    W32(c.edi + 0x19Cu, c.edx);
    Push(c, 0x1u);
    Push(c, 0x2601E0u);
    W32(c.edi + 0x1A0u, c.ebx);
    c.edx = R32(0x82E118u);
    c.eax = R32(0x82E110u);
    c.ecx = R32(0x82E114u);
    Push(c, 0x2601A0u);
    W32(c.esp + 0x28u, c.edx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    Push(c, 0x1u);
    c.edx = c.edi + 0x1ACu;
    Push(c, c.edx);
    W32(c.esp + 0x2Cu, c.eax);
    c.eax = R32(0x82E11Cu);
    c.edx = c.edi + 0x1A8u;
    Push(c, c.edx);
    W32(c.esp + 0x3Cu, c.eax);
    c.eax = R32(c.edi);
    c.edx = c.edi + 0x1A4u;
    Push(c, c.edx);
    c.edx = R32(c.eax + 0x154u);
    Push(c, c.edx);
    c.edx = R32(0x98A550u);
    W32(c.esp + 0x3Cu, c.ecx);
    c.ecx = R32(c.eax + 0x224u);
    Push(c, 0x41C00000u);
    Push(c, c.edx);
    c.eax = c.eax + 0x140u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = 0u;
    CallAt(c, 0x002DCC60, 0x002659D2);
    c.esp = c.esp + 0x38u;
    W32(c.edi + 0x194u, c.eax);
loc_002659DB:
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_002659E0:
    c.ecx = c.ecx + c.eax;
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_002659ED;
    W32(c.esi + 0x8u, c.edx);
loc_002659ED:
    c.eax = R32(c.edi + 0x1A0u);
    if (c.eax == c.edx) goto loc_002659DB;
    if (c.ebx == c.eax) goto loc_002659DB;
    c.ecx = R32(0x98540Cu);
    CallAt(c, 0x002AD770, 0x00265A06);
    LoadSS(c, 1, R32(0x83EB20u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.ecx = R32(0x98540Cu);
        c.xmm[1].f[0] = float(int32_t(c.ebx));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
        c.ecx = c.ecx - c.eax;
        W32(c.edi + 0x19Cu, c.ecx);
    }
    W32(c.edi + 0x1A0u, c.ebx);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_UpdatePlayerNodeClaim (00269570): the player's claim on the path node near it updated
void G_UpdatePlayerNodeClaim(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x244u);
    Push(c, 0x0u);
    Push(c, 0x42000000u);
    Push(c, 0x1u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x002095C0, 0x00269591);
    c.ecx = R32(c.ebx + 0x244u);
    c.esi = c.eax;
    ua = c.esi;
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    if (ua == 0) goto loc_002695D6;
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x48u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    if (!(c.xmm[2].f[0] > F(0x83EFF8u))) goto loc_002695D6;
    c.esi = 0u;
loc_002695D6:
    c.eax = c.ecx + 0x48u;
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    if ((c.ecx & 0xFFFF) != 0) {
        if ((c.ecx & 0xFFFF) != 0xFFFFu) goto loc_002695EC;
    }
    c.ecx = 0u;
    goto loc_00269619;
loc_002695EC:
    c.edi = R32(0x95F4F4u);
    c.edx = 0u;
    SetLow16(c.edx, (c.ecx & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.edx = (c.edx & 0xFFFF);
    c.edx = R32(c.edi + c.edx * 4 + 0x8u);
    if (c.edx == 0) {
        c.ecx = 0u;
        goto loc_00269619;
    }
    c.edi = R32(c.edx + 0x10u);
    c.ecx = c.ecx & 0x1FFu;
    c.ecx = c.ecx << 7u;
    c.ecx = c.ecx + c.edi;
loc_00269619:
    if (c.esi == c.ecx) goto loc_002696F4;
    CallAt(c, 0x00014480, 0x00269626);
    if ((c.eax & 0xFF) == 0) goto loc_0026968E;
    c.eax = R32(c.ebx + 0x23Cu);
    c.eax = R32(c.eax + 0x5F4u);
    if (c.eax == 0) goto loc_0026966D;
    c.ecx = R32(c.eax + 0x240u);
    if (c.ecx == 0) goto loc_0026966D;
    c.eax = R32(c.eax + 0x244u);
    c.eax = c.eax + 0x48u;
    CallAt(c, 0x00014480, 0x00269652);
    if ((c.eax & 0xFF) != 0) goto loc_0026966D;
    c.eax = R32(c.ebx + 0x244u);
    c.eax = c.eax + 0x48u;
    CallAt(c, 0x002BA010, 0x00269664);
    c.edx = c.eax;
    CallAt(c, 0x002BA1C0, 0x0026966B);
    goto loc_00269682;
loc_0026966D:
    c.eax = R32(c.ebx + 0x244u);
    c.eax = c.eax + 0x48u;
    CallAt(c, 0x002BA010, 0x0026967B);
    c.edx = c.eax;
    CallAt(c, 0x002BA2A0, 0x00269682);
loc_00269682:
    c.ecx = R32(c.ebx + 0x244u);
    W16(c.ecx + 0x48u, uint16_t(0x0u));
loc_0026968E:
    if (c.esi == 0) goto loc_002696F4;
    c.eax = R32(c.esi + 0x4u);
    if (c.eax != 0) {
        c.eax = R32(c.eax);
        LoadSS(c, 1, R32(c.eax + 0x140u));
        LoadSS(c, 0, R32(c.esi + 0x44u));
        LoadSS(c, 2, R32(c.eax + 0x144u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
        LoadSS(c, 1, R32(c.esi + 0x48u));
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        LoadSS(c, 0, R32(0x83EFF8u));
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002696F4;
    }
    c.eax = R32(c.ebx + 0x244u);
    CallAt(c, 0x002CABF0, 0x002696E7);
    c.edx = R32(c.ebx + 0x244u);
    SetLow16(c.eax, uint32_t(R16(c.esi)));
    W16(c.edx + 0x48u, uint16_t((c.eax & 0xFFFF)));
loc_002696F4:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Vehicle_FreePhysics (0026A230): the vehicle's physics freed (in: ESI)
void Vehicle_FreePhysics(X86Context& c) {
    c.eax = R32(c.esi + 0x248u);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x300u);
    c.ebx = 0u;
    if (c.edi != c.ebx) {
        c.eax = R32(c.edi + 0x34u);
        if (c.eax != c.ebx) {
            Push(c, c.eax);
            CallAt(c, 0x000B56E0, 0x0026A251);
            c.esp = c.esp + 0x4u;
            W32(c.edi + 0x34u, c.ebx);
        }
        c.eax = R32(c.edi + 0x30u);
        if (c.eax != c.ebx) {
            Push(c, c.eax);
            CallAt(c, 0x000B5710, 0x0026A264);
            c.esp = c.esp + 0x4u;
            W32(c.edi + 0x30u, c.ebx);
        }
        c.eax = c.edi;
        c.ecx = 0x8FE0D0u;
        CallAt(c, 0x0002B300, 0x0026A276);
        c.ecx = R32(c.esi + 0x248u);
        W32(c.ecx + 0x300u, c.ebx);
    }
    W32(c.esi + 0x350u, c.ebx);
    c.eax = 0u;
    c.ebx = c.esi;
    CallAt(c, 0x00266650, 0x0026A291);
    c.edx = R32(c.esi + 0x248u);
    c.ecx = R32(c.edx + 0x204u);
    c.ebx = 0u;
    if (c.ecx == c.ebx) goto loc_0026A2D2;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026A2C8;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edi) goto loc_0026A2C8;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_0026A2C8:
    Push(c, c.ebx);
    Push(c, c.edx);
    CallAt(c, 0x002BE420, 0x0026A2CF);
    c.esp = c.esp + 0x8u;
loc_0026A2D2:
    c.eax = R32(c.esi + 0x248u);
    c.ecx = R32(c.eax + 0x208u);
    if (c.ecx == c.ebx) goto loc_0026A311;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026A307;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edi) goto loc_0026A307;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_0026A307:
    Push(c, c.ebx);
    Push(c, c.edx);
    CallAt(c, 0x002BE420, 0x0026A30E);
    c.esp = c.esp + 0x8u;
loc_0026A311:
    c.ecx = R32(c.esi + 0x248u);
    c.xmm[0] = X86Xmm{};
    c.ecx = c.ecx + 0x38u;
    W32(c.esi + 0x32Cu, c.ebx);
    W32(c.esi + 0x340u, c.ebx);
    W32(c.esi + 0x344u, c.ebx);
    W32(c.esi + 0x338u, c.ebx);
    W32(c.esi + 0x33Cu, c.ebx);
    W32(c.esi + 0x34Cu, c.ebx);
    W32(c.esi + 0x348u, 0x2u);
    W32(c.esi + 0x328u, c.ebx);
    W32(c.esi + 0x29Cu, c.ebx);
    W32(c.esi + 0x2FCu, c.xmm[0].u[0]);
    W8(c.esi + 0x297u, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x10u, c.ebx);
    W32(c.esi + 0x14u, c.ebx);
    W32(c.esi + 0x38u, c.ebx);
    CallAt(c, 0x0011D660, 0x0026A373);
    c.ecx = R32(c.esi + 0x248u);
    c.ecx = c.ecx + 0x78u;
    CallAt(c, 0x0011D660, 0x0026A381);
    c.ecx = R32(c.esi + 0x248u);
    c.ecx = c.ecx + 0x3Cu;
    CallAt(c, 0x0011D660, 0x0026A38F);
    c.ecx = R32(c.esi + 0x248u);
    c.ecx = c.ecx + 0x7Cu;
    CallAt(c, 0x0011D660, 0x0026A39D);
    c.ecx = R32(c.esi + 0x248u);
    W32(c.ecx + 0x170u, c.ebx);
    c.edi = Pop(c);
    W32(c.esi + 0x248u, c.ebx);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_RunMover (0026F6D0): a mover's frame: moved along its trajectory and its team pushed (in: EAX)
void G_RunMover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x3D4u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);
    if (ua == ub) goto loc_0026F7FE;
    c.edi = c.esi;
    CallAt(c, 0x00255050, 0x0026F6F1);
    c.eax = R32(c.esi + 0x140u);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.edx);
    W32(c.esi + 0x14u, c.ebx);
    W32(c.esi + 0x18u, c.ebx);
    W32(c.esi + 0x1Cu, c.ebx);
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    W32(c.esi + 0x30u, c.xmm[0].u[0]);
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x140u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x144u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x148u, c.edx);
    c.eax = R32(c.esi + 0x150u);
    W32(c.esi + 0x44u, c.eax);
    c.ecx = R32(c.esi + 0x154u);
    W32(c.esi + 0x48u, c.ecx);
    c.edx = R32(c.esi + 0x158u);
    W32(c.esi + 0x4Cu, c.edx);
    W32(c.esi + 0x38u, c.ebx);
    W32(c.esi + 0x3Cu, c.ebx);
    W32(c.esi + 0x40u, c.ebx);
    W32(c.esi + 0x58u, c.xmm[0].u[0]);
    W32(c.esi + 0x54u, c.xmm[0].u[0]);
    W32(c.esi + 0x50u, c.xmm[0].u[0]);
    c.eax = R32(c.esi + 0x150u);
    W32(c.esi + 0x150u, c.eax);
    c.ecx = R32(c.esi + 0x154u);
    W32(c.esi + 0x154u, c.ecx);
    c.edx = R32(c.esi + 0x158u);
    W32(c.esi + 0x158u, c.edx);
    CallAt(c, 0x002D7FE0, 0x0026F7A7);
    if (R32(c.esi + 0x3D4u) == c.ebx) goto loc_0026F7FE;
    c.eax = 0x1u;
    W32(c.esi + 0x14u, c.eax);
    W32(c.esi + 0x38u, c.eax);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x2Cu, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x30u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x34u, c.edx);
    c.eax = R32(c.esi + 0x150u);
    W32(c.esi + 0x50u, c.eax);
    c.ecx = R32(c.esi + 0x154u);
    W32(c.esi + 0x54u, c.ecx);
    c.edx = R32(c.esi + 0x158u);
    Push(c, c.ebp);
    W32(c.esi + 0x58u, c.edx);
    CallAt(c, 0x0024AC50, 0x0026F7F6);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_0026F7FE:
    if (R32(c.esi + 0x3CCu) != c.ebx) {
        c.eax = c.esi;
        CallAt(c, 0x002E6490, 0x0026F80D);
        goto loc_0026F862;
    }
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) {
        c.ecx = R32(c.esi + 0xD0u);
        ua = c.ecx; ub = c.ebx;
        c.eax = c.esi + 0xD0u;
        if (ua == ub) goto loc_0026F87C;
        c.edx = R32(c.esi + 0x260u);
        if (c.edx != R32(0x97A6E8u)) {
            if (c.ecx == c.ebx) goto loc_0026F87C;
            c.ecx = c.edx;
            if (c.ecx != R32(0x97A6E4u)) goto loc_0026F87C;
        }
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        W32(c.eax, c.ebx);
        c.ebx = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    if (R32(c.esi + 0x14u) == c.ebx) {
        if (R32(c.esi + 0x38u) == c.ebx) goto loc_0026F862;
    }
    Push(c, c.esi);
    CallAt(c, 0x0026E450, 0x0026F85F);
    c.esp = c.esp + 0x4u;
loc_0026F862:
    if ((R32(c.esi + 0x2A4u) & 0x20000000u) != 0) {
        CallAt(c, 0x0024E690, 0x0026F873);
    }
    Push(c, c.ebp);
    CallAt(c, 0x0024AC50, 0x0026F879);
    c.esp = c.esp + 0x4u;
loc_0026F87C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Turret_FireFromFlashTags (00270C10): the turret fires from each of its flash tags (in: EAX)
void Turret_FireFromFlashTags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0xCu);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp - 0x58u;
    ua = c.ecx;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x64u);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) {
        LoadSS(c, 0, R32(0x83EB20u));
    }
    ua = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (ua == 0) goto loc_00270C48;
    c.ecx = R32(c.eax + 0x224u);
    if (c.ecx == 0) goto loc_00270C48;
    W32(c.esp + 0x14u, c.eax);
    goto loc_00270C54;
loc_00270C48:
    c.eax = R32(0x95F534u);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.ecx);
loc_00270C54:
    SetLow8(c.ebx, 0u);
    c.eax = 0u;
    W32(c.esp + 0x18u, c.eax);
    c.esp = c.esp;
loc_00270C60:
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    c.ecx = c.ebp;
    CallAt(c, 0x0025CED0, 0x00270C6C);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_00270DCC;
    c.eax = uint32_t(R8(c.ebp + 0x3u));
    c.ecx = R32(0x95F4D8u);
    c.edx = R32(c.ecx + c.eax * 4);
    c.eax = R32(c.esp + 0x74u);
    ua = c.eax;
    W32(c.esp + 0x64u, c.edx);
    if (ua == 0) goto loc_00270D73;
    c.esi = R32(c.ebp + 0x24Cu);
    LoadSS(c, 2, R32(c.esi + 0x18u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x54u);
    LoadSS(c, 3, R32(c.esp + 0x30u));
    LoadSS(c, 1, R32(c.esi + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);
    LoadSS(c, 0, R32(c.esi + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.esp + 0x2Cu));
    c.ebx = c.esi + 0x10u;
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.esp + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[0] = X86Xmm{};
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.eax = c.esi;
    if (fa >= fb) {
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) | 0x80u));
        goto loc_00270CF8;
    }
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0x7Fu));
loc_00270CF8:
    CallAt(c, 0x001EFCC0, 0x00270CFD);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBE0u);
    fa = c.xmm[0].f[0]; fb = F(c.esi + 0x54u);
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x28u;
    if (fa >= fb) {
        CallAt(c, 0x001FF3A0, 0x00270D1C);
        goto loc_00270D23;
    }
    CallAt(c, 0x001FF730, 0x00270D23);
loc_00270D23:
    LoadSS(c, 0, R32(c.esp + 0x24u));
    LoadSS(c, 1, R32(c.esp + 0x20u));
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x30u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x2Cu);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.esp + 0x1Cu));
    c.xmm[4] = c.xmm[2];
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x28u);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    if (!(c.xmm[3].f[0] > F(0x83EEF0u))) goto loc_00270D73;
    W32(c.esp + 0x28u, c.xmm[2].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
loc_00270D73:
    c.eax = R32(c.esp + 0x64u);
    c.ecx = R32(c.eax + 0x94u);
    ua = c.ecx;
    Push(c, 0x0u);
    if (ua == 0) {
        c.ecx = R32(c.esp + 0x74u);
        c.edx = R32(c.esp + 0x14u);
        c.eax = R32(c.esp + 0x18u);
        Push(c, c.ebp);
        Push(c, c.ecx);
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = c.esp + 0x3Cu;
        CallAt(c, 0x002704C0, 0x00270D9C);
        c.esp = c.esp + 0x14u;
        goto loc_00270DB6;
    }
    Push(c, 0x40A00000u);
    Push(c, 0x0u);
    c.esi = c.esp + 0x34u;
    c.eax = c.ebp;
    CallAt(c, 0x00269A30, 0x00270DB3);
    c.esp = c.esp + 0xCu;
loc_00270DB6:
    c.eax = R32(c.esp + 0x18u);
    c.eax = c.eax + 1u;
    ua = c.eax; ub = 0x2u;
    SetLow8(c.ebx, 0x1u);
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_00270C60;
    goto loc_00270DD0;
loc_00270DCC:
    if ((c.ebx & 0xFF) == 0) goto loc_00270DE1;
loc_00270DD0:
    Push(c, 0x0u);
    Push(c, 0xADu);
    c.eax = c.ebp;
    CallAt(c, 0x002A80B0, 0x00270DDE);
    c.esp = c.esp + 0x8u;
loc_00270DE1:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x58u;
    return Ret(c);
}

// TryDoor (002710E0): whether a door opens for an entity touching it (in: EAX)
void TryDoor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = R32(c.edi + 0x2A4u);
    c.eax = R32(c.edi + 0x38u);
    c.esi = c.esi & 0x100u;
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);
    if (ua != 0) goto loc_002711FD;
    c.eax = R32(c.edi + 0x14u);
    if (c.eax != 0) goto loc_002711FD;
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x297u)));
    if ((c.eax & 0xFF) != 0) goto loc_002711FD;
    c.eax = R32(c.edi + 0x3B4u);
    if (c.eax != 0) goto loc_002711FD;
    c.edx = R32(0x97A818u);
    c.eax = R32(c.ebp + 0x224u);
    Push(c, c.ebx);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edx);
    W32(c.esp + 0x1Cu, c.eax);
    CallAt(c, 0x000265A0, 0x0027114E);
    c.ebx = R32(c.edi + 0x380u);
    if (c.ebx == 0) goto loc_002711AC;
    c.ecx = c.edi + 0x2F8u;
    CallAt(c, 0x00011200, 0x00271163);
    if ((c.eax & 0xFF) != 0) goto loc_002711AC;
    if (c.edi == c.ebx) goto loc_002711AC;
    ua = c.esi;
    c.eax = 0x1u;
    W8(c.ebx + 0x297u, uint8_t((c.eax & 0xFF)));
    if (ua != 0) {
        c.eax = R32(c.edi + 0x380u);
        c.ecx = R32(c.eax + 0x2A4u);
        c.ecx = c.ecx | 0x100u;
        Push(c, c.ebp);
        W32(c.eax + 0x2A4u, c.ecx);
        c.eax = R32(c.edi + 0x380u);
        Push(c, c.ebp);
        Push(c, c.eax);
        goto loc_002711CE;
    }
    Push(c, c.ebp);
    W32(c.esp + 0x14u, c.eax);
    c.eax = R32(c.edi + 0x380u);
    Push(c, c.ebp);
    Push(c, c.eax);
    goto loc_002711CE;
loc_002711AC:
    ua = c.esi;
    c.eax = 0x1u;
    W8(c.edi + 0x297u, uint8_t((c.eax & 0xFF)));
    if (ua != 0) {
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) | 0x100u);
        goto loc_002711CB;
    }
    W32(c.esp + 0x10u, c.eax);
loc_002711CB:
    Push(c, c.ebp);
    Push(c, c.ebp);
    Push(c, c.edi);
loc_002711CE:
    CallAt(c, 0x00270990, 0x002711D3);
    c.eax = R32(c.edi + 0x2A4u);
    c.esp = c.esp + 0xCu;
    ua = ((c.eax >> 8) & 0xFF); ub = 0x8u;
    c.ebx = Pop(c);
    if ((ua & ub) == 0) {
        c.eax = R32(c.esp + 0xCu);
        if (c.eax == 0) goto loc_002711FD;
    }
    Push(c, 0x0u);
    c.edi = c.edi + 0x140u;
    Push(c, c.edi);
    Push(c, 0xCu);
    Push(c, c.ebp);
    c.eax = 0u;
    CallAt(c, 0x00214A90, 0x002711FD);
loc_002711FD:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_RunEntity (002744E0): an entity's frame: think, physics and events by its type (in: EAX, EDI)
void G_RunEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x985408u);
    if (R32(c.esi + 0x2ACu) == c.eax) goto loc_00274655;
    W32(c.esi + 0x2ACu, c.eax);
    c.eax = R32(c.esi + 0x23Cu);
    if (c.eax != 0) goto loc_00274521;
    c.eax = R32(c.esi + 0x2A4u);
    ua = ((c.eax >> 8) & 0xFF); ub = 0x4u;
    c.eax = R32(c.esi + 0x10u);
    if ((ua & ub) != 0) {
        c.eax = c.eax | 0x80u;
        goto loc_0027451E;
    }
    c.eax = c.eax & 0xFFFFFF7Fu;
loc_0027451E:
    W32(c.esi + 0x10u, c.eax);
loc_00274521:
    c.ecx = R32(c.esi + 0x10u);
    ua = (c.ecx & 0xFF); ub = 0x10u;
    c.eax = R32(c.esi + 0xD4u);
    if ((ua & ub) != 0) {
        c.eax = c.eax | 0x200u;
        goto loc_0027453B;
    }
    c.eax = c.eax & 0xFFFFFDFFu;
loc_0027453B:
    W32(c.esi + 0xD4u, c.eax);
    c.eax = R32(c.esi + 0x244u);
    if (c.eax == 0) goto loc_0027455A;
    if (R32(c.eax + 0x4u) != 0x1u) goto loc_0027455A;
    c.ecx = c.ecx | 0x100u;
    W32(c.esi + 0x10u, c.ecx);
loc_0027455A:
    c.eax = R32(c.esi + 0x1A8u);
    if (c.eax == 0) goto loc_002745B2;
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx - c.eax;
    if (int32_t(c.ecx) <= int32_t(0xC8u)) goto loc_002745B2;
    c.eax = R32(c.esi + 0x1A4u);
    if (((c.eax & 0xFF) & 0x1u) != 0) {
        Push(c, c.edi);
        Push(c, c.esi);
        CallAt(c, 0x002BE420, 0x00274585);
        c.esp = c.esp + 0x8u;
        c.esi = Pop(c);
        return Ret(c);
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {
        c.eax = c.eax & 0xFFFFFFFDu;
        W32(c.esi + 0x1A4u, c.eax);
        c.eax = c.esi + 0xD0u;
        W32(c.eax, 0x0u);
        CallAt(c, 0x002AACB0, 0x002745A8);
    }
    W32(c.esi + 0x1A8u, 0x0u);
loc_002745B2:
    c.eax = R32(c.esi + 0x3CCu);
    if (c.eax != 0) {
        c.eax = c.esi;
        CallAt(c, 0x002E6490, 0x002745C3);
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));
    if ((c.eax & 0xFF) == 0x3u) {
        Push(c, c.ebx);
        Push(c, c.edi);
        c.ebx = c.esi;
        CallAt(c, 0x00273EF0, 0x002745D2);
        c.esp = c.esp + 0x4u;
        c.ebx = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    if ((c.eax & 0xFF) == 0x2u) {
        c.eax = R32(c.esi + 0x3CCu);
        ua = c.eax;
        Push(c, c.edi);
        if (ua == 0) goto loc_002745FC;
        CallAt(c, 0x0024AC50, 0x002745EC);
        c.esp = c.esp + 0x4u;
        c.esi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x294u)));
    if ((c.ecx & 0xFF) == 0) goto loc_00274608;
    Push(c, c.edi);
loc_002745FC:
    c.eax = c.esi;
    CallAt(c, 0x0026FB00, 0x00274603);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_00274608:
    if ((c.eax & 0xFF) == 0x4u) goto loc_0027464A;
    if ((c.eax & 0xFF) == 0x7u) goto loc_0027464A;
    if ((c.eax & 0xFF) == 0xBu) {
        if ((R32(c.esi + 0x2A4u) & 0x4000000u) != 0) goto loc_0027464A;
    }
    if ((c.eax & 0xFF) != 0) goto loc_00274635;
    if ((R32(c.esi + 0x2A4u) & 0x20000000u) == 0) goto loc_00274635;
    CallAt(c, 0x0024E690, 0x00274635);
loc_00274635:
    c.eax = R32(c.esi + 0x23Cu);
    if (c.eax != 0) goto loc_00274655;
    Push(c, c.edi);
    CallAt(c, 0x0024AC50, 0x00274645);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_0027464A:
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x0026F6D0, 0x00274652);
    c.esp = c.esp + 0x4u;
loc_00274655:
    c.esi = Pop(c);
    return Ret(c);
}

// MatrixMultiply (002956B0): two 3x3 matrices multiplied (in: EAX, EDX)
void MatrixMultiply(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x10u);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x18u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x1Cu);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x14u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x18u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x18u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x20u, c.xmm[0].u[0]);
    return Ret(c);
}

// FX_SpawnQueuedEffect (002A5810): a queued effect spawned (in: ECX, EDI)
void FX_SpawnQueuedEffect(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(c.edi);
    c.eax = 0u;
    if (int32_t(c.edx) == 0) goto loc_002A5934;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.ebx + 0x1F8u);
    c.ecx = c.edi + 0x4u;
    Push(c, c.ebp);
    c.ecx = c.ecx;
loc_002A5830:
    c.ebp = R32(c.ecx);
    if (R32(c.ebp + 0x4Cu) != c.esi) {
        c.eax = c.eax + 1u;
        c.ecx = c.ecx + 0x4u;
        if (c.eax < c.edx) goto loc_002A5830;
        c.ebp = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c, 0x4);
    }
    c.esi = R32(c.edi + c.eax * 4 + 0x4u);
    if (c.esi == 0) goto loc_002A5931;
    c.ecx = R32(c.ebx + 0x1F0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002A592D;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002A592D;
    c.ebp = R32(c.eax * 8 + 0x97A968u);
    if (c.ebp == 0) goto loc_002A592D;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.ebp + 0x148u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x148u);
    LoadSS(c, 1, R32(c.ebp + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);
    LoadSS(c, 0, R32(c.ebp + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[3].u[0]);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.ebx);
    Push(c, c.edi);
    CallAt(c, 0x0029EEA0, 0x002A58F3);
    c.edx = R32(c.esp + 0xCu);
    Push(c, c.edx);
    c.ebx = c.eax;
    c.eax = R32(c.esp + 0x18u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002A4EC0, 0x002A5906);
    c.ecx = R32(c.esp + 0x14u);
    Push(c, c.esi);
    Push(c, c.ecx);
    Push(c, c.edi);
    c.ebx = c.ebx + c.eax;
    CallAt(c, 0x002A4BC0, 0x002A5914);
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.esi);
    Push(c, c.edx);
    Push(c, c.edi);
    c.ebx = c.ebx + c.eax;
    CallAt(c, 0x002A3820, 0x002A5922);
    c.eax = c.eax + c.ebx;
    if (c.eax != 0) goto loc_002A592D;
    c.eax = c.ebp;
    CallAt(c, 0x0029B7F0, 0x002A592D);
loc_002A592D:
    W32(c.esi + 0x50u, R32(c.esi + 0x50u) & 0xFFFFFFFDu);
loc_002A5931:
    c.ebp = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_002A5934:
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// FXCmd_Alloc (002A5A40): an effect command allocated from its pool (in: ESI)
void FXCmd_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x910u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.ecx; ub = 0x40u;
    W32(c.esi + 0x8D20u, c.edi);
    if (int32_t(ua) < int32_t(ub)) goto loc_002A5AC9;
    c.eax = 0u;
    if (int32_t(c.ecx) <= int32_t(c.edi)) goto loc_002A5AC9;
    c.ecx = c.esi + 0xAD4u;
loc_002A5A65:
    if (R32(c.ecx) != c.edi) {
        c.edx = R32(c.esi + 0x910u);
        c.eax = c.eax + 1u;
        c.ecx = c.ecx + 0x210u;
        if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002A5A65;
        goto loc_002A5AC9;
    }
    c.ecx = R32(c.esi + 0x910u);
    if (int32_t(c.ecx) <= int32_t(0x1u)) goto loc_002A5AB8;
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002A5AB8;
    c.ecx = c.ecx - 1u;
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.ecx) <= int32_t(c.edi)) ? 1u : 0u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x210u));
    c.edx = c.edx - 1u;
    c.ecx = c.ecx & c.edx;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x210u));
    Push(c, c.ebx);
    c.ecx = c.ecx + c.esi * 1 + 0x920u;
    Push(c, c.ecx);
    c.ebx = c.eax + c.esi * 1 + 0x920u;
    CallAt(c, 0x00024520, 0x002A5AB7);
    c.ebx = Pop(c);
loc_002A5AB8:
    c.eax = R32(c.esi + 0x910u);
    if (c.eax == c.edi) goto loc_002A5AC9;
    c.eax = c.eax - 1u;
    W32(c.esi + 0x910u, c.eax);
loc_002A5AC9:
    if (int32_t(R32(c.esi + 0x910u)) >= int32_t(0x40u)) {
        c.eax = c.esi;
        CallAt(c, 0x002A5940, 0x002A5AD9);
    }
    c.edx = R32(c.esi + 0x910u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x210u));
    c.eax = c.edx + c.esi * 1 + 0x920u;
    W32(c.eax + 0x8u, c.edi);
    W32(c.eax + 0x4u, c.edi);
    W32(c.eax, c.edi);
    W32(c.eax + 0x14u, c.edi);
    W32(c.eax + 0x10u, c.edi);
    W32(c.eax + 0xCu, c.edi);
    W32(c.eax + 0x1F0u, c.edi);
    W32(c.eax + 0x1F8u, c.edi);
    c.edx = c.edx | 0xFFFFFFFFu;
    W32(c.eax + 0x204u, c.edx);
    W16(c.eax + 0x20Eu, uint16_t((c.edx & 0xFFFF)));
    W32(c.eax + 0x208u, c.edx);
    W16(c.eax + 0x20Cu, uint16_t((c.edi & 0xFFFF)));
    W32(c.eax + 0x200u, c.edi);
    c.eax = R32(c.esi + 0x910u);
    c.ecx = c.eax;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x210u));
    c.eax = c.eax + 1u;
    W32(c.esi + 0x910u, c.eax);
    c.ecx = c.ecx + c.esi * 1 + 0x920u;
    W32(c.esi + 0x8D20u, c.ecx);
    c.eax = R32(c.ebp + 0x224u);
    W32(c.ecx + 0x1F0u, c.eax);
    c.eax = R32(c.esp + 0x10u);
    if (c.eax != c.edx) goto loc_002A5B75;
    c.eax = R32(c.ebp + 0x220u);
    if (c.eax != c.edx) goto loc_002A5B75;
    c.ecx = R32(0x95F638u);
    c.eax = R32(c.ecx + 0x34u);
loc_002A5B75:
    c.edx = R32(c.esi + 0x8D20u);
    W32(c.edx + 0x1F4u, c.eax);
    c.eax = R32(c.esi + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) & 0xFBu));
    c.eax = c.eax + 0x20Cu;
    c.eax = R32(c.esi + 0x8D20u);
    W32(c.eax + 0x1F8u, c.edi);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// PathNode_ListInCylinder_r (002A9E00): the path nodes of a tree branch in a cylinder listed (in: ECX)
void PathNode_ListInCylinder_r(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    c.eax = R32(c.esi);
    ua = c.eax;
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) < 0) goto loc_002A9E6B;
    LoadSS(c, 1, R32(0x929B30u));
    goto loc_002A9E20;
loc_002A9E20:
    LoadSS(c, 0, R32(c.eax * 4 + 0x929B24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    if (fa >= fb) {
        c.eax = R32(c.esi + 0x8u);
        Push(c, c.eax);
        c.ecx = c.edi;
        CallAt(c, 0x002A9E00, 0x002A9E44);
        LoadSS(c, 1, R32(0x929B30u));
        LoadSS(c, 0, R32(c.esp + 0xCu));
    }
    c.xmm[2] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_002A9F44;
    c.esi = R32(c.esi + 0xCu);
    c.eax = R32(c.esi);
    if (int32_t(c.eax) >= 0) goto loc_002A9E20;
loc_002A9E6B:
    c.eax = R32(c.esi + 0xCu);
    c.edx = 0u;
    ua = c.eax;
    Push(c, c.ebp);
    c.ebp = R32(c.esi + 0x8u);
    if (int32_t(ua) <= 0) goto loc_002A9F43;
    LoadSS(c, 5, R32(0x929B38u));
    LoadSS(c, 6, R32(0x929B2Cu));
    LoadSS(c, 2, R32(0x929B34u));
    LoadSS(c, 3, R32(0x929B28u));
    LoadSS(c, 4, R32(0x929B24u));
    c.edi = R32(0x929B48u);
    Push(c, c.ebx);
    goto loc_002A9EB0;
loc_002A9EB0:
    c.eax = R32(c.ebp + c.edx * 4);
    LoadSS(c, 0, R32(c.eax + 0x44u));
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];
    c.xmm[7] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[7].f[0];
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_002A9F30;
    c.ecx = R32(c.eax + 0x28u);
    c.ebx = 0x1u;
    c.ebx = c.ebx << (c.ecx & 31);
    c.ecx = R32(0x929B3Cu);
    if ((c.ecx & c.ebx) == 0) goto loc_002A9F30;
    c.ebx = R32(0x8DB4A0u);
    if (c.ebx == 0) goto loc_002A9F03;
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) == 0) goto loc_002A9F03;
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002A9F30;
loc_002A9F03:
    LoadSS(c, 0, R32(c.eax + 0x4Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];
    if (c.xmm[7].f[0] > c.xmm[5].f[0]) goto loc_002A9F30;
    if (c.edi == R32(0x929B44u)) goto loc_002A9F3C;
    c.ecx = R32(0x929B40u);
    W32(c.ecx + c.edi * 8, c.eax);
    W32(c.ecx + c.edi * 8 + 0x4u, c.xmm[1].u[0]);
    c.edi = c.edi + 1u;
loc_002A9F30:
    c.eax = R32(c.esi + 0xCu);
    c.edx = c.edx + 1u;
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002A9EB0;
loc_002A9F3C:
    W32(0x929B48u, c.edi);
    c.ebx = Pop(c);
loc_002A9F43:
    c.ebp = Pop(c);
loc_002A9F44:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// BG_SetupAltWeaponIndices (002ACC10): each weapon's alternate weapon index set up
void BG_SetupAltWeaponIndices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F4D4u);
    c.edx = R32(0x95F4D8u);
    c.esp = c.esp - 0x8u;
    c.eax = 0x1u;
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);
    if (int32_t(ua) < int32_t(ub)) goto loc_002ACC42;
    c.esp = c.esp;
loc_002ACC30:
    c.esi = R32(c.edx + c.eax * 4);
    c.eax = c.eax + 1u;
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x718u, 0x0u);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002ACC30;
loc_002ACC42:
    c.eax = 0x1u;
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x4u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002ACDA0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    goto loc_002ACC60;
loc_002ACC60:
    c.esi = R32(c.edx + c.eax * 4);
    c.edi = R32(c.esi + 0x718u);
    ua = c.edi;
    c.eax = c.esi + 0x718u;
    W32(c.esp + 0x14u, c.esi);
    if (ua != 0) goto loc_002ACD8C;
    c.edi = R32(c.esi + 0x714u);
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_002ACD8C;
    if (R32(c.eax) != 0x0u) goto loc_002ACD8C;
    c.ebx = c.eax;
    goto loc_002ACCA0;
loc_002ACCA0:
    c.ebp = 0x1u;
    if (int32_t(c.ecx) < int32_t(c.ebp)) goto loc_002ACD2E;
    c.ecx = c.ecx;
loc_002ACCB0:
    c.eax = R32(0x95F4D8u);
    c.edi = R32(c.eax + c.ebp * 4);
    c.ecx = R32(c.edi + 0x8u);
    c.edx = R32(c.esi + 0x714u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x001F1443, 0x002ACCC8);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        c.ecx = R32(0x95F4D4u);
        c.ebp = c.ebp + 1u;
        if (int32_t(c.ebp) <= int32_t(c.ecx)) goto loc_002ACCB0;
        goto loc_002ACD2E;
    }
    c.eax = R32(c.esi + 0x9Cu);
    W32(c.ebx, c.ebp);
    if (c.eax != R32(c.edi + 0x9Cu)) {
        c.ecx = R32(c.edi + 0x8u);
        c.edx = R32(c.esi + 0x8u);
        Push(c, c.ecx);
        Push(c, c.edx);
        Push(c, 0x835510u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002ACD00);
        c.esp = c.esp + 0x10u;
    }
    c.eax = R32(c.esi + 0xA0u);
    if (c.eax != R32(c.edi + 0xA0u)) {
        c.ecx = R32(c.edi + 0x8u);
        c.edx = R32(c.esi + 0x8u);
        Push(c, c.ecx);
        Push(c, c.edx);
        Push(c, 0x8354C0u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002ACD25);
        c.esp = c.esp + 0x10u;
    }
    c.ecx = R32(0x95F4D4u);
loc_002ACD2E:
    if (R32(c.ebx) == 0x0u) {
        c.eax = R32(c.esi + 0x8u);
        c.edx = R32(c.esi + 0x714u);
        Push(c, c.eax);
        Push(c, c.edx);
        Push(c, 0x835490u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002ACD4A);
        c.esp = c.esp + 0x10u;
    }
    c.edx = R32(0x95F4D8u);
    c.esi = R32(c.edx + c.ebp * 4);
    c.eax = R32(c.esi + 0x718u);
    ua = c.eax;
    c.ebx = c.esi + 0x718u;
    if (ua == 0) goto loc_002ACCA0;
    c.eax = R32(c.esp + 0x14u);
    if (c.esi == c.eax) goto loc_002ACD8C;
    c.esi = R32(c.eax + 0x714u);
    c.eax = R32(c.eax + 0x8u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, 0x835468u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002ACD89);
    c.esp = c.esp + 0x10u;
loc_002ACD8C:
    c.eax = R32(c.esp + 0x10u);
    c.eax = c.eax + 1u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002ACC60;
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_002ACDA0:
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// BG_SetupWeaponItems (002ACDB0): each weapon's item set up (in: ECX, EDX)
void BG_SetupWeaponItems(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.ecx = R32(0x95F4D4u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebx = 0x1u;
    ua = c.ecx; ub = c.ebx;
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = 0x96BD44u;
    if (int32_t(ua) < int32_t(ub)) goto loc_002ACE92;
    c.ecx = c.ecx;
loc_002ACDD0:
    c.ecx = R32(0x95F4D8u);
    c.ecx = R32(c.ecx + c.ebx * 4);
    c.edi = R32(c.ecx + 0x578u);
    c.esi = 0u;
    ua = c.edi;
    W32(c.eax + 0x4u, c.edi);
    if (ua == 0) goto loc_002ACE16;
    SetLow8(c.edx, uint32_t(R8(c.edi)));
    if ((c.edx & 0xFF) == 0) goto loc_002ACE16;
    c.edi = c.edi;
loc_002ACDF0:
    if (int8_t((c.edx & 0xFF)) < int8_t(0x41u)) goto loc_002ACDFD;
    if (int8_t((c.edx & 0xFF)) > int8_t(0x5Au)) goto loc_002ACDFD;
    SetLow8(c.edx, (c.edx & 0xFF) + 0x20u);
loc_002ACDFD:
    c.ebp = c.esi;
    c.ebp = c.ebp >> 27u;
    c.esi = c.esi << 5u;
    c.ebp = c.ebp | c.esi;
    c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));
    c.ebp = c.ebp ^ c.edx;
    SetLow8(c.edx, uint32_t(R8(c.edi + 0x1u)));
    c.edi = c.edi + 1u;
    ua = (c.edx & 0xFF);
    c.esi = c.ebp;
    if (ua != 0) goto loc_002ACDF0;
loc_002ACE16:
    W32(c.eax, c.esi);
    c.edx = R32(c.ecx + 0x580u);
    if (c.edx != 0) {
        if (uint32_t(R8(c.edx)) != 0x0u) goto loc_002ACE2D;
    }
    c.edx = R32(c.ecx + 0x57Cu);
loc_002ACE2D:
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, 0x0u);
    c.edx = R32(c.ecx + 0x584u);
    W32(c.eax + 0x14u, c.edx);
    c.edx = R32(c.ecx + 0x58Cu);
    W32(c.eax + 0x18u, c.edx);
    c.edx = R32(c.ecx + 0xCu);
    W32(c.eax + 0x1Cu, c.edx);
    c.edx = R32(c.ecx + 0x590u);
    W32(c.eax + 0x28u, c.ebx);
    W32(c.eax + 0x20u, c.edx);
    W32(c.eax + 0x24u, 0x1u);
    c.edx = R32(c.ecx + 0x598u);
    W32(c.eax + 0x2Cu, c.edx);
    c.ecx = R32(c.ecx + 0x5A0u);
    W32(c.eax + 0x30u, c.ecx);
    c.ecx = R32(0x95F4D4u);
    c.ebx = c.ebx + 1u;
    c.eax = c.eax + 0x34u;
    if (int32_t(c.ebx) <= int32_t(c.ecx)) goto loc_002ACDD0;
    if (int32_t(c.ebx) >= int32_t(0x88u)) goto loc_002ACF44;
loc_002ACE92:
    c.esi = c.eax + 0x28u;
    c.eax = 0x88u;
    c.eax = c.eax - c.ebx;
    W32(c.esp + 0x10u, c.eax);
loc_002ACEA0:
    if (R32(c.esi - 0x4u) != 0x2u) goto loc_002ACF32;
    c.eax = R32(0x95F4D4u);
    c.ebx = 0x1u;
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002ACF0C;
    goto loc_002ACEC0;
loc_002ACEC0:
    c.edx = R32(0x95F4D8u);
    c.edi = R32(c.edx + c.ebx * 4);
    c.ecx = R32(c.edi + 0x8u);
    c.eax = c.ecx;
    c.ebp = c.eax + 0x1u;
loc_002ACED1:
    SetLow8(c.edx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002ACED1;
    c.edx = R32(c.esi - 0xCu);
    c.eax = c.eax - c.ebp;
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000441C0, 0x002ACEE5);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) {
        c.eax = R32(0x95F4D4u);
        c.ebx = c.ebx + 1u;
        if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_002ACEC0;
        goto loc_002ACF0C;
    }
    W32(c.esi, c.ebx);
    c.eax = R32(c.edi + 0x598u);
    W32(c.esi + 0x4u, c.eax);
    c.ecx = R32(c.edi + 0x5A0u);
    W32(c.esi + 0x8u, c.ecx);
loc_002ACF0C:
    if (R32(c.esi) != 0xFFFFFFFFu) goto loc_002ACF32;
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + 0x4u);
    W32(c.esi, 0x1u);
    c.ecx = R32(c.eax + 0x598u);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.eax + 0x5A0u);
    W32(c.esi + 0x8u, c.edx);
loc_002ACF32:
    c.eax = R32(c.esp + 0x10u);
    c.esi = c.esi + 0x34u;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);
    if (ua != 0) goto loc_002ACEA0;
loc_002ACF44:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// BG_SetupWeaponTransitionRates (002ACF50): each weapon's transition rates set up
void BG_SetupWeaponTransitionRates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(0x83EB20u));
    LoadSS(c, 1, R32(0x83EC20u));
    LoadSS(c, 2, R32(0x83EC1Cu));
    Push(c, c.ebx);
    c.ebx = R32(0x95F4D8u);
    Push(c, c.ebp);
    c.ebp = R32(0x95F4D4u);
    ua = c.ebp; ub = 0x4u;
    Push(c, c.edi);
    c.edi = 0x1u;
    if (int32_t(ua) < int32_t(ub)) goto loc_002AD0E3;
    Push(c, c.esi);
    c.esi = c.ebp;
    c.esi = c.esi >> 2u;
    c.edx = c.ebx + 0xCu;
    c.edi = c.esi * 4 + 0x1u;
loc_002ACF95:
    c.eax = R32(c.edx - 0x8u);
    c.ecx = R32(c.eax + 0x678u);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x868u, c.xmm[4].u[0]);
        goto loc_002ACFBF;
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);
loc_002ACFBF:
    c.ecx = R32(c.eax + 0x67Cu);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);
        goto loc_002ACFE6;
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);
loc_002ACFE6:
    c.eax = R32(c.edx - 0x4u);
    c.ecx = R32(c.eax + 0x678u);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x868u, c.xmm[4].u[0]);
        goto loc_002AD010;
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);
loc_002AD010:
    c.ecx = R32(c.eax + 0x67Cu);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);
        goto loc_002AD037;
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);
loc_002AD037:
    c.eax = R32(c.edx);
    c.ecx = R32(c.eax + 0x678u);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x868u, c.xmm[4].u[0]);
        goto loc_002AD060;
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);
loc_002AD060:
    c.ecx = R32(c.eax + 0x67Cu);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);
        goto loc_002AD087;
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);
loc_002AD087:
    c.eax = R32(c.edx + 0x4u);
    c.ecx = R32(c.eax + 0x678u);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x868u, c.xmm[4].u[0]);
        goto loc_002AD0B1;
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);
loc_002AD0B1:
    c.ecx = R32(c.eax + 0x67Cu);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);
        goto loc_002AD0D8;
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);
loc_002AD0D8:
    c.edx = c.edx + 0x10u;
    c.esi = c.esi - 1u;
    if (c.esi != 0) goto loc_002ACF95;
    c.esi = Pop(c);
loc_002AD0E3:
    if (int32_t(c.edi) > int32_t(c.ebp)) goto loc_002AD146;
    goto loc_002AD0F0;
loc_002AD0F0:
    c.eax = R32(c.ebx + c.edi * 4);
    c.ecx = R32(c.eax + 0x678u);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x868u, c.xmm[4].u[0]);
        goto loc_002AD11A;
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);
loc_002AD11A:
    c.ecx = R32(c.eax + 0x67Cu);
    if (int32_t(c.ecx) > 0) {
        c.xmm[3].f[0] = float(int32_t(c.ecx));
        c.xmm[4] = c.xmm[0];
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);
        goto loc_002AD141;
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);
loc_002AD141:
    c.edi = c.edi + 1u;
    if (int32_t(c.edi) <= int32_t(c.ebp)) goto loc_002AD0F0;
loc_002AD146:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// PathNode_Next (002B0670): the next path node of a type after one (in: ECX, EAX)
void PathNode_Next(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = uint32_t(R16(c.eax));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.eax & 0x1FFu;
    c.ecx = c.ecx - 1u;
    c.edi = (c.ecx & 0xFFFF);
    c.ecx = R32(c.ebx + c.edi * 4 + 0x8u);
    c.esi = R32(c.ecx + 0x4u);
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002B06C4;
    c.ebx = R32(c.ecx + 0x10u);
    c.edx = c.eax;
    c.edx = c.edx << 7u;
    c.edx = c.edx + c.ebx * 1 + 0x28u;
loc_002B06A6:
    c.ecx = R32(c.edx);
    c.ebp = 0x1u;
    c.ebp = c.ebp << (c.ecx & 31);
    if ((R32(c.esp + 0x1Cu) & c.ebp) != 0) goto loc_002B0732;
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B06A6;
    c.ebx = R32(c.esp + 0x18u);
loc_002B06C4:
    c.eax = R32(c.ebx + 0x194u);
    c.edx = R32(c.eax + 0xCu);
    c.edi = c.edi + 1u;
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B0728;
    c.ebx = c.ebx + c.edi * 4 + 0x8u;
    c.ebx = c.ebx;
loc_002B06E0:
    c.ecx = R32(c.ebx);
    if (c.ecx == 0) goto loc_002B0720;
    c.eax = R32(c.ecx + 0x4u);
    if (c.eax == 0) goto loc_002B0720;
    c.eax = 0u;
    if (int32_t(c.esi) <= 0) goto loc_002B0720;
    c.edx = R32(c.ecx + 0x10u);
    c.edx = c.edx + 0x28u;
    c.esp = c.esp;
loc_002B0700:
    c.ecx = R32(c.edx);
    c.ebp = 0x1u;
    c.ebp = c.ebp << (c.ecx & 31);
    c.ecx = R32(c.esp + 0x1Cu);
    if ((c.ecx & c.ebp) != 0) goto loc_002B073F;
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B0700;
    c.edx = R32(c.esp + 0x10u);
loc_002B0720:
    c.edi = c.edi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002B06E0;
loc_002B0728:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
loc_002B0732:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax << 7u;
    c.ebp = Pop(c);
    c.eax = c.eax + c.ebx;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
loc_002B073F:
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

// BG_SetupClipIndices (002B5920): each weapon's clip index set up (in: ECX)
void BG_SetupClipIndices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.ecx = R32(0x95F4D4u);
    c.eax = 0x1u;
    ua = c.ecx; ub = c.eax;
    W32(c.esp, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B5A66;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ebp = 0x4u;
loc_002B5940:
    c.eax = R32(0x95F4D8u);
    c.ebx = R32(c.eax + c.ebp * 1);
    c.esi = R32(c.ebx + 0x59Cu);
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5969;
loc_002B5953:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));
    Push(c, c.ecx);
    CallAt(c, 0x001EED48, 0x002B595C);
    c.esp = c.esp + 0x4u;
    W8(c.esi, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));
    c.esi = c.esi + 1u;
    if ((c.eax & 0xFF) != 0) goto loc_002B5953;
loc_002B5969:
    c.eax = R32(0x929B14u);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002B5A15;
    goto loc_002B5980;
loc_002B5980:
    c.eax = R32(c.edi * 4 + 0x928368u);
    ua = c.eax;
    c.ecx = R32(c.ebx + 0x59Cu);
    if (ua == 0) goto loc_002B59A8;
    if (c.ecx == 0) goto loc_002B59A8;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B59A1);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B59B4;
loc_002B59A8:
    c.eax = R32(0x929B14u);
    c.edi = c.edi + 1u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002B5980;
    goto loc_002B5A15;
loc_002B59B4:
    c.eax = R32(c.ebx + 0x5A8u);
    W32(c.ebx + 0x5A0u, c.edi);
    c.edx = R32(c.edi * 4 + 0x935338u);
    if (c.edx == c.eax) goto loc_002B5A15;
    if (c.edi == 0) goto loc_002B5A15;
    ua = c.ebp; ub = 0x4u;
    c.esi = 0x1u;
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5A15;
    c.esp = c.esp;
loc_002B59E0:
    c.eax = R32(0x95F4D8u);
    c.ecx = R32(c.eax + c.esi * 4);
    c.eax = R32(c.edi * 4 + 0x928368u);
    ua = c.eax;
    c.ecx = R32(c.ecx + 0x59Cu);
    if (ua == 0) goto loc_002B5A0C;
    if (c.ecx == 0) goto loc_002B5A0C;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5A09);
    c.esp = c.esp + 0xCu;
loc_002B5A0C:
    c.eax = R32(c.esp + 0x10u);
    c.esi = c.esi + 1u;
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002B59E0;
loc_002B5A15:
    if (c.edi == R32(0x929B14u)) {
        c.edx = R32(c.ebx + 0x59Cu);
        W32(c.edi * 4 + 0x928368u, c.edx);
        c.eax = R32(c.ebx + 0x5A8u);
        W32(c.edi * 4 + 0x935338u, c.eax);
        c.eax = R32(0x929B14u);
        c.eax = c.eax + 1u;
        W32(c.ebx + 0x5A0u, c.edi);
        W32(0x929B14u, c.eax);
    }
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(0x95F4D4u);
    c.eax = c.eax + 1u;
    c.ebp = c.ebp + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5940;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_002B5A66:
    c.ecx = Pop(c);
    return Ret(c);
}

// BG_SetupSharedAmmoCaps (002B5A70): the shared ammo caps set up (in: EBX)
void BG_SetupSharedAmmoCaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    c.ecx = R32(0x95F4D4u);
    c.eax = 0x1u;
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x4u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B5C38;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    W32(c.esp + 0xCu, 0x4u);
    Push(c, c.edi);
    goto loc_002B5AA0;
loc_002B5AA0:
    c.eax = R32(0x95F4D8u);
    c.ecx = R32(c.esp + 0x10u);
    c.edi = R32(c.ecx + c.eax * 1);
    c.esi = R32(c.edi + 0x5ACu);
    W32(c.edi + 0x5B0u, 0xFFFFFFFFu);
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5C12;
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5AE6;
    c.ebx = c.ebx;
loc_002B5AD0:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));
    Push(c, c.edx);
    CallAt(c, 0x001EED48, 0x002B5AD9);
    c.esp = c.esp + 0x4u;
    W8(c.esi, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));
    c.esi = c.esi + 1u;
    if ((c.eax & 0xFF) != 0) goto loc_002B5AD0;
loc_002B5AE6:
    c.eax = R32(0x929C1Cu);
    c.ebp = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002B5BDF;
    goto loc_002B5B00;
loc_002B5B00:
    c.eax = R32(c.ebp * 4 + 0x929990u);
    ua = c.eax;
    c.ecx = R32(c.edi + 0x5ACu);
    if (ua == 0) goto loc_002B5B28;
    if (c.ecx == 0) goto loc_002B5B28;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5B21);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B5B37;
loc_002B5B28:
    c.eax = R32(0x929C1Cu);
    c.ebp = c.ebp + 1u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002B5B00;
    goto loc_002B5BDF;
loc_002B5B37:
    c.ecx = R32(c.edi + 0x5B4u);
    W32(c.edi + 0x5B0u, c.ebp);
    c.eax = R32(c.ebp * 4 + 0x934A68u);
    if (c.eax == c.ecx) goto loc_002B5BDF;
    if (c.ebp == 0) goto loc_002B5BDF;
    ua = R32(c.esp + 0x10u); ub = 0x4u;
    c.ebx = 0x1u;
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5BDF;
    goto loc_002B5B70;
loc_002B5B70:
    c.ecx = R32(0x95F4D8u);
    c.eax = R32(c.ebp * 4 + 0x929990u);
    ua = c.eax;
    c.esi = R32(c.ecx + c.ebx * 4);
    c.ecx = R32(c.esi + 0x5ACu);
    if (ua == 0) goto loc_002B5BD6;
    if (c.ecx == 0) goto loc_002B5BD6;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5B9A);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) goto loc_002B5BD6;
    c.eax = R32(c.esi + 0x5B4u);
    if (c.eax != R32(c.ebp * 4 + 0x934A68u)) goto loc_002B5BD6;
    c.edx = R32(c.esi + 0x8u);
    c.ecx = R32(c.edi + 0x8u);
    Push(c, c.eax);
    c.eax = R32(c.edi + 0x5B4u);
    Push(c, c.edx);
    c.edx = R32(c.edi + 0x5ACu);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, 0x835560u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002B5BD3);
    c.esp = c.esp + 0x1Cu;
loc_002B5BD6:
    c.eax = R32(c.esp + 0x14u);
    c.ebx = c.ebx + 1u;
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002B5B70;
loc_002B5BDF:
    if (c.ebp != R32(0x929C1Cu)) goto loc_002B5C12;
    c.eax = R32(c.edi + 0x5ACu);
    W32(c.ebp * 4 + 0x929990u, c.eax);
    c.eax = R32(0x929C1Cu);
    c.ecx = R32(c.edi + 0x5B4u);
    c.eax = c.eax + 1u;
    W32(c.ebp * 4 + 0x934A68u, c.ecx);
    W32(c.edi + 0x5B0u, c.ebp);
    W32(0x929C1Cu, c.eax);
loc_002B5C12:
    c.eax = R32(c.esp + 0x14u);
    c.edx = R32(c.esp + 0x10u);
    c.ecx = R32(0x95F4D4u);
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5AA0;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_002B5C38:
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// BG_SetupAmmoIndices (002B5C40): each weapon's ammo index set up
void BG_SetupAmmoIndices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    c.ecx = R32(0x95F4D4u);
    c.eax = 0x1u;
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x4u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B5DE8;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    W32(c.esp + 0xCu, 0x4u);
    Push(c, c.edi);
    goto loc_002B5C70;
loc_002B5C70:
    c.eax = R32(0x95F4D8u);
    c.ecx = R32(c.esp + 0x10u);
    c.edi = R32(c.ecx + c.eax * 1);
    c.esi = R32(c.edi + 0x594u);
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5C9D;
loc_002B5C87:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));
    Push(c, c.edx);
    CallAt(c, 0x001EED48, 0x002B5C90);
    c.esp = c.esp + 0x4u;
    W8(c.esi, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));
    c.esi = c.esi + 1u;
    if ((c.eax & 0xFF) != 0) goto loc_002B5C87;
loc_002B5C9D:
    c.eax = R32(0x92F5ECu);
    c.ebp = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002B5D8F;
    c.esp = c.esp;
loc_002B5CB0:
    c.eax = R32(c.ebp * 4 + 0x935128u);
    ua = c.eax;
    c.ecx = R32(c.edi + 0x594u);
    if (ua == 0) goto loc_002B5CD8;
    if (c.ecx == 0) goto loc_002B5CD8;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5CD1);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002B5CE7;
loc_002B5CD8:
    c.eax = R32(0x92F5ECu);
    c.ebp = c.ebp + 1u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002B5CB0;
    goto loc_002B5D8F;
loc_002B5CE7:
    c.ecx = R32(c.edi + 0x5A4u);
    W32(c.edi + 0x598u, c.ebp);
    c.eax = R32(c.ebp * 4 + 0x929818u);
    if (c.eax == c.ecx) goto loc_002B5D8F;
    if (c.ebp == 0) goto loc_002B5D8F;
    ua = R32(c.esp + 0x10u); ub = 0x4u;
    c.ebx = 0x1u;
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5D8F;
    goto loc_002B5D20;
loc_002B5D20:
    c.ecx = R32(0x95F4D8u);
    c.eax = R32(c.ebp * 4 + 0x935128u);
    ua = c.eax;
    c.esi = R32(c.ecx + c.ebx * 4);
    c.ecx = R32(c.esi + 0x594u);
    if (ua == 0) goto loc_002B5D86;
    if (c.ecx == 0) goto loc_002B5D86;
    Push(c, 0x1869Fu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x002B5D4A);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) goto loc_002B5D86;
    c.eax = R32(c.esi + 0x5A4u);
    if (c.eax != R32(c.ebp * 4 + 0x929818u)) goto loc_002B5D86;
    c.edx = R32(c.esi + 0x8u);
    c.ecx = R32(c.edi + 0x8u);
    Push(c, c.eax);
    c.eax = R32(c.edi + 0x5A4u);
    Push(c, c.edx);
    c.edx = R32(c.edi + 0x594u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, 0x8355C8u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x002B5D83);
    c.esp = c.esp + 0x1Cu;
loc_002B5D86:
    c.eax = R32(c.esp + 0x14u);
    c.ebx = c.ebx + 1u;
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002B5D20;
loc_002B5D8F:
    if (c.ebp == R32(0x92F5ECu)) {
        c.eax = R32(c.edi + 0x594u);
        W32(c.ebp * 4 + 0x935128u, c.eax);
        c.eax = R32(0x92F5ECu);
        c.ecx = R32(c.edi + 0x5A4u);
        c.eax = c.eax + 1u;
        W32(c.ebp * 4 + 0x929818u, c.ecx);
        W32(c.edi + 0x598u, c.ebp);
        W32(0x92F5ECu, c.eax);
    }
    c.eax = R32(c.esp + 0x14u);
    c.edx = R32(c.esp + 0x10u);
    c.ecx = R32(0x95F4D4u);
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5C70;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_002B5DE8:
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// PathNodeTree_ScanUnclaimedInDepthRange (002B9190): the unclaimed path nodes of the tree in a depth range (in: EAX)
void PathNodeTree_ScanUnclaimedInDepthRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;
    c.ecx = R32(c.esp + 0x14u);
    c.ecx = R32(c.ecx + 0x194u);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x8u, c.esi);
    c.ebp = 0x7FFFFFFFu;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x14u, c.edx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B927E;
    c.ecx = R32(c.ecx + 0x14u);
    c.eax = c.ecx + c.eax * 2;
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.eax);
    Push(c, c.edi);
    c.esp = c.esp;
loc_002B91D0:
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    c.esi = R32(c.esp + 0x24u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_002B9254;
    c.edi = R32(c.ecx + 0x10u);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edi;
    c.ebx = c.eax;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x5Cu)));
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ecx + 0x5Cu))) goto loc_002B9270;
    c.eax = R32(0x98540Cu);
    if (int32_t(c.eax) > int32_t(R32(c.ebx + 0x8u))) goto loc_002B9254;
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    c.esi = R32(c.esp + 0x28u);
    if (int32_t(c.edi) < int32_t(c.esi)) {
        c.esi = c.esi - c.edi;
        goto loc_002B9233;
    }
    c.eax = R32(c.esp + 0x2Cu);
    if (int32_t(c.edi) > int32_t(c.eax)) {
        c.esi = c.edi;
        c.esi = c.esi - c.eax;
        goto loc_002B9233;
    }
    c.esi = 0u;
loc_002B9233:
    if (int32_t(c.esi) > int32_t(c.ebp)) goto loc_002B9254;
    Push(c, c.ebx);
    CallAt(c, 0x002B12A0, 0x002B923D);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        ua = R32(c.esp + 0x2Cu); ub = c.edi;
        c.ebp = c.esi;
        W32(c.esp + 0x10u, c.ebx);
        if (int32_t(ua) < int32_t(ub)) goto loc_002B9270;
    }
    c.edx = R32(c.esp + 0x1Cu);
loc_002B9254:
    c.ecx = R32(c.esp + 0x14u);
    c.eax = R32(c.esp + 0x18u);
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0x2u;
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B91D0;
loc_002B9270:
    c.eax = R32(c.esp + 0x10u);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x10);
loc_002B927E:
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x10);
}

// PathNodeTree_ScanAvailableInDepthRange (002B9290): the available path nodes of the tree in a depth range (in: EAX)
void PathNodeTree_ScanAvailableInDepthRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;
    c.ecx = R32(c.esp + 0x14u);
    c.ecx = R32(c.ecx + 0x194u);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x8u, c.esi);
    c.ebp = 0x7FFFFFFFu;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x14u, c.edx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B9374;
    c.ecx = R32(c.ecx + 0x14u);
    c.eax = c.ecx + c.eax * 2;
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.eax);
    Push(c, c.edi);
    c.esp = c.esp;
loc_002B92D0:
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    c.esi = R32(c.esp + 0x24u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_002B934A;
    c.edi = R32(c.ecx + 0x10u);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edi;
    c.ebx = c.eax;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x5Cu)));
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ecx + 0x5Cu))) goto loc_002B9366;
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    c.esi = R32(c.esp + 0x28u);
    if (int32_t(c.edi) < int32_t(c.esi)) {
        c.esi = c.esi - c.edi;
        goto loc_002B9325;
    }
    c.eax = R32(c.esp + 0x2Cu);
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_002B934A;
    c.esi = c.edi;
    c.esi = c.esi - c.eax;
loc_002B9325:
    if (int32_t(c.esi) > int32_t(c.ebp)) goto loc_002B934A;
    c.edx = R32(c.esp + 0x34u);
    Push(c, c.edx);
    CallAt(c, 0x002B1240, 0x002B9333);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        ua = R32(c.esp + 0x2Cu); ub = c.edi;
        c.ebp = c.esi;
        W32(c.esp + 0x10u, c.ebx);
        if (int32_t(ua) < int32_t(ub)) goto loc_002B9366;
    }
    c.edx = R32(c.esp + 0x1Cu);
loc_002B934A:
    c.ecx = R32(c.esp + 0x14u);
    c.eax = R32(c.esp + 0x18u);
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0x2u;
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B92D0;
loc_002B9366:
    c.eax = R32(c.esp + 0x10u);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x14);
loc_002B9374:
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x14);
}

// PathNodeTree_FindAvailableAncestor (002B9380): the nearest available ancestor of a path node in the tree (in: EAX,
// EDX, EDI)
void PathNodeTree_FindAvailableAncestor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.ebx = c.eax;
    ua = c.ebx;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua == 0) goto loc_002B945E;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002B93F7;
    c.ecx = R32(0x95F4F4u);
    c.edi = c.edi;
loc_002B93A0:
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x60u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B945E;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B945E;
    SetLow16(c.ebx, (c.eax & 0xFFFF));
    if ((c.ebx & 0xFFFF) != 0) {
        if ((c.ebx & 0xFFFF) != 0xFFFFu) goto loc_002B93CA;
    }
    c.ebx = 0u;
    goto loc_002B93EF;
loc_002B93CA:
    c.eax = 0u;
    SetLow16(c.eax, (c.ebx & 0xFFFF));
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.eax = c.eax - 1u;
    c.eax = (c.eax & 0xFFFF);
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);
    if (c.eax == 0) {
        c.ebx = 0u;
        goto loc_002B93EF;
    }
    c.ebx = c.ebx & 0x1FFu;
    c.ebx = c.ebx << 7u;
    c.ebx = c.ebx + R32(c.eax + 0x10u);
loc_002B93EF:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.eax) > int32_t(c.edx)) goto loc_002B93A0;
loc_002B93F7:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002B945E;
loc_002B9400:
    Push(c, c.ebp);
    CallAt(c, 0x002B1240, 0x002B9406);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) goto loc_002B9465;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x60u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B945E;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B945E;
    SetLow16(c.ebx, (c.eax & 0xFFFF));
    if ((c.ebx & 0xFFFF) != 0) {
        if ((c.ebx & 0xFFFF) != 0xFFFFu) goto loc_002B942F;
    }
    c.ebx = 0u;
    goto loc_002B9456;
loc_002B942F:
    c.edx = 0u;
    SetLow16(c.edx, (c.ebx & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.eax = (c.edx & 0xFFFF);
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);
    if (c.eax == 0) {
        c.ebx = 0u;
        goto loc_002B9456;
    }
    c.ecx = R32(c.eax + 0x10u);
    c.ebx = c.ebx & 0x1FFu;
    c.ebx = c.ebx << 7u;
    c.ebx = c.ebx + c.ecx;
loc_002B9456:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_002B9400;
loc_002B945E:
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_002B9465:
    c.ebp = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// PathNodeTree_PickAvailableDescendant_r (002B9530): an available descendant of a path node in the tree (in: ECX)
void PathNodeTree_PickAvailableDescendant_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x34u);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edx = R32(c.edi + 0x194u);
    c.eax = R32(c.edx + 0x14u);
    c.eax = uint32_t(R16(c.eax + c.esi * 2));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ebp = 0u;
    W32(c.esp + 0x18u, c.edi);
    W32(c.esp + 0x24u, c.eax);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == c.ebp) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x20u;
        return Ret(c, 0x10);
    }
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x10u);
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.ebx * 1 + 0x5Cu)));
    c.eax = c.eax + c.ebx;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x5Eu)))));
    c.ebx = R32(c.esp + 0x38u);
    c.eax = c.eax + 1u;
    ua = c.ebx; ub = c.eax;
    W16(c.esp + 0x24u, uint16_t((c.ecx & 0xFFFF)));
    W32(c.esp + 0x14u, c.ebx);
    if (int32_t(ua) >= int32_t(ub)) {
        W32(c.esp + 0x14u, c.eax);
    }
    c.edx = R32(c.edx + 0x8u);
    c.esi = c.esi + 1u;
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x18u, c.ebp);
    W32(c.esp + 0x3Cu, c.ebp);
    W32(c.esp + 0x2Cu, c.edx);
    W32(c.esp + 0x10u, c.esi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B96AB;
    c.esp = c.esp;
loc_002B95C0:
    c.edx = R32(c.edi + 0x194u);
    c.eax = R32(c.edx + 0x14u);
    c.eax = uint32_t(R16(c.eax + c.esi * 2));
    W16(c.esp + 0x20u, uint16_t((c.eax & 0xFFFF)));
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.eax = c.eax - 1u;
    c.ecx = (c.eax & 0xFFFF);
    c.eax = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.eax == 0) goto loc_002B969A;
    c.ebp = R32(c.esp + 0x20u);
    c.ecx = R32(c.eax + 0x10u);
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x24u)));
    c.ebp = c.ebp & 0x1FFu;
    c.ebp = c.ebp << 7u;
    c.ebp = c.ebp + c.ecx;
    if (uint32_t(R16(c.ebp + 0x5Cu)) != (c.edx & 0xFFFF)) goto loc_002B96AB;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x5Eu)))));
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x14u))) goto loc_002B96AB;
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x28u)));
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.ebp + 0x60u))) goto loc_002B969A;
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_002B9656;
    c.edx = R32(c.esp + 0x40u);
    c.eax = R32(c.esp + 0x34u);
    Push(c, c.edx);
    Push(c, c.esi);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.ecx = c.edi;
    CallAt(c, 0x002B9530, 0x002B9637);
    if (c.eax == 0) goto loc_002B9656;
    c.ebx = c.esp + 0x18u;
    c.edi = c.esp + 0x3Cu;
    c.esi = c.eax;
    CallAt(c, 0x002A9D70, 0x002B964A);
    c.edi = R32(c.esp + 0x1Cu);
    c.esi = R32(c.esp + 0x10u);
    c.ebx = R32(c.esp + 0x38u);
loc_002B9656:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x5Eu)))));
    if (c.eax != c.ebx) {
        c.ecx = R32(c.esp + 0x3Cu);
        if (c.ecx != 0) goto loc_002B969A;
        if (int32_t(c.eax) < int32_t(R32(c.esp + 0x34u))) goto loc_002B969A;
    }
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ebx = c.ebp;
    CallAt(c, 0x002B1240, 0x002B9678);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        c.ebx = c.esp + 0x18u;
        c.edi = c.esp + 0x3Cu;
        c.esi = c.ebp;
        CallAt(c, 0x002A9D70, 0x002B968E);
        c.edi = R32(c.esp + 0x1Cu);
        c.esi = R32(c.esp + 0x10u);
    }
    c.ebx = R32(c.esp + 0x38u);
loc_002B969A:
    c.eax = R32(c.esp + 0x2Cu);
    c.esi = c.esi + 1u;
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.esi);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B95C0;
loc_002B96AB:
    c.eax = R32(c.esp + 0x3Cu);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c, 0x10);
}

// Path_ResetLinkList2048 (002B9870): the list of 2048 disconnected links reset (in: ECX)
void Path_ResetLinkList2048(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x194u);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_002B99DF;
    Push(c, c.ebx);
    c.eax = 0u;
    Push(c, c.esi);
loc_002B9885:
    ua = c.eax; ub = c.edi;
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0x2u, uint16_t((c.edi & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8, uint16_t((c.edi & 0xFFFF)));
    c.edx = c.eax - 0x1u;
    if (ua == ub) {
        c.edx = 0x7FFu;
    }
    ua = c.eax; ub = 0x7FFu;
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x4u, uint16_t((c.edx & 0xFFFF)));
    if (ua != ub) {
        c.edx = c.eax + 0x1u;
        goto loc_002B98C8;
    }
    c.edx = 0u;
loc_002B98C8:
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x6u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0xAu, uint16_t((c.edi & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0x8u, uint16_t((c.edi & 0xFFFF)));
    c.edx = c.eax + 0x1u;
    ua = c.edx; ub = c.edi;
    c.esi = c.eax;
    if (ua == ub) {
        c.esi = 0x7FFu;
    }
    ua = c.edx; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0xCu, uint16_t((c.esi & 0xFFFF)));
    if (ua != ub) {
        c.esi = c.eax + 0x2u;
        goto loc_002B991D;
    }
    c.esi = 0u;
loc_002B991D:
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0xEu, uint16_t((c.esi & 0xFFFF)));
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x12u, uint16_t((c.edi & 0xFFFF)));
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    c.esi = c.eax + 0x2u;
    ua = c.esi; ub = c.edi;
    W16(c.ebx + c.esi * 8, uint16_t((c.edi & 0xFFFF)));
    if (ua == ub) {
        c.edx = 0x7FFu;
    }
    ua = c.esi; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0x14u, uint16_t((c.edx & 0xFFFF)));
    if (ua != ub) {
        c.edx = c.eax + 0x3u;
        goto loc_002B996F;
    }
    c.edx = 0u;
loc_002B996F:
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0x16u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0x1Au, uint16_t((c.edi & 0xFFFF)));
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    c.edx = c.eax + 0x3u;
    ua = c.edx; ub = c.edi;
    W16(c.ebx + c.edx * 8, uint16_t((c.edi & 0xFFFF)));
    if (ua == ub) {
        c.esi = 0x7FFu;
    }
    ua = c.edx; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0x1Cu, uint16_t((c.esi & 0xFFFF)));
    if (ua != ub) {
        c.edx = c.eax + 0x4u;
        goto loc_002B99C1;
    }
    c.edx = 0u;
loc_002B99C1:
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x1Eu, uint16_t((c.edx & 0xFFFF)));
    c.eax = c.eax + 0x4u;
    if (int32_t(c.eax) < int32_t(0x800u)) goto loc_002B9885;
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_002B99DF:
    c.edi = Pop(c);
    return Ret(c);
}

// BG_PlayerStateToEntityStateExtraPolate (002BCDF0): the player state copied into an entity state, extrapolated (in:
// EAX, ECX)
void BG_PlayerStateToEntityStateExtraPolate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    W32(c.eax + 0x14u, 0x3u);
    c.edx = R32(c.ecx);
    W32(c.eax + 0x20u, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x24u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x28u, c.edx);
    c.edx = R32(c.ecx + 0x10u);
    W32(c.eax + 0x2Cu, c.edx);
    c.edx = R32(c.ecx + 0x14u);
    W32(c.eax + 0x30u, c.edx);
    c.edx = R32(c.ecx + 0x18u);
    W32(c.eax + 0x34u, c.edx);
    c.edx = R32(c.esp + 0x10u);
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x1Cu, 0x32u);
    W32(c.eax + 0x38u, 0x1u);
    c.edx = R32(c.ecx + 0x9Cu);
    W32(c.eax + 0x44u, c.edx);
    c.edx = R32(c.ecx + 0xA0u);
    W32(c.eax + 0x48u, c.edx);
    c.edx = R32(c.ecx + 0xA4u);
    W32(c.eax + 0x4Cu, c.edx);
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x78u)));
    W32(c.eax + 0x94u, c.xmm[0].u[0]);
    c.edx = R32(c.ecx + 0xC0u);
    W32(c.eax + 0x10u, c.edx);
    c.esi = R32(c.ecx + 0xFCu);
    c.edx = R32(c.ecx + 0xC4u);
    c.edi = c.esi;
    ua = c.edi; ub = c.edx;
    c.edi = c.edi - c.edx;
    if (int32_t(ua - ub) < 0) {
        c.edi = c.edx;
        c.edi = c.edi - c.esi;
        if (int32_t(c.edi) > int32_t(0x4u)) {
            c.edx = c.edx + 0xFFFFFFFCu;
            W32(c.ecx + 0xFCu, c.edx);
        }
        c.edx = R32(c.ecx + 0xFCu);
        c.edx = c.edx & 0x3u;
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.edx * 4 + 0xD8u)));
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));
        W32(c.ecx + 0xFCu, R32(c.ecx + 0xFCu) + 1u);
        goto loc_002BCEA6;
    }
    W8(c.eax + 0x4u, uint8_t(0x0u));
loc_002BCEA6:
    c.edx = R32(c.ecx + 0xC4u);
    c.esi = R32(c.ecx + 0xE8u);
    c.esi = c.esi - c.edx;
    if (int32_t(c.esi) > 0) {
        W32(c.ecx + 0xE8u, c.edx);
    }
    c.ebx = R32(c.ecx + 0xE8u);
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x10u, c.ebx);
    if (ua == ub) goto loc_002BCF68;
    Push(c, c.ebp);
    c.ebp = R32(0x8D2188u);
    goto loc_002BCEE0;
loc_002BCEE0:
    c.edi = c.ebx;
    c.edi = c.edi & 0x3u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.edi * 4 + 0xC8u)));
    c.esi = 0u;
    if (int32_t(R32(c.ebp)) <= int32_t(c.esi)) goto loc_002BCF11;
    c.ebx = (c.edx & 0xFF);
    c.edx = R32(c.ebp);
    c.esp = c.esp;
loc_002BCF00:
    if (c.edx != c.ebx) {
        c.edx = R32(c.ebp + c.esi * 4 + 0x4u);
        c.esi = c.esi + 1u;
        if (int32_t(c.edx) > 0) goto loc_002BCF00;
    }
    c.ebx = R32(c.esp + 0x14u);
loc_002BCF11:
    if (int32_t(R32(c.ebp + c.esi * 4)) < int32_t(0x0u)) {
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.edi * 4 + 0xC8u)));
        c.esi = R32(c.eax + 0xB0u);
        c.esi = c.esi & 0x3u;
        W8(c.esi + c.eax * 1 + 0xB4u, uint8_t((c.edx & 0xFF)));
        c.edx = R32(c.eax + 0xB0u);
        W32(c.esp + 0x14u, c.ecx);
        SetLow8(c.ecx, uint32_t(R8(c.ecx + c.edi * 4 + 0xD8u)));
        c.edx = c.edx & 0x3u;
        W8(c.edx + c.eax * 1 + 0xB8u, uint8_t((c.ecx & 0xFF)));
        W32(c.eax + 0xB0u, R32(c.eax + 0xB0u) + 1u);
        c.ecx = R32(c.esp + 0x14u);
    }
    c.edx = R32(c.ecx + 0xC4u);
    c.ebx = c.ebx + 1u;
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x14u, c.ebx);
    if (ua != ub) goto loc_002BCEE0;
    c.ebp = Pop(c);
loc_002BCF68:
    c.edx = R32(c.ecx + 0xC4u);
    W32(c.ecx + 0xE8u, c.edx);
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x80u)));
    c.edi = Pop(c);
    W8(c.eax + 0x3u, uint8_t((c.edx & 0xFF)));
    c.ecx = R32(c.ecx + 0x60u);
    c.esi = Pop(c);
    W32(c.eax + 0xCu, c.ecx);
    W8(c.eax, uint8_t(0x1u));
    c.ebx = Pop(c);
    return Ret(c);
}

// G_FriendlyChainNode (002C0480): the friendly chain node of a trigger (in: ECX)
void G_FriendlyChainNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9550F4u);
    ua = c.eax;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua == 0) goto loc_002C05D6;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.ebx = c.ebx + 0x4Au;
    c.eax = c.ebx;
    CallAt(c, 0x00014480, 0x002C049F);
    if ((c.eax & 0xFF) != 0) {
        Push(c, c.ebp);
        c.eax = c.ebx;
        CallAt(c, 0x002B9F90, 0x002C04AB);
        c.eax = c.eax + 0x30u;
        Push(c, c.eax);
        CallAt(c, 0x0011D820, 0x002C04B4);
        c.esp = c.esp + 0x8u;
        if ((c.eax & 0xFF) != 0) goto loc_002C05D5;
    }
    c.edx = R32(c.esp + 0xCu);
    c.eax = R32(c.edx + 0x194u);
    c.ecx = R32(c.eax + 0x8u);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.ecx;
    Push(c, c.edi);
    if (ua == 0) goto loc_002C0522;
loc_002C04D4:
    c.eax = R32(c.eax + 0x14u);
    SetLow16(c.eax, uint32_t(R16(c.eax + c.esi * 2)));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) {
        c.edx = R32(c.ecx + 0x10u);
        c.eax = c.eax & 0x1FFu;
        c.eax = c.eax << 7u;
        c.eax = c.eax + c.edx;
        c.edi = c.eax;
        c.edx = c.edi + 0x30u;
        Push(c, c.ebp);
        Push(c, c.edx);
        CallAt(c, 0x0011D820, 0x002C0509);
        c.esp = c.esp + 0x8u;
        if ((c.eax & 0xFF) != 0) goto loc_002C0574;
        c.edx = R32(c.esp + 0x14u);
    }
    c.eax = R32(c.edx + 0x194u);
    c.ecx = R32(c.eax + 0x8u);
    c.esi = c.esi + 1u;
    if (c.esi != c.ecx) goto loc_002C04D4;
loc_002C0522:
    c.ecx = R32(c.edx + 0x194u);
    c.eax = R32(c.ecx + 0xCu);
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);
    if (int32_t(ua) <= 0) goto loc_002C05B7;
    c.ebx = c.edx + 0x8u;
    c.edi = c.edi;
loc_002C0540:
    c.eax = R32(c.ebx);
    if (c.eax == 0) goto loc_002C059E;
    c.eax = R32(c.eax + 0x4u);
    if (int32_t(c.eax) <= 0) goto loc_002C059E;
    c.esi = 0u;
    c.edi = c.eax;
loc_002C0551:
    c.edx = R32(c.ebx);
    c.eax = R32(c.edx + 0x10u);
    c.ecx = c.eax + c.esi * 1 + 0x30u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    CallAt(c, 0x0011D820, 0x002C0561);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_002C0591;
    c.eax = R32(c.ebp);
    if (c.eax == 0) goto loc_002C0581;
    c.eax = c.eax + 0x6u;
    goto loc_002C0583;
loc_002C0574:
    SetLow16(c.eax, uint32_t(R16(c.edi)));
    c.edi = Pop(c);
    c.esi = Pop(c);
    W16(c.ebx, uint16_t((c.eax & 0xFFFF)));
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
loc_002C0581:
    c.eax = 0u;
loc_002C0583:
    Push(c, c.eax);
    Push(c, 0x833980u);
    CallAt(c, 0x00248AF0, 0x002C058E);
    c.esp = c.esp + 0x8u;
loc_002C0591:
    c.esi = c.esi + 0x80u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_002C0551;
    c.edx = R32(c.esp + 0x14u);
loc_002C059E:
    c.eax = R32(c.esp + 0x18u);
    c.ecx = R32(c.edx + 0x194u);
    c.esi = R32(c.ecx + 0xCu);
    c.eax = c.eax + 1u;
    c.ebx = c.ebx + 0x4u;
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002C0540;
loc_002C05B7:
    c.eax = R32(c.ebp);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_002C05C5;
    }
    c.eax = 0u;
loc_002C05C5:
    Push(c, c.eax);
    Push(c, 0x833954u);
    CallAt(c, 0x00248AF0, 0x002C05D0);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002C05D5:
    c.ebx = Pop(c);
loc_002C05D6:
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// Path_RelocateNodeBlock (002C09E0): a block of path nodes moved and its pointers fixed
void Path_RelocateNodeBlock(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.eax + c.ebx * 4 + 0x8u);
    if (R32(c.esi) != 0x2u) {
        c.esi = Pop(c);
        SetLow8(c.eax, 0u);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.ebp);
    c.edx = 0u;
    ua = c.eax;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_002C0A33;
    c.edi = 0u;
    goto loc_002C0A10;
loc_002C0A10:
    c.ecx = R32(c.esi + 0x10u);
    c.ebp = R32(c.esi + 0x14u);
    c.eax = c.edi + c.ecx * 1 + 0x64u;
    c.ecx = R32(c.eax);
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.ebp + c.ecx * 4;
    W32(c.eax, c.ecx);
    c.eax = R32(c.esi + 0x4u);
    c.edx = c.edx + 1u;
    c.edi = c.edi + 0x80u;
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002C0A10;
loc_002C0A33:
    c.ecx = R32(c.esi + 0x4u);
    c.edx = 0u;
    c.eax = 0u;
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_002C0A5B;
    c.edi = c.edi;
loc_002C0A40:
    c.ecx = R32(c.esi + 0x1Cu);
    c.edi = R32(c.ecx + c.eax * 4);
    c.ebp = R32(c.esi + 0x10u);
    c.ecx = c.ecx + c.eax * 4;
    c.edi = c.edi << 7u;
    c.edi = c.edi + c.ebp;
    W32(c.ecx, c.edi);
    c.ecx = R32(c.esi + 0x4u);
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002C0A40;
loc_002C0A5B:
    if (R32(c.esi + 0x4u) != c.edx) {
        c.edi = R32(c.esi + 0x18u);
        c.ebx = R32(c.esi + 0x1Cu);
        c.ebp = c.esi + 0x18u;
        c.edx = c.edi + 0x10u;
        W32(c.ebp, c.edx);
        if (int32_t(R32(c.edi)) >= int32_t(0x0u)) {
            c.ecx = R32(c.esp + 0x14u);
            Push(c, c.ebp);
            Push(c, c.ebx);
            CallAt(c, 0x002A9DB0, 0x002C0A7F);
            c.ecx = R32(c.esp + 0x14u);
            Push(c, c.ebp);
            Push(c, c.ebx);
            W32(c.edi + 0x8u, c.eax);
            CallAt(c, 0x002A9DB0, 0x002C0A8D);
            c.ebx = R32(c.esp + 0x18u);
            W32(c.edi + 0xCu, c.eax);
            W32(c.ebp, c.edi);
            goto loc_002C0AB1;
        }
        c.eax = R32(c.edi + 0x8u);
        c.ecx = c.ebx + c.eax * 4;
        c.ebx = R32(c.esp + 0x18u);
        W32(c.edi + 0x8u, c.ecx);
        W32(c.ebp, c.edi);
        goto loc_002C0AB1;
    }
    W32(c.esi + 0x18u, c.edx);
    W32(c.esi + 0x1Cu, c.edx);
loc_002C0AB1:
    c.eax = R32(c.esi + 0x4u);
    c.ebp = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002C0B43;
    c.ebx = 0u;
loc_002C0AC0:
    c.edi = R32(c.esi + 0x10u);
    c.edi = c.edi + c.ebx;
    c.eax = R32(c.edi + 0x30u);
    ua = c.eax;
    c.ecx = c.edi + 0x30u;
    if (ua == 0) goto loc_002C0AE0;
    if (c.ecx == 0) goto loc_002C0AE0;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0AE0);
loc_002C0AE0:
    c.eax = R32(c.edi + 0x38u);
    ua = c.eax;
    c.ecx = c.edi + 0x38u;
    if (ua == 0) goto loc_002C0AFB;
    if (c.ecx == 0) goto loc_002C0AFB;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0AFB);
loc_002C0AFB:
    c.eax = R32(c.edi + 0x34u);
    ua = c.eax;
    c.ecx = c.edi + 0x34u;
    if (ua == 0) goto loc_002C0B16;
    if (c.ecx == 0) goto loc_002C0B16;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0B16);
loc_002C0B16:
    c.eax = R32(c.edi + 0x3Cu);
    ua = c.eax;
    c.ecx = c.edi + 0x3Cu;
    if (ua == 0) goto loc_002C0B31;
    if (c.ecx == 0) goto loc_002C0B31;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0B31);
loc_002C0B31:
    c.eax = R32(c.esi + 0x4u);
    c.ebp = c.ebp + 1u;
    c.ebx = c.ebx + 0x80u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002C0AC0;
    c.ebx = R32(c.esp + 0x18u);
loc_002C0B43:
    SetLow8(c.eax, uint32_t(R8(0x986015u)));
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x14u);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    if (ua != 0) {
        c.ecx = c.ebx;
        c.eax = c.esi;
        CallAt(c, 0x002B0E80, 0x002C0B5B);
        c.ecx = c.ebx;
        c.eax = c.esi;
        CallAt(c, 0x002C0950, 0x002C0B64);
    }
    Push(c, c.ebx);
    c.eax = c.esi;
    CallAt(c, 0x002B0DD0, 0x002C0B6C);
    c.esi = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// SV_ExecuteClientMessage (002C4FE0): a client's message read and its commands run (in: EBX)
void SV_ExecuteClientMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.eax = c.ebx;
    CallAt(c, 0x002AA5B0, 0x002C4FED);
    W32(c.ebp + 0x28u, c.eax);
    c.eax = c.ebx;
    CallAt(c, 0x002AA5B0, 0x002C4FF7);
    W32(c.ebp + 0x24u, c.eax);
    c.eax = c.ebx;
    CallAt(c, 0x002AA5B0, 0x002C5001);
    W32(c.ebp + 0x1Cu, c.eax);
    c.eax = R32(c.ebp + 0x28u);
    if (c.eax == R32(0x964CD8u)) goto loc_002C50B7;
    if (c.eax != R32(0x964CDCu)) goto loc_002C5121;
    Push(c, c.edi);
loc_002C5020:
    c.esi = R32(c.ebx + 0x10u);
    c.eax = R32(c.ebx + 0x4u);
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1)));
    c.edi = R32(c.ebx + 0xCu);
    c.esi = c.esi + 1u;
    ua = c.esi; ub = c.edi;
    W32(c.ebx + 0x10u, c.esi);
    if (int32_t(ua) > int32_t(ub)) {
        SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);
    }
    c.ecx = (c.ecx & 0xFF);
    if (c.ecx == 0x3u) goto loc_002C5120;
    if (c.ecx != 0x2u) goto loc_002C5120;
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));
    c.esi = c.esi + 1u;
    W32(c.ebx + 0x10u, c.esi);
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1)));
    c.esi = c.esi + 1u;
    W32(c.ebx + 0x10u, c.esi);
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));
    W8(c.esp + 0x12u, uint8_t((c.ecx & 0xFF)));
    c.ecx = c.esi + 0x1u;
    W32(c.ebx + 0x10u, c.ecx);
    W8(c.esp + 0x11u, uint8_t((c.edx & 0xFF)));
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));
    c.eax = c.ecx + 0x1u;
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x13u, uint8_t((c.edx & 0xFF)));
    W32(c.ebx + 0x10u, c.eax);
    if (int32_t(ua) > int32_t(ub)) {
        c.esi = c.esi | 0xFFFFFFFFu;
        W32(c.esp + 0x10u, c.esi);
        goto loc_002C508D;
    }
    c.esi = R32(c.esp + 0x10u);
loc_002C508D:
    c.edi = c.ebx;
    CallAt(c, 0x002AA4F0, 0x002C5094);
    if (int32_t(R32(c.ebp + 0x60u)) >= int32_t(c.esi)) goto loc_002C5020;
    Push(c, c.eax);
    W32(c.ebp + 0x60u, c.esi);
    Push(c, 0x82DDD4u);
    c.edi = c.ebp + 0x64u;
    c.esi = 0x100u;
    CallAt(c, 0x002A9460, 0x002C50AF);
    c.esp = c.esp + 0x8u;
    goto loc_002C5020;
loc_002C50B7:
    c.esi = c.ebp;
    CallAt(c, 0x002A8610, 0x002C50BE);
    c.edi = c.edi;
loc_002C50C0:
    c.eax = R32(c.ebx + 0x10u);
    c.ecx = R32(c.ebx + 0x4u);
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));
    c.edx = R32(c.ebx + 0xCu);
    c.eax = c.eax + 1u;
    ua = c.eax; ub = c.edx;
    W32(c.ebx + 0x10u, c.eax);
    if (int32_t(ua) > int32_t(ub)) {
        SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);
    }
    c.eax = (c.ecx & 0xFF);
    if (c.eax == 0x3u) goto loc_002C50F4;
    if (c.eax != 0x2u) goto loc_002C50F4;
    c.eax = c.ebx;
    c.ecx = c.ebp;
    CallAt(c, 0x002C0040, 0x002C50ED);
    if (c.eax != 0) goto loc_002C50C0;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
loc_002C50F4:
    if (c.eax == 0) {
        Push(c, c.ebp);
        c.eax = 0x1u;
        c.ecx = c.ebx;
        CallAt(c, 0x002B8560, 0x002C5105);
        c.esp = c.esp + 0x4u;
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.eax != 0x1u) goto loc_002C5121;
    Push(c, c.ebp);
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x002B8560, 0x002C511A);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
loc_002C5120:
    c.edi = Pop(c);
loc_002C5121:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// Loc_AddStringEntry (002C5400): a localisation string entry added (in: ECX)
void Loc_AddStringEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x28u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x2Cu);
    if (R32(c.edi + 0x54u) >= 0x10u) {
        c.eax = R32(c.edi + 0x40u);
        goto loc_002C541C;
    }
    c.eax = c.edi + 0x40u;
loc_002C541C:
    Push(c, c.ebx);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002C5429);
    c.esp = c.esp + 0xCu;
    c.ebx = 0u;
    c.ecx = c.eax;
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.ecx + 0x1u;
loc_002C5443:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5443;
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5457);
    c.edi = c.edi + 0x78u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x34u;
    CallAt(c, 0x0001F2E0, 0x002C5467);
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.ebx = Pop(c);
    if (ua >= ub) {
        c.edx = R32(c.esp + 0x10u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002C5479);
        c.esp = c.esp + 0x4u;
    }
    c.edi = R32(c.esp + 0x2Cu);
    c.esi = R32(c.esp + 0x30u);
    if (c.esi == R32(c.edi + 0x7Cu)) goto loc_002C5583;
    c.eax = R32(c.esp + 0x34u);
    c.esi = c.esi + 0x28u;
    if (c.eax != 0) goto loc_002C550B;
    c.eax = R32(c.edi + 0x74u);
    if (c.eax != 0) goto loc_002C550B;
    Push(c, 0x833278u);
    Push(c, c.ebp);
    CallAt(c, 0x001F1443, 0x002C54AA);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        Push(c, 0xFFFFFFFFu);
        Push(c, c.eax);
        c.eax = c.edi + 0x20u;
        Push(c, c.eax);
        c.ecx = c.esi;
        CallAt(c, 0x00014CE0, 0x002C54BF);
        c.eax = R32(c.edi + 0x84u);
        if (c.eax == 0) goto loc_002C5583;
        c.esi = c.esi + 0x1Cu;
        Push(c, c.esi);
        c.edx = 0x833284u;
        CallAt(c, 0x0001EDD0, 0x002C54DB);
        Push(c, c.esi);
        c.ecx = 0x833278u;
        CallAt(c, 0x0001EDF0, 0x002C54E6);
        Push(c, c.esi);
        c.ecx = 0x833280u;
        CallAt(c, 0x0001EDF0, 0x002C54F1);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x1Cu;
        return Ret(c, 0xC);
    }
    Push(c, c.esi);
    c.edx = c.ebp;
    CallAt(c, 0x0001EDD0, 0x002C5502);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
loc_002C550B:
    c.eax = c.ebp;
    c.edx = c.eax + 0x1u;
loc_002C5510:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5510;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.ebp);
    c.ecx = c.esi;
    CallAt(c, 0x00015920, 0x002C5522);
    c.eax = R32(c.edi + 0x84u);
    if (c.eax == 0) goto loc_002C5565;
    c.esi = c.esi + 0x1Cu;
    Push(c, 0x1u);
    Push(c, 0x833284u);
    c.ecx = c.esi;
    CallAt(c, 0x00015920, 0x002C553D);
    c.eax = c.ebp;
    c.edx = c.eax + 0x1u;
loc_002C5542:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5542;
    c.eax = c.eax - c.edx;
    c.ecx = c.ebp;
    c.edx = c.esi;
    CallAt(c, 0x00020890, 0x002C5554);
    c.eax = 0x1u;
    c.ecx = 0x833280u;
    c.edx = c.esi;
    CallAt(c, 0x00020890, 0x002C5565);
loc_002C5565:
    c.eax = c.ebp;
    c.edx = c.eax + 0x1u;
    c.ebx = c.ebx;
loc_002C5570:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5570;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.ebp);
    c.ecx = c.edi + 0x20u;
    CallAt(c, 0x00015920, 0x002C5583);
loc_002C5583:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
}

// Loc_BeginReference (002C5590): a localisation reference started
void Loc_BeginReference(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x58u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x64u);
    ua = R32(c.ebp + 0x54u); ub = 0x10u;
    Push(c, c.esi);
    if (ua >= ub) {
        c.eax = R32(c.ebp + 0x40u);
        goto loc_002C55A8;
    }
    c.eax = c.ebp + 0x40u;
loc_002C55A8:
    c.ecx = R32(c.esp + 0x6Cu);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002C55B8);
    c.esp = c.esp + 0xCu;
    c.ebx = 0u;
    c.ecx = c.eax;
    W32(c.esp + 0x24u, 0xFu);
    W32(c.esp + 0x20u, c.ebx);
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.ecx + 0x1u;
loc_002C55D2:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C55D2;
    Push(c, c.edi);
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C55E7);
    c.edi = c.ebp + 0x78u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x6Cu;
    CallAt(c, 0x0001F2E0, 0x002C55F7);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.edx = R32(c.esp + 0x14u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002C5608);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp + 0x6Cu);
    c.ecx = R32(c.ebp + 0x7Cu);
    c.ebx = 0u;
    if (c.eax != c.ecx) goto loc_002C56D3;
    ua = R32(c.ebp + 0x54u); ub = 0x10u;
    c.esi = 0xFu;
    W32(c.esp + 0x44u, c.esi);
    W32(c.esp + 0x40u, c.ebx);
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));
    W32(c.esp + 0x60u, c.esi);
    W32(c.esp + 0x5Cu, c.ebx);
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));
    W32(c.esp + 0x64u, c.ebx);
    if (ua >= ub) {
        c.eax = R32(c.ebp + 0x40u);
        goto loc_002C564B;
    }
    c.eax = c.ebp + 0x40u;
loc_002C564B:
    c.ecx = R32(c.esp + 0x70u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002C565B);
    c.ecx = c.eax;
    W32(c.esp + 0x34u, c.esi);
    c.esp = c.esp + 0xCu;
    W32(c.esp + 0x24u, c.ebx);
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.ecx + 0x1u;
loc_002C5670:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5670;
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002C5684);
    Push(c, c.edi);
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x0001F1F0, 0x002C568E);
    Push(c, 0xFFFFFFFFu);
    c.esi = c.eax;
    Push(c, c.ebx);
    c.edx = c.esp + 0x34u;
    Push(c, c.edx);
    c.ecx = c.esi;
    CallAt(c, 0x00014CE0, 0x002C569F);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.ebx);
    c.eax = c.esp + 0x50u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x1Cu;
    CallAt(c, 0x00014CE0, 0x002C56AF);
    c.ecx = R32(c.esp + 0x64u);
    W32(c.esi + 0x38u, c.ecx);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.edx = R32(c.esp + 0x14u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002C56C7);
        c.esp = c.esp + 0x4u;
    }
    c.esi = c.esp + 0x2Cu;
    CallAt(c, 0x0001DAF0, 0x002C56D3);
loc_002C56D3:
    c.esi = R32(c.esp + 0x70u);
    c.eax = c.esi;
    c.edx = c.eax + 0x1u;
    c.edi = Pop(c);
    c.ecx = c.ecx;
loc_002C56E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C56E0;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = c.ebp + 0x4u;
    CallAt(c, 0x00015920, 0x002C56F3);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x58u;
    return Ret(c, 0x8);
}

// Loc_FindReferenceEntry (002C5780): a localisation reference's entry found (in: EAX)
void Loc_FindReferenceEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    ua = uint32_t(R8(0x98BCD8u)); ub = 0x1u;
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.edx = R32(0x98BCD8u);
        c.edx = c.edx | 0x1u;
        Push(c, 0x379990u);
        W32(0x98BCD8u, c.edx);
        W32(0x98BCD4u, 0xFu);
        W32(0x98BCD0u, 0x0u);
        W8(0x98BCC0u, uint8_t(0x0u));
        CallAt(c, 0x001EED36, 0x002C57C1);
        c.esp = c.esp + 0x4u;
    }
    Push(c, 0x0u);
    Push(c, 0x82DFEBu);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015920, 0x002C57D5);
loc_002C57D5:
    SetLow8(c.eax, uint32_t(R8(c.esi)));
    if ((c.eax & 0xFF) != 0x20u) {
        if ((c.eax & 0xFF) != 0x9u) goto loc_002C57E2;
    }
    c.esi = c.esi + 1u;
    goto loc_002C57D5;
loc_002C57E2:
    if (uint32_t(R8(c.esi)) == 0x22u) {
        c.esi = c.esi + 1u;
    }
    c.eax = c.esi;
    c.edx = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C57F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C57F0;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015920, 0x002C5805);
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002C5907;
    c.edi = c.edi;
loc_002C5810:
    c.edi = R32(0x98BCD4u);
    ua = c.edi; ub = 0x10u;
    c.eax = R32(0x98BCC0u);
    c.ecx = c.eax;
    if (ua < ub) {
        c.ecx = 0x98BCC0u;
    }
    c.esi = c.ecx + 0x1u;
    c.ebx = c.ebx;
loc_002C5830:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002C5830;
    c.ecx = c.ecx - c.esi;
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;
    if (ua < ub) {
        c.edx = 0x98BCC0u;
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) == 0x20u) goto loc_002C587C;
    ua = c.edi; ub = 0x10u;
    c.ecx = c.eax;
    if (ua < ub) {
        c.ecx = 0x98BCC0u;
    }
    c.esi = c.ecx + 0x1u;
    goto loc_002C5860;
loc_002C5860:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002C5860;
    c.ecx = c.ecx - c.esi;
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;
    if (ua < ub) {
        c.edx = 0x98BCC0u;
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) != 0x9u) goto loc_002C58AC;
loc_002C587C:
    if (c.edi < 0x10u) {
        c.eax = 0x98BCC0u;
    }
    c.edx = c.eax + 0x1u;
    c.esp = c.esp;
loc_002C5890:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C5890;
    c.eax = c.eax - c.edx;
    Push(c, 0x1u);
    c.eax = c.eax - 1u;
    Push(c, c.eax);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015110, 0x002C58A7);
    goto loc_002C5810;
loc_002C58AC:
    ua = c.edi; ub = 0x10u;
    c.ecx = c.eax;
    if (ua < ub) {
        c.ecx = 0x98BCC0u;
    }
    c.esi = c.ecx + 0x1u;
    goto loc_002C58C0;
loc_002C58C0:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002C58C0;
    c.ecx = c.ecx - c.esi;
    ua = c.edi; ub = 0x10u;
    c.edx = c.eax;
    if (ua < ub) {
        c.edx = 0x98BCC0u;
    }
    if (uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)) != 0x22u) goto loc_002C5912;
    if (c.edi < 0x10u) {
        c.eax = 0x98BCC0u;
    }
    c.edx = c.eax + 0x1u;
    c.esp = c.esp;
loc_002C58F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C58F0;
    c.eax = c.eax - c.edx;
    Push(c, 0x1u);
    c.eax = c.eax - 1u;
    Push(c, c.eax);
    c.ecx = 0x98BCBCu;
    CallAt(c, 0x00015110, 0x002C5907);
loc_002C5907:
    c.eax = R32(0x98BCC0u);
    c.edi = R32(0x98BCD4u);
loc_002C5912:
    ua = c.edi; ub = 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    if (ua < ub) {
        c.eax = 0x98BCC0u;
    }
    return Ret(c);
}

// Loc_RegisterFlag (002CA660): a localisation flag registered (in: EAX)
void Loc_RegisterFlag(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x24u);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, c.ebx);
    c.edx = c.esi;
    CallAt(c, 0x002C5700, 0x002CA675);
    c.ebp = c.eax;
    if (c.ebp != 0) goto loc_002CA74A;
    W32(c.esp + 0x24u, c.eax);
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));
    c.eax = c.esi;
    W32(c.esp + 0x28u, 0xFu);
    c.edx = c.eax + 0x1u;
loc_002CA694:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002CA694;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002CA6A8);
    c.edi = c.ebx + 0x88u;
    c.ecx = c.esp + 0x10u;
    c.eax = c.edi;
    CallAt(c, 0x0001F370, 0x002CA6B9);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002CA6CA);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.edi + 0x4u);
    if (c.eax != 0) {
        c.ecx = R32(c.edi + 0x8u);
        c.ecx = c.ecx - c.eax;
        c.eax = 0x92492493u;
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
        c.edx = c.edx + c.ecx;
        c.edx = uint32_t(int32_t(c.edx) >> 4u);
        c.eax = c.edx;
        c.eax = c.eax >> 31u;
        c.eax = c.eax + c.edx;
    }
    c.ecx = c.eax - 0x1u;
    c.ebp = 0x1u;
    c.eax = c.esi;
    c.ebp = c.ebp << (c.ecx & 31);
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, 0x0u);
    W8(c.esp + 0x14u, uint8_t(0x0u));
    c.edx = c.eax + 0x1u;
loc_002CA710:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002CA710;
    c.eax = c.eax - c.edx;
    Push(c, c.eax);
    Push(c, c.esi);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002CA724);
    c.ecx = c.ebx + 0x98u;
    Push(c, c.ecx);
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x0001F460, 0x002CA734);
    W32(c.eax, c.ebp);
    if (R32(c.esp + 0x28u) < 0x10u) goto loc_002CA74A;
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.edx);
    CallAt(c, 0x000428D0, 0x002CA747);
    c.esp = c.esp + 0x4u;
loc_002CA74A:
    if (R32(c.ebx + 0x54u) >= 0x10u) {
        c.eax = R32(c.ebx + 0x40u);
        goto loc_002CA758;
    }
    c.eax = c.ebx + 0x40u;
loc_002CA758:
    c.ecx = R32(c.esp + 0x34u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, 0x82D7D0u);
    CallAt(c, 0x002A93D0, 0x002CA768);
    c.ecx = c.eax;
    c.esp = c.esp + 0xCu;
    W32(c.esp + 0x28u, 0xFu);
    W32(c.esp + 0x24u, 0x0u);
    W8(c.esp + 0x14u, uint8_t(0x0u));
    c.esi = c.ecx + 0x1u;
loc_002CA785:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));
    c.ecx = c.ecx + 1u;
    if ((c.edx & 0xFF) != 0) goto loc_002CA785;
    c.ecx = c.ecx - c.esi;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00015920, 0x002CA799);
    c.edi = c.ebx + 0x78u;
    c.esi = c.esp + 0x10u;
    c.ebx = c.esp + 0x34u;
    CallAt(c, 0x0001F2E0, 0x002CA7A9);
    if (R32(c.esp + 0x28u) >= 0x10u) {
        c.edx = R32(c.esp + 0x14u);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002CA7BA);
        c.esp = c.esp + 0x4u;
    }
    c.ecx = R32(c.esp + 0x30u);
    c.eax = R32(c.esp + 0x34u);
    if (c.eax != R32(c.ecx + 0x7Cu)) {
        W32(c.eax + 0x60u, R32(c.eax + 0x60u) | c.ebp);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0x8);
}

// Checkpoint_Init (002CDCA0): the checkpoint data set up (in: ESI)
void Checkpoint_Init(X86Context& c) {
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.esi + 0x8u;
    c.ebp = 0x6u;
    c.ebx = 0u;
loc_002CDCB0:
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0011D5D0, 0x002CDCB8);
    c.edi = c.edi + 0x4u;
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002CDCB0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));
    W8(c.esi + 0x350u, uint8_t((c.eax & 0xFF)));
    CallAt(c, 0x000215E0, 0x002CDCCD);
    c.ecx = c.eax;
    c.edx = c.esp + 0x10u;
    W32(c.esi + 0x358u, c.eax);
    Push(c, c.edx);
    c.eax = c.esi + 0x360u;
    W32(c.esp + 0x14u, c.ecx);
    Push(c, c.eax);
    c.ecx = 0x9u;
    W32(c.esi + 0x35Cu, c.ebx);
    CallAt(c, 0x00015650, 0x002CDCF5);
    c.eax = 0x1u;
    W32(c.esi + 0x370u, c.eax);
    W32(c.esi + 0x374u, c.eax);
    c.edi = c.esi + 0x394u;
    c.ebp = 0x10u;
loc_002CDD11:
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0011D5D0, 0x002CDD19);
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    W32(c.edi + 0xCu, c.xmm[0].u[0]);
    W32(c.edi + 0x10u, c.xmm[0].u[0]);
    W32(c.edi + 0x14u, c.xmm[0].u[0]);
    W32(c.edi + 0x18u, c.xmm[0].u[0]);
    c.edi = c.edi + 0x1Cu;
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002CDD11;
    Push(c, c.ebx);
    c.ecx = c.esi + 0x558u;
    CallAt(c, 0x0011D5D0, 0x002CDD4C);
    Push(c, c.ebx);
    c.ecx = c.esi + 0x55Cu;
    CallAt(c, 0x0011D5D0, 0x002CDD58);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFu)));
    W32(c.esi + 0x560u, c.ebx);
    W32(c.esi + 0x564u, c.ebx);
    W32(c.esi + 0x568u, c.ebx);
    W8(c.esi + 0x56Cu, uint8_t((c.ecx & 0xFF)));
    CallAt(c, 0x000215E0, 0x002CDD79);
    c.edx = c.eax;
    W32(c.esi + 0x574u, c.eax);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x57Cu;
    Push(c, c.ecx);
    c.ecx = 0x9u;
    W32(c.esi + 0x578u, c.ebx);
    W32(c.esp + 0x18u, c.edx);
    CallAt(c, 0x00015650, 0x002CDDA1);
    c.xmm[0] = X86Xmm{};
    c.eax = 0x1u;
    Push(c, c.eax);
    W32(c.esi + 0x58Cu, c.eax);
    W32(c.esi + 0x590u, c.eax);
    Push(c, 0x82E098u);
    Push(c, 0x8353B8u);
    W8(c.esi + 0x390u, uint8_t((c.ebx & 0xFF)));
    W8(c.esi, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x554u, c.ebx);
    W32(c.esi + 0x34Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x594u, c.ebx);
    CallAt(c, 0x0029C030, 0x002CDDE1);
    W32(c.esi + 0x4u, c.ebx);
    c.edx = 0u;
    c.eax = c.esi + 0x20u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.edx);
    W32(c.eax + 0x14u, c.edx);
    c.esp = c.esp + 0xCu;
    c.ecx = 0u;
    c.edx = c.esi + 0x38u;
    W32(c.edx, c.ecx);
    W32(c.edx + 0x4u, c.ecx);
    W32(c.edx + 0x8u, c.ecx);
    W32(c.edx + 0xCu, c.ecx);
    c.edi = Pop(c);
    W32(c.edx + 0x10u, c.ecx);
    c.ebp = Pop(c);
    W32(c.edx + 0x14u, c.ecx);
    c.eax = c.esi;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_SetPoseFromPhysics (002DDF80): an entity's pose set from its physics body (in: EAX)
void G_SetPoseFromPhysics(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    c.esi = 0u;
    Push(c, c.edi);
    c.edi = c.eax;
    ua = R32(c.edi + 0x23Cu); ub = c.esi;
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x58u, c.xmm[0].u[0]);
    W32(c.edi + 0x54u, c.xmm[0].u[0]);
    W32(c.edi + 0x50u, c.xmm[0].u[0]);
    W32(c.edi + 0x18u, c.esi);
    W32(c.edi + 0x1Cu, c.esi);
    W32(c.edi + 0x3Cu, c.esi);
    W32(c.edi + 0x40u, c.esi);
    if (ua != ub) {
        c.eax = R32(c.edi + 0x150u);
        W32(c.edi + 0x44u, c.eax);
        c.ecx = R32(c.edi + 0x154u);
        W32(c.edi + 0x48u, c.ecx);
        c.edx = R32(c.edi + 0x158u);
        W32(c.edi + 0x4Cu, c.edx);
    }
    LoadSS(c, 0, R32(c.edi + 0x150u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x158u));
    Push(c, c.ebx);
    c.ecx = c.edi + 0x160u;
    c.eax = c.esp + 0xCu;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x002A26A0, 0x002DE013);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.edi + 0x150u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.edi + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.edi + 0x158u, c.xmm[0].u[0]);
    c.ecx = c.edi + 0x140u;
    c.eax = c.edi + 0x190u;
    c.ebx = R32(c.eax);
    c.edx = c.ecx;
    W32(c.edx, c.ebx);
    c.ebx = R32(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.ebx);
    c.ebx = R32(c.eax + 0x8u);
    c.eax = R32(c.eax + 0xCu);
    W32(c.edx + 0x8u, c.ebx);
    W32(c.edx + 0xCu, c.eax);
    c.edx = R32(c.ecx);
    W32(c.edi + 0x20u, c.edx);
    c.eax = R32(c.edi + 0x144u);
    W32(c.edi + 0x24u, c.eax);
    c.edx = R32(c.edi + 0x148u);
    c.eax = R32(c.edi + 0x23Cu);
    ua = c.eax; ub = c.esi;
    W32(c.edi + 0x28u, c.edx);
    c.edx = R32(c.edi + 0x150u);
    c.ebx = Pop(c);
    if (ua != ub) {
        W32(c.edi + 0x50u, c.edx);
        c.edx = R32(c.edi + 0x154u);
        W32(c.edi + 0x54u, c.edx);
        c.edx = R32(c.edi + 0x158u);
        W32(c.edi + 0x58u, c.edx);
        goto loc_002DE0B5;
    }
    W32(c.edi + 0x44u, c.edx);
    c.edx = R32(c.edi + 0x154u);
    W32(c.edi + 0x48u, c.edx);
    c.edx = R32(c.edi + 0x158u);
    W32(c.edi + 0x4Cu, c.edx);
loc_002DE0B5:
    ua = c.eax; ub = c.esi;
    W32(c.edi + 0x14u, c.esi);
    W32(c.edi + 0x38u, c.esi);
    if (ua != ub) {
        c.edx = R32(c.eax);
        W32(c.eax + 0x5B0u, c.edx);
        c.eax = R32(c.edi + 0x23Cu);
        c.edx = R32(c.eax + 0x4u);
        W32(c.eax + 0x5B4u, c.edx);
        c.eax = R32(c.edi + 0x23Cu);
        c.edx = R32(c.eax + 0x8u);
        W32(c.eax + 0x5B8u, c.edx);
        c.eax = R32(c.edi + 0x23Cu);
        c.ecx = R32(c.ecx);
        W32(c.eax, c.ecx);
        c.edx = R32(c.edi + 0x23Cu);
        c.eax = R32(c.edi + 0x144u);
        W32(c.edx + 0x4u, c.eax);
        c.ecx = R32(c.edi + 0x23Cu);
        c.edx = R32(c.edi + 0x148u);
        W32(c.ecx + 0x8u, c.edx);
    }
    CallAt(c, 0x002D7FE0, 0x002DE112);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GeneralLink (002E6490): an entity linked into the world by its bounds (in: EAX)
void G_GeneralLink(X86Context& c) {
    c.esp = c.esp - 0x6Cu;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0x40u;
    Push(c, c.eax);
    c.eax = c.edi;
    CallAt(c, 0x002DF3E0, 0x002E64A2);
    c.eax = R32(c.edi + 0x3CCu);
    c.eax = c.eax + 0x10u;
    Push(c, c.eax);
    c.edx = c.esp + 0x18u;
    c.eax = c.esp + 0x48u;
    CallAt(c, 0x002954A0, 0x002E64B9);
    LoadSS(c, 0, R32(c.esp + 0x3Cu));
    W32(c.edi + 0x140u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x40u));
    W32(c.edi + 0x144u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.edi + 0x148u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x150u));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x158u));
    c.esp = c.esp + 0x8u;
    c.eax = c.esp + 0x4u;
    c.ecx = c.edx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    CallAt(c, 0x002A27F0, 0x002E651B);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.edi + 0x150u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.edi + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.edi + 0x158u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x140u);
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0x20u, c.ecx);
    c.edx = R32(c.edi + 0x144u);
    W32(c.edi + 0x24u, c.edx);
    c.eax = R32(c.edi + 0x148u);
    W32(c.edi + 0x28u, c.eax);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = 0u;
    W32(c.edi + 0x14u, c.eax);
    W32(c.edi + 0x18u, c.eax);
    W32(c.edi + 0x1Cu, c.eax);
    c.ecx = R32(c.edi + 0x140u);
    W32(c.edi + 0x140u, c.ecx);
    c.edx = R32(c.edi + 0x144u);
    W32(c.edi + 0x144u, c.edx);
    c.ecx = R32(c.edi + 0x148u);
    W32(c.edi + 0x148u, c.ecx);
    c.edx = R32(c.edi + 0x150u);
    W32(c.edi + 0x44u, c.edx);
    c.ecx = R32(c.edi + 0x154u);
    W32(c.edi + 0x48u, c.ecx);
    c.edx = R32(c.edi + 0x158u);
    W32(c.edi + 0x50u, c.xmm[0].u[0]);
    W32(c.edi + 0x4Cu, c.edx);
    W32(c.edi + 0x38u, c.eax);
    W32(c.edi + 0x3Cu, c.eax);
    W32(c.edi + 0x40u, c.eax);
    W32(c.edi + 0x58u, c.xmm[0].u[0]);
    W32(c.edi + 0x54u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x150u);
    W32(c.edi + 0x150u, c.eax);
    c.ecx = R32(c.edi + 0x154u);
    W32(c.edi + 0x154u, c.ecx);
    c.edx = R32(c.edi + 0x158u);
    W32(c.edi + 0x158u, c.edx);
    c.eax = R32(c.edi + 0x140u);
    W32(c.edi + 0x2Cu, c.eax);
    c.ecx = R32(c.edi + 0x144u);
    W32(c.edi + 0x30u, c.ecx);
    c.edx = R32(c.edi + 0x148u);
    W32(c.edi + 0x34u, c.edx);
    c.eax = R32(c.edi + 0x150u);
    W32(c.edi + 0x50u, c.eax);
    c.ecx = R32(c.edi + 0x154u);
    W32(c.edi + 0x54u, c.ecx);
    c.edx = R32(c.edi + 0x158u);
    c.eax = 0x1u;
    W32(c.edi + 0x58u, c.edx);
    W32(c.edi + 0x14u, c.eax);
    W32(c.edi + 0x38u, c.eax);
    CallAt(c, 0x002D7FE0, 0x002E663E);
    c.edi = Pop(c);
    c.esp = c.esp + 0x6Cu;
    return Ret(c);
}

// G_EntAttach (002E9230): a model attached to an entity at a tag
void G_EntAttach(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua == 0) goto loc_002E9364;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002E9364;
    Push(c, 0x7u);
    Push(c, 0x832870u);
    Push(c, c.ebx);
    CallAt(c, 0x001F1486, 0x002E925C);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.ebx = c.ebx + 0x7u;
    }
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    c.edi = c.ebp + 0x3DCu;
loc_002E9270:
    c.eax = R32(c.edi);
    if (c.eax == 0) goto loc_002E92AD;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_002E92AD;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002E92AD;
    c.ecx = R32(c.edi - 0x4u);
    if (c.ecx == 0) goto loc_002E92AD;
    c.ecx = R32(c.esp + 0x1Cu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x001F1443, 0x002E9292);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) goto loc_002E92AD;
    c.eax = R32(c.edi - 0x4u);
    c.edx = R32(c.eax + 0x48u);
    Push(c, c.ebx);
    Push(c, c.edx);
    CallAt(c, 0x001F1443, 0x002E92A6);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_002E92BD;
loc_002E92AD:
    c.esi = c.esi + 1u;
    c.edi = c.edi + 0x8u;
    if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002E9270;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002E92BD:
    c.edi = c.ebp + c.esi * 8 + 0x3D8u;
    c.ecx = c.ebp + c.esi * 8 + 0x3DCu;
    W32(c.edi, 0x0u);
    CallAt(c, 0x0011D660, 0x002E92D6);
    if (int32_t(c.esi) >= int32_t(0x6u)) goto loc_002E9324;
    c.ebx = c.esi + 0x1u;
    c.edi = c.edi;
loc_002E92E0:
    c.eax = R32(c.edi + 0x8u);
    c.ecx = c.edi + 0xCu;
    Push(c, c.ecx);
    c.ecx = c.edi + 0x4u;
    W32(c.edi, c.eax);
    CallAt(c, 0x0011D600, 0x002E92F1);
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x299u)));
    c.ecx = c.ebx;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.ecx = c.esi;
    ua = (c.eax & 0xFF); ub = (c.edx & 0xFF);
    SetLow8(c.edx, 0x1u);
    if ((ua & ub) != 0) {
        SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));
        SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));
        goto loc_002E9314;
    }
    SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));
    SetLow8(c.edx, ~(c.edx & 0xFF));
    SetLow8(c.edx, (c.edx & 0xFF) & (c.eax & 0xFF));
loc_002E9314:
    c.esi = c.esi + 1u;
    c.edi = c.edi + 0x8u;
    c.ebx = c.ebx + 1u;
    ua = c.ebx; ub = 0x7u;
    W8(c.ebp + 0x299u, uint8_t((c.edx & 0xFF)));
    if (int32_t(ua) < int32_t(ub)) goto loc_002E92E0;
loc_002E9324:
    c.ecx = c.ebp + c.esi * 8 + 0x3DCu;
    W32(c.ebp + c.esi * 8 + 0x3D8u, 0x0u);
    CallAt(c, 0x0011D660, 0x002E933B);
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0x299u)));
    SetLow8(c.eax, 0x1u);
    c.ecx = c.esi;
    SetLow8(c.eax, (c.eax & 0xFF) << (c.ecx & 31));
    Push(c, c.ebp);
    SetLow8(c.eax, ~(c.eax & 0xFF));
    SetLow8(c.edx, (c.edx & 0xFF) & (c.eax & 0xFF));
    W8(c.ebp + 0x299u, uint8_t((c.edx & 0xFF)));
    CallAt(c, 0x002E8BE0, 0x002E9357);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002E9364:
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00206360) { decomp::Actor_Free(ctx); }
DECOMP_FUNC(002095C0) { decomp::Sentient_CachedNearestNode(ctx); }
DECOMP_FUNC(00209FC0) { decomp::Actor_CanSeePointFromBounds(ctx); }
DECOMP_FUNC(0020E5A0) { decomp::Actor_DropToFloor(ctx); }
DECOMP_FUNC(0020E9A0) { decomp::G_DropActorsToFloorAtInit(ctx); }
DECOMP_FUNC(00210AC0) { decomp::Sentient_UpdateGoalEntity(ctx); }
DECOMP_FUNC(002117C0) { decomp::Actor_CheckGrenadeThrow(ctx); }
DECOMP_FUNC(002133A0) { decomp::Actor_BecomeCorpse(ctx); }
DECOMP_FUNC(002135D0) { decomp::Actor_UpdateSight(ctx); }
DECOMP_FUNC(002185C0) { decomp::Actor_SelectEnemy(ctx); }
DECOMP_FUNC(002196D0) { decomp::Actor_FaceNearestEnemyRoute(ctx); }
DECOMP_FUNC(00219E60) { decomp::Actor_FindPathToNode(ctx); }
DECOMP_FUNC(0021A030) { decomp::Actor_FindPath(ctx); }
DECOMP_FUNC(0021AC70) { decomp::Actor_Grenade_TakeCover(ctx); }
DECOMP_FUNC(0021B220) { decomp::Actor_Exposed_MoveToGoalStart(ctx); }
DECOMP_FUNC(0021B6D0) { decomp::Actor_AnimScripted_Think(ctx); }
DECOMP_FUNC(0021BAE0) { decomp::Actor_UpdateBlockingPairs(ctx); }
DECOMP_FUNC(0021BC00) { decomp::Actor_ChooseIdleOrient(ctx); }
DECOMP_FUNC(0021C700) { decomp::Actor_Exposed_CheckMoveToGoal(ctx); }
DECOMP_FUNC(0021C810) { decomp::Actor_Grenade_ClaimBestCover(ctx); }
DECOMP_FUNC(0021C9D0) { decomp::Actor_FindNearbyCoverNode(ctx); }
DECOMP_FUNC(0021D590) { decomp::Actor_Cover_FindBetterCover(ctx); }
DECOMP_FUNC(0021DFC0) { decomp::Actor_FinishSpawnAll(ctx); }
DECOMP_FUNC(0021EBB0) { decomp::Actor_Pain_Think(ctx); }
DECOMP_FUNC(0021F010) { decomp::Actor_Negotiation_Think(ctx); }
DECOMP_FUNC(00220050) { decomp::Actor_Death_Think(ctx); }
DECOMP_FUNC(00225100) { decomp::RagdollBodyDef_Set(ctx); }
DECOMP_FUNC(0023B800) { decomp::FX_InitEffectPool(ctx); }
DECOMP_FUNC(00247E60) { decomp::VehNode_FillUnsetValue0c(ctx); }
DECOMP_FUNC(00247F70) { decomp::VehNode_FillUnsetValue08(ctx); }
DECOMP_FUNC(00249160) { decomp::G_ParseSpawnVarsField(ctx); }
DECOMP_FUNC(0024B1A0) { decomp::G_SpawnStructField(ctx); }
DECOMP_FUNC(0024B350) { decomp::VehPath_GetNodeAngles(ctx); }
DECOMP_FUNC(0024C3B0) { decomp::InitScriptMover(ctx); }
DECOMP_FUNC(0024CBD0) { decomp::G_FindTeams(ctx); }
DECOMP_FUNC(0024E7A0) { decomp::Add_Ammo(ctx); }
DECOMP_FUNC(00250170) { decomp::G_ApplyDamage(ctx); }
DECOMP_FUNC(002507D0) { decomp::ClientCommand(ctx); }
DECOMP_FUNC(00251F90) { decomp::G_ProcessCheckpointTriggers(ctx); }
DECOMP_FUNC(002530A0) { decomp::G_RegisterCvars(ctx); }
DECOMP_FUNC(002545E0) { decomp::G_UpdateMoverLink(ctx); }
DECOMP_FUNC(00255610) { decomp::Reached_ScriptMover(ctx); }
DECOMP_FUNC(0025A600) { decomp::Vehicle_InitRecord(ctx); }
DECOMP_FUNC(0025AD50) { decomp::SP_func_bobbing(ctx); }
DECOMP_FUNC(0025BB60) { decomp::Vehicle_EnterPlayer(ctx); }
DECOMP_FUNC(0025C6A0) { decomp::turret_controller(ctx); }
DECOMP_FUNC(0025C8D0) { decomp::Vehicle_UpdateTurretBones(ctx); }
DECOMP_FUNC(0025E450) { decomp::fire_grenadeCooked(ctx); }
DECOMP_FUNC(0025F650) { decomp::G_FreeLevelEntities(ctx); }
DECOMP_FUNC(0025FB20) { decomp::LaunchItem(ctx); }
DECOMP_FUNC(0025FD40) { decomp::Weapon_SpawnClusterGrenades(ctx); }
DECOMP_FUNC(00260220) { decomp::G_CallSpawn(ctx); }
DECOMP_FUNC(00261DF0) { decomp::G_FindUnstuckPosition(ctx); }
DECOMP_FUNC(00265900) { decomp::Actor_EnterProne(ctx); }
DECOMP_FUNC(00269570) { decomp::G_UpdatePlayerNodeClaim(ctx); }
DECOMP_FUNC(0026A230) { decomp::Vehicle_FreePhysics(ctx); }
DECOMP_FUNC(0026F6D0) { decomp::G_RunMover(ctx); }
DECOMP_FUNC(00270C10) { decomp::Turret_FireFromFlashTags(ctx); }
DECOMP_FUNC(002710E0) { decomp::TryDoor(ctx); }
DECOMP_FUNC(002744E0) { decomp::G_RunEntity(ctx); }
DECOMP_FUNC(002956B0) { decomp::MatrixMultiply(ctx); }
DECOMP_FUNC(002A5810) { decomp::FX_SpawnQueuedEffect(ctx); }
DECOMP_FUNC(002A5A40) { decomp::FXCmd_Alloc(ctx); }
DECOMP_FUNC(002A9E00) { decomp::PathNode_ListInCylinder_r(ctx); }
DECOMP_FUNC(002ACC10) { decomp::BG_SetupAltWeaponIndices(ctx); }
DECOMP_FUNC(002ACDB0) { decomp::BG_SetupWeaponItems(ctx); }
DECOMP_FUNC(002ACF50) { decomp::BG_SetupWeaponTransitionRates(ctx); }
DECOMP_FUNC(002B0670) { decomp::PathNode_Next(ctx); }
DECOMP_FUNC(002B5920) { decomp::BG_SetupClipIndices(ctx); }
DECOMP_FUNC(002B5A70) { decomp::BG_SetupSharedAmmoCaps(ctx); }
DECOMP_FUNC(002B5C40) { decomp::BG_SetupAmmoIndices(ctx); }
DECOMP_FUNC(002B9190) { decomp::PathNodeTree_ScanUnclaimedInDepthRange(ctx); }
DECOMP_FUNC(002B9290) { decomp::PathNodeTree_ScanAvailableInDepthRange(ctx); }
DECOMP_FUNC(002B9380) { decomp::PathNodeTree_FindAvailableAncestor(ctx); }
DECOMP_FUNC(002B9530) { decomp::PathNodeTree_PickAvailableDescendant_r(ctx); }
DECOMP_FUNC(002B9870) { decomp::Path_ResetLinkList2048(ctx); }
DECOMP_FUNC(002BCDF0) { decomp::BG_PlayerStateToEntityStateExtraPolate(ctx); }
DECOMP_FUNC(002C0480) { decomp::G_FriendlyChainNode(ctx); }
DECOMP_FUNC(002C09E0) { decomp::Path_RelocateNodeBlock(ctx); }
DECOMP_FUNC(002C4FE0) { decomp::SV_ExecuteClientMessage(ctx); }
DECOMP_FUNC(002C5400) { decomp::Loc_AddStringEntry(ctx); }
DECOMP_FUNC(002C5590) { decomp::Loc_BeginReference(ctx); }
DECOMP_FUNC(002C5780) { decomp::Loc_FindReferenceEntry(ctx); }
DECOMP_FUNC(002CA660) { decomp::Loc_RegisterFlag(ctx); }
DECOMP_FUNC(002CDCA0) { decomp::Checkpoint_Init(ctx); }
DECOMP_FUNC(002DDF80) { decomp::G_SetPoseFromPhysics(ctx); }
DECOMP_FUNC(002E6490) { decomp::G_GeneralLink(ctx); }
DECOMP_FUNC(002E9230) { decomp::G_EntAttach(ctx); }
