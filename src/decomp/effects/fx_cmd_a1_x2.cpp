// effects/fx_cmd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FX_CallComponentsById_00296B80 (00296B80)
// every effect in a list with the id (+0x4c) has each of its components called through their table (+0x14 with
// one argument, or +8 with two); the two locals keep the index and the place in the list; eax the list
void FX_CallComponentsById_00296B80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00296B80 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00296B83 mov eax, [esp+0x0C]
    ua = R32(c.eax); ub = 0x0u;
    W32(c.esp + 0x4u, 0x0u);  // 00296B8A mov dword ptr [esp+0x04], 0x00
    if (ua <= ub) goto loc_00296BF9;  // 00296B92 jbe 0x00296BF9
    Push(c, c.ebx);  // 00296B94 push ebx
    Push(c, c.ebp);  // 00296B95 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 00296B96 mov ebp, [esp+0x20]
    Push(c, c.esi);  // 00296B9A push esi
    c.ecx = c.eax + 0x4u;  // 00296B9B lea ecx, [eax+0x04]
    Push(c, c.edi);  // 00296B9E push edi
    W32(c.esp + 0x10u, c.ecx);  // 00296B9F mov [esp+0x10], ecx
loc_00296BA3:
    c.edx = R32(c.esp + 0x10u);  // 00296BA3 mov edx, [esp+0x10]
    c.ebx = R32(c.edx);  // 00296BA7 mov ebx, [edx]
    c.ecx = R32(c.esp + 0x20u);  // 00296BA9 mov ecx, [esp+0x20]
    if (R32(c.ebx + 0x4Cu) != c.ecx) goto loc_00296BDB;  // 00296BB0 jnz 0x00296BDB
    c.ecx = R32(c.ebx);  // 00296BB2 mov ecx, [ebx]
    c.esi = 0u;  // 00296BB4 xor esi, esi
    if (int32_t(c.ecx) == 0) goto loc_00296BDB;  // 00296BB8 jbe 0x00296BDB
    c.edi = c.ebx + 0x4u;  // 00296BBA lea edi, [ebx+0x04]
    // 00296BBD lea ecx, [ecx] (filler)
loc_00296BC0:
    c.ecx = R32(c.edi);  // 00296BC0 mov ecx, [edi]
    c.eax = R32(c.esp + 0x24u);  // 00296BC2 mov eax, [esp+0x24]
    c.edx = R32(c.ecx);  // 00296BC6 mov edx, [ecx]
    Push(c, c.ebp);  // 00296BC8 push ebp
    Push(c, c.eax);  // 00296BC9 push eax
    CallAt(c, R32(c.edx + 0x8u), 0x00296BCD);  // 00296BCA call [edx+0x08]
    c.eax = R32(c.ebx);  // 00296BCD mov eax, [ebx]
    c.esi = c.esi + 1u;  // 00296BCF inc esi
    c.edi = c.edi + 0x4u;  // 00296BD0 add edi, 0x04
    if (c.esi < c.eax) goto loc_00296BC0;  // 00296BD5 jb 0x00296BC0
    c.eax = R32(c.esp + 0x1Cu);  // 00296BD7 mov eax, [esp+0x1C]
loc_00296BDB:
    c.ecx = R32(c.esp + 0x14u);  // 00296BDB mov ecx, [esp+0x14]
    c.esi = R32(c.esp + 0x10u);  // 00296BDF mov esi, [esp+0x10]
    c.edx = R32(c.eax);  // 00296BE3 mov edx, [eax]
    c.ecx = c.ecx + 1u;  // 00296BE5 inc ecx
    c.esi = c.esi + 0x4u;  // 00296BE6 add esi, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);  // 00296BEB mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.esi);  // 00296BEF mov [esp+0x10], esi
    if (ua < ub) goto loc_00296BA3;  // 00296BF3 jb 0x00296BA3
    c.edi = Pop(c);  // 00296BF5 pop edi
    c.esi = Pop(c);  // 00296BF6 pop esi
    c.ebp = Pop(c);  // 00296BF7 pop ebp
    c.ebx = Pop(c);  // 00296BF8 pop ebx
loc_00296BF9:
    c.esp = c.esp + 0x8u;  // 00296BF9 add esp, 0x08
    return Ret(c, 0x10);  // 00296BFC ret 0x10
}

// FxInstance_Init (00296D80)
// an effect instance (eax) set up for an owner (ecx), with the next serial number (0x95f5b8, never 0 in it)
void FxInstance_Init(X86Context& c) {
    W32(c.eax + 0x44u, c.ecx);  // 00296D80 mov [eax+0x44], ecx
    c.ecx = R32(0x95F5B8u);  // 00296D83 mov ecx, [0x0095F5B8]
    c.edx = 0u;  // 00296D89 xor edx, edx
    c.ecx = c.ecx + 1u;  // 00296D8B inc ecx
    W32(c.eax + 0x4Cu, c.ecx);  // 00296D8C mov [eax+0x4C], ecx
    W32(0x95F5B8u, c.ecx);  // 00296D8F mov [0x0095F5B8], ecx
    c.ecx = c.edx;  // 00296D95 mov ecx, edx
    c.ecx = c.ecx | 0x2u;  // 00296D97 or ecx, 0x02
    W32(c.eax, c.edx);  // 00296D9A mov [eax], edx
    W32(c.eax + 0x48u, c.edx);  // 00296D9C mov [eax+0x48], edx
    W32(c.eax + 0x50u, c.edx);  // 00296D9F mov [eax+0x50], edx
    W32(c.eax + 0x50u, c.ecx);  // 00296DA2 mov [eax+0x50], ecx
    if (R32(c.eax + 0x4Cu) == c.edx) {  // 00296DA8 jnz 0x00296DB1
        W32(c.eax + 0x4Cu, 0x1u);  // 00296DAA mov dword ptr [eax+0x4C], 0x01
    }
    return Ret(c);  // 00296DB1 ret
}

// Res_Destruct_296DE0 (00296DE0): the vtable set to 0x837728, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_296DE0(X86Context& c) {
    W32(c.ecx, 0x837728u);  // 00296DE0 mov dword ptr [ecx], 0x837728
    return Jump(c, 0x0028D7D0);  // 00296DE6 jmp 0x0028D7D0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00296B80) { decomp::exact::FX_CallComponentsById_00296B80(ctx); }
DECOMP_FUNC(00296D80) { decomp::exact::FxInstance_Init(ctx); }
DECOMP_FUNC(00296DE0) { decomp::exact::Res_Destruct_296DE0(ctx); }
