// script/script_string: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ScriptStringRep_Init (0011D540)
// a rep (ecx) set up: the short (+0), the length (+2), one owner and a copy of the text (or no text); returns the rep
void ScriptStringRep_Init(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x4u)));  // 0011D540 mov dx, word ptr [esp+0x04]
    c.eax = c.ecx;  // 0011D545 mov eax, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x8u)));  // 0011D547 mov cx, word ptr [esp+0x08]
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0011D54C mov word ptr [eax], dx
    c.edx = R32(c.esp + 0xCu);  // 0011D54F mov edx, [esp+0x0C]
    ua = c.edx;
    W16(c.eax + 0x4u, uint16_t(0x1u));  // 0011D555 mov word ptr [eax+0x04], 0x01
    W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 0011D55B mov word ptr [eax+0x02], cx
    if (ua == 0) {  // 0011D55F jnz 0x0011D567
        W8(c.eax + 0x6u, uint8_t((c.edx & 0xFF)));  // 0011D561 mov byte ptr [eax+0x06], dl
        return Ret(c, 0xC);  // 0011D564 ret 0x0C
    }
    c.ecx = c.eax + 0x6u;  // 0011D567 lea ecx, [eax+0x06]
    c.ecx = c.ecx - c.edx;  // 0011D56A sub ecx, edx
    Push(c, c.ebx);  // 0011D56C push ebx
    // 0011D56D lea ecx, [ecx] (filler)
loc_0011D570:
    SetLow8(c.ebx, uint32_t(R8(c.edx)));  // 0011D570 mov bl, byte ptr [edx]
    W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0011D572 mov byte ptr [ecx+edx*1], bl
    c.edx = c.edx + 1u;  // 0011D575 inc edx
    if ((c.ebx & 0xFF) != 0) goto loc_0011D570;  // 0011D578 jnz 0x0011D570
    c.ebx = Pop(c);  // 0011D57A pop ebx
    return Ret(c, 0xC);  // 0011D57B ret 0x0C
}

// ScriptStringRep_Append (0011D580)
// a text appended to a rep (ecx): copied after its text ("(null)", 0x82350c, for none) and the given length added to
// its length. eax as the code leaves it (the old length with its low byte cleared)
void ScriptStringRep_Append(X86Context& c) {
    Push(c, c.esi);  // 0011D580 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011D581 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 0011D587 jnz 0x0011D58E
        c.esi = 0x82350Cu;  // 0011D589 mov esi, 0x82350C
    }
    c.eax = uint32_t(R16(c.ecx + 0x2u));  // 0011D58E movzx eax, word ptr [ecx+0x02]
    c.edx = c.eax + c.ecx * 1 + 0x6u;  // 0011D592 lea edx, [eax+ecx*1+0x06]
loc_0011D596:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0011D596 mov al, byte ptr [esi]
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 0011D598 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 0011D59A inc edx
    c.esi = c.esi + 1u;  // 0011D59B inc esi
    if ((c.eax & 0xFF) != 0) goto loc_0011D596;  // 0011D59E jnz 0x0011D596
    SetLow16(c.edx, uint32_t(R16(c.esp + 0xCu)));  // 0011D5A0 mov dx, word ptr [esp+0x0C]
    W16(c.ecx + 0x2u, uint16_t(uint32_t(R16(c.ecx + 0x2u)) + (c.edx & 0xFFFF)));  // 0011D5A5 add word ptr [ecx+0x02], dx
    c.esi = Pop(c);  // 0011D5A9 pop esi
    return Ret(c, 0x8);  // 0011D5AA ret 0x08
}

// ScriptString_FromRep (0011D5D0)
// a string (ecx) given a rep, no count taken; returns the string
void ScriptString_FromRep(X86Context& c) {
    c.eax = c.ecx;  // 0011D5D0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0011D5D2 mov ecx, [esp+0x04]
    W32(c.eax, c.ecx);  // 0011D5D6 mov [eax], ecx
    return Ret(c, 0x4);  // 0011D5D8 ret 0x04
}

// ScriptString_Copy (0011D5E0)
// a string (ecx) made a copy of another: cleared first, then the other's rep shared; returns the string
void ScriptString_Copy(X86Context& c) {
    c.eax = c.ecx;  // 0011D5E0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0011D5E2 mov ecx, [esp+0x04]
    W32(c.eax, 0x0u);  // 0011D5E6 mov dword ptr [eax], 0x00
    c.edx = R32(c.ecx);  // 0011D5EC mov edx, [ecx]
    if (c.edx != 0) {  // 0011D5F0 jz 0x0011D5F8
        W32(c.eax, c.edx);  // 0011D5F2 mov [eax], edx
        W16(c.edx + 0x4u, uint16_t(uint32_t(R16(c.edx + 0x4u)) + 1u));  // 0011D5F4 inc word ptr [edx+0x04]
    }
    return Ret(c, 0x4);  // 0011D5F8 ret 0x04
}

// ScriptString_Find (0011D6A0)
// a text's first place in a string (ecx) from `start` (strstr, 0x1efb10), as an index, or -1 (also for a start past
// the end)
void ScriptString_Find(X86Context& c) {
    Push(c, c.esi);  // 0011D6A0 push esi
    c.esi = c.ecx;  // 0011D6A1 mov esi, ecx
    c.eax = R32(c.esi);  // 0011D6A3 mov eax, [esi]
    if (c.eax != 0) {  // 0011D6A7 jz 0x0011D6AF
        c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0011D6A9 movzx ecx, word ptr [eax+0x02]
        goto loc_0011D6B1;  // 0011D6AD jmp 0x0011D6B1
    }
    c.ecx = 0u;  // 0011D6AF xor ecx, ecx
loc_0011D6B1:
    c.edx = R32(c.esp + 0xCu);  // 0011D6B1 mov edx, [esp+0x0C]
    if (c.edx > c.ecx) goto loc_0011D6EF;  // 0011D6B7 jnbe 0x0011D6EF
    if (c.eax != 0) {  // 0011D6BB jz 0x0011D6C2
        c.eax = c.eax + 0x6u;  // 0011D6BD add eax, 0x06
        goto loc_0011D6C4;  // 0011D6C0 jmp 0x0011D6C4
    }
    c.eax = 0u;  // 0011D6C2 xor eax, eax
loc_0011D6C4:
    c.ecx = R32(c.esp + 0x8u);  // 0011D6C4 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011D6C8 push ecx
    c.eax = c.eax + c.edx;  // 0011D6C9 add eax, edx
    Push(c, c.eax);  // 0011D6CB push eax
    CallAt(c, 0x001EFB10, 0x0011D6D1);  // 0011D6CC call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0011D6D1 add esp, 0x08
    if (c.eax == 0) goto loc_0011D6EF;  // 0011D6D6 jz 0x0011D6EF
    c.ecx = R32(c.esi);  // 0011D6D8 mov ecx, [esi]
    if (c.ecx != 0) {  // 0011D6DC jz 0x0011D6E7
        c.ecx = c.ecx + 0x6u;  // 0011D6DE add ecx, 0x06
        c.eax = c.eax - c.ecx;  // 0011D6E1 sub eax, ecx
        c.esi = Pop(c);  // 0011D6E3 pop esi
        return Ret(c, 0x8);  // 0011D6E4 ret 0x08
    }
    c.ecx = 0u;  // 0011D6E7 xor ecx, ecx
    c.eax = c.eax - c.ecx;  // 0011D6E9 sub eax, ecx
    c.esi = Pop(c);  // 0011D6EB pop esi
    return Ret(c, 0x8);  // 0011D6EC ret 0x08
loc_0011D6EF:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0011D6EF or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0011D6F2 pop esi
    return Ret(c, 0x8);  // 0011D6F3 ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0011D540) { decomp::exact::ScriptStringRep_Init(ctx); }
DECOMP_FUNC(0011D580) { decomp::exact::ScriptStringRep_Append(ctx); }
DECOMP_FUNC(0011D5D0) { decomp::exact::ScriptString_FromRep(ctx); }
DECOMP_FUNC(0011D5E0) { decomp::exact::ScriptString_Copy(ctx); }
DECOMP_FUNC(0011D6A0) { decomp::exact::ScriptString_Find(ctx); }
