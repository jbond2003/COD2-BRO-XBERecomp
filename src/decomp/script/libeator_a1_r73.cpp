// script / LIBEATOR mission section, agent 1 round 73: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_liberator_WaitFramesLoop_567110 (00567110): calls Scr_WaitFrames; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitFramesLoop_567110(X86Context& c) {
    Push(c, c.esi);  // 00567110 push esi
    c.esi = R32(c.esp + 0x8u);  // 00567111 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00567115 push 0x6730AE8
    Push(c, c.esi);  // 0056711A push esi
    CallAt(c, R32(0x922188u), 0x00567121);  // 0056711B call [0x00922188]
    Push(c, 0xB6A4530u);  // 00567121 push 0xB6A4530
    Push(c, c.esi);  // 00567126 push esi
    CallAt(c, R32(0x922188u), 0x0056712D);  // 00567127 call [0x00922188]
    Push(c, 0xE6F61FF2u);  // 0056712D push 0xE6F61FF2
    Push(c, c.esi);  // 00567132 push esi
    CallAt(c, R32(0x922188u), 0x00567139);  // 00567133 call [0x00922188]
    c.esp = c.esp + 0x18u;  // 00567139 add esp, 0x18
    c.esp = c.esp;  // 0056713C lea esp, [esp]
loc_00567140:
    Push(c, 0x0u);  // 00567140 push 0x00
    CallAt(c, 0x0011E540, 0x00567147);  // 00567142 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00567147 add esp, 0x04
    goto loc_00567140;  // 0056714A jmp 0x00567140
}

// BroLvl_liberator_WaitLoop_56753D (0056753D): a piece of FUN_00567510 (+0x2D); the texts enemy; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_56753D(X86Context& c) {
    c.ecx = c.ecx;  // 0056753D lea ecx, [ecx]
loc_00567540:
    Push(c, 0x82DCBCu);  // 00567540 push 0x82DCBC
    c.ecx = c.esp + 0x8u;  // 00567545 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0056754E);  // 00567549 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 0056754E mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00567554 push 0x00
    c.ecx = c.ecx + 0xA94u;  // 00567556 add ecx, 0xA94
    Push(c, c.ecx);  // 0056755C push ecx
    c.edx = c.esp + 0xCu;  // 0056755D lea edx, [esp+0x0C]
    Push(c, c.esi);  // 00567561 push esi
    Push(c, c.edx);  // 00567562 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00567563 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011F5D0, 0x00567570);  // 0056756B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00567570 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00567573 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00567577 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567584);  // 0056757F call 0x0011D640
    Push(c, 0x40E00000u);  // 00567584 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x0056758E);  // 00567589 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056758E add esp, 0x04
    goto loc_00567540;  // 00567591 jmp 0x00567540
}

// BroLvl_liberator_WaitTill_5687D0 (005687D0): a piece of FUN_005685a0 (+0x230); calls Scr_WaitTill; the script interface's 0x922544
void BroLvl_liberator_WaitTill_5687D0(X86Context& c) {
    c.eax = 0xE2A210CFu;  // 005687D0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005687D5 push eax
    Push(c, c.ecx);  // 005687D6 push ecx
    c.ecx = R32(0x921E54u);  // 005687D7 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA40u);  // 005687DD mov edx, [ecx+0xA40]
    c.eax = c.esp;  // 005687E3 mov eax, esp
    W32(c.eax, c.edx);  // 005687E5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005687EC);  // 005687E7 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005687EC mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDE4u);  // 005687F1 mov ecx, [eax+0xDE4]
    Push(c, 0x0u);  // 005687F7 push 0x00
    Push(c, c.ecx);  // 005687F9 push ecx
    CallAt(c, R32(0x922544u), 0x00568800);  // 005687FA call [0x00922544]
    c.esp = c.esp + 0x10u;  // 00568800 add esp, 0x10
    return Ret(c);  // 00568803 ret
}

// BroLvl_liberator_WaitTill_568E60 (00568E60): calls Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221A4
void BroLvl_liberator_WaitTill_568E60(X86Context& c) {
    Push(c, c.esi);  // 00568E60 push esi
    c.esi = R32(c.esp + 0xCu);  // 00568E61 mov esi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 00568E65 push 0x6730AE8
    Push(c, c.esi);  // 00568E6A push esi
    CallAt(c, R32(0x922188u), 0x00568E71);  // 00568E6B call [0x00922188]
    c.eax = R32(0x921E54u);  // 00568E71 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00568E76 add esp, 0x08
    if (c.eax != 0) {  // 00568E7B jz 0x00568E82
        c.ecx = c.eax + 0x4u;  // 00568E7D lea ecx, [eax+0x04]
        goto loc_00568E84;  // 00568E80 jmp 0x00568E84
    }
    c.ecx = 0u;  // 00568E82 xor ecx, ecx
loc_00568E84:
    c.eax = 0xE855749Eu;  // 00568E84 mov eax, 0xE855749E
    Push(c, c.eax);  // 00568E89 push eax
    Push(c, c.ecx);  // 00568E8A push ecx
    c.ecx = R32(c.ecx);  // 00568E8B mov ecx, [ecx]
    c.eax = c.esp;  // 00568E8D mov eax, esp
    W32(c.eax, c.ecx);  // 00568E8F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00568E96);  // 00568E91 call 0x0011E570
    Push(c, 0x40A00000u);  // 00568E96 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00568EA0);  // 00568E9B call 0x0011E4F0
    Push(c, 0x485DE552u);  // 00568EA0 push 0x485DE552
    Push(c, c.esi);  // 00568EA5 push esi
    CallAt(c, R32(0x9221A4u), 0x00568EAC);  // 00568EA6 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 00568EAC add esp, 0x14
    c.esi = Pop(c);  // 00568EAF pop esi
    return Ret(c);  // 00568EB0 ret
}

// BroLvl_liberator_WaitFramesLoop_569740 (00569740): a piece of FUN_00569550 (+0x1F0); the texts oob; calls Scr_WaitFrames, Scr_HashName; the script interface's 0x9221A4, 0x92236C; a loop
void BroLvl_liberator_WaitFramesLoop_569740(X86Context& c) {
    Push(c, c.ecx);  // 00569740 push ecx
    c.eax = R32(0x921E54u);  // 00569741 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8FCu);  // 00569746 mov ecx, [eax+0x8FC]
    if (int32_t(c.ecx) <= int32_t(0x1u)) goto loc_0056976B;  // 0056974F jle 0x0056976B
loc_00569751:
    Push(c, 0x0u);  // 00569751 push 0x00
    CallAt(c, 0x0011E540, 0x00569758);  // 00569753 call 0x0011E540
    c.eax = R32(0x921E54u);  // 00569758 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8FCu);  // 0056975D mov ecx, [eax+0x8FC]
    c.esp = c.esp + 0x4u;  // 00569763 add esp, 0x04
    if (int32_t(c.ecx) > int32_t(0x1u)) goto loc_00569751;  // 00569769 jnle 0x00569751
loc_0056976B:
    Push(c, c.esi);  // 0056976B push esi
    c.esi = c.eax + 0x4u;  // 0056976C lea esi, [eax+0x04]
    c.eax = c.esp + 0x4u;  // 0056976F lea eax, [esp+0x04]
    Push(c, 0x8055BCu);  // 00569773 push 0x8055BC
    Push(c, c.eax);  // 00569778 push eax
    CallAt(c, 0x0011D890, 0x0056977E);  // 00569779 call 0x0011D890
    c.ecx = R32(c.eax);  // 0056977E mov ecx, [eax]
    c.edx = R32(c.esi);  // 00569780 mov edx, [esi]
    Push(c, c.ecx);  // 00569782 push ecx
    Push(c, c.edx);  // 00569783 push edx
    CallAt(c, R32(0x9221A4u), 0x0056978A);  // 00569784 call [0x009221A4]
    Push(c, 0x0u);  // 0056978A push 0x00
    CallAt(c, 0x0011E540, 0x00569791);  // 0056978C call 0x0011E540
    Push(c, 0x0u);  // 00569791 push 0x00
    CallAt(c, R32(0x92236Cu), 0x00569799);  // 00569793 call [0x0092236C]
    c.esp = c.esp + 0x18u;  // 00569799 add esp, 0x18
    c.esi = Pop(c);  // 0056979C pop esi
    c.ecx = Pop(c);  // 0056979D pop ecx
    return Ret(c);  // 0056979E ret
}

// BroLvl_liberator_WaitFramesLoop_56A6C0 (0056A6C0): a piece of FUN_0056a5d0 (+0xF0); calls Scr_WaitFrames; the script interface's 0x922214; a loop
void BroLvl_liberator_WaitFramesLoop_56A6C0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0056A6C0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA30u);  // 0056A6C5 mov ecx, [eax+0xA30]
    Push(c, c.ecx);  // 0056A6CB push ecx
    CallAt(c, R32(0x922214u), 0x0056A6D2);  // 0056A6CC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A6D2 add esp, 0x04
    if (c.eax == 0) goto loc_0056A70F;  // 0056A6D7 jz 0x0056A70F
    c.esp = c.esp;  // 0056A6D9 lea esp, [esp]
loc_0056A6E0:
    Push(c, 0x0u);  // 0056A6E0 push 0x00
    CallAt(c, 0x0011E540, 0x0056A6E7);  // 0056A6E2 call 0x0011E540
    c.edx = R32(0x921E54u);  // 0056A6E7 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA30u);  // 0056A6ED mov eax, [edx+0xA30]
    Push(c, c.eax);  // 0056A6F3 push eax
    CallAt(c, R32(0x922214u), 0x0056A6FA);  // 0056A6F4 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0056A6FA add esp, 0x08
    if (c.eax != 0) goto loc_0056A6E0;  // 0056A6FF jnz 0x0056A6E0
    c.ecx = R32(0x921E54u);  // 0056A701 mov ecx, [0x00921E54]
    W8(c.ecx + 0xC54u, uint8_t(0x1u));  // 0056A707 mov byte ptr [ecx+0xC54], 0x01
    return Ret(c);  // 0056A70E ret
loc_0056A70F:
    c.edx = R32(0x921E54u);  // 0056A70F mov edx, [0x00921E54]
    W8(c.edx + 0xC54u, uint8_t(0x1u));  // 0056A715 mov byte ptr [edx+0xC54], 0x01
    return Ret(c);  // 0056A71C ret
}

// BroLvl_liberator_WaitTill_573AA0 (00573AA0): a piece of FUN_005739c0 (+0xE0); the texts looked at radioop; calls Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_KASSPASS; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTill_573AA0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00573AA0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00573AA7 jz 0x00573AAE
        c.ecx = c.eax + 0x4u;  // 00573AA9 lea ecx, [eax+0x04]
        goto loc_00573AB0;  // 00573AAC jmp 0x00573AB0
    }
    c.ecx = 0u;  // 00573AAE xor ecx, ecx
loc_00573AB0:
    c.eax = 0xABC3C85Au;  // 00573AB0 mov eax, 0xABC3C85A
    Push(c, c.eax);  // 00573AB5 push eax
    Push(c, c.ecx);  // 00573AB6 push ecx
    c.ecx = R32(c.ecx);  // 00573AB7 mov ecx, [ecx]
    c.eax = c.esp;  // 00573AB9 mov eax, esp
    W32(c.eax, c.ecx);  // 00573ABB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00573AC2);  // 00573ABD call 0x0011E570
    c.eax = R32(0x921E54u);  // 00573AC2 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00573AC7 add esp, 0x08
    if (c.eax != 0) {  // 00573ACC jz 0x00573AD3
        c.eax = c.eax + 0x4u;  // 00573ACE add eax, 0x04
        goto loc_00573AD5;  // 00573AD1 jmp 0x00573AD5
    }
    c.eax = 0u;  // 00573AD3 xor eax, eax
loc_00573AD5:
    c.edx = R32(c.eax);  // 00573AD5 mov edx, [eax]
    c.ecx = 0xC76A1C6Cu;  // 00573AD7 mov ecx, 0xC76A1C6C
    Push(c, c.ecx);  // 00573ADC push ecx
    Push(c, c.ecx);  // 00573ADD push ecx
    c.ecx = c.esp;  // 00573ADE mov ecx, esp
    W32(c.ecx, c.edx);  // 00573AE0 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00573AE7);  // 00573AE2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00573AE7 add esp, 0x08
    W32(c.esp + 0x4u, 0x805A60u);  // 00573AEA mov dword ptr [esp+0x04], 0x805A60
    return Jump(c, 0x0052CD50);  // 00573AF2 jmp 0x0052CD50
}

// BroLvl_liberator_RunOnLoop_577520 (00577520): a piece of FUN_00577120 (+0x400); calls Scr_WaitTillOutputEnt_KASSPASS; the script interface's 0x922B90, 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_RunOnLoop_577520(X86Context& c) {
    Push(c, c.ecx);  // 00577520 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00577521 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.esi);  // 00577529 push esi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0057752A movss [esp+0x04], xmm0
    c.esi = 0xCE270885u;  // 00577530 mov esi, 0xCE270885
loc_00577535:
    c.eax = c.esp + 0x4u;  // 00577535 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00577539 push eax
    Push(c, c.esi);  // 0057753A push esi
    Push(c, c.ecx);  // 0057753B push ecx
    c.ecx = R32(0x921E68u);  // 0057753C mov ecx, [0x00921E68]
    c.eax = c.esp;  // 00577542 mov eax, esp
    W32(c.eax, c.ecx);  // 00577544 mov [eax], ecx
    CallAt(c, 0x0052D8C0, 0x0057754B);  // 00577546 call 0x0052D8C0
    c.edx = R32(0x921E68u);  // 0057754B mov edx, [0x00921E68]
    Push(c, c.edx);  // 00577551 push edx
    CallAt(c, R32(0x922B90u), 0x00577558);  // 00577552 call [0x00922B90]
    c.esp = c.esp + 0x10u;  // 00577558 add esp, 0x10
    if (int32_t(c.eax) >= int32_t(0x1F4u)) goto loc_00577535;  // 00577560 jnl 0x00577535
    c.eax = R32(0x921E68u);  // 00577562 mov eax, [0x00921E68]
    Push(c, 0x1F4u);  // 00577567 push 0x1F4
    Push(c, c.eax);  // 0057756C push eax
    CallAt(c, R32(0x922B94u), 0x00577573);  // 0057756D call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00577573 add esp, 0x08
    goto loc_00577535;  // 00577576 jmp 0x00577535
}

// BroLvl_liberator_WaitTill_57B170 (0057B170): calls Scr_WaitTill, BroLvl_liberator_SetEntityKeyFields
void BroLvl_liberator_WaitTill_57B170(X86Context& c) {
    Push(c, c.esi);  // 0057B170 push esi
    c.esi = R32(c.esp + 0x8u);  // 0057B171 mov esi, [esp+0x08]
    c.eax = 0x485DE552u;  // 0057B175 mov eax, 0x485DE552
    Push(c, c.eax);  // 0057B17A push eax
    Push(c, c.ecx);  // 0057B17B push ecx
    c.eax = c.esp;  // 0057B17C mov eax, esp
    W32(c.eax, c.esi);  // 0057B17E mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057B185);  // 0057B180 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0057B185 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0057B18A add esp, 0x08
    if (c.eax != 0) {  // 0057B18F jz 0x0057B196
        c.ecx = c.eax + 0x4u;  // 0057B191 lea ecx, [eax+0x04]
        goto loc_0057B198;  // 0057B194 jmp 0x0057B198
    }
    c.ecx = 0u;  // 0057B196 xor ecx, ecx
loc_0057B198:
    Push(c, c.ecx);  // 0057B198 push ecx
    c.eax = c.esp;  // 0057B199 mov eax, esp
    W32(c.eax, c.esi);  // 0057B19B mov [eax], esi
    Push(c, c.ecx);  // 0057B19D push ecx
    c.ecx = R32(c.ecx);  // 0057B19E mov ecx, [ecx]
    c.eax = c.esp;  // 0057B1A0 mov eax, esp
    W32(c.eax, c.ecx);  // 0057B1A2 mov [eax], ecx
    CallAt(c, 0x0056FFA0, 0x0057B1A9);  // 0057B1A4 call 0x0056FFA0
    c.esp = c.esp + 0x8u;  // 0057B1A9 add esp, 0x08
    c.esi = Pop(c);  // 0057B1AC pop esi
    return Ret(c);  // 0057B1AD ret
}

// BroLvl_liberator_RunOn_598DD0 (00598DD0): a piece of FUN_00597c30 (+0x11A0); calls DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_liberator_RunOn_598DD0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00598DD0 push ebx
    Push(c, c.esi);  // 00598DD1 push esi
    c.esi = R32(0x921E54u);  // 00598DD2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00598DD8 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00598DDE add esi, 0xC94
    ua = c.eax;
    Push(c, c.edi);  // 00598DE6 push edi
    c.edi = 0x13u;  // 00598DE7 mov edi, 0x13
    c.ebx = 0x3u;  // 00598DEC mov ebx, 0x03
    if (int32_t(ua) == 0) {  // 00598DF1 jnbe 0x00598DFE
        Push(c, 0x4u);  // 00598DF3 push 0x04
        Push(c, 0x1u);  // 00598DF5 push 0x01
        c.ecx = c.esi;  // 00598DF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00598DFE);  // 00598DF9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00598DFE mov esi, [esi]
    c.eax = R32(c.esi);  // 00598E00 mov eax, [esi]
    Push(c, c.ecx);  // 00598E02 push ecx
    c.ecx = c.esp;  // 00598E03 mov ecx, esp
    Push(c, c.edi);  // 00598E05 push edi
    Push(c, c.ebx);  // 00598E06 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 00598E07 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00598E0A push ecx
    c.ecx = c.esp;  // 00598E0B mov ecx, esp
    W32(c.ecx, c.eax);  // 00598E0D mov [ecx], eax
    CallAt(c, 0x00593690, 0x00598E14);  // 00598E0F call 0x00593690
    c.esp = c.esp + 0x10u;  // 00598E14 add esp, 0x10
    c.edi = Pop(c);  // 00598E17 pop edi
    c.esi = Pop(c);  // 00598E18 pop esi
    c.ebx = Pop(c);  // 00598E19 pop ebx
    return Ret(c);  // 00598E1A ret
}

// BroLvl_liberator_Wait_599C60 (00599C60): calls BroLvl_liberator_PlayDialogArray, Scr_Wait; the script interface's 0x92222C, 0x922364
void BroLvl_liberator_Wait_599C60(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 00599C60 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB04u)));  // 00599C65 mov cl, byte ptr [eax+0xB04]
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00599C6D push esi
    if (ua != 0) goto loc_00599CD1;  // 00599C6E jnz 0x00599CD1
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xF0u)));  // 00599C70 mov cl, byte ptr [eax+0xF0]
    if ((c.ecx & 0xFF) != 0) goto loc_00599CD1;  // 00599C78 jnz 0x00599CD1
    Push(c, 0x4u);  // 00599C7A push 0x04
    W8(c.eax + 0xB04u, uint8_t(0x1u));  // 00599C7C mov byte ptr [eax+0xB04], 0x01
    CallAt(c, R32(0x92222Cu), 0x00599C89);  // 00599C83 call [0x0092222C]
    c.esi = c.eax;  // 00599C89 mov esi, eax
    Push(c, 0xC9E9B00Au);  // 00599C8B push 0xC9E9B00A
    c.esi = c.esi + 0x31u;  // 00599C90 add esi, 0x31
    CallAt(c, R32(0x922364u), 0x00599C99);  // 00599C93 call [0x00922364]
    c.ecx = R32(0x921E68u);  // 00599C99 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 00599C9F add esp, 0x04
    c.edx = c.esp;  // 00599CA2 mov edx, esp
    c.eax = 0x4u;  // 00599CA4 mov eax, 0x04
    Push(c, c.esi);  // 00599CA9 push esi
    Push(c, c.eax);  // 00599CAA push eax
    Push(c, c.ecx);  // 00599CAB push ecx
    c.eax = c.esp;  // 00599CAC mov eax, esp
    W8(c.edx, uint8_t(0x1u));  // 00599CAE mov byte ptr [edx], 0x01
    W32(c.eax, c.ecx);  // 00599CB1 mov [eax], ecx
    CallAt(c, 0x00593690, 0x00599CB8);  // 00599CB3 call 0x00593690
    Push(c, 0x40000000u);  // 00599CB8 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00599CC2);  // 00599CBD call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00599CC2 mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 00599CC7 add esp, 0x14
    W8(c.eax + 0xB04u, uint8_t(0x0u));  // 00599CCA mov byte ptr [eax+0xB04], 0x00
loc_00599CD1:
    c.esi = Pop(c);  // 00599CD1 pop esi
    return Ret(c);  // 00599CD2 ret
}

// BroLvl_liberator_Wait_5A0000 (005A0000): a piece of FUN_0059fd60 (+0x2A0); calls Scr_Wait, Scr_AddThreadImport; the script interface's 0x922188
void BroLvl_liberator_Wait_5A0000(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005A0000 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005A0007 jz 0x005A000E
        c.eax = c.eax + 0x4u;  // 005A0009 add eax, 0x04
        goto loc_005A0010;  // 005A000C jmp 0x005A0010
    }
    c.eax = 0u;  // 005A000E xor eax, eax
loc_005A0010:
    c.eax = R32(c.eax);  // 005A0010 mov eax, [eax]
    Push(c, 0x8FC630C1u);  // 005A0012 push 0x8FC630C1
    Push(c, c.eax);  // 005A0017 push eax
    CallAt(c, R32(0x922188u), 0x005A001E);  // 005A0018 call [0x00922188]
    Push(c, 0x42C80000u);  // 005A001E push 0x42C80000
    CallAt(c, 0x0011E4F0, 0x005A0028);  // 005A0023 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005A0028 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005A002D add esp, 0x0C
    if (c.eax != 0) {  // 005A0032 jz 0x005A0039
        c.eax = c.eax + 0x4u;  // 005A0034 add eax, 0x04
        goto loc_005A003B;  // 005A0037 jmp 0x005A003B
    }
    c.eax = 0u;  // 005A0039 xor eax, eax
loc_005A003B:
    c.eax = R32(c.eax);  // 005A003B mov eax, [eax]
    Push(c, c.ecx);  // 005A003D push ecx
    c.ecx = c.esp;  // 005A003E mov ecx, esp
    Push(c, 0x59C8A0u);  // 005A0040 push 0x59C8A0
    Push(c, 0x0u);  // 005A0045 push 0x00
    Push(c, 0x0u);  // 005A0047 push 0x00
    Push(c, 0x0u);  // 005A0049 push 0x00
    Push(c, 0x0u);  // 005A004B push 0x00
    W32(c.ecx, c.eax);  // 005A004D mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005A0054);  // 005A004F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A0054 add esp, 0x18
    return Ret(c);  // 005A0057 ret
}

// BroLvl_kasserine_pass_SpringfieldPickup_Wait_5A0060_LIBEATOR (005A0060): a piece of BroLvl_kasserine_pass_SpringfieldPickup (+0x5F0); calls Scr_Wait, Scr_AddThreadImport (the same code as BroLvl_kasserine_pass_SpringfieldPickup_Wait_5297E0, 0x005297E0, of KASSPASS)
void BroLvl_kasserine_pass_SpringfieldPickup_Wait_5A0060_LIBEATOR(X86Context& c) {
    Push(c, 0x41200000u);  // 005A0060 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005A006A);  // 005A0065 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005A006A mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A006F add esp, 0x04
    if (c.eax != 0) {  // 005A0074 jz 0x005A007B
        c.eax = c.eax + 0x4u;  // 005A0076 add eax, 0x04
        goto loc_005A007D;  // 005A0079 jmp 0x005A007D
    }
    c.eax = 0u;  // 005A007B xor eax, eax
loc_005A007D:
    c.eax = R32(c.eax);  // 005A007D mov eax, [eax]
    Push(c, c.ecx);  // 005A007F push ecx
    c.ecx = c.esp;  // 005A0080 mov ecx, esp
    Push(c, 0x59C8A0u);  // 005A0082 push 0x59C8A0
    Push(c, 0x0u);  // 005A0087 push 0x00
    Push(c, 0x0u);  // 005A0089 push 0x00
    Push(c, 0x0u);  // 005A008B push 0x00
    Push(c, 0x0u);  // 005A008D push 0x00
    W32(c.ecx, c.eax);  // 005A008F mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005A0096);  // 005A0091 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A0096 add esp, 0x18
    return Ret(c);  // 005A0099 ret
}

// BroLvl_liberator_WaitTill_57C9A0_LIBEATOR (0057C9A0): calls Scr_WaitTill, BroLvl_liberator_SetEntityKeyFields (the same code as BroLvl_liberator_WaitTill_57B170, 0x0057B170, of LIBEATOR)
void BroLvl_liberator_WaitTill_57C9A0_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 0057C9A0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0057C9A1 mov esi, [esp+0x08]
    c.eax = 0x485DE552u;  // 0057C9A5 mov eax, 0x485DE552
    Push(c, c.eax);  // 0057C9AA push eax
    Push(c, c.ecx);  // 0057C9AB push ecx
    c.eax = c.esp;  // 0057C9AC mov eax, esp
    W32(c.eax, c.esi);  // 0057C9AE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057C9B5);  // 0057C9B0 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0057C9B5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0057C9BA add esp, 0x08
    if (c.eax != 0) {  // 0057C9BF jz 0x0057C9C6
        c.ecx = c.eax + 0x4u;  // 0057C9C1 lea ecx, [eax+0x04]
        goto loc_0057C9C8;  // 0057C9C4 jmp 0x0057C9C8
    }
    c.ecx = 0u;  // 0057C9C6 xor ecx, ecx
loc_0057C9C8:
    Push(c, c.ecx);  // 0057C9C8 push ecx
    c.eax = c.esp;  // 0057C9C9 mov eax, esp
    W32(c.eax, c.esi);  // 0057C9CB mov [eax], esi
    Push(c, c.ecx);  // 0057C9CD push ecx
    c.ecx = R32(c.ecx);  // 0057C9CE mov ecx, [ecx]
    c.eax = c.esp;  // 0057C9D0 mov eax, esp
    W32(c.eax, c.ecx);  // 0057C9D2 mov [eax], ecx
    CallAt(c, 0x005711A0, 0x0057C9D9);  // 0057C9D4 call 0x005711A0
    c.esp = c.esp + 0x8u;  // 0057C9D9 add esp, 0x08
    c.esi = Pop(c);  // 0057C9DC pop esi
    return Ret(c);  // 0057C9DD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567110) { decomp::BroLvl_liberator_WaitFramesLoop_567110(ctx); }
DECOMP_FUNC(0056753D) { decomp::BroLvl_liberator_WaitLoop_56753D(ctx); }
DECOMP_FUNC(005687D0) { decomp::BroLvl_liberator_WaitTill_5687D0(ctx); }
DECOMP_FUNC(00568E60) { decomp::BroLvl_liberator_WaitTill_568E60(ctx); }
DECOMP_FUNC(00569740) { decomp::BroLvl_liberator_WaitFramesLoop_569740(ctx); }
DECOMP_FUNC(0056A6C0) { decomp::BroLvl_liberator_WaitFramesLoop_56A6C0(ctx); }
DECOMP_FUNC(00573AA0) { decomp::BroLvl_liberator_WaitTill_573AA0(ctx); }
DECOMP_FUNC(00577520) { decomp::BroLvl_liberator_RunOnLoop_577520(ctx); }
DECOMP_FUNC(0057B170) { decomp::BroLvl_liberator_WaitTill_57B170(ctx); }
DECOMP_FUNC(00598DD0) { decomp::BroLvl_liberator_RunOn_598DD0(ctx); }
DECOMP_FUNC(00599C60) { decomp::BroLvl_liberator_Wait_599C60(ctx); }
DECOMP_FUNC(005A0000) { decomp::BroLvl_liberator_Wait_5A0000(ctx); }
DECOMP_FUNC(005A0060) { decomp::BroLvl_kasserine_pass_SpringfieldPickup_Wait_5A0060_LIBEATOR(ctx); }
DECOMP_FUNC(0057C9A0) { decomp::BroLvl_liberator_WaitTill_57C9A0_LIBEATOR(ctx); }
