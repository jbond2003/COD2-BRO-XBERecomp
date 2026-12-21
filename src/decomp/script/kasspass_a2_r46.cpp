// script / KASSPASS mission section, agent 2 round 46: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasspass_TailJump_181CE0_4EAC80 (004EAC80): a tail jump to BroScr_WaitFrame (0x181CE0)
void BroLvl_kasspass_TailJump_181CE0_4EAC80(X86Context& c) {
    return Jump(c, 0x00181CE0);  // 004EAC80 jmp 0x00181CE0
}

// BroLvl_kasspass_Call4FB4F0_False_5079E0 (005079E0): (a) 0x4FB4F0 (a, false) (the same code as BroLvl_oran_Call489F40_False, 0x0048ACE0, of ORAN)
void BroLvl_kasspass_Call4FB4F0_False_5079E0(X86Context& c) {
    Push(c, c.ecx);  // 005079E0 push ecx
    c.eax = c.esp;  // 005079E1 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005079E3 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x8u);  // 005079E6 mov eax, [esp+0x08]
    Push(c, c.eax);  // 005079EA push eax
    CallAt(c, 0x004FB4F0, 0x005079F0);  // 005079EB call 0x004FB4F0
    c.esp = c.esp + 0x8u;  // 005079F0 add esp, 0x08
    return Ret(c);  // 005079F3 ret
}

// BroLvl_kasspass_TailJump_52AFE0_52B430 (0052B430): a tail jump to BroLvl_kasserine_pass_LevelScript_kasserine_pass_InternalMain_WaitLoop_52AFE0 (0x52AFE0)
void BroLvl_kasspass_TailJump_52AFE0_52B430(X86Context& c) {
    return Jump(c, 0x0052AFE0);  // 0052B430 jmp 0x0052AFE0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EAC80) { decomp::BroLvl_kasspass_TailJump_181CE0_4EAC80(ctx); }
DECOMP_FUNC(005079E0) { decomp::BroLvl_kasspass_Call4FB4F0_False_5079E0(ctx); }
DECOMP_FUNC(0052B430) { decomp::BroLvl_kasspass_TailJump_52AFE0_52B430(ctx); }
