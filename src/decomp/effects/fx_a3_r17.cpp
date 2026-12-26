// effects / fx, agent 3 round 17: small functions (0x2A7F40, 0x2A7FC0, 0x2AE700).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FX_FindElemTypeEnd (002A7F40): scans the 0x20-byte element type table at 0x8D5138 for the entry whose first word
// matches
void FX_FindElemTypeEnd(X86Context& c) {
    c.eax = 0x8D5138u;  // 002A7F40 mov eax, 0x8D5138
loc_002A7F45:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax)))));  // 002A7F45 movsx edx, word ptr [eax]
    if (c.edx != c.ecx) {  // 002A7F4A jz 0x002A7F51
        c.eax = c.eax + 0x20u;  // 002A7F4C add eax, 0x20
        goto loc_002A7F45;  // 002A7F4F jmp 0x002A7F45
    }
    return Ret(c);  // 002A7F51 ret
}

// FX_FindSlotIndex (002A7FC0): (ecx the slots) the index of the first matching word in the table, else -1
void FX_FindSlotIndex(X86Context& c) {
    c.eax = 0u;  // 002A7FC0 xor eax, eax
    c.ecx = c.ecx + 0x4u;  // 002A7FC2 add ecx, 0x04
loc_002A7FC5:
    if (c.edx != R32(c.ecx)) {  // 002A7FC7 jz 0x002A7FD5
        c.eax = c.eax + 1u;  // 002A7FC9 inc eax
        c.ecx = c.ecx + 0x4u;  // 002A7FCA add ecx, 0x04
        if (int32_t(c.eax) < int32_t(0x1u)) goto loc_002A7FC5;  // 002A7FD0 jl 0x002A7FC5
        c.eax = c.eax | 0xFFFFFFFFu;  // 002A7FD2 or eax, 0xFFFFFFFF
    }
    return Ret(c);  // 002A7FD5 ret
}

// FX_SetElemFraction (002AE700): (ecx the element; the time; ret 4) its fraction (+8) from the type's duration
void FX_SetElemFraction(X86Context& c) {
    c.edx = R32(c.ecx);  // 002AE700 mov edx, [ecx]
    c.eax = 0x8D5138u;  // 002AE702 mov eax, 0x8D5138
    Push(c, c.esi);  // 002AE707 push esi
loc_002AE708:
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax)))));  // 002AE708 movsx esi, word ptr [eax]
    if (c.esi != c.edx) {  // 002AE70D jz 0x002AE714
        c.eax = c.eax + 0x20u;  // 002AE70F add eax, 0x20
        goto loc_002AE708;  // 002AE712 jmp 0x002AE708
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002AE714 movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002AE719 mulss xmm0, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 002AE71F subss xmm0, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.eax + 0x4u);  // 002AE724 divss xmm0, [eax+0x04]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002AE729 movss [ecx+0x08], xmm0
    c.esi = Pop(c);  // 002AE72E pop esi
    return Ret(c, 0x4);  // 002AE72F ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A7F40) { decomp::FX_FindElemTypeEnd(ctx); }
DECOMP_FUNC(002A7FC0) { decomp::FX_FindSlotIndex(ctx); }
DECOMP_FUNC(002AE700) { decomp::FX_SetElemFraction(ctx); }
