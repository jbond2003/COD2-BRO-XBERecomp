// script / MONS1 mission section, agent 2 round 46: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_mons1_SwapLodModelDefault_6DF7B0 (006DF7B0): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x6DF730) with (a, b, the word at 0x922EA4) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_mons1_SwapLodModelDefault_6DF7B0(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 006DF7B0 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x8u);  // 006DF7B5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 006DF7B9 mov edx, [esp+0x04]
    Push(c, c.eax);  // 006DF7BD push eax
    Push(c, c.ecx);  // 006DF7BE push ecx
    Push(c, c.ecx);  // 006DF7BF push ecx
    c.eax = c.esp;  // 006DF7C0 mov eax, esp
    W32(c.eax, c.edx);  // 006DF7C2 mov [eax], edx
    CallAt(c, 0x006DF730, 0x006DF7C9);  // 006DF7C4 call 0x006DF730
    c.esp = c.esp + 0xCu;  // 006DF7C9 add esp, 0x0C
    return Ret(c);  // 006DF7CC ret
}

// BroLvl_mons1_TailJump_738BF0_739410 (00739410): a tail jump to 0x738BF0
void BroLvl_mons1_TailJump_738BF0_739410(X86Context& c) {
    return Jump(c, 0x00738BF0);  // 00739410 jmp 0x00738BF0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006DF7B0) { decomp::BroLvl_mons1_SwapLodModelDefault_6DF7B0(ctx); }
DECOMP_FUNC(00739410) { decomp::BroLvl_mons1_TailJump_738BF0_739410(ctx); }
