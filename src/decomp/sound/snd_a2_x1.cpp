// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SoundBankManager_DeletingDtor (0001C320)
// the sound bank manager (ecx) destroyed (0x2b6d60), given back to the heap (0x428d0) when `flags` bit 0 is set
void SoundBankManager_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001C320 push esi
    c.esi = c.ecx;  // 0001C321 mov esi, ecx
    Push(c, c.esi);  // 0001C323 push esi
    CallAt(c, 0x002B6D60, 0x0001C329);  // 0001C324 call 0x002B6D60
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001C32E jz 0x0001C339
        Push(c, c.esi);  // 0001C330 push esi
        CallAt(c, 0x000428D0, 0x0001C336);  // 0001C331 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001C336 add esp, 0x04
    }
    c.eax = c.esi;  // 0001C339 mov eax, esi
    c.esi = Pop(c);  // 0001C33B pop esi
    return Ret(c, 0x4);  // 0001C33C ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001C320) { decomp::exact::SoundBankManager_DeletingDtor(ctx); }
