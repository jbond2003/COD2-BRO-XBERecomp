// ui / fe_setup_special, agent 3 round 20: small functions (0x325670, 0x325690).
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

// FE_SetupBack (00325670): 0x31F6E0 on the 0x95F900 profile and the menu manager sent 0
void FE_SetupBack(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00325670 mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x0032567A);  // 00325675 call 0x0031F6E0
    c.ecx = R32(0x95F8F8u);  // 0032567A mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 00325680 mov eax, [ecx]
    Push(c, 0x0u);  // 00325682 push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x00325687);  // 00325684 call [eax+0x0C]
    return Ret(c);  // 00325687 ret
}

// FE_SetupBack2 (00325690): the second copy: 0x31F6E0 on the 0x95F900 profile and the menu manager sent 0
void FE_SetupBack2(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00325690 mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x0032569A);  // 00325695 call 0x0031F6E0
    c.ecx = R32(0x95F8F8u);  // 0032569A mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 003256A0 mov eax, [ecx]
    Push(c, 0x0u);  // 003256A2 push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x003256A7);  // 003256A4 call [eax+0x0C]
    return Ret(c);  // 003256A7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00325670) { decomp::FE_SetupBack(ctx); }
DECOMP_FUNC(00325690) { decomp::FE_SetupBack2(ctx); }
