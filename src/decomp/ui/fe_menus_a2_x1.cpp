// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// MissionSuccessFailMenu_Dtor (00013330)
// panel +0x34, child +0x38, child +0x3C
void MissionSuccessFailMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00013330 push esi
    c.esi = c.eax;  // 00013331 mov esi, eax
    Push(c, c.edi);  // 00013333 push edi
    c.edi = R32(c.esi + 0x34u);  // 00013334 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828D18u);  // 00013339 mov dword ptr [esi], 0x828D18
    if (ua != 0) {  // 0001333F jz 0x0001337D
        c.eax = c.edi;  // 00013341 mov eax, edi
        CallAt(c, 0x00316620, 0x00013348);  // 00013343 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00013348 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001334D jz 0x0001335F
            Push(c, c.eax);  // 0001334F push eax
            CallAt(c, 0x000939B0, 0x00013355);  // 00013350 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00013355 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00013358 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001335F mov eax, [edi]
        if (c.eax != 0) {  // 00013363 jz 0x00013374
            Push(c, c.eax);  // 00013365 push eax
            CallAt(c, 0x000939B0, 0x0001336B);  // 00013366 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001336B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001336E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00013374 push edi
        CallAt(c, 0x000428D0, 0x0001337A);  // 00013375 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001337A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001337D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00013382 jz 0x0001338A
        c.eax = R32(c.ecx);  // 00013384 mov eax, [ecx]
        Push(c, 0x1u);  // 00013386 push 0x01
        CallAt(c, R32(c.eax), 0x0001338A);  // 00013388 call [eax]
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 0001338A mov ecx, [esi+0x3C]
    if (c.ecx != 0) {  // 0001338F jz 0x00013397
        c.edx = R32(c.ecx);  // 00013391 mov edx, [ecx]
        Push(c, 0x1u);  // 00013393 push 0x01
        CallAt(c, R32(c.edx), 0x00013397);  // 00013395 call [edx]
    }
    W32(c.esi, 0x82A628u);  // 00013397 mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000133A2);  // 0001339D call 0x0032EA00
    c.edi = Pop(c);  // 000133A2 pop edi
    c.esi = Pop(c);  // 000133A3 pop esi
    return Ret(c);  // 000133A4 ret
}

// MissionSuccessFailMenu_Dtor_000133B0 (000133B0)
// panel +0x34, child +0x38, child +0x3C
void MissionSuccessFailMenu_Dtor_000133B0(X86Context& c) {
    Push(c, c.esi);  // 000133B0 push esi
    c.esi = c.ecx;  // 000133B1 mov esi, ecx
    c.eax = c.esi;  // 000133B3 mov eax, esi
    CallAt(c, 0x00013330, 0x000133BA);  // 000133B5 call 0x00013330
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000133BF jz 0x000133CA
        Push(c, c.esi);  // 000133C1 push esi
        CallAt(c, 0x000428D0, 0x000133C7);  // 000133C2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000133C7 add esp, 0x04
    }
    c.eax = c.esi;  // 000133CA mov eax, esi
    c.esi = Pop(c);  // 000133CC pop esi
    return Ret(c, 0x4);  // 000133CD ret 0x04
}

// LiveMenu_Draw (002226E0)
// the Live menus: the panel, the object +0x38, the background movie's frame, the items
void LiveMenu_Draw(X86Context& c) {
    Push(c, c.esi);  // 002226E0 push esi
    Push(c, c.edi);  // 002226E1 push edi
    c.edi = c.ecx;  // 002226E2 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 002226E4 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 002226E9 jz 0x002226F0
        CallAt(c, 0x00310010, 0x002226F0);  // 002226EB call 0x00310010
    }
    c.eax = R32(c.edi + 0x38u);  // 002226F0 mov eax, [edi+0x38]
    if (c.eax != 0) {  // 002226F5 jz 0x002226FE
        c.ecx = c.eax;  // 002226F7 mov ecx, eax
        c.eax = R32(c.ecx);  // 002226F9 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x002226FE);  // 002226FB call [eax+0x3C]
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 002226FE mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) goto loc_00222738;  // 00222705 jnz 0x00222738
    c.ecx = R32(0x95F454u);  // 00222707 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_00222738;  // 0022270F jz 0x00222738
    c.edx = R32(c.ecx);  // 00222711 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x00222716);  // 00222713 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0022271B);  // 00222716 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0022271B mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x00222726);  // 00222721 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 00222726 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0022272C push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0022272D mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x00222735);  // 00222730 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 00222735 add esp, 0x04
loc_00222738:
    c.ecx = c.edi;  // 00222738 mov ecx, edi
    c.edi = Pop(c);  // 0022273A pop edi
    c.esi = Pop(c);  // 0022273B pop esi
    return Jump(c, 0x00314C30);  // 0022273C jmp 0x00314C30
}

// InGameLiveOptionsMenu_Dtor (00223E10)
// panel +0x34, child +0x38
void InGameLiveOptionsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00223E10 push esi
    c.esi = c.eax;  // 00223E11 mov esi, eax
    Push(c, c.edi);  // 00223E13 push edi
    c.edi = R32(c.esi + 0x34u);  // 00223E14 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x83C8E0u);  // 00223E19 mov dword ptr [esi], 0x83C8E0
    if (ua != 0) {  // 00223E1F jz 0x00223E5D
        c.eax = c.edi;  // 00223E21 mov eax, edi
        CallAt(c, 0x00316620, 0x00223E28);  // 00223E23 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00223E28 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00223E2D jz 0x00223E3F
            Push(c, c.eax);  // 00223E2F push eax
            CallAt(c, 0x000939B0, 0x00223E35);  // 00223E30 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00223E35 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00223E38 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00223E3F mov eax, [edi]
        if (c.eax != 0) {  // 00223E43 jz 0x00223E54
            Push(c, c.eax);  // 00223E45 push eax
            CallAt(c, 0x000939B0, 0x00223E4B);  // 00223E46 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00223E4B add esp, 0x04
            W32(c.edi, 0x0u);  // 00223E4E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00223E54 push edi
        CallAt(c, 0x000428D0, 0x00223E5A);  // 00223E55 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00223E5A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00223E5D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00223E62 jz 0x00223E6A
        c.eax = R32(c.ecx);  // 00223E64 mov eax, [ecx]
        Push(c, 0x1u);  // 00223E66 push 0x01
        CallAt(c, R32(c.eax), 0x00223E6A);  // 00223E68 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 00223E6A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00223E75);  // 00223E70 call 0x0032EA00
    c.edi = Pop(c);  // 00223E75 pop edi
    c.esi = Pop(c);  // 00223E76 pop esi
    return Ret(c);  // 00223E77 ret
}

// InGameLiveOptionsMenu_ShowConfirmDialog (00224060)
void InGameLiveOptionsMenu_ShowConfirmDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00224060 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00224065 push esi
    Push(c, c.edi);  // 00224066 push edi
    Push(c, 0x1u);  // 00224067 push 0x01
    Push(c, 0x82DFEBu);  // 00224069 push 0x82DFEB
    Push(c, 0x0u);  // 0022406E push 0x00
    Push(c, 0x0u);  // 00224070 push 0x00
    Push(c, c.eax);  // 00224072 push eax
    c.eax = 0x83C9A4u;  // 00224073 mov eax, 0x83C9A4
    CallAt(c, 0x003319E0, 0x0022407D);  // 00224078 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0022407D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00224082 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00224085 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00224089 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0022408C setnz cl
    Push(c, 0x82C9D8u);  // 0022408F push 0x82C9D8
    c.esi = R32(c.edx + c.ecx * 4);  // 00224094 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00224097 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0022409A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0022409D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 002240A0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x002240A5);  // 002240A2 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002240A5 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x2BD10u);  // 002240A8 mov dword ptr [esi+eax*4+0x38], 0x2BD10
    c.ecx = R32(c.esi + 0x34u);  // 002240B0 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 002240B3 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002240B6 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 002240B9 mov eax, [ecx]
    Push(c, 0x0u);  // 002240BB push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x002240C0);  // 002240BD call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 002240C0 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 002240C3 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 002240C8 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 002240CB xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 002240CF mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 002240D2 setnz cl
    Push(c, 0x82C9C4u);  // 002240D5 push 0x82C9C4
    c.esi = R32(c.edx + c.ecx * 4);  // 002240DA mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 002240DD mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 002240E0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 002240E3 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 002240E6 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x002240EB);  // 002240E8 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002240EB mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x24220u);  // 002240EE mov dword ptr [esi+eax*4+0x38], 0x24220
    c.ecx = R32(c.esi + 0x34u);  // 002240F6 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 002240F9 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002240FC mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 002240FF mov eax, [ecx]
    Push(c, 0x0u);  // 00224101 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00224106);  // 00224103 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00224106 inc [esi+0x34]
    c.ecx = R32(0x95F900u);  // 00224109 mov ecx, [0x0095F900]
    c.eax = R32(c.ecx + 0x1Cu);  // 0022410F mov eax, [ecx+0x1C]
    if (c.eax != 0) {  // 00224114 jz 0x00224120
        W8(c.eax + 0x45u, uint8_t(0x1u));  // 00224116 mov byte ptr [eax+0x45], 0x01
        c.ecx = R32(0x95F900u);  // 0022411A mov ecx, [0x0095F900]
    }
    c.esi = R32(c.ecx + 0xCu);  // 00224120 mov esi, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 00224123 mov eax, [ecx+0x04]
    c.edx = 0u;  // 00224126 xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 0022412A setnz dl
    c.ecx = 0u;  // 0022412D xor ecx, ecx
    c.eax = R32(c.eax + c.edx * 4);  // 0022412F mov eax, [eax+edx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00224132 mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00224138 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 0022413C mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00224141 mov edx, [eax+0x0C]
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00224146 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00224149 setnz cl
    SetLow8(c.eax, 0x1u);  // 0022414C mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0022414E mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00224156);  // 00224151 call 0x0031F4B0
    c.edi = Pop(c);  // 00224156 pop edi
    c.esi = Pop(c);  // 00224157 pop esi
    return Ret(c);  // 00224158 ret
}

// InGameLiveOptionsMenu_ShowDashboardDialog (00224160)
void InGameLiveOptionsMenu_ShowDashboardDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00224160 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00224165 push esi
    Push(c, c.edi);  // 00224166 push edi
    Push(c, 0x1u);  // 00224167 push 0x01
    Push(c, 0x82DFEBu);  // 00224169 push 0x82DFEB
    Push(c, 0x0u);  // 0022416E push 0x00
    Push(c, 0x0u);  // 00224170 push 0x00
    Push(c, c.eax);  // 00224172 push eax
    c.eax = 0x83C9BCu;  // 00224173 mov eax, 0x83C9BC
    CallAt(c, 0x003319E0, 0x0022417D);  // 00224178 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0022417D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00224182 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00224185 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00224189 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0022418C setnz cl
    Push(c, 0x82C9D8u);  // 0022418F push 0x82C9D8
    c.esi = R32(c.edx + c.ecx * 4);  // 00224194 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00224197 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0022419A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0022419D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 002241A0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x002241A5);  // 002241A2 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002241A5 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x2226C0u);  // 002241A8 mov dword ptr [esi+eax*4+0x38], 0x2226C0
    c.ecx = R32(c.esi + 0x34u);  // 002241B0 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 002241B3 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002241B6 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 002241B9 mov eax, [ecx]
    Push(c, 0x0u);  // 002241BB push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x002241C0);  // 002241BD call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 002241C0 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 002241C3 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 002241C8 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 002241CB xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 002241CF mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 002241D2 setnz cl
    Push(c, 0x82C9C4u);  // 002241D5 push 0x82C9C4
    c.esi = R32(c.edx + c.ecx * 4);  // 002241DA mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 002241DD mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 002241E0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 002241E3 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 002241E6 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x002241EB);  // 002241E8 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002241EB mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x223A20u);  // 002241EE mov dword ptr [esi+eax*4+0x38], 0x223A20
    c.ecx = R32(c.esi + 0x34u);  // 002241F6 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 002241F9 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002241FC mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 002241FF mov eax, [ecx]
    Push(c, 0x0u);  // 00224201 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00224206);  // 00224203 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00224206 inc [esi+0x34]
    c.ecx = R32(0x95F900u);  // 00224209 mov ecx, [0x0095F900]
    c.eax = R32(c.ecx + 0x1Cu);  // 0022420F mov eax, [ecx+0x1C]
    if (c.eax != 0) {  // 00224214 jz 0x00224220
        W8(c.eax + 0x45u, uint8_t(0x1u));  // 00224216 mov byte ptr [eax+0x45], 0x01
        c.ecx = R32(0x95F900u);  // 0022421A mov ecx, [0x0095F900]
    }
    c.esi = R32(c.ecx + 0xCu);  // 00224220 mov esi, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 00224223 mov eax, [ecx+0x04]
    c.edx = 0u;  // 00224226 xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 0022422A setnz dl
    c.ecx = 0u;  // 0022422D xor ecx, ecx
    c.eax = R32(c.eax + c.edx * 4);  // 0022422F mov eax, [eax+edx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00224232 mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00224238 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 0022423C mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00224241 mov edx, [eax+0x0C]
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00224246 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00224249 setnz cl
    SetLow8(c.eax, 0x1u);  // 0022424C mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0022424E mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00224256);  // 00224251 call 0x0031F4B0
    c.eax = R32(0x95F6FCu);  // 00224256 mov eax, [0x0095F6FC]
    c.edi = Pop(c);  // 0022425B pop edi
    W8(c.eax + 0x44CBu, uint8_t(0x0u));  // 0022425C mov byte ptr [eax+0x44CB], 0x00
    c.esi = Pop(c);  // 00224263 pop esi
    return Ret(c);  // 00224264 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013330) { decomp::exact::MissionSuccessFailMenu_Dtor(ctx); }
DECOMP_FUNC(000133B0) { decomp::exact::MissionSuccessFailMenu_Dtor_000133B0(ctx); }
DECOMP_FUNC(002226E0) { decomp::exact::LiveMenu_Draw(ctx); }
DECOMP_FUNC(00223E10) { decomp::exact::InGameLiveOptionsMenu_Dtor(ctx); }
DECOMP_FUNC(00224060) { decomp::exact::InGameLiveOptionsMenu_ShowConfirmDialog(ctx); }
DECOMP_FUNC(00224160) { decomp::exact::InGameLiveOptionsMenu_ShowDashboardDialog(ctx); }
