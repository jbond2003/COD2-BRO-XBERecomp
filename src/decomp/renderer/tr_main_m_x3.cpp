// renderer/tr_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00236E70 (00236E70): not in the symbol list
void Func_00236E70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xF4u;  // 00236E70 sub esp, 0xF4
    Push(c, c.esi);  // 00236E76 push esi
    Push(c, c.edi);  // 00236E77 push edi
    c.edi = c.eax;  // 00236E78 mov edi, eax
    ua = c.edi; ub = 0x2u;
    c.esi = c.ecx;  // 00236E7D mov esi, ecx
    if (ua < ub) goto loc_00236F9A;  // 00236E7F jb 0x00236F9A
    if (c.ebx == 0) goto loc_00236F9A;  // 00236E87 jz 0x00236F9A
    Push(c, c.ebp);  // 00236E8D push ebp
    c.ebp = 0u;  // 00236E8E xor ebp, ebp
    c.edi = c.edi - 1u;  // 00236E90 dec edi
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.ebx));  // 00236E91 imul edi, ebx
    W32(c.esp + 0xCu, c.ebp);  // 00236E94 mov [esp+0x0C], ebp
    c.edi = c.edi + c.esi;  // 00236E98 add edi, esi
    // 00236E9A lea ebx, [ebx] (filler)
loc_00236EA0:
    c.eax = c.edi;  // 00236EA0 mov eax, edi
    c.eax = c.eax - c.esi;  // 00236EA2 sub eax, esi
    c.edx = 0u;  // 00236EA4 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ebx; if (!d) x86_trap(c, 0x236EA6, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x236EA6, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00236EA6 div ebx
    c.eax = c.eax + 1u;  // 00236EA8 inc eax
    if (c.eax > 0x8u) goto loc_00236ECD;  // 00236EAC jnbe 0x00236ECD
    c.eax = c.edi;  // 00236EAE mov eax, edi
    CallAt(c, 0x00234FE0, 0x00236EB5);  // 00236EB0 call 0x00234FE0
loc_00236EB5:
    c.ebp = c.ebp - 1u;  // 00236EB5 dec ebp
    ua = c.ebp;
    W32(c.esp + 0xCu, c.ebp);  // 00236EB6 mov [esp+0x0C], ebp
    if (int32_t(ua) < 0) goto loc_00236F99;  // 00236EBA js 0x00236F99
    c.esi = R32(c.esp + c.ebp * 4 + 0x10u);  // 00236EC0 mov esi, [esp+ebp*4+0x10]
    c.edi = R32(c.esp + c.ebp * 4 + 0x88u);  // 00236EC4 mov edi, [esp+ebp*4+0x88]
    goto loc_00236EA0;  // 00236ECB jmp 0x00236EA0
loc_00236ECD:
    c.edx = R32(c.esi);  // 00236ECD mov edx, [esi]
    c.eax = c.eax >> 1u;  // 00236ECF shr eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ebx));  // 00236ED1 imul eax, ebx
    c.ecx = R32(c.eax + c.esi * 1);  // 00236ED4 mov ecx, [eax+esi*1]
    c.eax = c.eax + c.esi;  // 00236ED7 add eax, esi
    W32(c.eax, c.edx);  // 00236ED9 mov [eax], edx
    c.edx = R32(c.esi + 0x4u);  // 00236EDB mov edx, [esi+0x04]
    W32(c.esi, c.ecx);  // 00236EDE mov [esi], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00236EE0 mov ecx, [eax+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00236EE3 mov [eax+0x04], edx
    W32(c.esi + 0x4u, c.ecx);  // 00236EE6 mov [esi+0x04], ecx
    c.ecx = c.esi;  // 00236EE9 mov ecx, esi
    c.eax = c.edi + c.ebx * 1;  // 00236EEB lea eax, [edi+ebx*1]
    // 00236EEE mov edi, edi (filler)
loc_00236EF0:
    c.ecx = c.ecx + c.ebx;  // 00236EF0 add ecx, ebx
    if (c.ecx > c.edi) goto loc_00236F00;  // 00236EF4 jnbe 0x00236F00
    c.edx = R32(c.ecx);  // 00236EF6 mov edx, [ecx]
    if (c.edx <= R32(c.esi)) goto loc_00236EF0;  // 00236EFA jbe 0x00236EF0
    // 00236EFC lea esp, [esp] (filler)
loc_00236F00:
    c.eax = c.eax - c.ebx;  // 00236F00 sub eax, ebx
    if (c.eax > c.esi) {  // 00236F04 jbe 0x00236F0C
        c.edx = R32(c.eax);  // 00236F06 mov edx, [eax]
        if (c.edx >= R32(c.esi)) goto loc_00236F00;  // 00236F0A jnb 0x00236F00
    }
    ua = c.eax; ub = c.ecx;
    c.ebp = R32(c.eax);  // 00236F0E mov ebp, [eax]
    if (ua >= ub) {  // 00236F10 jb 0x00236F26
        c.edx = R32(c.ecx);  // 00236F12 mov edx, [ecx]
        W32(c.ecx, c.ebp);  // 00236F14 mov [ecx], ebp
        c.ebp = R32(c.eax + 0x4u);  // 00236F16 mov ebp, [eax+0x04]
        W32(c.eax, c.edx);  // 00236F19 mov [eax], edx
        c.edx = R32(c.ecx + 0x4u);  // 00236F1B mov edx, [ecx+0x04]
        W32(c.ecx + 0x4u, c.ebp);  // 00236F1E mov [ecx+0x04], ebp
        W32(c.eax + 0x4u, c.edx);  // 00236F21 mov [eax+0x04], edx
        goto loc_00236EF0;  // 00236F24 jmp 0x00236EF0
    }
    c.edx = R32(c.esi);  // 00236F26 mov edx, [esi]
    W32(c.esi, c.ebp);  // 00236F28 mov [esi], ebp
    c.ebp = R32(c.eax + 0x4u);  // 00236F2A mov ebp, [eax+0x04]
    W32(c.eax, c.edx);  // 00236F2D mov [eax], edx
    c.edx = R32(c.esi + 0x4u);  // 00236F2F mov edx, [esi+0x04]
    W32(c.esi + 0x4u, c.ebp);  // 00236F32 mov [esi+0x04], ebp
    W32(c.eax + 0x4u, c.edx);  // 00236F35 mov [eax+0x04], edx
    c.edx = c.eax;  // 00236F38 mov edx, eax
    c.edx = c.edx - c.esi;  // 00236F3A sub edx, esi
    c.ebp = c.edi;  // 00236F3C mov ebp, edi
    c.ebp = c.ebp - c.ecx;  // 00236F3E sub ebp, ecx
    c.edx = c.edx - 1u;  // 00236F40 dec edx
    ua = c.edx; ub = c.ebp;
    c.ebp = R32(c.esp + 0xCu);  // 00236F43 mov ebp, [esp+0x0C]
    if (int32_t(ua) >= int32_t(ub)) {  // 00236F47 jl 0x00236F71
        c.edx = c.esi + c.ebx * 1;  // 00236F49 lea edx, [esi+ebx*1]
        if (c.edx < c.eax) {  // 00236F4E jnb 0x00236F62
            c.eax = c.eax - c.ebx;  // 00236F50 sub eax, ebx
            W32(c.esp + c.ebp * 4 + 0x10u, c.esi);  // 00236F52 mov [esp+ebp*4+0x10], esi
            W32(c.esp + c.ebp * 4 + 0x88u, c.eax);  // 00236F56 mov [esp+ebp*4+0x88], eax
            c.ebp = c.ebp + 1u;  // 00236F5D inc ebp
            W32(c.esp + 0xCu, c.ebp);  // 00236F5E mov [esp+0x0C], ebp
        }
        if (c.ecx >= c.edi) goto loc_00236EB5;  // 00236F64 jnb 0x00236EB5
        c.esi = c.ecx;  // 00236F6A mov esi, ecx
        goto loc_00236EA0;  // 00236F6C jmp 0x00236EA0
    }
    if (c.ecx < c.edi) {  // 00236F73 jnb 0x00236F85
        W32(c.esp + c.ebp * 4 + 0x10u, c.ecx);  // 00236F75 mov [esp+ebp*4+0x10], ecx
        W32(c.esp + c.ebp * 4 + 0x88u, c.edi);  // 00236F79 mov [esp+ebp*4+0x88], edi
        c.ebp = c.ebp + 1u;  // 00236F80 inc ebp
        W32(c.esp + 0xCu, c.ebp);  // 00236F81 mov [esp+0x0C], ebp
    }
    c.ecx = c.esi + c.ebx * 1;  // 00236F85 lea ecx, [esi+ebx*1]
    if (c.ecx >= c.eax) goto loc_00236EB5;  // 00236F8A jnb 0x00236EB5
    c.eax = c.eax - c.ebx;  // 00236F90 sub eax, ebx
    c.edi = c.eax;  // 00236F92 mov edi, eax
    goto loc_00236EA0;  // 00236F94 jmp 0x00236EA0
loc_00236F99:
    c.ebp = Pop(c);  // 00236F99 pop ebp
loc_00236F9A:
    c.edi = Pop(c);  // 00236F9A pop edi
    c.esi = Pop(c);  // 00236F9B pop esi
    c.esp = c.esp + 0xF4u;  // 00236F9C add esp, 0xF4
    return Ret(c);  // 00236FA2 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00236E70) { decomp::exact::Func_00236E70(ctx); }
