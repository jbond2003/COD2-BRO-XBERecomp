// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Cvar_Set (0029E6E0)
// Cvar_Set: Cvar_Set2 (0x0029c030) forced
void Cvar_Set(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0029E6E0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0029E6E4 mov ecx, [esp+0x04]
    Push(c, 0x1u);  // 0029E6E8 push 0x01
    Push(c, c.eax);  // 0029E6EA push eax
    Push(c, c.ecx);  // 0029E6EB push ecx
    CallAt(c, 0x0029C030, 0x0029E6F1);  // 0029E6EC call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E6F1 add esp, 0x0C
    return Ret(c);  // 0029E6F4 ret
}

// Cvar_Restart_f (0029FC30)
// Cvar_Restart_f: every cvar not flagged 0x450 reset: one the user created (0x80) unlinked and its name, value,
// latched and reset strings freed (its name cleared), any other set back to its reset value (forced). eax, ecx and
// edx as the game leaves them
void Cvar_Restart_f(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0029FC30 push esi
    c.esi = R32(0x93FCECu);  // 0029FC31 mov esi, [0x0093FCEC]
    ua = c.esi;
    Push(c, c.edi);  // 0029FC39 push edi
    c.edi = 0x93FCECu;  // 0029FC3A mov edi, 0x93FCEC
    if (ua == 0) goto loc_0029FCB5;  // 0029FC3F jz 0x0029FCB5
loc_0029FC41:
    c.eax = R32(c.esi + 0x10u);  // 0029FC41 mov eax, [esi+0x10]
    if ((c.eax & 0x450u) == 0) {  // 0029FC49 jnz 0x0029FCAC
        if (int8_t((c.eax & 0xFF)) < 0) {  // 0029FC4D jns 0x0029FC9B
            c.eax = R32(c.esi + 0x24u);  // 0029FC4F mov eax, [esi+0x24]
            W32(c.edi, c.eax);  // 0029FC52 mov [edi], eax
            c.eax = R32(c.esi);  // 0029FC54 mov eax, [esi]
            if (c.eax != 0) {  // 0029FC58 jz 0x0029FC63
                Push(c, c.eax);  // 0029FC5A push eax
                CallAt(c, 0x000428D0, 0x0029FC60);  // 0029FC5B call 0x000428D0
                c.esp = c.esp + 0x4u;  // 0029FC60 add esp, 0x04
            }
            c.eax = R32(c.esi + 0x4u);  // 0029FC63 mov eax, [esi+0x04]
            if (c.eax != 0) {  // 0029FC68 jz 0x0029FC73
                Push(c, c.eax);  // 0029FC6A push eax
                CallAt(c, 0x000428D0, 0x0029FC70);  // 0029FC6B call 0x000428D0
                c.esp = c.esp + 0x4u;  // 0029FC70 add esp, 0x04
            }
            c.eax = R32(c.esi + 0xCu);  // 0029FC73 mov eax, [esi+0x0C]
            if (c.eax != 0) {  // 0029FC78 jz 0x0029FC83
                Push(c, c.eax);  // 0029FC7A push eax
                CallAt(c, 0x000428D0, 0x0029FC80);  // 0029FC7B call 0x000428D0
                c.esp = c.esp + 0x4u;  // 0029FC80 add esp, 0x04
            }
            c.eax = R32(c.esi + 0x8u);  // 0029FC83 mov eax, [esi+0x08]
            if (c.eax != 0) {  // 0029FC88 jz 0x0029FC93
                Push(c, c.eax);  // 0029FC8A push eax
                CallAt(c, 0x000428D0, 0x0029FC90);  // 0029FC8B call 0x000428D0
                c.esp = c.esp + 0x4u;  // 0029FC90 add esp, 0x04
            }
            W32(c.esi, 0x0u);  // 0029FC93 mov dword ptr [esi], 0x00
            goto loc_0029FCAF;  // 0029FC99 jmp 0x0029FCAF
        }
        c.ecx = R32(c.esi + 0x8u);  // 0029FC9B mov ecx, [esi+0x08]
        c.edx = R32(c.esi);  // 0029FC9E mov edx, [esi]
        Push(c, 0x1u);  // 0029FCA0 push 0x01
        Push(c, c.ecx);  // 0029FCA2 push ecx
        Push(c, c.edx);  // 0029FCA3 push edx
        CallAt(c, 0x0029C030, 0x0029FCA9);  // 0029FCA4 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0029FCA9 add esp, 0x0C
    }
    c.edi = c.esi + 0x24u;  // 0029FCAC lea edi, [esi+0x24]
loc_0029FCAF:
    c.esi = R32(c.edi);  // 0029FCAF mov esi, [edi]
    if (c.esi != 0) goto loc_0029FC41;  // 0029FCB3 jnz 0x0029FC41
loc_0029FCB5:
    c.edi = Pop(c);  // 0029FCB5 pop edi
    c.esi = Pop(c);  // 0029FCB6 pop esi
    return Ret(c);  // 0029FCB7 ret
}

// Cvar_Reset_f (0029FCC0): "reset <cvar>" (exactly one argument) sets it back to its reset value (Cvar_Set2 with no value)
void Cvar_Reset_f(X86Context& c) {
    if (R32(0x934248u) == 0x2u) {  // 0029FCC7 jnz 0x0029FCDB
        c.eax = R32(0x92DF94u);  // 0029FCC9 mov eax, [0x0092DF94]
        Push(c, 0x0u);  // 0029FCCE push 0x00
        Push(c, 0x0u);  // 0029FCD0 push 0x00
        Push(c, c.eax);  // 0029FCD2 push eax
        CallAt(c, 0x0029C030, 0x0029FCD8);  // 0029FCD3 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0029FCD8 add esp, 0x0C
    }
    return Ret(c);  // 0029FCDB ret
}

// Cvar_SetFlagged_f (0029FCE0)
// Cvar_SetA_f and Cvar_SetS_f: "seta/sets <name> <value>": Cvar_Set_f, then the cvar given a flag (archive 1, server
// info 4)
void Cvar_SetFlagged_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x934248u) != 0x3u) goto loc_0029FD12;  // 0029FCE7 jnz 0x0029FD12
    CallAt(c, 0x0029E3D0, 0x0029FCEE);  // 0029FCE9 call 0x0029E3D0
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 0029FCF5 mov eax, 0x82DFEB
    if (ua > ub) {  // 0029FCFA jbe 0x0029FD01
        c.eax = R32(0x92DF94u);  // 0029FCFC mov eax, [0x0092DF94]
    }
    Push(c, c.eax);  // 0029FD01 push eax
    CallAt(c, 0x00299710, 0x0029FD07);  // 0029FD02 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029FD07 add esp, 0x04
    if (c.eax == 0) goto loc_0029FD12;  // 0029FD0C jz 0x0029FD12
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x1u);  // 0029FD0E or dword ptr [eax+0x10], 0x01
loc_0029FD12:
    return Ret(c);  // 0029FD12 ret
}

// Cvar_SetFlagged_f_0029FD20 (0029FD20)
// Cvar_SetA_f and Cvar_SetS_f: "seta/sets <name> <value>": Cvar_Set_f, then the cvar given a flag (archive 1, server
// info 4)
void Cvar_SetFlagged_f_0029FD20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x934248u) != 0x3u) goto loc_0029FD52;  // 0029FD27 jnz 0x0029FD52
    CallAt(c, 0x0029E3D0, 0x0029FD2E);  // 0029FD29 call 0x0029E3D0
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 0029FD35 mov eax, 0x82DFEB
    if (ua > ub) {  // 0029FD3A jbe 0x0029FD41
        c.eax = R32(0x92DF94u);  // 0029FD3C mov eax, [0x0092DF94]
    }
    Push(c, c.eax);  // 0029FD41 push eax
    CallAt(c, 0x00299710, 0x0029FD47);  // 0029FD42 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029FD47 add esp, 0x04
    if (c.eax == 0) goto loc_0029FD52;  // 0029FD4C jz 0x0029FD52
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x4u);  // 0029FD4E or dword ptr [eax+0x10], 0x04
loc_0029FD52:
    return Ret(c);  // 0029FD52 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0029E6E0) { decomp::exact::Cvar_Set(ctx); }
DECOMP_FUNC(0029FC30) { decomp::exact::Cvar_Restart_f(ctx); }
DECOMP_FUNC(0029FCC0) { decomp::exact::Cvar_Reset_f(ctx); }
DECOMP_FUNC(0029FCE0) { decomp::exact::Cvar_SetFlagged_f(ctx); }
DECOMP_FUNC(0029FD20) { decomp::exact::Cvar_SetFlagged_f_0029FD20(ctx); }
