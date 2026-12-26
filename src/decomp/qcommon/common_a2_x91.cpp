// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Sys_SecondsRaw (002B1C00): () the processor's clock (rdtsc) since the first call times the factor 0x83ED60, in st0; the base is kept at
// 0x98B7F0
void Sys_SecondsRaw(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x8FEF18u)));  // 002B1C00 mov al, byte ptr [0x008FEF18]
    c.esp = c.esp - 0xCu;  // 002B1C05 sub esp, 0x0C
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 002B1C0A push ebp
    Push(c, c.esi);  // 002B1C0B push esi
    Push(c, c.edi);  // 002B1C0C push edi
    if (ua != 0) {  // 002B1C0D jz 0x002B1C3D
        { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002B1C0F rdtsc
        W32(c.esp + 0x10u, c.eax);  // 002B1C11 mov [esp+0x10], eax
        W32(c.esp + 0xCu, c.edx);  // 002B1C15 mov [esp+0x0C], edx
        c.eax = R32(c.esp + 0x10u);  // 002B1C19 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 002B1C1D mov ecx, [esp+0x0C]
        c.esi = 0u;  // 002B1C21 xor esi, esi
        c.edx = 0u;  // 002B1C23 xor edx, edx
        c.esi = c.esi | c.eax;  // 002B1C25 or esi, eax
        c.ecx = c.ecx | c.edx;  // 002B1C27 or ecx, edx
        W32(0x98B7F0u, c.esi);  // 002B1C29 mov [0x0098B7F0], esi
        W32(0x98B7F4u, c.ecx);  // 002B1C2F mov [0x0098B7F4], ecx
        W8(0x8FEF18u, uint8_t((c.edx & 0xFF)));  // 002B1C35 mov byte ptr [0x008FEF18], dl
        goto loc_002B1C49;  // 002B1C3B jmp 0x002B1C49
    }
    c.ecx = R32(0x98B7F4u);  // 002B1C3D mov ecx, [0x0098B7F4]
    c.esi = R32(0x98B7F0u);  // 002B1C43 mov esi, [0x0098B7F0]
loc_002B1C49:
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002B1C49 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 002B1C4B mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 002B1C4F mov [esp+0x10], edx
    c.eax = R32(c.esp + 0x10u);  // 002B1C53 mov eax, [esp+0x10]
    c.edi = R32(c.esp + 0xCu);  // 002B1C57 mov edi, [esp+0x0C]
    c.ebp = 0u;  // 002B1C5B xor ebp, ebp
    c.edx = 0u;  // 002B1C5D xor edx, edx
    c.eax = c.eax | c.ebp;  // 002B1C5F or eax, ebp
    c.edx = c.edx | c.edi;  // 002B1C61 or edx, edi
    c.edx = c.edx - c.esi;  // 002B1C63 sub edx, esi
    c.eax = c.eax - c.ecx - (c.edx + c.esi < c.esi ? 1u : 0u);  // 002B1C65 sbb eax, ecx
    c.ecx = c.eax;  // 002B1C67 mov ecx, eax
    c.eax = c.eax & 0x7FFFFFFFu;  // 002B1C69 and eax, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.edx);  // 002B1C6E mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 002B1C72 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 002B1C76 fild [esp+0x10]
    c.ecx = c.ecx & 0x80000000u;  // 002B1C7A and ecx, 0x80000000
    W32(c.esp + 0x10u, c.ebp);  // 002B1C80 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ecx);  // 002B1C84 mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 002B1C88 fild [esp+0x10]
    c.edi = Pop(c);  // 002B1C8C pop edi
    c.esi = Pop(c);  // 002B1C8D pop esi
    { ST(c, 0) = -ST(c, 0); }  // 002B1C8E fchs
    c.ebp = Pop(c);  // 002B1C90 pop ebp
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B1C91 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B1C93 fmul [0x0083ED60]
    c.esp = c.esp + 0xCu;  // 002B1C99 add esp, 0x0C
    return Ret(c);  // 002B1C9C ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B1C00) { decomp::exact::Sys_SecondsRaw(ctx); }
