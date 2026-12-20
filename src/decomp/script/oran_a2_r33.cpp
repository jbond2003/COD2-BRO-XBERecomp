// script / ORAN mission section, agent 2 round 33: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_WaitTill_Level_EndMission_tunisia (0046A4B0): calls Scr_WaitTill, the script interface's Level_EndMission ("tunisia"); in an SEH frame, its script strings released
void BroLvl_oran_WaitTill_Level_EndMission_tunisia(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046A4B0 push 0xFFFFFFFF
    Push(c, 0x33F3F7u);  // 0046A4B2 push 0x33F3F7
    c.eax = R32(c.fs_base);  // 0046A4B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046A4BD push eax
    W32(c.fs_base, c.esp);  // 0046A4BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046A4C5 sub esp, 0x08
    c.eax = 0x8E7E31FCu;  // 0046A4C8 mov eax, 0x8E7E31FC
    Push(c, c.eax);  // 0046A4CD push eax
    Push(c, c.ecx);  // 0046A4CE push ecx
    c.ecx = R32(0x921D04u);  // 0046A4CF mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 0046A4D5 mov edx, [ecx+0x84C]
    c.eax = c.esp;  // 0046A4DB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0046A4DD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0046A4E1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046A4E8);  // 0046A4E3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046A4E8 add esp, 0x08
    Push(c, 0x82BC58u);  // 0046A4EB push 0x82BC58
    c.ecx = c.esp + 0x4u;  // 0046A4F0 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0046A4F9);  // 0046A4F4 call 0x0011EB50
    c.eax = c.esp;  // 0046A4F9 lea eax, [esp]
    Push(c, c.eax);  // 0046A4FC push eax
    W32(c.esp + 0x14u, 0x0u);  // 0046A4FD mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922434u), 0x0046A50B);  // 0046A505 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 0046A50B add esp, 0x04
    c.ecx = c.esp;  // 0046A50E lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A511 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A51E);  // 0046A519 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0046A51E mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0046A522 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0046A529 add esp, 0x14
    return Ret(c);  // 0046A52C ret
}

// BroLvl_oran_Ent_SetSightFlags_SetGoalPosFromNode (0046ACF0): calls the script interface's Ent_SetSightFlags, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's Ent_SetSightFlags, the script interface's Scr_QueueNotify
void BroLvl_oran_Ent_SetSightFlags_SetGoalPosFromNode(X86Context& c) {
    Push(c, c.esi);  // 0046ACF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0046ACF1 mov esi, [esp+0x08]
    Push(c, 0x1u);  // 0046ACF5 push 0x01
    Push(c, 0x1u);  // 0046ACF7 push 0x01
    Push(c, 0x1u);  // 0046ACF9 push 0x01
    Push(c, c.esi);  // 0046ACFB push esi
    CallAt(c, R32(0x9223A0u), 0x0046AD02);  // 0046ACFC call [0x009223A0]
    c.eax = c.esp + 0x1Cu;  // 0046AD02 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046AD06 push eax
    Push(c, c.esi);  // 0046AD07 push esi
    CallAt(c, R32(0x922688u), 0x0046AD0E);  // 0046AD08 call [0x00922688]
    c.esp = c.esp + 0x18u;  // 0046AD0E add esp, 0x18
    c.eax = 0x32304Cu;  // 0046AD11 mov eax, 0x32304C
    Push(c, c.eax);  // 0046AD16 push eax
    Push(c, c.ecx);  // 0046AD17 push ecx
    c.eax = c.esp;  // 0046AD18 mov eax, esp
    W32(c.eax, c.esi);  // 0046AD1A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046AD21);  // 0046AD1C call 0x0011E570
    Push(c, 0x0u);  // 0046AD21 push 0x00
    Push(c, 0x0u);  // 0046AD23 push 0x00
    Push(c, 0x0u);  // 0046AD25 push 0x00
    Push(c, c.esi);  // 0046AD27 push esi
    CallAt(c, R32(0x9223A0u), 0x0046AD2E);  // 0046AD28 call [0x009223A0]
    Push(c, 0xE42D32Cu);  // 0046AD2E push 0xE42D32C
    Push(c, c.esi);  // 0046AD33 push esi
    CallAt(c, R32(0x9221A4u), 0x0046AD3A);  // 0046AD34 call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0046AD3A add esp, 0x20
    c.esi = Pop(c);  // 0046AD3D pop esi
    return Ret(c);  // 0046AD3E ret
}

// BroLvl_oran_WaitTill_HashName_oran_MG_kill_zone (0046B6F0): calls Scr_WaitTill, Scr_HashName ("oran::MG_kill_zone"), the script interface's GScr_SetEntVar
void BroLvl_oran_WaitTill_HashName_oran_MG_kill_zone(X86Context& c) {
    Push(c, c.ecx);  // 0046B6F0 push ecx
    c.eax = R32(0x921D04u);  // 0046B6F1 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046B6F8 jz 0x0046B6FF
        c.ecx = c.eax + 0x4u;  // 0046B6FA lea ecx, [eax+0x04]
        goto loc_0046B701;  // 0046B6FD jmp 0x0046B701
    }
    c.ecx = 0u;  // 0046B6FF xor ecx, ecx
loc_0046B701:
    c.eax = 0x1BDC5C5Bu;  // 0046B701 mov eax, 0x1BDC5C5B
    Push(c, c.eax);  // 0046B706 push eax
    Push(c, c.ecx);  // 0046B707 push ecx
    c.ecx = R32(c.ecx);  // 0046B708 mov ecx, [ecx]
    c.eax = c.esp;  // 0046B70A mov eax, esp
    W32(c.eax, c.ecx);  // 0046B70C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046B713);  // 0046B70E call 0x0011E570
    c.edx = c.esp + 0x8u;  // 0046B713 lea edx, [esp+0x08]
    Push(c, 0x7F9110u);  // 0046B717 push 0x7F9110
    Push(c, c.edx);  // 0046B71C push edx
    CallAt(c, 0x0011D890, 0x0046B722);  // 0046B71D call 0x0011D890
    c.eax = R32(c.eax);  // 0046B722 mov eax, [eax]
    Push(c, c.eax);  // 0046B724 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0046B725 mov eax, [esp+0x1C]
    Push(c, 0xE2A210CFu);  // 0046B729 push 0xE2A210CF
    Push(c, c.eax);  // 0046B72E push eax
    CallAt(c, R32(0x9221BCu), 0x0046B735);  // 0046B72F call [0x009221BC]
    c.esp = c.esp + 0x20u;  // 0046B735 add esp, 0x20
    return Ret(c);  // 0046B738 ret
}

// BroLvl_oran_Wait_PlayAmbient (0046BDE0): calls Scr_Wait, the script interface's Scr_PlayAmbient; in an SEH frame, its script strings released
void BroLvl_oran_Wait_PlayAmbient(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046BDE0 push 0xFFFFFFFF
    Push(c, 0x33F5DBu);  // 0046BDE2 push 0x33F5DB
    c.eax = R32(c.fs_base);  // 0046BDE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046BDED push eax
    W32(c.fs_base, c.esp);  // 0046BDEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0046BDF5 push ecx
    Push(c, 0x41000000u);  // 0046BDF6 push 0x41000000
    CallAt(c, 0x0011E4F0, 0x0046BE00);  // 0046BDFB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046BE00 add esp, 0x04
    Push(c, 0x7F914Cu);  // 0046BE03 push 0x7F914C
    c.ecx = c.esp + 0x4u;  // 0046BE08 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0046BE11);  // 0046BE0C call 0x0011EB50
    c.eax = c.esp;  // 0046BE11 lea eax, [esp]
    Push(c, 0x40A00000u);  // 0046BE14 push 0x40A00000
    Push(c, c.eax);  // 0046BE19 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0046BE1A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922310u), 0x0046BE28);  // 0046BE22 call [0x00922310]
    c.esp = c.esp + 0x8u;  // 0046BE28 add esp, 0x08
    c.ecx = c.esp;  // 0046BE2B lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0046BE2E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046BE3B);  // 0046BE36 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0046BE3B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046BE3F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046BE46 add esp, 0x10
    return Ret(c);  // 0046BE49 ret
}

// BroLvl_oran_EndOn_WaitTill (0046CF90): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_HudSetTextByHash
void BroLvl_oran_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(0x921D04u);  // 0046CF90 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046CF97 jz 0x0046CF9E
        c.eax = c.eax + 0x4u;  // 0046CF99 add eax, 0x04
        goto loc_0046CFA0;  // 0046CF9C jmp 0x0046CFA0
    }
    c.eax = 0u;  // 0046CF9E xor eax, eax
loc_0046CFA0:
    c.eax = R32(c.eax);  // 0046CFA0 mov eax, [eax]
    Push(c, 0x9A0D43E2u);  // 0046CFA2 push 0x9A0D43E2
    Push(c, c.eax);  // 0046CFA7 push eax
    CallAt(c, R32(0x922188u), 0x0046CFAE);  // 0046CFA8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046CFAE add esp, 0x08
    c.eax = 0x566CC9F0u;  // 0046CFB1 mov eax, 0x566CC9F0
    Push(c, c.eax);  // 0046CFB6 push eax
    Push(c, c.ecx);  // 0046CFB7 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0046CFB8 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0046CFBC mov eax, esp
    W32(c.eax, c.ecx);  // 0046CFBE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046CFC5);  // 0046CFC0 call 0x0011E570
    Push(c, 0x6ACE91BCu);  // 0046CFC5 push 0x6ACE91BC
    CallAt(c, R32(0x922364u), 0x0046CFD0);  // 0046CFCA call [0x00922364]
    c.esp = c.esp + 0xCu;  // 0046CFD0 add esp, 0x0C
    return Ret(c);  // 0046CFD3 ret
}

// BroLvl_oran_EndOn_WaitTill_46D6C0 (0046D6C0): calls the script interface's Scr_EndOn (2 times), Scr_WaitTill, the script interface's GScr_Delete; sets to 1 the byte +0x8F0 of an object it holds (the level object for a notify)
void BroLvl_oran_EndOn_WaitTill_46D6C0(X86Context& c) {
    Push(c, c.esi);  // 0046D6C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0046D6C1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 0046D6C5 push 0x6730AE8
    Push(c, c.esi);  // 0046D6CA push esi
    CallAt(c, R32(0x922188u), 0x0046D6D1);  // 0046D6CB call [0x00922188]
    c.eax = R32(0x921D04u);  // 0046D6D1 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046D6D6 add esp, 0x08
    if (c.eax != 0) {  // 0046D6DB jz 0x0046D6E2
        c.eax = c.eax + 0x4u;  // 0046D6DD add eax, 0x04
        goto loc_0046D6E4;  // 0046D6E0 jmp 0x0046D6E4
    }
    c.eax = 0u;  // 0046D6E2 xor eax, eax
loc_0046D6E4:
    c.eax = R32(c.eax);  // 0046D6E4 mov eax, [eax]
    Push(c, 0x2DC647EFu);  // 0046D6E6 push 0x2DC647EF
    Push(c, c.eax);  // 0046D6EB push eax
    CallAt(c, R32(0x922188u), 0x0046D6F2);  // 0046D6EC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046D6F2 add esp, 0x08
    c.eax = 0x485DE552u;  // 0046D6F5 mov eax, 0x485DE552
    Push(c, c.eax);  // 0046D6FA push eax
    Push(c, c.ecx);  // 0046D6FB push ecx
    c.eax = c.esp;  // 0046D6FC mov eax, esp
    W32(c.eax, c.esi);  // 0046D6FE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046D705);  // 0046D700 call 0x0011E570
    Push(c, c.esi);  // 0046D705 push esi
    CallAt(c, R32(0x922540u), 0x0046D70C);  // 0046D706 call [0x00922540]
    c.eax = R32(0x921D04u);  // 0046D70C mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 0046D711 add esp, 0x0C
    W8(c.eax + 0x8F0u, uint8_t(0x1u));  // 0046D714 mov byte ptr [eax+0x8F0], 0x01
    c.esi = Pop(c);  // 0046D71B pop esi
    return Ret(c);  // 0046D71C ret
}

// BroLvl_oran_Call (00470FE0): calls 0x46B200; in an SEH frame, its script strings released
void BroLvl_oran_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00470FE0 push 0xFFFFFFFF
    Push(c, 0x33FC79u);  // 00470FE2 push 0x33FC79
    c.eax = R32(c.fs_base);  // 00470FE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00470FED push eax
    W32(c.fs_base, c.esp);  // 00470FEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00470FF5 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00470FF6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00470FFE movss [esp], xmm0
    c.eax = R32(c.esp);  // 00471003 mov eax, [esp]
    Push(c, c.eax);  // 00471006 push eax
    Push(c, c.ecx);  // 00471007 push ecx
    c.edx = c.esp + 0x20u;  // 00471008 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0047100C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047100E mov [esp+0x08], esp
    Push(c, c.edx);  // 00471012 push edx
    W32(c.esp + 0x18u, 0x0u);  // 00471013 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00471020);  // 0047101B call 0x0011D5E0
    Push(c, c.ecx);  // 00471020 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00471021 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00471025 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00471027 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0047102B mov [eax], ecx
    CallAt(c, 0x0046B200, 0x00471032);  // 0047102D call 0x0046B200
    c.esp = c.esp + 0xCu;  // 00471032 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00471035 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00471039 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00471046);  // 00471041 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00471046 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0047104A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00471051 add esp, 0x10
    return Ret(c);  // 00471054 ret
}

// BroLvl_oran_ORA_E03L01_HAW_KeepCloseB (00472030): calls 0x470FE0 ("ORA_E03L01_HAW_KeepCloseB"), 0x470FE0 ("ORA_E03L01a_DEN_WeGottaGe")
void BroLvl_oran_ORA_E03L01_HAW_KeepCloseB(X86Context& c) {
    Push(c, c.ecx);  // 00472030 push ecx
    Push(c, c.ecx);  // 00472031 push ecx
    c.ecx = c.esp;  // 00472032 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00472034 mov [esp+0x04], esp
    Push(c, 0x7F99A0u);  // 00472038 push 0x7F99A0
    CallAt(c, 0x0011EB50, 0x00472042);  // 0047203D call 0x0011EB50
    Push(c, c.ecx);  // 00472042 push ecx
    c.ecx = R32(0x921D04u);  // 00472043 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 00472049 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 0047204F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00472051 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00472055 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x0047205C);  // 00472057 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 0047205C add esp, 0x04
    c.ecx = c.esp;  // 0047205F mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00472061 mov [esp+0x04], esp
    Push(c, 0x7F9984u);  // 00472065 push 0x7F9984
    CallAt(c, 0x0011EB50, 0x0047206F);  // 0047206A call 0x0011EB50
    Push(c, c.ecx);  // 0047206F push ecx
    c.ecx = R32(0x921D04u);  // 00472070 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x948u);  // 00472076 mov edx, [ecx+0x948]
    c.eax = c.esp;  // 0047207C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0047207E mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00472082 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00472089);  // 00472084 call 0x00470FE0
    c.esp = c.esp + 0xCu;  // 00472089 add esp, 0x0C
    return Ret(c);  // 0047208C ret
}

// BroLvl_oran_Call_474FA0 (00474FA0): calls 0x470F70; in an SEH frame, its script strings released (the same code as BroLvl_prologue_Call_425640, 0x00425640, of PROLOGUE)
void BroLvl_oran_Call_474FA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00474FA0 push 0xFFFFFFFF
    Push(c, 0x3400C8u);  // 00474FA2 push 0x3400C8
    c.eax = R32(c.fs_base);  // 00474FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00474FAD push eax
    W32(c.fs_base, c.esp);  // 00474FAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00474FB5 push ecx
    c.eax = R32(0x922EB4u);  // 00474FB6 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00474FBB push eax
    Push(c, c.ecx);  // 00474FBC push ecx
    c.edx = c.esp + 0x20u;  // 00474FBD lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00474FC1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00474FC3 mov [esp+0x08], esp
    Push(c, c.edx);  // 00474FC7 push edx
    W32(c.esp + 0x18u, 0x0u);  // 00474FC8 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00474FD5);  // 00474FD0 call 0x0011D5E0
    Push(c, c.ecx);  // 00474FD5 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00474FD6 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00474FDA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00474FDC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00474FE0 mov [eax], ecx
    CallAt(c, 0x00470F70, 0x00474FE7);  // 00474FE2 call 0x00470F70
    c.esp = c.esp + 0xCu;  // 00474FE7 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00474FEA lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00474FEE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474FFB);  // 00474FF6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00474FFB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00474FFF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00475006 add esp, 0x10
    return Ret(c);  // 00475009 ret
}

// BroLvl_oran_EndOn_WaitTillNotify08D272E5 (0047A0F0): calls the script interface's Scr_EndOn, BroScr_WaitTillNotify08D272E5, 0x473D00, Mission_Call1580A0_Undef, Scr_WaitFrames
void BroLvl_oran_EndOn_WaitTillNotify08D272E5(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0047A0F0 mov eax, [0x00921D04]
    ua = c.eax;
    Push(c, c.esi);  // 0047A0F7 push esi
    Push(c, c.edi);  // 0047A0F8 push edi
    if (ua != 0) {  // 0047A0F9 jz 0x0047A100
        c.eax = c.eax + 0x4u;  // 0047A0FB add eax, 0x04
        goto loc_0047A102;  // 0047A0FE jmp 0x0047A102
    }
    c.eax = 0u;  // 0047A100 xor eax, eax
loc_0047A102:
    c.eax = R32(c.eax);  // 0047A102 mov eax, [eax]
    Push(c, 0xB5355FFu);  // 0047A104 push 0xB5355FF
    Push(c, c.eax);  // 0047A109 push eax
    CallAt(c, R32(0x922188u), 0x0047A110);  // 0047A10A call [0x00922188]
    c.edi = R32(c.esp + 0x18u);  // 0047A110 mov edi, [esp+0x18]
    c.esi = R32(c.esp + 0x14u);  // 0047A114 mov esi, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0047A118 add esp, 0x08
    goto loc_0047A120;  // 0047A11B jmp 0x0047A120
loc_0047A120:
    Push(c, c.ecx);  // 0047A120 push ecx
    c.eax = c.esp;  // 0047A121 mov eax, esp
    W32(c.eax, c.esi);  // 0047A123 mov [eax], esi
    CallAt(c, 0x00120630, 0x0047A12A);  // 0047A125 call 0x00120630
    c.eax = c.esp;  // 0047A12A mov eax, esp
    Push(c, c.edi);  // 0047A12C push edi
    Push(c, c.eax);  // 0047A12D push eax
    CallAt(c, 0x00473D00, 0x0047A133);  // 0047A12E call 0x00473D00
    c.esp = c.esp + 0x4u;  // 0047A133 add esp, 0x04
    c.eax = c.esp;  // 0047A136 mov eax, esp
    W32(c.eax, c.esi);  // 0047A138 mov [eax], esi
    CallAt(c, 0x00159DE0, 0x0047A13F);  // 0047A13A call 0x00159DE0
    Push(c, 0x0u);  // 0047A13F push 0x00
    CallAt(c, 0x0011E540, 0x0047A146);  // 0047A141 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0047A146 add esp, 0x0C
    goto loc_0047A120;  // 0047A149 jmp 0x0047A120
}

// BroLvl_oran_WaitTillNotify08D272E5_Mission_Call1580A0_Undef (0047A11D): calls BroScr_WaitTillNotify08D272E5, 0x473D00, Mission_Call1580A0_Undef, Scr_WaitFrames
void BroLvl_oran_WaitTillNotify08D272E5_Mission_Call1580A0_Undef(X86Context& c) {
    c.ecx = c.ecx;  // 0047A11D lea ecx, [ecx]
loc_0047A120:
    Push(c, c.ecx);  // 0047A120 push ecx
    c.eax = c.esp;  // 0047A121 mov eax, esp
    W32(c.eax, c.esi);  // 0047A123 mov [eax], esi
    CallAt(c, 0x00120630, 0x0047A12A);  // 0047A125 call 0x00120630
    c.eax = c.esp;  // 0047A12A mov eax, esp
    Push(c, c.edi);  // 0047A12C push edi
    Push(c, c.eax);  // 0047A12D push eax
    CallAt(c, 0x00473D00, 0x0047A133);  // 0047A12E call 0x00473D00
    c.esp = c.esp + 0x4u;  // 0047A133 add esp, 0x04
    c.eax = c.esp;  // 0047A136 mov eax, esp
    W32(c.eax, c.esi);  // 0047A138 mov [eax], esi
    CallAt(c, 0x00159DE0, 0x0047A13F);  // 0047A13A call 0x00159DE0
    Push(c, 0x0u);  // 0047A13F push 0x00
    CallAt(c, 0x0011E540, 0x0047A146);  // 0047A141 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0047A146 add esp, 0x0C
    goto loc_0047A120;  // 0047A149 jmp 0x0047A120
}

// BroLvl_oran_EndOn_StartThread4742A0_hanger3_entrance_guys (00480D70): calls the script interface's Scr_EndOn, 0x474830 ("hanger3_entrance_guys"), BroLvl_oran_StartThread4742A0 ("node_event4_hanger3_moveup_1_")
void BroLvl_oran_EndOn_StartThread4742A0_hanger3_entrance_guys(X86Context& c) {
    Push(c, c.ecx);  // 00480D70 push ecx
    c.eax = R32(0x921D04u);  // 00480D71 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00480D78 jz 0x00480D7F
        c.eax = c.eax + 0x4u;  // 00480D7A add eax, 0x04
        goto loc_00480D81;  // 00480D7D jmp 0x00480D81
    }
    c.eax = 0u;  // 00480D7F xor eax, eax
loc_00480D81:
    c.eax = R32(c.eax);  // 00480D81 mov eax, [eax]
    Push(c, 0x779727Du);  // 00480D83 push 0x779727D
    Push(c, c.eax);  // 00480D88 push eax
    CallAt(c, R32(0x922188u), 0x00480D8F);  // 00480D89 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00480D8F add esp, 0x08
    c.eax = 0xD786B4Cu;  // 00480D92 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00480D97 push eax
    Push(c, c.ecx);  // 00480D98 push ecx
    c.ecx = c.esp;  // 00480D99 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00480D9B mov [esp+0x08], esp
    Push(c, 0x7F9F48u);  // 00480D9F push 0x7F9F48
    CallAt(c, 0x0011EB50, 0x00480DA9);  // 00480DA4 call 0x0011EB50
    CallAt(c, 0x00474830, 0x00480DAE);  // 00480DA9 call 0x00474830
    LoadSS(c, 0, R32(0x83EB24u));  // 00480DAE movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 00480DB6 add esp, 0x04
    W32(c.esp + 0x4u, c.esp);  // 00480DB9 mov [esp+0x04], esp
    c.eax = c.esp;  // 00480DBD mov eax, esp
    Push(c, c.ecx);  // 00480DBF push ecx
    c.ecx = c.esp;  // 00480DC0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00480DC2 mov [esp+0x08], esp
    Push(c, 0x7FA5F0u);  // 00480DC6 push 0x7FA5F0
    W32(c.eax, c.xmm[0].u[0]);  // 00480DCB movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00480DD4);  // 00480DCF call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x00480DD9);  // 00480DD4 call 0x0047D7A0
    c.esp = c.esp + 0xCu;  // 00480DD9 add esp, 0x0C
    return Ret(c);  // 00480DDC ret
}

// BroLvl_oran_WaitTill_ReservePairs (00483490): calls Scr_WaitTill, BroLvl_oran_ReservePairs
void BroLvl_oran_WaitTill_ReservePairs(X86Context& c) {
    c.eax = R32(0x921D04u);  // 00483490 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00483497 jz 0x0048349E
        c.ecx = c.eax + 0x4u;  // 00483499 lea ecx, [eax+0x04]
        goto loc_004834A0;  // 0048349C jmp 0x004834A0
    }
    c.ecx = 0u;  // 0048349E xor ecx, ecx
loc_004834A0:
    c.eax = 0x1700B3A9u;  // 004834A0 mov eax, 0x1700B3A9
    Push(c, c.eax);  // 004834A5 push eax
    Push(c, c.ecx);  // 004834A6 push ecx
    c.ecx = R32(c.ecx);  // 004834A7 mov ecx, [ecx]
    c.eax = c.esp;  // 004834A9 mov eax, esp
    W32(c.eax, c.ecx);  // 004834AB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004834B2);  // 004834AD call 0x0011E570
    c.ecx = R32(0x921D04u);  // 004834B2 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004834B8 add esp, 0x08
    Push(c, 0x0u);  // 004834BB push 0x00
    Push(c, 0x0u);  // 004834BD push 0x00
    c.ecx = c.ecx + 0x908u;  // 004834BF add ecx, 0x908
    CallAt(c, 0x004B13E0, 0x004834CA);  // 004834C5 call 0x004B13E0
    return Ret(c);  // 004834CA ret
}

// BroLvl_oran_SoldierOpenDoor (00492400): calls BroLvl_oran_SoldierOpenDoor
void BroLvl_oran_SoldierOpenDoor(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00492400 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x18u);  // 00492405 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 00492409 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0049240D push eax
    Push(c, c.ecx);  // 0049240E push ecx
    Push(c, c.ecx);  // 0049240F push ecx
    c.eax = c.esp;  // 00492410 mov eax, esp
    W32(c.eax, c.edx);  // 00492412 mov [eax], edx
    c.eax = R32(c.esp + 0x1Cu);  // 00492414 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x14u);  // 00492418 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0049241C push eax
    Push(c, c.ecx);  // 0049241D push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0049241E mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00492422 mov eax, esp
    Push(c, c.edx);  // 00492424 push edx
    W32(c.eax, c.ecx);  // 00492425 mov [eax], ecx
    Push(c, c.ecx);  // 00492427 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00492428 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0049242C mov eax, esp
    W32(c.eax, c.ecx);  // 0049242E mov [eax], ecx
    CallAt(c, 0x004906C0, 0x00492435);  // 00492430 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00492435 add esp, 0x1C
    return Ret(c);  // 00492438 ret
}

// BroLvl_oran_SoldierOpenDoorQuiet (00492440): calls BroLvl_oran_SoldierOpenDoorQuiet
void BroLvl_oran_SoldierOpenDoorQuiet(X86Context& c) {
    LoadSS(c, 0, R32(0x83EDA4u));  // 00492440 movss xmm0, dword ptr [0x0083EDA4]
    c.edx = R32(c.esp + 0xCu);  // 00492448 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 0049244C push ecx
    c.eax = c.esp;  // 0049244D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0049244F movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 00492453 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 0049245B push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0049245C mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00492460 mov eax, esp
    W32(c.eax, c.ecx);  // 00492462 mov [eax], ecx
    Push(c, c.ecx);  // 00492464 push ecx
    c.eax = c.esp;  // 00492465 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00492467 movss [eax], xmm0
    Push(c, c.ecx);  // 0049246B push ecx
    c.eax = c.esp;  // 0049246C mov eax, esp
    W32(c.eax, c.edx);  // 0049246E mov [eax], edx
    c.eax = R32(c.esp + 0x18u);  // 00492470 mov eax, [esp+0x18]
    Push(c, c.eax);  // 00492474 push eax
    Push(c, c.ecx);  // 00492475 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00492476 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0049247A mov eax, esp
    W32(c.eax, c.ecx);  // 0049247C mov [eax], ecx
    CallAt(c, 0x00490C40, 0x00492483);  // 0049247E call 0x00490C40
    c.esp = c.esp + 0x18u;  // 00492483 add esp, 0x18
    return Ret(c);  // 00492486 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046A4B0) { decomp::BroLvl_oran_WaitTill_Level_EndMission_tunisia(ctx); }
DECOMP_FUNC(0046ACF0) { decomp::BroLvl_oran_Ent_SetSightFlags_SetGoalPosFromNode(ctx); }
DECOMP_FUNC(0046B6F0) { decomp::BroLvl_oran_WaitTill_HashName_oran_MG_kill_zone(ctx); }
DECOMP_FUNC(0046BDE0) { decomp::BroLvl_oran_Wait_PlayAmbient(ctx); }
DECOMP_FUNC(0046CF90) { decomp::BroLvl_oran_EndOn_WaitTill(ctx); }
DECOMP_FUNC(0046D6C0) { decomp::BroLvl_oran_EndOn_WaitTill_46D6C0(ctx); }
DECOMP_FUNC(00470FE0) { decomp::BroLvl_oran_Call(ctx); }
DECOMP_FUNC(00472030) { decomp::BroLvl_oran_ORA_E03L01_HAW_KeepCloseB(ctx); }
DECOMP_FUNC(00474FA0) { decomp::BroLvl_oran_Call_474FA0(ctx); }
DECOMP_FUNC(0047A0F0) { decomp::BroLvl_oran_EndOn_WaitTillNotify08D272E5(ctx); }
DECOMP_FUNC(0047A11D) { decomp::BroLvl_oran_WaitTillNotify08D272E5_Mission_Call1580A0_Undef(ctx); }
DECOMP_FUNC(00480D70) { decomp::BroLvl_oran_EndOn_StartThread4742A0_hanger3_entrance_guys(ctx); }
DECOMP_FUNC(00483490) { decomp::BroLvl_oran_WaitTill_ReservePairs(ctx); }
DECOMP_FUNC(00492400) { decomp::BroLvl_oran_SoldierOpenDoor(ctx); }
DECOMP_FUNC(00492440) { decomp::BroLvl_oran_SoldierOpenDoorQuiet(ctx); }
