// client / cl, agent 3 round 20: small functions (0x32DE80).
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

// CL_ResumeAfterPrompt (0032DE80): (esi the prompt) method 0xC with -1; when done, S_ResumeAllChannels and Cvar_Set2;
// bit 4 of +0x20 cleared
void CL_ResumeAfterPrompt(X86Context& c) {
    c.eax = R32(c.esi);  // 0032DE80 mov eax, [esi]
    Push(c, 0xFFFFFFFFu);  // 0032DE82 push 0xFFFFFFFF
    c.ecx = c.esi;  // 0032DE84 mov ecx, esi
    CallAt(c, R32(c.eax + 0xCu), 0x0032DE89);  // 0032DE86 call [eax+0x0C]
    if ((uint32_t(R8(c.esi + 0x20u)) & 0x1u) == 0) {  // 0032DE8D jnz 0x0032DEAD
        c.eax = R32(0x95F4C4u);  // 0032DE8F mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x0032DE99);  // 0032DE94 call 0x002B6BA0
        Push(c, 0x1u);  // 0032DE99 push 0x01
        Push(c, 0x82E098u);  // 0032DE9B push 0x82E098
        Push(c, 0x82CA00u);  // 0032DEA0 push 0x82CA00
        CallAt(c, 0x0029C030, 0x0032DEAA);  // 0032DEA5 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0032DEAA add esp, 0x0C
    }
    W8(c.esi + 0x20u, uint8_t(uint32_t(R8(c.esi + 0x20u)) & 0xFBu));  // 0032DEAD and byte ptr [esi+0x20], 0xFB
    return Ret(c);  // 0032DEB1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0032DE80) { decomp::CL_ResumeAfterPrompt(ctx); }
