// script / BUCHHOLZ mission section, agent 2 round 46: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_CallFlak88Explode_773CC0 (00773CC0): BroLvl_buchholz_Flak88Explode (0x7720F0) called with its stack argument (the same code as BroLvl_kasspass_Call516F90, 0x00517050, of KASSPASS)
void BroLvl_buchholz_CallFlak88Explode_773CC0(X86Context& c) {
    Push(c, c.ecx);  // 00773CC0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00773CC1 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 00773CC5 mov eax, esp
    W32(c.eax, c.ecx);  // 00773CC7 mov [eax], ecx
    CallAt(c, 0x007720F0, 0x00773CCE);  // 00773CC9 call 0x007720F0
    c.ecx = Pop(c);  // 00773CCE pop ecx
    return Ret(c);  // 00773CCF ret
}

// BroLvl_buchholz_DistantFlakFxOnLevel_77FCC0 (0077FCC0): a copy of BroLvl_prologue_DistantFlakFx (0x77EBB0) with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_buchholz_DistantFlakFxOnLevel_77FCC0(X86Context& c) {
    c.eax = R32(0x922078u);  // 0077FCC0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077FCC7 jz 0x0077FCDA
        c.eax = c.eax + 0x4u;  // 0077FCC9 add eax, 0x04
        c.eax = R32(c.eax);  // 0077FCCC mov eax, [eax]
        Push(c, c.ecx);  // 0077FCCE push ecx
        c.ecx = c.esp;  // 0077FCCF mov ecx, esp
        W32(c.ecx, c.eax);  // 0077FCD1 mov [ecx], eax
        CallAt(c, 0x0077EBB0, 0x0077FCD8);  // 0077FCD3 call 0x0077EBB0
        c.ecx = Pop(c);  // 0077FCD8 pop ecx
        return Ret(c);  // 0077FCD9 ret
    }
    c.eax = 0u;  // 0077FCDA xor eax, eax
    c.eax = R32(c.eax);  // 0077FCDC mov eax, [eax]
    Push(c, c.ecx);  // 0077FCDE push ecx
    c.ecx = c.esp;  // 0077FCDF mov ecx, esp
    W32(c.ecx, c.eax);  // 0077FCE1 mov [ecx], eax
    CallAt(c, 0x0077EBB0, 0x0077FCE8);  // 0077FCE3 call 0x0077EBB0
    c.ecx = Pop(c);  // 0077FCE8 pop ecx
    return Ret(c);  // 0077FCE9 ret
}

// BroLvl_buchholz_TailJump_7897C0_789EC0 (00789EC0): a tail jump to 0x7897C0
void BroLvl_buchholz_TailJump_7897C0_789EC0(X86Context& c) {
    return Jump(c, 0x007897C0);  // 00789EC0 jmp 0x007897C0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00773CC0) { decomp::BroLvl_buchholz_CallFlak88Explode_773CC0(ctx); }
DECOMP_FUNC(0077FCC0) { decomp::BroLvl_buchholz_DistantFlakFxOnLevel_77FCC0(ctx); }
DECOMP_FUNC(00789EC0) { decomp::BroLvl_buchholz_TailJump_7897C0_789EC0(ctx); }
