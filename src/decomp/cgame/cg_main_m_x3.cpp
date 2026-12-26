// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_002776D0 (002776D0): not in the symbol list
void Func_002776D0(X86Context& c) {
    Push(c, c.esi);  // 002776D0 push esi
    c.esi = 0u;  // 002776D1 xor esi, esi
    c.eax = 0x94CC88u;  // 002776D3 mov eax, 0x94CC88
loc_002776D8:
    if (R32(c.eax) != 0x0u) {  // 002776DB jz 0x002776E1
        W32(c.ecx + c.esi * 4, c.eax);  // 002776DD mov [ecx+esi*4], eax
        c.esi = c.esi + 1u;  // 002776E0 inc esi
    }
    c.eax = c.eax + 0x7Cu;  // 002776E1 add eax, 0x7C
    if (int32_t(c.eax) < int32_t(0x94D448u)) goto loc_002776D8;  // 002776E9 jl 0x002776D8
    Push(c, 0x275AB0u);  // 002776EB push 0x275AB0
    Push(c, 0x4u);  // 002776F0 push 0x04
    Push(c, c.esi);  // 002776F2 push esi
    Push(c, c.ecx);  // 002776F3 push ecx
    CallAt(c, 0x001EF880, 0x002776F9);  // 002776F4 call 0x001EF880
    c.esp = c.esp + 0x10u;  // 002776F9 add esp, 0x10
    c.eax = c.esi;  // 002776FC mov eax, esi
    c.esi = Pop(c);  // 002776FE pop esi
    return Ret(c);  // 002776FF ret
}

// Func_0028BF60 (0028BF60): not in the symbol list
void Func_0028BF60(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ebx + 0x7Cu);  // 0028BF60 mov eax, [ebx+0x7C]
    c.ecx = R32(c.eax + 0xCu);  // 0028BF63 mov ecx, [eax+0x0C]
    Push(c, c.ebp);  // 0028BF66 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0028BF67 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0028BF6B push esi
    c.esi = 0u;  // 0028BF6C xor esi, esi
    ua = c.ecx;
    Push(c, c.edi);  // 0028BF70 push edi
    if (int32_t(ua) == 0) goto loc_0028BF98;  // 0028BF71 jbe 0x0028BF98
    c.edi = 0u;  // 0028BF73 xor edi, edi
loc_0028BF75:
    c.eax = R32(c.eax + 0x8u);  // 0028BF75 mov eax, [eax+0x08]
    Push(c, 0x8u);  // 0028BF78 push 0x08
    c.eax = c.eax + c.edi;  // 0028BF7A add eax, edi
    Push(c, c.eax);  // 0028BF7C push eax
    Push(c, c.ebp);  // 0028BF7D push ebp
    CallAt(c, 0x001EEAF0, 0x0028BF83);  // 0028BF7E call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 0028BF83 add esp, 0x0C
    if (c.eax == 0) goto loc_0028BFA0;  // 0028BF88 jz 0x0028BFA0
    c.eax = R32(c.ebx + 0x7Cu);  // 0028BF8A mov eax, [ebx+0x7C]
    c.ecx = R32(c.eax + 0xCu);  // 0028BF8D mov ecx, [eax+0x0C]
    c.esi = c.esi + 1u;  // 0028BF90 inc esi
    c.edi = c.edi + 0x18u;  // 0028BF91 add edi, 0x18
    if (c.esi < c.ecx) goto loc_0028BF75;  // 0028BF96 jb 0x0028BF75
loc_0028BF98:
    c.edi = Pop(c);  // 0028BF98 pop edi
    c.esi = Pop(c);  // 0028BF99 pop esi
    c.eax = 0u;  // 0028BF9A xor eax, eax
    c.ebp = Pop(c);  // 0028BF9C pop ebp
    return Ret(c, 0x4);  // 0028BF9D ret 0x04
loc_0028BFA0:
    c.edx = R32(c.ebx + 0x7Cu);  // 0028BFA0 mov edx, [ebx+0x7C]
    c.eax = R32(c.edx + 0x8u);  // 0028BFA3 mov eax, [edx+0x08]
    c.edi = Pop(c);  // 0028BFA6 pop edi
    c.ecx = c.esi + c.esi * 2;  // 0028BFA7 lea ecx, [esi+esi*2]
    c.esi = Pop(c);  // 0028BFAA pop esi
    c.eax = c.eax + c.ecx * 8;  // 0028BFAB lea eax, [eax+ecx*8]
    c.ebp = Pop(c);  // 0028BFAE pop ebp
    return Ret(c, 0x4);  // 0028BFAF ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002776D0) { decomp::exact::Func_002776D0(ctx); }
DECOMP_FUNC(0028BF60) { decomp::exact::Func_0028BF60(ctx); }
