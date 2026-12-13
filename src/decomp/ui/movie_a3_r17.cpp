// ui / movie, agent 3 round 17: small functions (0x30FE90, 0x30FEA0, 0x30FEE0).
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

// Movie_NoOp_30FE90 (0030FE90): an empty function (ret)
void Movie_NoOp_30FE90(X86Context& c) {
    return Ret(c);  // 0030FE90 ret
}

// Movie_NoOp_30FEA0 (0030FEA0): an empty function (ret)
void Movie_NoOp_30FEA0(X86Context& c) {
    return Ret(c);  // 0030FEA0 ret
}

// Movie_ReadWordBE (0030FEE0): (edx the cursor, esi the base) the next big-endian 16-bit word read and the cursor moved
void Movie_ReadWordBE(X86Context& c) {
    c.ecx = R32(c.edx);  // 0030FEE0 mov ecx, [edx]
    c.eax = 0u;  // 0030FEE2 xor eax, eax
    SetHigh8(c.eax, uint32_t(R8(c.ecx + c.esi * 1 + 0x1u)));  // 0030FEE4 mov ah, byte ptr [ecx+esi*1+0x01]
    c.ecx = c.ecx + 0x2u;  // 0030FEE8 add ecx, 0x02
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.esi * 1 - 0x2u)));  // 0030FEEB mov al, byte ptr [ecx+esi*1-0x02]
    W32(c.edx, c.ecx);  // 0030FEEF mov [edx], ecx
    return Ret(c);  // 0030FEF1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030FE90) { decomp::Movie_NoOp_30FE90(ctx); }
DECOMP_FUNC(0030FEA0) { decomp::Movie_NoOp_30FEA0(ctx); }
DECOMP_FUNC(0030FEE0) { decomp::Movie_ReadWordBE(ctx); }
