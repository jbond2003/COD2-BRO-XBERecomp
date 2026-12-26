// script / ORAN mission section, agent 2 round 36: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_MovePlayerViaScriptOrigin (0046A810): calls the script interface's Player_Teleport, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_Unlink, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_oran_MovePlayerViaScriptOrigin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046A810 push 0xFFFFFFFF
    Push(c, 0x33F45Du);  // 0046A812 push 0x33F45D
    c.eax = R32(c.fs_base);  // 0046A817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046A81D push eax
    W32(c.fs_base, c.esp);  // 0046A81E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0046A825 sub esp, 0x28
    c.eax = R32(0x921D04u);  // 0046A828 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 0046A82D mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0046A833 push esi
    c.ecx = c.esp + 0x3Cu;  // 0046A834 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0046A838 push ecx
    Push(c, c.eax);  // 0046A839 push eax
    CallAt(c, R32(0x9227F4u), 0x0046A840);  // 0046A83A call [0x009227F4]
    c.esp = c.esp + 0x8u;  // 0046A840 add esp, 0x08
    Push(c, 0x83AB88u);  // 0046A843 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0046A848 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046A851);  // 0046A84C call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0046A851 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0046A857 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0046A85D push eax
    c.ecx = c.esp + 0x18u;  // 0046A85E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046A862 push ecx
    W32(c.esp + 0x3Cu, 0x0u);  // 0046A863 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x0046A871);  // 0046A86B call [0x00922B20]
    c.edx = R32(c.eax);  // 0046A871 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0046A873 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046A877 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0046A87A mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046A87E mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0046A881 push 0x00
    c.eax = c.esp + 0x14u;  // 0046A883 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0046A887 push eax
    c.ecx = c.esp + 0x14u;  // 0046A888 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0046A88C push ecx
    W32(c.esp + 0x24u, c.edx);  // 0046A88D mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x0046A897);  // 0046A891 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0046A897 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0046A89A lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0046A89E mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0046A8A0 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A8AD);  // 0046A8A8 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0046A8AD mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0046A8B3 mov eax, [edx+0x7F8]
    Push(c, c.esi);  // 0046A8B9 push esi
    Push(c, c.eax);  // 0046A8BA push eax
    CallAt(c, R32(0x9224FCu), 0x0046A8C1);  // 0046A8BB call [0x009224FC]
    c.ecx = R32(0x921D04u);  // 0046A8C1 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0046A8C7 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 0046A8CD push edx
    c.eax = c.esp + 0x2Cu;  // 0046A8CE lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0046A8D2 push eax
    CallAt(c, R32(0x922B20u), 0x0046A8D9);  // 0046A8D3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046A8D9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046A8DB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046A8DE mov eax, [eax+0x08]
    Push(c, c.eax);  // 0046A8E1 push eax
    Push(c, c.edx);  // 0046A8E2 push edx
    Push(c, c.ecx);  // 0046A8E3 push ecx
    CallAt(c, R32(0x92249Cu), 0x0046A8EA);  // 0046A8E4 call [0x0092249C]
    Push(c, c.eax);  // 0046A8EA push eax
    CallAt(c, 0x0011E780, 0x0046A8F0);  // 0046A8EB call 0x0011E780
    c.ecx = R32(0x921D04u);  // 0046A8F0 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0046A8F6 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 0046A8FC push edx
    CallAt(c, R32(0x92250Cu), 0x0046A903);  // 0046A8FD call [0x0092250C]
    Push(c, 0x3C23D70Au);  // 0046A903 push 0x3C23D70A
    CallAt(c, 0x0011E4F0, 0x0046A90D);  // 0046A908 call 0x0011E4F0
    Push(c, c.esi);  // 0046A90D push esi
    CallAt(c, R32(0x922540u), 0x0046A914);  // 0046A90E call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 0046A914 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x2Cu;  // 0046A918 add esp, 0x2C
    c.esi = Pop(c);  // 0046A91B pop esi
    W32(c.fs_base, c.ecx);  // 0046A91C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0046A923 add esp, 0x34
    return Ret(c);  // 0046A926 ret
}

// BroLvl_oran_Wait_Call_ORA_E01L23_DEN_OnTheLeft (00471F00): calls Scr_Wait, BroLvl_oran_Call ("ORA_E01L23_DEN_OnTheLeft"), BroLvl_oran_Call ("ORA_E01L21_HAW_PrivateKel"), BroLvl_oran_Call ("ORA_E01L24_BLO_HereComesM"), Scr_Wait, BroLvl_oran_Call ("ORA_E01L27_BLO_IGotHimHey"), BroLvl_oran_Call ("ORA_E01L28_DEN_ShutUpAndK"), Scr_Wait, BroLvl_oran_Call ("ORA_E01L31_BLO_SargeIsNow")
void BroLvl_oran_Wait_Call_ORA_E01L23_DEN_OnTheLeft(X86Context& c) {
    Push(c, c.ecx);  // 00471F00 push ecx
    Push(c, 0x40800000u);  // 00471F01 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00471F0B);  // 00471F06 call 0x0011E4F0
    c.ecx = c.esp;  // 00471F0B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00471F0D mov [esp+0x04], esp
    Push(c, 0x7F9968u);  // 00471F11 push 0x7F9968
    CallAt(c, 0x0011EB50, 0x00471F1B);  // 00471F16 call 0x0011EB50
    Push(c, c.ecx);  // 00471F1B push ecx
    c.ecx = R32(0x921D04u);  // 00471F1C mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x948u);  // 00471F22 mov edx, [ecx+0x948]
    c.eax = c.esp;  // 00471F28 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00471F2A mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00471F2E mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00471F35);  // 00471F30 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 00471F35 add esp, 0x04
    c.ecx = c.esp;  // 00471F38 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00471F3A mov [esp+0x04], esp
    Push(c, 0x7F994Cu);  // 00471F3E push 0x7F994C
    CallAt(c, 0x0011EB50, 0x00471F48);  // 00471F43 call 0x0011EB50
    Push(c, c.ecx);  // 00471F48 push ecx
    c.ecx = R32(0x921D04u);  // 00471F49 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 00471F4F mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00471F55 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00471F57 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00471F5B mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00471F62);  // 00471F5D call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 00471F62 add esp, 0x04
    c.ecx = c.esp;  // 00471F65 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00471F67 mov [esp+0x04], esp
    Push(c, 0x7F9930u);  // 00471F6B push 0x7F9930
    CallAt(c, 0x0011EB50, 0x00471F75);  // 00471F70 call 0x0011EB50
    Push(c, c.ecx);  // 00471F75 push ecx
    c.ecx = R32(0x921D04u);  // 00471F76 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00471F7C mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00471F82 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00471F84 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00471F88 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00471F8F);  // 00471F8A call 0x00470FE0
    Push(c, 0x40000000u);  // 00471F8F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00471F99);  // 00471F94 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00471F99 add esp, 0x08
    c.ecx = c.esp;  // 00471F9C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00471F9E mov [esp+0x04], esp
    Push(c, 0x7F9914u);  // 00471FA2 push 0x7F9914
    CallAt(c, 0x0011EB50, 0x00471FAC);  // 00471FA7 call 0x0011EB50
    Push(c, c.ecx);  // 00471FAC push ecx
    c.ecx = R32(0x921D04u);  // 00471FAD mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00471FB3 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00471FB9 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00471FBB mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00471FBF mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00471FC6);  // 00471FC1 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 00471FC6 add esp, 0x04
    c.ecx = c.esp;  // 00471FC9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00471FCB mov [esp+0x04], esp
    Push(c, 0x7F98F8u);  // 00471FCF push 0x7F98F8
    CallAt(c, 0x0011EB50, 0x00471FD9);  // 00471FD4 call 0x0011EB50
    Push(c, c.ecx);  // 00471FD9 push ecx
    c.ecx = R32(0x921D04u);  // 00471FDA mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x948u);  // 00471FE0 mov edx, [ecx+0x948]
    c.eax = c.esp;  // 00471FE6 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00471FE8 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00471FEC mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00471FF3);  // 00471FEE call 0x00470FE0
    Push(c, 0x40800000u);  // 00471FF3 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00471FFD);  // 00471FF8 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00471FFD add esp, 0x08
    c.ecx = c.esp;  // 00472000 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00472002 mov [esp+0x04], esp
    Push(c, 0x7F98DCu);  // 00472006 push 0x7F98DC
    CallAt(c, 0x0011EB50, 0x00472010);  // 0047200B call 0x0011EB50
    Push(c, c.ecx);  // 00472010 push ecx
    c.ecx = R32(0x921D04u);  // 00472011 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00472017 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 0047201D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0047201F mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00472023 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x0047202A);  // 00472025 call 0x00470FE0
    c.esp = c.esp + 0xCu;  // 0047202A add esp, 0x0C
    return Ret(c);  // 0047202D ret
}

// BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270 (004735D0): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004735D0 push 0xFFFFFFFF
    Push(c, 0x33FEC6u);  // 004735D2 push 0x33FEC6
    c.eax = R32(c.fs_base);  // 004735D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004735DD push eax
    W32(c.fs_base, c.esp);  // 004735DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004735E5 sub esp, 0x0C
    Push(c, c.ebx);  // 004735E8 push ebx
    Push(c, c.esi);  // 004735E9 push esi
    Push(c, c.edi);  // 004735EA push edi
    c.ebx = 0u;  // 004735EB xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 004735ED mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004735F1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004735F5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004735F9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 004735FD push 0x04
    Push(c, 0x1u);  // 004735FF push 0x01
    c.ecx = c.esp + 0x14u;  // 00473601 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00473605 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0047360F);  // 0047360A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0047360F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 00473613 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 00473617 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0047361B push ecx
    c.eax = c.esp;  // 0047361C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047361E mov [esp+0x2C], esp
    W32(c.edi, c.esi);  // 00473622 mov [edi], esi
    c.ecx = R32(0x922E84u);  // 00473624 mov ecx, [0x00922E84]
    Push(c, c.edx);  // 0047362A push edx
    Push(c, c.ecx);  // 0047362B push ecx
    W32(c.eax, c.ecx);  // 0047362C mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 0047362E lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00473632 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00473634 mov [esp+0x34], esp
    Push(c, c.eax);  // 00473638 push eax
    CallAt(c, 0x0011D5E0, 0x0047363E);  // 00473639 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0047363E mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00473642 push ecx
    c.esp = c.esp - 0xCu;  // 00473643 sub esp, 0x0C
    c.ecx = c.esp;  // 00473646 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 00473648 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 0047364C mov [esp+0x50], esp
    Push(c, c.edx);  // 00473650 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00473651 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 00473656 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00473658 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0047365B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00473663);  // 0047365E call 0x0045C270
    Push(c, c.ecx);  // 00473663 push ecx
    c.eax = c.esp;  // 00473664 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00473666 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0047366A mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0047366C mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x00473676);  // 00473671 call 0x0016CE40
    Push(c, c.edi);  // 00473676 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00473677 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x00473680);  // 0047367B call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00473680 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 00473683 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00473687 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00473694);  // 0047368F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00473694 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00473698 pop edi
    c.esi = Pop(c);  // 00473699 pop esi
    W32(c.fs_base, c.ecx);  // 0047369A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004736A1 pop ebx
    c.esp = c.esp + 0x18u;  // 004736A2 add esp, 0x18
    return Ret(c);  // 004736A5 ret
}

// BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_4736B0 (004736B0): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_4736B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004736B0 push 0xFFFFFFFF
    Push(c, 0x33FEE8u);  // 004736B2 push 0x33FEE8
    c.eax = R32(c.fs_base);  // 004736B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004736BD push eax
    W32(c.fs_base, c.esp);  // 004736BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004736C5 sub esp, 0x0C
    Push(c, c.ebx);  // 004736C8 push ebx
    Push(c, c.esi);  // 004736C9 push esi
    Push(c, c.edi);  // 004736CA push edi
    c.ebx = 0u;  // 004736CB xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 004736CD mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004736D1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004736D5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004736D9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 004736DD push 0x04
    Push(c, 0x1u);  // 004736DF push 0x01
    c.ecx = c.esp + 0x14u;  // 004736E1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004736E5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x004736EF);  // 004736EA call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 004736EF mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 004736F3 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 004736F7 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004736FB push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 004736FC mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00473700 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00473702 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00473706 push ecx
    W32(c.edi, c.esi);  // 00473707 mov [edi], esi
    W32(c.eax, c.ecx);  // 00473709 mov [eax], ecx
    c.eax = c.esp;  // 0047370B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0047370D mov [esp+0x30], esp
    Push(c, c.ecx);  // 00473711 push ecx
    W32(c.eax, c.edx);  // 00473712 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 00473714 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00473718 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0047371A mov [esp+0x34], esp
    Push(c, c.eax);  // 0047371E push eax
    CallAt(c, 0x0011D5E0, 0x00473724);  // 0047371F call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00473724 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00473728 push ecx
    c.esp = c.esp - 0xCu;  // 00473729 sub esp, 0x0C
    c.ecx = c.esp;  // 0047372C mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0047372E lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 00473732 mov [esp+0x54], esp
    Push(c, c.edx);  // 00473736 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00473737 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0047373C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0047373E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00473741 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00473749);  // 00473744 call 0x0045C270
    Push(c, c.ecx);  // 00473749 push ecx
    c.eax = c.esp;  // 0047374A mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047374C mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00473750 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00473752 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x0047375C);  // 00473757 call 0x0016CF80
    Push(c, c.edi);  // 0047375C push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0047375D mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x00473766);  // 00473761 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00473766 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 00473769 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0047376D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047377A);  // 00473775 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0047377A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0047377E pop edi
    c.esi = Pop(c);  // 0047377F pop esi
    W32(c.fs_base, c.ecx);  // 00473780 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00473787 pop ebx
    c.esp = c.esp + 0x18u;  // 00473788 add esp, 0x18
    return Ret(c);  // 0047378B ret
}

// BroLvl_oran_DynArray_Resize_IsAlive (0047487D): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsAI, Scr_WaitFrames, Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_DynArray_Resize_IsAlive(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0047487D lea ecx, [ecx]
loc_00474880:
    c.ecx = R32(c.esp + 0x18u);  // 00474880 mov ecx, [esp+0x18]
    c.eax = 0u;  // 00474884 xor eax, eax
    SetLow8(c.ebx, 0u);  // 00474886 xor bl, bl
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0047488A setnle al
    if (c.eax == c.edi) goto loc_00474927;  // 0047488F jz 0x00474927
    c.esi = 0x1u;  // 00474895 mov esi, 0x01
    c.ebx = c.ebx;  // 0047489A lea ebx, [ebx]
loc_004748A0:
    c.ebp = c.esi - 0x1u;  // 004748A0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004748A5 jnb 0x004748AF
        c.eax = R32(c.esp + 0x10u);  // 004748A7 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 004748AB add eax, edi
        goto loc_004748C4;  // 004748AD jmp 0x004748C4
    }
    c.ecx = c.esi + 0x3u;  // 004748AF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004748B2 push ecx
    Push(c, c.esi);  // 004748B3 push esi
    c.ecx = c.esp + 0x18u;  // 004748B4 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004748BD);  // 004748B8 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004748BD mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 004748C1 lea eax, [edi+edx*1]
loc_004748C4:
    c.eax = R32(c.eax);  // 004748C4 mov eax, [eax]
    Push(c, c.eax);  // 004748C6 push eax
    CallAt(c, R32(0x922210u), 0x004748CD);  // 004748C7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004748CD add esp, 0x04
    if (c.eax == 0) goto loc_00474909;  // 004748D2 jz 0x00474909
    if (c.ebp < R32(c.esp + 0x18u)) {  // 004748D8 jnb 0x004748E2
        c.eax = R32(c.esp + 0x10u);  // 004748DA mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 004748DE add eax, edi
        goto loc_004748F7;  // 004748E0 jmp 0x004748F7
    }
    c.ecx = c.esi + 0x3u;  // 004748E2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004748E5 push ecx
    Push(c, c.esi);  // 004748E6 push esi
    c.ecx = c.esp + 0x18u;  // 004748E7 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004748F0);  // 004748EB call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004748F0 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 004748F4 lea eax, [edi+edx*1]
loc_004748F7:
    c.eax = R32(c.eax);  // 004748F7 mov eax, [eax]
    Push(c, c.eax);  // 004748F9 push eax
    CallAt(c, R32(0x92221Cu), 0x00474900);  // 004748FA call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 00474900 add esp, 0x04
    if (c.eax == 0) goto loc_00474909;  // 00474905 jz 0x00474909
    SetLow8(c.ebx, 0x1u);  // 00474907 mov bl, 0x01
loc_00474909:
    c.ecx = R32(c.esp + 0x18u);  // 00474909 mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 0047490D inc esi
    c.edx = 0u;  // 0047490E xor edx, edx
    c.eax = c.esi - 0x1u;  // 00474910 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00474913 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00474918 setl dl
    c.eax = c.edx;  // 0047491B mov eax, edx
    if (c.eax != 0) goto loc_004748A0;  // 0047491F jnz 0x004748A0
    c.edi = 0u;  // 00474925 xor edi, edi
loc_00474927:
    Push(c, c.edi);  // 00474927 push edi
    CallAt(c, 0x0011E540, 0x0047492D);  // 00474928 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0047492D add esp, 0x04
    if ((c.ebx & 0xFF) != 0) goto loc_00474880;  // 00474932 jnz 0x00474880
    c.eax = R32(c.esp + 0x10u);  // 00474938 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0047493E pop edi
    c.esi = Pop(c);  // 0047493F pop esi
    c.ebp = Pop(c);  // 00474940 pop ebp
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00474941 mov byte ptr [esp+0x18], bl
    c.ebx = Pop(c);  // 00474945 pop ebx
    if (ua != ub) {  // 00474946 jz 0x00474951
        Push(c, c.eax);  // 00474948 push eax
        CallAt(c, 0x002F5E10, 0x0047494E);  // 00474949 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047494E add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 00474951 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00474955 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474962);  // 0047495D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00474962 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00474966 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0047496D add esp, 0x18
    return Ret(c);  // 00474970 ret
}

// BroLvl_oran_2DEF95A4_ORAN_DynArray_Resize_ORA_E04LAH_BLO_coughingf (00478BE0): calls ScrField_2DEF95A4_ORAN (2 times), DynArray_Resize ("ORA_E04LAH_BLO_coughingf"), BroLvl_prologue_DynArray_At_Resize, ScrField_2DEF95A4_ORAN, BroLvl_oran_Call_474FA0 ("ORA_E04LAF_RED_coughingf")
void BroLvl_oran_2DEF95A4_ORAN_DynArray_Resize_ORA_E04LAH_BLO_coughingf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921D04u);  // 00478BE0 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 00478BE5 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 00478BEB push esi
    c.esi = R32(c.esp + 0xCu);  // 00478BEC mov esi, [esp+0x0C]
    ua = c.esi; ub = c.eax;
    Push(c, c.edi);  // 00478BF2 push edi
    if (ua == ub) goto loc_00478CAE;  // 00478BF3 jz 0x00478CAE
    Push(c, c.ecx);  // 00478BF9 push ecx
    c.eax = c.esp;  // 00478BFA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00478BFC mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00478C00 mov [eax], esi
    CallAt(c, 0x004701A0, 0x00478C07);  // 00478C02 call 0x004701A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00478C07 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00478C09 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00478CAE;  // 00478C0E jnz 0x00478CAE
    c.ecx = R32(0x921D04u);  // 00478C14 mov ecx, [0x00921D04]
    if (c.esi == R32(c.ecx + 0x850u)) {  // 00478C20 jnz 0x00478C3D
        Push(c, c.ecx);  // 00478C22 push ecx
        c.eax = c.esp;  // 00478C23 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00478C25 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 00478C29 mov [eax], esi
        CallAt(c, 0x004701A0, 0x00478C30);  // 00478C2B call 0x004701A0
        c.ecx = c.esp;  // 00478C30 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00478C32 mov [esp+0x14], esp
        Push(c, 0x7F9F7Cu);  // 00478C36 push 0x7F9F7C
        goto loc_00478C95;  // 00478C3B jmp 0x00478C95
    }
    c.eax = R32(c.ecx + 0x8D0u);  // 00478C3D mov eax, [ecx+0x8D0]
    ua = c.eax; ub = 0x2u;
    c.edi = c.ecx + 0x8C8u;  // 00478C46 lea edi, [ecx+0x8C8]
    if (ua <= ub) {  // 00478C4C jnbe 0x00478C5F
        Push(c, 0x6u);  // 00478C4E push 0x06
        Push(c, 0x3u);  // 00478C50 push 0x03
        c.ecx = c.edi;  // 00478C52 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00478C59);  // 00478C54 call 0x00015A90
        c.ecx = R32(0x921D04u);  // 00478C59 mov ecx, [0x00921D04]
    }
    c.eax = R32(c.edi);  // 00478C5F mov eax, [edi]
    c.edx = R32(c.eax + 0x8u);  // 00478C61 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 00478C64 add eax, 0x08
    if (c.esi != c.edx) {  // 00478C69 jz 0x00478C7C
        Push(c, 0x3u);  // 00478C6B push 0x03
        c.ecx = c.ecx + 0x8C8u;  // 00478C6D add ecx, 0x8C8
        CallAt(c, 0x0045CB70, 0x00478C78);  // 00478C73 call 0x0045CB70
        if (c.esi != R32(c.eax)) goto loc_00478CAE;  // 00478C7A jnz 0x00478CAE
    }
    Push(c, c.ecx);  // 00478C7C push ecx
    c.eax = c.esp;  // 00478C7D mov eax, esp
    W32(c.eax, c.esi);  // 00478C7F mov [eax], esi
    W32(c.esp + 0x14u, c.esp);  // 00478C81 mov [esp+0x14], esp
    CallAt(c, 0x004701A0, 0x00478C8A);  // 00478C85 call 0x004701A0
    W32(c.esp + 0x14u, c.esp);  // 00478C8A mov [esp+0x14], esp
    c.ecx = c.esp;  // 00478C8E mov ecx, esp
    Push(c, 0x7F9F60u);  // 00478C90 push 0x7F9F60
loc_00478C95:
    W8(c.eax, uint8_t(0x1u));  // 00478C95 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00478C9D);  // 00478C98 call 0x0011EB50
    Push(c, c.ecx);  // 00478C9D push ecx
    c.eax = c.esp;  // 00478C9E mov eax, esp
    W32(c.eax, c.esi);  // 00478CA0 mov [eax], esi
    W32(c.esp + 0x18u, c.esp);  // 00478CA2 mov [esp+0x18], esp
    CallAt(c, 0x00474FA0, 0x00478CAB);  // 00478CA6 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 00478CAB add esp, 0x08
loc_00478CAE:
    c.edi = Pop(c);  // 00478CAE pop edi
    c.esi = Pop(c);  // 00478CAF pop esi
    return Ret(c);  // 00478CB0 ret
}

// BroLvl_oran_Event1Axis (0047DED0): calls 0x47DAC0 ("event1_axis_group1"), 0x4745D0 ("event1_axis_group2"), 0x47DAC0 ("event1_panzers"); in an SEH frame, its script strings released
void BroLvl_oran_Event1Axis(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0047DED0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0047DED6 push 0xFFFFFFFF
    Push(c, 0x3409B4u);  // 0047DED8 push 0x3409B4
    Push(c, c.eax);  // 0047DEDD push eax
    c.eax = R32(0x921D04u);  // 0047DEDE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0047DEE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0047DEEA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0047DEEF push esi
    if (ua != 0) {  // 0047DEF0 jz 0x0047DEF7
        c.esi = c.eax + 0x4u;  // 0047DEF2 lea esi, [eax+0x04]
        goto loc_0047DEF9;  // 0047DEF5 jmp 0x0047DEF9
    }
    c.esi = 0u;  // 0047DEF7 xor esi, esi
loc_0047DEF9:
    Push(c, c.ecx);  // 0047DEF9 push ecx
    c.ecx = c.esp;  // 0047DEFA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047DEFC mov [esp+0x08], esp
    Push(c, 0x7FA45Cu);  // 0047DF00 push 0x7FA45C
    CallAt(c, 0x0011EB50, 0x0047DF0A);  // 0047DF05 call 0x0011EB50
    Push(c, c.ecx);  // 0047DF0A push ecx
    c.ecx = R32(c.esi);  // 0047DF0B mov ecx, [esi]
    c.eax = c.esp;  // 0047DF0D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0047DF0F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0047DF13 mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x0047DF1A);  // 0047DF15 call 0x0047DAC0
    c.eax = R32(0x921D04u);  // 0047DF1A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0047DF1F add esp, 0x08
    if (c.eax != 0) {  // 0047DF24 jz 0x0047DF2B
        c.esi = c.eax + 0x4u;  // 0047DF26 lea esi, [eax+0x04]
        goto loc_0047DF2D;  // 0047DF29 jmp 0x0047DF2D
    }
    c.esi = 0u;  // 0047DF2B xor esi, esi
loc_0047DF2D:
    Push(c, c.ecx);  // 0047DF2D push ecx
    W32(c.esp + 0x8u, c.esp);  // 0047DF2E mov [esp+0x08], esp
    c.eax = c.esp;  // 0047DF32 mov eax, esp
    Push(c, c.ecx);  // 0047DF34 push ecx
    c.ecx = c.esp;  // 0047DF35 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0047DF37 mov [esp+0x0C], esp
    Push(c, 0x7F8C94u);  // 0047DF3B push 0x7F8C94
    W8(c.eax, uint8_t(0x0u));  // 0047DF40 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0047DF48);  // 0047DF43 call 0x0011EB50
    Push(c, c.ecx);  // 0047DF48 push ecx
    c.ecx = c.esp;  // 0047DF49 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0047DF4B mov [esp+0x14], esp
    Push(c, 0x0u);  // 0047DF4F push 0x00
    W32(c.esp + 0x24u, 0x0u);  // 0047DF51 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5D0, 0x0047DF5E);  // 0047DF59 call 0x0011D5D0
    c.edx = R32(c.esi);  // 0047DF5E mov edx, [esi]
    Push(c, c.ecx);  // 0047DF60 push ecx
    c.eax = c.esp;  // 0047DF61 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0047DF63 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0047DF67 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0047DF69 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x004745D0, 0x0047DF76);  // 0047DF71 call 0x004745D0
    c.eax = R32(0x921D04u);  // 0047DF76 mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 0047DF7B add esp, 0x10
    if (c.eax != 0) {  // 0047DF80 jz 0x0047DF87
        c.esi = c.eax + 0x4u;  // 0047DF82 lea esi, [eax+0x04]
        goto loc_0047DF89;  // 0047DF85 jmp 0x0047DF89
    }
    c.esi = 0u;  // 0047DF87 xor esi, esi
loc_0047DF89:
    Push(c, c.ecx);  // 0047DF89 push ecx
    c.ecx = c.esp;  // 0047DF8A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0047DF8C mov [esp+0x0C], esp
    Push(c, 0x7FA44Cu);  // 0047DF90 push 0x7FA44C
    CallAt(c, 0x0011EB50, 0x0047DF9A);  // 0047DF95 call 0x0011EB50
    Push(c, c.ecx);  // 0047DF9A push ecx
    c.ecx = R32(c.esi);  // 0047DF9B mov ecx, [esi]
    c.eax = c.esp;  // 0047DF9D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0047DF9F mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0047DFA3 mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x0047DFAA);  // 0047DFA5 call 0x0047DAC0
    c.ecx = R32(c.esp + 0x14u);  // 0047DFAA mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0047DFAE add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0047DFB1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0047DFB8 pop esi
    c.esp = c.esp + 0x14u;  // 0047DFB9 add esp, 0x14
    return Ret(c);  // 0047DFBC ret
}

// BroLvl_oran_FindVehicleByTargetname_GetOrigin_convoy0 (004801A0): calls BroLvl_oran_FindVehicleByTargetname ("convoy0"), the script interface's ScrEnt_GetOrigin, BroScr_ForceShoot; in an SEH frame, its script strings released
void BroLvl_oran_FindVehicleByTargetname_GetOrigin_convoy0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004801A0 push 0xFFFFFFFF
    Push(c, 0x340B1Eu);  // 004801A2 push 0x340B1E
    c.eax = R32(c.fs_base);  // 004801A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004801AD push eax
    W32(c.fs_base, c.esp);  // 004801AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004801B5 sub esp, 0x28
    Push(c, c.ecx);  // 004801B8 push ecx
    c.ecx = c.esp;  // 004801B9 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004801BB mov [esp+0x08], esp
    Push(c, 0x7FA4C4u);  // 004801BF push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x004801C9);  // 004801C4 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 004801C9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004801CD push eax
    CallAt(c, 0x0047CCC0, 0x004801D3);  // 004801CE call 0x0047CCC0
    c.esp = c.esp + 0x4u;  // 004801D3 add esp, 0x04
    c.eax = c.esp;  // 004801D6 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004801D8 mov [esp+0x08], esp
    Push(c, c.ecx);  // 004801DC push ecx
    W32(c.eax, 0x1u);  // 004801DD mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 004801E3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004801E5 mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 004801E9 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 004801EF mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 004801F5 push ecx
    Push(c, c.ecx);  // 004801F6 push ecx
    c.ecx = c.esp;  // 004801F7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004801F9 mov [esp+0x18], esp
    Push(c, 0x0u);  // 004801FD push 0x00
    CallAt(c, 0x0011D5D0, 0x00480204);  // 004801FF call 0x0011D5D0
    c.edx = R32(c.esp + 0x10u);  // 00480204 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x83EE38u));  // 00480208 movss xmm0, dword ptr [0x0083EE38]
    Push(c, c.edx);  // 00480210 push edx
    c.eax = c.esp + 0x30u;  // 00480211 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00480215 push eax
    W32(c.esp + 0x48u, 0x0u);  // 00480216 mov dword ptr [esp+0x48], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048021E movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922B20u), 0x0048022A);  // 00480224 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0048022A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0048022C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0048022F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00480232 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00480236 mov ecx, [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0048023A movss xmm2, dword ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00480240 add esp, 0x08
    Push(c, c.ecx);  // 00480243 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00480244 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00480248 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 0048024E mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00480252 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF08u));  // 00480258 addss xmm0, [0x0083EF08]
    c.esp = c.esp - 0xCu;  // 00480260 sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00480263 movss [esp+0x30], xmm2
    c.eax = R32(c.esp + 0x30u);  // 00480269 mov eax, [esp+0x30]
    c.edx = c.esp;  // 0048026D mov edx, esp
    W32(c.edx, c.eax);  // 0048026F mov [edx], eax
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00480271 movss [esp+0x34], xmm1
    c.ecx = R32(c.esp + 0x34u);  // 00480277 mov ecx, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 0048027B mov [edx+0x04], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0048027E movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00480284 mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00480288 push ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 00480289 mov ecx, [esp+0x5C]
    W32(c.edx + 0x8u, c.eax);  // 0048028D mov [edx+0x08], eax
    c.eax = c.esp;  // 00480290 mov eax, esp
    c.edx = c.esp + 0x30u;  // 00480292 lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 00480296 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0048029A push edx
    W32(c.eax, c.ecx);  // 0048029B mov [eax], ecx
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0048029D mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x001D5410, 0x004802AA);  // 004802A5 call 0x001D5410
    c.ecx = R32(c.esp + 0x50u);  // 004802AA mov ecx, [esp+0x50]
    W32(c.fs_base, c.ecx);  // 004802AE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 004802B5 add esp, 0x5C
    return Ret(c);  // 004802B8 ret
}

// BroLvl_oran_ScrEnt_GetTargetname_HashScriptString (00491240): calls ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, PtrMap_Index_ORAN (2 times), the script interface's Ent_RotateYaw, Scr_WaitTill, the script interface's GScr_ConnectPaths, the script interface's GScr_DisconnectPaths; in an SEH frame, its script strings released
void BroLvl_oran_ScrEnt_GetTargetname_HashScriptString(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00491240 push 0xFFFFFFFF
    Push(c, 0x341913u);  // 00491242 push 0x341913
    c.eax = R32(c.fs_base);  // 00491247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049124D push eax
    W32(c.fs_base, c.esp);  // 0049124E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00491255 sub esp, 0x0C
    Push(c, c.esi);  // 00491258 push esi
    c.eax = c.esp + 0x8u;  // 00491259 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0049125D push eax
    c.ecx = c.esp + 0x24u;  // 0049125E lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x00491267);  // 00491262 call 0x00119EF0
    Push(c, c.eax);  // 00491267 push eax
    c.ecx = c.esp + 0x8u;  // 00491268 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0049126C push ecx
    W32(c.esp + 0x20u, 0x0u);  // 0049126D mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D8B0, 0x0049127A);  // 00491275 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0049127A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0049127D lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00491281 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049128E);  // 00491289 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0049128E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x4u;  // 00491294 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00491298 push edx
    c.ecx = c.ecx + 0x860u;  // 00491299 add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x004912A4);  // 0049129F call 0x004B2B20
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 004912A7 jz 0x00491311
        c.ecx = R32(0x921D04u);  // 004912A9 mov ecx, [0x00921D04]
        c.eax = c.esp + 0x4u;  // 004912AF lea eax, [esp+0x04]
        Push(c, c.eax);  // 004912B3 push eax
        c.ecx = c.ecx + 0x860u;  // 004912B4 add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x004912BF);  // 004912BA call 0x004B2B20
        c.ecx = R32(c.eax + 0x4u);  // 004912BF mov ecx, [eax+0x04]
        c.esi = R32(c.esp + 0x20u);  // 004912C2 mov esi, [esp+0x20]
        Push(c, 0x0u);  // 004912C6 push 0x00
        c.eax = c.eax + 0x4u;  // 004912C8 add eax, 0x04
        Push(c, 0x0u);  // 004912CB push 0x00
        Push(c, 0x3C23D70Au);  // 004912CD push 0x3C23D70A
        c.edx = c.ecx;  // 004912D2 mov edx, ecx
        Push(c, c.edx);  // 004912D4 push edx
        Push(c, c.esi);  // 004912D5 push esi
        W32(c.esp + 0x20u, c.ecx);  // 004912D6 mov [esp+0x20], ecx
        CallAt(c, R32(0x9227B0u), 0x004912E0);  // 004912DA call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 004912E0 add esp, 0x14
        c.eax = 0xAE6D9D1Du;  // 004912E3 mov eax, 0xAE6D9D1D
        Push(c, c.eax);  // 004912E8 push eax
        Push(c, c.ecx);  // 004912E9 push ecx
        c.eax = c.esp;  // 004912EA mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004912EC mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004912F0 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004912F7);  // 004912F2 call 0x0011E570
        Push(c, c.esi);  // 004912F7 push esi
        CallAt(c, R32(0x922574u), 0x004912FE);  // 004912F8 call [0x00922574]
        c.esp = c.esp + 0xCu;  // 004912FE add esp, 0x0C
        c.ecx = R32(c.esp + 0x10u);  // 00491301 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 00491305 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0049130C pop esi
        c.esp = c.esp + 0x18u;  // 0049130D add esp, 0x18
        return Ret(c);  // 00491310 ret
    }
    c.eax = R32(c.esp + 0x20u);  // 00491311 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00491315 push eax
    CallAt(c, R32(0x922570u), 0x0049131C);  // 00491316 call [0x00922570]
    c.ecx = R32(c.esp + 0x14u);  // 0049131C mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00491320 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00491323 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0049132A pop esi
    c.esp = c.esp + 0x18u;  // 0049132B add esp, 0x18
    return Ret(c);  // 0049132E ret
}

// LevelScript_oran_InternalMain (004AF520): calls the script interface's GScr_GetCvarInt ("artist"), the script interface's Cvar_SetFloatValue ("r_zfar"), Bro__load_gmi__main, BroScr_Nop, BroLvl_oran_BuildHashMaps, BroLvl_oran_RegisterFourKeys (2 times), BroLvl_oran_RegisterKey496290, BroLvl_oran_RegisterKey496320, BroLvl_oran_BuildHashMaps2, BroLvl_oran_InitHalftrackDriverTable, BroLvl_oran_InitHalftrackPassengerTable, BroLvl_oran_HalftrackPassenger2Anims, BroLvl_oran_HalftrackPassenger3Anims_4995B0, BroLvl_oran_InitHalftrackPassengerTable_499BE0, BroLvl_oran_InitHalftrackPassengerTable_49A2D0, BroLvl_oran_RegisterHalftrackGunnerAnims, BroLvl_oran_DeleteGarbage, BroLvl_oran_InitLevelSettings, BroLvl_oran_HandleSkipto, Scr_StartThreadFunctor1, the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's Scr_QueueNotify, a tail jump to 0x4AF3E0 (notify hashes 0x46700000, 0x45FA0000, 0x44160000, 0x3EB0A3D7, 0x3ED91687, 0x3EF8D4FE, 0x6AF1CDB2)
void LevelScript_oran_InternalMain(X86Context& c) {
    Push(c, 0x7F4CC4u);  // 004AF520 push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x004AF52B);  // 004AF525 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 004AF52B add esp, 0x04
    if (c.eax == 0x1u) {  // 004AF531 jnz 0x004AF547
        Push(c, 0x46700000u);  // 004AF533 push 0x46700000
        Push(c, 0x83C34Cu);  // 004AF538 push 0x83C34C
        CallAt(c, R32(0x9222ECu), 0x004AF543);  // 004AF53D call [0x009222EC]
        c.esp = c.esp + 0x8u;  // 004AF543 add esp, 0x08
        return Ret(c);  // 004AF546 ret
    }
    CallAt(c, 0x00148D10, 0x004AF54C);  // 004AF547 call 0x00148D10
    CallAt(c, 0x0011FF70, 0x004AF551);  // 004AF54C call 0x0011FF70
    CallAt(c, 0x004951A0, 0x004AF556);  // 004AF551 call 0x004951A0
    CallAt(c, 0x00495F10, 0x004AF55B);  // 004AF556 call 0x00495F10
    CallAt(c, 0x004960D0, 0x004AF560);  // 004AF55B call 0x004960D0
    CallAt(c, 0x00496290, 0x004AF565);  // 004AF560 call 0x00496290
    CallAt(c, 0x00496320, 0x004AF56A);  // 004AF565 call 0x00496320
    CallAt(c, 0x004963B0, 0x004AF56F);  // 004AF56A call 0x004963B0
    CallAt(c, 0x00498390, 0x004AF574);  // 004AF56F call 0x00498390
    CallAt(c, 0x00498890, 0x004AF579);  // 004AF574 call 0x00498890
    CallAt(c, 0x00498F80, 0x004AF57E);  // 004AF579 call 0x00498F80
    CallAt(c, 0x004995B0, 0x004AF583);  // 004AF57E call 0x004995B0
    CallAt(c, 0x00499BE0, 0x004AF588);  // 004AF583 call 0x00499BE0
    CallAt(c, 0x0049A2D0, 0x004AF58D);  // 004AF588 call 0x0049A2D0
    CallAt(c, 0x0049A9C0, 0x004AF592);  // 004AF58D call 0x0049A9C0
    c.eax = R32(0x921D04u);  // 004AF592 mov eax, [0x00921D04]
    W8(c.eax + 0x9D1u, uint8_t(0x0u));  // 004AF597 mov byte ptr [eax+0x9D1], 0x00
    CallAt(c, 0x00472CA0, 0x004AF5A3);  // 004AF59E call 0x00472CA0
    CallAt(c, 0x0046A6A0, 0x004AF5A8);  // 004AF5A3 call 0x0046A6A0
    CallAt(c, 0x004AD500, 0x004AF5AD);  // 004AF5A8 call 0x004AD500
    c.eax = R32(0x921D04u);  // 004AF5AD mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AF5B4 jz 0x004AF5BB
        c.ecx = c.eax + 0x4u;  // 004AF5B6 lea ecx, [eax+0x04]
        goto loc_004AF5BD;  // 004AF5B9 jmp 0x004AF5BD
    }
    c.ecx = 0u;  // 004AF5BB xor ecx, ecx
loc_004AF5BD:
    Push(c, c.ecx);  // 004AF5BD push ecx
    c.eax = c.esp;  // 004AF5BE mov eax, esp
    c.ecx = R32(c.ecx);  // 004AF5C0 mov ecx, [ecx]
    W32(c.eax, c.ecx);  // 004AF5C2 mov [eax], ecx
    Push(c, 0x4820E0u);  // 004AF5C4 push 0x4820E0
    Push(c, 0x0u);  // 004AF5C9 push 0x00
    Push(c, 0x0u);  // 004AF5CB push 0x00
    Push(c, 0x0u);  // 004AF5CD push 0x00
    Push(c, 0x0u);  // 004AF5CF push 0x00
    CallAt(c, 0x0011A910, 0x004AF5D6);  // 004AF5D1 call 0x0011A910
    Push(c, 0x45FA0000u);  // 004AF5D6 push 0x45FA0000
    Push(c, 0x44160000u);  // 004AF5DB push 0x44160000
    CallAt(c, R32(0x922A08u), 0x004AF5E6);  // 004AF5E0 call [0x00922A08]
    Push(c, 0x3EB0A3D7u);  // 004AF5E6 push 0x3EB0A3D7
    Push(c, 0x3ED91687u);  // 004AF5EB push 0x3ED91687
    Push(c, 0x3EF8D4FEu);  // 004AF5F0 push 0x3EF8D4FE
    CallAt(c, R32(0x922A10u), 0x004AF5FB);  // 004AF5F5 call [0x00922A10]
    c.esp = c.esp + 0x2Cu;  // 004AF5FB add esp, 0x2C
    c.eax = R32(0x921D04u);  // 004AF5FE mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AF605 jz 0x004AF60C
        c.eax = c.eax + 0x4u;  // 004AF607 add eax, 0x04
        goto loc_004AF60E;  // 004AF60A jmp 0x004AF60E
    }
    c.eax = 0u;  // 004AF60C xor eax, eax
loc_004AF60E:
    c.edx = R32(c.eax);  // 004AF60E mov edx, [eax]
    Push(c, 0x6AF1CDB2u);  // 004AF610 push 0x6AF1CDB2
    Push(c, c.edx);  // 004AF615 push edx
    CallAt(c, R32(0x9221A4u), 0x004AF61C);  // 004AF616 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004AF61C add esp, 0x08
    return Jump(c, 0x004AF3E0);  // 004AF61F jmp 0x004AF3E0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046A810) { decomp::BroLvl_oran_MovePlayerViaScriptOrigin(ctx); }
DECOMP_FUNC(00471F00) { decomp::BroLvl_oran_Wait_Call_ORA_E01L23_DEN_OnTheLeft(ctx); }
DECOMP_FUNC(004735D0) { decomp::BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270(ctx); }
DECOMP_FUNC(004736B0) { decomp::BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_4736B0(ctx); }
DECOMP_FUNC(0047487D) { decomp::BroLvl_oran_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(00478BE0) { decomp::BroLvl_oran_2DEF95A4_ORAN_DynArray_Resize_ORA_E04LAH_BLO_coughingf(ctx); }
DECOMP_FUNC(0047DED0) { decomp::BroLvl_oran_Event1Axis(ctx); }
DECOMP_FUNC(004801A0) { decomp::BroLvl_oran_FindVehicleByTargetname_GetOrigin_convoy0(ctx); }
DECOMP_FUNC(00491240) { decomp::BroLvl_oran_ScrEnt_GetTargetname_HashScriptString(ctx); }
DECOMP_FUNC(004AF520) { decomp::LevelScript_oran_InternalMain(ctx); }
