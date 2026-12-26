// ui/fe_special: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SinglePlayerMenu_Update (00336460)
// SinglePlayerMenu_Update: the loading pump run; unless the front end is shut (0x95f91e) the menu updated and its
// +0x44 flag cleared
void SinglePlayerMenu_Update(X86Context& c) {
    Push(c, c.esi);  // 00336460 push esi
    c.esi = c.ecx;  // 00336461 mov esi, ecx
    CallAt(c, 0x00331FB0, 0x00336468);  // 00336463 call 0x00331FB0
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00336468 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 0033646F jnz 0x00336481
        c.eax = R32(c.esp + 0x8u);  // 00336471 mov eax, [esp+0x08]
        Push(c, c.eax);  // 00336475 push eax
        c.ecx = c.esi;  // 00336476 mov ecx, esi
        CallAt(c, 0x00314BA0, 0x0033647D);  // 00336478 call 0x00314BA0
        W8(c.esi + 0x44u, uint8_t(0x0u));  // 0033647D mov byte ptr [esi+0x44], 0x00
    }
    c.esi = Pop(c);  // 00336481 pop esi
    return Ret(c, 0x4);  // 00336482 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00336460) { decomp::exact::SinglePlayerMenu_Update(ctx); }
