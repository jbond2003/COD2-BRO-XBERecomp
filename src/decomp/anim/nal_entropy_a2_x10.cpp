// anim/nal_entropy: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_EntropyPrefixMode (00091F50)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00091F50 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00091F51 mov ebx, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 00091F55 movzx ecx, byte ptr [ebx+0x04]
    Push(c, c.ebp);  // 00091F59 push ebp
    Push(c, c.esi);  // 00091F5A push esi
    c.esi = R32(c.ebx);  // 00091F5B mov esi, [ebx]
    c.eax = c.esi;  // 00091F5D mov eax, esi
    c.eax = c.eax & 0x3u;  // 00091F5F and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00091F62 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 00091F65 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 00091F68 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 00091F6A add esi, 0x04
    c.edx = 0x20u;  // 00091F6D mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 00091F72 shr eax, cl
    c.edx = c.edx - c.ecx;  // 00091F74 sub edx, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00091F76 mov ecx, [esp+0x1C]
    Push(c, c.edi);  // 00091F7A push edi
    c.edi = R32(c.esi);  // 00091F7B mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 00091F7D add esi, 0x04
    if (c.ecx == 0) goto loc_00092083;  // 00091F82 jz 0x00092083
    c.ebp = R32(c.esp + 0x18u);  // 00091F88 mov ebp, [esp+0x18]
    // 00091F8C lea esp, [esp] (filler)
loc_00091F90:
    if (c.edx >= 0x7u) {  // 00091F93 jb 0x00091F99
        c.ebx = c.eax;  // 00091F95 mov ebx, eax
        goto loc_00091FA1;  // 00091F97 jmp 0x00091FA1
    }
    c.ebx = c.edi;  // 00091F99 mov ebx, edi
    c.ecx = c.edx;  // 00091F9B mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 00091F9D shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 00091F9F or ebx, eax
loc_00091FA1:
    c.ebx = c.ebx & 0x7Fu;  // 00091FA1 and ebx, 0x7F
    if (((c.ebx & 0xFF) & 0x1u) != 0) goto loc_00092000;  // 00091FA7 jnz 0x00092000
    if (c.edx >= 0x1u) {  // 00091FAC jb 0x00091FB3
        c.eax = c.eax >> 1u;  // 00091FAE shr eax, 0x01
        c.edx = c.edx - 1u;  // 00091FB0 dec edx
        goto loc_00091FC6;  // 00091FB1 jmp 0x00091FC6
    }
    c.ecx = 0x1u;  // 00091FB3 mov ecx, 0x01
    c.ecx = c.ecx - c.edx;  // 00091FB8 sub ecx, edx
    c.eax = c.edi;  // 00091FBA mov eax, edi
    c.edi = R32(c.esi);  // 00091FBC mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 00091FBE shr eax, cl
    c.esi = c.esi + 0x4u;  // 00091FC0 add esi, 0x04
    c.edx = c.edx + 0x1Fu;  // 00091FC3 add edx, 0x1F
loc_00091FC6:
    c.ebx = R32(c.esp + 0x20u);  // 00091FC6 mov ebx, [esp+0x20]
    c.ecx = 0x4u;  // 00091FCA mov ecx, 0x04
    if (c.ebx >= c.ecx) goto loc_00091FE0;  // 00091FD1 jnb 0x00091FE0
    ua = c.ebx;
    c.ecx = c.ebx;  // 00091FD5 mov ecx, ebx
    if (ua == 0) goto loc_00091FEE;  // 00091FD7 jz 0x00091FEE
    // 00091FD9 lea esp, [esp] (filler)
loc_00091FE0:
    W32(c.ebp, 0x0u);  // 00091FE0 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00091FE7 add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00091FEB dec ecx
    if (c.ecx != 0) goto loc_00091FE0;  // 00091FEC jnz 0x00091FE0
loc_00091FEE:
    if (c.ebx < 0x4u) goto loc_000920A3;  // 00091FF1 jb 0x000920A3
    c.ebx = c.ebx - 0x4u;  // 00091FF7 sub ebx, 0x04
    W32(c.esp + 0x20u, c.ebx);  // 00091FFA mov [esp+0x20], ebx
    goto loc_00092073;  // 00091FFE jmp 0x00092073
loc_00092000:
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 00092003 jnz 0x00092035
        if (c.edx >= 0x2u) {  // 00092008 jb 0x00092019
            c.eax = c.eax >> 2u;  // 0009200A shr eax, 0x02
            c.edx = c.edx - 0x2u;  // 0009200D sub edx, 0x02
            W32(c.ebp, 0x0u);  // 00092010 mov dword ptr [ebp], 0x00
            goto loc_00092064;  // 00092017 jmp 0x00092064
        }
        c.ecx = 0x2u;  // 00092019 mov ecx, 0x02
        c.ecx = c.ecx - c.edx;  // 0009201E sub ecx, edx
        c.eax = c.edi;  // 00092020 mov eax, edi
        c.edi = R32(c.esi);  // 00092022 mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 00092024 shr eax, cl
        c.esi = c.esi + 0x4u;  // 00092026 add esi, 0x04
        c.edx = c.edx + 0x1Eu;  // 00092029 add edx, 0x1E
        W32(c.ebp, 0x0u);  // 0009202C mov dword ptr [ebp], 0x00
        goto loc_00092064;  // 00092033 jmp 0x00092064
    }
    if (c.edx >= 0x7u) {  // 00092038 jb 0x00092042
        c.eax = c.eax >> 7u;  // 0009203A shr eax, 0x07
        c.edx = c.edx - 0x7u;  // 0009203D sub edx, 0x07
        goto loc_00092055;  // 00092040 jmp 0x00092055
    }
    c.ecx = 0x7u;  // 00092042 mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 00092047 sub ecx, edx
    c.eax = c.edi;  // 00092049 mov eax, edi
    c.edi = R32(c.esi);  // 0009204B mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0009204D shr eax, cl
    c.esi = c.esi + 0x4u;  // 0009204F add esi, 0x04
    c.edx = c.edx + 0x19u;  // 00092052 add edx, 0x19
loc_00092055:
    c.ebx = uint32_t(int32_t(c.ebx) >> 2u);  // 00092055 sar ebx, 0x02
    c.ecx = c.ebx;  // 00092058 mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 0009205A sar ecx, 0x04
    c.ecx = c.ecx + c.ebx * 1 - 0x10u;  // 0009205D lea ecx, [ecx+ebx*1-0x10]
    W32(c.ebp, c.ecx);  // 00092061 mov [ebp], ecx
loc_00092064:
    c.ebx = R32(c.esp + 0x1Cu);  // 00092064 mov ebx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00092068 mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.ebx;  // 0009206C add ebp, ebx
    c.ecx = c.ecx - 1u;  // 0009206E dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 0009206F mov [esp+0x20], ecx
loc_00092073:
    c.ecx = R32(c.esp + 0x20u);  // 00092073 mov ecx, [esp+0x20]
    if (c.ecx != 0) goto loc_00091F90;  // 00092079 jnz 0x00091F90
    c.ebx = R32(c.esp + 0x14u);  // 0009207F mov ebx, [esp+0x14]
loc_00092083:
    c.ecx = 0x20u;  // 00092083 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092088 sub ecx, edx
    SetLow8(c.eax, (c.edx & 0xFF));  // 0009208A mov al, dl
    c.ecx = c.ecx >> 3u;  // 0009208C shr ecx, 0x03
    c.edi = Pop(c);  // 0009208F pop edi
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00092090 neg al
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092092 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00092096 pop esi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00092097 and al, 0x07
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00092099 mov byte ptr [ebx+0x04], al
    c.ebp = Pop(c);  // 0009209C pop ebp
    W32(c.ebx, c.edx);  // 0009209D mov [ebx], edx
    c.eax = 0u;  // 0009209F xor eax, eax
    c.ebx = Pop(c);  // 000920A1 pop ebx
    return Ret(c);  // 000920A2 ret
loc_000920A3:
    c.edi = R32(c.esp + 0x14u);  // 000920A3 mov edi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 000920A7 mov al, dl
    c.ecx = 0x20u;  // 000920A9 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000920AE sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 000920B0 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 000920B2 and al, 0x07
    c.ecx = c.ecx >> 3u;  // 000920B4 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000920B7 lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 000920BB mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 000920BE mov [edi], edx
    c.edi = Pop(c);  // 000920C0 pop edi
    c.esi = Pop(c);  // 000920C1 pop esi
    c.eax = 0x4u;  // 000920C2 mov eax, 0x04
    c.ebp = Pop(c);  // 000920C7 pop ebp
    c.eax = c.eax - c.ebx;  // 000920C8 sub eax, ebx
    c.ebx = Pop(c);  // 000920CA pop ebx
    return Ret(c);  // 000920CB ret
}

// NAL_EntropyPrefixMode_000920D0 (000920D0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_000920D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 000920D0 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 000920D4 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 000920D8 push ebx
    Push(c, c.ebp);  // 000920D9 push ebp
    Push(c, c.esi);  // 000920DA push esi
    Push(c, c.edi);  // 000920DB push edi
    c.edi = R32(c.edx);  // 000920DC mov edi, [edx]
    c.eax = c.edi;  // 000920DE mov eax, edi
    c.eax = c.eax & 0x3u;  // 000920E0 and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000920E3 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 000920E6 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 000920E8 mov ebx, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 000920EB lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 000920EE add edi, 0x04
    c.eax = 0x20u;  // 000920F1 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 000920F6 shr esi, cl
    c.eax = c.eax - c.ecx;  // 000920F8 sub eax, ecx
    c.ecx = R32(c.esp + 0x20u);  // 000920FA mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 000920FE add edi, 0x04
    if (c.ecx == 0) goto loc_0009222C;  // 00092103 jz 0x0009222C
    c.ebp = R32(c.esp + 0x18u);  // 00092109 mov ebp, [esp+0x18]
    // 0009210D lea ecx, [ecx] (filler)
loc_00092110:
    if (c.eax >= 0x7u) {  // 00092113 jb 0x00092119
        c.edx = c.esi;  // 00092115 mov edx, esi
        goto loc_00092125;  // 00092117 jmp 0x00092125
    }
    c.ecx = c.eax;  // 00092119 mov ecx, eax
    c.edx = c.ebx;  // 0009211B mov edx, ebx
    c.edx = c.edx << (c.ecx & 31);  // 0009211D shl edx, cl
    c.ecx = R32(c.esp + 0x20u);  // 0009211F mov ecx, [esp+0x20]
    c.edx = c.edx | c.esi;  // 00092123 or edx, esi
loc_00092125:
    c.edx = c.edx & 0x7Fu;  // 00092125 and edx, 0x7F
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_000921A7;  // 0009212B jnz 0x000921A7
    if (c.eax >= 0x2u) {  // 00092130 jb 0x0009213A
        c.esi = c.esi >> 2u;  // 00092132 shr esi, 0x02
        c.eax = c.eax - 0x2u;  // 00092135 sub eax, 0x02
        goto loc_00092151;  // 00092138 jmp 0x00092151
    }
    c.ecx = 0x2u;  // 0009213A mov ecx, 0x02
    c.ecx = c.ecx - c.eax;  // 0009213F sub ecx, eax
    c.esi = c.ebx;  // 00092141 mov esi, ebx
    c.ebx = R32(c.edi);  // 00092143 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00092145 shr esi, cl
    c.ecx = R32(c.esp + 0x20u);  // 00092147 mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009214B add edi, 0x04
    c.eax = c.eax + 0x1Eu;  // 0009214E add eax, 0x1E
loc_00092151:
    if (((c.edx & 0xFF) & 0x2u) != 0) goto loc_00092193;  // 00092154 jnz 0x00092193
    c.edx = 0x8u;  // 00092156 mov edx, 0x08
    if (c.ecx >= c.edx) goto loc_00092170;  // 0009215D jnb 0x00092170
    ua = c.ecx;
    c.edx = c.ecx;  // 00092161 mov edx, ecx
    if (ua == 0) goto loc_0009217E;  // 00092163 jz 0x0009217E
    goto loc_00092170;  // 00092165 jmp 0x00092170
loc_00092170:
    W32(c.ebp, 0x0u);  // 00092170 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00092177 add ebp, [esp+0x1C]
    c.edx = c.edx - 1u;  // 0009217B dec edx
    if (c.edx != 0) goto loc_00092170;  // 0009217C jnz 0x00092170
loc_0009217E:
    if (c.ecx < 0x8u) goto loc_0009224D;  // 00092181 jb 0x0009224D
    c.ecx = c.ecx - 0x8u;  // 00092187 sub ecx, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 0009218A mov [esp+0x20], ecx
    goto loc_00092220;  // 0009218E jmp 0x00092220
loc_00092193:
    c.edx = R32(c.esp + 0x1Cu);  // 00092193 mov edx, [esp+0x1C]
    W32(c.ebp, 0x0u);  // 00092197 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + c.edx;  // 0009219E add ebp, edx
    c.ecx = c.ecx - 1u;  // 000921A0 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 000921A1 mov [esp+0x20], ecx
    goto loc_00092220;  // 000921A5 jmp 0x00092220
loc_000921A7:
    if (((c.edx & 0xFF) & 0x2u) == 0) {  // 000921AA jnz 0x000921E0
        c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000921AC sar edx, 0x01
        c.edx = c.edx & 0x2u;  // 000921AE and edx, 0x02
        c.edx = c.edx - 1u;  // 000921B1 dec edx
        W32(c.ebp, c.edx);  // 000921B2 mov [ebp], edx
        c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 000921B5 add ebp, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 000921B9 dec ecx
        ua = c.eax; ub = 0x3u;
        W32(c.esp + 0x20u, c.ecx);  // 000921BD mov [esp+0x20], ecx
        if (ua >= ub) {  // 000921C1 jb 0x000921CB
            c.esi = c.esi >> 3u;  // 000921C3 shr esi, 0x03
            c.eax = c.eax - 0x3u;  // 000921C6 sub eax, 0x03
            goto loc_00092220;  // 000921C9 jmp 0x00092220
        }
        c.ecx = 0x3u;  // 000921CB mov ecx, 0x03
        c.ecx = c.ecx - c.eax;  // 000921D0 sub ecx, eax
        c.esi = c.ebx;  // 000921D2 mov esi, ebx
        c.ebx = R32(c.edi);  // 000921D4 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000921D6 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000921D8 add edi, 0x04
        c.eax = c.eax + 0x1Du;  // 000921DB add eax, 0x1D
        goto loc_0009221C;  // 000921DE jmp 0x0009221C
    }
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 000921E0 sar edx, 0x02
    if (((c.edx & 0xFF) & 0x10u) != 0) {  // 000921E6 jz 0x000921ED
        c.edx = c.edx + 0xFFFFFFF2u;  // 000921E8 add edx, 0xFFFFFFF2
        goto loc_000921F0;  // 000921EB jmp 0x000921F0
    }
    c.edx = c.edx + 0xFFFFFFEFu;  // 000921ED add edx, 0xFFFFFFEF
loc_000921F0:
    W32(c.ebp, c.edx);  // 000921F0 mov [ebp], edx
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 000921F3 add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 000921F7 dec ecx
    ua = c.eax; ub = 0x7u;
    W32(c.esp + 0x20u, c.ecx);  // 000921FB mov [esp+0x20], ecx
    if (ua >= ub) {  // 000921FF jb 0x00092209
        c.esi = c.esi >> 7u;  // 00092201 shr esi, 0x07
        c.eax = c.eax - 0x7u;  // 00092204 sub eax, 0x07
        goto loc_00092220;  // 00092207 jmp 0x00092220
    }
    c.ecx = 0x7u;  // 00092209 mov ecx, 0x07
    c.ecx = c.ecx - c.eax;  // 0009220E sub ecx, eax
    c.esi = c.ebx;  // 00092210 mov esi, ebx
    c.ebx = R32(c.edi);  // 00092212 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00092214 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00092216 add edi, 0x04
    c.eax = c.eax + 0x19u;  // 00092219 add eax, 0x19
loc_0009221C:
    c.ecx = R32(c.esp + 0x20u);  // 0009221C mov ecx, [esp+0x20]
loc_00092220:
    if (c.ecx != 0) goto loc_00092110;  // 00092222 jnz 0x00092110
    c.edx = R32(c.esp + 0x14u);  // 00092228 mov edx, [esp+0x14]
loc_0009222C:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0009222C mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0009222E neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092230 and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092233 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 00092236 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 0009223B sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 0009223D shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00092240 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00092244 pop edi
    c.esi = Pop(c);  // 00092245 pop esi
    c.ebp = Pop(c);  // 00092246 pop ebp
    W32(c.edx, c.eax);  // 00092247 mov [edx], eax
    c.eax = 0u;  // 00092249 xor eax, eax
    c.ebx = Pop(c);  // 0009224B pop ebx
    return Ret(c);  // 0009224C ret
loc_0009224D:
    c.esi = R32(c.esp + 0x14u);  // 0009224D mov esi, [esp+0x14]
    SetLow8(c.edx, (c.eax & 0xFF));  // 00092251 mov dl, al
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 00092253 neg dl
    SetLow8(c.edx, (c.edx & 0xFF) & 0x7u);  // 00092255 and dl, 0x07
    W8(c.esi + 0x4u, uint8_t((c.edx & 0xFF)));  // 00092258 mov byte ptr [esi+0x04], dl
    c.edx = 0x20u;  // 0009225B mov edx, 0x20
    c.edx = c.edx - c.eax;  // 00092260 sub edx, eax
    c.edx = c.edx >> 3u;  // 00092262 shr edx, 0x03
    c.eax = c.edx + c.edi * 1 - 0x8u;  // 00092265 lea eax, [edx+edi*1-0x08]
    c.edi = Pop(c);  // 00092269 pop edi
    W32(c.esi, c.eax);  // 0009226A mov [esi], eax
    c.esi = Pop(c);  // 0009226C pop esi
    c.eax = 0x8u;  // 0009226D mov eax, 0x08
    c.ebp = Pop(c);  // 00092272 pop ebp
    c.eax = c.eax - c.ecx;  // 00092273 sub eax, ecx
    c.ebx = Pop(c);  // 00092275 pop ebx
    return Ret(c);  // 00092276 ret
}

// NAL_EntropyPrefixMode_00092280 (00092280)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00092280(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00092280 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00092281 mov ebx, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 00092285 movzx ecx, byte ptr [ebx+0x04]
    Push(c, c.esi);  // 00092289 push esi
    c.esi = R32(c.ebx);  // 0009228A mov esi, [ebx]
    c.eax = c.esi;  // 0009228C mov eax, esi
    c.eax = c.eax & 0x3u;  // 0009228E and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00092291 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 00092294 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 00092297 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 00092299 add esi, 0x04
    c.edx = 0x20u;  // 0009229C mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 000922A1 shr eax, cl
    c.edx = c.edx - c.ecx;  // 000922A3 sub edx, ecx
    c.ecx = R32(c.esp + 0x18u);  // 000922A5 mov ecx, [esp+0x18]
    Push(c, c.edi);  // 000922A9 push edi
    c.edi = R32(c.esi);  // 000922AA mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 000922AC add esi, 0x04
    if (c.ecx == 0) goto loc_00092365;  // 000922B1 jz 0x00092365
    W32(c.esp + 0x1Cu, c.ecx);  // 000922B7 mov [esp+0x1C], ecx
    Push(c, c.ebp);  // 000922BB push ebp
    // 000922BC lea esp, [esp] (filler)
loc_000922C0:
    if (c.edx >= 0x7u) {  // 000922C3 jb 0x000922C9
        c.ebx = c.eax;  // 000922C5 mov ebx, eax
        goto loc_000922D1;  // 000922C7 jmp 0x000922D1
    }
    c.ebx = c.edi;  // 000922C9 mov ebx, edi
    c.ecx = c.edx;  // 000922CB mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 000922CD shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 000922CF or ebx, eax
loc_000922D1:
    c.ebx = c.ebx & 0x7Fu;  // 000922D1 and ebx, 0x7F
    c.ebp = c.ebx;  // 000922D4 mov ebp, ebx
    c.ebp = c.ebp & 0x3u;  // 000922D6 and ebp, 0x03
    if (c.ebp != 0) {  // 000922D9 jz 0x0009230F
        if (c.edx >= 0x2u) {  // 000922DE jb 0x000922F1
            c.ecx = R32(c.esp + 0x18u);  // 000922E0 mov ecx, [esp+0x18]
            c.eax = c.eax >> 2u;  // 000922E4 shr eax, 0x02
            c.edx = c.edx - 0x2u;  // 000922E7 sub edx, 0x02
            c.ebp = c.ebp + 0xFFFFFFFEu;  // 000922EA add ebp, 0xFFFFFFFE
            W32(c.ecx, c.ebp);  // 000922ED mov [ecx], ebp
            goto loc_00092343;  // 000922EF jmp 0x00092343
        }
        c.ecx = 0x2u;  // 000922F1 mov ecx, 0x02
        c.ecx = c.ecx - c.edx;  // 000922F6 sub ecx, edx
        c.eax = c.edi;  // 000922F8 mov eax, edi
        c.edi = R32(c.esi);  // 000922FA mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 000922FC shr eax, cl
        c.ecx = R32(c.esp + 0x18u);  // 000922FE mov ecx, [esp+0x18]
        c.esi = c.esi + 0x4u;  // 00092302 add esi, 0x04
        c.edx = c.edx + 0x1Eu;  // 00092305 add edx, 0x1E
        c.ebp = c.ebp + 0xFFFFFFFEu;  // 00092308 add ebp, 0xFFFFFFFE
        W32(c.ecx, c.ebp);  // 0009230B mov [ecx], ebp
        goto loc_00092343;  // 0009230D jmp 0x00092343
    }
    if (c.edx >= 0x7u) {  // 00092312 jb 0x0009231C
        c.eax = c.eax >> 7u;  // 00092314 shr eax, 0x07
        c.edx = c.edx - 0x7u;  // 00092317 sub edx, 0x07
        goto loc_0009232F;  // 0009231A jmp 0x0009232F
    }
    c.ecx = 0x7u;  // 0009231C mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 00092321 sub ecx, edx
    c.eax = c.edi;  // 00092323 mov eax, edi
    c.edi = R32(c.esi);  // 00092325 mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 00092327 shr eax, cl
    c.esi = c.esi + 0x4u;  // 00092329 add esi, 0x04
    c.edx = c.edx + 0x19u;  // 0009232C add edx, 0x19
loc_0009232F:
    c.ebx = uint32_t(int32_t(c.ebx) >> 2u);  // 0009232F sar ebx, 0x02
    ua = (c.ebx & 0xFF); ub = 0x10u;
    c.ecx = c.ebx - 0xEu;  // 00092335 lea ecx, [ebx-0x0E]
    if ((ua & ub) == 0) {  // 00092338 jnz 0x0009233D
        c.ecx = c.ebx - 0x11u;  // 0009233A lea ecx, [ebx-0x11]
    }
    c.ebx = R32(c.esp + 0x18u);  // 0009233D mov ebx, [esp+0x18]
    W32(c.ebx, c.ecx);  // 00092341 mov [ebx], ecx
loc_00092343:
    c.ecx = R32(c.esp + 0x1Cu);  // 00092343 mov ecx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 00092347 mov ebx, [esp+0x18]
    c.ebx = c.ebx + c.ecx;  // 0009234B add ebx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 0009234D mov ecx, [esp+0x20]
    c.ecx = c.ecx - 1u;  // 00092351 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 00092352 mov [esp+0x18], ebx
    W32(c.esp + 0x20u, c.ecx);  // 00092356 mov [esp+0x20], ecx
    if (ua != 0) goto loc_000922C0;  // 0009235A jnz 0x000922C0
    c.ebx = R32(c.esp + 0x14u);  // 00092360 mov ebx, [esp+0x14]
    c.ebp = Pop(c);  // 00092364 pop ebp
loc_00092365:
    SetLow8(c.eax, (c.edx & 0xFF));  // 00092365 mov al, dl
    c.ecx = 0x20u;  // 00092367 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0009236C sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0009236E neg al
    c.ecx = c.ecx >> 3u;  // 00092370 shr ecx, 0x03
    c.edi = Pop(c);  // 00092373 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00092374 and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092376 lea edx, [ecx+esi*1-0x08]
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0009237A mov byte ptr [ebx+0x04], al
    c.esi = Pop(c);  // 0009237D pop esi
    W32(c.ebx, c.edx);  // 0009237E mov [ebx], edx
    c.eax = 0u;  // 00092380 xor eax, eax
    c.ebx = Pop(c);  // 00092382 pop ebx
    return Ret(c);  // 00092383 ret
}

// NAL_EntropyPrefixMode_000924B0 (000924B0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_000924B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000924B0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000924B4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000924B8 push ebx
    Push(c, c.ebp);  // 000924B9 push ebp
    Push(c, c.esi);  // 000924BA push esi
    Push(c, c.edi);  // 000924BB push edi
    c.edi = R32(c.eax);  // 000924BC mov edi, [eax]
    c.ecx = c.edi;  // 000924BE mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 000924C0 and ecx, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000924C3 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 000924C6 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 000924C8 mov ebx, [edi+0x04]
    c.ecx = c.edx + c.ecx * 8;  // 000924CB lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 000924CE add edi, 0x04
    c.edx = 0x20u;  // 000924D1 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 000924D6 shr esi, cl
    c.edx = c.edx - c.ecx;  // 000924D8 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 000924DA mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 000924DE add edi, 0x04
    if (c.ecx == 0) goto loc_0009260A;  // 000924E3 jz 0x0009260A
    c.ebp = R32(c.esp + 0x18u);  // 000924E9 mov ebp, [esp+0x18]
    // 000924ED lea ecx, [ecx] (filler)
loc_000924F0:
    if (c.edx >= 0x8u) {  // 000924F3 jb 0x000924F9
        c.eax = c.esi;  // 000924F5 mov eax, esi
        goto loc_00092505;  // 000924F7 jmp 0x00092505
    }
    c.ecx = c.edx;  // 000924F9 mov ecx, edx
    c.eax = c.ebx;  // 000924FB mov eax, ebx
    c.eax = c.eax << (c.ecx & 31);  // 000924FD shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 000924FF mov ecx, [esp+0x20]
    c.eax = c.eax | c.esi;  // 00092503 or eax, esi
loc_00092505:
    c.eax = c.eax & 0xFFu;  // 00092505 and eax, 0xFF
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_00092587;  // 0009250C jnz 0x00092587
    if (c.edx >= 0x2u) {  // 00092511 jb 0x0009251B
        c.esi = c.esi >> 2u;  // 00092513 shr esi, 0x02
        c.edx = c.edx - 0x2u;  // 00092516 sub edx, 0x02
        goto loc_00092532;  // 00092519 jmp 0x00092532
    }
    c.ecx = 0x2u;  // 0009251B mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 00092520 sub ecx, edx
    c.esi = c.ebx;  // 00092522 mov esi, ebx
    c.ebx = R32(c.edi);  // 00092524 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00092526 shr esi, cl
    c.ecx = R32(c.esp + 0x20u);  // 00092528 mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009252C add edi, 0x04
    c.edx = c.edx + 0x1Eu;  // 0009252F add edx, 0x1E
loc_00092532:
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00092573;  // 00092534 jnz 0x00092573
    c.eax = 0x8u;  // 00092536 mov eax, 0x08
    if (c.ecx >= c.eax) goto loc_00092550;  // 0009253D jnb 0x00092550
    ua = c.ecx;
    c.eax = c.ecx;  // 00092541 mov eax, ecx
    if (ua == 0) goto loc_0009255E;  // 00092543 jz 0x0009255E
    goto loc_00092550;  // 00092545 jmp 0x00092550
loc_00092550:
    W32(c.ebp, 0x0u);  // 00092550 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00092557 add ebp, [esp+0x1C]
    c.eax = c.eax - 1u;  // 0009255B dec eax
    if (c.eax != 0) goto loc_00092550;  // 0009255C jnz 0x00092550
loc_0009255E:
    if (c.ecx < 0x8u) goto loc_0009262B;  // 00092561 jb 0x0009262B
    c.ecx = c.ecx - 0x8u;  // 00092567 sub ecx, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 0009256A mov [esp+0x20], ecx
    goto loc_000925FE;  // 0009256E jmp 0x000925FE
loc_00092573:
    c.eax = R32(c.esp + 0x1Cu);  // 00092573 mov eax, [esp+0x1C]
    W32(c.ebp, 0x0u);  // 00092577 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + c.eax;  // 0009257E add ebp, eax
    c.ecx = c.ecx - 1u;  // 00092580 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 00092581 mov [esp+0x20], ecx
    goto loc_000925FE;  // 00092585 jmp 0x000925FE
loc_00092587:
    if (((c.eax & 0xFF) & 0x2u) == 0) {  // 00092589 jnz 0x000925BF
        c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0009258B sar eax, 0x01
        c.eax = c.eax & 0x2u;  // 0009258D and eax, 0x02
        c.eax = c.eax - 1u;  // 00092590 dec eax
        W32(c.ebp, c.eax);  // 00092591 mov [ebp], eax
        c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00092594 add ebp, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 00092598 dec ecx
        ua = c.edx; ub = 0x3u;
        W32(c.esp + 0x20u, c.ecx);  // 0009259C mov [esp+0x20], ecx
        if (ua >= ub) {  // 000925A0 jb 0x000925AA
            c.esi = c.esi >> 3u;  // 000925A2 shr esi, 0x03
            c.edx = c.edx - 0x3u;  // 000925A5 sub edx, 0x03
            goto loc_000925FE;  // 000925A8 jmp 0x000925FE
        }
        c.ecx = 0x3u;  // 000925AA mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 000925AF sub ecx, edx
        c.esi = c.ebx;  // 000925B1 mov esi, ebx
        c.ebx = R32(c.edi);  // 000925B3 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000925B5 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000925B7 add edi, 0x04
        c.edx = c.edx + 0x1Du;  // 000925BA add edx, 0x1D
        goto loc_000925FA;  // 000925BD jmp 0x000925FA
    }
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 000925BF sar eax, 0x02
    if (((c.eax & 0xFF) & 0x20u) != 0) {  // 000925C4 jz 0x000925CB
        c.eax = c.eax + 0xFFFFFFE2u;  // 000925C6 add eax, 0xFFFFFFE2
        goto loc_000925CE;  // 000925C9 jmp 0x000925CE
    }
    c.eax = c.eax + 0xFFFFFFDFu;  // 000925CB add eax, 0xFFFFFFDF
loc_000925CE:
    W32(c.ebp, c.eax);  // 000925CE mov [ebp], eax
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 000925D1 add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 000925D5 dec ecx
    ua = c.edx; ub = 0x8u;
    W32(c.esp + 0x20u, c.ecx);  // 000925D9 mov [esp+0x20], ecx
    if (ua >= ub) {  // 000925DD jb 0x000925E7
        c.esi = c.esi >> 8u;  // 000925DF shr esi, 0x08
        c.edx = c.edx - 0x8u;  // 000925E2 sub edx, 0x08
        goto loc_000925FE;  // 000925E5 jmp 0x000925FE
    }
    c.ecx = 0x8u;  // 000925E7 mov ecx, 0x08
    c.ecx = c.ecx - c.edx;  // 000925EC sub ecx, edx
    c.esi = c.ebx;  // 000925EE mov esi, ebx
    c.ebx = R32(c.edi);  // 000925F0 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000925F2 shr esi, cl
    c.edi = c.edi + 0x4u;  // 000925F4 add edi, 0x04
    c.edx = c.edx + 0x18u;  // 000925F7 add edx, 0x18
loc_000925FA:
    c.ecx = R32(c.esp + 0x20u);  // 000925FA mov ecx, [esp+0x20]
loc_000925FE:
    if (c.ecx != 0) goto loc_000924F0;  // 00092600 jnz 0x000924F0
    c.eax = R32(c.esp + 0x14u);  // 00092606 mov eax, [esp+0x14]
loc_0009260A:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0009260A mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0009260C neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0009260E and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092611 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092614 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092619 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 0009261B shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 0009261E lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00092622 pop edi
    c.esi = Pop(c);  // 00092623 pop esi
    c.ebp = Pop(c);  // 00092624 pop ebp
    W32(c.eax, c.edx);  // 00092625 mov [eax], edx
    c.eax = 0u;  // 00092627 xor eax, eax
    c.ebx = Pop(c);  // 00092629 pop ebx
    return Ret(c);  // 0009262A ret
loc_0009262B:
    c.esi = R32(c.esp + 0x14u);  // 0009262B mov esi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0009262F mov al, dl
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00092631 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00092633 and al, 0x07
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00092635 mov byte ptr [esi+0x04], al
    c.eax = 0x20u;  // 00092638 mov eax, 0x20
    c.eax = c.eax - c.edx;  // 0009263D sub eax, edx
    c.eax = c.eax >> 3u;  // 0009263F shr eax, 0x03
    c.edx = c.eax + c.edi * 1 - 0x8u;  // 00092642 lea edx, [eax+edi*1-0x08]
    c.edi = Pop(c);  // 00092646 pop edi
    W32(c.esi, c.edx);  // 00092647 mov [esi], edx
    c.esi = Pop(c);  // 00092649 pop esi
    c.eax = 0x8u;  // 0009264A mov eax, 0x08
    c.ebp = Pop(c);  // 0009264F pop ebp
    c.eax = c.eax - c.ecx;  // 00092650 sub eax, ecx
    c.ebx = Pop(c);  // 00092652 pop ebx
    return Ret(c);  // 00092653 ret
}

// NAL_EntropyMode3D (00092F80)
// NAL_EntropyMode3D: raw 32-bit values (cdecl: reader, dst, stride, count), 0x80000000 standing for a run of 8 zeros.
// Returns the zeros of a run that did not fit (8 - the count left), else 0
void NAL_EntropyMode3D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00092F80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00092F81 mov eax, [esp+0x08]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00092F85 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00092F89 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00092F8A mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 00092F8E push ebp
    Push(c, c.esi);  // 00092F8F push esi
    c.esi = R32(c.eax);  // 00092F90 mov esi, [eax]
    c.ecx = c.esi;  // 00092F92 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00092F94 and esi, 0xFFFFFFFC
    Push(c, c.edi);  // 00092F97 push edi
    c.edi = R32(c.esi);  // 00092F98 mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00092F9A and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00092F9D lea ecx, [edx+ecx*8]
    c.edx = R32(c.esi + 0x4u);  // 00092FA0 mov edx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 00092FA3 add esi, 0x04
    W32(c.esp + 0x10u, c.edx);  // 00092FA6 mov [esp+0x10], edx
    c.edx = 0x20u;  // 00092FAA mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00092FAF shr edi, cl
    c.esi = c.esi + 0x4u;  // 00092FB1 add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00092FB4 sub edx, ecx
    if (c.ebx == 0) goto loc_0009303C;  // 00092FB8 jz 0x0009303C
    c.ebp = R32(c.esp + 0x1Cu);  // 00092FBE mov ebp, [esp+0x1C]
loc_00092FC2:
    if (c.edx == 0x20u) {  // 00092FC5 jnz 0x00092FCF
        c.eax = c.edi;  // 00092FC7 mov eax, edi
        c.edi = 0u;  // 00092FC9 xor edi, edi
        c.edx = 0u;  // 00092FCB xor edx, edx
        goto loc_00092FF1;  // 00092FCD jmp 0x00092FF1
    }
    c.eax = R32(c.esp + 0x10u);  // 00092FCF mov eax, [esp+0x10]
    c.ecx = c.edx;  // 00092FD3 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092FD5 shl eax, cl
    c.ecx = 0x1Fu;  // 00092FD7 mov ecx, 0x1F
    c.ecx = c.ecx - c.edx;  // 00092FDC sub ecx, edx
    c.eax = c.eax | c.edi;  // 00092FDE or eax, edi
    c.edi = R32(c.esp + 0x10u);  // 00092FE0 mov edi, [esp+0x10]
    c.edi = c.edi >> 1u;  // 00092FE4 shr edi, 0x01
    c.edi = c.edi >> (c.ecx & 31);  // 00092FE6 shr edi, cl
    c.ecx = R32(c.esi);  // 00092FE8 mov ecx, [esi]
    W32(c.esp + 0x10u, c.ecx);  // 00092FEA mov [esp+0x10], ecx
    c.esi = c.esi + 0x4u;  // 00092FEE add esi, 0x04
loc_00092FF1:
    if (c.eax != 0x80000000u) goto loc_0009302A;  // 00092FF6 jnz 0x0009302A
    c.eax = 0x8u;  // 00092FF8 mov eax, 0x08
    if (c.ebx >= c.eax) goto loc_00093010;  // 00092FFF jnb 0x00093010
    ua = c.ebx;
    c.eax = c.ebx;  // 00093003 mov eax, ebx
    if (ua == 0) goto loc_00093020;  // 00093005 jz 0x00093020
    goto loc_00093010;  // 00093007 jmp 0x00093010
loc_00093010:
    c.ecx = R32(c.esp + 0x20u);  // 00093010 mov ecx, [esp+0x20]
    W32(c.ebp, 0x0u);  // 00093014 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + c.ecx;  // 0009301B add ebp, ecx
    c.eax = c.eax - 1u;  // 0009301D dec eax
    if (c.eax != 0) goto loc_00093010;  // 0009301E jnz 0x00093010
loc_00093020:
    if (c.ebx < 0x8u) goto loc_0009305E;  // 00093023 jb 0x0009305E
    c.ebx = c.ebx - 0x8u;  // 00093025 sub ebx, 0x08
    goto loc_00093034;  // 00093028 jmp 0x00093034
loc_0009302A:
    c.ecx = R32(c.esp + 0x20u);  // 0009302A mov ecx, [esp+0x20]
    W32(c.ebp, c.eax);  // 0009302E mov [ebp], eax
    c.ebp = c.ebp + c.ecx;  // 00093031 add ebp, ecx
    c.ebx = c.ebx - 1u;  // 00093033 dec ebx
loc_00093034:
    if (c.ebx != 0) goto loc_00092FC2;  // 00093036 jnz 0x00092FC2
    c.eax = R32(c.esp + 0x18u);  // 00093038 mov eax, [esp+0x18]
loc_0009303C:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0009303C mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0009303E neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00093040 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00093043 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00093046 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0009304B sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 0009304D shr ecx, 0x03
    c.edi = Pop(c);  // 00093050 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00093051 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00093055 pop esi
    c.ebp = Pop(c);  // 00093056 pop ebp
    W32(c.eax, c.edx);  // 00093057 mov [eax], edx
    c.eax = 0u;  // 00093059 xor eax, eax
    c.ebx = Pop(c);  // 0009305B pop ebx
    c.ecx = Pop(c);  // 0009305C pop ecx
    return Ret(c);  // 0009305D ret
loc_0009305E:
    c.edi = R32(c.esp + 0x18u);  // 0009305E mov edi, [esp+0x18]
    SetLow8(c.eax, (c.edx & 0xFF));  // 00093062 mov al, dl
    c.ecx = 0x20u;  // 00093064 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00093069 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0009306B neg al
    c.ecx = c.ecx >> 3u;  // 0009306D shr ecx, 0x03
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00093070 and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00093072 lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00093076 mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 00093079 mov [edi], edx
    c.edi = Pop(c);  // 0009307B pop edi
    c.esi = Pop(c);  // 0009307C pop esi
    c.eax = 0x8u;  // 0009307D mov eax, 0x08
    c.ebp = Pop(c);  // 00093082 pop ebp
    c.eax = c.eax - c.ebx;  // 00093083 sub eax, ebx
    c.ebx = Pop(c);  // 00093085 pop ebx
    c.ecx = Pop(c);  // 00093086 pop ecx
    return Ret(c);  // 00093087 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00091F50) { decomp::exact::NAL_EntropyPrefixMode(ctx); }
DECOMP_FUNC(000920D0) { decomp::exact::NAL_EntropyPrefixMode_000920D0(ctx); }
DECOMP_FUNC(00092280) { decomp::exact::NAL_EntropyPrefixMode_00092280(ctx); }
DECOMP_FUNC(000924B0) { decomp::exact::NAL_EntropyPrefixMode_000924B0(ctx); }
DECOMP_FUNC(00092F80) { decomp::exact::NAL_EntropyMode3D(ctx); }
