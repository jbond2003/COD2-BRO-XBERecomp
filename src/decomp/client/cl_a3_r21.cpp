// client / cl, agent 3 round 21: small functions (0x221120, 0x2ABE30).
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

// CL_TestUserFlags (00221120): (ecx the client; ret 4) the flag word of the user (index eax, 0 when +0x4470 is 1) at
// +0x6C in 0xFE8-byte records tested against the mask; 1 when any bit is set
void CL_TestUserFlags(X86Context& c) {
    if (R32(c.ecx + 0x4470u) == 0x1u) {  // 00221127 jnz 0x0022112B
        c.eax = 0u;  // 00221129 xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022112B imul eax, eax, 0xFE8
    c.eax = R32(c.eax + c.ecx * 1 + 0x6Cu);  // 00221131 mov eax, [eax+ecx*1+0x6C]
    c.eax = c.eax & R32(c.esp + 0x4u);  // 00221135 and eax, [esp+0x04]
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 00221139 neg eax; sbb eax, eax
    c.eax = 0u - c.eax;  // 0022113D neg eax
    return Ret(c, 0x4);  // 0022113F ret 0x04
}

// CL_IsServerLocal (002ABE30): 0 or 1 by the server state's +0x20 (1, 2), otherwise 1 when it matches 0x933FD0
void CL_IsServerLocal(X86Context& c) {
    c.eax = R32(0x929C04u);  // 002ABE30 mov eax, [0x00929C04]
    c.eax = R32(c.eax + 0x20u);  // 002ABE35 mov eax, [eax+0x20]
    if (c.eax == 0x1u) {  // 002ABE3B jnz 0x002ABE40
        SetLow8(c.eax, 0u);  // 002ABE3D xor al, al
        return Ret(c);  // 002ABE3F ret
    }
    if (c.eax == 0x2u) {  // 002ABE43 jnz 0x002ABE48
        SetLow8(c.eax, 0x1u);  // 002ABE45 mov al, 0x01
        return Ret(c);  // 002ABE47 ret
    }
    c.ecx = R32(0x934C70u);  // 002ABE48 mov ecx, [0x00934C70]
    c.eax = R32(c.ecx + 0x20u);  // 002ABE4E mov eax, [ecx+0x20]
    c.eax = c.eax ^ R32(0x933FD0u);  // 002ABE51 xor eax, [0x00933FD0]
    c.eax = 0u - c.eax;  // 002ABE57 neg eax
    SetLow8(c.eax, c.eax != 0 ? 0xFFu : 0u);  // sbb al, al (the carry of the neg)
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 002ABE5B inc al
    return Ret(c);  // 002ABE5D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00221120) { decomp::CL_TestUserFlags(ctx); }
DECOMP_FUNC(002ABE30) { decomp::CL_IsServerLocal(ctx); }
