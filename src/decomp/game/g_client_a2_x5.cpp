// game/g_client: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_ClientInVehicle (0024BAD0)
// G_ClientInVehicle: 1 when the player rides a vehicle whose def is not of type 5 and has no open seat (+0x3c 0);
// ecx and edx as the game leaves them
void G_ClientInVehicle(X86Context& c) {
    c.eax = R32(c.ecx + 0x23Cu);  // 0024BAD0 mov eax, [ecx+0x23C]
    if (c.eax == 0) goto loc_0024BB2A;  // 0024BAD8 jz 0x0024BB2A
    c.eax = R32(c.eax + 0xC0u);  // 0024BADA mov eax, [eax+0xC0]
    if ((c.eax & 0x100000u) == 0) goto loc_0024BB2A;  // 0024BAE5 jz 0x0024BB2A
    if ((c.eax & 0x400000u) != 0) goto loc_0024BB2A;  // 0024BAEC jnz 0x0024BB2A
    c.eax = c.ecx + 0x1A0u;  // 0024BAEE lea eax, [ecx+0x1A0]
    if (R32(c.eax) == 0x0u) goto loc_0024BB2A;  // 0024BAF7 jz 0x0024BB2A
    CallAt(c, 0x00013860, 0x0024BAFE);  // 0024BAF9 call 0x00013860
    c.eax = R32(c.eax + 0x248u);  // 0024BAFE mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_0024BB2A;  // 0024BB06 jz 0x0024BB2A
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 0024BB08 movsx eax, word ptr [eax+0x178]
    c.eax = R32(c.eax * 4 + 0x950A28u);  // 0024BB0F mov eax, [eax*4+0x950A28]
    if (uint32_t(R16(c.eax + 0x20u)) == 0x5u) goto loc_0024BB2A;  // 0024BB1B jz 0x0024BB2A
    c.ecx = R32(c.eax + 0x3Cu);  // 0024BB1D mov ecx, [eax+0x3C]
    if (c.ecx != 0) goto loc_0024BB2A;  // 0024BB22 jnz 0x0024BB2A
    c.eax = 0x1u;  // 0024BB24 mov eax, 0x01
    return Ret(c);  // 0024BB29 ret
loc_0024BB2A:
    c.eax = 0u;  // 0024BB2A xor eax, eax
    return Ret(c);  // 0024BB2C ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024BAD0) { decomp::exact::G_ClientInVehicle(ctx); }
