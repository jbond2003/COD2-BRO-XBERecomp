// agent 2, round 19: small common helpers (a hex formatter, a name copy, skip list nodes), drafted by
// tools/decomp/draft.py and reviewed against the game's listing, register for register (src/decomp/regs.h); checked
// with made-up cases (tools/decomp/tests/a2_r19.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_FormatHex (000938D0): this in ecx: the word this points to written as 0x%08x into the buffer at 0x9098f8
// (sprintf); returns the buffer
void NAL_FormatHex(X86Context& c) {
    c.eax = R32(c.ecx);  // 000938D0 mov eax, [ecx]
    Push(c, c.eax);  // 000938D2 push eax
    Push(c, 0x7C4B30u);  // 000938D3 push 0x7C4B30
    Push(c, 0x9098F8u);  // 000938D8 push 0x9098F8
    CallAt(c, 0x001EE901, 0x000938E2);  // 000938DD call 0x001EE901
    c.esp = c.esp + 0xCu;  // 000938E2 add esp, 0x0C
    c.eax = 0x9098F8u;  // 000938E5 mov eax, 0x9098F8
    return Ret(c);  // 000938EA ret
}

// Com_SetName8BB660 (00093930): (s): the string s copied to 0x8bb660
void Com_SetName8BB660(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00093930 mov eax, [esp+0x04]
    c.edx = 0x8BB660u;  // 00093934 mov edx, 0x8BB660
    c.edx = c.edx - c.eax;  // 00093939 sub edx, eax
    goto loc_00093940;  // 0009393B jmp 0x00093940
loc_00093940:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00093940 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00093942 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 00093945 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00093940;  // 00093948 jnz 0x00093940
    return Ret(c);  // 0009394A ret
}

// Com_GetVersion10301 (000939E0): (): 0x10301
void Com_GetVersion10301(X86Context& c) {
    c.eax = 0x10301u;  // 000939E0 mov eax, 0x10301
    return Ret(c);  // 000939E5 ret
}

// SkipListNode_Alloc (00093C10): (levels): a node of 0x2c bytes plus 4 per level allocated (0x93950, align 4)
void SkipListNode_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00093C10 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 00093C14 push 0x00
    c.ecx = c.eax * 4 + 0x2Cu;  // 00093C16 lea ecx, [eax*4+0x2C]
    Push(c, 0x4u);  // 00093C1D push 0x04
    Push(c, c.ecx);  // 00093C1F push ecx
    CallAt(c, 0x00093950, 0x00093C25);  // 00093C20 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00093C25 add esp, 0x0C
    return Ret(c, 0x4);  // 00093C28 ret 0x04
}

// WordSkipList_Find (00093FC0): (&key), this in ecx: the node whose first word equals key's, from the top level
// (+0x10) down through the head's (+4) links (+0x28 + 4 * level), comparing unsigned; else 0 (ret 4)
void WordSkipList_Find(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00093FC0 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 00093FC4 mov edx, [eax]
    Push(c, c.ebx);  // 00093FC6 push ebx
    c.ebx = R32(c.ecx + 0x10u);  // 00093FC7 mov ebx, [ecx+0x10]
    Push(c, c.esi);  // 00093FCA push esi
    Push(c, c.edi);  // 00093FCB push edi
    c.edi = R32(c.ecx + 0x4u);  // 00093FCC mov edi, [ecx+0x04]
    c.esi = c.ebx * 4 + 0x28u;  // 00093FCF lea esi, [ebx*4+0x28]
loc_00093FD6:
    c.eax = R32(c.esi + c.edi * 1);  // 00093FD6 mov eax, [esi+edi*1]
    c.ecx = R32(c.eax);  // 00093FD9 mov ecx, [eax]
    if (c.edx == c.ecx) goto loc_00094003;  // 00093FDD jz 0x00094003
    c.ecx = (c.edx < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00093FDF sbb ecx, ecx
    c.ecx = c.ecx & 0x2u;  // 00093FE1 and ecx, 0x02
    c.ecx = c.ecx - 1u;  // 00093FE4 dec ecx
    if (c.ecx == 0) goto loc_00094003;  // 00093FE5 jz 0x00094003
    if (int32_t(c.ecx) <= 0) {  // 00093FE9 jnle 0x00093FEF
        c.edi = c.eax;  // 00093FEB mov edi, eax
        goto loc_00093FD6;  // 00093FED jmp 0x00093FD6
    }
    c.ebx = c.ebx - 1u;  // 00093FEF dec ebx
    c.esi = c.esi - 0x4u;  // 00093FF0 sub esi, 0x04
    if (int32_t(c.ebx) >= 0) goto loc_00093FD6;  // 00093FF5 jnl 0x00093FD6
    c.edi = R32(c.eax);  // 00093FF7 mov edi, [eax]
    c.ecx = 0u;  // 00093FF9 xor ecx, ecx
    SetLow8(c.ecx, (c.edx != c.edi) ? 1u : 0u);  // 00093FFD setnz cl
    c.ecx = c.ecx - 1u;  // 00094000 dec ecx
    c.eax = c.eax & c.ecx;  // 00094001 and eax, ecx
loc_00094003:
    c.edi = Pop(c);  // 00094003 pop edi
    c.esi = Pop(c);  // 00094004 pop esi
    c.ebx = Pop(c);  // 00094005 pop ebx
    return Ret(c, 0x4);  // 00094006 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000938D0) { decomp::NAL_FormatHex(ctx); }
DECOMP_FUNC(00093930) { decomp::Com_SetName8BB660(ctx); }
DECOMP_FUNC(000939E0) { decomp::Com_GetVersion10301(ctx); }
DECOMP_FUNC(00093C10) { decomp::SkipListNode_Alloc(ctx); }
DECOMP_FUNC(00093FC0) { decomp::WordSkipList_Find(ctx); }
