// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// CG_GetEntityEyePosition (002860F0)
// where an entity's eyes are (into out): the player's from the snapshot (origin +0x10, plus the view height +0xbc,
// leaned by +0x5c); another's at its DObj's tag (named by tag, its hash kept at 0x98ebd4 once made) when it has one,
// else its origin (+0x20) raised by the stance height (prone 0x929b6c, crouched 0x9354b4, standing 0x9341c4) when
// its client info (+0x23c) is set. Always 1; a stale handle leaves out as it was.
void CG_GetEntityEyePosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x971AA8u);  // 002860F0 mov edx, [0x00971AA8]
    c.eax = R32(c.edx + 0x8Cu);  // 002860F6 mov eax, [edx+0x8C]
    c.ecx = R32(c.esp + 0x4u);  // 002860FC mov ecx, [esp+0x04]
    c.esp = c.esp - 0x44u;  // 00286100 sub esp, 0x44
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 00286105 push esi
    if (ua == ub) {  // 00286106 jnz 0x0028616E
        c.eax = R32(c.edx + 0x10u);  // 00286108 mov eax, [edx+0x10]
        W32(c.edi, c.eax);  // 0028610B mov [edi], eax
        c.ecx = R32(0x971AA8u);  // 0028610D mov ecx, [0x00971AA8]
        c.edx = R32(c.ecx + 0x14u);  // 00286113 mov edx, [ecx+0x14]
        W32(c.edi + 0x4u, c.edx);  // 00286116 mov [edi+0x04], edx
        c.eax = R32(0x971AA8u);  // 00286119 mov eax, [0x00971AA8]
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 0028611E movss xmm0, dword ptr [eax+0x18]
        W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00286123 movss [edi+0x08], xmm0
        c.ecx = R32(0x971AA8u);  // 00286128 mov ecx, [0x00971AA8]
        LoadSS(c, 1, R32(c.ecx + 0xBCu));  // 0028612E movss xmm1, dword ptr [ecx+0xBC]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00286136 addss xmm1, xmm0
        W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 0028613A movss [edi+0x08], xmm1
        c.edx = R32(0x972BF4u);  // 0028613F mov edx, [0x00972BF4]
        c.eax = R32(0x971AA8u);  // 00286145 mov eax, [0x00971AA8]
        LoadSS(c, 1, R32(c.eax + 0x5Cu));  // 0028614A movss xmm1, dword ptr [eax+0x5C]
        Push(c, 0x41A00000u);  // 0028614F push 0x41A00000
        Push(c, 0x41800000u);  // 00286154 push 0x41800000
        Push(c, c.edx);  // 00286159 push edx
        c.esi = c.edi;  // 0028615A mov esi, edi
        CallAt(c, 0x002D9CC0, 0x00286161);  // 0028615C call 0x002D9CC0
        c.esp = c.esp + 0xCu;  // 00286161 add esp, 0x0C
        c.eax = 0x1u;  // 00286164 mov eax, 0x01
        c.esi = Pop(c);  // 00286169 pop esi
        c.esp = c.esp + 0x44u;  // 0028616A add esp, 0x44
        return Ret(c);  // 0028616D ret
    }
    c.eax = c.ecx;  // 0028616E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00286170 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 0028617A push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00286279;  // 0028617B jnl 0x00286279
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00286181 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00286188 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00286279;  // 0028618D jnz 0x00286279
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00286193 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_00286279;  // 0028619C jz 0x00286279
    if ((uint32_t(R8(0x98EBD8u)) & 0x1u) == 0) {  // 002861A9 jnz 0x002861C6
        c.eax = R32(0x98EBD8u);  // 002861AB mov eax, [0x0098EBD8]
        c.edx = R32(c.esp + 0x54u);  // 002861B0 mov edx, [esp+0x54]
        c.eax = c.eax | 0x1u;  // 002861B4 or eax, 0x01
        W32(0x98EBD8u, c.eax);  // 002861B7 mov [0x0098EBD8], eax
        CallAt(c, 0x00292FE0, 0x002861C1);  // 002861BC call 0x00292FE0
        W32(0x98EBD4u, c.eax);  // 002861C1 mov [0x0098EBD4], eax
    }
    c.eax = R32(c.ebx + 0x22Cu);  // 002861C6 mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_00286219;  // 002861CE jz 0x00286219
    c.esi = R32(0x98EBD4u);  // 002861D0 mov esi, [0x0098EBD4]
    CallAt(c, 0x0023AEA0, 0x002861DB);  // 002861D6 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_00286219;  // 002861DD jl 0x00286219
    c.ecx = c.esp + 0xCu;  // 002861DF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002861E3 push ecx
    Push(c, c.eax);  // 002861E4 push eax
    Push(c, c.ebx);  // 002861E5 push ebx
    CallAt(c, 0x002E3780, 0x002861EB);  // 002861E6 call 0x002E3780
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 002861EB movss xmm0, dword ptr [esp+0x48]
    c.esp = c.esp + 0xCu;  // 002861F1 add esp, 0x0C
    W32(c.edi, c.xmm[0].u[0]);  // 002861F4 movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002861F8 movss xmm0, dword ptr [esp+0x40]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002861FE movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00286203 movss xmm0, dword ptr [esp+0x44]
    c.ebx = Pop(c);  // 00286209 pop ebx
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 0028620A movss [edi+0x08], xmm0
    c.eax = 0x1u;  // 0028620F mov eax, 0x01
    c.esi = Pop(c);  // 00286214 pop esi
    c.esp = c.esp + 0x44u;  // 00286215 add esp, 0x44
    return Ret(c);  // 00286218 ret
loc_00286219:
    c.edx = R32(c.ebx + 0x20u);  // 00286219 mov edx, [ebx+0x20]
    W32(c.edi, c.edx);  // 0028621C mov [edi], edx
    c.eax = R32(c.ebx + 0x24u);  // 0028621E mov eax, [ebx+0x24]
    W32(c.edi + 0x4u, c.eax);  // 00286221 mov [edi+0x04], eax
    LoadSS(c, 0, R32(c.ebx + 0x28u));  // 00286224 movss xmm0, dword ptr [ebx+0x28]
    c.eax = c.esp + 0x50u;  // 00286229 lea eax, [esp+0x50]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0028622D movss [esp+0x08], xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00286233 movss [edi+0x08], xmm0
    CallAt(c, 0x00013860, 0x0028623D);  // 00286238 call 0x00013860
    c.ecx = R32(c.eax + 0x23Cu);  // 0028623D mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_00286279;  // 00286245 jz 0x00286279
    c.ebx = R32(c.ebx + 0x10u);  // 00286247 mov ebx, [ebx+0x10]
    if (((c.ebx & 0xFF) & 0x40u) != 0) {  // 0028624D jz 0x00286259
        c.xmm[0].f[0] = float(int32_t(R32(0x929B6Cu)));  // 0028624F cvtsi2ss xmm0, [0x00929B6C]
        goto loc_0028626E;  // 00286257 jmp 0x0028626E
    }
    ua = (c.ebx & 0xFF); ub = 0x20u;
    c.xmm[0].f[0] = float(int32_t(R32(0x9354B4u)));  // 0028625C cvtsi2ss xmm0, [0x009354B4]
    if ((ua & ub) != 0) goto loc_0028626E;  // 00286264 jnz 0x0028626E
    c.xmm[0].f[0] = float(int32_t(R32(0x9341C4u)));  // 00286266 cvtsi2ss xmm0, [0x009341C4]
loc_0028626E:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 0028626E addss xmm0, [esp+0x08]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00286274 movss [edi+0x08], xmm0
loc_00286279:
    c.ebx = Pop(c);  // 00286279 pop ebx
    c.eax = 0x1u;  // 0028627A mov eax, 0x01
    c.esi = Pop(c);  // 0028627F pop esi
    c.esp = c.esp + 0x44u;  // 00286280 add esp, 0x44
    return Ret(c);  // 00286283 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002860F0) { decomp::exact::CG_GetEntityEyePosition(ctx); }
