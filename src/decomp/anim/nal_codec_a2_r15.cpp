// agent 2, round 15: a NAL codec function drafted by tools/decomp/draft.py and reviewed against the game's listing,
// register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r15.h).
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_Packed16EntropyIKSpin_Evaluate (00083720): (state, out, bitcount, src, slots): the state's two cursors aligned
// (to 2 and 4 bytes, one word reserved), then for each of the anim's IK spin channels (+0x28 of the anim at state+4,
// slot numbers from its +0x24): a channel with a slot (>= 0) whose bit is set in the state's mask (+0x54 of state[0])
// is decoded from the entropy stream (0x83860) into out + slot, else its 0x50 bytes are copied from src + slot; a
// channel without a slot only moves the bit count on when its bit is set; each channel moves the second cursor
// 0x14 on (ret 0x14)
void NAL_Packed16EntropyIKSpin_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 00083720 sub esp, 0x14
    c.eax = R32(c.esp + 0x20u);  // 00083723 mov eax, [esp+0x20]
    c.ecx = R32(c.eax);  // 00083727 mov ecx, [eax]
    Push(c, c.ebx);  // 00083729 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0008372A mov ebx, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 0008372E inc ecx
    Push(c, c.ebp);  // 0008372F push ebp
    c.ebp = R32(c.ebx + 0xCu);  // 00083730 mov ebp, [ebx+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 00083733 and ecx, 0xFFFFFFFE
    Push(c, c.esi);  // 00083736 push esi
    c.esi = R32(c.ebx + 0x8u);  // 00083737 mov esi, [ebx+0x08]
    W32(c.eax, c.ecx);  // 0008373A mov [eax], ecx
    c.eax = R32(c.ebp);  // 0008373C mov eax, [ebp]
    c.eax = c.eax + 0x3u;  // 0008373F add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00083742 and eax, 0xFFFFFFFC
    W32(c.ebp, c.eax);  // 00083745 mov [ebp], eax
    c.edx = R32(c.esi);  // 00083748 mov edx, [esi]
    W32(c.esp + 0x10u, c.eax);  // 0008374A mov [esp+0x10], eax
    c.eax = c.eax + 0x4u;  // 0008374E add eax, 0x04
    W32(c.ebp, c.eax);  // 00083751 mov [ebp], eax
    c.eax = R32(c.esi);  // 00083754 mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 00083756 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00083759 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0008375C mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0008375E mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083761 mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 00083764 mov [esp+0x14], edx
    c.edx = 0u;  // 00083768 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.esi);  // 0008376C mov [esp+0x1C], esi
    W32(c.esp + 0xCu, c.edx);  // 00083770 mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_00083853;  // 00083774 jle 0x00083853
    Push(c, c.edi);  // 0008377A push edi
    goto loc_00083780;  // 0008377B jmp 0x00083780
loc_00083780:
    c.ecx = R32(c.eax + 0x24u);  // 00083780 mov ecx, [eax+0x24]
    c.eax = R32(c.esp + 0x38u);  // 00083783 mov eax, [esp+0x38]
    c.ecx = c.ecx + c.edx;  // 00083787 add ecx, edx
    ua = R32(c.eax + c.ecx * 4); ub = 0x0u;
    c.edi = 0x1u;  // 0008378D mov edi, 0x01
    if (int32_t(ua) >= int32_t(ub)) {  // 00083792 jl 0x00083810
        c.ecx = R32(c.ebx + 0x4u);  // 00083794 mov ecx, [ebx+0x04]
        c.ecx = R32(c.ecx + 0x24u);  // 00083797 mov ecx, [ecx+0x24]
        c.ecx = c.ecx + c.edx;  // 0008379A add ecx, edx
        c.eax = R32(c.eax + c.ecx * 4);  // 0008379C mov eax, [eax+ecx*4]
        c.edx = R32(c.esp + 0x34u);  // 0008379F mov edx, [esp+0x34]
        c.edx = c.edx + c.eax;  // 000837A3 add edx, eax
        W32(c.esp + 0x1Cu, c.edx);  // 000837A5 mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x2Cu);  // 000837A9 mov edx, [esp+0x2C]
        c.eax = c.eax + c.edx;  // 000837AD add eax, edx
        W32(c.esp + 0x28u, c.eax);  // 000837AF mov [esp+0x28], eax
        c.eax = c.ecx;  // 000837B3 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000837B5 cdq
        c.edx = c.edx & 0x1Fu;  // 000837B6 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 000837B9 add eax, edx
        c.edx = R32(c.ebx);  // 000837BB mov edx, [ebx]
        c.edx = R32(c.edx + 0x54u);  // 000837BD mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 000837C0 and ecx, 0x1F
        c.edi = c.edi << (c.ecx & 31);  // 000837C3 shl edi, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000837C5 sar eax, 0x05
        if ((R32(c.edx + c.eax * 4) & c.edi) != 0) {  // 000837CB jz 0x000837FB
            c.eax = R32(c.ebp);  // 000837CD mov eax, [ebp]
            c.ecx = R32(c.esi);  // 000837D0 mov ecx, [esi]
            c.edx = R32(c.esp + 0x14u);  // 000837D2 mov edx, [esp+0x14]
            c.edi = R32(c.esp + 0x30u);  // 000837D6 mov edi, [esp+0x30]
            Push(c, c.eax);  // 000837DA push eax
            c.eax = R32(c.esp + 0x1Cu);  // 000837DB mov eax, [esp+0x1C]
            Push(c, c.ecx);  // 000837DF push ecx
            c.ecx = R32(c.edi);  // 000837E0 mov ecx, [edi]
            Push(c, c.edx);  // 000837E2 push edx
            c.edx = R32(c.esp + 0x34u);  // 000837E3 mov edx, [esp+0x34]
            Push(c, c.eax);  // 000837E7 push eax
            Push(c, c.ecx);  // 000837E8 push ecx
            Push(c, c.edx);  // 000837E9 push edx
            CallAt(c, 0x00083860, 0x000837EF);  // 000837EA call 0x00083860
            c.ecx = R32(c.edi);  // 000837EF mov ecx, [edi]
            c.esp = c.esp + 0x18u;  // 000837F1 add esp, 0x18
            c.ecx = c.ecx + 0x1Au;  // 000837F4 add ecx, 0x1A
            W32(c.edi, c.ecx);  // 000837F7 mov [edi], ecx
            goto loc_00083831;  // 000837F9 jmp 0x00083831
        }
        c.esi = R32(c.esp + 0x1Cu);  // 000837FB mov esi, [esp+0x1C]
        c.edi = R32(c.esp + 0x28u);  // 000837FF mov edi, [esp+0x28]
        c.ecx = 0x14u;  // 00083803 mov ecx, 0x14
        x86_rep_movs(c, kernel::g_base, 4);  // 00083808 rep movsd
        c.esi = R32(c.esp + 0x20u);  // 0008380A mov esi, [esp+0x20]
        goto loc_00083834;  // 0008380E jmp 0x00083834
    }
    c.eax = c.ecx;  // 00083810 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083812 cdq
    c.edx = c.edx & 0x1Fu;  // 00083813 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00083816 add eax, edx
    c.edx = R32(c.ebx);  // 00083818 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0008381A mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008381D and ecx, 0x1F
    c.edi = c.edi << (c.ecx & 31);  // 00083820 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083822 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00083834;  // 00083828 jz 0x00083834
    c.eax = R32(c.esp + 0x30u);  // 0008382A mov eax, [esp+0x30]
    W32(c.eax, R32(c.eax) + 0x1Au);  // 0008382E add dword ptr [eax], 0x1A
loc_00083831:
    W32(c.ebp, R32(c.ebp) + 1u);  // 00083831 inc [ebp]
loc_00083834:
    c.eax = R32(c.esi);  // 00083834 mov eax, [esi]
    c.edx = R32(c.esp + 0x10u);  // 00083836 mov edx, [esp+0x10]
    c.eax = c.eax + 0x14u;  // 0008383A add eax, 0x14
    W32(c.esi, c.eax);  // 0008383D mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0008383F mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083842 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00083845 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00083848 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00083780;  // 0008384C jl 0x00083780
    c.edi = Pop(c);  // 00083852 pop edi
loc_00083853:
    c.esi = Pop(c);  // 00083853 pop esi
    c.ebp = Pop(c);  // 00083854 pop ebp
    c.ebx = Pop(c);  // 00083855 pop ebx
    c.esp = c.esp + 0x14u;  // 00083856 add esp, 0x14
    return Ret(c, 0x14);  // 00083859 ret 0x14
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(00083720) { decomp::NAL_Packed16EntropyIKSpin_Evaluate(ctx); }
