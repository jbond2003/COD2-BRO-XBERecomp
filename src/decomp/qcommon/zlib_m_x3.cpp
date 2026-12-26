// qcommon/zlib: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00057E40 (00057E40): not in the symbol list
void Func_00057E40(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00057E40 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00057E44 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00057E48 mov edx, [esp+0x08]
    Push(c, 0xFFFFFFFFu);  // 00057E4C push 0xFFFFFFFF
    Push(c, c.eax);  // 00057E4E push eax
    c.eax = R32(c.esp + 0xCu);  // 00057E4F mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00057E53 push ecx
    Push(c, c.edx);  // 00057E54 push edx
    Push(c, c.eax);  // 00057E55 push eax
    CallAt(c, 0x00057D90, 0x00057E5B);  // 00057E56 call 0x00057D90
    c.esp = c.esp + 0x14u;  // 00057E5B add esp, 0x14
    return Ret(c);  // 00057E5E ret
}

// Func_00058420 (00058420): not in the symbol list
void Func_00058420(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00058420 push ebx
    Push(c, c.esi);  // 00058421 push esi
    c.esi = R32(c.esp + 0x14u);  // 00058422 mov esi, [esp+0x14]
    Push(c, c.edi);  // 00058426 push edi
    c.edi = R32(c.esp + 0x10u);  // 00058427 mov edi, [esp+0x10]
    ua = c.edi;
    c.ebx = c.esi;  // 0005842D mov ebx, esi
    if (ua == 0) goto loc_00058498;  // 0005842F jz 0x00058498
    c.eax = R32(c.edi + 0x1Cu);  // 00058431 mov eax, [edi+0x1C]
    if (c.eax == 0) goto loc_00058498;  // 00058436 jz 0x00058498
    if (R32(c.eax) != 0x6u) goto loc_00058498;  // 0005843B jnz 0x00058498
    Push(c, c.ebp);  // 0005843D push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0005843E mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00058442 push esi
    Push(c, c.ebp);  // 00058443 push ebp
    Push(c, 0x1u);  // 00058444 push 0x01
    CallAt(c, 0x0005ADA0, 0x0005844B);  // 00058446 call 0x0005ADA0
    c.ecx = R32(c.edi + 0x30u);  // 0005844B mov ecx, [edi+0x30]
    c.esp = c.esp + 0xCu;  // 0005844E add esp, 0x0C
    if (c.eax != c.ecx) {  // 00058453 jz 0x0005845F
        c.ebp = Pop(c);  // 00058455 pop ebp
        c.edi = Pop(c);  // 00058456 pop edi
        c.esi = Pop(c);  // 00058457 pop esi
        c.eax = 0xFFFFFFFDu;  // 00058458 mov eax, 0xFFFFFFFD
        c.ebx = Pop(c);  // 0005845D pop ebx
        return Ret(c);  // 0005845E ret
    }
    c.edx = R32(c.edi + 0x1Cu);  // 0005845F mov edx, [edi+0x1C]
    c.eax = 0x1u;  // 00058462 mov eax, 0x01
    W32(c.edi + 0x30u, c.eax);  // 00058467 mov [edi+0x30], eax
    c.ecx = R32(c.edx + 0x10u);  // 0005846A mov ecx, [edx+0x10]
    c.eax = c.eax << (c.ecx & 31);  // 0005846D shl eax, cl
    if (c.esi >= c.eax) {  // 00058471 jb 0x0005847A
        c.ebx = c.eax - 0x1u;  // 00058473 lea ebx, [eax-0x01]
        c.esi = c.esi - c.ebx;  // 00058476 sub esi, ebx
        c.ebp = c.ebp + c.esi;  // 00058478 add ebp, esi
    }
    c.eax = R32(c.edx + 0x14u);  // 0005847A mov eax, [edx+0x14]
    Push(c, c.ebx);  // 0005847D push ebx
    Push(c, c.ebp);  // 0005847E push ebp
    Push(c, c.eax);  // 0005847F push eax
    CallAt(c, 0x0005AD50, 0x00058485);  // 00058480 call 0x0005AD50
    c.ecx = R32(c.edi + 0x1Cu);  // 00058485 mov ecx, [edi+0x1C]
    c.esp = c.esp + 0xCu;  // 00058488 add esp, 0x0C
    c.ebp = Pop(c);  // 0005848B pop ebp
    c.edi = Pop(c);  // 0005848C pop edi
    c.esi = Pop(c);  // 0005848D pop esi
    W32(c.ecx, 0x7u);  // 0005848E mov dword ptr [ecx], 0x07
    c.eax = 0u;  // 00058494 xor eax, eax
    c.ebx = Pop(c);  // 00058496 pop ebx
    return Ret(c);  // 00058497 ret
loc_00058498:
    c.edi = Pop(c);  // 00058498 pop edi
    c.esi = Pop(c);  // 00058499 pop esi
    c.eax = 0xFFFFFFFEu;  // 0005849A mov eax, 0xFFFFFFFE
    c.ebx = Pop(c);  // 0005849F pop ebx
    return Ret(c);  // 000584A0 ret
}

// Func_000584B0 (000584B0): not in the symbol list
void Func_000584B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000584B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000584B1 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0005856F;  // 000584B7 jz 0x0005856F
    c.eax = R32(c.esi + 0x1Cu);  // 000584BD mov eax, [esi+0x1C]
    if (c.eax == 0) goto loc_0005856F;  // 000584C2 jz 0x0005856F
    if (R32(c.eax) != 0xDu) {  // 000584CB jz 0x000584DD
        W32(c.eax, 0xDu);  // 000584CD mov dword ptr [eax], 0x0D
        c.eax = R32(c.esi + 0x1Cu);  // 000584D3 mov eax, [esi+0x1C]
        W32(c.eax + 0x4u, 0x0u);  // 000584D6 mov dword ptr [eax+0x04], 0x00
    }
    Push(c, c.ebp);  // 000584DD push ebp
    c.ebp = R32(c.esi + 0x4u);  // 000584DE mov ebp, [esi+0x04]
    if (c.ebp == 0) {  // 000584E3 jnz 0x000584ED
        c.ebp = Pop(c);  // 000584E5 pop ebp
        c.eax = 0xFFFFFFFBu;  // 000584E6 mov eax, 0xFFFFFFFB
        c.esi = Pop(c);  // 000584EB pop esi
        return Ret(c);  // 000584EC ret
    }
    Push(c, c.ebx);  // 000584ED push ebx
    c.ebx = R32(c.esi + 0x1Cu);  // 000584EE mov ebx, [esi+0x1C]
    c.eax = R32(c.ebx + 0x4u);  // 000584F1 mov eax, [ebx+0x04]
    Push(c, c.edi);  // 000584F4 push edi
    c.edi = R32(c.esi);  // 000584F5 mov edi, [esi]
    c.ecx = c.edi;  // 000584F7 mov ecx, edi
    // 000584F9 lea esp, [esp] (filler)
loc_00058500:
    if (c.eax >= 0x4u) goto loc_00058527;  // 00058503 jnb 0x00058527
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00058505 mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) == uint32_t(R8(c.eax + 0x7BADE4u))) {  // 0005850D jnz 0x00058512
        c.eax = c.eax + 1u;  // 0005850F inc eax
        goto loc_00058523;  // 00058510 jmp 0x00058523
    }
    if ((c.edx & 0xFF) != 0) {  // 00058514 jz 0x0005851A
        c.eax = 0u;  // 00058516 xor eax, eax
        goto loc_00058523;  // 00058518 jmp 0x00058523
    }
    c.edx = 0x4u;  // 0005851A mov edx, 0x04
    c.edx = c.edx - c.eax;  // 0005851F sub edx, eax
    c.eax = c.edx;  // 00058521 mov eax, edx
loc_00058523:
    c.ecx = c.ecx + 1u;  // 00058523 inc ecx
    c.ebp = c.ebp - 1u;  // 00058524 dec ebp
    if (c.ebp != 0) goto loc_00058500;  // 00058525 jnz 0x00058500
loc_00058527:
    c.edx = c.ecx;  // 00058527 mov edx, ecx
    c.edx = c.edx - c.edi;  // 00058529 sub edx, edi
    c.edi = R32(c.esi + 0x8u);  // 0005852B mov edi, [esi+0x08]
    c.edi = c.edi + c.edx;  // 0005852E add edi, edx
    ua = c.eax; ub = 0x4u;
    W32(c.esi + 0x8u, c.edi);  // 00058533 mov [esi+0x08], edi
    W32(c.esi, c.ecx);  // 00058536 mov [esi], ecx
    W32(c.esi + 0x4u, c.ebp);  // 00058538 mov [esi+0x04], ebp
    W32(c.ebx + 0x4u, c.eax);  // 0005853B mov [ebx+0x04], eax
    if (ua != ub) {  // 0005853E jz 0x0005854A
        c.edi = Pop(c);  // 00058540 pop edi
        c.ebx = Pop(c);  // 00058541 pop ebx
        c.ebp = Pop(c);  // 00058542 pop ebp
        c.eax = 0xFFFFFFFDu;  // 00058543 mov eax, 0xFFFFFFFD
        c.esi = Pop(c);  // 00058548 pop esi
        return Ret(c);  // 00058549 ret
    }
    c.edi = R32(c.esi + 0x8u);  // 0005854A mov edi, [esi+0x08]
    c.ebx = R32(c.esi + 0x14u);  // 0005854D mov ebx, [esi+0x14]
    Push(c, c.esi);  // 00058550 push esi
    CallAt(c, 0x00057E60, 0x00058556);  // 00058551 call 0x00057E60
    c.eax = R32(c.esi + 0x1Cu);  // 00058556 mov eax, [esi+0x1C]
    c.esp = c.esp + 0x4u;  // 00058559 add esp, 0x04
    W32(c.esi + 0x8u, c.edi);  // 0005855C mov [esi+0x08], edi
    c.edi = Pop(c);  // 0005855F pop edi
    W32(c.esi + 0x14u, c.ebx);  // 00058560 mov [esi+0x14], ebx
    c.ebx = Pop(c);  // 00058563 pop ebx
    c.ebp = Pop(c);  // 00058564 pop ebp
    W32(c.eax, 0x7u);  // 00058565 mov dword ptr [eax], 0x07
    c.eax = 0u;  // 0005856B xor eax, eax
    c.esi = Pop(c);  // 0005856D pop esi
    return Ret(c);  // 0005856E ret
loc_0005856F:
    c.eax = 0xFFFFFFFEu;  // 0005856F mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 00058574 pop esi
    return Ret(c);  // 00058575 ret
}

// Func_00058580 (00058580): not in the symbol list
void Func_00058580(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00058580 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_0005859F;  // 00058586 jz 0x0005859F
    c.eax = R32(c.eax + 0x1Cu);  // 00058588 mov eax, [eax+0x1C]
    if (c.eax == 0) goto loc_0005859F;  // 0005858D jz 0x0005859F
    c.eax = R32(c.eax + 0x14u);  // 0005858F mov eax, [eax+0x14]
    if (c.eax == 0) goto loc_0005859F;  // 00058594 jz 0x0005859F
    W32(c.esp + 0x4u, c.eax);  // 00058596 mov [esp+0x04], eax
    goto loc_0005AD90;  // 0005859A jmp 0x0005AD90
loc_0005859F:
    c.eax = 0xFFFFFFFEu;  // 0005859F mov eax, 0xFFFFFFFE
    return Ret(c);  // 000585A4 ret
loc_0005AD90:
    c.ecx = R32(c.esp + 0x4u);  // 0005AD90 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 0005AD94 mov edx, [ecx]
    c.eax = 0u;  // 0005AD96 xor eax, eax
    SetLow8(c.eax, (c.edx == 0x1u) ? 1u : 0u);  // 0005AD9B setz al
    return Ret(c);  // 0005AD9E ret
}

// Func_000586F0 (000586F0): not in the symbol list
void Func_000586F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000586F0 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 000586F6 push ebx
    Push(c, c.ebp);  // 000586F7 push ebp
    Push(c, c.esi);  // 000586F8 push esi
    Push(c, c.edi);  // 000586F9 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 000586FA mov edi, [esp+0x1C]
    c.ebp = c.edi;  // 000586FE mov ebp, edi
    if (ua == 0) goto loc_000587D4;  // 00058700 jz 0x000587D4
    c.ebx = R32(c.eax + 0x1Cu);  // 00058706 mov ebx, [eax+0x1C]
    if (c.ebx == 0) goto loc_000587D4;  // 0005870B jz 0x000587D4
    c.esi = R32(c.esp + 0x18u);  // 00058711 mov esi, [esp+0x18]
    if (c.esi == 0) goto loc_000587D4;  // 00058717 jz 0x000587D4
    if (R32(c.ebx + 0x4u) != 0x2Au) goto loc_000587D4;  // 00058721 jnz 0x000587D4
    c.eax = R32(c.eax + 0x30u);  // 00058727 mov eax, [eax+0x30]
    Push(c, c.edi);  // 0005872A push edi
    Push(c, c.esi);  // 0005872B push esi
    Push(c, c.eax);  // 0005872C push eax
    CallAt(c, 0x0005ADA0, 0x00058732);  // 0005872D call 0x0005ADA0
    c.ecx = R32(c.esp + 0x20u);  // 00058732 mov ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00058736 add esp, 0x0C
    ua = c.edi; ub = 0x3u;
    W32(c.ecx + 0x30u, c.eax);  // 0005873C mov [ecx+0x30], eax
    if (ua < ub) goto loc_000587CD;  // 0005873F jb 0x000587CD
    c.eax = R32(c.ebx + 0x24u);  // 00058745 mov eax, [ebx+0x24]
    c.eax = c.eax + 0xFFFFFEFAu;  // 00058748 add eax, 0xFFFFFEFA
    if (c.edi > c.eax) {  // 0005874F jbe 0x00058757
        c.ebp = c.eax;  // 00058751 mov ebp, eax
        c.edi = c.edi - c.ebp;  // 00058753 sub edi, ebp
        c.esi = c.esi + c.edi;  // 00058755 add esi, edi
    }
    c.edi = R32(c.ebx + 0x30u);  // 00058757 mov edi, [ebx+0x30]
    c.ecx = c.ebp;  // 0005875A mov ecx, ebp
    c.edx = c.ecx;  // 0005875C mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0005875E shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058761 rep movsd
    c.ecx = c.edx;  // 00058763 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00058765 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058768 rep movsb
    c.edx = R32(c.ebx + 0x30u);  // 0005876A mov edx, [ebx+0x30]
    c.ecx = R32(c.ebx + 0x50u);  // 0005876D mov ecx, [ebx+0x50]
    W32(c.ebx + 0x64u, c.ebp);  // 00058770 mov [ebx+0x64], ebp
    W32(c.ebx + 0x54u, c.ebp);  // 00058773 mov [ebx+0x54], ebp
    c.eax = uint32_t(R8(c.edx));  // 00058776 movzx eax, byte ptr [edx]
    W32(c.ebx + 0x40u, c.eax);  // 00058779 mov [ebx+0x40], eax
    c.eax = c.eax << (c.ecx & 31);  // 0005877C shl eax, cl
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 0005877E movzx ecx, byte ptr [edx+0x01]
    c.eax = c.eax ^ c.ecx;  // 00058782 xor eax, ecx
    c.eax = c.eax & R32(c.ebx + 0x4Cu);  // 00058784 and eax, [ebx+0x4C]
    W32(c.ebx + 0x40u, c.eax);  // 00058787 mov [ebx+0x40], eax
    c.edx = 0u;  // 0005878A xor edx, edx
    c.esi = c.ebp - 0x3u;  // 0005878C lea esi, [ebp-0x03]
loc_00058790:
    c.edi = R32(c.ebx + 0x40u);  // 00058790 mov edi, [ebx+0x40]
    c.ecx = R32(c.ebx + 0x50u);  // 00058793 mov ecx, [ebx+0x50]
    c.eax = R32(c.ebx + 0x30u);  // 00058796 mov eax, [ebx+0x30]
    c.eax = uint32_t(R8(c.eax + c.edx * 1 + 0x2u));  // 00058799 movzx eax, byte ptr [eax+edx*1+0x02]
    c.ebp = R32(c.ebx + 0x38u);  // 0005879E mov ebp, [ebx+0x38]
    c.edi = c.edi << (c.ecx & 31);  // 000587A1 shl edi, cl
    c.ecx = R32(c.ebx + 0x4Cu);  // 000587A3 mov ecx, [ebx+0x4C]
    c.eax = c.eax ^ c.edi;  // 000587A6 xor eax, edi
    c.edi = R32(c.ebx + 0x2Cu);  // 000587A8 mov edi, [ebx+0x2C]
    c.eax = c.eax & c.ecx;  // 000587AB and eax, ecx
    c.ecx = R32(c.ebx + 0x3Cu);  // 000587AD mov ecx, [ebx+0x3C]
    W32(c.ebx + 0x40u, c.eax);  // 000587B0 mov [ebx+0x40], eax
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2)));  // 000587B3 mov ax, word ptr [ecx+eax*2]
    c.edi = c.edi & c.edx;  // 000587B7 and edi, edx
    W16(c.ebp + c.edi * 2, uint16_t((c.eax & 0xFFFF)));  // 000587B9 mov word ptr [ebp+edi*2], ax
    c.ecx = R32(c.ebx + 0x40u);  // 000587BE mov ecx, [ebx+0x40]
    c.eax = R32(c.ebx + 0x3Cu);  // 000587C1 mov eax, [ebx+0x3C]
    W16(c.eax + c.ecx * 2, uint16_t((c.edx & 0xFFFF)));  // 000587C4 mov word ptr [eax+ecx*2], dx
    c.edx = c.edx + 1u;  // 000587C8 inc edx
    if (c.edx <= c.esi) goto loc_00058790;  // 000587CB jbe 0x00058790
loc_000587CD:
    c.edi = Pop(c);  // 000587CD pop edi
    c.esi = Pop(c);  // 000587CE pop esi
    c.ebp = Pop(c);  // 000587CF pop ebp
    c.eax = 0u;  // 000587D0 xor eax, eax
    c.ebx = Pop(c);  // 000587D2 pop ebx
    return Ret(c);  // 000587D3 ret
loc_000587D4:
    c.edi = Pop(c);  // 000587D4 pop edi
    c.esi = Pop(c);  // 000587D5 pop esi
    c.ebp = Pop(c);  // 000587D6 pop ebp
    c.eax = 0xFFFFFFFEu;  // 000587D7 mov eax, 0xFFFFFFFE
    c.ebx = Pop(c);  // 000587DC pop ebx
    return Ret(c);  // 000587DD ret
}

// Func_00058BD0 (00058BD0): not in the symbol list
void Func_00058BD0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00058BD0 push ebp
    Push(c, c.esi);  // 00058BD1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00058BD2 mov esi, [esp+0x10]
    if (c.esi == 0) goto loc_00058D6F;  // 00058BD8 jz 0x00058D6F
    c.ebp = R32(c.esp + 0xCu);  // 00058BDE mov ebp, [esp+0x0C]
    if (c.ebp == 0) goto loc_00058D6F;  // 00058BE4 jz 0x00058D6F
    c.eax = R32(c.esi + 0x1Cu);  // 00058BEA mov eax, [esi+0x1C]
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 00058BEF mov [esp+0x10], eax
    if (ua == 0) goto loc_00058D6F;  // 00058BF3 jz 0x00058D6F
    Push(c, c.ebx);  // 00058BF9 push ebx
    Push(c, c.edi);  // 00058BFA push edi
    c.ecx = 0xEu;  // 00058BFB mov ecx, 0x0E
    c.edi = c.ebp;  // 00058C00 mov edi, ebp
    Push(c, 0x16B8u);  // 00058C02 push 0x16B8
    x86_rep_movs(c, kernel::g_base, 4);  // 00058C07 rep movsd
    c.eax = R32(c.ebp + 0x28u);  // 00058C09 mov eax, [ebp+0x28]
    Push(c, 0x1u);  // 00058C0C push 0x01
    Push(c, c.eax);  // 00058C0E push eax
    CallAt(c, R32(c.ebp + 0x20u), 0x00058C12);  // 00058C0F call [ebp+0x20]
    c.ebx = c.eax;  // 00058C12 mov ebx, eax
    c.esp = c.esp + 0xCu;  // 00058C14 add esp, 0x0C
    if (c.ebx == 0) goto loc_00058D65;  // 00058C19 jz 0x00058D65
    c.esi = R32(c.esp + 0x18u);  // 00058C1F mov esi, [esp+0x18]
    W32(c.ebp + 0x1Cu, c.ebx);  // 00058C23 mov [ebp+0x1C], ebx
    c.ecx = 0x5AEu;  // 00058C26 mov ecx, 0x5AE
    c.edi = c.ebx;  // 00058C2B mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 00058C2D rep movsd
    c.ecx = R32(c.ebx + 0x24u);  // 00058C2F mov ecx, [ebx+0x24]
    Push(c, 0x2u);  // 00058C32 push 0x02
    W32(c.ebx, c.ebp);  // 00058C34 mov [ebx], ebp
    c.edx = R32(c.ebp + 0x28u);  // 00058C36 mov edx, [ebp+0x28]
    Push(c, c.ecx);  // 00058C39 push ecx
    Push(c, c.edx);  // 00058C3A push edx
    CallAt(c, R32(c.ebp + 0x20u), 0x00058C3E);  // 00058C3B call [ebp+0x20]
    W32(c.ebx + 0x30u, c.eax);  // 00058C3E mov [ebx+0x30], eax
    c.eax = R32(c.ebx + 0x24u);  // 00058C41 mov eax, [ebx+0x24]
    c.ecx = R32(c.ebp + 0x28u);  // 00058C44 mov ecx, [ebp+0x28]
    Push(c, 0x2u);  // 00058C47 push 0x02
    Push(c, c.eax);  // 00058C49 push eax
    Push(c, c.ecx);  // 00058C4A push ecx
    CallAt(c, R32(c.ebp + 0x20u), 0x00058C4E);  // 00058C4B call [ebp+0x20]
    c.edx = R32(c.ebx + 0x44u);  // 00058C4E mov edx, [ebx+0x44]
    Push(c, 0x2u);  // 00058C51 push 0x02
    W32(c.ebx + 0x38u, c.eax);  // 00058C53 mov [ebx+0x38], eax
    c.eax = R32(c.ebp + 0x28u);  // 00058C56 mov eax, [ebp+0x28]
    Push(c, c.edx);  // 00058C59 push edx
    Push(c, c.eax);  // 00058C5A push eax
    CallAt(c, R32(c.ebp + 0x20u), 0x00058C5E);  // 00058C5B call [ebp+0x20]
    c.ecx = R32(c.ebx + 0x1694u);  // 00058C5E mov ecx, [ebx+0x1694]
    Push(c, 0x4u);  // 00058C64 push 0x04
    W32(c.ebx + 0x3Cu, c.eax);  // 00058C66 mov [ebx+0x3C], eax
    c.edx = R32(c.ebp + 0x28u);  // 00058C69 mov edx, [ebp+0x28]
    Push(c, c.ecx);  // 00058C6C push ecx
    Push(c, c.edx);  // 00058C6D push edx
    CallAt(c, R32(c.ebp + 0x20u), 0x00058C71);  // 00058C6E call [ebp+0x20]
    c.edi = R32(c.ebx + 0x30u);  // 00058C71 mov edi, [ebx+0x30]
    c.esp = c.esp + 0x30u;  // 00058C74 add esp, 0x30
    ua = c.edi;
    W32(c.ebx + 0x8u, c.eax);  // 00058C79 mov [ebx+0x08], eax
    if (ua == 0) goto loc_00058D5C;  // 00058C7C jz 0x00058D5C
    c.ecx = R32(c.ebx + 0x38u);  // 00058C82 mov ecx, [ebx+0x38]
    if (c.ecx == 0) goto loc_00058D5C;  // 00058C87 jz 0x00058D5C
    c.ecx = R32(c.ebx + 0x3Cu);  // 00058C8D mov ecx, [ebx+0x3C]
    if (c.ecx == 0) goto loc_00058D5C;  // 00058C92 jz 0x00058D5C
    if (c.eax == 0) goto loc_00058D5C;  // 00058C9A jz 0x00058D5C
    c.ecx = R32(c.ebx + 0x24u);  // 00058CA0 mov ecx, [ebx+0x24]
    c.edx = R32(c.esp + 0x18u);  // 00058CA3 mov edx, [esp+0x18]
    c.esi = R32(c.edx + 0x30u);  // 00058CA7 mov esi, [edx+0x30]
    c.ecx = c.ecx << 1u;  // 00058CAA shl ecx, 0x01
    c.ebp = c.ecx;  // 00058CAC mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00058CAE shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058CB1 rep movsd
    c.ecx = c.ebp;  // 00058CB3 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00058CB5 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058CB8 rep movsb
    c.esi = R32(c.edx + 0x38u);  // 00058CBA mov esi, [edx+0x38]
    c.ecx = R32(c.ebx + 0x24u);  // 00058CBD mov ecx, [ebx+0x24]
    c.edi = R32(c.ebx + 0x38u);  // 00058CC0 mov edi, [ebx+0x38]
    c.ecx = c.ecx << 1u;  // 00058CC3 shl ecx, 0x01
    c.ebp = c.ecx;  // 00058CC5 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00058CC7 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058CCA rep movsd
    c.ecx = c.ebp;  // 00058CCC mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00058CCE and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058CD1 rep movsb
    c.esi = R32(c.edx + 0x3Cu);  // 00058CD3 mov esi, [edx+0x3C]
    c.ecx = R32(c.ebx + 0x44u);  // 00058CD6 mov ecx, [ebx+0x44]
    c.edi = R32(c.ebx + 0x3Cu);  // 00058CD9 mov edi, [ebx+0x3C]
    c.ecx = c.ecx << 1u;  // 00058CDC shl ecx, 0x01
    c.ebp = c.ecx;  // 00058CDE mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00058CE0 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058CE3 rep movsd
    c.ecx = c.ebp;  // 00058CE5 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00058CE7 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058CEA rep movsb
    c.esi = R32(c.edx + 0x8u);  // 00058CEC mov esi, [edx+0x08]
    c.ecx = R32(c.ebx + 0xCu);  // 00058CEF mov ecx, [ebx+0x0C]
    c.edi = R32(c.ebx + 0x8u);  // 00058CF2 mov edi, [ebx+0x08]
    c.ebp = c.ecx;  // 00058CF5 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00058CF7 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058CFA rep movsd
    c.ecx = c.ebp;  // 00058CFC mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00058CFE and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058D01 rep movsb
    c.edi = R32(c.edx + 0x8u);  // 00058D03 mov edi, [edx+0x08]
    c.ecx = R32(c.edx + 0x10u);  // 00058D06 mov ecx, [edx+0x10]
    c.esi = R32(c.ebx + 0x8u);  // 00058D09 mov esi, [ebx+0x08]
    c.ecx = c.ecx - c.edi;  // 00058D0C sub ecx, edi
    c.ecx = c.ecx + c.esi;  // 00058D0E add ecx, esi
    W32(c.ebx + 0x10u, c.ecx);  // 00058D10 mov [ebx+0x10], ecx
    c.ecx = R32(c.ebx + 0x1694u);  // 00058D13 mov ecx, [ebx+0x1694]
    c.edx = c.ecx;  // 00058D19 mov edx, ecx
    c.edx = c.edx >> 1u;  // 00058D1B shr edx, 0x01
    c.eax = c.eax + c.edx * 2;  // 00058D1D lea eax, [eax+edx*2]
    c.edx = c.esi + c.ecx * 2;  // 00058D20 lea edx, [esi+ecx*2]
    c.edx = c.edx + c.ecx;  // 00058D23 add edx, ecx
    W32(c.ebx + 0x169Cu, c.eax);  // 00058D25 mov [ebx+0x169C], eax
    W32(c.ebx + 0x1690u, c.edx);  // 00058D2B mov [ebx+0x1690], edx
    c.eax = c.ebx + 0x8Cu;  // 00058D31 lea eax, [ebx+0x8C]
    c.ecx = c.ebx + 0x980u;  // 00058D37 lea ecx, [ebx+0x980]
    c.edx = c.ebx + 0xA74u;  // 00058D3D lea edx, [ebx+0xA74]
    c.edi = Pop(c);  // 00058D43 pop edi
    W32(c.ebx + 0xB10u, c.eax);  // 00058D44 mov [ebx+0xB10], eax
    W32(c.ebx + 0xB1Cu, c.ecx);  // 00058D4A mov [ebx+0xB1C], ecx
    W32(c.ebx + 0xB28u, c.edx);  // 00058D50 mov [ebx+0xB28], edx
    c.ebx = Pop(c);  // 00058D56 pop ebx
    c.esi = Pop(c);  // 00058D57 pop esi
    c.eax = 0u;  // 00058D58 xor eax, eax
    c.ebp = Pop(c);  // 00058D5A pop ebp
    return Ret(c);  // 00058D5B ret
loc_00058D5C:
    Push(c, c.ebp);  // 00058D5C push ebp
    CallAt(c, 0x00058B10, 0x00058D62);  // 00058D5D call 0x00058B10
    c.esp = c.esp + 0x4u;  // 00058D62 add esp, 0x04
loc_00058D65:
    c.edi = Pop(c);  // 00058D65 pop edi
    c.ebx = Pop(c);  // 00058D66 pop ebx
    c.esi = Pop(c);  // 00058D67 pop esi
    c.eax = 0xFFFFFFFCu;  // 00058D68 mov eax, 0xFFFFFFFC
    c.ebp = Pop(c);  // 00058D6D pop ebp
    return Ret(c);  // 00058D6E ret
loc_00058D6F:
    c.esi = Pop(c);  // 00058D6F pop esi
    c.eax = 0xFFFFFFFEu;  // 00058D70 mov eax, 0xFFFFFFFE
    c.ebp = Pop(c);  // 00058D75 pop ebp
    return Ret(c);  // 00058D76 ret
}

// Func_00058D80 (00058D80): not in the symbol list
void Func_00058D80(X86Context& c) {
    Push(c, c.ebx);  // 00058D80 push ebx
    Push(c, c.ebp);  // 00058D81 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00058D82 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x4u);  // 00058D86 mov eax, [ebp+0x04]
    c.ebx = c.eax;  // 00058D89 mov ebx, eax
    if (c.ebx > c.ecx) c.ebx = c.ecx;  // 00058D8D cmovnbe ebx, ecx
    if (c.ebx == 0) {  // 00058D92 jnz 0x00058D99
        c.ebp = Pop(c);  // 00058D94 pop ebp
        c.eax = 0u;  // 00058D95 xor eax, eax
        c.ebx = Pop(c);  // 00058D97 pop ebx
        return Ret(c);  // 00058D98 ret
    }
    c.eax = c.eax - c.ebx;  // 00058D99 sub eax, ebx
    W32(c.ebp + 0x4u, c.eax);  // 00058D9B mov [ebp+0x04], eax
    c.eax = R32(c.ebp + 0x1Cu);  // 00058D9E mov eax, [ebp+0x1C]
    c.ecx = R32(c.eax + 0x18u);  // 00058DA1 mov ecx, [eax+0x18]
    if (c.ecx == 0) {  // 00058DA6 jnz 0x00058DBC
        c.ecx = R32(c.ebp);  // 00058DA8 mov ecx, [ebp]
        c.edx = R32(c.ebp + 0x30u);  // 00058DAB mov edx, [ebp+0x30]
        Push(c, c.ebx);  // 00058DAE push ebx
        Push(c, c.ecx);  // 00058DAF push ecx
        Push(c, c.edx);  // 00058DB0 push edx
        CallAt(c, 0x0005ADA0, 0x00058DB6);  // 00058DB1 call 0x0005ADA0
        c.esp = c.esp + 0xCu;  // 00058DB6 add esp, 0x0C
        W32(c.ebp + 0x30u, c.eax);  // 00058DB9 mov [ebp+0x30], eax
    }
    Push(c, c.esi);  // 00058DBC push esi
    c.esi = R32(c.ebp);  // 00058DBD mov esi, [ebp]
    Push(c, c.edi);  // 00058DC0 push edi
    c.edi = R32(c.esp + 0x18u);  // 00058DC1 mov edi, [esp+0x18]
    c.ecx = c.ebx;  // 00058DC5 mov ecx, ebx
    c.eax = c.ecx;  // 00058DC7 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 00058DC9 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058DCC rep movsd
    c.ecx = c.eax;  // 00058DCE mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00058DD0 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058DD3 rep movsb
    c.ecx = R32(c.ebp);  // 00058DD5 mov ecx, [ebp]
    c.eax = R32(c.ebp + 0x8u);  // 00058DD8 mov eax, [ebp+0x08]
    c.edi = Pop(c);  // 00058DDB pop edi
    c.eax = c.eax + c.ebx;  // 00058DDC add eax, ebx
    c.ecx = c.ecx + c.ebx;  // 00058DDE add ecx, ebx
    c.esi = Pop(c);  // 00058DE0 pop esi
    W32(c.ebp + 0x8u, c.eax);  // 00058DE1 mov [ebp+0x08], eax
    W32(c.ebp, c.ecx);  // 00058DE4 mov [ebp], ecx
    c.ebp = Pop(c);  // 00058DE7 pop ebp
    c.eax = c.ebx;  // 00058DE8 mov eax, ebx
    c.ebx = Pop(c);  // 00058DEA pop ebx
    return Ret(c);  // 00058DEB ret
}

// Func_00059B70 (00059B70): not in the symbol list
void Func_00059B70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00059B70 push esi
    Push(c, c.edi);  // 00059B71 push edi
    c.edi = R32(c.esp + 0xCu);  // 00059B72 mov edi, [esp+0x0C]
    c.eax = 0u;  // 00059B76 xor eax, eax
    if (c.edi == 0) goto loc_00059DDF;  // 00059B7A jz 0x00059DDF
    c.esi = R32(c.edi + 0x1Cu);  // 00059B80 mov esi, [edi+0x1C]
    if (c.esi == 0) goto loc_00059DDF;  // 00059B85 jz 0x00059DDF
    c.ecx = R32(c.esp + 0x10u);  // 00059B8B mov ecx, [esp+0x10]
    if (c.ecx == 0xFFFFFFFFu) {  // 00059B92 jnz 0x00059B9E
        W32(c.esp + 0x10u, 0x6u);  // 00059B94 mov dword ptr [esp+0x10], 0x06
        goto loc_00059BAF;  // 00059B9C jmp 0x00059BAF
    }
    if (int32_t(c.ecx) < 0) goto loc_00059DDF;  // 00059BA0 jl 0x00059DDF
    if (int32_t(c.ecx) > int32_t(0x9u)) goto loc_00059DDF;  // 00059BA9 jnle 0x00059DDF
loc_00059BAF:
    c.ecx = R32(c.esp + 0x14u);  // 00059BAF mov ecx, [esp+0x14]
    if (int32_t(c.ecx) < 0) goto loc_00059DDF;  // 00059BB5 jl 0x00059DDF
    if (int32_t(c.ecx) > int32_t(0x2u)) goto loc_00059DDF;  // 00059BBE jnle 0x00059DDF
    c.ecx = R32(c.esi + 0x7Cu);  // 00059BC4 mov ecx, [esi+0x7C]
    Push(c, c.ebx);  // 00059BC7 push ebx
    Push(c, c.ebp);  // 00059BC8 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00059BC9 mov ebp, [esp+0x18]
    c.ebp = c.ebp + c.ebp * 2;  // 00059BCD lea ebp, [ebp+ebp*2]
    c.ebp = c.ebp << 2u;  // 00059BD1 shl ebp, 0x02
    c.ecx = c.ecx + c.ecx * 2;  // 00059BD4 lea ecx, [ecx+ecx*2]
    c.edx = R32(c.ecx * 4 + 0x7BB298u);  // 00059BD7 mov edx, [ecx*4+0x7BB298]
    ua = c.edx; ub = R32(c.ebp + 0x7BB298u);
    W32(c.esp + 0x14u, c.ebp);  // 00059BE4 mov [esp+0x14], ebp
    if (ua == ub) goto loc_00059D96;  // 00059BE8 jz 0x00059D96
    c.ecx = R32(c.edi + 0x8u);  // 00059BEE mov ecx, [edi+0x08]
    if (c.ecx == 0) goto loc_00059D96;  // 00059BF3 jz 0x00059D96
    c.eax = R32(c.edi + 0xCu);  // 00059BF9 mov eax, [edi+0x0C]
    if (c.eax == 0) goto loc_00059D88;  // 00059BFE jz 0x00059D88
    if (R32(c.edi) == 0x0u) {  // 00059C07 jnz 0x00059C14
        c.eax = R32(c.edi + 0x4u);  // 00059C09 mov eax, [edi+0x04]
        if (c.eax != 0) goto loc_00059D88;  // 00059C0E jnz 0x00059D88
    }
    c.eax = R32(c.esi + 0x4u);  // 00059C14 mov eax, [esi+0x04]
    if (c.eax == 0x29Au) goto loc_00059D88;  // 00059C1C jz 0x00059D88
    c.ecx = R32(c.edi + 0x10u);  // 00059C22 mov ecx, [edi+0x10]
    if (c.ecx == 0) {  // 00059C27 jnz 0x00059C3B
        c.eax = R32(0x8A0C30u);  // 00059C29 mov eax, [0x008A0C30]
        W32(c.edi + 0x18u, c.eax);  // 00059C2E mov [edi+0x18], eax
        c.eax = 0xFFFFFFFBu;  // 00059C31 mov eax, 0xFFFFFFFB
        goto loc_00059D96;  // 00059C36 jmp 0x00059D96
    }
    ua = c.eax; ub = 0x2Au;
    c.ebx = R32(c.esi + 0x20u);  // 00059C3E mov ebx, [esi+0x20]
    W32(c.esi, c.edi);  // 00059C41 mov [esi], edi
    W32(c.esi + 0x20u, 0x1u);  // 00059C43 mov dword ptr [esi+0x20], 0x01
    if (ua == ub) {  // 00059C4A jnz 0x00059CC2
        c.ecx = R32(c.esi + 0x28u);  // 00059C4C mov ecx, [esi+0x28]
        c.eax = R32(c.esi + 0x7Cu);  // 00059C4F mov eax, [esi+0x7C]
        c.ecx = c.ecx - 0x8u;  // 00059C52 sub ecx, 0x08
        c.ecx = c.ecx << 12u;  // 00059C55 shl ecx, 0x0C
        c.ecx = c.ecx + 0x800u;  // 00059C58 add ecx, 0x800
        c.eax = c.eax - 1u;  // 00059C5E dec eax
        c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00059C5F sar eax, 0x01
        if (c.eax > 0x3u) {  // 00059C64 jbe 0x00059C6B
            c.eax = 0x3u;  // 00059C66 mov eax, 0x03
        }
        c.eax = c.eax << 6u;  // 00059C6B shl eax, 0x06
        c.ecx = c.ecx | c.eax;  // 00059C6E or ecx, eax
        c.eax = R32(c.esi + 0x64u);  // 00059C70 mov eax, [esi+0x64]
        if (c.eax != 0) {  // 00059C75 jz 0x00059C7A
            c.ecx = c.ecx | 0x20u;  // 00059C77 or ecx, 0x20
        }
        c.eax = c.ecx;  // 00059C7A mov eax, ecx
        c.edx = 0u;  // 00059C7C xor edx, edx
        c.ebp = 0x1Fu;  // 00059C7E mov ebp, 0x1F
        { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ebp; if (!d) x86_trap(c, 0x59C83, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x59C83, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00059C83 div ebp
        c.eax = c.esi;  // 00059C85 mov eax, esi
        W32(c.esi + 0x4u, 0x71u);  // 00059C87 mov dword ptr [esi+0x04], 0x71
        c.ecx = c.ecx - c.edx;  // 00059C8E sub ecx, edx
        c.ecx = c.ecx + c.ebp;  // 00059C90 add ecx, ebp
        CallAt(c, 0x000587E0, 0x00059C97);  // 00059C92 call 0x000587E0
        c.eax = R32(c.esi + 0x64u);  // 00059C97 mov eax, [esi+0x64]
        if (c.eax != 0) {  // 00059C9C jz 0x00059CB7
            c.ecx = uint32_t(R16(c.edi + 0x32u));  // 00059C9E movzx ecx, word ptr [edi+0x32]
            c.eax = c.esi;  // 00059CA2 mov eax, esi
            CallAt(c, 0x000587E0, 0x00059CA9);  // 00059CA4 call 0x000587E0
            c.ecx = R32(c.edi + 0x30u);  // 00059CA9 mov ecx, [edi+0x30]
            c.ecx = c.ecx & 0xFFFFu;  // 00059CAC and ecx, 0xFFFF
            CallAt(c, 0x000587E0, 0x00059CB7);  // 00059CB2 call 0x000587E0
        }
        c.ebp = R32(c.esp + 0x14u);  // 00059CB7 mov ebp, [esp+0x14]
        W32(c.edi + 0x30u, 0x1u);  // 00059CBB mov dword ptr [edi+0x30], 0x01
    }
    c.eax = R32(c.esi + 0x14u);  // 00059CC2 mov eax, [esi+0x14]
    if (c.eax != 0) {  // 00059CC7 jz 0x00059CE5
        c.eax = c.edi;  // 00059CC9 mov eax, edi
        CallAt(c, 0x00058810, 0x00059CD0);  // 00059CCB call 0x00058810
        c.eax = R32(c.edi + 0x10u);  // 00059CD0 mov eax, [edi+0x10]
        if (c.eax != 0) goto loc_00059D01;  // 00059CD5 jnz 0x00059D01
        W32(c.esi + 0x20u, 0xFFFFFFFFu);  // 00059CD7 mov dword ptr [esi+0x20], 0xFFFFFFFF
        c.eax = 0u;  // 00059CDE xor eax, eax
        goto loc_00059D96;  // 00059CE0 jmp 0x00059D96
    }
    c.eax = R32(c.edi + 0x4u);  // 00059CE5 mov eax, [edi+0x04]
    if (c.eax != 0) goto loc_00059D01;  // 00059CEA jnz 0x00059D01
    if (int32_t(c.ebx) < int32_t(0x1u)) goto loc_00059D01;  // 00059CEF jl 0x00059D01
    c.ecx = R32(0x8A0C30u);  // 00059CF1 mov ecx, [0x008A0C30]
    c.eax = 0xFFFFFFFBu;  // 00059CF7 mov eax, 0xFFFFFFFB
    goto loc_00059D93;  // 00059CFC jmp 0x00059D93
loc_00059D01:
    c.eax = R32(c.esi + 0x4u);  // 00059D01 mov eax, [esi+0x04]
    ua = c.eax; ub = 0x29Au;
    c.ecx = R32(c.edi + 0x4u);  // 00059D09 mov ecx, [edi+0x04]
    if (ua == ub) {  // 00059D0C jnz 0x00059D22
        if (c.ecx == 0) goto loc_00059D26;  // 00059D10 jz 0x00059D26
        c.edx = R32(0x8A0C30u);  // 00059D12 mov edx, [0x008A0C30]
        W32(c.edi + 0x18u, c.edx);  // 00059D18 mov [edi+0x18], edx
        c.eax = 0xFFFFFFFBu;  // 00059D1B mov eax, 0xFFFFFFFB
        goto loc_00059D96;  // 00059D20 jmp 0x00059D96
    }
    if (c.ecx != 0) goto loc_00059D34;  // 00059D24 jnz 0x00059D34
loc_00059D26:
    c.ecx = R32(c.esi + 0x6Cu);  // 00059D26 mov ecx, [esi+0x6C]
    if (c.ecx != 0) goto loc_00059D34;  // 00059D2B jnz 0x00059D34
    if (c.eax == 0x29Au) goto loc_00059D84;  // 00059D32 jz 0x00059D84
loc_00059D34:
    c.eax = R32(c.esi + 0x7Cu);  // 00059D34 mov eax, [esi+0x7C]
    Push(c, 0x1u);  // 00059D37 push 0x01
    c.eax = c.eax + c.eax * 2;  // 00059D39 lea eax, [eax+eax*2]
    Push(c, c.esi);  // 00059D3C push esi
    CallAt(c, R32(c.eax * 4 + 0x7BB298u), 0x00059D44);  // 00059D3D call [eax*4+0x7BB298]
    c.esp = c.esp + 0x8u;  // 00059D44 add esp, 0x08
    if (c.eax != 0x2u) {  // 00059D4A jz 0x00059D51
        if (c.eax != 0x3u) goto loc_00059D58;  // 00059D4F jnz 0x00059D58
    }
    W32(c.esi + 0x4u, 0x29Au);  // 00059D51 mov dword ptr [esi+0x04], 0x29A
loc_00059D58:
    if (c.eax == 0) goto loc_00059D76;  // 00059D5A jz 0x00059D76
    if (c.eax == 0x2u) goto loc_00059D76;  // 00059D5F jz 0x00059D76
    if (c.eax != 0x1u) goto loc_00059D84;  // 00059D64 jnz 0x00059D84
    Push(c, c.esi);  // 00059D66 push esi
    CallAt(c, 0x0005C620, 0x00059D6C);  // 00059D67 call 0x0005C620
    c.esp = c.esp + 0x4u;  // 00059D6C add esp, 0x04
    c.eax = c.edi;  // 00059D6F mov eax, edi
    CallAt(c, 0x00058810, 0x00059D76);  // 00059D71 call 0x00058810
loc_00059D76:
    c.eax = R32(c.edi + 0x10u);  // 00059D76 mov eax, [edi+0x10]
    if (c.eax != 0) goto loc_00059D84;  // 00059D7B jnz 0x00059D84
    W32(c.esi + 0x20u, 0xFFFFFFFFu);  // 00059D7D mov dword ptr [esi+0x20], 0xFFFFFFFF
loc_00059D84:
    c.eax = 0u;  // 00059D84 xor eax, eax
    goto loc_00059D96;  // 00059D86 jmp 0x00059D96
loc_00059D88:
    c.ecx = R32(0x8A0C24u);  // 00059D88 mov ecx, [0x008A0C24]
    c.eax = 0xFFFFFFFEu;  // 00059D8E mov eax, 0xFFFFFFFE
loc_00059D93:
    W32(c.edi + 0x18u, c.ecx);  // 00059D93 mov [edi+0x18], ecx
loc_00059D96:
    c.ecx = R32(c.esp + 0x18u);  // 00059D96 mov ecx, [esp+0x18]
    if (R32(c.esi + 0x7Cu) != c.ecx) {  // 00059D9D jz 0x00059DD0
        W32(c.esi + 0x7Cu, c.ecx);  // 00059D9F mov [esi+0x7C], ecx
        c.edx = uint32_t(R16(c.ebp + 0x7BB292u));  // 00059DA2 movzx edx, word ptr [ebp+0x7BB292]
        W32(c.esi + 0x78u, c.edx);  // 00059DA9 mov [esi+0x78], edx
        c.ecx = uint32_t(R16(c.ebp + 0x7BB290u));  // 00059DAC movzx ecx, word ptr [ebp+0x7BB290]
        W32(c.esi + 0x84u, c.ecx);  // 00059DB3 mov [esi+0x84], ecx
        c.edx = uint32_t(R16(c.ebp + 0x7BB294u));  // 00059DB9 movzx edx, word ptr [ebp+0x7BB294]
        W32(c.esi + 0x88u, c.edx);  // 00059DC0 mov [esi+0x88], edx
        c.ecx = uint32_t(R16(c.ebp + 0x7BB296u));  // 00059DC6 movzx ecx, word ptr [ebp+0x7BB296]
        W32(c.esi + 0x74u, c.ecx);  // 00059DCD mov [esi+0x74], ecx
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00059DD0 mov edx, [esp+0x1C]
    c.ebp = Pop(c);  // 00059DD4 pop ebp
    c.ebx = Pop(c);  // 00059DD5 pop ebx
    c.edi = Pop(c);  // 00059DD6 pop edi
    W32(c.esi + 0x80u, c.edx);  // 00059DD7 mov [esi+0x80], edx
    c.esi = Pop(c);  // 00059DDD pop esi
    return Ret(c);  // 00059DDE ret
loc_00059DDF:
    c.edi = Pop(c);  // 00059DDF pop edi
    c.eax = 0xFFFFFFFEu;  // 00059DE0 mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 00059DE5 pop esi
    return Ret(c);  // 00059DE6 ret
}

// Func_0005C080 (0005C080): not in the symbol list
void Func_0005C080(X86Context& c) {
    c.eax = 0u;  // 0005C080 xor eax, eax
    Push(c, c.esi);  // 0005C082 push esi
loc_0005C083:
    c.esi = c.ecx;  // 0005C083 mov esi, ecx
    c.esi = c.esi & 0x1u;  // 0005C085 and esi, 0x01
    c.eax = c.eax | c.esi;  // 0005C088 or eax, esi
    c.ecx = c.ecx >> 1u;  // 0005C08A shr ecx, 0x01
    c.eax = c.eax << 1u;  // 0005C08C shl eax, 0x01
    c.edx = c.edx - 1u;  // 0005C08E dec edx
    if (int32_t(c.edx) > 0) goto loc_0005C083;  // 0005C091 jnle 0x0005C083
    c.eax = c.eax >> 1u;  // 0005C093 shr eax, 0x01
    c.esi = Pop(c);  // 0005C095 pop esi
    return Ret(c);  // 0005C096 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00057E40) { decomp::exact::Func_00057E40(ctx); }
DECOMP_FUNC(00058420) { decomp::exact::Func_00058420(ctx); }
DECOMP_FUNC(000584B0) { decomp::exact::Func_000584B0(ctx); }
DECOMP_FUNC(00058580) { decomp::exact::Func_00058580(ctx); }
DECOMP_FUNC(000586F0) { decomp::exact::Func_000586F0(ctx); }
DECOMP_FUNC(00058BD0) { decomp::exact::Func_00058BD0(ctx); }
DECOMP_FUNC(00058D80) { decomp::exact::Func_00058D80(ctx); }
DECOMP_FUNC(00059B70) { decomp::exact::Func_00059B70(ctx); }
DECOMP_FUNC(0005C080) { decomp::exact::Func_0005C080(ctx); }
