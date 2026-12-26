// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00042E60 (00042E60): not in the symbol list
void Func_00042E60(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00042E60 mov ecx, [esp+0x04]
    if (c.ecx == 0) goto loc_00042E89;  // 00042E66 jz 0x00042E89
    c.eax = R32(c.ecx - 0x4u);  // 00042E68 mov eax, [ecx-0x04]
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 00042E6D jz 0x00042E76
        c.eax = c.eax & 0xFFFFFFFCu;  // 00042E6F and eax, 0xFFFFFFFC
        c.eax = c.eax - 0x8u;  // 00042E72 sub eax, 0x08
        return Ret(c);  // 00042E75 ret
    }
    c.edx = c.eax;  // 00042E76 mov edx, eax
    c.edx = c.edx & 0xFFFFFFFEu;  // 00042E78 and edx, 0xFFFFFFFE
    if ((uint32_t(R8(c.edx + c.ecx * 1 - 0x4u)) & 0x1u) == 0) goto loc_00042E89;  // 00042E80 jz 0x00042E89
    c.eax = c.eax & 0xFFFFFFFCu;  // 00042E82 and eax, 0xFFFFFFFC
    c.eax = c.eax - 0x4u;  // 00042E85 sub eax, 0x04
    return Ret(c);  // 00042E88 ret
loc_00042E89:
    c.eax = 0u;  // 00042E89 xor eax, eax
    return Ret(c);  // 00042E8B ret
}

// Func_00042E90 (00042E90): not in the symbol list
void Func_00042E90(X86Context& c) {
    c.eax = 0x2000u;  // 00042E90 mov eax, 0x2000
    return Ret(c);  // 00042E95 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00042E60) { decomp::exact::Func_00042E60(ctx); }
DECOMP_FUNC(00042E90) { decomp::exact::Func_00042E90(ctx); }
