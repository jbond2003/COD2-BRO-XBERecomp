// renderer/tr_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// R_LinkEntityToCell (00236DC0)
// R_LinkEntityToCell: an entity (`ent`, its key `key`) put on a cell's entity list (+0x34; an 8-byte node from the
// pool 0x0095f6d4 by 0x44850: the key, the next) unless it is already first there
void R_LinkEntityToCell(X86Context& c) {
    c.eax = R32(c.eax + 0x100u);  // 00236DC0 mov eax, [eax+0x100]
    c.edx = R32(c.eax + 0x18u);  // 00236DC6 mov edx, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 00236DC9 add eax, 0x18
    if (c.ecx >= c.edx) {  // 00236DCE jb 0x00236DD2
        c.ecx = 0u;  // 00236DD0 xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x4u);  // 00236DD2 mov edx, [eax+0x04]
    Push(c, c.esi);  // 00236DD5 push esi
    c.esi = c.ecx + c.ecx * 4;  // 00236DD6 lea esi, [ecx+ecx*4]
    c.esi = c.esi << 4u;  // 00236DD9 shl esi, 0x04
    c.eax = R32(c.esi + c.edx * 1 + 0x34u);  // 00236DDC mov eax, [esi+edx*1+0x34]
    c.esi = c.esi + c.edx;  // 00236DE0 add esi, edx
    if (c.eax != 0) {  // 00236DE4 jz 0x00236DEA
        if (R32(c.eax) == c.edi) goto loc_00236E04;  // 00236DE8 jz 0x00236E04
    }
    c.ecx = R32(0x95F6D4u);  // 00236DEA mov ecx, [0x0095F6D4]
    Push(c, 0x0u);  // 00236DF0 push 0x00
    Push(c, 0x8u);  // 00236DF2 push 0x08
    CallAt(c, 0x00044850, 0x00236DF9);  // 00236DF4 call 0x00044850
    W32(c.eax, c.edi);  // 00236DF9 mov [eax], edi
    c.ecx = R32(c.esi + 0x34u);  // 00236DFB mov ecx, [esi+0x34]
    W32(c.eax + 0x4u, c.ecx);  // 00236DFE mov [eax+0x04], ecx
    W32(c.esi + 0x34u, c.eax);  // 00236E01 mov [esi+0x34], eax
loc_00236E04:
    c.esi = Pop(c);  // 00236E04 pop esi
    return Ret(c);  // 00236E05 ret
}

// R_RotateForEntity (00237120)
// R_RotateForEntity: an entity's (eax) orientation (esi): its origin (+0xbc) and axis (+0x94), the model matrix
// (+0x3c) its matrix times the view's (edi, its world orientation's matrix at +0xb8), and the view origin (+0x30) the
// view's origin (edi +0) in the entity's axis
void R_RotateForEntity(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 00237120 sub esp, 0x40
    c.ecx = R32(c.eax + 0xBCu);  // 00237123 mov ecx, [eax+0xBC]
    W32(c.esi, c.ecx);  // 00237129 mov [esi], ecx
    c.edx = R32(c.eax + 0xC0u);  // 0023712B mov edx, [eax+0xC0]
    W32(c.esi + 0x4u, c.edx);  // 00237131 mov [esi+0x04], edx
    c.ecx = R32(c.eax + 0xC4u);  // 00237134 mov ecx, [eax+0xC4]
    W32(c.esi + 0x8u, c.ecx);  // 0023713A mov [esi+0x08], ecx
    c.edx = R32(c.eax + 0x94u);  // 0023713D mov edx, [eax+0x94]
    W32(c.esi + 0xCu, c.edx);  // 00237143 mov [esi+0x0C], edx
    c.ecx = R32(c.eax + 0x98u);  // 00237146 mov ecx, [eax+0x98]
    LoadSS(c, 1, R32(c.esi + 0xCu));  // 0023714C movss xmm1, dword ptr [esi+0x0C]
    W32(c.esi + 0x10u, c.ecx);  // 00237151 mov [esi+0x10], ecx
    c.edx = R32(c.eax + 0x9Cu);  // 00237154 mov edx, [eax+0x9C]
    W32(c.esi + 0x14u, c.edx);  // 0023715A mov [esi+0x14], edx
    c.ecx = R32(c.eax + 0xA0u);  // 0023715D mov ecx, [eax+0xA0]
    W32(c.esi + 0x18u, c.ecx);  // 00237163 mov [esi+0x18], ecx
    c.edx = R32(c.eax + 0xA4u);  // 00237166 mov edx, [eax+0xA4]
    W32(c.esi + 0x1Cu, c.edx);  // 0023716C mov [esi+0x1C], edx
    c.ecx = R32(c.eax + 0xA8u);  // 0023716F mov ecx, [eax+0xA8]
    W32(c.esp, c.xmm[1].u[0]);  // 00237175 movss [esp], xmm1
    LoadSS(c, 1, R32(c.esi + 0x18u));  // 0023717A movss xmm1, dword ptr [esi+0x18]
    W32(c.esi + 0x20u, c.ecx);  // 0023717F mov [esi+0x20], ecx
    c.edx = R32(c.eax + 0xACu);  // 00237182 mov edx, [eax+0xAC]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00237188 movss [esp+0x10], xmm1
    W32(c.esi + 0x24u, c.edx);  // 0023718E mov [esi+0x24], edx
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 00237191 movss xmm1, dword ptr [esi+0x24]
    c.ecx = R32(c.eax + 0xB0u);  // 00237196 mov ecx, [eax+0xB0]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0023719C movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esi));  // 002371A2 movss xmm1, dword ptr [esi]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002371A6 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.esi + 0x10u));  // 002371AC movss xmm1, dword ptr [esi+0x10]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002371B1 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.esi + 0x1Cu));  // 002371B7 movss xmm1, dword ptr [esi+0x1C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002371BC movss [esp+0x14], xmm1
    W32(c.esi + 0x28u, c.ecx);  // 002371C2 mov [esi+0x28], ecx
    LoadSS(c, 0, R32(c.eax + 0xB4u));  // 002371C5 movss xmm0, dword ptr [eax+0xB4]
    LoadSS(c, 1, R32(c.esi + 0x28u));  // 002371CD movss xmm1, dword ptr [esi+0x28]
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 002371D2 movss [esi+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002371D7 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002371DD movss xmm1, dword ptr [esi+0x04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002371E2 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002371E8 movss xmm0, dword ptr [esi+0x08]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002371ED movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 002371F3 movss xmm1, dword ptr [esi+0x14]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002371F8 movss [esp+0x38], xmm0
    c.xmm[0] = X86Xmm{};  // 002371FE xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00237201 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.esi + 0x20u));  // 00237207 movss xmm1, dword ptr [esi+0x20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023720C movss [esp+0x0C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00237212 movss [esp+0x1C], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00237218 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0023721E movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esi + 0x3Cu;  // 00237226 lea edx, [esi+0x3C]
    c.ecx = c.edi + 0xB8u;  // 00237229 lea ecx, [edi+0xB8]
    c.eax = c.esp;  // 0023722F lea eax, [esp]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00237232 movss [esp+0x18], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00237238 movss [esp+0x3C], xmm0
    CallAt(c, 0x002352C0, 0x00237243);  // 0023723E call 0x002352C0
    LoadSS(c, 0, R32(c.edi));  // 00237243 movss xmm0, dword ptr [edi]
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 00237247 movss xmm2, dword ptr [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 0023724C subss xmm0, [esi]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 00237250 movss xmm1, dword ptr [edi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 00237255 subss xmm2, [esi+0x08]
    LoadSS(c, 3, R32(c.esi + 0xCu));  // 0023725A movss xmm3, dword ptr [esi+0x0C]
    LoadSS(c, 4, R32(c.esi + 0x14u));  // 0023725F movss xmm4, dword ptr [esi+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 00237264 subss xmm1, [esi+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00237269 mulss xmm4, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023726D mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00237271 addss xmm3, xmm4
    c.xmm[4] = c.xmm[1];  // 00237275 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esi + 0x10u));  // 00237278 mulss xmm4, [esi+0x10]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023727D addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0x18u));  // 00237281 movss xmm4, dword ptr [esi+0x18]
    W32(c.esi + 0x30u, c.xmm[3].u[0]);  // 00237286 movss [esi+0x30], xmm3
    LoadSS(c, 3, R32(c.esi + 0x1Cu));  // 0023728B movss xmm3, dword ptr [esi+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00237290 mulss xmm4, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00237294 mulss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00237298 addss xmm3, xmm4
    c.xmm[4] = c.xmm[2];  // 0023729C movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esi + 0x20u));  // 0023729F mulss xmm4, [esi+0x20]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002372A4 addss xmm3, xmm4
    W32(c.esi + 0x34u, c.xmm[3].u[0]);  // 002372A8 movss [esi+0x34], xmm3
    LoadSS(c, 3, R32(c.esi + 0x2Cu));  // 002372AD movss xmm3, dword ptr [esi+0x2C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002372B2 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esi + 0x28u));  // 002372B6 movss xmm2, dword ptr [esi+0x28]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002372BB mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 002372BF movss xmm1, dword ptr [esi+0x24]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002372C4 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002372C8 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002372CC addss xmm3, xmm1
    W32(c.esi + 0x38u, c.xmm[3].u[0]);  // 002372D0 movss [esi+0x38], xmm3
    c.esp = c.esp + 0x40u;  // 002372D5 add esp, 0x40
    return Ret(c);  // 002372D8 ret
}

// R_CheckCvarRange (002374A0): a renderer cvar (esi) checked: warned about and reset to its integer when it must be
// integral (eax) and is not, or to the nearer bound when outside [minimum, maximum] (the float arguments) (in: EAX,
// ESI)
void R_CheckCvarRange(X86Context& c) {
    if (c.eax == 0) goto loc_002374E4;  // 002374A2 jz 0x002374E4
    c.ecx = R32(c.esi + 0x20u);  // 002374A4 mov ecx, [esi+0x20]
    c.eax = uint32_t(sse_cvtt(F(c.esi + 0x1Cu)));  // 002374A7 cvttss2si eax, [esi+0x1C]
    if (c.eax == c.ecx) goto loc_002374E4;  // 002374AE jz 0x002374E4
    x87_push(c, double(F(c.esi + 0x1Cu)));  // 002374B0 fld [esi+0x1C]
    c.ecx = R32(c.esi);  // 002374B3 mov ecx, [esi]
    c.esp = c.esp - 0x8u;  // 002374B5 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002374B8 fstp [esp]
    Push(c, c.ecx);  // 002374BB push ecx
    Push(c, 0x83C4A8u);  // 002374BC push 0x83C4A8
    Push(c, 0x2u);  // 002374C1 push 0x02
    CallAt(c, R32(0x95E630u), 0x002374C9);  // 002374C3 call [0x0095E630]
    c.edx = R32(c.esi + 0x20u);  // 002374C9 mov edx, [esi+0x20]
    Push(c, c.edx);  // 002374CC push edx
    Push(c, 0x8325B8u);  // 002374CD push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002374D7);  // 002374D2 call 0x002A93D0
    Push(c, c.eax);  // 002374D7 push eax
    c.eax = R32(c.esi);  // 002374D8 mov eax, [esi]
    Push(c, c.eax);  // 002374DA push eax
    CallAt(c, R32(0x95E658u), 0x002374E1);  // 002374DB call [0x0095E658]
    c.esp = c.esp + 0x24u;  // 002374E1 add esp, 0x24
loc_002374E4:
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002374E4 movss xmm0, dword ptr [esp+0x04]
    if (c.xmm[0].f[0] > F(c.esi + 0x1Cu)) {  // 002374EE jbe 0x00237538
        x87_push(c, double(F(c.esp + 0x4u)));  // 002374F0 fld [esp+0x04]
        c.ecx = R32(c.esi);  // 002374F4 mov ecx, [esi]
        c.esp = c.esp - 0x10u;  // 002374F6 sub esp, 0x10
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002374F9 fstp [esp+0x08]
        x87_push(c, double(F(c.esi + 0x1Cu)));  // 002374FD fld [esi+0x1C]
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00237500 fstp [esp]
        Push(c, c.ecx);  // 00237503 push ecx
        Push(c, 0x83C47Cu);  // 00237504 push 0x83C47C
        Push(c, 0x2u);  // 00237509 push 0x02
        CallAt(c, R32(0x95E630u), 0x00237511);  // 0023750B call [0x0095E630]
        x87_push(c, double(F(c.esp + 0x20u)));  // 00237511 fld [esp+0x20]
        c.esp = c.esp + 0x14u;  // 00237515 add esp, 0x14
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00237518 fstp [esp]
        Push(c, 0x8325B4u);  // 0023751B push 0x8325B4
        CallAt(c, 0x002A93D0, 0x00237525);  // 00237520 call 0x002A93D0
        c.edx = R32(c.esi);  // 00237525 mov edx, [esi]
        c.esp = c.esp + 0xCu;  // 00237527 add esp, 0x0C
        W32(c.esp + 0x8u, c.eax);  // 0023752A mov [esp+0x08], eax
        W32(c.esp + 0x4u, c.edx);  // 0023752E mov [esp+0x04], edx
        return Jump(c, R32(0x95E658u));  // 00237532 jmp [0x0095E658]
    }
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 00237538 movss xmm0, dword ptr [esi+0x1C]
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00237542 jbe 0x0023758C
        x87_push(c, double(F(c.esp + 0x8u)));  // 00237544 fld [esp+0x08]
        c.eax = R32(c.esi);  // 00237548 mov eax, [esi]
        c.esp = c.esp - 0x10u;  // 0023754A sub esp, 0x10
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0023754D fstp [esp+0x08]
        x87_push(c, double(F(c.esi + 0x1Cu)));  // 00237551 fld [esi+0x1C]
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00237554 fstp [esp]
        Push(c, c.eax);  // 00237557 push eax
        Push(c, 0x83C450u);  // 00237558 push 0x83C450
        Push(c, 0x2u);  // 0023755D push 0x02
        CallAt(c, R32(0x95E630u), 0x00237565);  // 0023755F call [0x0095E630]
        x87_push(c, double(F(c.esp + 0x24u)));  // 00237565 fld [esp+0x24]
        c.esp = c.esp + 0x14u;  // 00237569 add esp, 0x14
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0023756C fstp [esp]
        Push(c, 0x8325B4u);  // 0023756F push 0x8325B4
        CallAt(c, 0x002A93D0, 0x00237579);  // 00237574 call 0x002A93D0
        c.ecx = R32(c.esi);  // 00237579 mov ecx, [esi]
        c.esp = c.esp + 0xCu;  // 0023757B add esp, 0x0C
        W32(c.esp + 0x8u, c.eax);  // 0023757E mov [esp+0x08], eax
        W32(c.esp + 0x4u, c.ecx);  // 00237582 mov [esp+0x04], ecx
        return Jump(c, R32(0x95E658u));  // 00237586 jmp [0x0095E658]
    }
    return Ret(c);  // 0023758C ret
}

// R_DrawPic (00237590)
// a picture at (x, y, w, h) with its shader: the rectangle put in screen space by the call at 0x0095e6b0 (on the
// arguments in place), then drawn whole by RE_StretchPic (0x2360f0). Returns its eax
void R_DrawPic(X86Context& c) {
    c.eax = c.esp + 0x10u;  // 00237590 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00237594 push eax
    c.ecx = c.esp + 0x10u;  // 00237595 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00237599 push ecx
    c.edx = c.esp + 0x10u;  // 0023759A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0023759E push edx
    c.eax = c.esp + 0x10u;  // 0023759F lea eax, [esp+0x10]
    Push(c, c.eax);  // 002375A3 push eax
    CallAt(c, R32(0x95E6B0u), 0x002375AA);  // 002375A4 call [0x0095E6B0]
    c.ecx = R32(c.esp + 0x24u);  // 002375AA mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 002375AE mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 002375B2 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 002375B6 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002375B7 mov ecx, [esp+0x1C]
    Push(c, 0x3F800000u);  // 002375BB push 0x3F800000
    Push(c, 0x3F800000u);  // 002375C0 push 0x3F800000
    Push(c, 0x0u);  // 002375C5 push 0x00
    Push(c, 0x0u);  // 002375C7 push 0x00
    Push(c, c.edx);  // 002375C9 push edx
    c.edx = R32(c.esp + 0x2Cu);  // 002375CA mov edx, [esp+0x2C]
    Push(c, c.eax);  // 002375CE push eax
    Push(c, c.ecx);  // 002375CF push ecx
    Push(c, c.edx);  // 002375D0 push edx
    CallAt(c, 0x002360F0, 0x002375D6);  // 002375D1 call 0x002360F0
    c.esp = c.esp + 0x34u;  // 002375D6 add esp, 0x34
    return Ret(c);  // 002375D9 ret
}

// R_LayoutTextWithIcons (002375E0)
// R_LayoutTextWithIcons: a run of 16-bit characters (high byte the colour code, low byte the character) laid out
// as text in the shared buffer 0x98b5d8 (*out set to it), at most 255 characters (*count clamped): a new colour code
// as "^" and code + '0'; codes 10, 11 and 12 set the colour (rgb, ebx when given) to the low byte times 0x83eb30;
// codes 13, 16, 17 and 18 (an icon) stop it with *next at that character. The text ends after the last character, or
// at a run of spaces it ends in. *count less the characters used; *next 0 when all were. eax whether it stopped; the
// count argument's slot holds the same
void R_LayoutTextWithIcons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002375E0 push ecx
    Push(c, c.ebp);  // 002375E1 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002375E2 mov ebp, [esp+0x10]
    W32(c.eax, 0x98B5D8u);  // 002375E6 mov dword ptr [eax], 0x98B5D8
    ua = R32(c.ebp); ub = 0xFFu;
    Push(c, c.edi);  // 002375F3 push edi
    if (int32_t(ua) > int32_t(ub)) {  // 002375F4 jle 0x002375FD
        W32(c.ebp, 0xFFu);  // 002375F6 mov dword ptr [ebp], 0xFF
    }
    c.ecx = 0u;  // 002375FD xor ecx, ecx
    W8(0x98B5D8u, uint8_t((c.ecx & 0xFF)));  // 002375FF mov byte ptr [0x0098B5D8], cl
    c.edx = R32(c.ebp);  // 00237605 mov edx, [ebp]
    Push(c, c.esi);  // 00237608 push esi
    c.esi = 0u;  // 00237609 xor esi, esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023760B or eax, 0xFFFFFFFF
    c.edi = 0u;  // 0023760E xor edi, edi
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0xCu, 0x7u);  // 00237612 mov dword ptr [esp+0x0C], 0x07
    W32(c.esp + 0x18u, c.ecx);  // 0023761A mov [esp+0x18], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_00237724;  // 0023761E jle 0x00237724
    LoadSS(c, 0, R32(0x83EB30u));  // 00237624 movss xmm0, dword ptr [0x0083EB30]
    // 0023762C lea esp, [esp] (filler)
loc_00237630:
    c.ecx = R32(c.esp + 0x14u);  // 00237630 mov ecx, [esp+0x14]
    SetLow16(c.edx, uint32_t(R16(c.ecx + c.edi * 2)));  // 00237634 mov dx, word ptr [ecx+edi*2]
    c.ecx = (c.edx & 0xFFFF);  // 00237638 movzx ecx, dx
    c.ecx = c.ecx >> 8u;  // 0023763B shr ecx, 0x08
    if (c.ecx != R32(c.esp + 0xCu)) {  // 00237642 jz 0x002376DF
        if (c.ecx == 0xDu) goto loc_0023770C;  // 0023764B jz 0x0023770C
        if (c.ecx == 0x10u) goto loc_0023770C;  // 00237654 jz 0x0023770C
        if (c.ecx == 0x11u) goto loc_0023770C;  // 0023765D jz 0x0023770C
        if (c.ecx == 0x12u) goto loc_0023770C;  // 00237666 jz 0x0023770C
        if (c.ecx == 0xAu) {  // 0023766F jnz 0x0023768D
            if (c.ebx == 0) goto loc_002376FE;  // 00237673 jz 0x002376FE
            c.edx = c.edx & 0xFFu;  // 00237679 and edx, 0xFF
            c.xmm[1].f[0] = float(int32_t(c.edx));  // 0023767F cvtsi2ss xmm1, edx
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00237683 mulss xmm1, xmm0
            W32(c.ebx, c.xmm[1].u[0]);  // 00237687 movss [ebx], xmm1
            goto loc_002376FE;  // 0023768B jmp 0x002376FE
        }
        if (c.ecx == 0xBu) {  // 00237690 jnz 0x002376AB
            if (c.ebx == 0) goto loc_002376FE;  // 00237694 jz 0x002376FE
            c.edx = c.edx & 0xFFu;  // 00237696 and edx, 0xFF
            c.xmm[1].f[0] = float(int32_t(c.edx));  // 0023769C cvtsi2ss xmm1, edx
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002376A0 mulss xmm1, xmm0
            W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 002376A4 movss [ebx+0x04], xmm1
            goto loc_002376FE;  // 002376A9 jmp 0x002376FE
        }
        if (c.ecx == 0xCu) {  // 002376AE jnz 0x002376C9
            if (c.ebx == 0) goto loc_002376FE;  // 002376B2 jz 0x002376FE
            c.edx = c.edx & 0xFFu;  // 002376B4 and edx, 0xFF
            c.xmm[1].f[0] = float(int32_t(c.edx));  // 002376BA cvtsi2ss xmm1, edx
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002376BE mulss xmm1, xmm0
            W32(c.ebx + 0x8u, c.xmm[1].u[0]);  // 002376C2 movss [ebx+0x08], xmm1
            goto loc_002376FE;  // 002376C7 jmp 0x002376FE
        }
        W8(c.esi + 0x98B5D8u, uint8_t(0x5Eu));  // 002376C9 mov byte ptr [esi+0x98B5D8], 0x5E
        W32(c.esp + 0xCu, c.ecx);  // 002376D0 mov [esp+0x0C], ecx
        c.esi = c.esi + 1u;  // 002376D4 inc esi
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x30u);  // 002376D5 add cl, 0x30
        W8(c.esi + 0x98B5D8u, uint8_t((c.ecx & 0xFF)));  // 002376D8 mov byte ptr [esi+0x98B5D8], cl
        c.esi = c.esi + 1u;  // 002376DE inc esi
    }
    c.edx = R32(c.esp + 0x14u);  // 002376DF mov edx, [esp+0x14]
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.edi * 2)));  // 002376E3 mov cl, byte ptr [edx+edi*2]
    ua = (c.ecx & 0xFF); ub = 0x20u;
    W8(c.esi + 0x98B5D8u, uint8_t((c.ecx & 0xFF)));  // 002376E9 mov byte ptr [esi+0x98B5D8], cl
    if (ua == ub) {  // 002376EF jnz 0x002376FA
        if (c.eax != 0xFFFFFFFFu) goto loc_002376FD;  // 002376F4 jnz 0x002376FD
        c.eax = c.esi;  // 002376F6 mov eax, esi
        goto loc_002376FD;  // 002376F8 jmp 0x002376FD
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 002376FA or eax, 0xFFFFFFFF
loc_002376FD:
    c.esi = c.esi + 1u;  // 002376FD inc esi
loc_002376FE:
    c.ecx = R32(c.ebp);  // 002376FE mov ecx, [ebp]
    c.edi = c.edi + 1u;  // 00237701 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00237630;  // 00237704 jl 0x00237630
    goto loc_00237724;  // 0023770A jmp 0x00237724
loc_0023770C:
    c.eax = R32(c.esp + 0x14u);  // 0023770C mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 00237710 mov edx, [esp+0x1C]
    c.ecx = c.eax + c.edi * 2;  // 00237714 lea ecx, [eax+edi*2]
    W32(c.edx, c.ecx);  // 00237717 mov [edx], ecx
    c.eax = c.eax | 0xFFFFFFFFu;  // 00237719 or eax, 0xFFFFFFFF
    W32(c.esp + 0x18u, 0x1u);  // 0023771C mov dword ptr [esp+0x18], 0x01
loc_00237724:
    c.ecx = 0u;  // 00237724 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W8(c.esi + 0x98B5D8u, uint8_t((c.ecx & 0xFF)));  // 00237728 mov byte ptr [esi+0x98B5D8], cl
    c.esi = Pop(c);  // 0023772E pop esi
    if (int32_t(ua) >= int32_t(ub)) {  // 0023772F jl 0x00237737
        W8(c.eax + 0x98B5D8u, uint8_t((c.ecx & 0xFF)));  // 00237731 mov byte ptr [eax+0x98B5D8], cl
    }
    ua = c.edi; ub = R32(c.ebp);
    c.eax = R32(c.esp + 0x18u);  // 0023773A mov eax, [esp+0x18]
    if (ua == ub) {  // 0023773E jnz 0x0023774D
        W32(c.eax, c.ecx);  // 00237740 mov [eax], ecx
        W32(c.ebp, R32(c.ebp) - c.edi);  // 00237742 sub [ebp], edi
        c.eax = R32(c.esp + 0x14u);  // 00237745 mov eax, [esp+0x14]
        c.edi = Pop(c);  // 00237749 pop edi
        c.ebp = Pop(c);  // 0023774A pop ebp
        c.ecx = Pop(c);  // 0023774B pop ecx
        return Ret(c);  // 0023774C ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 0023774D mov ecx, [esp+0x10]
    c.edx = c.ecx + c.edi * 2;  // 00237751 lea edx, [ecx+edi*2]
    W32(c.eax, c.edx);  // 00237754 mov [eax], edx
    W32(c.ebp, R32(c.ebp) - c.edi);  // 00237756 sub [ebp], edi
    c.eax = R32(c.esp + 0x14u);  // 00237759 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 0023775D pop edi
    c.ebp = Pop(c);  // 0023775E pop ebp
    c.ecx = Pop(c);  // 0023775F pop ecx
    return Ret(c);  // 00237760 ret
}

// R_SetupPortalBevels (002377D0)
// R_SetupPortalBevels: the view's model-view-projection (the world orientation's model matrix 0x0095e458 times the
// projection 0x0095e4d4), inverted into 0x0095e318 by 0x294610 (eax the matrix, ecx the out), and stored transposed
// at 0x0095e2d8
void R_SetupPortalBevels(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 002377D0 sub esp, 0x40
    c.ecx = 0u;  // 002377D3 xor ecx, ecx
    goto loc_002377E0;  // 002377D5 jmp 0x002377E0
loc_002377E0:
    c.eax = 0x95E460u;  // 002377E0 mov eax, 0x95E460
    c.edx = c.esp + c.ecx * 1;  // 002377E5 lea edx, [esp+ecx*1]
    goto loc_002377F0;  // 002377E8 jmp 0x002377F0
loc_002377F0:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002377F0 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x95E504u));  // 002377F5 mulss xmm0, [ecx+0x95E504]
    LoadSS(c, 1, R32(c.eax - 0x8u));  // 002377FD movss xmm1, dword ptr [eax-0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x95E4D4u));  // 00237802 mulss xmm1, [ecx+0x95E4D4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023780A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 0023780E movss xmm1, dword ptr [eax-0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x95E4E4u));  // 00237813 mulss xmm1, [ecx+0x95E4E4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023781B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x95E4F4u));  // 0023781F movss xmm1, dword ptr [ecx+0x95E4F4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00237827 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023782B addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 0023782F movss [edx], xmm0
    c.eax = c.eax + 0x10u;  // 00237833 add eax, 0x10
    c.edx = c.edx + 0x10u;  // 00237836 add edx, 0x10
    if (int32_t(c.eax) < int32_t(0x95E4A0u)) goto loc_002377F0;  // 0023783E jl 0x002377F0
    c.ecx = c.ecx + 0x4u;  // 00237840 add ecx, 0x04
    if (int32_t(c.ecx) < int32_t(0x10u)) goto loc_002377E0;  // 00237846 jl 0x002377E0
    c.ecx = 0x95E318u;  // 00237848 mov ecx, 0x95E318
    c.eax = c.esp;  // 0023784D lea eax, [esp]
    CallAt(c, 0x00294610, 0x00237855);  // 00237850 call 0x00294610
    LoadSS(c, 0, R32(c.esp));  // 00237855 movss xmm0, dword ptr [esp]
    W32(0x95E2D8u, c.xmm[0].u[0]);  // 0023785A movss [0x0095E2D8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00237862 movss xmm0, dword ptr [esp+0x10]
    W32(0x95E2DCu, c.xmm[0].u[0]);  // 00237868 movss [0x0095E2DC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00237870 movss xmm0, dword ptr [esp+0x20]
    W32(0x95E2E0u, c.xmm[0].u[0]);  // 00237876 movss [0x0095E2E0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0023787E movss xmm0, dword ptr [esp+0x30]
    W32(0x95E2E4u, c.xmm[0].u[0]);  // 00237884 movss [0x0095E2E4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0023788C movss xmm0, dword ptr [esp+0x04]
    W32(0x95E2E8u, c.xmm[0].u[0]);  // 00237892 movss [0x0095E2E8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0023789A movss xmm0, dword ptr [esp+0x14]
    W32(0x95E2ECu, c.xmm[0].u[0]);  // 002378A0 movss [0x0095E2EC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002378A8 movss xmm0, dword ptr [esp+0x24]
    W32(0x95E2F0u, c.xmm[0].u[0]);  // 002378AE movss [0x0095E2F0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002378B6 movss xmm0, dword ptr [esp+0x34]
    W32(0x95E2F4u, c.xmm[0].u[0]);  // 002378BC movss [0x0095E2F4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002378C4 movss xmm0, dword ptr [esp+0x08]
    W32(0x95E2F8u, c.xmm[0].u[0]);  // 002378CA movss [0x0095E2F8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002378D2 movss xmm0, dword ptr [esp+0x18]
    W32(0x95E2FCu, c.xmm[0].u[0]);  // 002378D8 movss [0x0095E2FC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002378E0 movss xmm0, dword ptr [esp+0x28]
    W32(0x95E300u, c.xmm[0].u[0]);  // 002378E6 movss [0x0095E300], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002378EE movss xmm0, dword ptr [esp+0x38]
    W32(0x95E304u, c.xmm[0].u[0]);  // 002378F4 movss [0x0095E304], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002378FC movss xmm0, dword ptr [esp+0x0C]
    W32(0x95E308u, c.xmm[0].u[0]);  // 00237902 movss [0x0095E308], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0023790A movss xmm0, dword ptr [esp+0x1C]
    W32(0x95E30Cu, c.xmm[0].u[0]);  // 00237910 movss [0x0095E30C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00237918 movss xmm0, dword ptr [esp+0x2C]
    W32(0x95E310u, c.xmm[0].u[0]);  // 0023791E movss [0x0095E310], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00237926 movss xmm0, dword ptr [esp+0x3C]
    W32(0x95E314u, c.xmm[0].u[0]);  // 0023792C movss [0x0095E314], xmm0
    c.esp = c.esp + 0x40u;  // 00237934 add esp, 0x40
    return Ret(c);  // 00237937 ret
}

// R_EntityLodDistance (00238750)
// an entity's level of detail distance: its distance from the view origin (0x0095e3a0) scaled by the LOD scale and
// bias (0x0095e4d0, 0x0095e4cc), divided by the entity's own scale (+0x38) unless that is 0; x87 at the game's
// precision, the distance through the C library's square root. `flags` the ah lahf leaves from the scale's compare,
// `eax` the square root's
void R_EntityLodDistance(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;  // 00238750 sub esp, 0x10
    x87_push(c, double(F(0x95E3A0u)));  // 00238753 fld [0x0095E3A0]
    { uint32_t ea = (uint32_t)(c.esi + 0x3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00238759 fsub [esi+0x3C]
    FstpF(c, c.esp + 0x4u);  // 0023875C fstp [esp+0x04]
    x87_push(c, double(F(0x95E3A4u)));  // 00238760 fld [0x0095E3A4]
    { uint32_t ea = (uint32_t)(c.esi + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00238766 fsub [esi+0x40]
    FstpF(c, c.esp + 0x8u);  // 00238769 fstp [esp+0x08]
    x87_push(c, double(F(0x95E3A8u)));  // 0023876D fld [0x0095E3A8]
    { uint32_t ea = (uint32_t)(c.esi + 0x44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00238773 fsub [esi+0x44]
    FstpF(c, c.esp + 0xCu);  // 00238776 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0023877A fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023877E fmul [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00238782 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00238786 fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0023878A faddp st1, st0
    x87_push(c, double(F(c.esp + 0x4u)));  // 0023878C fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00238790 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00238794 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x0023879B);  // 00238796 call 0x0033ACF4
    FstpF(c, c.esp);  // 0023879B fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0023879E fld [esp]
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 002387A1 movss xmm0, dword ptr [esi+0x38]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    FstpF(c, c.esp);  // 002387AD fstp [esp]
    x87_push(c, double(F(0x95E4D0u)));  // 002387B0 fld [0x0095E4D0]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002387B6 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002387BA fmul [esp]
    { uint32_t ea = (uint32_t)(0x95E4CCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002387BD fadd [0x0095E4CC]
    FstpF(c, c.esp);  // 002387C3 fstp [esp]
    LoadSS(c, 0, R32(c.esp));  // 002387C6 movss xmm0, dword ptr [esp]
    if (EvenParity(ua & ub)) {  // 002387CB jnp 0x002387D2
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x38u);  // 002387CD divss xmm0, [esi+0x38]
    }
    c.esp = c.esp + 0x10u;  // 002387D2 add esp, 0x10
    return Ret(c);  // 002387D5 ret
}

// R_SetupEntityOrientation (00238880)
// an entity's orientation: the model types 0, 1 and 2 (+0x80) get it worked out by R_RotateForEntity (0x237120:
// eax the entity, esi the out, edi the view); any other has the view's own (0x7c bytes at +0x7c) copied. Returns
// the eax R_RotateForEntity leaves, the entity after a copy
void R_SetupEntityOrientation(X86Context& c) {
    Push(c, c.esi);  // 00238880 push esi
    Push(c, c.edi);  // 00238881 push edi
    c.edi = c.ecx;  // 00238882 mov edi, ecx
    c.ecx = R32(c.eax + 0x80u);  // 00238884 mov ecx, [eax+0x80]
    if (c.ecx == 0x1u) goto loc_002388A7;  // 0023888D jz 0x002388A7
    if (c.ecx == 0x2u) goto loc_002388A7;  // 00238892 jz 0x002388A7
    if (c.ecx == 0) goto loc_002388A7;  // 00238896 jz 0x002388A7
    c.esi = c.edi + 0x7Cu;  // 00238898 lea esi, [edi+0x7C]
    c.ecx = 0x1Fu;  // 0023889B mov ecx, 0x1F
    c.edi = c.edx;  // 002388A0 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002388A2 rep movsd
    c.edi = Pop(c);  // 002388A4 pop edi
    c.esi = Pop(c);  // 002388A5 pop esi
    return Ret(c);  // 002388A6 ret
loc_002388A7:
    c.esi = c.edx;  // 002388A7 mov esi, edx
    CallAt(c, 0x00237120, 0x002388AE);  // 002388A9 call 0x00237120
    c.edi = Pop(c);  // 002388AE pop edi
    c.esi = Pop(c);  // 002388AF pop esi
    return Ret(c);  // 002388B0 ret
}

// R_AddCellEntities (00238AE0)
// R_AddCellEntities: each entity this frame links to the cell (+0x38, linked through +0x1c; +4 the link's bounds)
// still waiting (its +0xec set) that is inside the portal planes (count given) and the view's two planes
// (0x95e2c4, and 0x95e2c8 when there is one) is taken: its flag cleared and its cell index set (+0xf0). A plane is
// 0x14 bytes: the normal, the distance, three bytes choosing each corner's bound
void R_AddCellEntities(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00238AE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00238AE4 push esi
    c.esi = R32(c.eax + 0x38u);  // 00238AE5 mov esi, [eax+0x38]
    if (c.esi == 0) goto loc_00238C46;  // 00238AEA jz 0x00238C46
    Push(c, c.ebx);  // 00238AF0 push ebx
    Push(c, c.ebp);  // 00238AF1 push ebp
    c.ebp = R32(0x95E2C4u);  // 00238AF2 mov ebp, [0x0095E2C4]
    Push(c, c.edi);  // 00238AF8 push edi
    c.edi = R32(0x95E2C8u);  // 00238AF9 mov edi, [0x0095E2C8]
loc_00238B00:
    c.edx = R32(c.esi);  // 00238B00 mov edx, [esi]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xECu)));  // 00238B02 mov al, byte ptr [edx+0xEC]
    if ((c.eax & 0xFF) == 0) goto loc_00238C38;  // 00238B0A jz 0x00238C38
    c.eax = R32(c.esp + 0x1Cu);  // 00238B10 mov eax, [esp+0x1C]
    c.ecx = 0u;  // 00238B14 xor ecx, ecx
    if (int32_t(c.eax) <= 0) goto loc_00238B6F;  // 00238B18 jle 0x00238B6F
    c.eax = R32(c.esp + 0x18u);  // 00238B1A mov eax, [esp+0x18]
    c.eax = c.eax + 0x8u;  // 00238B1E add eax, 0x08
loc_00238B21:
    c.ebx = uint32_t(R8(c.eax + 0x8u));  // 00238B21 movzx ebx, byte ptr [eax+0x08]
    LoadSS(c, 0, R32(c.ebx + c.esi * 1 + 0x4u));  // 00238B25 movss xmm0, dword ptr [ebx+esi*1+0x04]
    c.ebx = uint32_t(R8(c.eax + 0x9u));  // 00238B2B movzx ebx, byte ptr [eax+0x09]
    LoadSS(c, 1, R32(c.ebx + c.esi * 1 + 0x4u));  // 00238B2F movss xmm1, dword ptr [ebx+esi*1+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 00238B35 mulss xmm1, [eax-0x04]
    c.ebx = uint32_t(R8(c.eax + 0xAu));  // 00238B3A movzx ebx, byte ptr [eax+0x0A]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x8u));  // 00238B3E mulss xmm0, [eax-0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238B43 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebx + c.esi * 1 + 0x4u));  // 00238B47 movss xmm1, dword ptr [ebx+esi*1+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00238B4D mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238B51 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00238B55 movss xmm1, dword ptr [eax+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00238C38;  // 00238B5D jnbe 0x00238C38
    c.ebx = R32(c.esp + 0x1Cu);  // 00238B63 mov ebx, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 00238B67 inc ecx
    c.eax = c.eax + 0x14u;  // 00238B68 add eax, 0x14
    if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_00238B21;  // 00238B6D jl 0x00238B21
loc_00238B6F:
    c.ecx = uint32_t(R8(c.ebp + 0x12u));  // 00238B6F movzx ecx, byte ptr [ebp+0x12]
    c.eax = uint32_t(R8(c.ebp + 0x11u));  // 00238B73 movzx eax, byte ptr [ebp+0x11]
    LoadSS(c, 0, R32(c.ecx + c.esi * 1 + 0x4u));  // 00238B77 movss xmm0, dword ptr [ecx+esi*1+0x04]
    c.ecx = uint32_t(R8(c.ebp + 0x10u));  // 00238B7D movzx ecx, byte ptr [ebp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0x8u));  // 00238B81 mulss xmm0, [ebp+0x08]
    LoadSS(c, 1, R32(c.eax + c.esi * 1 + 0x4u));  // 00238B86 movss xmm1, dword ptr [eax+esi*1+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp + 0x4u));  // 00238B8C mulss xmm1, [ebp+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238B91 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + c.esi * 1 + 0x4u));  // 00238B95 movss xmm1, dword ptr [ecx+esi*1+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp));  // 00238B9B mulss xmm1, [ebp]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238BA0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 00238BA4 movss xmm1, dword ptr [ebp+0x0C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00238C38;  // 00238BAC jnbe 0x00238C38
    if (c.edi != 0) {  // 00238BB4 jz 0x00238BF4
        c.eax = uint32_t(R8(c.edi + 0x12u));  // 00238BB6 movzx eax, byte ptr [edi+0x12]
        c.ecx = uint32_t(R8(c.edi + 0x11u));  // 00238BBA movzx ecx, byte ptr [edi+0x11]
        LoadSS(c, 0, R32(c.eax + c.esi * 1 + 0x4u));  // 00238BBE movss xmm0, dword ptr [eax+esi*1+0x04]
        c.eax = uint32_t(R8(c.edi + 0x10u));  // 00238BC4 movzx eax, byte ptr [edi+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 00238BC8 mulss xmm0, [edi+0x08]
        LoadSS(c, 1, R32(c.ecx + c.esi * 1 + 0x4u));  // 00238BCD movss xmm1, dword ptr [ecx+esi*1+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x4u));  // 00238BD3 mulss xmm1, [edi+0x04]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238BD8 addss xmm0, xmm1
        LoadSS(c, 1, R32(c.eax + c.esi * 1 + 0x4u));  // 00238BDC movss xmm1, dword ptr [eax+esi*1+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi));  // 00238BE2 mulss xmm1, [edi]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238BE6 addss xmm0, xmm1
        LoadSS(c, 1, R32(c.edi + 0xCu));  // 00238BEA movss xmm1, dword ptr [edi+0x0C]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00238C38;  // 00238BF2 jnbe 0x00238C38
    }
    W8(c.edx + 0xECu, uint8_t(0x0u));  // 00238BF4 mov byte ptr [edx+0xEC], 0x00
    c.ecx = R32(0x95E608u);  // 00238BFB mov ecx, [0x0095E608]
    c.eax = R32(c.ecx + 0x100u);  // 00238C01 mov eax, [ecx+0x100]
    c.ebp = R32(c.eax + 0x1Cu);  // 00238C07 mov ebp, [eax+0x1C]
    c.ecx = R32(c.esp + 0x14u);  // 00238C0A mov ecx, [esp+0x14]
    c.eax = c.eax + 0x18u;  // 00238C0E add eax, 0x18
    c.ecx = c.ecx - c.ebp;  // 00238C11 sub ecx, ebp
    c.eax = 0x66666667u;  // 00238C13 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00238C18 imul ecx
    c.ecx = R32(c.esi);  // 00238C1A mov ecx, [esi]
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00238C1C sar edx, 0x05
    c.eax = c.edx;  // 00238C1F mov eax, edx
    c.eax = c.eax >> 31u;  // 00238C21 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00238C24 add eax, edx
    W32(c.ecx + 0xF0u, c.eax);  // 00238C26 mov [ecx+0xF0], eax
    c.edi = R32(0x95E2C8u);  // 00238C2C mov edi, [0x0095E2C8]
    c.ebp = R32(0x95E2C4u);  // 00238C32 mov ebp, [0x0095E2C4]
loc_00238C38:
    c.esi = R32(c.esi + 0x1Cu);  // 00238C38 mov esi, [esi+0x1C]
    if (c.esi != 0) goto loc_00238B00;  // 00238C3D jnz 0x00238B00
    c.edi = Pop(c);  // 00238C43 pop edi
    c.ebp = Pop(c);  // 00238C44 pop ebp
    c.ebx = Pop(c);  // 00238C45 pop ebx
loc_00238C46:
    c.esi = Pop(c);  // 00238C46 pop esi
    return Ret(c);  // 00238C47 ret
}

// R_DrawFilledRect (0023B230)
// a filled rectangle drawn with a shader: a quad built in the game's frame (nglInitQuad, its texture the shader,
// corners (x0, y0) and (x1, y1), the color A8R8G8B8 from the four floats at `color` times 255 through _ftol) added to
// the current scene (nglListAddQuad). Returns its eax
void R_DrawFilledRect(X86Context& c) {
    c.esp = c.esp - 0x64u;  // 0023B230 sub esp, 0x64
    c.eax = c.esp;  // 0023B233 lea eax, [esp]
    Push(c, c.edi);  // 0023B236 push edi
    Push(c, c.eax);  // 0023B237 push eax
    CallAt(c, 0x0005DDB0, 0x0023B23D);  // 0023B238 call 0x0005DDB0
    c.ecx = R32(c.esp + 0x80u);  // 0023B23D mov ecx, [esp+0x80]
    Push(c, c.ecx);  // 0023B244 push ecx
    c.edx = c.esp + 0xCu;  // 0023B245 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0023B249 push edx
    CallAt(c, 0x0005DF20, 0x0023B24F);  // 0023B24A call 0x0005DF20
    c.eax = R32(c.esp + 0x84u);  // 0023B24F mov eax, [esp+0x84]
    c.ecx = R32(c.esp + 0x80u);  // 0023B256 mov ecx, [esp+0x80]
    c.edx = R32(c.esp + 0x7Cu);  // 0023B25D mov edx, [esp+0x7C]
    Push(c, c.eax);  // 0023B261 push eax
    c.eax = R32(c.esp + 0x7Cu);  // 0023B262 mov eax, [esp+0x7C]
    Push(c, c.ecx);  // 0023B266 push ecx
    Push(c, c.edx);  // 0023B267 push edx
    Push(c, c.eax);  // 0023B268 push eax
    c.ecx = c.esp + 0x20u;  // 0023B269 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0023B26D push ecx
    CallAt(c, 0x0005DED0, 0x0023B273);  // 0023B26E call 0x0005DED0
    x87_push(c, double(F(c.esi + 0xCu)));  // 0023B273 fld [esi+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023B276 fmul [0x0083EB8C]
    CallAt(c, 0x001F0BF4, 0x0023B281);  // 0023B27C call 0x001F0BF4
    x87_push(c, double(F(c.esi)));  // 0023B281 fld [esi]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023B283 fmul [0x0083EB8C]
    c.edi = c.eax;  // 0023B289 mov edi, eax
    c.edi = c.edi << 8u;  // 0023B28B shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0023B293);  // 0023B28E call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x4u)));  // 0023B293 fld [esi+0x04]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023B296 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 0023B29C or edi, eax
    c.edi = c.edi << 8u;  // 0023B29E shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0023B2A6);  // 0023B2A1 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x8u)));  // 0023B2A6 fld [esi+0x08]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023B2A9 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 0023B2AF or edi, eax
    c.edi = c.edi << 8u;  // 0023B2B1 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0023B2B9);  // 0023B2B4 call 0x001F0BF4
    c.edi = c.edi | c.eax;  // 0023B2B9 or edi, eax
    c.edx = c.esp + 0x24u;  // 0023B2BB lea edx, [esp+0x24]
    Push(c, c.edi);  // 0023B2BF push edi
    Push(c, c.edx);  // 0023B2C0 push edx
    CallAt(c, 0x0005DEB0, 0x0023B2C6);  // 0023B2C1 call 0x0005DEB0
    c.eax = c.esp + 0x2Cu;  // 0023B2C6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0023B2CA push eax
    CallAt(c, 0x0005E270, 0x0023B2D0);  // 0023B2CB call 0x0005E270
    c.esp = c.esp + 0x2Cu;  // 0023B2D0 add esp, 0x2C
    c.edi = Pop(c);  // 0023B2D3 pop edi
    c.esp = c.esp + 0x64u;  // 0023B2D4 add esp, 0x64
    return Ret(c);  // 0023B2D7 ret
}

// R_SetInstanceColor (0023B2E0)
// an instance's color (four floats, or none) put in the frame's scratch memory (0x009025a8, 16-aligned) and its slot
// (0x00902908) marked in the instance's state (+0: a mask at +0, the slots' pointers from +8). Returns the copy (0
// when the scratch pointer was 0); `state` the state as read again for the slot's store
void R_SetInstanceColor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0023B2E0 push ebp
    c.ebp = c.esp;  // 0023B2E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023B2E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0023B2E6 sub esp, 0x18
    c.eax = R32(0x9025A8u);  // 0023B2E9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0023B2EE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0023B2F1 and eax, 0xFFFFFFF0
    ua = c.eax;
    Push(c, c.ebx);  // 0023B2F4 push ebx
    c.edx = c.eax + 0x10u;  // 0023B2F5 lea edx, [eax+0x10]
    Push(c, c.edi);  // 0023B2F8 push edi
    W32(0x9025A8u, c.edx);  // 0023B2F9 mov [0x009025A8], edx
    if (ua != 0) {  // 0023B2FF jz 0x0023B336
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0023B301 movss xmm0, dword ptr [ecx+0x0C]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0023B306 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x8u));  // 0023B30C movss xmm0, dword ptr [ecx+0x08]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0023B311 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x4u));  // 0023B317 movss xmm0, dword ptr [ecx+0x04]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0023B31C movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.ecx));  // 0023B322 movss xmm0, dword ptr [ecx]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0023B326 movss [esp+0x10], xmm0
        c.xmm[0] = M128(c.esp + 0x10u);  // 0023B32C movaps xmm0, [esp+0x10]
        M128(c.eax) = c.xmm[0];  // 0023B331 movaps [eax], xmm0
        goto loc_0023B338;  // 0023B334 jmp 0x0023B338
    }
    c.eax = 0u;  // 0023B336 xor eax, eax
loc_0023B338:
    c.edx = R32(c.esi);  // 0023B338 mov edx, [esi]
    c.ecx = R32(0x902908u);  // 0023B33A mov ecx, [0x00902908]
    c.ebx = R32(c.edx);  // 0023B340 mov ebx, [edx]
    c.edi = 0x1u;  // 0023B342 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0023B347 shl edi, cl
    c.ebx = c.ebx | c.edi;  // 0023B349 or ebx, edi
    c.edi = R32(c.edx + 0x4u);  // 0023B34B mov edi, [edx+0x04]
    W32(c.edx, c.ebx);  // 0023B34E mov [edx], ebx
    W32(c.edx + 0x4u, c.edi);  // 0023B350 mov [edx+0x04], edi
    c.edx = R32(c.esi);  // 0023B353 mov edx, [esi]
    c.edi = Pop(c);  // 0023B355 pop edi
    W32(c.edx + c.ecx * 4 + 0x8u, c.eax);  // 0023B356 mov [edx+ecx*4+0x08], eax
    c.ebx = Pop(c);  // 0023B35A pop ebx
    c.esp = c.ebp;  // 0023B35B mov esp, ebp
    c.ebp = Pop(c);  // 0023B35D pop ebp
    return Ret(c);  // 0023B35E ret
}

// R_AddCellEntityLink (0023BA90)
// R_AddCellEntityLink: an entity added to a cell's (edi) links for this frame (+0x38; 32-byte links from 0x0095e2d0,
// at most 0x100, their count 0x0095e2d4: the entity, mins, maxs, the next), or its link's bounds grown to take in
// mins (ecx) and maxs (edx). Past the limit, the assert 0x42460. Returns the link (eax)
void R_AddCellEntityLink(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0023BA90 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0023BA91 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0023BA95 push esi
    c.esi = R32(0x95E2D4u);  // 0023BA96 mov esi, [0x0095E2D4]
    if (int32_t(c.esi) >= int32_t(0x100u)) {  // 0023BAA2 jl 0x0023BAAB
        c.esi = Pop(c);  // 0023BAA4 pop esi
        c.ebx = Pop(c);  // 0023BAA5 pop ebx
        return Jump(c, 0x00042460);  // 0023BAA6 jmp 0x00042460
    }
    c.eax = R32(c.edi + 0x38u);  // 0023BAAB mov eax, [edi+0x38]
    ua = c.eax;
    Push(c, c.ebp);  // 0023BAB0 push ebp
    if (ua == 0) goto loc_0023BABE;  // 0023BAB1 jz 0x0023BABE
loc_0023BAB3:
    if (R32(c.eax) == c.ebx) goto loc_0023BB03;  // 0023BAB5 jz 0x0023BB03
    c.eax = R32(c.eax + 0x1Cu);  // 0023BAB7 mov eax, [eax+0x1C]
    if (c.eax != 0) goto loc_0023BAB3;  // 0023BABC jnz 0x0023BAB3
loc_0023BABE:
    c.ebp = R32(0x95E2D0u);  // 0023BABE mov ebp, [0x0095E2D0]
    c.eax = c.esi;  // 0023BAC4 mov eax, esi
    c.eax = c.eax << 5u;  // 0023BAC6 shl eax, 0x05
    c.eax = c.eax + c.ebp;  // 0023BAC9 add eax, ebp
    c.esi = c.esi + 1u;  // 0023BACB inc esi
    W32(0x95E2D4u, c.esi);  // 0023BACC mov [0x0095E2D4], esi
    W32(c.eax, c.ebx);  // 0023BAD2 mov [eax], ebx
    c.esi = R32(c.ecx);  // 0023BAD4 mov esi, [ecx]
    W32(c.eax + 0x4u, c.esi);  // 0023BAD6 mov [eax+0x04], esi
    c.esi = R32(c.ecx + 0x4u);  // 0023BAD9 mov esi, [ecx+0x04]
    W32(c.eax + 0x8u, c.esi);  // 0023BADC mov [eax+0x08], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0023BADF mov ecx, [ecx+0x08]
    W32(c.eax + 0xCu, c.ecx);  // 0023BAE2 mov [eax+0x0C], ecx
    c.ecx = R32(c.edx);  // 0023BAE5 mov ecx, [edx]
    W32(c.eax + 0x10u, c.ecx);  // 0023BAE7 mov [eax+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0023BAEA mov ecx, [edx+0x04]
    W32(c.eax + 0x14u, c.ecx);  // 0023BAED mov [eax+0x14], ecx
    c.edx = R32(c.edx + 0x8u);  // 0023BAF0 mov edx, [edx+0x08]
    W32(c.eax + 0x18u, c.edx);  // 0023BAF3 mov [eax+0x18], edx
    c.ecx = R32(c.edi + 0x38u);  // 0023BAF6 mov ecx, [edi+0x38]
    W32(c.eax + 0x1Cu, c.ecx);  // 0023BAF9 mov [eax+0x1C], ecx
    W32(c.edi + 0x38u, c.eax);  // 0023BAFC mov [edi+0x38], eax
loc_0023BAFF:
    c.ebp = Pop(c);  // 0023BAFF pop ebp
    c.esi = Pop(c);  // 0023BB00 pop esi
    c.ebx = Pop(c);  // 0023BB01 pop ebx
    return Ret(c);  // 0023BB02 ret
loc_0023BB03:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023BB03 movss xmm0, dword ptr [eax+0x04]
    if (c.xmm[0].f[0] > F(c.ecx)) {  // 0023BB0B jbe 0x0023BB12
        c.esi = R32(c.ecx);  // 0023BB0D mov esi, [ecx]
        W32(c.eax + 0x4u, c.esi);  // 0023BB0F mov [eax+0x04], esi
    }
    LoadSS(c, 0, R32(c.edx));  // 0023BB12 movss xmm0, dword ptr [edx]
    if (c.xmm[0].f[0] > F(c.eax + 0x10u)) {  // 0023BB1A jbe 0x0023BB21
        c.esi = R32(c.edx);  // 0023BB1C mov esi, [edx]
        W32(c.eax + 0x10u, c.esi);  // 0023BB1E mov [eax+0x10], esi
    }
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023BB21 movss xmm0, dword ptr [eax+0x08]
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {  // 0023BB2A jbe 0x0023BB32
        c.esi = R32(c.ecx + 0x4u);  // 0023BB2C mov esi, [ecx+0x04]
        W32(c.eax + 0x8u, c.esi);  // 0023BB2F mov [eax+0x08], esi
    }
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 0023BB32 movss xmm0, dword ptr [edx+0x04]
    if (c.xmm[0].f[0] > F(c.eax + 0x14u)) {  // 0023BB3B jbe 0x0023BB43
        c.esi = R32(c.edx + 0x4u);  // 0023BB3D mov esi, [edx+0x04]
        W32(c.eax + 0x14u, c.esi);  // 0023BB40 mov [eax+0x14], esi
    }
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0023BB43 movss xmm0, dword ptr [eax+0x0C]
    if (c.xmm[0].f[0] > F(c.ecx + 0x8u)) {  // 0023BB4C jbe 0x0023BB54
        c.ecx = R32(c.ecx + 0x8u);  // 0023BB4E mov ecx, [ecx+0x08]
        W32(c.eax + 0xCu, c.ecx);  // 0023BB51 mov [eax+0x0C], ecx
    }
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 0023BB54 movss xmm0, dword ptr [edx+0x08]
    if (!(c.xmm[0].f[0] > F(c.eax + 0x18u))) goto loc_0023BAFF;  // 0023BB5D jbe 0x0023BAFF
    c.edx = R32(c.edx + 0x8u);  // 0023BB5F mov edx, [edx+0x08]
    c.ebp = Pop(c);  // 0023BB62 pop ebp
    c.esi = Pop(c);  // 0023BB63 pop esi
    W32(c.eax + 0x18u, c.edx);  // 0023BB64 mov [eax+0x18], edx
    c.ebx = Pop(c);  // 0023BB67 pop ebx
    return Ret(c);  // 0023BB68 ret
}

// R_DrawTextWithShadow (0023BF30)
// R_DrawTextWithShadow: text at (x, y) in the default font (0x82d248; none for fonts 7 and 8), first black with the
// colour's alpha, then in the colour (eax, r g b a floats), each byte the colour times 255 through _ftol. The x
// position as a float goes through the y argument's slot, as the game's code leaves it there
void R_DrawTextWithShadow(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0023BF30 sub esp, 0x14
    Push(c, c.ebx);  // 0023BF33 push ebx
    Push(c, c.ebp);  // 0023BF34 push ebp
    Push(c, c.esi);  // 0023BF35 push esi
    Push(c, c.edi);  // 0023BF36 push edi
    c.esi = c.eax;  // 0023BF37 mov esi, eax
    Push(c, 0x0u);  // 0023BF39 push 0x00
    c.eax = 0x82D248u;  // 0023BF3B mov eax, 0x82D248
    CallAt(c, 0x0030F2B0, 0x0023BF45);  // 0023BF40 call 0x0030F2B0
    if (c.eax == 0x7u) goto loc_0023BF58;  // 0023BF48 jz 0x0023BF58
    if (c.eax == 0x8u) goto loc_0023BF58;  // 0023BF4D jz 0x0023BF58
    c.ebx = R32(c.eax * 4 + 0x95F8D4u);  // 0023BF4F mov ebx, [eax*4+0x95F8D4]
    goto loc_0023BF5A;  // 0023BF56 jmp 0x0023BF5A
loc_0023BF58:
    c.ebx = 0u;  // 0023BF58 xor ebx, ebx
loc_0023BF5A:
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0023BF5A fild [esp+0x30]
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 0023BF5E movss xmm0, dword ptr [esi+0x0C]
    c.edi = R32(c.esp + 0x38u);  // 0023BF63 mov edi, [esp+0x38]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0023BF67 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esi));  // 0023BF6D movss xmm0, dword ptr [esi]
    FstpF(c, c.esp + 0x10u);  // 0023BF71 fstp [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0023BF75 fild [esp+0x2C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0023BF79 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0023BF7F movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0023BF84 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0023BF8A movss xmm0, dword ptr [esi+0x08]
    FstpF(c, c.esp + 0x30u);  // 0023BF8F fstp [esp+0x30]
    x87_push(c, double(F(c.esi + 0xCu)));  // 0023BF93 fld [esi+0x0C]
    Push(c, c.edi);  // 0023BF96 push edi
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023BF97 fmul [0x0083EB8C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0023BF9D movss [esp+0x24], xmm0
    Push(c, c.edi);  // 0023BFA3 push edi
    CallAt(c, 0x001F0BF4, 0x0023BFA9);  // 0023BFA4 call 0x001F0BF4
    c.esi = R32(c.esp + 0x3Cu);  // 0023BFA9 mov esi, [esp+0x3C]
    c.ebp = R32(c.esp + 0x18u);  // 0023BFAD mov ebp, [esp+0x18]
    c.ecx = R32(c.esp + 0x30u);  // 0023BFB1 mov ecx, [esp+0x30]
    c.eax = c.eax << 24u;  // 0023BFB5 shl eax, 0x18
    Push(c, c.eax);  // 0023BFB8 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 0023BFB9 mov eax, [esp+0x3C]
    Push(c, c.esi);  // 0023BFBD push esi
    Push(c, c.ebp);  // 0023BFBE push ebp
    Push(c, c.eax);  // 0023BFBF push eax
    Push(c, c.ecx);  // 0023BFC0 push ecx
    Push(c, c.ebx);  // 0023BFC1 push ebx
    CallAt(c, 0x000661C0, 0x0023BFC7);  // 0023BFC2 call 0x000661C0
    x87_push(c, double(F(c.esp + 0x34u)));  // 0023BFC7 fld [esp+0x34]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023BFCB fmul [0x0083EB8C]
    Push(c, c.edi);  // 0023BFD1 push edi
    Push(c, c.edi);  // 0023BFD2 push edi
    CallAt(c, 0x001F0BF4, 0x0023BFD8);  // 0023BFD3 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x40u)));  // 0023BFD8 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023BFDC fmul [0x0083EB8C]
    c.edi = c.eax;  // 0023BFE2 mov edi, eax
    c.edi = c.edi << 8u;  // 0023BFE4 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0023BFEC);  // 0023BFE7 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x44u)));  // 0023BFEC fld [esp+0x44]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023BFF0 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 0023BFF6 or edi, eax
    c.edi = c.edi << 8u;  // 0023BFF8 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0023C000);  // 0023BFFB call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x48u)));  // 0023C000 fld [esp+0x48]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023C004 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 0023C00A or edi, eax
    c.edi = c.edi << 8u;  // 0023C00C shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0023C014);  // 0023C00F call 0x001F0BF4
    c.edx = R32(c.esp + 0x58u);  // 0023C014 mov edx, [esp+0x58]
    c.edi = c.edi | c.eax;  // 0023C018 or edi, eax
    c.eax = R32(c.esp + 0x50u);  // 0023C01A mov eax, [esp+0x50]
    Push(c, c.edi);  // 0023C01E push edi
    Push(c, c.esi);  // 0023C01F push esi
    Push(c, c.ebp);  // 0023C020 push ebp
    Push(c, c.edx);  // 0023C021 push edx
    Push(c, c.eax);  // 0023C022 push eax
    Push(c, c.ebx);  // 0023C023 push ebx
    CallAt(c, 0x000661C0, 0x0023C029);  // 0023C024 call 0x000661C0
    c.esp = c.esp + 0x40u;  // 0023C029 add esp, 0x40
    c.edi = Pop(c);  // 0023C02C pop edi
    c.esi = Pop(c);  // 0023C02D pop esi
    c.ebp = Pop(c);  // 0023C02E pop ebp
    c.ebx = Pop(c);  // 0023C02F pop ebx
    c.esp = c.esp + 0x14u;  // 0023C030 add esp, 0x14
    return Ret(c);  // 0023C033 ret
}

// R_AddEntityToCells_r (0023D8F0)
// R_AddEntityToCells_r: an entity added to this frame's links of every cell its box touches, from `node` down
void R_AddEntityToCells_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023D8F0 push ebp
    c.ebp = c.esp;  // 0023D8F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023D8F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0023D8F6 sub esp, 0x24
    Push(c, c.ebx);  // 0023D8F9 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0023D8FA mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0023D8FD push esi
    c.esi = R32(c.ebp + 0x8u);  // 0023D8FE mov esi, [ebp+0x08]
    ua = uint32_t(R16(c.esi + 0x2u)); ub = 0xFFFEu;
    Push(c, c.edi);  // 0023D906 push edi
    c.edi = R32(c.ebp + 0xCu);  // 0023D907 mov edi, [ebp+0x0C]
    if (ua != ub) goto loc_0023D9E2;  // 0023D90A jnz 0x0023D9E2
    c.xmm[5] = M128(0x82E680u);  // 0023D910 movaps xmm5, [0x0082E680]
loc_0023D917:
    c.eax = R32(c.esi + 0x4u);  // 0023D917 mov eax, [esi+0x04]
    c.xmm[1] = M128(c.eax);  // 0023D91A movaps xmm1, [eax]
    c.xmm[3] = M128(c.ebx);  // 0023D91D movaps xmm3, [ebx]
    c.edx = R32(c.ebp + 0x10u);  // 0023D920 mov edx, [ebp+0x10]
    c.xmm[4] = M128(c.edx);  // 0023D923 movaps xmm4, [edx]
    c.xmm[7] = c.xmm[3];  // 0023D926 movaps xmm7, xmm3
    c.xmm[0] = c.xmm[5];  // 0023D929 movaps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 2); }  // 0023D92C cmpps xmm0, xmm1, 0x02
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[7].u[i], b = v.u[i]; c.xmm[7].u[i] = a & b; } }  // 0023D930 andps xmm7, xmm0
    c.xmm[6] = c.xmm[0];  // 0023D933 movaps xmm6, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = ~a & b; } }  // 0023D936 andnps xmm6, xmm4
    c.xmm[0] = c.xmm[7];  // 0023D939 movaps xmm0, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a | b; } }  // 0023D93C orps xmm0, xmm6
    MulPs(c.xmm[0], c.xmm[1]);  // 0023D93F mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 0023D942 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 0023D945 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 0023D948 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 0023D94C shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0023D950 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0023D954 addss xmm0, xmm6
    M128(c.esp + 0x10u) = c.xmm[0];  // 0023D958 movaps [esp+0x10], xmm0
    c.xmm[2] = c.xmm[1];  // 0023D95D movaps xmm2, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 2); }  // 0023D960 cmpps xmm2, xmm5, 0x02
    c.xmm[0] = c.xmm[2];  // 0023D964 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 0023D967 andnps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a & b; } }  // 0023D96A andps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a | b; } }  // 0023D96D orps xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 0023D970 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[1]);  // 0023D973 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0023D976 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0023D979 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0023D97C shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0023D980 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023D984 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023D988 addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 0023D98C movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0023D991 movss xmm0, dword ptr [esp+0x10]
    c.ecx = 0u;  // 0023D997 xor ecx, ecx
    if (c.xmm[0].f[0] >= F(c.eax + 0xCu)) {  // 0023D99D jb 0x0023D9A4
        c.ecx = 0x1u;  // 0023D99F mov ecx, 0x01
    }
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0023D9A4 movss xmm0, dword ptr [eax+0x0C]
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0023D9AE jbe 0x0023D9B3
        c.ecx = c.ecx | 0x2u;  // 0023D9B0 or ecx, 0x02
    }
    if (c.ecx == 0x3u) {  // 0023D9B6 jnz 0x0023D9D3
        c.eax = R32(c.esi + 0x8u);  // 0023D9B8 mov eax, [esi+0x08]
        Push(c, c.ebx);  // 0023D9BB push ebx
        Push(c, c.edx);  // 0023D9BC push edx
        Push(c, c.edi);  // 0023D9BD push edi
        Push(c, c.eax);  // 0023D9BE push eax
        CallAt(c, 0x0023D8F0, 0x0023D9C4);  // 0023D9BF call 0x0023D8F0
        c.esi = R32(c.esi + 0xCu);  // 0023D9C4 mov esi, [esi+0x0C]
        c.xmm[5] = M128(0x82E680u);  // 0023D9C7 movaps xmm5, [0x0082E680]
        c.esp = c.esp + 0x10u;  // 0023D9CE add esp, 0x10
        goto loc_0023D9D7;  // 0023D9D1 jmp 0x0023D9D7
    }
    c.esi = R32(c.esi + c.ecx * 4 + 0x4u);  // 0023D9D3 mov esi, [esi+ecx*4+0x04]
loc_0023D9D7:
    if (uint32_t(R16(c.esi + 0x2u)) == 0xFFFEu) goto loc_0023D917;  // 0023D9DC jz 0x0023D917
loc_0023D9E2:
    SetLow16(c.esi, uint32_t(R16(c.esi + 0x2u)));  // 0023D9E2 mov si, word ptr [esi+0x02]
    if (int16_t((c.esi & 0xFFFF)) >= 0) {  // 0023D9E9 jl 0x0023DA1F
        c.ecx = R32(0x95E608u);  // 0023D9EB mov ecx, [0x0095E608]
        c.ecx = R32(c.ecx + 0x100u);  // 0023D9F1 mov ecx, [ecx+0x100]
        c.edx = R32(c.ecx + 0x18u);  // 0023D9F7 mov edx, [ecx+0x18]
        c.ecx = c.ecx + 0x18u;  // 0023D9FA add ecx, 0x18
        c.eax = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 0023D9FD movsx eax, si
        if (c.eax >= c.edx) {  // 0023DA02 jb 0x0023DA06
            c.eax = 0u;  // 0023DA04 xor eax, eax
        }
        c.edx = R32(c.ecx + 0x4u);  // 0023DA06 mov edx, [ecx+0x04]
        c.ecx = R32(c.ebp + 0x10u);  // 0023DA09 mov ecx, [ebp+0x10]
        Push(c, c.edi);  // 0023DA0C push edi
        c.edi = c.eax + c.eax * 4;  // 0023DA0D lea edi, [eax+eax*4]
        c.edi = c.edi << 4u;  // 0023DA10 shl edi, 0x04
        c.edi = c.edi + c.edx;  // 0023DA13 add edi, edx
        c.edx = c.ebx;  // 0023DA15 mov edx, ebx
        CallAt(c, 0x0023BA90, 0x0023DA1C);  // 0023DA17 call 0x0023BA90
        c.esp = c.esp + 0x4u;  // 0023DA1C add esp, 0x04
    }
    c.edi = Pop(c);  // 0023DA1F pop edi
    c.esi = Pop(c);  // 0023DA20 pop esi
    c.ebx = Pop(c);  // 0023DA21 pop ebx
    c.esp = c.ebp;  // 0023DA22 mov esp, ebp
    c.ebp = Pop(c);  // 0023DA24 pop ebp
    return Ret(c);  // 0023DA25 ret
}

// R_FindEffectByName (0023E680)
// R_FindEffectByName: an effect looked up by name in the stream system's effects (Stream_FindEffect 0x290150 on
// 0x0095f630 and the zone manager's (0x0095f638) +0x34, register ebx the name's key), the key built from the name by
// 0x11060 in the game's frame (`e` the stack pointer at entry: the key at e - 0x20, a flag byte at e - 0x24 cleared
// and passed as the word it is part of). Returns the effect
void R_FindEffectByName(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 0023E680 sub esp, 0x24
    Push(c, c.ebx);  // 0023E683 push ebx
    Push(c, c.eax);  // 0023E684 push eax
    c.ecx = c.esp + 0xCu;  // 0023E685 lea ecx, [esp+0x0C]
    CallAt(c, 0x00011060, 0x0023E68E);  // 0023E689 call 0x00011060
    c.ecx = R32(0x95F638u);  // 0023E68E mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x34u);  // 0023E694 mov eax, [ecx+0x34]
    W8(c.esp + 0x4u, uint8_t(0x0u));  // 0023E697 mov byte ptr [esp+0x04], 0x00
    c.edx = R32(c.esp + 0x4u);  // 0023E69C mov edx, [esp+0x04]
    Push(c, c.edx);  // 0023E6A0 push edx
    Push(c, 0x0u);  // 0023E6A1 push 0x00
    Push(c, c.eax);  // 0023E6A3 push eax
    c.eax = R32(0x95F630u);  // 0023E6A4 mov eax, [0x0095F630]
    Push(c, c.eax);  // 0023E6A9 push eax
    c.ebx = c.esp + 0x18u;  // 0023E6AA lea ebx, [esp+0x18]
    CallAt(c, 0x00290150, 0x0023E6B3);  // 0023E6AE call 0x00290150
    c.ebx = Pop(c);  // 0023E6B3 pop ebx
    c.esp = c.esp + 0x24u;  // 0023E6B4 add esp, 0x24
    return Ret(c);  // 0023E6B7 ret
}

// R_LodDistanceForRadius (0023EDA0)
// R_LodDistanceForRadius (ecx the model, the radius on the stack; cdecl): xmm0 the distance; eax the view origin, or
// eax, ecx and edx the squared differences' lanes 1 to 3 at 0; xmm1 to xmm3 as the game's code leaves them
void R_LodDistanceForRadius(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0023EDA0 push ebp
    c.ebp = c.esp;  // 0023EDA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023EDA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 0023EDA6 sub esp, 0x20
    c.xmm[0] = M128(c.ecx + 0x30u);  // 0023EDA9 movaps xmm0, [ecx+0x30]
    c.eax = 0x95E3A0u;  // 0023EDAD mov eax, 0x95E3A0
    c.xmm[1] = M128(c.eax);  // 0023EDB2 movups xmm1, [eax]
    SubPs(c.xmm[0], c.xmm[1]);  // 0023EDB5 subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 0023EDB8 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0023EDBB movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0023EDBE movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0023EDC1 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0023EDC5 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023EDC9 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023EDCD addss xmm0, xmm1
    c.xmm[1] = M128(0x82E680u);  // 0023EDD1 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 0023EDDB movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 0023EDE0 jnz 0x0023EE03
        c.edx = R32(c.esp + 0x10u);  // 0023EDE2 mov edx, [esp+0x10]
        c.eax = R32(c.esp + 0x14u);  // 0023EDE6 mov eax, [esp+0x14]
        c.ecx = R32(c.esp + 0x18u);  // 0023EDEA mov ecx, [esp+0x18]
        W32(c.esp, c.edx);  // 0023EDEE mov [esp], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0023EDF1 mov edx, [esp+0x1C]
        W32(c.esp + 0x4u, c.eax);  // 0023EDF5 mov [esp+0x04], eax
        W32(c.esp + 0x8u, c.ecx);  // 0023EDF9 mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.edx);  // 0023EDFD mov [esp+0x0C], edx
        goto loc_0023EE40;  // 0023EE01 jmp 0x0023EE40
    }
    c.xmm[2] = M128(0x82E670u);  // 0023EE03 movaps xmm2, [0x0082E670]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0023EE0A movaps [esp+0x10], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 0023EE0F rsqrtss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0023EE13 movss [esp+0x10], xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 0023EE19 movaps xmm1, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023EE1E mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 0023EE22 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0023EE25 mulss xmm3, xmm1
    c.xmm[1] = M128(0x82E660u);  // 0023EE29 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0023EE30 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023EE34 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023EE38 mulss xmm1, xmm2
    M128(c.esp) = c.xmm[1];  // 0023EE3C movaps [esp], xmm1
loc_0023EE40:
    LoadSS(c, 0, R32(0x95E4D0u));  // 0023EE40 movss xmm0, dword ptr [0x0095E4D0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp));  // 0023EE48 mulss xmm0, [esp]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E4CCu));  // 0023EE4D addss xmm0, [0x0095E4CC]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ebp + 0x8u);  // 0023EE55 divss xmm0, [ebp+0x08]
    c.esp = c.ebp;  // 0023EE5A mov esp, ebp
    c.ebp = Pop(c);  // 0023EE5C pop ebp
    return Ret(c);  // 0023EE5D ret
}

// R_ModelBoxBounds (00240F70)
// R_ModelBoxBounds: a model's bounds (mins, maxs; 0 when it has no meshes, else 1) from each mesh's box (+0x38 the
// count, +0x3c the list; a mesh's +0 maxs, +0x10 mins, +0x28 its bone): all eight corners through the bone's matrix
// (0x40 bytes each in the bone list) and then the axis (ecx, three rows of three), in the game's SSE order
void R_ModelBoxBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00240F70 push ebp
    c.ebp = c.esp;  // 00240F71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00240F73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00240F76 sub esp, 0x74
    c.edx = R32(c.ebp + 0x8u);  // 00240F79 mov edx, [ebp+0x08]
    c.eax = R32(c.ebp + 0xCu);  // 00240F7C mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00240F7F push ebx
    Push(c, c.esi);  // 00240F80 push esi
    c.esi = R32(c.ebp + 0x10u);  // 00240F81 mov esi, [ebp+0x10]
    Push(c, c.edi);  // 00240F84 push edi
    c.edi = R32(c.edx + 0x38u);  // 00240F85 mov edi, [edx+0x38]
    if (c.edi == 0) {  // 00240F8A jnz 0x00240F95
        c.eax = 0u;  // 00240F8C xor eax, eax
        c.edi = Pop(c);  // 00240F8E pop edi
        c.esi = Pop(c);  // 00240F8F pop esi
        c.ebx = Pop(c);  // 00240F90 pop ebx
        c.esp = c.ebp;  // 00240F91 mov esp, ebp
        c.ebp = Pop(c);  // 00240F93 pop ebp
        return Ret(c);  // 00240F94 ret
    }
    LoadSS(c, 0, R32(0x82EED0u));  // 00240F95 movss xmm0, dword ptr [0x0082EED0]
    W32(c.eax, c.xmm[0].u[0]);  // 00240F9D movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00240FA1 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00240FA6 movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(0x83EF2Cu));  // 00240FAB movss xmm0, dword ptr [0x0083EF2C]
    W32(c.esi, c.xmm[0].u[0]);  // 00240FB3 movss [esi], xmm0
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00240FB7 movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00240FBC movss [esi+0x08], xmm0
    c.edi = R32(c.edx + 0x38u);  // 00240FC1 mov edi, [edx+0x38]
    c.eax = 0u;  // 00240FC4 xor eax, eax
    ua = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 00240FC8 mov [esp+0x0C], eax
    if (int32_t(ua) == 0) goto loc_002411E6;  // 00240FCC jbe 0x002411E6
    goto loc_00240FE0;  // 00240FD2 jmp 0x00240FE0
loc_00240FD4:
    c.edx = R32(c.ebp + 0x8u);  // 00240FD4 mov edx, [ebp+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00240FD7 mov eax, [esp+0x0C]
    goto loc_00240FE0;  // 00240FDB jmp 0x00240FE0
loc_00240FE0:
    if (c.eax >= R32(c.edx + 0x38u)) {  // 00240FE3 jb 0x00240FE7
        c.eax = 0u;  // 00240FE5 xor eax, eax
    }
    c.edx = R32(c.edx + 0x3Cu);  // 00240FE7 mov edx, [edx+0x3C]
    c.eax = R32(c.edx + c.eax * 4);  // 00240FEA mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x28u);  // 00240FED mov edx, [eax+0x28]
    c.edi = R32(c.ebp + 0x14u);  // 00240FF0 mov edi, [ebp+0x14]
    c.edx = c.edx << 6u;  // 00240FF3 shl edx, 0x06
    c.edx = c.edx + c.edi;  // 00240FF6 add edx, edi
    W32(c.esp + 0x10u, c.eax);  // 00240FF8 mov [esp+0x10], eax
    c.ebx = 0u;  // 00240FFC xor ebx, ebx
    goto loc_00241004;  // 00240FFE jmp 0x00241004
loc_00241000:
    c.eax = R32(c.esp + 0x10u);  // 00241000 mov eax, [esp+0x10]
loc_00241004:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 00241007 jz 0x0024100F
        LoadSS(c, 0, R32(c.eax));  // 00241009 movss xmm0, dword ptr [eax]
        goto loc_00241014;  // 0024100D jmp 0x00241014
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 0024100F movss xmm0, dword ptr [eax+0x10]
loc_00241014:
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 00241017 jz 0x00241020
        LoadSS(c, 2, R32(c.eax + 0x4u));  // 00241019 movss xmm2, dword ptr [eax+0x04]
        goto loc_00241025;  // 0024101E jmp 0x00241025
    }
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 00241020 movss xmm2, dword ptr [eax+0x14]
loc_00241025:
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 00241028 jz 0x00241031
        LoadSS(c, 1, R32(c.eax + 0x8u));  // 0024102A movss xmm1, dword ptr [eax+0x08]
        goto loc_00241036;  // 0024102F jmp 0x00241036
    }
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 00241031 movss xmm1, dword ptr [eax+0x18]
loc_00241036:
    c.eax = c.edx;  // 00241036 mov eax, edx
    c.edi = R32(c.eax);  // 00241038 mov edi, [eax]
    W32(c.esp + 0x50u, c.edi);  // 0024103A mov [esp+0x50], edi
    c.edi = R32(c.eax + 0x4u);  // 0024103E mov edi, [eax+0x04]
    W32(c.esp + 0x54u, c.edi);  // 00241041 mov [esp+0x54], edi
    c.edi = R32(c.eax + 0x8u);  // 00241045 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00241048 mov eax, [eax+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 0024104B mov [esp+0x5C], eax
    W32(c.esp + 0x58u, c.edi);  // 0024104F mov [esp+0x58], edi
    c.eax = c.edx + 0x10u;  // 00241053 lea eax, [edx+0x10]
    c.edi = R32(c.eax);  // 00241056 mov edi, [eax]
    W32(c.esp + 0x40u, c.edi);  // 00241058 mov [esp+0x40], edi
    c.edi = R32(c.eax + 0x4u);  // 0024105C mov edi, [eax+0x04]
    W32(c.esp + 0x44u, c.edi);  // 0024105F mov [esp+0x44], edi
    c.edi = R32(c.eax + 0x8u);  // 00241063 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00241066 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 00241069 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edi);  // 0024106D mov [esp+0x48], edi
    c.xmm[3] = M128(c.esp + 0x40u);  // 00241071 movaps xmm3, [esp+0x40]
    c.eax = c.edx + 0x20u;  // 00241076 lea eax, [edx+0x20]
    c.edi = R32(c.eax);  // 00241079 mov edi, [eax]
    W32(c.esp + 0x30u, c.edi);  // 0024107B mov [esp+0x30], edi
    c.edi = R32(c.eax + 0x4u);  // 0024107F mov edi, [eax+0x04]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00241082 movss [esp+0x28], xmm1
    LoadSS(c, 4, R32(c.ecx + 0xCu));  // 00241088 movss xmm4, dword ptr [ecx+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 0024108D mov [esp+0x34], edi
    c.edi = R32(c.eax + 0x8u);  // 00241091 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00241094 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 00241097 mov [esp+0x3C], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0024109B movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002410A1 movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002410A7 movss [esp+0x20], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 002410AD movaps xmm0, [esp+0x20]
    W32(c.esp + 0x38u, c.edi);  // 002410B2 mov [esp+0x38], edi
    c.xmm[2] = M128(c.esp + 0x30u);  // 002410B6 movaps xmm2, [esp+0x30]
    c.eax = c.edx + 0x30u;  // 002410BB lea eax, [edx+0x30]
    c.edi = R32(c.eax);  // 002410BE mov edi, [eax]
    c.xmm[1] = c.xmm[0];  // 002410C0 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002410C3 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 002410C7 mulps xmm2, xmm1
    W32(c.esp + 0x60u, c.edi);  // 002410CA mov [esp+0x60], edi
    c.edi = R32(c.eax + 0x4u);  // 002410CE mov edi, [eax+0x04]
    c.xmm[1] = c.xmm[0];  // 002410D1 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 002410D4 shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 002410D8 mulps xmm3, xmm1
    W32(c.esp + 0x64u, c.edi);  // 002410DB mov [esp+0x64], edi
    c.edi = R32(c.eax + 0x8u);  // 002410DF mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002410E2 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 002410E5 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 002410E8 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x50u);  // 002410EC movaps xmm0, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[1]);  // 002410F1 mulps xmm0, xmm1
    W32(c.esp + 0x68u, c.edi);  // 002410F4 mov [esp+0x68], edi
    W32(c.esp + 0x6Cu, c.eax);  // 002410F8 mov [esp+0x6C], eax
    c.xmm[1] = M128(c.esp + 0x60u);  // 002410FC movaps xmm1, [esp+0x60]
    AddPs(c.xmm[1], c.xmm[0]);  // 00241101 addps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[3]);  // 00241104 addps xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx));  // 00241107 movss xmm3, dword ptr [ecx]
    AddPs(c.xmm[1], c.xmm[2]);  // 0024110B addps xmm1, xmm2
    M128(c.esp + 0x70u) = c.xmm[1];  // 0024110E movaps [esp+0x70], xmm1
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 00241113 movss xmm2, dword ptr [esp+0x70]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00241119 movss xmm0, dword ptr [esp+0x78]
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0024111F movss xmm1, dword ptr [ecx+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00241124 mulss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00241128 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0024112C addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 00241130 movss xmm1, dword ptr [esp+0x74]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00241136 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0024113A addss xmm3, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x1Cu));  // 0024113E movss xmm4, dword ptr [ecx+0x1C]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 00241143 movss [esp+0x14], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x4u));  // 00241149 movss xmm3, dword ptr [ecx+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0024114E mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00241152 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00241156 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 0024115A movss xmm4, dword ptr [ecx+0x10]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0024115F mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00241163 addss xmm3, xmm4
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00241167 movss [esp+0x18], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 0024116D movss xmm3, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00241172 mulss xmm3, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x20u));  // 00241176 mulss xmm0, [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x14u));  // 0024117B mulss xmm1, [ecx+0x14]
    c.edi = R32(c.ebp + 0xCu);  // 00241180 mov edi, [ebp+0x0C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00241183 addss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00241187 addss xmm3, xmm1
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0024118B movss [esp+0x1C], xmm3
    c.eax = 0u;  // 00241191 xor eax, eax
loc_00241193:
    LoadSS(c, 0, R32(c.edi + c.eax * 4));  // 00241193 movss xmm0, dword ptr [edi+eax*4]
    if (c.xmm[0].f[0] > F(c.esp + c.eax * 4 + 0x14u)) {  // 0024119D jbe 0x002411A9
        c.esi = R32(c.esp + c.eax * 4 + 0x14u);  // 0024119F mov esi, [esp+eax*4+0x14]
        W32(c.edi + c.eax * 4, c.esi);  // 002411A3 mov [edi+eax*4], esi
        c.esi = R32(c.ebp + 0x10u);  // 002411A6 mov esi, [ebp+0x10]
    }
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x14u));  // 002411A9 movss xmm0, dword ptr [esp+eax*4+0x14]
    if (c.xmm[0].f[0] > F(c.esi + c.eax * 4)) {  // 002411B3 jbe 0x002411BF
        c.edi = R32(c.esp + c.eax * 4 + 0x14u);  // 002411B5 mov edi, [esp+eax*4+0x14]
        W32(c.esi + c.eax * 4, c.edi);  // 002411B9 mov [esi+eax*4], edi
        c.edi = R32(c.ebp + 0xCu);  // 002411BC mov edi, [ebp+0x0C]
    }
    c.eax = c.eax + 1u;  // 002411BF inc eax
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_00241193;  // 002411C3 jl 0x00241193
    c.ebx = c.ebx + 1u;  // 002411C5 inc ebx
    if (int32_t(c.ebx) < int32_t(0x8u)) goto loc_00241000;  // 002411C9 jl 0x00241000
    c.eax = R32(c.esp + 0xCu);  // 002411CF mov eax, [esp+0x0C]
    c.edx = R32(c.ebp + 0x8u);  // 002411D3 mov edx, [ebp+0x08]
    c.edi = R32(c.edx + 0x38u);  // 002411D6 mov edi, [edx+0x38]
    c.eax = c.eax + 1u;  // 002411D9 inc eax
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 002411DC mov [esp+0x0C], eax
    if (ua < ub) goto loc_00240FD4;  // 002411E0 jb 0x00240FD4
loc_002411E6:
    c.edi = Pop(c);  // 002411E6 pop edi
    c.esi = Pop(c);  // 002411E7 pop esi
    c.eax = 0x1u;  // 002411E8 mov eax, 0x01
    c.ebx = Pop(c);  // 002411ED pop ebx
    c.esp = c.ebp;  // 002411EE mov esp, ebp
    c.ebp = Pop(c);  // 002411F0 pop ebp
    return Ret(c);  // 002411F1 ret
}

// R_DrawTextWithShadow_0028F740 (0028F740)
// R_DrawTextWithShadow: text at (x, y) in the default font (0x82d248; none for fonts 7 and 8), first black with the
// colour's alpha, then in the colour (eax, r g b a floats), each byte the colour times 255 through _ftol. The x
// position as a float goes through the y argument's slot, as the game's code leaves it there
void R_DrawTextWithShadow_0028F740(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0028F740 sub esp, 0x14
    Push(c, c.ebx);  // 0028F743 push ebx
    Push(c, c.ebp);  // 0028F744 push ebp
    Push(c, c.esi);  // 0028F745 push esi
    Push(c, c.edi);  // 0028F746 push edi
    c.esi = c.eax;  // 0028F747 mov esi, eax
    Push(c, 0x0u);  // 0028F749 push 0x00
    c.eax = 0x82D248u;  // 0028F74B mov eax, 0x82D248
    CallAt(c, 0x0030F2B0, 0x0028F755);  // 0028F750 call 0x0030F2B0
    if (c.eax == 0x7u) goto loc_0028F768;  // 0028F758 jz 0x0028F768
    if (c.eax == 0x8u) goto loc_0028F768;  // 0028F75D jz 0x0028F768
    c.ebx = R32(c.eax * 4 + 0x95F8D4u);  // 0028F75F mov ebx, [eax*4+0x95F8D4]
    goto loc_0028F76A;  // 0028F766 jmp 0x0028F76A
loc_0028F768:
    c.ebx = 0u;  // 0028F768 xor ebx, ebx
loc_0028F76A:
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0028F76A fild [esp+0x30]
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 0028F76E movss xmm0, dword ptr [esi+0x0C]
    c.edi = R32(c.esp + 0x38u);  // 0028F773 mov edi, [esp+0x38]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0028F777 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esi));  // 0028F77D movss xmm0, dword ptr [esi]
    FstpF(c, c.esp + 0x10u);  // 0028F781 fstp [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0028F785 fild [esp+0x2C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028F789 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0028F78F movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0028F794 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0028F79A movss xmm0, dword ptr [esi+0x08]
    FstpF(c, c.esp + 0x30u);  // 0028F79F fstp [esp+0x30]
    x87_push(c, double(F(c.esi + 0xCu)));  // 0028F7A3 fld [esi+0x0C]
    Push(c, c.edi);  // 0028F7A6 push edi
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028F7A7 fmul [0x0083EB8C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0028F7AD movss [esp+0x24], xmm0
    Push(c, c.edi);  // 0028F7B3 push edi
    CallAt(c, 0x001F0BF4, 0x0028F7B9);  // 0028F7B4 call 0x001F0BF4
    c.esi = R32(c.esp + 0x3Cu);  // 0028F7B9 mov esi, [esp+0x3C]
    c.ebp = R32(c.esp + 0x18u);  // 0028F7BD mov ebp, [esp+0x18]
    c.ecx = R32(c.esp + 0x30u);  // 0028F7C1 mov ecx, [esp+0x30]
    c.eax = c.eax << 24u;  // 0028F7C5 shl eax, 0x18
    Push(c, c.eax);  // 0028F7C8 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 0028F7C9 mov eax, [esp+0x3C]
    Push(c, c.esi);  // 0028F7CD push esi
    Push(c, c.ebp);  // 0028F7CE push ebp
    Push(c, c.eax);  // 0028F7CF push eax
    Push(c, c.ecx);  // 0028F7D0 push ecx
    Push(c, c.ebx);  // 0028F7D1 push ebx
    CallAt(c, 0x000661C0, 0x0028F7D7);  // 0028F7D2 call 0x000661C0
    x87_push(c, double(F(c.esp + 0x34u)));  // 0028F7D7 fld [esp+0x34]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028F7DB fmul [0x0083EB8C]
    Push(c, c.edi);  // 0028F7E1 push edi
    Push(c, c.edi);  // 0028F7E2 push edi
    CallAt(c, 0x001F0BF4, 0x0028F7E8);  // 0028F7E3 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x40u)));  // 0028F7E8 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028F7EC fmul [0x0083EB8C]
    c.edi = c.eax;  // 0028F7F2 mov edi, eax
    c.edi = c.edi << 8u;  // 0028F7F4 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0028F7FC);  // 0028F7F7 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x44u)));  // 0028F7FC fld [esp+0x44]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028F800 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 0028F806 or edi, eax
    c.edi = c.edi << 8u;  // 0028F808 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0028F810);  // 0028F80B call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x48u)));  // 0028F810 fld [esp+0x48]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028F814 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 0028F81A or edi, eax
    c.edi = c.edi << 8u;  // 0028F81C shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x0028F824);  // 0028F81F call 0x001F0BF4
    c.edx = R32(c.esp + 0x58u);  // 0028F824 mov edx, [esp+0x58]
    c.edi = c.edi | c.eax;  // 0028F828 or edi, eax
    c.eax = R32(c.esp + 0x50u);  // 0028F82A mov eax, [esp+0x50]
    Push(c, c.edi);  // 0028F82E push edi
    Push(c, c.esi);  // 0028F82F push esi
    Push(c, c.ebp);  // 0028F830 push ebp
    Push(c, c.edx);  // 0028F831 push edx
    Push(c, c.eax);  // 0028F832 push eax
    Push(c, c.ebx);  // 0028F833 push ebx
    CallAt(c, 0x000661C0, 0x0028F839);  // 0028F834 call 0x000661C0
    c.esp = c.esp + 0x40u;  // 0028F839 add esp, 0x40
    c.edi = Pop(c);  // 0028F83C pop edi
    c.esi = Pop(c);  // 0028F83D pop esi
    c.ebp = Pop(c);  // 0028F83E pop ebp
    c.ebx = Pop(c);  // 0028F83F pop ebx
    c.esp = c.esp + 0x14u;  // 0028F840 add esp, 0x14
    return Ret(c);  // 0028F843 ret
}

// R_CallClearScene (00234BE0): a jump to the renderer's ClearScene through its export table (0x928514, slot 0xB)
void R_CallClearScene(X86Context& c) {
    return Jump(c, R32(0x928514u));  // 00234BE0 jmp [0x00928514]
}

// R_SetGlobal8DB1A8 (00234C80): eax stored at 0x8DB1A8 (in: EAX)
void R_SetGlobal8DB1A8(X86Context& c) {
    W32(0x8DB1A8u, c.eax);  // 00234C80 mov [0x008DB1A8], eax
    return Ret(c);  // 00234C85 ret
}

// R_ReturnZero_234C90 (00234C90): returns 0
void R_ReturnZero_234C90(X86Context& c) {
    c.eax = 0u;  // 00234C90 xor eax, eax
    return Ret(c);  // 00234C92 ret
}

// R_EmptyUnused_234CA0 (00234CA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_234CA0(X86Context& c) {
    return Ret(c);  // 00234CA0 ret
}

// R_EmptyUnused_234CB0 (00234CB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_234CB0(X86Context& c) {
    return Ret(c);  // 00234CB0 ret
}

// RE_ClearScene (00234CC0)
// the scene cleared for a new view: the counts of entities, lights and polygons put back to where this frame's
// earlier scenes ended
void RE_ClearScene(X86Context& c) {
    c.eax = R32(0x95E628u);  // 00234CC0 mov eax, [0x0095E628]
    c.ecx = R32(0x95E60Cu);  // 00234CC5 mov ecx, [0x0095E60C]
    c.edx = R32(0x95E738u);  // 00234CCB mov edx, [0x0095E738]
    W32(0x95E6BCu, c.eax);  // 00234CD1 mov [0x0095E6BC], eax
    W32(0x95E710u, c.ecx);  // 00234CD6 mov [0x0095E710], ecx
    W32(0x95E6F4u, c.edx);  // 00234CDC mov [0x0095E6F4], edx
    return Ret(c);  // 00234CE2 ret
}

// R_ClearFrameLists (00234CF0)
// the frame's lists emptied (each head pointing at itself) and every scene count cleared
void R_ClearFrameLists(X86Context& c) {
    c.eax = R32(0x8DB128u);  // 00234CF0 mov eax, [0x008DB128]
    c.ecx = 0u;  // 00234CF5 xor ecx, ecx
    Push(c, c.esi);  // 00234CF7 push esi
    c.edx = c.eax + 0x8u;  // 00234CF8 lea edx, [eax+0x08]
    W32(c.eax + 0x4u, c.edx);  // 00234CFB mov [eax+0x04], edx
    c.esi = c.eax + 0x4u;  // 00234CFE lea esi, [eax+0x04]
    W32(c.eax + 0xCu, c.esi);  // 00234D01 mov [eax+0x0C], esi
    W32(c.edx, c.ecx);  // 00234D04 mov [edx], ecx
    W32(c.eax, c.ecx);  // 00234D06 mov [eax], ecx
    c.esi = c.eax + 0x14u;  // 00234D08 lea esi, [eax+0x14]
    c.edx = c.eax + 0x18u;  // 00234D0B lea edx, [eax+0x18]
    W32(c.esi, c.edx);  // 00234D0E mov [esi], edx
    W32(c.eax + 0x1Cu, c.esi);  // 00234D10 mov [eax+0x1C], esi
    W32(0x95E708u, c.ecx);  // 00234D13 mov [0x0095E708], ecx
    W32(0x95E628u, c.ecx);  // 00234D19 mov [0x0095E628], ecx
    W32(0x95E6BCu, c.ecx);  // 00234D1F mov [0x0095E6BC], ecx
    W32(0x95E60Cu, c.ecx);  // 00234D25 mov [0x0095E60C], ecx
    W32(0x95E710u, c.ecx);  // 00234D2B mov [0x0095E710], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00234D31 mov [eax+0x10], ecx
    W32(c.edx, c.ecx);  // 00234D34 mov [edx], ecx
    W32(0x95E738u, c.ecx);  // 00234D36 mov [0x0095E738], ecx
    W32(0x95E6F4u, c.ecx);  // 00234D3C mov [0x0095E6F4], ecx
    W32(0x95E6E8u, c.ecx);  // 00234D42 mov [0x0095E6E8], ecx
    c.esi = Pop(c);  // 00234D48 pop esi
    return Ret(c);  // 00234D49 ret
}

// R_FreeLoadingTexture (00234D70): the texture at 0x95F6C8 freed (nglFreeTexture) and the slot cleared
void R_FreeLoadingTexture(X86Context& c) {
    c.eax = R32(0x95F6C8u);  // 00234D70 mov eax, [0x0095F6C8]
    if (c.eax != 0) {  // 00234D77 jz 0x00234D8C
        Push(c, c.eax);  // 00234D79 push eax
        CallAt(c, 0x0006ECE0, 0x00234D7F);  // 00234D7A call 0x0006ECE0
        c.esp = c.esp + 0x4u;  // 00234D7F add esp, 0x04
        W32(0x95F6C8u, 0x0u);  // 00234D82 mov dword ptr [0x0095F6C8], 0x00
    }
    return Ret(c);  // 00234D8C ret
}

// R_ClearAlpha (00234D90): two full-screen quads that write only alpha: 0, then 0x80 where the depth test passes at
// 0.9 of the far plane, then the custom scene (0x45EF0); off when bit 7 of the shader disable mask (0x901E8C) is set
// (in: EAX)
void R_ClearAlpha(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 00234D90 mov al, byte ptr [0x00901E8C]
    c.esp = c.esp - 0xC8u;  // 00234D95 sub esp, 0xC8
    if (int8_t((c.eax & 0xFF)) >= 0) {  // 00234D9D js 0x00234EE4
        Push(c, 0x1u);  // 00234DA3 push 0x01
        CallAt(c, 0x00062FC0, 0x00234DAA);  // 00234DA5 call 0x00062FC0
        Push(c, 0x0u);  // 00234DAA push 0x00
        CallAt(c, 0x0005E430, 0x00234DB1);  // 00234DAC call 0x0005E430
        Push(c, 0x1000000u);  // 00234DB1 push 0x1000000
        CallAt(c, 0x0005E470, 0x00234DBB);  // 00234DB6 call 0x0005E470
        Push(c, 0x0u);  // 00234DBB push 0x00
        CallAt(c, 0x0005E490, 0x00234DC2);  // 00234DBD call 0x0005E490
        Push(c, 0x0u);  // 00234DC2 push 0x00
        CallAt(c, 0x0005E4B0, 0x00234DC9);  // 00234DC4 call 0x0005E4B0
        c.eax = c.esp + 0x78u;  // 00234DC9 lea eax, [esp+0x78]
        Push(c, c.eax);  // 00234DCD push eax
        CallAt(c, 0x0005DDB0, 0x00234DD3);  // 00234DCE call 0x0005DDB0
        CallAt(c, 0x00064650, 0x00234DD8);  // 00234DD3 call 0x00064650
        c.esp = c.esp + 0x14u;  // 00234DD8 add esp, 0x14
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234DDB cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 00234DDF movss [esp], xmm0
        CallAt(c, 0x00064640, 0x00234DE9);  // 00234DE4 call 0x00064640
        Push(c, c.ecx);  // 00234DE9 push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234DEA cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 00234DEE movss [esp], xmm0
        Push(c, 0x0u);  // 00234DF3 push 0x00
        c.ecx = c.esp + 0x70u;  // 00234DF5 lea ecx, [esp+0x70]
        Push(c, 0x0u);  // 00234DF9 push 0x00
        Push(c, c.ecx);  // 00234DFB push ecx
        CallAt(c, 0x0005DED0, 0x00234E01);  // 00234DFC call 0x0005DED0
        c.edx = c.esp + 0x78u;  // 00234E01 lea edx, [esp+0x78]
        Push(c, 0x0u);  // 00234E05 push 0x00
        Push(c, c.edx);  // 00234E07 push edx
        CallAt(c, 0x0005DEB0, 0x00234E0D);  // 00234E08 call 0x0005DEB0
        Push(c, 0x0u);  // 00234E0D push 0x00
        c.eax = c.esp + 0x84u;  // 00234E0F lea eax, [esp+0x84]
        Push(c, 0x0u);  // 00234E16 push 0x00
        Push(c, c.eax);  // 00234E18 push eax
        CallAt(c, 0x0005DE40, 0x00234E1E);  // 00234E19 call 0x0005DE40
        c.ecx = c.esp + 0x8Cu;  // 00234E1E lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 00234E25 push ecx
        CallAt(c, 0x0005E270, 0x00234E2B);  // 00234E26 call 0x0005E270
        CallAt(c, 0x0005E730, 0x00234E30);  // 00234E2B call 0x0005E730
        Push(c, 0x1u);  // 00234E30 push 0x01
        CallAt(c, 0x00062FC0, 0x00234E37);  // 00234E32 call 0x00062FC0
        Push(c, 0x0u);  // 00234E37 push 0x00
        CallAt(c, 0x0005E430, 0x00234E3E);  // 00234E39 call 0x0005E430
        Push(c, 0x1000000u);  // 00234E3E push 0x1000000
        CallAt(c, 0x0005E470, 0x00234E48);  // 00234E43 call 0x0005E470
        Push(c, 0x0u);  // 00234E48 push 0x00
        CallAt(c, 0x0005E490, 0x00234E4F);  // 00234E4A call 0x0005E490
        Push(c, 0x1u);  // 00234E4F push 0x01
        CallAt(c, 0x0005E4B0, 0x00234E56);  // 00234E51 call 0x0005E4B0
        c.edx = c.esp + 0x40u;  // 00234E56 lea edx, [esp+0x40]
        c.esp = c.esp + 0x40u;  // 00234E5A add esp, 0x40
        Push(c, c.edx);  // 00234E5D push edx
        CallAt(c, 0x0005DDB0, 0x00234E63);  // 00234E5E call 0x0005DDB0
        CallAt(c, 0x00064650, 0x00234E68);  // 00234E63 call 0x00064650
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234E68 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 00234E6C movss [esp], xmm0
        CallAt(c, 0x00064640, 0x00234E76);  // 00234E71 call 0x00064640
        Push(c, c.ecx);  // 00234E76 push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234E77 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 00234E7B movss [esp], xmm0
        Push(c, 0x0u);  // 00234E80 push 0x00
        c.eax = c.esp + 0xCu;  // 00234E82 lea eax, [esp+0x0C]
        Push(c, 0x0u);  // 00234E86 push 0x00
        Push(c, c.eax);  // 00234E88 push eax
        CallAt(c, 0x0005DED0, 0x00234E8E);  // 00234E89 call 0x0005DED0
        LoadSS(c, 0, R32(0x8DB194u));  // 00234E8E movss xmm0, dword ptr [0x008DB194]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E514u));  // 00234E96 mulss xmm0, [0x0095E514]
        c.esp = c.esp + 0x10u;  // 00234E9E add esp, 0x10
        c.ecx = c.esp + 0x4u;  // 00234EA1 lea ecx, [esp+0x04]
        W32(c.esp, c.xmm[0].u[0]);  // 00234EA5 movss [esp], xmm0
        Push(c, c.ecx);  // 00234EAA push ecx
        CallAt(c, 0x0005DF20, 0x00234EB0);  // 00234EAB call 0x0005DF20
        c.edx = c.esp + 0x8u;  // 00234EB0 lea edx, [esp+0x08]
        Push(c, 0x80000000u);  // 00234EB4 push 0x80000000
        Push(c, c.edx);  // 00234EB9 push edx
        CallAt(c, 0x0005DEB0, 0x00234EBF);  // 00234EBA call 0x0005DEB0
        Push(c, 0x0u);  // 00234EBF push 0x00
        c.eax = c.esp + 0x14u;  // 00234EC1 lea eax, [esp+0x14]
        Push(c, 0x0u);  // 00234EC5 push 0x00
        Push(c, c.eax);  // 00234EC7 push eax
        CallAt(c, 0x0005DE40, 0x00234ECD);  // 00234EC8 call 0x0005DE40
        c.ecx = c.esp + 0x1Cu;  // 00234ECD lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00234ED1 push ecx
        CallAt(c, 0x0005E270, 0x00234ED7);  // 00234ED2 call 0x0005E270
        c.esp = c.esp + 0x20u;  // 00234ED7 add esp, 0x20
        CallAt(c, 0x0005E730, 0x00234EDF);  // 00234EDA call 0x0005E730
        CallAt(c, 0x00045EF0, 0x00234EE4);  // 00234EDF call 0x00045EF0
    }
    c.esp = c.esp + 0xC8u;  // 00234EE4 add esp, 0xC8
    return Ret(c);  // 00234EEA ret
}

// R_DrawBackBufferOverlay (00234EF0): two full-screen quads in scenes of their own (no clears, colour write mask
// 0x10101): a plain one, then the back buffer texture over it with blend mode 8; nothing calls it
void R_DrawBackBufferOverlay(X86Context& c) {
    c.esp = c.esp - 0x64u;  // 00234EF0 sub esp, 0x64
    Push(c, 0x1u);  // 00234EF3 push 0x01
    CallAt(c, 0x00062FC0, 0x00234EFA);  // 00234EF5 call 0x00062FC0
    Push(c, 0x0u);  // 00234EFA push 0x00
    CallAt(c, 0x0005E430, 0x00234F01);  // 00234EFC call 0x0005E430
    Push(c, 0x10101u);  // 00234F01 push 0x10101
    CallAt(c, 0x0005E470, 0x00234F0B);  // 00234F06 call 0x0005E470
    c.eax = c.esp + 0xCu;  // 00234F0B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00234F0F push eax
    CallAt(c, 0x0005DDB0, 0x00234F15);  // 00234F10 call 0x0005DDB0
    CallAt(c, 0x00064650, 0x00234F1A);  // 00234F15 call 0x00064650
    c.esp = c.esp + 0xCu;  // 00234F1A add esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234F1D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00234F21 movss [esp], xmm0
    CallAt(c, 0x00064640, 0x00234F2B);  // 00234F26 call 0x00064640
    Push(c, c.ecx);  // 00234F2B push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234F2C cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00234F30 movss [esp], xmm0
    Push(c, 0x0u);  // 00234F35 push 0x00
    c.ecx = c.esp + 0xCu;  // 00234F37 lea ecx, [esp+0x0C]
    Push(c, 0x0u);  // 00234F3B push 0x00
    Push(c, c.ecx);  // 00234F3D push ecx
    CallAt(c, 0x0005DED0, 0x00234F43);  // 00234F3E call 0x0005DED0
    c.edx = c.esp + 0x14u;  // 00234F43 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00234F47 push edx
    CallAt(c, 0x0005E270, 0x00234F4D);  // 00234F48 call 0x0005E270
    CallAt(c, 0x0005E730, 0x00234F52);  // 00234F4D call 0x0005E730
    Push(c, 0x1u);  // 00234F52 push 0x01
    CallAt(c, 0x00062FC0, 0x00234F59);  // 00234F54 call 0x00062FC0
    Push(c, 0x0u);  // 00234F59 push 0x00
    CallAt(c, 0x0005E430, 0x00234F60);  // 00234F5B call 0x0005E430
    Push(c, 0x10101u);  // 00234F60 push 0x10101
    CallAt(c, 0x0005E470, 0x00234F6A);  // 00234F65 call 0x0005E470
    c.eax = c.esp + 0x24u;  // 00234F6A lea eax, [esp+0x24]
    Push(c, c.eax);  // 00234F6E push eax
    CallAt(c, 0x0005DDB0, 0x00234F74);  // 00234F6F call 0x0005DDB0
    CallAt(c, 0x0006AAE0, 0x00234F79);  // 00234F74 call 0x0006AAE0
    Push(c, c.eax);  // 00234F79 push eax
    c.ecx = c.esp + 0x2Cu;  // 00234F7A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00234F7E push ecx
    CallAt(c, 0x0005DE20, 0x00234F84);  // 00234F7F call 0x0005DE20
    CallAt(c, 0x00064650, 0x00234F89);  // 00234F84 call 0x00064650
    c.esp = c.esp + 0x2Cu;  // 00234F89 add esp, 0x2C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234F8C cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00234F90 movss [esp], xmm0
    CallAt(c, 0x00064640, 0x00234F9A);  // 00234F95 call 0x00064640
    Push(c, c.ecx);  // 00234F9A push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00234F9B cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00234F9F movss [esp], xmm0
    Push(c, 0x0u);  // 00234FA4 push 0x00
    c.edx = c.esp + 0xCu;  // 00234FA6 lea edx, [esp+0x0C]
    Push(c, 0x0u);  // 00234FAA push 0x00
    Push(c, c.edx);  // 00234FAC push edx
    CallAt(c, 0x0005DED0, 0x00234FB2);  // 00234FAD call 0x0005DED0
    Push(c, 0x0u);  // 00234FB2 push 0x00
    c.eax = c.esp + 0x18u;  // 00234FB4 lea eax, [esp+0x18]
    Push(c, 0x8u);  // 00234FB8 push 0x08
    Push(c, c.eax);  // 00234FBA push eax
    CallAt(c, 0x0005DE40, 0x00234FC0);  // 00234FBB call 0x0005DE40
    c.ecx = c.esp + 0x20u;  // 00234FC0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00234FC4 push ecx
    CallAt(c, 0x0005E270, 0x00234FCA);  // 00234FC5 call 0x0005E270
    CallAt(c, 0x0005E730, 0x00234FCF);  // 00234FCA call 0x0005E730
    c.esp = c.esp + 0x88u;  // 00234FCF add esp, 0x88
    return Ret(c);  // 00234FD5 ret
}

// R_SetFogScale (00235270): 0x95E514 set: 0x83EB7C when bit 0 of 0x95E600 is set, else the scene's +0x1C, or
// 0x83EB78 when that is 0
void R_SetFogScale(X86Context& c) {
    if ((uint32_t(R8(0x95E600u)) & 0x1u) != 0) {  // 00235277 jz 0x0023528A
        LoadSS(c, 0, R32(0x83EB7Cu));  // 00235279 movss xmm0, dword ptr [0x0083EB7C]
        W32(0x95E514u, c.xmm[0].u[0]);  // 00235281 movss [0x0095E514], xmm0
        return Ret(c);  // 00235289 ret
    }
    c.ecx = R32(0x95E378u);  // 0023528A mov ecx, [0x0095E378]
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 00235290 movss xmm0, dword ptr [ecx+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0023529C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002352A0 jnp 0x002352AB
        W32(0x95E514u, c.xmm[0].u[0]);  // 002352A2 movss [0x0095E514], xmm0
        return Ret(c);  // 002352AA ret
    }
    LoadSS(c, 0, R32(0x83EB78u));  // 002352AB movss xmm0, dword ptr [0x0083EB78]
    W32(0x95E514u, c.xmm[0].u[0]);  // 002352B3 movss [0x0095E514], xmm0
    return Ret(c);  // 002352BB ret
}

// myGLMultMatrix (002352C0)
// out = a * b (row-major 4x4 floats, row by row, each element summed in the game's order; out may be a or b, read
// as the game's code reads them). Returns the last element and the last product
void myGLMultMatrix(X86Context& c) {
    Push(c, c.esi);  // 002352C0 push esi
    c.eax = c.eax + 0x8u;  // 002352C1 add eax, 0x08
    c.edx = c.edx + 0x8u;  // 002352C4 add edx, 0x08
    c.esi = 0x4u;  // 002352C7 mov esi, 0x04
    // 002352CC lea esp, [esp] (filler)
loc_002352D0:
    LoadSS(c, 0, R32(c.eax));  // 002352D0 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x20u));  // 002352D4 mulss xmm0, [ecx+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x30u));  // 002352D9 movss xmm1, dword ptr [ecx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002352DE mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002352E3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002352E7 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 002352EC mulss xmm1, [eax-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002352F1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax - 0x8u));  // 002352F5 movss xmm1, dword ptr [eax-0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 002352FA mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002352FE addss xmm0, xmm1
    W32(c.edx - 0x8u, c.xmm[0].u[0]);  // 00235302 movss [edx-0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00235307 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x34u));  // 0023530C mulss xmm0, [ecx+0x34]
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 00235311 movss xmm1, dword ptr [eax-0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x14u));  // 00235316 mulss xmm1, [ecx+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023531B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 0023531F movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00235324 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235328 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax - 0x8u));  // 0023532C movss xmm1, dword ptr [eax-0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00235331 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235336 addss xmm0, xmm1
    W32(c.edx - 0x4u, c.xmm[0].u[0]);  // 0023533A movss [edx-0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023533F movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x38u));  // 00235344 mulss xmm0, [ecx+0x38]
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 00235349 movss xmm1, dword ptr [eax-0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x18u));  // 0023534E mulss xmm1, [ecx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235353 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax - 0x8u));  // 00235357 movss xmm1, dword ptr [eax-0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0023535C mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235361 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 00235365 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0023536A mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023536E addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 00235372 movss [edx], xmm0
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00235376 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x3Cu));  // 0023537B mulss xmm1, [ecx+0x3C]
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));  // 00235380 movss xmm0, dword ptr [ecx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 00235385 mulss xmm0, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235389 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 0023538D movss xmm1, dword ptr [eax-0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x1Cu));  // 00235392 mulss xmm1, [ecx+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235397 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 0023539B movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x8u));  // 002353A0 mulss xmm1, [eax-0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002353A5 addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002353A9 movss [edx+0x04], xmm0
    c.eax = c.eax + 0x10u;  // 002353AE add eax, 0x10
    c.edx = c.edx + 0x10u;  // 002353B1 add edx, 0x10
    c.esi = c.esi - 1u;  // 002353B4 dec esi
    if (c.esi != 0) goto loc_002352D0;  // 002353B5 jnz 0x002352D0
    c.esi = Pop(c);  // 002353BB pop esi
    return Ret(c);  // 002353BC ret
}

// R_TransformPoint (00235730): the point at eax through the 3x4 matrix at 0x95E568, into ecx (in: EAX, ECX)
void R_TransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));  // 00235730 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E574u));  // 00235734 mulss xmm0, [0x0095E574]
    LoadSS(c, 1, R32(0x95E58Cu));  // 0023573C movss xmm1, dword ptr [0x0095E58C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00235744 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235749 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E580u));  // 0023574D movss xmm1, dword ptr [0x0095E580]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00235755 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023575A addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E568u));  // 0023575E addss xmm0, [0x0095E568]
    W32(c.ecx, c.xmm[0].u[0]);  // 00235766 movss [ecx], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0023576A movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E578u));  // 0023576E mulss xmm0, [0x0095E578]
    LoadSS(c, 1, R32(0x95E590u));  // 00235776 movss xmm1, dword ptr [0x0095E590]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 0023577E mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235783 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E584u));  // 00235787 movss xmm1, dword ptr [0x0095E584]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0023578F mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235794 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E56Cu));  // 00235798 addss xmm0, [0x0095E56C]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002357A0 movss [ecx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax));  // 002357A5 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E57Cu));  // 002357A9 mulss xmm0, [0x0095E57C]
    LoadSS(c, 1, R32(0x95E594u));  // 002357B1 movss xmm1, dword ptr [0x0095E594]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002357B9 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002357BE addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E588u));  // 002357C2 movss xmm1, dword ptr [0x0095E588]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002357CA mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002357CF addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E570u));  // 002357D3 addss xmm0, [0x0095E570]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002357DB movss [ecx+0x08], xmm0
    return Ret(c);  // 002357E0 ret
}

// R_RotateVector (002357F0): the vector at eax through the 3x3 part of the matrix at 0x95E568, into ecx (in: EAX,
// ECX)
void R_RotateVector(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));  // 002357F0 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E574u));  // 002357F4 mulss xmm0, [0x0095E574]
    LoadSS(c, 1, R32(0x95E58Cu));  // 002357FC movss xmm1, dword ptr [0x0095E58C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00235804 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235809 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E580u));  // 0023580D movss xmm1, dword ptr [0x0095E580]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00235815 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023581A addss xmm0, xmm1
    W32(c.ecx, c.xmm[0].u[0]);  // 0023581E movss [ecx], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00235822 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E578u));  // 00235826 mulss xmm0, [0x0095E578]
    LoadSS(c, 1, R32(0x95E590u));  // 0023582E movss xmm1, dword ptr [0x0095E590]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00235836 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023583B addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E584u));  // 0023583F movss xmm1, dword ptr [0x0095E584]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00235847 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023584C addss xmm0, xmm1
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00235850 movss [ecx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00235855 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E57Cu));  // 00235859 mulss xmm0, [0x0095E57C]
    LoadSS(c, 1, R32(0x95E594u));  // 00235861 movss xmm1, dword ptr [0x0095E594]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00235869 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023586E addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E588u));  // 00235872 movss xmm1, dword ptr [0x0095E588]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0023587A mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023587F addss xmm0, xmm1
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00235883 movss [ecx+0x08], xmm0
    return Ret(c);  // 00235888 ret
}

// R_EmptyUnused_235A30 (00235A30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A30(X86Context& c) {
    return Ret(c);  // 00235A30 ret
}

// R_EmptyUnused_235A40 (00235A40): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A40(X86Context& c) {
    return Ret(c);  // 00235A40 ret
}

// R_EmptyUnused_235A50 (00235A50): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A50(X86Context& c) {
    return Ret(c);  // 00235A50 ret
}

// R_EmptyUnused_235A60 (00235A60): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A60(X86Context& c) {
    return Ret(c);  // 00235A60 ret
}

// R_IsCurrentFrame (00235A70): 1 when the object's frame stamp (+0xFC) is the current frame (0x985414), else 0 (in:
// ECX)
void R_IsCurrentFrame(X86Context& c) {
    c.edx = R32(c.ecx + 0xFCu);  // 00235A70 mov edx, [ecx+0xFC]
    c.ecx = R32(0x985414u);  // 00235A76 mov ecx, [0x00985414]
    c.eax = 0u;  // 00235A7C xor eax, eax
    SetLow8(c.eax, (c.edx == c.ecx) ? 1u : 0u);  // 00235A80 setz al
    return Ret(c);  // 00235A83 ret
}

// R_StampCurrentFrame (00235A90): the object's frame stamp (+0xFC) set to the current frame (0x985414) (in: ECX)
void R_StampCurrentFrame(X86Context& c) {
    c.eax = R32(0x985414u);  // 00235A90 mov eax, [0x00985414]
    W32(c.ecx + 0xFCu, c.eax);  // 00235A95 mov [ecx+0xFC], eax
    return Ret(c);  // 00235A9B ret
}

// R_SubtractHeader (00235AA0): eax - 0x80 (in: EAX)
void R_SubtractHeader(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;  // 00235AA0 add eax, 0xFFFFFF80
    return Ret(c);  // 00235AA3 ret
}

// R_ClearRecord18 (00235AB0): 0x18 words at edx cleared; edx returned (in: EDX)
void R_ClearRecord18(X86Context& c) {
    Push(c, c.edi);  // 00235AB0 push edi
    c.eax = 0u;  // 00235AB1 xor eax, eax
    c.ecx = 0x18u;  // 00235AB3 mov ecx, 0x18
    c.edi = c.edx;  // 00235AB8 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 00235ABA rep stosd
    c.eax = c.edx;  // 00235ABC mov eax, edx
    c.edi = Pop(c);  // 00235ABE pop edi
    return Ret(c);  // 00235ABF ret
}

// R_EmptyUnused_235AC0 (00235AC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235AC0(X86Context& c) {
    return Ret(c);  // 00235AC0 ret
}

// GLimp_Init (00235AD0)
// the renderer's default configuration (glConfig at 0x0095e740): its strings, 640 x 480, 60 Hz, the rest cleared
void GLimp_Init(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00235AD0 movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0x18u;  // 00235AD8 mov eax, 0x18
    c.ecx = 0x8u;  // 00235ADD mov ecx, 0x08
    W32(0x95E760u, c.eax);  // 00235AE2 mov [0x0095E760], eax
    W32(0x95E764u, c.eax);  // 00235AE7 mov [0x0095E764], eax
    c.eax = 0u;  // 00235AEC xor eax, eax
    W32(0x95E774u, c.xmm[0].u[0]);  // 00235AEE movss [0x0095E774], xmm0
    LoadSS(c, 0, R32(0x83EB80u));  // 00235AF6 movss xmm0, dword ptr [0x0083EB80]
    W32(0x95E740u, 0x83C0E8u);  // 00235AFE mov dword ptr [0x0095E740], 0x83C0E8
    W32(0x95E744u, 0x83C0D8u);  // 00235B08 mov dword ptr [0x0095E744], 0x83C0D8
    W32(0x95E748u, 0x83C0CCu);  // 00235B12 mov dword ptr [0x0095E748], 0x83C0CC
    W32(0x95E74Cu, 0x83C0A8u);  // 00235B1C mov dword ptr [0x0095E74C], 0x83C0A8
    W32(0x95E750u, 0x83C0A0u);  // 00235B26 mov dword ptr [0x0095E750], 0x83C0A0
    W32(0x95E754u, 0x200u);  // 00235B30 mov dword ptr [0x0095E754], 0x200
    W32(0x95E758u, 0x2u);  // 00235B3A mov dword ptr [0x0095E758], 0x02
    W32(0x95E75Cu, c.ecx);  // 00235B44 mov [0x0095E75C], ecx
    W32(0x95E768u, c.ecx);  // 00235B4A mov [0x0095E768], ecx
    W32(0x95E76Cu, c.eax);  // 00235B50 mov [0x0095E76C], eax
    W32(0x95E770u, c.eax);  // 00235B55 mov [0x0095E770], eax
    W32(0x95E778u, c.eax);  // 00235B5A mov [0x0095E778], eax
    W32(0x95E77Cu, c.eax);  // 00235B5F mov [0x0095E77C], eax
    W32(0x95E780u, c.eax);  // 00235B64 mov [0x0095E780], eax
    W32(0x95E784u, c.eax);  // 00235B69 mov [0x0095E784], eax
    W32(0x95E788u, c.eax);  // 00235B6E mov [0x0095E788], eax
    W32(0x95E78Cu, c.eax);  // 00235B73 mov [0x0095E78C], eax
    W32(0x95E790u, c.eax);  // 00235B78 mov [0x0095E790], eax
    W32(0x95E794u, c.eax);  // 00235B7D mov [0x0095E794], eax
    W32(0x95E798u, c.eax);  // 00235B82 mov [0x0095E798], eax
    W32(0x95E79Cu, c.eax);  // 00235B87 mov [0x0095E79C], eax
    W32(0x95E7A0u, c.eax);  // 00235B8C mov [0x0095E7A0], eax
    W32(0x95E7A4u, c.eax);  // 00235B91 mov [0x0095E7A4], eax
    W32(0x95E7A8u, c.eax);  // 00235B96 mov [0x0095E7A8], eax
    W32(0x95E7ACu, c.eax);  // 00235B9B mov [0x0095E7AC], eax
    W32(0x95E7B0u, c.eax);  // 00235BA0 mov [0x0095E7B0], eax
    W32(0x95E7B4u, c.eax);  // 00235BA5 mov [0x0095E7B4], eax
    W32(0x95E7B8u, c.eax);  // 00235BAA mov [0x0095E7B8], eax
    W32(0x95E7BCu, c.eax);  // 00235BAF mov [0x0095E7BC], eax
    W32(0x95E7C0u, c.eax);  // 00235BB4 mov [0x0095E7C0], eax
    W32(0x95E7C4u, 0x280u);  // 00235BB9 mov dword ptr [0x0095E7C4], 0x280
    W32(0x95E7C8u, 0x1E0u);  // 00235BC3 mov dword ptr [0x0095E7C8], 0x1E0
    W32(0x95E7CCu, c.xmm[0].u[0]);  // 00235BCD movss [0x0095E7CC], xmm0
    W32(0x95E7D0u, 0x3Cu);  // 00235BD5 mov dword ptr [0x0095E7D0], 0x3C
    W32(0x95E7D4u, c.eax);  // 00235BDF mov [0x0095E7D4], eax
    W32(0x95E7D8u, c.eax);  // 00235BE4 mov [0x0095E7D8], eax
    W32(0x95E7DCu, c.eax);  // 00235BE9 mov [0x0095E7DC], eax
    return Ret(c);  // 00235BEE ret
}

// GLimp_EmptyUnused_235BF0 (00235BF0)
void GLimp_EmptyUnused_235BF0(X86Context& c) {
    return Ret(c);  // 00235BF0 ret
}

// GLimp_EmptyUnused_235C00 (00235C00)
void GLimp_EmptyUnused_235C00(X86Context& c) {
    return Ret(c);  // 00235C00 ret
}

// GLimp_EmptyUnused_235C10 (00235C10)
void GLimp_EmptyUnused_235C10(X86Context& c) {
    return Ret(c);  // 00235C10 ret
}

// R_EmptyUnused_235C70 (00235C70): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C70(X86Context& c) {
    return Ret(c);  // 00235C70 ret
}

// R_EmptyUnused_235C80 (00235C80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C80(X86Context& c) {
    return Ret(c);  // 00235C80 ret
}

// R_EmptyUnused_235C90 (00235C90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C90(X86Context& c) {
    return Ret(c);  // 00235C90 ret
}

// R_EmptyUnused_235CA0 (00235CA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235CA0(X86Context& c) {
    return Ret(c);  // 00235CA0 ret
}

// R_EmptyUnused_235CB0 (00235CB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235CB0(X86Context& c) {
    return Ret(c);  // 00235CB0 ret
}

// R_EmptyUnused_235D20 (00235D20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235D20(X86Context& c) {
    return Ret(c);  // 00235D20 ret
}

// R_EmptyUnused_235D30 (00235D30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235D30(X86Context& c) {
    return Ret(c);  // 00235D30 ret
}

// RE_SetFarCullDist (00235DC0)
// the far cull distance: none (0) unless above 0
void RE_SetFarCullDist(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};  // 00235DC0 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00235DC3 movss xmm1, dword ptr [esp+0x04]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(0x95E2CCu, c.xmm[0].u[0]);  // 00235DCC movss [0x0095E2CC], xmm0
    if (!(fa >= fb)) {  // 00235DD4 jnb 0x00235DDE
        W32(0x95E2CCu, c.xmm[1].u[0]);  // 00235DD6 movss [0x0095E2CC], xmm1
    }
    return Ret(c);  // 00235DDE ret
}

// R_CullPortal (00235E30)
// R_CullPortal (eax the portal, ecx the plane count, edx the planes): eax 1 when culled, else 0; ecx and edx as the
// loops leave them; xmm0 and xmm1 the last point's dot product and last product
void R_CullPortal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00235E30 push ebx
    Push(c, c.esi);  // 00235E31 push esi
    c.esi = c.ecx;  // 00235E32 mov esi, ecx
    ua = c.esi;
    Push(c, c.edi);  // 00235E36 push edi
    if (ua == 0) goto loc_00235E80;  // 00235E37 jz 0x00235E80
    c.edi = R32(c.eax + 0x18u);  // 00235E39 mov edi, [eax+0x18]
    c.ebx = R32(c.eax + 0x1Cu);  // 00235E3C mov ebx, [eax+0x1C]
loc_00235E40:
    c.eax = c.edi;  // 00235E40 mov eax, edi
    c.ecx = c.ebx;  // 00235E42 mov ecx, ebx
loc_00235E44:
    if (c.ecx == 0) goto loc_00235E86;  // 00235E46 jz 0x00235E86
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00235E48 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x8u));  // 00235E4D mulss xmm0, [edx+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00235E52 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 00235E57 mulss xmm1, [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235E5C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 00235E60 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 00235E64 mulss xmm1, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235E68 addss xmm0, xmm1
    if (!(c.xmm[0].f[0] > F(c.edx + 0xCu))) {  // 00235E70 jnbe 0x00235E78
        c.ecx = c.ecx - 1u;  // 00235E72 dec ecx
        c.eax = c.eax + 0x10u;  // 00235E73 add eax, 0x10
        goto loc_00235E44;  // 00235E76 jmp 0x00235E44
    }
    c.esi = c.esi - 1u;  // 00235E78 dec esi
    c.edx = c.edx + 0x14u;  // 00235E79 add edx, 0x14
    if (c.esi != 0) goto loc_00235E40;  // 00235E7E jnz 0x00235E40
loc_00235E80:
    c.edi = Pop(c);  // 00235E80 pop edi
    c.esi = Pop(c);  // 00235E81 pop esi
    c.eax = 0u;  // 00235E82 xor eax, eax
    c.ebx = Pop(c);  // 00235E84 pop ebx
    return Ret(c);  // 00235E85 ret
loc_00235E86:
    c.edi = Pop(c);  // 00235E86 pop edi
    c.esi = Pop(c);  // 00235E87 pop esi
    c.eax = 0x1u;  // 00235E88 mov eax, 0x01
    c.ebx = Pop(c);  // 00235E8D pop ebx
    return Ret(c);  // 00235E8E ret
}

// R_EmptyUnused_235F80 (00235F80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235F80(X86Context& c) {
    return Ret(c);  // 00235F80 ret
}

// R_EmptyUnused_235F90 (00235F90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235F90(X86Context& c) {
    return Ret(c);  // 00235F90 ret
}

// R_EmptyUnused_235FA0 (00235FA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FA0(X86Context& c) {
    return Ret(c);  // 00235FA0 ret
}

// R_EmptyUnused_235FB0 (00235FB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FB0(X86Context& c) {
    return Ret(c);  // 00235FB0 ret
}

// R_EmptyUnused_235FC0 (00235FC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FC0(X86Context& c) {
    return Ret(c);  // 00235FC0 ret
}

// Func_00235FE0 (00235FE0)
// RE_EndFrame: nglEndFrame (0x64ec0), then on into 0x234cf0
void Func_00235FE0(X86Context& c) {
    CallAt(c, 0x00064EC0, 0x00235FE5);  // 00235FE0 call 0x00064EC0
    return Jump(c, 0x00234CF0);  // 00235FE5 jmp 0x00234CF0
}

// RE_StretchPic (002360F0)
// a 2D picture added to the current scene (when there is one, 0x0090259c) as a quad of the frame: (x, y) to
// (x + w, y + h), texture coordinates (s0, t0) to (s1, t1), the color RE_SetColor kept (0x0095e6d0) and the shader as
// its texture; the quad is built in the game's frame (0x64 bytes) by the NGL quad calls and copied by
// nglListAddQuad. Returns the eax the game's code leaves: 0 with no scene, else nglListAddQuad's
void RE_StretchPic(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 002360F0 mov eax, [0x0090259C]
    c.esp = c.esp - 0x64u;  // 002360F5 sub esp, 0x64
    if (c.eax != 0) {  // 002360FA jz 0x00236195
        c.eax = c.esp;  // 00236100 lea eax, [esp]
        Push(c, c.eax);  // 00236103 push eax
        CallAt(c, 0x0005DDB0, 0x00236109);  // 00236104 call 0x0005DDB0
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 00236109 movss xmm0, dword ptr [esp+0x70]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x78u));  // 0023610F addss xmm0, [esp+0x78]
        c.edx = R32(c.esp + 0x6Cu);  // 00236115 mov edx, [esp+0x6C]
        W32(c.esp, c.xmm[0].u[0]);  // 00236119 movss [esp], xmm0
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0023611E movss xmm0, dword ptr [esp+0x6C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x74u));  // 00236124 addss xmm0, [esp+0x74]
        Push(c, c.ecx);  // 0023612A push ecx
        c.ecx = R32(c.esp + 0x74u);  // 0023612B mov ecx, [esp+0x74]
        W32(c.esp, c.xmm[0].u[0]);  // 0023612F movss [esp], xmm0
        Push(c, c.ecx);  // 00236134 push ecx
        Push(c, c.edx);  // 00236135 push edx
        c.eax = c.esp + 0x10u;  // 00236136 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0023613A push eax
        CallAt(c, 0x0005DED0, 0x00236140);  // 0023613B call 0x0005DED0
        c.ecx = R32(c.esp + 0x98u);  // 00236140 mov ecx, [esp+0x98]
        c.edx = R32(c.esp + 0x94u);  // 00236147 mov edx, [esp+0x94]
        c.eax = R32(c.esp + 0x90u);  // 0023614E mov eax, [esp+0x90]
        Push(c, c.ecx);  // 00236155 push ecx
        c.ecx = R32(c.esp + 0x90u);  // 00236156 mov ecx, [esp+0x90]
        Push(c, c.edx);  // 0023615D push edx
        Push(c, c.eax);  // 0023615E push eax
        Push(c, c.ecx);  // 0023615F push ecx
        c.edx = c.esp + 0x24u;  // 00236160 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00236164 push edx
        CallAt(c, 0x0005DE60, 0x0023616A);  // 00236165 call 0x0005DE60
        c.eax = R32(0x95E6D0u);  // 0023616A mov eax, [0x0095E6D0]
        Push(c, c.eax);  // 0023616F push eax
        c.ecx = c.esp + 0x2Cu;  // 00236170 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00236174 push ecx
        CallAt(c, 0x0005DEB0, 0x0023617A);  // 00236175 call 0x0005DEB0
        c.edx = R32(c.esp + 0xB8u);  // 0023617A mov edx, [esp+0xB8]
        c.eax = c.esp + 0x30u;  // 00236181 lea eax, [esp+0x30]
        Push(c, c.eax);  // 00236185 push eax
        W32(c.esp + 0x94u, c.edx);  // 00236186 mov [esp+0x94], edx
        CallAt(c, 0x0005E270, 0x00236192);  // 0023618D call 0x0005E270
        c.esp = c.esp + 0x34u;  // 00236192 add esp, 0x34
    }
    c.esp = c.esp + 0x64u;  // 00236195 add esp, 0x64
    return Ret(c);  // 00236198 ret
}

// RE_SetColor (002361A0)
// the color for the pictures that follow (0x0095e6d0, A8R8G8B8 from four floats times 255 at 0x0083eb8c, through
// the C library's _ftol), white (-1) for none. Returns the last _ftol's eax (the caller's with none)
void RE_SetColor(X86Context& c) {
    Push(c, c.esi);  // 002361A0 push esi
    c.esi = R32(c.esp + 0x8u);  // 002361A1 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 002361A7 jnz 0x002361B5
        W32(0x95E6D0u, 0xFFFFFFFFu);  // 002361A9 mov dword ptr [0x0095E6D0], 0xFFFFFFFF
        c.esi = Pop(c);  // 002361B3 pop esi
        return Ret(c);  // 002361B4 ret
    }
    x87_push(c, double(F(c.esi + 0xCu)));  // 002361B5 fld [esi+0x0C]
    Push(c, c.edi);  // 002361B8 push edi
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002361B9 fmul [0x0083EB8C]
    CallAt(c, 0x001F0BF4, 0x002361C4);  // 002361BF call 0x001F0BF4
    x87_push(c, double(F(c.esi)));  // 002361C4 fld [esi]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002361C6 fmul [0x0083EB8C]
    c.edi = c.eax;  // 002361CC mov edi, eax
    c.edi = c.edi << 8u;  // 002361CE shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x002361D6);  // 002361D1 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x4u)));  // 002361D6 fld [esi+0x04]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002361D9 fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 002361DF or edi, eax
    c.edi = c.edi << 8u;  // 002361E1 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x002361E9);  // 002361E4 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x8u)));  // 002361E9 fld [esi+0x08]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002361EC fmul [0x0083EB8C]
    c.edi = c.edi | c.eax;  // 002361F2 or edi, eax
    c.edi = c.edi << 8u;  // 002361F4 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x002361FC);  // 002361F7 call 0x001F0BF4
    c.edi = c.edi | c.eax;  // 002361FC or edi, eax
    W32(0x95E6D0u, c.edi);  // 002361FE mov [0x0095E6D0], edi
    c.edi = Pop(c);  // 00236204 pop edi
    c.esi = Pop(c);  // 00236205 pop esi
    return Ret(c);  // 00236206 ret
}

// R_EmptyUnused_236210 (00236210): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236210(X86Context& c) {
    return Ret(c);  // 00236210 ret
}

// R_EmptyUnused_236220 (00236220): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236220(X86Context& c) {
    return Ret(c);  // 00236220 ret
}

// RE_LoadWorldMap (00236230)
// the world map: the world data block (0x00988bd8) made current, given the map's load handle
void RE_LoadWorldMap(X86Context& c) {
    c.eax = R32(0x95F6B8u);  // 00236230 mov eax, [0x0095F6B8]
    W32(0x95E608u, 0x988BD8u);  // 00236235 mov dword ptr [0x0095E608], 0x988BD8
    W32(0x988CD8u, c.eax);  // 0023623F mov [0x00988CD8], eax
    return Ret(c);  // 00236244 ret
}

// R_ClearField108 (00236250): the word at eax+0x108 cleared (in: EAX)
void R_ClearField108(X86Context& c) {
    W32(c.eax + 0x108u, 0x0u);  // 00236250 mov dword ptr [eax+0x108], 0x00
    return Ret(c);  // 0023625A ret
}

// R_EmptyUnused_236260 (00236260): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236260(X86Context& c) {
    return Ret(c);  // 00236260 ret
}

// R_GetLightRecord (00236270): the 64-byte record eax in the list at +0x20 (past its 0x30-byte header) (in: ECX,
// EAX)
void R_GetLightRecord(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);  // 00236270 mov edx, [ecx+0x20]
    c.eax = c.eax << 6u;  // 00236273 shl eax, 0x06
    c.eax = c.eax + c.edx * 1 + 0x30u;  // 00236276 lea eax, [eax+edx*1+0x30]
    return Ret(c);  // 0023627A ret
}

// R_InverseTransformPoint (00236280): the point at edx less the matrix origin (eax+0x30) through the transposed 3x3
// matrix at eax, into ecx (in: EDX, EAX, ECX)
void R_InverseTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 00236280 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x34u);  // 00236285 subss xmm1, [eax+0x34]
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 0023628A movss xmm2, dword ptr [edx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x38u);  // 0023628F subss xmm2, [eax+0x38]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 00236294 movss xmm3, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 00236299 movss xmm4, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.edx));  // 0023629E movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x30u);  // 002362A2 subss xmm0, [eax+0x30]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002362A7 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002362AB mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002362AF addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax));  // 002362B3 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002362B7 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002362BB addss xmm3, xmm4
    W32(c.ecx, c.xmm[3].u[0]);  // 002362BF movss [ecx], xmm3
    LoadSS(c, 3, R32(c.eax + 0x18u));  // 002362C3 movss xmm3, dword ptr [eax+0x18]
    LoadSS(c, 4, R32(c.eax + 0x14u));  // 002362C8 movss xmm4, dword ptr [eax+0x14]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002362CD mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002362D1 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002362D5 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 002362D9 movss xmm4, dword ptr [eax+0x10]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002362DE mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002362E2 addss xmm3, xmm4
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);  // 002362E6 movss [ecx+0x04], xmm3
    LoadSS(c, 3, R32(c.eax + 0x28u));  // 002362EB movss xmm3, dword ptr [eax+0x28]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002362F0 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x24u));  // 002362F4 movss xmm2, dword ptr [eax+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002362F9 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002362FD movss xmm1, dword ptr [eax+0x20]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00236302 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00236306 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0023630A addss xmm3, xmm1
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);  // 0023630E movss [ecx+0x08], xmm3
    return Ret(c);  // 00236313 ret
}

// R_TransformPointByMatrix (00236320): the point at ecx through the 4x3 matrix at eax (rows +0, +0x10, +0x20, origin
// +0x30), into edx (in: EAX, ECX, EDX)
void R_TransformPointByMatrix(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 00236320 movss xmm0, dword ptr [eax+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x8u));  // 00236325 mulss xmm0, [ecx+0x08]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 0023632A movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 0023632F mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00236334 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 00236338 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0023633C mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00236340 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x30u));  // 00236344 addss xmm0, [eax+0x30]
    W32(c.edx, c.xmm[0].u[0]);  // 00236349 movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023634D movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00236352 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 00236356 movss xmm1, dword ptr [eax+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0023635B mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00236360 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 00236364 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00236369 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023636E addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x34u));  // 00236372 addss xmm0, [eax+0x34]
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00236377 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023637C movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00236381 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 00236385 movss xmm1, dword ptr [eax+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0023638A mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023638F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 00236393 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00236398 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023639D addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x38u));  // 002363A1 addss xmm0, [eax+0x38]
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002363A6 movss [edx+0x08], xmm0
    return Ret(c);  // 002363AB ret
}

// R_GetByte2F (002363B0): the byte at eax+0x2F (in: EAX)
void R_GetByte2F(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Fu));  // 002363B0 movzx eax, byte ptr [eax+0x2F]
    return Ret(c);  // 002363B4 ret
}

// R_GetFirstWord_2363C0 (002363C0): the word at eax (in: EAX)
void R_GetFirstWord_2363C0(X86Context& c) {
    c.eax = R32(c.eax);  // 002363C0 mov eax, [eax]
    return Ret(c);  // 002363C2 ret
}

// R_AddSceneSurfaces (00247320): the projection set up, the world's surfaces added when the world (0x95E608) has
// nodes (+0x100), then on into R_AddEntitySurfaces when there are entities (0x8DB148)
void R_AddSceneSurfaces(X86Context& c) {
    CallAt(c, 0x00236FB0, 0x00247325);  // 00247320 call 0x00236FB0
    c.eax = R32(0x95E608u);  // 00247325 mov eax, [0x0095E608]
    if (c.eax == 0) goto loc_0024733D;  // 0024732C jz 0x0024733D
    c.ecx = R32(c.eax + 0x100u);  // 0024732E mov ecx, [eax+0x100]
    if (c.ecx == 0) goto loc_0024733D;  // 00247336 jz 0x0024733D
    CallAt(c, 0x00246FA0, 0x0024733D);  // 00247338 call 0x00246FA0
loc_0024733D:
    c.eax = R32(0x8DB148u);  // 0024733D mov eax, [0x008DB148]
    if (c.eax != 0) {  // 00247344 jz 0x0024734B
        return Jump(c, 0x00246D60);  // 00247346 jmp 0x00246D60
    }
    return Ret(c);  // 0024734B ret
}

// R_EmptyUnused_247B10 (00247B10): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_247B10(X86Context& c) {
    return Ret(c);  // 00247B10 ret
}

// R_EmptyUnused_247B20 (00247B20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_247B20(X86Context& c) {
    return Ret(c);  // 00247B20 ret
}

// R_ClearGlobal94D4D8 (00247C70): the word at 0x94D4D8 cleared
void R_ClearGlobal94D4D8(X86Context& c) {
    W32(0x94D4D8u, 0x0u);  // 00247C70 mov dword ptr [0x0094D4D8], 0x00
    return Ret(c);  // 00247C7A ret
}

// R_SetGlobal8DB08C (002483A0): eax stored at 0x8DB08C (in: EAX)
void R_SetGlobal8DB08C(X86Context& c) {
    W32(0x8DB08Cu, c.eax);  // 002483A0 mov [0x008DB08C], eax
    return Ret(c);  // 002483A5 ret
}

// R_EmptyUnused_2483B0 (002483B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483B0(X86Context& c) {
    return Ret(c);  // 002483B0 ret
}

// R_EmptyUnused_2483C0 (002483C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483C0(X86Context& c) {
    return Ret(c);  // 002483C0 ret
}

// R_EmptyUnused_2483D0 (002483D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483D0(X86Context& c) {
    return Ret(c);  // 002483D0 ret
}

// R_EmptyUnused_2483E0 (002483E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483E0(X86Context& c) {
    return Ret(c);  // 002483E0 ret
}

// R_EmptyUnused_2483F0 (002483F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483F0(X86Context& c) {
    return Ret(c);  // 002483F0 ret
}

// R_EmptyUnused_248400 (00248400): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_248400(X86Context& c) {
    return Ret(c);  // 00248400 ret
}

// R_ReturnZeroShort (00248450): returns 0 in ax
void R_ReturnZeroShort(X86Context& c) {
    SetLow16(c.eax, 0u);  // 00248450 xor ax, ax
    return Ret(c);  // 00248453 ret
}

// R_EmptyUnused_248560 (00248560): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_248560(X86Context& c) {
    return Ret(c);  // 00248560 ret
}

// R_ReturnZero_248610 (00248610): returns 0
void R_ReturnZero_248610(X86Context& c) {
    c.eax = 0u;  // 00248610 xor eax, eax
    return Ret(c);  // 00248612 ret
}

// R_ReturnZero_2488C0 (002488C0): returns 0
void R_ReturnZero_2488C0(X86Context& c) {
    c.eax = 0u;  // 002488C0 xor eax, eax
    return Ret(c);  // 002488C2 ret
}

// MatrixInverse4x4 (00294610)
// MatrixInverse4x4: the inverse of a general 4x4 matrix (rows of four floats) by cofactors (Intel's SSE sample):
// products of pairs from the last two columns of the lower rows give the first two output rows, products from the
// first two columns of the upper rows the last two; each is the transposed cofactor. The determinant is the first input
// column against the first output row, and every output word is scaled by 1.0 (0x0083eb20) over it. All of in is read
// before out is written, so out may be in. eax out + 0x48, ecx 0, xmm0 the last output word, xmm1 the scale
void MatrixInverse4x4(X86Context& c) {
    c.esp = c.esp - 0x70u;  // 00294610 sub esp, 0x70
    LoadSS(c, 6, R32(c.eax + 0x20u));  // 00294613 movss xmm6, dword ptr [eax+0x20]
    W32(c.esp + 0x38u, c.xmm[6].u[0]);  // 00294618 movss [esp+0x38], xmm6
    LoadSS(c, 6, R32(c.eax + 0x24u));  // 0029461E movss xmm6, dword ptr [eax+0x24]
    W32(c.esp + 0x48u, c.xmm[6].u[0]);  // 00294623 movss [esp+0x48], xmm6
    LoadSS(c, 6, R32(c.eax + 0x2Cu));  // 00294629 movss xmm6, dword ptr [eax+0x2C]
    LoadSS(c, 7, R32(c.eax + 0x28u));  // 0029462E movss xmm7, dword ptr [eax+0x28]
    W32(c.esp + 0x68u, c.xmm[6].u[0]);  // 00294633 movss [esp+0x68], xmm6
    LoadSS(c, 6, R32(c.eax + 0x30u));  // 00294639 movss xmm6, dword ptr [eax+0x30]
    W32(c.esp + 0x3Cu, c.xmm[6].u[0]);  // 0029463E movss [esp+0x3C], xmm6
    LoadSS(c, 6, R32(c.eax + 0x34u));  // 00294644 movss xmm6, dword ptr [eax+0x34]
    W32(c.esp + 0x4Cu, c.xmm[6].u[0]);  // 00294649 movss [esp+0x4C], xmm6
    LoadSS(c, 6, R32(c.eax + 0x38u));  // 0029464F movss xmm6, dword ptr [eax+0x38]
    LoadSS(c, 4, R32(c.eax + 0x14u));  // 00294654 movss xmm4, dword ptr [eax+0x14]
    LoadSS(c, 5, R32(c.eax + 0x1Cu));  // 00294659 movss xmm5, dword ptr [eax+0x1C]
    W32(c.esp + 0x5Cu, c.xmm[6].u[0]);  // 0029465E movss [esp+0x5C], xmm6
    LoadSS(c, 6, R32(c.eax + 0x3Cu));  // 00294664 movss xmm6, dword ptr [eax+0x3C]
    W32(c.esp + 0x6Cu, c.xmm[6].u[0]);  // 00294669 movss [esp+0x6C], xmm6
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0029466F mulss xmm6, xmm7
    W32(c.esp, c.xmm[6].u[0]);  // 00294673 movss [esp], xmm6
    LoadSS(c, 6, R32(c.esp + 0x68u));  // 00294678 movss xmm6, dword ptr [esp+0x68]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x5Cu));  // 0029467E mulss xmm6, [esp+0x5C]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00294684 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[6].u[0]);  // 00294689 movss [esp+0x04], xmm6
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 0029468F movss xmm1, dword ptr [eax+0x0C]
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 00294694 movss [esp+0x44], xmm4
    LoadSS(c, 4, R32(c.eax + 0x18u));  // 0029469A movss xmm4, dword ptr [eax+0x18]
    c.xmm[6] = c.xmm[4];  // 0029469F movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x6Cu));  // 002946A2 mulss xmm6, [esp+0x6C]
    W32(c.esp + 0x8u, c.xmm[6].u[0]);  // 002946A8 movss [esp+0x08], xmm6
    c.xmm[6] = c.xmm[5];  // 002946AE movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x5Cu));  // 002946B1 mulss xmm6, [esp+0x5C]
    W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 002946B7 movss [esp+0x0C], xmm6
    c.xmm[6] = c.xmm[4];  // 002946BD movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x68u));  // 002946C0 mulss xmm6, [esp+0x68]
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 002946C6 movss [esp+0x10], xmm6
    c.xmm[6] = c.xmm[5];  // 002946CC movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002946CF mulss xmm6, xmm7
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 002946D3 movss [esp+0x14], xmm6
    LoadSS(c, 2, R32(c.eax));  // 002946D9 movss xmm2, dword ptr [eax]
    LoadSS(c, 3, R32(c.eax + 0x10u));  // 002946DD movss xmm3, dword ptr [eax+0x10]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002946E2 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002946E8 movss xmm0, dword ptr [eax+0x08]
    c.xmm[6] = c.xmm[0];  // 002946ED movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x6Cu));  // 002946F0 mulss xmm6, [esp+0x6C]
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 002946F6 movss [esp+0x18], xmm6
    c.xmm[6] = c.xmm[1];  // 002946FC movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x5Cu));  // 002946FF mulss xmm6, [esp+0x5C]
    W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 00294705 movss [esp+0x1C], xmm6
    c.xmm[6] = c.xmm[0];  // 0029470B movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x68u));  // 0029470E mulss xmm6, [esp+0x68]
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 00294714 movss [esp+0x20], xmm6
    c.xmm[6] = c.xmm[1];  // 0029471A movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0029471D mulss xmm6, xmm7
    W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 00294721 movss [esp+0x24], xmm6
    W32(c.esp + 0x64u, c.xmm[5].u[0]);  // 00294727 movss [esp+0x64], xmm5
    W32(c.esp + 0x58u, c.xmm[7].u[0]);  // 0029472D movss [esp+0x58], xmm7
    c.xmm[6] = c.xmm[0];  // 00294733 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00294736 mulss xmm6, xmm5
    W32(c.esp + 0x54u, c.xmm[4].u[0]);  // 0029473A movss [esp+0x54], xmm4
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 00294740 movss [esp+0x28], xmm6
    c.xmm[5] = c.xmm[1];  // 00294746 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00294749 mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x48u));  // 0029474D movss xmm4, dword ptr [esp+0x48]
    W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 00294753 movss [esp+0x2C], xmm5
    LoadSS(c, 5, R32(c.esp + 0x4Cu));  // 00294759 movss xmm5, dword ptr [esp+0x4C]
    c.xmm[7] = c.xmm[4];  // 0029475F movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0xCu));  // 00294762 mulss xmm7, [esp+0x0C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x8u));  // 00294768 mulss xmm4, [esp+0x08]
    c.xmm[6] = c.xmm[5];  // 0029476E movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x10u));  // 00294771 mulss xmm6, [esp+0x10]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294777 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x44u));  // 0029477B movss xmm7, dword ptr [esp+0x44]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp));  // 00294781 mulss xmm7, [esp]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294786 addss xmm6, xmm7
    c.xmm[7] = c.xmm[5];  // 0029478A movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x14u));  // 0029478D mulss xmm7, [esp+0x14]
    LoadSS(c, 5, R32(c.esp + 0x4u));  // 00294793 movss xmm5, dword ptr [esp+0x04]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294799 addss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 0029479D movss xmm4, dword ptr [esp+0x44]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002947A3 mulss xmm4, xmm5
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 002947A7 addss xmm7, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002947AB subss xmm6, xmm7
    LoadSS(c, 4, R32(c.esp + 0x48u));  // 002947AF movss xmm4, dword ptr [esp+0x48]
    W32(c.ecx, c.xmm[6].u[0]);  // 002947B5 movss [ecx], xmm6
    LoadSS(c, 6, R32(c.esp + 0x4Cu));  // 002947B9 movss xmm6, dword ptr [esp+0x4C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x24u));  // 002947BF mulss xmm6, [esp+0x24]
    c.xmm[7] = c.xmm[4];  // 002947C5 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x18u));  // 002947C8 mulss xmm7, [esp+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x1Cu));  // 002947CE mulss xmm4, [esp+0x1C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002947D4 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x40u));  // 002947D8 movss xmm7, dword ptr [esp+0x40]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002947DE mulss xmm7, xmm5
    LoadSS(c, 5, R32(c.esp + 0x4Cu));  // 002947E2 movss xmm5, dword ptr [esp+0x4C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x20u));  // 002947E8 mulss xmm5, [esp+0x20]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002947EE addss xmm6, xmm7
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002947F2 addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x40u));  // 002947F6 movss xmm4, dword ptr [esp+0x40]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 002947FC mulss xmm4, [esp]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00294801 addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 00294805 movss xmm4, dword ptr [esp+0x44]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 0029480B subss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x4Cu));  // 0029480F movss xmm5, dword ptr [esp+0x4C]
    W32(c.ecx + 0x4u, c.xmm[6].u[0]);  // 00294815 movss [ecx+0x04], xmm6
    c.xmm[7] = c.xmm[4];  // 0029481A movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x1Cu));  // 0029481D mulss xmm7, [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x18u));  // 00294823 mulss xmm4, [esp+0x18]
    c.xmm[6] = c.xmm[5];  // 00294829 movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x28u));  // 0029482C mulss xmm6, [esp+0x28]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 00294832 mulss xmm5, [esp+0x2C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294838 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x40u));  // 0029483C movss xmm7, dword ptr [esp+0x40]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x8u));  // 00294842 mulss xmm7, [esp+0x08]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294848 addss xmm6, xmm7
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0029484C addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x40u));  // 00294850 movss xmm4, dword ptr [esp+0x40]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0xCu));  // 00294856 mulss xmm4, [esp+0x0C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0029485C addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 00294860 movss xmm4, dword ptr [esp+0x44]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 00294866 subss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x48u));  // 0029486A movss xmm5, dword ptr [esp+0x48]
    W32(c.ecx + 0x8u, c.xmm[6].u[0]);  // 00294870 movss [ecx+0x08], xmm6
    c.xmm[7] = c.xmm[4];  // 00294875 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x20u));  // 00294878 mulss xmm7, [esp+0x20]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x24u));  // 0029487E mulss xmm4, [esp+0x24]
    c.xmm[6] = c.xmm[5];  // 00294884 movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x2Cu));  // 00294887 mulss xmm6, [esp+0x2C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x28u));  // 0029488D mulss xmm5, [esp+0x28]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294893 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x40u));  // 00294897 movss xmm7, dword ptr [esp+0x40]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x14u));  // 0029489D mulss xmm7, [esp+0x14]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002948A3 addss xmm6, xmm7
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002948A7 addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x40u));  // 002948AB movss xmm4, dword ptr [esp+0x40]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x10u));  // 002948B1 mulss xmm4, [esp+0x10]
    c.eax = c.ecx + 0x8u;  // 002948B7 lea eax, [ecx+0x08]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002948BA addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 002948BE movss xmm4, dword ptr [esp+0x38]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 002948C4 subss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x3Cu));  // 002948C8 movss xmm5, dword ptr [esp+0x3C]
    W32(c.ecx + 0xCu, c.xmm[6].u[0]);  // 002948CE movss [ecx+0x0C], xmm6
    c.xmm[7] = c.xmm[4];  // 002948D3 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x8u));  // 002948D6 mulss xmm7, [esp+0x08]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0xCu));  // 002948DC mulss xmm4, [esp+0x0C]
    c.xmm[6] = c.xmm[5];  // 002948E2 movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x14u));  // 002948E5 mulss xmm6, [esp+0x14]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002948EB addss xmm6, xmm7
    c.xmm[7] = c.xmm[3];  // 002948EF movaps xmm7, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x4u));  // 002948F2 mulss xmm7, [esp+0x04]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002948F8 addss xmm6, xmm7
    c.xmm[7] = c.xmm[5];  // 002948FC movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x10u));  // 002948FF mulss xmm7, [esp+0x10]
    LoadSS(c, 5, R32(c.esp));  // 00294905 movss xmm5, dword ptr [esp]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 0029490A addss xmm7, xmm4
    c.xmm[4] = c.xmm[3];  // 0029490E movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294911 mulss xmm4, xmm5
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294915 addss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 00294919 movss xmm4, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0029491F subss xmm6, xmm7
    W32(c.ecx + 0x10u, c.xmm[6].u[0]);  // 00294923 movss [ecx+0x10], xmm6
    c.xmm[6] = c.xmm[4];  // 00294928 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x20u));  // 0029492B mulss xmm6, [esp+0x20]
    c.xmm[7] = c.xmm[2];  // 00294931 movaps xmm7, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x24u));  // 00294934 mulss xmm4, [esp+0x24]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 0029493A mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0029493E addss xmm6, xmm7
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 00294942 movss xmm5, dword ptr [esp+0x38]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x1Cu));  // 00294948 mulss xmm5, [esp+0x1C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0029494E addss xmm6, xmm5
    LoadSS(c, 7, R32(c.esp + 0x38u));  // 00294952 movss xmm7, dword ptr [esp+0x38]
    c.xmm[5] = c.xmm[2];  // 00294958 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x4u));  // 0029495B mulss xmm5, [esp+0x04]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294961 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 00294965 movss xmm5, dword ptr [esp+0x18]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 0029496B mulss xmm7, xmm5
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 0029496F addss xmm4, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 00294973 subss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 00294977 movss xmm4, dword ptr [esp+0x3C]
    W32(c.ecx + 0x14u, c.xmm[6].u[0]);  // 0029497D movss [ecx+0x14], xmm6
    c.xmm[6] = c.xmm[4];  // 00294982 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x2Cu));  // 00294985 mulss xmm6, [esp+0x2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 0029498B mulss xmm4, [esp+0x28]
    c.xmm[7] = c.xmm[2];  // 00294991 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0xCu));  // 00294994 mulss xmm7, [esp+0x0C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0029499A addss xmm6, xmm7
    c.xmm[7] = c.xmm[3];  // 0029499E movaps xmm7, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002949A1 mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002949A5 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x4Cu));  // 002949A9 movss xmm7, dword ptr [esp+0x4C]
    c.xmm[5] = c.xmm[2];  // 002949AF movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x8u));  // 002949B2 mulss xmm5, [esp+0x08]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002949B8 addss xmm4, xmm5
    c.xmm[5] = c.xmm[3];  // 002949BC movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x1Cu));  // 002949BF mulss xmm5, [esp+0x1C]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002949C5 addss xmm4, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 002949C9 subss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 002949CD movss xmm4, dword ptr [esp+0x38]
    W32(c.ecx + 0x18u, c.xmm[6].u[0]);  // 002949D3 movss [ecx+0x18], xmm6
    c.xmm[6] = c.xmm[4];  // 002949D8 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x28u));  // 002949DB mulss xmm6, [esp+0x28]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x2Cu));  // 002949E1 mulss xmm4, [esp+0x2C]
    c.xmm[5] = c.xmm[2];  // 002949E7 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x10u));  // 002949EA mulss xmm5, [esp+0x10]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002949F0 addss xmm5, xmm6
    c.xmm[6] = c.xmm[3];  // 002949F4 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x24u));  // 002949F7 mulss xmm6, [esp+0x24]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002949FD addss xmm5, xmm6
    c.xmm[6] = c.xmm[2];  // 00294A01 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x14u));  // 00294A04 mulss xmm6, [esp+0x14]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294A0A addss xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 00294A0E movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x20u));  // 00294A11 mulss xmm4, [esp+0x20]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294A17 addss xmm6, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 00294A1B subss xmm5, xmm6
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 00294A1F movss xmm4, dword ptr [esp+0x38]
    c.xmm[6] = c.xmm[3];  // 00294A25 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294A28 mulss xmm6, xmm7
    W32(c.esp + 0x8u, c.xmm[6].u[0]);  // 00294A2C movss [esp+0x08], xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00294A32 movss xmm6, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x44u));  // 00294A38 mulss xmm6, [esp+0x44]
    W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 00294A3E movss [esp+0x0C], xmm6
    c.xmm[6] = c.xmm[3];  // 00294A44 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x48u));  // 00294A47 mulss xmm6, [esp+0x48]
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 00294A4D movss [esp+0x10], xmm6
    LoadSS(c, 6, R32(c.esp + 0x38u));  // 00294A53 movss xmm6, dword ptr [esp+0x38]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x44u));  // 00294A59 mulss xmm6, [esp+0x44]
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 00294A5F movss [esp+0x14], xmm6
    c.xmm[6] = c.xmm[2];  // 00294A65 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294A68 mulss xmm6, xmm7
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 00294A6C movss [esp+0x18], xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00294A72 movss xmm6, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x40u));  // 00294A78 mulss xmm6, [esp+0x40]
    W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 00294A7E movss [esp+0x1C], xmm6
    W32(c.ecx + 0x1Cu, c.xmm[5].u[0]);  // 00294A84 movss [ecx+0x1C], xmm5
    LoadSS(c, 5, R32(c.esp + 0x3Cu));  // 00294A89 movss xmm5, dword ptr [esp+0x3C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x48u));  // 00294A8F mulss xmm5, [esp+0x48]
    c.xmm[6] = c.xmm[2];  // 00294A95 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x48u));  // 00294A98 mulss xmm6, [esp+0x48]
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 00294A9E movss [esp+0x20], xmm6
    LoadSS(c, 6, R32(c.esp + 0x38u));  // 00294AA4 movss xmm6, dword ptr [esp+0x38]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x40u));  // 00294AAA mulss xmm6, [esp+0x40]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 00294AB0 mulss xmm4, xmm7
    W32(c.esp, c.xmm[4].u[0]);  // 00294AB4 movss [esp], xmm4
    W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 00294AB9 movss [esp+0x04], xmm5
    LoadSS(c, 7, R32(c.esp + 0x64u));  // 00294ABF movss xmm7, dword ptr [esp+0x64]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294AC5 mulss xmm7, xmm4
    W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 00294AC9 movss [esp+0x24], xmm6
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 00294ACF movss xmm4, dword ptr [esp+0x10]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x6Cu));  // 00294AD5 mulss xmm4, [esp+0x6C]
    c.xmm[6] = c.xmm[2];  // 00294ADB movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x44u));  // 00294ADE mulss xmm6, [esp+0x44]
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 00294AE4 movss [esp+0x28], xmm6
    c.xmm[6] = c.xmm[3];  // 00294AEA movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x40u));  // 00294AED mulss xmm6, [esp+0x40]
    W32(c.esp + 0x2Cu, c.xmm[6].u[0]);  // 00294AF3 movss [esp+0x2C], xmm6
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 00294AF9 movss xmm6, dword ptr [esp+0x0C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x68u));  // 00294AFF mulss xmm6, [esp+0x68]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294B05 addss xmm6, xmm7
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294B09 addss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x64u));  // 00294B0D movss xmm4, dword ptr [esp+0x64]
    LoadSS(c, 7, R32(c.esp + 0x14u));  // 00294B13 movss xmm7, dword ptr [esp+0x14]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294B19 mulss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x8u));  // 00294B1D movss xmm5, dword ptr [esp+0x08]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x68u));  // 00294B23 mulss xmm5, [esp+0x68]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294B29 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x6Cu));  // 00294B2D movss xmm5, dword ptr [esp+0x6C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00294B33 mulss xmm7, xmm5
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 00294B37 addss xmm4, xmm7
    LoadSS(c, 7, R32(c.esp + 0x18u));  // 00294B3B movss xmm7, dword ptr [esp+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 00294B41 subss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x68u));  // 00294B45 movss xmm4, dword ptr [esp+0x68]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294B4B mulss xmm7, xmm4
    W32(c.ecx + 0x20u, c.xmm[6].u[0]);  // 00294B4F movss [ecx+0x20], xmm6
    c.xmm[6] = c.xmm[1];  // 00294B54 movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x4u));  // 00294B57 mulss xmm6, [esp+0x04]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294B5D addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x24u));  // 00294B61 movss xmm7, dword ptr [esp+0x24]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00294B67 mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294B6B addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x1Cu));  // 00294B6F movss xmm7, dword ptr [esp+0x1C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294B75 mulss xmm7, xmm4
    c.xmm[4] = c.xmm[1];  // 00294B79 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 00294B7C mulss xmm4, [esp]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294B81 addss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 00294B85 movss xmm4, dword ptr [esp+0x20]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294B8B mulss xmm4, xmm5
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294B8F addss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x64u));  // 00294B93 movss xmm4, dword ptr [esp+0x64]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 00294B99 subss xmm6, xmm7
    W32(c.ecx + 0x24u, c.xmm[6].u[0]);  // 00294B9D movss [ecx+0x24], xmm6
    LoadSS(c, 6, R32(c.esp + 0x1Cu));  // 00294BA2 movss xmm6, dword ptr [esp+0x1C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294BA8 mulss xmm6, xmm4
    c.xmm[7] = c.xmm[1];  // 00294BAC movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x8u));  // 00294BAF mulss xmm7, [esp+0x08]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294BB5 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x28u));  // 00294BB9 movss xmm7, dword ptr [esp+0x28]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00294BBF mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294BC3 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x18u));  // 00294BC7 movss xmm7, dword ptr [esp+0x18]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294BCD mulss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 00294BD1 movss xmm4, dword ptr [esp+0x2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x6Cu));  // 00294BD7 mulss xmm4, [esp+0x6C]
    c.xmm[5] = c.xmm[1];  // 00294BDD movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0xCu));  // 00294BE0 mulss xmm5, [esp+0x0C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 00294BE6 addss xmm5, xmm7
    LoadSS(c, 7, R32(c.esp + 0x24u));  // 00294BEA movss xmm7, dword ptr [esp+0x24]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00294BF0 addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x64u));  // 00294BF4 movss xmm4, dword ptr [esp+0x64]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 00294BFA subss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 00294BFE movss xmm5, dword ptr [esp+0x20]
    W32(c.ecx + 0x28u, c.xmm[6].u[0]);  // 00294C04 movss [ecx+0x28], xmm6
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00294C09 mulss xmm5, xmm4
    c.xmm[6] = c.xmm[1];  // 00294C0D movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x14u));  // 00294C10 mulss xmm6, [esp+0x14]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00294C16 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x2Cu));  // 00294C1A movss xmm5, dword ptr [esp+0x2C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x68u));  // 00294C20 mulss xmm5, [esp+0x68]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294C26 mulss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 00294C2A movss xmm4, dword ptr [esp+0x28]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x68u));  // 00294C30 mulss xmm4, [esp+0x68]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00294C36 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x10u));  // 00294C3A movss xmm5, dword ptr [esp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00294C40 mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 00294C44 addss xmm1, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00294C48 addss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0x5Cu));  // 00294C4C movss xmm4, dword ptr [esp+0x5C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00294C52 mulss xmm5, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 00294C56 subss xmm6, xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00294C5A movss xmm1, dword ptr [esp+0x54]
    W32(c.ecx + 0x2Cu, c.xmm[6].u[0]);  // 00294C60 movss [ecx+0x2C], xmm6
    LoadSS(c, 6, R32(c.esp + 0x14u));  // 00294C65 movss xmm6, dword ptr [esp+0x14]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294C6B mulss xmm6, xmm4
    c.xmm[7] = c.xmm[1];  // 00294C6F movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x4u));  // 00294C72 mulss xmm7, [esp+0x04]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294C78 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x8u));  // 00294C7C movss xmm7, dword ptr [esp+0x08]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x58u));  // 00294C82 mulss xmm7, [esp+0x58]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294C88 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 00294C8C movss xmm7, dword ptr [esp+0x0C]
    c.xmm[4] = c.xmm[1];  // 00294C92 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 00294C95 mulss xmm4, [esp]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00294C9A addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x58u));  // 00294C9E movss xmm4, dword ptr [esp+0x58]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294CA4 mulss xmm7, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 00294CA8 addss xmm5, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 00294CAC subss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x5Cu));  // 00294CB0 movss xmm5, dword ptr [esp+0x5C]
    W32(c.ecx + 0x30u, c.xmm[6].u[0]);  // 00294CB6 movss [ecx+0x30], xmm6
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 00294CBB movss xmm6, dword ptr [esp+0x20]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00294CC1 mulss xmm6, xmm5
    c.xmm[7] = c.xmm[0];  // 00294CC5 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp));  // 00294CC8 mulss xmm7, [esp]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294CCD addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x1Cu));  // 00294CD1 movss xmm7, dword ptr [esp+0x1C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 00294CD7 mulss xmm7, xmm4
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 00294CDB movss xmm4, dword ptr [esp+0x24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294CE1 mulss xmm4, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00294CE5 addss xmm6, xmm7
    c.xmm[5] = c.xmm[0];  // 00294CE9 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x4u));  // 00294CEC mulss xmm5, [esp+0x04]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294CF2 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 00294CF6 movss xmm5, dword ptr [esp+0x18]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x58u));  // 00294CFC mulss xmm5, [esp+0x58]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294D02 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x5Cu));  // 00294D06 movss xmm5, dword ptr [esp+0x5C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 00294D0C subss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 00294D10 movss xmm4, dword ptr [esp+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00294D16 mulss xmm4, xmm1
    W32(c.ecx + 0x34u, c.xmm[6].u[0]);  // 00294D1A movss [ecx+0x34], xmm6
    c.xmm[6] = c.xmm[0];  // 00294D1F movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0xCu));  // 00294D22 mulss xmm6, [esp+0x0C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294D28 addss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 00294D2C movss xmm4, dword ptr [esp+0x2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294D32 mulss xmm4, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294D36 addss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 00294D3A movss xmm4, dword ptr [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00294D40 mulss xmm4, xmm1
    c.xmm[7] = c.xmm[0];  // 00294D44 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x8u));  // 00294D47 mulss xmm7, [esp+0x08]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 00294D4D addss xmm4, xmm7
    LoadSS(c, 7, R32(c.esp + 0x28u));  // 00294D51 movss xmm7, dword ptr [esp+0x28]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00294D57 mulss xmm7, xmm5
    LoadSS(c, 5, R32(c.esp + 0x58u));  // 00294D5B movss xmm5, dword ptr [esp+0x58]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 00294D61 addss xmm4, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 00294D65 subss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 00294D69 movss xmm4, dword ptr [esp+0x24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00294D6F mulss xmm4, xmm1
    W32(c.ecx + 0x38u, c.xmm[6].u[0]);  // 00294D73 movss [ecx+0x38], xmm6
    c.xmm[6] = c.xmm[0];  // 00294D78 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x10u));  // 00294D7B mulss xmm6, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00294D81 mulss xmm0, [esp+0x14]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294D87 addss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 00294D8B movss xmm4, dword ptr [esp+0x28]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00294D91 mulss xmm4, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00294D95 addss xmm6, xmm4
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 00294D99 movss xmm4, dword ptr [esp+0x20]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00294D9F mulss xmm4, xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00294DA3 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00294DA9 addss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00294DAD mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294DB1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00294DB5 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 00294DBA subss xmm6, xmm0
    LoadSS(c, 0, R32(c.eax));  // 00294DBE movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 00294DC2 mulss xmm0, [esp+0x38]
    W32(c.ecx + 0x3Cu, c.xmm[6].u[0]);  // 00294DC8 movss [ecx+0x3C], xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x3Cu));  // 00294DCD mulss xmm1, [esp+0x3C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 00294DD3 mulss xmm2, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294DD7 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00294DDB movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00294DE0 mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00294DE4 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294DE8 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00294DEC movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00294DF4 divss xmm1, xmm0
    c.ecx = 0x2u;  // 00294DF8 mov ecx, 0x02
    // 00294DFD lea ecx, [ecx] (filler)
loc_00294E00:
    LoadSS(c, 0, R32(c.eax - 0x8u));  // 00294E00 movss xmm0, dword ptr [eax-0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294E05 mulss xmm0, xmm1
    W32(c.eax - 0x8u, c.xmm[0].u[0]);  // 00294E09 movss [eax-0x08], xmm0
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 00294E0E movss xmm0, dword ptr [eax-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294E13 mulss xmm0, xmm1
    W32(c.eax - 0x4u, c.xmm[0].u[0]);  // 00294E17 movss [eax-0x04], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00294E1C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294E20 mulss xmm0, xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 00294E24 movss [eax], xmm0
    c.xmm[0] = c.xmm[1];  // 00294E28 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00294E2B mulss xmm0, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00294E30 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00294E35 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294E3A mulss xmm0, xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00294E3E movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00294E43 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294E48 mulss xmm0, xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00294E4C movss [eax+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 00294E51 movss xmm0, dword ptr [eax+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294E56 mulss xmm0, xmm1
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 00294E5A movss [eax+0x10], xmm0
    c.xmm[0] = c.xmm[1];  // 00294E5F movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 00294E62 mulss xmm0, [eax+0x14]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00294E67 movss [eax+0x14], xmm0
    c.eax = c.eax + 0x20u;  // 00294E6C add eax, 0x20
    c.ecx = c.ecx - 1u;  // 00294E6F dec ecx
    if (c.ecx != 0) goto loc_00294E00;  // 00294E70 jnz 0x00294E00
    c.esp = c.esp + 0x70u;  // 00294E72 add esp, 0x70
    return Ret(c);  // 00294E75 ret
}

// Res_Destruct_296650 (00296650): the vtable set to 0x83765C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_296650(X86Context& c) {
    W32(c.ecx, 0x83765Cu);  // 00296650 mov dword ptr [ecx], 0x83765C
    return Jump(c, 0x0028D7D0);  // 00296656 jmp 0x0028D7D0
}

// Res_Construct_296660 (00296660): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x837668; returned (in: EDX)
void Res_Construct_296660(X86Context& c) {
    W32(c.edx, 0x838220u);  // 00296660 mov dword ptr [edx], 0x838220
    c.eax = R32(0x9719F8u);  // 00296666 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 0029666E jnl 0x0029667D
        W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00296670 mov [eax*4+0x9719FC], edx
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00296677 inc [0x009719F8]
    }
    Push(c, c.edi);  // 0029667D push edi
    c.eax = 0u;  // 0029667E xor eax, eax
    c.edi = c.edx + 0x4u;  // 00296680 lea edi, [edx+0x04]
    c.ecx = 0x63u;  // 00296683 mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 00296688 rep stosd
    W32(c.edx, 0x837668u);  // 0029668A mov dword ptr [edx], 0x837668
    c.eax = c.edx;  // 00296690 mov eax, edx
    c.edi = Pop(c);  // 00296692 pop edi
    return Ret(c);  // 00296693 ret
}

// R_FindFont (0030F2B0)
// R_FindFont: the index of the font with this name (eax), 8 when none has it. With strip set the name is cut at its
// first '.' (the short string's substring 0x443e0, whose length goes through the strip argument's own slot)
void R_FindFont(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x44u;  // 0030F2B0 sub esp, 0x44
    Push(c, c.esi);  // 0030F2B3 push esi
    Push(c, c.edi);  // 0030F2B4 push edi
    Push(c, c.eax);  // 0030F2B5 push eax
    Push(c, 0x1Fu);  // 0030F2B6 push 0x1F
    c.ecx = c.esp + 0x10u;  // 0030F2B8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0030F2BC push ecx
    c.edx = c.esp + 0x18u;  // 0030F2BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0030F2C1 push edx
    CallAt(c, 0x000442E0, 0x0030F2C7);  // 0030F2C2 call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x60u)));  // 0030F2C7 mov al, byte ptr [esp+0x60]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x18u)));  // 0030F2CB mov cl, byte ptr [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0030F2CF add esp, 0x10
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x2Bu, uint8_t((c.ecx & 0xFF)));  // 0030F2D4 mov byte ptr [esp+0x2B], cl
    if (ua == 0) goto loc_0030F334;  // 0030F2D8 jz 0x0030F334
    c.ecx = (c.ecx & 0xFF);  // 0030F2DA movzx ecx, cl
    c.eax = 0u;  // 0030F2DD xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0030F334;  // 0030F2E1 jle 0x0030F334
    SetLow8(c.edx, 0x2Eu);  // 0030F2E3 mov dl, 0x2E
loc_0030F2E5:
    if (uint32_t(R8(c.esp + c.eax * 1 + 0xCu)) != (c.edx & 0xFF)) {  // 0030F2E9 jz 0x0030F2F2
        c.eax = c.eax + 1u;  // 0030F2EB inc eax
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0030F2E5;  // 0030F2EE jl 0x0030F2E5
        goto loc_0030F334;  // 0030F2F0 jmp 0x0030F334
    }
    if (c.eax == 0xFFFFFFFFu) goto loc_0030F334;  // 0030F2F5 jz 0x0030F334
    Push(c, 0x1Fu);  // 0030F2F7 push 0x1F
    Push(c, c.eax);  // 0030F2F9 push eax
    Push(c, 0x0u);  // 0030F2FA push 0x00
    c.eax = c.esp + 0x18u;  // 0030F2FC lea eax, [esp+0x18]
    Push(c, c.eax);  // 0030F300 push eax
    c.ecx = c.esp + 0x60u;  // 0030F301 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0030F305 push ecx
    c.edx = c.esp + 0x40u;  // 0030F306 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0030F30A push edx
    W8(c.esp + 0x63u, uint8_t(0x0u));  // 0030F30B mov byte ptr [esp+0x63], 0x00
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0030F310 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x000443E0, 0x0030F31A);  // 0030F315 call 0x000443E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x68u)));  // 0030F31A mov al, byte ptr [esp+0x68]
    c.ecx = 0x8u;  // 0030F31E mov ecx, 0x08
    c.esi = c.esp + 0x44u;  // 0030F323 lea esi, [esp+0x44]
    c.edi = c.esp + 0x24u;  // 0030F327 lea edi, [esp+0x24]
    W8(c.esp + 0x63u, uint8_t((c.eax & 0xFF)));  // 0030F32B mov byte ptr [esp+0x63], al
    c.esp = c.esp + 0x18u;  // 0030F32F add esp, 0x18
    x86_rep_movs(c, kernel::g_base, 4);  // 0030F332 rep movsd
loc_0030F334:
    c.edi = 0u;  // 0030F334 xor edi, edi
    c.esi = 0x95F7E8u;  // 0030F336 mov esi, 0x95F7E8
    goto loc_0030F340;  // 0030F33B jmp 0x0030F340
loc_0030F340:
    c.ecx = c.esp + 0xCu;  // 0030F340 lea ecx, [esp+0x0C]
    Push(c, c.esi);  // 0030F344 push esi
    Push(c, c.ecx);  // 0030F345 push ecx
    CallAt(c, 0x001F1443, 0x0030F34B);  // 0030F346 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0030F34B add esp, 0x08
    if (c.eax != 0) {  // 0030F350 jz 0x0030F36B
        c.esi = c.esi + 0x20u;  // 0030F352 add esi, 0x20
        c.edi = c.edi + 1u;  // 0030F355 inc edi
        if (int32_t(c.esi) < int32_t(0x95F8C8u)) goto loc_0030F340;  // 0030F35C jl 0x0030F340
        c.edi = Pop(c);  // 0030F35E pop edi
        c.eax = 0x8u;  // 0030F35F mov eax, 0x08
        c.esi = Pop(c);  // 0030F364 pop esi
        c.esp = c.esp + 0x44u;  // 0030F365 add esp, 0x44
        return Ret(c, 0x4);  // 0030F368 ret 0x04
    }
    c.eax = c.edi;  // 0030F36B mov eax, edi
    c.edi = Pop(c);  // 0030F36D pop edi
    c.esi = Pop(c);  // 0030F36E pop esi
    c.esp = c.esp + 0x44u;  // 0030F36F add esp, 0x44
    return Ret(c, 0x4);  // 0030F372 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00236DC0) { decomp::exact::R_LinkEntityToCell(ctx); }
DECOMP_FUNC(00237120) { decomp::exact::R_RotateForEntity(ctx); }
DECOMP_FUNC(002374A0) { decomp::exact::R_CheckCvarRange(ctx); }
DECOMP_FUNC(00237590) { decomp::exact::R_DrawPic(ctx); }
DECOMP_FUNC(002375E0) { decomp::exact::R_LayoutTextWithIcons(ctx); }
DECOMP_FUNC(002377D0) { decomp::exact::R_SetupPortalBevels(ctx); }
DECOMP_FUNC(00238750) { decomp::exact::R_EntityLodDistance(ctx); }
DECOMP_FUNC(00238880) { decomp::exact::R_SetupEntityOrientation(ctx); }
DECOMP_FUNC(00238AE0) { decomp::exact::R_AddCellEntities(ctx); }
DECOMP_FUNC(0023B230) { decomp::exact::R_DrawFilledRect(ctx); }
DECOMP_FUNC(0023B2E0) { decomp::exact::R_SetInstanceColor(ctx); }
DECOMP_FUNC(0023BA90) { decomp::exact::R_AddCellEntityLink(ctx); }
DECOMP_FUNC(0023BF30) { decomp::exact::R_DrawTextWithShadow(ctx); }
DECOMP_FUNC(0023D8F0) { decomp::exact::R_AddEntityToCells_r(ctx); }
DECOMP_FUNC(0023E680) { decomp::exact::R_FindEffectByName(ctx); }
DECOMP_FUNC(0023EDA0) { decomp::exact::R_LodDistanceForRadius(ctx); }
DECOMP_FUNC(00240F70) { decomp::exact::R_ModelBoxBounds(ctx); }
DECOMP_FUNC(0028F740) { decomp::exact::R_DrawTextWithShadow_0028F740(ctx); }
DECOMP_FUNC(00234BE0) { decomp::exact::R_CallClearScene(ctx); }
DECOMP_FUNC(00234C80) { decomp::exact::R_SetGlobal8DB1A8(ctx); }
DECOMP_FUNC(00234C90) { decomp::exact::R_ReturnZero_234C90(ctx); }
DECOMP_FUNC(00234CA0) { decomp::exact::R_EmptyUnused_234CA0(ctx); }
DECOMP_FUNC(00234CB0) { decomp::exact::R_EmptyUnused_234CB0(ctx); }
DECOMP_FUNC(00234CC0) { decomp::exact::RE_ClearScene(ctx); }
DECOMP_FUNC(00234CF0) { decomp::exact::R_ClearFrameLists(ctx); }
DECOMP_FUNC(00234D70) { decomp::exact::R_FreeLoadingTexture(ctx); }
DECOMP_FUNC(00234D90) { decomp::exact::R_ClearAlpha(ctx); }
DECOMP_FUNC(00234EF0) { decomp::exact::R_DrawBackBufferOverlay(ctx); }
DECOMP_FUNC(00235270) { decomp::exact::R_SetFogScale(ctx); }
DECOMP_FUNC(002352C0) { decomp::exact::myGLMultMatrix(ctx); }
DECOMP_FUNC(00235730) { decomp::exact::R_TransformPoint(ctx); }
DECOMP_FUNC(002357F0) { decomp::exact::R_RotateVector(ctx); }
DECOMP_FUNC(00235A30) { decomp::exact::R_EmptyUnused_235A30(ctx); }
DECOMP_FUNC(00235A40) { decomp::exact::R_EmptyUnused_235A40(ctx); }
DECOMP_FUNC(00235A50) { decomp::exact::R_EmptyUnused_235A50(ctx); }
DECOMP_FUNC(00235A60) { decomp::exact::R_EmptyUnused_235A60(ctx); }
DECOMP_FUNC(00235A70) { decomp::exact::R_IsCurrentFrame(ctx); }
DECOMP_FUNC(00235A90) { decomp::exact::R_StampCurrentFrame(ctx); }
DECOMP_FUNC(00235AA0) { decomp::exact::R_SubtractHeader(ctx); }
DECOMP_FUNC(00235AB0) { decomp::exact::R_ClearRecord18(ctx); }
DECOMP_FUNC(00235AC0) { decomp::exact::R_EmptyUnused_235AC0(ctx); }
DECOMP_FUNC(00235AD0) { decomp::exact::GLimp_Init(ctx); }
DECOMP_FUNC(00235BF0) { decomp::exact::GLimp_EmptyUnused_235BF0(ctx); }
DECOMP_FUNC(00235C00) { decomp::exact::GLimp_EmptyUnused_235C00(ctx); }
DECOMP_FUNC(00235C10) { decomp::exact::GLimp_EmptyUnused_235C10(ctx); }
DECOMP_FUNC(00235C70) { decomp::exact::R_EmptyUnused_235C70(ctx); }
DECOMP_FUNC(00235C80) { decomp::exact::R_EmptyUnused_235C80(ctx); }
DECOMP_FUNC(00235C90) { decomp::exact::R_EmptyUnused_235C90(ctx); }
DECOMP_FUNC(00235CA0) { decomp::exact::R_EmptyUnused_235CA0(ctx); }
DECOMP_FUNC(00235CB0) { decomp::exact::R_EmptyUnused_235CB0(ctx); }
DECOMP_FUNC(00235D20) { decomp::exact::R_EmptyUnused_235D20(ctx); }
DECOMP_FUNC(00235D30) { decomp::exact::R_EmptyUnused_235D30(ctx); }
DECOMP_FUNC(00235DC0) { decomp::exact::RE_SetFarCullDist(ctx); }
DECOMP_FUNC(00235E30) { decomp::exact::R_CullPortal(ctx); }
DECOMP_FUNC(00235F80) { decomp::exact::R_EmptyUnused_235F80(ctx); }
DECOMP_FUNC(00235F90) { decomp::exact::R_EmptyUnused_235F90(ctx); }
DECOMP_FUNC(00235FA0) { decomp::exact::R_EmptyUnused_235FA0(ctx); }
DECOMP_FUNC(00235FB0) { decomp::exact::R_EmptyUnused_235FB0(ctx); }
DECOMP_FUNC(00235FC0) { decomp::exact::R_EmptyUnused_235FC0(ctx); }
DECOMP_FUNC(00235FE0) { decomp::exact::Func_00235FE0(ctx); }
DECOMP_FUNC(002360F0) { decomp::exact::RE_StretchPic(ctx); }
DECOMP_FUNC(002361A0) { decomp::exact::RE_SetColor(ctx); }
DECOMP_FUNC(00236210) { decomp::exact::R_EmptyUnused_236210(ctx); }
DECOMP_FUNC(00236220) { decomp::exact::R_EmptyUnused_236220(ctx); }
DECOMP_FUNC(00236230) { decomp::exact::RE_LoadWorldMap(ctx); }
DECOMP_FUNC(00236250) { decomp::exact::R_ClearField108(ctx); }
DECOMP_FUNC(00236260) { decomp::exact::R_EmptyUnused_236260(ctx); }
DECOMP_FUNC(00236270) { decomp::exact::R_GetLightRecord(ctx); }
DECOMP_FUNC(00236280) { decomp::exact::R_InverseTransformPoint(ctx); }
DECOMP_FUNC(00236320) { decomp::exact::R_TransformPointByMatrix(ctx); }
DECOMP_FUNC(002363B0) { decomp::exact::R_GetByte2F(ctx); }
DECOMP_FUNC(002363C0) { decomp::exact::R_GetFirstWord_2363C0(ctx); }
DECOMP_FUNC(00247320) { decomp::exact::R_AddSceneSurfaces(ctx); }
DECOMP_FUNC(00247B10) { decomp::exact::R_EmptyUnused_247B10(ctx); }
DECOMP_FUNC(00247B20) { decomp::exact::R_EmptyUnused_247B20(ctx); }
DECOMP_FUNC(00247C70) { decomp::exact::R_ClearGlobal94D4D8(ctx); }
DECOMP_FUNC(002483A0) { decomp::exact::R_SetGlobal8DB08C(ctx); }
DECOMP_FUNC(002483B0) { decomp::exact::R_EmptyUnused_2483B0(ctx); }
DECOMP_FUNC(002483C0) { decomp::exact::R_EmptyUnused_2483C0(ctx); }
DECOMP_FUNC(002483D0) { decomp::exact::R_EmptyUnused_2483D0(ctx); }
DECOMP_FUNC(002483E0) { decomp::exact::R_EmptyUnused_2483E0(ctx); }
DECOMP_FUNC(002483F0) { decomp::exact::R_EmptyUnused_2483F0(ctx); }
DECOMP_FUNC(00248400) { decomp::exact::R_EmptyUnused_248400(ctx); }
DECOMP_FUNC(00248450) { decomp::exact::R_ReturnZeroShort(ctx); }
DECOMP_FUNC(00248560) { decomp::exact::R_EmptyUnused_248560(ctx); }
DECOMP_FUNC(00248610) { decomp::exact::R_ReturnZero_248610(ctx); }
DECOMP_FUNC(002488C0) { decomp::exact::R_ReturnZero_2488C0(ctx); }
DECOMP_FUNC(00294610) { decomp::exact::MatrixInverse4x4(ctx); }
DECOMP_FUNC(00296650) { decomp::exact::Res_Destruct_296650(ctx); }
DECOMP_FUNC(00296660) { decomp::exact::Res_Construct_296660(ctx); }
DECOMP_FUNC(0030F2B0) { decomp::exact::R_FindFont(ctx); }
