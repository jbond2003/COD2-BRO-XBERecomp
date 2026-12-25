// qcommon / qcommon_core, agent 1 round 87: the zone allocator's malloc
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Heap_Malloc (00043500): the zone allocator's malloc, as Doug Lea's: (stack the size; the current heap, Heap_GetCurrent) a block from the fast bins, the small bins, the unsorted list sorted into its bins on the way, the large bins or the first set bit of the bin map, split when the rest is big enough to be a block, then from the top block; the fast bins merged first when that may help (Heap_Consolidate), and the system asked last (Heap_SysAlloc); 0 and errno 12 for a size too large
void Heap_Malloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00043500 sub esp, 0x08
    Push(c, c.ebp);  // 00043503 push ebp
    CallAt(c, 0x00042860, 0x00043509);  // 00043504 call 0x00042860
    c.ebp = c.eax;  // 00043509 mov ebp, eax
    c.eax = R32(c.esp + 0x10u);  // 0004350B mov eax, [esp+0x10]
    if (c.eax >= 0xFFFFFFE0u) {  // 00043512 jb 0x00043526
        CallAt(c, 0x001F0AC5, 0x00043519);  // 00043514 call 0x001F0AC5
        W32(c.eax, 0xCu);  // 00043519 mov dword ptr [eax], 0x0C
        c.eax = 0u;  // 0004351F xor eax, eax
        c.ebp = Pop(c);  // 00043521 pop ebp
        c.esp = c.esp + 0x8u;  // 00043522 add esp, 0x08
        return Ret(c);  // 00043525 ret
    }
    c.eax = c.eax + 0xBu;  // 00043526 add eax, 0x0B
    ua = c.eax; ub = 0x10u;
    Push(c, c.esi);  // 0004352C push esi
    if (ua < ub) {  // 0004352D jnb 0x0004353A
        c.esi = 0x10u;  // 0004352F mov esi, 0x10
        W32(c.esp + 0x8u, c.esi);  // 00043534 mov [esp+0x08], esi
        goto loc_00043543;  // 00043538 jmp 0x00043543
    }
    c.eax = c.eax & 0xFFFFFFF8u;  // 0004353A and eax, 0xFFFFFFF8
    W32(c.esp + 0x8u, c.eax);  // 0004353D mov [esp+0x08], eax
    c.esi = c.eax;  // 00043541 mov esi, eax
loc_00043543:
    c.edx = R32(c.ebp);  // 00043543 mov edx, [ebp]
    ua = c.esi; ub = c.edx;
    Push(c, c.ebx);  // 00043548 push ebx
    Push(c, c.edi);  // 00043549 push edi
    if (ua > ub) goto loc_0004356B;  // 0004354A jnbe 0x0004356B
    c.eax = c.esi;  // 0004354C mov eax, esi
    c.eax = c.eax >> 3u;  // 0004354E shr eax, 0x03
    c.ecx = c.ebp + c.eax * 4 - 0x4u;  // 00043551 lea ecx, [ebp+eax*4-0x04]
    c.eax = R32(c.ecx);  // 00043555 mov eax, [ecx]
    if (c.eax == 0) goto loc_0004356B;  // 00043559 jz 0x0004356B
    c.edx = R32(c.eax + 0x8u);  // 0004355B mov edx, [eax+0x08]
    c.edi = Pop(c);  // 0004355E pop edi
    c.ebx = Pop(c);  // 0004355F pop ebx
    c.esi = Pop(c);  // 00043560 pop esi
    W32(c.ecx, c.edx);  // 00043561 mov [ecx], edx
    c.eax = c.eax + 0x8u;  // 00043563 add eax, 0x08
    c.ebp = Pop(c);  // 00043566 pop ebp
    c.esp = c.esp + 0x8u;  // 00043567 add esp, 0x08
    return Ret(c);  // 0004356A ret
loc_0004356B:
    if (c.esi < 0x200u) {  // 00043571 jnb 0x000435BD
        c.edi = c.esi;  // 00043573 mov edi, esi
        c.edi = c.edi >> 3u;  // 00043575 shr edi, 0x03
        c.eax = R32(c.ebp + c.edi * 8 + 0x38u);  // 00043578 mov eax, [ebp+edi*8+0x38]
        c.ecx = c.ebp + c.edi * 8 + 0x2Cu;  // 0004357C lea ecx, [ebp+edi*8+0x2C]
        ua = c.eax; ub = c.ecx;
        W32(c.esp + 0x1Cu, c.edi);  // 00043582 mov [esp+0x1C], edi
        if (ua == ub) goto loc_00043636;  // 00043586 jz 0x00043636
        if (c.eax == 0) {  // 0004358E jnz 0x0004359E
            Push(c, c.ebp);  // 00043590 push ebp
            CallAt(c, 0x00042F00, 0x00043596);  // 00043591 call 0x00042F00
            c.esp = c.esp + 0x4u;  // 00043596 add esp, 0x04
            goto loc_00043636;  // 00043599 jmp 0x00043636
        }
        c.edi = R32(c.eax + c.esi * 1 + 0x4u);  // 0004359E mov edi, [eax+esi*1+0x04]
        c.edx = R32(c.eax + 0xCu);  // 000435A2 mov edx, [eax+0x0C]
        c.edi = c.edi | 0x1u;  // 000435A5 or edi, 0x01
        W32(c.eax + c.esi * 1 + 0x4u, c.edi);  // 000435A8 mov [eax+esi*1+0x04], edi
        c.edi = Pop(c);  // 000435AC pop edi
        c.ebx = Pop(c);  // 000435AD pop ebx
        c.esi = Pop(c);  // 000435AE pop esi
        W32(c.ecx + 0xCu, c.edx);  // 000435AF mov [ecx+0x0C], edx
        W32(c.edx + 0x8u, c.ecx);  // 000435B2 mov [edx+0x08], ecx
        c.eax = c.eax + 0x8u;  // 000435B5 add eax, 0x08
        c.ebp = Pop(c);  // 000435B8 pop ebp
        c.esp = c.esp + 0x8u;  // 000435B9 add esp, 0x08
        return Ret(c);  // 000435BC ret
    }
    c.eax = c.esi;  // 000435BD mov eax, esi
    c.eax = c.eax >> 6u;  // 000435BF shr eax, 0x06
    if (c.eax <= 0x20u) {  // 000435C5 jnbe 0x000435D0
        c.eax = c.eax + 0x38u;  // 000435C7 add eax, 0x38
        W32(c.esp + 0x1Cu, c.eax);  // 000435CA mov [esp+0x1C], eax
        goto loc_00043624;  // 000435CE jmp 0x00043624
    }
    c.eax = c.esi;  // 000435D0 mov eax, esi
    c.eax = c.eax >> 9u;  // 000435D2 shr eax, 0x09
    if (c.eax <= 0x14u) {  // 000435D8 jnbe 0x000435E3
        c.eax = c.eax + 0x5Bu;  // 000435DA add eax, 0x5B
        W32(c.esp + 0x1Cu, c.eax);  // 000435DD mov [esp+0x1C], eax
        goto loc_00043624;  // 000435E1 jmp 0x00043624
    }
    c.eax = c.esi;  // 000435E3 mov eax, esi
    c.eax = c.eax >> 12u;  // 000435E5 shr eax, 0x0C
    if (c.eax <= 0xAu) {  // 000435EB jnbe 0x000435F6
        c.eax = c.eax + 0x6Eu;  // 000435ED add eax, 0x6E
        W32(c.esp + 0x1Cu, c.eax);  // 000435F0 mov [esp+0x1C], eax
        goto loc_00043624;  // 000435F4 jmp 0x00043624
    }
    c.eax = c.esi;  // 000435F6 mov eax, esi
    c.eax = c.eax >> 15u;  // 000435F8 shr eax, 0x0F
    if (c.eax <= 0x4u) {  // 000435FE jnbe 0x00043609
        c.eax = c.eax + 0x77u;  // 00043600 add eax, 0x77
        W32(c.esp + 0x1Cu, c.eax);  // 00043603 mov [esp+0x1C], eax
        goto loc_00043624;  // 00043607 jmp 0x00043624
    }
    c.eax = c.esi;  // 00043609 mov eax, esi
    c.eax = c.eax >> 18u;  // 0004360B shr eax, 0x12
    if (c.eax <= 0x2u) {  // 00043611 jnbe 0x0004361C
        c.eax = c.eax + 0x7Cu;  // 00043613 add eax, 0x7C
        W32(c.esp + 0x1Cu, c.eax);  // 00043616 mov [esp+0x1C], eax
        goto loc_00043624;  // 0004361A jmp 0x00043624
    }
    W32(c.esp + 0x1Cu, 0x7Eu);  // 0004361C mov dword ptr [esp+0x1C], 0x7E
loc_00043624:
    if (((c.edx & 0xFF) & 0x1u) == 0) {  // 00043627 jnz 0x00043632
        Push(c, c.ebp);  // 00043629 push ebp
        CallAt(c, 0x00042F00, 0x0004362F);  // 0004362A call 0x00042F00
        c.esp = c.esp + 0x4u;  // 0004362F add esp, 0x04
    }
    c.edi = R32(c.esp + 0x1Cu);  // 00043632 mov edi, [esp+0x1C]
loc_00043636:
    c.ebx = c.ebp + 0x34u;  // 00043636 lea ebx, [ebp+0x34]
    W32(c.esp + 0x14u, c.ebx);  // 00043639 mov [esp+0x14], ebx
    // 0004363D lea ecx, [ecx] (filler)
loc_00043640:
    c.eax = R32(c.ebp + 0x40u);  // 00043640 mov eax, [ebp+0x40]
    if (c.eax == c.ebx) goto loc_0004375F;  // 00043645 jz 0x0004375F
    goto loc_00043650;  // 0004364B jmp 0x00043650
loc_00043650:
    c.edx = R32(c.eax + 0x4u);  // 00043650 mov edx, [eax+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 00043653 mov ecx, [eax+0x0C]
    c.edx = c.edx & 0xFFFFFFFCu;  // 00043656 and edx, 0xFFFFFFFC
    if (c.esi >= 0x200u) goto loc_00043675;  // 0004365F jnb 0x00043675
    if (c.ecx != c.ebx) goto loc_00043675;  // 00043663 jnz 0x00043675
    if (c.eax != R32(c.ebp + 0x30u)) goto loc_00043675;  // 00043668 jnz 0x00043675
    c.edi = c.esi + 0x10u;  // 0004366A lea edi, [esi+0x10]
    if (c.edx > c.edi) goto loc_0004383A;  // 0004366F jnbe 0x0004383A
loc_00043675:
    ua = c.edx; ub = c.esi;
    W32(c.ebp + 0x40u, c.ecx);  // 00043677 mov [ebp+0x40], ecx
    W32(c.ecx + 0x8u, c.ebx);  // 0004367A mov [ecx+0x08], ebx
    if (ua == ub) goto loc_0004386A;  // 0004367D jz 0x0004386A
    if (c.edx < 0x200u) {  // 00043689 jnb 0x0004369D
        c.edx = c.edx >> 3u;  // 0004368B shr edx, 0x03
        c.ecx = c.edx;  // 0004368E mov ecx, edx
        c.edi = R32(c.ebp + c.ecx * 8 + 0x34u);  // 00043690 mov edi, [ebp+ecx*8+0x34]
        c.esi = c.ebp + c.ecx * 8 + 0x2Cu;  // 00043694 lea esi, [ebp+ecx*8+0x2C]
        goto loc_0004371B;  // 00043698 jmp 0x0004371B
    }
    c.ecx = c.edx;  // 0004369D mov ecx, edx
    c.ecx = c.ecx >> 6u;  // 0004369F shr ecx, 0x06
    if (c.ecx <= 0x20u) {  // 000436A5 jnbe 0x000436AC
        c.ecx = c.ecx + 0x38u;  // 000436A7 add ecx, 0x38
        goto loc_000436ED;  // 000436AA jmp 0x000436ED
    }
    c.ecx = c.edx;  // 000436AC mov ecx, edx
    c.ecx = c.ecx >> 9u;  // 000436AE shr ecx, 0x09
    if (c.ecx <= 0x14u) {  // 000436B4 jnbe 0x000436BB
        c.ecx = c.ecx + 0x5Bu;  // 000436B6 add ecx, 0x5B
        goto loc_000436ED;  // 000436B9 jmp 0x000436ED
    }
    c.ecx = c.edx;  // 000436BB mov ecx, edx
    c.ecx = c.ecx >> 12u;  // 000436BD shr ecx, 0x0C
    if (c.ecx <= 0xAu) {  // 000436C3 jnbe 0x000436CA
        c.ecx = c.ecx + 0x6Eu;  // 000436C5 add ecx, 0x6E
        goto loc_000436ED;  // 000436C8 jmp 0x000436ED
    }
    c.ecx = c.edx;  // 000436CA mov ecx, edx
    c.ecx = c.ecx >> 15u;  // 000436CC shr ecx, 0x0F
    if (c.ecx <= 0x4u) {  // 000436D2 jnbe 0x000436D9
        c.ecx = c.ecx + 0x77u;  // 000436D4 add ecx, 0x77
        goto loc_000436ED;  // 000436D7 jmp 0x000436ED
    }
    c.ecx = c.edx;  // 000436D9 mov ecx, edx
    c.ecx = c.ecx >> 18u;  // 000436DB shr ecx, 0x12
    if (c.ecx <= 0x2u) {  // 000436E1 jnbe 0x000436E8
        c.ecx = c.ecx + 0x7Cu;  // 000436E3 add ecx, 0x7C
        goto loc_000436ED;  // 000436E6 jmp 0x000436ED
    }
    c.ecx = 0x7Eu;  // 000436E8 mov ecx, 0x7E
loc_000436ED:
    c.edi = R32(c.ebp + c.ecx * 8 + 0x34u);  // 000436ED mov edi, [ebp+ecx*8+0x34]
    c.esi = c.ebp + c.ecx * 8 + 0x2Cu;  // 000436F1 lea esi, [ebp+ecx*8+0x2C]
    if (c.edi == c.esi) goto loc_0004371B;  // 000436F7 jz 0x0004371B
    c.ebx = R32(c.esi + 0xCu);  // 000436F9 mov ebx, [esi+0x0C]
    c.edx = c.edx | 0x1u;  // 000436FC or edx, 0x01
    if (c.edx <= R32(c.ebx + 0x4u)) {  // 00043702 jnbe 0x0004370A
        c.edi = c.esi;  // 00043704 mov edi, esi
        c.esi = c.ebx;  // 00043706 mov esi, ebx
        goto loc_0004371B;  // 00043708 jmp 0x0004371B
    }
    if (c.edx >= R32(c.edi + 0x4u)) goto loc_00043718;  // 0004370D jnb 0x00043718
loc_00043710:
    c.edi = R32(c.edi + 0x8u);  // 00043710 mov edi, [edi+0x08]
    if (c.edx < R32(c.edi + 0x4u)) goto loc_00043710;  // 00043716 jb 0x00043710
loc_00043718:
    c.esi = R32(c.edi + 0xCu);  // 00043718 mov esi, [edi+0x0C]
loc_0004371B:
    c.edx = c.ecx;  // 0004371B mov edx, ecx
    c.ecx = c.ecx & 0x1Fu;  // 0004371D and ecx, 0x1F
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00043720 sar edx, 0x05
    c.ebx = 0x1u;  // 00043723 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 00043728 shl ebx, cl
    c.ecx = R32(c.ebp + c.edx * 4 + 0x434u);  // 0004372A mov ecx, [ebp+edx*4+0x434]
    c.edx = c.ebp + c.edx * 4 + 0x434u;  // 00043731 lea edx, [ebp+edx*4+0x434]
    c.ecx = c.ecx | c.ebx;  // 00043738 or ecx, ebx
    c.ebx = R32(c.esp + 0x14u);  // 0004373A mov ebx, [esp+0x14]
    W32(c.edx, c.ecx);  // 0004373E mov [edx], ecx
    W32(c.eax + 0xCu, c.esi);  // 00043740 mov [eax+0x0C], esi
    W32(c.eax + 0x8u, c.edi);  // 00043743 mov [eax+0x08], edi
    W32(c.edi + 0xCu, c.eax);  // 00043746 mov [edi+0x0C], eax
    W32(c.esi + 0x8u, c.eax);  // 00043749 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0x40u);  // 0004374C mov eax, [ebp+0x40]
    ua = c.eax; ub = c.ebx;
    c.esi = R32(c.esp + 0x10u);  // 00043751 mov esi, [esp+0x10]
    if (ua != ub) goto loc_00043650;  // 00043755 jnz 0x00043650
    c.edi = R32(c.esp + 0x1Cu);  // 0004375B mov edi, [esp+0x1C]
loc_0004375F:
    if (c.esi < 0x200u) goto loc_0004377F;  // 00043765 jb 0x0004377F
    c.eax = R32(c.ebp + c.edi * 8 + 0x38u);  // 00043767 mov eax, [ebp+edi*8+0x38]
    c.ecx = c.ebp + c.edi * 8 + 0x2Cu;  // 0004376B lea ecx, [ebp+edi*8+0x2C]
    if (c.eax == c.ecx) goto loc_0004377F;  // 00043771 jz 0x0004377F
    c.ecx = R32(c.ecx + 0x8u);  // 00043773 mov ecx, [ecx+0x08]
    if (R32(c.ecx + 0x4u) >= c.esi) goto loc_00043880;  // 00043779 jnb 0x00043880
loc_0004377F:
    c.edi = c.edi + 1u;  // 0004377F inc edi
    W32(c.esp + 0x1Cu, c.edi);  // 00043780 mov [esp+0x1C], edi
    c.ecx = R32(c.esp + 0x1Cu);  // 00043784 mov ecx, [esp+0x1C]
    c.ebx = c.ebp + c.edi * 8 + 0x2Cu;  // 00043788 lea ebx, [ebp+edi*8+0x2C]
    c.edi = c.edi >> 5u;  // 0004378C shr edi, 0x05
    c.esi = R32(c.ebp + c.edi * 4 + 0x434u);  // 0004378F mov esi, [ebp+edi*4+0x434]
    c.eax = c.ebp + c.edi * 4 + 0x434u;  // 00043796 lea eax, [ebp+edi*4+0x434]
    c.ecx = c.ecx & 0x1Fu;  // 0004379D and ecx, 0x1F
    c.edx = 0x1u;  // 000437A0 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 000437A5 shl edx, cl
loc_000437A7:
    if (c.edx > c.esi) goto loc_000437B0;  // 000437A9 jnbe 0x000437B0
    if (c.edx != 0) goto loc_000437CD;  // 000437AD jnz 0x000437CD
loc_000437B0:
    c.edi = c.edi + 1u;  // 000437B0 inc edi
    c.eax = c.eax + 0x4u;  // 000437B1 add eax, 0x04
    if (c.edi >= 0x4u) goto loc_000437FB;  // 000437B7 jnb 0x000437FB
    c.esi = R32(c.eax);  // 000437B9 mov esi, [eax]
    if (c.esi == 0) goto loc_000437B0;  // 000437BD jz 0x000437B0
    c.edx = c.edi;  // 000437BF mov edx, edi
    c.edx = c.edx << 8u;  // 000437C1 shl edx, 0x08
    c.ebx = c.edx + c.ebp * 1 + 0x2Cu;  // 000437C4 lea ebx, [edx+ebp*1+0x2C]
    c.edx = 0x1u;  // 000437C8 mov edx, 0x01
loc_000437CD:
    if ((c.esi & c.edx) != 0) goto loc_000437DA;  // 000437CF jnz 0x000437DA
loc_000437D1:
    c.edx = c.edx << 1u;  // 000437D1 shl edx, 0x01
    c.ebx = c.ebx + 0x8u;  // 000437D3 add ebx, 0x08
    if ((c.esi & c.edx) == 0) goto loc_000437D1;  // 000437D8 jz 0x000437D1
loc_000437DA:
    c.eax = R32(c.ebx + 0xCu);  // 000437DA mov eax, [ebx+0x0C]
    if (c.eax != c.ebx) goto loc_00043914;  // 000437DF jnz 0x00043914
    c.eax = c.edx;  // 000437E5 mov eax, edx
    c.eax = ~c.eax;  // 000437E7 not eax
    c.esi = c.esi & c.eax;  // 000437E9 and esi, eax
    c.eax = c.ebp + c.edi * 4 + 0x434u;  // 000437EB lea eax, [ebp+edi*4+0x434]
    c.ebx = c.ebx + 0x8u;  // 000437F2 add ebx, 0x08
    W32(c.eax, c.esi);  // 000437F5 mov [eax], esi
    c.edx = c.edx << 1u;  // 000437F7 shl edx, 0x01
    goto loc_000437A7;  // 000437F9 jmp 0x000437A7
loc_000437FB:
    c.eax = R32(c.ebp + 0x2Cu);  // 000437FB mov eax, [ebp+0x2C]
    c.ecx = R32(c.eax + 0x4u);  // 000437FE mov ecx, [eax+0x04]
    c.esi = R32(c.esp + 0x10u);  // 00043801 mov esi, [esp+0x10]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00043805 and ecx, 0xFFFFFFFC
    c.edx = c.esi + 0x10u;  // 00043808 lea edx, [esi+0x10]
    if (c.ecx >= c.edx) goto loc_000438E0;  // 0004380D jnb 0x000438E0
    if ((uint32_t(R8(c.ebp)) & 0x1u) != 0) goto loc_00043901;  // 00043817 jnz 0x00043901
    Push(c, c.ebp);  // 0004381D push ebp
    CallAt(c, 0x00042F00, 0x00043823);  // 0004381E call 0x00042F00
    c.ebx = R32(c.esp + 0x18u);  // 00043823 mov ebx, [esp+0x18]
    c.eax = c.esi;  // 00043827 mov eax, esi
    c.esp = c.esp + 0x4u;  // 00043829 add esp, 0x04
    c.eax = c.eax >> 3u;  // 0004382C shr eax, 0x03
    W32(c.esp + 0x1Cu, c.eax);  // 0004382F mov [esp+0x1C], eax
    c.edi = c.eax;  // 00043833 mov edi, eax
    goto loc_00043640;  // 00043835 jmp 0x00043640
loc_0004383A:
    c.ecx = c.eax + c.esi * 1;  // 0004383A lea ecx, [eax+esi*1]
    W32(c.ebp + 0x3Cu, c.ecx);  // 0004383D mov [ebp+0x3C], ecx
    W32(c.ebp + 0x40u, c.ecx);  // 00043840 mov [ebp+0x40], ecx
    W32(c.ebp + 0x30u, c.ecx);  // 00043843 mov [ebp+0x30], ecx
    c.edx = c.edx - c.esi;  // 00043846 sub edx, esi
    W32(c.ecx + 0x8u, c.ebx);  // 00043848 mov [ecx+0x08], ebx
    W32(c.ecx + 0xCu, c.ebx);  // 0004384B mov [ecx+0x0C], ebx
loc_0004384E:
    c.esi = c.esi | 0x1u;  // 0004384E or esi, 0x01
    W32(c.eax + 0x4u, c.esi);  // 00043851 mov [eax+0x04], esi
    c.edi = Pop(c);  // 00043854 pop edi
    c.esi = c.edx;  // 00043855 mov esi, edx
    c.esi = c.esi | 0x1u;  // 00043857 or esi, 0x01
    c.ebx = Pop(c);  // 0004385A pop ebx
    W32(c.ecx + 0x4u, c.esi);  // 0004385B mov [ecx+0x04], esi
    c.esi = Pop(c);  // 0004385E pop esi
    W32(c.ecx + c.edx * 1, c.edx);  // 0004385F mov [ecx+edx*1], edx
    c.eax = c.eax + 0x8u;  // 00043862 add eax, 0x08
    c.ebp = Pop(c);  // 00043865 pop ebp
    c.esp = c.esp + 0x8u;  // 00043866 add esp, 0x08
    return Ret(c);  // 00043869 ret
loc_0004386A:
    c.ecx = R32(c.edx + c.eax * 1 + 0x4u);  // 0004386A mov ecx, [edx+eax*1+0x04]
    c.edi = Pop(c);  // 0004386E pop edi
    c.ebx = Pop(c);  // 0004386F pop ebx
    c.ecx = c.ecx | 0x1u;  // 00043870 or ecx, 0x01
    c.esi = Pop(c);  // 00043873 pop esi
    W32(c.edx + c.eax * 1 + 0x4u, c.ecx);  // 00043874 mov [edx+eax*1+0x04], ecx
    c.eax = c.eax + 0x8u;  // 00043878 add eax, 0x08
    c.ebp = Pop(c);  // 0004387B pop ebp
    c.esp = c.esp + 0x8u;  // 0004387C add esp, 0x08
    return Ret(c);  // 0004387F ret
loc_00043880:
    c.ecx = R32(c.eax + 0x4u);  // 00043880 mov ecx, [eax+0x04]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00043883 and ecx, 0xFFFFFFFC
    if (c.ecx >= c.esi) goto loc_0004389D;  // 00043888 jnb 0x0004389D
    // 0004388A lea ebx, [ebx] (filler)
loc_00043890:
    c.eax = R32(c.eax + 0xCu);  // 00043890 mov eax, [eax+0x0C]
    c.ecx = R32(c.eax + 0x4u);  // 00043893 mov ecx, [eax+0x04]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00043896 and ecx, 0xFFFFFFFC
    if (c.ecx < c.esi) goto loc_00043890;  // 0004389B jb 0x00043890
loc_0004389D:
    c.edi = R32(c.eax + 0x8u);  // 0004389D mov edi, [eax+0x08]
    c.ebx = R32(c.eax + 0xCu);  // 000438A0 mov ebx, [eax+0x0C]
    c.edx = c.ecx;  // 000438A3 mov edx, ecx
    c.edx = c.edx - c.esi;  // 000438A5 sub edx, esi
    ua = c.edx; ub = 0x10u;
    W32(c.edi + 0xCu, c.ebx);  // 000438AA mov [edi+0x0C], ebx
    W32(c.ebx + 0x8u, c.edi);  // 000438AD mov [ebx+0x08], edi
    if (ua < ub) {  // 000438B0 jnb 0x000438C8
        c.edx = R32(c.ecx + c.eax * 1 + 0x4u);  // 000438B2 mov edx, [ecx+eax*1+0x04]
        c.edi = Pop(c);  // 000438B6 pop edi
        c.ebx = Pop(c);  // 000438B7 pop ebx
        c.edx = c.edx | 0x1u;  // 000438B8 or edx, 0x01
        c.esi = Pop(c);  // 000438BB pop esi
        W32(c.ecx + c.eax * 1 + 0x4u, c.edx);  // 000438BC mov [ecx+eax*1+0x04], edx
        c.eax = c.eax + 0x8u;  // 000438C0 add eax, 0x08
        c.ebp = Pop(c);  // 000438C3 pop ebp
        c.esp = c.esp + 0x8u;  // 000438C4 add esp, 0x08
        return Ret(c);  // 000438C7 ret
    }
    c.edi = R32(c.esp + 0x14u);  // 000438C8 mov edi, [esp+0x14]
    c.ecx = c.eax + c.esi * 1;  // 000438CC lea ecx, [eax+esi*1]
    W32(c.ebp + 0x3Cu, c.ecx);  // 000438CF mov [ebp+0x3C], ecx
    W32(c.ebp + 0x40u, c.ecx);  // 000438D2 mov [ebp+0x40], ecx
    W32(c.ecx + 0x8u, c.edi);  // 000438D5 mov [ecx+0x08], edi
    W32(c.ecx + 0xCu, c.edi);  // 000438D8 mov [ecx+0x0C], edi
    goto loc_0004384E;  // 000438DB jmp 0x0004384E
loc_000438E0:
    c.edx = c.eax + c.esi * 1;  // 000438E0 lea edx, [eax+esi*1]
    c.edi = c.esi;  // 000438E3 mov edi, esi
    c.edi = c.edi | 0x1u;  // 000438E5 or edi, 0x01
    W32(c.ebp + 0x2Cu, c.edx);  // 000438E8 mov [ebp+0x2C], edx
    W32(c.eax + 0x4u, c.edi);  // 000438EB mov [eax+0x04], edi
    c.edi = Pop(c);  // 000438EE pop edi
    c.ecx = c.ecx - c.esi;  // 000438EF sub ecx, esi
    c.ebx = Pop(c);  // 000438F1 pop ebx
    c.ecx = c.ecx | 0x1u;  // 000438F2 or ecx, 0x01
    c.esi = Pop(c);  // 000438F5 pop esi
    W32(c.edx + 0x4u, c.ecx);  // 000438F6 mov [edx+0x04], ecx
    c.eax = c.eax + 0x8u;  // 000438F9 add eax, 0x08
    c.ebp = Pop(c);  // 000438FC pop ebp
    c.esp = c.esp + 0x8u;  // 000438FD add esp, 0x08
    return Ret(c);  // 00043900 ret
loc_00043901:
    Push(c, c.esi);  // 00043901 push esi
    c.eax = c.ebp;  // 00043902 mov eax, ebp
    CallAt(c, 0x00043350, 0x00043909);  // 00043904 call 0x00043350
    c.esp = c.esp + 0x4u;  // 00043909 add esp, 0x04
    c.edi = Pop(c);  // 0004390C pop edi
    c.ebx = Pop(c);  // 0004390D pop ebx
    c.esi = Pop(c);  // 0004390E pop esi
    c.ebp = Pop(c);  // 0004390F pop ebp
    c.esp = c.esp + 0x8u;  // 00043910 add esp, 0x08
    return Ret(c);  // 00043913 ret
loc_00043914:
    c.edx = R32(c.eax + 0x4u);  // 00043914 mov edx, [eax+0x04]
    c.esi = R32(c.esp + 0x10u);  // 00043917 mov esi, [esp+0x10]
    c.edi = R32(c.eax + 0xCu);  // 0004391B mov edi, [eax+0x0C]
    c.edx = c.edx & 0xFFFFFFFCu;  // 0004391E and edx, 0xFFFFFFFC
    c.ecx = c.edx;  // 00043921 mov ecx, edx
    c.ecx = c.ecx - c.esi;  // 00043923 sub ecx, esi
    ua = c.ecx; ub = 0x10u;
    W32(c.ebx + 0xCu, c.edi);  // 00043928 mov [ebx+0x0C], edi
    W32(c.edi + 0x8u, c.ebx);  // 0004392B mov [edi+0x08], ebx
    if (ua < ub) goto loc_0004386A;  // 0004392E jb 0x0004386A
    ua = c.esi; ub = 0x200u;
    c.edi = R32(c.esp + 0x14u);  // 0004393A mov edi, [esp+0x14]
    c.edx = c.eax + c.esi * 1;  // 0004393E lea edx, [eax+esi*1]
    W32(c.ebp + 0x3Cu, c.edx);  // 00043941 mov [ebp+0x3C], edx
    W32(c.ebp + 0x40u, c.edx);  // 00043944 mov [ebp+0x40], edx
    W32(c.edx + 0x8u, c.edi);  // 00043947 mov [edx+0x08], edi
    W32(c.edx + 0xCu, c.edi);  // 0004394A mov [edx+0x0C], edi
    if (ua < ub) {  // 0004394D jnb 0x00043952
        W32(c.ebp + 0x30u, c.edx);  // 0004394F mov [ebp+0x30], edx
    }
    c.esi = c.esi | 0x1u;  // 00043952 or esi, 0x01
    W32(c.eax + 0x4u, c.esi);  // 00043955 mov [eax+0x04], esi
    c.edi = Pop(c);  // 00043958 pop edi
    c.esi = c.ecx;  // 00043959 mov esi, ecx
    c.esi = c.esi | 0x1u;  // 0004395B or esi, 0x01
    c.ebx = Pop(c);  // 0004395E pop ebx
    W32(c.edx + 0x4u, c.esi);  // 0004395F mov [edx+0x04], esi
    c.esi = Pop(c);  // 00043962 pop esi
    W32(c.edx + c.ecx * 1, c.ecx);  // 00043963 mov [edx+ecx*1], ecx
    c.eax = c.eax + 0x8u;  // 00043966 add eax, 0x08
    c.ebp = Pop(c);  // 00043969 pop ebp
    c.esp = c.esp + 0x8u;  // 0004396A add esp, 0x08
    return Ret(c);  // 0004396D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00043500) { decomp::Heap_Malloc(ctx); }
