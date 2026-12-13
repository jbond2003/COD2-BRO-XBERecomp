// game / actor, agent 3 round 21: small functions (0x2B9EC0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_FindNameIndex (002B9EC0): (ret 4) the index of the name in the list (+0x194, +0x18) matching the current one;
// -1 when absent
void Actor_FindNameIndex(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F640u);  // 002B9EC0 mov eax, [0x0095F640]
    Push(c, c.ebx);  // 002B9EC5 push ebx
    Push(c, c.eax);  // 002B9EC6 push eax
    c.ebx = c.ecx;  // 002B9EC7 mov ebx, ecx
    CallAt(c, 0x0028C380, 0x002B9ECE);  // 002B9EC9 call 0x0028C380
    if (c.eax == 0) {  // 002B9ED0 jnz 0x002B9ED9
        c.eax = c.eax | 0xFFFFFFFFu;  // 002B9ED2 or eax, 0xFFFFFFFF
        c.ebx = Pop(c);  // 002B9ED5 pop ebx
        return Ret(c, 0x4);  // 002B9ED6 ret 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 002B9ED9 mov ecx, [esp+0x08]
    c.ecx = R32(c.ecx + 0x194u);  // 002B9EDD mov ecx, [ecx+0x194]
    c.ebx = R32(c.ecx + 0xCu);  // 002B9EE3 mov ebx, [ecx+0x0C]
    Push(c, c.ebp);  // 002B9EE6 push ebp
    Push(c, c.esi);  // 002B9EE7 push esi
    c.ebp = 0u;  // 002B9EE8 xor ebp, ebp
    ua = c.ebx;
    Push(c, c.edi);  // 002B9EEC push edi
    if (int32_t(ua) <= 0) goto loc_002B9F3B;  // 002B9EED jle 0x002B9F3B
    c.edx = R32(c.eax + 0x20u);  // 002B9EEF mov edx, [eax+0x20]
    c.edi = R32(c.ecx + 0x18u);  // 002B9EF2 mov edi, [ecx+0x18]
    W32(c.esp + 0x14u, c.edx);  // 002B9EF5 mov [esp+0x14], edx
    c.esp = c.esp;  // 002B9EF9 lea esp, [esp]
loc_002B9F00:
    c.esi = R32(c.esp + 0x14u);  // 002B9F00 mov esi, [esp+0x14]
    c.ecx = R32(c.edi);  // 002B9F04 mov ecx, [edi]
loc_002B9F06:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002B9F06 mov al, byte ptr [ecx]
    SetLow8(c.edx, (c.eax & 0xFF));  // 002B9F08 mov dl, al
    ua = (c.eax & 0xFF) < uint32_t(R8(c.esi)) ? 1u : 0u;  // 002B9F0A cmp al, [esi] (its carry)
    if ((c.eax & 0xFF) != uint32_t(R8(c.esi))) goto loc_002B9F2A;  // 002B9F0C jnz 0x002B9F2A
    if ((c.edx & 0xFF) != 0) {  // 002B9F10 jz 0x002B9F26
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1u)));  // 002B9F12 mov al, byte ptr [ecx+0x01]
        SetLow8(c.edx, (c.eax & 0xFF));  // 002B9F15 mov dl, al
        ua = (c.eax & 0xFF) < uint32_t(R8(c.esi + 0x1u)) ? 1u : 0u;  // 002B9F17 cmp al, [esi+0x01] (its carry)
        if ((c.eax & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_002B9F2A;  // 002B9F1A jnz 0x002B9F2A
        c.ecx = c.ecx + 0x2u;  // 002B9F1C add ecx, 0x02
        c.esi = c.esi + 0x2u;  // 002B9F1F add esi, 0x02
        if ((c.edx & 0xFF) != 0) goto loc_002B9F06;  // 002B9F24 jnz 0x002B9F06
    }
    c.ecx = 0u;  // 002B9F26 xor ecx, ecx
    goto loc_002B9F2F;  // 002B9F28 jmp 0x002B9F2F
loc_002B9F2A:
    c.ecx = ua ? 0xFFFFFFFFu : 1u;  // 002B9F2A sbb ecx, ecx; 002B9F2C sbb ecx, 0xFFFFFFFF
loc_002B9F2F:
    if (c.ecx == 0) goto loc_002B9F45;  // 002B9F31 jz 0x002B9F45
    c.ebp = c.ebp + 1u;  // 002B9F33 inc ebp
    c.edi = c.edi + 0x4u;  // 002B9F34 add edi, 0x04
    if (int32_t(c.ebp) < int32_t(c.ebx)) goto loc_002B9F00;  // 002B9F39 jl 0x002B9F00
loc_002B9F3B:
    c.edi = Pop(c);  // 002B9F3B pop edi
    c.esi = Pop(c);  // 002B9F3C pop esi
    c.ebp = Pop(c);  // 002B9F3D pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B9F3E or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002B9F41 pop ebx
    return Ret(c, 0x4);  // 002B9F42 ret 0x04
loc_002B9F45:
    c.edi = Pop(c);  // 002B9F45 pop edi
    c.esi = Pop(c);  // 002B9F46 pop esi
    c.eax = c.ebp;  // 002B9F47 mov eax, ebp
    c.ebp = Pop(c);  // 002B9F49 pop ebp
    c.ebx = Pop(c);  // 002B9F4A pop ebx
    return Ret(c, 0x4);  // 002B9F4B ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002B9EC0) { decomp::Actor_FindNameIndex(ctx); }
