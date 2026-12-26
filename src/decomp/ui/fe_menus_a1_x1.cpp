// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// PauseMenu_Dtor (00012B80)
// panel +0x34
void PauseMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012B80 push esi
    c.esi = c.eax;  // 00012B81 mov esi, eax
    Push(c, c.edi);  // 00012B83 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012B84 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x8289F8u);  // 00012B89 mov dword ptr [esi], 0x8289F8
    if (ua != 0) {  // 00012B8F jz 0x00012BCD
        c.eax = c.edi;  // 00012B91 mov eax, edi
        CallAt(c, 0x00316620, 0x00012B98);  // 00012B93 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012B98 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012B9D jz 0x00012BAF
            Push(c, c.eax);  // 00012B9F push eax
            CallAt(c, 0x000939B0, 0x00012BA5);  // 00012BA0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012BA5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012BA8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012BAF mov eax, [edi]
        if (c.eax != 0) {  // 00012BB3 jz 0x00012BC4
            Push(c, c.eax);  // 00012BB5 push eax
            CallAt(c, 0x000939B0, 0x00012BBB);  // 00012BB6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012BBB add esp, 0x04
            W32(c.edi, 0x0u);  // 00012BBE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012BC4 push edi
        CallAt(c, 0x000428D0, 0x00012BCA);  // 00012BC5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012BCA add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 00012BCD mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012BD8);  // 00012BD3 call 0x0032EA00
    c.edi = Pop(c);  // 00012BD8 pop edi
    c.esi = Pop(c);  // 00012BD9 pop esi
    return Ret(c);  // 00012BDA ret
}

// PauseMenu_Dtor_00012BE0 (00012BE0)
// panel +0x34
void PauseMenu_Dtor_00012BE0(X86Context& c) {
    Push(c, c.esi);  // 00012BE0 push esi
    c.esi = c.ecx;  // 00012BE1 mov esi, ecx
    c.eax = c.esi;  // 00012BE3 mov eax, esi
    CallAt(c, 0x00012B80, 0x00012BEA);  // 00012BE5 call 0x00012B80
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012BEF jz 0x00012BFA
        Push(c, c.esi);  // 00012BF1 push esi
        CallAt(c, 0x000428D0, 0x00012BF7);  // 00012BF2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012BF7 add esp, 0x04
    }
    c.eax = c.esi;  // 00012BFA mov eax, esi
    c.esi = Pop(c);  // 00012BFC pop esi
    return Ret(c, 0x4);  // 00012BFD ret 0x04
}

// LoadingMenu_Dtor (00012CA0)
// panel +0x34
void LoadingMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012CA0 push esi
    c.esi = c.eax;  // 00012CA1 mov esi, eax
    Push(c, c.edi);  // 00012CA3 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012CA4 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829180u);  // 00012CA9 mov dword ptr [esi], 0x829180
    if (ua != 0) {  // 00012CAF jz 0x00012CED
        c.eax = c.edi;  // 00012CB1 mov eax, edi
        CallAt(c, 0x00316620, 0x00012CB8);  // 00012CB3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012CB8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012CBD jz 0x00012CCF
            Push(c, c.eax);  // 00012CBF push eax
            CallAt(c, 0x000939B0, 0x00012CC5);  // 00012CC0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012CC5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012CC8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012CCF mov eax, [edi]
        if (c.eax != 0) {  // 00012CD3 jz 0x00012CE4
            Push(c, c.eax);  // 00012CD5 push eax
            CallAt(c, 0x000939B0, 0x00012CDB);  // 00012CD6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012CDB add esp, 0x04
            W32(c.edi, 0x0u);  // 00012CDE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012CE4 push edi
        CallAt(c, 0x000428D0, 0x00012CEA);  // 00012CE5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012CEA add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 00012CED mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012CF8);  // 00012CF3 call 0x0032EA00
    c.edi = Pop(c);  // 00012CF8 pop edi
    c.esi = Pop(c);  // 00012CF9 pop esi
    return Ret(c);  // 00012CFA ret
}

// LoadingMenu_Dtor_00012D00 (00012D00)
// panel +0x34
void LoadingMenu_Dtor_00012D00(X86Context& c) {
    Push(c, c.esi);  // 00012D00 push esi
    c.esi = c.ecx;  // 00012D01 mov esi, ecx
    c.eax = c.esi;  // 00012D03 mov eax, esi
    CallAt(c, 0x00012CA0, 0x00012D0A);  // 00012D05 call 0x00012CA0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012D0F jz 0x00012D1A
        Push(c, c.esi);  // 00012D11 push esi
        CallAt(c, 0x000428D0, 0x00012D17);  // 00012D12 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012D17 add esp, 0x04
    }
    c.eax = c.esi;  // 00012D1A mov eax, esi
    c.esi = Pop(c);  // 00012D1C pop esi
    return Ret(c, 0x4);  // 00012D1D ret 0x04
}

// LoadAfricaMenu_Dtor (00012D20)
// panel +0x34
void LoadAfricaMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012D20 push esi
    c.esi = c.eax;  // 00012D21 mov esi, eax
    Push(c, c.edi);  // 00012D23 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012D24 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x82A1F8u);  // 00012D29 mov dword ptr [esi], 0x82A1F8
    if (ua != 0) {  // 00012D2F jz 0x00012D6D
        c.eax = c.edi;  // 00012D31 mov eax, edi
        CallAt(c, 0x00316620, 0x00012D38);  // 00012D33 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012D38 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012D3D jz 0x00012D4F
            Push(c, c.eax);  // 00012D3F push eax
            CallAt(c, 0x000939B0, 0x00012D45);  // 00012D40 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012D45 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012D48 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012D4F mov eax, [edi]
        if (c.eax != 0) {  // 00012D53 jz 0x00012D64
            Push(c, c.eax);  // 00012D55 push eax
            CallAt(c, 0x000939B0, 0x00012D5B);  // 00012D56 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012D5B add esp, 0x04
            W32(c.edi, 0x0u);  // 00012D5E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012D64 push edi
        CallAt(c, 0x000428D0, 0x00012D6A);  // 00012D65 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012D6A add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 00012D6D mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012D78);  // 00012D73 call 0x0032EA00
    c.edi = Pop(c);  // 00012D78 pop edi
    c.esi = Pop(c);  // 00012D79 pop esi
    return Ret(c);  // 00012D7A ret
}

// LoadAfricaMenu_Dtor_00012D80 (00012D80)
// panel +0x34
void LoadAfricaMenu_Dtor_00012D80(X86Context& c) {
    Push(c, c.esi);  // 00012D80 push esi
    c.esi = c.ecx;  // 00012D81 mov esi, ecx
    c.eax = c.esi;  // 00012D83 mov eax, esi
    CallAt(c, 0x00012D20, 0x00012D8A);  // 00012D85 call 0x00012D20
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012D8F jz 0x00012D9A
        Push(c, c.esi);  // 00012D91 push esi
        CallAt(c, 0x000428D0, 0x00012D97);  // 00012D92 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012D97 add esp, 0x04
    }
    c.eax = c.esi;  // 00012D9A mov eax, esi
    c.esi = Pop(c);  // 00012D9C pop esi
    return Ret(c, 0x4);  // 00012D9D ret 0x04
}

// LoadSicilyMenu_Dtor (00012DA0)
// panel +0x34
void LoadSicilyMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012DA0 push esi
    c.esi = c.eax;  // 00012DA1 mov esi, eax
    Push(c, c.edi);  // 00012DA3 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012DA4 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828718u);  // 00012DA9 mov dword ptr [esi], 0x828718
    if (ua != 0) {  // 00012DAF jz 0x00012DED
        c.eax = c.edi;  // 00012DB1 mov eax, edi
        CallAt(c, 0x00316620, 0x00012DB8);  // 00012DB3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012DB8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012DBD jz 0x00012DCF
            Push(c, c.eax);  // 00012DBF push eax
            CallAt(c, 0x000939B0, 0x00012DC5);  // 00012DC0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012DC5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012DC8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012DCF mov eax, [edi]
        if (c.eax != 0) {  // 00012DD3 jz 0x00012DE4
            Push(c, c.eax);  // 00012DD5 push eax
            CallAt(c, 0x000939B0, 0x00012DDB);  // 00012DD6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012DDB add esp, 0x04
            W32(c.edi, 0x0u);  // 00012DDE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012DE4 push edi
        CallAt(c, 0x000428D0, 0x00012DEA);  // 00012DE5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012DEA add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 00012DED mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012DF8);  // 00012DF3 call 0x0032EA00
    c.edi = Pop(c);  // 00012DF8 pop edi
    c.esi = Pop(c);  // 00012DF9 pop esi
    return Ret(c);  // 00012DFA ret
}

// LoadSicilyMenu_Dtor_00012E00 (00012E00)
// panel +0x34
void LoadSicilyMenu_Dtor_00012E00(X86Context& c) {
    Push(c, c.esi);  // 00012E00 push esi
    c.esi = c.ecx;  // 00012E01 mov esi, ecx
    c.eax = c.esi;  // 00012E03 mov eax, esi
    CallAt(c, 0x00012DA0, 0x00012E0A);  // 00012E05 call 0x00012DA0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012E0F jz 0x00012E1A
        Push(c, c.esi);  // 00012E11 push esi
        CallAt(c, 0x000428D0, 0x00012E17);  // 00012E12 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012E17 add esp, 0x04
    }
    c.eax = c.esi;  // 00012E1A mov eax, esi
    c.esi = Pop(c);  // 00012E1C pop esi
    return Ret(c, 0x4);  // 00012E1D ret 0x04
}

// LoadMaubeugeMenu_Dtor (00012E20)
// panel +0x34
void LoadMaubeugeMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012E20 push esi
    c.esi = c.eax;  // 00012E21 mov esi, eax
    Push(c, c.edi);  // 00012E23 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012E24 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x8295A0u);  // 00012E29 mov dword ptr [esi], 0x8295A0
    if (ua != 0) {  // 00012E2F jz 0x00012E6D
        c.eax = c.edi;  // 00012E31 mov eax, edi
        CallAt(c, 0x00316620, 0x00012E38);  // 00012E33 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012E38 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012E3D jz 0x00012E4F
            Push(c, c.eax);  // 00012E3F push eax
            CallAt(c, 0x000939B0, 0x00012E45);  // 00012E40 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012E45 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012E48 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012E4F mov eax, [edi]
        if (c.eax != 0) {  // 00012E53 jz 0x00012E64
            Push(c, c.eax);  // 00012E55 push eax
            CallAt(c, 0x000939B0, 0x00012E5B);  // 00012E56 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012E5B add esp, 0x04
            W32(c.edi, 0x0u);  // 00012E5E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012E64 push edi
        CallAt(c, 0x000428D0, 0x00012E6A);  // 00012E65 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012E6A add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 00012E6D mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012E78);  // 00012E73 call 0x0032EA00
    c.edi = Pop(c);  // 00012E78 pop edi
    c.esi = Pop(c);  // 00012E79 pop esi
    return Ret(c);  // 00012E7A ret
}

// LoadMaubeugeMenu_Dtor_00012E80 (00012E80)
// panel +0x34
void LoadMaubeugeMenu_Dtor_00012E80(X86Context& c) {
    Push(c, c.esi);  // 00012E80 push esi
    c.esi = c.ecx;  // 00012E81 mov esi, ecx
    c.eax = c.esi;  // 00012E83 mov eax, esi
    CallAt(c, 0x00012E20, 0x00012E8A);  // 00012E85 call 0x00012E20
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012E8F jz 0x00012E9A
        Push(c, c.esi);  // 00012E91 push esi
        CallAt(c, 0x000428D0, 0x00012E97);  // 00012E92 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012E97 add esp, 0x04
    }
    c.eax = c.esi;  // 00012E9A mov eax, esi
    c.esi = Pop(c);  // 00012E9C pop esi
    return Ret(c, 0x4);  // 00012E9D ret 0x04
}

// PauseMenu_ShowQuitDialog (00336580)
void PauseMenu_ShowQuitDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00336580 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00336585 push esi
    Push(c, c.edi);  // 00336586 push edi
    Push(c, 0x1u);  // 00336587 push 0x01
    Push(c, 0x82DFEBu);  // 00336589 push 0x82DFEB
    Push(c, 0x0u);  // 0033658E push 0x00
    Push(c, 0x0u);  // 00336590 push 0x00
    Push(c, c.eax);  // 00336592 push eax
    c.eax = 0x82C8C8u;  // 00336593 mov eax, 0x82C8C8
    CallAt(c, 0x003319E0, 0x0033659D);  // 00336598 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033659D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003365A2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003365A5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003365A9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003365AC setnz cl
    Push(c, 0x82C8B8u);  // 003365AF push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 003365B4 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 003365B7 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 003365BA mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 003365BD mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 003365C0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x003365C5);  // 003365C2 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003365C5 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x32DD00u);  // 003365C8 mov dword ptr [esi+eax*4+0x38], 0x32DD00
    c.ecx = R32(c.esi + 0x34u);  // 003365D0 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003365D3 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003365D6 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003365D9 mov eax, [ecx]
    Push(c, 0x0u);  // 003365DB push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x003365E0);  // 003365DD call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003365E0 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 003365E3 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003365E8 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003365EB xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003365EF mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003365F2 setnz cl
    Push(c, 0x82C8A8u);  // 003365F5 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 003365FA mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 003365FD mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00336600 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00336603 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00336606 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0033660B);  // 00336608 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 0033660B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30E6A0u);  // 0033660E mov dword ptr [esi+eax*4+0x38], 0x30E6A0
    c.ecx = R32(c.esi + 0x34u);  // 00336616 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00336619 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0033661C mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033661F mov eax, [ecx]
    Push(c, 0x0u);  // 00336621 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00336626);  // 00336623 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00336626 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00336629 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 0033662E mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00336631 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00336634 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00336638 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 0033663B mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 0033663E mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00336644 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00336648 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033664D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00336650 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00336654 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00336657 setnz cl
    SetLow8(c.eax, 0x1u);  // 0033665A mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033665C mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00336664);  // 0033665F call 0x0031F4B0
    c.edi = Pop(c);  // 00336664 pop edi
    c.esi = Pop(c);  // 00336665 pop esi
    return Ret(c);  // 00336666 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00012B80) { decomp::exact::PauseMenu_Dtor(ctx); }
DECOMP_FUNC(00012BE0) { decomp::exact::PauseMenu_Dtor_00012BE0(ctx); }
DECOMP_FUNC(00012CA0) { decomp::exact::LoadingMenu_Dtor(ctx); }
DECOMP_FUNC(00012D00) { decomp::exact::LoadingMenu_Dtor_00012D00(ctx); }
DECOMP_FUNC(00012D20) { decomp::exact::LoadAfricaMenu_Dtor(ctx); }
DECOMP_FUNC(00012D80) { decomp::exact::LoadAfricaMenu_Dtor_00012D80(ctx); }
DECOMP_FUNC(00012DA0) { decomp::exact::LoadSicilyMenu_Dtor(ctx); }
DECOMP_FUNC(00012E00) { decomp::exact::LoadSicilyMenu_Dtor_00012E00(ctx); }
DECOMP_FUNC(00012E20) { decomp::exact::LoadMaubeugeMenu_Dtor(ctx); }
DECOMP_FUNC(00012E80) { decomp::exact::LoadMaubeugeMenu_Dtor_00012E80(ctx); }
DECOMP_FUNC(00336580) { decomp::exact::PauseMenu_ShowQuitDialog(ctx); }
