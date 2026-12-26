// effects/fx_load: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// FxRenderer_NewOp53 (00099CE0)
// cdecl: the parameter block (FxRenderer_NewOp53)
void FxRenderer_NewOp53(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 00099CE0 sub esp, 0x40
    c.ecx = R32(c.esp + 0x44u);  // 00099CE3 mov ecx, [esp+0x44]
    c.eax = R32(c.ecx);  // 00099CE7 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 00099CE9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00099CEC movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00099CF4 push esi
    W32(c.esp + 0x14u, 0x0u);  // 00099CF5 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x18u, 0x0u);  // 00099CFD mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00099D05 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00099D0B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00099D11 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00099D17 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00099D1D movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00099D23 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00099D29 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, 0x0u);  // 00099D2F mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00099D37 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00099D3D movss [esp+0x40], xmm0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 00099D43 movsx ecx, word ptr [ecx+0x06]
    Push(c, c.edi);  // 00099D47 push edi
    c.esi = c.eax;  // 00099D48 mov esi, eax
    c.edx = R32(c.esi);  // 00099D4A mov edx, [esi]
    W32(c.esp + 0x8u, c.edx);  // 00099D4C mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 00099D50 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 00099D53 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00099D56 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 00099D59 mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.esi);  // 00099D5D mov [esp+0x14], esi
    c.edx = c.eax + 0x10u;  // 00099D61 lea edx, [eax+0x10]
    c.esi = c.edx;  // 00099D64 mov esi, edx
    c.edx = R32(c.esi);  // 00099D66 mov edx, [esi]
    W32(c.esp + 0x10u, c.edi);  // 00099D68 mov [esp+0x10], edi
    W32(c.esp + 0x8u, c.edx);  // 00099D6C mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 00099D70 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 00099D73 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00099D76 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00099D79 mov [esp+0x1C], edx
    W32(c.esp + 0x10u, c.edi);  // 00099D7D mov [esp+0x10], edi
    c.edx = c.eax + 0x20u;  // 00099D81 lea edx, [eax+0x20]
    c.edi = c.edx;  // 00099D84 mov edi, edx
    c.edx = R32(c.edi);  // 00099D86 mov edx, [edi]
    W32(c.esp + 0x8u, c.edx);  // 00099D88 mov [esp+0x08], edx
    c.edx = R32(c.edi + 0x4u);  // 00099D8C mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00099D8F mov [esp+0x14], esi
    c.esi = R32(c.edi + 0x8u);  // 00099D93 mov esi, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00099D96 mov edi, [edi+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 00099D99 add ecx, 0xFFFFFFFC
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x20u, c.edx);  // 00099D9F mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.esi);  // 00099DA3 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.edi);  // 00099DA7 mov [esp+0x28], edi
    if (ua > ub) goto loc_00099F4A;  // 00099DAB jnbe 0x00099F4A
    switch (R32(c.ecx * 4 + 0x99F78u)) {  // 00099DB1 jmp [ecx*4+0x99F78]
    case 0x99DB8u: goto loc_00099DB8;
    case 0x99DDDu: goto loc_00099DDD;
    case 0x99E36u: goto loc_00099E36;
    case 0x99EAFu: goto loc_00099EAF;
    default: return Jump(c, R32(c.ecx * 4 + 0x99F78u));
    }
loc_00099DB8:
    c.eax = c.eax + 0x30u;  // 00099DB8 add eax, 0x30
    c.ecx = c.eax;  // 00099DBB mov ecx, eax
    c.edx = R32(c.ecx);  // 00099DBD mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 00099DBF mov eax, [ecx+0x04]
    W32(c.esp + 0x8u, c.edx);  // 00099DC2 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 00099DC6 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00099DC9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 00099DCC mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.ecx);  // 00099DD0 mov [esp+0x14], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 00099DD4 mov [esp+0x3C], eax
    goto loc_00099F4A;  // 00099DD8 jmp 0x00099F4A
loc_00099DDD:
    c.edx = c.eax + 0x30u;  // 00099DDD lea edx, [eax+0x30]
    c.ecx = R32(c.edx);  // 00099DE0 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00099DE2 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00099DE6 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00099DE9 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00099DED mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00099DF0 mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00099DF3 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00099DF9 movss [esp+0x40], xmm0
    c.eax = c.eax + 0x40u;  // 00099DFF add eax, 0x40
    W32(c.esp + 0x10u, c.ecx);  // 00099E02 mov [esp+0x10], ecx
    c.ecx = R32(c.eax);  // 00099E06 mov ecx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00099E08 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x4u);  // 00099E0C mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 00099E0F mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00099E13 mov ecx, [eax+0x08]
    W32(c.esp + 0xCu, c.edx);  // 00099E16 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0xCu);  // 00099E1A mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00099E1D movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 00099E23 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 00099E27 mov [esp+0x14], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00099E2B movss [esp+0x44], xmm0
    goto loc_00099F4A;  // 00099E31 jmp 0x00099F4A
loc_00099E36:
    c.ecx = c.eax + 0x30u;  // 00099E36 lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 00099E39 mov edx, ecx
    c.ecx = R32(c.edx);  // 00099E3B mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00099E3D mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00099E41 mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 00099E44 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00099E47 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00099E4A mov [esp+0x3C], ecx
    c.ecx = c.eax + 0x40u;  // 00099E4E lea ecx, [eax+0x40]
    W32(c.esp + 0x14u, c.edx);  // 00099E51 mov [esp+0x14], edx
    c.edx = R32(c.ecx);  // 00099E55 mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 00099E57 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 00099E5B mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 00099E5E mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 00099E62 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00099E65 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00099E68 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00099E6E movss [esp+0x40], xmm0
    c.eax = c.eax + 0x50u;  // 00099E74 add eax, 0x50
    W32(c.esp + 0x10u, c.esi);  // 00099E77 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 00099E7B mov [esp+0x10], edx
    c.edx = R32(c.eax);  // 00099E7F mov edx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00099E81 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00099E85 mov ecx, [eax+0x04]
    W32(c.esp + 0x8u, c.edx);  // 00099E88 mov [esp+0x08], edx
    c.edx = R32(c.eax + 0x8u);  // 00099E8C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00099E8F mov eax, [eax+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00099E92 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00099E96 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 00099E9C mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 00099EA0 mov [esp+0x14], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00099EA4 movss [esp+0x44], xmm0
    goto loc_00099F4A;  // 00099EAA jmp 0x00099F4A
loc_00099EAF:
    c.ecx = c.eax + 0x30u;  // 00099EAF lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 00099EB2 mov edx, ecx
    c.ecx = R32(c.edx);  // 00099EB4 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00099EB6 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00099EBA mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 00099EBD mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00099EC0 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00099EC3 mov [esp+0x3C], ecx
    W32(c.esp + 0x14u, c.edx);  // 00099EC7 mov [esp+0x14], edx
    c.ecx = c.eax + 0x40u;  // 00099ECB lea ecx, [eax+0x40]
    c.edx = R32(c.ecx);  // 00099ECE mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 00099ED0 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 00099ED4 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 00099ED7 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 00099EDB mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00099EDE mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00099EE1 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 00099EE7 mov [esp+0x14], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00099EEB movss [esp+0x40], xmm0
    W32(c.esp + 0x10u, c.esi);  // 00099EF1 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 00099EF5 mov [esp+0x10], edx
    c.edx = c.eax + 0x50u;  // 00099EF9 lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 00099EFC mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 00099EFE mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00099F02 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00099F05 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00099F09 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00099F0C mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00099F0F movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 00099F15 mov [esp+0x10], ecx
    c.eax = c.eax + 0x60u;  // 00099F19 add eax, 0x60
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00099F1C movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edx);  // 00099F22 mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 00099F26 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 00099F28 sub esp, 0x10
    c.ecx = c.esp;  // 00099F2B mov ecx, esp
    W32(c.ecx, c.edx);  // 00099F2D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00099F2F mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00099F32 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00099F35 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00099F38 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 00099F3B mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 00099F3E mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x28u;  // 00099F41 lea ecx, [esp+0x28]
    CallAt(c, 0x00099100, 0x00099F4A);  // 00099F45 call 0x00099100
loc_00099F4A:
    c.ecx = R32(0x8BB760u);  // 00099F4A mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 00099F50 mov edx, [ecx]
    Push(c, 0x10u);  // 00099F52 push 0x10
    Push(c, 0x40u);  // 00099F54 push 0x40
    CallAt(c, R32(c.edx + 0x4u), 0x00099F59);  // 00099F56 call [edx+0x04]
    if (c.eax != 0) {  // 00099F5B jz 0x00099F6F
        c.ecx = c.esp + 0x18u;  // 00099F5D lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00099F61 push ecx
        c.ecx = c.eax;  // 00099F62 mov ecx, eax
        CallAt(c, 0x0009EF00, 0x00099F69);  // 00099F64 call 0x0009EF00
        c.edi = Pop(c);  // 00099F69 pop edi
        c.esi = Pop(c);  // 00099F6A pop esi
        c.esp = c.esp + 0x40u;  // 00099F6B add esp, 0x40
        return Ret(c);  // 00099F6E ret
    }
    c.edi = Pop(c);  // 00099F6F pop edi
    c.eax = 0u;  // 00099F70 xor eax, eax
    c.esi = Pop(c);  // 00099F72 pop esi
    c.esp = c.esp + 0x40u;  // 00099F73 add esp, 0x40
    return Ret(c);  // 00099F76 ret
}

// FxRenderer_NewOpGrid (00099F90)
// FxRenderer_NewOpGrid
void FxRenderer_NewOpGrid(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x48u;  // 00099F90 sub esp, 0x48
    c.ecx = R32(c.esp + 0x4Cu);  // 00099F93 mov ecx, [esp+0x4C]
    c.eax = R32(c.ecx);  // 00099F97 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 00099F99 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00099F9C movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00099FA4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00099FAA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00099FB0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00099FB6 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00099FBC movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00099FC2 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00099FC8 movss [esp+0x30], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00099FCE movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00099FD4 movss [esp+0x3C], xmm0
    Push(c, c.ebx);  // 00099FDA push ebx
    Push(c, c.esi);  // 00099FDB push esi
    Push(c, c.edi);  // 00099FDC push edi
    c.esi = 0u;  // 00099FDD xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 00099FDF mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 00099FE3 mov [esp+0x20], esi
    W32(c.esp + 0x4Cu, c.esi);  // 00099FE7 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 00099FEB mov [esp+0x50], esi
    W32(c.esp + 0x40u, c.esi);  // 00099FEF mov [esp+0x40], esi
    c.edi = c.eax;  // 00099FF3 mov edi, eax
    c.edx = R32(c.edi);  // 00099FF5 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 00099FF7 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 00099FFB mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 00099FFE mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009A001 mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009A004 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009A008 mov [esp+0x18], edi
    c.edx = c.eax + 0x10u;  // 0009A00C lea edx, [eax+0x10]
    c.edi = c.edx;  // 0009A00F mov edi, edx
    c.edx = R32(c.edi);  // 0009A011 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009A013 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009A017 mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0009A01A mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009A01E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009A021 mov edi, [edi+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 0009A024 mov [esp+0x20], edx
    W32(c.esp + 0x18u, c.edi);  // 0009A028 mov [esp+0x18], edi
    c.edx = c.eax + 0x20u;  // 0009A02C lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009A02F mov edi, edx
    c.edx = R32(c.edi);  // 0009A031 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009A033 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009A037 mov edx, [edi+0x04]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009A03A movsx ecx, word ptr [ecx+0x06]
    W32(c.esp + 0x14u, c.ebx);  // 0009A03E mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009A042 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009A045 mov edi, [edi+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0009A048 mov [esp+0x4C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009A04C mov [esp+0x18], edi
    c.edx = c.eax + 0x30u;  // 0009A050 lea edx, [eax+0x30]
    c.edi = c.edx;  // 0009A053 mov edi, edx
    c.edx = R32(c.edi);  // 0009A055 mov edx, [edi]
    W32(c.esp + 0x14u, c.ebx);  // 0009A057 mov [esp+0x14], ebx
    W32(c.esp + 0xCu, c.edx);  // 0009A05B mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009A05F mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009A062 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009A065 mov edi, [edi+0x0C]
    W32(c.esp + 0x50u, c.edx);  // 0009A068 mov [esp+0x50], edx
    W32(c.esp + 0x14u, c.ebx);  // 0009A06C mov [esp+0x14], ebx
    c.edx = c.eax + 0x40u;  // 0009A070 lea edx, [eax+0x40]
    c.ebx = c.edx;  // 0009A073 mov ebx, edx
    c.edx = R32(c.ebx);  // 0009A075 mov edx, [ebx]
    W32(c.esp + 0xCu, c.edx);  // 0009A077 mov [esp+0x0C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0009A07B mov edx, [ebx+0x04]
    W32(c.esp + 0x18u, c.edi);  // 0009A07E mov [esp+0x18], edi
    c.edi = R32(c.ebx + 0x8u);  // 0009A082 mov edi, [ebx+0x08]
    c.ebx = R32(c.ebx + 0xCu);  // 0009A085 mov ebx, [ebx+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFAu;  // 0009A088 add ecx, 0xFFFFFFFA
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x24u, c.edx);  // 0009A08E mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edi);  // 0009A092 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebx);  // 0009A096 mov [esp+0x2C], ebx
    if (ua > ub) goto loc_0009A23B;  // 0009A09A jnbe 0x0009A23B
    switch (R32(c.ecx * 4 + 0x9A26Cu)) {  // 0009A0A0 jmp [ecx*4+0x9A26C]
    case 0x9A0A7u: goto loc_0009A0A7;
    case 0x9A0CCu: goto loc_0009A0CC;
    case 0x9A125u: goto loc_0009A125;
    case 0x9A19Eu: goto loc_0009A19E;
    default: return Jump(c, R32(c.ecx * 4 + 0x9A26Cu));
    }
loc_0009A0A7:
    c.eax = c.eax + 0x50u;  // 0009A0A7 add eax, 0x50
    c.ecx = c.eax;  // 0009A0AA mov ecx, eax
    c.edx = R32(c.ecx);  // 0009A0AC mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009A0AE mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009A0B1 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A0B5 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A0B8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 0009A0BB mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.ecx);  // 0009A0BF mov [esp+0x18], ecx
    W32(c.esp + 0x40u, c.eax);  // 0009A0C3 mov [esp+0x40], eax
    goto loc_0009A23B;  // 0009A0C7 jmp 0x0009A23B
loc_0009A0CC:
    c.edx = c.eax + 0x50u;  // 0009A0CC lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009A0CF mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009A0D1 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A0D5 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009A0D8 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009A0DC mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A0DF mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009A0E2 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A0E8 movss [esp+0x44], xmm0
    c.eax = c.eax + 0x60u;  // 0009A0EE add eax, 0x60
    W32(c.esp + 0x14u, c.ecx);  // 0009A0F1 mov [esp+0x14], ecx
    c.ecx = R32(c.eax);  // 0009A0F5 mov ecx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0009A0F7 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 0009A0FB mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009A0FE mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009A102 mov ecx, [eax+0x08]
    W32(c.esp + 0x10u, c.edx);  // 0009A105 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0xCu);  // 0009A109 mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009A10C movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009A112 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009A116 mov [esp+0x18], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009A11A movss [esp+0x48], xmm0
    goto loc_0009A23B;  // 0009A120 jmp 0x0009A23B
loc_0009A125:
    c.ecx = c.eax + 0x50u;  // 0009A125 lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009A128 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009A12A mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009A12C mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A130 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009A133 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A136 mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009A139 mov [esp+0x40], ecx
    c.ecx = c.eax + 0x60u;  // 0009A13D lea ecx, [eax+0x60]
    W32(c.esp + 0x18u, c.edx);  // 0009A140 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0009A144 mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009A146 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009A14A mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009A14D mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A151 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A154 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009A157 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A15D movss [esp+0x44], xmm0
    c.eax = c.eax + 0x70u;  // 0009A163 add eax, 0x70
    W32(c.esp + 0x14u, c.edi);  // 0009A166 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009A16A mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009A16E mov edx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0009A170 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009A174 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009A177 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 0009A17B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009A17E mov eax, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009A181 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009A185 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0009A18B mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 0009A18F mov [esp+0x18], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009A193 movss [esp+0x48], xmm0
    goto loc_0009A23B;  // 0009A199 jmp 0x0009A23B
loc_0009A19E:
    c.ecx = c.eax + 0x50u;  // 0009A19E lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009A1A1 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009A1A3 mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009A1A5 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A1A9 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009A1AC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A1AF mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009A1B2 mov [esp+0x40], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009A1B6 mov [esp+0x18], edx
    c.ecx = c.eax + 0x60u;  // 0009A1BA lea ecx, [eax+0x60]
    c.edx = R32(c.ecx);  // 0009A1BD mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009A1BF mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009A1C3 mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009A1C6 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A1CA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A1CD mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009A1D0 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0009A1D6 mov [esp+0x18], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A1DA movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edi);  // 0009A1E0 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009A1E4 mov [esp+0x14], edx
    c.edx = c.eax + 0x70u;  // 0009A1E8 lea edx, [eax+0x70]
    c.ecx = R32(c.edx);  // 0009A1EB mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009A1ED mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A1F1 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009A1F4 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009A1F8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A1FB mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009A1FE movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009A204 mov [esp+0x14], ecx
    c.eax = c.eax + 0x80u;  // 0009A208 add eax, 0x80
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009A20D movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0009A213 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0009A217 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009A219 sub esp, 0x10
    c.ecx = c.esp;  // 0009A21C mov ecx, esp
    W32(c.ecx, c.edx);  // 0009A21E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009A220 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009A223 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009A226 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009A229 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009A22C mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009A22F mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x2Cu;  // 0009A232 lea ecx, [esp+0x2C]
    CallAt(c, 0x00099100, 0x0009A23B);  // 0009A236 call 0x00099100
loc_0009A23B:
    c.ecx = R32(0x8BB760u);  // 0009A23B mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009A241 mov edx, [ecx]
    Push(c, 0x10u);  // 0009A243 push 0x10
    Push(c, 0x50u);  // 0009A245 push 0x50
    CallAt(c, R32(c.edx + 0x4u), 0x0009A24A);  // 0009A247 call [edx+0x04]
    if (c.eax != c.esi) {  // 0009A24C jz 0x0009A261
        c.ecx = c.esp + 0x1Cu;  // 0009A24E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0009A252 push ecx
        c.ecx = c.eax;  // 0009A253 mov ecx, eax
        CallAt(c, 0x0009ED10, 0x0009A25A);  // 0009A255 call 0x0009ED10
        c.edi = Pop(c);  // 0009A25A pop edi
        c.esi = Pop(c);  // 0009A25B pop esi
        c.ebx = Pop(c);  // 0009A25C pop ebx
        c.esp = c.esp + 0x48u;  // 0009A25D add esp, 0x48
        return Ret(c);  // 0009A260 ret
    }
    c.edi = Pop(c);  // 0009A261 pop edi
    c.esi = Pop(c);  // 0009A262 pop esi
    c.eax = 0u;  // 0009A263 xor eax, eax
    c.ebx = Pop(c);  // 0009A265 pop ebx
    c.esp = c.esp + 0x48u;  // 0009A266 add esp, 0x48
    return Ret(c);  // 0009A269 ret
}

// FxRange_New (0009A2A0)
// a range (table `table`, low +4, high +8) made from 12 bytes of the allocator (0x8bb760, its table +4), its two
// ends put in order; 0 when out of memory. xmm0 and xmm1 the two ends as given
void FxRange_New(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(0x8BB760u);  // 0009A2A0 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009A2A6 mov eax, [ecx]
    Push(c, 0x4u);  // 0009A2A8 push 0x04
    Push(c, 0xCu);  // 0009A2AA push 0x0C
    CallAt(c, R32(c.eax + 0x4u), 0x0009A2AF);  // 0009A2AC call [eax+0x04]
    if (c.eax != 0) {  // 0009A2B1 jz 0x0009A2DF
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009A2B3 movss xmm0, dword ptr [esp+0x04]
        LoadSS(c, 1, R32(c.esp + 0x8u));  // 0009A2B9 movss xmm1, dword ptr [esp+0x08]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax, 0x7C5AC0u);  // 0009A2C2 mov dword ptr [eax], 0x7C5AC0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0009A2C8 movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0009A2CD movss [eax+0x08], xmm1
        if (!(fa > fb)) goto loc_0009A2E1;  // 0009A2D2 jbe 0x0009A2E1
        W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0009A2D4 movss [eax+0x04], xmm1
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009A2D9 movss [eax+0x08], xmm0
        return Ret(c);  // 0009A2DE ret
    }
    c.eax = 0u;  // 0009A2DF xor eax, eax
loc_0009A2E1:
    return Ret(c);  // 0009A2E1 ret
}

// FxVectorRange_New (0009A2F0)
// a vector range (table `table`, lows +4, highs +0x10) made from 0x1c bytes of the allocator (its table +4) from
// two vectors (copied to locals first), each pair of values put in order; 0 when out of memory. xmm0 and xmm1 the
// last pair as given
void FxVectorRange_New(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 0009A2F0 sub esp, 0x18
    c.eax = R32(c.esp + 0x1Cu);  // 0009A2F3 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax));  // 0009A2F7 movss xmm0, dword ptr [eax]
    c.ecx = R32(0x8BB760u);  // 0009A2FB mov ecx, [0x008BB760]
    W32(c.esp, c.xmm[0].u[0]);  // 0009A301 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0009A306 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0009A30B movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009A311 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0009A316 mov eax, [esp+0x20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0009A31A movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0009A320 movss xmm0, dword ptr [eax]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0009A324 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0009A32A movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0009A32F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009A335 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.ecx);  // 0009A33A mov eax, [ecx]
    Push(c, 0x4u);  // 0009A33C push 0x04
    Push(c, 0x1Cu);  // 0009A33E push 0x1C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009A340 movss [esp+0x1C], xmm0
    CallAt(c, R32(c.eax + 0x4u), 0x0009A349);  // 0009A346 call [eax+0x04]
    if (c.eax != 0) {  // 0009A34B jz 0x0009A3C5
        LoadSS(c, 0, R32(c.esp));  // 0009A34D movss xmm0, dword ptr [esp]
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 0009A352 movss xmm1, dword ptr [esp+0x0C]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax, 0x7C5AD8u);  // 0009A35B mov dword ptr [eax], 0x7C5AD8
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0009A361 movss [eax+0x04], xmm0
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0009A366 movss [eax+0x10], xmm1
        if (fa > fb) {  // 0009A36B jbe 0x0009A377
            W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0009A36D movss [eax+0x04], xmm1
            W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0009A372 movss [eax+0x10], xmm0
        }
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009A377 movss xmm0, dword ptr [esp+0x04]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 0009A37D movss xmm1, dword ptr [esp+0x10]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009A386 movss [eax+0x08], xmm0
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0009A38B movss [eax+0x14], xmm1
        if (fa > fb) {  // 0009A390 jbe 0x0009A39C
            W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0009A392 movss [eax+0x08], xmm1
            W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0009A397 movss [eax+0x14], xmm0
        }
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 0009A39C movss xmm0, dword ptr [esp+0x08]
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 0009A3A2 movss xmm1, dword ptr [esp+0x14]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0009A3AB movss [eax+0x0C], xmm0
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0009A3B0 movss [eax+0x18], xmm1
        if (!(fa > fb)) goto loc_0009A3C7;  // 0009A3B5 jbe 0x0009A3C7
        W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 0009A3B7 movss [eax+0x0C], xmm1
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0009A3BC movss [eax+0x18], xmm0
        c.esp = c.esp + 0x18u;  // 0009A3C1 add esp, 0x18
        return Ret(c);  // 0009A3C4 ret
    }
    c.eax = 0u;  // 0009A3C5 xor eax, eax
loc_0009A3C7:
    c.esp = c.esp + 0x18u;  // 0009A3C7 add esp, 0x18
    return Ret(c);  // 0009A3CA ret
}

// FxConst_New (0009A3D0)
// a constant (table 0x7c5af0, its value +4) made from 8 bytes of the allocator (0x8bb760, its table +4); 0 when
// out of memory. xmm0 the value when made
void FxConst_New(X86Context& c) {
    c.ecx = R32(0x8BB760u);  // 0009A3D0 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009A3D6 mov eax, [ecx]
    Push(c, 0x4u);  // 0009A3D8 push 0x04
    Push(c, 0x8u);  // 0009A3DA push 0x08
    CallAt(c, R32(c.eax + 0x4u), 0x0009A3DF);  // 0009A3DC call [eax+0x04]
    if (c.eax != 0) {  // 0009A3E1 jz 0x0009A3F5
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009A3E3 movss xmm0, dword ptr [esp+0x04]
        W32(c.eax, 0x7C5AF0u);  // 0009A3E9 mov dword ptr [eax], 0x7C5AF0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0009A3EF movss [eax+0x04], xmm0
        return Ret(c);  // 0009A3F4 ret
    }
    c.eax = 0u;  // 0009A3F5 xor eax, eax
    return Ret(c);  // 0009A3F7 ret
}

// FxConstVector_New (0009A400)
// a constant vector (table 0x7c5b08, its three values +4) made from 16 bytes of the allocator (0x8bb760, its table
// +4), the values copied through locals first; 0 when out of memory. xmm0 the third value when made
void FxConstVector_New(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0009A400 sub esp, 0x0C
    c.eax = R32(c.esp + 0x10u);  // 0009A403 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.eax));  // 0009A407 movss xmm0, dword ptr [eax]
    c.ecx = R32(0x8BB760u);  // 0009A40B mov ecx, [0x008BB760]
    W32(c.esp, c.xmm[0].u[0]);  // 0009A411 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0009A416 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0009A41B movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009A421 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.ecx);  // 0009A426 mov eax, [ecx]
    Push(c, 0x4u);  // 0009A428 push 0x04
    Push(c, 0x10u);  // 0009A42A push 0x10
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0009A42C movss [esp+0x10], xmm0
    CallAt(c, R32(c.eax + 0x4u), 0x0009A435);  // 0009A432 call [eax+0x04]
    if (c.eax != 0) {  // 0009A437 jz 0x0009A463
        LoadSS(c, 0, R32(c.esp));  // 0009A439 movss xmm0, dword ptr [esp]
        W32(c.eax, 0x7C5B08u);  // 0009A43E mov dword ptr [eax], 0x7C5B08
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0009A444 movss [eax+0x04], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009A449 movss xmm0, dword ptr [esp+0x04]
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009A44F movss [eax+0x08], xmm0
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 0009A454 movss xmm0, dword ptr [esp+0x08]
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0009A45A movss [eax+0x0C], xmm0
        c.esp = c.esp + 0xCu;  // 0009A45F add esp, 0x0C
        return Ret(c);  // 0009A462 ret
    }
    c.eax = 0u;  // 0009A463 xor eax, eax
    c.esp = c.esp + 0xCu;  // 0009A465 add esp, 0x0C
    return Ret(c);  // 0009A468 ret
}

// FxRange_New_0009A470 (0009A470)
// a range (table `table`, low +4, high +8) made from 12 bytes of the allocator (0x8bb760, its table +4), its two
// ends put in order; 0 when out of memory. xmm0 and xmm1 the two ends as given
void FxRange_New_0009A470(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(0x8BB760u);  // 0009A470 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009A476 mov eax, [ecx]
    Push(c, 0x4u);  // 0009A478 push 0x04
    Push(c, 0xCu);  // 0009A47A push 0x0C
    CallAt(c, R32(c.eax + 0x4u), 0x0009A47F);  // 0009A47C call [eax+0x04]
    if (c.eax != 0) {  // 0009A481 jz 0x0009A4AF
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009A483 movss xmm0, dword ptr [esp+0x04]
        LoadSS(c, 1, R32(c.esp + 0x8u));  // 0009A489 movss xmm1, dword ptr [esp+0x08]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax, 0x7C5B20u);  // 0009A492 mov dword ptr [eax], 0x7C5B20
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0009A498 movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0009A49D movss [eax+0x08], xmm1
        if (!(fa > fb)) goto loc_0009A4B1;  // 0009A4A2 jbe 0x0009A4B1
        W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0009A4A4 movss [eax+0x04], xmm1
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009A4A9 movss [eax+0x08], xmm0
        return Ret(c);  // 0009A4AE ret
    }
    c.eax = 0u;  // 0009A4AF xor eax, eax
loc_0009A4B1:
    return Ret(c);  // 0009A4B1 ret
}

// FxVectorRange_New_0009A4C0 (0009A4C0)
// a vector range (table `table`, lows +4, highs +0x10) made from 0x1c bytes of the allocator (its table +4) from
// two vectors (copied to locals first), each pair of values put in order; 0 when out of memory. xmm0 and xmm1 the
// last pair as given
void FxVectorRange_New_0009A4C0(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 0009A4C0 sub esp, 0x18
    c.eax = R32(c.esp + 0x1Cu);  // 0009A4C3 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax));  // 0009A4C7 movss xmm0, dword ptr [eax]
    c.ecx = R32(0x8BB760u);  // 0009A4CB mov ecx, [0x008BB760]
    W32(c.esp, c.xmm[0].u[0]);  // 0009A4D1 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0009A4D6 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0009A4DB movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009A4E1 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0009A4E6 mov eax, [esp+0x20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0009A4EA movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0009A4F0 movss xmm0, dword ptr [eax]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0009A4F4 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0009A4FA movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0009A4FF movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009A505 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.ecx);  // 0009A50A mov eax, [ecx]
    Push(c, 0x4u);  // 0009A50C push 0x04
    Push(c, 0x1Cu);  // 0009A50E push 0x1C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009A510 movss [esp+0x1C], xmm0
    CallAt(c, R32(c.eax + 0x4u), 0x0009A519);  // 0009A516 call [eax+0x04]
    if (c.eax != 0) {  // 0009A51B jz 0x0009A595
        LoadSS(c, 0, R32(c.esp));  // 0009A51D movss xmm0, dword ptr [esp]
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 0009A522 movss xmm1, dword ptr [esp+0x0C]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax, 0x7C5B38u);  // 0009A52B mov dword ptr [eax], 0x7C5B38
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0009A531 movss [eax+0x04], xmm0
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0009A536 movss [eax+0x10], xmm1
        if (fa > fb) {  // 0009A53B jbe 0x0009A547
            W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0009A53D movss [eax+0x04], xmm1
            W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0009A542 movss [eax+0x10], xmm0
        }
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009A547 movss xmm0, dword ptr [esp+0x04]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 0009A54D movss xmm1, dword ptr [esp+0x10]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009A556 movss [eax+0x08], xmm0
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0009A55B movss [eax+0x14], xmm1
        if (fa > fb) {  // 0009A560 jbe 0x0009A56C
            W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0009A562 movss [eax+0x08], xmm1
            W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0009A567 movss [eax+0x14], xmm0
        }
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 0009A56C movss xmm0, dword ptr [esp+0x08]
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 0009A572 movss xmm1, dword ptr [esp+0x14]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0009A57B movss [eax+0x0C], xmm0
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0009A580 movss [eax+0x18], xmm1
        if (!(fa > fb)) goto loc_0009A597;  // 0009A585 jbe 0x0009A597
        W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 0009A587 movss [eax+0x0C], xmm1
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0009A58C movss [eax+0x18], xmm0
        c.esp = c.esp + 0x18u;  // 0009A591 add esp, 0x18
        return Ret(c);  // 0009A594 ret
    }
    c.eax = 0u;  // 0009A595 xor eax, eax
loc_0009A597:
    c.esp = c.esp + 0x18u;  // 0009A597 add esp, 0x18
    return Ret(c);  // 0009A59A ret
}

// FxRenderer_NewOpd5 (0009A850)
// FxRenderer_NewOpd5
void FxRenderer_NewOpd5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0009A850 sub esp, 0x40
    c.ecx = R32(c.esp + 0x44u);  // 0009A853 mov ecx, [esp+0x44]
    c.eax = R32(c.ecx);  // 0009A857 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 0009A859 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0009A85C movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 0009A864 push esi
    W32(c.esp + 0x14u, 0x0u);  // 0009A865 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x18u, 0x0u);  // 0009A86D mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009A875 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009A87B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0009A881 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0009A887 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0009A88D movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009A893 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0009A899 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, 0x0u);  // 0009A89F mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009A8A7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A8AD movss [esp+0x40], xmm0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009A8B3 movsx ecx, word ptr [ecx+0x06]
    Push(c, c.edi);  // 0009A8B7 push edi
    c.esi = c.eax;  // 0009A8B8 mov esi, eax
    c.edx = R32(c.esi);  // 0009A8BA mov edx, [esi]
    W32(c.esp + 0x8u, c.edx);  // 0009A8BC mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 0009A8C0 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 0009A8C3 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0009A8C6 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0009A8C9 mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.esi);  // 0009A8CD mov [esp+0x14], esi
    c.edx = c.eax + 0x10u;  // 0009A8D1 lea edx, [eax+0x10]
    c.esi = c.edx;  // 0009A8D4 mov esi, edx
    c.edx = R32(c.esi);  // 0009A8D6 mov edx, [esi]
    W32(c.esp + 0x10u, c.edi);  // 0009A8D8 mov [esp+0x10], edi
    W32(c.esp + 0x8u, c.edx);  // 0009A8DC mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 0009A8E0 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 0009A8E3 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0009A8E6 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009A8E9 mov [esp+0x1C], edx
    W32(c.esp + 0x10u, c.edi);  // 0009A8ED mov [esp+0x10], edi
    c.edx = c.eax + 0x20u;  // 0009A8F1 lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009A8F4 mov edi, edx
    c.edx = R32(c.edi);  // 0009A8F6 mov edx, [edi]
    W32(c.esp + 0x8u, c.edx);  // 0009A8F8 mov [esp+0x08], edx
    c.edx = R32(c.edi + 0x4u);  // 0009A8FC mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0009A8FF mov [esp+0x14], esi
    c.esi = R32(c.edi + 0x8u);  // 0009A903 mov esi, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009A906 mov edi, [edi+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0009A909 add ecx, 0xFFFFFFFC
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x20u, c.edx);  // 0009A90F mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.esi);  // 0009A913 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.edi);  // 0009A917 mov [esp+0x28], edi
    if (ua > ub) goto loc_0009AABA;  // 0009A91B jnbe 0x0009AABA
    switch (R32(c.ecx * 4 + 0x9AAE8u)) {  // 0009A921 jmp [ecx*4+0x9AAE8]
    case 0x9A928u: goto loc_0009A928;
    case 0x9A94Du: goto loc_0009A94D;
    case 0x9A9A6u: goto loc_0009A9A6;
    case 0x9AA1Fu: goto loc_0009AA1F;
    default: return Jump(c, R32(c.ecx * 4 + 0x9AAE8u));
    }
loc_0009A928:
    c.eax = c.eax + 0x30u;  // 0009A928 add eax, 0x30
    c.ecx = c.eax;  // 0009A92B mov ecx, eax
    c.edx = R32(c.ecx);  // 0009A92D mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009A92F mov eax, [ecx+0x04]
    W32(c.esp + 0x8u, c.edx);  // 0009A932 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A936 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A939 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0009A93C mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.ecx);  // 0009A940 mov [esp+0x14], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0009A944 mov [esp+0x3C], eax
    goto loc_0009AABA;  // 0009A948 jmp 0x0009AABA
loc_0009A94D:
    c.edx = c.eax + 0x30u;  // 0009A94D lea edx, [eax+0x30]
    c.ecx = R32(c.edx);  // 0009A950 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009A952 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A956 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009A959 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009A95D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A960 mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A963 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A969 movss [esp+0x40], xmm0
    c.eax = c.eax + 0x40u;  // 0009A96F add eax, 0x40
    W32(c.esp + 0x10u, c.ecx);  // 0009A972 mov [esp+0x10], ecx
    c.ecx = R32(c.eax);  // 0009A976 mov ecx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0009A978 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x4u);  // 0009A97C mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 0009A97F mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009A983 mov ecx, [eax+0x08]
    W32(c.esp + 0xCu, c.edx);  // 0009A986 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0xCu);  // 0009A98A mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A98D movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009A993 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009A997 mov [esp+0x14], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A99B movss [esp+0x44], xmm0
    goto loc_0009AABA;  // 0009A9A1 jmp 0x0009AABA
loc_0009A9A6:
    c.ecx = c.eax + 0x30u;  // 0009A9A6 lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 0009A9A9 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009A9AB mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009A9AD mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A9B1 mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0009A9B4 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A9B7 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009A9BA mov [esp+0x3C], ecx
    c.ecx = c.eax + 0x40u;  // 0009A9BE lea ecx, [eax+0x40]
    W32(c.esp + 0x14u, c.edx);  // 0009A9C1 mov [esp+0x14], edx
    c.edx = R32(c.ecx);  // 0009A9C5 mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0009A9C7 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009A9CB mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009A9CE mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A9D2 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A9D5 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A9D8 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A9DE movss [esp+0x40], xmm0
    c.eax = c.eax + 0x50u;  // 0009A9E4 add eax, 0x50
    W32(c.esp + 0x10u, c.esi);  // 0009A9E7 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 0009A9EB mov [esp+0x10], edx
    c.edx = R32(c.eax);  // 0009A9EF mov edx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0009A9F1 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009A9F5 mov ecx, [eax+0x04]
    W32(c.esp + 0x8u, c.edx);  // 0009A9F8 mov [esp+0x08], edx
    c.edx = R32(c.eax + 0x8u);  // 0009A9FC mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009A9FF mov eax, [eax+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0009AA02 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AA06 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0009AA0C mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 0009AA10 mov [esp+0x14], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AA14 movss [esp+0x44], xmm0
    goto loc_0009AABA;  // 0009AA1A jmp 0x0009AABA
loc_0009AA1F:
    c.ecx = c.eax + 0x30u;  // 0009AA1F lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 0009AA22 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009AA24 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009AA26 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AA2A mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0009AA2D mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AA30 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009AA33 mov [esp+0x3C], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009AA37 mov [esp+0x14], edx
    c.ecx = c.eax + 0x40u;  // 0009AA3B lea ecx, [eax+0x40]
    c.edx = R32(c.ecx);  // 0009AA3E mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0009AA40 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009AA44 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009AA47 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009AA4B mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009AA4E mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AA51 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 0009AA57 mov [esp+0x14], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009AA5B movss [esp+0x40], xmm0
    W32(c.esp + 0x10u, c.esi);  // 0009AA61 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 0009AA65 mov [esp+0x10], edx
    c.edx = c.eax + 0x50u;  // 0009AA69 lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009AA6C mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009AA6E mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AA72 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009AA75 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009AA79 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AA7C mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AA7F movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009AA85 mov [esp+0x10], ecx
    c.eax = c.eax + 0x60u;  // 0009AA89 add eax, 0x60
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AA8C movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edx);  // 0009AA92 mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009AA96 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009AA98 sub esp, 0x10
    c.ecx = c.esp;  // 0009AA9B mov ecx, esp
    W32(c.ecx, c.edx);  // 0009AA9D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009AA9F mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009AAA2 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009AAA5 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009AAA8 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009AAAB mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009AAAE mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x28u;  // 0009AAB1 lea ecx, [esp+0x28]
    CallAt(c, 0x00099100, 0x0009AABA);  // 0009AAB5 call 0x00099100
loc_0009AABA:
    c.ecx = R32(0x8BB760u);  // 0009AABA mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009AAC0 mov edx, [ecx]
    Push(c, 0x10u);  // 0009AAC2 push 0x10
    Push(c, 0x40u);  // 0009AAC4 push 0x40
    CallAt(c, R32(c.edx + 0x4u), 0x0009AAC9);  // 0009AAC6 call [edx+0x04]
    if (c.eax != 0) {  // 0009AACB jz 0x0009AADF
        c.ecx = c.esp + 0x18u;  // 0009AACD lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0009AAD1 push ecx
        c.ecx = c.eax;  // 0009AAD2 mov ecx, eax
        CallAt(c, 0x0009E940, 0x0009AAD9);  // 0009AAD4 call 0x0009E940
        c.edi = Pop(c);  // 0009AAD9 pop edi
        c.esi = Pop(c);  // 0009AADA pop esi
        c.esp = c.esp + 0x40u;  // 0009AADB add esp, 0x40
        return Ret(c);  // 0009AADE ret
    }
    c.edi = Pop(c);  // 0009AADF pop edi
    c.eax = 0u;  // 0009AAE0 xor eax, eax
    c.esi = Pop(c);  // 0009AAE2 pop esi
    c.esp = c.esp + 0x40u;  // 0009AAE3 add esp, 0x40
    return Ret(c);  // 0009AAE6 ret
}

// FxRenderer_NewOpdd (0009AB00)
// FxRenderer_NewOpdd
void FxRenderer_NewOpdd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0009AB00 sub esp, 0x40
    c.ecx = R32(c.esp + 0x44u);  // 0009AB03 mov ecx, [esp+0x44]
    c.eax = R32(c.ecx);  // 0009AB07 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 0009AB09 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0009AB0C movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 0009AB14 push esi
    W32(c.esp + 0x14u, 0x0u);  // 0009AB15 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x18u, 0x0u);  // 0009AB1D mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009AB25 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009AB2B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0009AB31 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0009AB37 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0009AB3D movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009AB43 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0009AB49 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, 0x0u);  // 0009AB4F mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009AB57 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009AB5D movss [esp+0x40], xmm0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009AB63 movsx ecx, word ptr [ecx+0x06]
    Push(c, c.edi);  // 0009AB67 push edi
    c.esi = c.eax;  // 0009AB68 mov esi, eax
    c.edx = R32(c.esi);  // 0009AB6A mov edx, [esi]
    W32(c.esp + 0x8u, c.edx);  // 0009AB6C mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 0009AB70 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 0009AB73 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0009AB76 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0009AB79 mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.esi);  // 0009AB7D mov [esp+0x14], esi
    c.edx = c.eax + 0x10u;  // 0009AB81 lea edx, [eax+0x10]
    c.esi = c.edx;  // 0009AB84 mov esi, edx
    c.edx = R32(c.esi);  // 0009AB86 mov edx, [esi]
    W32(c.esp + 0x10u, c.edi);  // 0009AB88 mov [esp+0x10], edi
    W32(c.esp + 0x8u, c.edx);  // 0009AB8C mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 0009AB90 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 0009AB93 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0009AB96 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009AB99 mov [esp+0x1C], edx
    W32(c.esp + 0x10u, c.edi);  // 0009AB9D mov [esp+0x10], edi
    c.edx = c.eax + 0x20u;  // 0009ABA1 lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009ABA4 mov edi, edx
    c.edx = R32(c.edi);  // 0009ABA6 mov edx, [edi]
    W32(c.esp + 0x8u, c.edx);  // 0009ABA8 mov [esp+0x08], edx
    c.edx = R32(c.edi + 0x4u);  // 0009ABAC mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0009ABAF mov [esp+0x14], esi
    c.esi = R32(c.edi + 0x8u);  // 0009ABB3 mov esi, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009ABB6 mov edi, [edi+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0009ABB9 add ecx, 0xFFFFFFFC
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x20u, c.edx);  // 0009ABBF mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.esi);  // 0009ABC3 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.edi);  // 0009ABC7 mov [esp+0x28], edi
    if (ua > ub) goto loc_0009AD6A;  // 0009ABCB jnbe 0x0009AD6A
    switch (R32(c.ecx * 4 + 0x9AD98u)) {  // 0009ABD1 jmp [ecx*4+0x9AD98]
    case 0x9ABD8u: goto loc_0009ABD8;
    case 0x9ABFDu: goto loc_0009ABFD;
    case 0x9AC56u: goto loc_0009AC56;
    case 0x9ACCFu: goto loc_0009ACCF;
    default: return Jump(c, R32(c.ecx * 4 + 0x9AD98u));
    }
loc_0009ABD8:
    c.eax = c.eax + 0x30u;  // 0009ABD8 add eax, 0x30
    c.ecx = c.eax;  // 0009ABDB mov ecx, eax
    c.edx = R32(c.ecx);  // 0009ABDD mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009ABDF mov eax, [ecx+0x04]
    W32(c.esp + 0x8u, c.edx);  // 0009ABE2 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009ABE6 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009ABE9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0009ABEC mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.ecx);  // 0009ABF0 mov [esp+0x14], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0009ABF4 mov [esp+0x3C], eax
    goto loc_0009AD6A;  // 0009ABF8 jmp 0x0009AD6A
loc_0009ABFD:
    c.edx = c.eax + 0x30u;  // 0009ABFD lea edx, [eax+0x30]
    c.ecx = R32(c.edx);  // 0009AC00 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009AC02 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AC06 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009AC09 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009AC0D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AC10 mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AC13 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009AC19 movss [esp+0x40], xmm0
    c.eax = c.eax + 0x40u;  // 0009AC1F add eax, 0x40
    W32(c.esp + 0x10u, c.ecx);  // 0009AC22 mov [esp+0x10], ecx
    c.ecx = R32(c.eax);  // 0009AC26 mov ecx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0009AC28 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x4u);  // 0009AC2C mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 0009AC2F mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009AC33 mov ecx, [eax+0x08]
    W32(c.esp + 0xCu, c.edx);  // 0009AC36 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0xCu);  // 0009AC3A mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AC3D movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009AC43 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009AC47 mov [esp+0x14], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AC4B movss [esp+0x44], xmm0
    goto loc_0009AD6A;  // 0009AC51 jmp 0x0009AD6A
loc_0009AC56:
    c.ecx = c.eax + 0x30u;  // 0009AC56 lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 0009AC59 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009AC5B mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009AC5D mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AC61 mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0009AC64 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AC67 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009AC6A mov [esp+0x3C], ecx
    c.ecx = c.eax + 0x40u;  // 0009AC6E lea ecx, [eax+0x40]
    W32(c.esp + 0x14u, c.edx);  // 0009AC71 mov [esp+0x14], edx
    c.edx = R32(c.ecx);  // 0009AC75 mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0009AC77 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009AC7B mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009AC7E mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009AC82 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009AC85 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AC88 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009AC8E movss [esp+0x40], xmm0
    c.eax = c.eax + 0x50u;  // 0009AC94 add eax, 0x50
    W32(c.esp + 0x10u, c.esi);  // 0009AC97 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 0009AC9B mov [esp+0x10], edx
    c.edx = R32(c.eax);  // 0009AC9F mov edx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0009ACA1 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009ACA5 mov ecx, [eax+0x04]
    W32(c.esp + 0x8u, c.edx);  // 0009ACA8 mov [esp+0x08], edx
    c.edx = R32(c.eax + 0x8u);  // 0009ACAC mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009ACAF mov eax, [eax+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0009ACB2 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009ACB6 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0009ACBC mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 0009ACC0 mov [esp+0x14], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009ACC4 movss [esp+0x44], xmm0
    goto loc_0009AD6A;  // 0009ACCA jmp 0x0009AD6A
loc_0009ACCF:
    c.ecx = c.eax + 0x30u;  // 0009ACCF lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 0009ACD2 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009ACD4 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009ACD6 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009ACDA mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0009ACDD mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009ACE0 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009ACE3 mov [esp+0x3C], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009ACE7 mov [esp+0x14], edx
    c.ecx = c.eax + 0x40u;  // 0009ACEB lea ecx, [eax+0x40]
    c.edx = R32(c.ecx);  // 0009ACEE mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0009ACF0 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009ACF4 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009ACF7 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009ACFB mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009ACFE mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AD01 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 0009AD07 mov [esp+0x14], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009AD0B movss [esp+0x40], xmm0
    W32(c.esp + 0x10u, c.esi);  // 0009AD11 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 0009AD15 mov [esp+0x10], edx
    c.edx = c.eax + 0x50u;  // 0009AD19 lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009AD1C mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009AD1E mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AD22 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009AD25 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009AD29 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AD2C mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009AD2F movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009AD35 mov [esp+0x10], ecx
    c.eax = c.eax + 0x60u;  // 0009AD39 add eax, 0x60
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AD3C movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edx);  // 0009AD42 mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009AD46 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009AD48 sub esp, 0x10
    c.ecx = c.esp;  // 0009AD4B mov ecx, esp
    W32(c.ecx, c.edx);  // 0009AD4D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009AD4F mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009AD52 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009AD55 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009AD58 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009AD5B mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009AD5E mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x28u;  // 0009AD61 lea ecx, [esp+0x28]
    CallAt(c, 0x00099100, 0x0009AD6A);  // 0009AD65 call 0x00099100
loc_0009AD6A:
    c.ecx = R32(0x8BB760u);  // 0009AD6A mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009AD70 mov edx, [ecx]
    Push(c, 0x10u);  // 0009AD72 push 0x10
    Push(c, 0x40u);  // 0009AD74 push 0x40
    CallAt(c, R32(c.edx + 0x4u), 0x0009AD79);  // 0009AD76 call [edx+0x04]
    if (c.eax != 0) {  // 0009AD7B jz 0x0009AD8F
        c.ecx = c.esp + 0x18u;  // 0009AD7D lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0009AD81 push ecx
        c.ecx = c.eax;  // 0009AD82 mov ecx, eax
        CallAt(c, 0x0009E530, 0x0009AD89);  // 0009AD84 call 0x0009E530
        c.edi = Pop(c);  // 0009AD89 pop edi
        c.esi = Pop(c);  // 0009AD8A pop esi
        c.esp = c.esp + 0x40u;  // 0009AD8B add esp, 0x40
        return Ret(c);  // 0009AD8E ret
    }
    c.edi = Pop(c);  // 0009AD8F pop edi
    c.eax = 0u;  // 0009AD90 xor eax, eax
    c.esi = Pop(c);  // 0009AD92 pop esi
    c.esp = c.esp + 0x40u;  // 0009AD93 add esp, 0x40
    return Ret(c);  // 0009AD96 ret
}

// FxRenderer_NewOp15b (0009ADB0)
// FxRenderer_NewOp15b
void FxRenderer_NewOp15b(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x48u;  // 0009ADB0 sub esp, 0x48
    c.ecx = R32(c.esp + 0x4Cu);  // 0009ADB3 mov ecx, [esp+0x4C]
    c.eax = R32(c.ecx);  // 0009ADB7 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 0009ADB9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0009ADBC movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009ADC4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009ADCA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009ADD0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0009ADD6 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0009ADDC movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0009ADE2 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009ADE8 movss [esp+0x30], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0009ADEE movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009ADF4 movss [esp+0x3C], xmm0
    Push(c, c.ebx);  // 0009ADFA push ebx
    Push(c, c.esi);  // 0009ADFB push esi
    Push(c, c.edi);  // 0009ADFC push edi
    c.esi = 0u;  // 0009ADFD xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 0009ADFF mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 0009AE03 mov [esp+0x20], esi
    W32(c.esp + 0x4Cu, c.esi);  // 0009AE07 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0009AE0B mov [esp+0x50], esi
    W32(c.esp + 0x40u, c.esi);  // 0009AE0F mov [esp+0x40], esi
    c.edi = c.eax;  // 0009AE13 mov edi, eax
    c.edx = R32(c.edi);  // 0009AE15 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009AE17 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009AE1B mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009AE1E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009AE21 mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009AE24 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009AE28 mov [esp+0x18], edi
    c.edx = c.eax + 0x10u;  // 0009AE2C lea edx, [eax+0x10]
    c.edi = c.edx;  // 0009AE2F mov edi, edx
    c.edx = R32(c.edi);  // 0009AE31 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009AE33 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009AE37 mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0009AE3A mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009AE3E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009AE41 mov edi, [edi+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 0009AE44 mov [esp+0x20], edx
    W32(c.esp + 0x18u, c.edi);  // 0009AE48 mov [esp+0x18], edi
    c.edx = c.eax + 0x20u;  // 0009AE4C lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009AE4F mov edi, edx
    c.edx = R32(c.edi);  // 0009AE51 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009AE53 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009AE57 mov edx, [edi+0x04]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009AE5A movsx ecx, word ptr [ecx+0x06]
    W32(c.esp + 0x14u, c.ebx);  // 0009AE5E mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009AE62 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009AE65 mov edi, [edi+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0009AE68 mov [esp+0x4C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009AE6C mov [esp+0x18], edi
    c.edx = c.eax + 0x30u;  // 0009AE70 lea edx, [eax+0x30]
    c.edi = c.edx;  // 0009AE73 mov edi, edx
    c.edx = R32(c.edi);  // 0009AE75 mov edx, [edi]
    W32(c.esp + 0x14u, c.ebx);  // 0009AE77 mov [esp+0x14], ebx
    W32(c.esp + 0xCu, c.edx);  // 0009AE7B mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009AE7F mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009AE82 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009AE85 mov edi, [edi+0x0C]
    W32(c.esp + 0x50u, c.edx);  // 0009AE88 mov [esp+0x50], edx
    W32(c.esp + 0x14u, c.ebx);  // 0009AE8C mov [esp+0x14], ebx
    c.edx = c.eax + 0x40u;  // 0009AE90 lea edx, [eax+0x40]
    c.ebx = c.edx;  // 0009AE93 mov ebx, edx
    c.edx = R32(c.ebx);  // 0009AE95 mov edx, [ebx]
    W32(c.esp + 0xCu, c.edx);  // 0009AE97 mov [esp+0x0C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0009AE9B mov edx, [ebx+0x04]
    W32(c.esp + 0x18u, c.edi);  // 0009AE9E mov [esp+0x18], edi
    c.edi = R32(c.ebx + 0x8u);  // 0009AEA2 mov edi, [ebx+0x08]
    c.ebx = R32(c.ebx + 0xCu);  // 0009AEA5 mov ebx, [ebx+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFAu;  // 0009AEA8 add ecx, 0xFFFFFFFA
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x24u, c.edx);  // 0009AEAE mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edi);  // 0009AEB2 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebx);  // 0009AEB6 mov [esp+0x2C], ebx
    if (ua > ub) goto loc_0009B05B;  // 0009AEBA jnbe 0x0009B05B
    switch (R32(c.ecx * 4 + 0x9B08Cu)) {  // 0009AEC0 jmp [ecx*4+0x9B08C]
    case 0x9AEC7u: goto loc_0009AEC7;
    case 0x9AEECu: goto loc_0009AEEC;
    case 0x9AF45u: goto loc_0009AF45;
    case 0x9AFBEu: goto loc_0009AFBE;
    default: return Jump(c, R32(c.ecx * 4 + 0x9B08Cu));
    }
loc_0009AEC7:
    c.eax = c.eax + 0x50u;  // 0009AEC7 add eax, 0x50
    c.ecx = c.eax;  // 0009AECA mov ecx, eax
    c.edx = R32(c.ecx);  // 0009AECC mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009AECE mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009AED1 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009AED5 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009AED8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 0009AEDB mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.ecx);  // 0009AEDF mov [esp+0x18], ecx
    W32(c.esp + 0x40u, c.eax);  // 0009AEE3 mov [esp+0x40], eax
    goto loc_0009B05B;  // 0009AEE7 jmp 0x0009B05B
loc_0009AEEC:
    c.edx = c.eax + 0x50u;  // 0009AEEC lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009AEEF mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009AEF1 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AEF5 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009AEF8 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009AEFC mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AEFF mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009AF02 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AF08 movss [esp+0x44], xmm0
    c.eax = c.eax + 0x60u;  // 0009AF0E add eax, 0x60
    W32(c.esp + 0x14u, c.ecx);  // 0009AF11 mov [esp+0x14], ecx
    c.ecx = R32(c.eax);  // 0009AF15 mov ecx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0009AF17 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 0009AF1B mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009AF1E mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009AF22 mov ecx, [eax+0x08]
    W32(c.esp + 0x10u, c.edx);  // 0009AF25 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0xCu);  // 0009AF29 mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009AF2C movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009AF32 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009AF36 mov [esp+0x18], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009AF3A movss [esp+0x48], xmm0
    goto loc_0009B05B;  // 0009AF40 jmp 0x0009B05B
loc_0009AF45:
    c.ecx = c.eax + 0x50u;  // 0009AF45 lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009AF48 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009AF4A mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009AF4C mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AF50 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009AF53 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AF56 mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009AF59 mov [esp+0x40], ecx
    c.ecx = c.eax + 0x60u;  // 0009AF5D lea ecx, [eax+0x60]
    W32(c.esp + 0x18u, c.edx);  // 0009AF60 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0009AF64 mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009AF66 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009AF6A mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009AF6D mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009AF71 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009AF74 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009AF77 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AF7D movss [esp+0x44], xmm0
    c.eax = c.eax + 0x70u;  // 0009AF83 add eax, 0x70
    W32(c.esp + 0x14u, c.edi);  // 0009AF86 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009AF8A mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009AF8E mov edx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0009AF90 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009AF94 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009AF97 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 0009AF9B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009AF9E mov eax, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009AFA1 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009AFA5 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0009AFAB mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 0009AFAF mov [esp+0x18], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009AFB3 movss [esp+0x48], xmm0
    goto loc_0009B05B;  // 0009AFB9 jmp 0x0009B05B
loc_0009AFBE:
    c.ecx = c.eax + 0x50u;  // 0009AFBE lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009AFC1 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009AFC3 mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009AFC5 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009AFC9 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009AFCC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009AFCF mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009AFD2 mov [esp+0x40], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009AFD6 mov [esp+0x18], edx
    c.ecx = c.eax + 0x60u;  // 0009AFDA lea ecx, [eax+0x60]
    c.edx = R32(c.ecx);  // 0009AFDD mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009AFDF mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009AFE3 mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009AFE6 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009AFEA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009AFED mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009AFF0 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0009AFF6 mov [esp+0x18], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009AFFA movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edi);  // 0009B000 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009B004 mov [esp+0x14], edx
    c.edx = c.eax + 0x70u;  // 0009B008 lea edx, [eax+0x70]
    c.ecx = R32(c.edx);  // 0009B00B mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B00D mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B011 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009B014 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009B018 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B01B mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B01E movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009B024 mov [esp+0x14], ecx
    c.eax = c.eax + 0x80u;  // 0009B028 add eax, 0x80
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B02D movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0009B033 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0009B037 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009B039 sub esp, 0x10
    c.ecx = c.esp;  // 0009B03C mov ecx, esp
    W32(c.ecx, c.edx);  // 0009B03E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009B040 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009B043 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009B046 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009B049 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009B04C mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009B04F mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x2Cu;  // 0009B052 lea ecx, [esp+0x2C]
    CallAt(c, 0x00099100, 0x0009B05B);  // 0009B056 call 0x00099100
loc_0009B05B:
    c.ecx = R32(0x8BB760u);  // 0009B05B mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009B061 mov edx, [ecx]
    Push(c, 0x10u);  // 0009B063 push 0x10
    Push(c, 0x50u);  // 0009B065 push 0x50
    CallAt(c, R32(c.edx + 0x4u), 0x0009B06A);  // 0009B067 call [edx+0x04]
    if (c.eax != c.esi) {  // 0009B06C jz 0x0009B081
        c.ecx = c.esp + 0x1Cu;  // 0009B06E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0009B072 push ecx
        c.ecx = c.eax;  // 0009B073 mov ecx, eax
        CallAt(c, 0x0009EA80, 0x0009B07A);  // 0009B075 call 0x0009EA80
        c.edi = Pop(c);  // 0009B07A pop edi
        c.esi = Pop(c);  // 0009B07B pop esi
        c.ebx = Pop(c);  // 0009B07C pop ebx
        c.esp = c.esp + 0x48u;  // 0009B07D add esp, 0x48
        return Ret(c);  // 0009B080 ret
    }
    c.edi = Pop(c);  // 0009B081 pop edi
    c.esi = Pop(c);  // 0009B082 pop esi
    c.eax = 0u;  // 0009B083 xor eax, eax
    c.ebx = Pop(c);  // 0009B085 pop ebx
    c.esp = c.esp + 0x48u;  // 0009B086 add esp, 0x48
    return Ret(c);  // 0009B089 ret
}

// FxRenderer_NewOp9d5 (0009B0A0)
// FxRenderer_NewOp9d5
void FxRenderer_NewOp9d5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x48u;  // 0009B0A0 sub esp, 0x48
    c.ecx = R32(c.esp + 0x4Cu);  // 0009B0A3 mov ecx, [esp+0x4C]
    c.eax = R32(c.ecx);  // 0009B0A7 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 0009B0A9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0009B0AC movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009B0B4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009B0BA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009B0C0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0009B0C6 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0009B0CC movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0009B0D2 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009B0D8 movss [esp+0x30], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0009B0DE movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009B0E4 movss [esp+0x3C], xmm0
    Push(c, c.ebx);  // 0009B0EA push ebx
    Push(c, c.esi);  // 0009B0EB push esi
    Push(c, c.edi);  // 0009B0EC push edi
    c.esi = 0u;  // 0009B0ED xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 0009B0EF mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 0009B0F3 mov [esp+0x20], esi
    W32(c.esp + 0x4Cu, c.esi);  // 0009B0F7 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0009B0FB mov [esp+0x50], esi
    W32(c.esp + 0x40u, c.esi);  // 0009B0FF mov [esp+0x40], esi
    c.edi = c.eax;  // 0009B103 mov edi, eax
    c.edx = R32(c.edi);  // 0009B105 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009B107 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B10B mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009B10E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B111 mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009B114 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009B118 mov [esp+0x18], edi
    c.edx = c.eax + 0x10u;  // 0009B11C lea edx, [eax+0x10]
    c.edi = c.edx;  // 0009B11F mov edi, edx
    c.edx = R32(c.edi);  // 0009B121 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009B123 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B127 mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0009B12A mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009B12E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B131 mov edi, [edi+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 0009B134 mov [esp+0x20], edx
    W32(c.esp + 0x18u, c.edi);  // 0009B138 mov [esp+0x18], edi
    c.edx = c.eax + 0x20u;  // 0009B13C lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009B13F mov edi, edx
    c.edx = R32(c.edi);  // 0009B141 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009B143 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B147 mov edx, [edi+0x04]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009B14A movsx ecx, word ptr [ecx+0x06]
    W32(c.esp + 0x14u, c.ebx);  // 0009B14E mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009B152 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B155 mov edi, [edi+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0009B158 mov [esp+0x4C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009B15C mov [esp+0x18], edi
    c.edx = c.eax + 0x30u;  // 0009B160 lea edx, [eax+0x30]
    c.edi = c.edx;  // 0009B163 mov edi, edx
    c.edx = R32(c.edi);  // 0009B165 mov edx, [edi]
    W32(c.esp + 0x14u, c.ebx);  // 0009B167 mov [esp+0x14], ebx
    W32(c.esp + 0xCu, c.edx);  // 0009B16B mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B16F mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009B172 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B175 mov edi, [edi+0x0C]
    W32(c.esp + 0x50u, c.edx);  // 0009B178 mov [esp+0x50], edx
    W32(c.esp + 0x14u, c.ebx);  // 0009B17C mov [esp+0x14], ebx
    c.edx = c.eax + 0x40u;  // 0009B180 lea edx, [eax+0x40]
    c.ebx = c.edx;  // 0009B183 mov ebx, edx
    c.edx = R32(c.ebx);  // 0009B185 mov edx, [ebx]
    W32(c.esp + 0xCu, c.edx);  // 0009B187 mov [esp+0x0C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0009B18B mov edx, [ebx+0x04]
    W32(c.esp + 0x18u, c.edi);  // 0009B18E mov [esp+0x18], edi
    c.edi = R32(c.ebx + 0x8u);  // 0009B192 mov edi, [ebx+0x08]
    c.ebx = R32(c.ebx + 0xCu);  // 0009B195 mov ebx, [ebx+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFAu;  // 0009B198 add ecx, 0xFFFFFFFA
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x24u, c.edx);  // 0009B19E mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edi);  // 0009B1A2 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebx);  // 0009B1A6 mov [esp+0x2C], ebx
    if (ua > ub) goto loc_0009B34B;  // 0009B1AA jnbe 0x0009B34B
    switch (R32(c.ecx * 4 + 0x9B37Cu)) {  // 0009B1B0 jmp [ecx*4+0x9B37C]
    case 0x9B1B7u: goto loc_0009B1B7;
    case 0x9B1DCu: goto loc_0009B1DC;
    case 0x9B235u: goto loc_0009B235;
    case 0x9B2AEu: goto loc_0009B2AE;
    default: return Jump(c, R32(c.ecx * 4 + 0x9B37Cu));
    }
loc_0009B1B7:
    c.eax = c.eax + 0x50u;  // 0009B1B7 add eax, 0x50
    c.ecx = c.eax;  // 0009B1BA mov ecx, eax
    c.edx = R32(c.ecx);  // 0009B1BC mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009B1BE mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009B1C1 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009B1C5 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009B1C8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 0009B1CB mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.ecx);  // 0009B1CF mov [esp+0x18], ecx
    W32(c.esp + 0x40u, c.eax);  // 0009B1D3 mov [esp+0x40], eax
    goto loc_0009B34B;  // 0009B1D7 jmp 0x0009B34B
loc_0009B1DC:
    c.edx = c.eax + 0x50u;  // 0009B1DC lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009B1DF mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B1E1 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B1E5 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009B1E8 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009B1EC mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B1EF mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B1F2 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009B1F8 movss [esp+0x44], xmm0
    c.eax = c.eax + 0x60u;  // 0009B1FE add eax, 0x60
    W32(c.esp + 0x14u, c.ecx);  // 0009B201 mov [esp+0x14], ecx
    c.ecx = R32(c.eax);  // 0009B205 mov ecx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0009B207 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 0009B20B mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009B20E mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009B212 mov ecx, [eax+0x08]
    W32(c.esp + 0x10u, c.edx);  // 0009B215 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0xCu);  // 0009B219 mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B21C movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009B222 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009B226 mov [esp+0x18], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B22A movss [esp+0x48], xmm0
    goto loc_0009B34B;  // 0009B230 jmp 0x0009B34B
loc_0009B235:
    c.ecx = c.eax + 0x50u;  // 0009B235 lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009B238 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009B23A mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B23C mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B240 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009B243 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B246 mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009B249 mov [esp+0x40], ecx
    c.ecx = c.eax + 0x60u;  // 0009B24D lea ecx, [eax+0x60]
    W32(c.esp + 0x18u, c.edx);  // 0009B250 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0009B254 mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009B256 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009B25A mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009B25D mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009B261 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009B264 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B267 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009B26D movss [esp+0x44], xmm0
    c.eax = c.eax + 0x70u;  // 0009B273 add eax, 0x70
    W32(c.esp + 0x14u, c.edi);  // 0009B276 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009B27A mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009B27E mov edx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0009B280 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009B284 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009B287 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 0009B28B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009B28E mov eax, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009B291 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B295 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0009B29B mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 0009B29F mov [esp+0x18], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B2A3 movss [esp+0x48], xmm0
    goto loc_0009B34B;  // 0009B2A9 jmp 0x0009B34B
loc_0009B2AE:
    c.ecx = c.eax + 0x50u;  // 0009B2AE lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009B2B1 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009B2B3 mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B2B5 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B2B9 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009B2BC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B2BF mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009B2C2 mov [esp+0x40], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009B2C6 mov [esp+0x18], edx
    c.ecx = c.eax + 0x60u;  // 0009B2CA lea ecx, [eax+0x60]
    c.edx = R32(c.ecx);  // 0009B2CD mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009B2CF mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009B2D3 mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009B2D6 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009B2DA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009B2DD mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B2E0 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0009B2E6 mov [esp+0x18], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009B2EA movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edi);  // 0009B2F0 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009B2F4 mov [esp+0x14], edx
    c.edx = c.eax + 0x70u;  // 0009B2F8 lea edx, [eax+0x70]
    c.ecx = R32(c.edx);  // 0009B2FB mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B2FD mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B301 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009B304 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009B308 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B30B mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B30E movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009B314 mov [esp+0x14], ecx
    c.eax = c.eax + 0x80u;  // 0009B318 add eax, 0x80
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B31D movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0009B323 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0009B327 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009B329 sub esp, 0x10
    c.ecx = c.esp;  // 0009B32C mov ecx, esp
    W32(c.ecx, c.edx);  // 0009B32E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009B330 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009B333 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009B336 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009B339 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009B33C mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009B33F mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x2Cu;  // 0009B342 lea ecx, [esp+0x2C]
    CallAt(c, 0x00099100, 0x0009B34B);  // 0009B346 call 0x00099100
loc_0009B34B:
    c.ecx = R32(0x8BB760u);  // 0009B34B mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009B351 mov edx, [ecx]
    Push(c, 0x10u);  // 0009B353 push 0x10
    Push(c, 0x50u);  // 0009B355 push 0x50
    CallAt(c, R32(c.edx + 0x4u), 0x0009B35A);  // 0009B357 call [edx+0x04]
    if (c.eax != c.esi) {  // 0009B35C jz 0x0009B371
        c.ecx = c.esp + 0x1Cu;  // 0009B35E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0009B362 push ecx
        c.ecx = c.eax;  // 0009B363 mov ecx, eax
        CallAt(c, 0x0009E800, 0x0009B36A);  // 0009B365 call 0x0009E800
        c.edi = Pop(c);  // 0009B36A pop edi
        c.esi = Pop(c);  // 0009B36B pop esi
        c.ebx = Pop(c);  // 0009B36C pop ebx
        c.esp = c.esp + 0x48u;  // 0009B36D add esp, 0x48
        return Ret(c);  // 0009B370 ret
    }
    c.edi = Pop(c);  // 0009B371 pop edi
    c.esi = Pop(c);  // 0009B372 pop esi
    c.eax = 0u;  // 0009B373 xor eax, eax
    c.ebx = Pop(c);  // 0009B375 pop ebx
    c.esp = c.esp + 0x48u;  // 0009B376 add esp, 0x48
    return Ret(c);  // 0009B379 ret
}

// FxRenderer_NewOp1dd (0009B390)
// FxRenderer_NewOp1dd
void FxRenderer_NewOp1dd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x48u;  // 0009B390 sub esp, 0x48
    c.ecx = R32(c.esp + 0x4Cu);  // 0009B393 mov ecx, [esp+0x4C]
    c.eax = R32(c.ecx);  // 0009B397 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 0009B399 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0009B39C movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009B3A4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009B3AA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009B3B0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0009B3B6 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0009B3BC movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0009B3C2 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009B3C8 movss [esp+0x30], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0009B3CE movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009B3D4 movss [esp+0x3C], xmm0
    Push(c, c.ebx);  // 0009B3DA push ebx
    Push(c, c.esi);  // 0009B3DB push esi
    Push(c, c.edi);  // 0009B3DC push edi
    c.esi = 0u;  // 0009B3DD xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 0009B3DF mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 0009B3E3 mov [esp+0x20], esi
    W32(c.esp + 0x4Cu, c.esi);  // 0009B3E7 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0009B3EB mov [esp+0x50], esi
    W32(c.esp + 0x40u, c.esi);  // 0009B3EF mov [esp+0x40], esi
    c.edi = c.eax;  // 0009B3F3 mov edi, eax
    c.edx = R32(c.edi);  // 0009B3F5 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009B3F7 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B3FB mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009B3FE mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B401 mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009B404 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009B408 mov [esp+0x18], edi
    c.edx = c.eax + 0x10u;  // 0009B40C lea edx, [eax+0x10]
    c.edi = c.edx;  // 0009B40F mov edi, edx
    c.edx = R32(c.edi);  // 0009B411 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009B413 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B417 mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0009B41A mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009B41E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B421 mov edi, [edi+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 0009B424 mov [esp+0x20], edx
    W32(c.esp + 0x18u, c.edi);  // 0009B428 mov [esp+0x18], edi
    c.edx = c.eax + 0x20u;  // 0009B42C lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009B42F mov edi, edx
    c.edx = R32(c.edi);  // 0009B431 mov edx, [edi]
    W32(c.esp + 0xCu, c.edx);  // 0009B433 mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B437 mov edx, [edi+0x04]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009B43A movsx ecx, word ptr [ecx+0x06]
    W32(c.esp + 0x14u, c.ebx);  // 0009B43E mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0009B442 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B445 mov edi, [edi+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0009B448 mov [esp+0x4C], edx
    W32(c.esp + 0x18u, c.edi);  // 0009B44C mov [esp+0x18], edi
    c.edx = c.eax + 0x30u;  // 0009B450 lea edx, [eax+0x30]
    c.edi = c.edx;  // 0009B453 mov edi, edx
    c.edx = R32(c.edi);  // 0009B455 mov edx, [edi]
    W32(c.esp + 0x14u, c.ebx);  // 0009B457 mov [esp+0x14], ebx
    W32(c.esp + 0xCu, c.edx);  // 0009B45B mov [esp+0x0C], edx
    c.edx = R32(c.edi + 0x4u);  // 0009B45F mov edx, [edi+0x04]
    c.ebx = R32(c.edi + 0x8u);  // 0009B462 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009B465 mov edi, [edi+0x0C]
    W32(c.esp + 0x50u, c.edx);  // 0009B468 mov [esp+0x50], edx
    W32(c.esp + 0x14u, c.ebx);  // 0009B46C mov [esp+0x14], ebx
    c.edx = c.eax + 0x40u;  // 0009B470 lea edx, [eax+0x40]
    c.ebx = c.edx;  // 0009B473 mov ebx, edx
    c.edx = R32(c.ebx);  // 0009B475 mov edx, [ebx]
    W32(c.esp + 0xCu, c.edx);  // 0009B477 mov [esp+0x0C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0009B47B mov edx, [ebx+0x04]
    W32(c.esp + 0x18u, c.edi);  // 0009B47E mov [esp+0x18], edi
    c.edi = R32(c.ebx + 0x8u);  // 0009B482 mov edi, [ebx+0x08]
    c.ebx = R32(c.ebx + 0xCu);  // 0009B485 mov ebx, [ebx+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFAu;  // 0009B488 add ecx, 0xFFFFFFFA
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x24u, c.edx);  // 0009B48E mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edi);  // 0009B492 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebx);  // 0009B496 mov [esp+0x2C], ebx
    if (ua > ub) goto loc_0009B63B;  // 0009B49A jnbe 0x0009B63B
    switch (R32(c.ecx * 4 + 0x9B66Cu)) {  // 0009B4A0 jmp [ecx*4+0x9B66C]
    case 0x9B4A7u: goto loc_0009B4A7;
    case 0x9B4CCu: goto loc_0009B4CC;
    case 0x9B525u: goto loc_0009B525;
    case 0x9B59Eu: goto loc_0009B59E;
    default: return Jump(c, R32(c.ecx * 4 + 0x9B66Cu));
    }
loc_0009B4A7:
    c.eax = c.eax + 0x50u;  // 0009B4A7 add eax, 0x50
    c.ecx = c.eax;  // 0009B4AA mov ecx, eax
    c.edx = R32(c.ecx);  // 0009B4AC mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009B4AE mov eax, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009B4B1 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009B4B5 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009B4B8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 0009B4BB mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.ecx);  // 0009B4BF mov [esp+0x18], ecx
    W32(c.esp + 0x40u, c.eax);  // 0009B4C3 mov [esp+0x40], eax
    goto loc_0009B63B;  // 0009B4C7 jmp 0x0009B63B
loc_0009B4CC:
    c.edx = c.eax + 0x50u;  // 0009B4CC lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009B4CF mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B4D1 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B4D5 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009B4D8 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009B4DC mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B4DF mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B4E2 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009B4E8 movss [esp+0x44], xmm0
    c.eax = c.eax + 0x60u;  // 0009B4EE add eax, 0x60
    W32(c.esp + 0x14u, c.ecx);  // 0009B4F1 mov [esp+0x14], ecx
    c.ecx = R32(c.eax);  // 0009B4F5 mov ecx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0009B4F7 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 0009B4FB mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009B4FE mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009B502 mov ecx, [eax+0x08]
    W32(c.esp + 0x10u, c.edx);  // 0009B505 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0xCu);  // 0009B509 mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B50C movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009B512 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009B516 mov [esp+0x18], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B51A movss [esp+0x48], xmm0
    goto loc_0009B63B;  // 0009B520 jmp 0x0009B63B
loc_0009B525:
    c.ecx = c.eax + 0x50u;  // 0009B525 lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009B528 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009B52A mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B52C mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B530 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009B533 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B536 mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009B539 mov [esp+0x40], ecx
    c.ecx = c.eax + 0x60u;  // 0009B53D lea ecx, [eax+0x60]
    W32(c.esp + 0x18u, c.edx);  // 0009B540 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0009B544 mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009B546 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009B54A mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009B54D mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009B551 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009B554 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B557 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009B55D movss [esp+0x44], xmm0
    c.eax = c.eax + 0x70u;  // 0009B563 add eax, 0x70
    W32(c.esp + 0x14u, c.edi);  // 0009B566 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009B56A mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009B56E mov edx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0009B570 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009B574 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009B577 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 0009B57B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009B57E mov eax, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009B581 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B585 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0009B58B mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 0009B58F mov [esp+0x18], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B593 movss [esp+0x48], xmm0
    goto loc_0009B63B;  // 0009B599 jmp 0x0009B63B
loc_0009B59E:
    c.ecx = c.eax + 0x50u;  // 0009B59E lea ecx, [eax+0x50]
    c.edx = c.ecx;  // 0009B5A1 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009B5A3 mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B5A5 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B5A9 mov ecx, [edx+0x04]
    c.edi = R32(c.edx + 0x8u);  // 0009B5AC mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B5AF mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 0009B5B2 mov [esp+0x40], ecx
    W32(c.esp + 0x18u, c.edx);  // 0009B5B6 mov [esp+0x18], edx
    c.ecx = c.eax + 0x60u;  // 0009B5BA lea ecx, [eax+0x60]
    c.edx = R32(c.ecx);  // 0009B5BD mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 0009B5BF mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009B5C3 mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0009B5C6 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009B5CA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009B5CD mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B5D0 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0009B5D6 mov [esp+0x18], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009B5DA movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edi);  // 0009B5E0 mov [esp+0x14], edi
    W32(c.esp + 0x14u, c.edx);  // 0009B5E4 mov [esp+0x14], edx
    c.edx = c.eax + 0x70u;  // 0009B5E8 lea edx, [eax+0x70]
    c.ecx = R32(c.edx);  // 0009B5EB mov ecx, [edx]
    W32(c.esp + 0xCu, c.ecx);  // 0009B5ED mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009B5F1 mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009B5F4 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009B5F8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009B5FB mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0009B5FE movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0009B604 mov [esp+0x14], ecx
    c.eax = c.eax + 0x80u;  // 0009B608 add eax, 0x80
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0009B60D movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0009B613 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0009B617 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009B619 sub esp, 0x10
    c.ecx = c.esp;  // 0009B61C mov ecx, esp
    W32(c.ecx, c.edx);  // 0009B61E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009B620 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009B623 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009B626 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009B629 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009B62C mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009B62F mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x2Cu;  // 0009B632 lea ecx, [esp+0x2C]
    CallAt(c, 0x00099100, 0x0009B63B);  // 0009B636 call 0x00099100
loc_0009B63B:
    c.ecx = R32(0x8BB760u);  // 0009B63B mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009B641 mov edx, [ecx]
    Push(c, 0x10u);  // 0009B643 push 0x10
    Push(c, 0x50u);  // 0009B645 push 0x50
    CallAt(c, R32(c.edx + 0x4u), 0x0009B64A);  // 0009B647 call [edx+0x04]
    if (c.eax != c.esi) {  // 0009B64C jz 0x0009B661
        c.ecx = c.esp + 0x1Cu;  // 0009B64E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0009B652 push ecx
        c.ecx = c.eax;  // 0009B653 mov ecx, eax
        CallAt(c, 0x0009E6C0, 0x0009B65A);  // 0009B655 call 0x0009E6C0
        c.edi = Pop(c);  // 0009B65A pop edi
        c.esi = Pop(c);  // 0009B65B pop esi
        c.ebx = Pop(c);  // 0009B65C pop ebx
        c.esp = c.esp + 0x48u;  // 0009B65D add esp, 0x48
        return Ret(c);  // 0009B660 ret
    }
    c.edi = Pop(c);  // 0009B661 pop edi
    c.esi = Pop(c);  // 0009B662 pop esi
    c.eax = 0u;  // 0009B663 xor eax, eax
    c.ebx = Pop(c);  // 0009B665 pop ebx
    c.esp = c.esp + 0x48u;  // 0009B666 add esp, 0x48
    return Ret(c);  // 0009B669 ret
}

// Func_0009B680 (0009B680)
// settings stored from the stack: a word, three half-words (eax's low half), a word
void Func_0009B680(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009B680 mov eax, [esp+0x04]
    W32(0x8BB860u, c.eax);  // 0009B684 mov [0x008BB860], eax
    return Ret(c);  // 0009B689 ret
}

// Func_0009B690 (0009B690)
void Func_0009B690(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x4u)));  // 0009B690 mov ax, word ptr [esp+0x04]
    W16(0x8BB864u, uint16_t((c.eax & 0xFFFF)));  // 0009B695 mov word ptr [0x008BB864], ax
    return Ret(c);  // 0009B69B ret
}

// Func_0009B6A0 (0009B6A0)
void Func_0009B6A0(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x4u)));  // 0009B6A0 mov ax, word ptr [esp+0x04]
    W16(0x8BB866u, uint16_t((c.eax & 0xFFFF)));  // 0009B6A5 mov word ptr [0x008BB866], ax
    return Ret(c);  // 0009B6AB ret
}

// Func_0009B6B0 (0009B6B0)
void Func_0009B6B0(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x4u)));  // 0009B6B0 mov ax, word ptr [esp+0x04]
    W16(0x8BB868u, uint16_t((c.eax & 0xFFFF)));  // 0009B6B5 mov word ptr [0x008BB868], ax
    return Ret(c);  // 0009B6BB ret
}

// FxPool_Init (0009B6E0)
// a memory pool (ecx) set up empty with a slot table (the argument); its free list (+0x20) and +0x10 none
void FxPool_Init(X86Context& c) {
    c.eax = c.ecx;  // 0009B6E0 mov eax, ecx
    c.ecx = 0u;  // 0009B6E2 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0009B6E4 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 0009B6E6 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0009B6E9 mov [eax+0x08], ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 0009B6EC or edx, 0xFFFFFFFF
    W32(c.eax + 0x14u, c.ecx);  // 0009B6EF mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 0009B6F2 mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x4u);  // 0009B6F5 mov ecx, [esp+0x04]
    W32(c.eax + 0xCu, 0x7FFFFFFFu);  // 0009B6F9 mov dword ptr [eax+0x0C], 0x7FFFFFFF
    W32(c.eax + 0x10u, c.edx);  // 0009B700 mov [eax+0x10], edx
    W32(c.eax + 0x1Cu, c.ecx);  // 0009B703 mov [eax+0x1C], ecx
    W16(c.eax + 0x20u, uint16_t((c.edx & 0xFFFF)));  // 0009B706 mov word ptr [eax+0x20], dx
    return Ret(c, 0x4);  // 0009B70A ret 0x04
}

// FxPool_SlotAddress (0009B810)
// a memory pool's (ecx) slot `index`: its address (the pool's base +0x18 plus index times the slot size +0x14)
// when the slot's state (byte +7 of its 8-byte entry in the table +0x1c) is 1 (in use), else 0
void FxPool_SlotAddress(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 0009B810 mov eax, [ecx+0x1C]
    c.edx = R32(c.esp + 0x4u);  // 0009B813 mov edx, [esp+0x04]
    if (uint32_t(R8(c.eax + c.edx * 8 + 0x7u)) == 0x1u) {  // 0009B81C jnz 0x0009B82A
        c.eax = R32(c.ecx + 0x14u);  // 0009B81E mov eax, [ecx+0x14]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 0009B821 imul eax, edx
        c.eax = c.eax + R32(c.ecx + 0x18u);  // 0009B824 add eax, [ecx+0x18]
        return Ret(c, 0x4);  // 0009B827 ret 0x04
    }
    c.eax = 0u;  // 0009B82A xor eax, eax
    return Ret(c, 0x4);  // 0009B82C ret 0x04
}

// FxNop_9B960 (0009B960)
void FxNop_9B960(X86Context& c) {
    return Ret(c);  // 0009B960 ret
}

// FxPools_Release (0009BC50)
// a block given back to the pool of a pool set (ecx: pools +0, count word +6) that holds it (as in
// FxPools_SetSlotTag): its slot (index (address - base) / slot size) put at the head of the pool's free list
// (+0x20, the slot's word +2 the old head), its owner bits and in-use byte cleared and the use count (+4) lowered;
// 1, or 0 when the address is 0 or no pool holds it
void FxPools_Release(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0009BC50 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 0009BC56 jnz 0x0009BC5B
        return Ret(c, 0x4);  // 0009BC58 ret 0x04
    }
    c.edx = R32(c.ecx);  // 0009BC5B mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009BC5D movsx ecx, word ptr [ecx+0x06]
    Push(c, c.ebx);  // 0009BC61 push ebx
    Push(c, c.esi);  // 0009BC62 push esi
    Push(c, c.edi);  // 0009BC63 push edi
    c.edi = c.edx + c.ecx * 4;  // 0009BC64 lea edi, [edx+ecx*4]
    if (c.edx == c.edi) goto loc_0009BC93;  // 0009BC69 jz 0x0009BC93
    goto loc_0009BC70;  // 0009BC6B jmp 0x0009BC70
loc_0009BC70:
    c.ecx = R32(c.edx);  // 0009BC70 mov ecx, [edx]
    c.esi = R32(c.ecx + 0x18u);  // 0009BC72 mov esi, [ecx+0x18]
    if (c.esi == 0) goto loc_0009BC8C;  // 0009BC77 jz 0x0009BC8C
    c.ebx = c.eax;  // 0009BC79 mov ebx, eax
    ua = c.ebx; ub = c.esi;
    c.ebx = c.ebx - c.esi;  // 0009BC7B sub ebx, esi
    if (int32_t(ua - ub) < 0) goto loc_0009BC8C;  // 0009BC7D js 0x0009BC8C
    c.ebx = R32(c.ecx);  // 0009BC7F mov ebx, [ecx]
    c.ebx = c.ebx - 1u;  // 0009BC81 dec ebx
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(R32(c.ecx + 0x14u)));  // 0009BC82 imul ebx, [ecx+0x14]
    c.ebx = c.ebx - c.eax;  // 0009BC86 sub ebx, eax
    c.ebx = c.ebx + c.esi;  // 0009BC88 add ebx, esi
    if (int32_t(c.ebx) >= 0) goto loc_0009BC9B;  // 0009BC8A jns 0x0009BC9B
loc_0009BC8C:
    c.edx = c.edx + 0x4u;  // 0009BC8C add edx, 0x04
    if (c.edx != c.edi) goto loc_0009BC70;  // 0009BC91 jnz 0x0009BC70
loc_0009BC93:
    c.edi = Pop(c);  // 0009BC93 pop edi
    c.esi = Pop(c);  // 0009BC94 pop esi
    c.eax = 0u;  // 0009BC95 xor eax, eax
    c.ebx = Pop(c);  // 0009BC97 pop ebx
    return Ret(c, 0x4);  // 0009BC98 ret 0x04
loc_0009BC9B:
    c.ecx = R32(c.edx);  // 0009BC9B mov ecx, [edx]
    c.eax = c.eax - R32(c.ecx + 0x18u);  // 0009BC9D sub eax, [ecx+0x18]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0009BCA0 cdq
    { uint32_t ea = (uint32_t)(c.ecx + 0x14u); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x9BCA1, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x9BCA1, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x9BCA1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0009BCA1 idiv [ecx+0x14]
    c.edx = R32(c.ecx + 0x1Cu);  // 0009BCA4 mov edx, [ecx+0x1C]
    SetLow16(c.esi, uint32_t(R16(c.ecx + 0x20u)));  // 0009BCA7 mov si, word ptr [ecx+0x20]
    W16(c.edx + c.eax * 8 + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 0009BCAB mov word ptr [edx+eax*8+0x02], si
    c.edi = Pop(c);  // 0009BCB0 pop edi
    c.edx = c.edx + c.eax * 8;  // 0009BCB1 lea edx, [edx+eax*8]
    W16(c.ecx + 0x20u, uint16_t((c.eax & 0xFFFF)));  // 0009BCB4 mov word ptr [ecx+0x20], ax
    W32(c.edx + 0x4u, R32(c.edx + 0x4u) & 0xFF000000u);  // 0009BCB8 and dword ptr [edx+0x04], 0xFF000000
    W8(c.edx + 0x7u, uint8_t(0x0u));  // 0009BCBF mov byte ptr [edx+0x07], 0x00
    c.eax = R32(c.ecx + 0x4u);  // 0009BCC3 mov eax, [ecx+0x04]
    c.eax = c.eax - 1u;  // 0009BCC6 dec eax
    c.esi = Pop(c);  // 0009BCC7 pop esi
    W32(c.ecx + 0x4u, c.eax);  // 0009BCC8 mov [ecx+0x04], eax
    c.eax = 0x1u;  // 0009BCCB mov eax, 0x01
    c.ebx = Pop(c);  // 0009BCD0 pop ebx
    return Ret(c, 0x4);  // 0009BCD1 ret 0x04
}

// FxPools_ResetStats (0009BD80)
// a pool set's (ecx: pools +0, count word +6) stats: each pool's read (0x9b830, into a local block) and the set's
// totals (+8 to +0x14) cleared; eax 0
void FxPools_ResetStats(X86Context& c) {
    goto loc_0009BD80;
loc_0009BD40:
    c.esp = c.esp - 0x48u;  // 0009BD40 sub esp, 0x48
    Push(c, c.ebx);  // 0009BD43 push ebx
    Push(c, c.esi);  // 0009BD44 push esi
    Push(c, c.edi);  // 0009BD45 push edi
    c.edi = c.ecx;  // 0009BD46 mov edi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x6u)))));  // 0009BD48 movsx eax, word ptr [edi+0x06]
    c.esi = R32(c.edi);  // 0009BD4C mov esi, [edi]
    c.ebx = c.esi + c.eax * 4;  // 0009BD4E lea ebx, [esi+eax*4]
    if (c.esi == c.ebx) goto loc_0009BD68;  // 0009BD53 jz 0x0009BD68
loc_0009BD55:
    c.ecx = c.esp + 0xCu;  // 0009BD55 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0009BD59 push ecx
    c.ecx = R32(c.esi);  // 0009BD5A mov ecx, [esi]
    CallAt(c, 0x0009B830, 0x0009BD61);  // 0009BD5C call 0x0009B830
    c.esi = c.esi + 0x4u;  // 0009BD61 add esi, 0x04
    if (c.esi != c.ebx) goto loc_0009BD55;  // 0009BD66 jnz 0x0009BD55
loc_0009BD68:
    c.eax = 0u;  // 0009BD68 xor eax, eax
    W32(c.edi + 0x14u, c.eax);  // 0009BD6A mov [edi+0x14], eax
    W32(c.edi + 0xCu, c.eax);  // 0009BD6D mov [edi+0x0C], eax
    W32(c.edi + 0x10u, c.eax);  // 0009BD70 mov [edi+0x10], eax
    W32(c.edi + 0x8u, c.eax);  // 0009BD73 mov [edi+0x08], eax
    c.edi = Pop(c);  // 0009BD76 pop edi
    c.esi = Pop(c);  // 0009BD77 pop esi
    c.ebx = Pop(c);  // 0009BD78 pop ebx
    c.esp = c.esp + 0x48u;  // 0009BD79 add esp, 0x48
    return Ret(c);  // 0009BD7C ret
loc_0009BD80:
    c.ecx = R32(0x909F08u);  // 0009BD80 mov ecx, [0x00909F08]
    goto loc_0009BD40;  // 0009BD86 jmp 0x0009BD40
}

// FxPools_ReleaseGlobal (0009BEA0)
// the global pool set (0x909f08) released of a block (0x9bc50); eax what that leaves
void FxPools_ReleaseGlobal(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009BEA0 mov eax, [esp+0x04]
    c.ecx = R32(0x909F08u);  // 0009BEA4 mov ecx, [0x00909F08]
    Push(c, c.eax);  // 0009BEAA push eax
    CallAt(c, 0x0009BC50, 0x0009BEB0);  // 0009BEAB call 0x0009BC50
    return Ret(c);  // 0009BEB0 ret
}

// FX_InitParticleLibrary (0009C070)
// the particle library set up: the global pool set (0x1c bytes, 0x909f08: its array reserved for 10 (0x9f4c0) and
// resized to none (0x9c620), its totals cleared), the random state (4 bytes, table 0x7c5fc0, 0x909f04, also kept in
// 0x90993c), the emitter set (0xc bytes, 0x9f250 with the count 0x8bb864) and the system pool (0x951c0 with the
// count 0x8bb866); eax what the last leaves, ecx that count
void FX_InitParticleLibrary(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x8BB760u);  // 0009C070 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009C076 mov eax, [ecx]
    Push(c, c.esi);  // 0009C078 push esi
    Push(c, c.edi);  // 0009C079 push edi
    Push(c, 0x4u);  // 0009C07A push 0x04
    Push(c, 0x1Cu);  // 0009C07C push 0x1C
    CallAt(c, R32(c.eax + 0x4u), 0x0009C081);  // 0009C07E call [eax+0x04]
    c.esi = c.eax;  // 0009C081 mov esi, eax
    c.edi = 0u;  // 0009C083 xor edi, edi
    if (c.esi != c.edi) {  // 0009C087 jz 0x0009C0B9
        W32(0x909F08u, c.esi);  // 0009C089 mov [0x00909F08], esi
        Push(c, 0xAu);  // 0009C08F push 0x0A
        c.ecx = c.esi;  // 0009C091 mov ecx, esi
        W32(c.esi, c.edi);  // 0009C093 mov [esi], edi
        W16(c.esi + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 0009C095 mov word ptr [esi+0x04], di
        W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 0009C099 mov word ptr [esi+0x06], di
        CallAt(c, 0x0009F4C0, 0x0009C0A2);  // 0009C09D call 0x0009F4C0
        Push(c, c.edi);  // 0009C0A2 push edi
        c.ecx = c.esi;  // 0009C0A3 mov ecx, esi
        CallAt(c, 0x0009C620, 0x0009C0AA);  // 0009C0A5 call 0x0009C620
        W32(c.esi + 0x18u, c.edi);  // 0009C0AA mov [esi+0x18], edi
        W32(c.esi + 0x14u, c.edi);  // 0009C0AD mov [esi+0x14], edi
        W32(c.esi + 0xCu, c.edi);  // 0009C0B0 mov [esi+0x0C], edi
        W32(c.esi + 0x10u, c.edi);  // 0009C0B3 mov [esi+0x10], edi
        W32(c.esi + 0x8u, c.edi);  // 0009C0B6 mov [esi+0x08], edi
    }
    c.ecx = R32(0x8BB760u);  // 0009C0B9 mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009C0BF mov edx, [ecx]
    Push(c, 0x4u);  // 0009C0C1 push 0x04
    Push(c, 0x4u);  // 0009C0C3 push 0x04
    CallAt(c, R32(c.edx + 0x4u), 0x0009C0C8);  // 0009C0C5 call [edx+0x04]
    if (c.eax != c.edi) {  // 0009C0CA jz 0x0009C0D7
        W32(0x909F04u, c.eax);  // 0009C0CC mov [0x00909F04], eax
        W32(c.eax, 0x7C5FC0u);  // 0009C0D1 mov dword ptr [eax], 0x7C5FC0
    }
    c.eax = R32(0x909F04u);  // 0009C0D7 mov eax, [0x00909F04]
    c.ecx = R32(0x8BB760u);  // 0009C0DC mov ecx, [0x008BB760]
    Push(c, 0x4u);  // 0009C0E2 push 0x04
    W32(0x90993Cu, c.eax);  // 0009C0E4 mov [0x0090993C], eax
    c.edx = R32(c.ecx);  // 0009C0E9 mov edx, [ecx]
    Push(c, 0xCu);  // 0009C0EB push 0x0C
    CallAt(c, R32(c.edx + 0x4u), 0x0009C0F0);  // 0009C0ED call [edx+0x04]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0009C0F2 pop edi
    c.esi = Pop(c);  // 0009C0F3 pop esi
    if (ua != ub) {  // 0009C0F4 jz 0x0009C105
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(0x8BB864u)))));  // 0009C0F6 movsx ecx, word ptr [0x008BB864]
        Push(c, c.ecx);  // 0009C0FD push ecx
        c.ecx = c.eax;  // 0009C0FE mov ecx, eax
        CallAt(c, 0x0009F250, 0x0009C105);  // 0009C100 call 0x0009F250
    }
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(0x8BB866u)))));  // 0009C105 movsx edx, word ptr [0x008BB866]
    Push(c, c.edx);  // 0009C10C push edx
    CallAt(c, 0x000951C0, 0x0009C112);  // 0009C10D call 0x000951C0
    c.ecx = Pop(c);  // 0009C112 pop ecx
    return Ret(c);  // 0009C113 ret
}

// FxSphereDomain_Generate (000A53D0)
// the domain in ecx; an unused value and the output on the stack (ret 8)
void FxSphereDomain_Generate(X86Context& c) {
    Push(c, c.ebp);  // 000A53D0 push ebp
    c.ebp = c.esp;  // 000A53D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A53D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000A53D6 sub esp, 0x2C
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 000A53D9 movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[5] = X86Xmm{};  // 000A53DE xorps xmm5, xmm5
    LoadSS(c, 2, R32(0x83EB20u));  // 000A53E1 movss xmm2, dword ptr [0x0083EB20]
    c.eax = R32(0x909F6Cu);  // 000A53E9 mov eax, [0x00909F6C]
    c.xmm[4] = c.xmm[1];  // 000A53EE movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000A53F1 mulss xmm4, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 000A53F5 subss xmm5, xmm1
    c.xmm[0] = c.xmm[5];  // 000A53F9 movaps xmm0, xmm5
    c.xmm[3] = c.xmm[1];  // 000A53FC movaps xmm3, xmm1
    Push(c, c.esi);  // 000A53FF push esi
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000A5400 subss xmm3, xmm0
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000A5404 shufps xmm4, xmm4, 0x00
    c.esi = 0u;  // 000A5408 xor esi, esi
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 000A540A movss [esp+0x08], xmm3
    goto loc_000A5420;  // 000A5410 jmp 0x000A5420
loc_000A5412:
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 000A5412 movss xmm3, dword ptr [esp+0x08]
    goto loc_000A5420;  // 000A5418 jmp 0x000A5420
loc_000A5420:
    c.edx = c.eax;  // 000A5420 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A5422 imul edx, edx, 0x3E39B193
    c.eax = 0x3039u;  // 000A5428 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A542D sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A542F and eax, 0x7FFFFFFF
    c.edx = c.eax;  // 000A5434 mov edx, eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E39B193u));  // 000A5436 imul eax, eax, 0x3E39B193
    c.edx = c.edx >> 8u;  // 000A543C shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000A543F or edx, 0x3F800000
    W32(c.esp + 0xCu, c.edx);  // 000A5445 mov [esp+0x0C], edx
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 000A5449 movss xmm7, dword ptr [esp+0x0C]
    c.edx = 0x3039u;  // 000A544F mov edx, 0x3039
    c.edx = c.edx - c.eax;  // 000A5454 sub edx, eax
    c.edx = c.edx & 0x7FFFFFFFu;  // 000A5456 and edx, 0x7FFFFFFF
    c.eax = c.edx;  // 000A545C mov eax, edx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A545E imul edx, edx, 0x3E39B193
    c.eax = c.eax >> 8u;  // 000A5464 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A5467 or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A546C mov [esp+0x0C], eax
    c.eax = 0x3039u;  // 000A5470 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A5475 sub eax, edx
    c.xmm[0] = c.xmm[5];  // 000A5477 movaps xmm0, xmm5
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A547A and eax, 0x7FFFFFFF
    c.xmm[6] = c.xmm[1];  // 000A547F movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 000A5482 subss xmm6, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 000A5486 subss xmm7, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A548A mulss xmm6, xmm7
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A548E addss xmm6, xmm0
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 000A5492 movss [esp+0x10], xmm6
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 000A5498 movss xmm6, dword ptr [esp+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 000A549E subss xmm6, xmm2
    c.edx = c.eax;  // 000A54A2 mov edx, eax
    c.edx = c.edx >> 8u;  // 000A54A4 shr edx, 0x08
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000A54A7 mulss xmm6, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A54AB addss xmm6, xmm0
    c.edx = c.edx | 0x3F800000u;  // 000A54AF or edx, 0x3F800000
    W32(c.esp + 0xCu, c.edx);  // 000A54B5 mov [esp+0x0C], edx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A54B9 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A54BF subss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A54C3 mulss xmm0, xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000A54C7 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 000A54CD movss [esp+0x14], xmm6
    c.xmm[3] = M128(c.esp + 0x10u);  // 000A54D3 movaps xmm3, [esp+0x10]
    c.xmm[0] = c.xmm[3];  // 000A54D8 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 000A54DB mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 000A54DE movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000A54E1 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000A54E5 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000A54E8 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A54EC addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000A54F0 addss xmm0, xmm6
    c.xmm[6] = c.xmm[4];  // 000A54F4 movaps xmm6, xmm4
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A54F7 movaps [esp+0x20], xmm0
    { c.xmm[6].u[0] = sse_cmp(c.xmm[6].f[0], c.xmm[0].f[0], 2); }  // 000A54FC cmpss xmm6, xmm0, 0x02
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 000A5501 movss [esp+0x20], xmm6
    c.xmm[0] = M128(c.esp + 0x20u);  // 000A5507 movaps xmm0, [esp+0x20]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000A550C movmskps edx, xmm0
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000A550F xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) == 0) {  // 000A5515 jnz 0x000A5521
        c.esi = c.esi + 1u;  // 000A5517 inc esi
        if (int32_t(c.esi) < int32_t(0x1Eu)) goto loc_000A5412;  // 000A551B jl 0x000A5412
    }
    W32(0x909F6Cu, c.eax);  // 000A5521 mov [0x00909F6C], eax
    c.ecx = c.ecx + 0x10u;  // 000A5526 add ecx, 0x10
    c.eax = R32(c.ecx);  // 000A5529 mov eax, [ecx]
    c.edx = R32(c.ecx + 0x4u);  // 000A552B mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 000A552E mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x8u);  // 000A5532 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A5535 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 000A5538 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A553C mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 000A553F mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 000A5543 mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 000A5547 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[3], c.xmm[0]);  // 000A554C addps xmm3, xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A554F movss xmm0, dword ptr [eax+0x0C]
    M128(c.eax) = c.xmm[3];  // 000A5554 movups [eax], xmm3
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A5557 movss [eax+0x0C], xmm0
    c.esi = Pop(c);  // 000A555C pop esi
    c.esp = c.ebp;  // 000A555D mov esp, ebp
    c.ebp = Pop(c);  // 000A555F pop ebp
    return Ret(c, 0x8);  // 000A5560 ret 0x08
}

// FxZHemisphereDomain_Generate (000A5710)
// the domain in ecx; an unused value and the output on the stack (ret 8)
void FxZHemisphereDomain_Generate(X86Context& c) {
    Push(c, c.ebp);  // 000A5710 push ebp
    c.ebp = c.esp;  // 000A5711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5713 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000A5716 sub esp, 0x2C
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 000A5719 movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[5] = X86Xmm{};  // 000A571E xorps xmm5, xmm5
    LoadSS(c, 2, R32(0x83EB20u));  // 000A5721 movss xmm2, dword ptr [0x0083EB20]
    c.eax = R32(0x909F6Cu);  // 000A5729 mov eax, [0x00909F6C]
    c.xmm[4] = c.xmm[1];  // 000A572E movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000A5731 mulss xmm4, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 000A5735 subss xmm5, xmm1
    c.xmm[0] = c.xmm[5];  // 000A5739 movaps xmm0, xmm5
    c.xmm[3] = c.xmm[1];  // 000A573C movaps xmm3, xmm1
    Push(c, c.esi);  // 000A573F push esi
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000A5740 subss xmm3, xmm0
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000A5744 shufps xmm4, xmm4, 0x00
    c.esi = 0u;  // 000A5748 xor esi, esi
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 000A574A movss [esp+0x08], xmm3
    goto loc_000A5760;  // 000A5750 jmp 0x000A5760
loc_000A5752:
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 000A5752 movss xmm3, dword ptr [esp+0x08]
    goto loc_000A5760;  // 000A5758 jmp 0x000A5760
loc_000A5760:
    c.edx = c.eax;  // 000A5760 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A5762 imul edx, edx, 0x3E39B193
    c.eax = 0x3039u;  // 000A5768 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A576D sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A576F and eax, 0x7FFFFFFF
    c.edx = c.eax;  // 000A5774 mov edx, eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E39B193u));  // 000A5776 imul eax, eax, 0x3E39B193
    c.edx = c.edx >> 8u;  // 000A577C shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000A577F or edx, 0x3F800000
    W32(c.esp + 0xCu, c.edx);  // 000A5785 mov [esp+0x0C], edx
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 000A5789 movss xmm7, dword ptr [esp+0x0C]
    c.edx = 0x3039u;  // 000A578F mov edx, 0x3039
    c.edx = c.edx - c.eax;  // 000A5794 sub edx, eax
    c.edx = c.edx & 0x7FFFFFFFu;  // 000A5796 and edx, 0x7FFFFFFF
    c.eax = c.edx;  // 000A579C mov eax, edx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A579E imul edx, edx, 0x3E39B193
    c.eax = c.eax >> 8u;  // 000A57A4 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A57A7 or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A57AC mov [esp+0x0C], eax
    c.eax = 0x3039u;  // 000A57B0 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A57B5 sub eax, edx
    c.xmm[0] = c.xmm[5];  // 000A57B7 movaps xmm0, xmm5
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A57BA and eax, 0x7FFFFFFF
    c.xmm[6] = c.xmm[1];  // 000A57BF movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 000A57C2 subss xmm6, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 000A57C6 subss xmm7, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A57CA mulss xmm6, xmm7
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A57CE addss xmm6, xmm0
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 000A57D2 movss [esp+0x10], xmm6
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 000A57D8 movss xmm6, dword ptr [esp+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 000A57DE subss xmm6, xmm2
    c.edx = c.eax;  // 000A57E2 mov edx, eax
    c.edx = c.edx >> 8u;  // 000A57E4 shr edx, 0x08
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000A57E7 mulss xmm6, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A57EB addss xmm6, xmm0
    c.edx = c.edx | 0x3F800000u;  // 000A57EF or edx, 0x3F800000
    W32(c.esp + 0xCu, c.edx);  // 000A57F5 mov [esp+0x0C], edx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A57F9 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A57FF subss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A5803 mulss xmm0, xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000A5807 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 000A580D movss [esp+0x14], xmm6
    c.xmm[3] = M128(c.esp + 0x10u);  // 000A5813 movaps xmm3, [esp+0x10]
    c.xmm[0] = c.xmm[3];  // 000A5818 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 000A581B mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 000A581E movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000A5821 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000A5825 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000A5828 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A582C addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000A5830 addss xmm0, xmm6
    c.xmm[6] = c.xmm[4];  // 000A5834 movaps xmm6, xmm4
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A5837 movaps [esp+0x20], xmm0
    { c.xmm[6].u[0] = sse_cmp(c.xmm[6].f[0], c.xmm[0].f[0], 2); }  // 000A583C cmpss xmm6, xmm0, 0x02
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 000A5841 movss [esp+0x20], xmm6
    c.xmm[0] = M128(c.esp + 0x20u);  // 000A5847 movaps xmm0, [esp+0x20]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000A584C movmskps edx, xmm0
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000A584F xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) == 0) {  // 000A5855 jnz 0x000A5861
        c.esi = c.esi + 1u;  // 000A5857 inc esi
        if (int32_t(c.esi) < int32_t(0x64u)) goto loc_000A5752;  // 000A585B jl 0x000A5752
    }
    W32(0x909F6Cu, c.eax);  // 000A5861 mov [0x00909F6C], eax
    c.ecx = c.ecx + 0x10u;  // 000A5866 add ecx, 0x10
    c.eax = R32(c.ecx);  // 000A5869 mov eax, [ecx]
    c.edx = R32(c.ecx + 0x4u);  // 000A586B mov edx, [ecx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 000A586E mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x8u);  // 000A5872 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A5875 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 000A5878 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A587C mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 000A587F mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 000A5883 mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 000A5887 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[3], c.xmm[0]);  // 000A588C addps xmm3, xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A588F movss xmm0, dword ptr [eax+0x0C]
    M128(c.eax) = c.xmm[3];  // 000A5894 movups [eax], xmm3
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A5897 movss [eax+0x0C], xmm0
    c.esi = Pop(c);  // 000A589C pop esi
    c.esp = c.ebp;  // 000A589D mov esp, ebp
    c.ebp = Pop(c);  // 000A589F pop ebp
    return Ret(c, 0x8);  // 000A58A0 ret 0x08
}

// FxDiscDomain_Init (000A5A80)
// the domain in ecx; the centre, the normal and the radius on the stack (ret 0xc)
void FxDiscDomain_Init(X86Context& c) {
    Push(c, c.ebp);  // 000A5A80 push ebp
    c.ebp = c.esp;  // 000A5A81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5A83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000A5A86 sub esp, 0x2C
    Push(c, c.esi);  // 000A5A89 push esi
    c.eax = R32(c.ebp + 0x8u);  // 000A5A8A mov eax, [ebp+0x08]
    c.xmm[4] = X86Xmm{};  // 000A5A8D xorps xmm4, xmm4
    W32(c.ecx, 0x7C93A8u);  // 000A5A90 mov dword ptr [ecx], 0x7C93A8
    c.xmm[0] = M128(c.eax);  // 000A5A96 movaps xmm0, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 000A5A99 mov eax, [ebp+0x0C]
    c.edx = c.esp + 0x10u;  // 000A5A9C lea edx, [esp+0x10]
    M128(c.edx) = c.xmm[0];  // 000A5AA0 movups [edx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000A5AA3 movss xmm0, dword ptr [esp+0x10]
    W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 000A5AA9 movss [ecx+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000A5AAE movss xmm0, dword ptr [esp+0x14]
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 000A5AB4 movss [ecx+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000A5AB9 movss xmm0, dword ptr [esp+0x18]
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 000A5ABF movss [ecx+0x18], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 000A5AC4 movss xmm0, dword ptr [ebp+0x10]
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 000A5AC9 movss [ecx+0x1C], xmm0
    c.xmm[0] = M128(c.eax);  // 000A5ACE movaps xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 000A5AD1 movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[0]);  // 000A5AD4 mulps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 000A5AD7 movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000A5ADA movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000A5ADD shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000A5AE1 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A5AE5 addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A5AE9 addss xmm1, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 000A5AED movaps [esp+0x10], xmm1
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000A5AF2 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 000A5AFB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A5AFF jnp 0x000A5B4F
        c.xmm[2] = M128(0x7C90C0u);  // 000A5B01 movaps xmm2, [0x007C90C0]
        c.xmm[3] = M128(0x7C9110u);  // 000A5B08 movaps xmm3, [0x007C9110]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A5B0F andnps xmm2, xmm1
        M128(c.esp + 0x10u) = c.xmm[2];  // 000A5B12 movaps [esp+0x10], xmm2
        { float a = c.xmm[1].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000A5B17 rsqrtss xmm1, xmm2
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A5B1B movss [esp+0x10], xmm1
        c.xmm[1] = M128(c.esp + 0x10u);  // 000A5B21 movaps xmm1, [esp+0x10]
        c.xmm[5] = c.xmm[1];  // 000A5B26 movaps xmm5, xmm1
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 000A5B29 mulss xmm5, xmm1
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 000A5B2D mulss xmm5, xmm2
        c.xmm[2] = M128(0x7C9100u);  // 000A5B31 movaps xmm2, [0x007C9100]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 000A5B38 subss xmm2, xmm5
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000A5B3C mulss xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A5B40 mulss xmm2, xmm3
        M128(c.esp + 0x20u) = c.xmm[2];  // 000A5B44 movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 000A5B49 lea eax, [esp+0x20]
        goto loc_000A5B54;  // 000A5B4D jmp 0x000A5B54
    }
    c.eax = 0x7C9140u;  // 000A5B4F mov eax, 0x7C9140
loc_000A5B54:
    c.edx = R32(c.eax);  // 000A5B54 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000A5B56 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000A5B5A mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000A5B5D mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000A5B61 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A5B64 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A5B67 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 000A5B6B mov [esp+0x18], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 000A5B6F movaps xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 000A5B74 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000A5B77 shufps xmm2, xmm1, 0x00
    c.xmm[1] = M128(0x7C92B0u);  // 000A5B7B movaps xmm1, [0x007C92B0]
    MulPs(c.xmm[0], c.xmm[2]);  // 000A5B82 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A5B85 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC6u);  // 000A5B88 shufps xmm2, xmm0, 0xC6
    MulPs(c.xmm[2], c.xmm[1]);  // 000A5B8C mulps xmm2, xmm1
    M128(c.esp + 0x10u) = c.xmm[2];  // 000A5B8F movaps [esp+0x10], xmm2
    c.esi = R32(c.esp + 0x10u);  // 000A5B94 mov esi, [esp+0x10]
    c.edx = c.ecx + 0x20u;  // 000A5B98 lea edx, [ecx+0x20]
    c.eax = c.edx;  // 000A5B9B mov eax, edx
    W32(c.eax, c.esi);  // 000A5B9D mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 000A5B9F mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 000A5BA3 mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 000A5BA6 mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 000A5BAA mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 000A5BAD mov esi, [esp+0x1C]
    W32(c.eax + 0xCu, c.esi);  // 000A5BB1 mov [eax+0x0C], esi
    c.xmm[1] = M128(c.edx);  // 000A5BB4 movaps xmm1, [edx]
    MulPs(c.xmm[1], c.xmm[1]);  // 000A5BB7 mulps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 000A5BBA movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000A5BBD movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000A5BC0 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000A5BC4 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A5BC8 addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A5BCC addss xmm1, xmm2
    M128(c.esp + 0x20u) = c.xmm[1];  // 000A5BD0 movaps [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x83ECA0u));  // 000A5BD5 movss xmm1, dword ptr [0x0083ECA0]
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 000A5BE2 jbe 0x000A5BF8
        c.xmm[1] = M128(0x7C92C0u);  // 000A5BE4 movaps xmm1, [0x007C92C0]
        c.xmm[2] = c.xmm[0];  // 000A5BEB movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xE1u);  // 000A5BEE shufps xmm2, xmm0, 0xE1
        MulPs(c.xmm[2], c.xmm[1]);  // 000A5BF2 mulps xmm2, xmm1
        M128(c.edx) = c.xmm[2];  // 000A5BF5 movups [edx], xmm2
    }
    c.xmm[2] = M128(c.edx);  // 000A5BF8 movaps xmm2, [edx]
    c.xmm[1] = c.xmm[2];  // 000A5BFB movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[2]);  // 000A5BFE mulps xmm1, xmm2
    c.xmm[3] = c.xmm[1];  // 000A5C01 movaps xmm3, xmm1
    c.xmm[5] = c.xmm[1];  // 000A5C04 movaps xmm5, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000A5C07 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 000A5C0B shufps xmm5, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000A5C0F addss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A5C13 addss xmm1, xmm3
    M128(c.esp + 0x20u) = c.xmm[1];  // 000A5C17 movaps [esp+0x20], xmm1
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 000A5C1C movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[4].f[0]));  // 000A5C25 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A5C29 jnp 0x000A5C79
        c.xmm[3] = M128(0x7C90C0u);  // 000A5C2B movaps xmm3, [0x007C90C0]
        c.xmm[5] = M128(0x7C9110u);  // 000A5C32 movaps xmm5, [0x007C9110]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A5C39 andnps xmm3, xmm1
        M128(c.esp + 0x10u) = c.xmm[3];  // 000A5C3C movaps [esp+0x10], xmm3
        { float a = c.xmm[1].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000A5C41 rsqrtss xmm1, xmm3
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A5C45 movss [esp+0x10], xmm1
        c.xmm[1] = M128(c.esp + 0x10u);  // 000A5C4B movaps xmm1, [esp+0x10]
        c.xmm[6] = c.xmm[1];  // 000A5C50 movaps xmm6, xmm1
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 000A5C53 mulss xmm6, xmm1
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000A5C57 mulss xmm6, xmm3
        c.xmm[3] = M128(0x7C9100u);  // 000A5C5B movaps xmm3, [0x007C9100]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000A5C62 subss xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000A5C66 mulss xmm3, xmm1
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 000A5C6A mulss xmm3, xmm5
        M128(c.esp + 0x20u) = c.xmm[3];  // 000A5C6E movaps [esp+0x20], xmm3
        c.eax = c.esp + 0x20u;  // 000A5C73 lea eax, [esp+0x20]
        goto loc_000A5C7E;  // 000A5C77 jmp 0x000A5C7E
    }
    c.eax = 0x7C9140u;  // 000A5C79 mov eax, 0x7C9140
loc_000A5C7E:
    c.esi = R32(c.eax);  // 000A5C7E mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 000A5C80 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000A5C84 mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000A5C87 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 000A5C8B mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A5C8E mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A5C91 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.esi);  // 000A5C95 mov [esp+0x18], esi
    c.xmm[1] = M128(c.esp + 0x10u);  // 000A5C99 movaps xmm1, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 000A5C9E movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 000A5CA1 shufps xmm3, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000A5CA5 mulps xmm2, xmm3
    M128(c.edx) = c.xmm[2];  // 000A5CA8 movups [edx], xmm2
    c.xmm[1] = M128(c.edx);  // 000A5CAB movaps xmm1, [edx]
    c.xmm[2] = c.xmm[0];  // 000A5CAE movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000A5CB1 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 000A5CB5 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000A5CB8 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000A5CBB shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[3]);  // 000A5CBF mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 000A5CC2 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000A5CC5 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 000A5CC8 shufps xmm1, xmm0, 0xC9
    M128(c.esp + 0x10u) = c.xmm[1];  // 000A5CCC movaps [esp+0x10], xmm1
    c.esi = R32(c.esp + 0x10u);  // 000A5CD1 mov esi, [esp+0x10]
    c.edx = c.ecx + 0x30u;  // 000A5CD5 lea edx, [ecx+0x30]
    c.eax = c.edx;  // 000A5CD8 mov eax, edx
    W32(c.eax, c.esi);  // 000A5CDA mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 000A5CDC mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 000A5CE0 mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 000A5CE3 mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 000A5CE7 mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 000A5CEA mov esi, [esp+0x1C]
    W32(c.eax + 0xCu, c.esi);  // 000A5CEE mov [eax+0x0C], esi
    c.xmm[1] = M128(c.edx);  // 000A5CF1 movaps xmm1, [edx]
    c.xmm[0] = c.xmm[1];  // 000A5CF4 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A5CF7 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A5CFA movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000A5CFD movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000A5D00 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000A5D04 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A5D08 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A5D0C addss xmm0, xmm2
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A5D10 movaps [esp+0x20], xmm0
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 000A5D15 movss xmm2, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 000A5D1E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A5D22 jnp 0x000A5D72
        c.xmm[2] = M128(0x7C90C0u);  // 000A5D24 movaps xmm2, [0x007C90C0]
        c.xmm[3] = M128(0x7C9110u);  // 000A5D2B movaps xmm3, [0x007C9110]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A5D32 andnps xmm2, xmm0
        M128(c.esp + 0x10u) = c.xmm[2];  // 000A5D35 movaps [esp+0x10], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A5D3A rsqrtss xmm0, xmm2
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A5D3E movss [esp+0x10], xmm0
        c.xmm[0] = M128(c.esp + 0x10u);  // 000A5D44 movaps xmm0, [esp+0x10]
        c.xmm[4] = c.xmm[0];  // 000A5D49 movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000A5D4C mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000A5D50 mulss xmm4, xmm2
        c.xmm[2] = M128(0x7C9100u);  // 000A5D54 movaps xmm2, [0x007C9100]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000A5D5B subss xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000A5D5F mulss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A5D63 mulss xmm2, xmm3
        M128(c.esp + 0x20u) = c.xmm[2];  // 000A5D67 movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 000A5D6C lea eax, [esp+0x20]
        goto loc_000A5D77;  // 000A5D70 jmp 0x000A5D77
    }
    c.eax = 0x7C9140u;  // 000A5D72 mov eax, 0x7C9140
loc_000A5D77:
    c.esi = R32(c.eax);  // 000A5D77 mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 000A5D79 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000A5D7D mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000A5D80 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 000A5D84 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A5D87 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 000A5D8A mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 000A5D8E mov [esp+0x1C], eax
    c.xmm[0] = M128(c.esp + 0x10u);  // 000A5D92 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 000A5D97 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000A5D9A shufps xmm2, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[2]);  // 000A5D9E mulps xmm1, xmm2
    M128(c.edx) = c.xmm[1];  // 000A5DA1 movups [edx], xmm1
    c.eax = c.ecx;  // 000A5DA4 mov eax, ecx
    c.esi = Pop(c);  // 000A5DA6 pop esi
    c.esp = c.ebp;  // 000A5DA7 mov esp, ebp
    c.ebp = Pop(c);  // 000A5DA9 pop ebp
    return Ret(c, 0xC);  // 000A5DAA ret 0x0C
}

// FxDiscDomain_Generate (000A5DB0)
// a point on a disc domain (ecx: centre +0x10, axes +0x20 and +0x30, radius +0x1c): up to 100 tries of two random
// numbers (seed 0x909f6c as FxLineDomain_Generate, stored once at the end) each giving a coordinate in [-r, r)
// (through a 16-byte aligned local starting as 0x7c9120), until one lies within the radius; along the two axes from
// the centre into `out` with its fourth value kept. eax `out`, edx the tries
void FxDiscDomain_Generate(X86Context& c) {
    Push(c, c.ebp);  // 000A5DB0 push ebp
    c.ebp = c.esp;  // 000A5DB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5DB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000A5DB6 sub esp, 0x2C
    c.eax = R32(0x7C9120u);  // 000A5DB9 mov eax, [0x007C9120]
    LoadSS(c, 5, R32(c.ecx + 0x1Cu));  // 000A5DBE movss xmm5, dword ptr [ecx+0x1C]
    c.xmm[2] = X86Xmm{};  // 000A5DC3 xorps xmm2, xmm2
    LoadSS(c, 4, R32(c.ecx + 0x1Cu));  // 000A5DC6 movss xmm4, dword ptr [ecx+0x1C]
    LoadSS(c, 3, R32(0x83EB20u));  // 000A5DCB movss xmm3, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.eax);  // 000A5DD3 mov [esp+0x0C], eax
    c.eax = R32(0x7C9124u);  // 000A5DD7 mov eax, [0x007C9124]
    W32(c.esp + 0x10u, c.eax);  // 000A5DDC mov [esp+0x10], eax
    c.eax = R32(0x7C9128u);  // 000A5DE0 mov eax, [0x007C9128]
    W32(c.esp + 0x14u, c.eax);  // 000A5DE5 mov [esp+0x14], eax
    c.eax = R32(0x7C912Cu);  // 000A5DE9 mov eax, [0x007C912C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 000A5DEE subss xmm2, xmm5
    c.xmm[0] = c.xmm[2];  // 000A5DF2 movaps xmm0, xmm2
    c.xmm[1] = c.xmm[5];  // 000A5DF5 movaps xmm1, xmm5
    W32(c.esp + 0x18u, c.eax);  // 000A5DF8 mov [esp+0x18], eax
    c.eax = R32(0x909F6Cu);  // 000A5DFC mov eax, [0x00909F6C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A5E01 subss xmm1, xmm0
    Push(c, c.esi);  // 000A5E05 push esi
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[4].f[0]);  // 000A5E06 mulss xmm4, xmm4
    c.edx = 0u;  // 000A5E0A xor edx, edx
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A5E0C movss [esp+0x08], xmm1
    goto loc_000A5E20;  // 000A5E12 jmp 0x000A5E20
loc_000A5E14:
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 000A5E14 movss xmm1, dword ptr [esp+0x08]
    // 000A5E1A lea ebx, [ebx] (filler)
loc_000A5E20:
    c.esi = c.eax;  // 000A5E20 mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3E39B193u));  // 000A5E22 imul esi, esi, 0x3E39B193
    c.eax = 0x3039u;  // 000A5E28 mov eax, 0x3039
    c.eax = c.eax - c.esi;  // 000A5E2D sub eax, esi
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A5E2F and eax, 0x7FFFFFFF
    c.esi = c.eax;  // 000A5E34 mov esi, eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E39B193u));  // 000A5E36 imul eax, eax, 0x3E39B193
    c.esi = c.esi >> 8u;  // 000A5E3C shr esi, 0x08
    c.esi = c.esi | 0x3F800000u;  // 000A5E3F or esi, 0x3F800000
    W32(c.esp + 0xCu, c.esi);  // 000A5E45 mov [esp+0x0C], esi
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 000A5E49 movss xmm7, dword ptr [esp+0x0C]
    c.esi = 0x3039u;  // 000A5E4F mov esi, 0x3039
    c.esi = c.esi - c.eax;  // 000A5E54 sub esi, eax
    c.esi = c.esi & 0x7FFFFFFFu;  // 000A5E56 and esi, 0x7FFFFFFF
    c.xmm[0] = c.xmm[2];  // 000A5E5C movaps xmm0, xmm2
    c.eax = c.esi;  // 000A5E5F mov eax, esi
    c.esi = c.esi >> 8u;  // 000A5E61 shr esi, 0x08
    c.xmm[6] = c.xmm[5];  // 000A5E64 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 000A5E67 subss xmm6, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[3].f[0];  // 000A5E6B subss xmm7, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A5E6F mulss xmm6, xmm7
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A5E73 addss xmm6, xmm0
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 000A5E77 movss [esp+0x10], xmm6
    c.esi = c.esi | 0x3F800000u;  // 000A5E7D or esi, 0x3F800000
    W32(c.esp + 0xCu, c.esi);  // 000A5E83 mov [esp+0x0C], esi
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 000A5E87 movss xmm6, dword ptr [esp+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 000A5E8D subss xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 000A5E91 mulss xmm6, xmm1
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A5E95 addss xmm6, xmm0
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 000A5E99 movss [esp+0x14], xmm6
    c.xmm[1] = M128(c.esp + 0x10u);  // 000A5E9F movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 000A5EA4 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A5EA7 mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000A5EAA movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 000A5EAD movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000A5EB0 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000A5EB4 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A5EB8 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000A5EBC addss xmm0, xmm6
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A5EC0 movaps [esp+0x20], xmm0
    if (!(c.xmm[4].f[0] >= F(c.esp + 0x20u))) {  // 000A5ECA jnb 0x000A5ED6
        c.edx = c.edx + 1u;  // 000A5ECC inc edx
        if (int32_t(c.edx) < int32_t(0x64u)) goto loc_000A5E14;  // 000A5ED0 jl 0x000A5E14
    }
    W32(0x909F6Cu, c.eax);  // 000A5ED6 mov [0x00909F6C], eax
    c.eax = R32(c.ebp + 0xCu);  // 000A5EDB mov eax, [ebp+0x0C]
    c.xmm[0] = c.xmm[1];  // 000A5EDE movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x55u);  // 000A5EE1 shufps xmm0, xmm1, 0x55
    c.xmm[2] = c.xmm[0];  // 000A5EE5 movaps xmm2, xmm0
    c.xmm[0] = M128(c.ecx + 0x30u);  // 000A5EE8 movaps xmm0, [ecx+0x30]
    MulPs(c.xmm[0], c.xmm[2]);  // 000A5EEC mulps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 000A5EEF movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000A5EF2 shufps xmm2, xmm1, 0x00
    c.xmm[1] = M128(c.ecx + 0x20u);  // 000A5EF6 movaps xmm1, [ecx+0x20]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A5EFA mulps xmm1, xmm2
    c.xmm[2] = M128(c.ecx + 0x10u);  // 000A5EFD movups xmm2, [ecx+0x10]
    AddPs(c.xmm[2], c.xmm[1]);  // 000A5F01 addps xmm2, xmm1
    AddPs(c.xmm[2], c.xmm[0]);  // 000A5F04 addps xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A5F07 movss xmm0, dword ptr [eax+0x0C]
    M128(c.eax) = c.xmm[2];  // 000A5F0C movups [eax], xmm2
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A5F0F movss [eax+0x0C], xmm0
    c.esi = Pop(c);  // 000A5F14 pop esi
    c.esp = c.ebp;  // 000A5F15 mov esp, ebp
    c.ebp = Pop(c);  // 000A5F17 pop ebp
    return Ret(c, 0x8);  // 000A5F18 ret 0x08
}

// FxCircleDomain_Init (000A5F20)
// the domain in ecx; the centre, the normal and the radius on the stack (ret 0xc)
void FxCircleDomain_Init(X86Context& c) {
    Push(c, c.ebp);  // 000A5F20 push ebp
    c.ebp = c.esp;  // 000A5F21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A5F23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000A5F26 sub esp, 0x2C
    Push(c, c.esi);  // 000A5F29 push esi
    c.eax = R32(c.ebp + 0x8u);  // 000A5F2A mov eax, [ebp+0x08]
    c.xmm[4] = X86Xmm{};  // 000A5F2D xorps xmm4, xmm4
    W32(c.ecx, 0x7C93C0u);  // 000A5F30 mov dword ptr [ecx], 0x7C93C0
    c.xmm[0] = M128(c.eax);  // 000A5F36 movaps xmm0, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 000A5F39 mov eax, [ebp+0x0C]
    c.edx = c.esp + 0x10u;  // 000A5F3C lea edx, [esp+0x10]
    M128(c.edx) = c.xmm[0];  // 000A5F40 movups [edx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000A5F43 movss xmm0, dword ptr [esp+0x10]
    W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 000A5F49 movss [ecx+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000A5F4E movss xmm0, dword ptr [esp+0x14]
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 000A5F54 movss [ecx+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000A5F59 movss xmm0, dword ptr [esp+0x18]
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 000A5F5F movss [ecx+0x18], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 000A5F64 movss xmm0, dword ptr [ebp+0x10]
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 000A5F69 movss [ecx+0x1C], xmm0
    c.xmm[0] = M128(c.eax);  // 000A5F6E movaps xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 000A5F71 movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[0]);  // 000A5F74 mulps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 000A5F77 movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000A5F7A movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000A5F7D shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000A5F81 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A5F85 addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A5F89 addss xmm1, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 000A5F8D movaps [esp+0x10], xmm1
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000A5F92 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 000A5F9B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A5F9F jnp 0x000A5FEF
        c.xmm[2] = M128(0x7C90C0u);  // 000A5FA1 movaps xmm2, [0x007C90C0]
        c.xmm[3] = M128(0x7C9110u);  // 000A5FA8 movaps xmm3, [0x007C9110]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A5FAF andnps xmm2, xmm1
        M128(c.esp + 0x10u) = c.xmm[2];  // 000A5FB2 movaps [esp+0x10], xmm2
        { float a = c.xmm[1].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000A5FB7 rsqrtss xmm1, xmm2
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A5FBB movss [esp+0x10], xmm1
        c.xmm[1] = M128(c.esp + 0x10u);  // 000A5FC1 movaps xmm1, [esp+0x10]
        c.xmm[5] = c.xmm[1];  // 000A5FC6 movaps xmm5, xmm1
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 000A5FC9 mulss xmm5, xmm1
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 000A5FCD mulss xmm5, xmm2
        c.xmm[2] = M128(0x7C9100u);  // 000A5FD1 movaps xmm2, [0x007C9100]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 000A5FD8 subss xmm2, xmm5
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000A5FDC mulss xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A5FE0 mulss xmm2, xmm3
        M128(c.esp + 0x20u) = c.xmm[2];  // 000A5FE4 movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 000A5FE9 lea eax, [esp+0x20]
        goto loc_000A5FF4;  // 000A5FED jmp 0x000A5FF4
    }
    c.eax = 0x7C9140u;  // 000A5FEF mov eax, 0x7C9140
loc_000A5FF4:
    c.edx = R32(c.eax);  // 000A5FF4 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000A5FF6 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000A5FFA mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000A5FFD mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000A6001 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A6004 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A6007 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 000A600B mov [esp+0x18], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 000A600F movaps xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 000A6014 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000A6017 shufps xmm2, xmm1, 0x00
    c.xmm[1] = M128(0x7C92B0u);  // 000A601B movaps xmm1, [0x007C92B0]
    MulPs(c.xmm[0], c.xmm[2]);  // 000A6022 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A6025 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC6u);  // 000A6028 shufps xmm2, xmm0, 0xC6
    MulPs(c.xmm[2], c.xmm[1]);  // 000A602C mulps xmm2, xmm1
    M128(c.esp + 0x10u) = c.xmm[2];  // 000A602F movaps [esp+0x10], xmm2
    c.esi = R32(c.esp + 0x10u);  // 000A6034 mov esi, [esp+0x10]
    c.edx = c.ecx + 0x20u;  // 000A6038 lea edx, [ecx+0x20]
    c.eax = c.edx;  // 000A603B mov eax, edx
    W32(c.eax, c.esi);  // 000A603D mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 000A603F mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 000A6043 mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 000A6046 mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 000A604A mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 000A604D mov esi, [esp+0x1C]
    W32(c.eax + 0xCu, c.esi);  // 000A6051 mov [eax+0x0C], esi
    c.xmm[1] = M128(c.edx);  // 000A6054 movaps xmm1, [edx]
    MulPs(c.xmm[1], c.xmm[1]);  // 000A6057 mulps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 000A605A movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000A605D movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000A6060 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000A6064 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A6068 addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A606C addss xmm1, xmm2
    M128(c.esp + 0x20u) = c.xmm[1];  // 000A6070 movaps [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x83ECA0u));  // 000A6075 movss xmm1, dword ptr [0x0083ECA0]
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 000A6082 jbe 0x000A6098
        c.xmm[1] = M128(0x7C92C0u);  // 000A6084 movaps xmm1, [0x007C92C0]
        c.xmm[2] = c.xmm[0];  // 000A608B movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xE1u);  // 000A608E shufps xmm2, xmm0, 0xE1
        MulPs(c.xmm[2], c.xmm[1]);  // 000A6092 mulps xmm2, xmm1
        M128(c.edx) = c.xmm[2];  // 000A6095 movups [edx], xmm2
    }
    c.xmm[2] = M128(c.edx);  // 000A6098 movaps xmm2, [edx]
    c.xmm[1] = c.xmm[2];  // 000A609B movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[2]);  // 000A609E mulps xmm1, xmm2
    c.xmm[3] = c.xmm[1];  // 000A60A1 movaps xmm3, xmm1
    c.xmm[5] = c.xmm[1];  // 000A60A4 movaps xmm5, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000A60A7 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 000A60AB shufps xmm5, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000A60AF addss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A60B3 addss xmm1, xmm3
    M128(c.esp + 0x20u) = c.xmm[1];  // 000A60B7 movaps [esp+0x20], xmm1
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 000A60BC movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[4].f[0]));  // 000A60C5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A60C9 jnp 0x000A6119
        c.xmm[3] = M128(0x7C90C0u);  // 000A60CB movaps xmm3, [0x007C90C0]
        c.xmm[5] = M128(0x7C9110u);  // 000A60D2 movaps xmm5, [0x007C9110]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A60D9 andnps xmm3, xmm1
        M128(c.esp + 0x10u) = c.xmm[3];  // 000A60DC movaps [esp+0x10], xmm3
        { float a = c.xmm[1].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000A60E1 rsqrtss xmm1, xmm3
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A60E5 movss [esp+0x10], xmm1
        c.xmm[1] = M128(c.esp + 0x10u);  // 000A60EB movaps xmm1, [esp+0x10]
        c.xmm[6] = c.xmm[1];  // 000A60F0 movaps xmm6, xmm1
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 000A60F3 mulss xmm6, xmm1
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000A60F7 mulss xmm6, xmm3
        c.xmm[3] = M128(0x7C9100u);  // 000A60FB movaps xmm3, [0x007C9100]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000A6102 subss xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000A6106 mulss xmm3, xmm1
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 000A610A mulss xmm3, xmm5
        M128(c.esp + 0x20u) = c.xmm[3];  // 000A610E movaps [esp+0x20], xmm3
        c.eax = c.esp + 0x20u;  // 000A6113 lea eax, [esp+0x20]
        goto loc_000A611E;  // 000A6117 jmp 0x000A611E
    }
    c.eax = 0x7C9140u;  // 000A6119 mov eax, 0x7C9140
loc_000A611E:
    c.esi = R32(c.eax);  // 000A611E mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 000A6120 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000A6124 mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000A6127 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 000A612B mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A612E mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A6131 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.esi);  // 000A6135 mov [esp+0x18], esi
    c.xmm[1] = M128(c.esp + 0x10u);  // 000A6139 movaps xmm1, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 000A613E movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 000A6141 shufps xmm3, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000A6145 mulps xmm2, xmm3
    M128(c.edx) = c.xmm[2];  // 000A6148 movups [edx], xmm2
    c.xmm[1] = M128(c.edx);  // 000A614B movaps xmm1, [edx]
    c.xmm[2] = c.xmm[0];  // 000A614E movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000A6151 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 000A6155 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000A6158 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000A615B shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[3]);  // 000A615F mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 000A6162 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000A6165 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 000A6168 shufps xmm1, xmm0, 0xC9
    M128(c.esp + 0x10u) = c.xmm[1];  // 000A616C movaps [esp+0x10], xmm1
    c.esi = R32(c.esp + 0x10u);  // 000A6171 mov esi, [esp+0x10]
    c.edx = c.ecx + 0x30u;  // 000A6175 lea edx, [ecx+0x30]
    c.eax = c.edx;  // 000A6178 mov eax, edx
    W32(c.eax, c.esi);  // 000A617A mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 000A617C mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 000A6180 mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 000A6183 mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 000A6187 mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 000A618A mov esi, [esp+0x1C]
    W32(c.eax + 0xCu, c.esi);  // 000A618E mov [eax+0x0C], esi
    c.xmm[1] = M128(c.edx);  // 000A6191 movaps xmm1, [edx]
    c.xmm[0] = c.xmm[1];  // 000A6194 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A6197 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A619A movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000A619D movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000A61A0 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000A61A4 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A61A8 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A61AC addss xmm0, xmm2
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A61B0 movaps [esp+0x20], xmm0
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 000A61B5 movss xmm2, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 000A61BE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A61C2 jnp 0x000A6212
        c.xmm[2] = M128(0x7C90C0u);  // 000A61C4 movaps xmm2, [0x007C90C0]
        c.xmm[3] = M128(0x7C9110u);  // 000A61CB movaps xmm3, [0x007C9110]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A61D2 andnps xmm2, xmm0
        M128(c.esp + 0x10u) = c.xmm[2];  // 000A61D5 movaps [esp+0x10], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A61DA rsqrtss xmm0, xmm2
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A61DE movss [esp+0x10], xmm0
        c.xmm[0] = M128(c.esp + 0x10u);  // 000A61E4 movaps xmm0, [esp+0x10]
        c.xmm[4] = c.xmm[0];  // 000A61E9 movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000A61EC mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000A61F0 mulss xmm4, xmm2
        c.xmm[2] = M128(0x7C9100u);  // 000A61F4 movaps xmm2, [0x007C9100]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000A61FB subss xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000A61FF mulss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A6203 mulss xmm2, xmm3
        M128(c.esp + 0x20u) = c.xmm[2];  // 000A6207 movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 000A620C lea eax, [esp+0x20]
        goto loc_000A6217;  // 000A6210 jmp 0x000A6217
    }
    c.eax = 0x7C9140u;  // 000A6212 mov eax, 0x7C9140
loc_000A6217:
    c.esi = R32(c.eax);  // 000A6217 mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 000A6219 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 000A621D mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000A6220 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 000A6224 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A6227 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 000A622A mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 000A622E mov [esp+0x1C], eax
    c.xmm[0] = M128(c.esp + 0x10u);  // 000A6232 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 000A6237 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000A623A shufps xmm2, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[2]);  // 000A623E mulps xmm1, xmm2
    M128(c.edx) = c.xmm[1];  // 000A6241 movups [edx], xmm1
    c.eax = c.ecx;  // 000A6244 mov eax, ecx
    c.esi = Pop(c);  // 000A6246 pop esi
    c.esp = c.ebp;  // 000A6247 mov esp, ebp
    c.ebp = Pop(c);  // 000A6249 pop ebp
    return Ret(c, 0xC);  // 000A624A ret 0x0C
}

// FxCircleDomain_Generate (000A6250)
// a point on a circle domain (ecx: centre +0x10, axes +0x20 and +0x30, radius +0x1c): an angle from a random number
// (seed 0x909f6c as FxLineDomain_Generate; its float through a 16-byte aligned local, less 1, times 0x83edac) plus
// the lane offsets 0x7c9290, the sine series of the code (0x7c90c0 to 0x7c9260, 0x8bbc80) on all four lanes, times
// the radius, lanes 0 and 1 along the two axes from the centre; into `out` with its fourth value kept. eax `out`
void FxCircleDomain_Generate(X86Context& c) {
    Push(c, c.ebp);  // 000A6250 push ebp
    c.ebp = c.esp;  // 000A6251 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A6253 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000A6256 sub esp, 0x10
    c.edx = R32(0x909F6Cu);  // 000A6259 mov edx, [0x00909F6C]
    c.xmm[1] = M128(0x7C9290u);  // 000A625F movaps xmm1, [0x007C9290]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E39B193u));  // 000A6266 imul edx, edx, 0x3E39B193
    c.xmm[3] = M128(0x8BBC80u);  // 000A626C movaps xmm3, [0x008BBC80]
    c.eax = 0x3039u;  // 000A6273 mov eax, 0x3039
    c.eax = c.eax - c.edx;  // 000A6278 sub eax, edx
    c.eax = c.eax & 0x7FFFFFFFu;  // 000A627A and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 000A627F mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 000A6284 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 000A6287 or eax, 0x3F800000
    W32(c.esp + 0xCu, c.eax);  // 000A628C mov [esp+0x0C], eax
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A6290 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 000A6296 subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDACu));  // 000A629E mulss xmm0, [0x0083EDAC]
    c.xmm[5] = M128(0x7C9260u);  // 000A62A6 movaps xmm5, [0x007C9260]
    c.eax = R32(c.ebp + 0xCu);  // 000A62AD mov eax, [ebp+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000A62B0 shufps xmm0, xmm0, 0x00
    AddPs(c.xmm[0], c.xmm[1]);  // 000A62B4 addps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000A62B7 movaps xmm1, xmm0
    c.xmm[0] = M128(0x7C90C0u);  // 000A62BA movaps xmm0, [0x007C90C0]
    c.xmm[2] = c.xmm[0];  // 000A62C1 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A62C4 andnps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000A62C7 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000A62CA xorps xmm1, xmm2
    c.xmm[2] = M128(0x7C91F0u);  // 000A62CD movaps xmm2, [0x007C91F0]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A62D4 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 000A62D7 movaps xmm2, xmm1
    SubPs(c.xmm[2], c.xmm[3]);  // 000A62DA subps xmm2, xmm3
    AddPs(c.xmm[2], c.xmm[3]);  // 000A62DD addps xmm2, xmm3
    c.xmm[3] = M128(0x7C9200u);  // 000A62E0 movaps xmm3, [0x007C9200]
    SubPs(c.xmm[2], c.xmm[1]);  // 000A62E7 subps xmm2, xmm1
    c.xmm[1] = M128(0x7C9210u);  // 000A62EA movaps xmm1, [0x007C9210]
    SubPs(c.xmm[2], c.xmm[3]);  // 000A62F1 subps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 000A62F4 andnps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 000A62F7 subps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A62FA movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[0]);  // 000A62FD mulps xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 000A6300 movaps xmm3, xmm2
    MulPs(c.xmm[3], c.xmm[2]);  // 000A6303 mulps xmm3, xmm2
    c.xmm[1] = c.xmm[0];  // 000A6306 movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[2]);  // 000A6309 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000A630C movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 000A630F mulps xmm2, xmm3
    c.xmm[4] = c.xmm[2];  // 000A6312 movaps xmm4, xmm2
    c.xmm[6] = c.xmm[1];  // 000A6315 movaps xmm6, xmm1
    MulPs(c.xmm[4], c.xmm[3]);  // 000A6318 mulps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 000A631B mulps xmm4, xmm5
    c.xmm[5] = M128(0x7C9250u);  // 000A631E movaps xmm5, [0x007C9250]
    MulPs(c.xmm[6], c.xmm[3]);  // 000A6325 mulps xmm6, xmm3
    c.xmm[3] = M128(0x7C9240u);  // 000A6328 movaps xmm3, [0x007C9240]
    MulPs(c.xmm[2], c.xmm[3]);  // 000A632F mulps xmm2, xmm3
    MulPs(c.xmm[6], c.xmm[5]);  // 000A6332 mulps xmm6, xmm5
    AddPs(c.xmm[4], c.xmm[6]);  // 000A6335 addps xmm4, xmm6
    AddPs(c.xmm[4], c.xmm[2]);  // 000A6338 addps xmm4, xmm2
    c.xmm[2] = M128(0x7C9230u);  // 000A633B movaps xmm2, [0x007C9230]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A6342 mulps xmm1, xmm2
    c.xmm[2] = M128(0x7C9220u);  // 000A6345 movaps xmm2, [0x007C9220]
    MulPs(c.xmm[0], c.xmm[2]);  // 000A634C mulps xmm0, xmm2
    AddPs(c.xmm[4], c.xmm[1]);  // 000A634F addps xmm4, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 000A6352 movss xmm1, dword ptr [ecx+0x1C]
    AddPs(c.xmm[4], c.xmm[0]);  // 000A6357 addps xmm4, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A635A shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[4];  // 000A635E movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[1]);  // 000A6361 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000A6364 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 000A6367 shufps xmm1, xmm0, 0x55
    c.xmm[2] = c.xmm[1];  // 000A636B movaps xmm2, xmm1
    c.xmm[1] = M128(c.ecx + 0x30u);  // 000A636E movaps xmm1, [ecx+0x30]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A6372 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000A6375 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000A6378 shufps xmm2, xmm0, 0x00
    c.xmm[0] = M128(c.ecx + 0x20u);  // 000A637C movaps xmm0, [ecx+0x20]
    MulPs(c.xmm[0], c.xmm[2]);  // 000A6380 mulps xmm0, xmm2
    c.xmm[2] = M128(c.ecx + 0x10u);  // 000A6383 movups xmm2, [ecx+0x10]
    AddPs(c.xmm[2], c.xmm[0]);  // 000A6387 addps xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A638A movss xmm0, dword ptr [eax+0x0C]
    AddPs(c.xmm[2], c.xmm[1]);  // 000A638F addps xmm2, xmm1
    M128(c.eax) = c.xmm[2];  // 000A6392 movups [eax], xmm2
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 000A6395 movss [eax+0x0C], xmm0
    c.esp = c.ebp;  // 000A639A mov esp, ebp
    c.ebp = Pop(c);  // 000A639C pop ebp
    return Ret(c, 0x8);  // 000A639D ret 0x08
}

// FxOp_Draw (000A8DA0)
// an op's draw: the op (ecx) kept in a local whose address is passed on in ecx to the op kind's draw; ecx what that
// local holds afterwards, eax what the draw leaves
void FxOp_Draw(X86Context& c) {
    Push(c, c.ecx);  // 000A8DA0 push ecx
    W32(c.esp, c.ecx);  // 000A8DA1 mov [esp], ecx
    c.ecx = c.esp;  // 000A8DA4 lea ecx, [esp]
    CallAt(c, 0x000A8DB0, 0x000A8DAC);  // 000A8DA7 call 0x000A8DB0
    c.ecx = Pop(c);  // 000A8DAC pop ecx
    return Ret(c);  // 000A8DAD ret
}

// FxOp_Draw_000AB8E0 (000AB8E0)
// an op's draw: the op (ecx) kept in a local whose address is passed on in ecx to the op kind's draw; ecx what that
// local holds afterwards, eax what the draw leaves
void FxOp_Draw_000AB8E0(X86Context& c) {
    Push(c, c.ecx);  // 000AB8E0 push ecx
    W32(c.esp, c.ecx);  // 000AB8E1 mov [esp], ecx
    c.ecx = c.esp;  // 000AB8E4 lea ecx, [esp]
    CallAt(c, 0x000AB8F0, 0x000AB8EC);  // 000AB8E7 call 0x000AB8F0
    c.ecx = Pop(c);  // 000AB8EC pop ecx
    return Ret(c);  // 000AB8ED ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00099CE0) { decomp::exact::FxRenderer_NewOp53(ctx); }
DECOMP_FUNC(00099F90) { decomp::exact::FxRenderer_NewOpGrid(ctx); }
DECOMP_FUNC(0009A2A0) { decomp::exact::FxRange_New(ctx); }
DECOMP_FUNC(0009A2F0) { decomp::exact::FxVectorRange_New(ctx); }
DECOMP_FUNC(0009A3D0) { decomp::exact::FxConst_New(ctx); }
DECOMP_FUNC(0009A400) { decomp::exact::FxConstVector_New(ctx); }
DECOMP_FUNC(0009A470) { decomp::exact::FxRange_New_0009A470(ctx); }
DECOMP_FUNC(0009A4C0) { decomp::exact::FxVectorRange_New_0009A4C0(ctx); }
DECOMP_FUNC(0009A850) { decomp::exact::FxRenderer_NewOpd5(ctx); }
DECOMP_FUNC(0009AB00) { decomp::exact::FxRenderer_NewOpdd(ctx); }
DECOMP_FUNC(0009ADB0) { decomp::exact::FxRenderer_NewOp15b(ctx); }
DECOMP_FUNC(0009B0A0) { decomp::exact::FxRenderer_NewOp9d5(ctx); }
DECOMP_FUNC(0009B390) { decomp::exact::FxRenderer_NewOp1dd(ctx); }
DECOMP_FUNC(0009B680) { decomp::exact::Func_0009B680(ctx); }
DECOMP_FUNC(0009B690) { decomp::exact::Func_0009B690(ctx); }
DECOMP_FUNC(0009B6A0) { decomp::exact::Func_0009B6A0(ctx); }
DECOMP_FUNC(0009B6B0) { decomp::exact::Func_0009B6B0(ctx); }
DECOMP_FUNC(0009B6E0) { decomp::exact::FxPool_Init(ctx); }
DECOMP_FUNC(0009B810) { decomp::exact::FxPool_SlotAddress(ctx); }
DECOMP_FUNC(0009B960) { decomp::exact::FxNop_9B960(ctx); }
DECOMP_FUNC(0009BC50) { decomp::exact::FxPools_Release(ctx); }
DECOMP_FUNC(0009BD80) { decomp::exact::FxPools_ResetStats(ctx); }
DECOMP_FUNC(0009BEA0) { decomp::exact::FxPools_ReleaseGlobal(ctx); }
DECOMP_FUNC(0009C070) { decomp::exact::FX_InitParticleLibrary(ctx); }
DECOMP_FUNC(000A53D0) { decomp::exact::FxSphereDomain_Generate(ctx); }
DECOMP_FUNC(000A5710) { decomp::exact::FxZHemisphereDomain_Generate(ctx); }
DECOMP_FUNC(000A5A80) { decomp::exact::FxDiscDomain_Init(ctx); }
DECOMP_FUNC(000A5DB0) { decomp::exact::FxDiscDomain_Generate(ctx); }
DECOMP_FUNC(000A5F20) { decomp::exact::FxCircleDomain_Init(ctx); }
DECOMP_FUNC(000A6250) { decomp::exact::FxCircleDomain_Generate(ctx); }
DECOMP_FUNC(000A8DA0) { decomp::exact::FxOp_Draw(ctx); }
DECOMP_FUNC(000AB8E0) { decomp::exact::FxOp_Draw_000AB8E0(ctx); }
