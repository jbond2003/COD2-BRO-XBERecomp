// ui/fe_profile: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// CreateProfileMenu_ToggleCase (0030D4C0)
// CreateProfileMenu_ToggleCase: the keyboard's case flag (+0x1a8) flipped and its 26 letter keys (items 10 to 35 of
// the menu's +4) given their letter (+0x30 text): lower case when the flag was set, else upper. The one-letter text
// is built in the game's own frame (a word below the return address, its slot first holding ecx), so the keys get
// the same pointer; eax and edx as the last call leaves them, ecx that frame word
void CreateProfileMenu_ToggleCase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0030D4C0 push ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1A8u)));  // 0030D4C1 mov cl, byte ptr [esi+0x1A8]
    SetLow8(c.eax, 0u);  // 0030D4C7 xor al, al
    ua = (c.ecx & 0xFF); ub = (c.eax & 0xFF);
    Push(c, c.ebx);  // 0030D4CB push ebx
    W8(c.esp + 0x7u, uint8_t((c.eax & 0xFF)));  // 0030D4CC mov byte ptr [esp+0x07], al
    c.ebx = 0xAu;  // 0030D4D0 mov ebx, 0x0A
    if (ua == ub) goto loc_0030D501;  // 0030D4D5 jz 0x0030D501
    W8(c.esi + 0x1A8u, uint8_t((c.eax & 0xFF)));  // 0030D4D7 mov byte ptr [esi+0x1A8], al
    // 0030D4DD lea ecx, [ecx] (filler)
loc_0030D4E0:
    c.ecx = R32(c.esi + 0x4u);  // 0030D4E0 mov ecx, [esi+0x04]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0030D4E3 mov al, bl
    SetLow8(c.eax, (c.eax & 0xFF) + 0x57u);  // 0030D4E5 add al, 0x57
    W8(c.esp + 0x6u, uint8_t((c.eax & 0xFF)));  // 0030D4E7 mov byte ptr [esp+0x06], al
    c.ecx = R32(c.ecx + c.ebx * 4);  // 0030D4EB mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 0030D4EE mov edx, [ecx]
    c.eax = c.esp + 0x6u;  // 0030D4F0 lea eax, [esp+0x06]
    Push(c, c.eax);  // 0030D4F4 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x0030D4F8);  // 0030D4F5 call [edx+0x30]
    c.ebx = c.ebx + 1u;  // 0030D4F8 inc ebx
    if (int32_t(c.ebx) <= int32_t(0x23u)) goto loc_0030D4E0;  // 0030D4FC jle 0x0030D4E0
    c.ebx = Pop(c);  // 0030D4FE pop ebx
    c.ecx = Pop(c);  // 0030D4FF pop ecx
    return Ret(c);  // 0030D500 ret
loc_0030D501:
    W8(c.esi + 0x1A8u, uint8_t(0x1u));  // 0030D501 mov byte ptr [esi+0x1A8], 0x01
loc_0030D508:
    c.edx = R32(c.esi + 0x4u);  // 0030D508 mov edx, [esi+0x04]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 0030D50B mov cl, bl
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x37u);  // 0030D50D add cl, 0x37
    W8(c.esp + 0x6u, uint8_t((c.ecx & 0xFF)));  // 0030D510 mov byte ptr [esp+0x06], cl
    c.ecx = R32(c.edx + c.ebx * 4);  // 0030D514 mov ecx, [edx+ebx*4]
    c.eax = R32(c.ecx);  // 0030D517 mov eax, [ecx]
    c.edx = c.esp + 0x6u;  // 0030D519 lea edx, [esp+0x06]
    Push(c, c.edx);  // 0030D51D push edx
    CallAt(c, R32(c.eax + 0x30u), 0x0030D521);  // 0030D51E call [eax+0x30]
    c.ebx = c.ebx + 1u;  // 0030D521 inc ebx
    if (int32_t(c.ebx) <= int32_t(0x23u)) goto loc_0030D508;  // 0030D525 jle 0x0030D508
    c.ebx = Pop(c);  // 0030D527 pop ebx
    c.ecx = Pop(c);  // 0030D528 pop ecx
    return Ret(c);  // 0030D529 ret
}

// CreateProfileMenu_Dtor (00330980)
// panel +0x38, child +0x3C
void CreateProfileMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00330980 push esi
    c.esi = c.eax;  // 00330981 mov esi, eax
    Push(c, c.edi);  // 00330983 push edi
    c.edi = R32(c.esi + 0x38u);  // 00330984 mov edi, [esi+0x38]
    ua = c.edi;
    W32(c.esi, 0x82A068u);  // 00330989 mov dword ptr [esi], 0x82A068
    if (ua != 0) {  // 0033098F jz 0x003309CD
        c.eax = c.edi;  // 00330991 mov eax, edi
        CallAt(c, 0x00316620, 0x00330998);  // 00330993 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00330998 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0033099D jz 0x003309AF
            Push(c, c.eax);  // 0033099F push eax
            CallAt(c, 0x000939B0, 0x003309A5);  // 003309A0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 003309A5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 003309A8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 003309AF mov eax, [edi]
        if (c.eax != 0) {  // 003309B3 jz 0x003309C4
            Push(c, c.eax);  // 003309B5 push eax
            CallAt(c, 0x000939B0, 0x003309BB);  // 003309B6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 003309BB add esp, 0x04
            W32(c.edi, 0x0u);  // 003309BE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 003309C4 push edi
        CallAt(c, 0x000428D0, 0x003309CA);  // 003309C5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 003309CA add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 003309CD mov ecx, [esi+0x3C]
    if (c.ecx != 0) {  // 003309D2 jz 0x003309DA
        c.eax = R32(c.ecx);  // 003309D4 mov eax, [ecx]
        Push(c, 0x1u);  // 003309D6 push 0x01
        CallAt(c, R32(c.eax), 0x003309DA);  // 003309D8 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 003309DA mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x003309E5);  // 003309E0 call 0x0032EA00
    c.edi = Pop(c);  // 003309E5 pop edi
    c.esi = Pop(c);  // 003309E6 pop esi
    return Ret(c);  // 003309E7 ret
}

// ShowSaveWarning (003334B0)
// AutosaveMenu_ShowSaveWarning, ProfileMenu_ShowSaveWarning (the menu in esi): the play time so far (0x95fd14 made
// the time since 0x8ddaa8, less what it held), plus the slot's saved time when the slot is used (the profile's
// used flags +0x11e7, its slots +0x28c, 0x3cc bytes each: days +0x50, hours +0x4c, minutes +0x48, seconds +0x44),
// split into days, hours, minutes and seconds (0x8dce58..64, the seconds in eax), the slot's labels set up
// (SaveSlot_Init), then "save" or, over a used slot, "overwrite" asked without buttons; eax the layout's
void ShowSaveWarning(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(0x8DDAA8u));  // 003334B0 movss xmm0, dword ptr [0x008DDAA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x95FD14u);  // 003334B8 subss xmm0, [0x0095FD14]
    W32(0x95FD14u, c.xmm[0].u[0]);  // 003334C0 movss [0x0095FD14], xmm0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x50u)));  // 003334C8 mov al, byte ptr [esi+0x50]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 003334CD push ebx
    c.ebx = R32(0x95F480u);  // 003334CE mov ebx, [0x0095F480]
    Push(c, c.edi);  // 003334D4 push edi
    if (ua == 0) goto loc_00333528;  // 003334D5 jz 0x00333528
    c.eax = R32(c.esi + 0x4Cu);  // 003334D7 mov eax, [esi+0x4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x11E7u)));  // 003334DA mov cl, byte ptr [eax+ebx*1+0x11E7]
    if ((c.ecx & 0xFF) == 0) goto loc_00333528;  // 003334E3 jz 0x00333528
    SetLow8(c.ecx, uint32_t(R8(c.ebx + c.eax * 1 + 0x11E7u)));  // 003334E5 mov cl, byte ptr [ebx+eax*1+0x11E7]
    if ((c.ecx & 0xFF) != 0) {  // 003334EE jz 0x003334FF
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3CCu));  // 003334F0 imul eax, eax, 0x3CC
        c.eax = c.eax + c.ebx * 1 + 0x28Cu;  // 003334F6 lea eax, [eax+ebx*1+0x28C]
        goto loc_00333501;  // 003334FD jmp 0x00333501
    }
    c.eax = 0u;  // 003334FF xor eax, eax
loc_00333501:
    c.ecx = R32(c.eax + 0x50u);  // 00333501 mov ecx, [eax+0x50]
    c.edx = R32(c.eax + 0x4Cu);  // 00333504 mov edx, [eax+0x4C]
    c.edi = R32(c.eax + 0x48u);  // 00333507 mov edi, [eax+0x48]
    c.ecx = c.ecx + c.ecx * 2;  // 0033350A lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 8;  // 0033350D lea ecx, [edx+ecx*8]
    c.edx = R32(c.eax + 0x44u);  // 00333510 mov edx, [eax+0x44]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 00333513 imul ecx, ecx, 0x3C
    c.ecx = c.ecx + c.edi;  // 00333516 add ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 00333518 imul ecx, ecx, 0x3C
    c.ecx = c.ecx + c.edx;  // 0033351B add ecx, edx
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0033351D cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00333521 addss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00333525 movaps xmm0, xmm1
loc_00333528:
    Push(c, 0x8DCE64u);  // 00333528 push 0x8DCE64
    Push(c, 0x8DCE60u);  // 0033352D push 0x8DCE60
    Push(c, 0x8DCE5Cu);  // 00333532 push 0x8DCE5C
    Push(c, 0x8DCE58u);  // 00333537 push 0x8DCE58
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0033353C cvttss2si eax, xmm0
    CallAt(c, 0x0030CDF0, 0x00333545);  // 00333540 call 0x0030CDF0
    c.edx = R32(c.esi + 0x4Cu);  // 00333545 mov edx, [esi+0x4C]
    Push(c, 0x0u);  // 00333548 push 0x00
    Push(c, c.edx);  // 0033354A push edx
    CallAt(c, 0x0030C4D0, 0x00333550);  // 0033354B call 0x0030C4D0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x50u)));  // 00333550 mov al, byte ptr [esi+0x50]
    ua = (c.eax & 0xFF);
    Push(c, 0x1u);  // 00333555 push 0x01
    Push(c, 0x82DFEBu);  // 00333557 push 0x82DFEB
    Push(c, 0x0u);  // 0033355C push 0x00
    Push(c, 0x0u);  // 0033355E push 0x00
    if (ua != 0) {  // 00333560 jz 0x0033356F
        c.eax = R32(0x95F900u);  // 00333562 mov eax, [0x0095F900]
        Push(c, c.eax);  // 00333567 push eax
        c.eax = 0x82AE24u;  // 00333568 mov eax, 0x82AE24
        goto loc_0033357B;  // 0033356D jmp 0x0033357B
    }
    c.ecx = R32(0x95F900u);  // 0033356F mov ecx, [0x0095F900]
    Push(c, c.ecx);  // 00333575 push ecx
    c.eax = 0x82AE0Cu;  // 00333576 mov eax, 0x82AE0C
loc_0033357B:
    CallAt(c, 0x003319E0, 0x00333580);  // 0033357B call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333580 mov eax, [0x0095F900]
    c.ecx = R32(c.eax + 0xCu);  // 00333585 mov ecx, [eax+0x0C]
    c.edx = 0u;  // 00333588 xor edx, edx
    ua = c.ecx;
    c.ecx = R32(c.eax + 0x4u);  // 0033358C mov ecx, [eax+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 0033358F setnz dl
    SetLow8(c.eax, 0x1u);  // 00333592 mov al, 0x01
    c.edi = R32(c.ecx + c.edx * 4);  // 00333594 mov edi, [ecx+edx*4]
    CallAt(c, 0x0031F4B0, 0x0033359C);  // 00333597 call 0x0031F4B0
    c.edi = Pop(c);  // 0033359C pop edi
    c.ebx = Pop(c);  // 0033359D pop ebx
    return Ret(c);  // 0033359E ret
}

// AutosaveMenu_ShowNoSaveDialog (00333640)
// AutosaveMenu_ShowNoSaveDialog: unless the menu (eax) has already warned (+0x34), "insert a memory unit" with
// "continue without saving"; eax the menu when skipped
void AutosaveMenu_ShowNoSaveDialog(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x34u)));  // 00333640 mov cl, byte ptr [eax+0x34]
    if ((c.ecx & 0xFF) == 0) {  // 00333645 jnz 0x003336CD
        c.ecx = R32(0x95F900u);  // 0033364B mov ecx, [0x0095F900]
        Push(c, c.esi);  // 00333651 push esi
        Push(c, c.edi);  // 00333652 push edi
        Push(c, 0x1u);  // 00333653 push 0x01
        Push(c, 0x82DFEBu);  // 00333655 push 0x82DFEB
        Push(c, 0x0u);  // 0033365A push 0x00
        Push(c, 0x0u);  // 0033365C push 0x00
        Push(c, c.ecx);  // 0033365E push ecx
        c.eax = 0x82B0C0u;  // 0033365F mov eax, 0x82B0C0
        CallAt(c, 0x003319E0, 0x00333669);  // 00333664 call 0x003319E0
        c.eax = R32(0x95F900u);  // 00333669 mov eax, [0x0095F900]
        c.esi = R32(c.eax + 0xCu);  // 0033366E mov esi, [eax+0x0C]
        c.eax = R32(c.eax + 0x4u);  // 00333671 mov eax, [eax+0x04]
        c.edx = 0u;  // 00333674 xor edx, edx
        SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 00333678 setnz dl
        Push(c, 0x82B0F4u);  // 0033367B push 0x82B0F4
        c.esi = R32(c.eax + c.edx * 4);  // 00333680 mov esi, [eax+edx*4]
        c.ecx = R32(c.esi + 0x34u);  // 00333683 mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x4u);  // 00333686 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 00333689 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 0033368C mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x30u), 0x00333691);  // 0033368E call [eax+0x30]
        c.ecx = R32(c.esi + 0x34u);  // 00333691 mov ecx, [esi+0x34]
        W32(c.esi + c.ecx * 4 + 0x38u, 0x3125D0u);  // 00333694 mov dword ptr [esi+ecx*4+0x38], 0x3125D0
        c.edx = R32(c.esi + 0x34u);  // 0033369C mov edx, [esi+0x34]
        c.eax = R32(c.esi + 0x4u);  // 0033369F mov eax, [esi+0x04]
        c.ecx = R32(c.eax + c.edx * 4);  // 003336A2 mov ecx, [eax+edx*4]
        c.edx = R32(c.ecx);  // 003336A5 mov edx, [ecx]
        Push(c, 0x0u);  // 003336A7 push 0x00
        CallAt(c, R32(c.edx + 0x20u), 0x003336AC);  // 003336A9 call [edx+0x20]
        W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003336AC inc [esi+0x34]
        c.eax = R32(0x95F900u);  // 003336AF mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003336B4 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003336B7 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 003336BB mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003336BE setnz cl
        SetLow8(c.eax, 0x1u);  // 003336C1 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 003336C3 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x003336CB);  // 003336C6 call 0x0031F4B0
        c.edi = Pop(c);  // 003336CB pop edi
        c.esi = Pop(c);  // 003336CC pop esi
    }
    return Ret(c);  // 003336CD ret
}

// AutosaveMenu_OnSaveSucceeded (003339F0)
// AutosaveMenu_OnSaveSucceeded: the menu in eax. Unless it shows a result (+0x36), the reload flag 0x95ee08 set when
// the front end's screen 7 is in mode 4 and the "reboot" command run (eax its); else "save succeeded" or
// "overwrite succeeded" (+0x50) with OK
void AutosaveMenu_OnSaveSucceeded(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x36u)));  // 003339F0 mov cl, byte ptr [eax+0x36]
    if ((c.ecx & 0xFF) == 0) {  // 003339F5 jnz 0x00333A18
        c.eax = R32(0x95F8FCu);  // 003339F7 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 003339FC mov ecx, [eax+0x04]
        c.edx = R32(c.ecx + 0x1Cu);  // 003339FF mov edx, [ecx+0x1C]
        SetLow8(c.eax, (R32(c.edx + 0x48u) == 0x4u) ? 1u : 0u);  // 00333A06 setz al
        W8(0x95EE08u, uint8_t((c.eax & 0xFF)));  // 00333A09 mov byte ptr [0x0095EE08], al
        c.eax = 0x82C894u;  // 00333A0E mov eax, 0x82C894
        return Jump(c, 0x002B1EB0);  // 00333A13 jmp 0x002B1EB0
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x50u)));  // 00333A18 mov cl, byte ptr [eax+0x50]
    ua = (c.ecx & 0xFF);
    c.eax = 0x82AFF0u;  // 00333A1D mov eax, 0x82AFF0
    if (ua == 0) {  // 00333A22 jnz 0x00333A29
        c.eax = 0x82AFDCu;  // 00333A24 mov eax, 0x82AFDC
    }
    c.ecx = R32(0x95F900u);  // 00333A29 mov ecx, [0x0095F900]
    Push(c, c.esi);  // 00333A2F push esi
    Push(c, c.edi);  // 00333A30 push edi
    Push(c, 0x1u);  // 00333A31 push 0x01
    Push(c, 0x82DFEBu);  // 00333A33 push 0x82DFEB
    Push(c, 0x0u);  // 00333A38 push 0x00
    Push(c, 0x0u);  // 00333A3A push 0x00
    Push(c, c.ecx);  // 00333A3C push ecx
    CallAt(c, 0x003319E0, 0x00333A42);  // 00333A3D call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333A42 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00333A47 mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 00333A4A mov eax, [eax+0x04]
    c.edx = 0u;  // 00333A4D xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 00333A51 setnz dl
    Push(c, 0x82B0B0u);  // 00333A54 push 0x82B0B0
    c.esi = R32(c.eax + c.edx * 4);  // 00333A59 mov esi, [eax+edx*4]
    c.ecx = R32(c.esi + 0x34u);  // 00333A5C mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333A5F mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00333A62 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333A65 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x30u), 0x00333A6A);  // 00333A67 call [eax+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 00333A6A mov ecx, [esi+0x34]
    W32(c.esi + c.ecx * 4 + 0x38u, 0x312580u);  // 00333A6D mov dword ptr [esi+ecx*4+0x38], 0x312580
    c.edx = R32(c.esi + 0x34u);  // 00333A75 mov edx, [esi+0x34]
    c.eax = R32(c.esi + 0x4u);  // 00333A78 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 00333A7B mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 00333A7E mov edx, [ecx]
    Push(c, 0x0u);  // 00333A80 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x00333A85);  // 00333A82 call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333A85 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333A88 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333A8D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333A90 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333A94 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333A97 setnz cl
    SetLow8(c.eax, 0x1u);  // 00333A9A mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333A9C mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333AA4);  // 00333A9F call 0x0031F4B0
    c.edi = Pop(c);  // 00333AA4 pop edi
    c.esi = Pop(c);  // 00333AA5 pop esi
    return Ret(c);  // 00333AA6 ret
}

// StartProfileLoad (00333BB0)
// AutosaveMenu_StartProfileLoad, ProfileMenu_StartProfileLoad: the "checking the Xbox" message without buttons, then
// the profile (0x95f480) read: the saved-games flag 0x8d50dd cleared, its file list built (eax and esi the profile)
// and the read of its storage started (0xd26f0 on the profile + 4); eax the last call's
void StartProfileLoad(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00333BB0 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00333BB5 push esi
    Push(c, c.edi);  // 00333BB6 push edi
    Push(c, 0x1u);  // 00333BB7 push 0x01
    Push(c, 0x82DFEBu);  // 00333BB9 push 0x82DFEB
    Push(c, 0x0u);  // 00333BBE push 0x00
    Push(c, 0x0u);  // 00333BC0 push 0x00
    Push(c, c.eax);  // 00333BC2 push eax
    c.eax = 0x82B064u;  // 00333BC3 mov eax, 0x82B064
    CallAt(c, 0x003319E0, 0x00333BCD);  // 00333BC8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333BCD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333BD2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333BD5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333BD9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333BDC setnz cl
    SetLow8(c.eax, 0x1u);  // 00333BDF mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333BE1 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333BE9);  // 00333BE4 call 0x0031F4B0
    c.eax = R32(0x95F480u);  // 00333BE9 mov eax, [0x0095F480]
    c.esi = c.eax;  // 00333BEE mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 00333BF0 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x00333BFC);  // 00333BF7 call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 00333BFC add esi, 0x04
    Push(c, c.esi);  // 00333BFF push esi
    CallAt(c, 0x000D26F0, 0x00333C05);  // 00333C00 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 00333C05 add esp, 0x04
    c.edi = Pop(c);  // 00333C08 pop edi
    c.esi = Pop(c);  // 00333C09 pop esi
    return Ret(c);  // 00333C0A ret
}

// AutosaveMenu_ShowUnformattedDialog (00333C10)
// the YES/NO questions
void AutosaveMenu_ShowUnformattedDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00333C10 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00333C15 push esi
    Push(c, c.edi);  // 00333C16 push edi
    Push(c, 0x1u);  // 00333C17 push 0x01
    Push(c, 0x82DFEBu);  // 00333C19 push 0x82DFEB
    Push(c, 0x0u);  // 00333C1E push 0x00
    Push(c, 0x0u);  // 00333C20 push 0x00
    Push(c, c.eax);  // 00333C22 push eax
    c.eax = 0x82B07Cu;  // 00333C23 mov eax, 0x82B07C
    CallAt(c, 0x003319E0, 0x00333C2D);  // 00333C28 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333C2D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333C32 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333C35 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333C39 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333C3C setnz cl
    Push(c, 0x82C8B8u);  // 00333C3F push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 00333C44 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00333C47 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00333C4A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00333C4D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333C50 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00333C55);  // 00333C52 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00333C55 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30CEE0u);  // 00333C58 mov dword ptr [esi+eax*4+0x38], 0x30CEE0
    c.ecx = R32(c.esi + 0x34u);  // 00333C60 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333C63 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00333C66 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333C69 mov eax, [ecx]
    Push(c, 0x0u);  // 00333C6B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333C70);  // 00333C6D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333C70 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333C73 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333C78 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333C7B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333C7F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333C82 setnz cl
    Push(c, 0x82C8A8u);  // 00333C85 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 00333C8A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00333C8D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00333C90 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00333C93 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333C96 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00333C9B);  // 00333C98 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00333C9B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3125D0u);  // 00333C9E mov dword ptr [esi+eax*4+0x38], 0x3125D0
    c.ecx = R32(c.esi + 0x34u);  // 00333CA6 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333CA9 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00333CAC mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333CAF mov eax, [ecx]
    Push(c, 0x0u);  // 00333CB1 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333CB6);  // 00333CB3 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333CB6 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333CB9 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00333CBE mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00333CC1 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00333CC4 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00333CC8 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 00333CCB mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00333CCE mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00333CD4 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00333CD8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333CDD mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333CE0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333CE4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333CE7 setnz cl
    SetLow8(c.eax, 0x1u);  // 00333CEA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333CEC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333CF4);  // 00333CEF call 0x0031F4B0
    c.edi = Pop(c);  // 00333CF4 pop edi
    c.esi = Pop(c);  // 00333CF5 pop esi
    return Ret(c);  // 00333CF6 ret
}

// AutosaveMenu_ShowNoSaveDataDialog (00333D00)
// the autosave screen's OK messages: no save data, format succeeded, delete succeeded (that one first clears the
// menu's +0x39, the menu in eax)
void AutosaveMenu_ShowNoSaveDataDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00333D00 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00333D05 push esi
    Push(c, c.edi);  // 00333D06 push edi
    Push(c, 0x1u);  // 00333D07 push 0x01
    Push(c, 0x82DFEBu);  // 00333D09 push 0x82DFEB
    Push(c, 0x0u);  // 00333D0E push 0x00
    Push(c, 0x0u);  // 00333D10 push 0x00
    Push(c, c.eax);  // 00333D12 push eax
    c.eax = 0x82B094u;  // 00333D13 mov eax, 0x82B094
    CallAt(c, 0x003319E0, 0x00333D1D);  // 00333D18 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333D1D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333D22 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333D25 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333D29 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333D2C setnz cl
    Push(c, 0x82B0B0u);  // 00333D2F push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 00333D34 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00333D37 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00333D3A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00333D3D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333D40 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00333D45);  // 00333D42 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00333D45 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3125D0u);  // 00333D48 mov dword ptr [esi+eax*4+0x38], 0x3125D0
    c.ecx = R32(c.esi + 0x34u);  // 00333D50 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333D53 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00333D56 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333D59 mov eax, [ecx]
    Push(c, 0x0u);  // 00333D5B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333D60);  // 00333D5D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333D60 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333D63 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333D68 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333D6B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333D6F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333D72 setnz cl
    SetLow8(c.eax, 0x1u);  // 00333D75 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333D77 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333D7F);  // 00333D7A call 0x0031F4B0
    c.edi = Pop(c);  // 00333D7F pop edi
    c.esi = Pop(c);  // 00333D80 pop esi
    return Ret(c);  // 00333D81 ret
}

// AutosaveMenu_CheckStorage (00333EE0)
// AutosaveMenu_CheckStorage (the menu in esi): the profile's file list rebuilt, the menu's pending flags cleared
// (+0x84, +0x85, +0x38, +0x52), the storage's device changes polled (0xd0c90 with 8, then 0xd1b40 into a frame
// record). Nothing there (-2, or 0 with no device in the record's +0x18): by the menu's mode (+0x48) the slots
// opened (1), "no save data" (2) or "unformatted" (0); else the profile's save looked for (0x30c300): when found
// the profile load starts, else by the mode the slots opened (0, 1) or "no save data" with the menu marked (2).
// The menu's state (+0x44) is 1 once the slots are opened; eax the last call's
void AutosaveMenu_CheckStorage(X86Context& c) {
    c.eax = R32(0x95F480u);  // 00333EE0 mov eax, [0x0095F480]
    c.esp = c.esp - 0x20u;  // 00333EE5 sub esp, 0x20
    Push(c, c.ebx);  // 00333EE8 push ebx
    CallAt(c, 0x0031ACF0, 0x00333EEE);  // 00333EE9 call 0x0031ACF0
    c.ebx = 0u;  // 00333EEE xor ebx, ebx
    Push(c, 0x8u);  // 00333EF0 push 0x08
    W8(c.esi + 0x84u, uint8_t((c.ebx & 0xFF)));  // 00333EF2 mov byte ptr [esi+0x84], bl
    W8(c.esi + 0x85u, uint8_t((c.ebx & 0xFF)));  // 00333EF8 mov byte ptr [esi+0x85], bl
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00333EFE mov byte ptr [esi+0x38], bl
    CallAt(c, 0x000D0C90, 0x00333F06);  // 00333F01 call 0x000D0C90
    c.eax = c.esp + 0x8u;  // 00333F06 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00333F0A push eax
    W8(c.esi + 0x52u, uint8_t((c.ebx & 0xFF)));  // 00333F0B mov byte ptr [esi+0x52], bl
    CallAt(c, 0x000D1B40, 0x00333F13);  // 00333F0E call 0x000D1B40
    c.esp = c.esp + 0x8u;  // 00333F13 add esp, 0x08
    if (c.eax != 0xFFFFFFFEu) {  // 00333F19 jz 0x00333F25
        if (c.eax != c.ebx) goto loc_00333F40;  // 00333F1D jnz 0x00333F40
        if (R32(c.esp + 0x1Cu) != c.ebx) goto loc_00333F40;  // 00333F23 jnz 0x00333F40
    }
    c.eax = R32(c.esi + 0x48u);  // 00333F25 mov eax, [esi+0x48]
    if (c.eax == 0x1u) goto loc_00333F68;  // 00333F2B jz 0x00333F68
    if (c.eax == 0x2u) goto loc_00333F5E;  // 00333F30 jz 0x00333F5E
    if (c.eax != c.ebx) goto loc_00333F80;  // 00333F34 jnz 0x00333F80
    CallAt(c, 0x00333C10, 0x00333F3B);  // 00333F36 call 0x00333C10
    c.ebx = Pop(c);  // 00333F3B pop ebx
    c.esp = c.esp + 0x20u;  // 00333F3C add esp, 0x20
    return Ret(c);  // 00333F3F ret
loc_00333F40:
    CallAt(c, 0x0030C300, 0x00333F45);  // 00333F40 call 0x0030C300
    if ((c.eax & 0xFF) != 0) goto loc_00333F7B;  // 00333F47 jnz 0x00333F7B
    c.eax = R32(c.esi + 0x48u);  // 00333F49 mov eax, [esi+0x48]
    if (c.eax == 0x1u) goto loc_00333F68;  // 00333F4F jz 0x00333F68
    if (c.eax == c.ebx) goto loc_00333F68;  // 00333F53 jz 0x00333F68
    if (c.eax != 0x2u) goto loc_00333F80;  // 00333F58 jnz 0x00333F80
    W8(c.esi + 0x38u, uint8_t(0x1u));  // 00333F5A mov byte ptr [esi+0x38], 0x01
loc_00333F5E:
    CallAt(c, 0x00333D00, 0x00333F63);  // 00333F5E call 0x00333D00
    c.ebx = Pop(c);  // 00333F63 pop ebx
    c.esp = c.esp + 0x20u;  // 00333F64 add esp, 0x20
    return Ret(c);  // 00333F67 ret
loc_00333F68:
    c.eax = c.esi;  // 00333F68 mov eax, esi
    CallAt(c, 0x0030CF70, 0x00333F6F);  // 00333F6A call 0x0030CF70
    W32(c.esi + 0x44u, 0x1u);  // 00333F6F mov dword ptr [esi+0x44], 0x01
    c.ebx = Pop(c);  // 00333F76 pop ebx
    c.esp = c.esp + 0x20u;  // 00333F77 add esp, 0x20
    return Ret(c);  // 00333F7A ret
loc_00333F7B:
    CallAt(c, 0x00333BB0, 0x00333F80);  // 00333F7B call 0x00333BB0
loc_00333F80:
    c.ebx = Pop(c);  // 00333F80 pop ebx
    c.esp = c.esp + 0x20u;  // 00333F81 add esp, 0x20
    return Ret(c);  // 00333F84 ret
}

// ShowSaveWarning_00334B70 (00334B70)
// AutosaveMenu_ShowSaveWarning, ProfileMenu_ShowSaveWarning (the menu in esi): the play time so far (0x95fd14 made
// the time since 0x8ddaa8, less what it held), plus the slot's saved time when the slot is used (the profile's
// used flags +0x11e7, its slots +0x28c, 0x3cc bytes each: days +0x50, hours +0x4c, minutes +0x48, seconds +0x44),
// split into days, hours, minutes and seconds (0x8dce58..64, the seconds in eax), the slot's labels set up
// (SaveSlot_Init), then "save" or, over a used slot, "overwrite" asked without buttons; eax the layout's
void ShowSaveWarning_00334B70(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(0x8DDAA8u));  // 00334B70 movss xmm0, dword ptr [0x008DDAA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x95FD14u);  // 00334B78 subss xmm0, [0x0095FD14]
    W32(0x95FD14u, c.xmm[0].u[0]);  // 00334B80 movss [0x0095FD14], xmm0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x54u)));  // 00334B88 mov al, byte ptr [esi+0x54]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00334B8D push ebx
    c.ebx = R32(0x95F480u);  // 00334B8E mov ebx, [0x0095F480]
    Push(c, c.edi);  // 00334B94 push edi
    if (ua == 0) goto loc_00334BE9;  // 00334B95 jz 0x00334BE9
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00334B97 movsx eax, word ptr [esi+0x22]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x11E7u)));  // 00334B9B mov cl, byte ptr [eax+ebx*1+0x11E7]
    if ((c.ecx & 0xFF) == 0) goto loc_00334BE9;  // 00334BA4 jz 0x00334BE9
    SetLow8(c.ecx, uint32_t(R8(c.ebx + c.eax * 1 + 0x11E7u)));  // 00334BA6 mov cl, byte ptr [ebx+eax*1+0x11E7]
    if ((c.ecx & 0xFF) != 0) {  // 00334BAF jz 0x00334BC0
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3CCu));  // 00334BB1 imul eax, eax, 0x3CC
        c.eax = c.eax + c.ebx * 1 + 0x28Cu;  // 00334BB7 lea eax, [eax+ebx*1+0x28C]
        goto loc_00334BC2;  // 00334BBE jmp 0x00334BC2
    }
    c.eax = 0u;  // 00334BC0 xor eax, eax
loc_00334BC2:
    c.ecx = R32(c.eax + 0x50u);  // 00334BC2 mov ecx, [eax+0x50]
    c.edx = R32(c.eax + 0x4Cu);  // 00334BC5 mov edx, [eax+0x4C]
    c.edi = R32(c.eax + 0x48u);  // 00334BC8 mov edi, [eax+0x48]
    c.ecx = c.ecx + c.ecx * 2;  // 00334BCB lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 8;  // 00334BCE lea ecx, [edx+ecx*8]
    c.edx = R32(c.eax + 0x44u);  // 00334BD1 mov edx, [eax+0x44]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 00334BD4 imul ecx, ecx, 0x3C
    c.ecx = c.ecx + c.edi;  // 00334BD7 add ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 00334BD9 imul ecx, ecx, 0x3C
    c.ecx = c.ecx + c.edx;  // 00334BDC add ecx, edx
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00334BDE cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00334BE2 addss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00334BE6 movaps xmm0, xmm1
loc_00334BE9:
    Push(c, 0x8DCE64u);  // 00334BE9 push 0x8DCE64
    Push(c, 0x8DCE60u);  // 00334BEE push 0x8DCE60
    Push(c, 0x8DCE5Cu);  // 00334BF3 push 0x8DCE5C
    Push(c, 0x8DCE58u);  // 00334BF8 push 0x8DCE58
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00334BFD cvttss2si eax, xmm0
    CallAt(c, 0x0030D140, 0x00334C06);  // 00334C01 call 0x0030D140
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00334C06 movsx edx, word ptr [esi+0x22]
    Push(c, 0x0u);  // 00334C0A push 0x00
    Push(c, c.edx);  // 00334C0C push edx
    CallAt(c, 0x0030C4D0, 0x00334C12);  // 00334C0D call 0x0030C4D0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x54u)));  // 00334C12 mov al, byte ptr [esi+0x54]
    ua = (c.eax & 0xFF);
    Push(c, 0x1u);  // 00334C17 push 0x01
    Push(c, 0x82DFEBu);  // 00334C19 push 0x82DFEB
    Push(c, 0x0u);  // 00334C1E push 0x00
    Push(c, 0x0u);  // 00334C20 push 0x00
    if (ua != 0) {  // 00334C22 jz 0x00334C31
        c.eax = R32(0x95F900u);  // 00334C24 mov eax, [0x0095F900]
        Push(c, c.eax);  // 00334C29 push eax
        c.eax = 0x82AE24u;  // 00334C2A mov eax, 0x82AE24
        goto loc_00334C3D;  // 00334C2F jmp 0x00334C3D
    }
    c.ecx = R32(0x95F900u);  // 00334C31 mov ecx, [0x0095F900]
    Push(c, c.ecx);  // 00334C37 push ecx
    c.eax = 0x82AE0Cu;  // 00334C38 mov eax, 0x82AE0C
loc_00334C3D:
    CallAt(c, 0x003319E0, 0x00334C42);  // 00334C3D call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334C42 mov eax, [0x0095F900]
    c.ecx = R32(c.eax + 0xCu);  // 00334C47 mov ecx, [eax+0x0C]
    c.edx = 0u;  // 00334C4A xor edx, edx
    ua = c.ecx;
    c.ecx = R32(c.eax + 0x4u);  // 00334C4E mov ecx, [eax+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00334C51 setnz dl
    SetLow8(c.eax, 0x1u);  // 00334C54 mov al, 0x01
    c.edi = R32(c.ecx + c.edx * 4);  // 00334C56 mov edi, [ecx+edx*4]
    CallAt(c, 0x0031F4B0, 0x00334C5E);  // 00334C59 call 0x0031F4B0
    c.edi = Pop(c);  // 00334C5E pop edi
    c.ebx = Pop(c);  // 00334C5F pop ebx
    return Ret(c);  // 00334C60 ret
}

// ProfileMenu_ShowSaveSuccessDialog (00334FE0)
// ProfileMenu_ShowSaveSuccessDialog: the saved slot (+0x50) kept in 0x8dce40, the menu (eax) marked saved (+0x38),
// then "save succeeded" or, when a save was overwritten (+0x54), "overwrite succeeded"
void ProfileMenu_ShowSaveSuccessDialog(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x50u);  // 00334FE0 mov ecx, [eax+0x50]
    W32(0x8DCE40u, c.ecx);  // 00334FE3 mov [0x008DCE40], ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x54u)));  // 00334FE9 mov cl, byte ptr [eax+0x54]
    ua = (c.ecx & 0xFF);
    W8(c.eax + 0x38u, uint8_t(0x1u));  // 00334FEE mov byte ptr [eax+0x38], 0x01
    c.eax = 0x82AFF0u;  // 00334FF2 mov eax, 0x82AFF0
    if (ua == 0) {  // 00334FF7 jnz 0x00334FFE
        c.eax = 0x82AFDCu;  // 00334FF9 mov eax, 0x82AFDC
    }
    c.edx = R32(0x95F900u);  // 00334FFE mov edx, [0x0095F900]
    Push(c, c.esi);  // 00335004 push esi
    Push(c, c.edi);  // 00335005 push edi
    Push(c, 0x1u);  // 00335006 push 0x01
    Push(c, 0x82DFEBu);  // 00335008 push 0x82DFEB
    Push(c, 0x0u);  // 0033500D push 0x00
    Push(c, 0x0u);  // 0033500F push 0x00
    Push(c, c.edx);  // 00335011 push edx
    CallAt(c, 0x003319E0, 0x00335017);  // 00335012 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00335017 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033501C mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033501F xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00335023 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00335026 setnz cl
    Push(c, 0x82B0B0u);  // 00335029 push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 0033502E mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00335031 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00335034 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00335037 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 0033503A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033503F);  // 0033503C call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033503F mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30D240u);  // 00335042 mov dword ptr [esi+eax*4+0x38], 0x30D240
    c.ecx = R32(c.esi + 0x34u);  // 0033504A mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 0033504D mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00335050 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00335053 mov eax, [ecx]
    Push(c, 0x0u);  // 00335055 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x0033505A);  // 00335057 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 0033505A inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 0033505D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00335062 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00335065 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00335069 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033506C setnz cl
    SetLow8(c.eax, 0x1u);  // 0033506F mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00335071 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00335079);  // 00335074 call 0x0031F4B0
    c.edi = Pop(c);  // 00335079 pop edi
    c.esi = Pop(c);  // 0033507A pop esi
    return Ret(c);  // 0033507B ret
}

// StartProfileLoad_00335180 (00335180)
// AutosaveMenu_StartProfileLoad, ProfileMenu_StartProfileLoad: the "checking the Xbox" message without buttons, then
// the profile (0x95f480) read: the saved-games flag 0x8d50dd cleared, its file list built (eax and esi the profile)
// and the read of its storage started (0xd26f0 on the profile + 4); eax the last call's
void StartProfileLoad_00335180(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00335180 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00335185 push esi
    Push(c, c.edi);  // 00335186 push edi
    Push(c, 0x1u);  // 00335187 push 0x01
    Push(c, 0x82DFEBu);  // 00335189 push 0x82DFEB
    Push(c, 0x0u);  // 0033518E push 0x00
    Push(c, 0x0u);  // 00335190 push 0x00
    Push(c, c.eax);  // 00335192 push eax
    c.eax = 0x82B064u;  // 00335193 mov eax, 0x82B064
    CallAt(c, 0x003319E0, 0x0033519D);  // 00335198 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033519D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003351A2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003351A5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003351A9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003351AC setnz cl
    SetLow8(c.eax, 0x1u);  // 003351AF mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003351B1 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003351B9);  // 003351B4 call 0x0031F4B0
    c.eax = R32(0x95F480u);  // 003351B9 mov eax, [0x0095F480]
    c.esi = c.eax;  // 003351BE mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 003351C0 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x003351CC);  // 003351C7 call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 003351CC add esi, 0x04
    Push(c, c.esi);  // 003351CF push esi
    CallAt(c, 0x000D26F0, 0x003351D5);  // 003351D0 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 003351D5 add esp, 0x04
    c.edi = Pop(c);  // 003351D8 pop edi
    c.esi = Pop(c);  // 003351D9 pop esi
    return Ret(c);  // 003351DA ret
}

// ProfileMenu_ShowUnformattedDialog (003351E0)
void ProfileMenu_ShowUnformattedDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003351E0 mov eax, [0x0095F900]
    Push(c, c.esi);  // 003351E5 push esi
    Push(c, c.edi);  // 003351E6 push edi
    Push(c, 0x1u);  // 003351E7 push 0x01
    Push(c, 0x82DFEBu);  // 003351E9 push 0x82DFEB
    Push(c, 0x0u);  // 003351EE push 0x00
    Push(c, 0x0u);  // 003351F0 push 0x00
    Push(c, c.eax);  // 003351F2 push eax
    c.eax = 0x82B07Cu;  // 003351F3 mov eax, 0x82B07C
    CallAt(c, 0x003319E0, 0x003351FD);  // 003351F8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003351FD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00335202 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00335205 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00335209 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033520C setnz cl
    Push(c, 0x82C8B8u);  // 0033520F push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 00335214 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00335217 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033521A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033521D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00335220 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00335225);  // 00335222 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00335225 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30D2E0u);  // 00335228 mov dword ptr [esi+eax*4+0x38], 0x30D2E0
    c.ecx = R32(c.esi + 0x34u);  // 00335230 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00335233 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00335236 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00335239 mov eax, [ecx]
    Push(c, 0x0u);  // 0033523B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00335240);  // 0033523D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00335240 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00335243 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00335248 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033524B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033524F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00335252 setnz cl
    Push(c, 0x82C8A8u);  // 00335255 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 0033525A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033525D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00335260 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00335263 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00335266 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033526B);  // 00335268 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033526B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x31B250u);  // 0033526E mov dword ptr [esi+eax*4+0x38], 0x31B250
    c.ecx = R32(c.esi + 0x34u);  // 00335276 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00335279 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033527C mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033527F mov eax, [ecx]
    Push(c, 0x0u);  // 00335281 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00335286);  // 00335283 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00335286 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00335289 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 0033528E mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00335291 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00335294 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00335298 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 0033529B mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 0033529E mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 003352A4 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 003352A8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003352AD mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003352B0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003352B4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003352B7 setnz cl
    SetLow8(c.eax, 0x1u);  // 003352BA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003352BC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003352C4);  // 003352BF call 0x0031F4B0
    c.edi = Pop(c);  // 003352C4 pop edi
    c.esi = Pop(c);  // 003352C5 pop esi
    return Ret(c);  // 003352C6 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0030D4C0) { decomp::exact::CreateProfileMenu_ToggleCase(ctx); }
DECOMP_FUNC(00330980) { decomp::exact::CreateProfileMenu_Dtor(ctx); }
DECOMP_FUNC(003334B0) { decomp::exact::ShowSaveWarning(ctx); }
DECOMP_FUNC(00333640) { decomp::exact::AutosaveMenu_ShowNoSaveDialog(ctx); }
DECOMP_FUNC(003339F0) { decomp::exact::AutosaveMenu_OnSaveSucceeded(ctx); }
DECOMP_FUNC(00333BB0) { decomp::exact::StartProfileLoad(ctx); }
DECOMP_FUNC(00333C10) { decomp::exact::AutosaveMenu_ShowUnformattedDialog(ctx); }
DECOMP_FUNC(00333D00) { decomp::exact::AutosaveMenu_ShowNoSaveDataDialog(ctx); }
DECOMP_FUNC(00333EE0) { decomp::exact::AutosaveMenu_CheckStorage(ctx); }
DECOMP_FUNC(00334B70) { decomp::exact::ShowSaveWarning_00334B70(ctx); }
DECOMP_FUNC(00334FE0) { decomp::exact::ProfileMenu_ShowSaveSuccessDialog(ctx); }
DECOMP_FUNC(00335180) { decomp::exact::StartProfileLoad_00335180(ctx); }
DECOMP_FUNC(003351E0) { decomp::exact::ProfileMenu_ShowUnformattedDialog(ctx); }
