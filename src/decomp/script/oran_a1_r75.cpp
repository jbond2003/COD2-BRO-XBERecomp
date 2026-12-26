// script / ORAN mission section, agent 1 round 75: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_WaitTill_4675D0 (004675D0): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame
void BroLvl_oran_WaitTill_4675D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004675D0 push 0xFFFFFFFF
    Push(c, 0x33F330u);  // 004675D2 push 0x33F330
    c.eax = R32(c.fs_base);  // 004675D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004675DD push eax
    W32(c.fs_base, c.esp);  // 004675DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004675E5 sub esp, 0x08
    Push(c, c.esi);  // 004675E8 push esi
    Push(c, 0x83AB88u);  // 004675E9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 004675EE lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 004675F2 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x004675FF);  // 004675FA call 0x0011EB50
    Push(c, 0x0u);  // 004675FF push 0x00
    c.eax = c.esp + 0x24u;  // 00467601 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00467605 push eax
    c.ecx = c.esp + 0xCu;  // 00467606 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046760A push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0046760B mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9222F0u), 0x00467616);  // 00467610 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00467616 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00467619 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0046761D mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0046761F mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00467629);  // 00467624 call 0x0011D640
    Push(c, 0x0u);  // 00467629 push 0x00
    Push(c, 0x0u);  // 0046762B push 0x00
    Push(c, 0x75C3B1BCu);  // 0046762D push 0x75C3B1BC
    c.edx = c.esp + 0x38u;  // 00467632 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00467636 push edx
    Push(c, c.esi);  // 00467637 push esi
    CallAt(c, R32(0x9221DCu), 0x0046763E);  // 00467638 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046763E add esp, 0x14
    c.eax = 0x75C3B1BCu;  // 00467641 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 00467646 push eax
    Push(c, c.ecx);  // 00467647 push ecx
    c.eax = c.esp;  // 00467648 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046764A mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0046764E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00467655);  // 00467650 call 0x0011E570
    Push(c, 0x3F800000u);  // 00467655 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0046765F);  // 0046765A call 0x0011E4F0
    Push(c, c.esi);  // 0046765F push esi
    CallAt(c, R32(0x922540u), 0x00467666);  // 00467660 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00467666 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 00467669 lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046766D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046767A);  // 00467675 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0046767A mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0046767E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00467685 pop esi
    c.esp = c.esp + 0x14u;  // 00467686 add esp, 0x14
    return Ret(c);  // 00467689 ret
}

// BroLvl_oran_GetFlakGuns_WaitTillLoop_46B070 (0046B070): a piece of BroLvl_oran_GetFlakGuns (+0x330); calls Scr_WaitTill, ScrField_h02d62a20_IsDefined; the script interface's 0x922188, 0x922B88, 0x922520, 0x922518; a loop
void BroLvl_oran_GetFlakGuns_WaitTillLoop_46B070(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0046B070 push ebx
    Push(c, c.esi);  // 0046B071 push esi
    c.esi = R32(c.esp + 0xCu);  // 0046B072 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0046B076 push edi
    Push(c, 0x23AB74C3u);  // 0046B077 push 0x23AB74C3
    Push(c, c.esi);  // 0046B07C push esi
    CallAt(c, R32(0x922188u), 0x0046B083);  // 0046B07D call [0x00922188]
    Push(c, c.esi);  // 0046B083 push esi
    CallAt(c, R32(0x922B88u), 0x0046B08A);  // 0046B084 call [0x00922B88]
    c.ecx = 0u;  // 0046B08A xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 0046B08C add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0046B091 setnle cl
    c.eax = c.ecx;  // 0046B094 mov eax, ecx
    if (c.eax == 0) goto loc_0046B108;  // 0046B098 jz 0x0046B108
    c.edi = 0x2BB9C75u;  // 0046B09A mov edi, 0x2BB9C75
    c.ebx = 0x6730AE8u;  // 0046B09F mov ebx, 0x6730AE8
loc_0046B0A4:
    c.eax = R32(0x921D04u);  // 0046B0A4 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046B0AB jz 0x0046B0B2
        c.ecx = c.eax + 0x4u;  // 0046B0AD lea ecx, [eax+0x04]
        goto loc_0046B0B4;  // 0046B0B0 jmp 0x0046B0B4
    }
    c.ecx = 0u;  // 0046B0B2 xor ecx, ecx
loc_0046B0B4:
    c.edx = R32(c.ecx);  // 0046B0B4 mov edx, [ecx]
    Push(c, c.edi);  // 0046B0B6 push edi
    Push(c, c.ecx);  // 0046B0B7 push ecx
    c.eax = c.esp;  // 0046B0B8 mov eax, esp
    W32(c.eax, c.edx);  // 0046B0BA mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046B0C1);  // 0046B0BC call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0046B0C1 add esp, 0x04
    c.eax = c.esp;  // 0046B0C4 mov eax, esp
    W32(c.eax, c.esi);  // 0046B0C6 mov [eax], esi
    c.eax = c.esp + 0x14u;  // 0046B0C8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0046B0CC push eax
    CallAt(c, 0x00191380, 0x0046B0D2);  // 0046B0CD call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046B0D2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0046B0D4 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, 0x0u);  // 0046B0D9 push 0x00
    Push(c, c.esi);  // 0046B0DB push esi
    if (ua != 0) {  // 0046B0DC jz 0x0046B0E6
        CallAt(c, R32(0x922520u), 0x0046B0E4);  // 0046B0DE call [0x00922520]
        goto loc_0046B0EC;  // 0046B0E4 jmp 0x0046B0EC
    }
    CallAt(c, R32(0x922518u), 0x0046B0EC);  // 0046B0E6 call [0x00922518]
loc_0046B0EC:
    c.esp = c.esp + 0x8u;  // 0046B0EC add esp, 0x08
    Push(c, c.ebx);  // 0046B0EF push ebx
    Push(c, c.ecx);  // 0046B0F0 push ecx
    c.ecx = c.esp;  // 0046B0F1 mov ecx, esp
    W32(c.ecx, c.eax);  // 0046B0F3 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0046B0FA);  // 0046B0F5 call 0x0011E570
    Push(c, c.esi);  // 0046B0FA push esi
    CallAt(c, R32(0x922B88u), 0x0046B101);  // 0046B0FB call [0x00922B88]
    c.esp = c.esp + 0xCu;  // 0046B101 add esp, 0x0C
    if (int32_t(c.eax) > 0) goto loc_0046B0A4;  // 0046B106 jnle 0x0046B0A4
loc_0046B108:
    c.edi = Pop(c);  // 0046B108 pop edi
    c.esi = Pop(c);  // 0046B109 pop esi
    c.ebx = Pop(c);  // 0046B10A pop ebx
    return Ret(c);  // 0046B10B ret
}

// BroLvl_oran_WaitTill_46D570 (0046D570): a piece of FUN_0046d3e0 (+0x190); the texts trigger_event4_hanger1_player_in_hanger; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release; the script interface's 0x922188, 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_oran_WaitTill_46D570(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0046D570 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046D576 push 0xFFFFFFFF
    Push(c, 0x33F795u);  // 0046D578 push 0x33F795
    Push(c, c.eax);  // 0046D57D push eax
    c.eax = R32(0x921D04u);  // 0046D57E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0046D583 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046D58A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0046D58F push esi
    if (ua != 0) {  // 0046D590 jz 0x0046D597
        c.eax = c.eax + 0x4u;  // 0046D592 add eax, 0x04
        goto loc_0046D599;  // 0046D595 jmp 0x0046D599
    }
    c.eax = 0u;  // 0046D597 xor eax, eax
loc_0046D599:
    c.eax = R32(c.eax);  // 0046D599 mov eax, [eax]
    Push(c, 0xF2D8ACE7u);  // 0046D59B push 0xF2D8ACE7
    Push(c, c.eax);  // 0046D5A0 push eax
    CallAt(c, R32(0x922188u), 0x0046D5A7);  // 0046D5A1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046D5A7 add esp, 0x08
    Push(c, 0x7F9308u);  // 0046D5AA push 0x7F9308
    c.ecx = c.esp + 0x8u;  // 0046D5AF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046D5B8);  // 0046D5B3 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0046D5B8 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046D5BD push eax
    Push(c, c.ecx);  // 0046D5BE push ecx
    W32(c.esp + 0x10u, c.esp);  // 0046D5BF mov [esp+0x10], esp
    c.esi = c.esp;  // 0046D5C3 mov esi, esp
    Push(c, 0x0u);  // 0046D5C5 push 0x00
    Push(c, 0x0u);  // 0046D5C7 push 0x00
    Push(c, 0x0u);  // 0046D5C9 push 0x00
    c.eax = c.esp + 0x18u;  // 0046D5CB lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046D5CF push 0xD786B4C
    Push(c, c.eax);  // 0046D5D4 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0046D5D5 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046D5E3);  // 0046D5DD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046D5E3 add esp, 0x14
    W32(c.esi, c.eax);  // 0046D5E6 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0046D5ED);  // 0046D5E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046D5ED add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0046D5F0 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046D5F4 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046D601);  // 0046D5FC call 0x0011D640
    c.eax = R32(0x921D04u);  // 0046D601 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046D608 jz 0x0046D60F
        c.eax = c.eax + 0x4u;  // 0046D60A add eax, 0x04
        goto loc_0046D611;  // 0046D60D jmp 0x0046D611
    }
    c.eax = 0u;  // 0046D60F xor eax, eax
loc_0046D611:
    c.ecx = R32(c.eax);  // 0046D611 mov ecx, [eax]
    Push(c, 0xF2D8ACE7u);  // 0046D613 push 0xF2D8ACE7
    Push(c, c.ecx);  // 0046D618 push ecx
    CallAt(c, R32(0x9221A4u), 0x0046D61F);  // 0046D619 call [0x009221A4]
    c.ecx = R32(c.esp + 0x14u);  // 0046D61F mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0046D623 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0046D626 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046D62D pop esi
    c.esp = c.esp + 0x14u;  // 0046D62E add esp, 0x14
    return Ret(c);  // 0046D631 ret
}

// BroLvl_oran_WaitTill_4716F0 (004716F0): the texts M3_Start_Moving; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, BroLvl_oran_CallString3B8_7F9198, Scr_Wait; the script interface's 0x922890, 0x922570, 0x9221DC, 0x922894, 0x922574; an SEH frame
void BroLvl_oran_WaitTill_4716F0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004716F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004716F6 push 0xFFFFFFFF
    Push(c, 0x33FD23u);  // 004716F8 push 0x33FD23
    Push(c, c.eax);  // 004716FD push eax
    W32(c.fs_base, c.esp);  // 004716FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00471705 sub esp, 0x08
    Push(c, c.esi);  // 00471708 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00471709 mov esi, [esp+0x1C]
    Push(c, 0x40A00000u);  // 0047170D push 0x40A00000
    Push(c, 0x0u);  // 00471712 push 0x00
    Push(c, c.esi);  // 00471714 push esi
    CallAt(c, R32(0x922890u), 0x0047171B);  // 00471715 call [0x00922890]
    Push(c, c.esi);  // 0047171B push esi
    CallAt(c, R32(0x922570u), 0x00471722);  // 0047171C call [0x00922570]
    c.eax = R32(0x921D04u);  // 00471722 mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 00471727 add esp, 0x10
    if (c.eax != 0) {  // 0047172C jz 0x00471733
        c.ecx = c.eax + 0x4u;  // 0047172E lea ecx, [eax+0x04]
        goto loc_00471735;  // 00471731 jmp 0x00471735
    }
    c.ecx = 0u;  // 00471733 xor ecx, ecx
loc_00471735:
    c.eax = 0x80FD56D5u;  // 00471735 mov eax, 0x80FD56D5
    Push(c, c.eax);  // 0047173A push eax
    Push(c, c.ecx);  // 0047173B push ecx
    c.ecx = R32(c.ecx);  // 0047173C mov ecx, [ecx]
    c.eax = c.esp;  // 0047173E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00471740 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00471744 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0047174B);  // 00471746 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0047174B add esp, 0x08
    Push(c, 0x7F97CCu);  // 0047174E push 0x7F97CC
    c.ecx = c.esp + 0x8u;  // 00471753 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0047175C);  // 00471757 call 0x0011EB50
    Push(c, 0x0u);  // 0047175C push 0x00
    Push(c, 0x0u);  // 0047175E push 0x00
    Push(c, 0x0u);  // 00471760 push 0x00
    c.edx = c.esp + 0x10u;  // 00471762 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00471766 push edx
    Push(c, c.esi);  // 00471767 push esi
    W32(c.esp + 0x28u, 0x0u);  // 00471768 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x00471776);  // 00471770 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00471776 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00471779 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0047177D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047178A);  // 00471785 call 0x0011D640
    CallAt(c, 0x0046C020, 0x0047178F);  // 0047178A call 0x0046C020
    Push(c, 0x3F000000u);  // 0047178F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00471799);  // 00471794 call 0x0011E4F0
    Push(c, 0x41200000u);  // 00471799 push 0x41200000
    Push(c, c.esi);  // 0047179E push esi
    CallAt(c, R32(0x922894u), 0x004717A5);  // 0047179F call [0x00922894]
    Push(c, c.esi);  // 004717A5 push esi
    CallAt(c, R32(0x922574u), 0x004717AC);  // 004717A6 call [0x00922574]
    c.ecx = R32(c.esp + 0x1Cu);  // 004717AC mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 004717B0 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 004717B3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004717BA pop esi
    c.esp = c.esp + 0x14u;  // 004717BB add esp, 0x14
    return Ret(c);  // 004717BE ret
}

// BroLvl_oran_WaitTill_472540 (00472540): a piece of FUN_004724c0 (+0x80); calls Scr_AddThreadImport, Scr_WaitTill, Scr_Wait; the script interface's 0x922688, 0x9223A0, 0x922D14, 0x922CFC
void BroLvl_oran_WaitTill_472540(X86Context& c) {
    c.eax = R32(0x921D04u);  // 00472540 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x850u);  // 00472545 mov eax, [eax+0x850]
    Push(c, c.esi);  // 0047254B push esi
    c.esi = R32(c.esp + 0x8u);  // 0047254C mov esi, [esp+0x08]
    if (c.esi == c.eax) {  // 00472552 jnz 0x0047256E
        Push(c, c.ecx);  // 00472554 push ecx
        c.eax = c.esp;  // 00472555 mov eax, esp
        Push(c, 0x46E770u);  // 00472557 push 0x46E770
        Push(c, 0x0u);  // 0047255C push 0x00
        Push(c, 0x0u);  // 0047255E push 0x00
        Push(c, 0x0u);  // 00472560 push 0x00
        Push(c, 0x0u);  // 00472562 push 0x00
        W32(c.eax, c.esi);  // 00472564 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0047256B);  // 00472566 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0047256B add esp, 0x18
    }
    c.ecx = c.esp + 0xCu;  // 0047256E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00472572 push ecx
    Push(c, c.esi);  // 00472573 push esi
    CallAt(c, R32(0x922688u), 0x0047257A);  // 00472574 call [0x00922688]
    c.eax = R32(0x921D04u);  // 0047257A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0047257F add esp, 0x08
    if (c.eax != 0) {  // 00472584 jz 0x0047258B
        c.ecx = c.eax + 0x4u;  // 00472586 lea ecx, [eax+0x04]
        goto loc_0047258D;  // 00472589 jmp 0x0047258D
    }
    c.ecx = 0u;  // 0047258B xor ecx, ecx
loc_0047258D:
    c.edx = R32(c.ecx);  // 0047258D mov edx, [ecx]
    c.eax = 0xA338A980u;  // 0047258F mov eax, 0xA338A980
    Push(c, c.eax);  // 00472594 push eax
    Push(c, c.ecx);  // 00472595 push ecx
    c.eax = c.esp;  // 00472596 mov eax, esp
    W32(c.eax, c.edx);  // 00472598 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0047259F);  // 0047259A call 0x0011E570
    Push(c, 0x3F800000u);  // 0047259F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004725A9);  // 004725A4 call 0x0011E4F0
    Push(c, 0x0u);  // 004725A9 push 0x00
    Push(c, 0x0u);  // 004725AB push 0x00
    Push(c, 0x0u);  // 004725AD push 0x00
    Push(c, c.esi);  // 004725AF push esi
    CallAt(c, R32(0x9223A0u), 0x004725B6);  // 004725B0 call [0x009223A0]
    Push(c, 0x0u);  // 004725B6 push 0x00
    Push(c, c.esi);  // 004725B8 push esi
    CallAt(c, R32(0x922D14u), 0x004725BF);  // 004725B9 call [0x00922D14]
    Push(c, 0x41800000u);  // 004725BF push 0x41800000
    Push(c, c.esi);  // 004725C4 push esi
    CallAt(c, R32(0x922CFCu), 0x004725CB);  // 004725C5 call [0x00922CFC]
    c.esp = c.esp + 0x2Cu;  // 004725CB add esp, 0x2C
    c.esi = Pop(c);  // 004725CE pop esi
    return Ret(c);  // 004725CF ret
}

// BroLvl_oran_WaitLoop_472860 (00472860): calls ScrField_Default_DBCF23C0, Scr_AddThreadImport, Scr_Wait; the script interface's 0x922188, 0x922230, 0x9221A4; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_472860(X86Context& c) {
    Push(c, c.esi);  // 00472860 push esi
    c.esi = R32(c.esp + 0x8u);  // 00472861 mov esi, [esp+0x08]
    Push(c, 0xD379F522u);  // 00472865 push 0xD379F522
    Push(c, c.esi);  // 0047286A push esi
    CallAt(c, R32(0x922188u), 0x00472871);  // 0047286B call [0x00922188]
    Push(c, 0x6730AE8u);  // 00472871 push 0x6730AE8
    Push(c, c.esi);  // 00472876 push esi
    CallAt(c, R32(0x922188u), 0x0047287D);  // 00472877 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0047287D add esp, 0x10
loc_00472880:
    Push(c, c.ecx);  // 00472880 push ecx
    c.eax = c.esp;  // 00472881 mov eax, esp
    W32(c.eax, c.esi);  // 00472883 mov [eax], esi
    CallAt(c, 0x0012D210, 0x0047288A);  // 00472885 call 0x0012D210
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0047288A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0047288C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00472891 jz 0x0047292C
        Push(c, c.ecx);  // 00472897 push ecx
        c.eax = c.esp;  // 00472898 mov eax, esp
        Push(c, 0x466B80u);  // 0047289A push 0x466B80
        Push(c, 0x0u);  // 0047289F push 0x00
        Push(c, 0x0u);  // 004728A1 push 0x00
        Push(c, 0x0u);  // 004728A3 push 0x00
        Push(c, 0x0u);  // 004728A5 push 0x00
        W32(c.eax, c.esi);  // 004728A7 mov [eax], esi
        CallAt(c, 0x0011A910, 0x004728AE);  // 004728A9 call 0x0011A910
        x87_push(c, double(F(0x8C6278u)));  // 004728AE fld [0x008C6278]
        { uint32_t ea = (uint32_t)(0x8C6274u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004728B4 fsub [0x008C6274]
        FstpF(c, c.esp + 0x20u);  // 004728BA fstp [esp+0x20]
        c.eax = R32(c.esp + 0x20u);  // 004728BE mov eax, [esp+0x20]
        Push(c, c.eax);  // 004728C2 push eax
        CallAt(c, R32(0x922230u), 0x004728C9);  // 004728C3 call [0x00922230]
        c.ecx = R32(0x8C6274u);  // 004728C9 mov ecx, [0x008C6274]
        W32(c.esp + 0x24u, c.ecx);  // 004728CF mov [esp+0x24], ecx
        x87_push(c, double(F(c.esp + 0x24u)));  // 004728D3 fld [esp+0x24]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 004728D7 fadd st0, st1
        c.esp = c.esp + 0x18u;  // 004728D9 add esp, 0x18
        FstpF(c, c.esp);  // 004728DC fstp [esp]
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004728DF fstp st0
        CallAt(c, 0x0011E4F0, 0x004728E6);  // 004728E1 call 0x0011E4F0
        Push(c, 0xB8155170u);  // 004728E6 push 0xB8155170
        Push(c, c.esi);  // 004728EB push esi
        CallAt(c, R32(0x9221A4u), 0x004728F2);  // 004728EC call [0x009221A4]
        x87_push(c, double(F(0x8C6270u)));  // 004728F2 fld [0x008C6270]
        { uint32_t ea = (uint32_t)(0x8C626Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004728F8 fsub [0x008C626C]
        FstpF(c, c.esp + 0x14u);  // 004728FE fstp [esp+0x14]
        c.edx = R32(c.esp + 0x14u);  // 00472902 mov edx, [esp+0x14]
        Push(c, c.edx);  // 00472906 push edx
        CallAt(c, R32(0x922230u), 0x0047290D);  // 00472907 call [0x00922230]
        c.eax = R32(0x8C626Cu);  // 0047290D mov eax, [0x008C626C]
        W32(c.esp + 0x18u, c.eax);  // 00472912 mov [esp+0x18], eax
        x87_push(c, double(F(c.esp + 0x18u)));  // 00472916 fld [esp+0x18]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0047291A fadd st0, st1
        c.esp = c.esp + 0xCu;  // 0047291C add esp, 0x0C
        FstpF(c, c.esp);  // 0047291F fstp [esp]
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00472922 fstp st0
        CallAt(c, 0x0011E4F0, 0x00472929);  // 00472924 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00472929 add esp, 0x04
    }
    Push(c, 0x3D4CCCCDu);  // 0047292C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00472936);  // 00472931 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00472936 add esp, 0x04
    goto loc_00472880;  // 00472939 jmp 0x00472880
}

// BroLvl_oran_RunOn_473500 (00473500): calls DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_473500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00473500 push 0xFFFFFFFF
    Push(c, 0x33FEA4u);  // 00473502 push 0x33FEA4
    c.eax = R32(c.fs_base);  // 00473507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047350D push eax
    W32(c.fs_base, c.esp);  // 0047350E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00473515 sub esp, 0x0C
    Push(c, c.ebx);  // 00473518 push ebx
    Push(c, c.esi);  // 00473519 push esi
    c.ebx = 0u;  // 0047351A xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0047351C mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00473520 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00473524 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00473528 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 0047352C push 0x04
    Push(c, 0x1u);  // 0047352E push 0x01
    c.ecx = c.esp + 0x10u;  // 00473530 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00473534 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x0047353E);  // 00473539 call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 0047353E mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 00473542 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00473546 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 0047354A push ecx
    W32(c.eax, c.esi);  // 0047354B mov [eax], esi
    c.eax = c.esp;  // 0047354D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0047354F mov [esp+0x28], esp
    Push(c, c.ecx);  // 00473553 push ecx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00473554 mov byte ptr [eax], bl
    c.ecx = R32(0x922E84u);  // 00473556 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0047355C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047355E mov [esp+0x2C], esp
    Push(c, c.edx);  // 00473562 push edx
    Push(c, c.ecx);  // 00473563 push ecx
    W32(c.eax, c.ecx);  // 00473564 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 00473566 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0047356A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0047356C mov [esp+0x34], esp
    Push(c, c.eax);  // 00473570 push eax
    CallAt(c, 0x0011D5E0, 0x00473576);  // 00473571 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00473576 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047357A push ecx
    c.edx = c.esp + 0x1Cu;  // 0047357B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0047357F push edx
    Push(c, c.ecx);  // 00473580 push ecx
    c.eax = c.esp;  // 00473581 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00473583 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00473587 mov [eax], esi
    CallAt(c, 0x001784C0, 0x0047358E);  // 00473589 call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 0047358E mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00473592 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00473597 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 0047359B jz 0x004735A6
        Push(c, c.eax);  // 0047359D push eax
        CallAt(c, 0x002F5E10, 0x004735A3);  // 0047359E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004735A3 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 004735A6 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004735AA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004735B7);  // 004735B2 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004735B7 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 004735BB pop esi
    W32(c.fs_base, c.ecx);  // 004735BC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004735C3 pop ebx
    c.esp = c.esp + 0x18u;  // 004735C4 add esp, 0x18
    return Ret(c);  // 004735C7 ret
}

// BroLvl_oran_WaitTill_476280 (00476280): a piece of FUN_00476040 (+0x240); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188, 0x922540
void BroLvl_oran_WaitTill_476280(X86Context& c) {
    Push(c, c.esi);  // 00476280 push esi
    Push(c, c.edi);  // 00476281 push edi
    c.edi = R32(c.esp + 0xCu);  // 00476282 mov edi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 00476286 push 0x6730AE8
    Push(c, c.edi);  // 0047628B push edi
    CallAt(c, R32(0x922188u), 0x00476292);  // 0047628C call [0x00922188]
    Push(c, c.edi);  // 00476292 push edi
    CallAt(c, 0x0011DB20, 0x00476298);  // 00476293 call 0x0011DB20
    c.esi = c.eax;  // 00476298 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0047629A add esp, 0x0C
    if (c.esi == 0) {  // 0047629F jnz 0x004762A6
        c.esi = 0x922E94u;  // 004762A1 mov esi, 0x922E94
    }
    Push(c, 0xC4DEF844u);  // 004762A6 push 0xC4DEF844
    c.ecx = c.esi;  // 004762AB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004762B2);  // 004762AD call 0x0011DB70
    if (c.eax == 0) {  // 004762B4 jnz 0x004762D0
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004762B6 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004762BB mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004762BF mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004762C3 push ecx
        Push(c, 0xC4DEF844u);  // 004762C4 push 0xC4DEF844
        c.ecx = c.esi;  // 004762C9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004762D0);  // 004762CB call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 004762D0 mov byte ptr [eax], 0x01
    c.eax = 0x710AFFEFu;  // 004762D3 mov eax, 0x710AFFEF
    Push(c, c.eax);  // 004762D8 push eax
    Push(c, c.ecx);  // 004762D9 push ecx
    c.eax = c.esp;  // 004762DA mov eax, esp
    W32(c.eax, c.edi);  // 004762DC mov [eax], edi
    CallAt(c, 0x0011E570, 0x004762E3);  // 004762DE call 0x0011E570
    c.eax = R32(0x921D04u);  // 004762E3 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004762E8 add esp, 0x08
    if (c.eax != 0) {  // 004762ED jz 0x004762F4
        c.ecx = c.eax + 0x4u;  // 004762EF lea ecx, [eax+0x04]
        goto loc_004762F6;  // 004762F2 jmp 0x004762F6
    }
    c.ecx = 0u;  // 004762F4 xor ecx, ecx
loc_004762F6:
    c.edx = R32(c.ecx);  // 004762F6 mov edx, [ecx]
    Push(c, c.ecx);  // 004762F8 push ecx
    c.eax = c.esp;  // 004762F9 mov eax, esp
    Push(c, 0x4714D0u);  // 004762FB push 0x4714D0
    Push(c, 0x0u);  // 00476300 push 0x00
    Push(c, 0x0u);  // 00476302 push 0x00
    Push(c, 0x0u);  // 00476304 push 0x00
    Push(c, 0x0u);  // 00476306 push 0x00
    W32(c.eax, c.edx);  // 00476308 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0047630F);  // 0047630A call 0x0011A910
    Push(c, c.edi);  // 0047630F push edi
    CallAt(c, R32(0x922540u), 0x00476316);  // 00476310 call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 00476316 add esp, 0x1C
    c.edi = Pop(c);  // 00476319 pop edi
    c.esi = Pop(c);  // 0047631A pop esi
    return Ret(c);  // 0047631B ret
}

// BroLvl_oran_WaitTill_480920 (00480920): calls Scr_AddThreadImport, Scr_WaitTill
void BroLvl_oran_WaitTill_480920(X86Context& c) {
    c.eax = R32(0x921D04u);  // 00480920 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00480927 jz 0x0048092E
        c.ecx = c.eax + 0x4u;  // 00480929 lea ecx, [eax+0x04]
        goto loc_00480930;  // 0048092C jmp 0x00480930
    }
    c.ecx = 0u;  // 0048092E xor ecx, ecx
loc_00480930:
    Push(c, c.ecx);  // 00480930 push ecx
    c.ecx = R32(c.ecx);  // 00480931 mov ecx, [ecx]
    c.eax = c.esp;  // 00480933 mov eax, esp
    Push(c, 0x478550u);  // 00480935 push 0x478550
    Push(c, 0x0u);  // 0048093A push 0x00
    Push(c, 0x0u);  // 0048093C push 0x00
    Push(c, 0x0u);  // 0048093E push 0x00
    Push(c, 0x0u);  // 00480940 push 0x00
    W32(c.eax, c.ecx);  // 00480942 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00480949);  // 00480944 call 0x0011A910
    c.eax = R32(0x921D04u);  // 00480949 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048094E add esp, 0x18
    if (c.eax != 0) {  // 00480953 jz 0x0048095A
        c.ecx = c.eax + 0x4u;  // 00480955 lea ecx, [eax+0x04]
        goto loc_0048095C;  // 00480958 jmp 0x0048095C
    }
    c.ecx = 0u;  // 0048095A xor ecx, ecx
loc_0048095C:
    c.edx = R32(c.ecx);  // 0048095C mov edx, [ecx]
    Push(c, c.ecx);  // 0048095E push ecx
    c.eax = c.esp;  // 0048095F mov eax, esp
    Push(c, 0x46D570u);  // 00480961 push 0x46D570
    Push(c, 0x0u);  // 00480966 push 0x00
    Push(c, 0x0u);  // 00480968 push 0x00
    Push(c, 0x0u);  // 0048096A push 0x00
    Push(c, 0x0u);  // 0048096C push 0x00
    W32(c.eax, c.edx);  // 0048096E mov [eax], edx
    CallAt(c, 0x0011A910, 0x00480975);  // 00480970 call 0x0011A910
    c.eax = R32(0x921D04u);  // 00480975 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048097A add esp, 0x18
    if (c.eax != 0) {  // 0048097F jz 0x00480986
        c.eax = c.eax + 0x4u;  // 00480981 add eax, 0x04
        goto loc_00480988;  // 00480984 jmp 0x00480988
    }
    c.eax = 0u;  // 00480986 xor eax, eax
loc_00480988:
    c.eax = R32(c.eax);  // 00480988 mov eax, [eax]
    c.ecx = 0xF2D8ACE7u;  // 0048098A mov ecx, 0xF2D8ACE7
    Push(c, c.ecx);  // 0048098F push ecx
    Push(c, c.ecx);  // 00480990 push ecx
    c.ecx = c.esp;  // 00480991 mov ecx, esp
    W32(c.ecx, c.eax);  // 00480993 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0048099A);  // 00480995 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0048099A add esp, 0x08
    return Ret(c);  // 0048099D ret
}

// BroLvl_oran_Wait_489870 (00489870): a piece of FUN_004897f0 (+0x80); calls Scr_Wait, Scr_StartThread_ent_i_ORAN, ScrThread_StartFunctor168; the script interface's 0x92287C, 0x922880
void BroLvl_oran_Wait_489870(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0xCu);  // 00489870 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00489874 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00489878 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00489885 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 00489889 push esi
    if (EvenParity(ua & ub)) {  // 0048988A jnp 0x00489895
        Push(c, c.ecx);  // 0048988C push ecx
        CallAt(c, 0x0011E4F0, 0x00489892);  // 0048988D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00489892 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x8u);  // 00489895 mov esi, [esp+0x08]
    c.eax = c.esp + 0xCu;  // 00489899 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0048989D push eax
    Push(c, c.esi);  // 0048989E push esi
    CallAt(c, R32(0x92287Cu), 0x004898A5);  // 0048989F call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 004898A5 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004898A8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004898AC push ecx
    Push(c, c.ecx);  // 004898AD push ecx
    c.eax = c.esp;  // 004898AE mov eax, esp
    Push(c, 0x4853F0u);  // 004898B0 push 0x4853F0
    Push(c, 0x0u);  // 004898B5 push 0x00
    Push(c, 0x0u);  // 004898B7 push 0x00
    Push(c, 0x0u);  // 004898B9 push 0x00
    Push(c, 0x0u);  // 004898BB push 0x00
    W32(c.eax, c.esi);  // 004898BD mov [eax], esi
    CallAt(c, 0x004B04F0, 0x004898C4);  // 004898BF call 0x004B04F0
    Push(c, 0x3D4CCCCDu);  // 004898C4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004898CE);  // 004898C9 call 0x0011E4F0
    Push(c, c.esi);  // 004898CE push esi
    CallAt(c, R32(0x922880u), 0x004898D5);  // 004898CF call [0x00922880]
    c.esp = c.esp + 0x20u;  // 004898D5 add esp, 0x20
    c.eax = c.esp;  // 004898D8 mov eax, esp
    Push(c, 0x4673A0u);  // 004898DA push 0x4673A0
    Push(c, 0x0u);  // 004898DF push 0x00
    Push(c, 0x0u);  // 004898E1 push 0x00
    Push(c, 0x0u);  // 004898E3 push 0x00
    Push(c, 0x0u);  // 004898E5 push 0x00
    W32(c.eax, c.esi);  // 004898E7 mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x004898EE);  // 004898E9 call 0x0011B4D0
    c.esp = c.esp + 0x14u;  // 004898EE add esp, 0x14
    c.eax = c.esp;  // 004898F1 mov eax, esp
    Push(c, 0x4729A0u);  // 004898F3 push 0x4729A0
    Push(c, 0x0u);  // 004898F8 push 0x00
    Push(c, 0x0u);  // 004898FA push 0x00
    Push(c, 0x0u);  // 004898FC push 0x00
    Push(c, 0x0u);  // 004898FE push 0x00
    W32(c.eax, c.esi);  // 00489900 mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x00489907);  // 00489902 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 00489907 add esp, 0x18
    c.esi = Pop(c);  // 0048990A pop esi
    return Ret(c);  // 0048990B ret
}

// BroLvl_oran__Start_Planes_WaitFramesLoop_48F5B0 (0048F5B0): a piece of Bro_oran__Start_Planes (+0x30); calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_oran_AirshowSetup, Scr_WaitFrames; the script interface's 0x92222C; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran__Start_Planes_WaitFramesLoop_48F5B0(X86Context& c) {
    Push(c, c.ecx);  // 0048F5B0 push ecx
    Push(c, c.esi);  // 0048F5B1 push esi
    c.esi = 0u;  // 0048F5B2 xor esi, esi
loc_0048F5B4:
    Push(c, 0x64u);  // 0048F5B4 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0048F5BC);  // 0048F5B6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0048F5BC add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x32u)) {  // 0048F5C2 jnl 0x0048F60A
        c.eax = 0u;  // 0048F5C4 xor eax, eax
        SetLow8(c.eax, uint32_t(R8(0x921D18u)));  // 0048F5C6 mov al, byte ptr [0x00921D18]
        Push(c, c.eax);  // 0048F5CB push eax
        c.eax = R32(0x921D04u);  // 0048F5CC mov eax, [0x00921D04]
        c.esp = c.esp - 0xCu;  // 0048F5D1 sub esp, 0x0C
        c.ecx = c.esp;  // 0048F5D4 mov ecx, esp
        c.eax = c.eax + 0x93Cu;  // 0048F5D6 add eax, 0x93C
        W32(c.esp + 0x14u, c.esp);  // 0048F5DB mov [esp+0x14], esp
        Push(c, c.eax);  // 0048F5DF push eax
        W32(c.ecx, c.esi);  // 0048F5E0 mov [ecx], esi
        W32(c.ecx + 0x4u, c.esi);  // 0048F5E2 mov [ecx+0x04], esi
        W32(c.ecx + 0x8u, c.esi);  // 0048F5E5 mov [ecx+0x08], esi
        CallAt(c, 0x0045C270, 0x0048F5ED);  // 0048F5E8 call 0x0045C270
        CallAt(c, 0x0048E610, 0x0048F5F2);  // 0048F5ED call 0x0048E610
        c.eax = R32(0x921D04u);  // 0048F5F2 mov eax, [0x00921D04]
        c.ecx = 0u;  // 0048F5F7 xor ecx, ecx
        SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048F5F9 mov cl, byte ptr [0x008C6268]
        c.esp = c.esp + 0x10u;  // 0048F5FF add esp, 0x10
        c.eax = c.eax + 0x9ACu;  // 0048F602 add eax, 0x9AC
        Push(c, c.ecx);  // 0048F607 push ecx
        goto loc_0048F64E;  // 0048F608 jmp 0x0048F64E
    }
    c.eax = R32(0x921D04u);  // 0048F60A mov eax, [0x00921D04]
    c.edx = 0u;  // 0048F60F xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x8C6268u)));  // 0048F611 mov dl, byte ptr [0x008C6268]
    c.eax = c.eax + 0x9ACu;  // 0048F617 add eax, 0x9AC
    Push(c, c.edx);  // 0048F61C push edx
    c.esp = c.esp - 0xCu;  // 0048F61D sub esp, 0x0C
    c.ecx = c.esp;  // 0048F620 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0048F622 mov [esp+0x14], esp
    Push(c, c.eax);  // 0048F626 push eax
    W32(c.ecx, c.esi);  // 0048F627 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 0048F629 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 0048F62C mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0048F634);  // 0048F62F call 0x0045C270
    CallAt(c, 0x0048E610, 0x0048F639);  // 0048F634 call 0x0048E610
    c.eax = 0u;  // 0048F639 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x921D18u)));  // 0048F63B mov al, byte ptr [0x00921D18]
    c.esp = c.esp + 0x10u;  // 0048F640 add esp, 0x10
    Push(c, c.eax);  // 0048F643 push eax
    c.eax = R32(0x921D04u);  // 0048F644 mov eax, [0x00921D04]
    c.eax = c.eax + 0x93Cu;  // 0048F649 add eax, 0x93C
loc_0048F64E:
    c.esp = c.esp - 0xCu;  // 0048F64E sub esp, 0x0C
    c.ecx = c.esp;  // 0048F651 mov ecx, esp
    W32(c.ecx + 0x8u, c.esi);  // 0048F653 mov [ecx+0x08], esi
    W32(c.esp + 0x14u, c.esp);  // 0048F656 mov [esp+0x14], esp
    W32(c.ecx + 0x4u, c.esi);  // 0048F65A mov [ecx+0x04], esi
    Push(c, c.eax);  // 0048F65D push eax
    W32(c.ecx, c.esi);  // 0048F65E mov [ecx], esi
    CallAt(c, 0x0045C270, 0x0048F665);  // 0048F660 call 0x0045C270
    CallAt(c, 0x0048E610, 0x0048F66A);  // 0048F665 call 0x0048E610
    c.esp = c.esp + 0x10u;  // 0048F66A add esp, 0x10
    Push(c, c.esi);  // 0048F66D push esi
    CallAt(c, 0x0011E540, 0x0048F673);  // 0048F66E call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0048F673 add esp, 0x04
    goto loc_0048F5B4;  // 0048F676 jmp 0x0048F5B4
}

// BroLvl_oran_RotateDoorOpen_WaitTill_490FE0 (00490FE0): calls ScrHandle_GetString2B50, Scr_HashScriptString, ScriptString_Release, Scr_WaitTill, PtrMap_Index_ORAN; the script interface's 0x9227B0, 0x922574; an SEH frame
void BroLvl_oran_RotateDoorOpen_WaitTill_490FE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00490FE0 push 0xFFFFFFFF
    Push(c, 0x3418EFu);  // 00490FE2 push 0x3418EF
    c.eax = R32(c.fs_base);  // 00490FE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00490FED push eax
    W32(c.fs_base, c.esp);  // 00490FEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00490FF5 sub esp, 0x08
    Push(c, c.esi);  // 00490FF8 push esi
    Push(c, c.edi);  // 00490FF9 push edi
    c.eax = c.esp + 0xCu;  // 00490FFA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00490FFE push eax
    c.ecx = c.esp + 0x24u;  // 00490FFF lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x00491008);  // 00491003 call 0x00119EF0
    Push(c, c.eax);  // 00491008 push eax
    c.ecx = c.esp + 0xCu;  // 00491009 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0049100D push ecx
    W32(c.esp + 0x20u, 0x0u);  // 0049100E mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D8B0, 0x0049101B);  // 00491016 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0049101B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0049101E lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00491022 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049102F);  // 0049102A call 0x0011D640
    c.edi = R32(c.esp + 0x24u);  // 0049102F mov edi, [esp+0x24]
    c.esi = R32(c.esp + 0x20u);  // 00491033 mov esi, [esp+0x20]
    Push(c, 0x0u);  // 00491037 push 0x00
    Push(c, 0x0u);  // 00491039 push 0x00
    Push(c, 0x3C23D70Au);  // 0049103B push 0x3C23D70A
    Push(c, c.edi);  // 00491040 push edi
    Push(c, c.esi);  // 00491041 push esi
    CallAt(c, R32(0x9227B0u), 0x00491048);  // 00491042 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 00491048 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0049104B mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00491050 push eax
    Push(c, c.ecx);  // 00491051 push ecx
    c.eax = c.esp;  // 00491052 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00491054 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00491058 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049105F);  // 0049105A call 0x0011E570
    Push(c, c.esi);  // 0049105F push esi
    CallAt(c, R32(0x922574u), 0x00491066);  // 00491060 call [0x00922574]
    c.ecx = R32(0x921D04u);  // 00491066 mov ecx, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 0049106C add esp, 0x0C
    c.edx = c.esp + 0x8u;  // 0049106F lea edx, [esp+0x08]
    Push(c, c.edx);  // 00491073 push edx
    c.ecx = c.ecx + 0x860u;  // 00491074 add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x0049107F);  // 0049107A call 0x004B2B20
    W8(c.eax, uint8_t(0x1u));  // 0049107F mov byte ptr [eax], 0x01
    c.ecx = R32(0x921D04u);  // 00491082 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x8u;  // 00491088 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0049108C push eax
    c.ecx = c.ecx + 0x860u;  // 0049108D add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x00491098);  // 00491093 call 0x004B2B20
    c.ecx = R32(c.esp + 0x10u);  // 00491098 mov ecx, [esp+0x10]
    W32(c.eax + 0x4u, c.edi);  // 0049109C mov [eax+0x04], edi
    c.edi = Pop(c);  // 0049109F pop edi
    W32(c.fs_base, c.ecx);  // 004910A0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004910A7 pop esi
    c.esp = c.esp + 0x14u;  // 004910A8 add esp, 0x14
    return Ret(c);  // 004910AB ret
}

// BroLvl_oran_RunOn_4A5ED0 (004A5ED0): calls ScriptString_Copy, BroLvl_oran_AttachVehicleDrones, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_4A5ED0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004A5ED0 push 0xFFFFFFFF
    Push(c, 0x342769u);  // 004A5ED2 push 0x342769
    c.eax = R32(c.fs_base);  // 004A5ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A5EDD push eax
    W32(c.fs_base, c.esp);  // 004A5EDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004A5EE5 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EB8u));  // 004A5EE8 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp - 0xCu;  // 004A5EF0 sub esp, 0x0C
    c.eax = c.esp;  // 004A5EF3 mov eax, esp
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004A5EF5 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 004A5EFB mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 004A5EFF mov [eax], ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004A5F01 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 004A5F07 mov edx, [esp+0x10]
    W32(c.eax + 0x4u, c.edx);  // 004A5F0B mov [eax+0x04], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004A5F0E movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 004A5F14 mov ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 004A5F18 mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 004A5F1B sub esp, 0x0C
    c.edx = c.esp;  // 004A5F1E mov edx, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004A5F20 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 004A5F26 mov eax, [esp+0x18]
    W32(c.edx, c.eax);  // 004A5F2A mov [edx], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004A5F2C movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004A5F32 mov ecx, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 004A5F36 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x44u);  // 004A5F39 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 004A5F3D push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004A5F3E movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 004A5F44 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004A5F48 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A5F49 mov [edx+0x08], eax
    c.edx = c.esp + 0x48u;  // 004A5F4C lea edx, [esp+0x48]
    c.ecx = c.esp;  // 004A5F50 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004A5F52 mov [esp+0x4C], esp
    Push(c, c.edx);  // 004A5F56 push edx
    W32(c.esp + 0x38u, 0x0u);  // 004A5F57 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x004A5F64);  // 004A5F5F call 0x0011D5E0
    c.eax = R32(c.esp + 0x44u);  // 004A5F64 mov eax, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 004A5F68 mov edx, [esp+0x3C]
    Push(c, c.eax);  // 004A5F6C push eax
    Push(c, c.ecx);  // 004A5F6D push ecx
    c.ecx = R32(c.esp + 0x48u);  // 004A5F6E mov ecx, [esp+0x48]
    c.eax = c.esp;  // 004A5F72 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 004A5F74 mov [esp+0x54], esp
    Push(c, c.ecx);  // 004A5F78 push ecx
    W32(c.eax, c.ecx);  // 004A5F79 mov [eax], ecx
    c.eax = c.esp;  // 004A5F7B mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 004A5F7D mov [esp+0x58], esp
    W32(c.eax, c.edx);  // 004A5F81 mov [eax], edx
    CallAt(c, 0x004A25D0, 0x004A5F88);  // 004A5F83 call 0x004A25D0
    c.esp = c.esp + 0x2Cu;  // 004A5F88 add esp, 0x2C
    c.ecx = c.esp + 0x28u;  // 004A5F8B lea ecx, [esp+0x28]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004A5F8F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A5F9C);  // 004A5F97 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004A5F9C mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004A5FA0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004A5FA7 add esp, 0x18
    return Ret(c);  // 004A5FAA ret
}

// BroLvl_oran_WaitTill_46D090 (0046D090): the texts script_origin, building_fall; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame (the same code as BroLvl_prologue_WaitTill_41EDB0, 0x0041EDB0, of PROLOGUE)
void BroLvl_oran_WaitTill_46D090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046D090 push 0xFFFFFFFF
    Push(c, 0x33F73Fu);  // 0046D092 push 0x33F73F
    c.eax = R32(c.fs_base);  // 0046D097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D09D push eax
    W32(c.fs_base, c.esp);  // 0046D09E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046D0A5 sub esp, 0x08
    Push(c, c.esi);  // 0046D0A8 push esi
    Push(c, 0x83AB88u);  // 0046D0A9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0046D0AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046D0B7);  // 0046D0B2 call 0x0011EB50
    Push(c, 0x0u);  // 0046D0B7 push 0x00
    c.eax = c.esp + 0x24u;  // 0046D0B9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0046D0BD push eax
    c.ecx = c.esp + 0xCu;  // 0046D0BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046D0C2 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 0046D0C3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x0046D0D1);  // 0046D0CB call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0046D0D1 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0046D0D4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0046D0D8 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046D0DA mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046D0E7);  // 0046D0E2 call 0x0011D640
    Push(c, 0x7F92ACu);  // 0046D0E7 push 0x7F92AC
    c.ecx = c.esp + 0xCu;  // 0046D0EC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046D0F5);  // 0046D0F0 call 0x0011EB50
    Push(c, 0x0u);  // 0046D0F5 push 0x00
    Push(c, 0x0u);  // 0046D0F7 push 0x00
    Push(c, 0x75C3B1BCu);  // 0046D0F9 push 0x75C3B1BC
    c.edx = c.esp + 0x14u;  // 0046D0FE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046D102 push edx
    Push(c, c.esi);  // 0046D103 push esi
    W32(c.esp + 0x28u, 0x1u);  // 0046D104 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x0046D112);  // 0046D10C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046D112 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046D115 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046D119 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046D126);  // 0046D121 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 0046D126 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 0046D12B push eax
    Push(c, c.ecx);  // 0046D12C push ecx
    c.eax = c.esp;  // 0046D12D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0046D12F mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0046D133 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046D13A);  // 0046D135 call 0x0011E570
    Push(c, c.esi);  // 0046D13A push esi
    CallAt(c, R32(0x922540u), 0x0046D141);  // 0046D13B call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0046D141 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0046D145 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0046D148 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046D14F pop esi
    c.esp = c.esp + 0x14u;  // 0046D150 add esp, 0x14
    return Ret(c);  // 0046D153 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004675D0) { decomp::BroLvl_oran_WaitTill_4675D0(ctx); }
DECOMP_FUNC(0046B070) { decomp::BroLvl_oran_GetFlakGuns_WaitTillLoop_46B070(ctx); }
DECOMP_FUNC(0046D570) { decomp::BroLvl_oran_WaitTill_46D570(ctx); }
DECOMP_FUNC(004716F0) { decomp::BroLvl_oran_WaitTill_4716F0(ctx); }
DECOMP_FUNC(00472540) { decomp::BroLvl_oran_WaitTill_472540(ctx); }
DECOMP_FUNC(00472860) { decomp::BroLvl_oran_WaitLoop_472860(ctx); }
DECOMP_FUNC(00473500) { decomp::BroLvl_oran_RunOn_473500(ctx); }
DECOMP_FUNC(00476280) { decomp::BroLvl_oran_WaitTill_476280(ctx); }
DECOMP_FUNC(00480920) { decomp::BroLvl_oran_WaitTill_480920(ctx); }
DECOMP_FUNC(00489870) { decomp::BroLvl_oran_Wait_489870(ctx); }
DECOMP_FUNC(0048F5B0) { decomp::BroLvl_oran__Start_Planes_WaitFramesLoop_48F5B0(ctx); }
DECOMP_FUNC(00490FE0) { decomp::BroLvl_oran_RotateDoorOpen_WaitTill_490FE0(ctx); }
DECOMP_FUNC(004A5ED0) { decomp::BroLvl_oran_RunOn_4A5ED0(ctx); }
DECOMP_FUNC(0046D090) { decomp::BroLvl_oran_WaitTill_46D090(ctx); }
