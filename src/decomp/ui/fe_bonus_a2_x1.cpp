// ui/fe_bonus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BonusMaterialsMenu_Dtor (00013020)
// panel +0x34, child +0x38
void BonusMaterialsMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00013020 push esi
    c.esi = c.ecx;  // 00013021 mov esi, ecx
    c.eax = c.esi;  // 00013023 mov eax, esi
    CallAt(c, 0x00012F80, 0x0001302A);  // 00013025 call 0x00012F80
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001302F jz 0x0001303A
        Push(c, c.esi);  // 00013031 push esi
        CallAt(c, 0x000428D0, 0x00013037);  // 00013032 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013037 add esp, 0x04
    }
    c.eax = c.esi;  // 0001303A mov eax, esi
    c.esi = Pop(c);  // 0001303C pop esi
    return Ret(c, 0x4);  // 0001303D ret 0x04
}

// BonusWeaponsMenu_Dtor (00013050)
// panel +0x34 (cleared), child +0x38 (cleared), child +0x44 (cleared)
void BonusWeaponsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00013050 push ebx
    Push(c, c.esi);  // 00013051 push esi
    c.esi = c.eax;  // 00013052 mov esi, eax
    Push(c, c.edi);  // 00013054 push edi
    c.edi = R32(c.esi + 0x34u);  // 00013055 mov edi, [esi+0x34]
    c.ebx = 0u;  // 00013058 xor ebx, ebx
    ua = c.edi; ub = c.ebx;
    W32(c.esi, 0x828868u);  // 0001305C mov dword ptr [esi], 0x828868
    if (ua != ub) {  // 00013062 jz 0x0001309B
        c.eax = c.edi;  // 00013064 mov eax, edi
        CallAt(c, 0x00316620, 0x0001306B);  // 00013066 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 0001306B mov eax, [edi+0x0C]
        if (c.eax != c.ebx) {  // 00013070 jz 0x0001307E
            Push(c, c.eax);  // 00013072 push eax
            CallAt(c, 0x000939B0, 0x00013078);  // 00013073 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00013078 add esp, 0x04
            W32(c.edi + 0xCu, c.ebx);  // 0001307B mov [edi+0x0C], ebx
        }
        c.eax = R32(c.edi);  // 0001307E mov eax, [edi]
        if (c.eax != c.ebx) {  // 00013082 jz 0x0001308F
            Push(c, c.eax);  // 00013084 push eax
            CallAt(c, 0x000939B0, 0x0001308A);  // 00013085 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001308A add esp, 0x04
            W32(c.edi, c.ebx);  // 0001308D mov [edi], ebx
        }
        Push(c, c.edi);  // 0001308F push edi
        CallAt(c, 0x000428D0, 0x00013095);  // 00013090 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013095 add esp, 0x04
        W32(c.esi + 0x34u, c.ebx);  // 00013098 mov [esi+0x34], ebx
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001309B mov ecx, [esi+0x38]
    if (c.ecx != c.ebx) {  // 000130A0 jz 0x000130AB
        c.eax = R32(c.ecx);  // 000130A2 mov eax, [ecx]
        Push(c, 0x1u);  // 000130A4 push 0x01
        CallAt(c, R32(c.eax), 0x000130A8);  // 000130A6 call [eax]
        W32(c.esi + 0x38u, c.ebx);  // 000130A8 mov [esi+0x38], ebx
    }
    c.ecx = R32(c.esi + 0x44u);  // 000130AB mov ecx, [esi+0x44]
    if (c.ecx != c.ebx) {  // 000130B0 jz 0x000130BB
        c.edx = R32(c.ecx);  // 000130B2 mov edx, [ecx]
        Push(c, 0x1u);  // 000130B4 push 0x01
        CallAt(c, R32(c.edx), 0x000130B8);  // 000130B6 call [edx]
        W32(c.esi + 0x44u, c.ebx);  // 000130B8 mov [esi+0x44], ebx
    }
    W32(c.esi, 0x82A628u);  // 000130BB mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000130C6);  // 000130C1 call 0x0032EA00
    c.edi = Pop(c);  // 000130C6 pop edi
    c.esi = Pop(c);  // 000130C7 pop esi
    c.ebx = Pop(c);  // 000130C8 pop ebx
    return Ret(c);  // 000130C9 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013020) { decomp::exact::BonusMaterialsMenu_Dtor(ctx); }
DECOMP_FUNC(00013050) { decomp::exact::BonusWeaponsMenu_Dtor(ctx); }
