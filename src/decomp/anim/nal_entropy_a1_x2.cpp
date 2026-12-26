// anim/nal_entropy: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_EntropyZeros (0008F440)
// the modes that read nothing (cdecl: reader, dst, stride, count): count zeros at dst, stride bytes apart. 0
void NAL_EntropyZeros(X86Context& c) {
    c.ecx = R32(c.esp + 0x10u);  // 0008F440 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0008F45B;  // 0008F446 jz 0x0008F45B
    c.edx = R32(c.esp + 0xCu);  // 0008F448 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0008F44C mov eax, [esp+0x08]
loc_0008F450:
    W32(c.eax, 0x0u);  // 0008F450 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.edx;  // 0008F456 add eax, edx
    c.ecx = c.ecx - 1u;  // 0008F458 dec ecx
    if (c.ecx != 0) goto loc_0008F450;  // 0008F459 jnz 0x0008F450
loc_0008F45B:
    c.eax = 0u;  // 0008F45B xor eax, eax
    return Ret(c);  // 0008F45D ret
}

// NAL_EntropyMode01 (0008F460)
// NAL_EntropyMode01: one value per 2-bit code (cdecl: reader, dst, stride, count): a clear low bit is 0 (one bit
// read), else the code minus 2 (two bits read); bits come low first from the reader's words. The count and dst arg
// slots are the game's loop counters. Returns 0
void NAL_EntropyMode01(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008F460 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0008F461 mov ebp, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebp + 0x4u));  // 0008F465 movzx ecx, byte ptr [ebp+0x04]
    Push(c, c.esi);  // 0008F469 push esi
    c.esi = R32(c.ebp);  // 0008F46A mov esi, [ebp]
    c.eax = c.esi;  // 0008F46D mov eax, esi
    c.eax = c.eax & 0x3u;  // 0008F46F and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008F472 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 0008F475 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 0008F478 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0008F47A add esi, 0x04
    c.edx = 0x20u;  // 0008F47D mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 0008F482 shr eax, cl
    c.edx = c.edx - c.ecx;  // 0008F484 sub edx, ecx
    c.ecx = R32(c.esp + 0x18u);  // 0008F486 mov ecx, [esp+0x18]
    Push(c, c.edi);  // 0008F48A push edi
    c.edi = R32(c.esi);  // 0008F48B mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 0008F48D add esi, 0x04
    if (c.ecx == 0) goto loc_0008F533;  // 0008F492 jz 0x0008F533
    W32(c.esp + 0x10u, c.ecx);  // 0008F498 mov [esp+0x10], ecx
    Push(c, c.ebx);  // 0008F49C push ebx
    // 0008F49D lea ecx, [ecx] (filler)
loc_0008F4A0:
    if (c.edx >= 0x2u) {  // 0008F4A3 jb 0x0008F4A9
        c.ebx = c.eax;  // 0008F4A5 mov ebx, eax
        goto loc_0008F4B1;  // 0008F4A7 jmp 0x0008F4B1
    }
    c.ebx = c.edi;  // 0008F4A9 mov ebx, edi
    c.ecx = c.edx;  // 0008F4AB mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 0008F4AD shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 0008F4AF or ebx, eax
loc_0008F4B1:
    c.ebx = c.ebx & 0x3u;  // 0008F4B1 and ebx, 0x03
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 0008F4B7 jnz 0x0008F4EC
        if (c.edx >= 0x1u) {  // 0008F4BC jb 0x0008F4CD
            c.ecx = R32(c.esp + 0x18u);  // 0008F4BE mov ecx, [esp+0x18]
            c.eax = c.eax >> 1u;  // 0008F4C2 shr eax, 0x01
            c.edx = c.edx - 1u;  // 0008F4C4 dec edx
            W32(c.ecx, 0x0u);  // 0008F4C5 mov dword ptr [ecx], 0x00
            goto loc_0008F515;  // 0008F4CB jmp 0x0008F515
        }
        c.ecx = 0x1u;  // 0008F4CD mov ecx, 0x01
        c.ecx = c.ecx - c.edx;  // 0008F4D2 sub ecx, edx
        c.eax = c.edi;  // 0008F4D4 mov eax, edi
        c.edi = R32(c.esi);  // 0008F4D6 mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 0008F4D8 shr eax, cl
        c.ecx = R32(c.esp + 0x18u);  // 0008F4DA mov ecx, [esp+0x18]
        c.esi = c.esi + 0x4u;  // 0008F4DE add esi, 0x04
        c.edx = c.edx + 0x1Fu;  // 0008F4E1 add edx, 0x1F
        W32(c.ecx, 0x0u);  // 0008F4E4 mov dword ptr [ecx], 0x00
        goto loc_0008F515;  // 0008F4EA jmp 0x0008F515
    }
    if (c.edx >= 0x2u) {  // 0008F4EF jb 0x0008F4F9
        c.eax = c.eax >> 2u;  // 0008F4F1 shr eax, 0x02
        c.edx = c.edx - 0x2u;  // 0008F4F4 sub edx, 0x02
        goto loc_0008F50C;  // 0008F4F7 jmp 0x0008F50C
    }
    c.ecx = 0x2u;  // 0008F4F9 mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 0008F4FE sub ecx, edx
    c.eax = c.edi;  // 0008F500 mov eax, edi
    c.edi = R32(c.esi);  // 0008F502 mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008F504 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008F506 add esi, 0x04
    c.edx = c.edx + 0x1Eu;  // 0008F509 add edx, 0x1E
loc_0008F50C:
    c.ecx = R32(c.esp + 0x18u);  // 0008F50C mov ecx, [esp+0x18]
    c.ebx = c.ebx + 0xFFFFFFFEu;  // 0008F510 add ebx, 0xFFFFFFFE
    W32(c.ecx, c.ebx);  // 0008F513 mov [ecx], ebx
loc_0008F515:
    c.ecx = R32(c.esp + 0x1Cu);  // 0008F515 mov ecx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 0008F519 mov ebx, [esp+0x18]
    c.ebx = c.ebx + c.ecx;  // 0008F51D add ebx, ecx
    c.ecx = R32(c.esp + 0x14u);  // 0008F51F mov ecx, [esp+0x14]
    c.ecx = c.ecx - 1u;  // 0008F523 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 0008F524 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.ecx);  // 0008F528 mov [esp+0x14], ecx
    if (ua != 0) goto loc_0008F4A0;  // 0008F52C jnz 0x0008F4A0
    c.ebx = Pop(c);  // 0008F532 pop ebx
loc_0008F533:
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008F533 mov al, dl
    c.ecx = 0x20u;  // 0008F535 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008F53A sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008F53C neg al
    c.ecx = c.ecx >> 3u;  // 0008F53E shr ecx, 0x03
    c.edi = Pop(c);  // 0008F541 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008F542 and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008F544 lea edx, [ecx+esi*1-0x08]
    W8(c.ebp + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008F548 mov byte ptr [ebp+0x04], al
    c.esi = Pop(c);  // 0008F54B pop esi
    W32(c.ebp, c.edx);  // 0008F54C mov [ebp], edx
    c.eax = 0u;  // 0008F54F xor eax, eax
    c.ebp = Pop(c);  // 0008F551 pop ebp
    return Ret(c);  // 0008F552 ret
}

// NAL_EntropyPrefixMode (0008F560)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 0008F560 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 0008F564 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 0008F568 push ebx
    Push(c, c.ebp);  // 0008F569 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0008F56A mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0008F56E push esi
    Push(c, c.edi);  // 0008F56F push edi
    c.edi = R32(c.edx);  // 0008F570 mov edi, [edx]
    c.eax = c.edi;  // 0008F572 mov eax, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 0008F574 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 0008F577 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 0008F579 mov ebx, [edi+0x04]
    c.eax = c.eax & 0x3u;  // 0008F57C and eax, 0x03
    c.ecx = c.ecx + c.eax * 8;  // 0008F57F lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 0008F582 add edi, 0x04
    c.eax = 0x20u;  // 0008F585 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 0008F58A shr esi, cl
    c.edi = c.edi + 0x4u;  // 0008F58C add edi, 0x04
    c.eax = c.eax - c.ecx;  // 0008F58F sub eax, ecx
    if (c.ebp == 0) goto loc_0008F6EF;  // 0008F593 jz 0x0008F6EF
    // 0008F599 lea esp, [esp] (filler)
loc_0008F5A0:
    if (c.eax >= 0x4u) {  // 0008F5A3 jb 0x0008F5A9
        c.edx = c.esi;  // 0008F5A5 mov edx, esi
        goto loc_0008F5B1;  // 0008F5A7 jmp 0x0008F5B1
    }
    c.edx = c.ebx;  // 0008F5A9 mov edx, ebx
    c.ecx = c.eax;  // 0008F5AB mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0008F5AD shl edx, cl
    c.edx = c.edx | c.esi;  // 0008F5AF or edx, esi
loc_0008F5B1:
    c.edx = c.edx & 0xFu;  // 0008F5B1 and edx, 0x0F
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_0008F616;  // 0008F5B7 jnz 0x0008F616
    if (c.eax >= 0x1u) {  // 0008F5BC jb 0x0008F5C3
        c.esi = c.esi >> 1u;  // 0008F5BE shr esi, 0x01
        c.eax = c.eax - 1u;  // 0008F5C0 dec eax
        goto loc_0008F5D6;  // 0008F5C1 jmp 0x0008F5D6
    }
    c.ecx = 0x1u;  // 0008F5C3 mov ecx, 0x01
    c.ecx = c.ecx - c.eax;  // 0008F5C8 sub ecx, eax
    c.esi = c.ebx;  // 0008F5CA mov esi, ebx
    c.ebx = R32(c.edi);  // 0008F5CC mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0008F5CE shr esi, cl
    c.edi = c.edi + 0x4u;  // 0008F5D0 add edi, 0x04
    c.eax = c.eax + 0x1Fu;  // 0008F5D3 add eax, 0x1F
loc_0008F5D6:
    c.ecx = 0x7u;  // 0008F5D6 mov ecx, 0x07
    if (c.ebp >= c.ecx) goto loc_0008F5F0;  // 0008F5DD jnb 0x0008F5F0
    ua = c.ebp;
    c.ecx = c.ebp;  // 0008F5E1 mov ecx, ebp
    if (ua == 0) goto loc_0008F605;  // 0008F5E3 jz 0x0008F605
    goto loc_0008F5F0;  // 0008F5E5 jmp 0x0008F5F0
loc_0008F5F0:
    c.edx = R32(c.esp + 0x18u);  // 0008F5F0 mov edx, [esp+0x18]
    W32(c.edx, 0x0u);  // 0008F5F4 mov dword ptr [edx], 0x00
    c.edx = c.edx + R32(c.esp + 0x1Cu);  // 0008F5FA add edx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008F5FE dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 0008F5FF mov [esp+0x18], edx
    if (ua != 0) goto loc_0008F5F0;  // 0008F603 jnz 0x0008F5F0
loc_0008F605:
    if (c.ebp < 0x7u) goto loc_0008F710;  // 0008F608 jb 0x0008F710
    c.ebp = c.ebp - 0x7u;  // 0008F60E sub ebp, 0x07
    goto loc_0008F6E3;  // 0008F611 jmp 0x0008F6E3
loc_0008F616:
    if (((c.edx & 0xFF) & 0x2u) != 0) goto loc_0008F673;  // 0008F619 jnz 0x0008F673
    if (c.eax >= 0x2u) {  // 0008F61E jb 0x0008F628
        c.esi = c.esi >> 2u;  // 0008F620 shr esi, 0x02
        c.eax = c.eax - 0x2u;  // 0008F623 sub eax, 0x02
        goto loc_0008F63B;  // 0008F626 jmp 0x0008F63B
    }
    c.ecx = 0x2u;  // 0008F628 mov ecx, 0x02
    c.ecx = c.ecx - c.eax;  // 0008F62D sub ecx, eax
    c.esi = c.ebx;  // 0008F62F mov esi, ebx
    c.ebx = R32(c.edi);  // 0008F631 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0008F633 shr esi, cl
    c.edi = c.edi + 0x4u;  // 0008F635 add edi, 0x04
    c.eax = c.eax + 0x1Eu;  // 0008F638 add eax, 0x1E
loc_0008F63B:
    c.ecx = 0x2u;  // 0008F63B mov ecx, 0x02
    if (c.ebp >= c.ecx) goto loc_0008F650;  // 0008F642 jnb 0x0008F650
    ua = c.ebp;
    c.ecx = c.ebp;  // 0008F646 mov ecx, ebp
    if (ua == 0) goto loc_0008F665;  // 0008F648 jz 0x0008F665
    // 0008F64A lea ebx, [ebx] (filler)
loc_0008F650:
    c.edx = R32(c.esp + 0x18u);  // 0008F650 mov edx, [esp+0x18]
    W32(c.edx, 0x0u);  // 0008F654 mov dword ptr [edx], 0x00
    c.edx = c.edx + R32(c.esp + 0x1Cu);  // 0008F65A add edx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008F65E dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 0008F65F mov [esp+0x18], edx
    if (ua != 0) goto loc_0008F650;  // 0008F663 jnz 0x0008F650
loc_0008F665:
    if (c.ebp < 0x2u) goto loc_0008F73A;  // 0008F668 jb 0x0008F73A
    c.ebp = c.ebp - 0x2u;  // 0008F66E sub ebp, 0x02
    goto loc_0008F6E3;  // 0008F671 jmp 0x0008F6E3
loc_0008F673:
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 0008F676 jnz 0x0008F6AE
        if (c.eax >= 0x3u) {  // 0008F67B jb 0x0008F68F
            c.ecx = R32(c.esp + 0x18u);  // 0008F67D mov ecx, [esp+0x18]
            c.esi = c.esi >> 3u;  // 0008F681 shr esi, 0x03
            c.eax = c.eax - 0x3u;  // 0008F684 sub eax, 0x03
            W32(c.ecx, 0x0u);  // 0008F687 mov dword ptr [ecx], 0x00
            goto loc_0008F6DA;  // 0008F68D jmp 0x0008F6DA
        }
        c.ecx = 0x3u;  // 0008F68F mov ecx, 0x03
        c.ecx = c.ecx - c.eax;  // 0008F694 sub ecx, eax
        c.esi = c.ebx;  // 0008F696 mov esi, ebx
        c.ebx = R32(c.edi);  // 0008F698 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 0008F69A shr esi, cl
        c.ecx = R32(c.esp + 0x18u);  // 0008F69C mov ecx, [esp+0x18]
        c.edi = c.edi + 0x4u;  // 0008F6A0 add edi, 0x04
        c.eax = c.eax + 0x1Du;  // 0008F6A3 add eax, 0x1D
        W32(c.ecx, 0x0u);  // 0008F6A6 mov dword ptr [ecx], 0x00
        goto loc_0008F6DA;  // 0008F6AC jmp 0x0008F6DA
    }
    if (c.eax >= 0x4u) {  // 0008F6B1 jb 0x0008F6BB
        c.esi = c.esi >> 4u;  // 0008F6B3 shr esi, 0x04
        c.eax = c.eax - 0x4u;  // 0008F6B6 sub eax, 0x04
        goto loc_0008F6CE;  // 0008F6B9 jmp 0x0008F6CE
    }
    c.ecx = 0x4u;  // 0008F6BB mov ecx, 0x04
    c.ecx = c.ecx - c.eax;  // 0008F6C0 sub ecx, eax
    c.esi = c.ebx;  // 0008F6C2 mov esi, ebx
    c.ebx = R32(c.edi);  // 0008F6C4 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0008F6C6 shr esi, cl
    c.edi = c.edi + 0x4u;  // 0008F6C8 add edi, 0x04
    c.eax = c.eax + 0x1Cu;  // 0008F6CB add eax, 0x1C
loc_0008F6CE:
    c.ecx = R32(c.esp + 0x18u);  // 0008F6CE mov ecx, [esp+0x18]
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0008F6D2 sar edx, 0x02
    c.edx = c.edx - 0x2u;  // 0008F6D5 sub edx, 0x02
    W32(c.ecx, c.edx);  // 0008F6D8 mov [ecx], edx
loc_0008F6DA:
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 0008F6DA add ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 0008F6DE mov [esp+0x18], ecx
    c.ebp = c.ebp - 1u;  // 0008F6E2 dec ebp
loc_0008F6E3:
    if (c.ebp != 0) goto loc_0008F5A0;  // 0008F6E5 jnz 0x0008F5A0
    c.edx = R32(c.esp + 0x14u);  // 0008F6EB mov edx, [esp+0x14]
loc_0008F6EF:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0008F6EF mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0008F6F1 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0008F6F3 and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0008F6F6 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 0008F6F9 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 0008F6FE sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 0008F700 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 0008F703 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 0008F707 pop edi
    c.esi = Pop(c);  // 0008F708 pop esi
    c.ebp = Pop(c);  // 0008F709 pop ebp
    W32(c.edx, c.eax);  // 0008F70A mov [edx], eax
    c.eax = 0u;  // 0008F70C xor eax, eax
    c.ebx = Pop(c);  // 0008F70E pop ebx
    return Ret(c);  // 0008F70F ret
loc_0008F710:
    c.ecx = R32(c.esp + 0x14u);  // 0008F710 mov ecx, [esp+0x14]
    SetLow8(c.edx, (c.eax & 0xFF));  // 0008F714 mov dl, al
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 0008F716 neg dl
    SetLow8(c.edx, (c.edx & 0xFF) & 0x7u);  // 0008F718 and dl, 0x07
    W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 0008F71B mov byte ptr [ecx+0x04], dl
    c.edx = 0x20u;  // 0008F71E mov edx, 0x20
    c.edx = c.edx - c.eax;  // 0008F723 sub edx, eax
    c.edx = c.edx >> 3u;  // 0008F725 shr edx, 0x03
    c.eax = c.edx + c.edi * 1 - 0x8u;  // 0008F728 lea eax, [edx+edi*1-0x08]
    c.edi = Pop(c);  // 0008F72C pop edi
    W32(c.ecx, c.eax);  // 0008F72D mov [ecx], eax
    c.eax = 0x7u;  // 0008F72F mov eax, 0x07
    c.esi = Pop(c);  // 0008F734 pop esi
    c.eax = c.eax - c.ebp;  // 0008F735 sub eax, ebp
    c.ebp = Pop(c);  // 0008F737 pop ebp
    c.ebx = Pop(c);  // 0008F738 pop ebx
    return Ret(c);  // 0008F739 ret
loc_0008F73A:
    c.ecx = R32(c.esp + 0x14u);  // 0008F73A mov ecx, [esp+0x14]
    SetLow8(c.edx, (c.eax & 0xFF));  // 0008F73E mov dl, al
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 0008F740 neg dl
    SetLow8(c.edx, (c.edx & 0xFF) & 0x7u);  // 0008F742 and dl, 0x07
    W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 0008F745 mov byte ptr [ecx+0x04], dl
    c.edx = 0x20u;  // 0008F748 mov edx, 0x20
    c.edx = c.edx - c.eax;  // 0008F74D sub edx, eax
    c.edx = c.edx >> 3u;  // 0008F74F shr edx, 0x03
    c.eax = c.edx + c.edi * 1 - 0x8u;  // 0008F752 lea eax, [edx+edi*1-0x08]
    c.edi = Pop(c);  // 0008F756 pop edi
    W32(c.ecx, c.eax);  // 0008F757 mov [ecx], eax
    c.eax = 0x2u;  // 0008F759 mov eax, 0x02
    c.esi = Pop(c);  // 0008F75E pop esi
    c.eax = c.eax - c.ebp;  // 0008F75F sub eax, ebp
    c.ebp = Pop(c);  // 0008F761 pop ebp
    c.ebx = Pop(c);  // 0008F762 pop ebx
    return Ret(c);  // 0008F763 ret
}

// NAL_EntropyPrefixMode_0008F770 (0008F770)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_0008F770(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0008F770 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0008F771 mov ebx, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 0008F775 movzx ecx, byte ptr [ebx+0x04]
    Push(c, c.ebp);  // 0008F779 push ebp
    Push(c, c.esi);  // 0008F77A push esi
    c.esi = R32(c.ebx);  // 0008F77B mov esi, [ebx]
    c.eax = c.esi;  // 0008F77D mov eax, esi
    c.eax = c.eax & 0x3u;  // 0008F77F and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008F782 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 0008F785 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 0008F788 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0008F78A add esi, 0x04
    c.edx = 0x20u;  // 0008F78D mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 0008F792 shr eax, cl
    c.edx = c.edx - c.ecx;  // 0008F794 sub edx, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0008F796 mov ecx, [esp+0x1C]
    Push(c, c.edi);  // 0008F79A push edi
    c.edi = R32(c.esi);  // 0008F79B mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 0008F79D add esi, 0x04
    if (c.ecx == 0) goto loc_0008F89C;  // 0008F7A2 jz 0x0008F89C
    c.ebp = R32(c.esp + 0x18u);  // 0008F7A8 mov ebp, [esp+0x18]
    // 0008F7AC lea esp, [esp] (filler)
loc_0008F7B0:
    if (c.edx >= 0x3u) {  // 0008F7B3 jb 0x0008F7B9
        c.ebx = c.eax;  // 0008F7B5 mov ebx, eax
        goto loc_0008F7C1;  // 0008F7B7 jmp 0x0008F7C1
    }
    c.ebx = c.edi;  // 0008F7B9 mov ebx, edi
    c.ecx = c.edx;  // 0008F7BB mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 0008F7BD shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 0008F7BF or ebx, eax
loc_0008F7C1:
    c.ebx = c.ebx & 0x7u;  // 0008F7C1 and ebx, 0x07
    if (((c.ebx & 0xFF) & 0x1u) != 0) goto loc_0008F820;  // 0008F7C7 jnz 0x0008F820
    if (c.edx >= 0x1u) {  // 0008F7CC jb 0x0008F7D3
        c.eax = c.eax >> 1u;  // 0008F7CE shr eax, 0x01
        c.edx = c.edx - 1u;  // 0008F7D0 dec edx
        goto loc_0008F7E6;  // 0008F7D1 jmp 0x0008F7E6
    }
    c.ecx = 0x1u;  // 0008F7D3 mov ecx, 0x01
    c.ecx = c.ecx - c.edx;  // 0008F7D8 sub ecx, edx
    c.eax = c.edi;  // 0008F7DA mov eax, edi
    c.edi = R32(c.esi);  // 0008F7DC mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008F7DE shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008F7E0 add esi, 0x04
    c.edx = c.edx + 0x1Fu;  // 0008F7E3 add edx, 0x1F
loc_0008F7E6:
    c.ebx = R32(c.esp + 0x20u);  // 0008F7E6 mov ebx, [esp+0x20]
    c.ecx = 0x3u;  // 0008F7EA mov ecx, 0x03
    if (c.ebx >= c.ecx) goto loc_0008F800;  // 0008F7F1 jnb 0x0008F800
    ua = c.ebx;
    c.ecx = c.ebx;  // 0008F7F5 mov ecx, ebx
    if (ua == 0) goto loc_0008F80E;  // 0008F7F7 jz 0x0008F80E
    // 0008F7F9 lea esp, [esp] (filler)
loc_0008F800:
    W32(c.ebp, 0x0u);  // 0008F800 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 0008F807 add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008F80B dec ecx
    if (c.ecx != 0) goto loc_0008F800;  // 0008F80C jnz 0x0008F800
loc_0008F80E:
    if (c.ebx < 0x3u) goto loc_0008F8BC;  // 0008F811 jb 0x0008F8BC
    c.ebx = c.ebx - 0x3u;  // 0008F817 sub ebx, 0x03
    W32(c.esp + 0x20u, c.ebx);  // 0008F81A mov [esp+0x20], ebx
    goto loc_0008F88C;  // 0008F81E jmp 0x0008F88C
loc_0008F820:
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 0008F823 jnz 0x0008F855
        if (c.edx >= 0x2u) {  // 0008F828 jb 0x0008F839
            c.eax = c.eax >> 2u;  // 0008F82A shr eax, 0x02
            c.edx = c.edx - 0x2u;  // 0008F82D sub edx, 0x02
            W32(c.ebp, 0x0u);  // 0008F830 mov dword ptr [ebp], 0x00
            goto loc_0008F87D;  // 0008F837 jmp 0x0008F87D
        }
        c.ecx = 0x2u;  // 0008F839 mov ecx, 0x02
        c.ecx = c.ecx - c.edx;  // 0008F83E sub ecx, edx
        c.eax = c.edi;  // 0008F840 mov eax, edi
        c.edi = R32(c.esi);  // 0008F842 mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 0008F844 shr eax, cl
        c.esi = c.esi + 0x4u;  // 0008F846 add esi, 0x04
        c.edx = c.edx + 0x1Eu;  // 0008F849 add edx, 0x1E
        W32(c.ebp, 0x0u);  // 0008F84C mov dword ptr [ebp], 0x00
        goto loc_0008F87D;  // 0008F853 jmp 0x0008F87D
    }
    if (c.edx >= 0x3u) {  // 0008F858 jb 0x0008F862
        c.eax = c.eax >> 3u;  // 0008F85A shr eax, 0x03
        c.edx = c.edx - 0x3u;  // 0008F85D sub edx, 0x03
        goto loc_0008F875;  // 0008F860 jmp 0x0008F875
    }
    c.ecx = 0x3u;  // 0008F862 mov ecx, 0x03
    c.ecx = c.ecx - c.edx;  // 0008F867 sub ecx, edx
    c.eax = c.edi;  // 0008F869 mov eax, edi
    c.edi = R32(c.esi);  // 0008F86B mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008F86D shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008F86F add esi, 0x04
    c.edx = c.edx + 0x1Du;  // 0008F872 add edx, 0x1D
loc_0008F875:
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 0008F875 sar ebx, 0x01
    c.ebx = c.ebx - 0x2u;  // 0008F877 sub ebx, 0x02
    W32(c.ebp, c.ebx);  // 0008F87A mov [ebp], ebx
loc_0008F87D:
    c.ebx = R32(c.esp + 0x1Cu);  // 0008F87D mov ebx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0008F881 mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.ebx;  // 0008F885 add ebp, ebx
    c.ecx = c.ecx - 1u;  // 0008F887 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 0008F888 mov [esp+0x20], ecx
loc_0008F88C:
    c.ecx = R32(c.esp + 0x20u);  // 0008F88C mov ecx, [esp+0x20]
    if (c.ecx != 0) goto loc_0008F7B0;  // 0008F892 jnz 0x0008F7B0
    c.ebx = R32(c.esp + 0x14u);  // 0008F898 mov ebx, [esp+0x14]
loc_0008F89C:
    c.ecx = 0x20u;  // 0008F89C mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008F8A1 sub ecx, edx
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008F8A3 mov al, dl
    c.ecx = c.ecx >> 3u;  // 0008F8A5 shr ecx, 0x03
    c.edi = Pop(c);  // 0008F8A8 pop edi
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008F8A9 neg al
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008F8AB lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0008F8AF pop esi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008F8B0 and al, 0x07
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008F8B2 mov byte ptr [ebx+0x04], al
    c.ebp = Pop(c);  // 0008F8B5 pop ebp
    W32(c.ebx, c.edx);  // 0008F8B6 mov [ebx], edx
    c.eax = 0u;  // 0008F8B8 xor eax, eax
    c.ebx = Pop(c);  // 0008F8BA pop ebx
    return Ret(c);  // 0008F8BB ret
loc_0008F8BC:
    c.edi = R32(c.esp + 0x14u);  // 0008F8BC mov edi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008F8C0 mov al, dl
    c.ecx = 0x20u;  // 0008F8C2 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008F8C7 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008F8C9 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008F8CB and al, 0x07
    c.ecx = c.ecx >> 3u;  // 0008F8CD shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008F8D0 lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008F8D4 mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 0008F8D7 mov [edi], edx
    c.edi = Pop(c);  // 0008F8D9 pop edi
    c.esi = Pop(c);  // 0008F8DA pop esi
    c.eax = 0x3u;  // 0008F8DB mov eax, 0x03
    c.ebp = Pop(c);  // 0008F8E0 pop ebp
    c.eax = c.eax - c.ebx;  // 0008F8E1 sub eax, ebx
    c.ebx = Pop(c);  // 0008F8E3 pop ebx
    return Ret(c);  // 0008F8E4 ret
}

// NAL_EntropyPrefixMode_0008F8F0 (0008F8F0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_0008F8F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0008F8F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0008F8F1 mov ebx, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 0008F8F5 movzx ecx, byte ptr [ebx+0x04]
    Push(c, c.ebp);  // 0008F8F9 push ebp
    Push(c, c.esi);  // 0008F8FA push esi
    c.esi = R32(c.ebx);  // 0008F8FB mov esi, [ebx]
    c.eax = c.esi;  // 0008F8FD mov eax, esi
    c.eax = c.eax & 0x3u;  // 0008F8FF and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008F902 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 0008F905 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 0008F908 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0008F90A add esi, 0x04
    c.edx = 0x20u;  // 0008F90D mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 0008F912 shr eax, cl
    c.edx = c.edx - c.ecx;  // 0008F914 sub edx, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0008F916 mov ecx, [esp+0x1C]
    Push(c, c.edi);  // 0008F91A push edi
    c.edi = R32(c.esi);  // 0008F91B mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 0008F91D add esi, 0x04
    if (c.ecx == 0) goto loc_0008FA7D;  // 0008F922 jz 0x0008FA7D
    c.ebp = R32(c.esp + 0x18u);  // 0008F928 mov ebp, [esp+0x18]
    // 0008F92C lea esp, [esp] (filler)
loc_0008F930:
    if (c.edx >= 0x4u) {  // 0008F933 jb 0x0008F939
        c.ebx = c.eax;  // 0008F935 mov ebx, eax
        goto loc_0008F941;  // 0008F937 jmp 0x0008F941
    }
    c.ebx = c.edi;  // 0008F939 mov ebx, edi
    c.ecx = c.edx;  // 0008F93B mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 0008F93D shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 0008F93F or ebx, eax
loc_0008F941:
    c.ebx = c.ebx & 0xFu;  // 0008F941 and ebx, 0x0F
    if (((c.ebx & 0xFF) & 0x1u) != 0) goto loc_0008F9A3;  // 0008F947 jnz 0x0008F9A3
    if (c.edx >= 0x1u) {  // 0008F94C jb 0x0008F953
        c.eax = c.eax >> 1u;  // 0008F94E shr eax, 0x01
        c.edx = c.edx - 1u;  // 0008F950 dec edx
        goto loc_0008F966;  // 0008F951 jmp 0x0008F966
    }
    c.ecx = 0x1u;  // 0008F953 mov ecx, 0x01
    c.ecx = c.ecx - c.edx;  // 0008F958 sub ecx, edx
    c.eax = c.edi;  // 0008F95A mov eax, edi
    c.edi = R32(c.esi);  // 0008F95C mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008F95E shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008F960 add esi, 0x04
    c.edx = c.edx + 0x1Fu;  // 0008F963 add edx, 0x1F
loc_0008F966:
    c.ebx = R32(c.esp + 0x20u);  // 0008F966 mov ebx, [esp+0x20]
    c.ecx = 0x4u;  // 0008F96A mov ecx, 0x04
    if (c.ebx >= c.ecx) goto loc_0008F980;  // 0008F971 jnb 0x0008F980
    ua = c.ebx;
    c.ecx = c.ebx;  // 0008F975 mov ecx, ebx
    if (ua == 0) goto loc_0008F98E;  // 0008F977 jz 0x0008F98E
    // 0008F979 lea esp, [esp] (filler)
loc_0008F980:
    W32(c.ebp, 0x0u);  // 0008F980 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 0008F987 add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008F98B dec ecx
    if (c.ecx != 0) goto loc_0008F980;  // 0008F98C jnz 0x0008F980
loc_0008F98E:
    if (c.ebx < 0x4u) goto loc_0008FA9D;  // 0008F991 jb 0x0008FA9D
    c.ebx = c.ebx - 0x4u;  // 0008F997 sub ebx, 0x04
    W32(c.esp + 0x20u, c.ebx);  // 0008F99A mov [esp+0x20], ebx
    goto loc_0008FA6D;  // 0008F99E jmp 0x0008FA6D
loc_0008F9A3:
    if (((c.ebx & 0xFF) & 0x2u) != 0) goto loc_0008FA00;  // 0008F9A6 jnz 0x0008FA00
    if (c.edx >= 0x2u) {  // 0008F9AB jb 0x0008F9B5
        c.eax = c.eax >> 2u;  // 0008F9AD shr eax, 0x02
        c.edx = c.edx - 0x2u;  // 0008F9B0 sub edx, 0x02
        goto loc_0008F9C8;  // 0008F9B3 jmp 0x0008F9C8
    }
    c.ecx = 0x2u;  // 0008F9B5 mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 0008F9BA sub ecx, edx
    c.eax = c.edi;  // 0008F9BC mov eax, edi
    c.edi = R32(c.esi);  // 0008F9BE mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008F9C0 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008F9C2 add esi, 0x04
    c.edx = c.edx + 0x1Eu;  // 0008F9C5 add edx, 0x1E
loc_0008F9C8:
    c.ebx = R32(c.esp + 0x20u);  // 0008F9C8 mov ebx, [esp+0x20]
    c.ecx = 0x2u;  // 0008F9CC mov ecx, 0x02
    if (c.ebx >= c.ecx) goto loc_0008F9E0;  // 0008F9D3 jnb 0x0008F9E0
    ua = c.ebx;
    c.ecx = c.ebx;  // 0008F9D7 mov ecx, ebx
    if (ua == 0) goto loc_0008F9EE;  // 0008F9D9 jz 0x0008F9EE
    goto loc_0008F9E0;  // 0008F9DB jmp 0x0008F9E0
loc_0008F9E0:
    W32(c.ebp, 0x0u);  // 0008F9E0 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 0008F9E7 add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008F9EB dec ecx
    if (c.ecx != 0) goto loc_0008F9E0;  // 0008F9EC jnz 0x0008F9E0
loc_0008F9EE:
    if (c.ebx < 0x2u) goto loc_0008FAC6;  // 0008F9F1 jb 0x0008FAC6
    c.ebx = c.ebx - 0x2u;  // 0008F9F7 sub ebx, 0x02
    W32(c.esp + 0x20u, c.ebx);  // 0008F9FA mov [esp+0x20], ebx
    goto loc_0008FA6D;  // 0008F9FE jmp 0x0008FA6D
loc_0008FA00:
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0008FA03 jnz 0x0008FA35
        if (c.edx >= 0x3u) {  // 0008FA08 jb 0x0008FA19
            c.eax = c.eax >> 3u;  // 0008FA0A shr eax, 0x03
            c.edx = c.edx - 0x3u;  // 0008FA0D sub edx, 0x03
            W32(c.ebp, 0x0u);  // 0008FA10 mov dword ptr [ebp], 0x00
            goto loc_0008FA5E;  // 0008FA17 jmp 0x0008FA5E
        }
        c.ecx = 0x3u;  // 0008FA19 mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 0008FA1E sub ecx, edx
        c.eax = c.edi;  // 0008FA20 mov eax, edi
        c.edi = R32(c.esi);  // 0008FA22 mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 0008FA24 shr eax, cl
        c.esi = c.esi + 0x4u;  // 0008FA26 add esi, 0x04
        c.edx = c.edx + 0x1Du;  // 0008FA29 add edx, 0x1D
        W32(c.ebp, 0x0u);  // 0008FA2C mov dword ptr [ebp], 0x00
        goto loc_0008FA5E;  // 0008FA33 jmp 0x0008FA5E
    }
    if (c.edx >= 0x4u) {  // 0008FA38 jb 0x0008FA42
        c.eax = c.eax >> 4u;  // 0008FA3A shr eax, 0x04
        c.edx = c.edx - 0x4u;  // 0008FA3D sub edx, 0x04
        goto loc_0008FA55;  // 0008FA40 jmp 0x0008FA55
    }
    c.ecx = 0x4u;  // 0008FA42 mov ecx, 0x04
    c.ecx = c.ecx - c.edx;  // 0008FA47 sub ecx, edx
    c.eax = c.edi;  // 0008FA49 mov eax, edi
    c.edi = R32(c.esi);  // 0008FA4B mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008FA4D shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FA4F add esi, 0x04
    c.edx = c.edx + 0x1Cu;  // 0008FA52 add edx, 0x1C
loc_0008FA55:
    c.ebx = uint32_t(int32_t(c.ebx) >> 2u);  // 0008FA55 sar ebx, 0x02
    c.ebx = c.ebx - 0x2u;  // 0008FA58 sub ebx, 0x02
    W32(c.ebp, c.ebx);  // 0008FA5B mov [ebp], ebx
loc_0008FA5E:
    c.ebx = R32(c.esp + 0x1Cu);  // 0008FA5E mov ebx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0008FA62 mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.ebx;  // 0008FA66 add ebp, ebx
    c.ecx = c.ecx - 1u;  // 0008FA68 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 0008FA69 mov [esp+0x20], ecx
loc_0008FA6D:
    c.ecx = R32(c.esp + 0x20u);  // 0008FA6D mov ecx, [esp+0x20]
    if (c.ecx != 0) goto loc_0008F930;  // 0008FA73 jnz 0x0008F930
    c.ebx = R32(c.esp + 0x14u);  // 0008FA79 mov ebx, [esp+0x14]
loc_0008FA7D:
    c.ecx = 0x20u;  // 0008FA7D mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FA82 sub ecx, edx
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008FA84 mov al, dl
    c.ecx = c.ecx >> 3u;  // 0008FA86 shr ecx, 0x03
    c.edi = Pop(c);  // 0008FA89 pop edi
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008FA8A neg al
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FA8C lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0008FA90 pop esi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008FA91 and al, 0x07
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008FA93 mov byte ptr [ebx+0x04], al
    c.ebp = Pop(c);  // 0008FA96 pop ebp
    W32(c.ebx, c.edx);  // 0008FA97 mov [ebx], edx
    c.eax = 0u;  // 0008FA99 xor eax, eax
    c.ebx = Pop(c);  // 0008FA9B pop ebx
    return Ret(c);  // 0008FA9C ret
loc_0008FA9D:
    c.edi = R32(c.esp + 0x14u);  // 0008FA9D mov edi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008FAA1 mov al, dl
    c.ecx = 0x20u;  // 0008FAA3 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FAA8 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008FAAA neg al
    c.ecx = c.ecx >> 3u;  // 0008FAAC shr ecx, 0x03
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008FAAF and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FAB1 lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008FAB5 mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 0008FAB8 mov [edi], edx
    c.edi = Pop(c);  // 0008FABA pop edi
    c.esi = Pop(c);  // 0008FABB pop esi
    c.eax = 0x4u;  // 0008FABC mov eax, 0x04
    c.ebp = Pop(c);  // 0008FAC1 pop ebp
    c.eax = c.eax - c.ebx;  // 0008FAC2 sub eax, ebx
    c.ebx = Pop(c);  // 0008FAC4 pop ebx
    return Ret(c);  // 0008FAC5 ret
loc_0008FAC6:
    c.edi = R32(c.esp + 0x14u);  // 0008FAC6 mov edi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008FACA mov al, dl
    c.ecx = 0x20u;  // 0008FACC mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FAD1 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008FAD3 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008FAD5 and al, 0x07
    c.ecx = c.ecx >> 3u;  // 0008FAD7 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FADA lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008FADE mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 0008FAE1 mov [edi], edx
    c.edi = Pop(c);  // 0008FAE3 pop edi
    c.esi = Pop(c);  // 0008FAE4 pop esi
    c.eax = 0x2u;  // 0008FAE5 mov eax, 0x02
    c.ebp = Pop(c);  // 0008FAEA pop ebp
    c.eax = c.eax - c.ebx;  // 0008FAEB sub eax, ebx
    c.ebx = Pop(c);  // 0008FAED pop ebx
    return Ret(c);  // 0008FAEE ret
}

// NAL_EntropyPrefixMode_0008FC10 (0008FC10)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_0008FC10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008FC10 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0008FC11 mov ebp, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebp + 0x4u));  // 0008FC15 movzx ecx, byte ptr [ebp+0x04]
    Push(c, c.esi);  // 0008FC19 push esi
    c.esi = R32(c.ebp);  // 0008FC1A mov esi, [ebp]
    c.eax = c.esi;  // 0008FC1D mov eax, esi
    c.eax = c.eax & 0x3u;  // 0008FC1F and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008FC22 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 0008FC25 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 0008FC28 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0008FC2A add esi, 0x04
    c.edx = 0x20u;  // 0008FC2D mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 0008FC32 shr eax, cl
    c.edx = c.edx - c.ecx;  // 0008FC34 sub edx, ecx
    c.ecx = R32(c.esp + 0x18u);  // 0008FC36 mov ecx, [esp+0x18]
    Push(c, c.edi);  // 0008FC3A push edi
    c.edi = R32(c.esi);  // 0008FC3B mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 0008FC3D add esi, 0x04
    if (c.ecx == 0) goto loc_0008FCEA;  // 0008FC42 jz 0x0008FCEA
    W32(c.esp + 0x10u, c.ecx);  // 0008FC48 mov [esp+0x10], ecx
    Push(c, c.ebx);  // 0008FC4C push ebx
    // 0008FC4D lea ecx, [ecx] (filler)
loc_0008FC50:
    if (c.edx >= 0x3u) {  // 0008FC53 jb 0x0008FC59
        c.ebx = c.eax;  // 0008FC55 mov ebx, eax
        goto loc_0008FC61;  // 0008FC57 jmp 0x0008FC61
    }
    c.ebx = c.edi;  // 0008FC59 mov ebx, edi
    c.ecx = c.edx;  // 0008FC5B mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 0008FC5D shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 0008FC5F or ebx, eax
loc_0008FC61:
    c.ebx = c.ebx & 0x7u;  // 0008FC61 and ebx, 0x07
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 0008FC67 jnz 0x0008FC9C
        if (c.edx >= 0x1u) {  // 0008FC6C jb 0x0008FC7D
            c.ecx = R32(c.esp + 0x18u);  // 0008FC6E mov ecx, [esp+0x18]
            c.eax = c.eax >> 1u;  // 0008FC72 shr eax, 0x01
            c.edx = c.edx - 1u;  // 0008FC74 dec edx
            W32(c.ecx, 0x0u);  // 0008FC75 mov dword ptr [ecx], 0x00
            goto loc_0008FCCC;  // 0008FC7B jmp 0x0008FCCC
        }
        c.ecx = 0x1u;  // 0008FC7D mov ecx, 0x01
        c.ecx = c.ecx - c.edx;  // 0008FC82 sub ecx, edx
        c.eax = c.edi;  // 0008FC84 mov eax, edi
        c.edi = R32(c.esi);  // 0008FC86 mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 0008FC88 shr eax, cl
        c.ecx = R32(c.esp + 0x18u);  // 0008FC8A mov ecx, [esp+0x18]
        c.esi = c.esi + 0x4u;  // 0008FC8E add esi, 0x04
        c.edx = c.edx + 0x1Fu;  // 0008FC91 add edx, 0x1F
        W32(c.ecx, 0x0u);  // 0008FC94 mov dword ptr [ecx], 0x00
        goto loc_0008FCCC;  // 0008FC9A jmp 0x0008FCCC
    }
    if (c.edx >= 0x3u) {  // 0008FC9F jb 0x0008FCA9
        c.eax = c.eax >> 3u;  // 0008FCA1 shr eax, 0x03
        c.edx = c.edx - 0x3u;  // 0008FCA4 sub edx, 0x03
        goto loc_0008FCBC;  // 0008FCA7 jmp 0x0008FCBC
    }
    c.ecx = 0x3u;  // 0008FCA9 mov ecx, 0x03
    c.ecx = c.ecx - c.edx;  // 0008FCAE sub ecx, edx
    c.eax = c.edi;  // 0008FCB0 mov eax, edi
    c.edi = R32(c.esi);  // 0008FCB2 mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008FCB4 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FCB6 add esi, 0x04
    c.edx = c.edx + 0x1Du;  // 0008FCB9 add edx, 0x1D
loc_0008FCBC:
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 0008FCBC sar ebx, 0x01
    c.ecx = c.ebx;  // 0008FCBE mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 0008FCC0 sar ecx, 0x01
    c.ecx = c.ecx + c.ebx * 1 - 0x2u;  // 0008FCC2 lea ecx, [ecx+ebx*1-0x02]
    c.ebx = R32(c.esp + 0x18u);  // 0008FCC6 mov ebx, [esp+0x18]
    W32(c.ebx, c.ecx);  // 0008FCCA mov [ebx], ecx
loc_0008FCCC:
    c.ecx = R32(c.esp + 0x1Cu);  // 0008FCCC mov ecx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 0008FCD0 mov ebx, [esp+0x18]
    c.ebx = c.ebx + c.ecx;  // 0008FCD4 add ebx, ecx
    c.ecx = R32(c.esp + 0x14u);  // 0008FCD6 mov ecx, [esp+0x14]
    c.ecx = c.ecx - 1u;  // 0008FCDA dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 0008FCDB mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.ecx);  // 0008FCDF mov [esp+0x14], ecx
    if (ua != 0) goto loc_0008FC50;  // 0008FCE3 jnz 0x0008FC50
    c.ebx = Pop(c);  // 0008FCE9 pop ebx
loc_0008FCEA:
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008FCEA mov al, dl
    c.ecx = 0x20u;  // 0008FCEC mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FCF1 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008FCF3 neg al
    c.ecx = c.ecx >> 3u;  // 0008FCF5 shr ecx, 0x03
    c.edi = Pop(c);  // 0008FCF8 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008FCF9 and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FCFB lea edx, [ecx+esi*1-0x08]
    W8(c.ebp + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008FCFF mov byte ptr [ebp+0x04], al
    c.esi = Pop(c);  // 0008FD02 pop esi
    W32(c.ebp, c.edx);  // 0008FD03 mov [ebp], edx
    c.eax = 0u;  // 0008FD06 xor eax, eax
    c.ebp = Pop(c);  // 0008FD08 pop ebp
    return Ret(c);  // 0008FD09 ret
}

// NAL_EntropyPrefixMode_0008FD10 (0008FD10)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_0008FD10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0008FD10 push ebx
    Push(c, c.ebp);  // 0008FD11 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0008FD12 mov ebp, [esp+0x0C]
    c.ecx = uint32_t(R8(c.ebp + 0x4u));  // 0008FD16 movzx ecx, byte ptr [ebp+0x04]
    Push(c, c.esi);  // 0008FD1A push esi
    c.esi = R32(c.ebp);  // 0008FD1B mov esi, [ebp]
    c.eax = c.esi;  // 0008FD1E mov eax, esi
    c.eax = c.eax & 0x3u;  // 0008FD20 and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008FD23 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 0008FD26 mov ebx, [esi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 0008FD29 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 0008FD2C mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0008FD2E add esi, 0x04
    c.edx = 0x20u;  // 0008FD31 mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 0008FD36 shr eax, cl
    c.edx = c.edx - c.ecx;  // 0008FD38 sub edx, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0008FD3A mov ecx, [esp+0x1C]
    c.esi = c.esi + 0x4u;  // 0008FD3E add esi, 0x04
    if (c.ecx == 0) goto loc_0008FDC7;  // 0008FD43 jz 0x0008FDC7
    W32(c.esp + 0x10u, c.ecx);  // 0008FD49 mov [esp+0x10], ecx
    Push(c, c.edi);  // 0008FD4D push edi
    // 0008FD4E mov edi, edi (filler)
loc_0008FD50:
    if (c.edx >= 0x3u) {  // 0008FD53 jb 0x0008FD59
        c.edi = c.eax;  // 0008FD55 mov edi, eax
        goto loc_0008FD61;  // 0008FD57 jmp 0x0008FD61
    }
    c.edi = c.ebx;  // 0008FD59 mov edi, ebx
    c.ecx = c.edx;  // 0008FD5B mov ecx, edx
    c.edi = c.edi << (c.ecx & 31);  // 0008FD5D shl edi, cl
    c.edi = c.edi | c.eax;  // 0008FD5F or edi, eax
loc_0008FD61:
    c.edi = c.edi & 0x7u;  // 0008FD61 and edi, 0x07
    c.ecx = c.edi;  // 0008FD64 mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 0008FD66 and ecx, 0x03
    if (c.ecx != 0) {  // 0008FD69 jz 0x0008FD8F
        ua = c.edx; ub = 0x2u;
        c.edi = c.ecx;  // 0008FD6E mov edi, ecx
        if (ua >= ub) {  // 0008FD70 jb 0x0008FD7A
            c.eax = c.eax >> 2u;  // 0008FD72 shr eax, 0x02
            c.edx = c.edx - 0x2u;  // 0008FD75 sub edx, 0x02
            goto loc_0008FDAF;  // 0008FD78 jmp 0x0008FDAF
        }
        c.ecx = 0x2u;  // 0008FD7A mov ecx, 0x02
        c.ecx = c.ecx - c.edx;  // 0008FD7F sub ecx, edx
        c.eax = c.ebx;  // 0008FD81 mov eax, ebx
        c.ebx = R32(c.esi);  // 0008FD83 mov ebx, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 0008FD85 shr eax, cl
        c.esi = c.esi + 0x4u;  // 0008FD87 add esi, 0x04
        c.edx = c.edx + 0x1Eu;  // 0008FD8A add edx, 0x1E
        goto loc_0008FDAF;  // 0008FD8D jmp 0x0008FDAF
    }
    if (c.edx >= 0x3u) {  // 0008FD92 jb 0x0008FD9C
        c.eax = c.eax >> 3u;  // 0008FD94 shr eax, 0x03
        c.edx = c.edx - 0x3u;  // 0008FD97 sub edx, 0x03
        goto loc_0008FDAF;  // 0008FD9A jmp 0x0008FDAF
    }
    c.ecx = 0x3u;  // 0008FD9C mov ecx, 0x03
    c.ecx = c.ecx - c.edx;  // 0008FDA1 sub ecx, edx
    c.eax = c.ebx;  // 0008FDA3 mov eax, ebx
    c.ebx = R32(c.esi);  // 0008FDA5 mov ebx, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008FDA7 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FDA9 add esi, 0x04
    c.edx = c.edx + 0x1Du;  // 0008FDAC add edx, 0x1D
loc_0008FDAF:
    c.ecx = R32(c.esp + 0x18u);  // 0008FDAF mov ecx, [esp+0x18]
    c.edi = c.edi + 0xFFFFFFFEu;  // 0008FDB3 add edi, 0xFFFFFFFE
    W32(c.ecx, c.edi);  // 0008FDB6 mov [ecx], edi
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 0008FDB8 add ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 0008FDBC mov [esp+0x18], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 0008FDC0 dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_0008FD50;  // 0008FDC4 jnz 0x0008FD50
    c.edi = Pop(c);  // 0008FDC6 pop edi
loc_0008FDC7:
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008FDC7 mov al, dl
    c.ecx = 0x20u;  // 0008FDC9 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FDCE sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008FDD0 neg al
    c.ecx = c.ecx >> 3u;  // 0008FDD2 shr ecx, 0x03
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008FDD5 and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FDD7 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0008FDDB pop esi
    W8(c.ebp + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008FDDC mov byte ptr [ebp+0x04], al
    W32(c.ebp, c.edx);  // 0008FDDF mov [ebp], edx
    c.ebp = Pop(c);  // 0008FDE2 pop ebp
    c.eax = 0u;  // 0008FDE3 xor eax, eax
    c.ebx = Pop(c);  // 0008FDE5 pop ebx
    return Ret(c);  // 0008FDE6 ret
}

// NAL_EntropyPrefixMode_0008FDF0 (0008FDF0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_0008FDF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0008FDF0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0008FDF1 mov ebx, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 0008FDF5 movzx ecx, byte ptr [ebx+0x04]
    Push(c, c.ebp);  // 0008FDF9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0008FDFA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0008FDFE push esi
    c.esi = R32(c.ebx);  // 0008FDFF mov esi, [ebx]
    c.eax = c.esi;  // 0008FE01 mov eax, esi
    c.eax = c.eax & 0x3u;  // 0008FE03 and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008FE06 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 0008FE09 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 0008FE0C mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 0008FE0E add esi, 0x04
    Push(c, c.edi);  // 0008FE11 push edi
    c.edi = R32(c.esi);  // 0008FE12 mov edi, [esi]
    c.edx = 0x20u;  // 0008FE14 mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 0008FE19 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FE1B add esi, 0x04
    c.edx = c.edx - c.ecx;  // 0008FE1E sub edx, ecx
    if (c.ebp == 0) goto loc_0008FF77;  // 0008FE22 jz 0x0008FF77
loc_0008FE28:
    if (c.edx >= 0x5u) {  // 0008FE2B jb 0x0008FE31
        c.ebx = c.eax;  // 0008FE2D mov ebx, eax
        goto loc_0008FE39;  // 0008FE2F jmp 0x0008FE39
    }
    c.ebx = c.edi;  // 0008FE31 mov ebx, edi
    c.ecx = c.edx;  // 0008FE33 mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 0008FE35 shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 0008FE37 or ebx, eax
loc_0008FE39:
    c.ebx = c.ebx & 0x1Fu;  // 0008FE39 and ebx, 0x1F
    if (((c.ebx & 0xFF) & 0x1u) != 0) goto loc_0008FE96;  // 0008FE3F jnz 0x0008FE96
    if (c.edx >= 0x1u) {  // 0008FE44 jb 0x0008FE4B
        c.eax = c.eax >> 1u;  // 0008FE46 shr eax, 0x01
        c.edx = c.edx - 1u;  // 0008FE48 dec edx
        goto loc_0008FE5E;  // 0008FE49 jmp 0x0008FE5E
    }
    c.ecx = 0x1u;  // 0008FE4B mov ecx, 0x01
    c.ecx = c.ecx - c.edx;  // 0008FE50 sub ecx, edx
    c.eax = c.edi;  // 0008FE52 mov eax, edi
    c.edi = R32(c.esi);  // 0008FE54 mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008FE56 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FE58 add esi, 0x04
    c.edx = c.edx + 0x1Fu;  // 0008FE5B add edx, 0x1F
loc_0008FE5E:
    c.ecx = 0x4u;  // 0008FE5E mov ecx, 0x04
    if (c.ebp >= c.ecx) goto loc_0008FE70;  // 0008FE65 jnb 0x0008FE70
    ua = c.ebp;
    c.ecx = c.ebp;  // 0008FE69 mov ecx, ebp
    if (ua == 0) goto loc_0008FE85;  // 0008FE6B jz 0x0008FE85
    // 0008FE6D lea ecx, [ecx] (filler)
loc_0008FE70:
    c.ebx = R32(c.esp + 0x18u);  // 0008FE70 mov ebx, [esp+0x18]
    W32(c.ebx, 0x0u);  // 0008FE74 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 0008FE7A add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008FE7E dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 0008FE7F mov [esp+0x18], ebx
    if (ua != 0) goto loc_0008FE70;  // 0008FE83 jnz 0x0008FE70
loc_0008FE85:
    if (c.ebp < 0x4u) goto loc_0008FF97;  // 0008FE88 jb 0x0008FF97
    c.ebp = c.ebp - 0x4u;  // 0008FE8E sub ebp, 0x04
    goto loc_0008FF6B;  // 0008FE91 jmp 0x0008FF6B
loc_0008FE96:
    if (((c.ebx & 0xFF) & 0x2u) != 0) goto loc_0008FEF6;  // 0008FE99 jnz 0x0008FEF6
    if (c.edx >= 0x2u) {  // 0008FE9E jb 0x0008FEA8
        c.eax = c.eax >> 2u;  // 0008FEA0 shr eax, 0x02
        c.edx = c.edx - 0x2u;  // 0008FEA3 sub edx, 0x02
        goto loc_0008FEBB;  // 0008FEA6 jmp 0x0008FEBB
    }
    c.ecx = 0x2u;  // 0008FEA8 mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 0008FEAD sub ecx, edx
    c.eax = c.edi;  // 0008FEAF mov eax, edi
    c.edi = R32(c.esi);  // 0008FEB1 mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008FEB3 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FEB5 add esi, 0x04
    c.edx = c.edx + 0x1Eu;  // 0008FEB8 add edx, 0x1E
loc_0008FEBB:
    c.ecx = 0x2u;  // 0008FEBB mov ecx, 0x02
    if (c.ebp >= c.ecx) goto loc_0008FED0;  // 0008FEC2 jnb 0x0008FED0
    ua = c.ebp;
    c.ecx = c.ebp;  // 0008FEC6 mov ecx, ebp
    if (ua == 0) goto loc_0008FEE5;  // 0008FEC8 jz 0x0008FEE5
    // 0008FECA lea ebx, [ebx] (filler)
loc_0008FED0:
    c.ebx = R32(c.esp + 0x18u);  // 0008FED0 mov ebx, [esp+0x18]
    W32(c.ebx, 0x0u);  // 0008FED4 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 0008FEDA add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 0008FEDE dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 0008FEDF mov [esp+0x18], ebx
    if (ua != 0) goto loc_0008FED0;  // 0008FEE3 jnz 0x0008FED0
loc_0008FEE5:
    if (c.ebp < 0x2u) goto loc_0008FFC1;  // 0008FEE8 jb 0x0008FFC1
    c.ebp = c.ebp - 0x2u;  // 0008FEEE sub ebp, 0x02
    goto loc_0008FF6B;  // 0008FEF1 jmp 0x0008FF6B
loc_0008FEF6:
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0008FEF9 jnz 0x0008FF31
        if (c.edx >= 0x3u) {  // 0008FEFE jb 0x0008FF12
            c.ecx = R32(c.esp + 0x18u);  // 0008FF00 mov ecx, [esp+0x18]
            c.eax = c.eax >> 3u;  // 0008FF04 shr eax, 0x03
            c.edx = c.edx - 0x3u;  // 0008FF07 sub edx, 0x03
            W32(c.ecx, 0x0u);  // 0008FF0A mov dword ptr [ecx], 0x00
            goto loc_0008FF62;  // 0008FF10 jmp 0x0008FF62
        }
        c.ecx = 0x3u;  // 0008FF12 mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 0008FF17 sub ecx, edx
        c.eax = c.edi;  // 0008FF19 mov eax, edi
        c.edi = R32(c.esi);  // 0008FF1B mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 0008FF1D shr eax, cl
        c.ecx = R32(c.esp + 0x18u);  // 0008FF1F mov ecx, [esp+0x18]
        c.esi = c.esi + 0x4u;  // 0008FF23 add esi, 0x04
        c.edx = c.edx + 0x1Du;  // 0008FF26 add edx, 0x1D
        W32(c.ecx, 0x0u);  // 0008FF29 mov dword ptr [ecx], 0x00
        goto loc_0008FF62;  // 0008FF2F jmp 0x0008FF62
    }
    if (c.edx >= 0x5u) {  // 0008FF34 jb 0x0008FF3E
        c.eax = c.eax >> 5u;  // 0008FF36 shr eax, 0x05
        c.edx = c.edx - 0x5u;  // 0008FF39 sub edx, 0x05
        goto loc_0008FF51;  // 0008FF3C jmp 0x0008FF51
    }
    c.ecx = 0x5u;  // 0008FF3E mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 0008FF43 sub ecx, edx
    c.eax = c.edi;  // 0008FF45 mov eax, edi
    c.edi = R32(c.esi);  // 0008FF47 mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 0008FF49 shr eax, cl
    c.esi = c.esi + 0x4u;  // 0008FF4B add esi, 0x04
    c.edx = c.edx + 0x1Bu;  // 0008FF4E add edx, 0x1B
loc_0008FF51:
    c.ebx = uint32_t(int32_t(c.ebx) >> 3u);  // 0008FF51 sar ebx, 0x03
    c.ecx = c.ebx;  // 0008FF54 mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 0008FF56 sar ecx, 0x01
    c.ebx = c.ecx + c.ebx * 1 - 0x2u;  // 0008FF58 lea ebx, [ecx+ebx*1-0x02]
    c.ecx = R32(c.esp + 0x18u);  // 0008FF5C mov ecx, [esp+0x18]
    W32(c.ecx, c.ebx);  // 0008FF60 mov [ecx], ebx
loc_0008FF62:
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 0008FF62 add ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 0008FF66 mov [esp+0x18], ecx
    c.ebp = c.ebp - 1u;  // 0008FF6A dec ebp
loc_0008FF6B:
    if (c.ebp != 0) goto loc_0008FE28;  // 0008FF6D jnz 0x0008FE28
    c.ebx = R32(c.esp + 0x14u);  // 0008FF73 mov ebx, [esp+0x14]
loc_0008FF77:
    c.ecx = 0x20u;  // 0008FF77 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FF7C sub ecx, edx
    SetLow8(c.eax, (c.edx & 0xFF));  // 0008FF7E mov al, dl
    c.ecx = c.ecx >> 3u;  // 0008FF80 shr ecx, 0x03
    c.edi = Pop(c);  // 0008FF83 pop edi
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0008FF84 neg al
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FF86 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0008FF8A pop esi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 0008FF8B and al, 0x07
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0008FF8D mov byte ptr [ebx+0x04], al
    c.ebp = Pop(c);  // 0008FF90 pop ebp
    W32(c.ebx, c.edx);  // 0008FF91 mov [ebx], edx
    c.eax = 0u;  // 0008FF93 xor eax, eax
    c.ebx = Pop(c);  // 0008FF95 pop ebx
    return Ret(c);  // 0008FF96 ret
loc_0008FF97:
    c.eax = R32(c.esp + 0x14u);  // 0008FF97 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0008FF9B mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0008FF9D neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0008FF9F and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0008FFA2 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0008FFA5 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FFAA sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 0008FFAC shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FFAF lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 0008FFB3 pop edi
    W32(c.eax, c.edx);  // 0008FFB4 mov [eax], edx
    c.eax = 0x4u;  // 0008FFB6 mov eax, 0x04
    c.esi = Pop(c);  // 0008FFBB pop esi
    c.eax = c.eax - c.ebp;  // 0008FFBC sub eax, ebp
    c.ebp = Pop(c);  // 0008FFBE pop ebp
    c.ebx = Pop(c);  // 0008FFBF pop ebx
    return Ret(c);  // 0008FFC0 ret
loc_0008FFC1:
    c.eax = R32(c.esp + 0x14u);  // 0008FFC1 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0008FFC5 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0008FFC7 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0008FFC9 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0008FFCC mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0008FFCF mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FFD4 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 0008FFD6 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FFD9 lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 0008FFDD pop edi
    W32(c.eax, c.edx);  // 0008FFDE mov [eax], edx
    c.eax = 0x2u;  // 0008FFE0 mov eax, 0x02
    c.esi = Pop(c);  // 0008FFE5 pop esi
    c.eax = c.eax - c.ebp;  // 0008FFE6 sub eax, ebp
    c.ebp = Pop(c);  // 0008FFE8 pop ebp
    c.ebx = Pop(c);  // 0008FFE9 pop ebx
    return Ret(c);  // 0008FFEA ret
}

// NAL_EntropyPrefixMode_00090200 (00090200)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090200(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00090200 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 00090204 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 00090208 push ebx
    Push(c, c.esi);  // 00090209 push esi
    Push(c, c.edi);  // 0009020A push edi
    c.edi = R32(c.edx);  // 0009020B mov edi, [edx]
    c.eax = c.edi;  // 0009020D mov eax, edi
    c.eax = c.eax & 0x3u;  // 0009020F and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090212 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090215 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090217 mov ebx, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 0009021A lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 0009021D add edi, 0x04
    c.eax = 0x20u;  // 00090220 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090225 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00090227 sub eax, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00090229 mov ecx, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 0009022D add edi, 0x04
    if (c.ecx == 0) goto loc_000902D1;  // 00090232 jz 0x000902D1
    Push(c, c.ebp);  // 00090238 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00090239 mov ebp, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0009023D mov [esp+0x20], ecx
loc_00090241:
    if (c.eax >= 0x5u) {  // 00090244 jb 0x0009024A
        c.edx = c.esi;  // 00090246 mov edx, esi
        goto loc_00090252;  // 00090248 jmp 0x00090252
    }
    c.edx = c.ebx;  // 0009024A mov edx, ebx
    c.ecx = c.eax;  // 0009024C mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0009024E shl edx, cl
    c.edx = c.edx | c.esi;  // 00090250 or edx, esi
loc_00090252:
    c.edx = c.edx & 0x1Fu;  // 00090252 and edx, 0x1F
    c.ecx = c.edx;  // 00090255 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00090257 and ecx, 0x03
    if (c.ecx != 0) {  // 0009025A jz 0x00090284
        c.ecx = c.ecx + 0xFFFFFFFEu;  // 0009025C add ecx, 0xFFFFFFFE
        ua = c.eax; ub = 0x2u;
        W32(c.ebp, c.ecx);  // 00090262 mov [ebp], ecx
        if (ua >= ub) {  // 00090265 jb 0x0009026F
            c.esi = c.esi >> 2u;  // 00090267 shr esi, 0x02
            c.eax = c.eax - 0x2u;  // 0009026A sub eax, 0x02
            goto loc_000902B7;  // 0009026D jmp 0x000902B7
        }
        c.ecx = 0x2u;  // 0009026F mov ecx, 0x02
        c.ecx = c.ecx - c.eax;  // 00090274 sub ecx, eax
        c.esi = c.ebx;  // 00090276 mov esi, ebx
        c.ebx = R32(c.edi);  // 00090278 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 0009027A shr esi, cl
        c.edi = c.edi + 0x4u;  // 0009027C add edi, 0x04
        c.eax = c.eax + 0x1Eu;  // 0009027F add eax, 0x1E
        goto loc_000902B7;  // 00090282 jmp 0x000902B7
    }
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00090284 sar edx, 0x02
    if (((c.edx & 0xFF) & 0x4u) != 0) {  // 0009028A jz 0x00090291
        c.edx = c.edx + 0xFFFFFFFEu;  // 0009028C add edx, 0xFFFFFFFE
        goto loc_00090294;  // 0009028F jmp 0x00090294
    }
    c.edx = c.edx + 0xFFFFFFFBu;  // 00090291 add edx, 0xFFFFFFFB
loc_00090294:
    ua = c.eax; ub = 0x5u;
    W32(c.ebp, c.edx);  // 00090297 mov [ebp], edx
    if (ua >= ub) {  // 0009029A jb 0x000902A4
        c.esi = c.esi >> 5u;  // 0009029C shr esi, 0x05
        c.eax = c.eax - 0x5u;  // 0009029F sub eax, 0x05
        goto loc_000902B7;  // 000902A2 jmp 0x000902B7
    }
    c.ecx = 0x5u;  // 000902A4 mov ecx, 0x05
    c.ecx = c.ecx - c.eax;  // 000902A9 sub ecx, eax
    c.esi = c.ebx;  // 000902AB mov esi, ebx
    c.ebx = R32(c.edi);  // 000902AD mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000902AF shr esi, cl
    c.edi = c.edi + 0x4u;  // 000902B1 add edi, 0x04
    c.eax = c.eax + 0x1Bu;  // 000902B4 add eax, 0x1B
loc_000902B7:
    c.edx = R32(c.esp + 0x1Cu);  // 000902B7 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 000902BB mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.edx;  // 000902BF add ebp, edx
    c.ecx = c.ecx - 1u;  // 000902C1 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.ecx);  // 000902C2 mov [esp+0x20], ecx
    if (ua != 0) goto loc_00090241;  // 000902C6 jnz 0x00090241
    c.edx = R32(c.esp + 0x14u);  // 000902CC mov edx, [esp+0x14]
    c.ebp = Pop(c);  // 000902D0 pop ebp
loc_000902D1:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000902D1 mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000902D3 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000902D5 and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000902D8 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 000902DB mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 000902E0 sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 000902E2 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 000902E5 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000902E9 pop edi
    c.esi = Pop(c);  // 000902EA pop esi
    W32(c.edx, c.eax);  // 000902EB mov [edx], eax
    c.eax = 0u;  // 000902ED xor eax, eax
    c.ebx = Pop(c);  // 000902EF pop ebx
    return Ret(c);  // 000902F0 ret
}

// NAL_EntropyPrefixMode_00090420 (00090420)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090420(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00090420 push ebx
    Push(c, c.ebp);  // 00090421 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00090422 mov ebp, [esp+0x0C]
    c.ecx = uint32_t(R8(c.ebp + 0x4u));  // 00090426 movzx ecx, byte ptr [ebp+0x04]
    Push(c, c.esi);  // 0009042A push esi
    Push(c, c.edi);  // 0009042B push edi
    c.edi = R32(c.ebp);  // 0009042C mov edi, [ebp]
    c.eax = c.edi;  // 0009042F mov eax, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090431 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090434 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090436 mov ebx, [edi+0x04]
    c.eax = c.eax & 0x3u;  // 00090439 and eax, 0x03
    c.edi = c.edi + 0x4u;  // 0009043C add edi, 0x04
    c.ecx = c.ecx + c.eax * 8;  // 0009043F lea ecx, [ecx+eax*8]
    c.eax = R32(c.esp + 0x20u);  // 00090442 mov eax, [esp+0x20]
    c.edx = 0x20u;  // 00090446 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 0009044B shr esi, cl
    c.edi = c.edi + 0x4u;  // 0009044D add edi, 0x04
    c.edx = c.edx - c.ecx;  // 00090450 sub edx, ecx
    if (c.eax == 0) goto loc_00090536;  // 00090454 jz 0x00090536
    c.ebp = R32(c.esp + 0x18u);  // 0009045A mov ebp, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 0009045E mov [esp+0x20], eax
loc_00090462:
    if (c.edx >= 0x5u) {  // 00090465 jb 0x0009046B
        c.eax = c.esi;  // 00090467 mov eax, esi
        goto loc_00090473;  // 00090469 jmp 0x00090473
    }
    c.eax = c.ebx;  // 0009046B mov eax, ebx
    c.ecx = c.edx;  // 0009046D mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 0009046F shl eax, cl
    c.eax = c.eax | c.esi;  // 00090471 or eax, esi
loc_00090473:
    c.eax = c.eax & 0x1Fu;  // 00090473 and eax, 0x1F
    c.ecx = c.eax;  // 00090476 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 00090478 and ecx, 0x07
    if (int32_t(c.ecx) >= int32_t(0x3u)) {  // 0009047E jl 0x000904AB
        c.ecx = c.ecx + 0xFFFFFFFBu;  // 00090480 add ecx, 0xFFFFFFFB
        ua = c.edx; ub = 0x3u;
        W32(c.ebp, c.ecx);  // 00090486 mov [ebp], ecx
        if (ua >= ub) {  // 00090489 jb 0x00090496
            c.esi = c.esi >> 3u;  // 0009048B shr esi, 0x03
            c.edx = c.edx - 0x3u;  // 0009048E sub edx, 0x03
            goto loc_0009051D;  // 00090491 jmp 0x0009051D
        }
        c.ecx = 0x3u;  // 00090496 mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 0009049B sub ecx, edx
        c.esi = c.ebx;  // 0009049D mov esi, ebx
        c.ebx = R32(c.edi);  // 0009049F mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000904A1 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000904A3 add edi, 0x04
        c.edx = c.edx + 0x1Du;  // 000904A6 add edx, 0x1D
        goto loc_0009051D;  // 000904A9 jmp 0x0009051D
    }
    if (c.ecx == 0x2u) {  // 000904AE jnz 0x000904E1
        SetLow8(c.eax, (c.eax & 0xFF) & 0x8u);  // 000904B0 and al, 0x08
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 000904B2 neg al
        c.eax = (c.eax & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 000904B4 sbb eax, eax (the carry of the neg)
        c.eax = c.eax & 0x6u;  // 000904B6 and eax, 0x06
        c.eax = c.eax + 0xFFFFFFFDu;  // 000904B9 add eax, 0xFFFFFFFD
        ua = c.edx; ub = 0x4u;
        W32(c.ebp, c.eax);  // 000904BF mov [ebp], eax
        if (ua >= ub) {  // 000904C2 jb 0x000904CC
            c.esi = c.esi >> 4u;  // 000904C4 shr esi, 0x04
            c.edx = c.edx - 0x4u;  // 000904C7 sub edx, 0x04
            goto loc_0009051D;  // 000904CA jmp 0x0009051D
        }
        c.ecx = 0x4u;  // 000904CC mov ecx, 0x04
        c.ecx = c.ecx - c.edx;  // 000904D1 sub ecx, edx
        c.esi = c.ebx;  // 000904D3 mov esi, ebx
        c.ebx = R32(c.edi);  // 000904D5 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000904D7 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000904D9 add edi, 0x04
        c.edx = c.edx + 0x1Cu;  // 000904DC add edx, 0x1C
        goto loc_0009051D;  // 000904DF jmp 0x0009051D
    }
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 000904E3 jz 0x000904F4
        c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 000904E5 sar eax, 0x03
        c.ecx = 0xFFFFFFFCu;  // 000904E8 mov ecx, 0xFFFFFFFC
        c.ecx = c.ecx - c.eax;  // 000904ED sub ecx, eax
        W32(c.ebp, c.ecx);  // 000904EF mov [ebp], ecx
        goto loc_000904FD;  // 000904F2 jmp 0x000904FD
    }
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 000904F4 sar eax, 0x03
    c.eax = c.eax + 0x4u;  // 000904F7 add eax, 0x04
    W32(c.ebp, c.eax);  // 000904FA mov [ebp], eax
loc_000904FD:
    if (c.edx >= 0x5u) {  // 00090500 jb 0x0009050A
        c.esi = c.esi >> 5u;  // 00090502 shr esi, 0x05
        c.edx = c.edx - 0x5u;  // 00090505 sub edx, 0x05
        goto loc_0009051D;  // 00090508 jmp 0x0009051D
    }
    c.ecx = 0x5u;  // 0009050A mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 0009050F sub ecx, edx
    c.esi = c.ebx;  // 00090511 mov esi, ebx
    c.ebx = R32(c.edi);  // 00090513 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00090515 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090517 add edi, 0x04
    c.edx = c.edx + 0x1Bu;  // 0009051A add edx, 0x1B
loc_0009051D:
    c.ecx = R32(c.esp + 0x1Cu);  // 0009051D mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 00090521 mov eax, [esp+0x20]
    c.ebp = c.ebp + c.ecx;  // 00090525 add ebp, ecx
    c.eax = c.eax - 1u;  // 00090527 dec eax
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 00090528 mov [esp+0x20], eax
    if (ua != 0) goto loc_00090462;  // 0009052C jnz 0x00090462
    c.ebp = R32(c.esp + 0x14u);  // 00090532 mov ebp, [esp+0x14]
loc_00090536:
    c.ecx = 0x20u;  // 00090536 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0009053B sub ecx, edx
    SetLow8(c.eax, (c.edx & 0xFF));  // 0009053D mov al, dl
    c.ecx = c.ecx >> 3u;  // 0009053F shr ecx, 0x03
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00090542 neg al
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00090544 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00090548 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00090549 and al, 0x07
    c.esi = Pop(c);  // 0009054B pop esi
    W8(c.ebp + 0x4u, uint8_t((c.eax & 0xFF)));  // 0009054C mov byte ptr [ebp+0x04], al
    W32(c.ebp, c.edx);  // 0009054F mov [ebp], edx
    c.ebp = Pop(c);  // 00090552 pop ebp
    c.eax = 0u;  // 00090553 xor eax, eax
    c.ebx = Pop(c);  // 00090555 pop ebx
    return Ret(c);  // 00090556 ret
}

// NAL_EntropyPrefixMode_00090560 (00090560)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090560(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00090560 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00090561 mov ebx, [esp+0x08]
    c.ecx = uint32_t(R8(c.ebx + 0x4u));  // 00090565 movzx ecx, byte ptr [ebx+0x04]
    Push(c, c.esi);  // 00090569 push esi
    c.esi = R32(c.ebx);  // 0009056A mov esi, [ebx]
    c.eax = c.esi;  // 0009056C mov eax, esi
    c.eax = c.eax & 0x3u;  // 0009056E and eax, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00090571 and esi, 0xFFFFFFFC
    c.ecx = c.ecx + c.eax * 8;  // 00090574 lea ecx, [ecx+eax*8]
    c.eax = R32(c.esi);  // 00090577 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 00090579 add esi, 0x04
    c.edx = 0x20u;  // 0009057C mov edx, 0x20
    c.eax = c.eax >> (c.ecx & 31);  // 00090581 shr eax, cl
    c.edx = c.edx - c.ecx;  // 00090583 sub edx, ecx
    c.ecx = R32(c.esp + 0x18u);  // 00090585 mov ecx, [esp+0x18]
    Push(c, c.edi);  // 00090589 push edi
    c.edi = R32(c.esi);  // 0009058A mov edi, [esi]
    c.esi = c.esi + 0x4u;  // 0009058C add esi, 0x04
    if (c.ecx == 0) goto loc_00090663;  // 00090591 jz 0x00090663
    Push(c, c.ebp);  // 00090597 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00090598 mov ebp, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0009059C mov [esp+0x20], ecx
loc_000905A0:
    if (c.edx >= 0x6u) {  // 000905A3 jb 0x000905A9
        c.ebx = c.eax;  // 000905A5 mov ebx, eax
        goto loc_000905B1;  // 000905A7 jmp 0x000905B1
    }
    c.ebx = c.edi;  // 000905A9 mov ebx, edi
    c.ecx = c.edx;  // 000905AB mov ecx, edx
    c.ebx = c.ebx << (c.ecx & 31);  // 000905AD shl ebx, cl
    c.ebx = c.ebx | c.eax;  // 000905AF or ebx, eax
loc_000905B1:
    c.ebx = c.ebx & 0x3Fu;  // 000905B1 and ebx, 0x3F
    c.ecx = c.ebx;  // 000905B4 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 000905B6 and ecx, 0x03
    if (c.ecx != 0) {  // 000905B9 jz 0x000905E3
        c.ecx = c.ecx + 0xFFFFFFFEu;  // 000905BB add ecx, 0xFFFFFFFE
        ua = c.edx; ub = 0x2u;
        W32(c.ebp, c.ecx);  // 000905C1 mov [ebp], ecx
        if (ua >= ub) {  // 000905C4 jb 0x000905CE
            c.eax = c.eax >> 2u;  // 000905C6 shr eax, 0x02
            c.edx = c.edx - 0x2u;  // 000905C9 sub edx, 0x02
            goto loc_00090649;  // 000905CC jmp 0x00090649
        }
        c.ecx = 0x2u;  // 000905CE mov ecx, 0x02
        c.ecx = c.ecx - c.edx;  // 000905D3 sub ecx, edx
        c.eax = c.edi;  // 000905D5 mov eax, edi
        c.edi = R32(c.esi);  // 000905D7 mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 000905D9 shr eax, cl
        c.esi = c.esi + 0x4u;  // 000905DB add esi, 0x04
        c.edx = c.edx + 0x1Eu;  // 000905DE add edx, 0x1E
        goto loc_00090649;  // 000905E1 jmp 0x00090649
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 000905E6 jnz 0x0009061B
        c.ebx = uint32_t(int32_t(c.ebx) >> 3u);  // 000905E8 sar ebx, 0x03
        c.ebx = c.ebx & 0x3u;  // 000905EB and ebx, 0x03
        if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 000905F1 jnz 0x000905F6
            c.ebx = c.ebx + 0xFFFFFFFDu;  // 000905F3 add ebx, 0xFFFFFFFD
        }
        ua = c.edx; ub = 0x5u;
        W32(c.ebp, c.ebx);  // 000905F9 mov [ebp], ebx
        if (ua >= ub) {  // 000905FC jb 0x00090606
            c.eax = c.eax >> 5u;  // 000905FE shr eax, 0x05
            c.edx = c.edx - 0x5u;  // 00090601 sub edx, 0x05
            goto loc_00090649;  // 00090604 jmp 0x00090649
        }
        c.ecx = 0x5u;  // 00090606 mov ecx, 0x05
        c.ecx = c.ecx - c.edx;  // 0009060B sub ecx, edx
        c.eax = c.edi;  // 0009060D mov eax, edi
        c.edi = R32(c.esi);  // 0009060F mov edi, [esi]
        c.eax = c.eax >> (c.ecx & 31);  // 00090611 shr eax, cl
        c.esi = c.esi + 0x4u;  // 00090613 add esi, 0x04
        c.edx = c.edx + 0x1Bu;  // 00090616 add edx, 0x1B
        goto loc_00090649;  // 00090619 jmp 0x00090649
    }
    c.ebx = uint32_t(int32_t(c.ebx) >> 3u);  // 0009061B sar ebx, 0x03
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 00090621 jnz 0x00090626
        c.ebx = c.ebx + 0xFFFFFFF9u;  // 00090623 add ebx, 0xFFFFFFF9
    }
    ua = c.edx; ub = 0x6u;
    W32(c.ebp, c.ebx);  // 00090629 mov [ebp], ebx
    if (ua >= ub) {  // 0009062C jb 0x00090636
        c.eax = c.eax >> 6u;  // 0009062E shr eax, 0x06
        c.edx = c.edx - 0x6u;  // 00090631 sub edx, 0x06
        goto loc_00090649;  // 00090634 jmp 0x00090649
    }
    c.ecx = 0x6u;  // 00090636 mov ecx, 0x06
    c.ecx = c.ecx - c.edx;  // 0009063B sub ecx, edx
    c.eax = c.edi;  // 0009063D mov eax, edi
    c.edi = R32(c.esi);  // 0009063F mov edi, [esi]
    c.eax = c.eax >> (c.ecx & 31);  // 00090641 shr eax, cl
    c.esi = c.esi + 0x4u;  // 00090643 add esi, 0x04
    c.edx = c.edx + 0x1Au;  // 00090646 add edx, 0x1A
loc_00090649:
    c.ebx = R32(c.esp + 0x1Cu);  // 00090649 mov ebx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0009064D mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.ebx;  // 00090651 add ebp, ebx
    c.ecx = c.ecx - 1u;  // 00090653 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.ecx);  // 00090654 mov [esp+0x20], ecx
    if (ua != 0) goto loc_000905A0;  // 00090658 jnz 0x000905A0
    c.ebx = R32(c.esp + 0x14u);  // 0009065E mov ebx, [esp+0x14]
    c.ebp = Pop(c);  // 00090662 pop ebp
loc_00090663:
    SetLow8(c.eax, (c.edx & 0xFF));  // 00090663 mov al, dl
    c.ecx = 0x20u;  // 00090665 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0009066A sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0009066C neg al
    c.ecx = c.ecx >> 3u;  // 0009066E shr ecx, 0x03
    c.edi = Pop(c);  // 00090671 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00090672 and al, 0x07
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00090674 lea edx, [ecx+esi*1-0x08]
    W8(c.ebx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00090678 mov byte ptr [ebx+0x04], al
    c.esi = Pop(c);  // 0009067B pop esi
    W32(c.ebx, c.edx);  // 0009067C mov [ebx], edx
    c.eax = 0u;  // 0009067E xor eax, eax
    c.ebx = Pop(c);  // 00090680 pop ebx
    return Ret(c);  // 00090681 ret
}

// NAL_EntropyPrefixMode_00090690 (00090690)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090690(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00090690 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00090691 mov eax, [esp+0x08]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00090695 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00090699 push ebx
    Push(c, c.ebp);  // 0009069A push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0009069B mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0009069F push esi
    Push(c, c.edi);  // 000906A0 push edi
    c.edi = R32(c.eax);  // 000906A1 mov edi, [eax]
    c.ecx = c.edi;  // 000906A3 mov ecx, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 000906A5 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 000906A8 mov esi, [edi]
    c.ecx = c.ecx & 0x3u;  // 000906AA and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000906AD lea ecx, [edx+ecx*8]
    c.edx = R32(c.edi + 0x4u);  // 000906B0 mov edx, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 000906B3 add edi, 0x04
    W32(c.esp + 0x10u, c.edx);  // 000906B6 mov [esp+0x10], edx
    c.edx = 0x20u;  // 000906BA mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 000906BF shr esi, cl
    c.edi = c.edi + 0x4u;  // 000906C1 add edi, 0x04
    c.edx = c.edx - c.ecx;  // 000906C4 sub edx, ecx
    if (c.ebp == 0) goto loc_000907A9;  // 000906C8 jz 0x000907A9
    c.ebx = R32(c.esp + 0x1Cu);  // 000906CE mov ebx, [esp+0x1C]
loc_000906D2:
    if (c.edx >= 0x5u) {  // 000906D5 jb 0x000906DB
        c.eax = c.esi;  // 000906D7 mov eax, esi
        goto loc_000906E5;  // 000906D9 jmp 0x000906E5
    }
    c.eax = R32(c.esp + 0x10u);  // 000906DB mov eax, [esp+0x10]
    c.ecx = c.edx;  // 000906DF mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000906E1 shl eax, cl
    c.eax = c.eax | c.esi;  // 000906E3 or eax, esi
loc_000906E5:
    c.eax = c.eax & 0x1Fu;  // 000906E5 and eax, 0x1F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0009075D;  // 000906EA jnz 0x0009075D
    if (c.edx >= 0x4u) {  // 000906EF jb 0x000906F9
        c.esi = c.esi >> 4u;  // 000906F1 shr esi, 0x04
        c.edx = c.edx - 0x4u;  // 000906F4 sub edx, 0x04
        goto loc_00090712;  // 000906F7 jmp 0x00090712
    }
    c.esi = R32(c.esp + 0x10u);  // 000906F9 mov esi, [esp+0x10]
    c.ecx = 0x4u;  // 000906FD mov ecx, 0x04
    c.ecx = c.ecx - c.edx;  // 00090702 sub ecx, edx
    c.esi = c.esi >> (c.ecx & 31);  // 00090704 shr esi, cl
    c.ecx = R32(c.edi);  // 00090706 mov ecx, [edi]
    c.edi = c.edi + 0x4u;  // 00090708 add edi, 0x04
    W32(c.esp + 0x10u, c.ecx);  // 0009070B mov [esp+0x10], ecx
    c.edx = c.edx + 0x1Cu;  // 0009070F add edx, 0x1C
loc_00090712:
    c.eax = c.eax & 0xFu;  // 00090712 and eax, 0x0F
    if (c.eax != 0) goto loc_0009074D;  // 00090715 jnz 0x0009074D
    c.eax = 0x4u;  // 00090717 mov eax, 0x04
    if (c.ebp >= c.eax) goto loc_00090730;  // 0009071E jnb 0x00090730
    ua = c.ebp;
    c.eax = c.ebp;  // 00090722 mov eax, ebp
    if (ua == 0) goto loc_0009073F;  // 00090724 jz 0x0009073F
    goto loc_00090730;  // 00090726 jmp 0x00090730
loc_00090730:
    c.ecx = R32(c.esp + 0x20u);  // 00090730 mov ecx, [esp+0x20]
    W32(c.ebx, 0x0u);  // 00090734 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + c.ecx;  // 0009073A add ebx, ecx
    c.eax = c.eax - 1u;  // 0009073C dec eax
    if (c.eax != 0) goto loc_00090730;  // 0009073D jnz 0x00090730
loc_0009073F:
    if (c.ebp < 0x4u) goto loc_000907CB;  // 00090742 jb 0x000907CB
    c.ebp = c.ebp - 0x4u;  // 00090748 sub ebp, 0x04
    goto loc_0009079D;  // 0009074B jmp 0x0009079D
loc_0009074D:
    c.ecx = R32(c.esp + 0x20u);  // 0009074D mov ecx, [esp+0x20]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00090751 sar eax, 0x01
    c.eax = c.eax - 0x4u;  // 00090753 sub eax, 0x04
    W32(c.ebx, c.eax);  // 00090756 mov [ebx], eax
    c.ebx = c.ebx + c.ecx;  // 00090758 add ebx, ecx
    c.ebp = c.ebp - 1u;  // 0009075A dec ebp
    goto loc_0009079D;  // 0009075B jmp 0x0009079D
loc_0009075D:
    c.ecx = c.eax;  // 0009075D mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 0009075F sar ecx, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00090761 sar eax, 0x02
    c.ecx = c.ecx & 0x1u;  // 00090764 and ecx, 0x01
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00090769 jnz 0x0009076E
        c.eax = c.eax + 0xFFFFFFF9u;  // 0009076B add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 0009076E shl eax, cl
    W32(c.ebx, c.eax);  // 00090770 mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x20u);  // 00090772 add ebx, [esp+0x20]
    c.ebp = c.ebp - 1u;  // 00090776 dec ebp
    if (c.edx >= 0x5u) {  // 0009077A jb 0x00090784
        c.esi = c.esi >> 5u;  // 0009077C shr esi, 0x05
        c.edx = c.edx - 0x5u;  // 0009077F sub edx, 0x05
        goto loc_0009079D;  // 00090782 jmp 0x0009079D
    }
    c.esi = R32(c.esp + 0x10u);  // 00090784 mov esi, [esp+0x10]
    c.eax = R32(c.edi);  // 00090788 mov eax, [edi]
    c.ecx = 0x5u;  // 0009078A mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 0009078F sub ecx, edx
    c.esi = c.esi >> (c.ecx & 31);  // 00090791 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090793 add edi, 0x04
    W32(c.esp + 0x10u, c.eax);  // 00090796 mov [esp+0x10], eax
    c.edx = c.edx + 0x1Bu;  // 0009079A add edx, 0x1B
loc_0009079D:
    if (c.ebp != 0) goto loc_000906D2;  // 0009079F jnz 0x000906D2
    c.eax = R32(c.esp + 0x18u);  // 000907A5 mov eax, [esp+0x18]
loc_000907A9:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000907A9 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000907AB neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000907AD and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000907B0 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000907B3 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000907B8 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000907BA shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 000907BD lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000907C1 pop edi
    c.esi = Pop(c);  // 000907C2 pop esi
    c.ebp = Pop(c);  // 000907C3 pop ebp
    W32(c.eax, c.edx);  // 000907C4 mov [eax], edx
    c.eax = 0u;  // 000907C6 xor eax, eax
    c.ebx = Pop(c);  // 000907C8 pop ebx
    c.ecx = Pop(c);  // 000907C9 pop ecx
    return Ret(c);  // 000907CA ret
loc_000907CB:
    c.eax = R32(c.esp + 0x18u);  // 000907CB mov eax, [esp+0x18]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000907CF mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000907D1 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000907D3 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000907D6 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000907D9 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000907DE sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000907E0 shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 000907E3 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000907E7 pop edi
    W32(c.eax, c.edx);  // 000907E8 mov [eax], edx
    c.eax = 0x4u;  // 000907EA mov eax, 0x04
    c.esi = Pop(c);  // 000907EF pop esi
    c.eax = c.eax - c.ebp;  // 000907F0 sub eax, ebp
    c.ebp = Pop(c);  // 000907F2 pop ebp
    c.ebx = Pop(c);  // 000907F3 pop ebx
    c.ecx = Pop(c);  // 000907F4 pop ecx
    return Ret(c);  // 000907F5 ret
}

// NAL_EntropyPrefixMode_00090800 (00090800)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090800(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00090800 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 00090804 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 00090808 push ebx
    Push(c, c.esi);  // 00090809 push esi
    Push(c, c.edi);  // 0009080A push edi
    c.edi = R32(c.edx);  // 0009080B mov edi, [edx]
    c.eax = c.edi;  // 0009080D mov eax, edi
    c.eax = c.eax & 0x3u;  // 0009080F and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090812 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090815 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090817 mov ebx, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 0009081A lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 0009081D add edi, 0x04
    c.eax = 0x20u;  // 00090820 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090825 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00090827 sub eax, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00090829 mov ecx, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 0009082D add edi, 0x04
    if (c.ecx == 0) goto loc_00090911;  // 00090832 jz 0x00090911
    Push(c, c.ebp);  // 00090838 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00090839 mov ebp, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0009083D mov [esp+0x20], ecx
loc_00090841:
    if (c.eax >= 0x7u) {  // 00090844 jb 0x0009084A
        c.edx = c.esi;  // 00090846 mov edx, esi
        goto loc_00090852;  // 00090848 jmp 0x00090852
    }
    c.edx = c.ebx;  // 0009084A mov edx, ebx
    c.ecx = c.eax;  // 0009084C mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0009084E shl edx, cl
    c.edx = c.edx | c.esi;  // 00090850 or edx, esi
loc_00090852:
    c.edx = c.edx & 0x7Fu;  // 00090852 and edx, 0x7F
    c.ecx = c.edx;  // 00090855 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00090857 and ecx, 0x03
    if (c.ecx != 0) {  // 0009085A jz 0x00090887
        c.ecx = c.ecx + 0xFFFFFFFEu;  // 0009085C add ecx, 0xFFFFFFFE
        ua = c.eax; ub = 0x2u;
        W32(c.ebp, c.ecx);  // 00090862 mov [ebp], ecx
        if (ua >= ub) {  // 00090865 jb 0x00090872
            c.esi = c.esi >> 2u;  // 00090867 shr esi, 0x02
            c.eax = c.eax - 0x2u;  // 0009086A sub eax, 0x02
            goto loc_000908F7;  // 0009086D jmp 0x000908F7
        }
        c.ecx = 0x2u;  // 00090872 mov ecx, 0x02
        c.ecx = c.ecx - c.eax;  // 00090877 sub ecx, eax
        c.esi = c.ebx;  // 00090879 mov esi, ebx
        c.ebx = R32(c.edi);  // 0009087B mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 0009087D shr esi, cl
        c.edi = c.edi + 0x4u;  // 0009087F add edi, 0x04
        c.eax = c.eax + 0x1Eu;  // 00090882 add eax, 0x1E
        goto loc_000908F7;  // 00090885 jmp 0x000908F7
    }
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 0009088A jnz 0x000908BF
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 0009088C sar edx, 0x03
        c.edx = c.edx & 0x3u;  // 0009088F and edx, 0x03
        if (((c.edx & 0xFF) & 0x2u) == 0) {  // 00090895 jnz 0x0009089A
            c.edx = c.edx + 0xFFFFFFFDu;  // 00090897 add edx, 0xFFFFFFFD
        }
        ua = c.eax; ub = 0x5u;
        W32(c.ebp, c.edx);  // 0009089D mov [ebp], edx
        if (ua >= ub) {  // 000908A0 jb 0x000908AA
            c.esi = c.esi >> 5u;  // 000908A2 shr esi, 0x05
            c.eax = c.eax - 0x5u;  // 000908A5 sub eax, 0x05
            goto loc_000908F7;  // 000908A8 jmp 0x000908F7
        }
        c.ecx = 0x5u;  // 000908AA mov ecx, 0x05
        c.ecx = c.ecx - c.eax;  // 000908AF sub ecx, eax
        c.esi = c.ebx;  // 000908B1 mov esi, ebx
        c.ebx = R32(c.edi);  // 000908B3 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000908B5 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000908B7 add edi, 0x04
        c.eax = c.eax + 0x1Bu;  // 000908BA add eax, 0x1B
        goto loc_000908F7;  // 000908BD jmp 0x000908F7
    }
    c.ecx = c.edx;  // 000908BF mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);  // 000908C1 sar ecx, 0x03
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 000908C4 sar edx, 0x04
    c.ecx = c.ecx & 0x1u;  // 000908C7 and ecx, 0x01
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 000908CD jnz 0x000908D2
        c.edx = c.edx + 0xFFFFFFF9u;  // 000908CF add edx, 0xFFFFFFF9
    }
    c.edx = c.edx << (c.ecx & 31);  // 000908D2 shl edx, cl
    ua = c.eax; ub = 0x7u;
    W32(c.ebp, c.edx);  // 000908D7 mov [ebp], edx
    if (ua >= ub) {  // 000908DA jb 0x000908E4
        c.esi = c.esi >> 7u;  // 000908DC shr esi, 0x07
        c.eax = c.eax - 0x7u;  // 000908DF sub eax, 0x07
        goto loc_000908F7;  // 000908E2 jmp 0x000908F7
    }
    c.ecx = 0x7u;  // 000908E4 mov ecx, 0x07
    c.ecx = c.ecx - c.eax;  // 000908E9 sub ecx, eax
    c.esi = c.ebx;  // 000908EB mov esi, ebx
    c.ebx = R32(c.edi);  // 000908ED mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000908EF shr esi, cl
    c.edi = c.edi + 0x4u;  // 000908F1 add edi, 0x04
    c.eax = c.eax + 0x19u;  // 000908F4 add eax, 0x19
loc_000908F7:
    c.edx = R32(c.esp + 0x1Cu);  // 000908F7 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 000908FB mov ecx, [esp+0x20]
    c.ebp = c.ebp + c.edx;  // 000908FF add ebp, edx
    c.ecx = c.ecx - 1u;  // 00090901 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.ecx);  // 00090902 mov [esp+0x20], ecx
    if (ua != 0) goto loc_00090841;  // 00090906 jnz 0x00090841
    c.edx = R32(c.esp + 0x14u);  // 0009090C mov edx, [esp+0x14]
    c.ebp = Pop(c);  // 00090910 pop ebp
loc_00090911:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00090911 mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00090913 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00090915 and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00090918 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 0009091B mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00090920 sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00090922 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00090925 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00090929 pop edi
    c.esi = Pop(c);  // 0009092A pop esi
    W32(c.edx, c.eax);  // 0009092B mov [edx], eax
    c.eax = 0u;  // 0009092D xor eax, eax
    c.ebx = Pop(c);  // 0009092F pop ebx
    return Ret(c);  // 00090930 ret
}

// NAL_EntropyPrefixMode_00090940 (00090940)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00090940 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00090944 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00090948 push ebx
    Push(c, c.ebp);  // 00090949 push ebp
    Push(c, c.esi);  // 0009094A push esi
    Push(c, c.edi);  // 0009094B push edi
    c.edi = R32(c.eax);  // 0009094C mov edi, [eax]
    c.ecx = c.edi;  // 0009094E mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 00090950 and ecx, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090953 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090956 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090958 mov ebx, [edi+0x04]
    c.ecx = c.edx + c.ecx * 8;  // 0009095B lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 0009095E add edi, 0x04
    c.edx = 0x20u;  // 00090961 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090966 shr esi, cl
    c.edx = c.edx - c.ecx;  // 00090968 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 0009096A mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009096E add edi, 0x04
    if (c.ecx == 0) goto loc_00090AE7;  // 00090973 jz 0x00090AE7
    c.ebp = R32(c.esp + 0x18u);  // 00090979 mov ebp, [esp+0x18]
    // 0009097D lea ecx, [ecx] (filler)
loc_00090980:
    if (c.edx >= 0x7u) {  // 00090983 jb 0x00090989
        c.eax = c.esi;  // 00090985 mov eax, esi
        goto loc_00090991;  // 00090987 jmp 0x00090991
    }
    c.eax = c.ebx;  // 00090989 mov eax, ebx
    c.ecx = c.edx;  // 0009098B mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 0009098D shl eax, cl
    c.eax = c.eax | c.esi;  // 0009098F or eax, esi
loc_00090991:
    c.eax = c.eax & 0x7Fu;  // 00090991 and eax, 0x7F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_00090A0E;  // 00090996 jnz 0x00090A0E
    if (c.edx >= 0x2u) {  // 0009099B jb 0x000909A5
        c.esi = c.esi >> 2u;  // 0009099D shr esi, 0x02
        c.edx = c.edx - 0x2u;  // 000909A0 sub edx, 0x02
        goto loc_000909B8;  // 000909A3 jmp 0x000909B8
    }
    c.ecx = 0x2u;  // 000909A5 mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 000909AA sub ecx, edx
    c.esi = c.ebx;  // 000909AC mov esi, ebx
    c.ebx = R32(c.edi);  // 000909AE mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000909B0 shr esi, cl
    c.edi = c.edi + 0x4u;  // 000909B2 add edi, 0x04
    c.edx = c.edx + 0x1Eu;  // 000909B5 add edx, 0x1E
loc_000909B8:
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_000909F3;  // 000909BA jnz 0x000909F3
    c.ecx = R32(c.esp + 0x20u);  // 000909BC mov ecx, [esp+0x20]
    c.eax = 0x8u;  // 000909C0 mov eax, 0x08
    if (c.ecx >= c.eax) goto loc_000909D0;  // 000909C7 jnb 0x000909D0
    ua = c.ecx;
    c.eax = c.ecx;  // 000909CB mov eax, ecx
    if (ua == 0) goto loc_000909DE;  // 000909CD jz 0x000909DE
loc_000909D0:
    W32(c.ebp, 0x0u);  // 000909D0 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 000909D7 add ebp, [esp+0x1C]
    c.eax = c.eax - 1u;  // 000909DB dec eax
    if (c.eax != 0) goto loc_000909D0;  // 000909DC jnz 0x000909D0
loc_000909DE:
    if (c.ecx < 0x8u) goto loc_00090B08;  // 000909E1 jb 0x00090B08
    c.ecx = c.ecx - 0x8u;  // 000909E7 sub ecx, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 000909EA mov [esp+0x20], ecx
    goto loc_00090AD7;  // 000909EE jmp 0x00090AD7
loc_000909F3:
    c.ecx = R32(c.esp + 0x1Cu);  // 000909F3 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 000909F7 mov eax, [esp+0x20]
    W32(c.ebp, 0x0u);  // 000909FB mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + c.ecx;  // 00090A02 add ebp, ecx
    c.eax = c.eax - 1u;  // 00090A04 dec eax
    W32(c.esp + 0x20u, c.eax);  // 00090A05 mov [esp+0x20], eax
    goto loc_00090AD7;  // 00090A09 jmp 0x00090AD7
loc_00090A0E:
    if (((c.eax & 0xFF) & 0x2u) == 0) {  // 00090A10 jnz 0x00090A50
        c.ecx = R32(c.esp + 0x20u);  // 00090A12 mov ecx, [esp+0x20]
        c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00090A16 sar eax, 0x01
        c.eax = c.eax & 0x2u;  // 00090A18 and eax, 0x02
        c.eax = c.eax - 1u;  // 00090A1B dec eax
        W32(c.ebp, c.eax);  // 00090A1C mov [ebp], eax
        c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00090A1F add ebp, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 00090A23 dec ecx
        ua = c.edx; ub = 0x3u;
        W32(c.esp + 0x20u, c.ecx);  // 00090A27 mov [esp+0x20], ecx
        if (ua >= ub) {  // 00090A2B jb 0x00090A38
            c.esi = c.esi >> 3u;  // 00090A2D shr esi, 0x03
            c.edx = c.edx - 0x3u;  // 00090A30 sub edx, 0x03
            goto loc_00090AD7;  // 00090A33 jmp 0x00090AD7
        }
        c.ecx = 0x3u;  // 00090A38 mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 00090A3D sub ecx, edx
        c.esi = c.ebx;  // 00090A3F mov esi, ebx
        c.ebx = R32(c.edi);  // 00090A41 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00090A43 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00090A45 add edi, 0x04
        c.edx = c.edx + 0x1Du;  // 00090A48 add edx, 0x1D
        goto loc_00090AD7;  // 00090A4B jmp 0x00090AD7
    }
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00090A52 jnz 0x00090A93
        c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 00090A54 sar eax, 0x03
        c.eax = c.eax & 0x3u;  // 00090A57 and eax, 0x03
        if (((c.eax & 0xFF) & 0x2u) == 0) {  // 00090A5C jnz 0x00090A61
            c.eax = c.eax + 0xFFFFFFFDu;  // 00090A5E add eax, 0xFFFFFFFD
        }
        c.ecx = R32(c.esp + 0x20u);  // 00090A61 mov ecx, [esp+0x20]
        W32(c.ebp, c.eax);  // 00090A65 mov [ebp], eax
        c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00090A68 add ebp, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 00090A6C dec ecx
        ua = c.edx; ub = 0x5u;
        W32(c.esp + 0x20u, c.ecx);  // 00090A70 mov [esp+0x20], ecx
        if (ua >= ub) {  // 00090A74 jb 0x00090A7E
            c.esi = c.esi >> 5u;  // 00090A76 shr esi, 0x05
            c.edx = c.edx - 0x5u;  // 00090A79 sub edx, 0x05
            goto loc_00090AD7;  // 00090A7C jmp 0x00090AD7
        }
        c.ecx = 0x5u;  // 00090A7E mov ecx, 0x05
        c.ecx = c.ecx - c.edx;  // 00090A83 sub ecx, edx
        c.esi = c.ebx;  // 00090A85 mov esi, ebx
        c.ebx = R32(c.edi);  // 00090A87 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00090A89 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00090A8B add edi, 0x04
        c.edx = c.edx + 0x1Bu;  // 00090A8E add edx, 0x1B
        goto loc_00090AD7;  // 00090A91 jmp 0x00090AD7
    }
    c.ecx = c.eax;  // 00090A93 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);  // 00090A95 sar ecx, 0x03
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 00090A98 sar eax, 0x04
    c.ecx = c.ecx & 0x1u;  // 00090A9B and ecx, 0x01
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00090AA0 jnz 0x00090AA5
        c.eax = c.eax + 0xFFFFFFF9u;  // 00090AA2 add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 00090AA5 shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 00090AA7 mov ecx, [esp+0x20]
    W32(c.ebp, c.eax);  // 00090AAB mov [ebp], eax
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00090AAE add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00090AB2 dec ecx
    ua = c.edx; ub = 0x7u;
    W32(c.esp + 0x20u, c.ecx);  // 00090AB6 mov [esp+0x20], ecx
    if (ua >= ub) {  // 00090ABA jb 0x00090AC4
        c.esi = c.esi >> 7u;  // 00090ABC shr esi, 0x07
        c.edx = c.edx - 0x7u;  // 00090ABF sub edx, 0x07
        goto loc_00090AD7;  // 00090AC2 jmp 0x00090AD7
    }
    c.ecx = 0x7u;  // 00090AC4 mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 00090AC9 sub ecx, edx
    c.esi = c.ebx;  // 00090ACB mov esi, ebx
    c.ebx = R32(c.edi);  // 00090ACD mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00090ACF shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090AD1 add edi, 0x04
    c.edx = c.edx + 0x19u;  // 00090AD4 add edx, 0x19
loc_00090AD7:
    c.eax = R32(c.esp + 0x20u);  // 00090AD7 mov eax, [esp+0x20]
    if (c.eax != 0) goto loc_00090980;  // 00090ADD jnz 0x00090980
    c.eax = R32(c.esp + 0x14u);  // 00090AE3 mov eax, [esp+0x14]
loc_00090AE7:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00090AE7 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00090AE9 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00090AEB and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00090AEE mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00090AF1 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00090AF6 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00090AF8 shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00090AFB lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00090AFF pop edi
    c.esi = Pop(c);  // 00090B00 pop esi
    c.ebp = Pop(c);  // 00090B01 pop ebp
    W32(c.eax, c.edx);  // 00090B02 mov [eax], edx
    c.eax = 0u;  // 00090B04 xor eax, eax
    c.ebx = Pop(c);  // 00090B06 pop ebx
    return Ret(c);  // 00090B07 ret
loc_00090B08:
    c.eax = R32(c.esp + 0x14u);  // 00090B08 mov eax, [esp+0x14]
    c.esi = 0x20u;  // 00090B0C mov esi, 0x20
    c.esi = c.esi - c.edx;  // 00090B11 sub esi, edx
    SetLow8(c.ebx, (c.edx & 0xFF));  // 00090B13 mov bl, dl
    c.esi = c.esi >> 3u;  // 00090B15 shr esi, 0x03
    c.edx = c.esi + c.edi * 1 - 0x8u;  // 00090B18 lea edx, [esi+edi*1-0x08]
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00090B1C neg bl
    c.edi = Pop(c);  // 00090B1E pop edi
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x7u);  // 00090B1F and bl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00090B22 mov byte ptr [eax+0x04], bl
    c.esi = Pop(c);  // 00090B25 pop esi
    W32(c.eax, c.edx);  // 00090B26 mov [eax], edx
    c.eax = 0x8u;  // 00090B28 mov eax, 0x08
    c.ebp = Pop(c);  // 00090B2D pop ebp
    c.eax = c.eax - c.ecx;  // 00090B2E sub eax, ecx
    c.ebx = Pop(c);  // 00090B30 pop ebx
    return Ret(c);  // 00090B31 ret
}

// NAL_EntropyPrefixMode_00090B40 (00090B40)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090B40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00090B40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00090B41 mov eax, [esp+0x08]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00090B45 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00090B49 push ebx
    Push(c, c.ebp);  // 00090B4A push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00090B4B mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 00090B4F push esi
    c.esi = R32(c.eax);  // 00090B50 mov esi, [eax]
    c.ecx = c.esi;  // 00090B52 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00090B54 and esi, 0xFFFFFFFC
    Push(c, c.edi);  // 00090B57 push edi
    c.edi = R32(c.esi);  // 00090B58 mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00090B5A and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00090B5D lea ecx, [edx+ecx*8]
    c.edx = R32(c.esi + 0x4u);  // 00090B60 mov edx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 00090B63 add esi, 0x04
    W32(c.esp + 0x10u, c.edx);  // 00090B66 mov [esp+0x10], edx
    c.edx = 0x20u;  // 00090B6A mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00090B6F shr edi, cl
    c.esi = c.esi + 0x4u;  // 00090B71 add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00090B74 sub edx, ecx
    if (c.ebp == 0) goto loc_00090C17;  // 00090B78 jz 0x00090C17
    c.ebx = R32(c.esp + 0x1Cu);  // 00090B7E mov ebx, [esp+0x1C]
loc_00090B82:
    if (c.edx >= 0x5u) {  // 00090B85 jb 0x00090B94
        c.eax = c.edi;  // 00090B87 mov eax, edi
        c.eax = c.eax & 0x1Fu;  // 00090B89 and eax, 0x1F
        c.edi = c.edi >> 5u;  // 00090B8C shr edi, 0x05
        c.edx = c.edx - 0x5u;  // 00090B8F sub edx, 0x05
        goto loc_00090BBB;  // 00090B92 jmp 0x00090BBB
    }
    c.eax = R32(c.esp + 0x10u);  // 00090B94 mov eax, [esp+0x10]
    c.ecx = c.edx;  // 00090B98 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00090B9A shl eax, cl
    c.ecx = 0x5u;  // 00090B9C mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 00090BA1 sub ecx, edx
    c.esi = c.esi + 0x4u;  // 00090BA3 add esi, 0x04
    c.eax = c.eax | c.edi;  // 00090BA6 or eax, edi
    c.edi = R32(c.esp + 0x10u);  // 00090BA8 mov edi, [esp+0x10]
    c.edi = c.edi >> (c.ecx & 31);  // 00090BAC shr edi, cl
    c.ecx = R32(c.esi - 0x4u);  // 00090BAE mov ecx, [esi-0x04]
    c.eax = c.eax & 0x1Fu;  // 00090BB1 and eax, 0x1F
    W32(c.esp + 0x10u, c.ecx);  // 00090BB4 mov [esp+0x10], ecx
    c.edx = c.edx + 0x1Bu;  // 00090BB8 add edx, 0x1B
loc_00090BBB:
    if (c.eax != 0) goto loc_00090BE9;  // 00090BBD jnz 0x00090BE9
    c.eax = 0x5u;  // 00090BBF mov eax, 0x05
    if (c.ebp >= c.eax) goto loc_00090BD0;  // 00090BC6 jnb 0x00090BD0
    ua = c.ebp;
    c.eax = c.ebp;  // 00090BCA mov eax, ebp
    if (ua == 0) goto loc_00090BDF;  // 00090BCC jz 0x00090BDF
    // 00090BCE mov edi, edi (filler)
loc_00090BD0:
    c.ecx = R32(c.esp + 0x20u);  // 00090BD0 mov ecx, [esp+0x20]
    W32(c.ebx, 0x0u);  // 00090BD4 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + c.ecx;  // 00090BDA add ebx, ecx
    c.eax = c.eax - 1u;  // 00090BDC dec eax
    if (c.eax != 0) goto loc_00090BD0;  // 00090BDD jnz 0x00090BD0
loc_00090BDF:
    if (c.ebp < 0x5u) goto loc_00090C39;  // 00090BE2 jb 0x00090C39
    c.ebp = c.ebp - 0x5u;  // 00090BE4 sub ebp, 0x05
    goto loc_00090C0B;  // 00090BE7 jmp 0x00090C0B
loc_00090BE9:
    c.ecx = c.eax;  // 00090BE9 mov ecx, eax
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00090BEB sar eax, 0x02
    c.ecx = c.ecx & 0x3u;  // 00090BEE and ecx, 0x03
    if (c.ecx == 0) {  // 00090BF1 jnz 0x00090BF8
        c.eax = c.eax - 0x4u;  // 00090BF3 sub eax, 0x04
        goto loc_00090C02;  // 00090BF6 jmp 0x00090C02
    }
    c.ecx = c.ecx - 1u;  // 00090BF8 dec ecx
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00090BFB jnz 0x00090C00
        c.eax = c.eax + 0xFFFFFFF9u;  // 00090BFD add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 00090C00 shl eax, cl
loc_00090C02:
    c.ecx = R32(c.esp + 0x20u);  // 00090C02 mov ecx, [esp+0x20]
    W32(c.ebx, c.eax);  // 00090C06 mov [ebx], eax
    c.ebx = c.ebx + c.ecx;  // 00090C08 add ebx, ecx
    c.ebp = c.ebp - 1u;  // 00090C0A dec ebp
loc_00090C0B:
    if (c.ebp != 0) goto loc_00090B82;  // 00090C0D jnz 0x00090B82
    c.eax = R32(c.esp + 0x18u);  // 00090C13 mov eax, [esp+0x18]
loc_00090C17:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00090C17 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00090C19 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00090C1B and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00090C1E mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00090C21 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00090C26 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00090C28 shr ecx, 0x03
    c.edi = Pop(c);  // 00090C2B pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00090C2C lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00090C30 pop esi
    c.ebp = Pop(c);  // 00090C31 pop ebp
    W32(c.eax, c.edx);  // 00090C32 mov [eax], edx
    c.eax = 0u;  // 00090C34 xor eax, eax
    c.ebx = Pop(c);  // 00090C36 pop ebx
    c.ecx = Pop(c);  // 00090C37 pop ecx
    return Ret(c);  // 00090C38 ret
loc_00090C39:
    c.eax = R32(c.esp + 0x18u);  // 00090C39 mov eax, [esp+0x18]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00090C3D mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00090C3F neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00090C41 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00090C44 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00090C47 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00090C4C sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00090C4E shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00090C51 lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 00090C55 pop edi
    W32(c.eax, c.edx);  // 00090C56 mov [eax], edx
    c.eax = 0x5u;  // 00090C58 mov eax, 0x05
    c.esi = Pop(c);  // 00090C5D pop esi
    c.eax = c.eax - c.ebp;  // 00090C5E sub eax, ebp
    c.ebp = Pop(c);  // 00090C60 pop ebp
    c.ebx = Pop(c);  // 00090C61 pop ebx
    c.ecx = Pop(c);  // 00090C62 pop ecx
    return Ret(c);  // 00090C63 ret
}

// NAL_EntropyPrefixMode_00090C70 (00090C70)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090C70(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00090C70 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00090C74 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00090C78 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00090C79 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00090C7D push ebp
    Push(c, c.esi);  // 00090C7E push esi
    Push(c, c.edi);  // 00090C7F push edi
    c.edi = R32(c.eax);  // 00090C80 mov edi, [eax]
    c.ecx = c.edi;  // 00090C82 mov ecx, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090C84 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090C87 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 00090C89 mov ebp, [edi+0x04]
    c.ecx = c.ecx & 0x3u;  // 00090C8C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00090C8F lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 00090C92 add edi, 0x04
    c.edx = 0x20u;  // 00090C95 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090C9A shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090C9C add edi, 0x04
    c.edx = c.edx - c.ecx;  // 00090C9F sub edx, ecx
    if (c.ebx == 0) goto loc_00090DCC;  // 00090CA3 jz 0x00090DCC
    // 00090CA9 lea esp, [esp] (filler)
loc_00090CB0:
    if (c.edx >= 0x6u) {  // 00090CB3 jb 0x00090CB9
        c.eax = c.esi;  // 00090CB5 mov eax, esi
        goto loc_00090CC1;  // 00090CB7 jmp 0x00090CC1
    }
    c.eax = c.ebp;  // 00090CB9 mov eax, ebp
    c.ecx = c.edx;  // 00090CBB mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00090CBD shl eax, cl
    c.eax = c.eax | c.esi;  // 00090CBF or eax, esi
loc_00090CC1:
    c.eax = c.eax & 0x3Fu;  // 00090CC1 and eax, 0x3F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_00090D40;  // 00090CC6 jnz 0x00090D40
    if (c.edx >= 0x4u) {  // 00090CCB jb 0x00090CD5
        c.esi = c.esi >> 4u;  // 00090CCD shr esi, 0x04
        c.edx = c.edx - 0x4u;  // 00090CD0 sub edx, 0x04
        goto loc_00090CE8;  // 00090CD3 jmp 0x00090CE8
    }
    c.ecx = 0x4u;  // 00090CD5 mov ecx, 0x04
    c.ecx = c.ecx - c.edx;  // 00090CDA sub ecx, edx
    c.esi = c.ebp;  // 00090CDC mov esi, ebp
    c.ebp = R32(c.edi);  // 00090CDE mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00090CE0 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090CE2 add edi, 0x04
    c.edx = c.edx + 0x1Cu;  // 00090CE5 add edx, 0x1C
loc_00090CE8:
    c.eax = c.eax & 0xFu;  // 00090CE8 and eax, 0x0F
    if (c.eax != 0) goto loc_00090D2A;  // 00090CEB jnz 0x00090D2A
    c.ecx = 0x4u;  // 00090CED mov ecx, 0x04
    if (c.ebx >= c.ecx) goto loc_00090D00;  // 00090CF4 jnb 0x00090D00
    ua = c.ebx;
    c.ecx = c.ebx;  // 00090CF8 mov ecx, ebx
    if (ua == 0) goto loc_00090D15;  // 00090CFA jz 0x00090D15
    // 00090CFC lea esp, [esp] (filler)
loc_00090D00:
    c.eax = R32(c.esp + 0x18u);  // 00090D00 mov eax, [esp+0x18]
    W32(c.eax, 0x0u);  // 00090D04 mov dword ptr [eax], 0x00
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00090D0A add eax, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00090D0E dec ecx
    ua = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 00090D0F mov [esp+0x18], eax
    if (ua != 0) goto loc_00090D00;  // 00090D13 jnz 0x00090D00
loc_00090D15:
    if (c.ebx < 0x4u) goto loc_00090DED;  // 00090D18 jb 0x00090DED
    c.ebx = c.ebx - 0x4u;  // 00090D1E sub ebx, 0x04
    W32(c.esp + 0x20u, c.ebx);  // 00090D21 mov [esp+0x20], ebx
    goto loc_00090DC0;  // 00090D25 jmp 0x00090DC0
loc_00090D2A:
    c.ecx = R32(c.esp + 0x18u);  // 00090D2A mov ecx, [esp+0x18]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00090D2E sar eax, 0x01
    c.eax = c.eax - 0x4u;  // 00090D30 sub eax, 0x04
    W32(c.ecx, c.eax);  // 00090D33 mov [ecx], eax
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 00090D35 add ecx, [esp+0x1C]
    c.ebx = c.ebx - 1u;  // 00090D39 dec ebx
    W32(c.esp + 0x20u, c.ebx);  // 00090D3A mov [esp+0x20], ebx
    goto loc_00090DBC;  // 00090D3E jmp 0x00090DBC
loc_00090D40:
    if (((c.eax & 0xFF) & 0x2u) == 0) {  // 00090D42 jnz 0x00090D6E
        c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00090D44 sar eax, 0x02
        c.ebx = 0u;  // 00090D47 xor ebx, ebx
        c.eax = c.eax & 0x7u;  // 00090D49 and eax, 0x07
        if (c.edx >= 0x5u) {  // 00090D4F jb 0x00090D59
            c.esi = c.esi >> 5u;  // 00090D51 shr esi, 0x05
            c.edx = c.edx - 0x5u;  // 00090D54 sub edx, 0x05
            goto loc_00090D9A;  // 00090D57 jmp 0x00090D9A
        }
        c.ecx = 0x5u;  // 00090D59 mov ecx, 0x05
        c.ecx = c.ecx - c.edx;  // 00090D5E sub ecx, edx
        c.esi = c.ebp;  // 00090D60 mov esi, ebp
        c.ebp = R32(c.edi);  // 00090D62 mov ebp, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00090D64 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00090D66 add edi, 0x04
        c.edx = c.edx + 0x1Bu;  // 00090D69 add edx, 0x1B
        goto loc_00090D9A;  // 00090D6C jmp 0x00090D9A
    }
    c.ebx = c.eax;  // 00090D6E mov ebx, eax
    c.ebx = uint32_t(int32_t(c.ebx) >> 2u);  // 00090D70 sar ebx, 0x02
    c.ebx = c.ebx & 0x1u;  // 00090D73 and ebx, 0x01
    c.ebx = c.ebx + 1u;  // 00090D76 inc ebx
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 00090D77 sar eax, 0x03
    if (c.edx >= 0x6u) {  // 00090D7D jb 0x00090D87
        c.esi = c.esi >> 6u;  // 00090D7F shr esi, 0x06
        c.edx = c.edx - 0x6u;  // 00090D82 sub edx, 0x06
        goto loc_00090D9A;  // 00090D85 jmp 0x00090D9A
    }
    c.ecx = 0x6u;  // 00090D87 mov ecx, 0x06
    c.ecx = c.ecx - c.edx;  // 00090D8C sub ecx, edx
    c.esi = c.ebp;  // 00090D8E mov esi, ebp
    c.ebp = R32(c.edi);  // 00090D90 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00090D92 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090D94 add edi, 0x04
    c.edx = c.edx + 0x1Au;  // 00090D97 add edx, 0x1A
loc_00090D9A:
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00090D9C jnz 0x00090DA1
        c.eax = c.eax + 0xFFFFFFF9u;  // 00090D9E add eax, 0xFFFFFFF9
    }
    c.ecx = c.ebx;  // 00090DA1 mov ecx, ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00090DA3 mov ebx, [esp+0x1C]
    c.eax = c.eax << (c.ecx & 31);  // 00090DA7 shl eax, cl
    c.ecx = R32(c.esp + 0x18u);  // 00090DA9 mov ecx, [esp+0x18]
    W32(c.ecx, c.eax);  // 00090DAD mov [ecx], eax
    c.eax = R32(c.esp + 0x20u);  // 00090DAF mov eax, [esp+0x20]
    c.ecx = c.ecx + c.ebx;  // 00090DB3 add ecx, ebx
    c.eax = c.eax - 1u;  // 00090DB5 dec eax
    W32(c.esp + 0x20u, c.eax);  // 00090DB6 mov [esp+0x20], eax
    c.ebx = c.eax;  // 00090DBA mov ebx, eax
loc_00090DBC:
    W32(c.esp + 0x18u, c.ecx);  // 00090DBC mov [esp+0x18], ecx
loc_00090DC0:
    if (c.ebx != 0) goto loc_00090CB0;  // 00090DC2 jnz 0x00090CB0
    c.eax = R32(c.esp + 0x14u);  // 00090DC8 mov eax, [esp+0x14]
loc_00090DCC:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00090DCC mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00090DCE neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00090DD0 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00090DD3 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00090DD6 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00090DDB sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00090DDD shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00090DE0 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00090DE4 pop edi
    c.esi = Pop(c);  // 00090DE5 pop esi
    c.ebp = Pop(c);  // 00090DE6 pop ebp
    W32(c.eax, c.edx);  // 00090DE7 mov [eax], edx
    c.eax = 0u;  // 00090DE9 xor eax, eax
    c.ebx = Pop(c);  // 00090DEB pop ebx
    return Ret(c);  // 00090DEC ret
loc_00090DED:
    c.esi = R32(c.esp + 0x14u);  // 00090DED mov esi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 00090DF1 mov al, dl
    c.ecx = 0x20u;  // 00090DF3 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00090DF8 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00090DFA neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00090DFC and al, 0x07
    c.ecx = c.ecx >> 3u;  // 00090DFE shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00090E01 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00090E05 pop edi
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00090E06 mov byte ptr [esi+0x04], al
    W32(c.esi, c.edx);  // 00090E09 mov [esi], edx
    c.esi = Pop(c);  // 00090E0B pop esi
    c.eax = 0x4u;  // 00090E0C mov eax, 0x04
    c.ebp = Pop(c);  // 00090E11 pop ebp
    c.eax = c.eax - c.ebx;  // 00090E12 sub eax, ebx
    c.ebx = Pop(c);  // 00090E14 pop ebx
    return Ret(c);  // 00090E15 ret
}

// NAL_EntropyPrefixMode_00090E20 (00090E20)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090E20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00090E20 push ebx
    Push(c, c.ebp);  // 00090E21 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00090E22 mov ebp, [esp+0x0C]
    c.ecx = uint32_t(R8(c.ebp + 0x4u));  // 00090E26 movzx ecx, byte ptr [ebp+0x04]
    Push(c, c.esi);  // 00090E2A push esi
    Push(c, c.edi);  // 00090E2B push edi
    c.edi = R32(c.ebp);  // 00090E2C mov edi, [ebp]
    c.eax = c.edi;  // 00090E2F mov eax, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090E31 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090E34 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090E36 mov ebx, [edi+0x04]
    c.eax = c.eax & 0x3u;  // 00090E39 and eax, 0x03
    c.edi = c.edi + 0x4u;  // 00090E3C add edi, 0x04
    c.ecx = c.ecx + c.eax * 8;  // 00090E3F lea ecx, [ecx+eax*8]
    c.eax = R32(c.esp + 0x20u);  // 00090E42 mov eax, [esp+0x20]
    c.edx = 0x20u;  // 00090E46 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090E4B shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090E4D add edi, 0x04
    c.edx = c.edx - c.ecx;  // 00090E50 sub edx, ecx
    if (c.eax == 0) goto loc_00090F77;  // 00090E54 jz 0x00090F77
    W32(c.esp + 0x20u, c.eax);  // 00090E5A mov [esp+0x20], eax
    // 00090E5E mov edi, edi (filler)
loc_00090E60:
    if (c.edx >= 0x7u) {  // 00090E63 jb 0x00090E69
        c.eax = c.esi;  // 00090E65 mov eax, esi
        goto loc_00090E71;  // 00090E67 jmp 0x00090E71
    }
    c.eax = c.ebx;  // 00090E69 mov eax, ebx
    c.ecx = c.edx;  // 00090E6B mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00090E6D shl eax, cl
    c.eax = c.eax | c.esi;  // 00090E6F or eax, esi
loc_00090E71:
    c.eax = c.eax & 0x7Fu;  // 00090E71 and eax, 0x7F
    c.ecx = c.eax;  // 00090E74 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 00090E76 and ecx, 0x07
    if (int32_t(c.ecx) >= int32_t(0x3u)) {  // 00090E7C jl 0x00090EAF
        c.eax = R32(c.esp + 0x18u);  // 00090E7E mov eax, [esp+0x18]
        c.ecx = c.ecx + 0xFFFFFFFBu;  // 00090E82 add ecx, 0xFFFFFFFB
        ua = c.edx; ub = 0x3u;
        W32(c.eax, c.ecx);  // 00090E88 mov [eax], ecx
        if (ua >= ub) {  // 00090E8A jb 0x00090E97
            c.esi = c.esi >> 3u;  // 00090E8C shr esi, 0x03
            c.edx = c.edx - 0x3u;  // 00090E8F sub edx, 0x03
            goto loc_00090F5A;  // 00090E92 jmp 0x00090F5A
        }
        c.ecx = 0x3u;  // 00090E97 mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 00090E9C sub ecx, edx
        c.esi = c.ebx;  // 00090E9E mov esi, ebx
        c.ebx = R32(c.edi);  // 00090EA0 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00090EA2 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00090EA4 add edi, 0x04
        c.edx = c.edx + 0x1Du;  // 00090EA7 add edx, 0x1D
        goto loc_00090F5A;  // 00090EAA jmp 0x00090F5A
    }
    if (c.ecx == 0) {  // 00090EB1 jnz 0x00090EEA
        c.ecx = R32(c.esp + 0x18u);  // 00090EB3 mov ecx, [esp+0x18]
        SetLow8(c.eax, (c.eax & 0xFF) & 0x8u);  // 00090EB7 and al, 0x08
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00090EB9 neg al
        c.eax = (c.eax & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 00090EBB sbb eax, eax (the carry of the neg)
        c.eax = c.eax & 0x6u;  // 00090EBD and eax, 0x06
        c.eax = c.eax + 0xFFFFFFFDu;  // 00090EC0 add eax, 0xFFFFFFFD
        ua = c.edx; ub = 0x4u;
        W32(c.ecx, c.eax);  // 00090EC6 mov [ecx], eax
        if (ua >= ub) {  // 00090EC8 jb 0x00090ED5
            c.esi = c.esi >> 4u;  // 00090ECA shr esi, 0x04
            c.edx = c.edx - 0x4u;  // 00090ECD sub edx, 0x04
            goto loc_00090F5A;  // 00090ED0 jmp 0x00090F5A
        }
        c.ecx = 0x4u;  // 00090ED5 mov ecx, 0x04
        c.ecx = c.ecx - c.edx;  // 00090EDA sub ecx, edx
        c.esi = c.ebx;  // 00090EDC mov esi, ebx
        c.ebx = R32(c.edi);  // 00090EDE mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00090EE0 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00090EE2 add edi, 0x04
        c.edx = c.edx + 0x1Cu;  // 00090EE5 add edx, 0x1C
        goto loc_00090F5A;  // 00090EE8 jmp 0x00090F5A
    }
    if (c.ecx == 0x1u) {  // 00090EED jnz 0x00090F19
        c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 00090EEF sar eax, 0x03
        c.ebp = 0u;  // 00090EF2 xor ebp, ebp
        c.eax = c.eax & 0x7u;  // 00090EF4 and eax, 0x07
        if (c.edx >= 0x6u) {  // 00090EFA jb 0x00090F04
            c.esi = c.esi >> 6u;  // 00090EFC shr esi, 0x06
            c.edx = c.edx - 0x6u;  // 00090EFF sub edx, 0x06
            goto loc_00090F45;  // 00090F02 jmp 0x00090F45
        }
        c.ecx = 0x6u;  // 00090F04 mov ecx, 0x06
        c.ecx = c.ecx - c.edx;  // 00090F09 sub ecx, edx
        c.esi = c.ebx;  // 00090F0B mov esi, ebx
        c.ebx = R32(c.edi);  // 00090F0D mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00090F0F shr esi, cl
        c.edi = c.edi + 0x4u;  // 00090F11 add edi, 0x04
        c.edx = c.edx + 0x1Au;  // 00090F14 add edx, 0x1A
        goto loc_00090F45;  // 00090F17 jmp 0x00090F45
    }
    c.ebp = c.eax;  // 00090F19 mov ebp, eax
    c.ebp = uint32_t(int32_t(c.ebp) >> 3u);  // 00090F1B sar ebp, 0x03
    c.ebp = c.ebp & 0x1u;  // 00090F1E and ebp, 0x01
    c.ebp = c.ebp + 1u;  // 00090F21 inc ebp
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 00090F22 sar eax, 0x04
    if (c.edx >= 0x7u) {  // 00090F28 jb 0x00090F32
        c.esi = c.esi >> 7u;  // 00090F2A shr esi, 0x07
        c.edx = c.edx - 0x7u;  // 00090F2D sub edx, 0x07
        goto loc_00090F45;  // 00090F30 jmp 0x00090F45
    }
    c.ecx = 0x7u;  // 00090F32 mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 00090F37 sub ecx, edx
    c.esi = c.ebx;  // 00090F39 mov esi, ebx
    c.ebx = R32(c.edi);  // 00090F3B mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00090F3D shr esi, cl
    c.edi = c.edi + 0x4u;  // 00090F3F add edi, 0x04
    c.edx = c.edx + 0x19u;  // 00090F42 add edx, 0x19
loc_00090F45:
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00090F47 jnz 0x00090F4C
        c.eax = c.eax + 0xFFFFFFF9u;  // 00090F49 add eax, 0xFFFFFFF9
    }
    c.ecx = c.ebp;  // 00090F4C mov ecx, ebp
    c.ebp = R32(c.esp + 0x14u);  // 00090F4E mov ebp, [esp+0x14]
    c.eax = c.eax << (c.ecx & 31);  // 00090F52 shl eax, cl
    c.ecx = R32(c.esp + 0x18u);  // 00090F54 mov ecx, [esp+0x18]
    W32(c.ecx, c.eax);  // 00090F58 mov [ecx], eax
loc_00090F5A:
    c.eax = R32(c.esp + 0x1Cu);  // 00090F5A mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 00090F5E mov ecx, [esp+0x18]
    c.ecx = c.ecx + c.eax;  // 00090F62 add ecx, eax
    c.eax = R32(c.esp + 0x20u);  // 00090F64 mov eax, [esp+0x20]
    c.eax = c.eax - 1u;  // 00090F68 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.ecx);  // 00090F69 mov [esp+0x18], ecx
    W32(c.esp + 0x20u, c.eax);  // 00090F6D mov [esp+0x20], eax
    if (ua != 0) goto loc_00090E60;  // 00090F71 jnz 0x00090E60
loc_00090F77:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00090F77 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00090F79 neg cl
    c.eax = 0x20u;  // 00090F7B mov eax, 0x20
    c.eax = c.eax - c.edx;  // 00090F80 sub eax, edx
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00090F82 and cl, 0x07
    c.eax = c.eax >> 3u;  // 00090F85 shr eax, 0x03
    W8(c.ebp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00090F88 mov byte ptr [ebp+0x04], cl
    c.ecx = c.eax + c.edi * 1 - 0x8u;  // 00090F8B lea ecx, [eax+edi*1-0x08]
    c.edi = Pop(c);  // 00090F8F pop edi
    c.esi = Pop(c);  // 00090F90 pop esi
    W32(c.ebp, c.ecx);  // 00090F91 mov [ebp], ecx
    c.ebp = Pop(c);  // 00090F94 pop ebp
    c.eax = 0u;  // 00090F95 xor eax, eax
    c.ebx = Pop(c);  // 00090F97 pop ebx
    return Ret(c);  // 00090F98 ret
}

// NAL_EntropyPrefixMode_00090FA0 (00090FA0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00090FA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00090FA0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00090FA4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00090FA8 push ebx
    Push(c, c.ebp);  // 00090FA9 push ebp
    Push(c, c.esi);  // 00090FAA push esi
    Push(c, c.edi);  // 00090FAB push edi
    c.edi = R32(c.eax);  // 00090FAC mov edi, [eax]
    c.ecx = c.edi;  // 00090FAE mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 00090FB0 and ecx, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090FB3 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090FB6 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00090FB8 mov ebx, [edi+0x04]
    c.ecx = c.edx + c.ecx * 8;  // 00090FBB lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 00090FBE add edi, 0x04
    c.edx = 0x20u;  // 00090FC1 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00090FC6 shr esi, cl
    c.edx = c.edx - c.ecx;  // 00090FC8 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 00090FCA mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 00090FCE add edi, 0x04
    if (c.ecx == 0) goto loc_00091148;  // 00090FD3 jz 0x00091148
    c.ebp = R32(c.esp + 0x18u);  // 00090FD9 mov ebp, [esp+0x18]
    // 00090FDD lea ecx, [ecx] (filler)
loc_00090FE0:
    if (c.edx >= 0x7u) {  // 00090FE3 jb 0x00090FE9
        c.eax = c.esi;  // 00090FE5 mov eax, esi
        goto loc_00090FF1;  // 00090FE7 jmp 0x00090FF1
    }
    c.eax = c.ebx;  // 00090FE9 mov eax, ebx
    c.ecx = c.edx;  // 00090FEB mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00090FED shl eax, cl
    c.eax = c.eax | c.esi;  // 00090FEF or eax, esi
loc_00090FF1:
    c.eax = c.eax & 0x7Fu;  // 00090FF1 and eax, 0x7F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0009106E;  // 00090FF6 jnz 0x0009106E
    if (c.edx >= 0x2u) {  // 00090FFB jb 0x00091005
        c.esi = c.esi >> 2u;  // 00090FFD shr esi, 0x02
        c.edx = c.edx - 0x2u;  // 00091000 sub edx, 0x02
        goto loc_00091018;  // 00091003 jmp 0x00091018
    }
    c.ecx = 0x2u;  // 00091005 mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 0009100A sub ecx, edx
    c.esi = c.ebx;  // 0009100C mov esi, ebx
    c.ebx = R32(c.edi);  // 0009100E mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091010 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091012 add edi, 0x04
    c.edx = c.edx + 0x1Eu;  // 00091015 add edx, 0x1E
loc_00091018:
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00091053;  // 0009101A jnz 0x00091053
    c.ecx = R32(c.esp + 0x20u);  // 0009101C mov ecx, [esp+0x20]
    c.eax = 0x8u;  // 00091020 mov eax, 0x08
    if (c.ecx >= c.eax) goto loc_00091030;  // 00091027 jnb 0x00091030
    ua = c.ecx;
    c.eax = c.ecx;  // 0009102B mov eax, ecx
    if (ua == 0) goto loc_0009103E;  // 0009102D jz 0x0009103E
loc_00091030:
    W32(c.ebp, 0x0u);  // 00091030 mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00091037 add ebp, [esp+0x1C]
    c.eax = c.eax - 1u;  // 0009103B dec eax
    if (c.eax != 0) goto loc_00091030;  // 0009103C jnz 0x00091030
loc_0009103E:
    if (c.ecx < 0x8u) goto loc_00091169;  // 00091041 jb 0x00091169
    c.ecx = c.ecx - 0x8u;  // 00091047 sub ecx, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 0009104A mov [esp+0x20], ecx
    goto loc_00091138;  // 0009104E jmp 0x00091138
loc_00091053:
    c.ecx = R32(c.esp + 0x1Cu);  // 00091053 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 00091057 mov eax, [esp+0x20]
    W32(c.ebp, 0x0u);  // 0009105B mov dword ptr [ebp], 0x00
    c.ebp = c.ebp + c.ecx;  // 00091062 add ebp, ecx
    c.eax = c.eax - 1u;  // 00091064 dec eax
    W32(c.esp + 0x20u, c.eax);  // 00091065 mov [esp+0x20], eax
    goto loc_00091138;  // 00091069 jmp 0x00091138
loc_0009106E:
    if (((c.eax & 0xFF) & 0x2u) == 0) {  // 00091070 jnz 0x000910B0
        c.ecx = R32(c.esp + 0x20u);  // 00091072 mov ecx, [esp+0x20]
        c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00091076 sar eax, 0x01
        c.eax = c.eax & 0x2u;  // 00091078 and eax, 0x02
        c.eax = c.eax - 1u;  // 0009107B dec eax
        W32(c.ebp, c.eax);  // 0009107C mov [ebp], eax
        c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 0009107F add ebp, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 00091083 dec ecx
        ua = c.edx; ub = 0x3u;
        W32(c.esp + 0x20u, c.ecx);  // 00091087 mov [esp+0x20], ecx
        if (ua >= ub) {  // 0009108B jb 0x00091098
            c.esi = c.esi >> 3u;  // 0009108D shr esi, 0x03
            c.edx = c.edx - 0x3u;  // 00091090 sub edx, 0x03
            goto loc_00091138;  // 00091093 jmp 0x00091138
        }
        c.ecx = 0x3u;  // 00091098 mov ecx, 0x03
        c.ecx = c.ecx - c.edx;  // 0009109D sub ecx, edx
        c.esi = c.ebx;  // 0009109F mov esi, ebx
        c.ebx = R32(c.edi);  // 000910A1 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000910A3 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000910A5 add edi, 0x04
        c.edx = c.edx + 0x1Du;  // 000910A8 add edx, 0x1D
        goto loc_00091138;  // 000910AB jmp 0x00091138
    }
    if (((c.eax & 0xFF) & 0xCu) == 0) {  // 000910B2 jnz 0x000910F3
        c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 000910B4 sar eax, 0x04
        c.eax = c.eax & 0x3u;  // 000910B7 and eax, 0x03
        if (((c.eax & 0xFF) & 0x2u) == 0) {  // 000910BC jnz 0x000910C1
            c.eax = c.eax + 0xFFFFFFFDu;  // 000910BE add eax, 0xFFFFFFFD
        }
        c.ecx = R32(c.esp + 0x20u);  // 000910C1 mov ecx, [esp+0x20]
        W32(c.ebp, c.eax);  // 000910C5 mov [ebp], eax
        c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 000910C8 add ebp, [esp+0x1C]
        c.ecx = c.ecx - 1u;  // 000910CC dec ecx
        ua = c.edx; ub = 0x6u;
        W32(c.esp + 0x20u, c.ecx);  // 000910D0 mov [esp+0x20], ecx
        if (ua >= ub) {  // 000910D4 jb 0x000910DE
            c.esi = c.esi >> 6u;  // 000910D6 shr esi, 0x06
            c.edx = c.edx - 0x6u;  // 000910D9 sub edx, 0x06
            goto loc_00091138;  // 000910DC jmp 0x00091138
        }
        c.ecx = 0x6u;  // 000910DE mov ecx, 0x06
        c.ecx = c.ecx - c.edx;  // 000910E3 sub ecx, edx
        c.esi = c.ebx;  // 000910E5 mov esi, ebx
        c.ebx = R32(c.edi);  // 000910E7 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 000910E9 shr esi, cl
        c.edi = c.edi + 0x4u;  // 000910EB add edi, 0x04
        c.edx = c.edx + 0x1Au;  // 000910EE add edx, 0x1A
        goto loc_00091138;  // 000910F1 jmp 0x00091138
    }
    c.ecx = c.eax;  // 000910F3 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 000910F5 sar ecx, 0x02
    c.ecx = c.ecx & 0x3u;  // 000910F8 and ecx, 0x03
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 000910FB sar eax, 0x04
    c.ecx = c.ecx - 1u;  // 000910FE dec ecx
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00091101 jnz 0x00091106
        c.eax = c.eax + 0xFFFFFFF9u;  // 00091103 add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 00091106 shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 00091108 mov ecx, [esp+0x20]
    W32(c.ebp, c.eax);  // 0009110C mov [ebp], eax
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 0009110F add ebp, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00091113 dec ecx
    ua = c.edx; ub = 0x7u;
    W32(c.esp + 0x20u, c.ecx);  // 00091117 mov [esp+0x20], ecx
    if (ua >= ub) {  // 0009111B jb 0x00091125
        c.esi = c.esi >> 7u;  // 0009111D shr esi, 0x07
        c.edx = c.edx - 0x7u;  // 00091120 sub edx, 0x07
        goto loc_00091138;  // 00091123 jmp 0x00091138
    }
    c.ecx = 0x7u;  // 00091125 mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 0009112A sub ecx, edx
    c.esi = c.ebx;  // 0009112C mov esi, ebx
    c.ebx = R32(c.edi);  // 0009112E mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091130 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091132 add edi, 0x04
    c.edx = c.edx + 0x19u;  // 00091135 add edx, 0x19
loc_00091138:
    c.eax = R32(c.esp + 0x20u);  // 00091138 mov eax, [esp+0x20]
    if (c.eax != 0) goto loc_00090FE0;  // 0009113E jnz 0x00090FE0
    c.eax = R32(c.esp + 0x14u);  // 00091144 mov eax, [esp+0x14]
loc_00091148:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00091148 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0009114A neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0009114C and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0009114F mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00091152 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00091157 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00091159 shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 0009115C lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091160 pop edi
    c.esi = Pop(c);  // 00091161 pop esi
    c.ebp = Pop(c);  // 00091162 pop ebp
    W32(c.eax, c.edx);  // 00091163 mov [eax], edx
    c.eax = 0u;  // 00091165 xor eax, eax
    c.ebx = Pop(c);  // 00091167 pop ebx
    return Ret(c);  // 00091168 ret
loc_00091169:
    c.eax = R32(c.esp + 0x14u);  // 00091169 mov eax, [esp+0x14]
    c.esi = 0x20u;  // 0009116D mov esi, 0x20
    c.esi = c.esi - c.edx;  // 00091172 sub esi, edx
    SetLow8(c.ebx, (c.edx & 0xFF));  // 00091174 mov bl, dl
    c.esi = c.esi >> 3u;  // 00091176 shr esi, 0x03
    c.edx = c.esi + c.edi * 1 - 0x8u;  // 00091179 lea edx, [esi+edi*1-0x08]
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0009117D neg bl
    c.edi = Pop(c);  // 0009117F pop edi
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x7u);  // 00091180 and bl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00091183 mov byte ptr [eax+0x04], bl
    c.esi = Pop(c);  // 00091186 pop esi
    W32(c.eax, c.edx);  // 00091187 mov [eax], edx
    c.eax = 0x8u;  // 00091189 mov eax, 0x08
    c.ebp = Pop(c);  // 0009118E pop ebp
    c.eax = c.eax - c.ecx;  // 0009118F sub eax, ecx
    c.ebx = Pop(c);  // 00091191 pop ebx
    return Ret(c);  // 00091192 ret
}

// NAL_EntropyPrefixMode_000911A0 (000911A0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_000911A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 000911A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000911A1 mov eax, [esp+0x08]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000911A5 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000911A9 push ebx
    Push(c, c.ebp);  // 000911AA push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 000911AB mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 000911AF push esi
    Push(c, c.edi);  // 000911B0 push edi
    c.edi = R32(c.eax);  // 000911B1 mov edi, [eax]
    c.ecx = c.edi;  // 000911B3 mov ecx, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 000911B5 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 000911B8 mov esi, [edi]
    c.ecx = c.ecx & 0x3u;  // 000911BA and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000911BD lea ecx, [edx+ecx*8]
    c.edx = R32(c.edi + 0x4u);  // 000911C0 mov edx, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 000911C3 add edi, 0x04
    W32(c.esp + 0x10u, c.edx);  // 000911C6 mov [esp+0x10], edx
    c.edx = 0x20u;  // 000911CA mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 000911CF shr esi, cl
    c.edi = c.edi + 0x4u;  // 000911D1 add edi, 0x04
    c.edx = c.edx - c.ecx;  // 000911D4 sub edx, ecx
    if (c.ebp == 0) goto loc_000912B9;  // 000911D8 jz 0x000912B9
    c.ebx = R32(c.esp + 0x1Cu);  // 000911DE mov ebx, [esp+0x1C]
loc_000911E2:
    if (c.edx >= 0x6u) {  // 000911E5 jb 0x000911EB
        c.eax = c.esi;  // 000911E7 mov eax, esi
        goto loc_000911F5;  // 000911E9 jmp 0x000911F5
    }
    c.eax = R32(c.esp + 0x10u);  // 000911EB mov eax, [esp+0x10]
    c.ecx = c.edx;  // 000911EF mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000911F1 shl eax, cl
    c.eax = c.eax | c.esi;  // 000911F3 or eax, esi
loc_000911F5:
    c.eax = c.eax & 0x3Fu;  // 000911F5 and eax, 0x3F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0009126D;  // 000911FA jnz 0x0009126D
    if (c.edx >= 0x4u) {  // 000911FF jb 0x00091209
        c.esi = c.esi >> 4u;  // 00091201 shr esi, 0x04
        c.edx = c.edx - 0x4u;  // 00091204 sub edx, 0x04
        goto loc_00091222;  // 00091207 jmp 0x00091222
    }
    c.esi = R32(c.esp + 0x10u);  // 00091209 mov esi, [esp+0x10]
    c.ecx = 0x4u;  // 0009120D mov ecx, 0x04
    c.ecx = c.ecx - c.edx;  // 00091212 sub ecx, edx
    c.esi = c.esi >> (c.ecx & 31);  // 00091214 shr esi, cl
    c.ecx = R32(c.edi);  // 00091216 mov ecx, [edi]
    c.edi = c.edi + 0x4u;  // 00091218 add edi, 0x04
    W32(c.esp + 0x10u, c.ecx);  // 0009121B mov [esp+0x10], ecx
    c.edx = c.edx + 0x1Cu;  // 0009121F add edx, 0x1C
loc_00091222:
    c.eax = c.eax & 0xFu;  // 00091222 and eax, 0x0F
    if (c.eax != 0) goto loc_0009125D;  // 00091225 jnz 0x0009125D
    c.eax = 0x4u;  // 00091227 mov eax, 0x04
    if (c.ebp >= c.eax) goto loc_00091240;  // 0009122E jnb 0x00091240
    ua = c.ebp;
    c.eax = c.ebp;  // 00091232 mov eax, ebp
    if (ua == 0) goto loc_0009124F;  // 00091234 jz 0x0009124F
    goto loc_00091240;  // 00091236 jmp 0x00091240
loc_00091240:
    c.ecx = R32(c.esp + 0x20u);  // 00091240 mov ecx, [esp+0x20]
    W32(c.ebx, 0x0u);  // 00091244 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + c.ecx;  // 0009124A add ebx, ecx
    c.eax = c.eax - 1u;  // 0009124C dec eax
    if (c.eax != 0) goto loc_00091240;  // 0009124D jnz 0x00091240
loc_0009124F:
    if (c.ebp < 0x4u) goto loc_000912DB;  // 00091252 jb 0x000912DB
    c.ebp = c.ebp - 0x4u;  // 00091258 sub ebp, 0x04
    goto loc_000912AD;  // 0009125B jmp 0x000912AD
loc_0009125D:
    c.ecx = R32(c.esp + 0x20u);  // 0009125D mov ecx, [esp+0x20]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00091261 sar eax, 0x01
    c.eax = c.eax - 0x4u;  // 00091263 sub eax, 0x04
    W32(c.ebx, c.eax);  // 00091266 mov [ebx], eax
    c.ebx = c.ebx + c.ecx;  // 00091268 add ebx, ecx
    c.ebp = c.ebp - 1u;  // 0009126A dec ebp
    goto loc_000912AD;  // 0009126B jmp 0x000912AD
loc_0009126D:
    c.ecx = c.eax;  // 0009126D mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 0009126F sar ecx, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 00091271 sar eax, 0x03
    c.ecx = c.ecx & 0x3u;  // 00091274 and ecx, 0x03
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 00091279 jnz 0x0009127E
        c.eax = c.eax + 0xFFFFFFF9u;  // 0009127B add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 0009127E shl eax, cl
    W32(c.ebx, c.eax);  // 00091280 mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x20u);  // 00091282 add ebx, [esp+0x20]
    c.ebp = c.ebp - 1u;  // 00091286 dec ebp
    if (c.edx >= 0x6u) {  // 0009128A jb 0x00091294
        c.esi = c.esi >> 6u;  // 0009128C shr esi, 0x06
        c.edx = c.edx - 0x6u;  // 0009128F sub edx, 0x06
        goto loc_000912AD;  // 00091292 jmp 0x000912AD
    }
    c.esi = R32(c.esp + 0x10u);  // 00091294 mov esi, [esp+0x10]
    c.eax = R32(c.edi);  // 00091298 mov eax, [edi]
    c.ecx = 0x6u;  // 0009129A mov ecx, 0x06
    c.ecx = c.ecx - c.edx;  // 0009129F sub ecx, edx
    c.esi = c.esi >> (c.ecx & 31);  // 000912A1 shr esi, cl
    c.edi = c.edi + 0x4u;  // 000912A3 add edi, 0x04
    W32(c.esp + 0x10u, c.eax);  // 000912A6 mov [esp+0x10], eax
    c.edx = c.edx + 0x1Au;  // 000912AA add edx, 0x1A
loc_000912AD:
    if (c.ebp != 0) goto loc_000911E2;  // 000912AF jnz 0x000911E2
    c.eax = R32(c.esp + 0x18u);  // 000912B5 mov eax, [esp+0x18]
loc_000912B9:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000912B9 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000912BB neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000912BD and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000912C0 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000912C3 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000912C8 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000912CA shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 000912CD lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000912D1 pop edi
    c.esi = Pop(c);  // 000912D2 pop esi
    c.ebp = Pop(c);  // 000912D3 pop ebp
    W32(c.eax, c.edx);  // 000912D4 mov [eax], edx
    c.eax = 0u;  // 000912D6 xor eax, eax
    c.ebx = Pop(c);  // 000912D8 pop ebx
    c.ecx = Pop(c);  // 000912D9 pop ecx
    return Ret(c);  // 000912DA ret
loc_000912DB:
    c.eax = R32(c.esp + 0x18u);  // 000912DB mov eax, [esp+0x18]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000912DF mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000912E1 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000912E3 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000912E6 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000912E9 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000912EE sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000912F0 shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 000912F3 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000912F7 pop edi
    W32(c.eax, c.edx);  // 000912F8 mov [eax], edx
    c.eax = 0x4u;  // 000912FA mov eax, 0x04
    c.esi = Pop(c);  // 000912FF pop esi
    c.eax = c.eax - c.ebp;  // 00091300 sub eax, ebp
    c.ebp = Pop(c);  // 00091302 pop ebp
    c.ebx = Pop(c);  // 00091303 pop ebx
    c.ecx = Pop(c);  // 00091304 pop ecx
    return Ret(c);  // 00091305 ret
}

// NAL_EntropyPrefixMode_00091310 (00091310)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00091310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00091310 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 00091314 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 00091318 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00091319 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0009131D push ebp
    Push(c, c.esi);  // 0009131E push esi
    Push(c, c.edi);  // 0009131F push edi
    c.edi = R32(c.edx);  // 00091320 mov edi, [edx]
    c.eax = c.edi;  // 00091322 mov eax, edi
    c.edi = c.edi & 0xFFFFFFFCu;  // 00091324 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00091327 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 00091329 mov ebp, [edi+0x04]
    c.eax = c.eax & 0x3u;  // 0009132C and eax, 0x03
    c.ecx = c.ecx + c.eax * 8;  // 0009132F lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 00091332 add edi, 0x04
    c.eax = 0x20u;  // 00091335 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 0009133A shr esi, cl
    c.edi = c.edi + 0x4u;  // 0009133C add edi, 0x04
    c.eax = c.eax - c.ecx;  // 0009133F sub eax, ecx
    if (c.ebx == 0) goto loc_00091478;  // 00091343 jz 0x00091478
    // 00091349 lea esp, [esp] (filler)
loc_00091350:
    if (c.eax >= 0x6u) {  // 00091353 jb 0x00091359
        c.edx = c.esi;  // 00091355 mov edx, esi
        goto loc_00091361;  // 00091357 jmp 0x00091361
    }
    c.edx = c.ebp;  // 00091359 mov edx, ebp
    c.ecx = c.eax;  // 0009135B mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0009135D shl edx, cl
    c.edx = c.edx | c.esi;  // 0009135F or edx, esi
loc_00091361:
    c.edx = c.edx & 0x3Fu;  // 00091361 and edx, 0x3F
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_000913E7;  // 00091367 jnz 0x000913E7
    if (c.eax >= 0x5u) {  // 0009136C jb 0x00091376
        c.esi = c.esi >> 5u;  // 0009136E shr esi, 0x05
        c.eax = c.eax - 0x5u;  // 00091371 sub eax, 0x05
        goto loc_00091389;  // 00091374 jmp 0x00091389
    }
    c.ecx = 0x5u;  // 00091376 mov ecx, 0x05
    c.ecx = c.ecx - c.eax;  // 0009137B sub ecx, eax
    c.esi = c.ebp;  // 0009137D mov esi, ebp
    c.ebp = R32(c.edi);  // 0009137F mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091381 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091383 add edi, 0x04
    c.eax = c.eax + 0x1Bu;  // 00091386 add eax, 0x1B
loc_00091389:
    c.edx = c.edx & 0x1Fu;  // 00091389 and edx, 0x1F
    if (c.edx != 0) goto loc_000913CA;  // 0009138C jnz 0x000913CA
    c.edx = 0x5u;  // 0009138E mov edx, 0x05
    if (c.ebx >= c.edx) goto loc_000913A0;  // 00091395 jnb 0x000913A0
    ua = c.ebx;
    c.edx = c.ebx;  // 00091399 mov edx, ebx
    if (ua == 0) goto loc_000913B5;  // 0009139B jz 0x000913B5
    // 0009139D lea ecx, [ecx] (filler)
loc_000913A0:
    c.ecx = R32(c.esp + 0x18u);  // 000913A0 mov ecx, [esp+0x18]
    W32(c.ecx, 0x0u);  // 000913A4 mov dword ptr [ecx], 0x00
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 000913AA add ecx, [esp+0x1C]
    c.edx = c.edx - 1u;  // 000913AE dec edx
    ua = c.edx;
    W32(c.esp + 0x18u, c.ecx);  // 000913AF mov [esp+0x18], ecx
    if (ua != 0) goto loc_000913A0;  // 000913B3 jnz 0x000913A0
loc_000913B5:
    if (c.ebx < 0x5u) goto loc_00091499;  // 000913B8 jb 0x00091499
    c.ebx = c.ebx - 0x5u;  // 000913BE sub ebx, 0x05
    W32(c.esp + 0x20u, c.ebx);  // 000913C1 mov [esp+0x20], ebx
    goto loc_0009146C;  // 000913C5 jmp 0x0009146C
loc_000913CA:
    c.ecx = R32(c.esp + 0x18u);  // 000913CA mov ecx, [esp+0x18]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000913CE sar edx, 0x01
    c.edx = c.edx - 0x8u;  // 000913D0 sub edx, 0x08
    W32(c.ecx, c.edx);  // 000913D3 mov [ecx], edx
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 000913D5 add ecx, [esp+0x1C]
    c.ebx = c.ebx - 1u;  // 000913D9 dec ebx
    W32(c.esp + 0x18u, c.ecx);  // 000913DA mov [esp+0x18], ecx
    W32(c.esp + 0x20u, c.ebx);  // 000913DE mov [esp+0x20], ebx
    goto loc_0009146C;  // 000913E2 jmp 0x0009146C
loc_000913E7:
    if (((c.edx & 0xFF) & 0x2u) == 0) {  // 000913EA jnz 0x00091419
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 000913EC sar edx, 0x02
        c.edx = c.edx & 0x7u;  // 000913EF and edx, 0x07
        ua = c.eax; ub = 0x5u;
        c.ebx = 0x1u;  // 000913F5 mov ebx, 0x01
        if (ua >= ub) {  // 000913FA jb 0x00091404
            c.esi = c.esi >> 5u;  // 000913FC shr esi, 0x05
            c.eax = c.eax - 0x5u;  // 000913FF sub eax, 0x05
            goto loc_00091447;  // 00091402 jmp 0x00091447
        }
        c.ecx = 0x5u;  // 00091404 mov ecx, 0x05
        c.ecx = c.ecx - c.eax;  // 00091409 sub ecx, eax
        c.esi = c.ebp;  // 0009140B mov esi, ebp
        c.ebp = R32(c.edi);  // 0009140D mov ebp, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 0009140F shr esi, cl
        c.edi = c.edi + 0x4u;  // 00091411 add edi, 0x04
        c.eax = c.eax + 0x1Bu;  // 00091414 add eax, 0x1B
        goto loc_00091447;  // 00091417 jmp 0x00091447
    }
    c.ebx = c.edx;  // 00091419 mov ebx, edx
    c.ebx = uint32_t(int32_t(c.ebx) >> 2u);  // 0009141B sar ebx, 0x02
    c.ebx = c.ebx & 0x1u;  // 0009141E and ebx, 0x01
    c.ebx = c.ebx + 0x2u;  // 00091421 add ebx, 0x02
    c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091424 sar edx, 0x03
    if (c.eax >= 0x6u) {  // 0009142A jb 0x00091434
        c.esi = c.esi >> 6u;  // 0009142C shr esi, 0x06
        c.eax = c.eax - 0x6u;  // 0009142F sub eax, 0x06
        goto loc_00091447;  // 00091432 jmp 0x00091447
    }
    c.ecx = 0x6u;  // 00091434 mov ecx, 0x06
    c.ecx = c.ecx - c.eax;  // 00091439 sub ecx, eax
    c.esi = c.ebp;  // 0009143B mov esi, ebp
    c.ebp = R32(c.edi);  // 0009143D mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0009143F shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091441 add edi, 0x04
    c.eax = c.eax + 0x1Au;  // 00091444 add eax, 0x1A
loc_00091447:
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 0009144A jnz 0x0009144F
        c.edx = c.edx + 0xFFFFFFF9u;  // 0009144C add edx, 0xFFFFFFF9
    }
    c.ecx = c.ebx;  // 0009144F mov ecx, ebx
    c.edx = c.edx << (c.ecx & 31);  // 00091451 shl edx, cl
    c.ecx = R32(c.esp + 0x18u);  // 00091453 mov ecx, [esp+0x18]
    W32(c.ecx, c.edx);  // 00091457 mov [ecx], edx
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 00091459 add ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 0009145D mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00091461 mov ecx, [esp+0x20]
    c.ecx = c.ecx - 1u;  // 00091465 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 00091466 mov [esp+0x20], ecx
    c.ebx = c.ecx;  // 0009146A mov ebx, ecx
loc_0009146C:
    if (c.ebx != 0) goto loc_00091350;  // 0009146E jnz 0x00091350
    c.edx = R32(c.esp + 0x14u);  // 00091474 mov edx, [esp+0x14]
loc_00091478:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00091478 mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0009147A neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0009147C and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0009147F mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 00091482 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00091487 sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00091489 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 0009148C lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091490 pop edi
    c.esi = Pop(c);  // 00091491 pop esi
    c.ebp = Pop(c);  // 00091492 pop ebp
    W32(c.edx, c.eax);  // 00091493 mov [edx], eax
    c.eax = 0u;  // 00091495 xor eax, eax
    c.ebx = Pop(c);  // 00091497 pop ebx
    return Ret(c);  // 00091498 ret
loc_00091499:
    c.esi = R32(c.esp + 0x14u);  // 00091499 mov esi, [esp+0x14]
    SetLow8(c.edx, (c.eax & 0xFF));  // 0009149D mov dl, al
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 0009149F neg dl
    c.ecx = 0x20u;  // 000914A1 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 000914A6 sub ecx, eax
    SetLow8(c.edx, (c.edx & 0xFF) & 0x7u);  // 000914A8 and dl, 0x07
    W8(c.esi + 0x4u, uint8_t((c.edx & 0xFF)));  // 000914AB mov byte ptr [esi+0x04], dl
    c.ecx = c.ecx >> 3u;  // 000914AE shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 000914B1 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 000914B5 pop edi
    W32(c.esi, c.edx);  // 000914B6 mov [esi], edx
    c.esi = Pop(c);  // 000914B8 pop esi
    c.eax = 0x5u;  // 000914B9 mov eax, 0x05
    c.ebp = Pop(c);  // 000914BE pop ebp
    c.eax = c.eax - c.ebx;  // 000914BF sub eax, ebx
    c.ebx = Pop(c);  // 000914C1 pop ebx
    return Ret(c);  // 000914C2 ret
}

// NAL_EntropyPrefixMode_000914D0 (000914D0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_000914D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000914D0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000914D4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000914D8 push ebx
    Push(c, c.ebp);  // 000914D9 push ebp
    Push(c, c.esi);  // 000914DA push esi
    Push(c, c.edi);  // 000914DB push edi
    c.edi = R32(c.eax);  // 000914DC mov edi, [eax]
    c.ecx = c.edi;  // 000914DE mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 000914E0 and ecx, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000914E3 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 000914E6 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 000914E8 mov ebp, [edi+0x04]
    c.ecx = c.edx + c.ecx * 8;  // 000914EB lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 000914EE add edi, 0x04
    c.edx = 0x20u;  // 000914F1 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 000914F6 shr esi, cl
    c.edx = c.edx - c.ecx;  // 000914F8 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 000914FA mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 000914FE add edi, 0x04
    if (c.ecx == 0) goto loc_000915EE;  // 00091503 jz 0x000915EE
    c.ebx = R32(c.esp + 0x18u);  // 00091509 mov ebx, [esp+0x18]
    // 0009150D lea ecx, [ecx] (filler)
loc_00091510:
    if (c.edx >= 0x6u) {  // 00091513 jb 0x00091519
        c.eax = c.esi;  // 00091515 mov eax, esi
        goto loc_00091525;  // 00091517 jmp 0x00091525
    }
    c.ecx = c.edx;  // 00091519 mov ecx, edx
    c.eax = c.ebp;  // 0009151B mov eax, ebp
    c.eax = c.eax << (c.ecx & 31);  // 0009151D shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 0009151F mov ecx, [esp+0x20]
    c.eax = c.eax | c.esi;  // 00091523 or eax, esi
loc_00091525:
    c.eax = c.eax & 0x3Fu;  // 00091525 and eax, 0x3F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0009159B;  // 0009152A jnz 0x0009159B
    if (c.edx >= 0x5u) {  // 0009152F jb 0x00091539
        c.esi = c.esi >> 5u;  // 00091531 shr esi, 0x05
        c.edx = c.edx - 0x5u;  // 00091534 sub edx, 0x05
        goto loc_00091550;  // 00091537 jmp 0x00091550
    }
    c.ecx = 0x5u;  // 00091539 mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 0009153E sub ecx, edx
    c.esi = c.ebp;  // 00091540 mov esi, ebp
    c.ebp = R32(c.edi);  // 00091542 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091544 shr esi, cl
    c.ecx = R32(c.esp + 0x20u);  // 00091546 mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009154A add edi, 0x04
    c.edx = c.edx + 0x1Bu;  // 0009154D add edx, 0x1B
loc_00091550:
    c.eax = c.eax & 0x1Fu;  // 00091550 and eax, 0x1F
    if (c.eax != 0) goto loc_00091589;  // 00091553 jnz 0x00091589
    c.eax = 0x5u;  // 00091555 mov eax, 0x05
    if (c.ecx >= c.eax) goto loc_00091564;  // 0009155C jnb 0x00091564
    ua = c.ecx;
    c.eax = c.ecx;  // 00091560 mov eax, ecx
    if (ua == 0) goto loc_00091577;  // 00091562 jz 0x00091577
loc_00091564:
    c.ecx = R32(c.esp + 0x1Cu);  // 00091564 mov ecx, [esp+0x1C]
    W32(c.ebx, 0x0u);  // 00091568 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + c.ecx;  // 0009156E add ebx, ecx
    c.eax = c.eax - 1u;  // 00091570 dec eax
    if (c.eax != 0) goto loc_00091564;  // 00091571 jnz 0x00091564
    c.ecx = R32(c.esp + 0x20u);  // 00091573 mov ecx, [esp+0x20]
loc_00091577:
    if (c.ecx < 0x5u) goto loc_0009160F;  // 0009157A jb 0x0009160F
    c.ecx = c.ecx - 0x5u;  // 00091580 sub ecx, 0x05
    W32(c.esp + 0x20u, c.ecx);  // 00091583 mov [esp+0x20], ecx
    goto loc_000915E2;  // 00091587 jmp 0x000915E2
loc_00091589:
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00091589 sar eax, 0x01
    c.eax = c.eax - 0x8u;  // 0009158B sub eax, 0x08
    W32(c.ebx, c.eax);  // 0009158E mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 00091590 add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00091594 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 00091595 mov [esp+0x20], ecx
    goto loc_000915E2;  // 00091599 jmp 0x000915E2
loc_0009159B:
    c.ecx = c.eax;  // 0009159B mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 0009159D sar ecx, 0x01
    c.ecx = c.ecx & 0x3u;  // 0009159F and ecx, 0x03
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 000915A2 sar eax, 0x03
    c.ecx = c.ecx + 1u;  // 000915A5 inc ecx
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 000915A8 jnz 0x000915AD
        c.eax = c.eax + 0xFFFFFFF9u;  // 000915AA add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 000915AD shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 000915AF mov ecx, [esp+0x20]
    W32(c.ebx, c.eax);  // 000915B3 mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 000915B5 add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 000915B9 dec ecx
    ua = c.edx; ub = 0x6u;
    W32(c.esp + 0x20u, c.ecx);  // 000915BD mov [esp+0x20], ecx
    if (ua >= ub) {  // 000915C1 jb 0x000915CB
        c.esi = c.esi >> 6u;  // 000915C3 shr esi, 0x06
        c.edx = c.edx - 0x6u;  // 000915C6 sub edx, 0x06
        goto loc_000915DE;  // 000915C9 jmp 0x000915DE
    }
    c.ecx = 0x6u;  // 000915CB mov ecx, 0x06
    c.ecx = c.ecx - c.edx;  // 000915D0 sub ecx, edx
    c.esi = c.ebp;  // 000915D2 mov esi, ebp
    c.ebp = R32(c.edi);  // 000915D4 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000915D6 shr esi, cl
    c.edi = c.edi + 0x4u;  // 000915D8 add edi, 0x04
    c.edx = c.edx + 0x1Au;  // 000915DB add edx, 0x1A
loc_000915DE:
    c.ecx = R32(c.esp + 0x20u);  // 000915DE mov ecx, [esp+0x20]
loc_000915E2:
    if (c.ecx != 0) goto loc_00091510;  // 000915E4 jnz 0x00091510
    c.eax = R32(c.esp + 0x14u);  // 000915EA mov eax, [esp+0x14]
loc_000915EE:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000915EE mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000915F0 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000915F2 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000915F5 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000915F8 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000915FD sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000915FF shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00091602 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091606 pop edi
    c.esi = Pop(c);  // 00091607 pop esi
    c.ebp = Pop(c);  // 00091608 pop ebp
    W32(c.eax, c.edx);  // 00091609 mov [eax], edx
    c.eax = 0u;  // 0009160B xor eax, eax
    c.ebx = Pop(c);  // 0009160D pop ebx
    return Ret(c);  // 0009160E ret
loc_0009160F:
    c.esi = R32(c.esp + 0x14u);  // 0009160F mov esi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 00091613 mov al, dl
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00091615 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00091617 and al, 0x07
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00091619 mov byte ptr [esi+0x04], al
    c.eax = 0x20u;  // 0009161C mov eax, 0x20
    c.eax = c.eax - c.edx;  // 00091621 sub eax, edx
    c.eax = c.eax >> 3u;  // 00091623 shr eax, 0x03
    c.edx = c.eax + c.edi * 1 - 0x8u;  // 00091626 lea edx, [eax+edi*1-0x08]
    c.edi = Pop(c);  // 0009162A pop edi
    W32(c.esi, c.edx);  // 0009162B mov [esi], edx
    c.esi = Pop(c);  // 0009162D pop esi
    c.eax = 0x5u;  // 0009162E mov eax, 0x05
    c.ebp = Pop(c);  // 00091633 pop ebp
    c.eax = c.eax - c.ecx;  // 00091634 sub eax, ecx
    c.ebx = Pop(c);  // 00091636 pop ebx
    return Ret(c);  // 00091637 ret
}

// NAL_EntropyPrefixMode_00091640 (00091640)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00091640(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00091640 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00091644 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00091648 push ebx
    Push(c, c.ebp);  // 00091649 push ebp
    Push(c, c.esi);  // 0009164A push esi
    Push(c, c.edi);  // 0009164B push edi
    c.edi = R32(c.eax);  // 0009164C mov edi, [eax]
    c.ecx = c.edi;  // 0009164E mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 00091650 and ecx, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00091653 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00091656 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 00091658 mov ebp, [edi+0x04]
    c.ecx = c.edx + c.ecx * 8;  // 0009165B lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 0009165E add edi, 0x04
    c.edx = 0x20u;  // 00091661 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00091666 shr esi, cl
    c.edx = c.edx - c.ecx;  // 00091668 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 0009166A mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009166E add edi, 0x04
    if (c.ecx == 0) goto loc_00091785;  // 00091673 jz 0x00091785
    c.ebx = R32(c.esp + 0x18u);  // 00091679 mov ebx, [esp+0x18]
    // 0009167D lea ecx, [ecx] (filler)
loc_00091680:
    if (c.edx >= 0x6u) {  // 00091683 jb 0x00091689
        c.eax = c.esi;  // 00091685 mov eax, esi
        goto loc_00091691;  // 00091687 jmp 0x00091691
    }
    c.eax = c.ebp;  // 00091689 mov eax, ebp
    c.ecx = c.edx;  // 0009168B mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 0009168D shl eax, cl
    c.eax = c.eax | c.esi;  // 0009168F or eax, esi
loc_00091691:
    c.eax = c.eax & 0x3Fu;  // 00091691 and eax, 0x3F
    c.ecx = c.eax;  // 00091694 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 00091696 and ecx, 0x07
    if (int32_t(c.ecx) >= int32_t(0x2u)) goto loc_00091737;  // 0009169C jnl 0x00091737
    if (c.edx >= 0x5u) {  // 000916A5 jb 0x000916AF
        c.esi = c.esi >> 5u;  // 000916A7 shr esi, 0x05
        c.edx = c.edx - 0x5u;  // 000916AA sub edx, 0x05
        goto loc_000916C2;  // 000916AD jmp 0x000916C2
    }
    c.ecx = 0x5u;  // 000916AF mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 000916B4 sub ecx, edx
    c.esi = c.ebp;  // 000916B6 mov esi, ebp
    c.ebp = R32(c.edi);  // 000916B8 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000916BA shr esi, cl
    c.edi = c.edi + 0x4u;  // 000916BC add edi, 0x04
    c.edx = c.edx + 0x1Bu;  // 000916BF add edx, 0x1B
loc_000916C2:
    c.eax = c.eax & 0x1Fu;  // 000916C2 and eax, 0x1F
    if (c.eax != 0) goto loc_00091705;  // 000916C5 jnz 0x00091705
    c.ecx = R32(c.esp + 0x20u);  // 000916C7 mov ecx, [esp+0x20]
    c.eax = 0x5u;  // 000916CB mov eax, 0x05
    if (c.ecx >= c.eax) goto loc_000916E0;  // 000916D2 jnb 0x000916E0
    ua = c.ecx;
    c.eax = c.ecx;  // 000916D6 mov eax, ecx
    if (ua == 0) goto loc_000916F3;  // 000916D8 jz 0x000916F3
    // 000916DA lea ebx, [ebx] (filler)
loc_000916E0:
    c.ecx = R32(c.esp + 0x1Cu);  // 000916E0 mov ecx, [esp+0x1C]
    W32(c.ebx, 0x0u);  // 000916E4 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + c.ecx;  // 000916EA add ebx, ecx
    c.eax = c.eax - 1u;  // 000916EC dec eax
    if (c.eax != 0) goto loc_000916E0;  // 000916ED jnz 0x000916E0
    c.ecx = R32(c.esp + 0x20u);  // 000916EF mov ecx, [esp+0x20]
loc_000916F3:
    if (c.ecx < 0x5u) goto loc_000917A6;  // 000916F6 jb 0x000917A6
    c.ecx = c.ecx - 0x5u;  // 000916FC sub ecx, 0x05
    W32(c.esp + 0x20u, c.ecx);  // 000916FF mov [esp+0x20], ecx
    goto loc_00091779;  // 00091703 jmp 0x00091779
loc_00091705:
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00091707 jz 0x0009171F
        c.ecx = R32(c.esp + 0x1Cu);  // 00091709 mov ecx, [esp+0x1C]
        c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 0009170D sar eax, 0x03
        W32(c.ebx, c.eax);  // 00091710 mov [ebx], eax
        c.eax = R32(c.esp + 0x20u);  // 00091712 mov eax, [esp+0x20]
        c.ebx = c.ebx + c.ecx;  // 00091716 add ebx, ecx
        c.eax = c.eax - 1u;  // 00091718 dec eax
        W32(c.esp + 0x20u, c.eax);  // 00091719 mov [esp+0x20], eax
        goto loc_00091775;  // 0009171D jmp 0x00091775
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0009171F mov ecx, [esp+0x1C]
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 00091723 sar eax, 0x03
    c.eax = 0u - c.eax;  // 00091726 neg eax
    W32(c.ebx, c.eax);  // 00091728 mov [ebx], eax
    c.eax = R32(c.esp + 0x20u);  // 0009172A mov eax, [esp+0x20]
    c.ebx = c.ebx + c.ecx;  // 0009172E add ebx, ecx
    c.eax = c.eax - 1u;  // 00091730 dec eax
    W32(c.esp + 0x20u, c.eax);  // 00091731 mov [esp+0x20], eax
    goto loc_00091775;  // 00091735 jmp 0x00091775
loc_00091737:
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 00091737 sar eax, 0x03
    c.ecx = c.ecx + 0xFFFFFFFEu;  // 0009173A add ecx, 0xFFFFFFFE
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 0009173F jnz 0x00091744
        c.eax = c.eax + 0xFFFFFFF9u;  // 00091741 add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 00091744 shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 00091746 mov ecx, [esp+0x20]
    W32(c.ebx, c.eax);  // 0009174A mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 0009174C add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00091750 dec ecx
    ua = c.edx; ub = 0x6u;
    W32(c.esp + 0x20u, c.ecx);  // 00091754 mov [esp+0x20], ecx
    if (ua >= ub) {  // 00091758 jb 0x00091762
        c.esi = c.esi >> 6u;  // 0009175A shr esi, 0x06
        c.edx = c.edx - 0x6u;  // 0009175D sub edx, 0x06
        goto loc_00091775;  // 00091760 jmp 0x00091775
    }
    c.ecx = 0x6u;  // 00091762 mov ecx, 0x06
    c.ecx = c.ecx - c.edx;  // 00091767 sub ecx, edx
    c.esi = c.ebp;  // 00091769 mov esi, ebp
    c.ebp = R32(c.edi);  // 0009176B mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 0009176D shr esi, cl
    c.edi = c.edi + 0x4u;  // 0009176F add edi, 0x04
    c.edx = c.edx + 0x1Au;  // 00091772 add edx, 0x1A
loc_00091775:
    c.ecx = R32(c.esp + 0x20u);  // 00091775 mov ecx, [esp+0x20]
loc_00091779:
    if (c.ecx != 0) goto loc_00091680;  // 0009177B jnz 0x00091680
    c.eax = R32(c.esp + 0x14u);  // 00091781 mov eax, [esp+0x14]
loc_00091785:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00091785 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091787 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091789 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0009178C mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0009178F mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00091794 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00091796 shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00091799 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 0009179D pop edi
    c.esi = Pop(c);  // 0009179E pop esi
    c.ebp = Pop(c);  // 0009179F pop ebp
    W32(c.eax, c.edx);  // 000917A0 mov [eax], edx
    c.eax = 0u;  // 000917A2 xor eax, eax
    c.ebx = Pop(c);  // 000917A4 pop ebx
    return Ret(c);  // 000917A5 ret
loc_000917A6:
    c.esi = R32(c.esp + 0x14u);  // 000917A6 mov esi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 000917AA mov al, dl
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 000917AC neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 000917AE and al, 0x07
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 000917B0 mov byte ptr [esi+0x04], al
    c.eax = 0x20u;  // 000917B3 mov eax, 0x20
    c.eax = c.eax - c.edx;  // 000917B8 sub eax, edx
    c.eax = c.eax >> 3u;  // 000917BA shr eax, 0x03
    c.edx = c.eax + c.edi * 1 - 0x8u;  // 000917BD lea edx, [eax+edi*1-0x08]
    c.edi = Pop(c);  // 000917C1 pop edi
    W32(c.esi, c.edx);  // 000917C2 mov [esi], edx
    c.esi = Pop(c);  // 000917C4 pop esi
    c.eax = 0x5u;  // 000917C5 mov eax, 0x05
    c.ebp = Pop(c);  // 000917CA pop ebp
    c.eax = c.eax - c.ecx;  // 000917CB sub eax, ecx
    c.ebx = Pop(c);  // 000917CD pop ebx
    return Ret(c);  // 000917CE ret
}

// NAL_EntropyPrefixMode_000917D0 (000917D0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_000917D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000917D0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000917D4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000917D8 push ebx
    Push(c, c.ebp);  // 000917D9 push ebp
    Push(c, c.esi);  // 000917DA push esi
    Push(c, c.edi);  // 000917DB push edi
    c.edi = R32(c.eax);  // 000917DC mov edi, [eax]
    c.ecx = c.edi;  // 000917DE mov ecx, edi
    c.ecx = c.ecx & 0x3u;  // 000917E0 and ecx, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000917E3 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 000917E6 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 000917E8 mov ebp, [edi+0x04]
    c.ecx = c.edx + c.ecx * 8;  // 000917EB lea ecx, [edx+ecx*8]
    c.edi = c.edi + 0x4u;  // 000917EE add edi, 0x04
    c.edx = 0x20u;  // 000917F1 mov edx, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 000917F6 shr esi, cl
    c.edx = c.edx - c.ecx;  // 000917F8 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 000917FA mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 000917FE add edi, 0x04
    if (c.ecx == 0) goto loc_000918EE;  // 00091803 jz 0x000918EE
    c.ebx = R32(c.esp + 0x18u);  // 00091809 mov ebx, [esp+0x18]
    // 0009180D lea ecx, [ecx] (filler)
loc_00091810:
    if (c.edx >= 0x7u) {  // 00091813 jb 0x00091819
        c.eax = c.esi;  // 00091815 mov eax, esi
        goto loc_00091825;  // 00091817 jmp 0x00091825
    }
    c.ecx = c.edx;  // 00091819 mov ecx, edx
    c.eax = c.ebp;  // 0009181B mov eax, ebp
    c.eax = c.eax << (c.ecx & 31);  // 0009181D shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 0009181F mov ecx, [esp+0x20]
    c.eax = c.eax | c.esi;  // 00091823 or eax, esi
loc_00091825:
    c.eax = c.eax & 0x7Fu;  // 00091825 and eax, 0x7F
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0009189B;  // 0009182A jnz 0x0009189B
    if (c.edx >= 0x5u) {  // 0009182F jb 0x00091839
        c.esi = c.esi >> 5u;  // 00091831 shr esi, 0x05
        c.edx = c.edx - 0x5u;  // 00091834 sub edx, 0x05
        goto loc_00091850;  // 00091837 jmp 0x00091850
    }
    c.ecx = 0x5u;  // 00091839 mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 0009183E sub ecx, edx
    c.esi = c.ebp;  // 00091840 mov esi, ebp
    c.ebp = R32(c.edi);  // 00091842 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091844 shr esi, cl
    c.ecx = R32(c.esp + 0x20u);  // 00091846 mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009184A add edi, 0x04
    c.edx = c.edx + 0x1Bu;  // 0009184D add edx, 0x1B
loc_00091850:
    c.eax = c.eax & 0x1Fu;  // 00091850 and eax, 0x1F
    if (c.eax != 0) goto loc_00091889;  // 00091853 jnz 0x00091889
    c.eax = 0x5u;  // 00091855 mov eax, 0x05
    if (c.ecx >= c.eax) goto loc_00091864;  // 0009185C jnb 0x00091864
    ua = c.ecx;
    c.eax = c.ecx;  // 00091860 mov eax, ecx
    if (ua == 0) goto loc_00091877;  // 00091862 jz 0x00091877
loc_00091864:
    c.ecx = R32(c.esp + 0x1Cu);  // 00091864 mov ecx, [esp+0x1C]
    W32(c.ebx, 0x0u);  // 00091868 mov dword ptr [ebx], 0x00
    c.ebx = c.ebx + c.ecx;  // 0009186E add ebx, ecx
    c.eax = c.eax - 1u;  // 00091870 dec eax
    if (c.eax != 0) goto loc_00091864;  // 00091871 jnz 0x00091864
    c.ecx = R32(c.esp + 0x20u);  // 00091873 mov ecx, [esp+0x20]
loc_00091877:
    if (c.ecx < 0x5u) goto loc_0009190F;  // 0009187A jb 0x0009190F
    c.ecx = c.ecx - 0x5u;  // 00091880 sub ecx, 0x05
    W32(c.esp + 0x20u, c.ecx);  // 00091883 mov [esp+0x20], ecx
    goto loc_000918E2;  // 00091887 jmp 0x000918E2
loc_00091889:
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00091889 sar eax, 0x01
    c.eax = c.eax - 0x8u;  // 0009188B sub eax, 0x08
    W32(c.ebx, c.eax);  // 0009188E mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 00091890 add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 00091894 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 00091895 mov [esp+0x20], ecx
    goto loc_000918E2;  // 00091899 jmp 0x000918E2
loc_0009189B:
    c.ecx = c.eax;  // 0009189B mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 0009189D sar ecx, 0x01
    c.ecx = c.ecx & 0x7u;  // 0009189F and ecx, 0x07
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 000918A2 sar eax, 0x04
    c.ecx = c.ecx + 1u;  // 000918A5 inc ecx
    if (((c.eax & 0xFF) & 0x4u) == 0) {  // 000918A8 jnz 0x000918AD
        c.eax = c.eax + 0xFFFFFFF9u;  // 000918AA add eax, 0xFFFFFFF9
    }
    c.eax = c.eax << (c.ecx & 31);  // 000918AD shl eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 000918AF mov ecx, [esp+0x20]
    W32(c.ebx, c.eax);  // 000918B3 mov [ebx], eax
    c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 000918B5 add ebx, [esp+0x1C]
    c.ecx = c.ecx - 1u;  // 000918B9 dec ecx
    ua = c.edx; ub = 0x7u;
    W32(c.esp + 0x20u, c.ecx);  // 000918BD mov [esp+0x20], ecx
    if (ua >= ub) {  // 000918C1 jb 0x000918CB
        c.esi = c.esi >> 7u;  // 000918C3 shr esi, 0x07
        c.edx = c.edx - 0x7u;  // 000918C6 sub edx, 0x07
        goto loc_000918DE;  // 000918C9 jmp 0x000918DE
    }
    c.ecx = 0x7u;  // 000918CB mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 000918D0 sub ecx, edx
    c.esi = c.ebp;  // 000918D2 mov esi, ebp
    c.ebp = R32(c.edi);  // 000918D4 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000918D6 shr esi, cl
    c.edi = c.edi + 0x4u;  // 000918D8 add edi, 0x04
    c.edx = c.edx + 0x19u;  // 000918DB add edx, 0x19
loc_000918DE:
    c.ecx = R32(c.esp + 0x20u);  // 000918DE mov ecx, [esp+0x20]
loc_000918E2:
    if (c.ecx != 0) goto loc_00091810;  // 000918E4 jnz 0x00091810
    c.eax = R32(c.esp + 0x14u);  // 000918EA mov eax, [esp+0x14]
loc_000918EE:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000918EE mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000918F0 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000918F2 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000918F5 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000918F8 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000918FD sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000918FF shr ecx, 0x03
    c.edx = c.ecx + c.edi * 1 - 0x8u;  // 00091902 lea edx, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091906 pop edi
    c.esi = Pop(c);  // 00091907 pop esi
    c.ebp = Pop(c);  // 00091908 pop ebp
    W32(c.eax, c.edx);  // 00091909 mov [eax], edx
    c.eax = 0u;  // 0009190B xor eax, eax
    c.ebx = Pop(c);  // 0009190D pop ebx
    return Ret(c);  // 0009190E ret
loc_0009190F:
    c.esi = R32(c.esp + 0x14u);  // 0009190F mov esi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 00091913 mov al, dl
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00091915 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00091917 and al, 0x07
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00091919 mov byte ptr [esi+0x04], al
    c.eax = 0x20u;  // 0009191C mov eax, 0x20
    c.eax = c.eax - c.edx;  // 00091921 sub eax, edx
    c.eax = c.eax >> 3u;  // 00091923 shr eax, 0x03
    c.edx = c.eax + c.edi * 1 - 0x8u;  // 00091926 lea edx, [eax+edi*1-0x08]
    c.edi = Pop(c);  // 0009192A pop edi
    W32(c.esi, c.edx);  // 0009192B mov [esi], edx
    c.esi = Pop(c);  // 0009192D pop esi
    c.eax = 0x5u;  // 0009192E mov eax, 0x05
    c.ebp = Pop(c);  // 00091933 pop ebp
    c.eax = c.eax - c.ecx;  // 00091934 sub eax, ecx
    c.ebx = Pop(c);  // 00091936 pop ebx
    return Ret(c);  // 00091937 ret
}

// NAL_EntropyPrefixMode_00091940 (00091940)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00091940(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00091940 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 00091944 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 00091948 push ebx
    Push(c, c.ebp);  // 00091949 push ebp
    Push(c, c.esi);  // 0009194A push esi
    Push(c, c.edi);  // 0009194B push edi
    c.edi = R32(c.edx);  // 0009194C mov edi, [edx]
    c.eax = c.edi;  // 0009194E mov eax, edi
    c.eax = c.eax & 0x3u;  // 00091950 and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00091953 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00091956 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 00091958 mov ebp, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 0009195B lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 0009195E add edi, 0x04
    c.eax = 0x20u;  // 00091961 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00091966 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00091968 sub eax, ecx
    c.ecx = R32(c.esp + 0x20u);  // 0009196A mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 0009196E add edi, 0x04
    if (c.ecx == 0) goto loc_00091AAA;  // 00091973 jz 0x00091AAA
    // 00091979 lea esp, [esp] (filler)
loc_00091980:
    if (c.eax >= 0x9u) {  // 00091983 jb 0x00091989
        c.edx = c.esi;  // 00091985 mov edx, esi
        goto loc_00091991;  // 00091987 jmp 0x00091991
    }
    c.edx = c.ebp;  // 00091989 mov edx, ebp
    c.ecx = c.eax;  // 0009198B mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 0009198D shl edx, cl
    c.edx = c.edx | c.esi;  // 0009198F or edx, esi
loc_00091991:
    c.edx = c.edx & 0x1FFu;  // 00091991 and edx, 0x1FF
    c.ebx = c.edx;  // 00091997 mov ebx, edx
    c.ebx = c.ebx & 0x7u;  // 00091999 and ebx, 0x07
    if (int32_t(c.ebx) >= int32_t(0x2u)) goto loc_00091A1B;  // 0009199F jnl 0x00091A1B
    if (c.eax >= 0x5u) {  // 000919A4 jb 0x000919AE
        c.esi = c.esi >> 5u;  // 000919A6 shr esi, 0x05
        c.eax = c.eax - 0x5u;  // 000919A9 sub eax, 0x05
        goto loc_000919C1;  // 000919AC jmp 0x000919C1
    }
    c.ecx = 0x5u;  // 000919AE mov ecx, 0x05
    c.ecx = c.ecx - c.eax;  // 000919B3 sub ecx, eax
    c.esi = c.ebp;  // 000919B5 mov esi, ebp
    c.ebp = R32(c.edi);  // 000919B7 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 000919B9 shr esi, cl
    c.edi = c.edi + 0x4u;  // 000919BB add edi, 0x04
    c.eax = c.eax + 0x1Bu;  // 000919BE add eax, 0x1B
loc_000919C1:
    c.edx = c.edx & 0x1Fu;  // 000919C1 and edx, 0x1F
    if (c.edx != 0) goto loc_00091A0A;  // 000919C4 jnz 0x00091A0A
    c.edx = R32(c.esp + 0x20u);  // 000919C6 mov edx, [esp+0x20]
    c.ebx = 0x5u;  // 000919CA mov ebx, 0x05
    if (c.edx >= c.ebx) goto loc_000919E0;  // 000919D1 jnb 0x000919E0
    ua = c.edx;
    c.ebx = c.edx;  // 000919D5 mov ebx, edx
    if (ua == 0) goto loc_000919F5;  // 000919D7 jz 0x000919F5
    // 000919D9 lea esp, [esp] (filler)
loc_000919E0:
    c.ecx = R32(c.esp + 0x18u);  // 000919E0 mov ecx, [esp+0x18]
    W32(c.ecx, 0x0u);  // 000919E4 mov dword ptr [ecx], 0x00
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 000919EA add ecx, [esp+0x1C]
    c.ebx = c.ebx - 1u;  // 000919EE dec ebx
    ua = c.ebx;
    W32(c.esp + 0x18u, c.ecx);  // 000919EF mov [esp+0x18], ecx
    if (ua != 0) goto loc_000919E0;  // 000919F3 jnz 0x000919E0
loc_000919F5:
    if (c.edx < 0x5u) goto loc_00091ACB;  // 000919F8 jb 0x00091ACB
    c.edx = c.edx - 0x5u;  // 000919FE sub edx, 0x05
    W32(c.esp + 0x20u, c.edx);  // 00091A01 mov [esp+0x20], edx
    goto loc_00091A9E;  // 00091A05 jmp 0x00091A9E
loc_00091A0A:
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00091A0D jz 0x00091A14
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091A0F sar edx, 0x03
        goto loc_00091A85;  // 00091A12 jmp 0x00091A85
    }
    c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091A14 sar edx, 0x03
    c.edx = 0u - c.edx;  // 00091A17 neg edx
    goto loc_00091A85;  // 00091A19 jmp 0x00091A85
loc_00091A1B:
    if (c.ebx != 0x7u) {  // 00091A1E jz 0x00091A4B
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091A20 sar edx, 0x03
        c.edx = c.edx & 0x7u;  // 00091A23 and edx, 0x07
        c.ebx = c.ebx - 0x2u;  // 00091A26 sub ebx, 0x02
        if (c.eax >= 0x6u) {  // 00091A2C jb 0x00091A36
            c.esi = c.esi >> 6u;  // 00091A2E shr esi, 0x06
            c.eax = c.eax - 0x6u;  // 00091A31 sub eax, 0x06
            goto loc_00091A79;  // 00091A34 jmp 0x00091A79
        }
        c.ecx = 0x6u;  // 00091A36 mov ecx, 0x06
        c.ecx = c.ecx - c.eax;  // 00091A3B sub ecx, eax
        c.esi = c.ebp;  // 00091A3D mov esi, ebp
        c.ebp = R32(c.edi);  // 00091A3F mov ebp, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00091A41 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00091A43 add edi, 0x04
        c.eax = c.eax + 0x1Au;  // 00091A46 add eax, 0x1A
        goto loc_00091A79;  // 00091A49 jmp 0x00091A79
    }
    c.ebx = c.edx;  // 00091A4B mov ebx, edx
    c.ebx = uint32_t(int32_t(c.ebx) >> 3u);  // 00091A4D sar ebx, 0x03
    c.ebx = c.ebx & 0x7u;  // 00091A50 and ebx, 0x07
    c.ebx = c.ebx + 0x5u;  // 00091A53 add ebx, 0x05
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 00091A56 sar edx, 0x06
    if (c.eax >= 0x9u) {  // 00091A5C jb 0x00091A66
        c.esi = c.esi >> 9u;  // 00091A5E shr esi, 0x09
        c.eax = c.eax - 0x9u;  // 00091A61 sub eax, 0x09
        goto loc_00091A79;  // 00091A64 jmp 0x00091A79
    }
    c.ecx = 0x9u;  // 00091A66 mov ecx, 0x09
    c.ecx = c.ecx - c.eax;  // 00091A6B sub ecx, eax
    c.esi = c.ebp;  // 00091A6D mov esi, ebp
    c.ebp = R32(c.edi);  // 00091A6F mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091A71 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091A73 add edi, 0x04
    c.eax = c.eax + 0x17u;  // 00091A76 add eax, 0x17
loc_00091A79:
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 00091A7C jnz 0x00091A81
        c.edx = c.edx + 0xFFFFFFF9u;  // 00091A7E add edx, 0xFFFFFFF9
    }
    c.ecx = c.ebx;  // 00091A81 mov ecx, ebx
    c.edx = c.edx << (c.ecx & 31);  // 00091A83 shl edx, cl
loc_00091A85:
    c.ecx = R32(c.esp + 0x18u);  // 00091A85 mov ecx, [esp+0x18]
    W32(c.ecx, c.edx);  // 00091A89 mov [ecx], edx
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 00091A8B add ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 00091A8F mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00091A93 mov ecx, [esp+0x20]
    c.ecx = c.ecx - 1u;  // 00091A97 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 00091A98 mov [esp+0x20], ecx
    c.edx = c.ecx;  // 00091A9C mov edx, ecx
loc_00091A9E:
    if (c.edx != 0) goto loc_00091980;  // 00091AA0 jnz 0x00091980
    c.edx = R32(c.esp + 0x14u);  // 00091AA6 mov edx, [esp+0x14]
loc_00091AAA:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00091AAA mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091AAC neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091AAE and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091AB1 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 00091AB4 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00091AB9 sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00091ABB shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00091ABE lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091AC2 pop edi
    c.esi = Pop(c);  // 00091AC3 pop esi
    c.ebp = Pop(c);  // 00091AC4 pop ebp
    W32(c.edx, c.eax);  // 00091AC5 mov [edx], eax
    c.eax = 0u;  // 00091AC7 xor eax, eax
    c.ebx = Pop(c);  // 00091AC9 pop ebx
    return Ret(c);  // 00091ACA ret
loc_00091ACB:
    c.esi = R32(c.esp + 0x14u);  // 00091ACB mov esi, [esp+0x14]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00091ACF mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091AD1 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091AD3 and cl, 0x07
    W8(c.esi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091AD6 mov byte ptr [esi+0x04], cl
    c.ecx = 0x20u;  // 00091AD9 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00091ADE sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00091AE0 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00091AE3 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091AE7 pop edi
    W32(c.esi, c.eax);  // 00091AE8 mov [esi], eax
    c.esi = Pop(c);  // 00091AEA pop esi
    c.eax = 0x5u;  // 00091AEB mov eax, 0x05
    c.ebp = Pop(c);  // 00091AF0 pop ebp
    c.eax = c.eax - c.edx;  // 00091AF1 sub eax, edx
    c.ebx = Pop(c);  // 00091AF3 pop ebx
    return Ret(c);  // 00091AF4 ret
}

// NAL_EntropyPrefixMode_00091B00 (00091B00)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00091B00(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00091B00 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 00091B04 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 00091B08 push ebx
    Push(c, c.ebp);  // 00091B09 push ebp
    Push(c, c.esi);  // 00091B0A push esi
    Push(c, c.edi);  // 00091B0B push edi
    c.edi = R32(c.edx);  // 00091B0C mov edi, [edx]
    c.eax = c.edi;  // 00091B0E mov eax, edi
    c.eax = c.eax & 0x3u;  // 00091B10 and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00091B13 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00091B16 mov esi, [edi]
    c.ebp = R32(c.edi + 0x4u);  // 00091B18 mov ebp, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 00091B1B lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 00091B1E add edi, 0x04
    c.eax = 0x20u;  // 00091B21 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00091B26 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00091B28 sub eax, ecx
    c.ecx = R32(c.esp + 0x20u);  // 00091B2A mov ecx, [esp+0x20]
    c.edi = c.edi + 0x4u;  // 00091B2E add edi, 0x04
    if (c.ecx == 0) goto loc_00091C6A;  // 00091B33 jz 0x00091C6A
    // 00091B39 lea esp, [esp] (filler)
loc_00091B40:
    if (c.eax >= 0xAu) {  // 00091B43 jb 0x00091B49
        c.edx = c.esi;  // 00091B45 mov edx, esi
        goto loc_00091B51;  // 00091B47 jmp 0x00091B51
    }
    c.edx = c.ebp;  // 00091B49 mov edx, ebp
    c.ecx = c.eax;  // 00091B4B mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 00091B4D shl edx, cl
    c.edx = c.edx | c.esi;  // 00091B4F or edx, esi
loc_00091B51:
    c.edx = c.edx & 0x3FFu;  // 00091B51 and edx, 0x3FF
    c.ebx = c.edx;  // 00091B57 mov ebx, edx
    c.ebx = c.ebx & 0x7u;  // 00091B59 and ebx, 0x07
    if (int32_t(c.ebx) >= int32_t(0x2u)) goto loc_00091BDB;  // 00091B5F jnl 0x00091BDB
    if (c.eax >= 0x5u) {  // 00091B64 jb 0x00091B6E
        c.esi = c.esi >> 5u;  // 00091B66 shr esi, 0x05
        c.eax = c.eax - 0x5u;  // 00091B69 sub eax, 0x05
        goto loc_00091B81;  // 00091B6C jmp 0x00091B81
    }
    c.ecx = 0x5u;  // 00091B6E mov ecx, 0x05
    c.ecx = c.ecx - c.eax;  // 00091B73 sub ecx, eax
    c.esi = c.ebp;  // 00091B75 mov esi, ebp
    c.ebp = R32(c.edi);  // 00091B77 mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091B79 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091B7B add edi, 0x04
    c.eax = c.eax + 0x1Bu;  // 00091B7E add eax, 0x1B
loc_00091B81:
    c.edx = c.edx & 0x1Fu;  // 00091B81 and edx, 0x1F
    if (c.edx != 0) goto loc_00091BCA;  // 00091B84 jnz 0x00091BCA
    c.edx = R32(c.esp + 0x20u);  // 00091B86 mov edx, [esp+0x20]
    c.ebx = 0x5u;  // 00091B8A mov ebx, 0x05
    if (c.edx >= c.ebx) goto loc_00091BA0;  // 00091B91 jnb 0x00091BA0
    ua = c.edx;
    c.ebx = c.edx;  // 00091B95 mov ebx, edx
    if (ua == 0) goto loc_00091BB5;  // 00091B97 jz 0x00091BB5
    // 00091B99 lea esp, [esp] (filler)
loc_00091BA0:
    c.ecx = R32(c.esp + 0x18u);  // 00091BA0 mov ecx, [esp+0x18]
    W32(c.ecx, 0x0u);  // 00091BA4 mov dword ptr [ecx], 0x00
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 00091BAA add ecx, [esp+0x1C]
    c.ebx = c.ebx - 1u;  // 00091BAE dec ebx
    ua = c.ebx;
    W32(c.esp + 0x18u, c.ecx);  // 00091BAF mov [esp+0x18], ecx
    if (ua != 0) goto loc_00091BA0;  // 00091BB3 jnz 0x00091BA0
loc_00091BB5:
    if (c.edx < 0x5u) goto loc_00091C8B;  // 00091BB8 jb 0x00091C8B
    c.edx = c.edx - 0x5u;  // 00091BBE sub edx, 0x05
    W32(c.esp + 0x20u, c.edx);  // 00091BC1 mov [esp+0x20], edx
    goto loc_00091C5E;  // 00091BC5 jmp 0x00091C5E
loc_00091BCA:
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00091BCD jz 0x00091BD4
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091BCF sar edx, 0x03
        goto loc_00091C45;  // 00091BD2 jmp 0x00091C45
    }
    c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091BD4 sar edx, 0x03
    c.edx = 0u - c.edx;  // 00091BD7 neg edx
    goto loc_00091C45;  // 00091BD9 jmp 0x00091C45
loc_00091BDB:
    if (c.ebx != 0x7u) {  // 00091BDE jz 0x00091C0B
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 00091BE0 sar edx, 0x03
        c.edx = c.edx & 0x7u;  // 00091BE3 and edx, 0x07
        c.ebx = c.ebx - 0x2u;  // 00091BE6 sub ebx, 0x02
        if (c.eax >= 0x6u) {  // 00091BEC jb 0x00091BF6
            c.esi = c.esi >> 6u;  // 00091BEE shr esi, 0x06
            c.eax = c.eax - 0x6u;  // 00091BF1 sub eax, 0x06
            goto loc_00091C39;  // 00091BF4 jmp 0x00091C39
        }
        c.ecx = 0x6u;  // 00091BF6 mov ecx, 0x06
        c.ecx = c.ecx - c.eax;  // 00091BFB sub ecx, eax
        c.esi = c.ebp;  // 00091BFD mov esi, ebp
        c.ebp = R32(c.edi);  // 00091BFF mov ebp, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00091C01 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00091C03 add edi, 0x04
        c.eax = c.eax + 0x1Au;  // 00091C06 add eax, 0x1A
        goto loc_00091C39;  // 00091C09 jmp 0x00091C39
    }
    c.ebx = c.edx;  // 00091C0B mov ebx, edx
    c.ebx = uint32_t(int32_t(c.ebx) >> 3u);  // 00091C0D sar ebx, 0x03
    c.ebx = c.ebx & 0xFu;  // 00091C10 and ebx, 0x0F
    c.ebx = c.ebx + 0x5u;  // 00091C13 add ebx, 0x05
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 00091C16 sar edx, 0x07
    if (c.eax >= 0xAu) {  // 00091C1C jb 0x00091C26
        c.esi = c.esi >> 10u;  // 00091C1E shr esi, 0x0A
        c.eax = c.eax - 0xAu;  // 00091C21 sub eax, 0x0A
        goto loc_00091C39;  // 00091C24 jmp 0x00091C39
    }
    c.ecx = 0xAu;  // 00091C26 mov ecx, 0x0A
    c.ecx = c.ecx - c.eax;  // 00091C2B sub ecx, eax
    c.esi = c.ebp;  // 00091C2D mov esi, ebp
    c.ebp = R32(c.edi);  // 00091C2F mov ebp, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091C31 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091C33 add edi, 0x04
    c.eax = c.eax + 0x16u;  // 00091C36 add eax, 0x16
loc_00091C39:
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 00091C3C jnz 0x00091C41
        c.edx = c.edx + 0xFFFFFFF9u;  // 00091C3E add edx, 0xFFFFFFF9
    }
    c.ecx = c.ebx;  // 00091C41 mov ecx, ebx
    c.edx = c.edx << (c.ecx & 31);  // 00091C43 shl edx, cl
loc_00091C45:
    c.ecx = R32(c.esp + 0x18u);  // 00091C45 mov ecx, [esp+0x18]
    W32(c.ecx, c.edx);  // 00091C49 mov [ecx], edx
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 00091C4B add ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 00091C4F mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00091C53 mov ecx, [esp+0x20]
    c.ecx = c.ecx - 1u;  // 00091C57 dec ecx
    W32(c.esp + 0x20u, c.ecx);  // 00091C58 mov [esp+0x20], ecx
    c.edx = c.ecx;  // 00091C5C mov edx, ecx
loc_00091C5E:
    if (c.edx != 0) goto loc_00091B40;  // 00091C60 jnz 0x00091B40
    c.edx = R32(c.esp + 0x14u);  // 00091C66 mov edx, [esp+0x14]
loc_00091C6A:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00091C6A mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091C6C neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091C6E and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091C71 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 00091C74 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00091C79 sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00091C7B shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00091C7E lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091C82 pop edi
    c.esi = Pop(c);  // 00091C83 pop esi
    c.ebp = Pop(c);  // 00091C84 pop ebp
    W32(c.edx, c.eax);  // 00091C85 mov [edx], eax
    c.eax = 0u;  // 00091C87 xor eax, eax
    c.ebx = Pop(c);  // 00091C89 pop ebx
    return Ret(c);  // 00091C8A ret
loc_00091C8B:
    c.esi = R32(c.esp + 0x14u);  // 00091C8B mov esi, [esp+0x14]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00091C8F mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091C91 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091C93 and cl, 0x07
    W8(c.esi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091C96 mov byte ptr [esi+0x04], cl
    c.ecx = 0x20u;  // 00091C99 mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00091C9E sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00091CA0 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00091CA3 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091CA7 pop edi
    W32(c.esi, c.eax);  // 00091CA8 mov [esi], eax
    c.esi = Pop(c);  // 00091CAA pop esi
    c.eax = 0x5u;  // 00091CAB mov eax, 0x05
    c.ebp = Pop(c);  // 00091CB0 pop ebp
    c.eax = c.eax - c.edx;  // 00091CB1 sub eax, edx
    c.ebx = Pop(c);  // 00091CB3 pop ebx
    return Ret(c);  // 00091CB4 ret
}

// NAL_EntropyPrefixMode_00091CC0 (00091CC0)
// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
void NAL_EntropyPrefixMode_00091CC0(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00091CC0 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 00091CC4 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 00091CC8 push ebx
    Push(c, c.esi);  // 00091CC9 push esi
    Push(c, c.edi);  // 00091CCA push edi
    c.edi = R32(c.edx);  // 00091CCB mov edi, [edx]
    c.eax = c.edi;  // 00091CCD mov eax, edi
    c.eax = c.eax & 0x3u;  // 00091CCF and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00091CD2 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00091CD5 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 00091CD7 mov ebx, [edi+0x04]
    c.ecx = c.ecx + c.eax * 8;  // 00091CDA lea ecx, [ecx+eax*8]
    c.edi = c.edi + 0x4u;  // 00091CDD add edi, 0x04
    c.eax = 0x20u;  // 00091CE0 mov eax, 0x20
    c.esi = c.esi >> (c.ecx & 31);  // 00091CE5 shr esi, cl
    c.eax = c.eax - c.ecx;  // 00091CE7 sub eax, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00091CE9 mov ecx, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 00091CED add edi, 0x04
    if (c.ecx == 0) goto loc_00091E01;  // 00091CF2 jz 0x00091E01
    Push(c, c.ebp);  // 00091CF8 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00091CF9 mov ebp, [esp+0x18]
    // 00091CFD lea ecx, [ecx] (filler)
loc_00091D00:
    if (c.eax >= 0x8u) {  // 00091D03 jb 0x00091D09
        c.edx = c.esi;  // 00091D05 mov edx, esi
        goto loc_00091D11;  // 00091D07 jmp 0x00091D11
    }
    c.edx = c.ebx;  // 00091D09 mov edx, ebx
    c.ecx = c.eax;  // 00091D0B mov ecx, eax
    c.edx = c.edx << (c.ecx & 31);  // 00091D0D shl edx, cl
    c.edx = c.edx | c.esi;  // 00091D0F or edx, esi
loc_00091D11:
    c.edx = c.edx & 0xFFu;  // 00091D11 and edx, 0xFF
    c.ecx = c.edx;  // 00091D17 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 00091D19 and ecx, 0x1F
    fa = c.ecx; fb = 0x2u;  // 00091D1C cmp ecx, 0x02
    if (c.ecx == 0x2u) {  // 00091D1F jnz 0x00091D5F
        c.ecx = R32(c.esp + 0x1Cu);  // 00091D21 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x20u);  // 00091D25 mov edx, [esp+0x20]
        W32(c.ebp, 0x0u);  // 00091D29 mov dword ptr [ebp], 0x00
        c.ebp = c.ebp + c.ecx;  // 00091D30 add ebp, ecx
        c.edx = c.edx - 1u;  // 00091D32 dec edx
        ua = c.eax; ub = 0x5u;
        W32(c.esp + 0x20u, c.edx);  // 00091D36 mov [esp+0x20], edx
        if (ua >= ub) {  // 00091D3A jb 0x00091D47
            c.esi = c.esi >> 5u;  // 00091D3C shr esi, 0x05
            c.eax = c.eax - 0x5u;  // 00091D3F sub eax, 0x05
            goto loc_00091DF0;  // 00091D42 jmp 0x00091DF0
        }
        c.ecx = 0x5u;  // 00091D47 mov ecx, 0x05
        c.ecx = c.ecx - c.eax;  // 00091D4C sub ecx, eax
        c.esi = c.ebx;  // 00091D4E mov esi, ebx
        c.ebx = R32(c.edi);  // 00091D50 mov ebx, [edi]
        c.esi = c.esi >> (c.ecx & 31);  // 00091D52 shr esi, cl
        c.edi = c.edi + 0x4u;  // 00091D54 add edi, 0x04
        c.eax = c.eax + 0x1Bu;  // 00091D57 add eax, 0x1B
        goto loc_00091DF0;  // 00091D5A jmp 0x00091DF0
    }
    if (int32_t(fa) >= int32_t(fb)) goto loc_00091DAE;  // 00091D5F jnl 0x00091DAE
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00091D64 jz 0x00091D71
        c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00091D66 sar edx, 0x05
        c.edx = c.edx & 0x3u;  // 00091D69 and edx, 0x03
        c.edx = c.edx + 1u;  // 00091D6C inc edx
        c.ecx = c.edx;  // 00091D6D mov ecx, edx
        goto loc_00091D7C;  // 00091D6F jmp 0x00091D7C
    }
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00091D71 sar edx, 0x05
    c.edx = c.edx & 0x3u;  // 00091D74 and edx, 0x03
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00091D77 or ecx, 0xFFFFFFFF
    c.ecx = c.ecx - c.edx;  // 00091D7A sub ecx, edx
loc_00091D7C:
    c.edx = R32(c.esp + 0x20u);  // 00091D7C mov edx, [esp+0x20]
    W32(c.ebp, c.ecx);  // 00091D80 mov [ebp], ecx
    c.ebp = c.ebp + R32(c.esp + 0x1Cu);  // 00091D83 add ebp, [esp+0x1C]
    c.edx = c.edx - 1u;  // 00091D87 dec edx
    ua = c.eax; ub = 0x7u;
    W32(c.esp + 0x20u, c.edx);  // 00091D8B mov [esp+0x20], edx
    if (ua >= ub) {  // 00091D8F jb 0x00091D99
        c.esi = c.esi >> 7u;  // 00091D91 shr esi, 0x07
        c.eax = c.eax - 0x7u;  // 00091D94 sub eax, 0x07
        goto loc_00091DF0;  // 00091D97 jmp 0x00091DF0
    }
    c.ecx = 0x7u;  // 00091D99 mov ecx, 0x07
    c.ecx = c.ecx - c.eax;  // 00091D9E sub ecx, eax
    c.esi = c.ebx;  // 00091DA0 mov esi, ebx
    c.ebx = R32(c.edi);  // 00091DA2 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091DA4 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091DA6 add edi, 0x04
    c.eax = c.eax + 0x19u;  // 00091DA9 add eax, 0x19
    goto loc_00091DF0;  // 00091DAC jmp 0x00091DF0
loc_00091DAE:
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00091DAE sar edx, 0x05
    c.ecx = c.ecx - 0x3u;  // 00091DB1 sub ecx, 0x03
    if (((c.edx & 0xFF) & 0x4u) == 0) {  // 00091DB7 jnz 0x00091DBC
        c.edx = c.edx + 0xFFFFFFF9u;  // 00091DB9 add edx, 0xFFFFFFF9
    }
    c.edx = c.edx << (c.ecx & 31);  // 00091DBC shl edx, cl
    c.ecx = R32(c.esp + 0x1Cu);  // 00091DBE mov ecx, [esp+0x1C]
    W32(c.ebp, c.edx);  // 00091DC2 mov [ebp], edx
    c.edx = R32(c.esp + 0x20u);  // 00091DC5 mov edx, [esp+0x20]
    c.ebp = c.ebp + c.ecx;  // 00091DC9 add ebp, ecx
    c.edx = c.edx - 1u;  // 00091DCB dec edx
    ua = c.eax; ub = 0x8u;
    W32(c.esp + 0x20u, c.edx);  // 00091DCF mov [esp+0x20], edx
    if (ua >= ub) {  // 00091DD3 jb 0x00091DDD
        c.esi = c.esi >> 8u;  // 00091DD5 shr esi, 0x08
        c.eax = c.eax - 0x8u;  // 00091DD8 sub eax, 0x08
        goto loc_00091DF0;  // 00091DDB jmp 0x00091DF0
    }
    c.ecx = 0x8u;  // 00091DDD mov ecx, 0x08
    c.ecx = c.ecx - c.eax;  // 00091DE2 sub ecx, eax
    c.esi = c.ebx;  // 00091DE4 mov esi, ebx
    c.ebx = R32(c.edi);  // 00091DE6 mov ebx, [edi]
    c.esi = c.esi >> (c.ecx & 31);  // 00091DE8 shr esi, cl
    c.edi = c.edi + 0x4u;  // 00091DEA add edi, 0x04
    c.eax = c.eax + 0x18u;  // 00091DED add eax, 0x18
loc_00091DF0:
    c.ecx = R32(c.esp + 0x20u);  // 00091DF0 mov ecx, [esp+0x20]
    if (c.ecx != 0) goto loc_00091D00;  // 00091DF6 jnz 0x00091D00
    c.edx = R32(c.esp + 0x14u);  // 00091DFC mov edx, [esp+0x14]
    c.ebp = Pop(c);  // 00091E00 pop ebp
loc_00091E01:
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00091E01 mov cl, al
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091E03 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091E05 and cl, 0x07
    W8(c.edx + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091E08 mov byte ptr [edx+0x04], cl
    c.ecx = 0x20u;  // 00091E0B mov ecx, 0x20
    c.ecx = c.ecx - c.eax;  // 00091E10 sub ecx, eax
    c.ecx = c.ecx >> 3u;  // 00091E12 shr ecx, 0x03
    c.eax = c.ecx + c.edi * 1 - 0x8u;  // 00091E15 lea eax, [ecx+edi*1-0x08]
    c.edi = Pop(c);  // 00091E19 pop edi
    c.esi = Pop(c);  // 00091E1A pop esi
    W32(c.edx, c.eax);  // 00091E1B mov [edx], eax
    c.eax = 0u;  // 00091E1D xor eax, eax
    c.ebx = Pop(c);  // 00091E1F pop ebx
    return Ret(c);  // 00091E20 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008F440) { decomp::exact::NAL_EntropyZeros(ctx); }
DECOMP_FUNC(0008F460) { decomp::exact::NAL_EntropyMode01(ctx); }
DECOMP_FUNC(0008F560) { decomp::exact::NAL_EntropyPrefixMode(ctx); }
DECOMP_FUNC(0008F770) { decomp::exact::NAL_EntropyPrefixMode_0008F770(ctx); }
DECOMP_FUNC(0008F8F0) { decomp::exact::NAL_EntropyPrefixMode_0008F8F0(ctx); }
DECOMP_FUNC(0008FC10) { decomp::exact::NAL_EntropyPrefixMode_0008FC10(ctx); }
DECOMP_FUNC(0008FD10) { decomp::exact::NAL_EntropyPrefixMode_0008FD10(ctx); }
DECOMP_FUNC(0008FDF0) { decomp::exact::NAL_EntropyPrefixMode_0008FDF0(ctx); }
DECOMP_FUNC(00090200) { decomp::exact::NAL_EntropyPrefixMode_00090200(ctx); }
DECOMP_FUNC(00090420) { decomp::exact::NAL_EntropyPrefixMode_00090420(ctx); }
DECOMP_FUNC(00090560) { decomp::exact::NAL_EntropyPrefixMode_00090560(ctx); }
DECOMP_FUNC(00090690) { decomp::exact::NAL_EntropyPrefixMode_00090690(ctx); }
DECOMP_FUNC(00090800) { decomp::exact::NAL_EntropyPrefixMode_00090800(ctx); }
DECOMP_FUNC(00090940) { decomp::exact::NAL_EntropyPrefixMode_00090940(ctx); }
DECOMP_FUNC(00090B40) { decomp::exact::NAL_EntropyPrefixMode_00090B40(ctx); }
DECOMP_FUNC(00090C70) { decomp::exact::NAL_EntropyPrefixMode_00090C70(ctx); }
DECOMP_FUNC(00090E20) { decomp::exact::NAL_EntropyPrefixMode_00090E20(ctx); }
DECOMP_FUNC(00090FA0) { decomp::exact::NAL_EntropyPrefixMode_00090FA0(ctx); }
DECOMP_FUNC(000911A0) { decomp::exact::NAL_EntropyPrefixMode_000911A0(ctx); }
DECOMP_FUNC(00091310) { decomp::exact::NAL_EntropyPrefixMode_00091310(ctx); }
DECOMP_FUNC(000914D0) { decomp::exact::NAL_EntropyPrefixMode_000914D0(ctx); }
DECOMP_FUNC(00091640) { decomp::exact::NAL_EntropyPrefixMode_00091640(ctx); }
DECOMP_FUNC(000917D0) { decomp::exact::NAL_EntropyPrefixMode_000917D0(ctx); }
DECOMP_FUNC(00091940) { decomp::exact::NAL_EntropyPrefixMode_00091940(ctx); }
DECOMP_FUNC(00091B00) { decomp::exact::NAL_EntropyPrefixMode_00091B00(ctx); }
DECOMP_FUNC(00091CC0) { decomp::exact::NAL_EntropyPrefixMode_00091CC0(ctx); }
