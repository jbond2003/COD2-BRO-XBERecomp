// script / TROINA mission section, agent 1 round 70: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_SetupDrones (00684540): the texts troina_drones, c_1stInfsic_01, c_1stInfsic_02, worldmodel_mp40, c_1stInfsic_Multi_4; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS
void BroLvl_troina_SetupDrones(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00684540 sub esp, 0x10
    c.ecx = R32(0x921F4Cu);  // 00684543 mov ecx, [0x00921F4C]
    Push(c, c.ebx);  // 00684549 push ebx
    Push(c, c.ebp);  // 0068454A push ebp
    Push(c, c.esi);  // 0068454B push esi
    Push(c, c.edi);  // 0068454C push edi
    Push(c, 0x8134A8u);  // 0068454D push 0x8134A8
    c.eax = c.esp + 0x14u;  // 00684552 lea eax, [esp+0x14]
    c.esi = 0xE9D5E5Cu;  // 00684556 mov esi, 0xE9D5E5C
    Push(c, c.eax);  // 0068455B push eax
    c.ecx = c.ecx + 0x238u;  // 0068455C add ecx, 0x238
    W32(c.esp + 0x18u, c.esi);  // 00684562 mov [esp+0x18], esi
    CallAt(c, 0x00461120, 0x0068456B);  // 00684566 call 0x00461120
    c.ecx = c.eax;  // 0068456B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684572);  // 0068456D call 0x0011DD20
    Push(c, 0x80CFF4u);  // 00684572 push 0x80CFF4
    c.ecx = c.esp + 0x14u;  // 00684577 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068457B push ecx
    c.ecx = R32(0x921F4Cu);  // 0068457C mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x20u;  // 00684582 lea edx, [esp+0x20]
    c.ebp = 0u;  // 00684586 xor ebp, ebp
    Push(c, c.edx);  // 00684588 push edx
    c.ecx = c.ecx + 0x814u;  // 00684589 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.ebp);  // 0068458F mov [esp+0x1C], ebp
    W32(c.esp + 0x24u, c.esi);  // 00684593 mov [esp+0x24], esi
    CallAt(c, 0x004642B0, 0x0068459C);  // 00684597 call 0x004642B0
    c.ecx = c.eax;  // 0068459C mov ecx, eax
    CallAt(c, 0x00461230, 0x006845A3);  // 0068459E call 0x00461230
    c.ecx = c.eax;  // 006845A3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006845AA);  // 006845A5 call 0x0011DD20
    Push(c, 0x80CFE4u);  // 006845AA push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 006845AF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006845B3 push eax
    c.ecx = c.esp + 0x18u;  // 006845B4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006845B8 push ecx
    c.ecx = R32(0x921F4Cu);  // 006845B9 mov ecx, [0x00921F4C]
    c.ebx = 0x1u;  // 006845BF mov ebx, 0x01
    c.ecx = c.ecx + 0x814u;  // 006845C4 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 006845CA mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 006845CE mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x006845D7);  // 006845D2 call 0x004642B0
    c.ecx = c.eax;  // 006845D7 mov ecx, eax
    CallAt(c, 0x00461230, 0x006845DE);  // 006845D9 call 0x00461230
    c.ecx = c.eax;  // 006845DE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006845E5);  // 006845E0 call 0x0011DD20
    c.ecx = R32(0x921F4Cu);  // 006845E5 mov ecx, [0x00921F4C]
    Push(c, 0x801BC8u);  // 006845EB push 0x801BC8
    c.edx = c.esp + 0x1Cu;  // 006845F0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006845F4 push edx
    c.eax = c.esp + 0x18u;  // 006845F5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006845F9 push eax
    c.ecx = c.ecx + 0x274u;  // 006845FA add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 00684600 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 00684604 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x0068460D);  // 00684608 call 0x004642B0
    c.ecx = c.eax;  // 0068460D mov ecx, eax
    CallAt(c, 0x00461230, 0x00684614);  // 0068460F call 0x00461230
    c.ecx = c.eax;  // 00684614 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0068461B);  // 00684616 call 0x0011DD20
    Push(c, 0x801BC8u);  // 0068461B push 0x801BC8
    c.ecx = c.esp + 0x1Cu;  // 00684620 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00684624 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684625 mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x18u;  // 0068462B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068462F push edx
    c.ecx = c.ecx + 0x274u;  // 00684630 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 00684636 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 0068463A mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00684643);  // 0068463E call 0x004642B0
    c.ecx = c.eax;  // 00684643 mov ecx, eax
    CallAt(c, 0x00461230, 0x0068464A);  // 00684645 call 0x00461230
    c.ecx = c.eax;  // 0068464A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684651);  // 0068464C call 0x0011DD20
    c.edi = R32(0x921F4Cu);  // 00684651 mov edi, [0x00921F4C]
    c.eax = c.esp + 0x18u;  // 00684657 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068465B push eax
    c.ecx = c.esp + 0x14u;  // 0068465C lea ecx, [esp+0x14]
    c.edi = c.edi + 0x7C8u;  // 00684660 add edi, 0x7C8
    Push(c, c.ecx);  // 00684666 push ecx
    c.ecx = c.edi;  // 00684667 mov ecx, edi
    W32(c.esp + 0x20u, c.esi);  // 00684669 mov [esp+0x20], esi
    CallAt(c, 0x0045E6D0, 0x00684672);  // 0068466D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00684672 mov eax, [esp+0x10]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00684679 jnz 0x0068469C
        c.edx = R32(0x922EC0u);  // 0068467B mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 00684681 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00684685 push eax
        c.ecx = c.esp + 0x14u;  // 00684686 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0068468A push ecx
        c.ecx = c.edi;  // 0068468B mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 0068468D mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.edx);  // 00684691 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0068469A);  // 00684695 call 0x004608A0
        c.eax = R32(c.eax);  // 0068469A mov eax, [eax]
    }
    c.edx = R32(0x8CA69Cu);  // 0068469C mov edx, [0x008CA69C]
    W32(c.eax + 0xCu, c.edx);  // 006846A2 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 006846A5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006846A9 push eax
    c.ecx = c.esp + 0x14u;  // 006846AA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006846AE push ecx
    c.ecx = R32(0x921F4Cu);  // 006846AF mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 006846B5 add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 006846BB mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.esi);  // 006846C3 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x006846CC);  // 006846C7 call 0x00464380
    c.ecx = c.eax;  // 006846CC mov ecx, eax
    CallAt(c, 0x004612F0, 0x006846D3);  // 006846CE call 0x004612F0
    c.edi = c.eax;  // 006846D3 mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 006846D8 jnbe 0x006846E4
        Push(c, 0x4u);  // 006846DA push 0x04
        Push(c, c.ebx);  // 006846DC push ebx
        c.ecx = c.edi;  // 006846DD mov ecx, edi
        CallAt(c, 0x0045D480, 0x006846E4);  // 006846DF call 0x0045D480
    }
    c.edi = R32(c.edi);  // 006846E4 mov edi, [edi]
    c.edx = R32(0x8CA660u);  // 006846E6 mov edx, [0x008CA660]
    c.eax = c.esp + 0x18u;  // 006846EC lea eax, [esp+0x18]
    Push(c, c.eax);  // 006846F0 push eax
    c.ecx = c.esp + 0x14u;  // 006846F1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006846F5 push ecx
    W32(c.edi, c.edx);  // 006846F6 mov [edi], edx
    c.ecx = R32(0x921F4Cu);  // 006846F8 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 006846FE add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 00684704 mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.esi);  // 0068470C mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x00684715);  // 00684710 call 0x00464380
    c.ecx = c.eax;  // 00684715 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0068471C);  // 00684717 call 0x004612F0
    c.edi = c.eax;  // 0068471C mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebx) {  // 00684721 jnbe 0x0068472E
        Push(c, 0x5u);  // 00684723 push 0x05
        Push(c, 0x2u);  // 00684725 push 0x02
        c.ecx = c.edi;  // 00684727 mov ecx, edi
        CallAt(c, 0x0045D480, 0x0068472E);  // 00684729 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 0068472E mov eax, [edi]
    c.edx = R32(0x8CA66Cu);  // 00684730 mov edx, [0x008CA66C]
    c.eax = c.eax + 0x4u;  // 00684736 add eax, 0x04
    W32(c.eax, c.edx);  // 00684739 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0068473B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068473F push eax
    c.ecx = c.esp + 0x14u;  // 00684740 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00684744 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684745 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 0068474B add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 00684751 mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.esi);  // 00684759 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x00684762);  // 0068475D call 0x00464380
    c.ecx = c.eax;  // 00684762 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00684769);  // 00684764 call 0x004612F0
    c.esi = c.eax;  // 00684769 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0068476F jnbe 0x0068477C
        Push(c, 0x6u);  // 00684771 push 0x06
        Push(c, 0x3u);  // 00684773 push 0x03
        c.ecx = c.esi;  // 00684775 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0068477C);  // 00684777 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0068477C mov eax, [esi]
    c.edx = R32(0x8CA690u);  // 0068477E mov edx, [0x008CA690]
    c.eax = c.eax + 0x8u;  // 00684784 add eax, 0x08
    W32(c.eax, c.edx);  // 00684787 mov [eax], edx
    c.ecx = R32(0x921F4Cu);  // 00684789 mov ecx, [0x00921F4C]
    Push(c, 0x8134A8u);  // 0068478F push 0x8134A8
    c.eax = c.esp + 0x1Cu;  // 00684794 lea eax, [esp+0x1C]
    c.edi = 0xB0EEAF33u;  // 00684798 mov edi, 0xB0EEAF33
    Push(c, c.eax);  // 0068479D push eax
    c.ecx = c.ecx + 0x238u;  // 0068479E add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 006847A4 mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x006847AD);  // 006847A8 call 0x00461120
    c.ecx = c.eax;  // 006847AD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006847B4);  // 006847AF call 0x0011DD20
    Push(c, 0x815498u);  // 006847B4 push 0x815498
    c.ecx = c.esp + 0x1Cu;  // 006847B9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006847BD push ecx
    c.ecx = R32(0x921F4Cu);  // 006847BE mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x18u;  // 006847C4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006847C8 push edx
    c.ecx = c.ecx + 0x814u;  // 006847C9 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 006847CF mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 006847D3 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x006847DC);  // 006847D7 call 0x004642B0
    c.ecx = c.eax;  // 006847DC mov ecx, eax
    CallAt(c, 0x00461230, 0x006847E3);  // 006847DE call 0x00461230
    c.ecx = c.eax;  // 006847E3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006847EA);  // 006847E5 call 0x0011DD20
    Push(c, 0x815498u);  // 006847EA push 0x815498
    c.eax = c.esp + 0x1Cu;  // 006847EF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006847F3 push eax
    c.ecx = c.esp + 0x18u;  // 006847F4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006847F8 push ecx
    c.ecx = R32(0x921F4Cu);  // 006847F9 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x814u;  // 006847FF add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 00684805 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00684809 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x00684812);  // 0068480D call 0x004642B0
    c.ecx = c.eax;  // 00684812 mov ecx, eax
    CallAt(c, 0x00461230, 0x00684819);  // 00684814 call 0x00461230
    c.ecx = c.eax;  // 00684819 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684820);  // 0068481B call 0x0011DD20
    c.ecx = R32(0x921F4Cu);  // 00684820 mov ecx, [0x00921F4C]
    Push(c, 0x801BC8u);  // 00684826 push 0x801BC8
    c.edx = c.esp + 0x1Cu;  // 0068482B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068482F push edx
    c.eax = c.esp + 0x18u;  // 00684830 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00684834 push eax
    c.ecx = c.ecx + 0x274u;  // 00684835 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 0068483B mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0068483F mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x00684848);  // 00684843 call 0x004642B0
    c.ecx = c.eax;  // 00684848 mov ecx, eax
    CallAt(c, 0x00461230, 0x0068484F);  // 0068484A call 0x00461230
    c.ecx = c.eax;  // 0068484F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684856);  // 00684851 call 0x0011DD20
    Push(c, 0x801BC8u);  // 00684856 push 0x801BC8
    c.ecx = c.esp + 0x1Cu;  // 0068485B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0068485F push ecx
    c.ecx = R32(0x921F4Cu);  // 00684860 mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x18u;  // 00684866 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068486A push edx
    c.ecx = c.ecx + 0x274u;  // 0068486B add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 00684871 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00684875 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0068487E);  // 00684879 call 0x004642B0
    c.ecx = c.eax;  // 0068487E mov ecx, eax
    CallAt(c, 0x00461230, 0x00684885);  // 00684880 call 0x00461230
    c.ecx = c.eax;  // 00684885 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0068488C);  // 00684887 call 0x0011DD20
    c.esi = R32(0x921F4Cu);  // 0068488C mov esi, [0x00921F4C]
    c.eax = c.esp + 0x18u;  // 00684892 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00684896 push eax
    c.ecx = c.esp + 0x14u;  // 00684897 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 0068489B add esi, 0x7C8
    Push(c, c.ecx);  // 006848A1 push ecx
    c.ecx = c.esi;  // 006848A2 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 006848A4 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x006848AD);  // 006848A8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 006848AD mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006848B4 jnz 0x006848D7
        c.edx = R32(0x922EC0u);  // 006848B6 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 006848BC lea eax, [esp+0x18]
        Push(c, c.eax);  // 006848C0 push eax
        c.ecx = c.esp + 0x14u;  // 006848C1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006848C5 push ecx
        c.ecx = c.esi;  // 006848C6 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006848C8 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 006848CC mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x006848D5);  // 006848D0 call 0x004608A0
        c.eax = R32(c.eax);  // 006848D5 mov eax, [eax]
    }
    c.edx = R32(0x8CA69Cu);  // 006848D7 mov edx, [0x008CA69C]
    W32(c.eax + 0xCu, c.edx);  // 006848DD mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 006848E0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006848E4 push eax
    c.ecx = c.esp + 0x14u;  // 006848E5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006848E9 push ecx
    c.ecx = R32(0x921F4Cu);  // 006848EA mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 006848F0 add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 006848F6 mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.edi);  // 006848FE mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x00684907);  // 00684902 call 0x00464380
    c.ecx = c.eax;  // 00684907 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0068490E);  // 00684909 call 0x004612F0
    c.esi = c.eax;  // 0068490E mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00684913 jnbe 0x0068491F
        Push(c, 0x4u);  // 00684915 push 0x04
        Push(c, c.ebx);  // 00684917 push ebx
        c.ecx = c.esi;  // 00684918 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0068491F);  // 0068491A call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0068491F mov esi, [esi]
    c.edx = R32(0x8CA660u);  // 00684921 mov edx, [0x008CA660]
    c.eax = c.esp + 0x18u;  // 00684927 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068492B push eax
    c.ecx = c.esp + 0x14u;  // 0068492C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00684930 push ecx
    W32(c.esi, c.edx);  // 00684931 mov [esi], edx
    c.ecx = R32(0x921F4Cu);  // 00684933 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 00684939 add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 0068493F mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.edi);  // 00684947 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x00684950);  // 0068494B call 0x00464380
    c.ecx = c.eax;  // 00684950 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00684957);  // 00684952 call 0x004612F0
    c.esi = c.eax;  // 00684957 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0068495C jnbe 0x00684969
        Push(c, 0x5u);  // 0068495E push 0x05
        Push(c, 0x2u);  // 00684960 push 0x02
        c.ecx = c.esi;  // 00684962 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00684969);  // 00684964 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 00684969 mov eax, [esi]
    c.edx = R32(0x8CA66Cu);  // 0068496B mov edx, [0x008CA66C]
    c.eax = c.eax + 0x4u;  // 00684971 add eax, 0x04
    W32(c.eax, c.edx);  // 00684974 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00684976 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068497A push eax
    c.ecx = c.esp + 0x14u;  // 0068497B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068497F push ecx
    c.ecx = R32(0x921F4Cu);  // 00684980 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 00684986 add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 0068498C mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.edi);  // 00684994 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0068499D);  // 00684998 call 0x00464380
    c.ecx = c.eax;  // 0068499D mov ecx, eax
    CallAt(c, 0x004612F0, 0x006849A4);  // 0068499F call 0x004612F0
    c.esi = c.eax;  // 006849A4 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006849AA jnbe 0x006849B7
        Push(c, 0x6u);  // 006849AC push 0x06
        Push(c, 0x3u);  // 006849AE push 0x03
        c.ecx = c.esi;  // 006849B0 mov ecx, esi
        CallAt(c, 0x0045D480, 0x006849B7);  // 006849B2 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 006849B7 mov eax, [esi]
    c.edx = R32(0x8CA678u);  // 006849B9 mov edx, [0x008CA678]
    c.eax = c.eax + 0x8u;  // 006849BF add eax, 0x08
    W32(c.eax, c.edx);  // 006849C2 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 006849C4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006849C8 push eax
    c.ecx = c.esp + 0x14u;  // 006849C9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006849CD push ecx
    c.ecx = R32(0x921F4Cu);  // 006849CE mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 006849D4 add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 006849DA mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.edi);  // 006849E2 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x006849EB);  // 006849E6 call 0x00464380
    c.ecx = c.eax;  // 006849EB mov ecx, eax
    CallAt(c, 0x004612F0, 0x006849F2);  // 006849ED call 0x004612F0
    c.esi = c.eax;  // 006849F2 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 006849F8 jnbe 0x00684A05
        Push(c, 0x7u);  // 006849FA push 0x07
        Push(c, 0x4u);  // 006849FC push 0x04
        c.ecx = c.esi;  // 006849FE mov ecx, esi
        CallAt(c, 0x0045D480, 0x00684A05);  // 00684A00 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 00684A05 mov eax, [esi]
    c.edx = R32(0x8CA690u);  // 00684A07 mov edx, [0x008CA690]
    c.eax = c.eax + 0xCu;  // 00684A0D add eax, 0x0C
    W32(c.eax, c.edx);  // 00684A10 mov [eax], edx
    c.ecx = R32(0x921F4Cu);  // 00684A12 mov ecx, [0x00921F4C]
    Push(c, 0x8134A8u);  // 00684A18 push 0x8134A8
    c.eax = c.esp + 0x1Cu;  // 00684A1D lea eax, [esp+0x1C]
    c.esi = 0x1DD7365Du;  // 00684A21 mov esi, 0x1DD7365D
    Push(c, c.eax);  // 00684A26 push eax
    c.ecx = c.ecx + 0x238u;  // 00684A27 add ecx, 0x238
    W32(c.esp + 0x20u, c.esi);  // 00684A2D mov [esp+0x20], esi
    CallAt(c, 0x00461120, 0x00684A36);  // 00684A31 call 0x00461120
    c.ecx = c.eax;  // 00684A36 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684A3D);  // 00684A38 call 0x0011DD20
    Push(c, 0x815498u);  // 00684A3D push 0x815498
    c.ecx = c.esp + 0x1Cu;  // 00684A42 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00684A46 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684A47 mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x18u;  // 00684A4D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00684A51 push edx
    c.ecx = c.ecx + 0x814u;  // 00684A52 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 00684A58 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 00684A5C mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00684A65);  // 00684A60 call 0x004642B0
    c.ecx = c.eax;  // 00684A65 mov ecx, eax
    CallAt(c, 0x00461230, 0x00684A6C);  // 00684A67 call 0x00461230
    c.ecx = c.eax;  // 00684A6C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684A73);  // 00684A6E call 0x0011DD20
    Push(c, 0x815498u);  // 00684A73 push 0x815498
    c.eax = c.esp + 0x1Cu;  // 00684A78 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00684A7C push eax
    c.ecx = c.esp + 0x18u;  // 00684A7D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00684A81 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684A82 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x814u;  // 00684A88 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 00684A8E mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00684A92 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00684A9B);  // 00684A96 call 0x004642B0
    c.ecx = c.eax;  // 00684A9B mov ecx, eax
    CallAt(c, 0x00461230, 0x00684AA2);  // 00684A9D call 0x00461230
    c.ecx = c.eax;  // 00684AA2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684AA9);  // 00684AA4 call 0x0011DD20
    c.ecx = R32(0x921F4Cu);  // 00684AA9 mov ecx, [0x00921F4C]
    Push(c, 0x801BC8u);  // 00684AAF push 0x801BC8
    c.edx = c.esp + 0x1Cu;  // 00684AB4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00684AB8 push edx
    c.eax = c.esp + 0x18u;  // 00684AB9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00684ABD push eax
    c.ecx = c.ecx + 0x274u;  // 00684ABE add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 00684AC4 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 00684AC8 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00684AD1);  // 00684ACC call 0x004642B0
    c.ecx = c.eax;  // 00684AD1 mov ecx, eax
    CallAt(c, 0x00461230, 0x00684AD8);  // 00684AD3 call 0x00461230
    c.ecx = c.eax;  // 00684AD8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684ADF);  // 00684ADA call 0x0011DD20
    Push(c, 0x801BC8u);  // 00684ADF push 0x801BC8
    c.ecx = c.esp + 0x1Cu;  // 00684AE4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00684AE8 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684AE9 mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x18u;  // 00684AEF lea edx, [esp+0x18]
    Push(c, c.edx);  // 00684AF3 push edx
    c.ecx = c.ecx + 0x274u;  // 00684AF4 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 00684AFA mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00684AFE mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00684B07);  // 00684B02 call 0x004642B0
    c.ecx = c.eax;  // 00684B07 mov ecx, eax
    CallAt(c, 0x00461230, 0x00684B0E);  // 00684B09 call 0x00461230
    c.ecx = c.eax;  // 00684B0E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684B15);  // 00684B10 call 0x0011DD20
    c.edi = R32(0x921F4Cu);  // 00684B15 mov edi, [0x00921F4C]
    c.eax = c.esp + 0x18u;  // 00684B1B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00684B1F push eax
    c.ecx = c.esp + 0x14u;  // 00684B20 lea ecx, [esp+0x14]
    c.edi = c.edi + 0x7C8u;  // 00684B24 add edi, 0x7C8
    Push(c, c.ecx);  // 00684B2A push ecx
    c.ecx = c.edi;  // 00684B2B mov ecx, edi
    W32(c.esp + 0x20u, c.esi);  // 00684B2D mov [esp+0x20], esi
    CallAt(c, 0x0045E6D0, 0x00684B36);  // 00684B31 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00684B36 mov eax, [esp+0x10]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00684B3D jnz 0x00684B60
        c.edx = R32(0x922EC0u);  // 00684B3F mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 00684B45 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00684B49 push eax
        c.ecx = c.esp + 0x14u;  // 00684B4A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00684B4E push ecx
        c.ecx = c.edi;  // 00684B4F mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 00684B51 mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.edx);  // 00684B55 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x00684B5E);  // 00684B59 call 0x004608A0
        c.eax = R32(c.eax);  // 00684B5E mov eax, [eax]
    }
    c.edx = R32(0x8CA69Cu);  // 00684B60 mov edx, [0x008CA69C]
    W32(c.eax + 0xCu, c.edx);  // 00684B66 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 00684B69 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00684B6D push eax
    c.ecx = c.esp + 0x14u;  // 00684B6E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00684B72 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684B73 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x744u;  // 00684B79 add ecx, 0x744
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 00684B7F mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.esi);  // 00684B87 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x00684B90);  // 00684B8B call 0x00464380
    c.ecx = c.eax;  // 00684B90 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00684B97);  // 00684B92 call 0x004612F0
    c.edi = c.eax;  // 00684B97 mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 00684B9C jnbe 0x00684BA8
        Push(c, 0x4u);  // 00684B9E push 0x04
        Push(c, c.ebx);  // 00684BA0 push ebx
        c.ecx = c.edi;  // 00684BA1 mov ecx, edi
        CallAt(c, 0x0045D480, 0x00684BA8);  // 00684BA3 call 0x0045D480
    }
    c.edi = R32(c.edi);  // 00684BA8 mov edi, [edi]
    c.edx = R32(0x8CA684u);  // 00684BAA mov edx, [0x008CA684]
    c.eax = c.esp + 0x18u;  // 00684BB0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00684BB4 push eax
    c.ecx = c.esp + 0x14u;  // 00684BB5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00684BB9 push ecx
    W32(c.edi, c.edx);  // 00684BBA mov [edi], edx
    c.ecx = R32(0x921F4Cu);  // 00684BBC mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x2A8u;  // 00684BC2 add ecx, 0x2A8
    W32(c.esp + 0x20u, 0x6E28ADC5u);  // 00684BC8 mov dword ptr [esp+0x20], 0x6E28ADC5
    W32(c.esp + 0x18u, c.esi);  // 00684BD0 mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x00684BD9);  // 00684BD4 call 0x00530090
    c.ecx = c.eax;  // 00684BD9 mov ecx, eax
    CallAt(c, 0x0052F830, 0x00684BE0);  // 00684BDB call 0x0052F830
    c.esi = c.eax;  // 00684BE0 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00684BE5 jnbe 0x00684BF1
        Push(c, 0x4u);  // 00684BE7 push 0x04
        Push(c, c.ebx);  // 00684BE9 push ebx
        c.ecx = c.esi;  // 00684BEA mov ecx, esi
        CallAt(c, 0x0052D530, 0x00684BF1);  // 00684BEC call 0x0052D530
    }
    c.esi = R32(c.esi);  // 00684BF1 mov esi, [esi]
    LoadSS(c, 0, R32(0x83EE38u));  // 00684BF3 movss xmm0, dword ptr [0x0083EE38]
    c.edi = Pop(c);  // 00684BFB pop edi
    W32(c.esi, c.xmm[0].u[0]);  // 00684BFC movss [esi], xmm0
    c.esi = Pop(c);  // 00684C00 pop esi
    c.ebp = Pop(c);  // 00684C01 pop ebp
    c.ebx = Pop(c);  // 00684C02 pop ebx
    c.esp = c.esp + 0x10u;  // 00684C03 add esp, 0x10
    return Ret(c);  // 00684C06 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00684540) { decomp::BroLvl_troina_SetupDrones(ctx); }
