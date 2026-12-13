// server / sv, agent 3 round 19: small functions (0x2C00B0).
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

// SV_SetLoadingState (002C00B0): the 0x95F678 flags cleared, the loading flag set, 0x2FC2A0 called with 0x8DD1D8 and
// the front end sent message 6
void SV_SetLoadingState(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002C00B0 xor al, al
    W8(0x95F678u, uint8_t((c.eax & 0xFF)));  // 002C00B2 mov byte ptr [0x0095F678], al
    W8(0x95F679u, uint8_t((c.eax & 0xFF)));  // 002C00B7 mov byte ptr [0x0095F679], al
    c.eax = R32(0x95F4E0u);  // 002C00BC mov eax, [0x0095F4E0]
    Push(c, 0x8DD1D8u);  // 002C00C1 push 0x8DD1D8
    W8(c.eax, uint8_t(0x1u));  // 002C00C6 mov byte ptr [eax], 0x01
    CallAt(c, 0x002FC2A0, 0x002C00CE);  // 002C00C9 call 0x002FC2A0
    c.ecx = R32(0x95F8FCu);  // 002C00CE mov ecx, [0x0095F8FC]
    W8(0x95F919u, uint8_t(0x1u));  // 002C00D4 mov byte ptr [0x0095F919], 0x01
    c.edx = R32(c.ecx + 0x4u);  // 002C00DB mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x18u);  // 002C00DE mov eax, [edx+0x18]
    W32(c.eax + 0x58u, 0x2u);  // 002C00E1 mov dword ptr [eax+0x58], 0x02
    c.ecx = R32(0x95F8FCu);  // 002C00E8 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx);  // 002C00EE mov edx, [ecx]
    Push(c, 0x6u);  // 002C00F0 push 0x06
    W8(0x95F508u, uint8_t(0x1u));  // 002C00F2 mov byte ptr [0x0095F508], 0x01
    CallAt(c, R32(c.edx + 0xCu), 0x002C00FC);  // 002C00F9 call [edx+0x0C]
    return Ret(c);  // 002C00FC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002C00B0) { decomp::SV_SetLoadingState(ctx); }
