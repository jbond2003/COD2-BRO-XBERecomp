// anim/anim_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AnimWeights_Construct (0001CD80)
// AnimWeights_Construct: the weights (esi) for the anim tree (eax): its count (+0x7c) of zeroed floats, allocated
// 4-aligned at +8; this in eax
void AnimWeights_Construct(X86Context& c) {
    Push(c, c.edi);  // 0001CD80 push edi
    W32(c.esi + 0x4u, c.eax);  // 0001CD81 mov [esi+0x04], eax
    W32(c.esi, 0x832758u);  // 0001CD84 mov dword ptr [esi], 0x832758
    c.eax = R32(c.eax + 0x7Cu);  // 0001CD8A mov eax, [eax+0x7C]
    Push(c, 0x0u);  // 0001CD8D push 0x00
    c.eax = c.eax << 2u;  // 0001CD8F shl eax, 0x02
    Push(c, 0x4u);  // 0001CD92 push 0x04
    Push(c, c.eax);  // 0001CD94 push eax
    CallAt(c, 0x00093950, 0x0001CD9A);  // 0001CD95 call 0x00093950
    c.ecx = R32(c.esi + 0x4u);  // 0001CD9A mov ecx, [esi+0x04]
    c.edi = c.eax;  // 0001CD9D mov edi, eax
    W32(c.esi + 0x8u, c.edi);  // 0001CD9F mov [esi+0x08], edi
    c.ecx = R32(c.ecx + 0x7Cu);  // 0001CDA2 mov ecx, [ecx+0x7C]
    c.ecx = c.ecx << 2u;  // 0001CDA5 shl ecx, 0x02
    c.edx = c.ecx;  // 0001CDA8 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0001CDAA shr ecx, 0x02
    c.eax = 0u;  // 0001CDAD xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 0001CDAF rep stosd
    c.ecx = c.edx;  // 0001CDB1 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0001CDB3 and ecx, 0x03
    c.esp = c.esp + 0xCu;  // 0001CDB6 add esp, 0x0C
    x86_rep_stos(c, kernel::g_base, 1);  // 0001CDB9 rep stosb
    c.eax = c.esi;  // 0001CDBB mov eax, esi
    c.edi = Pop(c);  // 0001CDBD pop edi
    return Ret(c);  // 0001CDBE ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001CD80) { decomp::exact::AnimWeights_Construct(ctx); }
