// script / KASSPASS mission section, agent 2 round 33: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_kasspass_Wait_QueueNotify (004EB890): calls 0x4EB7D0, Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hash 0xE5ED8267)
void BroLvl_kasspass_Wait_QueueNotify(X86Context& c) {
    Push(c, c.ecx);  // 004EB890 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EB891 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 004EB895 mov eax, esp
    W32(c.eax, c.ecx);  // 004EB897 mov [eax], ecx
    CallAt(c, 0x004EB7D0, 0x004EB89E);  // 004EB899 call 0x004EB7D0
    Push(c, 0x0u);  // 004EB89E push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB8A5);  // 004EB8A0 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB8A5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB8AA add esp, 0x08
    if (c.eax != 0) {  // 004EB8AF jz 0x004EB8C7
        c.edx = R32(c.eax + 0x4u);  // 004EB8B1 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004EB8B4 add eax, 0x04
        Push(c, 0xE5ED8267u);  // 004EB8B7 push 0xE5ED8267
        Push(c, c.edx);  // 004EB8BC push edx
        CallAt(c, R32(0x9221A4u), 0x004EB8C3);  // 004EB8BD call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EB8C3 add esp, 0x08
        return Ret(c);  // 004EB8C6 ret
    }
    c.eax = 0u;  // 004EB8C7 xor eax, eax
    c.edx = R32(c.eax);  // 004EB8C9 mov edx, [eax]
    Push(c, 0xE5ED8267u);  // 004EB8CB push 0xE5ED8267
    Push(c, c.edx);  // 004EB8D0 push edx
    CallAt(c, R32(0x9221A4u), 0x004EB8D7);  // 004EB8D1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EB8D7 add esp, 0x08
    return Ret(c);  // 004EB8DA ret
}

// BroLvl_kasspass__ftol_AnimScriptedNoNotify (004EDAE0): calls _ftol, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs
void BroLvl_kasspass__ftol_AnimScriptedNoNotify(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x20u)));  // 004EDAE0 fld [esp+0x20]
    Push(c, c.esi);  // 004EDAE4 push esi
    CallAt(c, 0x001F0BF4, 0x004EDAEA);  // 004EDAE5 call 0x001F0BF4
    c.esi = R32(c.esp + 0x8u);  // 004EDAEA mov esi, [esp+0x08]
    Push(c, c.eax);  // 004EDAEE push eax
    c.eax = c.esp + 0x1Cu;  // 004EDAEF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004EDAF3 push eax
    c.ecx = c.esp + 0x14u;  // 004EDAF4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EDAF8 push ecx
    Push(c, 0xE2EA7DCEu);  // 004EDAF9 push 0xE2EA7DCE
    Push(c, c.esi);  // 004EDAFE push esi
    CallAt(c, R32(0x9224C0u), 0x004EDB05);  // 004EDAFF call [0x009224C0]
    c.esp = c.esp + 0x10u;  // 004EDB05 add esp, 0x10
    c.eax = c.esp;  // 004EDB08 mov eax, esp
    Push(c, c.ecx);  // 004EDB0A push ecx
    W32(c.eax, 0x0u);  // 004EDB0B mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004EDB11 mov eax, esp
    W32(c.eax, 0x0u);  // 004EDB13 mov dword ptr [eax], 0x00
    c.eax = 0x199A4u;  // 004EDB19 mov eax, 0x199A4
    Push(c, c.eax);  // 004EDB1E push eax
    c.ecx = 0xE2EA7DCEu;  // 004EDB1F mov ecx, 0xE2EA7DCE
    Push(c, c.ecx);  // 004EDB24 push ecx
    Push(c, c.ecx);  // 004EDB25 push ecx
    c.eax = c.esp;  // 004EDB26 mov eax, esp
    W32(c.eax, c.esi);  // 004EDB28 mov [eax], esi
    CallAt(c, 0x0011E650, 0x004EDB2F);  // 004EDB2A call 0x0011E650
    c.esp = c.esp + 0x14u;  // 004EDB2F add esp, 0x14
    c.esi = Pop(c);  // 004EDB32 pop esi
    return Ret(c);  // 004EDB33 ret
}

// BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c (004EEF00): calls BroLvl_kasserine_pass_ObjectivesMeetCommander, Scr_Wait, Scr_HashName ("escort engineers objective complete"), the script interface's Scr_QueueNotify
void BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c(X86Context& c) {
    Push(c, c.esi);  // 004EEF00 push esi
    Push(c, c.ecx);  // 004EEF01 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EEF02 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004EEF06 mov eax, esp
    W32(c.eax, c.ecx);  // 004EEF08 mov [eax], ecx
    CallAt(c, 0x004EEB40, 0x004EEF0F);  // 004EEF0A call 0x004EEB40
    Push(c, 0x0u);  // 004EEF0F push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEF16);  // 004EEF11 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004EEF16 mov edx, [0x00921DBC]
    W32(c.edx + 0x930u, 0x3u);  // 004EEF1C mov dword ptr [edx+0x930], 0x03
    c.esi = R32(0x921DBCu);  // 004EEF26 mov esi, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 004EEF2C lea eax, [esp+0x10]
    Push(c, 0x7FF978u);  // 004EEF30 push 0x7FF978
    Push(c, c.eax);  // 004EEF35 push eax
    c.esi = c.esi + 0x4u;  // 004EEF36 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004EEF3E);  // 004EEF39 call 0x0011D890
    c.ecx = R32(c.eax);  // 004EEF3E mov ecx, [eax]
    c.edx = R32(c.esi);  // 004EEF40 mov edx, [esi]
    Push(c, c.ecx);  // 004EEF42 push ecx
    Push(c, c.edx);  // 004EEF43 push edx
    CallAt(c, R32(0x9221A4u), 0x004EEF4A);  // 004EEF44 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 004EEF4A add esp, 0x18
    c.esi = Pop(c);  // 004EEF4D pop esi
    return Ret(c);  // 004EEF4E ret
}

// BroLvl_kasspass_MusicStop_Wait_BG_Kpass_Rail_Intro (004EF3E0): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Kpass_Rail_Intro"), Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, BroLvl_kasspass_SetAmbientTrack; in an SEH frame, its script strings released
void BroLvl_kasspass_MusicStop_Wait_BG_Kpass_Rail_Intro(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EF3E0 push 0xFFFFFFFF
    Push(c, 0x34611Eu);  // 004EF3E2 push 0x34611E
    c.eax = R32(c.fs_base);  // 004EF3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EF3ED push eax
    W32(c.fs_base, c.esp);  // 004EF3EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EF3F5 push ecx
    Push(c, 0x0u);  // 004EF3F6 push 0x00
    CallAt(c, R32(0x92230Cu), 0x004EF3FE);  // 004EF3F8 call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 004EF3FE push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004EF408);  // 004EF403 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004EF408 add esp, 0x08
    Push(c, 0x7FFE68u);  // 004EF40B push 0x7FFE68
    c.ecx = c.esp + 0x4u;  // 004EF410 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004EF419);  // 004EF414 call 0x0011EB50
    c.eax = c.esp;  // 004EF419 lea eax, [esp]
    Push(c, c.eax);  // 004EF41C push eax
    W32(c.esp + 0x10u, 0x0u);  // 004EF41D mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x004EF42B);  // 004EF425 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 004EF42B add esp, 0x04
    c.ecx = c.esp;  // 004EF42E lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004EF431 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EF43E);  // 004EF439 call 0x0011D640
    Push(c, 0x42BC0000u);  // 004EF43E push 0x42BC0000
    CallAt(c, 0x0011E4F0, 0x004EF448);  // 004EF443 call 0x0011E4F0
    Push(c, 0x0u);  // 004EF448 push 0x00
    CallAt(c, R32(0x92230Cu), 0x004EF450);  // 004EF44A call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 004EF450 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004EF45A);  // 004EF455 call 0x0011E4F0
    CallAt(c, 0x004EDD30, 0x004EF45F);  // 004EF45A call 0x004EDD30
    c.ecx = R32(c.esp + 0x10u);  // 004EF45F mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004EF463 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004EF46A add esp, 0x1C
    return Ret(c);  // 004EF46D ret
}

// BroLvl_kasspass_Wait_PlaySound_artillery_generic (004EF7D0): calls Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"); in an SEH frame, its script strings released
void BroLvl_kasspass_Wait_PlaySound_artillery_generic(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EF7D0 push 0xFFFFFFFF
    Push(c, 0x34616Au);  // 004EF7D2 push 0x34616A
    c.eax = R32(c.fs_base);  // 004EF7D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EF7DD push eax
    W32(c.fs_base, c.esp);  // 004EF7DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EF7E5 push ecx
    c.eax = R32(c.esp + 0x18u);  // 004EF7E6 mov eax, [esp+0x18]
    Push(c, c.eax);  // 004EF7EA push eax
    CallAt(c, 0x0011E4F0, 0x004EF7F0);  // 004EF7EB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004EF7F0 add esp, 0x04
    Push(c, 0x7F50F0u);  // 004EF7F3 push 0x7F50F0
    c.ecx = c.esp + 0x4u;  // 004EF7F8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004EF801);  // 004EF7FC call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 004EF801 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 004EF805 push 0x00
    Push(c, 0x0u);  // 004EF807 push 0x00
    Push(c, 0x0u);  // 004EF809 push 0x00
    c.ecx = c.esp + 0xCu;  // 004EF80B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EF80F push ecx
    Push(c, c.edx);  // 004EF810 push edx
    W32(c.esp + 0x20u, 0x0u);  // 004EF811 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x004EF81F);  // 004EF819 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EF81F add esp, 0x14
    c.ecx = c.esp;  // 004EF822 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004EF825 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EF832);  // 004EF82D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004EF832 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EF836 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EF83D add esp, 0x10
    return Ret(c);  // 004EF840 ret
}

// BroLvl_kasspass_Wait_QueueNotify_4F0170 (004F0170): calls Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x41700000, 0x43409A55) (the same code as BroLvl_prologue_Wait_QueueNotify, 0x0041E700, of PROLOGUE)
void BroLvl_kasspass_Wait_QueueNotify_4F0170(X86Context& c) {
    Push(c, 0x41700000u);  // 004F0170 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x004F017A);  // 004F0175 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F017A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F017F add esp, 0x04
    if (c.eax != 0) {  // 004F0184 jz 0x004F019B
        c.eax = c.eax + 0x4u;  // 004F0186 add eax, 0x04
        c.eax = R32(c.eax);  // 004F0189 mov eax, [eax]
        Push(c, 0x43409A55u);  // 004F018B push 0x43409A55
        Push(c, c.eax);  // 004F0190 push eax
        CallAt(c, R32(0x9221A4u), 0x004F0197);  // 004F0191 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F0197 add esp, 0x08
        return Ret(c);  // 004F019A ret
    }
    c.eax = 0u;  // 004F019B xor eax, eax
    c.eax = R32(c.eax);  // 004F019D mov eax, [eax]
    Push(c, 0x43409A55u);  // 004F019F push 0x43409A55
    Push(c, c.eax);  // 004F01A4 push eax
    CallAt(c, R32(0x9221A4u), 0x004F01AB);  // 004F01A5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F01AB add esp, 0x08
    return Ret(c);  // 004F01AE ret
}

// BroLvl_kasspass_WaitTill_FreeSound (004F04D0): calls Scr_WaitTill, the script interface's GScr_FreeSound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake
void BroLvl_kasspass_WaitTill_FreeSound(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004F04D0 sub esp, 0x18
    Push(c, c.esi);  // 004F04D3 push esi
    c.esi = R32(c.esp + 0x20u);  // 004F04D4 mov esi, [esp+0x20]
    c.eax = 0x6730AE8u;  // 004F04D8 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F04DD push eax
    Push(c, c.ecx);  // 004F04DE push ecx
    c.eax = c.esp;  // 004F04DF mov eax, esp
    W32(c.eax, c.esi);  // 004F04E1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F04E8);  // 004F04E3 call 0x0011E570
    c.eax = R32(c.esp + 0x2Cu);  // 004F04E8 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 004F04EC push eax
    CallAt(c, R32(0x9221F4u), 0x004F04F3);  // 004F04ED call [0x009221F4]
    c.ecx = c.esp + 0x1Cu;  // 004F04F3 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 004F04F7 push esi
    Push(c, c.ecx);  // 004F04F8 push ecx
    CallAt(c, R32(0x922B20u), 0x004F04FF);  // 004F04F9 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F04FF mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004F0501 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F0505 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004F0508 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F050C mov edx, [eax+0x08]
    Push(c, 0x447A0000u);  // 004F050F push 0x447A0000
    c.eax = c.esp + 0x1Cu;  // 004F0514 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004F0518 push eax
    Push(c, 0x3F800000u);  // 004F0519 push 0x3F800000
    Push(c, 0x3E99999Au);  // 004F051E push 0x3E99999A
    W32(c.esp + 0x30u, c.edx);  // 004F0523 mov [esp+0x30], edx
    CallAt(c, R32(0x922444u), 0x004F052D);  // 004F0527 call [0x00922444]
    c.esp = c.esp + 0x24u;  // 004F052D add esp, 0x24
    c.esi = Pop(c);  // 004F0530 pop esi
    c.esp = c.esp + 0x18u;  // 004F0531 add esp, 0x18
    return Ret(c);  // 004F0534 ret
}

// BroLvl_kasspass_EndOn_WaitTill (004F0CC0): calls the script interface's Scr_EndOn, Scr_WaitTill
void BroLvl_kasspass_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F0CC0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F0CC7 jz 0x004F0CCE
        c.eax = c.eax + 0x4u;  // 004F0CC9 add eax, 0x04
        goto loc_004F0CD0;  // 004F0CCC jmp 0x004F0CD0
    }
    c.eax = 0u;  // 004F0CCE xor eax, eax
loc_004F0CD0:
    c.eax = R32(c.eax);  // 004F0CD0 mov eax, [eax]
    Push(c, 0x9B55953Au);  // 004F0CD2 push 0x9B55953A
    Push(c, c.eax);  // 004F0CD7 push eax
    CallAt(c, R32(0x922188u), 0x004F0CDE);  // 004F0CD8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F0CDE add esp, 0x08
    c.eax = 0x6730AE8u;  // 004F0CE1 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F0CE6 push eax
    Push(c, c.ecx);  // 004F0CE7 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004F0CE8 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004F0CEC mov eax, esp
    W32(c.eax, c.ecx);  // 004F0CEE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F0CF5);  // 004F0CF0 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F0CF5 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8F4u);  // 004F0CFA mov ecx, [eax+0x8F4]
    c.esp = c.esp + 0x8u;  // 004F0D00 add esp, 0x08
    c.ecx = c.ecx - 1u;  // 004F0D03 dec ecx
    W32(c.eax + 0x8F4u, c.ecx);  // 004F0D04 mov [eax+0x8F4], ecx
    return Ret(c);  // 004F0D0A ret
}

// BroLvl_kasspass_EndOn_GoToBalconyNode (004F0F40): calls the script interface's Scr_EndOn, BroScr_GoToBalconyNode, Scr_WaitTill (2 times)
void BroLvl_kasspass_EndOn_GoToBalconyNode(X86Context& c) {
    Push(c, c.ebx);  // 004F0F40 push ebx
    Push(c, c.ebp);  // 004F0F41 push ebp
    Push(c, c.esi);  // 004F0F42 push esi
    c.esi = R32(c.esp + 0x10u);  // 004F0F43 mov esi, [esp+0x10]
    Push(c, c.edi);  // 004F0F47 push edi
    Push(c, 0x6730AE8u);  // 004F0F48 push 0x6730AE8
    Push(c, c.esi);  // 004F0F4D push esi
    CallAt(c, R32(0x922188u), 0x004F0F54);  // 004F0F4E call [0x00922188]
    c.ebp = R32(c.esp + 0x20u);  // 004F0F54 mov ebp, [esp+0x20]
    c.edi = 0x32304Cu;  // 004F0F58 mov edi, 0x32304C
    c.ebx = 0xCE270885u;  // 004F0F5D mov ebx, 0xCE270885
loc_004F0F62:
    c.esp = c.esp + 0x8u;  // 004F0F62 add esp, 0x08
    Push(c, c.ebp);  // 004F0F65 push ebp
    Push(c, c.ecx);  // 004F0F66 push ecx
    c.eax = c.esp;  // 004F0F67 mov eax, esp
    W32(c.eax, c.esi);  // 004F0F69 mov [eax], esi
    CallAt(c, 0x001B5280, 0x004F0F70);  // 004F0F6B call 0x001B5280
    c.esp = c.esp + 0x8u;  // 004F0F70 add esp, 0x08
    Push(c, c.edi);  // 004F0F73 push edi
    Push(c, c.ecx);  // 004F0F74 push ecx
    c.eax = c.esp;  // 004F0F75 mov eax, esp
    W32(c.eax, c.esi);  // 004F0F77 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F0F7E);  // 004F0F79 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F0F7E add esp, 0x08
    Push(c, c.ebx);  // 004F0F81 push ebx
    Push(c, c.ecx);  // 004F0F82 push ecx
    c.eax = c.esp;  // 004F0F83 mov eax, esp
    W32(c.eax, c.esi);  // 004F0F85 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F0F8C);  // 004F0F87 call 0x0011E570
    goto loc_004F0F62;  // 004F0F8C jmp 0x004F0F62
}

// BroLvl_kasspass_EndOn_RandomInt (004F12D0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomInt, the script interface's GScr_Vehicle_FireWeapon, Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait
void BroLvl_kasspass_EndOn_RandomInt(X86Context& c) {
    Push(c, c.esi);  // 004F12D0 push esi
    Push(c, c.edi);  // 004F12D1 push edi
    c.edi = R32(c.esp + 0xCu);  // 004F12D2 mov edi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 004F12D6 push 0x6730AE8
    Push(c, c.edi);  // 004F12DB push edi
    CallAt(c, R32(0x922188u), 0x004F12E2);  // 004F12DC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F12E2 add esp, 0x08
loc_004F12E5:
    Push(c, 0x2u);  // 004F12E5 push 0x02
    CallAt(c, R32(0x92222Cu), 0x004F12ED);  // 004F12E7 call [0x0092222C]
    c.eax = c.eax + 0x6u;  // 004F12ED add eax, 0x06
    c.esp = c.esp + 0x4u;  // 004F12F0 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_004F1317;  // 004F12F5 jle 0x004F1317
    c.esi = c.eax;  // 004F12F7 mov esi, eax
    c.esp = c.esp;  // 004F12F9 lea esp, [esp]
loc_004F1300:
    Push(c, c.edi);  // 004F1300 push edi
    CallAt(c, R32(0x9228D4u), 0x004F1307);  // 004F1301 call [0x009228D4]
    Push(c, 0x3DCCCCCDu);  // 004F1307 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004F1311);  // 004F130C call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004F1311 add esp, 0x08
    c.esi = c.esi - 1u;  // 004F1314 dec esi
    if (c.esi != 0) goto loc_004F1300;  // 004F1315 jnz 0x004F1300
loc_004F1317:
    Push(c, 0x3F000000u);  // 004F1317 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x004F1322);  // 004F131C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EAF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F1322 fadd [0x0083EAF8]
    FstpF(c, c.esp);  // 004F1328 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F1330);  // 004F132B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F1330 add esp, 0x04
    goto loc_004F12E5;  // 004F1333 jmp 0x004F12E5
}

// BroLvl_kasspass_EndOn_SetInt_7e8 (004F21F0): calls the script interface's Scr_EndOn, the script interface's ScrActor_SetInt_7e8, the script interface's Scr_RandomIntRange, Scr_Wait, the script interface's ScrActor_SetInt_7e8
void BroLvl_kasspass_EndOn_SetInt_7e8(X86Context& c) {
    Push(c, c.esi);  // 004F21F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F21F1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 004F21F5 push 0x6730AE8
    Push(c, c.esi);  // 004F21FA push esi
    CallAt(c, R32(0x922188u), 0x004F2201);  // 004F21FB call [0x00922188]
    Push(c, 0x1u);  // 004F2201 push 0x01
    Push(c, c.esi);  // 004F2203 push esi
    CallAt(c, R32(0x922D14u), 0x004F220A);  // 004F2204 call [0x00922D14]
    c.eax = R32(c.esp + 0x20u);  // 004F220A mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 004F220E mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 004F2212 push eax
    Push(c, c.ecx);  // 004F2213 push ecx
    CallAt(c, R32(0x922234u), 0x004F221A);  // 004F2214 call [0x00922234]
    c.esp = c.esp + 0x14u;  // 004F221A add esp, 0x14
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F221D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004F2221 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004F222B);  // 004F2226 call 0x0011E4F0
    Push(c, 0x0u);  // 004F222B push 0x00
    Push(c, c.esi);  // 004F222D push esi
    CallAt(c, R32(0x922D14u), 0x004F2234);  // 004F222E call [0x00922D14]
    c.esp = c.esp + 0xCu;  // 004F2234 add esp, 0x0C
    c.esi = Pop(c);  // 004F2237 pop esi
    return Ret(c);  // 004F2238 ret
}

// BroLvl_kasspass_MusicStop_Wait_BG_MX_KPA_Ending (004F2540): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_MX_KPA_Ending"); in an SEH frame, its script strings released
void BroLvl_kasspass_MusicStop_Wait_BG_MX_KPA_Ending(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F2540 push 0xFFFFFFFF
    Push(c, 0x346440u);  // 004F2542 push 0x346440
    c.eax = R32(c.fs_base);  // 004F2547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F254D push eax
    W32(c.fs_base, c.esp);  // 004F254E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F2555 push ecx
    Push(c, 0x0u);  // 004F2556 push 0x00
    CallAt(c, R32(0x92230Cu), 0x004F255E);  // 004F2558 call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 004F255E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004F2568);  // 004F2563 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004F2568 add esp, 0x08
    Push(c, 0x80008Cu);  // 004F256B push 0x80008C
    c.ecx = c.esp + 0x4u;  // 004F2570 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004F2579);  // 004F2574 call 0x0011EB50
    c.eax = c.esp;  // 004F2579 lea eax, [esp]
    Push(c, c.eax);  // 004F257C push eax
    W32(c.esp + 0x10u, 0x0u);  // 004F257D mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x004F258B);  // 004F2585 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 004F258B add esp, 0x04
    c.ecx = c.esp;  // 004F258E lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004F2591 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F259E);  // 004F2599 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004F259E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004F25A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004F25A9 add esp, 0x10
    return Ret(c);  // 004F25AC ret
}

// BroLvl_kasspass_Wait_QueueNotify_4F29A0 (004F29A0): calls Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x40A00000, 0x39333578) (the same code as BroLvl_prologue_Wait_QueueNotify, 0x0041E700, of PROLOGUE)
void BroLvl_kasspass_Wait_QueueNotify_4F29A0(X86Context& c) {
    Push(c, 0x40A00000u);  // 004F29A0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004F29AA);  // 004F29A5 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F29AA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F29AF add esp, 0x04
    if (c.eax != 0) {  // 004F29B4 jz 0x004F29CB
        c.eax = c.eax + 0x4u;  // 004F29B6 add eax, 0x04
        c.eax = R32(c.eax);  // 004F29B9 mov eax, [eax]
        Push(c, 0x39333578u);  // 004F29BB push 0x39333578
        Push(c, c.eax);  // 004F29C0 push eax
        CallAt(c, R32(0x9221A4u), 0x004F29C7);  // 004F29C1 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F29C7 add esp, 0x08
        return Ret(c);  // 004F29CA ret
    }
    c.eax = 0u;  // 004F29CB xor eax, eax
    c.eax = R32(c.eax);  // 004F29CD mov eax, [eax]
    Push(c, 0x39333578u);  // 004F29CF push 0x39333578
    Push(c, c.eax);  // 004F29D4 push eax
    CallAt(c, R32(0x9221A4u), 0x004F29DB);  // 004F29D5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F29DB add esp, 0x08
    return Ret(c);  // 004F29DE ret
}

// BroLvl_kasspass_WaitTillTimeout_pass_PlayDialogWithNotify_KPA_E05L02_DEN_ThoseKraut (004F61B0): calls Scr_WaitTillTimeout, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_E05L02_DEN_ThoseKraut")
void BroLvl_kasspass_WaitTillTimeout_pass_PlayDialogWithNotify_KPA_E05L02_DEN_ThoseKraut(X86Context& c) {
    Push(c, c.ecx);  // 004F61B0 push ecx
    c.eax = 0x32304Cu;  // 004F61B1 mov eax, 0x32304C
    Push(c, 0x41700000u);  // 004F61B6 push 0x41700000
    Push(c, c.eax);  // 004F61BB push eax
    Push(c, c.ecx);  // 004F61BC push ecx
    c.ecx = R32(0x921DBCu);  // 004F61BD mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004F61C3 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004F61C9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F61CB mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F61CF mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x004F61D6);  // 004F61D1 call 0x0011E5E0
    c.esp = c.esp + 0x8u;  // 004F61D6 add esp, 0x08
    W32(c.esp + 0x4u, c.esp);  // 004F61D9 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F61DD mov eax, esp
    Push(c, c.ecx);  // 004F61DF push ecx
    c.ecx = c.esp;  // 004F61E0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F61E2 mov [esp+0x08], esp
    Push(c, 0x800470u);  // 004F61E6 push 0x800470
    W8(c.eax, uint8_t(0x0u));  // 004F61EB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F61F3);  // 004F61EE call 0x0011EB50
    Push(c, c.ecx);  // 004F61F3 push ecx
    c.ecx = R32(0x921DBCu);  // 004F61F4 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004F61FA mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004F6200 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F6202 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F6206 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F620D);  // 004F6208 call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F620D add esp, 0x10
    return Ret(c);  // 004F6210 ret
}

// BroLvl_kasspass_ScrWait_NotifyName_FreeSound_trigger (004FB760): calls ScrWait_NotifyName ("trigger"), the script interface's GScr_FreeSound, Scr_StartThreadFunctor1
void BroLvl_kasspass_ScrWait_NotifyName_FreeSound_trigger(X86Context& c) {
    Push(c, c.esi);  // 004FB760 push esi
    c.esi = R32(c.esp + 0x8u);  // 004FB761 mov esi, [esp+0x08]
    Push(c, 0x83AA58u);  // 004FB765 push 0x83AA58
    Push(c, c.ecx);  // 004FB76A push ecx
    c.eax = c.esp;  // 004FB76B mov eax, esp
    W32(c.eax, c.esi);  // 004FB76D mov [eax], esi
    CallAt(c, 0x0011E750, 0x004FB774);  // 004FB76F call 0x0011E750
    c.eax = R32(0x921DBCu);  // 004FB774 mov eax, [0x00921DBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Cu)));  // 004FB779 mov cl, byte ptr [eax+0x96C]
    c.esp = c.esp + 0x8u;  // 004FB77F add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004FB784 jz 0x004FB79B
        c.eax = R32(c.eax + 0x8C0u);  // 004FB786 mov eax, [eax+0x8C0]
        Push(c, c.eax);  // 004FB78C push eax
        CallAt(c, R32(0x9221F4u), 0x004FB793);  // 004FB78D call [0x009221F4]
        c.eax = R32(0x921DBCu);  // 004FB793 mov eax, [0x00921DBC]
        c.esp = c.esp + 0x4u;  // 004FB798 add esp, 0x04
    }
    Push(c, c.ecx);  // 004FB79B push ecx
    W8(c.eax + 0x96Cu, uint8_t(0x0u));  // 004FB79C mov byte ptr [eax+0x96C], 0x00
    c.eax = c.esp;  // 004FB7A3 mov eax, esp
    Push(c, 0x4FB760u);  // 004FB7A5 push 0x4FB760
    Push(c, 0x0u);  // 004FB7AA push 0x00
    Push(c, 0x0u);  // 004FB7AC push 0x00
    Push(c, 0x0u);  // 004FB7AE push 0x00
    Push(c, 0x0u);  // 004FB7B0 push 0x00
    W32(c.eax, c.esi);  // 004FB7B2 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004FB7B9);  // 004FB7B4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FB7B9 add esp, 0x18
    c.esi = Pop(c);  // 004FB7BC pop esi
    return Ret(c);  // 004FB7BD ret
}

// BroLvl_kasspass_ScrWait_NotifyName_DuststormFx_trigger (004FB7C0): calls ScrWait_NotifyName ("trigger"), BroLvl_kasspass_DuststormFx, Scr_StartThreadFunctor1
void BroLvl_kasspass_ScrWait_NotifyName_DuststormFx_trigger(X86Context& c) {
    Push(c, c.esi);  // 004FB7C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004FB7C1 mov esi, [esp+0x08]
    Push(c, 0x83AA58u);  // 004FB7C5 push 0x83AA58
    Push(c, c.ecx);  // 004FB7CA push ecx
    c.eax = c.esp;  // 004FB7CB mov eax, esp
    W32(c.eax, c.esi);  // 004FB7CD mov [eax], esi
    CallAt(c, 0x0011E750, 0x004FB7D4);  // 004FB7CF call 0x0011E750
    c.esp = c.esp + 0x4u;  // 004FB7D4 add esp, 0x04
    c.eax = c.esp;  // 004FB7D7 mov eax, esp
    W32(c.eax, c.esi);  // 004FB7D9 mov [eax], esi
    CallAt(c, 0x004EDD90, 0x004FB7E0);  // 004FB7DB call 0x004EDD90
    c.eax = c.esp;  // 004FB7E0 mov eax, esp
    Push(c, 0x4FB7C0u);  // 004FB7E2 push 0x4FB7C0
    Push(c, 0x0u);  // 004FB7E7 push 0x00
    Push(c, 0x0u);  // 004FB7E9 push 0x00
    Push(c, 0x0u);  // 004FB7EB push 0x00
    Push(c, 0x0u);  // 004FB7ED push 0x00
    W32(c.eax, c.esi);  // 004FB7EF mov [eax], esi
    CallAt(c, 0x0011A910, 0x004FB7F6);  // 004FB7F1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FB7F6 add esp, 0x18
    c.esi = Pop(c);  // 004FB7F9 pop esi
    return Ret(c);  // 004FB7FA ret
}

// BroLvl_kasspass_Wait_BAN_DEN_TheresmoreKraut (004FC040): calls Scr_Wait, 0x4FBB80 ("BAN_DEN_TheresmoreKraut")
void BroLvl_kasspass_Wait_BAN_DEN_TheresmoreKraut(X86Context& c) {
    Push(c, c.ecx);  // 004FC040 push ecx
    Push(c, 0x40800000u);  // 004FC041 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x004FC04B);  // 004FC046 call 0x0011E4F0
    c.ecx = c.esp;  // 004FC04B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004FC04D mov [esp+0x04], esp
    Push(c, 0x8008A0u);  // 004FC051 push 0x8008A0
    CallAt(c, 0x0011EB50, 0x004FC05B);  // 004FC056 call 0x0011EB50
    Push(c, c.ecx);  // 004FC05B push ecx
    c.ecx = R32(0x921DBCu);  // 004FC05C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004FC062 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004FC068 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004FC06A mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 004FC06E mov [eax], edx
    CallAt(c, 0x004FBB80, 0x004FC075);  // 004FC070 call 0x004FBB80
    c.esp = c.esp + 0xCu;  // 004FC075 add esp, 0x0C
    return Ret(c);  // 004FC078 ret
}

// BroLvl_kasspass_tag_passenger (004FF580): calls 0x4FF420 ("tag_passenger")
void BroLvl_kasspass_tag_passenger(X86Context& c) {
    Push(c, c.ecx);  // 004FF580 push ecx
    Push(c, c.ecx);  // 004FF581 push ecx
    c.ecx = c.esp;  // 004FF582 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004FF584 mov [esp+0x04], esp
    Push(c, 0x7F5C18u);  // 004FF588 push 0x7F5C18
    CallAt(c, 0x0011EB50, 0x004FF592);  // 004FF58D call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 004FF592 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 004FF596 push eax
    Push(c, c.ecx);  // 004FF597 push ecx
    c.ecx = R32(0x921DBCu);  // 004FF598 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004FF59E mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004FF5A4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FF5A6 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 004FF5AA mov [eax], edx
    CallAt(c, 0x004FF420, 0x004FF5B1);  // 004FF5AC call 0x004FF420
    c.esp = c.esp + 0x10u;  // 004FF5B1 add esp, 0x10
    return Ret(c);  // 004FF5B4 ret
}

// BroLvl_kasspass_QueueNotify_Wait_KPA_E09L01_KEL_ThereTheyA (00506400): calls 0x4FBB80 ("KPA_E09L01_KEL_ThereTheyA"), the script interface's Scr_QueueNotify, a tail jump to Scr_Wait (notify hashes 0x2E381F14, 0x3F000000)
void BroLvl_kasspass_QueueNotify_Wait_KPA_E09L01_KEL_ThereTheyA(X86Context& c) {
    Push(c, c.ecx);  // 00506400 push ecx
    Push(c, c.ecx);  // 00506401 push ecx
    c.ecx = c.esp;  // 00506402 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00506404 mov [esp+0x04], esp
    Push(c, 0x801210u);  // 00506408 push 0x801210
    CallAt(c, 0x0011EB50, 0x00506412);  // 0050640D call 0x0011EB50
    Push(c, c.ecx);  // 00506412 push ecx
    c.ecx = R32(0x921DBCu);  // 00506413 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 00506419 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0050641F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00506421 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00506425 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x0050642C);  // 00506427 call 0x004FBB80
    c.eax = R32(0x921DBCu);  // 0050642C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00506431 add esp, 0x08
    if (c.eax != 0) {  // 00506436 jz 0x0050643D
        c.eax = c.eax + 0x4u;  // 00506438 add eax, 0x04
        goto loc_0050643F;  // 0050643B jmp 0x0050643F
    }
    c.eax = 0u;  // 0050643D xor eax, eax
loc_0050643F:
    c.eax = R32(c.eax);  // 0050643F mov eax, [eax]
    Push(c, 0x2E381F14u);  // 00506441 push 0x2E381F14
    Push(c, c.eax);  // 00506446 push eax
    CallAt(c, R32(0x9221A4u), 0x0050644D);  // 00506447 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0050644D add esp, 0x0C
    W32(c.esp + 0x4u, 0x3F000000u);  // 00506450 mov dword ptr [esp+0x04], 0x3F000000
    return Jump(c, 0x0011E4F0);  // 00506458 jmp 0x0011E4F0
}

// BroLvl_kasspass_Wait_StartThreadFunctor1 (00509BC0): calls 0x4FB4F0, Scr_Wait, Scr_StartThreadFunctor1
void BroLvl_kasspass_Wait_StartThreadFunctor1(X86Context& c) {
    Push(c, c.ecx);  // 00509BC0 push ecx
    c.eax = 0x2u;  // 00509BC1 mov eax, 0x02
    c.ecx = c.esp;  // 00509BC6 mov ecx, esp
    Push(c, c.eax);  // 00509BC8 push eax
    W8(c.ecx, uint8_t(0x0u));  // 00509BC9 mov byte ptr [ecx], 0x00
    CallAt(c, 0x004FB4F0, 0x00509BD1);  // 00509BCC call 0x004FB4F0
    Push(c, 0x40000000u);  // 00509BD1 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00509BDB);  // 00509BD6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00509BDB mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 00509BE0 add esp, 0x0C
    if (c.eax != 0) {  // 00509BE5 jz 0x00509BEC
        c.eax = c.eax + 0x4u;  // 00509BE7 add eax, 0x04
        goto loc_00509BEE;  // 00509BEA jmp 0x00509BEE
    }
    c.eax = 0u;  // 00509BEC xor eax, eax
loc_00509BEE:
    c.eax = R32(c.eax);  // 00509BEE mov eax, [eax]
    Push(c, c.ecx);  // 00509BF0 push ecx
    c.ecx = c.esp;  // 00509BF1 mov ecx, esp
    Push(c, 0x503080u);  // 00509BF3 push 0x503080
    Push(c, 0x0u);  // 00509BF8 push 0x00
    Push(c, 0x0u);  // 00509BFA push 0x00
    Push(c, 0x0u);  // 00509BFC push 0x00
    Push(c, 0x0u);  // 00509BFE push 0x00
    W32(c.ecx, c.eax);  // 00509C00 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00509C07);  // 00509C02 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00509C07 add esp, 0x18
    return Ret(c);  // 00509C0A ret
}

// BroLvl_kasspass_Call (0050B780): calls 0x4F95E0; sets to 1 the byte +0x14 of an object it holds (the level object for a notify)
void BroLvl_kasspass_Call(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0050B780 sub esp, 0x08
    c.edx = R32(c.esp + 0x10u);  // 0050B783 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 0050B787 push ecx
    c.eax = c.esp;  // 0050B788 mov eax, esp
    W32(c.eax, 0x1u);  // 0050B78A mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 0050B790 push ecx
    c.eax = c.esp;  // 0050B791 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0050B793 mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0050B796 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0050B79E movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0050B7A4 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0050B7A8 push eax
    Push(c, c.ecx);  // 0050B7A9 push ecx
    c.eax = c.esp;  // 0050B7AA mov eax, esp
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0050B7AC mov byte ptr [esp+0x14], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 0050B7B1 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0050B7B5 push ecx
    W8(c.eax, uint8_t(0x0u));  // 0050B7B6 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0050B7B9 push ecx
    c.eax = c.esp;  // 0050B7BA mov eax, esp
    Push(c, c.ecx);  // 0050B7BC push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0050B7BD mov ecx, [esp+0x28]
    W32(c.eax, c.edx);  // 0050B7C1 mov [eax], edx
    c.eax = c.esp;  // 0050B7C3 mov eax, esp
    W32(c.eax, c.ecx);  // 0050B7C5 mov [eax], ecx
    CallAt(c, 0x004F95E0, 0x0050B7CC);  // 0050B7C7 call 0x004F95E0
    c.esp = c.esp + 0x24u;  // 0050B7CC add esp, 0x24
    return Ret(c);  // 0050B7CF ret
}

// BroLvl_kasspass_Wait_HashMap_Find_PROLOGUE (00510500): calls Scr_Wait, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_kasspass_Wait_HashMap_Find_PROLOGUE(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 00510500 cvtsi2ss xmm0, [esp+0x0C]
    c.esp = c.esp - 0x10u;  // 00510506 sub esp, 0x10
    Push(c, c.esi);  // 00510509 push esi
    Push(c, c.ecx);  // 0051050A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0051050B movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00510515);  // 00510510 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 00510515 mov esi, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051051B add esp, 0x04
    c.eax = c.esp + 0x1Cu;  // 0051051E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00510522 push eax
    c.ecx = c.esp + 0x24u;  // 00510523 lea ecx, [esp+0x24]
    c.esi = c.esi + 0x8F8u;  // 00510527 add esi, 0x8F8
    Push(c, c.ecx);  // 0051052D push ecx
    c.ecx = c.esi;  // 0051052E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00510535);  // 00510530 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 00510535 mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051053C jnz 0x00510562
        c.edx = R32(c.esp + 0x1Cu);  // 0051053E mov edx, [esp+0x1C]
        c.eax = R32(0x922EC0u);  // 00510542 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x4u;  // 00510547 lea ecx, [esp+0x04]
        W32(c.esp + 0x4u, c.edx);  // 0051054B mov [esp+0x04], edx
        Push(c, c.ecx);  // 0051054F push ecx
        c.edx = c.esp + 0x10u;  // 00510550 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00510554 push edx
        c.ecx = c.esi;  // 00510555 mov ecx, esi
        W32(c.esp + 0x10u, c.eax);  // 00510557 mov [esp+0x10], eax
        CallAt(c, 0x004608A0, 0x00510560);  // 0051055B call 0x004608A0
        c.eax = R32(c.eax);  // 00510560 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x0u);  // 00510562 mov dword ptr [eax+0x0C], 0x00
    c.esi = Pop(c);  // 00510569 pop esi
    c.esp = c.esp + 0x10u;  // 0051056A add esp, 0x10
    return Ret(c);  // 0051056D ret
}

// BroLvl_kasspass_Wait_pass_Event7Demine (00522D10): calls Scr_Wait, BroLvl_kasserine_pass_Event7Demine (2 times)
void BroLvl_kasspass_Wait_pass_Event7Demine(X86Context& c) {
    Push(c, 0x42C80000u);  // 00522D10 push 0x42C80000
    CallAt(c, 0x0011E4F0, 0x00522D1A);  // 00522D15 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00522D1A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00522D1F add esp, 0x04
    if (c.eax != 0) {  // 00522D24 jz 0x00522D37
        c.eax = c.eax + 0x4u;  // 00522D26 add eax, 0x04
        c.eax = R32(c.eax);  // 00522D29 mov eax, [eax]
        Push(c, c.ecx);  // 00522D2B push ecx
        c.ecx = c.esp;  // 00522D2C mov ecx, esp
        W32(c.ecx, c.eax);  // 00522D2E mov [ecx], eax
        CallAt(c, 0x00520F50, 0x00522D35);  // 00522D30 call 0x00520F50
        c.ecx = Pop(c);  // 00522D35 pop ecx
        return Ret(c);  // 00522D36 ret
    }
    c.eax = 0u;  // 00522D37 xor eax, eax
    c.eax = R32(c.eax);  // 00522D39 mov eax, [eax]
    Push(c, c.ecx);  // 00522D3B push ecx
    c.ecx = c.esp;  // 00522D3C mov ecx, esp
    W32(c.ecx, c.eax);  // 00522D3E mov [ecx], eax
    CallAt(c, 0x00520F50, 0x00522D45);  // 00522D40 call 0x00520F50
    c.ecx = Pop(c);  // 00522D45 pop ecx
    return Ret(c);  // 00522D46 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EB890) { decomp::BroLvl_kasspass_Wait_QueueNotify(ctx); }
DECOMP_FUNC(004EDAE0) { decomp::BroLvl_kasspass__ftol_AnimScriptedNoNotify(ctx); }
DECOMP_FUNC(004EEF00) { decomp::BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c(ctx); }
DECOMP_FUNC(004EF3E0) { decomp::BroLvl_kasspass_MusicStop_Wait_BG_Kpass_Rail_Intro(ctx); }
DECOMP_FUNC(004EF7D0) { decomp::BroLvl_kasspass_Wait_PlaySound_artillery_generic(ctx); }
DECOMP_FUNC(004F0170) { decomp::BroLvl_kasspass_Wait_QueueNotify_4F0170(ctx); }
DECOMP_FUNC(004F04D0) { decomp::BroLvl_kasspass_WaitTill_FreeSound(ctx); }
DECOMP_FUNC(004F0CC0) { decomp::BroLvl_kasspass_EndOn_WaitTill(ctx); }
DECOMP_FUNC(004F0F40) { decomp::BroLvl_kasspass_EndOn_GoToBalconyNode(ctx); }
DECOMP_FUNC(004F12D0) { decomp::BroLvl_kasspass_EndOn_RandomInt(ctx); }
DECOMP_FUNC(004F21F0) { decomp::BroLvl_kasspass_EndOn_SetInt_7e8(ctx); }
DECOMP_FUNC(004F2540) { decomp::BroLvl_kasspass_MusicStop_Wait_BG_MX_KPA_Ending(ctx); }
DECOMP_FUNC(004F29A0) { decomp::BroLvl_kasspass_Wait_QueueNotify_4F29A0(ctx); }
DECOMP_FUNC(004F61B0) { decomp::BroLvl_kasspass_WaitTillTimeout_pass_PlayDialogWithNotify_KPA_E05L02_DEN_ThoseKraut(ctx); }
DECOMP_FUNC(004FB760) { decomp::BroLvl_kasspass_ScrWait_NotifyName_FreeSound_trigger(ctx); }
DECOMP_FUNC(004FB7C0) { decomp::BroLvl_kasspass_ScrWait_NotifyName_DuststormFx_trigger(ctx); }
DECOMP_FUNC(004FC040) { decomp::BroLvl_kasspass_Wait_BAN_DEN_TheresmoreKraut(ctx); }
DECOMP_FUNC(004FF580) { decomp::BroLvl_kasspass_tag_passenger(ctx); }
DECOMP_FUNC(00506400) { decomp::BroLvl_kasspass_QueueNotify_Wait_KPA_E09L01_KEL_ThereTheyA(ctx); }
DECOMP_FUNC(00509BC0) { decomp::BroLvl_kasspass_Wait_StartThreadFunctor1(ctx); }
DECOMP_FUNC(0050B780) { decomp::BroLvl_kasspass_Call(ctx); }
DECOMP_FUNC(00510500) { decomp::BroLvl_kasspass_Wait_HashMap_Find_PROLOGUE(ctx); }
DECOMP_FUNC(00522D10) { decomp::BroLvl_kasspass_Wait_pass_Event7Demine(ctx); }
