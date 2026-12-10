// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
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

// R_CheckCvarRange (002374A0): a renderer cvar (esi) checked: warned about and reset to its integer when it must be
// integral (eax) and is not, or to the nearer bound when outside [minimum, maximum] (the float arguments) (in: EAX,
// ESI)
void R_CheckCvarRange(X86Context& c) {
    if (c.eax == 0) goto loc_002374E4;
    c.ecx = R32(c.esi + 0x20u);
    c.eax = uint32_t(sse_cvtt(F(c.esi + 0x1Cu)));
    if (c.eax == c.ecx) goto loc_002374E4;
    x87_push(c, double(F(c.esi + 0x1Cu)));
    c.ecx = R32(c.esi);
    c.esp = c.esp - 0x8u;
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, c.ecx);
    Push(c, 0x83C4A8u);
    Push(c, 0x2u);
    CallAt(c, R32(0x95E630u), 0x002374C9);
    c.edx = R32(c.esi + 0x20u);
    Push(c, c.edx);
    Push(c, 0x8325B8u);
    CallAt(c, 0x002A93D0, 0x002374D7);
    Push(c, c.eax);
    c.eax = R32(c.esi);
    Push(c, c.eax);
    CallAt(c, R32(0x95E658u), 0x002374E1);
    c.esp = c.esp + 0x24u;
loc_002374E4:
    LoadSS(c, 0, R32(c.esp + 0x4u));
    if (c.xmm[0].f[0] > F(c.esi + 0x1Cu)) {
        x87_push(c, double(F(c.esp + 0x4u)));
        c.ecx = R32(c.esi);
        c.esp = c.esp - 0x10u;
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        x87_push(c, double(F(c.esi + 0x1Cu)));
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, c.ecx);
        Push(c, 0x83C47Cu);
        Push(c, 0x2u);
        CallAt(c, R32(0x95E630u), 0x00237511);
        x87_push(c, double(F(c.esp + 0x20u)));
        c.esp = c.esp + 0x14u;
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, 0x8325B4u);
        CallAt(c, 0x002A93D0, 0x00237525);
        c.edx = R32(c.esi);
        c.esp = c.esp + 0xCu;
        W32(c.esp + 0x8u, c.eax);
        W32(c.esp + 0x4u, c.edx);
        return Jump(c, R32(0x95E658u));
    }
    LoadSS(c, 0, R32(c.esi + 0x1Cu));
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {
        x87_push(c, double(F(c.esp + 0x8u)));
        c.eax = R32(c.esi);
        c.esp = c.esp - 0x10u;
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        x87_push(c, double(F(c.esi + 0x1Cu)));
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, c.eax);
        Push(c, 0x83C450u);
        Push(c, 0x2u);
        CallAt(c, R32(0x95E630u), 0x00237565);
        x87_push(c, double(F(c.esp + 0x24u)));
        c.esp = c.esp + 0x14u;
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, 0x8325B4u);
        CallAt(c, 0x002A93D0, 0x00237579);
        c.ecx = R32(c.esi);
        c.esp = c.esp + 0xCu;
        W32(c.esp + 0x8u, c.eax);
        W32(c.esp + 0x4u, c.ecx);
        return Jump(c, R32(0x95E658u));
    }
    return Ret(c);
}

// R_ClipFrustumToPortal (0023CB30): the frustum through a portal (edx): its winding clipped by the clip plane, the
// near plane (0x95E2C8) and the current frustum's planes (ecx), the planes Z_Malloc'd; null with *count (eax) 0 when
// nothing is left, a copy of the frustum when the view is within 1 of the portal (in: EAX, EDX, ECX)
void R_ClipFrustumToPortal(X86Context& c) {
    c.esp = c.esp - 0x400u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x410u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.ebx = c.edx;
    c.eax = R32(c.ebx + 0x1Cu);
    c.esi = c.ecx;
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    W32(c.edi, c.eax);
    c.eax = R32(c.ebx + 0x18u);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x420u);
    CallAt(c, 0x0023BB70, 0x0023CB62);
    c.ecx = R32(c.edi);
    c.esp = c.esp + 0xCu;
    if (c.ecx == 0) goto loc_0023CC6A;
    LoadSS(c, 0, R32(c.ebx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E248u);
    LoadSS(c, 1, R32(c.ebx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E244u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ebx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E240u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ebx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        Push(c, 0x32Eu);
        W32(c.edi, c.ebp);
        Push(c, 0x83C504u);
        c.edi = c.ebp + c.ebp * 4;
        c.edi = c.edi << 2u;
        Push(c, 0x83534Cu);
        Push(c, c.edi);
        CallAt(c, 0x00042C20, 0x0023CBD1);
        c.ecx = c.edi;
        c.edx = c.ecx;
        c.ecx = c.ecx >> 2u;
        c.edi = c.eax;
        x86_rep_movs(c, kernel::g_base, 4);
        c.esp = c.esp + 0x10u;
        c.ecx = c.edx;
        c.ecx = c.ecx & 0x3u;
        x86_rep_movs(c, kernel::g_base, 1);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x400u;
        return Ret(c);
    }
    c.ecx = R32(0x95E2C8u);
    if (c.ecx != 0) {
        c.edx = c.esp + 0x10u;
        c.ebx = 0u;
        SetLow8(c.ebx, (c.eax == c.edx) ? 1u : 0u);
        c.ebx = c.ebx << 9u;
        c.edx = c.esp + c.ebx * 1 + 0x10u;
        Push(c, c.edx);
        Push(c, c.edi);
        Push(c, c.eax);
        c.eax = c.ecx;
        CallAt(c, 0x0023BB70, 0x0023CC17);
        c.ecx = R32(c.edi);
        c.esp = c.esp + 0xCu;
        if (c.ecx == 0) goto loc_0023CC6A;
    }
    c.ebx = 0u;
    if (int32_t(c.ebp) <= 0) goto loc_0023CC53;
loc_0023CC26:
    c.edx = 0u;
    c.ecx = c.esp + 0x10u;
    SetLow8(c.edx, (c.eax == c.ecx) ? 1u : 0u);
    c.edx = c.edx << 9u;
    c.ecx = c.esp + c.edx * 1 + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x0023BB70, 0x0023CC42);
    c.ecx = R32(c.edi);
    c.esp = c.esp + 0xCu;
    if (c.ecx == 0) goto loc_0023CC6A;
    c.ebx = c.ebx + 1u;
    c.esi = c.esi + 0x14u;
    if (int32_t(c.ebx) < int32_t(c.ebp)) goto loc_0023CC26;
loc_0023CC53:
    Push(c, c.eax);
    c.eax = R32(c.edi);
    Push(c, c.edi);
    CallAt(c, 0x00238C50, 0x0023CC5C);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_0023CC6A:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}

// Vehicle_ResetCachedBounds (0024F5F0): the first word of every 0x84-byte vehicle record (0x94D95C to 0x95029C)
// cleared
void Vehicle_ResetCachedBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x34u;
    c.eax = R32(0x98537Cu);
    Push(c, c.ebx);
    c.edx = 0u;
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);
    Push(c, c.edi);
    W32(0x95F68Cu, c.edx);
    if (ua == ub) goto loc_0024F6F8;
    c.esi = 0u;
    if (uint32_t(R16(0x986000u)) <= (c.edx & 0xFFFF)) goto loc_0024F6F8;
    LoadSS(c, 0, R32(0x82EED0u));
    goto loc_0024F630;
loc_0024F630:
    c.eax = R32(0x98537Cu);
    c.ecx = R32(c.edx + c.eax * 1 + 0x170u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024F6E2;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edi) goto loc_0024F6E2;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0024F6E2;
    c.ecx = c.eax + 0x430u;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    c.ebx = R32(c.esp + 0x20u);
    c.edi = c.ecx;
    W32(c.edi, c.ebx);
    c.ebx = R32(c.esp + 0x24u);
    W32(c.edi + 0x4u, c.ebx);
    c.ebx = R32(c.esp + 0x28u);
    W32(c.edi + 0x8u, c.ebx);
    c.ebx = R32(c.esp + 0x2Cu);
    W32(c.edi + 0xCu, c.ebx);
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.eax + 0x440u;
    W32(c.eax, c.ecx);
    c.ecx = R32(c.esp + 0x34u);
    W32(c.eax + 0x4u, c.ecx);
    c.ecx = R32(c.esp + 0x38u);
    W32(c.eax + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x3Cu);
    W32(c.eax + 0xCu, c.ecx);
loc_0024F6E2:
    c.eax = uint32_t(R16(0x986000u));
    c.esi = c.esi + 1u;
    c.edx = c.edx + 0x340u;
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0024F630;
loc_0024F6F8:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// CG_FreeWeaponModels (0027C290): the DObj of every weapon view model freed (shutdown)
void CG_FreeWeaponModels(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F4D4u);
    Push(c, c.ebp);
    c.ebp = 0x1u;
    if (int32_t(c.eax) < int32_t(c.ebp)) goto loc_0027C3EA;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ebx = 0x97606Cu;
    goto loc_0027C2B0;
loc_0027C2B0:
    c.edx = R32(c.ebx);
    if (c.edx == 0) {
        c.ecx = 0u;
        goto loc_0027C2C0;
    }
    c.ecx = R32(c.edx + 0x8Cu);
loc_0027C2C0:
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C3D3;
    c.esi = R32(c.eax * 8 + 0x98141Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_0027C3D3;
    c.ecx = R32(c.eax * 8 + 0x981418u);
    if (c.ecx == 0) goto loc_0027C3D3;
    if (c.edx == 0) {
        c.ecx = 0u;
        goto loc_0027C301;
    }
    c.ecx = R32(c.edx + 0x8Cu);
loc_0027C301:
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C326;
    c.edx = R32(c.eax * 8 + 0x98141Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0027C326;
    c.edi = R32(c.eax * 8 + 0x981418u);
loc_0027C326:
    Push(c, 0x1u);
    CallAt(c, 0x00240CE0, 0x0027C32D);
    c.edx = R32(c.ebx);
    c.esp = c.esp + 0x4u;
    if (c.edx == 0) {
        c.ecx = 0u;
        goto loc_0027C340;
    }
    c.ecx = R32(c.edx + 0x8Cu);
loc_0027C340:
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C365;
    c.esi = R32(c.eax * 8 + 0x98141Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_0027C365;
    c.edi = R32(c.eax * 8 + 0x981418u);
loc_0027C365:
    if (c.edx == 0) {
        c.ecx = 0u;
        goto loc_0027C373;
    }
    c.ecx = R32(c.edx + 0x8Cu);
loc_0027C373:
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027C398;
    c.esi = R32(c.eax * 8 + 0x98141Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_0027C398;
    c.edx = R32(c.eax * 8 + 0x981418u);
loc_0027C398:
    ua = c.edi;
    c.esi = R32(c.edx + 0x34u);
    if (ua == 0) goto loc_0027C3D3;
    Push(c, c.edi);
    CallAt(c, 0x0023CEA0, 0x0027C3A5);
    if (c.esi == 0xFFFFFFFFu) goto loc_0027C3CA;
    if (int32_t(c.esi) < 0) goto loc_0027C3BE;
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_0027C3BE;
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);
    goto loc_0027C3C0;
loc_0027C3BE:
    c.ecx = 0u;
loc_0027C3C0:
    Push(c, c.edi);
    CallAt(c, 0x0028BFC0, 0x0027C3C6);
    if ((c.eax & 0xFF) != 0) goto loc_0027C3D3;
loc_0027C3CA:
    Push(c, c.edi);
    CallAt(c, 0x000428D0, 0x0027C3D0);
    c.esp = c.esp + 0x4u;
loc_0027C3D3:
    c.eax = R32(0x95F4D4u);
    c.ebp = c.ebp + 1u;
    c.ebx = c.ebx + 0xC4u;
    if (int32_t(c.ebp) <= int32_t(c.eax)) goto loc_0027C2B0;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0027C3EA:
    c.ebp = Pop(c);
    return Ret(c);
}

// CG_ShellShock_LoadParams (0027C8F0): scripts/<name>.shock (name in eax) read into the shell shock cvars; 0 when it
// is missing
void CG_ShellShock_LoadParams(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.ebp);
    Push(c, c.edi);
    Push(c, c.eax);
    Push(c, 0x838B30u);
    CallAt(c, 0x002A93D0, 0x0027C8FE);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x14u;
    c.ebp = c.eax;
    Push(c, c.ecx);
    Push(c, c.ebp);
    CallAt(c, 0x002A1B30, 0x0027C90D);
    c.edi = c.eax;
    c.esp = c.esp + 0x14u;
    if (int32_t(c.edi) < 0) {
        Push(c, c.ebp);
        Push(c, 0x838B18u);
        CallAt(c, 0x00277660, 0x0027C921);
        c.esp = c.esp + 0x8u;
        c.edi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = c.edi + 0x1u;
    Push(c, c.ebx);
    CallAt(c, 0x00042C10, 0x0027C935);
    Push(c, c.ebx);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x0027C940);
    c.ebx = R32(c.esp + 0x20u);
    Push(c, c.ebx);
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x00297AF0, 0x0027C94C);
    Push(c, c.ebx);
    W8(c.esi + c.edi * 1, uint8_t(0x0u));
    CallAt(c, 0x00297D70, 0x0027C956);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, 0x1Cu);
    Push(c, 0x8DA5F0u);
    CallAt(c, 0x0029E700, 0x0027C964);
    Push(c, c.esi);
    c.edi = c.eax;
    CallAt(c, 0x000428D0, 0x0027C96C);
    c.esp = c.esp + 0x34u;
    c.esi = 0u;
loc_0027C971:
    c.ebx = R32(c.esi + 0x8DA660u);
    CallAt(c, 0x00296EC0, 0x0027C97C);
    c.esi = c.esi + 0x4u;
    if (c.esi < 0x70u) goto loc_0027C971;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.eax = c.edi;
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// CG_ShellShock_SaveParams (0027C990): the shell shock cvars written to scripts/<name>.shock (cdecl name)
void CG_ShellShock_SaveParams(X86Context& c) {
    c.eax = 0x10004u;
    CallAt(c, 0x001F0FB0, 0x0027C99A);
    Push(c, 0x10000u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x1Cu);
    Push(c, 0x8DA5F0u);
    CallAt(c, 0x0029C4F0, 0x0027C9B0);
    c.esp = c.esp + 0x10u;
    if (c.eax != 0) {
        c.ecx = R32(c.esp + 0x10008u);
        Push(c, c.ecx);
        Push(c, 0x838B30u);
        CallAt(c, 0x002A93D0, 0x0027C9C9);
        Push(c, 0x1u);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x002A1B30, 0x0027C9D6);
        c.esp = c.esp + 0x14u;
        if (int32_t(c.eax) >= 0) goto loc_0027C9E6;
    }
    c.eax = 0u;
    c.esp = c.esp + 0x10004u;
    return Ret(c);
loc_0027C9E6:
    c.eax = c.esp + 0x4u;
    c.edx = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_0027C9F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0027C9F0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x4u);
    c.eax = c.eax - c.edx;
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    CallAt(c, 0x00297A60, 0x0027CA0A);
    Push(c, c.esi);
    CallAt(c, 0x00297D70, 0x0027CA10);
    c.esp = c.esp + 0x10u;
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x10004u;
    return Ret(c);
}

// Stream_RemoveFreeBlocks (0028C050): each heap of a zone record (+0x90, count +0x8C) taken off the heap list
// (0x8FF4A8, count 0x8FF5A8, the last moved in), released (0x42560) and its header returned to the header pool; then
// the count 0 (stdcall)
void Stream_RemoveFreeBlocks(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    c.eax = R32(c.ebp + 0x8Cu);
    c.ebx = 0u;
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0028C0D9;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ebp + 0x90u;
    c.ebx = c.ebx;
loc_0028C070:
    c.ecx = R32(0x8FF5A8u);
    c.esi = R32(c.edi);
    c.eax = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_0028C0A5;
    c.edi = c.edi;
loc_0028C080:
    if (R32(c.eax * 4 + 0x8FF4A8u) != c.esi) {
        c.eax = c.eax + 1u;
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0028C080;
        goto loc_0028C0A5;
    }
    c.edx = R32(c.ecx * 4 + 0x8FF4A4u);
    c.ecx = c.ecx - 1u;
    W32(c.eax * 4 + 0x8FF4A8u, c.edx);
    W32(0x8FF5A8u, c.ecx);
loc_0028C0A5:
    Push(c, c.esi);
    CallAt(c, 0x00042560, 0x0028C0AB);
    c.ecx = R32(0x95F628u);
    c.esp = c.esp + 0x4u;
    Push(c, c.esi);
    CallAt(c, 0x00044910, 0x0028C0BA);
    c.eax = R32(c.ebp + 0x8Cu);
    c.ebx = c.ebx + 1u;
    c.edi = c.edi + 0x4u;
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_0028C070;
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.ebp + 0x8Cu, 0x0u);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_0028C0D9:
    W32(c.ebp + 0x8Cu, c.ebx);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Stream_InitSmallHeaps (0028F4B0): the small heaps 0x95F624 (0xE4-byte blocks, 12 a page) and the heap header pool
// 0x95F628 (0x494-byte headers, 16 a page) set up over Z_Malloc'd objects (0 when that fails)
void Stream_InitSmallHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    W32(c.esp + 0xCu, c.edi);
    c.eax = c.esp + 0x18u;
    c.ecx = 0x10u;
    c.ebx = 0x4u;
    c.ecx = c.ecx;
loc_0028F4D0:
    W32(c.eax - 0x8u, c.edi);
    W32(c.eax - 0x4u, c.ebx);
    W32(c.eax, c.edi);
    c.eax = c.eax + 0xCu;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0028F4D0;
    c.eax = R32(c.esp + 0xCu);
    ua = c.eax; ub = 0x10u;
    c.ecx = 0xE4u;
    c.edx = c.ebx;
    c.esi = 0xCu;
    if (int32_t(ua) < int32_t(ub)) {
        c.eax = c.eax + c.eax * 2;
        c.eax = c.esp + c.eax * 4 + 0x10u;
        W32(c.eax, c.ecx);
        W32(c.eax + 0x4u, c.edx);
        W32(c.eax + 0x8u, c.esi);
        W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);
    }
    Push(c, 0x3Cu);
    CallAt(c, 0x00042C10, 0x0028F50D);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.edi) {
        Push(c, c.edi);
        Push(c, 0x1u);
        c.ecx = c.esp + 0x14u;
        Push(c, c.ecx);
        c.ecx = c.eax;
        CallAt(c, 0x00044770, 0x0028F523);
        W32(0x95F624u, c.eax);
        goto loc_0028F530;
    }
    W32(0x95F624u, c.edi);
loc_0028F530:
    W32(c.esp + 0xCu, c.edi);
    c.eax = c.esp + 0x18u;
    c.ecx = 0x10u;
    c.ecx = c.ecx;
loc_0028F540:
    W32(c.eax - 0x8u, c.edi);
    W32(c.eax - 0x4u, c.ebx);
    W32(c.eax, c.edi);
    c.eax = c.eax + 0xCu;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0028F540;
    c.eax = R32(c.esp + 0xCu);
    c.esi = 0x10u;
    ua = c.eax; ub = c.esi;
    c.ecx = 0x494u;
    c.edx = c.ebx;
    if (int32_t(ua) < int32_t(ub)) {
        c.eax = c.eax + c.eax * 2;
        c.eax = c.esp + c.eax * 4 + 0x10u;
        W32(c.eax, c.ecx);
        W32(c.eax + 0x4u, c.edx);
        W32(c.eax + 0x8u, c.esi);
        W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);
    }
    Push(c, 0x3Cu);
    CallAt(c, 0x00042C10, 0x0028F57C);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.edi) {
        Push(c, c.edi);
        Push(c, 0x1u);
        c.ecx = c.esp + 0x14u;
        Push(c, c.ecx);
        c.ecx = c.eax;
        CallAt(c, 0x00044770, 0x0028F592);
        c.edi = Pop(c);
        c.esi = Pop(c);
        W32(0x95F628u, c.eax);
        c.ebx = Pop(c);
        c.esp = c.esp + 0xC4u;
        return Ret(c);
    }
    W32(0x95F628u, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xC4u;
    return Ret(c);
}

// Pak_Init (00290020): the pak (esi) cleared, PakRender and the progressbar, renderpaks and renderheaps cvars
// registered, the 0x9000-byte block 0x95F608 allocated and callback 0x1B9A0 added to the list 0x988784 (32 at most);
// returns the pak (in: EAX, ESI)
void Pak_Init(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;
    W32(c.esi + 0x28u, c.eax);
    W32(c.esi + 0x2Cu, c.eax);
    W32(c.esi + 0x34u, c.eax);
    Push(c, c.ebx);
    c.ebx = 0u;
    W32(c.esi + 0x18u, c.ebx);
    W32(c.esi + 0x350u, c.ebx);
    W32(c.esi + 0x35Cu, c.ebx);
    W8(c.esi + 0x360u, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x36Cu, c.ebx);
    W32(c.esi + 0x364u, c.ebx);
    c.eax = c.esi + 0x36Cu;
    W32(c.esi + 0x368u, c.eax);
    c.ecx = c.esi + 0x368u;
    W32(c.esi + 0x370u, c.ecx);
    W32(c.esi + 0x374u, c.ebx);
    W32(c.esi + 0x578u, c.ebx);
    c.eax = 0u;
    c.ecx = c.esi;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    Push(c, 0x28CD40u);
    Push(c, 0x8383A0u);
    W32(c.ecx + 0xCu, c.eax);
    CallAt(c, 0x002BA5C0, 0x00290092);
    Push(c, c.ebx);
    Push(c, 0x82E098u);
    Push(c, 0x838394u);
    CallAt(c, 0x0029C2D0, 0x002900A2);
    Push(c, c.ebx);
    Push(c, 0x82E098u);
    Push(c, 0x838388u);
    W32(c.esi + 0x4u, c.eax);
    CallAt(c, 0x0029C2D0, 0x002900B5);
    Push(c, c.ebx);
    Push(c, 0x82E098u);
    Push(c, 0x83837Cu);
    W32(c.esi + 0x8u, c.eax);
    CallAt(c, 0x0029C2D0, 0x002900C8);
    c.esp = c.esp + 0x2Cu;
    c.ecx = c.esi;
    W32(c.esi + 0xCu, c.eax);
    CallAt(c, 0x0028BDB0, 0x002900D5);
    c.ebx = 0x9000u;
    W32(0x95F60Cu, c.ebx);
    CallAt(c, 0x0028BEB0, 0x002900E5);
    W32(0x95F608u, c.eax);
    c.eax = c.esi + 0x1C4u;
    c.ecx = 0x63u;
    c.ebx = Pop(c);
    goto loc_00290100;
loc_00290100:
    W32(c.eax - 0x18Cu, 0x0u);
    W32(c.eax, 0x0u);
    c.eax = c.eax + 0x4u;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_00290100;
    c.eax = R32(0x988780u);
    if (int32_t(c.eax) < int32_t(0x20u)) {
        W32(c.eax * 4 + 0x988784u, 0x1B9A0u);
        W32(0x988780u, R32(0x988780u) + 1u);
    }
    c.eax = c.esi;
    return Ret(c);
}

// FS_FreeSearchPaths (00297990): Q3's search path list (eax) freed: for a pack unzClose, its buffer and the pack; a
// directory; then the node (in: EAX)
void FS_FreeSearchPaths(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    if (c.esi == 0) goto loc_002979E8;
    Push(c, c.edi);
loc_00297998:
    c.eax = R32(c.esi + 0x4u);
    ua = c.eax;
    c.edi = R32(c.esi);
    if (ua != 0) {
        c.eax = R32(c.eax + 0x180u);
        Push(c, c.eax);
        CallAt(c, 0x00057B90, 0x002979AD);
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.ecx + 0x19Cu);
        Push(c, c.edx);
        CallAt(c, 0x000428D0, 0x002979BC);
        c.eax = R32(c.esi + 0x4u);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002979C5);
        c.esp = c.esp + 0xCu;
    }
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002979D5);
        c.esp = c.esp + 0x4u;
    }
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x002979DE);
    c.esp = c.esp + 0x4u;
    ua = c.edi;
    c.esi = c.edi;
    if (ua != 0) goto loc_00297998;
    c.edi = Pop(c);
loc_002979E8:
    c.esi = Pop(c);
    return Ret(c);
}

// FS_Write (00297A60): Q3's FS_Write: fwrite until done (one retry after a 0, 0 on -1), fflush when the handle
// syncs; returns the length, 0 for handle 0 (in: ECX)
void FS_Write(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);
    if (c.eax == 0) {
        return Ret(c);
    }
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x14u);
    c.ebx = c.eax + c.eax * 8;
    c.ebx = c.ebx << 5u;
    ua = c.esi;
    c.ebp = R32(c.ebx + 0x9477A0u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x14u);
    W32(c.esp + 0x1Cu, 0x0u);
    if (ua == 0) goto loc_00297AC0;
    c.ecx = c.ecx;
loc_00297A90:
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, 0x1u);
    Push(c, c.edi);
    CallAt(c, 0x001F047D, 0x00297A9A);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) {
        c.ecx = R32(c.esp + 0x1Cu);
        if (c.ecx != 0) goto loc_00297ADC;
        W32(c.esp + 0x1Cu, 0x1u);
        goto loc_00297AB8;
    }
    if (c.eax == 0xFFFFFFFFu) goto loc_00297ADC;
loc_00297AB8:
    c.esi = c.esi - c.eax;
    c.edi = c.edi + c.eax;
    if (c.esi != 0) goto loc_00297A90;
loc_00297AC0:
    c.eax = R32(c.ebx + 0x9477A8u);
    if (c.eax != 0) {
        Push(c, c.ebp);
        CallAt(c, 0x001EFEFE, 0x00297AD0);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp + 0x18u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_00297ADC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// FXCmd_Commit (00298E90): an effects command committed when its entity handle (+0x1F0) is live: an instance (0x54
// bytes from the small heap 0x95F5BC) appended to the list (esi, at most 0x200); else the command dropped; returns
// the new id or 0 (in: ESI)
void FXCmd_Commit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x8D20u);
    if (c.eax == 0) goto loc_00298EE2;
    c.ecx = R32(c.eax + 0x1F0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00298EC7;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00298EC7;
    c.ecx = R32(c.eax * 8 + 0x97A968u);
    if (c.ecx != 0) goto loc_00298EE5;
loc_00298EC7:
    c.eax = R32(c.esi + 0x910u);
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        W32(c.esi + 0x910u, c.eax);
    }
    W32(c.esi + 0x8D20u, 0x0u);
loc_00298EE2:
    c.eax = 0u;
    return Ret(c);
loc_00298EE5:
    c.ecx = R32(c.esi);
    c.eax = 0x200u;
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;
    if (ua == ub) goto loc_00298EE2;
    c.ecx = R32(0x95F5BCu);
    Push(c, 0x0u);
    Push(c, 0x54u);
    CallAt(c, 0x00044850, 0x00298EFF);
    if (c.eax != 0) {
        c.ecx = R32(c.esi + 0x8D20u);
        c.ecx = R32(c.ecx + 0x1F4u);
        CallAt(c, 0x00296D80, 0x00298F14);
        goto loc_00298F18;
    }
    c.eax = 0u;
loc_00298F18:
    c.ecx = R32(c.eax + 0x4Cu);
    c.edx = R32(c.esi + 0x8D20u);
    W32(c.edx + 0x1F8u, c.ecx);
    c.ecx = R32(c.esi);
    if (int32_t(c.ecx) < int32_t(0x200u)) {
        W32(c.esi + c.ecx * 4 + 0x4u, c.eax);
        W32(c.esi, R32(c.esi) + 1u);
    }
    W32(c.esi + 0x8D20u, 0x0u);
    c.eax = R32(c.eax + 0x4Cu);
    return Ret(c);
}

// FxSystem_FreeLevel (002991C0): the level's effects system (eax) emptied: its effects (components and blocks)
// freed, its +0x808 objects deleted (vtable slot 0 with 1) and the 64 script strings at +0xB1C released, last first
// (in: EAX)
void FxSystem_FreeLevel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi);
    c.ebx = 0u;
    ua = c.eax;
    Push(c, c.edi);
    if (int32_t(ua) == 0) goto loc_002991F5;
    Push(c, c.ebp);
    c.ebp = c.esi + 0x4u;
loc_002991D1:
    c.edi = R32(c.ebp);
    if (c.edi != 0) {
        Push(c, c.edi);
        CallAt(c, 0x00296D10, 0x002991DE);
        c.ecx = R32(0x95F5BCu);
        Push(c, c.edi);
        CallAt(c, 0x00044910, 0x002991EA);
    }
    c.eax = R32(c.esi);
    c.ebx = c.ebx + 1u;
    c.ebp = c.ebp + 0x4u;
    if (c.ebx < c.eax) goto loc_002991D1;
    c.ebp = Pop(c);
loc_002991F5:
    c.eax = R32(c.esi + 0x804u);
    c.ebx = 0u;
    if (int32_t(c.eax) == 0) goto loc_00299221;
    c.edi = c.esi + 0x808u;
loc_00299207:
    c.ecx = R32(c.edi);
    if (c.ecx != 0) {
        c.eax = R32(c.ecx);
        Push(c, 0x1u);
        CallAt(c, R32(c.eax), 0x00299213);
    }
    c.eax = R32(c.esi + 0x804u);
    c.ebx = c.ebx + 1u;
    c.edi = c.edi + 0x4u;
    if (c.ebx < c.eax) goto loc_00299207;
loc_00299221:
    c.esi = c.esi + 0x8F1Cu;
    c.edi = 0x40u;
    c.esp = c.esp;
loc_00299230:
    c.esi = c.esi - 0x210u;
    c.ecx = c.esi;
    CallAt(c, 0x0011D640, 0x0029923D);
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00299230;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Cvar_Shutdown (00299670): every cvar's strings and name freed through the hash chains and the cvar globals cleared
void Cvar_Shutdown(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.ebx = 0u;
    goto loc_00299680;
loc_00299680:
    c.esi = R32(c.ebx + 0x9472F8u);
    if (c.esi == c.edi) goto loc_002996DD;
    c.ebx = c.ebx;
loc_00299690:
    c.eax = R32(c.esi + 0xCu);
    if (c.eax != c.edi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0029969D);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0xCu, c.edi);
    }
    c.eax = R32(c.esi + 0x4u);
    if (c.eax != c.edi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002996B0);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x4u, c.edi);
    }
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != c.edi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002996C3);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x8u, c.edi);
    }
    c.eax = R32(c.esi);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x002996D1);
    W32(c.esi, c.edi);
    c.esi = R32(c.esi + 0x28u);
    c.esp = c.esp + 0x4u;
    if (c.esi != c.edi) goto loc_00299690;
loc_002996DD:
    W32(c.ebx + 0x9472F8u, c.edi);
    c.ebx = c.ebx + 0x4u;
    if (c.ebx < 0x400u) goto loc_00299680;
    W32(0x9476F8u, c.edi);
    W32(0x93FCECu, c.edi);
    W32(0x940358u, c.edi);
    W32(0x9403ECu, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Cvar_Set_f (0029E3D0): Q3's Cvar_Set_f: with at least three arguments, arguments 2 on joined by spaces (4094
// characters at most) and the cvar named by argument 1 set to them
void Cvar_Set_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x1000u;
    CallAt(c, 0x001F0FB0, 0x0029E3DA);
    Push(c, c.edi);
    c.edi = R32(0x934248u);
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_0029E4C5;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0x2u;
    c.esi = 0u;
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0xCu, uint8_t(0x0u));
    if (int32_t(ua) <= int32_t(ub)) goto loc_0029E4A4;
    Push(c, c.ebp);
loc_0029E401:
    ua = c.ebx; ub = c.edi;
    c.eax = 0x82DFEBu;
    if (ua < ub) {
        c.eax = R32(c.ebx * 4 + 0x92DF90u);
    }
    c.eax = c.eax + 1u;
    c.edx = c.eax + 0x1u;
loc_0029E415:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0029E415;
    c.eax = c.eax - c.edx;
    c.ebp = c.eax + c.esi * 1;
    if (int32_t(c.ebp) >= int32_t(0xFFEu)) goto loc_0029E4A3;
    ua = c.ebx; ub = c.edi;
    c.eax = 0x82DFEBu;
    if (ua < ub) {
        c.eax = R32(c.ebx * 4 + 0x92DF90u);
    }
    c.edx = c.eax;
    goto loc_0029E440;
loc_0029E440:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0029E440;
    c.edi = c.esp + 0x10u;
    c.eax = c.eax - c.edx;
    c.edi = c.edi - 1u;
    c.edi = c.edi;
loc_0029E450:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));
    c.edi = c.edi + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0029E450;
    c.ecx = c.eax;
    c.ecx = c.ecx >> 2u;
    c.esi = c.edx;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.ecx = R32(0x934248u);
    c.eax = c.ecx - 0x1u;
    if (c.ebx == c.eax) goto loc_0029E492;
    c.edi = c.esp + 0x10u;
    c.edi = c.edi - 1u;
    c.ebx = c.ebx;
loc_0029E480:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));
    c.edi = c.edi + 1u;
    if ((c.eax & 0xFF) != 0) goto loc_0029E480;
    SetLow16(c.edx, uint32_t(R16(0x82D6E4u)));
    W16(c.edi, uint16_t((c.edx & 0xFFFF)));
loc_0029E492:
    c.edi = R32(0x934248u);
    c.ebx = c.ebx + 1u;
    ua = c.ebx; ub = c.ecx;
    c.esi = c.ebp;
    if (int32_t(ua) < int32_t(ub)) goto loc_0029E401;
loc_0029E4A3:
    c.ebp = Pop(c);
loc_0029E4A4:
    ua = c.edi; ub = 0x1u;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DF94u);
    }
    Push(c, 0x0u);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x0029E4C2);
    c.esp = c.esp + 0xCu;
loc_0029E4C5:
    c.edi = Pop(c);
    c.esp = c.esp + 0x1000u;
    return Ret(c);
}

// FS_AddGameDirectories (0029EA50): FS_AddGameDirectory(path edi, dir ebx, 1, i) for i 13 down to 0, then (path,
// dir, 0, 0) (in: EDI)
void FS_AddGameDirectories(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0xDu;
loc_0029EA56:
    Push(c, c.esi);
    Push(c, 0x1u);
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0029CB60, 0x0029EA61);
    c.esp = c.esp + 0xCu;
    c.esi = c.esi - 1u;
    if (int32_t(c.esi) >= 0) goto loc_0029EA56;
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0029CB60, 0x0029EA73);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    return Ret(c);
}

// SoundBank_AddPart (002C3500): a sound bank part (index) set for the bank with a hashed name (eax) in the table
// (0x84 bytes each, count +8): data at +0x3C + index * 4; a new bank (fewer than 16) is made with that name and zone
// and every other field 0 or -1 (ret 0x10) (in: EAX)
void SoundBank_AddPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8Cu;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xA0u);
    c.ecx = R32(c.edi + 0x8u);
    c.esi = 0u;
    c.ebx = 0u;
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x14u, c.ecx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002C358B;
    c.ecx = c.edi + 0xCu;
    c.edi = c.edi - c.eax;
    W32(c.esp + 0x10u, c.ecx);
    c.edi = c.edi + 0xCu;
    c.esp = c.esp;
loc_002C3530:
    c.edx = 0u;
    c.ecx = c.eax;
loc_002C3534:
    c.ebp = R32(c.edi + c.ecx * 1);
    if (c.ebp == R32(c.ecx)) {
        c.edx = c.edx + 1u;
        c.ecx = c.ecx + 0x4u;
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_002C3534;
        c.edx = R32(c.esp + 0xACu);
        c.eax = R32(c.esp + 0x10u);
        c.ecx = R32(c.esp + 0xA4u);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        W32(c.eax + c.ecx * 4 + 0x3Cu, c.edx);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x8Cu;
        return Ret(c, 0x10);
    }
    c.ebp = R32(c.esp + 0x10u);
    c.ecx = R32(c.esp + 0x14u);
    c.ebx = c.ebx + 1u;
    c.ebp = c.ebp + 0x84u;
    c.edi = c.edi + 0x84u;
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x10u, c.ebp);
    if (int32_t(ua) < int32_t(ub)) goto loc_002C3530;
    c.edi = R32(c.esp + 0xA0u);
loc_002C358B:
    c.edx = R32(c.eax);
    c.ecx = c.ecx | 0xFFFFFFFFu;
    W32(c.esp + 0x6Cu, c.ecx);
    W32(c.esp + 0x84u, c.ecx);
    W32(c.esp + 0x70u, c.ecx);
    W32(c.esp + 0x88u, c.ecx);
    W32(c.esp + 0x74u, c.ecx);
    W32(c.esp + 0x8Cu, c.ecx);
    W32(c.esp + 0x78u, c.ecx);
    W32(c.esp + 0x90u, c.ecx);
    W32(c.esp + 0x7Cu, c.ecx);
    W32(c.esp + 0x94u, c.ecx);
    W32(c.esp + 0x80u, c.ecx);
    W32(c.esp + 0x98u, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(c.eax + 0x8u);
    W32(c.esp + 0x1Cu, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    W32(c.esp + 0x20u, c.edx);
    c.edx = R32(c.eax + 0x10u);
    W32(c.esp + 0x24u, c.ecx);
    c.ecx = R32(c.eax + 0x14u);
    W32(c.esp + 0x28u, c.edx);
    c.edx = R32(c.eax + 0x18u);
    c.eax = R32(c.eax + 0x1Cu);
    W32(c.esp + 0x2Cu, c.ecx);
    c.ecx = R32(c.esp + 0xA8u);
    W32(c.esp + 0x38u, c.ecx);
    c.ecx = R32(c.edi + 0x8u);
    ua = c.ecx; ub = 0x10u;
    W32(c.esp + 0x30u, c.edx);
    c.edx = R32(c.esp + 0xA4u);
    W32(c.esp + 0x34u, c.eax);
    c.eax = R32(c.esp + 0xACu);
    W32(c.esp + 0x3Cu, c.esi);
    W32(c.esp + 0x54u, c.esi);
    W32(c.esp + 0x40u, c.esi);
    W32(c.esp + 0x58u, c.esi);
    W32(c.esp + 0x44u, c.esi);
    W32(c.esp + 0x5Cu, c.esi);
    W32(c.esp + 0x48u, c.esi);
    W32(c.esp + 0x60u, c.esi);
    W32(c.esp + 0x4Cu, c.esi);
    W32(c.esp + 0x64u, c.esi);
    W32(c.esp + 0x50u, c.esi);
    W32(c.esp + 0x68u, c.esi);
    W32(c.esp + c.edx * 4 + 0x54u, c.eax);
    if (int32_t(ua) < int32_t(ub)) {
        c.edx = c.ecx;
        c.edx = uint32_t(int32_t(c.edx) * int32_t(0x84u));
        c.ecx = c.ecx + 1u;
        W32(c.edi + 0x8u, c.ecx);
        c.eax = c.edx + c.edi * 1 + 0xCu;
        c.ecx = c.esp + 0x18u;
        CallAt(c, 0x0001F740, 0x002C3678);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8Cu;
    return Ret(c, 0x10);
}

// CodNote_FreeForZone (002C4020): every note of the list 0x8DDA50 (sentinel 0x8DDA54) of the zone (ebx, at +0x24)
// freed (CodNote_Free), the next one read first; the last node is not checked (in: EBX)
void CodNote_FreeForZone(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x8DDA50u);
    if (c.edi != 0) {
        c.esi = R32(c.edi);
        goto loc_002C4035;
    }
    c.esi = 0u;
loc_002C4035:
    if (c.edi == 0x8DDA54u) goto loc_002C4063;
    if (c.esi == 0) goto loc_002C4063;
loc_002C4041:
    ua = c.esi;
    c.eax = c.edi;
    c.ecx = c.esi;
    if (ua != 0) {
        c.edi = c.esi;
        c.esi = R32(c.esi);
    }
    W32(c.esp + 0xCu, c.ecx);
    if (R32(c.eax + 0x24u) == c.ebx) {
        Push(c, c.eax);
        CallAt(c, 0x002BE860, 0x002C405C);
        c.esp = c.esp + 0x4u;
    }
    if (c.esi != 0) goto loc_002C4041;
loc_002C4063:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// ResourceManager_RemoveZone (002C5C60): the zone taken off the active list (ids +0x19C, values +0x10, count +0xC,
// the last moved in); when it was there every used actor's sentient info reset, the view entity's box emptied,
// Vehicle_ResetCachedBounds and the vehicle records cleared (thiscall, ret 4) (in: ECX)
void ResourceManager_RemoveZone(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x14u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0xCu);
    SetLow8(c.edx, 0u);
    c.eax = 0u;
    ua = c.esi;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_002C5D92;
    c.esi = c.ecx + 0x19Cu;
    c.edi = c.ecx + 0x10u;
loc_002C5C84:
    c.ebx = R32(c.esi);
    if (c.ebx == R32(c.ebp + 0x8u)) {
        c.edx = R32(c.ecx + 0xCu);
        c.ebx = c.edx - 0x1u;
        if (int32_t(c.eax) < int32_t(c.ebx)) {
            c.edx = R32(c.ecx + c.edx * 4 + 0xCu);
            W32(c.edi, c.edx);
            c.edx = R32(c.ecx + 0xCu);
            c.edx = R32(c.ecx + c.edx * 4 + 0x198u);
            W32(c.esi, c.edx);
            c.eax = c.eax - 1u;
            c.edi = c.edi - 0x4u;
            c.esi = c.esi - 0x4u;
        }
        W32(c.ecx + 0xCu, R32(c.ecx + 0xCu) - 1u);
        SetLow8(c.edx, 0x1u);
    }
    c.ebx = R32(c.ecx + 0xCu);
    c.eax = c.eax + 1u;
    c.edi = c.edi + 0x4u;
    c.esi = c.esi + 0x4u;
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002C5C84;
    if ((c.edx & 0xFF) == 0) goto loc_002C5D92;
    c.esi = 0x985384u;
    c.edi = c.edi;
loc_002C5CD0:
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_002C5CE0;
    if (R32(c.eax) == 0x0u) goto loc_002C5CE0;
    CallAt(c, 0x00203130, 0x002C5CE0);
loc_002C5CE0:
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x985404u)) goto loc_002C5CD0;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x4u);
    if (c.eax != 0) {
        LoadSS(c, 0, R32(0x82EED0u));
        c.ecx = c.eax + 0x430u;
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
        c.esi = R32(c.esp + 0x10u);
        c.edx = c.ecx;
        W32(c.edx, c.esi);
        c.esi = R32(c.esp + 0x14u);
        W32(c.edx + 0x4u, c.esi);
        c.esi = R32(c.esp + 0x18u);
        W32(c.edx + 0x8u, c.esi);
        c.esi = R32(c.esp + 0x1Cu);
        W32(c.edx + 0xCu, c.esi);
        { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
        c.ecx = R32(c.esp + 0x10u);
        c.edx = R32(c.esp + 0x14u);
        c.eax = c.eax + 0x440u;
        W32(c.eax, c.ecx);
        c.ecx = R32(c.esp + 0x18u);
        W32(c.eax + 0x4u, c.edx);
        c.edx = R32(c.esp + 0x1Cu);
        W32(c.eax + 0x8u, c.ecx);
        W32(c.eax + 0xCu, c.edx);
    }
    CallAt(c, 0x0024F5F0, 0x002C5D7B);
    c.eax = 0x94D95Cu;
loc_002C5D80:
    W32(c.eax, 0x0u);
    c.eax = c.eax + 0x84u;
    if (int32_t(c.eax) < int32_t(0x95029Cu)) goto loc_002C5D80;
loc_002C5D92:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Field_CharEvent (002C77D0): Q3's Field_CharEvent for the field (eax) and character (ebx): ctrl-v nothing, ctrl-c
// clears, backspace, ctrl-a and ctrl-e move, printable characters inserted or overstruck (0x92858C), 255 at most
// (in: EAX, ECX, EBX)
void Field_CharEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.edi = c.esi + 0x1Cu;
    c.eax = c.edi;
    c.edx = c.eax + 0x1u;
    c.ecx = c.ecx;
loc_002C77E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C77E0;
    c.eax = c.eax - c.edx;
    ua = c.ebx; ub = 0x16u;
    c.ebp = c.eax;
    if (ua == ub) goto loc_002C78C4;
    if (c.ebx == 0x3u) {
        c.eax = 0u;
        c.ecx = 0x40u;
        x86_rep_stos(c, kernel::g_base, 4);
        W32(c.esi, c.eax);
        W32(c.esi + 0x4u, c.eax);
        W32(c.esi + 0x8u, 0x100u);
        CallAt(c, 0x002C1E00, 0x002C7813);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.ebx == 0x8u) {
        c.eax = R32(c.esi);
        if (int32_t(c.eax) <= 0) goto loc_002C78C4;
        c.ebp = c.ebp - c.eax;
        c.ebp = c.ebp + 1u;
        Push(c, c.ebp);
        c.ecx = c.eax + c.esi * 1 + 0x1Cu;
        Push(c, c.ecx);
        c.edx = c.eax + c.esi * 1 + 0x1Bu;
        Push(c, c.edx);
        CallAt(c, 0x001EF0C0, 0x002C7839);
        c.eax = R32(c.esi);
        c.esp = c.esp + 0xCu;
        c.eax = c.eax - 1u;
        W32(c.esi, c.eax);
        CallAt(c, 0x002C1E00, 0x002C7846);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.ebx == 0x1u) {
        c.edi = Pop(c);
        W32(c.esi, 0x0u);
        W32(c.esi + 0x4u, 0x0u);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (c.ebx == 0x5u) {
        W32(c.esi, c.ebp);
        CallAt(c, 0x002C1E00, 0x002C786C);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (int32_t(c.ebx) < int32_t(0x20u)) goto loc_002C78C9;
    c.eax = R32(0x92858Cu);
    if (c.eax != 0) {
        c.eax = R32(c.esi);
        if (c.eax == 0xFFu) goto loc_002C78C9;
        W8(c.eax + c.esi * 1 + 0x1Cu, uint8_t((c.ebx & 0xFF)));
        goto loc_002C78B5;
    }
    if (c.ebp == 0xFFu) goto loc_002C78C9;
    c.eax = R32(c.esi);
    c.ecx = c.ebp;
    c.ecx = c.ecx - c.eax;
    c.ecx = c.ecx + 1u;
    Push(c, c.ecx);
    c.edx = c.eax + c.esi * 1 + 0x1Cu;
    Push(c, c.edx);
    c.eax = c.eax + c.esi * 1 + 0x1Du;
    Push(c, c.eax);
    CallAt(c, 0x001EF0C0, 0x002C78AC);
    c.ecx = R32(c.esi);
    c.esp = c.esp + 0xCu;
    W8(c.ecx + c.esi * 1 + 0x1Cu, uint8_t((c.ebx & 0xFF)));
loc_002C78B5:
    c.eax = R32(c.esi);
    c.eax = c.eax + 1u;
    c.ebp = c.ebp + 1u;
    ua = c.eax; ub = c.ebp;
    W32(c.esi, c.eax);
    if (ua != ub) goto loc_002C78C4;
    W8(c.eax + c.esi * 1 + 0x1Cu, uint8_t(0x0u));
loc_002C78C4:
    CallAt(c, 0x002C1E00, 0x002C78C9);
loc_002C78C9:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// CameraShake_Start (002C9620): a camera shake of a type (row of 0x8D5138) started unless its cooldown has not
// passed: a slot (CameraShake_AllocSlot) with the strength and duration (the row's unless given), scaled by the
// manager's +4 for the player
void CameraShake_Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.edi = 0x8D5138u;
    goto loc_002C9630;
loc_002C9630:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi)))));
    if (c.eax != c.ebp) {
        c.edi = c.edi + 0x20u;
        goto loc_002C9630;
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(c.edi + 0x18u, c.xmm[0].u[0]);
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    LoadSS(c, 2, R32(c.edi + 0x18u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x1Cu);
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {
        c.edi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        return Ret(c, 0x18);
    }
    c.xmm[1] = X86Xmm{};
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
    }
    ua = uint32_t(R16(c.edi + 0x2u)); ub = 0x0u;
    Push(c, c.esi);
    if (ua == ub) {
        LoadSS(c, 0, R32(c.esp + 0x1Cu));
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
            LoadSS(c, 0, R32(0x83EB20u));
        }
        c.edx = R32(c.esp + 0x10u);
        CallAt(c, 0x002A7F70, 0x002C96CD);
        c.esi = c.eax;
        if (c.esi == 0) {
            c.esi = Pop(c);
            c.edi = Pop(c);
            c.ebp = Pop(c);
            return Ret(c, 0x18);
        }
        Push(c, c.ebx);
        c.ebx = R32(c.esp + 0x1Cu);
        W32(c.esi, c.ebp);
        W32(c.esi + 0x4u, c.xmm[0].u[0]);
        W32(c.esi + 0x8u, c.xmm[1].u[0]);
        c.ecx = R32(c.edi + 0x10u);
        Push(c, c.ecx);
        Push(c, c.esi);
        CallAt(c, 0x002C94D0, 0x002C96F4);
        c.edi = R32(c.esp + 0x14u);
        c.ebx = Pop(c);
        goto loc_002C971A;
    }
    c.edi = R32(c.esp + 0x10u);
    c.edx = c.edi;
    CallAt(c, 0x002A7F70, 0x002C9706);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    c.esi = c.eax;
    W32(c.esi, c.ebp);
    W32(c.esi + 0x4u, c.xmm[0].u[0]);
    W32(c.esi + 0x8u, c.xmm[1].u[0]);
loc_002C971A:
    c.edx = R32(0x95F534u);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax;
    LoadSS(c, 0, R32(c.edi + 0x4u));
    if (ua == 0) goto loc_002C9747;
    c.eax = R32(c.eax + 0x23Cu);
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x20u) != 0) goto loc_002C9747;
    c.eax = R32(c.edi + 0x8u);
    if (c.eax == 0) goto loc_002C9747;
    LoadSS(c, 0, R32(0x83EB20u));
loc_002C9747:
    LoadSS(c, 1, R32(c.esi + 0x4u));
    c.ecx = R32(c.esp + 0x14u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.esi + 0x4u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.esi + 0x34u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    Push(c, c.ecx);
    c.eax = c.ebp;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    CallAt(c, 0x002AE780, 0x002C976F);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x18);
}

// CL_ClearState (002CD020): Q3's CL_ClearState: every sound and channel stopped, every set config string emptied, cl
// and clc cleared
void CL_ClearState(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(0x95F4C4u);
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x002C8D60, 0x002CD02F);
    c.eax = R32(0x95F4C4u);
    Push(c, c.eax);
    CallAt(c, 0x002C8C20, 0x002CD03A);
    c.esi = 0x9606B8u;
loc_002CD040:
    if (R32(c.esi) != 0x0u) {
        Push(c, 0x0u);
        c.ecx = c.esp + 0x10u;
        CallAt(c, 0x0011D5D0, 0x002CD050);
        Push(c, c.eax);
        c.ecx = c.esi;
        CallAt(c, 0x0011D600, 0x002CD058);
        c.ecx = c.esp + 0xCu;
        CallAt(c, 0x0011D640, 0x002CD061);
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x9616B8u)) goto loc_002CD040;
    c.eax = 0u;
    c.ecx = 0x9B0u;
    c.edi = 0x960160u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.ecx = 0x1212u;
    c.edi = 0x92F5F0u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Scn_LoadZoneData (002EE600): a zone's scene data (eax) relocated (table ebx +0x4C) and stored at table + 4 + zone
// (edi) * 4, its free block handed to the zone's memory context, the byte list cleared, then Scn_SpawnZone and table
// +0x194 set (in: EAX, EBX, EDI)
void Scn_LoadZoneData(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    c.edx = R32(c.esi + 0x4Cu);
    c.edx = c.edx + c.esi;
    Push(c, c.esi);
    c.ecx = c.edx;
    W32(c.esi + 0x4Cu, c.edx);
    CallAt(c, 0x00055B00, 0x002EE613);
    W32(c.ebx + c.edi * 4 + 0x4u, c.esi);
    c.ecx = R32(c.esi + 0x48u);
    if (c.ecx == 0) goto loc_002EE63D;
    if (int32_t(c.edi) < 0) goto loc_002EE632;
    if (int32_t(c.edi) >= int32_t(0x63u)) goto loc_002EE632;
    c.eax = R32(0x95F638u);
    c.eax = R32(c.eax + c.edi * 4 + 0x38u);
    goto loc_002EE634;
loc_002EE632:
    c.eax = 0u;
loc_002EE634:
    c.edx = R32(c.esi + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x0028D860, 0x002EE63D);
loc_002EE63D:
    c.ecx = R32(c.esi + 0x40u);
    c.esi = c.esi + 0x40u;
    c.eax = 0u;
    if (int32_t(c.ecx) == 0) goto loc_002EE666;
    c.esp = c.esp;
loc_002EE650:
    ua = c.eax; ub = R32(c.esi);
    c.ecx = c.eax;
    if (ua >= ub) {
        c.ecx = 0u;
    }
    c.edx = R32(c.esi + 0x4u);
    W8(c.ecx + c.edx * 1, uint8_t(0x0u));
    c.ecx = R32(c.esi);
    c.eax = c.eax + 1u;
    if (c.eax < c.ecx) goto loc_002EE650;
loc_002EE666:
    Push(c, c.edi);
    Push(c, c.ebx);
    CallAt(c, 0x002EE550, 0x002EE66D);
    if (R32(c.esi) > 0x0u) {
        W32(c.ebx + 0x194u, c.esi);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// CL_StartHunkUsers (002F0A50): Q3's CL_StartHunkUsers while the client runs: cl_xmodelcheck, the renderer once
// (cls.rendererStarted) and the front-end zone once (0x92BE88)
void CL_StartHunkUsers(X86Context& c) {
    uint32_t ua = 0;
    goto loc_002F0A50;
loc_002F06B0:
    Push(c, c.ecx);
    c.ecx = R32(0x95F638u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x18u);
    if (c.esi == 0) {
        c.eax = 0u;
        goto loc_002F06F2;
    }
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.ebx = c.esi + 0x8u;
    W32(c.esp + 0xCu, 0x833F7Cu);
    CallAt(c, 0x000249A0, 0x002F06D9);
    if (c.eax != 0) {
        c.eax = R32(c.eax);
        if (c.eax >= R32(c.esi + 0x10u)) {
            c.eax = 0u;
        }
        c.ecx = R32(c.esi + 0x14u);
        c.eax = R32(c.ecx + c.eax * 4);
    }
    c.ecx = R32(0x95F638u);
loc_002F06F2:
    ua = c.eax;
    W32(0x95F4F0u, c.eax);
    if (ua == 0) goto loc_002F073F;
    c.edx = R32(c.eax + 0x28u);
    if (c.edx == 0xFFFFFFFFu) goto loc_002F071A;
    c.edx = R32(c.ecx + c.edx * 4 + 0x38u);
    if (c.edx == 0) goto loc_002F071A;
    c.ebx = R32(c.edx + 0xDCu);
    SetLow8(c.edx, (c.ebx == 0) ? 1u : 0u);
    if ((c.edx & 0xFF) != 0) goto loc_002F073F;
loc_002F071A:
    SetLow8(c.edx, uint32_t(R8(0x95EE01u)));
    if ((c.edx & 0xFF) != 0) goto loc_002F073F;
    c.esi = R32(0x8D9D38u);
    c.xmm[0] = X86Xmm{};
    c.esi = c.esi + 1u;
    Push(c, c.eax);
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    W32(0x8D9D38u, c.esi);
    CallAt(c, 0x00292D70, 0x002F073F);
loc_002F073F:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_002F0A50:
    c.eax = R32(0x947704u);
    if (c.eax == 0) goto loc_002F0AAC;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002F0AAC;
    Push(c, 0x21u);
    Push(c, 0x82E098u);
    Push(c, 0x834458u);
    CallAt(c, 0x0029C2D0, 0x002F0A71);
    c.eax = R32(c.eax + 0x20u);
    W32(0x8DB11Cu, c.eax);
    c.eax = R32(0x92BE80u);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        W32(0x92BE80u, 0x1u);
        CallAt(c, 0x002D5650, 0x002F0A94);
    }
    c.eax = R32(0x92BE88u);
    if (c.eax != 0) goto loc_002F0AAC;
    W32(0x92BE88u, 0x1u);
    goto loc_002F06B0;
loc_002F0AAC:
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002374A0) { decomp::R_CheckCvarRange(ctx); }
DECOMP_FUNC(0023CB30) { decomp::R_ClipFrustumToPortal(ctx); }
DECOMP_FUNC(0024F5F0) { decomp::Vehicle_ResetCachedBounds(ctx); }
DECOMP_FUNC(0027C290) { decomp::CG_FreeWeaponModels(ctx); }
DECOMP_FUNC(0027C8F0) { decomp::CG_ShellShock_LoadParams(ctx); }
DECOMP_FUNC(0027C990) { decomp::CG_ShellShock_SaveParams(ctx); }
DECOMP_FUNC(0028C050) { decomp::Stream_RemoveFreeBlocks(ctx); }
DECOMP_FUNC(0028F4B0) { decomp::Stream_InitSmallHeaps(ctx); }
DECOMP_FUNC(00290020) { decomp::Pak_Init(ctx); }
DECOMP_FUNC(00297990) { decomp::FS_FreeSearchPaths(ctx); }
DECOMP_FUNC(00297A60) { decomp::FS_Write(ctx); }
DECOMP_FUNC(00298E90) { decomp::FXCmd_Commit(ctx); }
DECOMP_FUNC(002991C0) { decomp::FxSystem_FreeLevel(ctx); }
DECOMP_FUNC(00299670) { decomp::Cvar_Shutdown(ctx); }
DECOMP_FUNC(0029E3D0) { decomp::Cvar_Set_f(ctx); }
DECOMP_FUNC(0029EA50) { decomp::FS_AddGameDirectories(ctx); }
DECOMP_FUNC(002C3500) { decomp::SoundBank_AddPart(ctx); }
DECOMP_FUNC(002C4020) { decomp::CodNote_FreeForZone(ctx); }
DECOMP_FUNC(002C5C60) { decomp::ResourceManager_RemoveZone(ctx); }
DECOMP_FUNC(002C77D0) { decomp::Field_CharEvent(ctx); }
DECOMP_FUNC(002C9620) { decomp::CameraShake_Start(ctx); }
DECOMP_FUNC(002CD020) { decomp::CL_ClearState(ctx); }
DECOMP_FUNC(002EE600) { decomp::Scn_LoadZoneData(ctx); }
DECOMP_FUNC(002F0A50) { decomp::CL_StartHunkUsers(ctx); }
