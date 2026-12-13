// game / bg_misc, agent 3 round 17: small functions (0x2B5270).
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

// BG_PlayersShareTeam (002B5270): (edx the client) whether the players (0x95F4D8) share the team at +0x718
void BG_PlayersShareTeam(X86Context& c) {
    c.ecx = R32(0x95F4D8u);  // 002B5270 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.edx * 4);  // 002B5276 mov eax, [ecx+edx*4]
    c.eax = R32(c.eax + 0x718u);  // 002B5279 mov eax, [eax+0x718]
    if (c.eax == 0) goto loc_002B5298;  // 002B5281 jz 0x002B5298
loc_002B5283:
    if (c.eax == c.esi) goto loc_002B529B;  // 002B5285 jz 0x002B529B
    if (c.eax == c.edx) goto loc_002B5298;  // 002B5289 jz 0x002B5298
    c.eax = R32(c.ecx + c.eax * 4);  // 002B528B mov eax, [ecx+eax*4]
    c.eax = R32(c.eax + 0x718u);  // 002B528E mov eax, [eax+0x718]
    if (c.eax != 0) goto loc_002B5283;  // 002B5296 jnz 0x002B5283
loc_002B5298:
    c.eax = 0u;  // 002B5298 xor eax, eax
    return Ret(c);  // 002B529A ret
loc_002B529B:
    c.eax = 0x1u;  // 002B529B mov eax, 0x01
    return Ret(c);  // 002B52A0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002B5270) { decomp::BG_PlayersShareTeam(ctx); }
