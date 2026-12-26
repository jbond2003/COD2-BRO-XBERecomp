// ui/fe_main_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00333190 (00333190): not in the symbol list
void Func_00333190(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00333190 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00333197 push esi
    c.esi = c.ecx;  // 00333198 mov esi, ecx
    if (ua != 0) goto loc_003332E3;  // 0033319A jnz 0x003332E3
    c.eax = R32(c.esp + 0x8u);  // 003331A0 mov eax, [esp+0x08]
    Push(c, c.eax);  // 003331A4 push eax
    CallAt(c, 0x00314BA0, 0x003331AA);  // 003331A5 call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 003331AA mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_003332DE;  // 003331AF jnz 0x003332DE
    c.eax = R32(c.esi + 0x44u);  // 003331B5 mov eax, [esi+0x44]
    if (c.eax != 0) {  // 003331BA jz 0x003331C0
        c.eax = c.eax - 1u;  // 003331BC dec eax
        W32(c.esi + 0x44u, c.eax);  // 003331BD mov [esi+0x44], eax
    }
    if (R32(c.esi + 0x44u) == 0x1u) {  // 003331C4 jnz 0x003331DC
        c.eax = R32(0x95F4CCu);  // 003331C6 mov eax, [0x0095F4CC]
        Push(c, 0x82CBE0u);  // 003331CB push 0x82CBE0
        W32(c.esi + 0x44u, 0x0u);  // 003331D0 mov dword ptr [esi+0x44], 0x00
        CallAt(c, 0x002CE520, 0x003331DC);  // 003331D7 call 0x002CE520
    }
    ua = uint32_t(R16(c.esi + 0x22u)); ub = 0x4u;
    c.ecx = R32(c.esi + 0x38u);  // 003331E1 mov ecx, [esi+0x38]
    if (ua == ub) {  // 003331E4 jnz 0x003331F2
        c.edx = R32(c.ecx);  // 003331E6 mov edx, [ecx]
        Push(c, 0x82BB64u);  // 003331E8 push 0x82BB64
        CallAt(c, R32(c.edx + 0x6Cu), 0x003331F0);  // 003331ED call [edx+0x6C]
        goto loc_003331FC;  // 003331F0 jmp 0x003331FC
    }
    c.eax = R32(c.ecx);  // 003331F2 mov eax, [ecx]
    Push(c, 0x82BB78u);  // 003331F4 push 0x82BB78
    CallAt(c, R32(c.eax + 0x6Cu), 0x003331FC);  // 003331F9 call [eax+0x6C]
loc_003331FC:
    ua = uint32_t(R16(c.esi + 0x22u)); ub = 0x2u;
    c.ecx = R32(c.esi + 0x4Cu);  // 00333201 mov ecx, [esi+0x4C]
    c.edx = R32(c.ecx);  // 00333204 mov edx, [ecx]
    if (ua == ub) {  // 00333206 jnz 0x003332AE
        c.eax = R32(c.esi + 0x48u);  // 0033320C mov eax, [esi+0x48]
        if (c.eax == 0) {  // 00333211 jnz 0x00333243
            Push(c, 0x82AA38u);  // 00333213 push 0x82AA38
            CallAt(c, R32(c.edx + 0x6Cu), 0x0033321B);  // 00333218 call [edx+0x6C]
            c.ecx = R32(c.esi + 0x50u);  // 0033321B mov ecx, [esi+0x50]
            c.eax = R32(c.ecx);  // 0033321E mov eax, [ecx]
            Push(c, 0x82AA30u);  // 00333220 push 0x82AA30
            CallAt(c, R32(c.eax + 0x6Cu), 0x00333228);  // 00333225 call [eax+0x6C]
            c.ecx = R32(c.esi + 0x54u);  // 00333228 mov ecx, [esi+0x54]
            c.edx = R32(c.ecx);  // 0033322B mov edx, [ecx]
            Push(c, 0x0u);  // 0033322D push 0x00
            CallAt(c, R32(c.edx + 0x7Cu), 0x00333232);  // 0033322F call [edx+0x7C]
            c.ecx = R32(c.esi + 0x58u);  // 00333232 mov ecx, [esi+0x58]
            c.eax = R32(c.ecx);  // 00333235 mov eax, [ecx]
            c.esi = Pop(c);  // 00333237 pop esi
            W32(c.esp + 0x4u, 0x3F800000u);  // 00333238 mov dword ptr [esp+0x04], 0x3F800000
            return Jump(c, R32(c.eax + 0x7Cu));  // 00333240 jmp [eax+0x7C]
        }
        if (c.eax == 0x1u) {  // 00333246 jnz 0x0033327B
            Push(c, 0x82AA1Cu);  // 00333248 push 0x82AA1C
            CallAt(c, R32(c.edx + 0x6Cu), 0x00333250);  // 0033324D call [edx+0x6C]
            c.ecx = R32(c.esi + 0x50u);  // 00333250 mov ecx, [esi+0x50]
            c.eax = R32(c.ecx);  // 00333253 mov eax, [ecx]
            Push(c, 0x82AA14u);  // 00333255 push 0x82AA14
            CallAt(c, R32(c.eax + 0x6Cu), 0x0033325D);  // 0033325A call [eax+0x6C]
            c.ecx = R32(c.esi + 0x54u);  // 0033325D mov ecx, [esi+0x54]
            c.edx = R32(c.ecx);  // 00333260 mov edx, [ecx]
            Push(c, 0x3F800000u);  // 00333262 push 0x3F800000
            CallAt(c, R32(c.edx + 0x7Cu), 0x0033326A);  // 00333267 call [edx+0x7C]
            c.ecx = R32(c.esi + 0x58u);  // 0033326A mov ecx, [esi+0x58]
            c.eax = R32(c.ecx);  // 0033326D mov eax, [ecx]
            c.esi = Pop(c);  // 0033326F pop esi
            W32(c.esp + 0x4u, 0x3F800000u);  // 00333270 mov dword ptr [esp+0x04], 0x3F800000
            return Jump(c, R32(c.eax + 0x7Cu));  // 00333278 jmp [eax+0x7C]
        }
        Push(c, 0x82AA00u);  // 0033327B push 0x82AA00
        CallAt(c, R32(c.edx + 0x6Cu), 0x00333283);  // 00333280 call [edx+0x6C]
        c.ecx = R32(c.esi + 0x50u);  // 00333283 mov ecx, [esi+0x50]
        c.eax = R32(c.ecx);  // 00333286 mov eax, [ecx]
        Push(c, 0x82A9F8u);  // 00333288 push 0x82A9F8
        CallAt(c, R32(c.eax + 0x6Cu), 0x00333290);  // 0033328D call [eax+0x6C]
        c.ecx = R32(c.esi + 0x54u);  // 00333290 mov ecx, [esi+0x54]
        c.edx = R32(c.ecx);  // 00333293 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00333295 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x0033329D);  // 0033329A call [edx+0x7C]
        c.ecx = R32(c.esi + 0x58u);  // 0033329D mov ecx, [esi+0x58]
        c.eax = R32(c.ecx);  // 003332A0 mov eax, [ecx]
        c.esi = Pop(c);  // 003332A2 pop esi
        W32(c.esp + 0x4u, 0x0u);  // 003332A3 mov dword ptr [esp+0x04], 0x00
        return Jump(c, R32(c.eax + 0x7Cu));  // 003332AB jmp [eax+0x7C]
    }
    Push(c, 0x82DFEBu);  // 003332AE push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x003332B6);  // 003332B3 call [edx+0x78]
    c.ecx = R32(c.esi + 0x50u);  // 003332B6 mov ecx, [esi+0x50]
    c.eax = R32(c.ecx);  // 003332B9 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 003332BB push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x003332C3);  // 003332C0 call [eax+0x78]
    c.ecx = R32(c.esi + 0x54u);  // 003332C3 mov ecx, [esi+0x54]
    c.edx = R32(c.ecx);  // 003332C6 mov edx, [ecx]
    Push(c, 0x0u);  // 003332C8 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x003332CD);  // 003332CA call [edx+0x7C]
    c.ecx = R32(c.esi + 0x58u);  // 003332CD mov ecx, [esi+0x58]
    c.eax = R32(c.ecx);  // 003332D0 mov eax, [ecx]
    c.esi = Pop(c);  // 003332D2 pop esi
    W32(c.esp + 0x4u, 0x0u);  // 003332D3 mov dword ptr [esp+0x04], 0x00
    return Jump(c, R32(c.eax + 0x7Cu));  // 003332DB jmp [eax+0x7C]
loc_003332DE:
    CallAt(c, 0x00331FB0, 0x003332E3);  // 003332DE call 0x00331FB0
loc_003332E3:
    c.esi = Pop(c);  // 003332E3 pop esi
    return Ret(c, 0x4);  // 003332E4 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00333190) { decomp::exact::Func_00333190(ctx); }
