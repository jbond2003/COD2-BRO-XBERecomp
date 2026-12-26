// ui/movie: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Movie_DrawFrame (0030FE00)
// Movie_DrawFrame: the same, eax 4 with the movie off, -1 without a movie, else the movie's frame step's
void Movie_DrawFrame(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0030FE00 mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) {  // 0030FE07 jz 0x0030FE0F
        c.eax = 0x4u;  // 0030FE09 mov eax, 0x04
        return Ret(c);  // 0030FE0E ret
    }
    c.ecx = R32(0x95F454u);  // 0030FE0F mov ecx, [0x0095F454]
    if (c.ecx == 0) {  // 0030FE17 jnz 0x0030FE1D
        c.eax = c.eax | 0xFFFFFFFFu;  // 0030FE19 or eax, 0xFFFFFFFF
        return Ret(c);  // 0030FE1C ret
    }
    c.eax = R32(c.ecx);  // 0030FE1D mov eax, [ecx]
    Push(c, c.esi);  // 0030FE1F push esi
    CallAt(c, R32(c.eax + 0x8u), 0x0030FE23);  // 0030FE20 call [eax+0x08]
    c.esi = c.eax;  // 0030FE23 mov esi, eax
    CallAt(c, 0x0030FCA0, 0x0030FE2A);  // 0030FE25 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0030FE2A mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0030FE35);  // 0030FE30 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0030FE35 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0030FE3B push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0030FE3C mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0030FE44);  // 0030FE3F call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0030FE44 add esp, 0x04
    c.eax = c.esi;  // 0030FE47 mov eax, esi
    c.esi = Pop(c);  // 0030FE49 pop esi
    return Ret(c);  // 0030FE4A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0030FE00) { decomp::exact::Movie_DrawFrame(ctx); }
