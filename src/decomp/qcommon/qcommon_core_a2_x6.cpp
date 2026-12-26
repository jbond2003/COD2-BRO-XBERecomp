// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BitMask64_IndexOfBit (000C56B0)
// BitMask64_IndexOfBit: the index of a bit among the bits set in a 64-bit mask (the set bits below it counted),
// -1 when the bit is not in the mask
void BitMask64_IndexOfBit(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000C56B0 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 000C56B4 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000C56B5 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000C56B9 push esi
    c.esi = R32(c.eax);  // 000C56BA mov esi, [eax]
    Push(c, c.edi);  // 000C56BC push edi
    c.edi = R32(c.eax + 0x4u);  // 000C56BD mov edi, [eax+0x04]
    c.eax = c.esi;  // 000C56C0 mov eax, esi
    c.ecx = c.edi;  // 000C56C2 mov ecx, edi
    c.eax = c.eax & c.edx;  // 000C56C4 and eax, edx
    c.ecx = c.ecx & c.ebx;  // 000C56C6 and ecx, ebx
    if (c.eax != c.edx) goto loc_000C56F4;  // 000C56CA jnz 0x000C56F4
    if (c.ecx != c.ebx) goto loc_000C56F4;  // 000C56CE jnz 0x000C56F4
    Push(c, 0x0u);  // 000C56D0 push 0x00
    Push(c, 0x2u);  // 000C56D2 push 0x02
    Push(c, c.ebx);  // 000C56D4 push ebx
    Push(c, c.edx);  // 000C56D5 push edx
    CallAt(c, 0x001F1170, 0x000C56DB);  // 000C56D6 call 0x001F1170
    c.eax = c.eax + 0xFFFFFFFFu;  // 000C56DB add eax, 0xFFFFFFFF
    c.edx = c.edx + 0xFFFFFFFFu + (c.eax != 0xFFFFFFFFu ? 1u : 0u);  // adc edx, 0xFFFFFFFF
    c.edx = c.edx & c.edi;  // 000C56E1 and edx, edi
    c.eax = c.eax & c.esi;  // 000C56E3 and eax, esi
    Push(c, c.edx);  // 000C56E5 push edx
    Push(c, c.eax);  // 000C56E6 push eax
    CallAt(c, 0x000C5560, 0x000C56EC);  // 000C56E7 call 0x000C5560
    c.esp = c.esp + 0x8u;  // 000C56EC add esp, 0x08
    c.edi = Pop(c);  // 000C56EF pop edi
    c.esi = Pop(c);  // 000C56F0 pop esi
    c.eax = c.eax - 1u;  // 000C56F1 dec eax
    c.ebx = Pop(c);  // 000C56F2 pop ebx
    return Ret(c);  // 000C56F3 ret
loc_000C56F4:
    c.edi = Pop(c);  // 000C56F4 pop edi
    c.esi = Pop(c);  // 000C56F5 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C56F6 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C56F9 pop ebx
    return Ret(c);  // 000C56FA ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C56B0) { decomp::exact::BitMask64_IndexOfBit(ctx); }
