// ui / fe_main, agent 3 round 21: small functions (0x31B190).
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

// FE_CanCreateProfile (0031B190): 0 when the profiles folder exists, else 1 when 0x31AC60 returns 0
void FE_CanCreateProfile(X86Context& c) {
    CallAt(c, 0x0030C300, 0x0031B195);  // 0031B190 call 0x0030C300
    if ((c.eax & 0xFF) == 0) {  // 0031B197 jnz 0x0031B1A4
        CallAt(c, 0x0031AC60, 0x0031B19E);  // 0031B199 call 0x0031AC60
        c.eax = (c.eax & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 0031B19E neg al; sbb eax, eax
        c.eax = c.eax + 1u;  // 0031B1A2 inc eax
        return Ret(c);  // 0031B1A3 ret
    }
    SetLow8(c.eax, 0u);  // 0031B1A4 xor al, al
    return Ret(c);  // 0031B1A6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0031B190) { decomp::FE_CanCreateProfile(ctx); }
