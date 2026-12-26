// game/bg_misc: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// PM_ClipIsEmpty (002BC5E0)
void PM_ClipIsEmpty(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002BC5E0 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 002BC5E5 mov edx, [eax+ecx*4]
    c.eax = R32(c.edx + 0x5A0u);  // 002BC5E8 mov eax, [edx+0x5A0]
    c.ecx = R32(0x92EFF4u);  // 002BC5EE mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002BC5F4 mov edx, [ecx]
    Push(c, c.esi);  // 002BC5F6 push esi
    c.esi = R32(c.edx + c.eax * 4 + 0x280u);  // 002BC5F7 mov esi, [edx+eax*4+0x280]
    c.ecx = 0u;  // 002BC5FE xor ecx, ecx
    SetLow8(c.ecx, (c.esi == 0) ? 1u : 0u);  // 002BC602 setz cl
    c.esi = Pop(c);  // 002BC605 pop esi
    c.eax = c.ecx;  // 002BC606 mov eax, ecx
    return Ret(c);  // 002BC608 ret
}

// PM_GetClipAmmo (002BC610)
// the player's ammo in the weapon's clip; whether it is empty; amount taken from it (returns the clip's address)
void PM_GetClipAmmo(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002BC610 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 002BC615 mov edx, [eax+ecx*4]
    c.eax = R32(c.edx + 0x5A0u);  // 002BC618 mov eax, [edx+0x5A0]
    c.ecx = R32(0x92EFF4u);  // 002BC61E mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002BC624 mov edx, [ecx]
    c.eax = R32(c.edx + c.eax * 4 + 0x280u);  // 002BC626 mov eax, [edx+eax*4+0x280]
    return Ret(c);  // 002BC62D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BC5E0) { decomp::exact::PM_ClipIsEmpty(ctx); }
DECOMP_FUNC(002BC610) { decomp::exact::PM_GetClipAmmo(ctx); }
