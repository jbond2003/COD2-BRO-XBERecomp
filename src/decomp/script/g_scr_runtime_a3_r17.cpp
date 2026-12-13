// script / g_scr_runtime, agent 3 round 17: small functions (0x2A85C0, 0x30F540).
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

// Scr_EscapeNewlines (002A85C0): (edx the string) a copy at 0x98ADA0 with newlines written as \n (up to the buffer's
// size), returned
void Scr_EscapeNewlines(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002A85C0 mov cl, byte ptr [edx]
    c.eax = 0u;  // 002A85C2 xor eax, eax
    if ((c.ecx & 0xFF) == 0) goto loc_002A85FE;  // 002A85C6 jz 0x002A85FE
loc_002A85C8:
    if (c.eax >= 0x3FDu) goto loc_002A85FE;  // 002A85CD jnb 0x002A85FE
    if ((c.ecx & 0xFF) == 0xAu) {  // 002A85D2 jnz 0x002A85E5
        W8(c.eax + 0x98ADA0u, uint8_t(0x5Cu));  // 002A85D4 mov byte ptr [eax+0x98ADA0], 0x5C
        c.eax = c.eax + 1u;  // 002A85DB inc eax
        W8(c.eax + 0x98ADA0u, uint8_t(0x6Eu));  // 002A85DC mov byte ptr [eax+0x98ADA0], 0x6E
        goto loc_002A85F5;  // 002A85E3 jmp 0x002A85F5
    }
    if ((c.ecx & 0xFF) == 0x14u) goto loc_002A85F6;  // 002A85E8 jz 0x002A85F6
    if ((c.ecx & 0xFF) == 0x15u) goto loc_002A85F6;  // 002A85ED jz 0x002A85F6
    W8(c.eax + 0x98ADA0u, uint8_t((c.ecx & 0xFF)));  // 002A85EF mov byte ptr [eax+0x98ADA0], cl
loc_002A85F5:
    c.eax = c.eax + 1u;  // 002A85F5 inc eax
loc_002A85F6:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002A85F6 mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002A85F9 inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_002A85C8;  // 002A85FC jnz 0x002A85C8
loc_002A85FE:
    W8(c.eax + 0x98ADA0u, uint8_t(0x0u));  // 002A85FE mov byte ptr [eax+0x98ADA0], 0x00
    c.eax = 0x98ADA0u;  // 002A8605 mov eax, 0x98ADA0
    return Ret(c);  // 002A860A ret
}

// Scr_IsLess (0030F540): (the compare) 1 when the first is less than the second
void Scr_IsLess(X86Context& c) {
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(R32(c.eax + 0x7Cu))) ? 1u : 0u);  // 0030F543 setl al
    return Ret(c);  // 0030F546 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A85C0) { decomp::Scr_EscapeNewlines(ctx); }
DECOMP_FUNC(0030F540) { decomp::Scr_IsLess(ctx); }
