// qcommon / stream, agent 3 round 16: small functions (0x28C330).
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

// Stream_StripTrailing (0028C330): (ecx the string) its trailing characters trimmed
void Stream_StripTrailing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.ecx)); ub = 0x0u;
    c.eax = c.ecx;  // 0028C333 mov eax, ecx
    if (ua == ub) goto loc_0028C33F;  // 0028C335 jz 0x0028C33F
loc_0028C337:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0028C337 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0028C33A inc eax
    if ((c.edx & 0xFF) != 0) goto loc_0028C337;  // 0028C33D jnz 0x0028C337
loc_0028C33F:
    if (uint32_t(R8(c.eax)) == 0x2Eu) goto loc_0028C351;  // 0028C342 jz 0x0028C351
loc_0028C344:
    if (c.eax <= c.ecx) goto loc_0028C351;  // 0028C346 jbe 0x0028C351
    SetLow8(c.edx, uint32_t(R8(c.eax - 0x1u)));  // 0028C348 mov dl, byte ptr [eax-0x01]
    c.eax = c.eax - 1u;  // 0028C34B dec eax
    if ((c.edx & 0xFF) != 0x2Eu) goto loc_0028C344;  // 0028C34F jnz 0x0028C344
loc_0028C351:
    return Ret(c);  // 0028C351 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0028C330) { decomp::Stream_StripTrailing(ctx); }
