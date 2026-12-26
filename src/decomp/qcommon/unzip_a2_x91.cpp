// qcommon/unzip: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// unz_StringFileNameCompare (00056BC0): (two names, 1 for case sensitive, else 2) compares two file names of an archive: byte for byte here, or
// without case (0x56B80, by jump)
void unz_StringFileNameCompare(X86Context& c) {
    bool below = false;
    c.eax = R32(c.esp + 0xCu);  // 00056BC0 mov eax, [esp+0x0C]
    if (c.eax == 0) goto loc_00056C08;  // 00056BC6 jz 0x00056C08
    if (c.eax != 0x1u) goto loc_00056C08;  // 00056BCB jnz 0x00056C08
    c.eax = R32(c.esp + 0x4u);  // 00056BCD mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00056BD1 push ebx
    Push(c, c.esi);  // 00056BD2 push esi
    c.esi = R32(c.esp + 0x10u);  // 00056BD3 mov esi, [esp+0x10]
loc_00056BD7:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00056BD7 mov dl, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 00056BD9 mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00056BDB mov cl, dl
    below = (c.edx & 0xFF) < (c.ebx & 0xFF);
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_00056C00;  // 00056BDF jnz 0x00056C00
    if ((c.ecx & 0xFF) != 0) {  // 00056BE3 jz 0x00056BFB
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 00056BE5 mov dl, byte ptr [eax+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 00056BE8 mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 00056BEB mov cl, dl
        below = (c.edx & 0xFF) < (c.ebx & 0xFF);
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_00056C00;  // 00056BEF jnz 0x00056C00
        c.eax = c.eax + 0x2u;  // 00056BF1 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 00056BF4 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_00056BD7;  // 00056BF9 jnz 0x00056BD7
    }
    c.esi = Pop(c);  // 00056BFB pop esi
    c.eax = 0u;  // 00056BFC xor eax, eax
    c.ebx = Pop(c);  // 00056BFE pop ebx
    return Ret(c);  // 00056BFF ret
loc_00056C00:
    c.eax = below ? 0xFFFFFFFFu : 0u;  // 00056C00 sbb eax, eax
    c.esi = Pop(c);  // 00056C02 pop esi
    c.eax = c.eax + 1u - (below ? 1u : 0u);  // 00056C03 sbb eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 00056C06 pop ebx
    return Ret(c);  // 00056C07 ret
loc_00056C08:
    c.eax = R32(c.esp + 0x8u);  // 00056C08 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00056C0C mov edx, [esp+0x04]
    return Jump(c, 0x00056B80);  // 00056C10 jmp 0x00056B80
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00056BC0) { decomp::exact::unz_StringFileNameCompare(ctx); }
