// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Phys_FindBodyForEntity (002253B0)
// the physics body (+8) of the record (list 0x008fccf0, count 0x008fcde4) whose entity (+4) is entity, or 0
void Phys_FindBodyForEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x8FCDE4u);  // 002253B0 mov ecx, [0x008FCDE4]
    c.eax = 0x8FCCF0u;  // 002253B6 mov eax, 0x8FCCF0
    c.ecx = c.ecx * 4 + 0x8FCCF0u;  // 002253BB lea ecx, [ecx*4+0x8FCCF0]
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 002253C4 push esi
    if (ua == ub) goto loc_002253D5;  // 002253C5 jz 0x002253D5
loc_002253C7:
    c.esi = R32(c.eax);  // 002253C7 mov esi, [eax]
    if (R32(c.esi + 0x4u) == c.edx) goto loc_002253D9;  // 002253CC jz 0x002253D9
    c.eax = c.eax + 0x4u;  // 002253CE add eax, 0x04
    if (c.ecx != c.eax) goto loc_002253C7;  // 002253D3 jnz 0x002253C7
loc_002253D5:
    c.eax = 0u;  // 002253D5 xor eax, eax
    c.esi = Pop(c);  // 002253D7 pop esi
    return Ret(c);  // 002253D8 ret
loc_002253D9:
    c.eax = R32(c.eax);  // 002253D9 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 002253DB mov eax, [eax+0x08]
    c.esi = Pop(c);  // 002253DE pop esi
    return Ret(c);  // 002253DF ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002253B0) { decomp::exact::Phys_FindBodyForEntity(ctx); }
