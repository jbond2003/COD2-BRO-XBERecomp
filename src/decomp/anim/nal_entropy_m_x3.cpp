// anim/nal_entropy: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0008FFF0 (0008FFF0): not in the symbol list
void Func_0008FFF0(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0008FFF0 mov edx, [esp+0x04]
    c.ecx = uint32_t(R8(c.edx + 0x4u));  // 0008FFF4 movzx ecx, byte ptr [edx+0x04]
    Push(c, c.ebx);  // 0008FFF8 push ebx
    Push(c, c.esi);  // 0008FFF9 push esi
    Push(c, c.edi);  // 0008FFFA push edi
    c.edi = R32(c.edx);  // 0008FFFB mov edi, [edx]
    c.eax = c.edi;  // 0008FFFD mov eax, edi
    c.eax = c.eax & 0x3u;  // 0008FFFF and eax, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00090002 and edi, 0xFFFFFFFC
    c.esi = R32(c.edi);  // 00090005 mov esi, [edi]
    return Jump(c, 0x00090007);  // 00090005 runs on into 00090007
}

// Func_000900E0 (000900E0): not in the symbol list
void Func_000900E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000900E0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000900E4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000900E8 push ebx
    Push(c, c.ebp);  // 000900E9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000900EA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000900EE push esi
    return Jump(c, 0x000900EF);  // 000900EE runs on into 000900EF
}

// Func_000901D3 (000901D3): not in the symbol list
void Func_000901D3(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 000901D3 mov eax, [esp+0x14]
    return Jump(c, 0x000901D7);  // 000901D3 runs on into 000901D7
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008FFF0) { decomp::exact::Func_0008FFF0(ctx); }
DECOMP_FUNC(000900E0) { decomp::exact::Func_000900E0(ctx); }
DECOMP_FUNC(000901D3) { decomp::exact::Func_000901D3(ctx); }
