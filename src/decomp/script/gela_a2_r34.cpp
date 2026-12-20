// script / GELA mission section, agent 2 round 34: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_gela_EndOn_PlaySound_plant_bomb (005BA640): calls the script interface's Scr_EndOn, the script interface's GScr_PlaySound ("plant_bomb"), Scr_Wait; in an SEH frame, its script strings released
void BroLvl_gela_EndOn_PlaySound_plant_bomb(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005BA640 push 0xFFFFFFFF
    Push(c, 0x34EC78u);  // 005BA642 push 0x34EC78
    c.eax = R32(c.fs_base);  // 005BA647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BA64D push eax
    W32(c.fs_base, c.esp);  // 005BA64E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BA655 push ecx
    c.eax = R32(0x921EBCu);  // 005BA656 mov eax, [0x00921EBC]
    ua = c.eax;
    Push(c, c.esi);  // 005BA65D push esi
    if (ua != 0) {  // 005BA65E jz 0x005BA665
        c.eax = c.eax + 0x4u;  // 005BA660 add eax, 0x04
        goto loc_005BA667;  // 005BA663 jmp 0x005BA667
    }
    c.eax = 0u;  // 005BA665 xor eax, eax
loc_005BA667:
    c.eax = R32(c.eax);  // 005BA667 mov eax, [eax]
    Push(c, 0xFAD7DBFEu);  // 005BA669 push 0xFAD7DBFE
    Push(c, c.eax);  // 005BA66E push eax
    CallAt(c, R32(0x922188u), 0x005BA675);  // 005BA66F call [0x00922188]
    c.esi = R32(c.esp + 0x20u);  // 005BA675 mov esi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005BA679 add esp, 0x08
    c.esp = c.esp;  // 005BA67C lea esp, [esp]
loc_005BA680:
    Push(c, 0x7FFCB4u);  // 005BA680 push 0x7FFCB4
    c.ecx = c.esp + 0x8u;  // 005BA685 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BA68E);  // 005BA689 call 0x0011EB50
    Push(c, 0x0u);  // 005BA68E push 0x00
    Push(c, 0x0u);  // 005BA690 push 0x00
    Push(c, 0x0u);  // 005BA692 push 0x00
    c.eax = c.esp + 0x10u;  // 005BA694 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005BA698 push eax
    Push(c, c.esi);  // 005BA699 push esi
    W32(c.esp + 0x24u, 0x0u);  // 005BA69A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BA6A8);  // 005BA6A2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BA6A8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005BA6AB lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BA6AF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BA6BC);  // 005BA6B7 call 0x0011D640
    Push(c, 0x40A00000u);  // 005BA6BC push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005BA6C6);  // 005BA6C1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BA6C6 add esp, 0x04
    goto loc_005BA680;  // 005BA6C9 jmp 0x005BA680
}

// BroLvl_gela_WaitTriggerOff (005BD600): calls the script interface's GScr_GetEntArray, Scr_WaitTill, BroScr_TriggerOff; in an SEH frame, its script strings released
void BroLvl_gela_WaitTriggerOff(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BD600 push 0xFFFFFFFF
    Push(c, 0x34EE67u);  // 005BD602 push 0x34EE67
    c.eax = R32(c.fs_base);  // 005BD607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BD60D push eax
    W32(c.fs_base, c.esp);  // 005BD60E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BD615 push ecx
    Push(c, c.esi);  // 005BD616 push esi
    Push(c, 0x0u);  // 005BD617 push 0x00
    Push(c, 0x0u);  // 005BD619 push 0x00
    Push(c, 0x0u);  // 005BD61B push 0x00
    c.eax = c.esp + 0x24u;  // 005BD61D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005BD621 push 0xD786B4C
    Push(c, c.eax);  // 005BD626 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005BD627 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BD635);  // 005BD62F call [0x009221C4]
    c.esi = c.eax;  // 005BD635 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005BD637 add esp, 0x14
    c.eax = 0xE2A210CFu;  // 005BD63A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005BD63F push eax
    Push(c, c.ecx);  // 005BD640 push ecx
    c.eax = c.esp;  // 005BD641 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BD643 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BD647 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BD64E);  // 005BD649 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005BD64E add esp, 0x04
    c.eax = c.esp;  // 005BD651 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BD653 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 005BD657 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005BD65E);  // 005BD659 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 005BD65E add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 005BD661 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BD665 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD672);  // 005BD66D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BD672 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BD676 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BD67D pop esi
    c.esp = c.esp + 0x10u;  // 005BD67E add esp, 0x10
    return Ret(c);  // 005BD681 ret
}

// BroLvl_gela_GetEntArray_ScrWait_NotifyName_trigger (005BD720): calls the script interface's GScr_GetEntArray, ScrWait_NotifyName ("trigger"), BroScr_TriggerOff; in an SEH frame, its script strings released
void BroLvl_gela_GetEntArray_ScrWait_NotifyName_trigger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BD720 push 0xFFFFFFFF
    Push(c, 0x34EE8Bu);  // 005BD722 push 0x34EE8B
    c.eax = R32(c.fs_base);  // 005BD727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BD72D push eax
    W32(c.fs_base, c.esp);  // 005BD72E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BD735 push ecx
    Push(c, c.esi);  // 005BD736 push esi
    Push(c, 0x0u);  // 005BD737 push 0x00
    Push(c, 0x0u);  // 005BD739 push 0x00
    Push(c, 0x0u);  // 005BD73B push 0x00
    c.eax = c.esp + 0x24u;  // 005BD73D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005BD741 push 0xD786B4C
    Push(c, c.eax);  // 005BD746 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005BD747 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BD755);  // 005BD74F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005BD755 add esp, 0x14
    Push(c, 0x83AA58u);  // 005BD758 push 0x83AA58
    Push(c, c.ecx);  // 005BD75D push ecx
    c.esi = c.eax;  // 005BD75E mov esi, eax
    c.eax = c.esp;  // 005BD760 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BD762 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BD766 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005BD76D);  // 005BD768 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 005BD76D add esp, 0x04
    c.eax = c.esp;  // 005BD770 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BD772 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 005BD776 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005BD77D);  // 005BD778 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 005BD77D add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 005BD780 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BD784 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD791);  // 005BD78C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BD791 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BD795 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BD79C pop esi
    c.esp = c.esp + 0x10u;  // 005BD79D add esp, 0x10
    return Ret(c);  // 005BD7A0 ret
}

// BroLvl_gela_FindZone_GameApi_SetFloat34AndBump (005BD8D0): calls the script interface's GScr_FindZone, the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject; in an SEH frame, its script strings released
void BroLvl_gela_FindZone_GameApi_SetFloat34AndBump(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005BD8D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BD8D6 push 0xFFFFFFFF
    Push(c, 0x34EEDBu);  // 005BD8D8 push 0x34EEDB
    Push(c, c.eax);  // 005BD8DD push eax
    W32(c.fs_base, c.esp);  // 005BD8DE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005BD8E5 push esi
    c.eax = c.esp + 0x18u;  // 005BD8E6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005BD8EA push eax
    W32(c.esp + 0x10u, 0x1u);  // 005BD8EB mov dword ptr [esp+0x10], 0x01
    CallAt(c, R32(0x922494u), 0x005BD8F9);  // 005BD8F3 call [0x00922494]
    Push(c, 0xBF800000u);  // 005BD8F9 push 0xBF800000
    Push(c, c.eax);  // 005BD8FE push eax
    CallAt(c, R32(0x9224A4u), 0x005BD905);  // 005BD8FF call [0x009224A4]
    c.ecx = c.esp + 0x20u;  // 005BD905 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005BD909 push ecx
    CallAt(c, R32(0x922494u), 0x005BD910);  // 005BD90A call [0x00922494]
    c.esi = c.eax;  // 005BD910 mov esi, eax
    Push(c, 0x0u);  // 005BD912 push 0x00
    Push(c, c.esi);  // 005BD914 push esi
    CallAt(c, R32(0x9224A4u), 0x005BD91B);  // 005BD915 call [0x009224A4]
    Push(c, c.esi);  // 005BD91B push esi
    CallAt(c, 0x0011E780, 0x005BD921);  // 005BD91C call 0x0011E780
    c.esp = c.esp + 0x1Cu;  // 005BD921 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005BD924 lea ecx, [esp+0x14]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 005BD928 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x005BD932);  // 005BD92D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005BD932 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005BD936 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD943);  // 005BD93E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005BD943 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 005BD947 mov eax, esi
    W32(c.fs_base, c.ecx);  // 005BD949 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BD950 pop esi
    c.esp = c.esp + 0xCu;  // 005BD951 add esp, 0x0C
    return Ret(c);  // 005BD954 ret
}

// BroLvl_gela_HashName_PlaySound_sound_done (005BDB70): calls Scr_HashName ("sound_done"), the script interface's GScr_PlaySound, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_gela_HashName_PlaySound_sound_done(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005BDB70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BDB76 push 0xFFFFFFFF
    Push(c, 0x34EF19u);  // 005BDB78 push 0x34EF19
    Push(c, c.eax);  // 005BDB7D push eax
    W32(c.fs_base, c.esp);  // 005BDB7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BDB85 sub esp, 0x08
    Push(c, c.ebx);  // 005BDB88 push ebx
    Push(c, c.esi);  // 005BDB89 push esi
    Push(c, c.edi);  // 005BDB8A push edi
    c.edi = R32(c.esp + 0x24u);  // 005BDB8B mov edi, [esp+0x24]
    c.ebx = 0x4DCDBD16u;  // 005BDB8F mov ebx, 0x4DCDBD16
loc_005BDB94:
    c.eax = R32(0x921EBCu);  // 005BDB94 mov eax, [0x00921EBC]
    c.eax = c.eax + 0x898u;  // 005BDB99 add eax, 0x898
    Push(c, c.eax);  // 005BDB9E push eax
    c.ecx = c.esp + 0x28u;  // 005BDB9F lea ecx, [esp+0x28]
    CallAt(c, 0x0011D5E0, 0x005BDBA8);  // 005BDBA3 call 0x0011D5E0
    c.esi = c.eax;  // 005BDBA8 mov esi, eax
    c.ecx = c.esp + 0xCu;  // 005BDBAA lea ecx, [esp+0x0C]
    Push(c, 0x808CC0u);  // 005BDBAE push 0x808CC0
    Push(c, c.ecx);  // 005BDBB3 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 005BDBB4 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D890, 0x005BDBC1);  // 005BDBBC call 0x0011D890
    c.eax = R32(c.eax);  // 005BDBC1 mov eax, [eax]
    Push(c, 0x0u);  // 005BDBC3 push 0x00
    Push(c, 0x0u);  // 005BDBC5 push 0x00
    Push(c, c.eax);  // 005BDBC7 push eax
    Push(c, c.esi);  // 005BDBC8 push esi
    Push(c, c.edi);  // 005BDBC9 push edi
    CallAt(c, R32(0x9221DCu), 0x005BDBD0);  // 005BDBCA call [0x009221DC]
    c.esp = c.esp + 0x1Cu;  // 005BDBD0 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 005BDBD3 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005BDBD7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDBE4);  // 005BDBDF call 0x0011D640
    Push(c, c.ebx);  // 005BDBE4 push ebx
    Push(c, c.ecx);  // 005BDBE5 push ecx
    c.eax = c.esp;  // 005BDBE6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BDBE8 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005BDBEC mov [eax], edi
    CallAt(c, 0x0011E570, 0x005BDBF3);  // 005BDBEE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BDBF3 add esp, 0x08
    goto loc_005BDB94;  // 005BDBF6 jmp 0x005BDB94
}

// BroLvl_gela_GetEntArray_RotateTo (005BDD90): calls the script interface's GScr_GetEntArray, the script interface's GScr_RotateTo, Scr_WaitTill, the script interface's GScr_ConnectPaths; in an SEH frame, its script strings released
void BroLvl_gela_GetEntArray_RotateTo(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BDD90 push 0xFFFFFFFF
    Push(c, 0x34EF2Bu);  // 005BDD92 push 0x34EF2B
    c.eax = R32(c.fs_base);  // 005BDD97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BDD9D push eax
    W32(c.fs_base, c.esp);  // 005BDD9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BDDA5 push ecx
    Push(c, c.esi);  // 005BDDA6 push esi
    Push(c, 0x0u);  // 005BDDA7 push 0x00
    Push(c, 0x0u);  // 005BDDA9 push 0x00
    Push(c, 0x0u);  // 005BDDAB push 0x00
    c.eax = c.esp + 0x28u;  // 005BDDAD lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005BDDB1 push 0xD786B4C
    Push(c, c.eax);  // 005BDDB6 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005BDDB7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BDDC5);  // 005BDDBF call [0x009221C4]
    Push(c, 0x0u);  // 005BDDC5 push 0x00
    Push(c, 0x0u);  // 005BDDC7 push 0x00
    Push(c, 0x3F000000u);  // 005BDDC9 push 0x3F000000
    c.ecx = c.esp + 0x40u;  // 005BDDCE lea ecx, [esp+0x40]
    c.esi = c.eax;  // 005BDDD2 mov esi, eax
    Push(c, c.ecx);  // 005BDDD4 push ecx
    Push(c, c.esi);  // 005BDDD5 push esi
    CallAt(c, R32(0x9227A8u), 0x005BDDDC);  // 005BDDD6 call [0x009227A8]
    c.esp = c.esp + 0x28u;  // 005BDDDC add esp, 0x28
    c.eax = 0xAE6D9D1Du;  // 005BDDDF mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 005BDDE4 push eax
    Push(c, c.ecx);  // 005BDDE5 push ecx
    c.eax = c.esp;  // 005BDDE6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BDDE8 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BDDEC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BDDF3);  // 005BDDEE call 0x0011E570
    Push(c, c.esi);  // 005BDDF3 push esi
    CallAt(c, R32(0x922574u), 0x005BDDFA);  // 005BDDF4 call [0x00922574]
    c.esp = c.esp + 0xCu;  // 005BDDFA add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 005BDDFD lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BDE01 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDE0E);  // 005BDE09 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BDE0E mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BDE12 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BDE19 pop esi
    c.esp = c.esp + 0x10u;  // 005BDE1A add esp, 0x10
    return Ret(c);  // 005BDE1D ret
}

// BroLvl_gela_GetEntArray_RotateTo_5BDE20 (005BDE20): calls the script interface's GScr_GetEntArray, the script interface's GScr_RotateTo, Scr_WaitTill, the script interface's GScr_DisconnectPaths; in an SEH frame, its script strings released (the same code as BroLvl_gela_GetEntArray_RotateTo, 0x005BDD90, of GELA)
void BroLvl_gela_GetEntArray_RotateTo_5BDE20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BDE20 push 0xFFFFFFFF
    Push(c, 0x34EF3Du);  // 005BDE22 push 0x34EF3D
    c.eax = R32(c.fs_base);  // 005BDE27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BDE2D push eax
    W32(c.fs_base, c.esp);  // 005BDE2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BDE35 push ecx
    Push(c, c.esi);  // 005BDE36 push esi
    Push(c, 0x0u);  // 005BDE37 push 0x00
    Push(c, 0x0u);  // 005BDE39 push 0x00
    Push(c, 0x0u);  // 005BDE3B push 0x00
    c.eax = c.esp + 0x28u;  // 005BDE3D lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005BDE41 push 0xD786B4C
    Push(c, c.eax);  // 005BDE46 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005BDE47 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BDE55);  // 005BDE4F call [0x009221C4]
    Push(c, 0x0u);  // 005BDE55 push 0x00
    Push(c, 0x0u);  // 005BDE57 push 0x00
    Push(c, 0x3F000000u);  // 005BDE59 push 0x3F000000
    c.ecx = c.esp + 0x40u;  // 005BDE5E lea ecx, [esp+0x40]
    c.esi = c.eax;  // 005BDE62 mov esi, eax
    Push(c, c.ecx);  // 005BDE64 push ecx
    Push(c, c.esi);  // 005BDE65 push esi
    CallAt(c, R32(0x9227A8u), 0x005BDE6C);  // 005BDE66 call [0x009227A8]
    c.esp = c.esp + 0x28u;  // 005BDE6C add esp, 0x28
    c.eax = 0xAE6D9D1Du;  // 005BDE6F mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 005BDE74 push eax
    Push(c, c.ecx);  // 005BDE75 push ecx
    c.eax = c.esp;  // 005BDE76 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BDE78 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BDE7C mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BDE83);  // 005BDE7E call 0x0011E570
    Push(c, c.esi);  // 005BDE83 push esi
    CallAt(c, R32(0x922570u), 0x005BDE8A);  // 005BDE84 call [0x00922570]
    c.esp = c.esp + 0xCu;  // 005BDE8A add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 005BDE8D lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BDE91 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDE9E);  // 005BDE99 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BDE9E mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BDEA2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BDEA9 pop esi
    c.esp = c.esp + 0x10u;  // 005BDEAA add esp, 0x10
    return Ret(c);  // 005BDEAD ret
}

// BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w (005BF0FD): calls the script interface's GScr_PlaySound ("mf_star_10_30_w"), the script interface's GScr_PlaySound ("thompson_fire"), Scr_WaitTill
void BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w(X86Context& c) {
    c.ecx = c.ecx;  // 005BF0FD lea ecx, [ecx]
loc_005BF100:
    Push(c, 0x808CD8u);  // 005BF100 push 0x808CD8
    c.ecx = c.esp + 0x28u;  // 005BF105 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005BF10E);  // 005BF109 call 0x0011EB50
    Push(c, 0x0u);  // 005BF10E push 0x00
    Push(c, 0x0u);  // 005BF110 push 0x00
    Push(c, 0x0u);  // 005BF112 push 0x00
    c.eax = c.esp + 0x30u;  // 005BF114 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005BF118 push eax
    Push(c, c.esi);  // 005BF119 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BF11A mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BF128);  // 005BF122 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF128 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 005BF12B lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF12F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF138);  // 005BF133 call 0x0011D640
    Push(c, 0x808E08u);  // 005BF138 push 0x808E08
    c.ecx = c.esp + 0x10u;  // 005BF13D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BF146);  // 005BF141 call 0x0011EB50
    Push(c, 0x0u);  // 005BF146 push 0x00
    Push(c, 0x0u);  // 005BF148 push 0x00
    Push(c, 0x4FC2CD46u);  // 005BF14A push 0x4FC2CD46
    c.ecx = c.esp + 0x18u;  // 005BF14F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF153 push ecx
    Push(c, c.esi);  // 005BF154 push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BF155 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BF163);  // 005BF15D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF163 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BF166 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF16A mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF173);  // 005BF16E call 0x0011D640
    Push(c, c.edi);  // 005BF173 push edi
    Push(c, c.ecx);  // 005BF174 push ecx
    c.eax = c.esp;  // 005BF175 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF177 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BF17B mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BF182);  // 005BF17D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF182 add esp, 0x08
    goto loc_005BF100;  // 005BF185 jmp 0x005BF100
}

// BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w_5BF1FD (005BF1FD): calls the script interface's GScr_PlaySound ("mf_star_10_30_w"), the script interface's GScr_PlaySound ("thompson_fire"), Scr_WaitTill (the same code as BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w, 0x005BF0FD, of GELA)
void BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w_5BF1FD(X86Context& c) {
    c.ecx = c.ecx;  // 005BF1FD lea ecx, [ecx]
loc_005BF200:
    Push(c, 0x808CD8u);  // 005BF200 push 0x808CD8
    c.ecx = c.esp + 0x28u;  // 005BF205 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005BF20E);  // 005BF209 call 0x0011EB50
    Push(c, 0x0u);  // 005BF20E push 0x00
    Push(c, 0x0u);  // 005BF210 push 0x00
    Push(c, 0x0u);  // 005BF212 push 0x00
    c.eax = c.esp + 0x30u;  // 005BF214 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005BF218 push eax
    Push(c, c.esi);  // 005BF219 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BF21A mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BF228);  // 005BF222 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF228 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 005BF22B lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF22F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF238);  // 005BF233 call 0x0011D640
    Push(c, 0x808E08u);  // 005BF238 push 0x808E08
    c.ecx = c.esp + 0x10u;  // 005BF23D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BF246);  // 005BF241 call 0x0011EB50
    Push(c, 0x0u);  // 005BF246 push 0x00
    Push(c, 0x0u);  // 005BF248 push 0x00
    Push(c, 0x4FC2CD46u);  // 005BF24A push 0x4FC2CD46
    c.ecx = c.esp + 0x18u;  // 005BF24F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF253 push ecx
    Push(c, c.esi);  // 005BF254 push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BF255 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BF263);  // 005BF25D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF263 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BF266 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF26A mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF273);  // 005BF26E call 0x0011D640
    Push(c, c.edi);  // 005BF273 push edi
    Push(c, c.ecx);  // 005BF274 push ecx
    c.eax = c.esp;  // 005BF275 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF277 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BF27B mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BF282);  // 005BF27D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF282 add esp, 0x08
    goto loc_005BF200;  // 005BF285 jmp 0x005BF200
}

// BroLvl_gela_GetEntArray_ScrWait_NotifyName_jl11 (005C0450): calls the script interface's GScr_GetEntArray ("jl11"), ScrWait_NotifyName ("goal"), the script interface's Scr_ActorUseTurret; in an SEH frame, its script strings released
void BroLvl_gela_GetEntArray_ScrWait_NotifyName_jl11(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C0450 push 0xFFFFFFFF
    Push(c, 0x34F26Bu);  // 005C0452 push 0x34F26B
    c.eax = R32(c.fs_base);  // 005C0457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C045D push eax
    W32(c.fs_base, c.esp);  // 005C045E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C0465 sub esp, 0x08
    Push(c, c.esi);  // 005C0468 push esi
    Push(c, c.edi);  // 005C0469 push edi
    Push(c, 0x8090FCu);  // 005C046A push 0x8090FC
    c.ecx = c.esp + 0xCu;  // 005C046F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C0478);  // 005C0473 call 0x0011EB50
    Push(c, 0x0u);  // 005C0478 push 0x00
    Push(c, 0x0u);  // 005C047A push 0x00
    Push(c, 0x0u);  // 005C047C push 0x00
    c.eax = c.esp + 0x14u;  // 005C047E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005C0482 push 0xD786B4C
    Push(c, c.eax);  // 005C0487 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005C0488 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C0496);  // 005C0490 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C0496 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C0499 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005C049D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C049F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C04AC);  // 005C04A7 call 0x0011D640
    c.edi = R32(c.esp + 0x20u);  // 005C04AC mov edi, [esp+0x20]
    Push(c, 0x83AD18u);  // 005C04B0 push 0x83AD18
    Push(c, c.ecx);  // 005C04B5 push ecx
    c.eax = c.esp;  // 005C04B6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C04B8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005C04BC mov [eax], edi
    CallAt(c, 0x0011E750, 0x005C04C3);  // 005C04BE call 0x0011E750
    Push(c, c.esi);  // 005C04C3 push esi
    Push(c, c.edi);  // 005C04C4 push edi
    CallAt(c, R32(0x92272Cu), 0x005C04CB);  // 005C04C5 call [0x0092272C]
    c.ecx = R32(c.esp + 0x20u);  // 005C04CB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 005C04CF add esp, 0x10
    c.edi = Pop(c);  // 005C04D2 pop edi
    W32(c.fs_base, c.ecx);  // 005C04D3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C04DA pop esi
    c.esp = c.esp + 0x14u;  // 005C04DB add esp, 0x14
    return Ret(c);  // 005C04DE ret
}

// BroLvl_gela_WaitOnZone_WaitTriggerOff_gela_zone15 (005C1010): calls BroLvl_gela_WaitOnZone ("gela_zone15"), BroLvl_gela_WaitTriggerOff ("event08_zone_load_out"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone08"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone09"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone13"), BroLvl_gela_FindZoneAndWait ("gela_zone15"), BroLvl_gela_FindZoneAndWait ("gela_zone16"), BroLvl_gela_FindZoneAndWait ("gela_zone18")
void BroLvl_gela_WaitOnZone_WaitTriggerOff_gela_zone15(X86Context& c) {
    Push(c, c.ecx);  // 005C1010 push ecx
    Push(c, c.ecx);  // 005C1011 push ecx
    c.ecx = c.esp;  // 005C1012 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1014 mov [esp+0x04], esp
    Push(c, 0x809218u);  // 005C1018 push 0x809218
    CallAt(c, 0x0011EB50, 0x005C1022);  // 005C101D call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005C1027);  // 005C1022 call 0x005BD7B0
    c.ecx = c.esp;  // 005C1027 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1029 mov [esp+0x04], esp
    Push(c, 0x809200u);  // 005C102D push 0x809200
    CallAt(c, 0x0011EB50, 0x005C1037);  // 005C1032 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C103C);  // 005C1037 call 0x005BD600
    c.ecx = c.esp;  // 005C103C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C103E mov [esp+0x04], esp
    Push(c, 0x808FC4u);  // 005C1042 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005C104C);  // 005C1047 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005C1051);  // 005C104C call 0x005BD860
    c.ecx = c.esp;  // 005C1051 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1053 mov [esp+0x04], esp
    Push(c, 0x8091F4u);  // 005C1057 push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005C1061);  // 005C105C call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005C1066);  // 005C1061 call 0x005BD860
    c.ecx = c.esp;  // 005C1066 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1068 mov [esp+0x04], esp
    Push(c, 0x8091E8u);  // 005C106C push 0x8091E8
    CallAt(c, 0x0011EB50, 0x005C1076);  // 005C1071 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005C107B);  // 005C1076 call 0x005BD860
    c.ecx = c.esp;  // 005C107B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C107D mov [esp+0x04], esp
    Push(c, 0x809218u);  // 005C1081 push 0x809218
    CallAt(c, 0x0011EB50, 0x005C108B);  // 005C1086 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C1090);  // 005C108B call 0x005BD800
    c.ecx = c.esp;  // 005C1090 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C1092 mov [esp+0x04], esp
    Push(c, 0x8091DCu);  // 005C1096 push 0x8091DC
    CallAt(c, 0x0011EB50, 0x005C10A0);  // 005C109B call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C10A5);  // 005C10A0 call 0x005BD800
    c.ecx = c.esp;  // 005C10A5 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C10A7 mov [esp+0x04], esp
    Push(c, 0x8091D0u);  // 005C10AB push 0x8091D0
    CallAt(c, 0x0011EB50, 0x005C10B5);  // 005C10B0 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C10BA);  // 005C10B5 call 0x005BD800
    c.esp = c.esp + 0x8u;  // 005C10BA add esp, 0x08
    return Ret(c);  // 005C10BD ret
}

// BroLvl_gela_Wait_PlaySoundWithNotify (005C1810): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify, Scr_Wait, the script interface's GScr_PlaySoundWithNotify; in an SEH frame, its script strings released
void BroLvl_gela_Wait_PlaySoundWithNotify(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C1810 push 0xFFFFFFFF
    Push(c, 0x34F3CFu);  // 005C1812 push 0x34F3CF
    c.eax = R32(c.fs_base);  // 005C1817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C181D push eax
    W32(c.fs_base, c.esp);  // 005C181E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C1825 sub esp, 0x08
    Push(c, c.esi);  // 005C1828 push esi
    Push(c, 0x40866666u);  // 005C1829 push 0x40866666
    CallAt(c, 0x0011E4F0, 0x005C1833);  // 005C182E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C1833 add esp, 0x04
    Push(c, 0x80929Cu);  // 005C1836 push 0x80929C
    c.ecx = c.esp + 0x8u;  // 005C183B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C1844);  // 005C183F call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 005C1844 mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 005C1848 push 0x00
    Push(c, 0x0u);  // 005C184A push 0x00
    c.eax = c.esp + 0xCu;  // 005C184C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005C1850 push eax
    Push(c, c.esi);  // 005C1851 push esi
    W32(c.esp + 0x24u, 0x0u);  // 005C1852 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C1860);  // 005C185A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C1860 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C1863 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C1867 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C1874);  // 005C186F call 0x0011D640
    Push(c, 0x3FC00000u);  // 005C1874 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x005C187E);  // 005C1879 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C187E add esp, 0x04
    Push(c, 0x809288u);  // 005C1881 push 0x809288
    c.ecx = c.esp + 0xCu;  // 005C1886 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C188F);  // 005C188A call 0x0011EB50
    Push(c, 0x0u);  // 005C188F push 0x00
    Push(c, 0x0u);  // 005C1891 push 0x00
    c.ecx = c.esp + 0x10u;  // 005C1893 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C1897 push ecx
    Push(c, c.esi);  // 005C1898 push esi
    W32(c.esp + 0x24u, 0x1u);  // 005C1899 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C18A7);  // 005C18A1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C18A7 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C18AA lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C18AE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C18BB);  // 005C18B6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C18BB mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 005C18BF pop esi
    W32(c.fs_base, c.ecx);  // 005C18C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005C18C7 add esp, 0x14
    return Ret(c);  // 005C18CA ret
}

// BroLvl_gela_SetFlaggedAnimKnobAll_HandleNoteTracks (005C4ECD): calls the script interface's GScr_SetFlaggedAnimKnobAll (2 times), BroScr_HandleNoteTracks
void BroLvl_gela_SetFlaggedAnimKnobAll_HandleNoteTracks(X86Context& c) {
    c.ecx = c.ecx;  // 005C4ECD lea ecx, [ecx]
loc_005C4ED0:
    c.eax = R32(0x8C95D8u);  // 005C4ED0 mov eax, [0x008C95D8]
    Push(c, 0x1u);  // 005C4ED5 push 0x01
    Push(c, 0x3F800000u);  // 005C4ED7 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 005C4EDC push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 005C4EE1 push 0x3F800000
    Push(c, c.eax);  // 005C4EE6 push eax
    Push(c, c.ebx);  // 005C4EE7 push ebx
    Push(c, 0xB7F3F874u);  // 005C4EE8 push 0xB7F3F874
    Push(c, c.esi);  // 005C4EED push esi
    CallAt(c, R32(0x9225E4u), 0x005C4EF4);  // 005C4EEE call [0x009225E4]
    c.ecx = R32(0x8C95D8u);  // 005C4EF4 mov ecx, [0x008C95D8]
    c.edx = R32(c.esp + 0x38u);  // 005C4EFA mov edx, [esp+0x38]
    Push(c, 0x1u);  // 005C4EFE push 0x01
    Push(c, 0x3F800000u);  // 005C4F00 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 005C4F05 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 005C4F0A push 0x3F800000
    Push(c, c.ecx);  // 005C4F0F push ecx
    Push(c, c.ebp);  // 005C4F10 push ebp
    Push(c, 0xB7F3F874u);  // 005C4F11 push 0xB7F3F874
    Push(c, c.edx);  // 005C4F16 push edx
    CallAt(c, R32(0x9225E4u), 0x005C4F1D);  // 005C4F17 call [0x009225E4]
    c.esp = c.esp + 0x3Cu;  // 005C4F1D add esp, 0x3C
    c.ecx = c.esp;  // 005C4F20 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C4F22 mov [esp+0x18], esp
    Push(c, 0x0u);  // 005C4F26 push 0x00
    CallAt(c, 0x0011D5D0, 0x005C4F2D);  // 005C4F28 call 0x0011D5D0
    Push(c, 0x0u);  // 005C4F2D push 0x00
    Push(c, c.edi);  // 005C4F2F push edi
    Push(c, c.ecx);  // 005C4F30 push ecx
    c.eax = c.esp;  // 005C4F31 mov eax, esp
    W32(c.eax, c.esi);  // 005C4F33 mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 005C4F35 lea eax, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 005C4F39 mov [esp+0x24], esp
    Push(c, c.eax);  // 005C4F3D push eax
    CallAt(c, 0x001ADA20, 0x005C4F43);  // 005C4F3E call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 005C4F43 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005C4F46 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x005C4F4F);  // 005C4F4A call 0x0011D640
    goto loc_005C4ED0;  // 005C4F4F jmp 0x005C4ED0
}

// BroLvl_gela_AnimGuysCall (005D5570): calls PtrVector_Assign_PROLOGUE_45C270, 0x5C7850; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_AnimGuysCall(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D5570 push 0xFFFFFFFF
    Push(c, 0x350917u);  // 005D5572 push 0x350917
    c.eax = R32(c.fs_base);  // 005D5577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D557D push eax
    W32(c.fs_base, c.esp);  // 005D557E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D5585 sub esp, 0x08
    Push(c, c.ebx);  // 005D5588 push ebx
    c.eax = R32(0x921EBCu);  // 005D5589 mov eax, [0x00921EBC]
    c.esp = c.esp - 0xCu;  // 005D558E sub esp, 0x0C
    c.ecx = c.esp;  // 005D5591 mov ecx, esp
    c.ebx = 0u;  // 005D5593 xor ebx, ebx
    c.eax = c.eax + 0x8ACu;  // 005D5595 add eax, 0x8AC
    W32(c.esp + 0x10u, c.esp);  // 005D559A mov [esp+0x10], esp
    Push(c, c.eax);  // 005D559E push eax
    W32(c.esp + 0x24u, c.ebx);  // 005D559F mov [esp+0x24], ebx
    W32(c.ecx, c.ebx);  // 005D55A3 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005D55A5 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005D55A8 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005D55B0);  // 005D55AB call 0x0045C270
    c.eax = R32(0x922EB4u);  // 005D55B0 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 005D55B5 push eax
    Push(c, c.ecx);  // 005D55B6 push ecx
    c.edx = c.esp + 0x30u;  // 005D55B7 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 005D55BB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D55BD mov [esp+0x1C], esp
    Push(c, c.edx);  // 005D55C1 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005D55C2 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x005D55CC);  // 005D55C7 call 0x0011D5E0
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005D55CC mov byte ptr [esp+0x28], bl
    CallAt(c, 0x005C7850, 0x005D55D5);  // 005D55D0 call 0x005C7850
    c.esp = c.esp + 0x14u;  // 005D55D5 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005D55D8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005D55DC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D55E9);  // 005D55E4 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005D55E9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005D55ED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D55F4 pop ebx
    c.esp = c.esp + 0x14u;  // 005D55F5 add esp, 0x14
    return Ret(c);  // 005D55F8 ret
}

// BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free_5D5690 (005D5690): calls PtrVector_Assign_PROLOGUE_45C270, 0x5C7850, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free_5D5690(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D5690 push 0xFFFFFFFF
    Push(c, 0x350953u);  // 005D5692 push 0x350953
    c.eax = R32(c.fs_base);  // 005D5697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D569D push eax
    W32(c.fs_base, c.esp);  // 005D569E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D56A5 sub esp, 0x08
    c.esp = c.esp - 0xCu;  // 005D56A8 sub esp, 0x0C
    c.ecx = c.esp;  // 005D56AB mov ecx, esp
    c.eax = c.esp + 0x28u;  // 005D56AD lea eax, [esp+0x28]
    W32(c.esp + 0xCu, c.esp);  // 005D56B1 mov [esp+0x0C], esp
    Push(c, c.eax);  // 005D56B5 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005D56B6 mov dword ptr [esp+0x20], 0x01
    W32(c.ecx, 0x0u);  // 005D56BE mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 005D56C4 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 005D56CB mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x005D56D7);  // 005D56D2 call 0x0045C270
    c.ecx = R32(0x922EB4u);  // 005D56D7 mov ecx, [0x00922EB4]
    Push(c, c.ecx);  // 005D56DD push ecx
    Push(c, c.ecx);  // 005D56DE push ecx
    c.edx = c.esp + 0x2Cu;  // 005D56DF lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 005D56E3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D56E5 mov [esp+0x18], esp
    Push(c, c.edx);  // 005D56E9 push edx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 005D56EA mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x005D56F4);  // 005D56EF call 0x0011D5E0
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005D56F4 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x005C7850, 0x005D56FE);  // 005D56F9 call 0x005C7850
    c.esp = c.esp + 0x14u;  // 005D56FE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D5701 lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 005D5705 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x005D570F);  // 005D570A call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 005D570F mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005D5715 mov dword ptr [esp+0x10], 0xFFFFFFFF
    if (ua != 0) {  // 005D571D jz 0x005D5728
        Push(c, c.eax);  // 005D571F push eax
        CallAt(c, 0x002F5E10, 0x005D5725);  // 005D5720 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D5725 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 005D5728 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005D572C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005D5733 add esp, 0x14
    return Ret(c);  // 005D5736 ret
}

// BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free (005D5E10): calls PtrVector_Assign_PROLOGUE_45C270, 0x5C7F20, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D5E10 push 0xFFFFFFFF
    Push(c, 0x350A1Bu);  // 005D5E12 push 0x350A1B
    c.eax = R32(c.fs_base);  // 005D5E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D5E1D push eax
    W32(c.fs_base, c.esp);  // 005D5E1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D5E25 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 005D5E26 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 005D5E2E push ecx
    c.eax = c.esp;  // 005D5E2F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 005D5E31 mov [esp+0x04], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005D5E35 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 005D5E39 sub esp, 0x0C
    c.ecx = c.esp;  // 005D5E3C mov ecx, esp
    c.eax = c.esp + 0x28u;  // 005D5E3E lea eax, [esp+0x28]
    W32(c.esp + 0x10u, c.esp);  // 005D5E42 mov [esp+0x10], esp
    Push(c, c.eax);  // 005D5E46 push eax
    W32(c.esp + 0x20u, 0x0u);  // 005D5E47 mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 005D5E4F mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 005D5E55 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 005D5E5C mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x005D5E68);  // 005D5E63 call 0x0045C270
    Push(c, c.ecx);  // 005D5E68 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 005D5E69 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 005D5E6D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D5E6F mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D5E73 mov [eax], ecx
    CallAt(c, 0x005C7F20, 0x005D5E7A);  // 005D5E75 call 0x005C7F20
    c.eax = R32(c.esp + 0x2Cu);  // 005D5E7A mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 005D5E7E add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005D5E83 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    if (ua != 0) {  // 005D5E8B jz 0x005D5E96
        Push(c, c.eax);  // 005D5E8D push eax
        CallAt(c, 0x002F5E10, 0x005D5E93);  // 005D5E8E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D5E93 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 005D5E96 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005D5E9A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005D5EA1 add esp, 0x10
    return Ret(c);  // 005D5EA4 ret
}

// BroLvl_gela_Call (005DBD90): calls 0x5D09E0
void BroLvl_gela_Call(X86Context& c) {
    Push(c, c.ecx);  // 005DBD90 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005DBD91 movss xmm0, dword ptr [0x00922EAC]
    c.eax = 0u;  // 005DBD99 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005DBD9B mov al, byte ptr [0x00922ED0]
    W32(c.esp, c.xmm[0].u[0]);  // 005DBDA0 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 005DBDA5 mov ecx, [esp]
    Push(c, c.eax);  // 005DBDA8 push eax
    Push(c, c.ecx);  // 005DBDA9 push ecx
    Push(c, c.ecx);  // 005DBDAA push ecx
    c.eax = c.esp;  // 005DBDAB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DBDAD mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 005DBDB1 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 005DBDB7 xor eax, eax
    Push(c, c.eax);  // 005DBDB9 push eax
    Push(c, c.ecx);  // 005DBDBA push ecx
    c.ecx = c.esp;  // 005DBDBB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DBDBD mov [esp+0x14], esp
    Push(c, c.eax);  // 005DBDC1 push eax
    CallAt(c, 0x0011D5D0, 0x005DBDC7);  // 005DBDC2 call 0x0011D5D0
    c.edx = R32(c.esp + 0x24u);  // 005DBDC7 mov edx, [esp+0x24]
    Push(c, c.edx);  // 005DBDCB push edx
    c.edx = R32(c.esp + 0x20u);  // 005DBDCC mov edx, [esp+0x20]
    Push(c, c.ecx);  // 005DBDD0 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 005DBDD1 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 005DBDD5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005DBDD7 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005DBDDB push ecx
    W32(c.eax, c.ecx);  // 005DBDDC mov [eax], ecx
    c.eax = c.esp;  // 005DBDDE mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005DBDE0 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005DBDE4 mov [eax], edx
    CallAt(c, 0x005D09E0, 0x005DBDEB);  // 005DBDE6 call 0x005D09E0
    c.esp = c.esp + 0x24u;  // 005DBDEB add esp, 0x24
    return Ret(c);  // 005DBDEE ret
}

// BroLvl_gela_Call_5DBE50 (005DBE50): calls 0x5D09E0; in an SEH frame, its script strings released
void BroLvl_gela_Call_5DBE50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DBE50 push 0xFFFFFFFF
    Push(c, 0x351012u);  // 005DBE52 push 0x351012
    c.eax = R32(c.fs_base);  // 005DBE57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DBE5D push eax
    W32(c.fs_base, c.esp);  // 005DBE5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005DBE65 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005DBE66 movss xmm0, dword ptr [0x00922EAC]
    c.eax = 0u;  // 005DBE6E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005DBE70 mov al, byte ptr [0x00922ED0]
    W32(c.esp, c.xmm[0].u[0]);  // 005DBE75 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 005DBE7A mov ecx, [esp]
    c.edx = c.esp + 0x20u;  // 005DBE7D lea edx, [esp+0x20]
    W32(c.esp + 0xCu, 0x0u);  // 005DBE81 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 005DBE89 push eax
    Push(c, c.ecx);  // 005DBE8A push ecx
    Push(c, c.ecx);  // 005DBE8B push ecx
    c.eax = c.esp;  // 005DBE8C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DBE8E mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 005DBE92 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 005DBE98 xor eax, eax
    Push(c, c.eax);  // 005DBE9A push eax
    Push(c, c.ecx);  // 005DBE9B push ecx
    c.ecx = c.esp;  // 005DBE9C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DBE9E mov [esp+0x14], esp
    Push(c, c.edx);  // 005DBEA2 push edx
    CallAt(c, 0x0011D5E0, 0x005DBEA8);  // 005DBEA3 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 005DBEA8 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 005DBEAC mov edx, [esp+0x28]
    Push(c, c.eax);  // 005DBEB0 push eax
    Push(c, c.ecx);  // 005DBEB1 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005DBEB2 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 005DBEB6 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005DBEB8 mov [esp+0x38], esp
    Push(c, c.ecx);  // 005DBEBC push ecx
    W32(c.eax, c.ecx);  // 005DBEBD mov [eax], ecx
    c.eax = c.esp;  // 005DBEBF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005DBEC1 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 005DBEC5 mov [eax], edx
    CallAt(c, 0x005D09E0, 0x005DBECC);  // 005DBEC7 call 0x005D09E0
    c.esp = c.esp + 0x20u;  // 005DBECC add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 005DBECF lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005DBED3 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DBEE0);  // 005DBEDB call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005DBEE0 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005DBEE4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005DBEEB add esp, 0x10
    return Ret(c);  // 005DBEEE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BA640) { decomp::BroLvl_gela_EndOn_PlaySound_plant_bomb(ctx); }
DECOMP_FUNC(005BD600) { decomp::BroLvl_gela_WaitTriggerOff(ctx); }
DECOMP_FUNC(005BD720) { decomp::BroLvl_gela_GetEntArray_ScrWait_NotifyName_trigger(ctx); }
DECOMP_FUNC(005BD8D0) { decomp::BroLvl_gela_FindZone_GameApi_SetFloat34AndBump(ctx); }
DECOMP_FUNC(005BDB70) { decomp::BroLvl_gela_HashName_PlaySound_sound_done(ctx); }
DECOMP_FUNC(005BDD90) { decomp::BroLvl_gela_GetEntArray_RotateTo(ctx); }
DECOMP_FUNC(005BDE20) { decomp::BroLvl_gela_GetEntArray_RotateTo_5BDE20(ctx); }
DECOMP_FUNC(005BF0FD) { decomp::BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w(ctx); }
DECOMP_FUNC(005BF1FD) { decomp::BroLvl_gela_PlaySound_WaitTill_mf_star_10_30_w_5BF1FD(ctx); }
DECOMP_FUNC(005C0450) { decomp::BroLvl_gela_GetEntArray_ScrWait_NotifyName_jl11(ctx); }
DECOMP_FUNC(005C1010) { decomp::BroLvl_gela_WaitOnZone_WaitTriggerOff_gela_zone15(ctx); }
DECOMP_FUNC(005C1810) { decomp::BroLvl_gela_Wait_PlaySoundWithNotify(ctx); }
DECOMP_FUNC(005C4ECD) { decomp::BroLvl_gela_SetFlaggedAnimKnobAll_HandleNoteTracks(ctx); }
DECOMP_FUNC(005D5570) { decomp::BroLvl_gela_AnimGuysCall(ctx); }
DECOMP_FUNC(005D5690) { decomp::BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free_5D5690(ctx); }
DECOMP_FUNC(005D5E10) { decomp::BroLvl_gela_PtrVector_Assign_PROLOGUE_45C270_Free(ctx); }
DECOMP_FUNC(005DBD90) { decomp::BroLvl_gela_Call(ctx); }
DECOMP_FUNC(005DBE50) { decomp::BroLvl_gela_Call_5DBE50(ctx); }
