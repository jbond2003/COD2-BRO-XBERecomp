// ui/ui_panel: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Panel_DeletingDtor (000121D0)
// Panel's deleting destructor (the panel in esi): cleared, freed with flags bit 0; returns the panel
void Panel_DeletingDtor(X86Context& c) {
    c.eax = c.esi;  // 000121D0 mov eax, esi
    CallAt(c, 0x00316620, 0x000121D7);  // 000121D2 call 0x00316620
    c.eax = R32(c.esi + 0xCu);  // 000121D7 mov eax, [esi+0x0C]
    if (c.eax != 0) {  // 000121DC jz 0x000121EE
        Push(c, c.eax);  // 000121DE push eax
        CallAt(c, 0x000939B0, 0x000121E4);  // 000121DF call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000121E4 add esp, 0x04
        W32(c.esi + 0xCu, 0x0u);  // 000121E7 mov dword ptr [esi+0x0C], 0x00
    }
    c.eax = R32(c.esi);  // 000121EE mov eax, [esi]
    if (c.eax != 0) {  // 000121F2 jz 0x00012203
        Push(c, c.eax);  // 000121F4 push eax
        CallAt(c, 0x000939B0, 0x000121FA);  // 000121F5 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000121FA add esp, 0x04
        W32(c.esi, 0x0u);  // 000121FD mov dword ptr [esi], 0x00
    }
    if ((uint32_t(R8(c.esp + 0x4u)) & 0x1u) != 0) {  // 00012208 jz 0x00012213
        Push(c, c.esi);  // 0001220A push esi
        CallAt(c, 0x000428D0, 0x00012210);  // 0001220B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012210 add esp, 0x04
    }
    c.eax = c.esi;  // 00012213 mov eax, esi
    return Ret(c, 0x4);  // 00012215 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000121D0) { decomp::exact::Panel_DeletingDtor(ctx); }
