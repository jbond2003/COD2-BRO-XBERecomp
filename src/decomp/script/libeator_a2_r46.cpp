// script / LIBEATOR mission section, agent 2 round 46: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_libeator_DistantFlakFxOnLevel_5B2CA0 (005B2CA0): a copy of BroLvl_prologue_DistantFlakFx (0x5B22C0) with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_libeator_DistantFlakFxOnLevel_5B2CA0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005B2CA0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B2CA7 jz 0x005B2CBA
        c.eax = c.eax + 0x4u;  // 005B2CA9 add eax, 0x04
        c.eax = R32(c.eax);  // 005B2CAC mov eax, [eax]
        Push(c, c.ecx);  // 005B2CAE push ecx
        c.ecx = c.esp;  // 005B2CAF mov ecx, esp
        W32(c.ecx, c.eax);  // 005B2CB1 mov [ecx], eax
        CallAt(c, 0x005B22C0, 0x005B2CB8);  // 005B2CB3 call 0x005B22C0
        c.ecx = Pop(c);  // 005B2CB8 pop ecx
        return Ret(c);  // 005B2CB9 ret
    }
    c.eax = 0u;  // 005B2CBA xor eax, eax
    c.eax = R32(c.eax);  // 005B2CBC mov eax, [eax]
    Push(c, c.ecx);  // 005B2CBE push ecx
    c.ecx = c.esp;  // 005B2CBF mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2CC1 mov [ecx], eax
    CallAt(c, 0x005B22C0, 0x005B2CC8);  // 005B2CC3 call 0x005B22C0
    c.ecx = Pop(c);  // 005B2CC8 pop ecx
    return Ret(c);  // 005B2CC9 ret
}

// BroLvl_libeator_TailJump_5B33A0_5B3C70 (005B3C70): a tail jump to 0x5B33A0
void BroLvl_libeator_TailJump_5B33A0_5B3C70(X86Context& c) {
    return Jump(c, 0x005B33A0);  // 005B3C70 jmp 0x005B33A0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B2CA0) { decomp::BroLvl_libeator_DistantFlakFxOnLevel_5B2CA0(ctx); }
DECOMP_FUNC(005B3C70) { decomp::BroLvl_libeator_TailJump_5B33A0_5B3C70(ctx); }
