// cgame/cg_hud: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// HudManager_Dtor (000123B0)
// HudManager_Dtor: the manager's fifteen components deleted (+0x04 to +0x38, then +0x40, +0x3c) and its three
// arrays (+0x48, +0x4c, +0x50) freed (eax not kept: no caller reads it)
void HudManager_Dtor(X86Context& c) {
    Push(c, c.esi);  // 000123B0 push esi
    c.esi = c.ecx;  // 000123B1 mov esi, ecx
    CallAt(c, 0x00319F20, 0x000123B8);  // 000123B3 call 0x00319F20
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000123BD jz 0x000123C8
        Push(c, c.esi);  // 000123BF push esi
        CallAt(c, 0x000428D0, 0x000123C5);  // 000123C0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000123C5 add esp, 0x04
    }
    c.eax = c.esi;  // 000123C8 mov eax, esi
    c.esi = Pop(c);  // 000123CA pop esi
    return Ret(c, 0x4);  // 000123CB ret 0x04
}

// HudComp_DeletingDtor (00012400)
// a component deleted: its vtable, its children, the base vtable, the object freed by the flags
void HudComp_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00012405 push esi
    c.esi = c.ecx;  // 00012406 mov esi, ecx
    W32(c.esi, 0x8286FCu);  // 00012408 mov dword ptr [esi], 0x8286FC
    if ((ua & ub) != 0) {  // 0001240E jz 0x00012419
        Push(c, c.esi);  // 00012410 push esi
        CallAt(c, 0x000428D0, 0x00012416);  // 00012411 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012416 add esp, 0x04
    }
    c.eax = c.esi;  // 00012419 mov eax, esi
    c.esi = Pop(c);  // 0001241B pop esi
    return Ret(c, 0x4);  // 0001241C ret 0x04
}

// HudCompGrenadeCook_Dtor (00012420)
// HudCompGrenadeCook_Dtor: the six pictures at +0x08.. (the vtable always in eax) and the text at +0x20 deleted
void HudCompGrenadeCook_Dtor(X86Context& c) {
    Push(c, c.edi);  // 00012420 push edi
    c.edi = c.ecx;  // 00012421 mov edi, ecx
    CallAt(c, 0x00318F30, 0x00012428);  // 00012423 call 0x00318F30
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001242D jz 0x00012438
        Push(c, c.edi);  // 0001242F push edi
        CallAt(c, 0x000428D0, 0x00012435);  // 00012430 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012435 add esp, 0x04
    }
    c.eax = c.edi;  // 00012438 mov eax, edi
    c.edi = Pop(c);  // 0001243A pop edi
    return Ret(c, 0x4);  // 0001243B ret 0x04
}

// HudCompCompass_Dtor (00012440)
// HudCompCompass_Dtor (and HudCompGrenadeCook_Dtor below; eax not kept by either, their one caller sets it): the
// compass's eight pictures deleted (+0x14, +0x18, +0x2c, +0x30, +0x20, +0x24, +0x28, +0x1c)
void HudCompCompass_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00012440 push esi
    c.esi = c.ecx;  // 00012441 mov esi, ecx
    CallAt(c, 0x00318380, 0x00012448);  // 00012443 call 0x00318380
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001244D jz 0x00012458
        Push(c, c.esi);  // 0001244F push esi
        CallAt(c, 0x000428D0, 0x00012455);  // 00012450 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012455 add esp, 0x04
    }
    c.eax = c.esi;  // 00012458 mov eax, esi
    c.esi = Pop(c);  // 0001245A pop esi
    return Ret(c, 0x4);  // 0001245B ret 0x04
}

// HudCompMeter_Ctor (00317BD0)
// HudCompMeter's constructor: visible, its vtable 0x8299b8, no panel (+8), the 12 pip pairs (+0xc..) empty,
// +0xe4, +0xe8 and the float +0xec zero
void HudCompMeter_Ctor(X86Context& c) {
    Push(c, c.esi);  // 00317BD0 push esi
    c.esi = 0u;  // 00317BD1 xor esi, esi
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00317BD3 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x8299B8u);  // 00317BD7 mov dword ptr [eax], 0x8299B8
    W32(c.eax + 0x8u, c.esi);  // 00317BDD mov [eax+0x08], esi
    c.ecx = c.eax + 0x10u;  // 00317BE0 lea ecx, [eax+0x10]
    c.edx = 0xCu;  // 00317BE3 mov edx, 0x0C
loc_00317BE8:
    W32(c.ecx - 0x4u, c.esi);  // 00317BE8 mov [ecx-0x04], esi
    W32(c.ecx, c.esi);  // 00317BEB mov [ecx], esi
    c.ecx = c.ecx + 0x8u;  // 00317BED add ecx, 0x08
    c.edx = c.edx - 1u;  // 00317BF0 dec edx
    if (c.edx != 0) goto loc_00317BE8;  // 00317BF1 jnz 0x00317BE8
    c.xmm[0] = X86Xmm{};  // 00317BF3 xorps xmm0, xmm0
    W32(c.eax + 0xE4u, c.esi);  // 00317BF6 mov [eax+0xE4], esi
    W32(c.eax + 0xE8u, c.esi);  // 00317BFC mov [eax+0xE8], esi
    W32(c.eax + 0xECu, c.xmm[0].u[0]);  // 00317C02 movss [eax+0xEC], xmm0
    c.esi = Pop(c);  // 00317C0A pop esi
    return Ret(c);  // 00317C0B ret
}

// HudCompCompass_Dtor_00318380 (00318380)
// HudCompCompass_Dtor (and HudCompGrenadeCook_Dtor below; eax not kept by either, their one caller sets it): the
// compass's eight pictures deleted (+0x14, +0x18, +0x2c, +0x30, +0x20, +0x24, +0x28, +0x1c)
void HudCompCompass_Dtor_00318380(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esi + 0x14u);  // 00318380 mov ecx, [esi+0x14]
    ua = c.ecx;
    W32(c.esi, 0x82884Cu);  // 00318385 mov dword ptr [esi], 0x82884C
    if (ua != 0) {  // 0031838B jz 0x00318393
        c.eax = R32(c.ecx);  // 0031838D mov eax, [ecx]
        Push(c, 0x1u);  // 0031838F push 0x01
        CallAt(c, R32(c.eax), 0x00318393);  // 00318391 call [eax]
    }
    c.ecx = R32(c.esi + 0x18u);  // 00318393 mov ecx, [esi+0x18]
    if (c.ecx != 0) {  // 00318398 jz 0x003183A0
        c.edx = R32(c.ecx);  // 0031839A mov edx, [ecx]
        Push(c, 0x1u);  // 0031839C push 0x01
        CallAt(c, R32(c.edx), 0x003183A0);  // 0031839E call [edx]
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 003183A0 mov ecx, [esi+0x2C]
    if (c.ecx != 0) {  // 003183A5 jz 0x003183AD
        c.eax = R32(c.ecx);  // 003183A7 mov eax, [ecx]
        Push(c, 0x1u);  // 003183A9 push 0x01
        CallAt(c, R32(c.eax), 0x003183AD);  // 003183AB call [eax]
    }
    c.ecx = R32(c.esi + 0x30u);  // 003183AD mov ecx, [esi+0x30]
    if (c.ecx != 0) {  // 003183B2 jz 0x003183BA
        c.edx = R32(c.ecx);  // 003183B4 mov edx, [ecx]
        Push(c, 0x1u);  // 003183B6 push 0x01
        CallAt(c, R32(c.edx), 0x003183BA);  // 003183B8 call [edx]
    }
    c.ecx = R32(c.esi + 0x20u);  // 003183BA mov ecx, [esi+0x20]
    if (c.ecx != 0) {  // 003183BF jz 0x003183C7
        c.eax = R32(c.ecx);  // 003183C1 mov eax, [ecx]
        Push(c, 0x1u);  // 003183C3 push 0x01
        CallAt(c, R32(c.eax), 0x003183C7);  // 003183C5 call [eax]
    }
    c.ecx = R32(c.esi + 0x24u);  // 003183C7 mov ecx, [esi+0x24]
    if (c.ecx != 0) {  // 003183CC jz 0x003183D4
        c.edx = R32(c.ecx);  // 003183CE mov edx, [ecx]
        Push(c, 0x1u);  // 003183D0 push 0x01
        CallAt(c, R32(c.edx), 0x003183D4);  // 003183D2 call [edx]
    }
    c.ecx = R32(c.esi + 0x28u);  // 003183D4 mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 003183D9 jz 0x003183E1
        c.eax = R32(c.ecx);  // 003183DB mov eax, [ecx]
        Push(c, 0x1u);  // 003183DD push 0x01
        CallAt(c, R32(c.eax), 0x003183E1);  // 003183DF call [eax]
    }
    c.ecx = R32(c.esi + 0x1Cu);  // 003183E1 mov ecx, [esi+0x1C]
    if (c.ecx != 0) {  // 003183E6 jz 0x003183EE
        c.edx = R32(c.ecx);  // 003183E8 mov edx, [ecx]
        Push(c, 0x1u);  // 003183EA push 0x01
        CallAt(c, R32(c.edx), 0x003183EE);  // 003183EC call [edx]
    }
    W32(c.esi, 0x8286FCu);  // 003183EE mov dword ptr [esi], 0x8286FC
    return Ret(c);  // 003183F4 ret
}

// HudCompGrenadeCook_Dtor_00318F30 (00318F30)
// HudCompGrenadeCook_Dtor: the six pictures at +0x08.. (the vtable always in eax) and the text at +0x20 deleted
void HudCompGrenadeCook_Dtor_00318F30(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00318F30 push ebx
    Push(c, c.esi);  // 00318F31 push esi
    W32(c.edi, 0x82A5BCu);  // 00318F32 mov dword ptr [edi], 0x82A5BC
    c.esi = c.edi + 0x8u;  // 00318F38 lea esi, [edi+0x08]
    c.ebx = 0x6u;  // 00318F3B mov ebx, 0x06
loc_00318F40:
    c.ecx = R32(c.esi);  // 00318F40 mov ecx, [esi]
    if (c.ecx != 0) {  // 00318F44 jz 0x00318F4C
        c.eax = R32(c.ecx);  // 00318F46 mov eax, [ecx]
        Push(c, 0x1u);  // 00318F48 push 0x01
        CallAt(c, R32(c.eax), 0x00318F4C);  // 00318F4A call [eax]
    }
    c.esi = c.esi + 0x4u;  // 00318F4C add esi, 0x04
    c.ebx = c.ebx - 1u;  // 00318F4F dec ebx
    if (c.ebx != 0) goto loc_00318F40;  // 00318F50 jnz 0x00318F40
    c.ecx = R32(c.edi + 0x20u);  // 00318F52 mov ecx, [edi+0x20]
    ua = c.ecx;
    c.esi = Pop(c);  // 00318F57 pop esi
    c.ebx = Pop(c);  // 00318F58 pop ebx
    if (ua != 0) {  // 00318F59 jz 0x00318F61
        c.edx = R32(c.ecx);  // 00318F5B mov edx, [ecx]
        Push(c, 0x1u);  // 00318F5D push 0x01
        CallAt(c, R32(c.edx), 0x00318F61);  // 00318F5F call [edx]
    }
    W32(c.edi, 0x8286FCu);  // 00318F61 mov dword ptr [edi], 0x8286FC
    return Ret(c);  // 00318F67 ret
}

// HudManager_HideAll (00319CB0)
// every component hidden (the compass' flag cleared)
void HudManager_HideAll(X86Context& c) {
    c.ecx = R32(c.esi + 0x4u);  // 00319CB0 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 00319CB3 mov eax, [ecx]
    Push(c, 0x0u);  // 00319CB5 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319CBA);  // 00319CB7 call [eax+0x14]
    c.ecx = R32(c.esi + 0x4u);  // 00319CBA mov ecx, [esi+0x04]
    W8(c.ecx + 0x3Cu, uint8_t(0x0u));  // 00319CBD mov byte ptr [ecx+0x3C], 0x00
    c.ecx = R32(c.esi + 0x8u);  // 00319CC1 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00319CC4 mov edx, [ecx]
    Push(c, 0x0u);  // 00319CC6 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319CCB);  // 00319CC8 call [edx+0x14]
    c.ecx = R32(c.esi + 0xCu);  // 00319CCB mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 00319CCE mov eax, [ecx]
    Push(c, 0x0u);  // 00319CD0 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319CD5);  // 00319CD2 call [eax+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 00319CD5 mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 00319CD8 mov edx, [ecx]
    Push(c, 0x0u);  // 00319CDA push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319CDF);  // 00319CDC call [edx+0x14]
    c.ecx = R32(c.esi + 0x14u);  // 00319CDF mov ecx, [esi+0x14]
    c.eax = R32(c.ecx);  // 00319CE2 mov eax, [ecx]
    Push(c, 0x0u);  // 00319CE4 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319CE9);  // 00319CE6 call [eax+0x14]
    c.ecx = R32(c.esi + 0x18u);  // 00319CE9 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx);  // 00319CEC mov edx, [ecx]
    Push(c, 0x0u);  // 00319CEE push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319CF3);  // 00319CF0 call [edx+0x14]
    c.ecx = R32(c.esi + 0x1Cu);  // 00319CF3 mov ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 00319CF6 mov eax, [ecx]
    Push(c, 0x0u);  // 00319CF8 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319CFD);  // 00319CFA call [eax+0x14]
    c.ecx = R32(c.esi + 0x20u);  // 00319CFD mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00319D00 mov edx, [ecx]
    Push(c, 0x0u);  // 00319D02 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319D07);  // 00319D04 call [edx+0x14]
    c.ecx = R32(c.esi + 0x28u);  // 00319D07 mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 00319D0A mov eax, [ecx]
    Push(c, 0x0u);  // 00319D0C push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319D11);  // 00319D0E call [eax+0x14]
    c.ecx = R32(c.esi + 0x2Cu);  // 00319D11 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 00319D14 mov edx, [ecx]
    Push(c, 0x0u);  // 00319D16 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319D1B);  // 00319D18 call [edx+0x14]
    c.ecx = R32(c.esi + 0x30u);  // 00319D1B mov ecx, [esi+0x30]
    c.eax = R32(c.ecx);  // 00319D1E mov eax, [ecx]
    Push(c, 0x0u);  // 00319D20 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319D25);  // 00319D22 call [eax+0x14]
    c.ecx = R32(c.esi + 0x34u);  // 00319D25 mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 00319D28 mov edx, [ecx]
    Push(c, 0x0u);  // 00319D2A push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319D2F);  // 00319D2C call [edx+0x14]
    c.ecx = R32(c.esi + 0x38u);  // 00319D2F mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00319D32 mov eax, [ecx]
    Push(c, 0x0u);  // 00319D34 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319D39);  // 00319D36 call [eax+0x14]
    c.ecx = R32(c.esi + 0x40u);  // 00319D39 mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 00319D3C mov edx, [ecx]
    Push(c, 0x0u);  // 00319D3E push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319D43);  // 00319D40 call [edx+0x14]
    return Ret(c);  // 00319D43 ret
}

// HudManager_LayoutDefault (00319D50)
// the default layout: the compass (its flag cleared) and +0x08 ... +0x18, +0x30, +0x34 shown, the rest hidden, +0x40
// hidden and shown again
void HudManager_LayoutDefault(X86Context& c) {
    c.ecx = R32(c.esi + 0x4u);  // 00319D50 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 00319D53 mov eax, [ecx]
    Push(c, 0x1u);  // 00319D55 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319D5A);  // 00319D57 call [eax+0x14]
    c.ecx = R32(c.esi + 0x4u);  // 00319D5A mov ecx, [esi+0x04]
    W8(c.ecx + 0x3Cu, uint8_t(0x0u));  // 00319D5D mov byte ptr [ecx+0x3C], 0x00
    c.ecx = R32(c.esi + 0x8u);  // 00319D61 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00319D64 mov edx, [ecx]
    Push(c, 0x1u);  // 00319D66 push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319D6B);  // 00319D68 call [edx+0x14]
    c.ecx = R32(c.esi + 0xCu);  // 00319D6B mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 00319D6E mov eax, [ecx]
    Push(c, 0x1u);  // 00319D70 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319D75);  // 00319D72 call [eax+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 00319D75 mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 00319D78 mov edx, [ecx]
    Push(c, 0x1u);  // 00319D7A push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319D7F);  // 00319D7C call [edx+0x14]
    c.ecx = R32(c.esi + 0x14u);  // 00319D7F mov ecx, [esi+0x14]
    c.eax = R32(c.ecx);  // 00319D82 mov eax, [ecx]
    Push(c, 0x1u);  // 00319D84 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319D89);  // 00319D86 call [eax+0x14]
    c.ecx = R32(c.esi + 0x18u);  // 00319D89 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx);  // 00319D8C mov edx, [ecx]
    Push(c, 0x1u);  // 00319D8E push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319D93);  // 00319D90 call [edx+0x14]
    c.ecx = R32(c.esi + 0x1Cu);  // 00319D93 mov ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 00319D96 mov eax, [ecx]
    Push(c, 0x0u);  // 00319D98 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319D9D);  // 00319D9A call [eax+0x14]
    c.ecx = R32(c.esi + 0x20u);  // 00319D9D mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00319DA0 mov edx, [ecx]
    Push(c, 0x0u);  // 00319DA2 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319DA7);  // 00319DA4 call [edx+0x14]
    c.ecx = R32(c.esi + 0x28u);  // 00319DA7 mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 00319DAA mov eax, [ecx]
    Push(c, 0x0u);  // 00319DAC push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319DB1);  // 00319DAE call [eax+0x14]
    c.ecx = R32(c.esi + 0x2Cu);  // 00319DB1 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 00319DB4 mov edx, [ecx]
    Push(c, 0x0u);  // 00319DB6 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319DBB);  // 00319DB8 call [edx+0x14]
    c.ecx = R32(c.esi + 0x30u);  // 00319DBB mov ecx, [esi+0x30]
    c.eax = R32(c.ecx);  // 00319DBE mov eax, [ecx]
    Push(c, 0x1u);  // 00319DC0 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319DC5);  // 00319DC2 call [eax+0x14]
    c.ecx = R32(c.esi + 0x34u);  // 00319DC5 mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 00319DC8 mov edx, [ecx]
    Push(c, 0x1u);  // 00319DCA push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319DCF);  // 00319DCC call [edx+0x14]
    c.ecx = R32(c.esi + 0x38u);  // 00319DCF mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00319DD2 mov eax, [ecx]
    Push(c, 0x0u);  // 00319DD4 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319DD9);  // 00319DD6 call [eax+0x14]
    c.ecx = R32(c.esi + 0x40u);  // 00319DD9 mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 00319DDC mov edx, [ecx]
    Push(c, 0x0u);  // 00319DDE push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319DE3);  // 00319DE0 call [edx+0x14]
    c.ecx = R32(c.esi + 0x40u);  // 00319DE3 mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 00319DE6 mov eax, [ecx]
    Push(c, 0x1u);  // 00319DE8 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319DED);  // 00319DEA call [eax+0x14]
    return Ret(c);  // 00319DED ret
}

// HudManager_Dtor_00319F20 (00319F20)
// HudManager_Dtor: the manager's fifteen components deleted (+0x04 to +0x38, then +0x40, +0x3c) and its three
// arrays (+0x48, +0x4c, +0x50) freed (eax not kept: no caller reads it)
void HudManager_Dtor_00319F20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00319F20 push esi
    c.esi = c.ecx;  // 00319F21 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 00319F23 mov ecx, [esi+0x04]
    ua = c.ecx;
    W32(c.esi, 0x82A5D8u);  // 00319F28 mov dword ptr [esi], 0x82A5D8
    if (ua != 0) {  // 00319F2E jz 0x00319F36
        c.eax = R32(c.ecx);  // 00319F30 mov eax, [ecx]
        Push(c, 0x1u);  // 00319F32 push 0x01
        CallAt(c, R32(c.eax), 0x00319F36);  // 00319F34 call [eax]
    }
    c.ecx = R32(c.esi + 0x8u);  // 00319F36 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 00319F3B jz 0x00319F43
        c.edx = R32(c.ecx);  // 00319F3D mov edx, [ecx]
        Push(c, 0x1u);  // 00319F3F push 0x01
        CallAt(c, R32(c.edx), 0x00319F43);  // 00319F41 call [edx]
    }
    c.ecx = R32(c.esi + 0xCu);  // 00319F43 mov ecx, [esi+0x0C]
    if (c.ecx != 0) {  // 00319F48 jz 0x00319F50
        c.eax = R32(c.ecx);  // 00319F4A mov eax, [ecx]
        Push(c, 0x1u);  // 00319F4C push 0x01
        CallAt(c, R32(c.eax), 0x00319F50);  // 00319F4E call [eax]
    }
    c.ecx = R32(c.esi + 0x10u);  // 00319F50 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 00319F55 jz 0x00319F5D
        c.edx = R32(c.ecx);  // 00319F57 mov edx, [ecx]
        Push(c, 0x1u);  // 00319F59 push 0x01
        CallAt(c, R32(c.edx), 0x00319F5D);  // 00319F5B call [edx]
    }
    c.ecx = R32(c.esi + 0x14u);  // 00319F5D mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 00319F62 jz 0x00319F6A
        c.eax = R32(c.ecx);  // 00319F64 mov eax, [ecx]
        Push(c, 0x1u);  // 00319F66 push 0x01
        CallAt(c, R32(c.eax), 0x00319F6A);  // 00319F68 call [eax]
    }
    c.ecx = R32(c.esi + 0x18u);  // 00319F6A mov ecx, [esi+0x18]
    if (c.ecx != 0) {  // 00319F6F jz 0x00319F77
        c.edx = R32(c.ecx);  // 00319F71 mov edx, [ecx]
        Push(c, 0x1u);  // 00319F73 push 0x01
        CallAt(c, R32(c.edx), 0x00319F77);  // 00319F75 call [edx]
    }
    c.ecx = R32(c.esi + 0x1Cu);  // 00319F77 mov ecx, [esi+0x1C]
    if (c.ecx != 0) {  // 00319F7C jz 0x00319F84
        c.eax = R32(c.ecx);  // 00319F7E mov eax, [ecx]
        Push(c, 0x1u);  // 00319F80 push 0x01
        CallAt(c, R32(c.eax), 0x00319F84);  // 00319F82 call [eax]
    }
    c.ecx = R32(c.esi + 0x20u);  // 00319F84 mov ecx, [esi+0x20]
    if (c.ecx != 0) {  // 00319F89 jz 0x00319F91
        c.edx = R32(c.ecx);  // 00319F8B mov edx, [ecx]
        Push(c, 0x1u);  // 00319F8D push 0x01
        CallAt(c, R32(c.edx), 0x00319F91);  // 00319F8F call [edx]
    }
    c.ecx = R32(c.esi + 0x24u);  // 00319F91 mov ecx, [esi+0x24]
    if (c.ecx != 0) {  // 00319F96 jz 0x00319F9E
        c.eax = R32(c.ecx);  // 00319F98 mov eax, [ecx]
        Push(c, 0x1u);  // 00319F9A push 0x01
        CallAt(c, R32(c.eax), 0x00319F9E);  // 00319F9C call [eax]
    }
    c.ecx = R32(c.esi + 0x28u);  // 00319F9E mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 00319FA3 jz 0x00319FAB
        c.edx = R32(c.ecx);  // 00319FA5 mov edx, [ecx]
        Push(c, 0x1u);  // 00319FA7 push 0x01
        CallAt(c, R32(c.edx), 0x00319FAB);  // 00319FA9 call [edx]
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 00319FAB mov ecx, [esi+0x2C]
    if (c.ecx != 0) {  // 00319FB0 jz 0x00319FB8
        c.eax = R32(c.ecx);  // 00319FB2 mov eax, [ecx]
        Push(c, 0x1u);  // 00319FB4 push 0x01
        CallAt(c, R32(c.eax), 0x00319FB8);  // 00319FB6 call [eax]
    }
    c.ecx = R32(c.esi + 0x30u);  // 00319FB8 mov ecx, [esi+0x30]
    if (c.ecx != 0) {  // 00319FBD jz 0x00319FC5
        c.edx = R32(c.ecx);  // 00319FBF mov edx, [ecx]
        Push(c, 0x1u);  // 00319FC1 push 0x01
        CallAt(c, R32(c.edx), 0x00319FC5);  // 00319FC3 call [edx]
    }
    c.ecx = R32(c.esi + 0x34u);  // 00319FC5 mov ecx, [esi+0x34]
    if (c.ecx != 0) {  // 00319FCA jz 0x00319FD2
        c.eax = R32(c.ecx);  // 00319FCC mov eax, [ecx]
        Push(c, 0x1u);  // 00319FCE push 0x01
        CallAt(c, R32(c.eax), 0x00319FD2);  // 00319FD0 call [eax]
    }
    c.ecx = R32(c.esi + 0x38u);  // 00319FD2 mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00319FD7 jz 0x00319FDF
        c.edx = R32(c.ecx);  // 00319FD9 mov edx, [ecx]
        Push(c, 0x1u);  // 00319FDB push 0x01
        CallAt(c, R32(c.edx), 0x00319FDF);  // 00319FDD call [edx]
    }
    c.ecx = R32(c.esi + 0x40u);  // 00319FDF mov ecx, [esi+0x40]
    if (c.ecx != 0) {  // 00319FE4 jz 0x00319FEC
        c.eax = R32(c.ecx);  // 00319FE6 mov eax, [ecx]
        Push(c, 0x1u);  // 00319FE8 push 0x01
        CallAt(c, R32(c.eax), 0x00319FEC);  // 00319FEA call [eax]
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 00319FEC mov ecx, [esi+0x3C]
    if (c.ecx != 0) {  // 00319FF1 jz 0x00319FF9
        c.edx = R32(c.ecx);  // 00319FF3 mov edx, [ecx]
        Push(c, 0x1u);  // 00319FF5 push 0x01
        CallAt(c, R32(c.edx), 0x00319FF9);  // 00319FF7 call [edx]
    }
    c.eax = R32(c.esi + 0x48u);  // 00319FF9 mov eax, [esi+0x48]
    Push(c, c.eax);  // 00319FFC push eax
    CallAt(c, 0x000428D0, 0x0031A002);  // 00319FFD call 0x000428D0
    c.ecx = R32(c.esi + 0x4Cu);  // 0031A002 mov ecx, [esi+0x4C]
    Push(c, c.ecx);  // 0031A005 push ecx
    CallAt(c, 0x000428D0, 0x0031A00B);  // 0031A006 call 0x000428D0
    c.edx = R32(c.esi + 0x50u);  // 0031A00B mov edx, [esi+0x50]
    Push(c, c.edx);  // 0031A00E push edx
    CallAt(c, 0x000428D0, 0x0031A014);  // 0031A00F call 0x000428D0
    c.esp = c.esp + 0xCu;  // 0031A014 add esp, 0x0C
    c.esi = Pop(c);  // 0031A017 pop esi
    return Ret(c);  // 0031A018 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000123B0) { decomp::exact::HudManager_Dtor(ctx); }
DECOMP_FUNC(00012400) { decomp::exact::HudComp_DeletingDtor(ctx); }
DECOMP_FUNC(00012420) { decomp::exact::HudCompGrenadeCook_Dtor(ctx); }
DECOMP_FUNC(00012440) { decomp::exact::HudCompCompass_Dtor(ctx); }
DECOMP_FUNC(00317BD0) { decomp::exact::HudCompMeter_Ctor(ctx); }
DECOMP_FUNC(00318380) { decomp::exact::HudCompCompass_Dtor_00318380(ctx); }
DECOMP_FUNC(00318F30) { decomp::exact::HudCompGrenadeCook_Dtor_00318F30(ctx); }
DECOMP_FUNC(00319CB0) { decomp::exact::HudManager_HideAll(ctx); }
DECOMP_FUNC(00319D50) { decomp::exact::HudManager_LayoutDefault(ctx); }
DECOMP_FUNC(00319F20) { decomp::exact::HudManager_Dtor_00319F20(ctx); }
