// ui / fe_special, agent 3 round 17: small functions (0x30CCA0).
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

// UI_SpecialSignal2 (0030CCA0): (ecx the menu) its owner's (+8) +0xC called with 2
void UI_SpecialSignal2(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8u);  // 0030CCA0 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 0030CCA3 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x2u);  // 0030CCA5 mov dword ptr [esp+0x04], 0x02
    return Jump(c, R32(c.eax + 0xCu));  // 0030CCAD jmp [eax+0x0C]
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030CCA0) { decomp::UI_SpecialSignal2(ctx); }
