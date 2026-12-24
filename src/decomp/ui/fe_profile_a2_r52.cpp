// ui / fe_profile, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// FE_SetupKeyboardScreen (0030D530): the front end's on screen keyboard: its 40 keys found and shown, and each key's neighbours up, down, left and right filled in for the pad
void FE_SetupKeyboardScreen(X86Context& c) {
    Push(c, c.ecx);  // 0030D530 push ecx
    c.eax = R32(c.esi + 0x38u);  // 0030D531 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_0030DA59;  // 0030D536 jz 0x0030DA59
    c.ecx = R32(c.esi + 0x44u);  // 0030D53C mov ecx, [esi+0x44]
    Push(c, c.ebx);  // 0030D53F push ebx
    Push(c, c.ebp);  // 0030D540 push ebp
    Push(c, c.edi);  // 0030D541 push edi
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0030D542 mov byte ptr [esp+0x0F], 0x00
    c.eax = R32(c.ecx);  // 0030D547 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0030D549 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030D551);  // 0030D54E call [eax+0x7C]
    c.edi = c.esi + 0x48u;  // 0030D551 lea edi, [esi+0x48]
    c.ebx = 0x27u;  // 0030D554 mov ebx, 0x27
    c.esp = c.esp;  // 0030D559 lea esp, [esp]
loc_0030D560:
    c.ecx = R32(c.edi);  // 0030D560 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 0030D562 mov edx, [ecx]
    Push(c, 0x0u);  // 0030D564 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D569);  // 0030D566 call [edx+0x7C]
    c.edi = c.edi + 0x4u;  // 0030D569 add edi, 0x04
    c.ebx = c.ebx - 1u;  // 0030D56C dec ebx
    if (c.ebx != 0) goto loc_0030D560;  // 0030D56D jnz 0x0030D560
    c.ecx = R32(c.esi + 0x184u);  // 0030D56F mov ecx, [esi+0x184]
    c.eax = R32(c.ecx);  // 0030D575 mov eax, [ecx]
    Push(c, 0x0u);  // 0030D577 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030D57C);  // 0030D579 call [eax+0x7C]
    c.ecx = R32(c.esi + 0x188u);  // 0030D57C mov ecx, [esi+0x188]
    c.edx = R32(c.ecx);  // 0030D582 mov edx, [ecx]
    Push(c, 0x0u);  // 0030D584 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D589);  // 0030D586 call [edx+0x7C]
    c.ecx = R32(c.esi + 0x18Cu);  // 0030D589 mov ecx, [esi+0x18C]
    c.eax = R32(c.ecx);  // 0030D58F mov eax, [ecx]
    Push(c, 0x0u);  // 0030D591 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030D596);  // 0030D593 call [eax+0x7C]
    c.ecx = R32(c.esi + 0x190u);  // 0030D596 mov ecx, [esi+0x190]
    c.edx = R32(c.ecx);  // 0030D59C mov edx, [ecx]
    Push(c, 0x0u);  // 0030D59E push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D5A3);  // 0030D5A0 call [edx+0x7C]
    c.ebx = 0u;  // 0030D5A3 xor ebx, ebx
    c.edi = c.esi + 0xE4u;  // 0030D5A5 lea edi, [esi+0xE4]
    goto loc_0030D5B0;  // 0030D5AB jmp 0x0030D5B0
loc_0030D5B0:
    c.edx = R32(c.esi);  // 0030D5B0 mov edx, [esi]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0030D5B2 mov al, bl
    SetLow8(c.eax, (c.eax & 0xFF) + 0x30u);  // 0030D5B4 add al, 0x30
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 0030D5B6 mov byte ptr [esp+0x0E], al
    c.eax = R32(c.edi);  // 0030D5BA mov eax, [edi]
    Push(c, 0x0u);  // 0030D5BC push 0x00
    Push(c, c.eax);  // 0030D5BE push eax
    Push(c, c.ebx);  // 0030D5BF push ebx
    c.ecx = c.esi;  // 0030D5C0 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0030D5C5);  // 0030D5C2 call [edx+0x04]
    c.ecx = R32(c.esi + 0x4u);  // 0030D5C5 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 0030D5C8 mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 0030D5CB mov edx, [ecx]
    c.eax = c.esp + 0xEu;  // 0030D5CD lea eax, [esp+0x0E]
    Push(c, c.eax);  // 0030D5D1 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x0030D5D5);  // 0030D5D2 call [edx+0x30]
    c.ebx = c.ebx + 1u;  // 0030D5D5 inc ebx
    c.edi = c.edi + 0x4u;  // 0030D5D6 add edi, 0x04
    if (int32_t(c.ebx) <= int32_t(0x9u)) goto loc_0030D5B0;  // 0030D5DC jle 0x0030D5B0
    c.ebx = 0xAu;  // 0030D5DE mov ebx, 0x0A
    c.edi = c.esi + 0x10Cu;  // 0030D5E3 lea edi, [esi+0x10C]
    c.esp = c.esp;  // 0030D5E9 lea esp, [esp]
loc_0030D5F0:
    c.edx = R32(c.esi);  // 0030D5F0 mov edx, [esi]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 0030D5F2 mov cl, bl
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);  // 0030D5F4 add cl, 0x57
    W8(c.esp + 0xEu, uint8_t((c.ecx & 0xFF)));  // 0030D5F7 mov byte ptr [esp+0x0E], cl
    c.eax = R32(c.edi);  // 0030D5FB mov eax, [edi]
    Push(c, 0x0u);  // 0030D5FD push 0x00
    Push(c, c.eax);  // 0030D5FF push eax
    Push(c, c.ebx);  // 0030D600 push ebx
    c.ecx = c.esi;  // 0030D601 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0030D606);  // 0030D603 call [edx+0x04]
    c.ecx = R32(c.esi + 0x4u);  // 0030D606 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 0030D609 mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 0030D60C mov edx, [ecx]
    c.eax = c.esp + 0xEu;  // 0030D60E lea eax, [esp+0x0E]
    Push(c, c.eax);  // 0030D612 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x0030D616);  // 0030D613 call [edx+0x30]
    c.ebx = c.ebx + 1u;  // 0030D616 inc ebx
    c.edi = c.edi + 0x4u;  // 0030D617 add edi, 0x04
    if (int32_t(c.ebx) <= int32_t(0x23u)) goto loc_0030D5F0;  // 0030D61D jle 0x0030D5F0
    c.eax = R32(c.esi + 0x174u);  // 0030D61F mov eax, [esi+0x174]
    c.edx = R32(c.esi);  // 0030D625 mov edx, [esi]
    Push(c, 0x0u);  // 0030D627 push 0x00
    Push(c, c.eax);  // 0030D629 push eax
    Push(c, 0x24u);  // 0030D62A push 0x24
    c.ecx = c.esi;  // 0030D62C mov ecx, esi
    W8(c.esi + 0x1A8u, uint8_t(0x0u));  // 0030D62E mov byte ptr [esi+0x1A8], 0x00
    CallAt(c, R32(c.edx + 0x4u), 0x0030D638);  // 0030D635 call [edx+0x04]
    c.eax = R32(c.esi + 0x178u);  // 0030D638 mov eax, [esi+0x178]
    c.edx = R32(c.esi);  // 0030D63E mov edx, [esi]
    Push(c, 0x0u);  // 0030D640 push 0x00
    Push(c, c.eax);  // 0030D642 push eax
    c.edi = 0x25u;  // 0030D643 mov edi, 0x25
    Push(c, c.edi);  // 0030D648 push edi
    c.ecx = c.esi;  // 0030D649 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0030D64E);  // 0030D64B call [edx+0x04]
    c.eax = R32(c.esi + 0x17Cu);  // 0030D64E mov eax, [esi+0x17C]
    c.edx = R32(c.esi);  // 0030D654 mov edx, [esi]
    Push(c, 0x0u);  // 0030D656 push 0x00
    Push(c, c.eax);  // 0030D658 push eax
    Push(c, 0x26u);  // 0030D659 push 0x26
    c.ecx = c.esi;  // 0030D65B mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0030D660);  // 0030D65D call [edx+0x04]
    c.eax = R32(c.esi + 0x180u);  // 0030D660 mov eax, [esi+0x180]
    c.edx = R32(c.esi);  // 0030D666 mov edx, [esi]
    Push(c, 0x0u);  // 0030D668 push 0x00
    Push(c, c.eax);  // 0030D66A push eax
    Push(c, 0x27u);  // 0030D66B push 0x27
    c.ecx = c.esi;  // 0030D66D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0030D672);  // 0030D66F call [edx+0x04]
    c.ecx = R32(c.esi + 0x4u);  // 0030D672 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x90u);  // 0030D675 mov ecx, [ecx+0x90]
    c.edx = R32(c.ecx);  // 0030D67B mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0030D67D push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0030D685);  // 0030D682 call [edx+0x34]
    c.eax = R32(c.esi + 0x4u);  // 0030D685 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x94u);  // 0030D688 mov ecx, [eax+0x94]
    c.edx = R32(c.ecx);  // 0030D68E mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0030D690 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0030D698);  // 0030D695 call [edx+0x34]
    c.eax = R32(c.esi + 0x4u);  // 0030D698 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x98u);  // 0030D69B mov ecx, [eax+0x98]
    c.edx = R32(c.ecx);  // 0030D6A1 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0030D6A3 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0030D6AB);  // 0030D6A8 call [edx+0x34]
    c.eax = R32(c.esi + 0x4u);  // 0030D6AB mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x9Cu);  // 0030D6AE mov ecx, [eax+0x9C]
    c.edx = R32(c.ecx);  // 0030D6B4 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0030D6B6 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0030D6BE);  // 0030D6BB call [edx+0x34]
    c.eax = R32(c.esi);  // 0030D6BE mov eax, [esi]
    Push(c, 0x3F4CCCCDu);  // 0030D6C0 push 0x3F4CCCCD
    c.ecx = c.esi;  // 0030D6C5 mov ecx, esi
    CallAt(c, R32(c.eax + 0x98u), 0x0030D6CD);  // 0030D6C7 call [eax+0x98]
    c.eax = 0u;  // 0030D6CD xor eax, eax
    c.edx = 0x12u;  // 0030D6CF mov edx, 0x12
    c.ecx = 0x1Bu;  // 0030D6D4 mov ecx, 0x1B
    c.esp = c.esp;  // 0030D6D9 lea esp, [esp]
loc_0030D6E0:
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030D6E3 jl 0x0030D6EA
        if (int32_t(c.eax) <= int32_t(0x9u)) goto loc_0030D70E;  // 0030D6E8 jle 0x0030D70E
    }
    if (int32_t(c.eax) >= int32_t(0xBu)) {  // 0030D6ED jl 0x0030D6F3
        if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_0030D70E;  // 0030D6F1 jle 0x0030D70E
    }
    if (int32_t(c.eax) >= int32_t(0x14u)) {  // 0030D6F6 jl 0x0030D6FC
        if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_0030D70E;  // 0030D6FA jle 0x0030D70E
    }
    if (int32_t(c.eax) < int32_t(0x1Du)) goto loc_0030D79C;  // 0030D6FF jl 0x0030D79C
    if (int32_t(c.eax) > int32_t(0x23u)) goto loc_0030D79C;  // 0030D708 jnle 0x0030D79C
loc_0030D70E:
    c.ebp = R32(c.esi + 0x4u);  // 0030D70E mov ebp, [esi+0x04]
    c.ebp = R32(c.ebp + c.eax * 4);  // 0030D711 mov ebp, [ebp+eax*4]
    c.ebx = c.eax - 0x1u;  // 0030D715 lea ebx, [eax-0x01]
    W16(c.ebp + 0xCu, uint16_t((c.ebx & 0xFFFF)));  // 0030D718 mov word ptr [ebp+0x0C], bx
loc_0030D71C:
    if (int32_t(c.eax) >= 0) {  // 0030D71E jl 0x0030D725
        if (int32_t(c.eax) <= int32_t(0x8u)) goto loc_0030D74B;  // 0030D723 jle 0x0030D74B
    }
    if (int32_t(c.eax) >= int32_t(0xAu)) {  // 0030D728 jl 0x0030D72F
        if (int32_t(c.eax) <= int32_t(0x11u)) goto loc_0030D74B;  // 0030D72D jle 0x0030D74B
    }
    if (int32_t(c.eax) >= int32_t(0x13u)) {  // 0030D732 jl 0x0030D739
        if (int32_t(c.eax) <= int32_t(0x1Au)) goto loc_0030D74B;  // 0030D737 jle 0x0030D74B
    }
    if (int32_t(c.eax) < int32_t(0x1Cu)) goto loc_0030D81F;  // 0030D73C jl 0x0030D81F
    if (int32_t(c.eax) > int32_t(0x22u)) goto loc_0030D81F;  // 0030D745 jnle 0x0030D81F
loc_0030D74B:
    c.ebp = R32(c.esi + 0x4u);  // 0030D74B mov ebp, [esi+0x04]
    c.ebp = R32(c.ebp + c.eax * 4);  // 0030D74E mov ebp, [ebp+eax*4]
    c.ebx = c.eax + 0x1u;  // 0030D752 lea ebx, [eax+0x01]
    W16(c.ebp + 0xEu, uint16_t((c.ebx & 0xFFFF)));  // 0030D755 mov word ptr [ebp+0x0E], bx
loc_0030D759:
    if (int32_t(c.eax) < int32_t(0xAu)) goto loc_0030D8B6;  // 0030D75C jl 0x0030D8B6
    if (int32_t(c.eax) > int32_t(c.edx)) goto loc_0030D8B6;  // 0030D764 jnle 0x0030D8B6
    c.ebx = c.eax - 0xAu;  // 0030D76A lea ebx, [eax-0x0A]
loc_0030D76D:
    c.ebp = R32(c.esi + 0x4u);  // 0030D76D mov ebp, [esi+0x04]
    c.ebp = R32(c.ebp + c.eax * 4);  // 0030D770 mov ebp, [ebp+eax*4]
    W16(c.ebp + 0x8u, uint16_t((c.ebx & 0xFFFF)));  // 0030D774 mov word ptr [ebp+0x08], bx
loc_0030D778:
    if (int32_t(c.eax) < 0) goto loc_0030D927;  // 0030D77A jl 0x0030D927
    if (int32_t(c.eax) > int32_t(0x8u)) goto loc_0030D927;  // 0030D783 jnle 0x0030D927
    c.ebp = R32(c.esi + 0x4u);  // 0030D789 mov ebp, [esi+0x04]
    c.ebp = R32(c.ebp + c.eax * 4);  // 0030D78C mov ebp, [ebp+eax*4]
    c.ebx = c.eax + 0xAu;  // 0030D790 lea ebx, [eax+0x0A]
    W16(c.ebp + 0xAu, uint16_t((c.ebx & 0xFFFF)));  // 0030D793 mov word ptr [ebp+0x0A], bx
    goto loc_0030D98E;  // 0030D797 jmp 0x0030D98E
loc_0030D79C:
    if (c.eax == 0x13u) {  // 0030D79F jnz 0x0030D7AF
        c.ebx = R32(c.esi + 0x4u);  // 0030D7A1 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x4Cu);  // 0030D7A4 mov ebx, [ebx+0x4C]
        W16(c.ebx + 0xCu, uint16_t(0x24u));  // 0030D7A7 mov word ptr [ebx+0x0C], 0x24
        goto loc_0030D74B;  // 0030D7AD jmp 0x0030D74B
    }
    if (c.eax == 0x1Cu) {  // 0030D7B2 jnz 0x0030D7C0
        c.ebx = R32(c.esi + 0x4u);  // 0030D7B4 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x70u);  // 0030D7B7 mov ebx, [ebx+0x70]
        W16(c.ebx + 0xCu, uint16_t((c.edi & 0xFFFF)));  // 0030D7BA mov word ptr [ebx+0x0C], di
        goto loc_0030D74B;  // 0030D7BE jmp 0x0030D74B
    }
    if (c.eax == 0x26u) {  // 0030D7C3 jnz 0x0030D7F5
        c.ebx = R32(c.esi + 0x4u);  // 0030D7C5 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x98u);  // 0030D7C8 mov ebx, [ebx+0x98]
        W16(c.ebx + 0xCu, uint16_t((c.edi & 0xFFFF)));  // 0030D7CE mov word ptr [ebx+0x0C], di
        c.ebx = R32(c.esi + 0x4u);  // 0030D7D2 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x98u);  // 0030D7D5 mov ebx, [ebx+0x98]
        W16(c.ebx + 0xEu, uint16_t(0x27u));  // 0030D7DB mov word ptr [ebx+0x0E], 0x27
        c.ebx = R32(c.esi + 0x4u);  // 0030D7E1 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x98u);  // 0030D7E4 mov ebx, [ebx+0x98]
        W16(c.ebx + 0x8u, uint16_t(0x1Fu));  // 0030D7EA mov word ptr [ebx+0x08], 0x1F
        goto loc_0030D98E;  // 0030D7F0 jmp 0x0030D98E
    }
    if (c.eax != 0x27u) goto loc_0030D71C;  // 0030D7F8 jnz 0x0030D71C
    c.ebx = R32(c.esi + 0x4u);  // 0030D7FE mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + 0x9Cu);  // 0030D801 mov ebx, [ebx+0x9C]
    W16(c.ebx + 0xCu, uint16_t(0x23u));  // 0030D807 mov word ptr [ebx+0x0C], 0x23
    c.ebx = R32(c.esi + 0x4u);  // 0030D80D mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + 0x9Cu);  // 0030D810 mov ebx, [ebx+0x9C]
    W16(c.ebx + 0x8u, uint16_t((c.ecx & 0xFFFF)));  // 0030D816 mov word ptr [ebx+0x08], cx
    goto loc_0030D98E;  // 0030D81A jmp 0x0030D98E
loc_0030D81F:
    if (c.eax == 0x23u) {  // 0030D822 jnz 0x0030D83B
        c.ebx = R32(c.esi + 0x4u);  // 0030D824 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x8Cu);  // 0030D827 mov ebx, [ebx+0x8C]
        W16(c.ebx + 0xEu, uint16_t(0x27u));  // 0030D82D mov word ptr [ebx+0x0E], 0x27
        c.ebx = c.eax - 0x9u;  // 0030D833 lea ebx, [eax-0x09]
        goto loc_0030D76D;  // 0030D836 jmp 0x0030D76D
    }
    if (c.eax == 0x24u) {  // 0030D83E jnz 0x0030D863
        c.ebx = R32(c.esi + 0x4u);  // 0030D840 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x90u);  // 0030D843 mov ebx, [ebx+0x90]
        W16(c.ebx + 0xEu, uint16_t(0x13u));  // 0030D849 mov word ptr [ebx+0x0E], 0x13
        c.ebx = R32(c.esi + 0x4u);  // 0030D84F mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x90u);  // 0030D852 mov ebx, [ebx+0x90]
        W16(c.ebx + 0x8u, uint16_t(0xAu));  // 0030D858 mov word ptr [ebx+0x08], 0x0A
        goto loc_0030D981;  // 0030D85E jmp 0x0030D981
    }
    if (c.eax == c.edi) {  // 0030D865 jnz 0x0030D88A
        c.ebx = R32(c.esi + 0x4u);  // 0030D867 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x94u);  // 0030D86A mov ebx, [ebx+0x94]
        W16(c.ebx + 0xEu, uint16_t(0x1Cu));  // 0030D870 mov word ptr [ebx+0x0E], 0x1C
        c.ebx = R32(c.esi + 0x4u);  // 0030D876 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x94u);  // 0030D879 mov ebx, [ebx+0x94]
        W16(c.ebx + 0x8u, uint16_t(0x24u));  // 0030D87F mov word ptr [ebx+0x08], 0x24
        goto loc_0030D98E;  // 0030D885 jmp 0x0030D98E
    }
    if (c.eax != 0x26u) goto loc_0030D759;  // 0030D88D jnz 0x0030D759
    c.ebx = R32(c.esi + 0x4u);  // 0030D893 mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + 0x98u);  // 0030D896 mov ebx, [ebx+0x98]
    W16(c.ebx + 0xEu, uint16_t(0x27u));  // 0030D89C mov word ptr [ebx+0x0E], 0x27
    c.ebx = R32(c.esi + 0x4u);  // 0030D8A2 mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + 0x98u);  // 0030D8A5 mov ebx, [ebx+0x98]
    W16(c.ebx + 0x8u, uint16_t(0x1Fu));  // 0030D8AB mov word ptr [ebx+0x08], 0x1F
    goto loc_0030D98E;  // 0030D8B1 jmp 0x0030D98E
loc_0030D8B6:
    if (int32_t(c.eax) < int32_t(0x13u)) goto loc_0030D8C8;  // 0030D8B9 jl 0x0030D8C8
    if (int32_t(c.eax) > int32_t(0x23u)) goto loc_0030D8C8;  // 0030D8BE jnle 0x0030D8C8
    c.ebx = c.eax - 0x9u;  // 0030D8C0 lea ebx, [eax-0x09]
    goto loc_0030D76D;  // 0030D8C3 jmp 0x0030D76D
loc_0030D8C8:
    if (c.eax == 0x24u) {  // 0030D8CB jnz 0x0030D8E1
        c.ebx = R32(c.esi + 0x4u);  // 0030D8CD mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x90u);  // 0030D8D0 mov ebx, [ebx+0x90]
        W16(c.ebx + 0x8u, uint16_t(0xAu));  // 0030D8D6 mov word ptr [ebx+0x08], 0x0A
        goto loc_0030D981;  // 0030D8DC jmp 0x0030D981
    }
    if (c.eax == c.edi) {  // 0030D8E3 jnz 0x0030D8F9
        c.ebx = R32(c.esi + 0x4u);  // 0030D8E5 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x94u);  // 0030D8E8 mov ebx, [ebx+0x94]
        W16(c.ebx + 0x8u, uint16_t(0x24u));  // 0030D8EE mov word ptr [ebx+0x08], 0x24
        goto loc_0030D98E;  // 0030D8F4 jmp 0x0030D98E
    }
    if (c.eax == 0x26u) {  // 0030D8FC jnz 0x0030D90F
        c.ebx = R32(c.esi + 0x4u);  // 0030D8FE mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x98u);  // 0030D901 mov ebx, [ebx+0x98]
        W16(c.ebx + 0x8u, uint16_t(0x1Fu));  // 0030D907 mov word ptr [ebx+0x08], 0x1F
        goto loc_0030D98E;  // 0030D90D jmp 0x0030D98E
    }
    if (c.eax != 0x27u) goto loc_0030D778;  // 0030D912 jnz 0x0030D778
    c.ebx = R32(c.esi + 0x4u);  // 0030D918 mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + 0x9Cu);  // 0030D91B mov ebx, [ebx+0x9C]
    W16(c.ebx + 0x8u, uint16_t((c.ecx & 0xFFFF)));  // 0030D921 mov word ptr [ebx+0x08], cx
    goto loc_0030D98E;  // 0030D925 jmp 0x0030D98E
loc_0030D927:
    if (c.eax == 0x9u) {  // 0030D92A jnz 0x0030D938
        c.ebx = R32(c.esi + 0x4u);  // 0030D92C mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x24u);  // 0030D92F mov ebx, [ebx+0x24]
        W16(c.ebx + 0xAu, uint16_t((c.edx & 0xFFFF)));  // 0030D932 mov word ptr [ebx+0x0A], dx
        goto loc_0030D98E;  // 0030D936 jmp 0x0030D98E
    }
    if (int32_t(c.eax) < int32_t(0xAu)) goto loc_0030D952;  // 0030D93B jl 0x0030D952
    if (int32_t(c.eax) > int32_t(0x1Au)) goto loc_0030D952;  // 0030D940 jnle 0x0030D952
    c.ebp = R32(c.esi + 0x4u);  // 0030D942 mov ebp, [esi+0x04]
    c.ebp = R32(c.ebp + c.eax * 4);  // 0030D945 mov ebp, [ebp+eax*4]
    c.ebx = c.eax + 0x9u;  // 0030D949 lea ebx, [eax+0x09]
    W16(c.ebp + 0xAu, uint16_t((c.ebx & 0xFFFF)));  // 0030D94C mov word ptr [ebp+0x0A], bx
    goto loc_0030D98E;  // 0030D950 jmp 0x0030D98E
loc_0030D952:
    if (c.eax == c.ecx) {  // 0030D954 jnz 0x0030D964
        c.ebx = R32(c.esi + 0x4u);  // 0030D956 mov ebx, [esi+0x04]
        c.ebx = R32(c.ebx + 0x6Cu);  // 0030D959 mov ebx, [ebx+0x6C]
        W16(c.ebx + 0xAu, uint16_t(0x27u));  // 0030D95C mov word ptr [ebx+0x0A], 0x27
        goto loc_0030D98E;  // 0030D962 jmp 0x0030D98E
    }
    if (int32_t(c.eax) < int32_t(0x1Cu)) goto loc_0030D97C;  // 0030D967 jl 0x0030D97C
    if (int32_t(c.eax) > int32_t(0x23u)) goto loc_0030D97C;  // 0030D96C jnle 0x0030D97C
    c.ebx = R32(c.esi + 0x4u);  // 0030D96E mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + c.eax * 4);  // 0030D971 mov ebx, [ebx+eax*4]
    W16(c.ebx + 0xAu, uint16_t(0x26u));  // 0030D974 mov word ptr [ebx+0x0A], 0x26
    goto loc_0030D98E;  // 0030D97A jmp 0x0030D98E
loc_0030D97C:
    if (c.eax != 0x24u) goto loc_0030D98E;  // 0030D97F jnz 0x0030D98E
loc_0030D981:
    c.ebx = R32(c.esi + 0x4u);  // 0030D981 mov ebx, [esi+0x04]
    c.ebx = R32(c.ebx + 0x90u);  // 0030D984 mov ebx, [ebx+0x90]
    W16(c.ebx + 0xAu, uint16_t((c.edi & 0xFFFF)));  // 0030D98A mov word ptr [ebx+0x0A], di
loc_0030D98E:
    c.eax = c.eax + 1u;  // 0030D98E inc eax
    if (int32_t(c.eax) < int32_t(0x28u)) goto loc_0030D6E0;  // 0030D992 jl 0x0030D6E0
    c.eax = R32(c.esi + 0x4u);  // 0030D998 mov eax, [esi+0x04]
    c.eax = R32(c.eax);  // 0030D99B mov eax, [eax]
    W16(c.eax + 0xCu, uint16_t(0x9u));  // 0030D99D mov word ptr [eax+0x0C], 0x09
    c.eax = R32(c.esi + 0x4u);  // 0030D9A3 mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x24u);  // 0030D9A6 mov eax, [eax+0x24]
    W16(c.eax + 0xEu, uint16_t(0x0u));  // 0030D9A9 mov word ptr [eax+0x0E], 0x00
    c.eax = R32(c.esi + 0x4u);  // 0030D9AF mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x28u);  // 0030D9B2 mov eax, [eax+0x28]
    W16(c.eax + 0xCu, uint16_t((c.edx & 0xFFFF)));  // 0030D9B5 mov word ptr [eax+0x0C], dx
    c.edx = R32(c.esi + 0x4u);  // 0030D9B9 mov edx, [esi+0x04]
    c.eax = R32(c.edx + 0x48u);  // 0030D9BC mov eax, [edx+0x48]
    W16(c.eax + 0xEu, uint16_t(0xAu));  // 0030D9BF mov word ptr [eax+0x0E], 0x0A
    c.edx = R32(c.esi + 0x4u);  // 0030D9C5 mov edx, [esi+0x04]
    c.eax = R32(c.edx + 0x90u);  // 0030D9C8 mov eax, [edx+0x90]
    W16(c.eax + 0xCu, uint16_t((c.ecx & 0xFFFF)));  // 0030D9CE mov word ptr [eax+0x0C], cx
    c.ecx = R32(c.esi + 0x4u);  // 0030D9D2 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x6Cu);  // 0030D9D5 mov edx, [ecx+0x6C]
    W16(c.edx + 0xEu, uint16_t(0x24u));  // 0030D9D8 mov word ptr [edx+0x0E], 0x24
    c.eax = R32(c.esi + 0x4u);  // 0030D9DE mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x94u);  // 0030D9E1 mov ecx, [eax+0x94]
    W16(c.ecx + 0xCu, uint16_t(0x27u));  // 0030D9E7 mov word ptr [ecx+0x0C], 0x27
    c.edx = R32(c.esi + 0x4u);  // 0030D9ED mov edx, [esi+0x04]
    c.eax = R32(c.edx + 0x9Cu);  // 0030D9F0 mov eax, [edx+0x9C]
    W16(c.eax + 0xEu, uint16_t((c.edi & 0xFFFF)));  // 0030D9F6 mov word ptr [eax+0x0E], di
    c.ebx = R32(c.esi + 0x1ACu);  // 0030D9FA mov ebx, [esi+0x1AC]
    c.ecx = R32(c.esi + 0x4u);  // 0030DA00 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x98u);  // 0030DA03 mov ecx, [ecx+0x98]
    c.edx = R32(c.ecx);  // 0030DA09 mov edx, [ecx]
    SetLow8(c.eax, (c.ebx == 0) ? 1u : 0u);  // 0030DA0D setz al
    Push(c, c.eax);  // 0030DA10 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0030DA14);  // 0030DA11 call [edx+0x20]
    c.eax = R32(c.esi + 0x1ACu);  // 0030DA14 mov eax, [esi+0x1AC]
    c.ecx = R32(c.esi + 0x4u);  // 0030DA1A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x90u);  // 0030DA1D mov ecx, [ecx+0x90]
    c.edx = R32(c.ecx);  // 0030DA23 mov edx, [ecx]
    SetLow8(c.eax, (c.eax == 0) ? 1u : 0u);  // 0030DA27 setz al
    Push(c, c.eax);  // 0030DA2A push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0030DA2E);  // 0030DA2B call [edx+0x20]
    c.ebx = R32(c.esi + 0x1ACu);  // 0030DA2E mov ebx, [esi+0x1AC]
    c.ecx = R32(c.esi + 0x4u);  // 0030DA34 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x9Cu);  // 0030DA37 mov ecx, [ecx+0x9C]
    c.edx = R32(c.ecx);  // 0030DA3D mov edx, [ecx]
    SetLow8(c.eax, (c.ebx == 0) ? 1u : 0u);  // 0030DA41 setz al
    Push(c, c.eax);  // 0030DA44 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0030DA48);  // 0030DA45 call [edx+0x20]
    c.edx = R32(c.esi);  // 0030DA48 mov edx, [esi]
    Push(c, 0x1u);  // 0030DA4A push 0x01
    Push(c, 0xAu);  // 0030DA4C push 0x0A
    c.ecx = c.esi;  // 0030DA4E mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x0030DA56);  // 0030DA50 call [edx+0x88]
    c.edi = Pop(c);  // 0030DA56 pop edi
    c.ebp = Pop(c);  // 0030DA57 pop ebp
    c.ebx = Pop(c);  // 0030DA58 pop ebx
loc_0030DA59:
    c.ecx = Pop(c);  // 0030DA59 pop ecx
    return Ret(c);  // 0030DA5A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030D530) { decomp::FE_SetupKeyboardScreen(ctx); }
