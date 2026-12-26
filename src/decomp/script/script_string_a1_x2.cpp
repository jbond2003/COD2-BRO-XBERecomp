// script/script_string: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ScriptString_FindChar (0011D700)
// the first index from `start` of a character in a string (ecx), or -1
void ScriptString_FindChar(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011D700 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx);  // 0011D704 mov ecx, [ecx]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 0011D706 mov dl, byte ptr [esp+0x08]
    Push(c, c.esi);  // 0011D70A push esi
    goto loc_0011D710;  // 0011D70B jmp 0x0011D710
loc_0011D710:
    if (c.ecx == 0) goto loc_0011D725;  // 0011D712 jz 0x0011D725
    c.esi = uint32_t(R16(c.ecx + 0x2u));  // 0011D714 movzx esi, word ptr [ecx+0x02]
    if (c.eax >= c.esi) goto loc_0011D725;  // 0011D71A jnb 0x0011D725
    if (uint32_t(R8(c.ecx + c.eax * 1 + 0x6u)) == (c.edx & 0xFF)) goto loc_0011D728;  // 0011D720 jz 0x0011D728
    c.eax = c.eax + 1u;  // 0011D722 inc eax
    goto loc_0011D710;  // 0011D723 jmp 0x0011D710
loc_0011D725:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0011D725 or eax, 0xFFFFFFFF
loc_0011D728:
    c.esi = Pop(c);  // 0011D728 pop esi
    return Ret(c, 0x8);  // 0011D729 ret 0x08
}

// ScriptString_Equals (0011D7C0)
// whether a string (cdecl: the string's address) holds the same text as a C string (none: false). eax as the code
// leaves it, its low byte the answer
void ScriptString_Equals(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x8u);  // 0011D7C0 mov edx, [esp+0x08]
    if (c.edx == 0) goto loc_0011D7FB;  // 0011D7C6 jz 0x0011D7FB
    c.eax = c.edx;  // 0011D7C8 mov eax, edx
    Push(c, c.esi);  // 0011D7CA push esi
    c.esi = c.eax + 0x1u;  // 0011D7CB lea esi, [eax+0x01]
    // 0011D7CE mov edi, edi (filler)
loc_0011D7D0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0011D7D0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0011D7D2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0011D7D0;  // 0011D7D5 jnz 0x0011D7D0
    c.ecx = R32(c.esp + 0x8u);  // 0011D7D7 mov ecx, [esp+0x08]
    c.ecx = R32(c.ecx);  // 0011D7DB mov ecx, [ecx]
    c.eax = c.eax - c.esi;  // 0011D7DD sub eax, esi
    if (c.ecx != 0) {  // 0011D7E1 jz 0x0011D7E9
        c.esi = uint32_t(R16(c.ecx + 0x2u));  // 0011D7E3 movzx esi, word ptr [ecx+0x02]
        goto loc_0011D7EB;  // 0011D7E7 jmp 0x0011D7EB
    }
    c.esi = 0u;  // 0011D7E9 xor esi, esi
loc_0011D7EB:
    ua = c.esi; ub = c.eax;
    c.esi = Pop(c);  // 0011D7ED pop esi
    if (ua != ub) goto loc_0011D7FB;  // 0011D7EE jnz 0x0011D7FB
    if (c.ecx == 0) goto loc_0011D7FB;  // 0011D7F2 jz 0x0011D7FB
    c.eax = c.ecx + 0x6u;  // 0011D7F4 lea eax, [ecx+0x06]
    if (c.eax != 0) goto loc_0011D7FE;  // 0011D7F9 jnz 0x0011D7FE
loc_0011D7FB:
    SetLow8(c.eax, 0u);  // 0011D7FB xor al, al
    return Ret(c);  // 0011D7FD ret
loc_0011D7FE:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0011D7FE mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_0011D813;  // 0011D802 jz 0x0011D813
    c.edx = c.edx - c.eax;  // 0011D804 sub edx, eax
loc_0011D806:
    if ((c.ecx & 0xFF) != uint32_t(R8(c.edx + c.eax * 1))) goto loc_0011D816;  // 0011D809 jnz 0x0011D816
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0011D80B mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011D80E inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0011D806;  // 0011D811 jnz 0x0011D806
loc_0011D813:
    SetLow8(c.eax, 0x1u);  // 0011D813 mov al, 0x01
    return Ret(c);  // 0011D815 ret
loc_0011D816:
    SetLow8(c.eax, 0u);  // 0011D816 xor al, al
    return Ret(c);  // 0011D818 ret
}

// ScriptString_EqualsString (0011D820)
// whether two strings (cdecl: their addresses) are the same text: the same length, both with a rep, compared to the
// end of the first. eax as the code leaves it, its low byte the answer
void ScriptString_EqualsString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011D820 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 0011D824 mov edx, [eax]
    ua = c.edx;
    Push(c, c.esi);  // 0011D828 push esi
    if (ua != 0) {  // 0011D829 jz 0x0011D831
        c.esi = uint32_t(R16(c.edx + 0x2u));  // 0011D82B movzx esi, word ptr [edx+0x02]
        goto loc_0011D833;  // 0011D82F jmp 0x0011D833
    }
    c.esi = 0u;  // 0011D831 xor esi, esi
loc_0011D833:
    c.ecx = R32(c.esp + 0xCu);  // 0011D833 mov ecx, [esp+0x0C]
    c.ecx = R32(c.ecx);  // 0011D837 mov ecx, [ecx]
    if (c.ecx != 0) {  // 0011D83B jz 0x0011D843
        c.eax = uint32_t(R16(c.ecx + 0x2u));  // 0011D83D movzx eax, word ptr [ecx+0x02]
        goto loc_0011D845;  // 0011D841 jmp 0x0011D845
    }
    c.eax = 0u;  // 0011D843 xor eax, eax
loc_0011D845:
    ua = c.esi; ub = c.eax;
    c.esi = Pop(c);  // 0011D847 pop esi
    if (ua != ub) goto loc_0011D860;  // 0011D848 jnz 0x0011D860
    if (c.edx == 0) goto loc_0011D860;  // 0011D84C jz 0x0011D860
    c.eax = c.edx + 0x6u;  // 0011D84E lea eax, [edx+0x06]
    if (c.eax == 0) goto loc_0011D860;  // 0011D853 jz 0x0011D860
    if (c.ecx == 0) goto loc_0011D860;  // 0011D857 jz 0x0011D860
    c.edx = c.ecx + 0x6u;  // 0011D859 lea edx, [ecx+0x06]
    if (c.edx != 0) goto loc_0011D863;  // 0011D85E jnz 0x0011D863
loc_0011D860:
    SetLow8(c.eax, 0u);  // 0011D860 xor al, al
    return Ret(c);  // 0011D862 ret
loc_0011D863:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0011D863 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_0011D87D;  // 0011D867 jz 0x0011D87D
    c.edx = c.edx - c.eax;  // 0011D869 sub edx, eax
    goto loc_0011D870;  // 0011D86B jmp 0x0011D870
loc_0011D870:
    if ((c.ecx & 0xFF) != uint32_t(R8(c.edx + c.eax * 1))) goto loc_0011D880;  // 0011D873 jnz 0x0011D880
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0011D875 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011D878 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0011D870;  // 0011D87B jnz 0x0011D870
loc_0011D87D:
    SetLow8(c.eax, 0x1u);  // 0011D87D mov al, 0x01
    return Ret(c);  // 0011D87F ret
loc_0011D880:
    SetLow8(c.eax, 0u);  // 0011D880 xor al, al
    return Ret(c);  // 0011D882 ret
}

// ScriptKeyTable_Find (0011DB70)
// a key's value in a key table (ecx): the value's address, or 0
void ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.ecx);  // 0011DB70 mov edx, [ecx]
    Push(c, c.esi);  // 0011DB72 push esi
    c.eax = 0u;  // 0011DB73 xor eax, eax
    ua = c.edx;
    Push(c, c.edi);  // 0011DB77 push edi
    if (int32_t(ua) == 0) goto loc_0011DB8F;  // 0011DB78 jbe 0x0011DB8F
    c.esi = R32(c.ecx + 0x8u);  // 0011DB7A mov esi, [ecx+0x08]
    c.edi = R32(c.esp + 0xCu);  // 0011DB7D mov edi, [esp+0x0C]
    c.ecx = c.esi;  // 0011DB81 mov ecx, esi
loc_0011DB83:
    if (R32(c.ecx) == c.edi) goto loc_0011DB96;  // 0011DB85 jz 0x0011DB96
    c.eax = c.eax + 1u;  // 0011DB87 inc eax
    c.ecx = c.ecx + 0x8u;  // 0011DB88 add ecx, 0x08
    if (c.eax < c.edx) goto loc_0011DB83;  // 0011DB8D jb 0x0011DB83
loc_0011DB8F:
    c.edi = Pop(c);  // 0011DB8F pop edi
    c.esi = Pop(c);  // 0011DB90 pop esi
    c.eax = 0u;  // 0011DB91 xor eax, eax
    return Ret(c, 0x4);  // 0011DB93 ret 0x04
loc_0011DB96:
    c.edi = Pop(c);  // 0011DB96 pop edi
    c.eax = c.esi + c.eax * 8 + 0x4u;  // 0011DB97 lea eax, [esi+eax*8+0x04]
    c.esi = Pop(c);  // 0011DB9B pop esi
    return Ret(c, 0x4);  // 0011DB9C ret 0x04
}

// SL_AddRefIndex (002A86A0): the script string slot eax (0..1023, an error otherwise) of 0x964CE0 given a reference
// (0x11D600) (in: EAX)
void SL_AddRefIndex(X86Context& c) {
    if (int32_t(c.eax) >= 0) {  // 002A86A2 jl 0x002A86AB
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002A86BB;  // 002A86A9 jl 0x002A86BB
    }
    Push(c, c.eax);  // 002A86AB push eax
    Push(c, 0x832D34u);  // 002A86AC push 0x832D34
    Push(c, 0x1u);  // 002A86B1 push 0x01
    CallAt(c, 0x002938F0, 0x002A86B8);  // 002A86B3 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002A86B8 add esp, 0x0C
loc_002A86BB:
    c.eax = c.eax * 4 + 0x964CE0u;  // 002A86BB lea eax, [eax*4+0x964CE0]
    Push(c, c.eax);  // 002A86C2 push eax
    CallAt(c, 0x0011D600, 0x002A86C8);  // 002A86C3 call 0x0011D600
    return Ret(c);  // 002A86C8 ret
}

// SL_ConvertToString (002B8370): the text of script string eax (0x964CE0, +6), 0 when empty (in: EAX)
void SL_ConvertToString(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x964CE0u);  // 002B8370 mov eax, [eax*4+0x964CE0]
    if (c.eax != 0) {  // 002B8379 jz 0x002B837F
        c.eax = c.eax + 0x6u;  // 002B837B add eax, 0x06
        return Ret(c);  // 002B837E ret
    }
    c.eax = 0u;  // 002B837F xor eax, eax
    return Ret(c);  // 002B8381 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0011D700) { decomp::exact::ScriptString_FindChar(ctx); }
DECOMP_FUNC(0011D7C0) { decomp::exact::ScriptString_Equals(ctx); }
DECOMP_FUNC(0011D820) { decomp::exact::ScriptString_EqualsString(ctx); }
DECOMP_FUNC(0011DB70) { decomp::exact::ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(002A86A0) { decomp::exact::SL_AddRefIndex(ctx); }
DECOMP_FUNC(002B8370) { decomp::exact::SL_ConvertToString(ctx); }
