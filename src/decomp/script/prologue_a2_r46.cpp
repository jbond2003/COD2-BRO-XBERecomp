// script / PROLOGUE mission section, agent 2 round 46: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_SwapLodModelDefault_4230C0 (004230C0): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x41BC10) with (a, b, the word at 0x922EA4) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_prologue_SwapLodModelDefault_4230C0(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 004230C0 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x8u);  // 004230C5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 004230C9 mov edx, [esp+0x04]
    Push(c, c.eax);  // 004230CD push eax
    Push(c, c.ecx);  // 004230CE push ecx
    Push(c, c.ecx);  // 004230CF push ecx
    c.eax = c.esp;  // 004230D0 mov eax, esp
    W32(c.eax, c.edx);  // 004230D2 mov [eax], edx
    CallAt(c, 0x0041BC10, 0x004230D9);  // 004230D4 call 0x0041BC10
    c.esp = c.esp + 0xCu;  // 004230D9 add esp, 0x0C
    return Ret(c);  // 004230DC ret
}

// BroLvl_prologue_SwapLodModelDefault_431FF0 (00431FF0): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x427BD0) with (a, b, the word at 0x922EBC) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_prologue_SwapLodModelDefault_431FF0(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 00431FF0 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x8u);  // 00431FF5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00431FF9 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00431FFD push eax
    Push(c, c.ecx);  // 00431FFE push ecx
    Push(c, c.ecx);  // 00431FFF push ecx
    c.eax = c.esp;  // 00432000 mov eax, esp
    W32(c.eax, c.edx);  // 00432002 mov [eax], edx
    CallAt(c, 0x00427BD0, 0x00432009);  // 00432004 call 0x00427BD0
    c.esp = c.esp + 0xCu;  // 00432009 add esp, 0x0C
    return Ret(c);  // 0043200C ret
}

// BroLvl_prologue_SwapLodModelDefault_437A70 (00437A70): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x42FBD0) with (a, b, the word at 0x922EA4) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_prologue_SwapLodModelDefault_437A70(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 00437A70 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x8u);  // 00437A75 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00437A79 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00437A7D push eax
    Push(c, c.ecx);  // 00437A7E push ecx
    Push(c, c.ecx);  // 00437A7F push ecx
    c.eax = c.esp;  // 00437A80 mov eax, esp
    W32(c.eax, c.edx);  // 00437A82 mov [eax], edx
    CallAt(c, 0x0042FBD0, 0x00437A89);  // 00437A84 call 0x0042FBD0
    c.esp = c.esp + 0xCu;  // 00437A89 add esp, 0x0C
    return Ret(c);  // 00437A8C ret
}

// BroLvl_prologue_SwapLodModelDefault_43D0A0 (0043D0A0): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x431E30) with (a, b, the word at 0x922EBC) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_prologue_SwapLodModelDefault_43D0A0(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 0043D0A0 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x8u);  // 0043D0A5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0043D0A9 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0043D0AD push eax
    Push(c, c.ecx);  // 0043D0AE push ecx
    Push(c, c.ecx);  // 0043D0AF push ecx
    c.eax = c.esp;  // 0043D0B0 mov eax, esp
    W32(c.eax, c.edx);  // 0043D0B2 mov [eax], edx
    CallAt(c, 0x00431E30, 0x0043D0B9);  // 0043D0B4 call 0x00431E30
    c.esp = c.esp + 0xCu;  // 0043D0B9 add esp, 0x0C
    return Ret(c);  // 0043D0BC ret
}

// BroLvl_prologue_SwapLodModelDefault_43D0C0 (0043D0C0): (a, b) a copy of BroLvl_prologue_SwapLodModel (0x431E90) with (a, b, the word at 0x922EBC) (the same code as BroLvl_prologue_SwapLodModelDefault, 0x00441860, of PROLOGUE)
void BroLvl_prologue_SwapLodModelDefault_43D0C0(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 0043D0C0 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x8u);  // 0043D0C5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0043D0C9 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0043D0CD push eax
    Push(c, c.ecx);  // 0043D0CE push ecx
    Push(c, c.ecx);  // 0043D0CF push ecx
    c.eax = c.esp;  // 0043D0D0 mov eax, esp
    W32(c.eax, c.edx);  // 0043D0D2 mov [eax], edx
    CallAt(c, 0x00431E90, 0x0043D0D9);  // 0043D0D4 call 0x00431E90
    c.esp = c.esp + 0xCu;  // 0043D0D9 add esp, 0x0C
    return Ret(c);  // 0043D0DC ret
}

// BroLvl_prologue_TailJump_4581E0_458780 (00458780): a tail jump to LevelScript_prologue_InternalMain (0x4581E0)
void BroLvl_prologue_TailJump_4581E0_458780(X86Context& c) {
    return Jump(c, 0x004581E0);  // 00458780 jmp 0x004581E0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004230C0) { decomp::BroLvl_prologue_SwapLodModelDefault_4230C0(ctx); }
DECOMP_FUNC(00431FF0) { decomp::BroLvl_prologue_SwapLodModelDefault_431FF0(ctx); }
DECOMP_FUNC(00437A70) { decomp::BroLvl_prologue_SwapLodModelDefault_437A70(ctx); }
DECOMP_FUNC(0043D0A0) { decomp::BroLvl_prologue_SwapLodModelDefault_43D0A0(ctx); }
DECOMP_FUNC(0043D0C0) { decomp::BroLvl_prologue_SwapLodModelDefault_43D0C0(ctx); }
DECOMP_FUNC(00458780) { decomp::BroLvl_prologue_TailJump_4581E0_458780(ctx); }
