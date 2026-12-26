// script / OMAHEACH mission section, agent 1 round 77: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_omaha_beach_CheckStance_WaitNotifyLoop_69B470 (0069B470): the texts check_stance, trigger, Don't stand!!, stand, player_fired; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_FromRep, ScriptString_SetText, ScriptString_Equals, Scr_Wait, Scr_HashName; the script interface's 0x9221C4, 0x922530, 0x92214C, 0x922600, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_CheckStance_WaitNotifyLoop_69B470(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069B470 push 0xFFFFFFFF
    Push(c, 0x35C06Au);  // 0069B472 push 0x35C06A
    c.eax = R32(c.fs_base);  // 0069B477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069B47D push eax
    W32(c.fs_base, c.esp);  // 0069B47E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069B485 sub esp, 0x0C
    Push(c, c.esi);  // 0069B488 push esi
    Push(c, 0x81652Cu);  // 0069B489 push 0x81652C
    c.ecx = c.esp + 0x8u;  // 0069B48E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069B497);  // 0069B492 call 0x0011EB50
    Push(c, 0x0u);  // 0069B497 push 0x00
    Push(c, 0x0u);  // 0069B499 push 0x00
    Push(c, 0x0u);  // 0069B49B push 0x00
    c.eax = c.esp + 0x10u;  // 0069B49D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0069B4A1 push 0xD786B4C
    Push(c, c.eax);  // 0069B4A6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0069B4A7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069B4B5);  // 0069B4AF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B4B5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0069B4B8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0069B4BC mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069B4BE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B4CB);  // 0069B4C6 call 0x0011D640
    Push(c, 0x83AA58u);  // 0069B4CB push 0x83AA58
    Push(c, c.ecx);  // 0069B4D0 push ecx
    c.eax = c.esp;  // 0069B4D1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069B4D3 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0069B4D7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069B4DE);  // 0069B4D9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069B4DE add esp, 0x08
    Push(c, 0x0u);  // 0069B4E1 push 0x00
    c.ecx = c.esp + 0xCu;  // 0069B4E3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x0069B4EC);  // 0069B4E7 call 0x0011D5D0
    c.ecx = R32(0x921F94u);  // 0069B4EC mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 0069B4F2 mov eax, [ecx+0x7F8]
    Push(c, c.esi);  // 0069B4F8 push esi
    Push(c, c.eax);  // 0069B4F9 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0069B4FA mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922530u), 0x0069B508);  // 0069B502 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0069B508 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0069B5AE;  // 0069B50D jz 0x0069B5AE
loc_0069B513:
    Push(c, 0x0u);  // 0069B513 push 0x00
    c.ecx = c.esp + 0x8u;  // 0069B515 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x0069B51E);  // 0069B519 call 0x0011D5D0
    Push(c, 0x81651Cu);  // 0069B51E push 0x81651C
    c.ecx = c.esp + 0x8u;  // 0069B523 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 0069B527 mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011DD20, 0x0069B531);  // 0069B52C call 0x0011DD20
    c.eax = R32(c.esp + 0x4u);  // 0069B531 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0069B537 jz 0x0069B53E
        c.eax = c.eax + 0x6u;  // 0069B539 add eax, 0x06
        goto loc_0069B540;  // 0069B53C jmp 0x0069B540
    }
    c.eax = 0u;  // 0069B53E xor eax, eax
loc_0069B540:
    Push(c, c.eax);  // 0069B540 push eax
    CallAt(c, R32(0x92214Cu), 0x0069B547);  // 0069B541 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 0069B547 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0069B54A lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0069B54E mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x0069B558);  // 0069B553 call 0x0011D640
    c.edx = R32(0x921F94u);  // 0069B558 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 0069B55E mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x8u;  // 0069B564 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0069B568 push ecx
    Push(c, c.eax);  // 0069B569 push eax
    CallAt(c, R32(0x922600u), 0x0069B570);  // 0069B56A call [0x00922600]
    c.edx = c.esp + 0x10u;  // 0069B570 lea edx, [esp+0x10]
    Push(c, 0x83680Cu);  // 0069B574 push 0x83680C
    Push(c, c.edx);  // 0069B579 push edx
    CallAt(c, 0x0011D7C0, 0x0069B57F);  // 0069B57A call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0069B57F add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_0069B5AE;  // 0069B584 jnz 0x0069B5AE
    Push(c, 0x3E800000u);  // 0069B586 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0069B590);  // 0069B58B call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 0069B590 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 0069B595 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0069B59B push esi
    Push(c, c.eax);  // 0069B59C push eax
    CallAt(c, R32(0x922530u), 0x0069B5A3);  // 0069B59D call [0x00922530]
    c.esp = c.esp + 0xCu;  // 0069B5A3 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0069B513;  // 0069B5A8 jnz 0x0069B513
loc_0069B5AE:
    c.eax = R32(0x921F94u);  // 0069B5AE mov eax, [0x00921F94]
    if (c.eax != 0) {  // 0069B5B5 jz 0x0069B5BC
        c.esi = c.eax + 0x4u;  // 0069B5B7 lea esi, [eax+0x04]
        goto loc_0069B5BE;  // 0069B5BA jmp 0x0069B5BE
    }
    c.esi = 0u;  // 0069B5BC xor esi, esi
loc_0069B5BE:
    c.ecx = c.esp + 0xCu;  // 0069B5BE lea ecx, [esp+0x0C]
    Push(c, 0x815E18u);  // 0069B5C2 push 0x815E18
    Push(c, c.ecx);  // 0069B5C7 push ecx
    CallAt(c, 0x0011D890, 0x0069B5CD);  // 0069B5C8 call 0x0011D890
    c.eax = R32(c.eax);  // 0069B5CD mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069B5CF mov ecx, [esi]
    Push(c, c.eax);  // 0069B5D1 push eax
    Push(c, c.ecx);  // 0069B5D2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0069B5D9);  // 0069B5D3 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0069B5D9 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0069B5DC lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069B5E0 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B5ED);  // 0069B5E8 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0069B5ED mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0069B5F1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069B5F8 pop esi
    c.esp = c.esp + 0x18u;  // 0069B5F9 add esp, 0x18
    return Ret(c);  // 0069B5FC ret
}

// BroLvl_omaha_beach_Event10RadioCall_WaitNotify_69B600 (0069B600): the texts church_start, trigger, ***EVENT 10 - RADIO CALL***, targetname, radio_call, receive_call, Tank Crew by church is in trouble!!!; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrCall_SendGameMessageBoldCStr_GELA; the script interface's 0x9221C4, 0x9221CC, 0x922618; an SEH frame
void BroLvl_omaha_beach_Event10RadioCall_WaitNotify_69B600(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069B600 push 0xFFFFFFFF
    Push(c, 0x35C094u);  // 0069B602 push 0x35C094
    c.eax = R32(c.fs_base);  // 0069B607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069B60D push eax
    W32(c.fs_base, c.esp);  // 0069B60E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0069B615 sub esp, 0x10
    Push(c, c.esi);  // 0069B618 push esi
    Push(c, 0x81659Cu);  // 0069B619 push 0x81659C
    c.ecx = c.esp + 0x8u;  // 0069B61E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069B627);  // 0069B622 call 0x0011EB50
    Push(c, 0x0u);  // 0069B627 push 0x00
    Push(c, 0x0u);  // 0069B629 push 0x00
    Push(c, 0x0u);  // 0069B62B push 0x00
    c.eax = c.esp + 0x10u;  // 0069B62D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0069B631 push 0xD786B4C
    Push(c, c.eax);  // 0069B636 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0069B637 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069B645);  // 0069B63F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B645 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0069B648 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0069B64C mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0069B64E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B65B);  // 0069B656 call 0x0011D640
    Push(c, 0x83AA58u);  // 0069B65B push 0x83AA58
    Push(c, c.ecx);  // 0069B660 push ecx
    c.eax = c.esp;  // 0069B661 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069B663 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0069B667 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069B66E);  // 0069B669 call 0x0011E750
    Push(c, 0x816580u);  // 0069B66E push 0x816580
    CallAt(c, 0x005B45B0, 0x0069B678);  // 0069B673 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 0069B678 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0069B67B push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0069B680 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069B689);  // 0069B684 call 0x0011EB50
    Push(c, 0x816574u);  // 0069B689 push 0x816574
    c.ecx = c.esp + 0x8u;  // 0069B68E lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x1u);  // 0069B692 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x0069B69F);  // 0069B69A call 0x0011EB50
    Push(c, 0x0u);  // 0069B69F push 0x00
    Push(c, 0x0u);  // 0069B6A1 push 0x00
    c.ecx = c.esp + 0x10u;  // 0069B6A3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069B6A7 push ecx
    c.edx = c.esp + 0x10u;  // 0069B6A8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069B6AC push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0069B6AD mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221CCu), 0x0069B6B8);  // 0069B6B2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069B6B8 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0069B6BE mov [esp+0x0C], eax
    if (ua == ub) {  // 0069B6C2 jnz 0x0069B6CC
        W32(c.esp + 0xCu, 0x0u);  // 0069B6C4 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 0069B6CC lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0069B6D0 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x0069B6DA);  // 0069B6D5 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0069B6DA lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0069B6DE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B6EB);  // 0069B6E6 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069B6EB mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 0069B6F0 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0xCu;  // 0069B6F6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0069B6FA push ecx
    Push(c, c.eax);  // 0069B6FB push eax
    CallAt(c, R32(0x922618u), 0x0069B702);  // 0069B6FC call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0069B702 add esp, 0x08
    Push(c, 0x816564u);  // 0069B705 push 0x816564
    c.ecx = c.esp + 0x14u;  // 0069B70A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B713);  // 0069B70E call 0x0011EB50
    Push(c, 0x0u);  // 0069B713 push 0x00
    Push(c, 0x0u);  // 0069B715 push 0x00
    Push(c, 0x0u);  // 0069B717 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0069B719 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069B71D push 0xD786B4C
    Push(c, c.edx);  // 0069B722 push edx
    W32(c.esp + 0x30u, 0x3u);  // 0069B723 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x0069B731);  // 0069B72B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B731 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069B734 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0069B738 mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0069B73A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B747);  // 0069B742 call 0x0011D640
    Push(c, 0x83AA58u);  // 0069B747 push 0x83AA58
    Push(c, c.ecx);  // 0069B74C push ecx
    c.eax = c.esp;  // 0069B74D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069B74F mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0069B753 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069B75A);  // 0069B755 call 0x0011E750
    Push(c, 0x81653Cu);  // 0069B75A push 0x81653C
    CallAt(c, 0x006025B0, 0x0069B764);  // 0069B75F call 0x006025B0
    c.ecx = R32(c.esp + 0x20u);  // 0069B764 mov ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0069B768 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0069B76B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069B772 pop esi
    c.esp = c.esp + 0x1Cu;  // 0069B773 add esp, 0x1C
    return Ret(c);  // 0069B776 ret
}

// BroLvl_omaha_beach_GuySaved_WaitNotify_69B910 (0069B910): a piece of BroLvl_omaha_beach_GuySaved (+0x190); the texts objective_complete_11, tank_crew_dead, use_tank, church_tank, artillery_generic, ***TANK DESTROYED***; calls Scr_EndOnString, ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait; the script interface's 0x9221C4, 0x9221DC, 0x922540; an SEH frame
void BroLvl_omaha_beach_GuySaved_WaitNotify_69B910(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0069B910 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0069B916 push 0xFFFFFFFF
    Push(c, 0x35C0D0u);  // 0069B918 push 0x35C0D0
    Push(c, c.eax);  // 0069B91D push eax
    c.eax = R32(0x921F94u);  // 0069B91E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 0069B923 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069B92A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0069B92F push esi
    if (ua != 0) {  // 0069B930 jz 0x0069B937
        c.ecx = c.eax + 0x4u;  // 0069B932 lea ecx, [eax+0x04]
        goto loc_0069B939;  // 0069B935 jmp 0x0069B939
    }
    c.ecx = 0u;  // 0069B937 xor ecx, ecx
loc_0069B939:
    Push(c, 0x816634u);  // 0069B939 push 0x816634
    Push(c, c.ecx);  // 0069B93E push ecx
    c.ecx = R32(c.ecx);  // 0069B93F mov ecx, [ecx]
    c.eax = c.esp;  // 0069B941 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069B943 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0069B947 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0069B94E);  // 0069B949 call 0x0011D930
    c.eax = R32(0x921F94u);  // 0069B94E mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069B953 add esp, 0x08
    if (c.eax != 0) {  // 0069B958 jz 0x0069B95F
        c.ecx = c.eax + 0x4u;  // 0069B95A lea ecx, [eax+0x04]
        goto loc_0069B961;  // 0069B95D jmp 0x0069B961
    }
    c.ecx = 0u;  // 0069B95F xor ecx, ecx
loc_0069B961:
    c.edx = R32(c.ecx);  // 0069B961 mov edx, [ecx]
    Push(c, 0x816624u);  // 0069B963 push 0x816624
    Push(c, c.ecx);  // 0069B968 push ecx
    c.eax = c.esp;  // 0069B969 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069B96B mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0069B96F mov [eax], edx
    CallAt(c, 0x0011E750, 0x0069B976);  // 0069B971 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069B976 add esp, 0x08
    Push(c, 0x816618u);  // 0069B979 push 0x816618
    c.ecx = c.esp + 0x8u;  // 0069B97E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069B987);  // 0069B982 call 0x0011EB50
    Push(c, 0x0u);  // 0069B987 push 0x00
    Push(c, 0x0u);  // 0069B989 push 0x00
    Push(c, 0x0u);  // 0069B98B push 0x00
    c.eax = c.esp + 0x10u;  // 0069B98D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0069B991 push 0xD786B4C
    Push(c, c.eax);  // 0069B996 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0069B997 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069B9A5);  // 0069B99F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B9A5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0069B9A8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0069B9AC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0069B9AE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B9BB);  // 0069B9B6 call 0x0011D640
    Push(c, c.ecx);  // 0069B9BB push ecx
    c.eax = c.esp;  // 0069B9BC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0069B9BE mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 0069B9C2 mov [eax], esi
    CallAt(c, 0x0019B830, 0x0069B9C9);  // 0069B9C4 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0069B9C9 add esp, 0x04
    Push(c, 0x81660Cu);  // 0069B9CC push 0x81660C
    c.ecx = c.esp + 0x8u;  // 0069B9D1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069B9DA);  // 0069B9D5 call 0x0011EB50
    Push(c, 0x0u);  // 0069B9DA push 0x00
    Push(c, 0x0u);  // 0069B9DC push 0x00
    Push(c, 0x0u);  // 0069B9DE push 0x00
    c.ecx = c.esp + 0x10u;  // 0069B9E0 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0069B9E4 push 0xD786B4C
    Push(c, c.ecx);  // 0069B9E9 push ecx
    W32(c.esp + 0x28u, 0x1u);  // 0069B9EA mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069B9F8);  // 0069B9F2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B9F8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0069B9FB lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0069B9FF mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0069BA01 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069BA0E);  // 0069BA09 call 0x0011D640
    Push(c, 0x7F50F0u);  // 0069BA0E push 0x7F50F0
    c.ecx = c.esp + 0xCu;  // 0069BA13 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069BA1C);  // 0069BA17 call 0x0011EB50
    Push(c, 0x0u);  // 0069BA1C push 0x00
    Push(c, 0x0u);  // 0069BA1E push 0x00
    Push(c, 0x0u);  // 0069BA20 push 0x00
    c.edx = c.esp + 0x14u;  // 0069BA22 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069BA26 push edx
    Push(c, c.esi);  // 0069BA27 push esi
    W32(c.esp + 0x28u, 0x2u);  // 0069BA28 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221DCu), 0x0069BA36);  // 0069BA30 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069BA36 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069BA39 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0069BA3D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069BA4A);  // 0069BA45 call 0x0011D640
    Push(c, 0x8165F4u);  // 0069BA4A push 0x8165F4
    CallAt(c, 0x006025B0, 0x0069BA54);  // 0069BA4F call 0x006025B0
    Push(c, 0x3F800000u);  // 0069BA54 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069BA5E);  // 0069BA59 call 0x0011E4F0
    Push(c, c.esi);  // 0069BA5E push esi
    CallAt(c, R32(0x922540u), 0x0069BA65);  // 0069BA5F call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0069BA65 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0069BA69 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0069BA6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069BA73 pop esi
    c.esp = c.esp + 0x14u;  // 0069BA74 add esp, 0x14
    return Ret(c);  // 0069BA77 ret
}

// BroLvl_omaha_beach_Wait_69C760 (0069C760): a piece of FUN_0069c650 (+0x110); the texts trigger_stop_b1_trench, omaha_depot::EndBuilding_1_TrenchSquad, building_1_trench_squad_done, building_1_trench_squad; calls ScriptString_FromText, ScriptString_Release, Scr_HashName, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO; the script interface's 0x922188, 0x9221C4, 0x9221BC; an SEH frame
void BroLvl_omaha_beach_Wait_69C760(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0069C760 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0069C766 push 0xFFFFFFFF
    Push(c, 0x35C1E8u);  // 0069C768 push 0x35C1E8
    Push(c, c.eax);  // 0069C76D push eax
    c.eax = R32(0x921F94u);  // 0069C76E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 0069C773 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0069C77A sub esp, 0x1C
    Push(c, c.esi);  // 0069C77D push esi
    Push(c, c.edi);  // 0069C77E push edi
    c.edi = 0u;  // 0069C77F xor edi, edi
    if (c.eax != c.edi) {  // 0069C783 jz 0x0069C78A
        c.eax = c.eax + 0x4u;  // 0069C785 add eax, 0x04
        goto loc_0069C78C;  // 0069C788 jmp 0x0069C78C
    }
    c.eax = 0u;  // 0069C78A xor eax, eax
loc_0069C78C:
    c.eax = R32(c.eax);  // 0069C78C mov eax, [eax]
    Push(c, 0x881C8009u);  // 0069C78E push 0x881C8009
    Push(c, c.eax);  // 0069C793 push eax
    CallAt(c, R32(0x922188u), 0x0069C79A);  // 0069C794 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0069C79A add esp, 0x08
    Push(c, 0x81689Cu);  // 0069C79D push 0x81689C
    c.ecx = c.esp + 0xCu;  // 0069C7A2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, 0x698160u);  // 0069C7A6 mov dword ptr [esp+0x10], 0x698160
    CallAt(c, 0x0011EB50, 0x0069C7B3);  // 0069C7AE call 0x0011EB50
    Push(c, c.edi);  // 0069C7B3 push edi
    Push(c, c.edi);  // 0069C7B4 push edi
    Push(c, c.edi);  // 0069C7B5 push edi
    c.eax = c.esp + 0x14u;  // 0069C7B6 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069C7BA push 0xD786B4C
    Push(c, c.eax);  // 0069C7BF push eax
    W32(c.esp + 0x40u, c.edi);  // 0069C7C0 mov [esp+0x40], edi
    CallAt(c, R32(0x9221C4u), 0x0069C7CA);  // 0069C7C4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069C7CA add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069C7CD lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069C7D1 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0069C7D3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069C7E0);  // 0069C7DB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0069C7E0 lea ecx, [esp+0x14]
    Push(c, 0x816874u);  // 0069C7E4 push 0x816874
    Push(c, c.ecx);  // 0069C7E9 push ecx
    CallAt(c, 0x0011D890, 0x0069C7EF);  // 0069C7EA call 0x0011D890
    c.eax = R32(c.eax);  // 0069C7EF mov eax, [eax]
    Push(c, c.eax);  // 0069C7F1 push eax
    Push(c, 0xE2A210CFu);  // 0069C7F2 push 0xE2A210CF
    Push(c, c.esi);  // 0069C7F7 push esi
    CallAt(c, R32(0x9221BCu), 0x0069C7FE);  // 0069C7F8 call [0x009221BC]
    Push(c, 0x41E80000u);  // 0069C7FE push 0x41E80000
    CallAt(c, 0x0011E4F0, 0x0069C808);  // 0069C803 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 0069C808 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 0069C80D add esp, 0x18
    if (c.eax != c.edi) {  // 0069C812 jz 0x0069C817
        c.edi = c.eax + 0x4u;  // 0069C814 lea edi, [eax+0x04]
    }
    Push(c, 0x816854u);  // 0069C817 push 0x816854
    c.ecx = c.esp + 0x20u;  // 0069C81C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069C825);  // 0069C820 call 0x0011EB50
    c.esi = c.eax;  // 0069C825 mov esi, eax
    Push(c, 0x81683Cu);  // 0069C827 push 0x81683C
    c.ecx = c.esp + 0x1Cu;  // 0069C82C lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0x1u);  // 0069C830 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x0069C83D);  // 0069C838 call 0x0011EB50
    LoadSS(c, 0, R32(0x800B10u));  // 0069C83D movss xmm0, dword ptr [0x00800B10]
    c.ecx = 0x2u;  // 0069C845 mov ecx, 0x02
    W8(c.esp + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 0069C84A mov byte ptr [esp+0x2C], cl
    W32(c.esp + 0x10u, c.ecx);  // 0069C84E mov [esp+0x10], ecx
    c.edx = c.esp + 0xCu;  // 0069C852 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0069C856 push edx
    c.ecx = c.esp + 0xCu;  // 0069C857 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0069C85B push ecx
    Push(c, c.esi);  // 0069C85C push esi
    c.edx = c.esp + 0x1Cu;  // 0069C85D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069C861 push edx
    c.edx = R32(c.edi);  // 0069C862 mov edx, [edi]
    c.ecx = c.esp + 0x24u;  // 0069C864 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069C868 push ecx
    Push(c, c.eax);  // 0069C869 push eax
    Push(c, c.ecx);  // 0069C86A push ecx
    c.eax = c.esp;  // 0069C86B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069C86D mov [esp+0x3C], esp
    Push(c, 0x14C5A0u);  // 0069C871 push 0x14C5A0
    Push(c, 0x0u);  // 0069C876 push 0x00
    Push(c, 0x0u);  // 0069C878 push 0x00
    Push(c, 0x0u);  // 0069C87A push 0x00
    Push(c, 0x0u);  // 0069C87C push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0069C87E movss [esp+0x38], xmm0
    W32(c.esp + 0x44u, 0x1u);  // 0069C884 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.edx);  // 0069C88C mov [eax], edx
    CallAt(c, 0x00660320, 0x0069C893);  // 0069C88E call 0x00660320
    c.esp = c.esp + 0x30u;  // 0069C893 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 0069C896 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0069C89A mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x0069C8A4);  // 0069C89F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0069C8A4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0069C8A8 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069C8B5);  // 0069C8B0 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0069C8B5 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0069C8B9 pop edi
    W32(c.fs_base, c.ecx);  // 0069C8BA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069C8C1 pop esi
    c.esp = c.esp + 0x28u;  // 0069C8C2 add esp, 0x28
    return Ret(c);  // 0069C8C5 ret
}

// BroLvl_omaha_beach_RunOnLoop_6B3E70 (006B3E70): the texts death, omaha_lci_prop; calls Scr_EndOnString, ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs; the script interface's 0x9225F0, 0x922928, 0x92216C, 0x9225E4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOnLoop_6B3E70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B3E70 push 0xFFFFFFFF
    Push(c, 0x35DD4Bu);  // 006B3E72 push 0x35DD4B
    c.eax = R32(c.fs_base);  // 006B3E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B3E7D push eax
    W32(c.fs_base, c.esp);  // 006B3E7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006B3E85 push ecx
    Push(c, c.ebx);  // 006B3E86 push ebx
    Push(c, c.ebp);  // 006B3E87 push ebp
    Push(c, c.esi);  // 006B3E88 push esi
    c.esi = R32(c.esp + 0x20u);  // 006B3E89 mov esi, [esp+0x20]
    Push(c, c.edi);  // 006B3E8D push edi
    Push(c, 0x831F60u);  // 006B3E8E push 0x831F60
    Push(c, c.ecx);  // 006B3E93 push ecx
    c.eax = c.esp;  // 006B3E94 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B3E96 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B3E9A mov [eax], esi
    CallAt(c, 0x0011D930, 0x006B3EA1);  // 006B3E9C call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006B3EA1 add esp, 0x08
    Push(c, 0x815AECu);  // 006B3EA4 push 0x815AEC
    c.ecx = c.esp + 0x28u;  // 006B3EA9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006B3EB2);  // 006B3EAD call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 006B3EB2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006B3EB6 push eax
    Push(c, c.esi);  // 006B3EB7 push esi
    W32(c.esp + 0x24u, 0x0u);  // 006B3EB8 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225F0u), 0x006B3EC6);  // 006B3EC0 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006B3EC6 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006B3EC9 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006B3ECD mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B3EDA);  // 006B3ED5 call 0x0011D640
    c.ebp = R32(0x8CAD60u);  // 006B3EDA mov ebp, [0x008CAD60]
    Push(c, 0xCu);  // 006B3EE0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B3EE8);  // 006B3EE2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B3EE8 add esp, 0x04
    if (c.eax != 0) {  // 006B3EED jz 0x006B3F01
        W32(c.eax, 0x7F5BA0u);  // 006B3EEF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A8AF0u);  // 006B3EF5 mov dword ptr [eax+0x04], 0x6A8AF0
        W32(c.eax + 0x8u, c.esi);  // 006B3EFC mov [eax+0x08], esi
        goto loc_006B3F03;  // 006B3EFF jmp 0x006B3F03
    }
    c.eax = 0u;  // 006B3F01 xor eax, eax
loc_006B3F03:
    Push(c, 0x0u);  // 006B3F03 push 0x00
    Push(c, c.eax);  // 006B3F05 push eax
    Push(c, c.esi);  // 006B3F06 push esi
    Push(c, 0x0u);  // 006B3F07 push 0x00
    Push(c, 0x0u);  // 006B3F09 push 0x00
    Push(c, 0x0u);  // 006B3F0B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B3F13);  // 006B3F0D call [0x0092216C]
    Push(c, 0xCu);  // 006B3F13 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B3F1B);  // 006B3F15 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006B3F1B add esp, 0x1C
    if (c.eax != 0) {  // 006B3F20 jz 0x006B3F34
        W32(c.eax, 0x7F5BA0u);  // 006B3F22 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x696F60u);  // 006B3F28 mov dword ptr [eax+0x04], 0x696F60
        W32(c.eax + 0x8u, c.esi);  // 006B3F2F mov [eax+0x08], esi
        goto loc_006B3F36;  // 006B3F32 jmp 0x006B3F36
    }
    c.eax = 0u;  // 006B3F34 xor eax, eax
loc_006B3F36:
    Push(c, 0x0u);  // 006B3F36 push 0x00
    Push(c, c.eax);  // 006B3F38 push eax
    Push(c, c.esi);  // 006B3F39 push esi
    Push(c, 0x0u);  // 006B3F3A push 0x00
    Push(c, 0x0u);  // 006B3F3C push 0x00
    Push(c, 0x0u);  // 006B3F3E push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B3F46);  // 006B3F40 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B3F46 add esp, 0x18
    c.edi = 0x199A4u;  // 006B3F49 mov edi, 0x199A4
    c.ebx = 0xADC1542Du;  // 006B3F4E mov ebx, 0xADC1542D
loc_006B3F53:
    c.ecx = R32(0x8CAD54u);  // 006B3F53 mov ecx, [0x008CAD54]
    Push(c, 0x1u);  // 006B3F59 push 0x01
    Push(c, 0x3F800000u);  // 006B3F5B push 0x3F800000
    Push(c, 0x3F800000u);  // 006B3F60 push 0x3F800000
    Push(c, 0x3F800000u);  // 006B3F65 push 0x3F800000
    Push(c, c.ecx);  // 006B3F6A push ecx
    Push(c, c.ebp);  // 006B3F6B push ebp
    Push(c, 0xADC1542Du);  // 006B3F6C push 0xADC1542D
    Push(c, c.esi);  // 006B3F71 push esi
    CallAt(c, R32(0x9225E4u), 0x006B3F78);  // 006B3F72 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 006B3F78 add esp, 0x1C
    c.eax = c.esp;  // 006B3F7B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B3F7D mov [esp+0x28], esp
    Push(c, c.ecx);  // 006B3F81 push ecx
    W32(c.eax, 0x0u);  // 006B3F82 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006B3F88 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B3F8A mov [esp+0x2C], esp
    Push(c, c.edi);  // 006B3F8E push edi
    Push(c, c.ebx);  // 006B3F8F push ebx
    Push(c, c.ecx);  // 006B3F90 push ecx
    W32(c.eax, 0x0u);  // 006B3F91 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006B3F97 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B3F99 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 006B3F9D mov [eax], esi
    CallAt(c, 0x0011E650, 0x006B3FA4);  // 006B3F9F call 0x0011E650
    c.esp = c.esp + 0x14u;  // 006B3FA4 add esp, 0x14
    goto loc_006B3F53;  // 006B3FA7 jmp 0x006B3F53
}

// BroLvl_omaha_beach_RunOn_6C0980 (006C0980): calls BroLvl_omaha_beach_PlayShellIncoming, BroLvl_omaha_beach_DebugMortars; the script interface's 0x922B20, 0x922428
void BroLvl_omaha_beach_RunOn_6C0980(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 006C0980 sub esp, 0x18
    c.eax = R32(0x922EBCu);  // 006C0983 mov eax, [0x00922EBC]
    Push(c, c.esi);  // 006C0988 push esi
    c.esi = R32(c.esp + 0x20u);  // 006C0989 mov esi, [esp+0x20]
    Push(c, c.eax);  // 006C098D push eax
    Push(c, c.ecx);  // 006C098E push ecx
    c.eax = c.esp;  // 006C098F mov eax, esp
    W32(c.eax, c.esi);  // 006C0991 mov [eax], esi
    CallAt(c, 0x0069D010, 0x006C0998);  // 006C0993 call 0x0069D010
    c.ecx = R32(c.esp + 0x2Cu);  // 006C0998 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EACu));  // 006C099C movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 006C09A4 add esp, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 006C09A7 mov [esp+0x20], ecx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 006C09AB movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006C09B4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006C09B8 jp 0x006C09C8
        LoadSS(c, 1, R32(0x83ED04u));  // 006C09BA movss xmm1, dword ptr [0x0083ED04]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006C09C2 movss [esp+0x24], xmm1
    }
    c.edx = R32(c.esp + 0x28u);  // 006C09C8 mov edx, [esp+0x28]
    W32(c.esp + 0x20u, c.edx);  // 006C09CC mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 006C09D0 movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006C09D9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006C09DD jp 0x006C09ED
        LoadSS(c, 1, R32(0x83F11Cu));  // 006C09DF movss xmm1, dword ptr [0x0083F11C]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006C09E7 movss [esp+0x28], xmm1
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006C09ED mov eax, [esp+0x2C]
    W32(c.esp + 0x20u, c.eax);  // 006C09F1 mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 006C09F5 movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006C09FE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006C0A02 jp 0x006C0A12
        LoadSS(c, 0, R32(0x83EBC4u));  // 006C0A04 movss xmm0, dword ptr [0x0083EBC4]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006C0A0C movss [esp+0x2C], xmm0
    }
    c.ecx = c.esp + 0x10u;  // 006C0A12 lea ecx, [esp+0x10]
    Push(c, c.esi);  // 006C0A16 push esi
    Push(c, c.ecx);  // 006C0A17 push ecx
    CallAt(c, R32(0x922B20u), 0x006C0A1E);  // 006C0A18 call [0x00922B20]
    c.edx = R32(c.eax);  // 006C0A1E mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 006C0A20 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006C0A24 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 006C0A27 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 006C0A2B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x34u);  // 006C0A2E mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x30u);  // 006C0A32 mov ecx, [esp+0x30]
    Push(c, c.eax);  // 006C0A36 push eax
    W32(c.esp + 0x18u, c.edx);  // 006C0A37 mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x30u);  // 006C0A3B mov edx, [esp+0x30]
    Push(c, c.ecx);  // 006C0A3F push ecx
    Push(c, c.edx);  // 006C0A40 push edx
    c.eax = c.esp + 0x18u;  // 006C0A41 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C0A45 push eax
    CallAt(c, R32(0x922428u), 0x006C0A4C);  // 006C0A46 call [0x00922428]
    c.ecx = c.esp + 0x28u;  // 006C0A4C lea ecx, [esp+0x28]
    Push(c, c.esi);  // 006C0A50 push esi
    Push(c, c.ecx);  // 006C0A51 push ecx
    CallAt(c, R32(0x922B20u), 0x006C0A58);  // 006C0A52 call [0x00922B20]
    c.edx = R32(c.esp + 0x5Cu);  // 006C0A58 mov edx, [esp+0x5C]
    c.ecx = R32(c.esp + 0x58u);  // 006C0A5C mov ecx, [esp+0x58]
    c.esp = c.esp + 0x20u;  // 006C0A60 add esp, 0x20
    Push(c, c.edx);  // 006C0A63 push edx
    c.edx = R32(c.esp + 0x38u);  // 006C0A64 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 006C0A68 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 006C0A69 mov ecx, [esp+0x38]
    Push(c, c.edx);  // 006C0A6D push edx
    Push(c, c.ecx);  // 006C0A6E push ecx
    c.ecx = R32(c.eax);  // 006C0A6F mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 006C0A71 sub esp, 0x0C
    c.edx = c.esp;  // 006C0A74 mov edx, esp
    W32(c.edx, c.ecx);  // 006C0A76 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006C0A78 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C0A7B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006C0A7E mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006C0A81 push ecx
    W32(c.edx + 0x8u, c.eax);  // 006C0A82 mov [edx+0x08], eax
    c.eax = c.esp;  // 006C0A85 mov eax, esp
    W32(c.eax, c.esi);  // 006C0A87 mov [eax], esi
    CallAt(c, 0x006BDFB0, 0x006C0A8E);  // 006C0A89 call 0x006BDFB0
    c.esp = c.esp + 0x20u;  // 006C0A8E add esp, 0x20
    c.esi = Pop(c);  // 006C0A91 pop esi
    c.esp = c.esp + 0x18u;  // 006C0A92 add esp, 0x18
    return Ret(c);  // 006C0A95 ret
}

// BroLvl_omaha_beach_GunCrewEjecterLoaderPasser_Wait_6C1450 (006C1450): a piece of BroLvl_omaha_beach_GunCrewEjecterLoaderPasser (+0x9B0); the texts OMA_Shore_Impact; calls Scr_Wait, Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE, ScriptString_FromText, ScriptString_Release; the script interface's 0x922214, 0x922B20, 0x922268, 0x9221DC; an SEH frame
void BroLvl_omaha_beach_GunCrewEjecterLoaderPasser_Wait_6C1450(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006C1450 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C1456 push 0xFFFFFFFF
    Push(c, 0x35E841u);  // 006C1458 push 0x35E841
    Push(c, c.eax);  // 006C145D push eax
    W32(c.fs_base, c.esp);  // 006C145E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006C1465 sub esp, 0x38
    Push(c, c.esi);  // 006C1468 push esi
    Push(c, c.edi);  // 006C1469 push edi
    c.edi = R32(c.esp + 0x58u);  // 006C146A mov edi, [esp+0x58]
    Push(c, c.edi);  // 006C146E push edi
    CallAt(c, R32(0x922214u), 0x006C1475);  // 006C146F call [0x00922214]
    c.esi = R32(c.esp + 0x58u);  // 006C1475 mov esi, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 006C1479 add esp, 0x04
    if (c.eax != 0) {  // 006C147E jz 0x006C1511
        c.eax = c.esp + 0x28u;  // 006C1484 lea eax, [esp+0x28]
        Push(c, c.edi);  // 006C1488 push edi
        Push(c, c.eax);  // 006C1489 push eax
        CallAt(c, R32(0x922B20u), 0x006C1490);  // 006C148A call [0x00922B20]
        c.ecx = R32(c.eax);  // 006C1490 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 006C1492 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 006C1496 mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 006C1499 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 006C149D mov eax, [eax+0x08]
        c.ecx = c.esp + 0x3Cu;  // 006C14A0 lea ecx, [esp+0x3C]
        Push(c, c.esi);  // 006C14A4 push esi
        Push(c, c.ecx);  // 006C14A5 push ecx
        W32(c.esp + 0x28u, c.eax);  // 006C14A6 mov [esp+0x28], eax
        CallAt(c, R32(0x922B20u), 0x006C14B0);  // 006C14AA call [0x00922B20]
        c.edx = R32(c.eax);  // 006C14B0 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 006C14B2 mov [esp+0x2C], edx
        c.ecx = R32(c.eax + 0x4u);  // 006C14B6 mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.ecx);  // 006C14B9 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x8u);  // 006C14BD mov edx, [eax+0x08]
        c.eax = c.esp + 0x20u;  // 006C14C0 lea eax, [esp+0x20]
        Push(c, c.eax);  // 006C14C4 push eax
        c.ecx = c.esp + 0x30u;  // 006C14C5 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006C14C9 push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 006C14CA mov [esp+0x3C], edx
        CallAt(c, R32(0x922268u), 0x006C14D4);  // 006C14CE call [0x00922268]
        FstpF(c, c.esp + 0x6Cu);  // 006C14D4 fstp [esp+0x6C]
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 006C14D8 movss xmm0, dword ptr [esp+0x6C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED50u));  // 006C14DE mulss xmm0, [0x0083ED50]
        c.esp = c.esp + 0x18u;  // 006C14E6 add esp, 0x18
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006C14F0 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 006C14F4 cvttss2si eax, xmm0
        if (!EvenParity(ua & ub)) {  // 006C14F8 jp 0x006C14FF
            c.eax = R32(0x922EC0u);  // 006C14FA mov eax, [0x00922EC0]
        }
        Push(c, c.ecx);  // 006C14FF push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1500 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 006C1504 movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x006C150E);  // 006C1509 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006C150E add esp, 0x04
    }
    c.edx = R32(0x922EB4u);  // 006C1511 mov edx, [0x00922EB4]
    c.eax = c.esp + 0x8u;  // 006C1517 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006C151B push eax
    Push(c, 0x922EA4u);  // 006C151C push 0x922EA4
    Push(c, 0x922EA4u);  // 006C1521 push 0x922EA4
    Push(c, 0x922EA4u);  // 006C1526 push 0x922EA4
    Push(c, 0x922EA4u);  // 006C152B push 0x922EA4
    Push(c, 0x922EA4u);  // 006C1530 push 0x922EA4
    Push(c, 0x922EA4u);  // 006C1535 push 0x922EA4
    Push(c, c.ecx);  // 006C153A push ecx
    c.eax = c.esp;  // 006C153B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006C153D mov [esp+0x2C], esp
    Push(c, 0x6C0980u);  // 006C1541 push 0x6C0980
    Push(c, 0x0u);  // 006C1546 push 0x00
    Push(c, 0x0u);  // 006C1548 push 0x00
    Push(c, 0x0u);  // 006C154A push 0x00
    Push(c, 0x0u);  // 006C154C push 0x00
    W32(c.esp + 0x3Cu, c.edx);  // 006C154E mov [esp+0x3C], edx
    W32(c.eax, c.esi);  // 006C1552 mov [eax], esi
    CallAt(c, 0x0045AE40, 0x006C1559);  // 006C1554 call 0x0045AE40
    c.esp = c.esp + 0x34u;  // 006C1559 add esp, 0x34
    Push(c, 0x818BD0u);  // 006C155C push 0x818BD0
    c.ecx = c.esp + 0x58u;  // 006C1561 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x006C156A);  // 006C1565 call 0x0011EB50
    Push(c, 0x0u);  // 006C156A push 0x00
    Push(c, 0x0u);  // 006C156C push 0x00
    Push(c, 0x0u);  // 006C156E push 0x00
    c.ecx = c.esp + 0x60u;  // 006C1570 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006C1574 push ecx
    Push(c, c.esi);  // 006C1575 push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 006C1576 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221DCu), 0x006C1584);  // 006C157E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C1584 add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 006C1587 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006C158B mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C1598);  // 006C1593 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 006C1598 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006C159C pop edi
    W32(c.fs_base, c.ecx);  // 006C159D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C15A4 pop esi
    c.esp = c.esp + 0x44u;  // 006C15A5 add esp, 0x44
    return Ret(c);  // 006C15A8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069B470) { decomp::BroLvl_omaha_beach_CheckStance_WaitNotifyLoop_69B470(ctx); }
DECOMP_FUNC(0069B600) { decomp::BroLvl_omaha_beach_Event10RadioCall_WaitNotify_69B600(ctx); }
DECOMP_FUNC(0069B910) { decomp::BroLvl_omaha_beach_GuySaved_WaitNotify_69B910(ctx); }
DECOMP_FUNC(0069C760) { decomp::BroLvl_omaha_beach_Wait_69C760(ctx); }
DECOMP_FUNC(006B3E70) { decomp::BroLvl_omaha_beach_RunOnLoop_6B3E70(ctx); }
DECOMP_FUNC(006C0980) { decomp::BroLvl_omaha_beach_RunOn_6C0980(ctx); }
DECOMP_FUNC(006C1450) { decomp::BroLvl_omaha_beach_GunCrewEjecterLoaderPasser_Wait_6C1450(ctx); }
