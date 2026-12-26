// ui/fe_options: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AdvancedOptionsMenu_ResumeGame (00331590)
// AdvancedOptionsMenu_ResumeGame: the advanced settings applied (0x331340), the pause flag 0x95f919 cleared, the
// bindings rebuilt (0x2b6ba0 with the table 0x95f4c4 in eax), the config written, the subtitle setting taken from
// the profile
void AdvancedOptionsMenu_ResumeGame(X86Context& c) {
    Push(c, c.esi);  // 00331590 push esi
    c.esi = c.ecx;  // 00331591 mov esi, ecx
    CallAt(c, 0x00331340, 0x00331598);  // 00331593 call 0x00331340
    c.eax = R32(0x95F4C4u);  // 00331598 mov eax, [0x0095F4C4]
    W8(0x95F919u, uint8_t(0x0u));  // 0033159D mov byte ptr [0x0095F919], 0x00
    CallAt(c, 0x002B6BA0, 0x003315A9);  // 003315A4 call 0x002B6BA0
    Push(c, 0x1u);  // 003315A9 push 0x01
    Push(c, 0x82E098u);  // 003315AB push 0x82E098
    Push(c, 0x82CA00u);  // 003315B0 push 0x82CA00
    CallAt(c, 0x0029C030, 0x003315BA);  // 003315B5 call 0x0029C030
    c.eax = R32(0x95F8FCu);  // 003315BA mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003315BF mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 003315C2 mov edx, [ecx]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x40u)));  // 003315C4 mov al, byte ptr [edx+0x40]
    c.esp = c.esp + 0xCu;  // 003315C7 add esp, 0x0C
    W8(0x8DCE69u, uint8_t((c.eax & 0xFF)));  // 003315CA mov byte ptr [0x008DCE69], al
    c.esi = Pop(c);  // 003315CF pop esi
    return Ret(c, 0x4);  // 003315D0 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00331590) { decomp::exact::AdvancedOptionsMenu_ResumeGame(ctx); }
