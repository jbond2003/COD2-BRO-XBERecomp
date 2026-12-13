// renderer / ngl_debug, agent 3 round 18: small functions (0x24F840).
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

// R_ClearDebugLines (0024F840): 0x2BFD80 run for each debug line slot
void R_ClearDebugLines(X86Context& c) {
    Push(c, c.esi);  // 0024F840 push esi
    c.esi = 0u;  // 0024F841 xor esi, esi
loc_0024F843:
    c.eax = c.esi + 0x10u;  // 0024F843 lea eax, [esi+0x10]
    Push(c, 0x0u);  // 0024F846 push 0x00
    Push(c, c.eax);  // 0024F848 push eax
    CallAt(c, 0x002BFD80, 0x0024F84E);  // 0024F849 call 0x002BFD80
    c.esp = c.esp + 0x8u;  // 0024F84E add esp, 0x08
    c.esi = c.esi + 1u;  // 0024F851 inc esi
    if (int32_t(c.esi) < int32_t(0x10u)) goto loc_0024F843;  // 0024F855 jl 0x0024F843
    c.esi = Pop(c);  // 0024F857 pop esi
    return Ret(c);  // 0024F858 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0024F840) { decomp::R_ClearDebugLines(ctx); }
