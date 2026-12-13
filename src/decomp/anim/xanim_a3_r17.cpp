// anim / xanim, agent 3 round 17: small functions (0x2AEF40).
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

// XAnim_CountLoaded (002AEF40): the loaded animations at 0x8DDA50 counted
void XAnim_CountLoaded(X86Context& c) {
    c.edx = R32(0x8DDA50u);  // 002AEF40 mov edx, [0x008DDA50]
    c.eax = 0u;  // 002AEF46 xor eax, eax
    if (c.edx != 0) {  // 002AEF4A jz 0x002AEF50
        c.ecx = R32(c.edx);  // 002AEF4C mov ecx, [edx]
        goto loc_002AEF52;  // 002AEF4E jmp 0x002AEF52
    }
    c.ecx = 0u;  // 002AEF50 xor ecx, ecx
loc_002AEF52:
    if (c.edx == 0x8DDA54u) goto loc_002AEF75;  // 002AEF58 jz 0x002AEF75
    if (c.ecx == 0) goto loc_002AEF75;  // 002AEF5C jz 0x002AEF75
    Push(c, c.ebx);  // 002AEF5E push ebx
loc_002AEF60:
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x19u)));  // 002AEF60 mov bl, byte ptr [edx+0x19]
    if ((c.ebx & 0xFF) != 0) {  // 002AEF65 jz 0x002AEF68
        c.eax = c.eax + 1u;  // 002AEF67 inc eax
    }
    if (c.ecx != 0) {  // 002AEF6A jz 0x002AEF74
        c.edx = c.ecx;  // 002AEF6C mov edx, ecx
        c.ecx = R32(c.ecx);  // 002AEF6E mov ecx, [ecx]
        if (c.ecx != 0) goto loc_002AEF60;  // 002AEF72 jnz 0x002AEF60
    }
    c.ebx = Pop(c);  // 002AEF74 pop ebx
loc_002AEF75:
    return Ret(c);  // 002AEF75 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002AEF40) { decomp::XAnim_CountLoaded(ctx); }
