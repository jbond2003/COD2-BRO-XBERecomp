// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_EntList190_Disable (002A8E40)
// the enabled word of the entity's keyed list entry for key: cleared or set
void G_EntList190_Disable(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x190u);  // 002A8E40 mov edx, [eax+0x190]
    if (c.edx == 0) goto loc_002A8E8B;  // 002A8E48 jz 0x002A8E8B
    Push(c, c.esi);  // 002A8E4A push esi
    c.esi = R32(c.edx);  // 002A8E4B mov esi, [edx]
    c.eax = 0u;  // 002A8E4D xor eax, eax
    if (int32_t(c.esi) == 0) goto loc_002A8E8A;  // 002A8E51 jbe 0x002A8E8A
    Push(c, c.edi);  // 002A8E53 push edi
    c.edi = c.esi;  // 002A8E54 mov edi, esi
    Push(c, c.ebp);  // 002A8E56 push ebp
loc_002A8E57:
    ua = c.eax; ub = c.edi;
    c.ecx = c.eax;  // 002A8E59 mov ecx, eax
    if (ua >= ub) {  // 002A8E5B jb 0x002A8E5F
        c.ecx = 0u;  // 002A8E5D xor ecx, ecx
    }
    c.ebp = R32(c.edx + 0x4u);  // 002A8E5F mov ebp, [edx+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 002A8E62 lea ecx, [ecx+ecx*2]
    if (R32(c.ebp + c.ecx * 4 + 0x4u) != c.ebx) {  // 002A8E69 jz 0x002A8E74
        c.eax = c.eax + 1u;  // 002A8E6B inc eax
        if (c.eax < c.esi) goto loc_002A8E57;  // 002A8E6E jb 0x002A8E57
        c.ebp = Pop(c);  // 002A8E70 pop ebp
        c.edi = Pop(c);  // 002A8E71 pop edi
        c.esi = Pop(c);  // 002A8E72 pop esi
        return Ret(c);  // 002A8E73 ret
    }
    if (c.eax >= R32(c.edx)) {  // 002A8E76 jb 0x002A8E7A
        c.eax = 0u;  // 002A8E78 xor eax, eax
    }
    c.ecx = R32(c.edx + 0x4u);  // 002A8E7A mov ecx, [edx+0x04]
    c.eax = c.eax + c.eax * 2;  // 002A8E7D lea eax, [eax+eax*2]
    c.ebp = Pop(c);  // 002A8E80 pop ebp
    W32(c.ecx + c.eax * 4 + 0x8u, 0x0u);  // 002A8E81 mov dword ptr [ecx+eax*4+0x08], 0x00
    c.edi = Pop(c);  // 002A8E89 pop edi
loc_002A8E8A:
    c.esi = Pop(c);  // 002A8E8A pop esi
loc_002A8E8B:
    return Ret(c);  // 002A8E8B ret
}

// G_EntList190_Enable (002A8E90)
void G_EntList190_Enable(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x190u);  // 002A8E90 mov edx, [eax+0x190]
    if (c.edx == 0) goto loc_002A8EDB;  // 002A8E98 jz 0x002A8EDB
    Push(c, c.esi);  // 002A8E9A push esi
    c.esi = R32(c.edx);  // 002A8E9B mov esi, [edx]
    c.eax = 0u;  // 002A8E9D xor eax, eax
    if (int32_t(c.esi) == 0) goto loc_002A8EDA;  // 002A8EA1 jbe 0x002A8EDA
    Push(c, c.edi);  // 002A8EA3 push edi
    c.edi = c.esi;  // 002A8EA4 mov edi, esi
    Push(c, c.ebp);  // 002A8EA6 push ebp
loc_002A8EA7:
    ua = c.eax; ub = c.edi;
    c.ecx = c.eax;  // 002A8EA9 mov ecx, eax
    if (ua >= ub) {  // 002A8EAB jb 0x002A8EAF
        c.ecx = 0u;  // 002A8EAD xor ecx, ecx
    }
    c.ebp = R32(c.edx + 0x4u);  // 002A8EAF mov ebp, [edx+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 002A8EB2 lea ecx, [ecx+ecx*2]
    if (R32(c.ebp + c.ecx * 4 + 0x4u) != c.ebx) {  // 002A8EB9 jz 0x002A8EC4
        c.eax = c.eax + 1u;  // 002A8EBB inc eax
        if (c.eax < c.esi) goto loc_002A8EA7;  // 002A8EBE jb 0x002A8EA7
        c.ebp = Pop(c);  // 002A8EC0 pop ebp
        c.edi = Pop(c);  // 002A8EC1 pop edi
        c.esi = Pop(c);  // 002A8EC2 pop esi
        return Ret(c);  // 002A8EC3 ret
    }
    if (c.eax >= R32(c.edx)) {  // 002A8EC6 jb 0x002A8ECA
        c.eax = 0u;  // 002A8EC8 xor eax, eax
    }
    c.ecx = R32(c.edx + 0x4u);  // 002A8ECA mov ecx, [edx+0x04]
    c.eax = c.eax + c.eax * 2;  // 002A8ECD lea eax, [eax+eax*2]
    c.ebp = Pop(c);  // 002A8ED0 pop ebp
    W32(c.ecx + c.eax * 4 + 0x8u, 0x1u);  // 002A8ED1 mov dword ptr [ecx+eax*4+0x08], 0x01
    c.edi = Pop(c);  // 002A8ED9 pop edi
loc_002A8EDA:
    c.esi = Pop(c);  // 002A8EDA pop esi
loc_002A8EDB:
    return Ret(c);  // 002A8EDB ret
}

// ScrField_SetTarget (002F5BB0)
// ScrField_SetTarget (entity, _, value holder): the entity's target (+0x184) set from the holder: a null holder
// clears it; the "none" value (0x97a764) only when the entity is free to take it (+0x19c set, +0x198 clear, +0x1a0 not
// negative), any other only when it is not
void ScrField_SetTarget(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5BB0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x19Cu);  // 002F5BB4 mov ecx, [eax+0x19C]
    if (c.ecx == 0) goto loc_002F5BD9;  // 002F5BBC jz 0x002F5BD9
    c.ecx = R32(c.eax + 0x198u);  // 002F5BBE mov ecx, [eax+0x198]
    if (c.ecx != 0) goto loc_002F5BD9;  // 002F5BC6 jnz 0x002F5BD9
    c.ecx = R32(c.eax + 0x1A0u);  // 002F5BC8 mov ecx, [eax+0x1A0]
    if (int32_t(c.ecx) < 0) goto loc_002F5BD9;  // 002F5BD0 jl 0x002F5BD9
    c.edx = 0x1u;  // 002F5BD2 mov edx, 0x01
    goto loc_002F5BDB;  // 002F5BD7 jmp 0x002F5BDB
loc_002F5BD9:
    c.edx = 0u;  // 002F5BD9 xor edx, edx
loc_002F5BDB:
    c.ecx = R32(c.esp + 0xCu);  // 002F5BDB mov ecx, [esp+0x0C]
    if (c.ecx == 0) {  // 002F5BE1 jnz 0x002F5BEA
        W32(c.eax + 0x184u, c.ecx);  // 002F5BE3 mov [eax+0x184], ecx
        return Ret(c);  // 002F5BE9 ret
    }
    c.ecx = R32(c.ecx);  // 002F5BEA mov ecx, [ecx]
    if (c.ecx == R32(0x97A764u)) {  // 002F5BF2 jnz 0x002F5BFF
        if (c.edx == 0) goto loc_002F5C09;  // 002F5BF6 jz 0x002F5C09
        W32(c.eax + 0x184u, c.ecx);  // 002F5BF8 mov [eax+0x184], ecx
        return Ret(c);  // 002F5BFE ret
    }
    if (c.edx != 0) goto loc_002F5C09;  // 002F5C01 jnz 0x002F5C09
    W32(c.eax + 0x184u, c.ecx);  // 002F5C03 mov [eax+0x184], ecx
loc_002F5C09:
    return Ret(c);  // 002F5C09 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002A8E40) { decomp::exact::G_EntList190_Disable(ctx); }
DECOMP_FUNC(002A8E90) { decomp::exact::G_EntList190_Enable(ctx); }
DECOMP_FUNC(002F5BB0) { decomp::exact::ScrField_SetTarget(ctx); }
