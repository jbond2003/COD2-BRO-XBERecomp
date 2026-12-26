// ui/fe_profile: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ProfileMenu_Dtor (00013290)
// panel +0x3C, child +0x40
void ProfileMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00013290 push esi
    c.esi = c.eax;  // 00013291 mov esi, eax
    Push(c, c.edi);  // 00013293 push edi
    c.edi = R32(c.esi + 0x3Cu);  // 00013294 mov edi, [esi+0x3C]
    ua = c.edi;
    W32(c.esi, 0x828ED0u);  // 00013299 mov dword ptr [esi], 0x828ED0
    if (ua != 0) {  // 0001329F jz 0x000132DD
        c.eax = c.edi;  // 000132A1 mov eax, edi
        CallAt(c, 0x00316620, 0x000132A8);  // 000132A3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 000132A8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 000132AD jz 0x000132BF
            Push(c, c.eax);  // 000132AF push eax
            CallAt(c, 0x000939B0, 0x000132B5);  // 000132B0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000132B5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 000132B8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 000132BF mov eax, [edi]
        if (c.eax != 0) {  // 000132C3 jz 0x000132D4
            Push(c, c.eax);  // 000132C5 push eax
            CallAt(c, 0x000939B0, 0x000132CB);  // 000132C6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000132CB add esp, 0x04
            W32(c.edi, 0x0u);  // 000132CE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 000132D4 push edi
        CallAt(c, 0x000428D0, 0x000132DA);  // 000132D5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000132DA add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x40u);  // 000132DD mov ecx, [esi+0x40]
    if (c.ecx != 0) {  // 000132E2 jz 0x000132EA
        c.eax = R32(c.ecx);  // 000132E4 mov eax, [ecx]
        Push(c, 0x1u);  // 000132E6 push 0x01
        CallAt(c, R32(c.eax), 0x000132EA);  // 000132E8 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 000132EA mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000132F5);  // 000132F0 call 0x0032EA00
    c.edi = Pop(c);  // 000132F5 pop edi
    c.esi = Pop(c);  // 000132F6 pop esi
    return Ret(c);  // 000132F7 ret
}

// AutosaveMenu_Dtor (000133D0)
// panel +0x3C, child +0x40
void AutosaveMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000133D0 push esi
    c.esi = c.eax;  // 000133D1 mov esi, eax
    Push(c, c.edi);  // 000133D3 push edi
    c.edi = R32(c.esi + 0x3Cu);  // 000133D4 mov edi, [esi+0x3C]
    ua = c.edi;
    W32(c.esi, 0x82A130u);  // 000133D9 mov dword ptr [esi], 0x82A130
    if (ua != 0) {  // 000133DF jz 0x0001341D
        c.eax = c.edi;  // 000133E1 mov eax, edi
        CallAt(c, 0x00316620, 0x000133E8);  // 000133E3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 000133E8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 000133ED jz 0x000133FF
            Push(c, c.eax);  // 000133EF push eax
            CallAt(c, 0x000939B0, 0x000133F5);  // 000133F0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000133F5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 000133F8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 000133FF mov eax, [edi]
        if (c.eax != 0) {  // 00013403 jz 0x00013414
            Push(c, c.eax);  // 00013405 push eax
            CallAt(c, 0x000939B0, 0x0001340B);  // 00013406 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001340B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001340E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00013414 push edi
        CallAt(c, 0x000428D0, 0x0001341A);  // 00013415 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001341A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x40u);  // 0001341D mov ecx, [esi+0x40]
    if (c.ecx != 0) {  // 00013422 jz 0x0001342A
        c.eax = R32(c.ecx);  // 00013424 mov eax, [ecx]
        Push(c, 0x1u);  // 00013426 push 0x01
        CallAt(c, R32(c.eax), 0x0001342A);  // 00013428 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001342A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00013435);  // 00013430 call 0x0032EA00
    c.edi = Pop(c);  // 00013435 pop edi
    c.esi = Pop(c);  // 00013436 pop esi
    return Ret(c);  // 00013437 ret
}

// AutosaveMenu_Dtor_00013440 (00013440)
// panel +0x3C, child +0x40
void AutosaveMenu_Dtor_00013440(X86Context& c) {
    Push(c, c.esi);  // 00013440 push esi
    c.esi = c.ecx;  // 00013441 mov esi, ecx
    c.eax = c.esi;  // 00013443 mov eax, esi
    CallAt(c, 0x000133D0, 0x0001344A);  // 00013445 call 0x000133D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001344F jz 0x0001345A
        Push(c, c.esi);  // 00013451 push esi
        CallAt(c, 0x000428D0, 0x00013457);  // 00013452 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013457 add esp, 0x04
    }
    c.eax = c.esi;  // 0001345A mov eax, esi
    c.esi = Pop(c);  // 0001345C pop esi
    return Ret(c, 0x4);  // 0001345D ret 0x04
}

// CreateProfileMenu_Dtor (00013820)
// panel +0x38, child +0x3C
void CreateProfileMenu_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00013820 push esi
    c.esi = c.ecx;  // 00013821 mov esi, ecx
    c.eax = c.esi;  // 00013823 mov eax, esi
    CallAt(c, 0x00330980, 0x0001382A);  // 00013825 call 0x00330980
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001382F jz 0x0001383A
        Push(c, c.esi);  // 00013831 push esi
        CallAt(c, 0x000428D0, 0x00013837);  // 00013832 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013837 add esp, 0x04
    }
    c.eax = c.esi;  // 0001383A mov eax, esi
    c.esi = Pop(c);  // 0001383C pop esi
    return Ret(c, 0x4);  // 0001383D ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013290) { decomp::exact::ProfileMenu_Dtor(ctx); }
DECOMP_FUNC(000133D0) { decomp::exact::AutosaveMenu_Dtor(ctx); }
DECOMP_FUNC(00013440) { decomp::exact::AutosaveMenu_Dtor_00013440(ctx); }
DECOMP_FUNC(00013820) { decomp::exact::CreateProfileMenu_Dtor(ctx); }
