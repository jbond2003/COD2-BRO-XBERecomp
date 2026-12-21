// script / PIANLUPO mission section, agent 2 round 46: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_pianlupo_SwapLodModelDefault_6120B0 (006120B0): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x612030) with (a, b, the word at 0x922EA4) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_pianlupo_SwapLodModelDefault_6120B0(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 006120B0 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x8u);  // 006120B5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 006120B9 mov edx, [esp+0x04]
    Push(c, c.eax);  // 006120BD push eax
    Push(c, c.ecx);  // 006120BE push ecx
    Push(c, c.ecx);  // 006120BF push ecx
    c.eax = c.esp;  // 006120C0 mov eax, esp
    W32(c.eax, c.edx);  // 006120C2 mov [eax], edx
    CallAt(c, 0x00612030, 0x006120C9);  // 006120C4 call 0x00612030
    c.esp = c.esp + 0xCu;  // 006120C9 add esp, 0x0C
    return Ret(c);  // 006120CC ret
}

// BroLvl_pianlupo_TailJump_65D3E0_65F530 (0065F530): a tail jump to LevelScript_pianlupo_InternalMain (0x65D3E0)
void BroLvl_pianlupo_TailJump_65D3E0_65F530(X86Context& c) {
    return Jump(c, 0x0065D3E0);  // 0065F530 jmp 0x0065D3E0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006120B0) { decomp::BroLvl_pianlupo_SwapLodModelDefault_6120B0(ctx); }
DECOMP_FUNC(0065F530) { decomp::BroLvl_pianlupo_TailJump_65D3E0_65F530(ctx); }
