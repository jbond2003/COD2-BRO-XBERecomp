// anim/nal_entropy_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0008FFF0 (0008FFF0): not in the symbol list
void Func_0008FFF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0008FFF0 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 0008FFF4 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 0008FFF8 push ebx
    Push(c, c.esi);  // 0008FFF9 push esi
    Push(c, c.edi);  // 0008FFFA push edi
    c.edi = R32(c.edx);  // 0008FFFB mov edi, [edx]
    c.eax = c.edi;  // 0008FFFD mov eax, edi
    c.eax = c.eax & 0x3u;  // 0008FFFF and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090002 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090005 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090007 mov ebx, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 0009000A lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 0009000D add edi, 0x04
    c.eax = 0x20u;  // 00090010 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090015 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00090017 sub eax, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00090019 mov ecx, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 0009001D add edi, 0x04
    if (c.ecx == 0) goto loc_000900BC;  // 00090022 jz 0x000900BC
    Push(c, c.ebp);  // 00090028 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00090029 mov ebp, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0009002D mov [esp+0x20], ecx
loc_00090031:
    if (c.eax >= 0x4u) {  // 00090034 jb 0x0009003A
        c.edx = c.esi;  // 00090036 mov edx, esi
        goto loc_00090042;  // 00090038 jmp 0x00090042
    }
    c.edx = c.ebx;  // 0009003A mov edx, ebx
    c.ecx = c.eax;  // 0009003C mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0009003E shl edx, cl
    c.edx = c.edx | c.esi;  // 00090040 or edx, esi
loc_00090042:
    c.edx = c.edx & 0xFu;  // 00090042 and edx, 0x0F
    c.ecx = c.edx;  // 00090045 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00090047 and ecx, 0x03
    if (c.ecx == 0) goto loc_00090074;  // 0009004A jz 0x00090074
    c.ecx = c.ecx + 0xFFFFFFFEu;  // 0009004C add ecx, 0xFFFFFFFE
    ua = c.eax; ub = 0x2u;
    W32(c.ebp, c.ecx);  // 00090052 mov [ebp], ecx
    if (ua < ub) goto loc_0009005F;  // 00090055 jb 0x0009005F
    c.esi = c.esi >> 2u;  // 00090057 shr esi, 0x02
    c.eax = c.eax - 0x2u;  // 0009005A sub eax, 0x02
    goto loc_000900A2;  // 0009005D jmp 0x000900A2
loc_0009005F:
    c.ecx = 0x2u;  // 0009005F mov ecx, 0x02
    c.ecx = c.ecx - c.eax;  // 00090064 sub ecx, eax
    c.esi = c.ebx;  // 00090066 mov esi, ebx
    c.ebx = R32(c.edi);  // 00090068 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0009006A shr esi, cl
    c.edi = c.edi + 0x4u;  // 0009006C add edi, 0x04
    c.eax = c.eax + 0x1Eu;  // 0009006F add eax, 0x1E
    goto loc_000900A2;  // 00090072 jmp 0x000900A2
loc_00090074:
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00090074 sar edx, 0x02
    if (((c.edx & 0xFF) & 0x2u) == 0) {  // 0009007A jnz 0x0009007F
        c.edx = c.edx + 0xFFFFFFFDu;  // 0009007C add edx, 0xFFFFFFFD
    }
    ua = c.eax; ub = 0x4u;
    W32(c.ebp, c.edx);  // 00090082 mov [ebp], edx
    if (ua < ub) goto loc_0009008F;  // 00090085 jb 0x0009008F
    c.esi = c.esi >> 4u;  // 00090087 shr esi, 0x04
    c.eax = c.eax - 0x4u;  // 0009008A sub eax, 0x04
    goto loc_000900A2;  // 0009008D jmp 0x000900A2
loc_0009008F:
    c.ecx = 0x4u;  // 0009008F mov ecx, 0x04
    c.ecx = c.ecx - c.eax;  // 00090094 sub ecx, eax
    c.esi = c.ebx;  // 00090096 mov esi, ebx
    c.ebx = R32(c.edi);  // 00090098 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0009009A shr esi, cl
    c.edi = c.edi + 0x4u;  // 0009009C add edi, 0x04
    c.eax = c.eax + 0x1Cu;  // 0009009F add eax, 0x1C
loc_000900A2:
    c.edx = R32(c.esp + 0x1Cu);  // 000900A2 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 000900A6 mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.edx;  // 000900AA add ebp, edx
    c.ecx = c.ecx - 1u;  // 000900AC dec ecx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.ecx);  // 000900AD mov [esp+0x20], ecx
    if (ua != 0) goto loc_00090031;  // 000900B1 jnz 0x00090031
    c.edx = R32(c.esp + 0x14u);  // 000900B7 mov edx, [esp+0x14]
    c.ebp = Pop(c);  // 000900BB pop ebp
loc_000900BC:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000900BC mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000900BE neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000900C0 and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000900C3 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 000900C6 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 000900CB sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 000900CD shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 000900D0 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000900D4 pop edi
    c.esi = Pop(c);  // 000900D5 pop esi
    W32(c.edx, c.eax);  // 000900D6 mov [edx], eax
    c.eax = 0u;  // 000900D8 xor eax, eax
    c.ebx = Pop(c);  // 000900DA pop ebx
    return Ret(c);  // 000900DB ret
}

// Func_000900E0 (000900E0): not in the symbol list
void Func_000900E0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000900E0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000900E4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000900E8 push ebx
    Push(c, c.ebp);  // 000900E9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000900EA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000900EE push esi
    c.esi = R32(c.eax);  // 000900EF mov esi, [eax]
    c.ecx = c.esi;  // 000900F1 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 000900F3 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 000900F6 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 000900F9 push edi
    c.edi = R32(c.esi);  // 000900FA mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 000900FC and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000900FF lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00090102 add esi, 0x04
    c.edx = 0x20u;  // 00090105 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 0009010A shr edi, cl
    c.esi = c.esi + 0x4u;  // 0009010C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 0009010F sub edx, ecx
    if (c.ebp == 0) goto loc_000901B2;  // 00090113 jz 0x000901B2
    // 00090119 lea esp, [esp] (filler)
loc_00090120:
    if (c.edx >= 0x3u) {  // 00090123 jb 0x00090132
        c.eax = c.edi;  // 00090125 mov eax, edi
        c.eax = c.eax & 0x7u;  // 00090127 and eax, 0x07
        c.edi = c.edi >> 3u;  // 0009012A shr edi, 0x03
        c.edx = c.edx - 0x3u;  // 0009012D sub edx, 0x03
        goto loc_00090151;  // 00090130 jmp 0x00090151
    }
    c.eax = c.ebx;  // 00090132 mov eax, ebx
    c.ecx = c.edx;  // 00090134 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00090136 shl eax, cl
    c.ecx = 0x3u;  // 00090138 mov ecx, 0x03
    c.ecx = c.ecx - c.edx;  // 0009013D sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 0009013F shr ebx, cl
    c.eax = c.eax | c.edi;  // 00090141 or eax, edi
    c.eax = c.eax & 0x7u;  // 00090143 and eax, 0x07
    c.esi = c.esi + 0x4u;  // 00090146 add esi, 0x04
    c.edi = c.ebx;  // 00090149 mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 0009014B mov ebx, [esi-0x04]
    c.edx = c.edx + 0x1Du;  // 0009014E add edx, 0x1D
loc_00090151:
    if (c.eax != 0) goto loc_00090194;  // 00090153 jnz 0x00090194
    c.eax = 0x3u;  // 00090155 mov eax, 0x03
    if (c.ebp < c.eax) {  // 0009015C jnb 0x00090164
        ua = c.ebp;
        c.eax = c.ebp;  // 00090160 mov eax, ebp
        if (ua == 0) goto loc_0009018A;  // 00090162 jz 0x0009018A
    }
    W32(c.esp + 0x20u, c.eax);  // 00090164 mov [esp+0x20], eax
    goto loc_00090170;  // 00090168 jmp 0x00090170
loc_00090170:
    c.eax = R32(c.esp + 0x18u);  // 00090170 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00090174 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00090178 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 0009017E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00090180 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00090184 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00090170;  // 00090188 jnz 0x00090170
loc_0009018A:
    if (c.ebp < 0x3u) return Jump(c, 0x000901D3);  // 0009018D jb 0x000901D3
    c.ebp = c.ebp - 0x3u;  // 0009018F sub ebp, 0x03
    goto loc_000901A6;  // 00090192 jmp 0x000901A6
loc_00090194:
    c.ecx = c.eax - 0x4u;  // 00090194 lea ecx, [eax-0x04]
    c.eax = R32(c.esp + 0x18u);  // 00090197 mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 0009019B mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 0009019D add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 000901A1 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 000901A5 dec ebp
loc_000901A6:
    if (c.ebp != 0) goto loc_00090120;  // 000901A8 jnz 0x00090120
    c.eax = R32(c.esp + 0x14u);  // 000901AE mov eax, [esp+0x14]
loc_000901B2:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000901B2 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000901B4 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000901B6 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000901B9 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000901BC mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000901C1 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000901C3 shr ecx, 0x03
    c.edi = Pop(c);  // 000901C6 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000901C7 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 000901CB pop esi
    c.ebp = Pop(c);  // 000901CC pop ebp
    W32(c.eax, c.edx);  // 000901CD mov [eax], edx
    c.eax = 0u;  // 000901CF xor eax, eax
    c.ebx = Pop(c);  // 000901D1 pop ebx
    return Ret(c);  // 000901D2 ret
}

// Func_000901D3 (000901D3): not in the symbol list
void Func_000901D3(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 000901D3 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000901D7 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000901D9 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000901DB and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000901DE mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000901E1 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000901E6 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000901E8 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000901EB lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 000901EF pop edi
    W32(c.eax, c.edx);  // 000901F0 mov [eax], edx
    c.eax = 0x3u;  // 000901F2 mov eax, 0x03
    c.esi = Pop(c);  // 000901F7 pop esi
    c.eax = c.eax - c.ebp;  // 000901F8 sub eax, ebp
    c.ebp = Pop(c);  // 000901FA pop ebp
    c.ebx = Pop(c);  // 000901FB pop ebx
    return Ret(c);  // 000901FC ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008FFF0) { decomp::exact::Func_0008FFF0(ctx); }
DECOMP_FUNC(000900E0) { decomp::exact::Func_000900E0(ctx); }
DECOMP_FUNC(000901D3) { decomp::exact::Func_000901D3(ctx); }
