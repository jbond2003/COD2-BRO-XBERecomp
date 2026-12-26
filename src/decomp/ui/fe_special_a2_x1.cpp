// ui/fe_special: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ChapterMenu_Dtor (00013460)
// panel +0x34
void ChapterMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00013460 push esi
    c.esi = c.eax;  // 00013461 mov esi, eax
    Push(c, c.edi);  // 00013463 push edi
    c.edi = R32(c.esi + 0x34u);  // 00013464 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x8299F0u);  // 00013469 mov dword ptr [esi], 0x8299F0
    if (ua != 0) {  // 0001346F jz 0x000134AD
        c.eax = c.edi;  // 00013471 mov eax, edi
        CallAt(c, 0x00316620, 0x00013478);  // 00013473 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00013478 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001347D jz 0x0001348F
            Push(c, c.eax);  // 0001347F push eax
            CallAt(c, 0x000939B0, 0x00013485);  // 00013480 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00013485 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00013488 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001348F mov eax, [edi]
        if (c.eax != 0) {  // 00013493 jz 0x000134A4
            Push(c, c.eax);  // 00013495 push eax
            CallAt(c, 0x000939B0, 0x0001349B);  // 00013496 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001349B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001349E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 000134A4 push edi
        CallAt(c, 0x000428D0, 0x000134AA);  // 000134A5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000134AA add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 000134AD mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000134B8);  // 000134B3 call 0x0032EA00
    c.edi = Pop(c);  // 000134B8 pop edi
    c.esi = Pop(c);  // 000134B9 pop esi
    return Ret(c);  // 000134BA ret
}

// SpecialMaterialsMenu_Dtor (000134E0)
// panel +0x34, child +0x38
void SpecialMaterialsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000134E0 push esi
    c.esi = c.eax;  // 000134E1 mov esi, eax
    Push(c, c.edi);  // 000134E3 push edi
    c.edi = R32(c.esi + 0x34u);  // 000134E4 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828AC0u);  // 000134E9 mov dword ptr [esi], 0x828AC0
    if (ua != 0) {  // 000134EF jz 0x0001352D
        c.eax = c.edi;  // 000134F1 mov eax, edi
        CallAt(c, 0x00316620, 0x000134F8);  // 000134F3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 000134F8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 000134FD jz 0x0001350F
            Push(c, c.eax);  // 000134FF push eax
            CallAt(c, 0x000939B0, 0x00013505);  // 00013500 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00013505 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00013508 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001350F mov eax, [edi]
        if (c.eax != 0) {  // 00013513 jz 0x00013524
            Push(c, c.eax);  // 00013515 push eax
            CallAt(c, 0x000939B0, 0x0001351B);  // 00013516 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001351B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001351E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00013524 push edi
        CallAt(c, 0x000428D0, 0x0001352A);  // 00013525 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001352A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001352D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00013532 jz 0x0001353A
        c.eax = R32(c.ecx);  // 00013534 mov eax, [ecx]
        Push(c, 0x1u);  // 00013536 push 0x01
        CallAt(c, R32(c.eax), 0x0001353A);  // 00013538 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001353A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00013545);  // 00013540 call 0x0032EA00
    c.edi = Pop(c);  // 00013545 pop edi
    c.esi = Pop(c);  // 00013546 pop esi
    return Ret(c);  // 00013547 ret
}

// SpecialConceptMenu_Dtor (00013580)
// panel +0x34 (cleared), child +0x38 (cleared)
void SpecialConceptMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00013580 push esi
    c.esi = c.eax;  // 00013581 mov esi, eax
    Push(c, c.edi);  // 00013583 push edi
    c.edi = R32(c.esi + 0x34u);  // 00013584 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829ED8u);  // 00013589 mov dword ptr [esi], 0x829ED8
    if (ua != 0) {  // 0001358F jz 0x000135D4
        c.eax = c.edi;  // 00013591 mov eax, edi
        CallAt(c, 0x00316620, 0x00013598);  // 00013593 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00013598 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001359D jz 0x000135AF
            Push(c, c.eax);  // 0001359F push eax
            CallAt(c, 0x000939B0, 0x000135A5);  // 000135A0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000135A5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 000135A8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 000135AF mov eax, [edi]
        if (c.eax != 0) {  // 000135B3 jz 0x000135C4
            Push(c, c.eax);  // 000135B5 push eax
            CallAt(c, 0x000939B0, 0x000135BB);  // 000135B6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000135BB add esp, 0x04
            W32(c.edi, 0x0u);  // 000135BE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 000135C4 push edi
        CallAt(c, 0x000428D0, 0x000135CA);  // 000135C5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000135CA add esp, 0x04
        W32(c.esi + 0x34u, 0x0u);  // 000135CD mov dword ptr [esi+0x34], 0x00
    }
    c.ecx = R32(c.esi + 0x38u);  // 000135D4 mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 000135D9 jz 0x000135E8
        c.eax = R32(c.ecx);  // 000135DB mov eax, [ecx]
        Push(c, 0x1u);  // 000135DD push 0x01
        CallAt(c, R32(c.eax), 0x000135E1);  // 000135DF call [eax]
        W32(c.esi + 0x38u, 0x0u);  // 000135E1 mov dword ptr [esi+0x38], 0x00
    }
    W32(c.esi, 0x82A628u);  // 000135E8 mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000135F3);  // 000135EE call 0x0032EA00
    c.edi = Pop(c);  // 000135F3 pop edi
    c.esi = Pop(c);  // 000135F4 pop esi
    return Ret(c);  // 000135F5 ret
}

// LiveMenu_Draw_00222750 (00222750)
// the Live menus: the panel, the object +0x38, the background movie's frame, the items
void LiveMenu_Draw_00222750(X86Context& c) {
    Push(c, c.esi);  // 00222750 push esi
    Push(c, c.edi);  // 00222751 push edi
    c.edi = c.ecx;  // 00222752 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 00222754 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 00222759 jz 0x00222760
        CallAt(c, 0x00310010, 0x00222760);  // 0022275B call 0x00310010
    }
    c.eax = R32(c.edi + 0x38u);  // 00222760 mov eax, [edi+0x38]
    if (c.eax != 0) {  // 00222765 jz 0x0022276E
        c.ecx = c.eax;  // 00222767 mov ecx, eax
        c.eax = R32(c.ecx);  // 00222769 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0022276E);  // 0022276B call [eax+0x3C]
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0022276E mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) goto loc_002227A8;  // 00222775 jnz 0x002227A8
    c.ecx = R32(0x95F454u);  // 00222777 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_002227A8;  // 0022277F jz 0x002227A8
    c.edx = R32(c.ecx);  // 00222781 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x00222786);  // 00222783 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0022278B);  // 00222786 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0022278B mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x00222796);  // 00222791 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 00222796 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0022279C push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0022279D mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x002227A5);  // 002227A0 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 002227A5 add esp, 0x04
loc_002227A8:
    c.ecx = c.edi;  // 002227A8 mov ecx, edi
    c.edi = Pop(c);  // 002227AA pop edi
    c.esi = Pop(c);  // 002227AB pop esi
    return Jump(c, 0x00314C30);  // 002227AC jmp 0x00314C30
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013460) { decomp::exact::ChapterMenu_Dtor(ctx); }
DECOMP_FUNC(000134E0) { decomp::exact::SpecialMaterialsMenu_Dtor(ctx); }
DECOMP_FUNC(00013580) { decomp::exact::SpecialConceptMenu_Dtor(ctx); }
DECOMP_FUNC(00222750) { decomp::exact::LiveMenu_Draw_00222750(ctx); }
