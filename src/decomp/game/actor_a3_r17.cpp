// game / actor, agent 3 round 17: small functions (0x2A9F50).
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

// G_FindStringIndex (002A9F50): (the key) its index in the table at 0x94D4D8, else -1
void G_FindStringIndex(X86Context& c) {
    c.ecx = R32(0x94D4D8u);  // 002A9F50 mov ecx, [0x0094D4D8]
    c.eax = 0u;  // 002A9F56 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002A9F6E;  // 002A9F5A jle 0x002A9F6E
    c.esp = c.esp;  // 002A9F5C lea esp, [esp]
loc_002A9F60:
    if (R32(c.eax * 4 + 0x95C228u) == c.edx) goto loc_002A9F71;  // 002A9F67 jz 0x002A9F71
    c.eax = c.eax + 1u;  // 002A9F69 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002A9F60;  // 002A9F6C jl 0x002A9F60
loc_002A9F6E:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A9F6E or eax, 0xFFFFFFFF
loc_002A9F71:
    return Ret(c);  // 002A9F71 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A9F50) { decomp::G_FindStringIndex(ctx); }
