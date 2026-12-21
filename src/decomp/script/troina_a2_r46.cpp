// script / TROINA mission section, agent 2 round 46: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_DistantFlakFxOnLevel_68F920 (0068F920): a copy of BroLvl_prologue_DistantFlakFx (0x68F7E0) with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_troina_DistantFlakFxOnLevel_68F920(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0068F920 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068F927 jz 0x0068F93A
        c.eax = c.eax + 0x4u;  // 0068F929 add eax, 0x04
        c.eax = R32(c.eax);  // 0068F92C mov eax, [eax]
        Push(c, c.ecx);  // 0068F92E push ecx
        c.ecx = c.esp;  // 0068F92F mov ecx, esp
        W32(c.ecx, c.eax);  // 0068F931 mov [ecx], eax
        CallAt(c, 0x0068F7E0, 0x0068F938);  // 0068F933 call 0x0068F7E0
        c.ecx = Pop(c);  // 0068F938 pop ecx
        return Ret(c);  // 0068F939 ret
    }
    c.eax = 0u;  // 0068F93A xor eax, eax
    c.eax = R32(c.eax);  // 0068F93C mov eax, [eax]
    Push(c, c.ecx);  // 0068F93E push ecx
    c.ecx = c.esp;  // 0068F93F mov ecx, esp
    W32(c.ecx, c.eax);  // 0068F941 mov [ecx], eax
    CallAt(c, 0x0068F7E0, 0x0068F948);  // 0068F943 call 0x0068F7E0
    c.ecx = Pop(c);  // 0068F948 pop ecx
    return Ret(c);  // 0068F949 ret
}

// BroLvl_troina_TailJump_68FD50_6901F0 (006901F0): a tail jump to BroLvl_troina_LevelScript_troina_InternalMain_WaitLoop_68FD50 (0x68FD50)
void BroLvl_troina_TailJump_68FD50_6901F0(X86Context& c) {
    return Jump(c, 0x0068FD50);  // 006901F0 jmp 0x0068FD50
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0068F920) { decomp::BroLvl_troina_DistantFlakFxOnLevel_68F920(ctx); }
DECOMP_FUNC(006901F0) { decomp::BroLvl_troina_TailJump_68FD50_6901F0(ctx); }
