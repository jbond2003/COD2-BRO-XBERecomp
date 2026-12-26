// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Alloc24Fill2 (001E4570)
// DynArray_Alloc24_FillUndefined_2: count 24-byte slots, each three undefined words, two undefined floats and an
// undefined word
void Alloc24Fill2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001E4570 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001E4574 push esi
    c.esi = c.eax + c.eax * 2;  // 001E4575 lea esi, [eax+eax*2]
    c.esi = c.esi << 3u;  // 001E4578 shl esi, 0x03
    Push(c, 0x4u);  // 001E457B push 0x04
    Push(c, c.esi);  // 001E457D push esi
    CallAt(c, 0x002FB3D0, 0x001E4583);  // 001E457E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 001E4583 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 001E4586 add esp, 0x08
    if (c.eax == c.edx) goto loc_001E45DE;  // 001E458B jz 0x001E45DE
    c.ecx = c.eax + 0x8u;  // 001E458D lea ecx, [eax+0x08]
loc_001E4590:
    c.esi = c.ecx - 0x8u;  // 001E4590 lea esi, [ecx-0x08]
    if (c.esi != 0) {  // 001E4595 jz 0x001E45D4
        c.esi = R32(0x922EB4u);  // 001E4597 mov esi, [0x00922EB4]
        W32(c.ecx - 0x8u, c.esi);  // 001E459D mov [ecx-0x08], esi
        c.esi = R32(0x922EB4u);  // 001E45A0 mov esi, [0x00922EB4]
        W32(c.ecx - 0x4u, c.esi);  // 001E45A6 mov [ecx-0x04], esi
        c.esi = R32(0x922EB4u);  // 001E45A9 mov esi, [0x00922EB4]
        W32(c.ecx, c.esi);  // 001E45AF mov [ecx], esi
        LoadSS(c, 0, R32(0x922EACu));  // 001E45B1 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 001E45B9 movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 001E45BE movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 001E45C6 movss [ecx+0x08], xmm0
        c.esi = R32(0x922EC0u);  // 001E45CB mov esi, [0x00922EC0]
        W32(c.ecx + 0xCu, c.esi);  // 001E45D1 mov [ecx+0x0C], esi
    }
    c.ecx = c.ecx + 0x18u;  // 001E45D4 add ecx, 0x18
    c.esi = c.ecx - 0x8u;  // 001E45D7 lea esi, [ecx-0x08]
    if (c.esi != c.edx) goto loc_001E4590;  // 001E45DC jnz 0x001E4590
loc_001E45DE:
    c.esi = Pop(c);  // 001E45DE pop esi
    return Ret(c, 0x8);  // 001E45DF ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001E4570) { decomp::exact::Alloc24Fill2(ctx); }
