// renderer / tr_main, agent 3 round 17: small functions (0x30F290).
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

// R_WidenString (0030F290): (edx the string, ecx the out) the string widened to 16-bit characters
void R_WidenString(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0030F290 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) == 0) goto loc_0030F2A7;  // 0030F294 jz 0x0030F2A7
loc_0030F296:
    SetLow16(c.eax, uint32_t(int32_t(int8_t((c.eax & 0xFF)))));  // 0030F296 movsx ax, al
    c.edx = c.edx + 1u;  // 0030F29A inc edx
    W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 0030F29B mov word ptr [ecx], ax
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0030F29E mov al, byte ptr [edx]
    c.ecx = c.ecx + 0x2u;  // 0030F2A0 add ecx, 0x02
    if ((c.eax & 0xFF) != 0) goto loc_0030F296;  // 0030F2A5 jnz 0x0030F296
loc_0030F2A7:
    W16(c.ecx, uint16_t(0x0u));  // 0030F2A7 mov word ptr [ecx], 0x00
    return Ret(c);  // 0030F2AC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030F290) { decomp::R_WidenString(ctx); }
