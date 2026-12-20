// script / PIANLUPO mission section, agent 2 round 35: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_pianlupo_EndOnString_Actor_SetAllowedStances_death (00603F20): calls Scr_EndOnString ("death"), the script interface's Actor_SetAllowedStances, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetInt_7e8, the script interface's ScrEnt_SetHealth, Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's GScr_IsAlive, the script interface's ScrSentient_SetFloat_18, Scr_Wait, the script interface's GScr_IsAlive
void BroLvl_pianlupo_EndOnString_Actor_SetAllowedStances_death(X86Context& c) {
    Push(c, c.esi);  // 00603F20 push esi
    c.esi = R32(c.esp + 0x8u);  // 00603F21 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 00603F25 push 0x831F60
    Push(c, c.ecx);  // 00603F2A push ecx
    c.eax = c.esp;  // 00603F2B mov eax, esp
    W32(c.eax, c.esi);  // 00603F2D mov [eax], esi
    CallAt(c, 0x0011D930, 0x00603F34);  // 00603F2F call 0x0011D930
    Push(c, 0xC1165808u);  // 00603F34 push 0xC1165808
    Push(c, 0xC1165808u);  // 00603F39 push 0xC1165808
    Push(c, 0x70B89A4u);  // 00603F3E push 0x70B89A4
    Push(c, c.esi);  // 00603F43 push esi
    CallAt(c, R32(0x922710u), 0x00603F4A);  // 00603F44 call [0x00922710]
    Push(c, 0x41000000u);  // 00603F4A push 0x41000000
    Push(c, c.esi);  // 00603F4F push esi
    CallAt(c, R32(0x922DF4u), 0x00603F56);  // 00603F50 call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00603F56 push 0x461C4000
    Push(c, c.esi);  // 00603F5B push esi
    CallAt(c, R32(0x922D0Cu), 0x00603F62);  // 00603F5C call [0x00922D0C]
    Push(c, 0x0u);  // 00603F62 push 0x00
    Push(c, c.esi);  // 00603F64 push esi
    CallAt(c, R32(0x922D24u), 0x00603F6B);  // 00603F65 call [0x00922D24]
    Push(c, 0x1u);  // 00603F6B push 0x01
    Push(c, c.esi);  // 00603F6D push esi
    CallAt(c, R32(0x922D14u), 0x00603F74);  // 00603F6E call [0x00922D14]
    Push(c, 0xAu);  // 00603F74 push 0x0A
    Push(c, c.esi);  // 00603F76 push esi
    CallAt(c, R32(0x922B94u), 0x00603F7D);  // 00603F77 call [0x00922B94]
    c.esp = c.esp + 0x40u;  // 00603F7D add esp, 0x40
    Push(c, 0x40E00000u);  // 00603F80 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x00603F8A);  // 00603F85 call 0x0011E4F0
    Push(c, 0x0u);  // 00603F8A push 0x00
    Push(c, c.esi);  // 00603F8C push esi
    CallAt(c, R32(0x922D14u), 0x00603F93);  // 00603F8D call [0x00922D14]
    Push(c, c.esi);  // 00603F93 push esi
    CallAt(c, R32(0x922210u), 0x00603F9A);  // 00603F94 call [0x00922210]
    c.esp = c.esp + 0x10u;  // 00603F9A add esp, 0x10
    if (c.eax == 0) goto loc_00603FC5;  // 00603F9F jz 0x00603FC5
loc_00603FA1:
    Push(c, 0x41000000u);  // 00603FA1 push 0x41000000
    Push(c, c.esi);  // 00603FA6 push esi
    CallAt(c, R32(0x922DF4u), 0x00603FAD);  // 00603FA7 call [0x00922DF4]
    Push(c, 0x3F800000u);  // 00603FAD push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00603FB7);  // 00603FB2 call 0x0011E4F0
    Push(c, c.esi);  // 00603FB7 push esi
    CallAt(c, R32(0x922210u), 0x00603FBE);  // 00603FB8 call [0x00922210]
    c.esp = c.esp + 0x10u;  // 00603FBE add esp, 0x10
    if (c.eax != 0) goto loc_00603FA1;  // 00603FC3 jnz 0x00603FA1
loc_00603FC5:
    c.esi = Pop(c);  // 00603FC5 pop esi
    return Ret(c);  // 00603FC6 ret
}

// BroLvl_pianlupo_EndOn_GetAngles (00604290): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_pianlupo_EndOn_GetAngles(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 00604290 mov eax, [0x00921F04]
    c.esp = c.esp - 0x30u;  // 00604295 sub esp, 0x30
    ua = c.eax;
    Push(c, c.ebx);  // 0060429A push ebx
    Push(c, c.esi);  // 0060429B push esi
    Push(c, c.edi);  // 0060429C push edi
    if (ua != 0) {  // 0060429D jz 0x006042A4
        c.eax = c.eax + 0x4u;  // 0060429F add eax, 0x04
        goto loc_006042A6;  // 006042A2 jmp 0x006042A6
    }
    c.eax = 0u;  // 006042A4 xor eax, eax
loc_006042A6:
    c.eax = R32(c.eax);  // 006042A6 mov eax, [eax]
    Push(c, 0x674B4D0Au);  // 006042A8 push 0x674B4D0A
    Push(c, c.eax);  // 006042AD push eax
    CallAt(c, R32(0x922188u), 0x006042B4);  // 006042AE call [0x00922188]
    c.ebx = R32(c.esp + 0x4Cu);  // 006042B4 mov ebx, [esp+0x4C]
    c.esi = R32(c.esp + 0x48u);  // 006042B8 mov esi, [esp+0x48]
    c.edi = 0x54E3B2B6u;  // 006042BC mov edi, 0x54E3B2B6
loc_006042C1:
    c.esp = c.esp + 0x8u;  // 006042C1 add esp, 0x08
    c.eax = c.esp + 0x24u;  // 006042C4 lea eax, [esp+0x24]
    Push(c, c.esi);  // 006042C8 push esi
    Push(c, c.eax);  // 006042C9 push eax
    CallAt(c, R32(0x922BA0u), 0x006042D0);  // 006042CA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006042D0 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006042D2 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 006042D6 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 006042D9 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006042DD mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 006042E0 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 006042E4 push esi
    Push(c, c.ecx);  // 006042E5 push ecx
    W32(c.esp + 0x24u, c.eax);  // 006042E6 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x006042F0);  // 006042EA call [0x00922B20]
    c.edx = R32(c.eax);  // 006042F0 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 006042F2 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 006042F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 006042F9 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006042FD mov edx, [eax+0x08]
    Push(c, c.ebx);  // 00604300 push ebx
    c.eax = c.esp + 0x20u;  // 00604301 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00604305 push eax
    c.ecx = c.esp + 0x30u;  // 00604306 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060430A push ecx
    Push(c, 0x54E3B2B6u);  // 0060430B push 0x54E3B2B6
    Push(c, c.esi);  // 00604310 push esi
    W32(c.esp + 0x44u, c.edx);  // 00604311 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x0060431B);  // 00604315 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060431B add esp, 0x24
    Push(c, c.edi);  // 0060431E push edi
    Push(c, c.ecx);  // 0060431F push ecx
    c.eax = c.esp;  // 00604320 mov eax, esp
    W32(c.eax, c.esi);  // 00604322 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00604329);  // 00604324 call 0x0011E570
    goto loc_006042C1;  // 00604329 jmp 0x006042C1
}

// BroLvl_pianlupo_HashName_WaitTillArgs_kick (00604460): calls Scr_HashName ("kick"), Scr_HashName ("animdone"), Scr_WaitTillArgs, the script interface's GScr_PlaySound ("Door_Kick_Metal"), the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_pianlupo_HashName_WaitTillArgs_kick(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00604460 push 0xFFFFFFFF
    Push(c, 0x35310Au);  // 00604462 push 0x35310A
    c.eax = R32(c.fs_base);  // 00604467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060446D push eax
    W32(c.fs_base, c.esp);  // 0060446E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00604475 sub esp, 0x0C
    Push(c, c.esi);  // 00604478 push esi
    Push(c, c.ecx);  // 00604479 push ecx
    c.eax = c.esp;  // 0060447A mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0060447C mov [esp+0x08], esp
    Push(c, c.ecx);  // 00604480 push ecx
    W32(c.eax, 0x0u);  // 00604481 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00604487 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00604489 mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 0060448D mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x10u;  // 00604493 lea eax, [esp+0x10]
    Push(c, 0x7FADECu);  // 00604497 push 0x7FADEC
    Push(c, c.eax);  // 0060449C push eax
    CallAt(c, 0x0011D890, 0x006044A2);  // 0060449D call 0x0011D890
    c.ecx = R32(c.eax);  // 006044A2 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006044A4 add esp, 0x08
    Push(c, c.ecx);  // 006044A7 push ecx
    c.edx = c.esp + 0x18u;  // 006044A8 lea edx, [esp+0x18]
    Push(c, 0x83AEA4u);  // 006044AC push 0x83AEA4
    Push(c, c.edx);  // 006044B1 push edx
    CallAt(c, 0x0011D890, 0x006044B7);  // 006044B2 call 0x0011D890
    c.eax = R32(c.eax);  // 006044B7 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 006044B9 add esp, 0x08
    Push(c, c.eax);  // 006044BC push eax
    Push(c, c.ecx);  // 006044BD push ecx
    c.ecx = R32(c.esp + 0x38u);  // 006044BE mov ecx, [esp+0x38]
    c.eax = c.esp;  // 006044C2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006044C4 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006044C8 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x006044CF);  // 006044CA call 0x0011E650
    c.esp = c.esp + 0x14u;  // 006044CF add esp, 0x14
    Push(c, 0x80B694u);  // 006044D2 push 0x80B694
    c.ecx = c.esp + 0x28u;  // 006044D7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006044E0);  // 006044DB call 0x0011EB50
    c.esi = R32(c.esp + 0x20u);  // 006044E0 mov esi, [esp+0x20]
    Push(c, 0x0u);  // 006044E4 push 0x00
    Push(c, 0x0u);  // 006044E6 push 0x00
    Push(c, 0x0u);  // 006044E8 push 0x00
    c.edx = c.esp + 0x30u;  // 006044EA lea edx, [esp+0x30]
    Push(c, c.edx);  // 006044EE push edx
    Push(c, c.esi);  // 006044EF push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 006044F0 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x006044FE);  // 006044F8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006044FE add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00604501 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00604505 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00604512);  // 0060450D call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00604512 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 00604517 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0060451C push 0x3F000000
    Push(c, 0x42B40000u);  // 00604521 push 0x42B40000
    Push(c, c.esi);  // 00604526 push esi
    CallAt(c, R32(0x9227B0u), 0x0060452D);  // 00604527 call [0x009227B0]
    c.ecx = R32(c.esp + 0x24u);  // 0060452D mov ecx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 00604531 add esp, 0x14
    W32(c.fs_base, c.ecx);  // 00604534 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060453B pop esi
    c.esp = c.esp + 0x18u;  // 0060453C add esp, 0x18
    return Ret(c);  // 0060453F ret
}

// BroLvl_pianlupo_Wait_GetEntArray_ev8_arty_sound (006056E0): calls Scr_Wait, the script interface's GScr_GetEntArray ("ev8_arty_sound"), the script interface's GScr_PlayLoopSound ("PIA_Artillery_2"), Scr_WaitTill, the script interface's GScr_StopSound; in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_GetEntArray_ev8_arty_sound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006056E0 push 0xFFFFFFFF
    Push(c, 0x3532D4u);  // 006056E2 push 0x3532D4
    c.eax = R32(c.fs_base);  // 006056E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006056ED push eax
    W32(c.fs_base, c.esp);  // 006056EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006056F5 sub esp, 0x08
    Push(c, c.esi);  // 006056F8 push esi
    Push(c, c.edi);  // 006056F9 push edi
    Push(c, 0x3F800000u);  // 006056FA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00605704);  // 006056FF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00605704 add esp, 0x04
    Push(c, 0x80E0ACu);  // 00605707 push 0x80E0AC
    c.ecx = c.esp + 0xCu;  // 0060570C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00605715);  // 00605710 call 0x0011EB50
    Push(c, 0x0u);  // 00605715 push 0x00
    Push(c, 0x0u);  // 00605717 push 0x00
    Push(c, 0x0u);  // 00605719 push 0x00
    c.eax = c.esp + 0x14u;  // 0060571B lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0060571F push 0xD786B4C
    Push(c, c.eax);  // 00605724 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00605725 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00605733);  // 0060572D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00605733 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00605736 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0060573A mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060573C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00605749);  // 00605744 call 0x0011D640
    Push(c, 0x80E09Cu);  // 00605749 push 0x80E09C
    c.ecx = c.esp + 0x10u;  // 0060574E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00605757);  // 00605752 call 0x0011EB50
    Push(c, 0x0u);  // 00605757 push 0x00
    Push(c, 0x0u);  // 00605759 push 0x00
    Push(c, 0x25635B90u);  // 0060575B push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 00605760 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00605764 push ecx
    Push(c, c.esi);  // 00605765 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 00605766 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221E4u), 0x00605774);  // 0060576E call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00605774 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00605777 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0060577B mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060577D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060578A);  // 00605785 call 0x0011D640
    c.eax = 0x25635B90u;  // 0060578A mov eax, 0x25635B90
    Push(c, c.eax);  // 0060578F push eax
    Push(c, c.ecx);  // 00605790 push ecx
    c.eax = c.esp;  // 00605791 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00605793 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00605797 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060579E);  // 00605799 call 0x0011E570
    Push(c, c.edi);  // 0060579E push edi
    CallAt(c, R32(0x9221ECu), 0x006057A5);  // 0060579F call [0x009221EC]
    c.ecx = R32(c.esp + 0x1Cu);  // 006057A5 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 006057A9 add esp, 0x0C
    c.edi = Pop(c);  // 006057AC pop edi
    W32(c.fs_base, c.ecx);  // 006057AD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006057B4 pop esi
    c.esp = c.esp + 0x14u;  // 006057B5 add esp, 0x14
    return Ret(c);  // 006057B8 ret
}

// BroLvl_pianlupo_Event5RuinsTrigger1 (0060A510): calls the script interface's GScr_FindZone ("piano_lupo_zone10"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig1", "trigger"), ScrWait_NotifyName, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5RuinsTrigger1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060A510 push 0xFFFFFFFF
    Push(c, 0x353798u);  // 0060A512 push 0x353798
    c.eax = R32(c.fs_base);  // 0060A517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060A51D push eax
    W32(c.fs_base, c.esp);  // 0060A51E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0060A525 sub esp, 0x08
    Push(c, c.esi);  // 0060A528 push esi
    Push(c, 0x80E3E4u);  // 0060A529 push 0x80E3E4
    c.ecx = c.esp + 0x8u;  // 0060A52E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060A537);  // 0060A532 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0060A537 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0060A53B push eax
    W32(c.esp + 0x18u, 0x0u);  // 0060A53C mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x0060A54A);  // 0060A544 call [0x00922494]
    Push(c, c.eax);  // 0060A54A push eax
    CallAt(c, 0x0011E780, 0x0060A550);  // 0060A54B call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0060A550 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0060A553 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060A557 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060A564);  // 0060A55F call 0x0011D640
    Push(c, 0x80E3CCu);  // 0060A564 push 0x80E3CC
    c.ecx = c.esp + 0xCu;  // 0060A569 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060A572);  // 0060A56D call 0x0011EB50
    Push(c, 0x83AA58u);  // 0060A572 push 0x83AA58
    Push(c, c.ecx);  // 0060A577 push ecx
    W32(c.esp + 0xCu, c.esp);  // 0060A578 mov [esp+0x0C], esp
    c.esi = c.esp;  // 0060A57C mov esi, esp
    Push(c, 0x0u);  // 0060A57E push 0x00
    Push(c, 0x0u);  // 0060A580 push 0x00
    Push(c, 0x0u);  // 0060A582 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0060A584 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060A588 push 0xD786B4C
    Push(c, c.ecx);  // 0060A58D push ecx
    W32(c.esp + 0x30u, 0x1u);  // 0060A58E mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0060A59C);  // 0060A596 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060A59C add esp, 0x14
    W32(c.esi, c.eax);  // 0060A59F mov [esi], eax
    CallAt(c, 0x0011E750, 0x0060A5A6);  // 0060A5A1 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060A5A6 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0060A5A9 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060A5AD mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060A5BA);  // 0060A5B5 call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 0060A5BA mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0060A5BE push edx
    CallAt(c, R32(0x922540u), 0x0060A5C5);  // 0060A5BF call [0x00922540]
    c.ecx = R32(c.esp + 0x10u);  // 0060A5C5 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0060A5C9 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0060A5CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060A5D3 pop esi
    c.esp = c.esp + 0x14u;  // 0060A5D4 add esp, 0x14
    return Ret(c);  // 0060A5D7 ret
}

// BroLvl_pianlupo_AttachM1ToRightHand_ScrPathNode_GetAngles (0060AF90): calls BroLvl_pianlupo_AttachM1ToRightHand, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, BroLvl_pianlupo_DetachM1FromRightHand
void BroLvl_pianlupo_AttachM1ToRightHand_ScrPathNode_GetAngles(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 0060AF90 sub esp, 0x3C
    Push(c, c.esi);  // 0060AF93 push esi
    c.esi = R32(c.esp + 0x44u);  // 0060AF94 mov esi, [esp+0x44]
    Push(c, c.ecx);  // 0060AF98 push ecx
    c.eax = c.esp;  // 0060AF99 mov eax, esp
    W32(c.eax, c.esi);  // 0060AF9B mov [eax], esi
    CallAt(c, 0x00606FF0, 0x0060AFA2);  // 0060AF9D call 0x00606FF0
    c.eax = R32(c.esp + 0x4Cu);  // 0060AFA2 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 0060AFA6 push eax
    c.ecx = c.esp + 0x30u;  // 0060AFA7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060AFAB push ecx
    CallAt(c, R32(0x922AC0u), 0x0060AFB2);  // 0060AFAC call [0x00922AC0]
    c.edx = R32(c.eax);  // 0060AFB2 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0060AFB4 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060AFB8 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0060AFBB mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060AFBF mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 0060AFC2 lea eax, [esp+0x40]
    Push(c, c.esi);  // 0060AFC6 push esi
    Push(c, c.eax);  // 0060AFC7 push eax
    W32(c.esp + 0x2Cu, c.edx);  // 0060AFC8 mov [esp+0x2C], edx
    CallAt(c, R32(0x922B20u), 0x0060AFD2);  // 0060AFCC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060AFD2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0060AFD4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060AFD7 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0060AFDA mov [esp+0x18], ecx
    c.ecx = R32(0x8C9FF8u);  // 0060AFDE mov ecx, [0x008C9FF8]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0060AFE4 movss xmm2, dword ptr [esp+0x18]
    Push(c, c.ecx);  // 0060AFEA push ecx
    W32(c.esp + 0x20u, c.edx);  // 0060AFEB mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0060AFEF movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 0060AFF5 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0060AFF9 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECCCu);  // 0060AFFF subss xmm0, [0x0083ECCC]
    c.edx = c.esp + 0x28u;  // 0060B007 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0060B00B push edx
    c.eax = c.esp + 0x38u;  // 0060B00C lea eax, [esp+0x38]
    Push(c, c.eax);  // 0060B010 push eax
    Push(c, 0x54E3B2B6u);  // 0060B011 push 0x54E3B2B6
    Push(c, c.esi);  // 0060B016 push esi
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0060B017 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0060B01D movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0060B023 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9224C0u), 0x0060B02F);  // 0060B029 call [0x009224C0]
    c.esp = c.esp + 0x28u;  // 0060B02F add esp, 0x28
    c.eax = 0x54E3B2B6u;  // 0060B032 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0060B037 push eax
    Push(c, c.ecx);  // 0060B038 push ecx
    c.eax = c.esp;  // 0060B039 mov eax, esp
    W32(c.eax, c.esi);  // 0060B03B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060B042);  // 0060B03D call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0060B042 add esp, 0x04
    c.eax = c.esp;  // 0060B045 mov eax, esp
    W32(c.eax, c.esi);  // 0060B047 mov [eax], esi
    CallAt(c, 0x006070B0, 0x0060B04E);  // 0060B049 call 0x006070B0
    c.esp = c.esp + 0x4u;  // 0060B04E add esp, 0x04
    c.esi = Pop(c);  // 0060B051 pop esi
    c.esp = c.esp + 0x3Cu;  // 0060B052 add esp, 0x3C
    return Ret(c);  // 0060B055 ret
}

// BroLvl_pianlupo_GetEntArray_PlayLoopSound_ev4_arty_sound (0060DCD0): calls the script interface's GScr_GetEntArray ("ev4_arty_sound"), the script interface's GScr_PlayLoopSound ("PIA_Artillery_1"), Scr_WaitTill, the script interface's GScr_StopSound; in an SEH frame, its script strings released
void BroLvl_pianlupo_GetEntArray_PlayLoopSound_ev4_arty_sound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060DCD0 push 0xFFFFFFFF
    Push(c, 0x353BFEu);  // 0060DCD2 push 0x353BFE
    c.eax = R32(c.fs_base);  // 0060DCD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060DCDD push eax
    W32(c.fs_base, c.esp);  // 0060DCDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0060DCE5 sub esp, 0x08
    Push(c, c.esi);  // 0060DCE8 push esi
    Push(c, c.edi);  // 0060DCE9 push edi
    Push(c, 0x80EB28u);  // 0060DCEA push 0x80EB28
    c.ecx = c.esp + 0xCu;  // 0060DCEF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060DCF8);  // 0060DCF3 call 0x0011EB50
    Push(c, 0x0u);  // 0060DCF8 push 0x00
    Push(c, 0x0u);  // 0060DCFA push 0x00
    Push(c, 0x0u);  // 0060DCFC push 0x00
    c.eax = c.esp + 0x14u;  // 0060DCFE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0060DD02 push 0xD786B4C
    Push(c, c.eax);  // 0060DD07 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0060DD08 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060DD16);  // 0060DD10 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060DD16 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0060DD19 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0060DD1D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060DD1F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060DD2C);  // 0060DD27 call 0x0011D640
    Push(c, 0x80EB18u);  // 0060DD2C push 0x80EB18
    c.ecx = c.esp + 0x10u;  // 0060DD31 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060DD3A);  // 0060DD35 call 0x0011EB50
    Push(c, 0x0u);  // 0060DD3A push 0x00
    Push(c, 0x0u);  // 0060DD3C push 0x00
    Push(c, 0x25635B90u);  // 0060DD3E push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 0060DD43 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0060DD47 push ecx
    Push(c, c.esi);  // 0060DD48 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 0060DD49 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221E4u), 0x0060DD57);  // 0060DD51 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0060DD57 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0060DD5A lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0060DD5E mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060DD60 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060DD6D);  // 0060DD68 call 0x0011D640
    c.eax = 0x25635B90u;  // 0060DD6D mov eax, 0x25635B90
    Push(c, c.eax);  // 0060DD72 push eax
    Push(c, c.ecx);  // 0060DD73 push ecx
    c.eax = c.esp;  // 0060DD74 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060DD76 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0060DD7A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060DD81);  // 0060DD7C call 0x0011E570
    Push(c, c.edi);  // 0060DD81 push edi
    CallAt(c, R32(0x9221ECu), 0x0060DD88);  // 0060DD82 call [0x009221EC]
    c.ecx = R32(c.esp + 0x1Cu);  // 0060DD88 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0060DD8C add esp, 0x0C
    c.edi = Pop(c);  // 0060DD8F pop edi
    W32(c.fs_base, c.ecx);  // 0060DD90 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060DD97 pop esi
    c.esp = c.esp + 0x14u;  // 0060DD98 add esp, 0x14
    return Ret(c);  // 0060DD9B ret
}

// BroLvl_pianlupo_GetEntArray_WaitTill_ev5_hano_sound (0060EFE0): calls the script interface's GScr_GetEntArray ("ev5_hano_sound"), Scr_WaitTill, the script interface's GScr_PlaySound ("PIA_Hanomag_Ruins"); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetEntArray_WaitTill_ev5_hano_sound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060EFE0 push 0xFFFFFFFF
    Push(c, 0x353CE2u);  // 0060EFE2 push 0x353CE2
    c.eax = R32(c.fs_base);  // 0060EFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060EFED push eax
    W32(c.fs_base, c.esp);  // 0060EFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0060EFF5 sub esp, 0x0C
    Push(c, c.esi);  // 0060EFF8 push esi
    Push(c, 0x80ECD8u);  // 0060EFF9 push 0x80ECD8
    c.ecx = c.esp + 0x8u;  // 0060EFFE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060F007);  // 0060F002 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0060F007 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0060F00C push eax
    Push(c, c.ecx);  // 0060F00D push ecx
    W32(c.esp + 0x14u, c.esp);  // 0060F00E mov [esp+0x14], esp
    c.esi = c.esp;  // 0060F012 mov esi, esp
    Push(c, 0x0u);  // 0060F014 push 0x00
    Push(c, 0x0u);  // 0060F016 push 0x00
    Push(c, 0x0u);  // 0060F018 push 0x00
    c.eax = c.esp + 0x18u;  // 0060F01A lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0060F01E push 0xD786B4C
    Push(c, c.eax);  // 0060F023 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0060F024 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060F032);  // 0060F02C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060F032 add esp, 0x14
    W32(c.esi, c.eax);  // 0060F035 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0060F03C);  // 0060F037 call 0x0011E570
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060F03C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0060F03F add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0060F042 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0060F046 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0060F04F);  // 0060F04A call 0x0011D640
    Push(c, 0x80ECC4u);  // 0060F04F push 0x80ECC4
    c.ecx = c.esp + 0xCu;  // 0060F054 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060F05D);  // 0060F058 call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 0060F05D mov edx, [esp+0x20]
    Push(c, 0x0u);  // 0060F061 push 0x00
    Push(c, 0x0u);  // 0060F063 push 0x00
    Push(c, 0x0u);  // 0060F065 push 0x00
    c.ecx = c.esp + 0x14u;  // 0060F067 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060F06B push ecx
    Push(c, c.edx);  // 0060F06C push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0060F06D mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0060F07B);  // 0060F075 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060F07B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0060F07E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0060F082 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0060F08B);  // 0060F086 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0060F08B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0060F08F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060F096 pop esi
    c.esp = c.esp + 0x18u;  // 0060F097 add esp, 0x18
    return Ret(c);  // 0060F09A ret
}

// BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end (0060F2D0): calls the script interface's Scr_EndOn, Scr_EndOnString ("ev5_mg end"), ScrWait_NotifyName ("goal"), the script interface's GScr_GetEntArray ("ev5_mg1_gun"), the script interface's Scr_ActorUseTurret, the script interface's GScr_Turret_SetMode, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060F2D0 push 0xFFFFFFFF
    Push(c, 0x353D16u);  // 0060F2D2 push 0x353D16
    c.eax = R32(c.fs_base);  // 0060F2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060F2DD push eax
    W32(c.fs_base, c.esp);  // 0060F2DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060F2E5 push ecx
    Push(c, c.esi);  // 0060F2E6 push esi
    Push(c, c.edi);  // 0060F2E7 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0060F2E8 mov edi, [esp+0x1C]
    Push(c, 0x6730AE8u);  // 0060F2EC push 0x6730AE8
    Push(c, c.edi);  // 0060F2F1 push edi
    CallAt(c, R32(0x922188u), 0x0060F2F8);  // 0060F2F2 call [0x00922188]
    c.eax = R32(0x921F04u);  // 0060F2F8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060F2FD add esp, 0x08
    if (c.eax != 0) {  // 0060F302 jz 0x0060F309
        c.ecx = c.eax + 0x4u;  // 0060F304 lea ecx, [eax+0x04]
        goto loc_0060F30B;  // 0060F307 jmp 0x0060F30B
    }
    c.ecx = 0u;  // 0060F309 xor ecx, ecx
loc_0060F30B:
    Push(c, 0x80ED04u);  // 0060F30B push 0x80ED04
    Push(c, c.ecx);  // 0060F310 push ecx
    c.ecx = R32(c.ecx);  // 0060F311 mov ecx, [ecx]
    c.eax = c.esp;  // 0060F313 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060F315 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0060F319 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0060F320);  // 0060F31B call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0060F320 add esp, 0x08
    Push(c, 0x83AD18u);  // 0060F323 push 0x83AD18
    Push(c, c.ecx);  // 0060F328 push ecx
    c.eax = c.esp;  // 0060F329 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060F32B mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0060F32F mov [eax], edi
    CallAt(c, 0x0011E750, 0x0060F336);  // 0060F331 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060F336 add esp, 0x08
    Push(c, 0x80ECF8u);  // 0060F339 push 0x80ECF8
    c.ecx = c.esp + 0x20u;  // 0060F33E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0060F347);  // 0060F342 call 0x0011EB50
    Push(c, 0x0u);  // 0060F347 push 0x00
    Push(c, 0x0u);  // 0060F349 push 0x00
    Push(c, 0x0u);  // 0060F34B push 0x00
    c.edx = c.esp + 0x28u;  // 0060F34D lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0060F351 push 0xD786B4C
    Push(c, c.edx);  // 0060F356 push edx
    W32(c.esp + 0x28u, 0x0u);  // 0060F357 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060F365);  // 0060F35F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060F365 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0060F368 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0060F36C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060F36E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F37B);  // 0060F376 call 0x0011D640
    goto loc_0060F380;  // 0060F37B jmp 0x0060F380
loc_0060F380:
    Push(c, c.esi);  // 0060F380 push esi
    Push(c, c.edi);  // 0060F381 push edi
    CallAt(c, R32(0x92272Cu), 0x0060F388);  // 0060F382 call [0x0092272C]
    Push(c, 0xDC26D84Cu);  // 0060F388 push 0xDC26D84C
    Push(c, c.esi);  // 0060F38D push esi
    CallAt(c, R32(0x922584u), 0x0060F394);  // 0060F38E call [0x00922584]
    Push(c, 0x3F800000u);  // 0060F394 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0060F39E);  // 0060F399 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0060F39E add esp, 0x14
    goto loc_0060F380;  // 0060F3A1 jmp 0x0060F380
}

// BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end_60F510 (0060F510): calls the script interface's Scr_EndOn, Scr_EndOnString ("ev5_mg end"), ScrWait_NotifyName ("goal"), the script interface's GScr_GetEntArray ("ev5_mg2_gun"), the script interface's Scr_ActorUseTurret, the script interface's GScr_Turret_SetMode, Scr_Wait; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end, 0x0060F2D0, of PIANLUPO)
void BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end_60F510(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060F510 push 0xFFFFFFFF
    Push(c, 0x353D4Cu);  // 0060F512 push 0x353D4C
    c.eax = R32(c.fs_base);  // 0060F517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060F51D push eax
    W32(c.fs_base, c.esp);  // 0060F51E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060F525 push ecx
    Push(c, c.esi);  // 0060F526 push esi
    Push(c, c.edi);  // 0060F527 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0060F528 mov edi, [esp+0x1C]
    Push(c, 0x6730AE8u);  // 0060F52C push 0x6730AE8
    Push(c, c.edi);  // 0060F531 push edi
    CallAt(c, R32(0x922188u), 0x0060F538);  // 0060F532 call [0x00922188]
    c.eax = R32(0x921F04u);  // 0060F538 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060F53D add esp, 0x08
    if (c.eax != 0) {  // 0060F542 jz 0x0060F549
        c.ecx = c.eax + 0x4u;  // 0060F544 lea ecx, [eax+0x04]
        goto loc_0060F54B;  // 0060F547 jmp 0x0060F54B
    }
    c.ecx = 0u;  // 0060F549 xor ecx, ecx
loc_0060F54B:
    Push(c, 0x80ED04u);  // 0060F54B push 0x80ED04
    Push(c, c.ecx);  // 0060F550 push ecx
    c.ecx = R32(c.ecx);  // 0060F551 mov ecx, [ecx]
    c.eax = c.esp;  // 0060F553 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060F555 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0060F559 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0060F560);  // 0060F55B call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0060F560 add esp, 0x08
    Push(c, 0x83AD18u);  // 0060F563 push 0x83AD18
    Push(c, c.ecx);  // 0060F568 push ecx
    c.eax = c.esp;  // 0060F569 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060F56B mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0060F56F mov [eax], edi
    CallAt(c, 0x0011E750, 0x0060F576);  // 0060F571 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060F576 add esp, 0x08
    Push(c, 0x80ED30u);  // 0060F579 push 0x80ED30
    c.ecx = c.esp + 0x20u;  // 0060F57E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0060F587);  // 0060F582 call 0x0011EB50
    Push(c, 0x0u);  // 0060F587 push 0x00
    Push(c, 0x0u);  // 0060F589 push 0x00
    Push(c, 0x0u);  // 0060F58B push 0x00
    c.edx = c.esp + 0x28u;  // 0060F58D lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0060F591 push 0xD786B4C
    Push(c, c.edx);  // 0060F596 push edx
    W32(c.esp + 0x28u, 0x0u);  // 0060F597 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060F5A5);  // 0060F59F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060F5A5 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0060F5A8 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0060F5AC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060F5AE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F5BB);  // 0060F5B6 call 0x0011D640
    goto loc_0060F5C0;  // 0060F5BB jmp 0x0060F5C0
loc_0060F5C0:
    Push(c, c.esi);  // 0060F5C0 push esi
    Push(c, c.edi);  // 0060F5C1 push edi
    CallAt(c, R32(0x92272Cu), 0x0060F5C8);  // 0060F5C2 call [0x0092272C]
    Push(c, 0xDC26D84Cu);  // 0060F5C8 push 0xDC26D84C
    Push(c, c.esi);  // 0060F5CD push esi
    CallAt(c, R32(0x922584u), 0x0060F5D4);  // 0060F5CE call [0x00922584]
    Push(c, 0x3F800000u);  // 0060F5D4 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0060F5DE);  // 0060F5D9 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0060F5DE add esp, 0x14
    goto loc_0060F5C0;  // 0060F5E1 jmp 0x0060F5C0
}

// BroLvl_pianlupo_GetEntArray_WaitTill_ev5_fc_hax (0060FA80): calls the script interface's GScr_GetEntArray ("ev5_fc_hax"), Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released
void BroLvl_pianlupo_GetEntArray_WaitTill_ev5_fc_hax(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060FA80 push 0xFFFFFFFF
    Push(c, 0x353DAEu);  // 0060FA82 push 0x353DAE
    c.eax = R32(c.fs_base);  // 0060FA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060FA8D push eax
    W32(c.fs_base, c.esp);  // 0060FA8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0060FA95 sub esp, 0x08
    Push(c, c.esi);  // 0060FA98 push esi
    Push(c, 0x80ED84u);  // 0060FA99 push 0x80ED84
    c.ecx = c.esp + 0x8u;  // 0060FA9E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060FAA7);  // 0060FAA2 call 0x0011EB50
    Push(c, 0x0u);  // 0060FAA7 push 0x00
    Push(c, 0x0u);  // 0060FAA9 push 0x00
    Push(c, 0x0u);  // 0060FAAB push 0x00
    c.eax = c.esp + 0x10u;  // 0060FAAD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0060FAB1 push 0xD786B4C
    Push(c, c.eax);  // 0060FAB6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0060FAB7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060FAC5);  // 0060FABF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060FAC5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0060FAC8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060FACC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060FACE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060FADB);  // 0060FAD6 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0060FADB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0060FAE0 push eax
    Push(c, c.ecx);  // 0060FAE1 push ecx
    c.eax = c.esp;  // 0060FAE2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0060FAE4 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0060FAE8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060FAEF);  // 0060FAEA call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0060FAEF add esp, 0x04
    c.ecx = c.esp;  // 0060FAF2 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0060FAF4 mov [esp+0x08], esp
    Push(c, 0x80ED80u);  // 0060FAF8 push 0x80ED80
    CallAt(c, 0x0011EB50, 0x0060FB02);  // 0060FAFD call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0060FB02 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060FB06 push ecx
    CallAt(c, 0x001AA3B0, 0x0060FB0C);  // 0060FB07 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 0060FB0C mov edx, [0x00921F04]
    Push(c, c.eax);  // 0060FB12 push eax
    c.eax = R32(c.edx + 0x7F8u);  // 0060FB13 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0060FB19 push eax
    CallAt(c, R32(0x922618u), 0x0060FB20);  // 0060FB1A call [0x00922618]
    c.ecx = R32(c.esp + 0x1Cu);  // 0060FB20 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0060FB24 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0060FB27 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060FB2E pop esi
    c.esp = c.esp + 0x14u;  // 0060FB2F add esp, 0x14
    return Ret(c);  // 0060FB32 ret
}

// BroLvl_pianlupo_GetEntArray_ScrWait_NotifyName_ev6_tank_far_delete_trig (00610A00): calls the script interface's GScr_GetEntArray ("ev6_tank_far_delete_trig", "trigger"), ScrWait_NotifyName, the script interface's Scr_QueueNotify, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x52ED8999); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetEntArray_ScrWait_NotifyName_ev6_tank_far_delete_trig(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00610A00 push 0xFFFFFFFF
    Push(c, 0x353E8Au);  // 00610A02 push 0x353E8A
    c.eax = R32(c.fs_base);  // 00610A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00610A0D push eax
    W32(c.fs_base, c.esp);  // 00610A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00610A15 sub esp, 0x08
    Push(c, c.esi);  // 00610A18 push esi
    Push(c, 0x80EEC4u);  // 00610A19 push 0x80EEC4
    c.ecx = c.esp + 0x8u;  // 00610A1E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00610A27);  // 00610A22 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00610A27 push 0x83AA58
    Push(c, c.ecx);  // 00610A2C push ecx
    W32(c.esp + 0x10u, c.esp);  // 00610A2D mov [esp+0x10], esp
    c.esi = c.esp;  // 00610A31 mov esi, esp
    Push(c, 0x0u);  // 00610A33 push 0x00
    Push(c, 0x0u);  // 00610A35 push 0x00
    Push(c, 0x0u);  // 00610A37 push 0x00
    c.eax = c.esp + 0x18u;  // 00610A39 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00610A3D push 0xD786B4C
    Push(c, c.eax);  // 00610A42 push eax
    W32(c.esp + 0x30u, 0x0u);  // 00610A43 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x00610A51);  // 00610A4B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00610A51 add esp, 0x14
    W32(c.esi, c.eax);  // 00610A54 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00610A5B);  // 00610A56 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00610A5B add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00610A5E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00610A62 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00610A6F);  // 00610A6A call 0x0011D640
    c.eax = R32(0x921F04u);  // 00610A6F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00610A76 jz 0x00610A7D
        c.eax = c.eax + 0x4u;  // 00610A78 add eax, 0x04
        goto loc_00610A7F;  // 00610A7B jmp 0x00610A7F
    }
    c.eax = 0u;  // 00610A7D xor eax, eax
loc_00610A7F:
    c.ecx = R32(c.eax);  // 00610A7F mov ecx, [eax]
    Push(c, 0x52ED8999u);  // 00610A81 push 0x52ED8999
    Push(c, c.ecx);  // 00610A86 push ecx
    CallAt(c, R32(0x9221A4u), 0x00610A8D);  // 00610A87 call [0x009221A4]
    c.edx = R32(c.esp + 0x24u);  // 00610A8D mov edx, [esp+0x24]
    Push(c, c.edx);  // 00610A91 push edx
    CallAt(c, R32(0x922540u), 0x00610A98);  // 00610A92 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 00610A98 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00610A9C add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00610A9F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00610AA6 pop esi
    c.esp = c.esp + 0x14u;  // 00610AA7 add esp, 0x14
    return Ret(c);  // 00610AAA ret
}

// BroLvl_pianlupo_Wait_RandomIntRange (00623B30): calls Scr_Wait, the script interface's Scr_RandomIntRange, Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize, the script interface's Scr_QueueNotify (notify hashes 0x40400000, 0x8BE19C23)
void BroLvl_pianlupo_Wait_RandomIntRange(X86Context& c) {
    Push(c, 0x40400000u);  // 00623B30 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00623B3A);  // 00623B35 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00623B3A mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x970u);  // 00623B3F mov ecx, [eax+0x970]
    c.esp = c.esp + 0x4u;  // 00623B45 add esp, 0x04
    if (int32_t(c.ecx) <= 0) goto loc_00623BDA;  // 00623B4A jle 0x00623BDA
    Push(c, c.esi);  // 00623B50 push esi
    Push(c, c.edi);  // 00623B51 push edi
loc_00623B52:
    Push(c, 0x28u);  // 00623B52 push 0x28
    Push(c, 0x14u);  // 00623B54 push 0x14
    CallAt(c, R32(0x922234u), 0x00623B5C);  // 00623B56 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 00623B5C add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00623B5F cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00623B63 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00623B6D);  // 00623B68 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 00623B6D mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x970u);  // 00623B73 mov eax, [ecx+0x970]
    c.esp = c.esp + 0x4u;  // 00623B79 add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00623B7E jle 0x00623BD8
        Push(c, c.eax);  // 00623B80 push eax
        CallAt(c, R32(0x92222Cu), 0x00623B87);  // 00623B81 call [0x0092222C]
        c.edi = R32(0x921F04u);  // 00623B87 mov edi, [0x00921F04]
        c.edi = c.edi + 0x968u;  // 00623B8D add edi, 0x968
        c.esi = c.eax;  // 00623B93 mov esi, eax
        c.eax = R32(c.edi + 0x8u);  // 00623B95 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 00623B98 add esp, 0x04
        if (c.esi >= c.eax) {  // 00623B9D jb 0x00623BAE
            c.eax = c.esi + 0x4u;  // 00623B9F lea eax, [esi+0x04]
            Push(c, c.eax);  // 00623BA2 push eax
            c.ecx = c.esi + 0x1u;  // 00623BA3 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 00623BA6 push ecx
            c.ecx = c.edi;  // 00623BA7 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00623BAE);  // 00623BA9 call 0x00015A90
        }
        c.edx = R32(c.edi);  // 00623BAE mov edx, [edi]
        c.eax = c.edx + c.esi * 4;  // 00623BB0 lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 00623BB3 mov eax, [eax]
        Push(c, 0x8BE19C23u);  // 00623BB5 push 0x8BE19C23
        Push(c, c.eax);  // 00623BBA push eax
        CallAt(c, R32(0x9221A4u), 0x00623BC1);  // 00623BBB call [0x009221A4]
        c.ecx = R32(0x921F04u);  // 00623BC1 mov ecx, [0x00921F04]
        c.eax = R32(c.ecx + 0x970u);  // 00623BC7 mov eax, [ecx+0x970]
        c.esp = c.esp + 0x8u;  // 00623BCD add esp, 0x08
        if (int32_t(c.eax) > 0) goto loc_00623B52;  // 00623BD2 jnle 0x00623B52
    }
    c.edi = Pop(c);  // 00623BD8 pop edi
    c.esi = Pop(c);  // 00623BD9 pop esi
loc_00623BDA:
    return Ret(c);  // 00623BDA ret
}

// BroLvl_pianlupo_PlaySoundWithNotify_SQD_DEN_FRF_03_CheckYourF_b (00625C00): calls 0x6609C0, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_FRF_03_CheckYourF_b"); in an SEH frame, its script strings released
void BroLvl_pianlupo_PlaySoundWithNotify_SQD_DEN_FRF_03_CheckYourF_b(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00625C00 push 0xFFFFFFFF
    Push(c, 0x3552CCu);  // 00625C02 push 0x3552CC
    c.eax = R32(c.fs_base);  // 00625C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00625C0D push eax
    W32(c.fs_base, c.esp);  // 00625C0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00625C15 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 00625C18 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x921F04u);  // 00625C20 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00625C26 push esi
    Push(c, c.edi);  // 00625C27 push edi
    c.edi = 0u;  // 00625C28 xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 00625C2A mov [esp+0x08], edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00625C2E movss [esp+0x10], xmm0
    c.esi = 0xCE270885u;  // 00625C34 mov esi, 0xCE270885
    c.esp = c.esp;  // 00625C39 lea esp, [esp]
loc_00625C40:
    c.eax = c.esp + 0x8u;  // 00625C40 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00625C44 push eax
    c.edx = c.esp + 0x14u;  // 00625C45 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00625C49 push edx
    Push(c, c.esi);  // 00625C4A push esi
    Push(c, c.ecx);  // 00625C4B push ecx
    c.ecx = R32(c.ecx + 0x960u);  // 00625C4C mov ecx, [ecx+0x960]
    c.eax = c.esp;  // 00625C52 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00625C54 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00625C58 mov [eax], ecx
    CallAt(c, 0x006609C0, 0x00625C5F);  // 00625C5A call 0x006609C0
    c.ecx = R32(0x921F04u);  // 00625C5F mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00625C65 mov eax, [ecx+0x7F8]
    c.edx = R32(c.esp + 0x18u);  // 00625C6B mov edx, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 00625C6F add esp, 0x10
    if (c.edx == c.eax) {  // 00625C74 jnz 0x00625C77
        c.edi = c.edi + 1u;  // 00625C76 inc edi
    }
    if (c.edi != 0x3u) goto loc_00625C40;  // 00625C7A jnz 0x00625C40
    Push(c, 0x8108D8u);  // 00625C7C push 0x8108D8
    c.ecx = c.esp + 0x10u;  // 00625C81 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00625C8A);  // 00625C85 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00625C8A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00625C90 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 00625C96 push 0x00
    Push(c, 0x0u);  // 00625C98 push 0x00
    c.ecx = c.esp + 0x14u;  // 00625C9A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00625C9E push ecx
    Push(c, c.eax);  // 00625C9F push eax
    W32(c.esp + 0x30u, 0x0u);  // 00625CA0 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x92220Cu), 0x00625CAE);  // 00625CA8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00625CAE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00625CB1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00625CB5 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00625CC2);  // 00625CBD call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00625CC2 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00625CC6 pop edi
    W32(c.fs_base, c.ecx);  // 00625CC7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00625CCE pop esi
    c.esp = c.esp + 0x1Cu;  // 00625CCF add esp, 0x1C
    return Ret(c);  // 00625CD2 ret
}

// BroLvl_pianlupo_AnimSingleAtEnt_Free (00626D20): calls BroScr_AnimSingleAtEnt, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AnimSingleAtEnt_Free(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00626D20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626D26 push 0xFFFFFFFF
    Push(c, 0x3553FFu);  // 00626D28 push 0x3553FF
    Push(c, c.eax);  // 00626D2D push eax
    W32(c.fs_base, c.esp);  // 00626D2E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 00626D35 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00626D39 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00626D3D push eax
    Push(c, c.ecx);  // 00626D3E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00626D3F mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00626D43 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00626D45 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00626D49 push ecx
    W32(c.eax, c.ecx);  // 00626D4A mov [eax], ecx
    c.eax = c.esp;  // 00626D4C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00626D4E mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00626D52 push ecx
    W32(c.eax, c.edx);  // 00626D53 mov [eax], edx
    c.eax = c.esp + 0x34u;  // 00626D55 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 00626D59 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00626D5B mov [esp+0x40], esp
    Push(c, c.eax);  // 00626D5F push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00626D60 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00626D6D);  // 00626D68 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 00626D6D mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00626D71 push ecx
    c.edx = c.esp + 0x28u;  // 00626D72 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00626D76 push edx
    Push(c, c.ecx);  // 00626D77 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00626D78 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00626D7C mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00626D7E mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 00626D82 mov [eax], ecx
    CallAt(c, 0x00178710, 0x00626D89);  // 00626D84 call 0x00178710
    c.eax = R32(c.esp + 0x30u);  // 00626D89 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 00626D8D add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00626D92 mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00626D97 jz 0x00626DA2
        Push(c, c.eax);  // 00626D99 push eax
        CallAt(c, 0x002F5E10, 0x00626D9F);  // 00626D9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626D9F add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 00626DA2 lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00626DA6 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00626DB3);  // 00626DAE call 0x0011D640
    c.ecx = R32(c.esp);  // 00626DB3 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00626DB6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00626DBD add esp, 0x0C
    return Ret(c);  // 00626DC0 ret
}

// BroScr_AnimLoopAtNodeArrayCall_PIANLUPO (006272A0): calls DynArray_Resize, Call178280_Args_179230, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroScr_AnimLoopAtNodeArrayCall_PIANLUPO(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006272A0 push 0xFFFFFFFF
    Push(c, 0x355495u);  // 006272A2 push 0x355495
    c.eax = R32(c.fs_base);  // 006272A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006272AD push eax
    W32(c.fs_base, c.esp);  // 006272AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006272B5 sub esp, 0x10
    Push(c, c.ebx);  // 006272B8 push ebx
    c.ebx = 0u;  // 006272B9 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006272BB mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006272BF mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006272C3 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006272C7 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 006272CB push 0x04
    Push(c, 0x1u);  // 006272CD push 0x01
    c.ecx = c.esp + 0x10u;  // 006272CF lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006272D3 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x006272DD);  // 006272D8 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006272DD mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x8u);  // 006272E1 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x38u);  // 006272E5 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 006272E9 push ecx
    W32(c.eax, c.ecx);  // 006272EA mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 006272EC mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006272F0 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006272F2 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 006272F6 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 006272F8 mov eax, [esp+0x38]
    Push(c, c.eax);  // 006272FC push eax
    Push(c, c.ecx);  // 006272FD push ecx
    Push(c, c.ecx);  // 006272FE push ecx
    c.edx = c.esp + 0x3Cu;  // 006272FF lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 00627303 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00627305 mov [esp+0x48], esp
    Push(c, c.edx);  // 00627309 push edx
    CallAt(c, 0x0011D5E0, 0x0062730F);  // 0062730A call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 0062730F mov eax, [esp+0x38]
    Push(c, c.eax);  // 00627313 push eax
    c.ecx = c.esp + 0x1Cu;  // 00627314 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00627318 push ecx
    c.edx = c.esp + 0x3Cu;  // 00627319 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0062731D push edx
    CallAt(c, 0x00179230, 0x00627323);  // 0062731E call 0x00179230
    c.eax = R32(c.esp + 0x24u);  // 00627323 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00627327 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0062732C mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 00627330 jz 0x0062733B
        Push(c, c.eax);  // 00627332 push eax
        CallAt(c, 0x002F5E10, 0x00627338);  // 00627333 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00627338 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 0062733B lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0062733F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062734C);  // 00627347 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0062734C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00627350 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00627357 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00627358 add esp, 0x1C
    return Ret(c);  // 0062735B ret
}

// BroLvl_pianlupo_GetOrigin_Wait (006279CD): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's GScr_GetTime, Scr_Free, a tail jump to 0x627587; sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetOrigin_Wait(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_006279CD;
loc_00627587:
    c.esp = c.esp + 0x4u;  // 00627587 add esp, 0x04
loc_0062758A:
    c.ecx = c.esp + 0x78u;  // 0062758A lea ecx, [esp+0x78]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0062758E mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00627598);  // 00627593 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 00627598 lea ecx, [esp+0x70]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0062759C mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006275A6);  // 006275A1 call 0x0011D640
    c.ecx = c.esp + 0x74u;  // 006275A6 lea ecx, [esp+0x74]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 006275AA mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006275B7);  // 006275B2 call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 006275B7 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 006275BB pop edi
    c.esi = Pop(c);  // 006275BC pop esi
    c.ebp = Pop(c);  // 006275BD pop ebp
    W32(c.fs_base, c.ecx);  // 006275BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006275C5 pop ebx
    c.esp = c.esp + 0x58u;  // 006275C6 add esp, 0x58
    return Ret(c);  // 006275C9 ret
loc_006279CD:
    c.ecx = c.ecx;  // 006279CD lea ecx, [ecx]
loc_006279D0:
    c.esi = 0u;  // 006279D0 xor esi, esi
    if (c.edi == 0) goto loc_006279F1;  // 006279D4 jz 0x006279F1
loc_006279D6:
    c.eax = c.esp + 0x50u;  // 006279D6 lea eax, [esp+0x50]
    Push(c, c.ebp);  // 006279DA push ebp
    Push(c, c.eax);  // 006279DB push eax
    CallAt(c, R32(0x922B20u), 0x006279E2);  // 006279DC call [0x00922B20]
    c.esp = c.esp + 0x8u;  // 006279E2 add esp, 0x08
    c.esi = c.esi + 1u;  // 006279E5 inc esi
    c.eax = 0u;  // 006279E6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 006279EA setl al
    if (c.eax != 0) goto loc_006279D6;  // 006279EF jnz 0x006279D6
loc_006279F1:
    Push(c, 0x3D4CCCCDu);  // 006279F1 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006279FB);  // 006279F6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006279FB add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x00627A04);  // 006279FE call [0x009223C4]
    c.edx = R32(c.esp + 0x2Cu);  // 00627A04 mov edx, [esp+0x2C]
    c.ecx = 0u;  // 00627A08 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00627A0C setl cl
    c.eax = c.ecx;  // 00627A0F mov eax, ecx
    if (c.eax != 0) goto loc_006279D0;  // 00627A13 jnz 0x006279D0
    c.ebp = R32(c.esp + 0x44u);  // 00627A15 mov ebp, [esp+0x44]
    ua = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00627A1B mov byte ptr [esp+0x64], 0x02
    if (ua == 0) goto loc_0062758A;  // 00627A20 jz 0x0062758A
    c.edi = c.ebp + c.ebx * 4;  // 00627A26 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 00627A2C mov esi, ebp
    if (ua == ub) goto loc_00627A3E;  // 00627A2E jz 0x00627A3E
loc_00627A30:
    c.ecx = c.esi;  // 00627A30 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00627A37);  // 00627A32 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00627A37 add esi, 0x04
    if (c.esi != c.edi) goto loc_00627A30;  // 00627A3C jnz 0x00627A30
loc_00627A3E:
    Push(c, c.ebp);  // 00627A3E push ebp
    CallAt(c, 0x002F5E10, 0x00627A44);  // 00627A3F call 0x002F5E10
    goto loc_00627587;  // 00627A44 jmp 0x00627587
}

// BroLvl_pianlupo_EndOn_ScrIface_Alloc_ev5_ruins_mg (0062A780): calls the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_ruins_mg"), the script interface's Scr_ActorUseTurret, the script interface's GScr_Turret_SetMode, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_ScrIface_Alloc_ev5_ruins_mg(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0062A780 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062A786 push 0xFFFFFFFF
    Push(c, 0x355833u);  // 0062A788 push 0x355833
    Push(c, c.eax);  // 0062A78D push eax
    W32(c.fs_base, c.esp);  // 0062A78E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0062A795 push esi
    Push(c, c.edi);  // 0062A796 push edi
    c.edi = R32(c.esp + 0x18u);  // 0062A797 mov edi, [esp+0x18]
    Push(c, 0x6730AE8u);  // 0062A79B push 0x6730AE8
    Push(c, c.edi);  // 0062A7A0 push edi
    CallAt(c, R32(0x922188u), 0x0062A7A7);  // 0062A7A1 call [0x00922188]
    Push(c, 0xCu);  // 0062A7A7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A7AF);  // 0062A7A9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0062A7AF add esp, 0x0C
    if (c.eax != 0) {  // 0062A7B4 jz 0x0062A7C8
        W32(c.eax, 0x7F5BA0u);  // 0062A7B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61FEF0u);  // 0062A7BC mov dword ptr [eax+0x04], 0x61FEF0
        W32(c.eax + 0x8u, c.edi);  // 0062A7C3 mov [eax+0x08], edi
        goto loc_0062A7CA;  // 0062A7C6 jmp 0x0062A7CA
    }
    c.eax = 0u;  // 0062A7C8 xor eax, eax
loc_0062A7CA:
    Push(c, 0x0u);  // 0062A7CA push 0x00
    Push(c, c.eax);  // 0062A7CC push eax
    Push(c, c.edi);  // 0062A7CD push edi
    Push(c, 0x0u);  // 0062A7CE push 0x00
    Push(c, 0x0u);  // 0062A7D0 push 0x00
    Push(c, 0x0u);  // 0062A7D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062A7DA);  // 0062A7D4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062A7DA add esp, 0x18
    Push(c, 0x810CE4u);  // 0062A7DD push 0x810CE4
    c.ecx = c.esp + 0x1Cu;  // 0062A7E2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062A7EB);  // 0062A7E6 call 0x0011EB50
    Push(c, 0x0u);  // 0062A7EB push 0x00
    Push(c, 0x0u);  // 0062A7ED push 0x00
    Push(c, 0x0u);  // 0062A7EF push 0x00
    c.eax = c.esp + 0x24u;  // 0062A7F1 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0062A7F5 push 0xD786B4C
    Push(c, c.eax);  // 0062A7FA push eax
    W32(c.esp + 0x24u, 0x0u);  // 0062A7FB mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062A809);  // 0062A803 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062A809 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0062A80C lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0062A810 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0062A812 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062A81F);  // 0062A81A call 0x0011D640
loc_0062A820:
    Push(c, c.esi);  // 0062A820 push esi
    Push(c, c.edi);  // 0062A821 push edi
    CallAt(c, R32(0x92272Cu), 0x0062A828);  // 0062A822 call [0x0092272C]
    Push(c, 0xDC26D84Cu);  // 0062A828 push 0xDC26D84C
    Push(c, c.esi);  // 0062A82D push esi
    CallAt(c, R32(0x922584u), 0x0062A834);  // 0062A82E call [0x00922584]
    Push(c, 0x3F800000u);  // 0062A834 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0062A83E);  // 0062A839 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0062A83E add esp, 0x14
    goto loc_0062A820;  // 0062A841 jmp 0x0062A820
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00603F20) { decomp::BroLvl_pianlupo_EndOnString_Actor_SetAllowedStances_death(ctx); }
DECOMP_FUNC(00604290) { decomp::BroLvl_pianlupo_EndOn_GetAngles(ctx); }
DECOMP_FUNC(00604460) { decomp::BroLvl_pianlupo_HashName_WaitTillArgs_kick(ctx); }
DECOMP_FUNC(006056E0) { decomp::BroLvl_pianlupo_Wait_GetEntArray_ev8_arty_sound(ctx); }
DECOMP_FUNC(0060A510) { decomp::BroLvl_pianlupo_Event5RuinsTrigger1(ctx); }
DECOMP_FUNC(0060AF90) { decomp::BroLvl_pianlupo_AttachM1ToRightHand_ScrPathNode_GetAngles(ctx); }
DECOMP_FUNC(0060DCD0) { decomp::BroLvl_pianlupo_GetEntArray_PlayLoopSound_ev4_arty_sound(ctx); }
DECOMP_FUNC(0060EFE0) { decomp::BroLvl_pianlupo_GetEntArray_WaitTill_ev5_hano_sound(ctx); }
DECOMP_FUNC(0060F2D0) { decomp::BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end(ctx); }
DECOMP_FUNC(0060F510) { decomp::BroLvl_pianlupo_EndOn_EndOnString_ev5_mg_end_60F510(ctx); }
DECOMP_FUNC(0060FA80) { decomp::BroLvl_pianlupo_GetEntArray_WaitTill_ev5_fc_hax(ctx); }
DECOMP_FUNC(00610A00) { decomp::BroLvl_pianlupo_GetEntArray_ScrWait_NotifyName_ev6_tank_far_delete_trig(ctx); }
DECOMP_FUNC(00623B30) { decomp::BroLvl_pianlupo_Wait_RandomIntRange(ctx); }
DECOMP_FUNC(00625C00) { decomp::BroLvl_pianlupo_PlaySoundWithNotify_SQD_DEN_FRF_03_CheckYourF_b(ctx); }
DECOMP_FUNC(00626D20) { decomp::BroLvl_pianlupo_AnimSingleAtEnt_Free(ctx); }
DECOMP_FUNC(006272A0) { decomp::BroScr_AnimLoopAtNodeArrayCall_PIANLUPO(ctx); }
DECOMP_FUNC(006279CD) { decomp::BroLvl_pianlupo_GetOrigin_Wait(ctx); }
DECOMP_FUNC(0062A780) { decomp::BroLvl_pianlupo_EndOn_ScrIface_Alloc_ev5_ruins_mg(ctx); }
