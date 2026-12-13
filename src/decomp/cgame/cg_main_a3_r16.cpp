// cgame / cg_main, agent 3 round 16: small functions (0x275A80, 0x275ED0).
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

// CG_ClearObjectives (00275A80): the first word of each 0x7C-byte objective from 0x94CC88 cleared
void CG_ClearObjectives(X86Context& c) {
    c.ecx = 0u;  // 00275A80 xor ecx, ecx
    c.eax = 0u;  // 00275A82 xor eax, eax
    goto loc_00275A90;  // 00275A84 jmp 0x00275A90
loc_00275A90:
    W32(c.eax + 0x94CC88u, c.ecx);  // 00275A90 mov [eax+0x94CC88], ecx
    c.eax = c.eax + 0x7Cu;  // 00275A96 add eax, 0x7C
    if (c.eax < 0x7C0u) goto loc_00275A90;  // 00275A9E jb 0x00275A90
    return Ret(c);  // 00275AA0 ret
}

// CG_CountColorCodes (00275ED0): (edx the string) its length without the ^colour codes
void CG_CountColorCodes(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 00275ED0 mov cl, byte ptr [edx]
    c.eax = 0u;  // 00275ED2 xor eax, eax
    if ((c.ecx & 0xFF) == 0) goto loc_00275EFF;  // 00275ED6 jz 0x00275EFF
loc_00275ED8:
    if (uint32_t(R8(c.edx)) != 0x5Eu) goto loc_00275EF8;  // 00275EDB jnz 0x00275EF8
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 00275EDD mov cl, byte ptr [edx+0x01]
    if ((c.ecx & 0xFF) == 0) goto loc_00275EF8;  // 00275EE2 jz 0x00275EF8
    if ((c.ecx & 0xFF) == 0x5Eu) goto loc_00275EF8;  // 00275EE7 jz 0x00275EF8
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x30u)) goto loc_00275EF8;  // 00275EEC jl 0x00275EF8
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x39u)) goto loc_00275EF8;  // 00275EF1 jnle 0x00275EF8
    c.edx = c.edx + 0x2u;  // 00275EF3 add edx, 0x02
    goto loc_00275EFA;  // 00275EF6 jmp 0x00275EFA
loc_00275EF8:
    c.eax = c.eax + 1u;  // 00275EF8 inc eax
    c.edx = c.edx + 1u;  // 00275EF9 inc edx
loc_00275EFA:
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_00275ED8;  // 00275EFD jnz 0x00275ED8
loc_00275EFF:
    return Ret(c);  // 00275EFF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00275A80) { decomp::CG_ClearObjectives(ctx); }
DECOMP_FUNC(00275ED0) { decomp::CG_CountColorCodes(ctx); }
