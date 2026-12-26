// anim/nal_anim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Anim_CreateClipState (0001DB80)
// Anim_CreateClipState: a clip's state object (0x10 bytes, NAL_AnimState_Init with the clip), allocated in the
// client's memory context (index, -1 for the current one); the state, or 0
void Anim_CreateClipState(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0001DB80 sub esp, 0x08
    Push(c, c.ebx);  // 0001DB83 push ebx
    Push(c, c.esi);  // 0001DB84 push esi
    Push(c, c.edi);  // 0001DB85 push edi
    c.edi = c.eax;  // 0001DB86 mov edi, eax
    if (c.edi != 0xFFFFFFFFu) {  // 0001DB8B jz 0x0001DBAF
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0001DB8D mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 0001DB92 mov esi, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 0001DB98 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 0001DB9F mov byte ptr [0x0095F5D0], 0x01
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0001DBA6 mov bl, al
        CallAt(c, 0x0028F6C0, 0x0001DBAD);  // 0001DBA8 call 0x0028F6C0
        goto loc_0001DBB3;  // 0001DBAD jmp 0x0001DBB3
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 0001DBAF mov bl, byte ptr [esp+0x10]
loc_0001DBB3:
    Push(c, 0x0u);  // 0001DBB3 push 0x00
    Push(c, 0x4u);  // 0001DBB5 push 0x04
    Push(c, 0x10u);  // 0001DBB7 push 0x10
    CallAt(c, 0x00093950, 0x0001DBBE);  // 0001DBB9 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0001DBBE add esp, 0x0C
    if (c.eax != 0) {  // 0001DBC3 jz 0x0001DBD7
        c.ecx = R32(c.esp + 0x18u);  // 0001DBC5 mov ecx, [esp+0x18]
        Push(c, 0x0u);  // 0001DBC9 push 0x00
        Push(c, c.ecx);  // 0001DBCB push ecx
        c.ecx = c.eax;  // 0001DBCC mov ecx, eax
        CallAt(c, 0x00087AD0, 0x0001DBD3);  // 0001DBCE call 0x00087AD0
        c.esi = c.eax;  // 0001DBD3 mov esi, eax
        goto loc_0001DBD9;  // 0001DBD5 jmp 0x0001DBD9
    }
    c.esi = 0u;  // 0001DBD7 xor esi, esi
loc_0001DBD9:
    if (c.edi != 0xFFFFFFFFu) {  // 0001DBDC jz 0x0001DBF6
        c.edx = R32(0x95F638u);  // 0001DBDE mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 0001DBE4 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 0001DBEB mov byte ptr [0x0095F5D0], bl
        CallAt(c, 0x0028C690, 0x0001DBF6);  // 0001DBF1 call 0x0028C690
    }
    c.edi = Pop(c);  // 0001DBF6 pop edi
    c.eax = c.esi;  // 0001DBF7 mov eax, esi
    c.esi = Pop(c);  // 0001DBF9 pop esi
    c.ebx = Pop(c);  // 0001DBFA pop ebx
    c.esp = c.esp + 0x8u;  // 0001DBFB add esp, 0x08
    return Ret(c);  // 0001DBFE ret
}

// AnimScriptRef_Construct (0001DC00)
// a script reference (ecx) cleared to none; this in eax
void AnimScriptRef_Construct(X86Context& c) {
    Push(c, c.esi);  // 0001DC00 push esi
    Push(c, 0x0u);  // 0001DC01 push 0x00
    c.esi = c.ecx;  // 0001DC03 mov esi, ecx
    CallAt(c, 0x0011D5D0, 0x0001DC0A);  // 0001DC05 call 0x0011D5D0
    c.eax = c.esi;  // 0001DC0A mov eax, esi
    c.esi = Pop(c);  // 0001DC0C pop esi
    return Ret(c);  // 0001DC0D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001DB80) { decomp::exact::Anim_CreateClipState(ctx); }
DECOMP_FUNC(0001DC00) { decomp::exact::AnimScriptRef_Construct(ctx); }
