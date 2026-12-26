// renderer/shaders: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Str_EqualN (000442A0)
// whether two strings with lengths match: lengths equal (or the second negative, unknown) and the first `len_a`
// bytes the same
void Str_EqualN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x10u);  // 000442A0 mov eax, [esp+0x10]
    Push(c, c.esi);  // 000442A4 push esi
    c.esi = R32(c.esp + 0xCu);  // 000442A5 mov esi, [esp+0x0C]
    if (c.esi == c.eax) goto loc_000442B5;  // 000442AB jz 0x000442B5
    if (int32_t(c.eax) < 0) goto loc_000442B5;  // 000442AF jl 0x000442B5
    SetLow8(c.eax, 0u);  // 000442B1 xor al, al
    c.esi = Pop(c);  // 000442B3 pop esi
    return Ret(c);  // 000442B4 ret
loc_000442B5:
    ua = c.esi;
    c.eax = R32(c.esp + 0x8u);  // 000442B7 mov eax, [esp+0x08]
    Push(c, c.edi);  // 000442BB push edi
    if (ua == 0) goto loc_000442D3;  // 000442BC jz 0x000442D3
    c.edi = R32(c.esp + 0x14u);  // 000442BE mov edi, [esp+0x14]
    c.edi = c.edi - c.eax;  // 000442C2 sub edi, eax
loc_000442C4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000442C4 mov cl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.edi + c.eax * 1)));  // 000442C6 mov dl, byte ptr [edi+eax*1]
    c.esi = c.esi - 1u;  // 000442C9 dec esi
    c.eax = c.eax + 1u;  // 000442CA inc eax
    if ((c.ecx & 0xFF) != (c.edx & 0xFF)) goto loc_000442D8;  // 000442CD jnz 0x000442D8
    if (c.esi != 0) goto loc_000442C4;  // 000442D1 jnz 0x000442C4
loc_000442D3:
    c.edi = Pop(c);  // 000442D3 pop edi
    SetLow8(c.eax, 0x1u);  // 000442D4 mov al, 0x01
    c.esi = Pop(c);  // 000442D6 pop esi
    return Ret(c);  // 000442D7 ret
loc_000442D8:
    c.edi = Pop(c);  // 000442D8 pop edi
    SetLow8(c.eax, 0u);  // 000442D9 xor al, al
    c.esi = Pop(c);  // 000442DB pop esi
    return Ret(c);  // 000442DC ret
}

// cdOcean_WaveSet_SetDefaults (000449B0)
// an ocean wave set (ecx) given its defaults: +0 (0, c, c, 0) with c the constant at 0x0083eb24; the 4-float
// vectors at +0x10, +0x20, +0x50, +0x60, +0x70, +0xa0, +0xb0, +0xc0 the vector at 0x007b32d0; +0x80 and +0x90 the
// one at 0x007b3290; +0x30 and +0x40 four copies of the constant at 0x0083f194
void cdOcean_WaveSet_SetDefaults(X86Context& c) {
    Push(c, c.ebp);  // 000449B0 push ebp
    c.ebp = c.esp;  // 000449B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000449B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000449B6 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 000449B9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB24u));  // 000449BC movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000449C4 movss [esp+0x0C], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000449CA movss [esp], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000449CF movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000449D5 movss [esp+0x04], xmm1
    c.xmm[0] = M128(c.esp);  // 000449DB movaps xmm0, [esp]
    M128(c.ecx) = c.xmm[0];  // 000449DF movups [ecx], xmm0
    c.edx = R32(0x7B32D0u);  // 000449E2 mov edx, [0x007B32D0]
    LoadSS(c, 0, R32(0x83F194u));  // 000449E8 movss xmm0, dword ptr [0x0083F194]
    c.eax = c.ecx + 0x10u;  // 000449F0 lea eax, [ecx+0x10]
    W32(c.eax, c.edx);  // 000449F3 mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 000449F5 mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 000449FB mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 000449FE mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044A04 mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044A07 mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044A0D mov [eax+0x0C], edx
    c.edx = R32(0x7B32D0u);  // 00044A10 mov edx, [0x007B32D0]
    c.eax = c.ecx + 0x20u;  // 00044A16 lea eax, [ecx+0x20]
    W32(c.eax, c.edx);  // 00044A19 mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 00044A1B mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 00044A21 mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 00044A24 mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044A2A mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044A2D mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044A33 mov [eax+0x0C], edx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00044A36 shufps xmm0, xmm0, 0x00
    M128(c.esp) = c.xmm[0];  // 00044A3A movaps [esp], xmm0
    c.edx = R32(c.esp);  // 00044A3E mov edx, [esp]
    c.eax = c.ecx + 0x30u;  // 00044A41 lea eax, [ecx+0x30]
    W32(c.eax, c.edx);  // 00044A44 mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 00044A46 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00044A4A mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00044A4D mov edx, [esp+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00044A51 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 00044A54 mov edx, [esp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 00044A58 mov [eax+0x0C], edx
    M128(c.esp) = c.xmm[0];  // 00044A5B movaps [esp], xmm0
    c.edx = R32(c.esp);  // 00044A5F mov edx, [esp]
    c.eax = c.ecx + 0x40u;  // 00044A62 lea eax, [ecx+0x40]
    W32(c.eax, c.edx);  // 00044A65 mov [eax], edx
    c.edx = R32(c.esp + 0x4u);  // 00044A67 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00044A6B mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00044A6E mov edx, [esp+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00044A72 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 00044A75 mov edx, [esp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 00044A79 mov [eax+0x0C], edx
    c.edx = R32(0x7B32D0u);  // 00044A7C mov edx, [0x007B32D0]
    c.eax = c.ecx + 0x50u;  // 00044A82 lea eax, [ecx+0x50]
    W32(c.eax, c.edx);  // 00044A85 mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 00044A87 mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 00044A8D mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 00044A90 mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044A96 mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044A99 mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044A9F mov [eax+0x0C], edx
    c.edx = R32(0x7B32D0u);  // 00044AA2 mov edx, [0x007B32D0]
    c.eax = c.ecx + 0x60u;  // 00044AA8 lea eax, [ecx+0x60]
    W32(c.eax, c.edx);  // 00044AAB mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 00044AAD mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 00044AB3 mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 00044AB6 mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044ABC mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044ABF mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044AC5 mov [eax+0x0C], edx
    c.edx = R32(0x7B32D0u);  // 00044AC8 mov edx, [0x007B32D0]
    c.eax = c.ecx + 0x70u;  // 00044ACE lea eax, [ecx+0x70]
    W32(c.eax, c.edx);  // 00044AD1 mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 00044AD3 mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 00044AD9 mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 00044ADC mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044AE2 mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044AE5 mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044AEB mov [eax+0x0C], edx
    c.edx = R32(0x7B3290u);  // 00044AEE mov edx, [0x007B3290]
    c.eax = c.ecx + 0x80u;  // 00044AF4 lea eax, [ecx+0x80]
    W32(c.eax, c.edx);  // 00044AFA mov [eax], edx
    c.edx = R32(0x7B3294u);  // 00044AFC mov edx, [0x007B3294]
    W32(c.eax + 0x4u, c.edx);  // 00044B02 mov [eax+0x04], edx
    c.edx = R32(0x7B3298u);  // 00044B05 mov edx, [0x007B3298]
    W32(c.eax + 0x8u, c.edx);  // 00044B0B mov [eax+0x08], edx
    c.edx = R32(0x7B329Cu);  // 00044B0E mov edx, [0x007B329C]
    W32(c.eax + 0xCu, c.edx);  // 00044B14 mov [eax+0x0C], edx
    c.edx = R32(0x7B3290u);  // 00044B17 mov edx, [0x007B3290]
    c.eax = c.ecx + 0x90u;  // 00044B1D lea eax, [ecx+0x90]
    W32(c.eax, c.edx);  // 00044B23 mov [eax], edx
    c.edx = R32(0x7B3294u);  // 00044B25 mov edx, [0x007B3294]
    W32(c.eax + 0x4u, c.edx);  // 00044B2B mov [eax+0x04], edx
    c.edx = R32(0x7B3298u);  // 00044B2E mov edx, [0x007B3298]
    W32(c.eax + 0x8u, c.edx);  // 00044B34 mov [eax+0x08], edx
    c.edx = R32(0x7B329Cu);  // 00044B37 mov edx, [0x007B329C]
    W32(c.eax + 0xCu, c.edx);  // 00044B3D mov [eax+0x0C], edx
    c.edx = R32(0x7B32D0u);  // 00044B40 mov edx, [0x007B32D0]
    c.eax = c.ecx + 0xA0u;  // 00044B46 lea eax, [ecx+0xA0]
    W32(c.eax, c.edx);  // 00044B4C mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 00044B4E mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 00044B54 mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 00044B57 mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044B5D mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044B60 mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044B66 mov [eax+0x0C], edx
    c.edx = R32(0x7B32D0u);  // 00044B69 mov edx, [0x007B32D0]
    c.eax = c.ecx + 0xB0u;  // 00044B6F lea eax, [ecx+0xB0]
    W32(c.eax, c.edx);  // 00044B75 mov [eax], edx
    c.edx = R32(0x7B32D4u);  // 00044B77 mov edx, [0x007B32D4]
    W32(c.eax + 0x4u, c.edx);  // 00044B7D mov [eax+0x04], edx
    c.edx = R32(0x7B32D8u);  // 00044B80 mov edx, [0x007B32D8]
    W32(c.eax + 0x8u, c.edx);  // 00044B86 mov [eax+0x08], edx
    c.edx = R32(0x7B32DCu);  // 00044B89 mov edx, [0x007B32DC]
    W32(c.eax + 0xCu, c.edx);  // 00044B8F mov [eax+0x0C], edx
    c.eax = R32(0x7B32D0u);  // 00044B92 mov eax, [0x007B32D0]
    c.ecx = c.ecx + 0xC0u;  // 00044B97 add ecx, 0xC0
    W32(c.ecx, c.eax);  // 00044B9D mov [ecx], eax
    c.edx = R32(0x7B32D4u);  // 00044B9F mov edx, [0x007B32D4]
    W32(c.ecx + 0x4u, c.edx);  // 00044BA5 mov [ecx+0x04], edx
    c.eax = R32(0x7B32D8u);  // 00044BA8 mov eax, [0x007B32D8]
    W32(c.ecx + 0x8u, c.eax);  // 00044BAD mov [ecx+0x08], eax
    c.edx = R32(0x7B32DCu);  // 00044BB0 mov edx, [0x007B32DC]
    W32(c.ecx + 0xCu, c.edx);  // 00044BB6 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 00044BB9 mov esp, ebp
    c.ebp = Pop(c);  // 00044BBB pop ebp
    return Ret(c);  // 00044BBC ret
}

// R_SetDebugViewMode (00045610)
// the renderer's debug view mode and texture mip level
void R_SetDebugViewMode(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00045610 mov eax, [esp+0x04]
    W32(0x901E94u, c.eax);  // 00045614 mov [0x00901E94], eax
    return Ret(c);  // 00045619 ret
}

// R_SetTextureMip (00045630)
void R_SetTextureMip(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00045630 mov eax, [esp+0x04]
    W32(0x897964u, c.eax);  // 00045634 mov [0x00897964], eax
    return Ret(c);  // 00045639 ret
}

// SetLowByte (00046300)
// a register's low byte set, its upper bytes kept
void SetLowByte(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 00046300 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00046305 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 1u);  // 00046307 shr cl, 0x01
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00046309 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 1u);  // 0004630B shl cl, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004630D xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x2u);  // 0004630F and cl, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00046312 xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 00046314 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 00046319 ret
}

// SetLowByte_00046890 (00046890)
// a register's low byte set, its upper bytes kept
void SetLowByte_00046890(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 00046890 mov al, byte ptr [0x00901E8C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00046895 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 3u);  // 00046897 shr cl, 0x03
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004689A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 3u);  // 0004689C shl cl, 0x03
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004689F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x8u);  // 000468A1 and cl, 0x08
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 000468A4 xor al, cl
    W8(0x901E8Cu, uint8_t((c.eax & 0xFF)));  // 000468A6 mov byte ptr [0x00901E8C], al
    return Ret(c);  // 000468AB ret
}

// cdDebug_AddToList (000468B0)
// the debug class: its nodes placed by nglListAddNode
void cdDebug_AddToList(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Cu)) & 0x8u) == 0) {  // 000468B7 jnz 0x000468FD
        c.eax = R32(0x9025A8u);  // 000468B9 mov eax, [0x009025A8]
        c.eax = c.eax + 0xFu;  // 000468BE add eax, 0x0F
        c.eax = c.eax & 0xFFFFFFF0u;  // 000468C1 and eax, 0xFFFFFFF0
        ua = c.eax;
        c.ecx = c.eax + 0x18u;  // 000468C4 lea ecx, [eax+0x18]
        W32(0x9025A8u, c.ecx);  // 000468C7 mov [0x009025A8], ecx
        if (ua != 0) {  // 000468CD jz 0x000468F4
            c.edx = R32(c.esp + 0x4u);  // 000468CF mov edx, [esp+0x04]
            c.ecx = R32(c.esp + 0x8u);  // 000468D3 mov ecx, [esp+0x08]
            W32(c.eax + 0xCu, c.edx);  // 000468D7 mov [eax+0x0C], edx
            c.edx = R32(c.esp + 0xCu);  // 000468DA mov edx, [esp+0x0C]
            Push(c, c.eax);  // 000468DE push eax
            W32(c.eax + 0x10u, c.ecx);  // 000468DF mov [eax+0x10], ecx
            W32(c.eax, 0x7B3EC4u);  // 000468E2 mov dword ptr [eax], 0x7B3EC4
            W32(c.eax + 0x14u, c.edx);  // 000468E8 mov [eax+0x14], edx
            CallAt(c, 0x00046CD0, 0x000468F0);  // 000468EB call 0x00046CD0
            c.ecx = Pop(c);  // 000468F0 pop ecx
            return Ret(c, 0xC);  // 000468F1 ret 0x0C
        }
        c.eax = 0u;  // 000468F4 xor eax, eax
        Push(c, c.eax);  // 000468F6 push eax
        CallAt(c, 0x00046CD0, 0x000468FC);  // 000468F7 call 0x00046CD0
        c.ecx = Pop(c);  // 000468FC pop ecx
    }
    return Ret(c, 0xC);  // 000468FD ret 0x0C
}

// cdDebug_GetSortInfo (00046BB0)
// cdDebug_GetSortInfo: how a debug-shaded node sorts (out: +0 translucent, +4 the key): its colour (the entry's four
// floats, white without one) opaque (alpha 1): the opaque list's key (0x00901ec4 +8); else translucent at its view
// depth (nglNode_ViewDepth 0x46df0). eax, ecx and edx as the game leaves them on the opaque path
void cdDebug_GetSortInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00046BB0 push ebp
    c.ebp = c.esp;  // 00046BB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00046BB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 00046BB6 sub esp, 0x14
    LoadSS(c, 0, R32(0x83EB20u));  // 00046BB9 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 00046BC1 push ebx
    c.ebx = R32(c.ecx + 0xCu);  // 00046BC2 mov ebx, [ecx+0x0C]
    W32(c.esp + 0x4u, c.ecx);  // 00046BC5 mov [esp+0x04], ecx
    c.ecx = R32(0x902908u);  // 00046BC9 mov ecx, [0x00902908]
    Push(c, c.esi);  // 00046BCF push esi
    c.eax = 0x1u;  // 00046BD0 mov eax, 0x01
    Push(c, c.edi);  // 00046BD5 push edi
    c.edi = R32(c.ebx + 0x8Cu);  // 00046BD6 mov edi, [ebx+0x8C]
    c.esi = R32(c.edi);  // 00046BDC mov esi, [edi]
    c.edi = R32(c.edi + 0x4u);  // 00046BDE mov edi, [edi+0x04]
    c.eax = c.eax << (c.ecx & 31);  // 00046BE1 shl eax, cl
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00046BE3 cdq
    c.esi = c.esi & c.eax;  // 00046BE4 and esi, eax
    c.edi = c.edi & c.edx;  // 00046BE6 and edi, edx
    if (c.esi != c.eax) goto loc_00046C2E;  // 00046BEA jnz 0x00046C2E
    if (c.edi != c.edx) goto loc_00046C2E;  // 00046BEE jnz 0x00046C2E
    c.ebx = R32(c.ebx + 0x8Cu);  // 00046BF0 mov ebx, [ebx+0x8C]
    c.esi = R32(c.ebx);  // 00046BF6 mov esi, [ebx]
    c.edi = R32(c.ebx + 0x4u);  // 00046BF8 mov edi, [ebx+0x04]
    c.esi = c.esi & c.eax;  // 00046BFB and esi, eax
    c.edi = c.edi & c.edx;  // 00046BFD and edi, edx
    if (c.esi == c.eax) {  // 00046C01 jnz 0x00046C0B
        ua = c.edi; ub = c.edx;
        c.eax = c.ebx + c.ecx * 4 + 0x8u;  // 00046C05 lea eax, [ebx+ecx*4+0x08]
        if (ua == ub) goto loc_00046C0F;  // 00046C09 jz 0x00046C0F
    }
    c.eax = c.esp + 0xCu;  // 00046C0B lea eax, [esp+0x0C]
loc_00046C0F:
    c.eax = R32(c.eax);  // 00046C0F mov eax, [eax]
    c.ecx = R32(c.eax);  // 00046C11 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00046C13 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00046C16 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00046C1A mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 00046C1D mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00046C21 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 00046C24 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00046C28 mov [esp+0x1C], edx
    goto loc_00046C50;  // 00046C2C jmp 0x00046C50
loc_00046C2E:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00046C2E movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00046C34 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00046C3A movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00046C40 movss [esp+0x10], xmm0
    c.xmm[1] = M128(c.esp + 0x10u);  // 00046C46 movaps xmm1, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[1];  // 00046C4B movaps [esp+0x10], xmm1
loc_00046C50:
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00046C50 movss xmm1, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00046C59 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00046C5D jp 0x00046C7D
        c.eax = R32(c.ebp + 0x8u);  // 00046C5F mov eax, [ebp+0x08]
        W32(c.eax, 0x0u);  // 00046C62 mov dword ptr [eax], 0x00
        c.ecx = R32(0x901EC4u);  // 00046C68 mov ecx, [0x00901EC4]
        c.edx = R32(c.ecx + 0x8u);  // 00046C6E mov edx, [ecx+0x08]
        W32(c.eax + 0x4u, c.edx);  // 00046C71 mov [eax+0x04], edx
        c.edi = Pop(c);  // 00046C74 pop edi
        c.esi = Pop(c);  // 00046C75 pop esi
        c.ebx = Pop(c);  // 00046C76 pop ebx
        c.esp = c.ebp;  // 00046C77 mov esp, ebp
        c.ebp = Pop(c);  // 00046C79 pop ebp
        return Ret(c, 0x4);  // 00046C7A ret 0x04
    }
    c.esi = R32(c.ebp + 0x8u);  // 00046C7D mov esi, [ebp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 00046C80 mov ecx, [esp+0x0C]
    W32(c.esi, 0x1u);  // 00046C84 mov dword ptr [esi], 0x01
    CallAt(c, 0x00046DF0, 0x00046C8F);  // 00046C8A call 0x00046DF0
    FstpF(c, c.esi + 0x4u);  // 00046C8F fstp [esi+0x04]
    c.edi = Pop(c);  // 00046C92 pop edi
    c.esi = Pop(c);  // 00046C93 pop esi
    c.ebx = Pop(c);  // 00046C94 pop ebx
    c.esp = c.ebp;  // 00046C95 mov esp, ebp
    c.ebp = Pop(c);  // 00046C97 pop ebp
    return Ret(c, 0x4);  // 00046C98 ret 0x04
}

// SetLowByte_00047A30 (00047A30)
// a register's low byte set, its upper bytes kept
void SetLowByte_00047A30(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 00047A30 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00047A35 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 1u);  // 00047A37 shr cl, 0x01
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00047A39 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 1u);  // 00047A3B shl cl, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 00047A3D xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x2u);  // 00047A3F and cl, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00047A42 xor al, cl
    W8(0x901E8Du, uint8_t((c.eax & 0xFF)));  // 00047A44 mov byte ptr [0x00901E8D], al
    return Ret(c);  // 00047A49 ret
}

// Shader_NewVertexIter (00047EA0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00047EA0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00047EA3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00047EA7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 00047EAA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B4430u);  // 00047EB2 mov dword ptr [esp], 0x7B4430
    CallAt(c, R32(0x7B4434u), 0x00047EBF);  // 00047EB9 call [0x007B4434]
    c.ecx = R32(c.esp + 0x10u);  // 00047EBF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00047EC3 mov [ecx], eax
    c.eax = c.ecx;  // 00047EC5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00047EC7 add esp, 0x0C
    return Ret(c, 0x4);  // 00047ECA ret 0x04
}

// VertexIter_Clone (00047ED0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone(X86Context& c) {
    Push(c, c.esi);  // 00047ED0 push esi
    Push(c, 0xCu);  // 00047ED1 push 0x0C
    c.esi = c.ecx;  // 00047ED3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x00047EDA);  // 00047ED5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00047EDA add esp, 0x04
    if (c.eax != 0) {  // 00047EDF jz 0x00047EFB
        W32(c.eax, 0x7B444Cu);  // 00047EE1 mov dword ptr [eax], 0x7B444C
        c.ecx = R32(c.esi + 0x4u);  // 00047EE7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 00047EEA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 00047EED mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00047EF0 mov [eax+0x08], edx
        W32(c.eax, 0x7B4430u);  // 00047EF3 mov dword ptr [eax], 0x7B4430
        c.esi = Pop(c);  // 00047EF9 pop esi
        return Ret(c);  // 00047EFA ret
    }
    c.eax = 0u;  // 00047EFB xor eax, eax
    c.esi = Pop(c);  // 00047EFD pop esi
    return Ret(c);  // 00047EFE ret
}

// Shader_AddOpaqueByClass (000481C0)
// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Du)) & 0x1u) != 0) goto loc_00048230;  // 000481C7 jnz 0x00048230
    c.eax = R32(0x9025A8u);  // 000481C9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 000481CE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000481D1 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 000481D4 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 000481D7 mov [0x009025A8], ecx
    if (ua != 0) {  // 000481DD jz 0x000481FC
        c.edx = R32(c.esp + 0x4u);  // 000481DF mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 000481E3 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 000481E7 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 000481EA mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 000481EE mov [eax+0x10], ecx
        W32(c.eax, 0x7B46C0u);  // 000481F1 mov dword ptr [eax], 0x7B46C0
        W32(c.eax + 0x14u, c.edx);  // 000481F7 mov [eax+0x14], edx
        goto loc_000481FE;  // 000481FA jmp 0x000481FE
    }
    c.eax = 0u;  // 000481FC xor eax, eax
loc_000481FE:
    c.ecx = R32(0x901EDCu);  // 000481FE mov ecx, [0x00901EDC]
    c.edx = R32(c.ecx + 0x8u);  // 00048204 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00048207 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004820A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 00048210 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 00048216 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 00048219 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004821F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 00048225 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004822A inc [eax+0x30C]
loc_00048230:
    return Ret(c, 0xC);  // 00048230 ret 0x0C
}

// SetLowByte_00048240 (00048240)
// a register's low byte set, its upper bytes kept
void SetLowByte_00048240(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 00048240 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00048245 mov cl, al
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00048247 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 00048249 xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 0004824B and cl, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004824E xor al, cl
    W8(0x901E8Du, uint8_t((c.eax & 0xFF)));  // 00048250 mov byte ptr [0x00901E8D], al
    return Ret(c);  // 00048255 ret
}

// Shader_NewVertexIter_00048600 (00048600)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_00048600(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00048600 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00048603 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00048607 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004860A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B4708u);  // 00048612 mov dword ptr [esp], 0x7B4708
    CallAt(c, R32(0x7B470Cu), 0x0004861F);  // 00048619 call [0x007B470C]
    c.ecx = R32(c.esp + 0x10u);  // 0004861F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00048623 mov [ecx], eax
    c.eax = c.ecx;  // 00048625 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00048627 add esp, 0x0C
    return Ret(c, 0x4);  // 0004862A ret 0x04
}

// VertexIter_Clone_00048630 (00048630)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_00048630(X86Context& c) {
    Push(c, c.esi);  // 00048630 push esi
    Push(c, 0xCu);  // 00048631 push 0x0C
    c.esi = c.ecx;  // 00048633 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004863A);  // 00048635 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004863A add esp, 0x04
    if (c.eax != 0) {  // 0004863F jz 0x0004865B
        W32(c.eax, 0x7B4724u);  // 00048641 mov dword ptr [eax], 0x7B4724
        c.ecx = R32(c.esi + 0x4u);  // 00048647 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004864A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004864D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00048650 mov [eax+0x08], edx
        W32(c.eax, 0x7B4708u);  // 00048653 mov dword ptr [eax], 0x7B4708
        c.esi = Pop(c);  // 00048659 pop esi
        return Ret(c);  // 0004865A ret
    }
    c.eax = 0u;  // 0004865B xor eax, eax
    c.esi = Pop(c);  // 0004865D pop esi
    return Ret(c);  // 0004865E ret
}

// SetLowByte_00048900 (00048900)
// a register's low byte set, its upper bytes kept
void SetLowByte_00048900(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 00048900 mov al, byte ptr [0x00901E8C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00048905 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 6u);  // 00048907 shr cl, 0x06
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004890A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 6u);  // 0004890C shl cl, 0x06
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004890F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x40u);  // 00048911 and cl, 0x40
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00048914 xor al, cl
    W8(0x901E8Cu, uint8_t((c.eax & 0xFF)));  // 00048916 mov byte ptr [0x00901E8C], al
    return Ret(c);  // 0004891B ret
}

// Shader_InitVertexShaders (00049060)
// the classes' shader tables filled from their program tables
void Shader_InitVertexShaders(X86Context& c) {
    Push(c, c.ebx);  // 00049060 push ebx
    Push(c, c.ebp);  // 00049061 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00049062 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00049066 push esi
    Push(c, c.edi);  // 00049067 push edi
    c.esi = 0x89A6DCu;  // 00049068 mov esi, 0x89A6DC
    c.edi = 0x901FD8u;  // 0004906D mov edi, 0x901FD8
    c.ebx = 0x4u;  // 00049072 mov ebx, 0x04
loc_00049077:
    c.eax = R32(c.esi);  // 00049077 mov eax, [esi]
    Push(c, c.eax);  // 00049079 push eax
    Push(c, c.ebp);  // 0004907A push ebp
    Push(c, c.edi);  // 0004907B push edi
    CallAt(c, 0x000761F0, 0x00049081);  // 0004907C call 0x000761F0
    c.esp = c.esp + 0xCu;  // 00049081 add esp, 0x0C
    c.esi = c.esi + 0x4u;  // 00049084 add esi, 0x04
    c.edi = c.edi + 0x8u;  // 00049087 add edi, 0x08
    c.ebx = c.ebx - 1u;  // 0004908A dec ebx
    if (c.ebx != 0) goto loc_00049077;  // 0004908B jnz 0x00049077
    c.edi = Pop(c);  // 0004908D pop edi
    c.esi = Pop(c);  // 0004908E pop esi
    c.ebp = Pop(c);  // 0004908F pop ebp
    c.ebx = Pop(c);  // 00049090 pop ebx
    return Ret(c);  // 00049091 ret
}

// Shader_InitPixelShaders (000490A0)
// a class's shaders made from its programs (cdecl): `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes
// each, with the vertex declaration, the argument)
void Shader_InitPixelShaders(X86Context& c) {
    Push(c, c.esi);  // 000490A0 push esi
    Push(c, c.edi);  // 000490A1 push edi
    c.esi = 0u;  // 000490A2 xor esi, esi
    c.edi = 0x2u;  // 000490A4 mov edi, 0x02
    // 000490A9 lea esp, [esp] (filler)
loc_000490B0:
    c.eax = R32(c.esi + 0x89A8D0u);  // 000490B0 mov eax, [esi+0x89A8D0]
    Push(c, c.eax);  // 000490B6 push eax
    c.ecx = c.esi + 0x901FD0u;  // 000490B7 lea ecx, [esi+0x901FD0]
    Push(c, c.ecx);  // 000490BD push ecx
    CallAt(c, 0x00076210, 0x000490C3);  // 000490BE call 0x00076210
    c.esp = c.esp + 0x8u;  // 000490C3 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 000490C6 add esi, 0x04
    c.edi = c.edi - 1u;  // 000490C9 dec edi
    if (c.edi != 0) goto loc_000490B0;  // 000490CA jnz 0x000490B0
    c.edi = Pop(c);  // 000490CC pop edi
    c.esi = Pop(c);  // 000490CD pop esi
    return Ret(c);  // 000490CE ret
}

// Shader_NewVertexIter_000491F0 (000491F0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_000491F0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000491F0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 000491F3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 000491F7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 000491FA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B49D8u);  // 00049202 mov dword ptr [esp], 0x7B49D8
    CallAt(c, R32(0x7B49DCu), 0x0004920F);  // 00049209 call [0x007B49DC]
    c.ecx = R32(c.esp + 0x10u);  // 0004920F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00049213 mov [ecx], eax
    c.eax = c.ecx;  // 00049215 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00049217 add esp, 0x0C
    return Ret(c, 0x4);  // 0004921A ret 0x04
}

// VertexIter_Clone_00049220 (00049220)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_00049220(X86Context& c) {
    Push(c, c.esi);  // 00049220 push esi
    Push(c, 0xCu);  // 00049221 push 0x0C
    c.esi = c.ecx;  // 00049223 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004922A);  // 00049225 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004922A add esp, 0x04
    if (c.eax != 0) {  // 0004922F jz 0x0004924B
        W32(c.eax, 0x7B49F4u);  // 00049231 mov dword ptr [eax], 0x7B49F4
        c.ecx = R32(c.esi + 0x4u);  // 00049237 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004923A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004923D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00049240 mov [eax+0x08], edx
        W32(c.eax, 0x7B49D8u);  // 00049243 mov dword ptr [eax], 0x7B49D8
        c.esi = Pop(c);  // 00049249 pop esi
        return Ret(c);  // 0004924A ret
    }
    c.eax = 0u;  // 0004924B xor eax, eax
    c.esi = Pop(c);  // 0004924D pop esi
    return Ret(c);  // 0004924E ret
}

// SetLowByte_00049B70 (00049B70)
// a register's low byte set, its upper bytes kept
void SetLowByte_00049B70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 00049B70 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00049B75 mov cl, al
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00049B77 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 00049B79 xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 00049B7B and cl, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00049B7E xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 00049B80 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 00049B85 ret
}

// cdSimpleAlpha_ClampDebugPulse (00049C30)
// cdSimpleAlpha's debug pulse colour (four floats at 0x0089b020) each clamped to 0 .. the constant at 0x007b4c68
// (a NaN kept). Returns the four
void cdSimpleAlpha_ClampDebugPulse(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[1] = X86Xmm{};  // 00049C30 xorps xmm1, xmm1
    LoadSS(c, 2, R32(0x89B020u));  // 00049C33 movss xmm2, dword ptr [0x0089B020]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(0x7B4C68u));  // 00049C3E movss xmm0, dword ptr [0x007B4C68]
    if (fa > fb) {  // 00049C46 jbe 0x00049C4D
        c.xmm[2] = c.xmm[1];  // 00049C48 movaps xmm2, xmm1
        goto loc_00049C55;  // 00049C4B jmp 0x00049C55
    }
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00049C55;  // 00049C50 jbe 0x00049C55
    c.xmm[2] = c.xmm[0];  // 00049C52 movaps xmm2, xmm0
loc_00049C55:
    LoadSS(c, 3, R32(0x89B024u));  // 00049C55 movss xmm3, dword ptr [0x0089B024]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 00049C60 jbe 0x00049C67
        c.xmm[5] = c.xmm[1];  // 00049C62 movaps xmm5, xmm1
        goto loc_00049C72;  // 00049C65 jmp 0x00049C72
    }
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    c.xmm[5] = c.xmm[0];  // 00049C6A movaps xmm5, xmm0
    if (fa > fb) goto loc_00049C72;  // 00049C6D jnbe 0x00049C72
    c.xmm[5] = c.xmm[3];  // 00049C6F movaps xmm5, xmm3
loc_00049C72:
    LoadSS(c, 3, R32(0x89B028u));  // 00049C72 movss xmm3, dword ptr [0x0089B028]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 00049C7D jbe 0x00049C84
        c.xmm[4] = c.xmm[1];  // 00049C7F movaps xmm4, xmm1
        goto loc_00049C8F;  // 00049C82 jmp 0x00049C8F
    }
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    c.xmm[4] = c.xmm[0];  // 00049C87 movaps xmm4, xmm0
    if (fa > fb) goto loc_00049C8F;  // 00049C8A jnbe 0x00049C8F
    c.xmm[4] = c.xmm[3];  // 00049C8C movaps xmm4, xmm3
loc_00049C8F:
    LoadSS(c, 3, R32(0x89B02Cu));  // 00049C8F movss xmm3, dword ptr [0x0089B02C]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 00049C9A jbe 0x00049CA1
        c.xmm[0] = c.xmm[1];  // 00049C9C movaps xmm0, xmm1
        goto loc_00049CA9;  // 00049C9F jmp 0x00049CA9
    }
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_00049CA9;  // 00049CA4 jnbe 0x00049CA9
    c.xmm[0] = c.xmm[3];  // 00049CA6 movaps xmm0, xmm3
loc_00049CA9:
    W32(0x89B020u, c.xmm[2].u[0]);  // 00049CA9 movss [0x0089B020], xmm2
    W32(0x89B024u, c.xmm[5].u[0]);  // 00049CB1 movss [0x0089B024], xmm5
    W32(0x89B028u, c.xmm[4].u[0]);  // 00049CB9 movss [0x0089B028], xmm4
    W32(0x89B02Cu, c.xmm[0].u[0]);  // 00049CC1 movss [0x0089B02C], xmm0
    return Ret(c);  // 00049CC9 ret
}

// Shader_InitVertexShaders_0004A8A0 (0004A8A0)
void Shader_InitVertexShaders_0004A8A0(X86Context& c) {
    Push(c, c.ebx);  // 0004A8A0 push ebx
    Push(c, c.ebp);  // 0004A8A1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0004A8A2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0004A8A6 push esi
    Push(c, c.edi);  // 0004A8A7 push edi
    c.esi = 0x89ABDCu;  // 0004A8A8 mov esi, 0x89ABDC
    c.edi = 0x902000u;  // 0004A8AD mov edi, 0x902000
    c.ebx = 0x2u;  // 0004A8B2 mov ebx, 0x02
loc_0004A8B7:
    c.eax = R32(c.esi);  // 0004A8B7 mov eax, [esi]
    Push(c, c.eax);  // 0004A8B9 push eax
    Push(c, c.ebp);  // 0004A8BA push ebp
    Push(c, c.edi);  // 0004A8BB push edi
    CallAt(c, 0x000761F0, 0x0004A8C1);  // 0004A8BC call 0x000761F0
    c.esp = c.esp + 0xCu;  // 0004A8C1 add esp, 0x0C
    c.esi = c.esi + 0x4u;  // 0004A8C4 add esi, 0x04
    c.edi = c.edi + 0x8u;  // 0004A8C7 add edi, 0x08
    c.ebx = c.ebx - 1u;  // 0004A8CA dec ebx
    if (c.ebx != 0) goto loc_0004A8B7;  // 0004A8CB jnz 0x0004A8B7
    c.edi = Pop(c);  // 0004A8CD pop edi
    c.esi = Pop(c);  // 0004A8CE pop esi
    c.ebp = Pop(c);  // 0004A8CF pop ebp
    c.ebx = Pop(c);  // 0004A8D0 pop ebx
    return Ret(c);  // 0004A8D1 ret
}

// Shader_InitPixelShaders_0004A910 (0004A910)
// a class's shaders made from its programs (cdecl): `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes
// each, with the vertex declaration, the argument)
void Shader_InitPixelShaders_0004A910(X86Context& c) {
    Push(c, c.esi);  // 0004A910 push esi
    Push(c, c.edi);  // 0004A911 push edi
    c.esi = 0u;  // 0004A912 xor esi, esi
    c.edi = 0x2u;  // 0004A914 mov edi, 0x02
    // 0004A919 lea esp, [esp] (filler)
loc_0004A920:
    c.eax = R32(c.esi + 0x89AFB0u);  // 0004A920 mov eax, [esi+0x89AFB0]
    Push(c, c.eax);  // 0004A926 push eax
    c.ecx = c.esi + 0x902018u;  // 0004A927 lea ecx, [esi+0x902018]
    Push(c, c.ecx);  // 0004A92D push ecx
    CallAt(c, 0x00076210, 0x0004A933);  // 0004A92E call 0x00076210
    c.esp = c.esp + 0x8u;  // 0004A933 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 0004A936 add esi, 0x04
    c.edi = c.edi - 1u;  // 0004A939 dec edi
    if (c.edi != 0) goto loc_0004A920;  // 0004A93A jnz 0x0004A920
    c.edi = Pop(c);  // 0004A93C pop edi
    c.esi = Pop(c);  // 0004A93D pop esi
    return Ret(c);  // 0004A93E ret
}

// Shader_NewVertexIter_0004A960 (0004A960)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004A960(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004A960 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004A963 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004A967 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004A96A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B4CC0u);  // 0004A972 mov dword ptr [esp], 0x7B4CC0
    CallAt(c, R32(0x7B4CC4u), 0x0004A97F);  // 0004A979 call [0x007B4CC4]
    c.ecx = R32(c.esp + 0x10u);  // 0004A97F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004A983 mov [ecx], eax
    c.eax = c.ecx;  // 0004A985 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004A987 add esp, 0x0C
    return Ret(c, 0x4);  // 0004A98A ret 0x04
}

// VertexIter_Clone_0004A990 (0004A990)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_0004A990(X86Context& c) {
    Push(c, c.esi);  // 0004A990 push esi
    Push(c, 0xCu);  // 0004A991 push 0x0C
    c.esi = c.ecx;  // 0004A993 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004A99A);  // 0004A995 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004A99A add esp, 0x04
    if (c.eax != 0) {  // 0004A99F jz 0x0004A9BB
        W32(c.eax, 0x7B4CDCu);  // 0004A9A1 mov dword ptr [eax], 0x7B4CDC
        c.ecx = R32(c.esi + 0x4u);  // 0004A9A7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004A9AA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004A9AD mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004A9B0 mov [eax+0x08], edx
        W32(c.eax, 0x7B4CC0u);  // 0004A9B3 mov dword ptr [eax], 0x7B4CC0
        c.esi = Pop(c);  // 0004A9B9 pop esi
        return Ret(c);  // 0004A9BA ret
    }
    c.eax = 0u;  // 0004A9BB xor eax, eax
    c.esi = Pop(c);  // 0004A9BD pop esi
    return Ret(c);  // 0004A9BE ret
}

// SetLowByte_0004AC80 (0004AC80)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004AC80(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 0004AC80 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004AC85 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 6u);  // 0004AC87 shr cl, 0x06
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004AC8A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 6u);  // 0004AC8C shl cl, 0x06
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004AC8F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x40u);  // 0004AC91 and cl, 0x40
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004AC94 xor al, cl
    W8(0x901E8Du, uint8_t((c.eax & 0xFF)));  // 0004AC96 mov byte ptr [0x00901E8D], al
    return Ret(c);  // 0004AC9B ret
}

// Shader_NewVertexIter_0004B0E0 (0004B0E0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004B0E0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004B0E0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004B0E3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004B0E7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004B0EA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B4F9Cu);  // 0004B0F2 mov dword ptr [esp], 0x7B4F9C
    CallAt(c, R32(0x7B4FA0u), 0x0004B0FF);  // 0004B0F9 call [0x007B4FA0]
    c.ecx = R32(c.esp + 0x10u);  // 0004B0FF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004B103 mov [ecx], eax
    c.eax = c.ecx;  // 0004B105 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004B107 add esp, 0x0C
    return Ret(c, 0x4);  // 0004B10A ret 0x04
}

// VertexIter_Clone_0004B110 (0004B110)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_0004B110(X86Context& c) {
    Push(c, c.esi);  // 0004B110 push esi
    Push(c, 0xCu);  // 0004B111 push 0x0C
    c.esi = c.ecx;  // 0004B113 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004B11A);  // 0004B115 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004B11A add esp, 0x04
    if (c.eax != 0) {  // 0004B11F jz 0x0004B13B
        W32(c.eax, 0x7B4FB8u);  // 0004B121 mov dword ptr [eax], 0x7B4FB8
        c.ecx = R32(c.esi + 0x4u);  // 0004B127 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004B12A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004B12D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004B130 mov [eax+0x08], edx
        W32(c.eax, 0x7B4F9Cu);  // 0004B133 mov dword ptr [eax], 0x7B4F9C
        c.esi = Pop(c);  // 0004B139 pop esi
        return Ret(c);  // 0004B13A ret
    }
    c.eax = 0u;  // 0004B13B xor eax, eax
    c.esi = Pop(c);  // 0004B13D pop esi
    return Ret(c);  // 0004B13E ret
}

// SetLowByte_0004B400 (0004B400)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004B400(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 0004B400 mov al, byte ptr [0x00901E8C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004B405 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 4u);  // 0004B407 shr cl, 0x04
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004B40A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 4u);  // 0004B40C shl cl, 0x04
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004B40F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x10u);  // 0004B411 and cl, 0x10
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004B414 xor al, cl
    W8(0x901E8Cu, uint8_t((c.eax & 0xFF)));  // 0004B416 mov byte ptr [0x00901E8C], al
    return Ret(c);  // 0004B41B ret
}

// Shader_NewVertexIter_0004B8A0 (0004B8A0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004B8A0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004B8A0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004B8A3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004B8A7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004B8AA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B5268u);  // 0004B8B2 mov dword ptr [esp], 0x7B5268
    CallAt(c, R32(0x7B526Cu), 0x0004B8BF);  // 0004B8B9 call [0x007B526C]
    c.ecx = R32(c.esp + 0x10u);  // 0004B8BF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004B8C3 mov [ecx], eax
    c.eax = c.ecx;  // 0004B8C5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004B8C7 add esp, 0x0C
    return Ret(c, 0x4);  // 0004B8CA ret 0x04
}

// VertexIter_Clone_0004B8D0 (0004B8D0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_0004B8D0(X86Context& c) {
    Push(c, c.esi);  // 0004B8D0 push esi
    Push(c, 0xCu);  // 0004B8D1 push 0x0C
    c.esi = c.ecx;  // 0004B8D3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004B8DA);  // 0004B8D5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004B8DA add esp, 0x04
    if (c.eax != 0) {  // 0004B8DF jz 0x0004B8FB
        W32(c.eax, 0x7B5284u);  // 0004B8E1 mov dword ptr [eax], 0x7B5284
        c.ecx = R32(c.esi + 0x4u);  // 0004B8E7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004B8EA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004B8ED mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004B8F0 mov [eax+0x08], edx
        W32(c.eax, 0x7B5268u);  // 0004B8F3 mov dword ptr [eax], 0x7B5268
        c.esi = Pop(c);  // 0004B8F9 pop esi
        return Ret(c);  // 0004B8FA ret
    }
    c.eax = 0u;  // 0004B8FB xor eax, eax
    c.esi = Pop(c);  // 0004B8FD pop esi
    return Ret(c);  // 0004B8FE ret
}

// SetLowByte_0004BBA0 (0004BBA0)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004BBA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 0004BBA0 mov al, byte ptr [0x00901E8C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004BBA5 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 0004BBA7 shr cl, 0x02
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004BBAA not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 2u);  // 0004BBAC shl cl, 0x02
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004BBAF xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x4u);  // 0004BBB1 and cl, 0x04
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004BBB4 xor al, cl
    W8(0x901E8Cu, uint8_t((c.eax & 0xFF)));  // 0004BBB6 mov byte ptr [0x00901E8C], al
    return Ret(c);  // 0004BBBB ret
}

// Shader_NewVertexIter_0004BFE0 (0004BFE0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004BFE0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004BFE0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004BFE3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004BFE7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004BFEA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B5530u);  // 0004BFF2 mov dword ptr [esp], 0x7B5530
    CallAt(c, R32(0x7B5534u), 0x0004BFFF);  // 0004BFF9 call [0x007B5534]
    c.ecx = R32(c.esp + 0x10u);  // 0004BFFF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004C003 mov [ecx], eax
    c.eax = c.ecx;  // 0004C005 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004C007 add esp, 0x0C
    return Ret(c, 0x4);  // 0004C00A ret 0x04
}

// VertexIter_Clone_0004C010 (0004C010)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_0004C010(X86Context& c) {
    Push(c, c.esi);  // 0004C010 push esi
    Push(c, 0xCu);  // 0004C011 push 0x0C
    c.esi = c.ecx;  // 0004C013 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004C01A);  // 0004C015 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004C01A add esp, 0x04
    if (c.eax != 0) {  // 0004C01F jz 0x0004C03B
        W32(c.eax, 0x7B554Cu);  // 0004C021 mov dword ptr [eax], 0x7B554C
        c.ecx = R32(c.esi + 0x4u);  // 0004C027 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004C02A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004C02D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004C030 mov [eax+0x08], edx
        W32(c.eax, 0x7B5530u);  // 0004C033 mov dword ptr [eax], 0x7B5530
        c.esi = Pop(c);  // 0004C039 pop esi
        return Ret(c);  // 0004C03A ret
    }
    c.eax = 0u;  // 0004C03B xor eax, eax
    c.esi = Pop(c);  // 0004C03D pop esi
    return Ret(c);  // 0004C03E ret
}

// SetLowByte_0004C2E0 (0004C2E0)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004C2E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 0004C2E0 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004C2E5 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 5u);  // 0004C2E7 shr cl, 0x05
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004C2EA not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 5u);  // 0004C2EC shl cl, 0x05
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004C2EF xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x20u);  // 0004C2F1 and cl, 0x20
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004C2F4 xor al, cl
    W8(0x901E8Du, uint8_t((c.eax & 0xFF)));  // 0004C2F6 mov byte ptr [0x00901E8D], al
    return Ret(c);  // 0004C2FB ret
}

// Shader_NewVertexIter_0004C750 (0004C750)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004C750(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004C750 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004C753 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004C757 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004C75A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B580Cu);  // 0004C762 mov dword ptr [esp], 0x7B580C
    CallAt(c, R32(0x7B5810u), 0x0004C76F);  // 0004C769 call [0x007B5810]
    c.ecx = R32(c.esp + 0x10u);  // 0004C76F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004C773 mov [ecx], eax
    c.eax = c.ecx;  // 0004C775 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004C777 add esp, 0x0C
    return Ret(c, 0x4);  // 0004C77A ret 0x04
}

// VertexIter_Clone_0004C780 (0004C780)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_0004C780(X86Context& c) {
    Push(c, c.esi);  // 0004C780 push esi
    Push(c, 0xCu);  // 0004C781 push 0x0C
    c.esi = c.ecx;  // 0004C783 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004C78A);  // 0004C785 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004C78A add esp, 0x04
    if (c.eax != 0) {  // 0004C78F jz 0x0004C7AB
        W32(c.eax, 0x7B5828u);  // 0004C791 mov dword ptr [eax], 0x7B5828
        c.ecx = R32(c.esi + 0x4u);  // 0004C797 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004C79A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004C79D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004C7A0 mov [eax+0x08], edx
        W32(c.eax, 0x7B580Cu);  // 0004C7A3 mov dword ptr [eax], 0x7B580C
        c.esi = Pop(c);  // 0004C7A9 pop esi
        return Ret(c);  // 0004C7AA ret
    }
    c.eax = 0u;  // 0004C7AB xor eax, eax
    c.esi = Pop(c);  // 0004C7AD pop esi
    return Ret(c);  // 0004C7AE ret
}

// SetLowByte_0004CA50 (0004CA50)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004CA50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 0004CA50 mov al, byte ptr [0x00901E8C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004CA55 mov cl, al
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004CA57 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004CA59 xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 0004CA5B and cl, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004CA5E xor al, cl
    W8(0x901E8Cu, uint8_t((c.eax & 0xFF)));  // 0004CA60 mov byte ptr [0x00901E8C], al
    return Ret(c);  // 0004CA65 ret
}

// Shader_NewVertexIter_0004D0E0 (0004D0E0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004D0E0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004D0E0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004D0E3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004D0E7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004D0EA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B5AE0u);  // 0004D0F2 mov dword ptr [esp], 0x7B5AE0
    CallAt(c, R32(0x7B5AE4u), 0x0004D0FF);  // 0004D0F9 call [0x007B5AE4]
    c.ecx = R32(c.esp + 0x10u);  // 0004D0FF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004D103 mov [ecx], eax
    c.eax = c.ecx;  // 0004D105 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004D107 add esp, 0x0C
    return Ret(c, 0x4);  // 0004D10A ret 0x04
}

// VertexIter_Clone_0004D110 (0004D110)
// a vertex iterator (12 bytes: its vtable, the mesh, a position; ecx) copied into new memory (`alloc`, the game's
// operator new): first its base class's vtable, then its own. eax the copy, 0 when out of memory
void VertexIter_Clone_0004D110(X86Context& c) {
    Push(c, c.esi);  // 0004D110 push esi
    Push(c, 0xCu);  // 0004D111 push 0x0C
    c.esi = c.ecx;  // 0004D113 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004D11A);  // 0004D115 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004D11A add esp, 0x04
    if (c.eax != 0) {  // 0004D11F jz 0x0004D13B
        W32(c.eax, 0x7B5AFCu);  // 0004D121 mov dword ptr [eax], 0x7B5AFC
        c.ecx = R32(c.esi + 0x4u);  // 0004D127 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004D12A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004D12D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004D130 mov [eax+0x08], edx
        W32(c.eax, 0x7B5AE0u);  // 0004D133 mov dword ptr [eax], 0x7B5AE0
        c.esi = Pop(c);  // 0004D139 pop esi
        return Ret(c);  // 0004D13A ret
    }
    c.eax = 0u;  // 0004D13B xor eax, eax
    c.esi = Pop(c);  // 0004D13D pop esi
    return Ret(c);  // 0004D13E ret
}

// SetLowByte_0004D3E0 (0004D3E0)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004D3E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 0004D3E0 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004D3E5 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 3u);  // 0004D3E7 shr cl, 0x03
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004D3EA not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 3u);  // 0004D3EC shl cl, 0x03
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004D3EF xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x8u);  // 0004D3F1 and cl, 0x08
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004D3F4 xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 0004D3F6 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 0004D3FB ret
}

// Shader_GetName (0004D8C0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName(X86Context& c) {
    Push(c, c.esi);  // 0004D8C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004D8C1 mov esi, [esp+0x08]
    Push(c, 0x7B5D9Cu);  // 0004D8C5 push 0x7B5D9C
    c.ecx = c.esi;  // 0004D8CA mov ecx, esi
    CallAt(c, 0x00011060, 0x0004D8D1);  // 0004D8CC call 0x00011060
    c.eax = c.esi;  // 0004D8D1 mov eax, esi
    c.esi = Pop(c);  // 0004D8D3 pop esi
    return Ret(c, 0x4);  // 0004D8D4 ret 0x04
}

// Shader_NewVertexIter_0004D8E0 (0004D8E0)
// a shader class's new vertex iterator over a mesh (ecx): an iterator (vtable, mesh, 0) built on the stack and copied
// by its vtable's +4 (Clone, ecx the iterator), the copy stored at the argument, which eax returns. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004D8E0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004D8E0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004D8E3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004D8E7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004D8EA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B5DC0u);  // 0004D8F2 mov dword ptr [esp], 0x7B5DC0
    CallAt(c, R32(0x7B5DC4u), 0x0004D8FF);  // 0004D8F9 call [0x007B5DC4]
    c.ecx = R32(c.esp + 0x10u);  // 0004D8FF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004D903 mov [ecx], eax
    c.eax = c.ecx;  // 0004D905 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004D907 add esp, 0x0C
    return Ret(c, 0x4);  // 0004D90A ret 0x04
}

// cd_Construct (0004E9D0)
// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004E9D0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004E9D6 jz 0x0004E9DE
        W32(c.eax, 0x7B6690u);  // 0004E9D8 mov dword ptr [eax], 0x7B6690
    }
    return Ret(c);  // 0004E9DE ret
}

// cd_RegisterName (0004E9E0)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004E9E0 sub esp, 0x20
    Push(c, 0x7B6688u);  // 0004E9E3 push 0x7B6688
    c.ecx = c.esp + 0x4u;  // 0004E9E8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004E9F1);  // 0004E9EC call 0x00011060
    Push(c, 0x4E9D0u);  // 0004E9F1 push 0x4E9D0
    c.eax = c.esp + 0x4u;  // 0004E9F6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004E9FA push eax
    c.ecx = 0x902AD4u;  // 0004E9FB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004EA05);  // 0004EA00 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004EA05 add esp, 0x20
    return Ret(c);  // 0004EA08 ret
}

// Shader_GetName_0004EA10 (0004EA10)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_0004EA10(X86Context& c) {
    Push(c, c.esi);  // 0004EA10 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004EA11 mov esi, [esp+0x08]
    Push(c, 0x7B665Cu);  // 0004EA15 push 0x7B665C
    c.ecx = c.esi;  // 0004EA1A mov ecx, esi
    CallAt(c, 0x00011060, 0x0004EA21);  // 0004EA1C call 0x00011060
    c.eax = c.esi;  // 0004EA21 mov eax, esi
    c.esi = Pop(c);  // 0004EA23 pop esi
    return Ret(c, 0x4);  // 0004EA24 ret 0x04
}

// Shader_AddOpaqueWater (0004EEF0)
// the water classes: sorted by a fixed key (-2 the river and the ocean, -1 the water), drawn before every class
void Shader_AddOpaqueWater(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Du)) & 0x4u) != 0) goto loc_0004EF5B;  // 0004EEF7 jnz 0x0004EF5B
    c.eax = R32(0x9025A8u);  // 0004EEF9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004EEFE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004EF01 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004EF04 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004EF07 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004EF0D jz 0x0004EF2C
        c.edx = R32(c.esp + 0x4u);  // 0004EF0F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004EF13 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004EF17 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004EF1A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004EF1E mov [eax+0x10], ecx
        W32(c.eax, 0x7B6600u);  // 0004EF21 mov dword ptr [eax], 0x7B6600
        W32(c.eax + 0x14u, c.edx);  // 0004EF27 mov [eax+0x14], edx
        goto loc_0004EF2E;  // 0004EF2A jmp 0x0004EF2E
    }
    c.eax = 0u;  // 0004EF2C xor eax, eax
loc_0004EF2E:
    W32(c.eax + 0x8u, 0xFFFFFFFEu);  // 0004EF2E mov dword ptr [eax+0x08], 0xFFFFFFFE
    c.ecx = R32(0x90259Cu);  // 0004EF35 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004EF3B mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004EF41 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004EF44 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004EF4A mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004EF50 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004EF55 inc [eax+0x30C]
loc_0004EF5B:
    return Ret(c, 0xC);  // 0004EF5B ret 0x0C
}

// cd_Register3 (00051100)
void cd_Register3(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00051100 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00051105 sub esp, 0x20
    Push(c, c.esi);  // 00051108 push esi
    c.esi = c.ecx;  // 00051109 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0005110B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0005110E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00051114 inc edx
    c.eax = c.esp + 0x4u;  // 00051115 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00051119 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0005111F mov edx, [esi]
    Push(c, c.eax);  // 00051121 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00051125);  // 00051122 call [edx+0x04]
    c.edx = R32(c.esi);  // 00051125 mov edx, [esi]
    Push(c, c.esi);  // 00051127 push esi
    c.eax = c.esp + 0x8u;  // 00051128 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0005112C push eax
    c.ecx = c.esi;  // 0005112D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00051132);  // 0005112F call [edx+0x04]
    Push(c, c.eax);  // 00051132 push eax
    c.ecx = 0x902AC0u;  // 00051133 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0005113D);  // 00051138 call 0x00093C70
    c.ecx = R32(0x89E7F4u);  // 0005113D mov ecx, [0x0089E7F4]
    Push(c, c.ecx);  // 00051143 push ecx
    Push(c, 0x898EB0u);  // 00051144 push 0x898EB0
    Push(c, 0x9021A4u);  // 00051149 push 0x9021A4
    CallAt(c, 0x000761F0, 0x00051153);  // 0005114E call 0x000761F0
    c.edx = R32(0x89E8E8u);  // 00051153 mov edx, [0x0089E8E8]
    Push(c, c.edx);  // 00051159 push edx
    Push(c, 0x9021A0u);  // 0005115A push 0x9021A0
    CallAt(c, 0x00076210, 0x00051164);  // 0005115F call 0x00076210
    c.eax = R32(0x89E9E0u);  // 00051164 mov eax, [0x0089E9E0]
    Push(c, c.eax);  // 00051169 push eax
    Push(c, 0x9021ACu);  // 0005116A push 0x9021AC
    CallAt(c, 0x00076210, 0x00051174);  // 0005116F call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 00051174 add esp, 0x1C
    c.esi = Pop(c);  // 00051177 pop esi
    c.esp = c.esp + 0x20u;  // 00051178 add esp, 0x20
    return Ret(c);  // 0005117B ret
}

// cd_Init (00051180)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init(X86Context& c) {
    Push(c, 0xCu);  // 00051180 push 0x0C
    CallAt(c, 0x00042C10, 0x00051187);  // 00051182 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00051187 add esp, 0x04
    if (c.eax != 0) {  // 0005118C jz 0x000511B5
        W32(c.eax, 0x7B3EC0u);  // 0005118E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00051194 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0005119A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0005119D mov [0x00909904], eax
        W32(c.eax, 0x7B6BD8u);  // 000511A2 mov dword ptr [eax], 0x7B6BD8
        W8(0x901E8Eu, uint8_t(uint32_t(R8(0x901E8Eu)) & 0xDFu));  // 000511A8 and byte ptr [0x00901E8E], 0xDF
        W32(0x901F48u, c.eax);  // 000511AF mov [0x00901F48], eax
        return Ret(c);  // 000511B4 ret
    }
    W32(0x901F48u, 0x0u);  // 000511B5 mov dword ptr [0x00901F48], 0x00
    return Ret(c);  // 000511BF ret
}

// cd_RegisterName_000514C0 (000514C0)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_000514C0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000514C0 sub esp, 0x20
    Push(c, 0x7B6BFCu);  // 000514C3 push 0x7B6BFC
    c.ecx = c.esp + 0x4u;  // 000514C8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x000514D1);  // 000514CC call 0x00011060
    Push(c, 0x514B0u);  // 000514D1 push 0x514B0
    c.eax = c.esp + 0x4u;  // 000514D6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000514DA push eax
    c.ecx = 0x902AD4u;  // 000514DB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x000514E5);  // 000514E0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 000514E5 add esp, 0x20
    return Ret(c);  // 000514E8 ret
}

// Shader_GetName_000514F0 (000514F0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_000514F0(X86Context& c) {
    Push(c, c.esi);  // 000514F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000514F1 mov esi, [esp+0x08]
    Push(c, 0x7B6BFCu);  // 000514F5 push 0x7B6BFC
    c.ecx = c.esi;  // 000514FA mov ecx, esi
    CallAt(c, 0x00011060, 0x00051501);  // 000514FC call 0x00011060
    c.eax = c.esi;  // 00051501 mov eax, esi
    c.esi = Pop(c);  // 00051503 pop esi
    return Ret(c, 0x4);  // 00051504 ret 0x04
}

// cd_Init_00051910 (00051910)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init_00051910(X86Context& c) {
    Push(c, 0xCu);  // 00051910 push 0x0C
    CallAt(c, 0x00042C10, 0x00051917);  // 00051912 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00051917 add esp, 0x04
    if (c.eax != 0) {  // 0005191C jz 0x00051945
        W32(c.eax, 0x7B3EC0u);  // 0005191E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00051924 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0005192A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0005192D mov [0x00909904], eax
        W32(c.eax, 0x7B6EA8u);  // 00051932 mov dword ptr [eax], 0x7B6EA8
        W8(0x901E8Eu, uint8_t(uint32_t(R8(0x901E8Eu)) & 0xBFu));  // 00051938 and byte ptr [0x00901E8E], 0xBF
        W32(0x901F50u, c.eax);  // 0005193F mov [0x00901F50], eax
        return Ret(c);  // 00051944 ret
    }
    W32(0x901F50u, 0x0u);  // 00051945 mov dword ptr [0x00901F50], 0x00
    return Ret(c);  // 0005194F ret
}

// cdWorldBlend_AddToList (00051970)
// the world classes: a section in view, on the opaque list by the class's number. The blended world's node is 0x18
// bytes, the world's 0x1c (+0x18 cleared)
void cdWorldBlend_AddToList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00051970 push ebp
    c.ebp = c.esp;  // 00051971 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00051973 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 00051976 sub esp, 0x48
    ua = uint32_t(R8(0x901E8Eu)); ub = 0x40u;
    Push(c, c.esi);  // 00051980 push esi
    Push(c, c.edi);  // 00051981 push edi
    if ((ua & ub) != 0) goto loc_00051ABC;  // 00051982 jnz 0x00051ABC
    c.esi = R32(c.ebp + 0x8u);  // 00051988 mov esi, [ebp+0x08]
    c.edi = R32(c.ebp + 0xCu);  // 0005198B mov edi, [ebp+0x0C]
    c.xmm[0] = M128(c.edi + 0x10u);  // 0005198E movaps xmm0, [edi+0x10]
    c.eax = c.esi;  // 00051992 mov eax, esi
    c.ecx = R32(c.eax);  // 00051994 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00051996 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00051999 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0005199D mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000519A0 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000519A4 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000519A7 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000519AB mov [esp+0x1C], edx
    c.xmm[2] = M128(c.esp + 0x10u);  // 000519AF movaps xmm2, [esp+0x10]
    c.eax = c.esi + 0x10u;  // 000519B4 lea eax, [esi+0x10]
    c.ecx = R32(c.eax);  // 000519B7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000519B9 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000519BC mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000519C0 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000519C3 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000519C7 mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000519CA mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000519CE mov [esp+0x3C], edx
    c.xmm[3] = M128(c.esp + 0x30u);  // 000519D2 movaps xmm3, [esp+0x30]
    c.eax = c.esi + 0x20u;  // 000519D7 lea eax, [esi+0x20]
    c.ecx = R32(c.eax);  // 000519DA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000519DC mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 000519DF mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000519E3 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 000519E6 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 000519EA mov edx, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000519ED mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 000519F1 mov [esp+0x4C], edx
    c.eax = c.esi + 0x30u;  // 000519F5 lea eax, [esi+0x30]
    c.ecx = R32(c.eax);  // 000519F8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000519FA mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 000519FD mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00051A01 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 00051A04 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 00051A08 mov edx, [eax+0x0C]
    c.eax = R32(c.edi + 0x20u);  // 00051A0B mov eax, [edi+0x20]
    c.xmm[1] = c.xmm[0];  // 00051A0E movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00051A11 shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 00051A15 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 00051A18 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00051A1C mov [esp+0x2C], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 00051A20 movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[2]);  // 00051A25 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00051A28 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00051A2B shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 00051A2F mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00051A32 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00051A35 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x40u);  // 00051A39 movaps xmm0, [esp+0x40]
    Push(c, c.eax);  // 00051A3E push eax
    c.ecx = c.esp + 0x44u;  // 00051A3F lea ecx, [esp+0x44]
    AddPs(c.xmm[1], c.xmm[3]);  // 00051A43 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 00051A46 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 00051A49 addps xmm1, xmm0
    Push(c, c.ecx);  // 00051A4C push ecx
    M128(c.esp + 0x48u) = c.xmm[1];  // 00051A4D movaps [esp+0x48], xmm1
    CallAt(c, 0x00029200, 0x00051A57);  // 00051A52 call 0x00029200
    c.esp = c.esp + 0x8u;  // 00051A57 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00051ABC;  // 00051A5C jz 0x00051ABC
    c.eax = R32(0x9025A8u);  // 00051A5E mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 00051A63 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00051A66 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.edx = c.eax + 0x18u;  // 00051A69 lea edx, [eax+0x18]
    W32(0x9025A8u, c.edx);  // 00051A6C mov [0x009025A8], edx
    if (ua != 0) {  // 00051A72 jz 0x00051A88
        c.ecx = R32(c.ebp + 0x10u);  // 00051A74 mov ecx, [ebp+0x10]
        W32(c.eax + 0xCu, c.esi);  // 00051A77 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edi);  // 00051A7A mov [eax+0x10], edi
        W32(c.eax, 0x7B6EA0u);  // 00051A7D mov dword ptr [eax], 0x7B6EA0
        W32(c.eax + 0x14u, c.ecx);  // 00051A83 mov [eax+0x14], ecx
        goto loc_00051A8A;  // 00051A86 jmp 0x00051A8A
    }
    c.eax = 0u;  // 00051A88 xor eax, eax
loc_00051A8A:
    c.edx = R32(0x901F50u);  // 00051A8A mov edx, [0x00901F50]
    c.ecx = R32(c.edx + 0x8u);  // 00051A90 mov ecx, [edx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00051A93 mov [eax+0x08], ecx
    c.edx = R32(0x90259Cu);  // 00051A96 mov edx, [0x0090259C]
    c.ecx = R32(c.edx + 0x304u);  // 00051A9C mov ecx, [edx+0x304]
    W32(c.eax + 0x4u, c.ecx);  // 00051AA2 mov [eax+0x04], ecx
    c.edx = R32(0x90259Cu);  // 00051AA5 mov edx, [0x0090259C]
    W32(c.edx + 0x304u, c.eax);  // 00051AAB mov [edx+0x304], eax
    c.eax = R32(0x90259Cu);  // 00051AB1 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 00051AB6 inc [eax+0x30C]
loc_00051ABC:
    c.edi = Pop(c);  // 00051ABC pop edi
    c.esi = Pop(c);  // 00051ABD pop esi
    c.esp = c.ebp;  // 00051ABE mov esp, ebp
    c.ebp = Pop(c);  // 00051AC0 pop ebp
    return Ret(c, 0xC);  // 00051AC1 ret 0x0C
}

// cd_Construct_00051AD0 (00051AD0)
// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct_00051AD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00051AD0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00051AD6 jz 0x00051ADE
        W32(c.eax, 0x7B6EDCu);  // 00051AD8 mov dword ptr [eax], 0x7B6EDC
    }
    return Ret(c);  // 00051ADE ret
}

// cd_RegisterName_00051AE0 (00051AE0)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_00051AE0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00051AE0 sub esp, 0x20
    Push(c, 0x7B6ECCu);  // 00051AE3 push 0x7B6ECC
    c.ecx = c.esp + 0x4u;  // 00051AE8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00051AF1);  // 00051AEC call 0x00011060
    Push(c, 0x51AD0u);  // 00051AF1 push 0x51AD0
    c.eax = c.esp + 0x4u;  // 00051AF6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00051AFA push eax
    c.ecx = 0x902AD4u;  // 00051AFB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x00051B05);  // 00051B00 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 00051B05 add esp, 0x20
    return Ret(c);  // 00051B08 ret
}

// Shader_InitVertexShaders_00052600 (00052600)
void Shader_InitVertexShaders_00052600(X86Context& c) {
    Push(c, c.ebx);  // 00052600 push ebx
    Push(c, c.ebp);  // 00052601 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00052602 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00052606 push esi
    Push(c, c.edi);  // 00052607 push edi
    c.esi = 0x89EC3Cu;  // 00052608 mov esi, 0x89EC3C
    c.edi = 0x9021B4u;  // 0005260D mov edi, 0x9021B4
    c.ebx = 0x2u;  // 00052612 mov ebx, 0x02
loc_00052617:
    c.eax = R32(c.esi);  // 00052617 mov eax, [esi]
    Push(c, c.eax);  // 00052619 push eax
    Push(c, c.ebp);  // 0005261A push ebp
    Push(c, c.edi);  // 0005261B push edi
    CallAt(c, 0x000761F0, 0x00052621);  // 0005261C call 0x000761F0
    c.esp = c.esp + 0xCu;  // 00052621 add esp, 0x0C
    c.esi = c.esi + 0x4u;  // 00052624 add esi, 0x04
    c.edi = c.edi + 0x8u;  // 00052627 add edi, 0x08
    c.ebx = c.ebx - 1u;  // 0005262A dec ebx
    if (c.ebx != 0) goto loc_00052617;  // 0005262B jnz 0x00052617
    c.edi = Pop(c);  // 0005262D pop edi
    c.esi = Pop(c);  // 0005262E pop esi
    c.ebp = Pop(c);  // 0005262F pop ebp
    c.ebx = Pop(c);  // 00052630 pop ebx
    return Ret(c);  // 00052631 ret
}

// Shader_InitPixelShaders_00052680 (00052680)
// a class's shaders made from its programs (cdecl): `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes
// each, with the vertex declaration, the argument)
void Shader_InitPixelShaders_00052680(X86Context& c) {
    Push(c, c.esi);  // 00052680 push esi
    Push(c, c.edi);  // 00052681 push edi
    c.esi = 0u;  // 00052682 xor esi, esi
    c.edi = 0x4u;  // 00052684 mov edi, 0x04
    // 00052689 lea esp, [esp] (filler)
loc_00052690:
    c.eax = R32(c.esi + 0x89F450u);  // 00052690 mov eax, [esi+0x89F450]
    Push(c, c.eax);  // 00052696 push eax
    c.ecx = c.esi + 0x9021D4u;  // 00052697 lea ecx, [esi+0x9021D4]
    Push(c, c.ecx);  // 0005269D push ecx
    CallAt(c, 0x00076210, 0x000526A3);  // 0005269E call 0x00076210
    c.esp = c.esp + 0x8u;  // 000526A3 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 000526A6 add esi, 0x04
    c.edi = c.edi - 1u;  // 000526A9 dec edi
    if (c.edi != 0) goto loc_00052690;  // 000526AA jnz 0x00052690
    c.edi = Pop(c);  // 000526AC pop edi
    c.esi = Pop(c);  // 000526AD pop esi
    return Ret(c);  // 000526AE ret
}

// Shader_InitPixelShaders_000526B0 (000526B0)
// a class's shaders made from its programs (cdecl): `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes
// each, with the vertex declaration, the argument)
void Shader_InitPixelShaders_000526B0(X86Context& c) {
    Push(c, c.esi);  // 000526B0 push esi
    Push(c, c.edi);  // 000526B1 push edi
    c.esi = 0u;  // 000526B2 xor esi, esi
    c.edi = 0x2u;  // 000526B4 mov edi, 0x02
    // 000526B9 lea esp, [esp] (filler)
loc_000526C0:
    c.eax = R32(c.esi + 0x89F640u);  // 000526C0 mov eax, [esi+0x89F640]
    Push(c, c.eax);  // 000526C6 push eax
    c.ecx = c.esi + 0x9021E4u;  // 000526C7 lea ecx, [esi+0x9021E4]
    Push(c, c.ecx);  // 000526CD push ecx
    CallAt(c, 0x00076210, 0x000526D3);  // 000526CE call 0x00076210
    c.esp = c.esp + 0x8u;  // 000526D3 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 000526D6 add esi, 0x04
    c.edi = c.edi - 1u;  // 000526D9 dec edi
    if (c.edi != 0) goto loc_000526C0;  // 000526DA jnz 0x000526C0
    c.edi = Pop(c);  // 000526DC pop edi
    c.esi = Pop(c);  // 000526DD pop esi
    return Ret(c);  // 000526DE ret
}

// Shader_GetName_000526E0 (000526E0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_000526E0(X86Context& c) {
    Push(c, c.esi);  // 000526E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000526E1 mov esi, [esp+0x08]
    Push(c, 0x7B6ECCu);  // 000526E5 push 0x7B6ECC
    c.ecx = c.esi;  // 000526EA mov ecx, esi
    CallAt(c, 0x00011060, 0x000526F1);  // 000526EC call 0x00011060
    c.eax = c.esi;  // 000526F1 mov eax, esi
    c.esi = Pop(c);  // 000526F3 pop esi
    return Ret(c, 0x4);  // 000526F4 ret 0x04
}

// cd_Register3_00052B90 (00052B90)
void cd_Register3_00052B90(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00052B90 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00052B95 sub esp, 0x20
    Push(c, c.esi);  // 00052B98 push esi
    c.esi = c.ecx;  // 00052B99 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00052B9B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00052B9E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00052BA4 inc edx
    c.eax = c.esp + 0x4u;  // 00052BA5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00052BA9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00052BAF mov edx, [esi]
    Push(c, c.eax);  // 00052BB1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00052BB5);  // 00052BB2 call [edx+0x04]
    c.edx = R32(c.esi);  // 00052BB5 mov edx, [esi]
    Push(c, c.esi);  // 00052BB7 push esi
    c.eax = c.esp + 0x8u;  // 00052BB8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00052BBC push eax
    c.ecx = c.esi;  // 00052BBD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00052BC2);  // 00052BBF call [edx+0x04]
    Push(c, c.eax);  // 00052BC2 push eax
    c.ecx = 0x902AC0u;  // 00052BC3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00052BCD);  // 00052BC8 call 0x00093C70
    c.ecx = R32(0x89F834u);  // 00052BCD mov ecx, [0x0089F834]
    Push(c, c.ecx);  // 00052BD3 push ecx
    Push(c, 0x899130u);  // 00052BD4 push 0x899130
    Push(c, 0x9021F8u);  // 00052BD9 push 0x9021F8
    CallAt(c, 0x000761F0, 0x00052BE3);  // 00052BDE call 0x000761F0
    c.edx = R32(0x89F928u);  // 00052BE3 mov edx, [0x0089F928]
    Push(c, c.edx);  // 00052BE9 push edx
    Push(c, 0x902200u);  // 00052BEA push 0x902200
    CallAt(c, 0x00076210, 0x00052BF4);  // 00052BEF call 0x00076210
    c.eax = R32(0x89FA20u);  // 00052BF4 mov eax, [0x0089FA20]
    Push(c, c.eax);  // 00052BF9 push eax
    Push(c, 0x9021F4u);  // 00052BFA push 0x9021F4
    CallAt(c, 0x00076210, 0x00052C04);  // 00052BFF call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 00052C04 add esp, 0x1C
    c.esi = Pop(c);  // 00052C07 pop esi
    c.esp = c.esp + 0x20u;  // 00052C08 add esp, 0x20
    return Ret(c);  // 00052C0B ret
}

// cd_Init_00052C10 (00052C10)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init_00052C10(X86Context& c) {
    Push(c, 0xCu);  // 00052C10 push 0x0C
    CallAt(c, 0x00042C10, 0x00052C17);  // 00052C12 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00052C17 add esp, 0x04
    if (c.eax != 0) {  // 00052C1C jz 0x00052C45
        W32(c.eax, 0x7B3EC0u);  // 00052C1E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00052C24 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 00052C2A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 00052C2D mov [0x00909904], eax
        W32(c.eax, 0x7B7198u);  // 00052C32 mov dword ptr [eax], 0x7B7198
        W8(0x901E8Fu, uint8_t(uint32_t(R8(0x901E8Fu)) & 0xFEu));  // 00052C38 and byte ptr [0x00901E8F], 0xFE
        W32(0x901F60u, c.eax);  // 00052C3F mov [0x00901F60], eax
        return Ret(c);  // 00052C44 ret
    }
    W32(0x901F60u, 0x0u);  // 00052C45 mov dword ptr [0x00901F60], 0x00
    return Ret(c);  // 00052C4F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000442A0) { decomp::exact::Str_EqualN(ctx); }
DECOMP_FUNC(000449B0) { decomp::exact::cdOcean_WaveSet_SetDefaults(ctx); }
DECOMP_FUNC(00045610) { decomp::exact::R_SetDebugViewMode(ctx); }
DECOMP_FUNC(00045630) { decomp::exact::R_SetTextureMip(ctx); }
DECOMP_FUNC(00046300) { decomp::exact::SetLowByte(ctx); }
DECOMP_FUNC(00046890) { decomp::exact::SetLowByte_00046890(ctx); }
DECOMP_FUNC(000468B0) { decomp::exact::cdDebug_AddToList(ctx); }
DECOMP_FUNC(00046BB0) { decomp::exact::cdDebug_GetSortInfo(ctx); }
DECOMP_FUNC(00047A30) { decomp::exact::SetLowByte_00047A30(ctx); }
DECOMP_FUNC(00047EA0) { decomp::exact::Shader_NewVertexIter(ctx); }
DECOMP_FUNC(00047ED0) { decomp::exact::VertexIter_Clone(ctx); }
DECOMP_FUNC(000481C0) { decomp::exact::Shader_AddOpaqueByClass(ctx); }
DECOMP_FUNC(00048240) { decomp::exact::SetLowByte_00048240(ctx); }
DECOMP_FUNC(00048600) { decomp::exact::Shader_NewVertexIter_00048600(ctx); }
DECOMP_FUNC(00048630) { decomp::exact::VertexIter_Clone_00048630(ctx); }
DECOMP_FUNC(00048900) { decomp::exact::SetLowByte_00048900(ctx); }
DECOMP_FUNC(00049060) { decomp::exact::Shader_InitVertexShaders(ctx); }
DECOMP_FUNC(000490A0) { decomp::exact::Shader_InitPixelShaders(ctx); }
DECOMP_FUNC(000491F0) { decomp::exact::Shader_NewVertexIter_000491F0(ctx); }
DECOMP_FUNC(00049220) { decomp::exact::VertexIter_Clone_00049220(ctx); }
DECOMP_FUNC(00049B70) { decomp::exact::SetLowByte_00049B70(ctx); }
DECOMP_FUNC(00049C30) { decomp::exact::cdSimpleAlpha_ClampDebugPulse(ctx); }
DECOMP_FUNC(0004A8A0) { decomp::exact::Shader_InitVertexShaders_0004A8A0(ctx); }
DECOMP_FUNC(0004A910) { decomp::exact::Shader_InitPixelShaders_0004A910(ctx); }
DECOMP_FUNC(0004A960) { decomp::exact::Shader_NewVertexIter_0004A960(ctx); }
DECOMP_FUNC(0004A990) { decomp::exact::VertexIter_Clone_0004A990(ctx); }
DECOMP_FUNC(0004AC80) { decomp::exact::SetLowByte_0004AC80(ctx); }
DECOMP_FUNC(0004B0E0) { decomp::exact::Shader_NewVertexIter_0004B0E0(ctx); }
DECOMP_FUNC(0004B110) { decomp::exact::VertexIter_Clone_0004B110(ctx); }
DECOMP_FUNC(0004B400) { decomp::exact::SetLowByte_0004B400(ctx); }
DECOMP_FUNC(0004B8A0) { decomp::exact::Shader_NewVertexIter_0004B8A0(ctx); }
DECOMP_FUNC(0004B8D0) { decomp::exact::VertexIter_Clone_0004B8D0(ctx); }
DECOMP_FUNC(0004BBA0) { decomp::exact::SetLowByte_0004BBA0(ctx); }
DECOMP_FUNC(0004BFE0) { decomp::exact::Shader_NewVertexIter_0004BFE0(ctx); }
DECOMP_FUNC(0004C010) { decomp::exact::VertexIter_Clone_0004C010(ctx); }
DECOMP_FUNC(0004C2E0) { decomp::exact::SetLowByte_0004C2E0(ctx); }
DECOMP_FUNC(0004C750) { decomp::exact::Shader_NewVertexIter_0004C750(ctx); }
DECOMP_FUNC(0004C780) { decomp::exact::VertexIter_Clone_0004C780(ctx); }
DECOMP_FUNC(0004CA50) { decomp::exact::SetLowByte_0004CA50(ctx); }
DECOMP_FUNC(0004D0E0) { decomp::exact::Shader_NewVertexIter_0004D0E0(ctx); }
DECOMP_FUNC(0004D110) { decomp::exact::VertexIter_Clone_0004D110(ctx); }
DECOMP_FUNC(0004D3E0) { decomp::exact::SetLowByte_0004D3E0(ctx); }
DECOMP_FUNC(0004D8C0) { decomp::exact::Shader_GetName(ctx); }
DECOMP_FUNC(0004D8E0) { decomp::exact::Shader_NewVertexIter_0004D8E0(ctx); }
DECOMP_FUNC(0004E9D0) { decomp::exact::cd_Construct(ctx); }
DECOMP_FUNC(0004E9E0) { decomp::exact::cd_RegisterName(ctx); }
DECOMP_FUNC(0004EA10) { decomp::exact::Shader_GetName_0004EA10(ctx); }
DECOMP_FUNC(0004EEF0) { decomp::exact::Shader_AddOpaqueWater(ctx); }
DECOMP_FUNC(00051100) { decomp::exact::cd_Register3(ctx); }
DECOMP_FUNC(00051180) { decomp::exact::cd_Init(ctx); }
DECOMP_FUNC(000514C0) { decomp::exact::cd_RegisterName_000514C0(ctx); }
DECOMP_FUNC(000514F0) { decomp::exact::Shader_GetName_000514F0(ctx); }
DECOMP_FUNC(00051910) { decomp::exact::cd_Init_00051910(ctx); }
DECOMP_FUNC(00051970) { decomp::exact::cdWorldBlend_AddToList(ctx); }
DECOMP_FUNC(00051AD0) { decomp::exact::cd_Construct_00051AD0(ctx); }
DECOMP_FUNC(00051AE0) { decomp::exact::cd_RegisterName_00051AE0(ctx); }
DECOMP_FUNC(00052600) { decomp::exact::Shader_InitVertexShaders_00052600(ctx); }
DECOMP_FUNC(00052680) { decomp::exact::Shader_InitPixelShaders_00052680(ctx); }
DECOMP_FUNC(000526B0) { decomp::exact::Shader_InitPixelShaders_000526B0(ctx); }
DECOMP_FUNC(000526E0) { decomp::exact::Shader_GetName_000526E0(ctx); }
DECOMP_FUNC(00052B90) { decomp::exact::cd_Register3_00052B90(ctx); }
DECOMP_FUNC(00052C10) { decomp::exact::cd_Init_00052C10(ctx); }
