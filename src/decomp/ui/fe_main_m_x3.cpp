// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Func_000D1850 (000D1850): not in the symbol list
void Func_000D1850(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 000D1850 sub esp, 0x80
    c.ecx = R32(c.esp + 0x84u);  // 000D1856 mov ecx, [esp+0x84]
    Push(c, 0x3Fu);  // 000D185D push 0x3F
    c.eax = c.esp + 0x4u;  // 000D185F lea eax, [esp+0x04]
    Push(c, c.eax);  // 000D1863 push eax
    Push(c, 0xFFFFFFFFu);  // 000D1864 push 0xFFFFFFFF
    Push(c, c.ecx);  // 000D1866 push ecx
    Push(c, 0x0u);  // 000D1867 push 0x00
    Push(c, 0x0u);  // 000D1869 push 0x00
    W16(c.esp + 0x18u, uint16_t(0x0u));  // 000D186B mov word ptr [esp+0x18], 0x00
    CallAt(c, 0x001E96A4, 0x000D1877);  // 000D1872 call 0x001E96A4
    SetLow8(c.edx, uint32_t(R8(0x8C02D4u)));  // 000D1877 mov dl, byte ptr [0x008C02D4]
    c.eax = c.esp;  // 000D187D lea eax, [esp]
    Push(c, c.eax);  // 000D1880 push eax
    Push(c, 0x8C02D8u);  // 000D1881 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.edx & 0xFF)));  // 000D1886 mov byte ptr [0x008C02D8], dl
    CallAt(c, 0x001E921F, 0x000D1891);  // 000D188C call 0x001E921F
    if (int32_t(c.eax) <= int32_t(0x70u)) {  // 000D1894 jnle 0x000D18C2
        if (c.eax != 0x70u) {  // 000D1896 jz 0x000D18B6
            if (c.eax != 0) {  // 000D189A jz 0x000D18AD
                if (c.eax != 0x55u) goto loc_000D18C9;  // 000D189F jnz 0x000D18C9
                c.eax = 0xFFFFFFEFu;  // 000D18A1 mov eax, 0xFFFFFFEF
                c.esp = c.esp + 0x80u;  // 000D18A6 add esp, 0x80
                return Ret(c);  // 000D18AC ret
            }
            c.eax = 0u;  // 000D18AD xor eax, eax
            c.esp = c.esp + 0x80u;  // 000D18AF add esp, 0x80
            return Ret(c);  // 000D18B5 ret
        }
        c.eax = 0xFFFFFFFDu;  // 000D18B6 mov eax, 0xFFFFFFFD
        c.esp = c.esp + 0x80u;  // 000D18BB add esp, 0x80
        return Ret(c);  // 000D18C1 ret
    }
    if (c.eax == 0x48Fu) goto loc_000D18D3;  // 000D18C7 jz 0x000D18D3
loc_000D18C9:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D18C9 or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x80u;  // 000D18CC add esp, 0x80
    return Ret(c);  // 000D18D2 ret
loc_000D18D3:
    c.eax = 0xFFFFFFF6u;  // 000D18D3 mov eax, 0xFFFFFFF6
    c.esp = c.esp + 0x80u;  // 000D18D8 add esp, 0x80
    return Ret(c);  // 000D18DE ret
}

// Func_0030C220 (0030C220): not in the symbol list
void Func_0030C220(X86Context& c) {
    Push(c, 0xCu);  // 0030C220 push 0x0C
    Push(c, c.eax);  // 0030C222 push eax
    c.ecx = c.esi + 0x11D0u;  // 0030C223 lea ecx, [esi+0x11D0]
    Push(c, c.ecx);  // 0030C229 push ecx
    CallAt(c, 0x001EED80, 0x0030C22F);  // 0030C22A call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0030C22F add esp, 0x0C
    W8(c.esi + 0x11DBu, uint8_t(0x0u));  // 0030C232 mov byte ptr [esi+0x11DB], 0x00
    return Ret(c);  // 0030C239 ret
}

// Func_0030FC70 (0030FC70): not in the symbol list
void Func_0030FC70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x988C58u)));  // 0030FC70 mov al, byte ptr [0x00988C58]
    if ((c.eax & 0xFF) != 0) {  // 0030FC77 jz 0x0030FC87
        Push(c, 0x988C58u);  // 0030FC79 push 0x988C58
        CallAt(c, 0x001FA3D5, 0x0030FC83);  // 0030FC7E call 0x001FA3D5
        c.esp = c.esp + 0x4u;  // 0030FC83 add esp, 0x04
        return Ret(c);  // 0030FC86 ret
    }
    c.eax = 0x82D7F8u;  // 0030FC87 mov eax, 0x82D7F8
    return Ret(c);  // 0030FC8C ret
}

// Func_00315950 (00315950): not in the symbol list
void Func_00315950(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00315950 mov eax, [esp+0x04]
    c.eax = c.eax >> 16u;  // 00315954 shr eax, 0x10
    c.ecx = ((c.eax >> 8) & 0xFF);  // 00315957 movzx ecx, ah
    Push(c, c.ecx);  // 0031595A push ecx
    c.ecx = R32(c.esp + 0x8u);  // 0031595B mov ecx, [esp+0x08]
    c.edx = (c.ecx & 0xFF);  // 0031595F movzx edx, cl
    Push(c, c.edx);  // 00315962 push edx
    c.ecx = ((c.ecx >> 8) & 0xFF);  // 00315963 movzx ecx, ch
    Push(c, c.ecx);  // 00315966 push ecx
    c.edx = (c.eax & 0xFF);  // 00315967 movzx edx, al
    Push(c, c.edx);  // 0031596A push edx
    Push(c, 0x82D7C0u);  // 0031596B push 0x82D7C0
    Push(c, 0xDu);  // 00315970 push 0x0D
    Push(c, c.esi);  // 00315972 push esi
    CallAt(c, 0x001EEBFF, 0x00315978);  // 00315973 call 0x001EEBFF
    c.esp = c.esp + 0x1Cu;  // 00315978 add esp, 0x1C
    c.eax = 0u;  // 0031597B xor eax, eax
    // 0031597D lea ecx, [ecx] (filler)
loc_00315980:
    if (uint32_t(R8(c.eax + c.esi * 1)) == 0x20u) {  // 00315984 jnz 0x0031598A
        W8(c.eax + c.esi * 1, uint8_t(0x30u));  // 00315986 mov byte ptr [eax+esi*1], 0x30
    }
    c.eax = c.eax + 1u;  // 0031598A inc eax
    if (int32_t(c.eax) < int32_t(0xDu)) goto loc_00315980;  // 0031598E jl 0x00315980
    return Ret(c);  // 00315990 ret
}

// Func_00322540 (00322540): not in the symbol list
void Func_00322540(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xA4u;  // 00322540 sub esp, 0xA4
    Push(c, c.ebx);  // 00322546 push ebx
    Push(c, c.ebp);  // 00322547 push ebp
    c.ebp = R32(c.esp + 0xB0u);  // 00322548 mov ebp, [esp+0xB0]
    Push(c, c.esi);  // 0032254F push esi
    Push(c, c.edi);  // 00322550 push edi
    Push(c, 0x34u);  // 00322551 push 0x34
    CallAt(c, 0x00042C10, 0x00322558);  // 00322553 call 0x00042C10
    c.edx = c.eax;  // 00322558 mov edx, eax
    c.esp = c.esp + 0x4u;  // 0032255A add esp, 0x04
    if (c.edx != 0) {  // 0032255F jz 0x0032256E
        c.ecx = 0xDu;  // 00322561 mov ecx, 0x0D
        c.eax = 0u;  // 00322566 xor eax, eax
        c.edi = c.edx;  // 00322568 mov edi, edx
        x86_rep_stos(c, kernel::g_base, 4);  // 0032256A rep stosd
        goto loc_00322570;  // 0032256C jmp 0x00322570
    }
    c.edx = 0u;  // 0032256E xor edx, edx
loc_00322570:
    LoadSS(c, 0, R32(c.esp + 0xBCu));  // 00322570 movss xmm0, dword ptr [esp+0xBC]
    W32(c.ebp + 0x2Cu, c.edx);  // 00322579 mov [ebp+0x2C], edx
    W32(c.edx, c.xmm[0].u[0]);  // 0032257C movss [edx], xmm0
    c.eax = R32(c.ebp + 0x2Cu);  // 00322580 mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 00322583 movss xmm0, dword ptr [esp+0xC0]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032258C movss [eax+0x04], xmm0
    c.ecx = R32(c.ebp + 0x2Cu);  // 00322591 mov ecx, [ebp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0xC8u));  // 00322594 movss xmm0, dword ptr [esp+0xC8]
    c.xmm[5] = X86Xmm{};  // 0032259D xorps xmm5, xmm5
    LoadSS(c, 2, R32(0x83EDACu));  // 003225A0 movss xmm2, dword ptr [0x0083EDAC]
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 003225A8 movss [ecx+0x18], xmm0
    c.edx = R32(c.ebp + 0x2Cu);  // 003225AD mov edx, [ebp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0xCCu));  // 003225B0 movss xmm0, dword ptr [esp+0xCC]
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);  // 003225B9 movss [edx+0x1C], xmm0
    c.eax = R32(c.ebp + 0x2Cu);  // 003225BE mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 003225C1 movss xmm0, dword ptr [esp+0xD4]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 003225CA movss [eax+0x10], xmm0
    c.ecx = R32(c.ebp + 0x2Cu);  // 003225CF mov ecx, [ebp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 003225D2 movss xmm0, dword ptr [esp+0xD8]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xDCu)));  // 003225DB mov al, byte ptr [esp+0xDC]
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 003225E2 movss [ecx+0x14], xmm0
    c.edx = R32(c.ebp + 0x2Cu);  // 003225E7 mov edx, [ebp+0x2C]
    W8(c.edx + 0x30u, uint8_t((c.eax & 0xFF)));  // 003225EA mov byte ptr [edx+0x30], al
    c.ecx = R32(c.ebp + 0x2Cu);  // 003225ED mov ecx, [ebp+0x2C]
    if (!(c.xmm[5].f[0] > F(c.ecx + 0x14u))) goto loc_0032261A;  // 003225F4 jbe 0x0032261A
    goto loc_00322600;  // 003225F6 jmp 0x00322600
loc_00322600:
    c.eax = R32(c.ebp + 0x2Cu);  // 00322600 mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 00322603 movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00322608 addss xmm0, xmm2
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0032260C movss [eax+0x14], xmm0
    c.edx = R32(c.ebp + 0x2Cu);  // 00322611 mov edx, [ebp+0x2C]
    if (c.xmm[5].f[0] > F(c.edx + 0x14u)) goto loc_00322600;  // 00322618 jnbe 0x00322600
loc_0032261A:
    c.eax = R32(c.ebp + 0x2Cu);  // 0032261A mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 0032261D movss xmm0, dword ptr [eax+0x14]
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_0032264E;  // 00322625 jb 0x0032264E
    goto loc_00322630;  // 00322627 jmp 0x00322630
loc_00322630:
    c.eax = R32(c.ebp + 0x2Cu);  // 00322630 mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 00322633 movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00322638 subss xmm0, xmm2
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0032263C movss [eax+0x14], xmm0
    c.ecx = R32(c.ebp + 0x2Cu);  // 00322641 mov ecx, [ebp+0x2C]
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00322644 movss xmm0, dword ptr [ecx+0x14]
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) goto loc_00322630;  // 0032264C jnb 0x00322630
loc_0032264E:
    c.ecx = R32(c.ebp + 0x2Cu);  // 0032264E mov ecx, [ebp+0x2C]
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00322651 movss xmm0, dword ptr [ecx+0x14]
    LoadSS(c, 3, R32(0x83EC70u));  // 00322656 movss xmm3, dword ptr [0x0083EC70]
    LoadSS(c, 4, R32(0x83EB4Cu));  // 0032265E movss xmm4, dword ptr [0x0083EB4C]
    LoadSS(c, 6, R32(0x83EC6Cu));  // 00322666 movss xmm6, dword ptr [0x0083EC6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0032266E mulss xmm0, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00322672 cvttss2si eax, xmm0
    c.edx = c.eax + 0x1u;  // 00322676 lea edx, [eax+0x01]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00322679 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0032267D subss xmm1, xmm0
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_0032268D;  // 00322684 jbe 0x0032268D
    if (!(c.xmm[1].f[0] > c.xmm[6].f[0])) goto loc_0032268D;  // 00322689 jbe 0x0032268D
    c.eax = c.edx;  // 0032268B mov eax, edx
loc_0032268D:
    W32(c.ecx + 0x2Cu, c.eax);  // 0032268D mov [ecx+0x2C], eax
    c.eax = R32(c.ebp + 0x2Cu);  // 00322690 mov eax, [ebp+0x2C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x30u)));  // 00322693 mov cl, byte ptr [eax+0x30]
    if ((c.ecx & 0xFF) == 0) goto loc_0032273C;  // 00322698 jz 0x0032273C
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x2Cu)));  // 0032269E cvtsi2ss xmm0, [eax+0x2C]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 003226A3 movss xmm1, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED0Cu));  // 003226A8 mulss xmm0, [0x0083ED0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 003226B0 subss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB94u));  // 003226B4 movss xmm0, dword ptr [0x0083EB94]
    W32(c.eax + 0x28u, c.xmm[1].u[0]);  // 003226BC movss [eax+0x28], xmm1
    c.eax = R32(c.ebp + 0x2Cu);  // 003226C1 mov eax, [ebp+0x2C]
    if (c.xmm[0].f[0] > F(c.eax + 0x28u)) {  // 003226C8 jbe 0x003226D1
        c.ecx = 0x1u;  // 003226CA mov ecx, 0x01
        goto loc_003226D3;  // 003226CF jmp 0x003226D3
    }
    c.ecx = 0u;  // 003226D1 xor ecx, ecx
loc_003226D3:
    W8(c.eax + 0x31u, uint8_t((c.ecx & 0xFF)));  // 003226D3 mov byte ptr [eax+0x31], cl
    c.ecx = R32(c.ebp + 0x2Cu);  // 003226D6 mov ecx, [ebp+0x2C]
    LoadSS(c, 2, R32(c.ecx + 0x10u));  // 003226D9 movss xmm2, dword ptr [ecx+0x10]
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 003226DE movss xmm0, dword ptr [ecx+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 003226E3 mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 003226E7 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 003226EB addss xmm0, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003226EF cvttss2si eax, xmm0
    c.edx = c.eax + 0x1u;  // 003226F3 lea edx, [eax+0x01]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 003226F6 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 003226FA subss xmm1, xmm0
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_0032270A;  // 00322701 jbe 0x0032270A
    if (!(c.xmm[1].f[0] > c.xmm[6].f[0])) goto loc_0032270A;  // 00322706 jbe 0x0032270A
    c.eax = c.edx;  // 00322708 mov eax, edx
loc_0032270A:
    c.eax = c.eax - R32(c.ecx + 0x2Cu);  // 0032270A sub eax, [ecx+0x2C]
    c.eax = c.eax + 1u;  // 0032270D inc eax
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 0032270E cvttss2si edx, xmm2
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00322712 cvtsi2ss xmm0, edx
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x14u, c.eax);  // 00322719 mov [esp+0x14], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0032271D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00322832;  // 00322721 jp 0x00322832
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x31u)));  // 00322727 mov al, byte ptr [ecx+0x31]
    if ((c.eax & 0xFF) == 0) goto loc_00322832;  // 0032272C jz 0x00322832
    c.eax = R32(c.esp + 0x14u);  // 00322732 mov eax, [esp+0x14]
    c.eax = c.eax - 1u;  // 00322736 dec eax
    goto loc_0032282E;  // 00322737 jmp 0x0032282E
loc_0032273C:
    c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x2Cu)));  // 0032273C cvtsi2ss xmm1, [eax+0x2C]
    LoadSS(c, 0, R32(0x83ED0Cu));  // 00322741 movss xmm0, dword ptr [0x0083ED0C]
    LoadSS(c, 7, R32(c.eax + 0x14u));  // 00322749 movss xmm7, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0032274E mulss xmm1, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 00322752 subss xmm7, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 00322756 subss xmm0, xmm7
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 0032275A movss [eax+0x28], xmm0
    c.eax = R32(c.ebp + 0x2Cu);  // 0032275F mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(0x83EEA8u));  // 00322762 movss xmm0, dword ptr [0x0083EEA8]
    if (!(c.xmm[0].f[0] >= F(c.eax + 0x28u))) goto loc_00322783;  // 0032276E jb 0x00322783
    LoadSS(c, 0, R32(c.eax + 0x28u));  // 00322770 movss xmm0, dword ptr [eax+0x28]
    if (!(c.xmm[0].f[0] >= F(0x83EEA4u))) goto loc_00322783;  // 0032277C jb 0x00322783
    W32(c.eax + 0x28u, c.xmm[5].u[0]);  // 0032277E movss [eax+0x28], xmm5
loc_00322783:
    c.ecx = R32(c.ebp + 0x2Cu);  // 00322783 mov ecx, [ebp+0x2C]
    LoadSS(c, 0, R32(0x83EB94u));  // 00322786 movss xmm0, dword ptr [0x0083EB94]
    if (c.xmm[0].f[0] > F(c.ecx + 0x28u)) {  // 00322792 jbe 0x0032279B
        c.eax = 0x1u;  // 00322794 mov eax, 0x01
        goto loc_0032279D;  // 00322799 jmp 0x0032279D
    }
    c.eax = 0u;  // 0032279B xor eax, eax
loc_0032279D:
    W8(c.ecx + 0x31u, uint8_t((c.eax & 0xFF)));  // 0032279D mov byte ptr [ecx+0x31], al
    c.eax = R32(c.ebp + 0x2Cu);  // 003227A0 mov eax, [ebp+0x2C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x31u)));  // 003227A3 mov cl, byte ptr [eax+0x31]
    if ((c.ecx & 0xFF) != 0) {  // 003227A8 jz 0x003227C0
        c.ecx = R32(c.eax + 0x2Cu);  // 003227AA mov ecx, [eax+0x2C]
        c.ecx = c.ecx + 0x3u;  // 003227AD add ecx, 0x03
        c.ecx = c.ecx & 0x80000003u;  // 003227B0 and ecx, 0x80000003
        if (int32_t(c.ecx) < 0) {  // 003227B6 jns 0x003227BD
            c.ecx = c.ecx - 1u;  // 003227B8 dec ecx
            c.ecx = c.ecx | 0xFFFFFFFCu;  // 003227B9 or ecx, 0xFFFFFFFC
            c.ecx = c.ecx + 1u;  // 003227BC inc ecx
        }
        W32(c.eax + 0x2Cu, c.ecx);  // 003227BD mov [eax+0x2C], ecx
    }
    c.ecx = R32(c.ebp + 0x2Cu);  // 003227C0 mov ecx, [ebp+0x2C]
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 003227C3 movss xmm0, dword ptr [ecx+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 003227CB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003227CF jp 0x003227DB
        W32(c.esp + 0x14u, 0x4u);  // 003227D1 mov dword ptr [esp+0x14], 0x04
        goto loc_00322832;  // 003227D9 jmp 0x00322832
    }
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 003227DB movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x10u);  // 003227E0 subss xmm0, [ecx+0x10]
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) goto loc_003227F9;  // 003227E8 jbe 0x003227F9
    // 003227EA lea ebx, [ebx] (filler)
loc_003227F0:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 003227F0 addss xmm0, xmm2
    if (c.xmm[5].f[0] > c.xmm[0].f[0]) goto loc_003227F0;  // 003227F7 jnbe 0x003227F0
loc_003227F9:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 003227F9 mulss xmm0, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003227FD cvttss2si eax, xmm0
    c.edx = c.eax + 0x1u;  // 00322801 lea edx, [eax+0x01]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00322804 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00322808 subss xmm1, xmm0
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_00322818;  // 0032280F jbe 0x00322818
    if (!(c.xmm[1].f[0] > c.xmm[6].f[0])) goto loc_00322818;  // 00322814 jbe 0x00322818
    c.eax = c.edx;  // 00322816 mov eax, edx
loc_00322818:
    c.edx = R32(c.ecx + 0x2Cu);  // 00322818 mov edx, [ecx+0x2C]
    c.edx = c.edx - c.eax;  // 0032281B sub edx, eax
    c.edx = c.edx + 0x5u;  // 0032281D add edx, 0x05
    c.eax = c.edx;  // 00322820 mov eax, edx
    c.eax = c.eax & 0x80000003u;  // 00322822 and eax, 0x80000003
    if (int32_t(c.eax) >= 0) goto loc_0032282E;  // 00322827 jns 0x0032282E
    c.eax = c.eax - 1u;  // 00322829 dec eax
    c.eax = c.eax | 0xFFFFFFFCu;  // 0032282A or eax, 0xFFFFFFFC
    c.eax = c.eax + 1u;  // 0032282D inc eax
loc_0032282E:
    W32(c.esp + 0x14u, c.eax);  // 0032282E mov [esp+0x14], eax
loc_00322832:
    c.eax = R32(c.ebp + 0x20u);  // 00322832 mov eax, [ebp+0x20]
    c.edi = R32(c.eax);  // 00322835 mov edi, [eax]
    c.esi = c.ebp + 0x20u;  // 00322837 lea esi, [ebp+0x20]
    c.eax = c.esp + 0xA8u;  // 0032283A lea eax, [esp+0xA8]
    c.ecx = c.edi;  // 00322841 mov ecx, edi
    CallAt(c, 0x00317190, 0x00322848);  // 00322843 call 0x00317190
    c.eax = c.esp + 0x9Cu;  // 00322848 lea eax, [esp+0x9C]
    c.ecx = c.edi;  // 0032284F mov ecx, edi
    CallAt(c, 0x00317240, 0x00322856);  // 00322851 call 0x00317240
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 00322856 movss [esp+0x28], xmm5
    c.eax = R32(c.esp + 0x28u);  // 0032285C mov eax, [esp+0x28]
    W32(c.esp + 0x3Cu, c.eax);  // 00322860 mov [esp+0x3C], eax
    W32(c.esp + 0x48u, c.eax);  // 00322864 mov [esp+0x48], eax
    W32(c.esp + 0x54u, c.eax);  // 00322868 mov [esp+0x54], eax
    W32(c.esp + 0x60u, c.eax);  // 0032286C mov [esp+0x60], eax
    LoadSS(c, 0, R32(c.edi + 0x90u));  // 00322870 movss xmm0, dword ptr [edi+0x90]
    W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 00322878 movss [esp+0x2C], xmm5
    c.ecx = R32(c.esp + 0x2Cu);  // 0032287E mov ecx, [esp+0x2C]
    W32(c.esp + 0x40u, c.ecx);  // 00322882 mov [esp+0x40], ecx
    W32(c.esp + 0x4Cu, c.ecx);  // 00322886 mov [esp+0x4C], ecx
    W32(c.esp + 0x58u, c.ecx);  // 0032288A mov [esp+0x58], ecx
    W32(c.esp + 0x64u, c.ecx);  // 0032288E mov [esp+0x64], ecx
    W32(c.esp + 0x30u, c.xmm[5].u[0]);  // 00322892 movss [esp+0x30], xmm5
    c.edx = R32(c.esp + 0x30u);  // 00322898 mov edx, [esp+0x30]
    W32(c.esp + 0x44u, c.edx);  // 0032289C mov [esp+0x44], edx
    W32(c.esp + 0x50u, c.edx);  // 003228A0 mov [esp+0x50], edx
    W32(c.esp + 0x5Cu, c.edx);  // 003228A4 mov [esp+0x5C], edx
    W32(c.esp + 0x68u, c.edx);  // 003228A8 mov [esp+0x68], edx
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 003228AC movss [esp+0x18], xmm5
    c.eax = R32(c.esp + 0x18u);  // 003228B2 mov eax, [esp+0x18]
    W32(c.esp + 0x6Cu, c.eax);  // 003228B6 mov [esp+0x6C], eax
    W32(c.esp + 0x78u, c.eax);  // 003228BA mov [esp+0x78], eax
    W32(c.esp + 0x84u, c.eax);  // 003228BE mov [esp+0x84], eax
    W32(c.esp + 0x90u, c.eax);  // 003228C5 mov [esp+0x90], eax
    c.eax = R32(c.edi + 0x50u);  // 003228CC mov eax, [edi+0x50]
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 003228CF mov byte ptr [esp+0x10], al
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 003228D3 movss [esp+0x1C], xmm5
    c.ecx = R32(c.esp + 0x1Cu);  // 003228D9 mov ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ecx);  // 003228DD mov [esp+0x70], ecx
    W32(c.esp + 0x7Cu, c.ecx);  // 003228E1 mov [esp+0x7C], ecx
    W32(c.esp + 0x88u, c.ecx);  // 003228E5 mov [esp+0x88], ecx
    W32(c.esp + 0x94u, c.ecx);  // 003228EC mov [esp+0x94], ecx
    c.ecx = c.eax;  // 003228F3 mov ecx, eax
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 003228F5 movss [esp+0x20], xmm5
    c.edx = R32(c.esp + 0x20u);  // 003228FB mov edx, [esp+0x20]
    W32(c.esp + 0x74u, c.edx);  // 003228FF mov [esp+0x74], edx
    W32(c.esp + 0x80u, c.edx);  // 00322903 mov [esp+0x80], edx
    W32(c.esp + 0x8Cu, c.edx);  // 0032290A mov [esp+0x8C], edx
    W32(c.esp + 0x98u, c.edx);  // 00322911 mov [esp+0x98], edx
    c.edx = c.eax;  // 00322918 mov edx, eax
    c.eax = c.eax >> 24u;  // 0032291A shr eax, 0x18
    c.ecx = c.ecx >> 8u;  // 0032291D shr ecx, 0x08
    c.edx = c.edx >> 16u;  // 00322920 shr edx, 0x10
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 00322923 mov byte ptr [esp+0x11], cl
    W8(c.esp + 0x12u, uint8_t((c.edx & 0xFF)));  // 00322927 mov byte ptr [esp+0x12], dl
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 0032292B mov byte ptr [esp+0x13], al
    c.eax = R32(c.esp + 0x10u);  // 0032292F mov eax, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00322933 mov [esp+0x18], eax
    c.eax = R32(c.edi + 0x64u);  // 00322937 mov eax, [edi+0x64]
    c.ecx = c.eax;  // 0032293A mov ecx, eax
    c.edx = c.eax;  // 0032293C mov edx, eax
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0032293E mov byte ptr [esp+0x10], al
    c.ecx = c.ecx >> 8u;  // 00322942 shr ecx, 0x08
    c.edx = c.edx >> 16u;  // 00322945 shr edx, 0x10
    c.eax = c.eax >> 24u;  // 00322948 shr eax, 0x18
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 0032294B mov byte ptr [esp+0x11], cl
    W8(c.esp + 0x12u, uint8_t((c.edx & 0xFF)));  // 0032294F mov byte ptr [esp+0x12], dl
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00322953 mov byte ptr [esp+0x13], al
    c.eax = R32(c.esp + 0x10u);  // 00322957 mov eax, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 0032295B mov [esp+0x1C], eax
    c.eax = R32(c.edi + 0x78u);  // 0032295F mov eax, [edi+0x78]
    c.ecx = c.eax;  // 00322962 mov ecx, eax
    c.edx = c.eax;  // 00322964 mov edx, eax
    c.ecx = c.ecx >> 8u;  // 00322966 shr ecx, 0x08
    c.edx = c.edx >> 16u;  // 00322969 shr edx, 0x10
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0032296C mov byte ptr [esp+0x10], al
    c.eax = c.eax >> 24u;  // 00322970 shr eax, 0x18
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00322973 movss [esp+0x38], xmm0
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 00322979 mov byte ptr [esp+0x11], cl
    W8(c.esp + 0x12u, uint8_t((c.edx & 0xFF)));  // 0032297D mov byte ptr [esp+0x12], dl
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00322981 mov byte ptr [esp+0x13], al
    c.eax = R32(c.esp + 0x10u);  // 00322985 mov eax, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 00322989 mov [esp+0x20], eax
    c.eax = R32(c.edi + 0x8Cu);  // 0032298D mov eax, [edi+0x8C]
    c.ecx = c.eax;  // 00322993 mov ecx, eax
    c.edx = c.eax;  // 00322995 mov edx, eax
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00322997 mov byte ptr [esp+0x10], al
    c.ecx = c.ecx >> 8u;  // 0032299B shr ecx, 0x08
    c.eax = c.eax >> 24u;  // 0032299E shr eax, 0x18
    c.edx = c.edx >> 16u;  // 003229A1 shr edx, 0x10
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 003229A4 mov byte ptr [esp+0x11], cl
    c.ecx = R32(c.edi + 0xA0u);  // 003229A8 mov ecx, [edi+0xA0]
    c.edi = R32(c.edi + 0x94u);  // 003229AE mov edi, [edi+0x94]
    W8(c.esp + 0x12u, uint8_t((c.edx & 0xFF)));  // 003229B4 mov byte ptr [esp+0x12], dl
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 003229B8 mov byte ptr [esp+0x13], al
    c.eax = R32(c.esp + 0x10u);  // 003229BC mov eax, [esp+0x10]
    c.ebx = 0u;  // 003229C0 xor ebx, ebx
    W32(c.esp + 0x24u, c.eax);  // 003229C2 mov [esp+0x24], eax
    W32(c.esp + 0x34u, c.ecx);  // 003229C6 mov [esp+0x34], ecx
    CallAt(c, 0x00013970, 0x003229CF);  // 003229CA call 0x00013970
    c.eax = R32(c.esp + 0x14u);  // 003229CF mov eax, [esp+0x14]
    if (int32_t(c.eax) <= 0) goto loc_00322A85;  // 003229D5 jle 0x00322A85
    W32(c.esp + 0x10u, c.eax);  // 003229DB mov [esp+0x10], eax
loc_003229E0:
    Push(c, 0xA8u);  // 003229E0 push 0xA8
    CallAt(c, 0x00042C10, 0x003229EA);  // 003229E5 call 0x00042C10
    c.ebx = c.eax;  // 003229EA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003229EC add esp, 0x04
    if (c.ebx != 0) {  // 003229F1 jz 0x00322A53
        LoadSS(c, 0, R32(0x922EB8u));  // 003229F3 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.ebx + 0xCu;  // 003229FB lea eax, [ebx+0x0C]
        W32(c.ebx, c.xmm[0].u[0]);  // 003229FE movss [ebx], xmm0
        W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00322A02 movss [ebx+0x04], xmm0
        W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00322A07 movss [ebx+0x08], xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 00322A0C movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00322A10 movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00322A15 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 00322A1A add eax, 0x0C
        W32(c.eax, c.xmm[0].u[0]);  // 00322A1D movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00322A21 movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00322A26 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 00322A2B add eax, 0x0C
        c.edx = c.ebx + 0x40u;  // 00322A2E lea edx, [ebx+0x40]
        Push(c, c.edx);  // 00322A31 push edx
        W32(c.eax, c.xmm[0].u[0]);  // 00322A32 movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00322A36 movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00322A3B movss [eax+0x08], xmm0
        CallAt(c, 0x0005DDB0, 0x00322A45);  // 00322A40 call 0x0005DDB0
        c.esp = c.esp + 0x4u;  // 00322A45 add esp, 0x04
        W8(c.ebx + 0xA4u, uint8_t(0x1u));  // 00322A48 mov byte ptr [ebx+0xA4], 0x01
        c.eax = c.ebx;  // 00322A4F mov eax, ebx
        goto loc_00322A55;  // 00322A51 jmp 0x00322A55
    }
    c.eax = 0u;  // 00322A53 xor eax, eax
loc_00322A55:
    c.ecx = R32(c.esp + 0x38u);  // 00322A55 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00322A59 push ecx
    c.edx = c.esp + 0x1Cu;  // 00322A5A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00322A5E push edx
    c.ecx = c.esp + 0x74u;  // 00322A5F lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00322A63 push ecx
    c.ecx = c.esp + 0x48u;  // 00322A64 lea ecx, [esp+0x48]
    W32(c.esp + 0x20u, c.eax);  // 00322A68 mov [esp+0x20], eax
    CallAt(c, 0x003173E0, 0x00322A71);  // 00322A6C call 0x003173E0
    c.edx = c.esp + 0x14u;  // 00322A71 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00322A75 push edx
    CallAt(c, 0x000138C0, 0x00322A7B);  // 00322A76 call 0x000138C0
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) - 1u);  // 00322A7B dec [esp+0x10]
    if (R32(c.esp + 0x10u) != 0) goto loc_003229E0;  // 00322A7F jnz 0x003229E0
loc_00322A85:
    c.ecx = R32(c.esp + 0x34u);  // 00322A85 mov ecx, [esp+0x34]
    c.eax = R32(c.ebp);  // 00322A89 mov eax, [ebp]
    Push(c, c.ecx);  // 00322A8C push ecx
    c.ecx = c.ebp;  // 00322A8D mov ecx, ebp
    CallAt(c, R32(c.eax + 0x68u), 0x00322A92);  // 00322A8F call [eax+0x68]
    c.edx = R32(c.ebp);  // 00322A92 mov edx, [ebp]
    Push(c, c.edi);  // 00322A95 push edi
    c.ecx = c.ebp;  // 00322A96 mov ecx, ebp
    CallAt(c, R32(c.edx + 0x6Cu), 0x00322A9B);  // 00322A98 call [edx+0x6C]
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 00322A9B movss xmm1, dword ptr [esp+0xA8]
    c.eax = R32(c.ebp + 0x2Cu);  // 00322AA4 mov eax, [ebp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 00322AA7 movss xmm0, dword ptr [esp+0x9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00322AB0 subss xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00322AB4 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0xE0u));  // 00322AB7 mulss xmm2, [esp+0xE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xECu));  // 00322AC0 mulss xmm0, [esp+0xEC]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00322AC9 addss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0xA0u));  // 00322ACD movss xmm1, dword ptr [esp+0xA0]
    W32(c.eax + 0x8u, c.xmm[2].u[0]);  // 00322AD6 movss [eax+0x08], xmm2
    LoadSS(c, 2, R32(c.esp + 0xACu));  // 00322ADB movss xmm2, dword ptr [esp+0xAC]
    c.ecx = R32(c.ebp + 0x2Cu);  // 00322AE4 mov ecx, [ebp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00322AE7 subss xmm1, xmm2
    c.xmm[3] = c.xmm[1];  // 00322AEB movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0xE4u));  // 00322AEE mulss xmm3, [esp+0xE4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xF0u));  // 00322AF7 mulss xmm1, [esp+0xF0]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00322B00 addss xmm3, xmm2
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);  // 00322B04 movss [ecx+0x0C], xmm3
    c.edx = R32(c.ebp + 0x2Cu);  // 00322B09 mov edx, [ebp+0x2C]
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 00322B0C movss [edx+0x20], xmm0
    c.eax = R32(c.ebp + 0x2Cu);  // 00322B11 mov eax, [ebp+0x2C]
    W32(c.eax + 0x24u, c.xmm[1].u[0]);  // 00322B14 movss [eax+0x24], xmm1
    c.xmm[1] = X86Xmm{};  // 00322B19 xorps xmm1, xmm1
    c.esi = c.ebp;  // 00322B1C mov esi, ebp
    CallAt(c, 0x00321A40, 0x00322B23);  // 00322B1E call 0x00321A40
    c.edi = Pop(c);  // 00322B23 pop edi
    c.esi = Pop(c);  // 00322B24 pop esi
    c.ebp = Pop(c);  // 00322B25 pop ebp
    c.ebx = Pop(c);  // 00322B26 pop ebx
    c.esp = c.esp + 0xA4u;  // 00322B27 add esp, 0xA4
    return Ret(c, 0x40);  // 00322B2D ret 0x40
}

// Func_0032B5C0 (0032B5C0): not in the symbol list
void Func_0032B5C0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x110u;  // 0032B5C0 sub esp, 0x110
    Push(c, c.ebx);  // 0032B5C6 push ebx
    Push(c, c.ebp);  // 0032B5C7 push ebp
    Push(c, c.esi);  // 0032B5C8 push esi
    Push(c, c.edi);  // 0032B5C9 push edi
    c.edi = c.ecx;  // 0032B5CA mov edi, ecx
    c.ecx = R32(c.esp + 0x124u);  // 0032B5CC mov ecx, [esp+0x124]
    W32(c.edi + 0x78u, 0x1u);  // 0032B5D3 mov dword ptr [edi+0x78], 0x01
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 0032B5DA mov al, byte ptr [ecx]
    if ((c.eax & 0xFF) == 0) goto loc_0032B5EF;  // 0032B5DE jz 0x0032B5EF
loc_0032B5E0:
    if ((c.eax & 0xFF) == 0xAu) {  // 0032B5E2 jnz 0x0032B5E7
        W32(c.edi + 0x78u, R32(c.edi + 0x78u) + 1u);  // 0032B5E4 inc [edi+0x78]
    }
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1u)));  // 0032B5E7 mov al, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 0032B5EA inc ecx
    if ((c.eax & 0xFF) != 0) goto loc_0032B5E0;  // 0032B5ED jnz 0x0032B5E0
loc_0032B5EF:
    c.eax = R32(c.edi + 0x80u);  // 0032B5EF mov eax, [edi+0x80]
    if (c.eax != 0) {  // 0032B5F7 jz 0x0032B600
        Push(c, 0x3u);  // 0032B5F9 push 0x03
        CallAt(c, 0x00012480, 0x0032B600);  // 0032B5FB call 0x00012480
    }
    c.esi = R32(c.edi + 0x78u);  // 0032B600 mov esi, [edi+0x78]
    c.eax = c.esi;  // 0032B603 mov eax, esi
    c.eax = c.eax << 5u;  // 0032B605 shl eax, 0x05
    c.eax = c.eax + 0x4u;  // 0032B608 add eax, 0x04
    Push(c, c.eax);  // 0032B60B push eax
    CallAt(c, 0x00042C30, 0x0032B611);  // 0032B60C call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0032B611 add esp, 0x04
    if (c.eax == 0) goto loc_0032B6AE;  // 0032B616 jz 0x0032B6AE
    c.ebp = c.eax + 0x4u;  // 0032B61C lea ebp, [eax+0x04]
    W32(c.eax, c.esi);  // 0032B61F mov [eax], esi
    c.eax = c.esi - 0x1u;  // 0032B621 lea eax, [esi-0x01]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.ebp);  // 0032B626 mov [esp+0x1C], ebp
    if (int32_t(ua) < 0) goto loc_0032B6B0;  // 0032B62A jl 0x0032B6B0
    c.xmm[0] = X86Xmm{};  // 0032B630 xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0032B633 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032B639 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032B63F movss [esp+0x18], xmm0
    c.esi = c.ebp + 0x14u;  // 0032B645 lea esi, [ebp+0x14]
    c.ebx = c.eax + 0x1u;  // 0032B648 lea ebx, [eax+0x01]
    goto loc_0032B650;  // 0032B64B jmp 0x0032B650
loc_0032B650:
    LoadSS(c, 0, R32(0x922EB8u));  // 0032B650 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 0032B658 push 0x00
    c.ecx = c.esi;  // 0032B65A mov ecx, esi
    W32(c.esi - 0x10u, c.xmm[0].u[0]);  // 0032B65C movss [esi-0x10], xmm0
    W32(c.esi - 0xCu, c.xmm[0].u[0]);  // 0032B661 movss [esi-0x0C], xmm0
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 0032B666 movss [esi-0x08], xmm0
    CallAt(c, 0x0011D5D0, 0x0032B670);  // 0032B66B call 0x0011D5D0
    Push(c, 0x82DFEBu);  // 0032B670 push 0x82DFEB
    c.ecx = c.esi;  // 0032B675 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0032B67C);  // 0032B677 call 0x0011DD20
    c.ecx = R32(c.esp + 0x10u);  // 0032B67C mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0032B680 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B684 mov eax, [esp+0x18]
    W32(c.esi - 0x10u, c.ecx);  // 0032B688 mov [esi-0x10], ecx
    W32(c.esi - 0xCu, c.edx);  // 0032B68B mov [esi-0x0C], edx
    W32(c.esi - 0x8u, c.eax);  // 0032B68E mov [esi-0x08], eax
    W32(c.ebp, 0x8u);  // 0032B691 mov dword ptr [ebp], 0x08
    W32(c.esi + 0x4u, 0x0u);  // 0032B698 mov dword ptr [esi+0x04], 0x00
    c.ebp = c.ebp + 0x20u;  // 0032B69F add ebp, 0x20
    c.esi = c.esi + 0x20u;  // 0032B6A2 add esi, 0x20
    c.ebx = c.ebx - 1u;  // 0032B6A5 dec ebx
    if (c.ebx != 0) goto loc_0032B650;  // 0032B6A6 jnz 0x0032B650
    c.ebp = R32(c.esp + 0x1Cu);  // 0032B6A8 mov ebp, [esp+0x1C]
    goto loc_0032B6B0;  // 0032B6AC jmp 0x0032B6B0
loc_0032B6AE:
    c.ebp = 0u;  // 0032B6AE xor ebp, ebp
loc_0032B6B0:
    c.eax = R32(c.edi + 0x78u);  // 0032B6B0 mov eax, [edi+0x78]
    W32(c.edi + 0x80u, c.ebp);  // 0032B6B3 mov [edi+0x80], ebp
    c.ebp = 0u;  // 0032B6B9 xor ebp, ebp
    ua = c.eax;
    W32(c.edi + 0x7Cu, c.eax);  // 0032B6BD mov [edi+0x7C], eax
    if (int32_t(ua) <= 0) goto loc_0032B727;  // 0032B6C0 jle 0x0032B727
    c.ebx = 0u;  // 0032B6C2 xor ebx, ebx
    goto loc_0032B6D0;  // 0032B6C4 jmp 0x0032B6D0
loc_0032B6D0:
    c.ecx = R32(c.esp + 0x124u);  // 0032B6D0 mov ecx, [esp+0x124]
    Push(c, 0x82D288u);  // 0032B6D7 push 0x82D288
    Push(c, c.ecx);  // 0032B6DC push ecx
    CallAt(c, 0x001EF010, 0x0032B6E2);  // 0032B6DD call 0x001EF010
    c.edx = R32(c.esp + 0x12Cu);  // 0032B6E2 mov edx, [esp+0x12C]
    c.esi = c.eax;  // 0032B6E9 mov esi, eax
    Push(c, c.esi);  // 0032B6EB push esi
    Push(c, c.edx);  // 0032B6EC push edx
    c.eax = c.esp + 0x30u;  // 0032B6ED lea eax, [esp+0x30]
    Push(c, c.eax);  // 0032B6F1 push eax
    CallAt(c, 0x001EED80, 0x0032B6F7);  // 0032B6F2 call 0x001EED80
    c.ecx = R32(c.edi + 0x64u);  // 0032B6F7 mov ecx, [edi+0x64]
    c.edx = R32(c.edi + 0x38u);  // 0032B6FA mov edx, [edi+0x38]
    c.eax = R32(c.edi + 0x18u);  // 0032B6FD mov eax, [edi+0x18]
    c.esp = c.esp + 0x14u;  // 0032B700 add esp, 0x14
    Push(c, c.ecx);  // 0032B703 push ecx
    W8(c.esp + c.esi * 1 + 0x24u, uint8_t(0x0u));  // 0032B704 mov byte ptr [esp+esi*1+0x24], 0x00
    c.esi = R32(c.edi + 0x80u);  // 0032B709 mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B70F push edx
    Push(c, c.eax);  // 0032B710 push eax
    c.esi = c.esi + c.ebx;  // 0032B711 add esi, ebx
    c.eax = c.esp + 0x2Cu;  // 0032B713 lea eax, [esp+0x2C]
    CallAt(c, 0x00320F20, 0x0032B71C);  // 0032B717 call 0x00320F20
    c.eax = R32(c.edi + 0x78u);  // 0032B71C mov eax, [edi+0x78]
    c.ebp = c.ebp + 1u;  // 0032B71F inc ebp
    c.ebx = c.ebx + 0x20u;  // 0032B720 add ebx, 0x20
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0032B6D0;  // 0032B725 jl 0x0032B6D0
loc_0032B727:
    c.eax = R32(c.edi + 0x80u);  // 0032B727 mov eax, [edi+0x80]
    c.eax = c.eax + 0x14u;  // 0032B72D add eax, 0x14
    c.eax = R32(c.eax);  // 0032B730 mov eax, [eax]
    if (c.eax != 0) {  // 0032B734 jz 0x0032B73B
        c.eax = c.eax + 0x6u;  // 0032B736 add eax, 0x06
        goto loc_0032B73D;  // 0032B739 jmp 0x0032B73D
    }
    c.eax = 0u;  // 0032B73B xor eax, eax
loc_0032B73D:
    Push(c, c.eax);  // 0032B73D push eax
    c.ecx = c.edi + 0x1Cu;  // 0032B73E lea ecx, [edi+0x1C]
    CallAt(c, 0x0011DD20, 0x0032B746);  // 0032B741 call 0x0011DD20
    c.esi = c.edi;  // 0032B746 mov esi, edi
    CallAt(c, 0x003202E0, 0x0032B74D);  // 0032B748 call 0x003202E0
    c.edi = Pop(c);  // 0032B74D pop edi
    c.esi = Pop(c);  // 0032B74E pop esi
    c.ebp = Pop(c);  // 0032B74F pop ebp
    c.ebx = Pop(c);  // 0032B750 pop ebx
    c.esp = c.esp + 0x110u;  // 0032B751 add esp, 0x110
    return Ret(c, 0x8);  // 0032B757 ret 0x08
}

// Func_0032D0F0 (0032D0F0): not in the symbol list
void Func_0032D0F0(X86Context& c) {
    c.eax = R32(0x3F8318u);  // 0032D0F0 mov eax, [0x003F8318]
    c.ecx = R32(c.eax + 0x1A04u);  // 0032D0F5 mov ecx, [eax+0x1A04]
    if (c.ecx == 0) goto loc_0032D123;  // 0032D0FD jz 0x0032D123
    c.eax = R32(c.ecx);  // 0032D0FF mov eax, [ecx]
    if ((c.eax & 0xFFFFu) != 0) goto loc_0032D121;  // 0032D106 jnz 0x0032D121
    c.eax = c.eax & 0x70000u;  // 0032D108 and eax, 0x70000
    if (c.eax != 0x50000u) goto loc_0032D121;  // 0032D112 jnz 0x0032D121
    c.eax = R32(c.ecx + 0x14u);  // 0032D114 mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_0032D121;  // 0032D119 jz 0x0032D121
    Push(c, c.eax);  // 0032D11B push eax
    CallAt(c, 0x003E7EB0, 0x0032D121);  // 0032D11C call 0x003E7EB0
loc_0032D121:
    W32(c.ecx, R32(c.ecx) + 1u);  // 0032D121 inc [ecx]
loc_0032D123:
    W32(c.esi, c.ecx);  // 0032D123 mov [esi], ecx
    c.eax = 0u;  // 0032D125 xor eax, eax
    return Ret(c);  // 0032D127 ret
}

// Func_00333190 (00333190): not in the symbol list
void Func_00333190(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00333190 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00333197 push esi
    c.esi = c.ecx;  // 00333198 mov esi, ecx
    if (ua != 0) goto loc_003332E3;  // 0033319A jnz 0x003332E3
    c.eax = R32(c.esp + 0x8u);  // 003331A0 mov eax, [esp+0x08]
    Push(c, c.eax);  // 003331A4 push eax
    CallAt(c, 0x00314BA0, 0x003331AA);  // 003331A5 call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 003331AA mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_003332DE;  // 003331AF jnz 0x003332DE
    c.eax = R32(c.esi + 0x44u);  // 003331B5 mov eax, [esi+0x44]
    if (c.eax != 0) {  // 003331BA jz 0x003331C0
        c.eax = c.eax - 1u;  // 003331BC dec eax
        W32(c.esi + 0x44u, c.eax);  // 003331BD mov [esi+0x44], eax
    }
    if (R32(c.esi + 0x44u) == 0x1u) {  // 003331C4 jnz 0x003331DC
        c.eax = R32(0x95F4CCu);  // 003331C6 mov eax, [0x0095F4CC]
        Push(c, 0x82CBE0u);  // 003331CB push 0x82CBE0
        W32(c.esi + 0x44u, 0x0u);  // 003331D0 mov dword ptr [esi+0x44], 0x00
        CallAt(c, 0x002CE520, 0x003331DC);  // 003331D7 call 0x002CE520
    }
    ua = uint32_t(R16(c.esi + 0x22u)); ub = 0x4u;
    c.ecx = R32(c.esi + 0x38u);  // 003331E1 mov ecx, [esi+0x38]
    if (ua == ub) {  // 003331E4 jnz 0x003331F2
        c.edx = R32(c.ecx);  // 003331E6 mov edx, [ecx]
        Push(c, 0x82BB64u);  // 003331E8 push 0x82BB64
        CallAt(c, R32(c.edx + 0x6Cu), 0x003331F0);  // 003331ED call [edx+0x6C]
        goto loc_003331FC;  // 003331F0 jmp 0x003331FC
    }
    c.eax = R32(c.ecx);  // 003331F2 mov eax, [ecx]
    Push(c, 0x82BB78u);  // 003331F4 push 0x82BB78
    CallAt(c, R32(c.eax + 0x6Cu), 0x003331FC);  // 003331F9 call [eax+0x6C]
loc_003331FC:
    ua = uint32_t(R16(c.esi + 0x22u)); ub = 0x2u;
    c.ecx = R32(c.esi + 0x4Cu);  // 00333201 mov ecx, [esi+0x4C]
    c.edx = R32(c.ecx);  // 00333204 mov edx, [ecx]
    if (ua == ub) {  // 00333206 jnz 0x003332AE
        c.eax = R32(c.esi + 0x48u);  // 0033320C mov eax, [esi+0x48]
        if (c.eax == 0) {  // 00333211 jnz 0x00333243
            Push(c, 0x82AA38u);  // 00333213 push 0x82AA38
            CallAt(c, R32(c.edx + 0x6Cu), 0x0033321B);  // 00333218 call [edx+0x6C]
            c.ecx = R32(c.esi + 0x50u);  // 0033321B mov ecx, [esi+0x50]
            c.eax = R32(c.ecx);  // 0033321E mov eax, [ecx]
            Push(c, 0x82AA30u);  // 00333220 push 0x82AA30
            CallAt(c, R32(c.eax + 0x6Cu), 0x00333228);  // 00333225 call [eax+0x6C]
            c.ecx = R32(c.esi + 0x54u);  // 00333228 mov ecx, [esi+0x54]
            c.edx = R32(c.ecx);  // 0033322B mov edx, [ecx]
            Push(c, 0x0u);  // 0033322D push 0x00
            CallAt(c, R32(c.edx + 0x7Cu), 0x00333243);  // 0033322F call [edx+0x7C]
        }
        if (c.eax == 0x1u) {  // 00333246 jnz 0x0033327B
            Push(c, 0x82AA1Cu);  // 00333248 push 0x82AA1C
            CallAt(c, R32(c.edx + 0x6Cu), 0x00333250);  // 0033324D call [edx+0x6C]
            c.ecx = R32(c.esi + 0x50u);  // 00333250 mov ecx, [esi+0x50]
            c.eax = R32(c.ecx);  // 00333253 mov eax, [ecx]
            Push(c, 0x82AA14u);  // 00333255 push 0x82AA14
            CallAt(c, R32(c.eax + 0x6Cu), 0x0033325D);  // 0033325A call [eax+0x6C]
            c.ecx = R32(c.esi + 0x54u);  // 0033325D mov ecx, [esi+0x54]
            c.edx = R32(c.ecx);  // 00333260 mov edx, [ecx]
            Push(c, 0x3F800000u);  // 00333262 push 0x3F800000
            CallAt(c, R32(c.edx + 0x7Cu), 0x0033326A);  // 00333267 call [edx+0x7C]
            c.ecx = R32(c.esi + 0x58u);  // 0033326A mov ecx, [esi+0x58]
            c.eax = R32(c.ecx);  // 0033326D mov eax, [ecx]
            c.esi = Pop(c);  // 0033326F pop esi
            W32(c.esp + 0x4u, 0x3F800000u);  // 00333270 mov dword ptr [esp+0x04], 0x3F800000
            return Jump(c, R32(c.eax + 0x7Cu));  // 00333278 jmp [eax+0x7C]
        }
        Push(c, 0x82AA00u);  // 0033327B push 0x82AA00
        CallAt(c, R32(c.edx + 0x6Cu), 0x00333283);  // 00333280 call [edx+0x6C]
        c.ecx = R32(c.esi + 0x50u);  // 00333283 mov ecx, [esi+0x50]
        c.eax = R32(c.ecx);  // 00333286 mov eax, [ecx]
        Push(c, 0x82A9F8u);  // 00333288 push 0x82A9F8
        CallAt(c, R32(c.eax + 0x6Cu), 0x00333290);  // 0033328D call [eax+0x6C]
        c.ecx = R32(c.esi + 0x54u);  // 00333290 mov ecx, [esi+0x54]
        c.edx = R32(c.ecx);  // 00333293 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00333295 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x0033329D);  // 0033329A call [edx+0x7C]
        c.ecx = R32(c.esi + 0x58u);  // 0033329D mov ecx, [esi+0x58]
        c.eax = R32(c.ecx);  // 003332A0 mov eax, [ecx]
        c.esi = Pop(c);  // 003332A2 pop esi
        W32(c.esp + 0x4u, 0x0u);  // 003332A3 mov dword ptr [esp+0x04], 0x00
        return Jump(c, R32(c.eax + 0x7Cu));  // 003332AB jmp [eax+0x7C]
    }
    Push(c, 0x82DFEBu);  // 003332AE push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x003332B6);  // 003332B3 call [edx+0x78]
    c.ecx = R32(c.esi + 0x50u);  // 003332B6 mov ecx, [esi+0x50]
    c.eax = R32(c.ecx);  // 003332B9 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 003332BB push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x003332C3);  // 003332C0 call [eax+0x78]
    c.ecx = R32(c.esi + 0x54u);  // 003332C3 mov ecx, [esi+0x54]
    c.edx = R32(c.ecx);  // 003332C6 mov edx, [ecx]
    Push(c, 0x0u);  // 003332C8 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x003332CD);  // 003332CA call [edx+0x7C]
    c.ecx = R32(c.esi + 0x58u);  // 003332CD mov ecx, [esi+0x58]
    c.eax = R32(c.ecx);  // 003332D0 mov eax, [ecx]
    c.esi = Pop(c);  // 003332D2 pop esi
    W32(c.esp + 0x4u, 0x0u);  // 003332D3 mov dword ptr [esp+0x04], 0x00
    return Jump(c, R32(c.eax + 0x7Cu));  // 003332DB jmp [eax+0x7C]
loc_003332DE:
    CallAt(c, 0x00331FB0, 0x003332E3);  // 003332DE call 0x00331FB0
loc_003332E3:
    c.esi = Pop(c);  // 003332E3 pop esi
    return Ret(c, 0x4);  // 003332E4 ret 0x04
}

// Func_00334890 (00334890): not in the symbol list
void Func_00334890(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95EE09u)));  // 00334890 mov al, byte ptr [0x0095EE09]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00334897 push esi
    c.esi = c.ecx;  // 00334898 mov esi, ecx
    if (ua != 0) {  // 0033489A jz 0x003348BC
        Push(c, c.edi);  // 0033489C push edi
        c.edi = 0x8DCE30u;  // 0033489D mov edi, 0x8DCE30
        CallAt(c, 0x00332E20, 0x003348A7);  // 003348A2 call 0x00332E20
        c.ecx = R32(0x95F8F8u);  // 003348A7 mov ecx, [0x0095F8F8]
        c.eax = R32(c.ecx);  // 003348AD mov eax, [ecx]
        c.edi = Pop(c);  // 003348AF pop edi
        c.esi = Pop(c);  // 003348B0 pop esi
        W32(c.esp + 0x4u, 0x1u);  // 003348B1 mov dword ptr [esp+0x04], 0x01
        return Jump(c, R32(c.eax + 0xCu));  // 003348B9 jmp [eax+0x0C]
    }
    CallAt(c, 0x000D24A0, 0x003348C1);  // 003348BC call 0x000D24A0
    c.ecx = R32(c.esp + 0x8u);  // 003348C1 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 003348C5 push ecx
    c.ecx = c.esi;  // 003348C6 mov ecx, esi
    CallAt(c, 0x00314BA0, 0x003348CD);  // 003348C8 call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x41u)));  // 003348CD mov al, byte ptr [esi+0x41]
    if ((c.eax & 0xFF) == 0) {  // 003348D2 jnz 0x003348DA
        Push(c, c.esi);  // 003348D4 push esi
        CallAt(c, 0x003346E0, 0x003348DA);  // 003348D5 call 0x003346E0
    }
    W8(0x8D50DDu, uint8_t(0x1u));  // 003348DA mov byte ptr [0x008D50DD], 0x01
    c.esi = Pop(c);  // 003348E1 pop esi
    return Ret(c, 0x4);  // 003348E2 ret 0x04
}

// Func_00335CF0 (00335CF0): not in the symbol list
void Func_00335CF0(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00335CF0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00335CF7 push esi
    c.esi = c.ecx;  // 00335CF8 mov esi, ecx
    if (ua != 0) goto loc_00335D56;  // 00335CFA jnz 0x00335D56
    Push(c, c.edi);  // 00335CFC push edi
    c.edi = R32(c.esp + 0xCu);  // 00335CFD mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00335D01 push edi
    CallAt(c, 0x00314BA0, 0x00335D07);  // 00335D02 call 0x00314BA0
    Push(c, c.edi);  // 00335D07 push edi
    c.ecx = c.esi;  // 00335D08 mov ecx, esi
    CallAt(c, 0x00314BA0, 0x00335D0F);  // 00335D0A call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0x54u));  // 00335D0F movss xmm0, dword ptr [esi+0x54]
    c.xmm[1] = X86Xmm{};  // 00335D14 xorps xmm1, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.edi = Pop(c);  // 00335D1A pop edi
    if (!(fa > fb)) goto loc_00335D56;  // 00335D1B jbe 0x00335D56
    c.eax = R32(c.esi + 0x58u);  // 00335D1D mov eax, [esi+0x58]
    if (int32_t(c.eax) < 0) goto loc_00335D56;  // 00335D22 jl 0x00335D56
    if (int32_t(c.eax) >= int32_t(0x1u)) goto loc_00335D56;  // 00335D27 jnl 0x00335D56
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 00335D29 subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 00335D32 movss [esi+0x54], xmm0
    if (!(fa >= fb)) goto loc_00335D56;  // 00335D37 jb 0x00335D56
    c.ecx = R32(c.esi + c.eax * 8 + 0x44u);  // 00335D39 mov ecx, [esi+eax*8+0x44]
    c.edx = R32(c.esi + 0x4Cu);  // 00335D3D mov edx, [esi+0x4C]
    c.eax = R32(c.ecx);  // 00335D40 mov eax, [ecx]
    Push(c, c.edx);  // 00335D42 push edx
    CallAt(c, R32(c.eax + 0x70u), 0x00335D46);  // 00335D43 call [eax+0x70]
    c.eax = R32(c.esi + 0x58u);  // 00335D46 mov eax, [esi+0x58]
    c.ecx = R32(c.esi + c.eax * 8 + 0x48u);  // 00335D49 mov ecx, [esi+eax*8+0x48]
    c.eax = R32(c.esi + 0x4Cu);  // 00335D4D mov eax, [esi+0x4C]
    c.edx = R32(c.ecx);  // 00335D50 mov edx, [ecx]
    Push(c, c.eax);  // 00335D52 push eax
    CallAt(c, R32(c.edx + 0x70u), 0x00335D56);  // 00335D53 call [edx+0x70]
loc_00335D56:
    CallAt(c, 0x00331FB0, 0x00335D5B);  // 00335D56 call 0x00331FB0
    c.esi = Pop(c);  // 00335D5B pop esi
    return Ret(c, 0x4);  // 00335D5C ret 0x04
}

// Func_00336340 (00336340): not in the symbol list
void Func_00336340(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00336340 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00336347 push esi
    c.esi = c.ecx;  // 00336348 mov esi, ecx
    if (ua != 0) goto loc_003363AE;  // 0033634A jnz 0x003363AE
    c.eax = R32(c.esp + 0x8u);  // 0033634C mov eax, [esp+0x08]
    Push(c, c.eax);  // 00336350 push eax
    CallAt(c, 0x00314BA0, 0x00336356);  // 00336351 call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0xC8u));  // 00336356 movss xmm0, dword ptr [esi+0xC8]
    c.xmm[1] = X86Xmm{};  // 0033635E xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_003363AE;  // 00336364 jbe 0x003363AE
    c.eax = R32(c.esi + 0xD0u);  // 00336366 mov eax, [esi+0xD0]
    if (int32_t(c.eax) < 0) goto loc_003363AE;  // 0033636E jl 0x003363AE
    if (int32_t(c.eax) >= int32_t(0x3u)) goto loc_003363AE;  // 00336373 jnl 0x003363AE
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 00336375 subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0xC8u, c.xmm[0].u[0]);  // 0033637E movss [esi+0xC8], xmm0
    if (!(fa >= fb)) goto loc_003363AE;  // 00336386 jb 0x003363AE
    c.ecx = R32(c.esi + c.eax * 8 + 0x48u);  // 00336388 mov ecx, [esi+eax*8+0x48]
    c.eax = R32(c.esi + 0xC4u);  // 0033638C mov eax, [esi+0xC4]
    c.edx = R32(c.ecx);  // 00336392 mov edx, [ecx]
    Push(c, c.eax);  // 00336394 push eax
    CallAt(c, R32(c.edx + 0x70u), 0x00336398);  // 00336395 call [edx+0x70]
    c.ecx = R32(c.esi + 0xD0u);  // 00336398 mov ecx, [esi+0xD0]
    c.ecx = R32(c.esi + c.ecx * 8 + 0x4Cu);  // 0033639E mov ecx, [esi+ecx*8+0x4C]
    c.eax = R32(c.esi + 0xC4u);  // 003363A2 mov eax, [esi+0xC4]
    c.edx = R32(c.ecx);  // 003363A8 mov edx, [ecx]
    Push(c, c.eax);  // 003363AA push eax
    CallAt(c, R32(c.edx + 0x70u), 0x003363AE);  // 003363AB call [edx+0x70]
loc_003363AE:
    CallAt(c, 0x00331FB0, 0x003363B3);  // 003363AE call 0x00331FB0
    c.esi = Pop(c);  // 003363B3 pop esi
    return Ret(c, 0x4);  // 003363B4 ret 0x04
}

// Func_003363C0 (003363C0): not in the symbol list
void Func_003363C0(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003363C0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 003363C7 push esi
    c.esi = c.ecx;  // 003363C8 mov esi, ecx
    if (ua != 0) goto loc_00336428;  // 003363CA jnz 0x00336428
    c.eax = R32(c.esp + 0x8u);  // 003363CC mov eax, [esp+0x08]
    Push(c, c.eax);  // 003363D0 push eax
    CallAt(c, 0x00314BA0, 0x003363D6);  // 003363D1 call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0x84u));  // 003363D6 movss xmm0, dword ptr [esi+0x84]
    c.xmm[1] = X86Xmm{};  // 003363DE xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00336428;  // 003363E4 jbe 0x00336428
    c.eax = R32(c.esi + 0x88u);  // 003363E6 mov eax, [esi+0x88]
    if (int32_t(c.eax) < 0) goto loc_00336428;  // 003363EE jl 0x00336428
    if (int32_t(c.eax) >= int32_t(0x5u)) goto loc_00336428;  // 003363F3 jnl 0x00336428
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 003363F5 subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x84u, c.xmm[0].u[0]);  // 003363FE movss [esi+0x84], xmm0
    if (!(fa >= fb)) goto loc_00336428;  // 00336406 jb 0x00336428
    c.ecx = R32(c.esi + c.eax * 8 + 0x50u);  // 00336408 mov ecx, [esi+eax*8+0x50]
    c.eax = R32(c.esi + 0x78u);  // 0033640C mov eax, [esi+0x78]
    c.edx = R32(c.ecx);  // 0033640F mov edx, [ecx]
    Push(c, c.eax);  // 00336411 push eax
    CallAt(c, R32(c.edx + 0x70u), 0x00336415);  // 00336412 call [edx+0x70]
    c.ecx = R32(c.esi + 0x88u);  // 00336415 mov ecx, [esi+0x88]
    c.ecx = R32(c.esi + c.ecx * 8 + 0x54u);  // 0033641B mov ecx, [esi+ecx*8+0x54]
    c.eax = R32(c.esi + 0x78u);  // 0033641F mov eax, [esi+0x78]
    c.edx = R32(c.ecx);  // 00336422 mov edx, [ecx]
    Push(c, c.eax);  // 00336424 push eax
    CallAt(c, R32(c.edx + 0x70u), 0x00336428);  // 00336425 call [edx+0x70]
loc_00336428:
    CallAt(c, 0x00331FB0, 0x0033642D);  // 00336428 call 0x00331FB0
    c.esi = Pop(c);  // 0033642D pop esi
    return Ret(c, 0x4);  // 0033642E ret 0x04
}

// Func_00338520 (00338520): not in the symbol list
void Func_00338520(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00338520 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00338525 push esi
    Push(c, c.edi);  // 00338526 push edi
    Push(c, 0x1u);  // 00338527 push 0x01
    Push(c, 0x82DFEBu);  // 00338529 push 0x82DFEB
    Push(c, 0x0u);  // 0033852E push 0x00
    Push(c, 0x0u);  // 00338530 push 0x00
    Push(c, c.eax);  // 00338532 push eax
    c.eax = 0x82AE40u;  // 00338533 mov eax, 0x82AE40
    CallAt(c, 0x003319E0, 0x0033853D);  // 00338538 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033853D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338542 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00338545 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00338549 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033854C setnz cl
    Push(c, 0x82C8B8u);  // 0033854F push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 00338554 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00338557 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033855A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033855D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00338560 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00338565);  // 00338562 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00338565 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30D2F0u);  // 00338568 mov dword ptr [esi+eax*4+0x38], 0x30D2F0
    c.ecx = R32(c.esi + 0x34u);  // 00338570 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00338573 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00338576 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00338579 mov eax, [ecx]
    Push(c, 0x0u);  // 0033857B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00338580);  // 0033857D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00338580 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00338583 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338588 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033858B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033858F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00338592 setnz cl
    Push(c, 0x82C8A8u);  // 00338595 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 0033859A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033859D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 003385A0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 003385A3 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 003385A6 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x003385AB);  // 003385A8 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003385AB mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x13300u);  // 003385AE mov dword ptr [esi+eax*4+0x38], 0x13300
    c.ecx = R32(c.esi + 0x34u);  // 003385B6 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003385B9 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003385BC mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003385BF mov eax, [ecx]
    Push(c, 0x0u);  // 003385C1 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x003385C6);  // 003385C3 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003385C6 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 003385C9 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 003385CE mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 003385D1 mov edx, [eax+0x04]
    c.ecx = 0u;  // 003385D4 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 003385D8 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 003385DB mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 003385DE mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 003385E4 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 003385E8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003385ED mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003385F0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003385F4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003385F7 setnz cl
    SetLow8(c.eax, 0x1u);  // 003385FA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003385FC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00338604);  // 003385FF call 0x0031F4B0
    c.edi = Pop(c);  // 00338604 pop edi
    SetLow8(c.eax, 0u);  // 00338605 xor al, al
    c.esi = Pop(c);  // 00338607 pop esi
    return Ret(c);  // 00338608 ret
}

// Func_00338820 (00338820): not in the symbol list
void Func_00338820(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00338820 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338825 mov edx, [eax+0x0C]
    if (int32_t(c.edx) < 0) {  // 0033882A jnl 0x0033885B
        c.edx = R32(c.ecx + 0x4Cu);  // 0033882C mov edx, [ecx+0x4C]
        ua = c.edx;
        c.eax = R32(c.esp + 0x4u);  // 00338831 mov eax, [esp+0x04]
        W32(c.ecx + 0x48u, 0x2u);  // 00338835 mov dword ptr [ecx+0x48], 0x02
        W32(c.ecx + 0x50u, c.eax);  // 0033883C mov [ecx+0x50], eax
        if (ua == 0) {  // 0033883F jnz 0x0033884A
            W32(c.esp + 0x4u, c.ecx);  // 00338841 mov [esp+0x04], ecx
            return Jump(c, 0x00338710);  // 00338845 jmp 0x00338710
        }
        c.eax = c.eax + c.eax * 2 + 0x1Bu;  // 0033884A lea eax, [eax+eax*2+0x1B]
        if (uint32_t(R8(c.ecx + c.eax * 4)) != 0x0u) goto loc_0033885E;  // 00338852 jnz 0x0033885E
        c.eax = c.ecx;  // 00338854 mov eax, ecx
        CallAt(c, 0x00338610, 0x0033885B);  // 00338856 call 0x00338610
    }
    return Ret(c, 0x4);  // 0033885B ret 0x04
loc_0033885E:
    if (c.edx == 0x1u) goto loc_00338886;  // 00338861 jz 0x00338886
    if (c.edx == 0x3u) goto loc_00338886;  // 00338866 jz 0x00338886
    c.eax = R32(c.ecx + 0x5Cu);  // 00338868 mov eax, [ecx+0x5C]
    if (c.eax != 0) goto loc_00338886;  // 0033886D jnz 0x00338886
    c.eax = R32(0x95F8F8u);  // 0033886F mov eax, [0x0095F8F8]
    c.edx = R32(c.eax + 0x4u);  // 00338874 mov edx, [eax+0x04]
    c.eax = R32(c.edx + 0x38u);  // 00338877 mov eax, [edx+0x38]
    W32(c.eax + 0x194u, 0x1u);  // 0033887A mov dword ptr [eax+0x194], 0x01
    goto loc_0033889C;  // 00338884 jmp 0x0033889C
loc_00338886:
    c.edx = R32(0x95F8F8u);  // 00338886 mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 0033888C mov eax, [edx+0x04]
    c.edx = R32(c.eax + 0x38u);  // 0033888F mov edx, [eax+0x38]
    W32(c.edx + 0x194u, 0x0u);  // 00338892 mov dword ptr [edx+0x194], 0x00
loc_0033889C:
    W8(0x95F91Au, uint8_t(0x0u));  // 0033889C mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.ecx + 0x8u);  // 003388A3 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 003388A6 mov eax, [ecx]
    W32(c.esp + 0x4u, 0xEu);  // 003388A8 mov dword ptr [esp+0x04], 0x0E
    return Jump(c, R32(c.eax + 0xCu));  // 003388B0 jmp [eax+0x0C]
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D1850) { decomp::exact::Func_000D1850(ctx); }
DECOMP_FUNC(0030C220) { decomp::exact::Func_0030C220(ctx); }
DECOMP_FUNC(0030FC70) { decomp::exact::Func_0030FC70(ctx); }
DECOMP_FUNC(00315950) { decomp::exact::Func_00315950(ctx); }
DECOMP_FUNC(00322540) { decomp::exact::Func_00322540(ctx); }
DECOMP_FUNC(0032B5C0) { decomp::exact::Func_0032B5C0(ctx); }
DECOMP_FUNC(0032D0F0) { decomp::exact::Func_0032D0F0(ctx); }
DECOMP_FUNC(00333190) { decomp::exact::Func_00333190(ctx); }
DECOMP_FUNC(00334890) { decomp::exact::Func_00334890(ctx); }
DECOMP_FUNC(00335CF0) { decomp::exact::Func_00335CF0(ctx); }
DECOMP_FUNC(00336340) { decomp::exact::Func_00336340(ctx); }
DECOMP_FUNC(003363C0) { decomp::exact::Func_003363C0(ctx); }
DECOMP_FUNC(00338520) { decomp::exact::Func_00338520(ctx); }
DECOMP_FUNC(00338820) { decomp::exact::Func_00338820(ctx); }
