// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_EntityList_Compact (0024B140)
// fills the empty places of an entity pointer list (+0x2aac count, +0x2ab0 pointers) with its last entries, each
// moved entity told its new index (+0x228)
void G_EntityList_Compact(X86Context& c) {
    c.ecx = R32(c.eax + 0x2AACu);  // 0024B140 mov ecx, [eax+0x2AAC]
    c.edx = 0u;  // 0024B146 xor edx, edx
    if (int32_t(c.ecx) <= 0) goto loc_0024B197;  // 0024B14A jle 0x0024B197
    Push(c, c.esi);  // 0024B14C push esi
    c.esi = c.eax + 0x2AB0u;  // 0024B14D lea esi, [eax+0x2AB0]
loc_0024B153:
    if (R32(c.esi) != 0x0u) goto loc_0024B188;  // 0024B156 jnz 0x0024B188
    c.ecx = R32(c.eax + 0x2AACu);  // 0024B158 mov ecx, [eax+0x2AAC]
    if (c.ecx != 0) {  // 0024B160 jz 0x0024B169
        c.ecx = c.ecx - 1u;  // 0024B162 dec ecx
        W32(c.eax + 0x2AACu, c.ecx);  // 0024B163 mov [eax+0x2AAC], ecx
    }
    c.ecx = R32(c.eax + 0x2AACu);  // 0024B169 mov ecx, [eax+0x2AAC]
    c.ecx = R32(c.eax + c.ecx * 4 + 0x2AB0u);  // 0024B16F mov ecx, [eax+ecx*4+0x2AB0]
    if (c.ecx != 0) {  // 0024B178 jz 0x0024B184
        W32(c.ecx + 0x228u, c.edx);  // 0024B17A mov [ecx+0x228], edx
        W32(c.esi, c.ecx);  // 0024B180 mov [esi], ecx
        goto loc_0024B188;  // 0024B182 jmp 0x0024B188
    }
    c.edx = c.edx - 1u;  // 0024B184 dec edx
    c.esi = c.esi - 0x4u;  // 0024B185 sub esi, 0x04
loc_0024B188:
    c.ecx = R32(c.eax + 0x2AACu);  // 0024B188 mov ecx, [eax+0x2AAC]
    c.edx = c.edx + 1u;  // 0024B18E inc edx
    c.esi = c.esi + 0x4u;  // 0024B18F add esi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0024B153;  // 0024B194 jl 0x0024B153
    c.esi = Pop(c);  // 0024B196 pop esi
loc_0024B197:
    return Ret(c);  // 0024B197 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024B140) { decomp::exact::G_EntityList_Compact(ctx); }
