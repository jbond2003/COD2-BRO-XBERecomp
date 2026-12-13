// game / g_main, agent 3 round 17: small functions (0x2B11E0).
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

// G_AddToAmmoCounts (002B11E0): (edx the counts, esi the amount) the amount added to each used slot's count within
// 0..max
void G_AddToAmmoCounts(X86Context& c) {
    c.ecx = 0u;  // 002B11E0 xor ecx, ecx
loc_002B11E2:
    c.eax = 0x1u;  // 002B11E2 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002B11E7 shl eax, cl
    if ((c.edi & c.eax) != 0) {  // 002B11EB jz 0x002B1201
        c.eax = uint32_t(R8(c.ecx + c.edx * 1 + 0x4u));  // 002B11ED movzx eax, byte ptr [ecx+edx*1+0x04]
        c.eax = c.eax + c.esi;  // 002B11F2 add eax, esi
        if (int32_t(c.eax) < 0) goto loc_002B1207;  // 002B11F4 js 0x002B1207
        if (int32_t(c.eax) > int32_t(0xFFu)) goto loc_002B1207;  // 002B11FB jnle 0x002B1207
        W8(c.ecx + c.edx * 1 + 0x4u, uint8_t((c.eax & 0xFF)));  // 002B11FD mov byte ptr [ecx+edx*1+0x04], al
    }
    c.ecx = c.ecx + 1u;  // 002B1201 inc ecx
    if (c.ecx < 0x4u) goto loc_002B11E2;  // 002B1205 jb 0x002B11E2
loc_002B1207:
    return Ret(c);  // 002B1207 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002B11E0) { decomp::G_AddToAmmoCounts(ctx); }
