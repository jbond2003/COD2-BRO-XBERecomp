// script / ORAN mission section, agent 2 round 49: oran level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// HashMap_Insert_ORAN_4B2620 (004B2620): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_ORAN_4B2620(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B2620 push ecx
    Push(c, c.ebx);  // 004B2621 push ebx
    Push(c, c.ebp);  // 004B2622 push ebp
    Push(c, c.esi);  // 004B2623 push esi
    c.esi = c.ecx;  // 004B2624 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 004B2626 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 004B2629 push edi
    c.edi = R32(c.esi + 0x24u);  // 004B262A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 004B262D shr eax, 0x02
    if (c.edi > c.eax) goto loc_004B2789;  // 004B2632 jnbe 0x004B2789
    c.edx = R32(c.esi + 0x14u);  // 004B2638 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 004B263D lea ecx, [esi+0x10]
    if (ua == 0) {  // 004B2640 jnz 0x004B2646
        c.eax = 0u;  // 004B2642 xor eax, eax
        goto loc_004B264E;  // 004B2644 jmp 0x004B264E
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B2646 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B2649 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B264B sar eax, 0x02
loc_004B264E:
    c.eax = c.eax - 1u;  // 004B264E dec eax
    if (c.eax > c.edi) goto loc_004B267C;  // 004B2651 jnbe 0x004B267C
    c.edx = R32(c.ecx + 0x4u);  // 004B2653 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004B2658 jnz 0x004B265E
        c.eax = 0u;  // 004B265A xor eax, eax
        goto loc_004B2666;  // 004B265C jmp 0x004B2666
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B265E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B2661 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B2663 sar eax, 0x02
loc_004B2666:
    c.edx = R32(c.esi + 0x8u);  // 004B2666 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 004B2669 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 004B266D mov [esi+0x20], eax
    Push(c, c.edx);  // 004B2670 push edx
    c.eax = c.eax + 0x2u;  // 004B2671 add eax, 0x02
    Push(c, c.eax);  // 004B2674 push eax
    CallAt(c, 0x004B2440, 0x004B267A);  // 004B2675 call 0x004B2440
    goto loc_004B268A;  // 004B267A jmp 0x004B268A
loc_004B267C:
    c.eax = R32(c.esi + 0x20u);  // 004B267C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_004B268A;  // 004B2681 jnb 0x004B268A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 004B2683 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 004B2687 mov [esi+0x20], ecx
loc_004B268A:
    c.eax = R32(c.esi + 0x20u);  // 004B268A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 004B268D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 004B2690 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 004B2693 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 004B2695 sub edx, eax
    c.edx = c.edx - 1u;  // 004B2697 dec edx
    c.ebx = c.edx * 4;  // 004B2698 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 004B269F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 004B26A2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 004B26A8 mov [esp+0x10], edx
    if (ua == ub) goto loc_004B2786;  // 004B26AC jz 0x004B2786
loc_004B26B2:
    c.eax = R32(c.edi + 0x8u);  // 004B26B2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 004B26B5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004B26B8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 004B26BD and eax, ebp
    if (c.eax == c.edx) {  // 004B26C1 jnz 0x004B26CA
        c.edi = R32(c.edi);  // 004B26C3 mov edi, [edi]
        goto loc_004B276C;  // 004B26C5 jmp 0x004B276C
    }
    c.ebp = R32(c.edi);  // 004B26CA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004B2742;  // 004B26CF jz 0x004B2742
    c.ecx = R32(c.esi + 0x14u);  // 004B26D1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 004B26D4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 004B26D8 mov eax, edx
    if (ua != ub) goto loc_004B26FA;  // 004B26DA jnz 0x004B26FA
    c.esp = c.esp;  // 004B26DC lea esp, [esp]
loc_004B26E0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 004B26E2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 004B26E5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 004B26E8 mov [ecx], ebp
    if (ua == 0) goto loc_004B26FA;  // 004B26EA jz 0x004B26FA
    c.ecx = R32(c.esi + 0x14u);  // 004B26EC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 004B26EF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 004B26F0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 004B26F5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_004B26E0;  // 004B26F8 jz 0x004B26E0
loc_004B26FA:
    c.ebx = R32(c.esi + 0x8u);  // 004B26FA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 004B26FD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 004B2702 jz 0x004B270F
        Push(c, 0x0u);  // 004B2704 push 0x00
        CallAt(c, 0x004B1E10, 0x004B270B);  // 004B2706 call 0x004B1E10
        c.edx = R32(c.esp + 0x10u);  // 004B270B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 004B270F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 004B2712 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 004B2714 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 004B2717 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 004B2719 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 004B271C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 004B271E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 004B2721 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 004B2724 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 004B2727 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 004B272A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 004B272D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 004B2730 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 004B2733 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 004B2736 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 004B2739 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 004B273C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 004B2740 mov [ecx], eax
loc_004B2742:
    c.eax = R32(c.esi + 0x24u);  // 004B2742 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_004B2765;  // 004B2747 jnb 0x004B2765
    c.esp = c.esp;  // 004B2749 lea esp, [esp]
loc_004B2750:
    c.ecx = R32(c.esi + 0x14u);  // 004B2750 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004B2753 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004B2759 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_004B2765;  // 004B275C jnz 0x004B2765
    c.eax = c.eax - 1u;  // 004B275E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 004B2761 mov [ecx], edi
    if (ua < ub) goto loc_004B2750;  // 004B2763 jb 0x004B2750
loc_004B2765:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004B2786;  // 004B2768 jz 0x004B2786
    c.edi = c.ebp;  // 004B276A mov edi, ebp
loc_004B276C:
    c.eax = R32(c.esi + 0x14u);  // 004B276C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 004B276F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 004B2776 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 004B277C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_004B26B2;  // 004B2780 jnz 0x004B26B2
loc_004B2786:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 004B2786 inc [esi+0x24]
loc_004B2789:
    c.ebp = R32(c.esp + 0x1Cu);  // 004B2789 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 004B278D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 004B2790 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 004B2793 mov edi, [esi+0x24]
    c.eax = c.edx;  // 004B2796 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004B2798 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 004B279D and eax, ecx
    if (c.edi <= c.eax) {  // 004B27A1 jnbe 0x004B27AC
        c.ecx = c.ecx >> 1u;  // 004B27A3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 004B27A5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 004B27A8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 004B27AA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 004B27AC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 004B27AF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 004B27B6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 004B27BA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 004B27BE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_004B27D9;  // 004B27C3 jz 0x004B27D9
loc_004B27C5:
    c.edi = R32(c.edi + 0x4u);  // 004B27C5 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_004B2849;  // 004B27CB jbe 0x004B2849
    c.eax = R32(c.esi + 0x14u);  // 004B27CD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004B27D0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004B27D3 add eax, ebx
    if (c.edi != c.ecx) goto loc_004B27C5;  // 004B27D7 jnz 0x004B27C5
loc_004B27D9:
    c.edx = R32(c.edi + 0x4u);  // 004B27D9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 004B27DC push ebp
    Push(c, c.edx);  // 004B27DD push edx
    c.ecx = c.esi + 0x4u;  // 004B27DE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 004B27E1 push edi
    CallAt(c, 0x004B1300, 0x004B27E7);  // 004B27E2 call 0x004B1300
    Push(c, 0x1u);  // 004B27E7 push 0x01
    c.ecx = c.esi + 0x4u;  // 004B27E9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 004B27EC mov ebp, eax
    CallAt(c, 0x004B1E10, 0x004B27F3);  // 004B27EE call 0x004B1E10
    W32(c.edi + 0x4u, c.ebp);  // 004B27F3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 004B27F6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 004B27F9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 004B27FB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004B27FE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 004B2801 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 004B2804 add eax, ebx
    if (c.edi != c.edx) goto loc_004B2837;  // 004B2808 jnz 0x004B2837
    c.ebx = c.ebx;  // 004B280A lea ebx, [ebx]
loc_004B2810:
    c.eax = R32(c.esi + 0x14u);  // 004B2810 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 004B2813 add eax, ebx
    W32(c.eax, c.ecx);  // 004B2815 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 004B2817 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_004B2837;  // 004B281D jz 0x004B2837
    c.eax = c.eax - 1u;  // 004B281F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 004B2820 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 004B2824 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 004B282B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004B282E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004B2831 add eax, ebx
    if (c.edi == c.edx) goto loc_004B2810;  // 004B2835 jz 0x004B2810
loc_004B2837:
    c.eax = R32(c.esp + 0x18u);  // 004B2837 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 004B283B pop edi
    c.esi = Pop(c);  // 004B283C pop esi
    c.ebp = Pop(c);  // 004B283D pop ebp
    W32(c.eax, c.ecx);  // 004B283E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 004B2840 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 004B2844 pop ebx
    c.ecx = Pop(c);  // 004B2845 pop ecx
    return Ret(c, 0x8);  // 004B2846 ret 0x08
loc_004B2849:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_004B284F;  // 004B2849 jnb 0x004B284F (reached only from 004B27CB jbe 0x004B2849 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 004B284B mov edi, [edi]
    goto loc_004B27D9;  // 004B284D jmp 0x004B27D9
loc_004B284F:
    c.eax = R32(c.esp + 0x18u);  // 004B284F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004B2853 mov [eax], edi
    c.edi = Pop(c);  // 004B2855 pop edi
    c.esi = Pop(c);  // 004B2856 pop esi
    c.ebp = Pop(c);  // 004B2857 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004B2858 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004B285C pop ebx
    c.ecx = Pop(c);  // 004B285D pop ecx
    return Ret(c, 0x8);  // 004B285E ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B2620) { decomp::HashMap_Insert_ORAN_4B2620(ctx); }
