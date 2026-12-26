// qcommon / stream, agent 3 round 17: small functions (0x2AEB90).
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

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Stream_HasFileEntry (002AEB90): (ecx the stream, the name) true when an entry of the list matches
static void Stream_HasFileEntry(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002AEB93 jb 0x002AEB97
        c.eax = 0u;  // 002AEB95 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x8u);  // 002AEB97 mov ecx, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AEB9A imul eax, eax, 0x38
    c.eax = R32(c.eax + c.ecx * 1 + 0x28u);  // 002AEB9D mov eax, [eax+ecx*1+0x28]
    if (c.eax == 0) goto loc_002AEBC2;  // 002AEBA3 jz 0x002AEBC2
    c.ecx = c.eax + 0x4u;  // 002AEBA5 lea ecx, [eax+0x04]
    c.eax = R32(c.ecx);  // 002AEBA8 mov eax, [ecx]
    if (c.eax == 0) goto loc_002AEBC2;  // 002AEBAC jz 0x002AEBC2
    c.edx = R32(c.esp + 0x4u);  // 002AEBAE mov edx, [esp+0x04]
    c.edx = R32(c.edx);  // 002AEBB2 mov edx, [edx]
loc_002AEBB4:
    if (c.eax == c.edx) goto loc_002AEBC5;  // 002AEBB6 jz 0x002AEBC5
    c.eax = R32(c.ecx + 0xCu);  // 002AEBB8 mov eax, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 002AEBBB add ecx, 0x0C
    if (c.eax != 0) goto loc_002AEBB4;  // 002AEBC0 jnz 0x002AEBB4
loc_002AEBC2:
    SetLow8(c.eax, 0u);  // 002AEBC2 xor al, al
    return Ret(c);  // 002AEBC4 ret
loc_002AEBC5:
    SetLow8(c.eax, 0x1u);  // 002AEBC5 mov al, 0x01
    return Ret(c);  // 002AEBC7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AEB90) { decomp::exact::Stream_HasFileEntry(ctx); }
