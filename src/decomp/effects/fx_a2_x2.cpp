// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FX_FlushSpawnQueue (002A5940)
// the queued effect spawns (eax: their count +0x910, 0x210 bytes each from +0x920) each spawned (0x2a5810, the queue in edi) and the
// queue emptied. eax: the count as last read
void FX_FlushSpawnQueue(X86Context& c) {
    Push(c, c.esi);  // 002A5940 push esi
    Push(c, c.edi);  // 002A5941 push edi
    c.edi = c.eax;  // 002A5942 mov edi, eax
    c.eax = R32(c.edi + 0x910u);  // 002A5944 mov eax, [edi+0x910]
    c.esi = 0u;  // 002A594A xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_002A596F;  // 002A594E jbe 0x002A596F
    Push(c, c.ebx);  // 002A5950 push ebx
    c.ebx = c.edi + 0x920u;  // 002A5951 lea ebx, [edi+0x920]
loc_002A5957:
    Push(c, c.ebx);  // 002A5957 push ebx
    CallAt(c, 0x002A5810, 0x002A595D);  // 002A5958 call 0x002A5810
    c.eax = R32(c.edi + 0x910u);  // 002A595D mov eax, [edi+0x910]
    c.esi = c.esi + 1u;  // 002A5963 inc esi
    c.ebx = c.ebx + 0x210u;  // 002A5964 add ebx, 0x210
    if (c.esi < c.eax) goto loc_002A5957;  // 002A596C jb 0x002A5957
    c.ebx = Pop(c);  // 002A596E pop ebx
loc_002A596F:
    W32(c.edi + 0x910u, 0x0u);  // 002A596F mov dword ptr [edi+0x910], 0x00
    c.edi = Pop(c);  // 002A5979 pop edi
    c.esi = Pop(c);  // 002A597A pop esi
    return Ret(c);  // 002A597B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002A5940) { decomp::exact::FX_FlushSpawnQueue(ctx); }
