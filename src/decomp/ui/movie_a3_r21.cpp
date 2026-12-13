// ui / movie, agent 3 round 21: small functions (0x30FEB0).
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

// Movie_OutsideTolerance (0030FEB0): (xmm0 and xmm1 the two times) 1 when their difference is above the tolerance at
// [esp+4]
void Movie_OutsideTolerance(X86Context& c) {
    bool be_a3 = false;
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 0030FEB3 jb 0x0030FEC4
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0030FEB5 subss xmm0, xmm1
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0030FEB9 movss xmm1, dword ptr [esp+0x04]
        be_a3 = !(c.xmm[1].f[0] > c.xmm[0].f[0]);  // 0030FEBF comiss xmm1, xmm0
        goto loc_0030FED1;  // 0030FEC2 jmp 0x0030FED1
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0030FEC4 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0030FEC8 movss xmm0, dword ptr [esp+0x04]
    be_a3 = !(c.xmm[0].f[0] > c.xmm[1].f[0]);  // 0030FECE comiss xmm0, xmm1
loc_0030FED1:
    if (!be_a3) {  // 0030FED1 jbe 0x0030FED9 (below or equal, or unordered)
        c.eax = 0x1u;  // 0030FED3 mov eax, 0x01
        return Ret(c);  // 0030FED8 ret
    }
    c.eax = 0u;  // 0030FED9 xor eax, eax
    return Ret(c);  // 0030FEDB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030FEB0) { decomp::Movie_OutsideTolerance(ctx); }
