// script / PIANLUPO mission section, agent 2 round 34: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_pianlupo_EndOnString_GetOrigin_death (00606D90): calls Scr_EndOnString ("death"), Scr_EndOnString ("end medic tracker"), the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_WaitFrames
void BroLvl_pianlupo_EndOnString_GetOrigin_death(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00606D90 sub esp, 0x18
    Push(c, c.esi);  // 00606D93 push esi
    c.esi = R32(c.esp + 0x20u);  // 00606D94 mov esi, [esp+0x20]
    Push(c, 0x831F60u);  // 00606D98 push 0x831F60
    Push(c, c.ecx);  // 00606D9D push ecx
    c.eax = c.esp;  // 00606D9E mov eax, esp
    W32(c.eax, c.esi);  // 00606DA0 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00606DA7);  // 00606DA2 call 0x0011D930
    c.eax = R32(0x921F04u);  // 00606DA7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00606DAC add esp, 0x08
    if (c.eax != 0) {  // 00606DB1 jz 0x00606DB8
        c.eax = c.eax + 0x4u;  // 00606DB3 add eax, 0x04
        goto loc_00606DBA;  // 00606DB6 jmp 0x00606DBA
    }
    c.eax = 0u;  // 00606DB8 xor eax, eax
loc_00606DBA:
    c.eax = R32(c.eax);  // 00606DBA mov eax, [eax]
    Push(c, 0x80E2F0u);  // 00606DBC push 0x80E2F0
    Push(c, c.ecx);  // 00606DC1 push ecx
    c.ecx = c.esp;  // 00606DC2 mov ecx, esp
    W32(c.ecx, c.eax);  // 00606DC4 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x00606DCB);  // 00606DC6 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00606DCB add esp, 0x08
    c.edi = c.edi;  // 00606DCE mov edi, edi
loc_00606DD0:
    c.ecx = c.esp + 0x10u;  // 00606DD0 lea ecx, [esp+0x10]
    Push(c, c.esi);  // 00606DD4 push esi
    Push(c, c.ecx);  // 00606DD5 push ecx
    CallAt(c, R32(0x922B20u), 0x00606DDC);  // 00606DD6 call [0x00922B20]
    c.edx = R32(c.eax);  // 00606DDC mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 00606DDE mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00606DE2 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00606DE5 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 00606DE9 mov edx, [eax+0x08]
    c.eax = c.esp + 0xCu;  // 00606DEC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00606DF0 push eax
    Push(c, 0x2u);  // 00606DF1 push 0x02
    W32(c.esp + 0x1Cu, c.edx);  // 00606DF3 mov [esp+0x1C], edx
    CallAt(c, R32(0x9222CCu), 0x00606DFD);  // 00606DF7 call [0x009222CC]
    Push(c, 0x0u);  // 00606DFD push 0x00
    CallAt(c, 0x0011E540, 0x00606E04);  // 00606DFF call 0x0011E540
    c.esp = c.esp + 0x14u;  // 00606E04 add esp, 0x14
    goto loc_00606DD0;  // 00606E07 jmp 0x00606DD0
}

// BroLvl_pianlupo_RandomFloatRange_Wait_Mons1_event1_jeep_start (00607170): calls the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("Mons1_event1_jeep_start"), Scr_WaitTill, the script interface's Vehicle_SetStopFlag; in an SEH frame, its script strings released
void BroLvl_pianlupo_RandomFloatRange_Wait_Mons1_event1_jeep_start(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00607170 push 0xFFFFFFFF
    Push(c, 0x3534F6u);  // 00607172 push 0x3534F6
    c.eax = R32(c.fs_base);  // 00607177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060717D push eax
    W32(c.fs_base, c.esp);  // 0060717E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607185 push ecx
    Push(c, c.esi);  // 00607186 push esi
    Push(c, 0x3FC00000u);  // 00607187 push 0x3FC00000
    Push(c, 0x3F333333u);  // 0060718C push 0x3F333333
    CallAt(c, R32(0x922238u), 0x00607197);  // 00607191 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 00607197 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0060719B add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x006071A3);  // 0060719E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006071A3 add esp, 0x04
    Push(c, 0x80E31Cu);  // 006071A6 push 0x80E31C
    c.ecx = c.esp + 0x8u;  // 006071AB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006071B4);  // 006071AF call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 006071B4 mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 006071B8 push 0x00
    Push(c, 0x0u);  // 006071BA push 0x00
    Push(c, 0x9A73C1C0u);  // 006071BC push 0x9A73C1C0
    c.eax = c.esp + 0x10u;  // 006071C1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006071C5 push eax
    Push(c, c.esi);  // 006071C6 push esi
    W32(c.esp + 0x24u, 0x0u);  // 006071C7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x006071D5);  // 006071CF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006071D5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006071D8 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006071DC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006071E9);  // 006071E4 call 0x0011D640
    c.eax = 0x9A73C1C0u;  // 006071E9 mov eax, 0x9A73C1C0
    Push(c, c.eax);  // 006071EE push eax
    Push(c, c.ecx);  // 006071EF push ecx
    c.eax = c.esp;  // 006071F0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006071F2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006071F6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006071FD);  // 006071F8 call 0x0011E570
    Push(c, c.esi);  // 006071FD push esi
    CallAt(c, R32(0x9228ACu), 0x00607204);  // 006071FE call [0x009228AC]
    c.ecx = R32(c.esp + 0x14u);  // 00607204 mov ecx, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 00607208 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0060720B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00607212 pop esi
    c.esp = c.esp + 0x10u;  // 00607213 add esp, 0x10
    return Ret(c);  // 00607216 ret
}

// BroLvl_pianlupo_WaitTill_PlaySoundWithNotify_SQD_DEN_SIT_08_ManDownMed (00607D40): calls Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SIT_08_ManDownMed"); in an SEH frame, its script strings released
void BroLvl_pianlupo_WaitTill_PlaySoundWithNotify_SQD_DEN_SIT_08_ManDownMed(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00607D40 push 0xFFFFFFFF
    Push(c, 0x3535ACu);  // 00607D42 push 0x3535AC
    c.eax = R32(c.fs_base);  // 00607D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00607D4D push eax
    W32(c.fs_base, c.esp);  // 00607D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00607D55 sub esp, 0x08
    c.eax = 0x6730AE8u;  // 00607D58 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00607D5D push eax
    Push(c, c.ecx);  // 00607D5E push ecx
    c.ecx = R32(0x921F04u);  // 00607D5F mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 00607D65 mov edx, [ecx+0x8B8]
    c.eax = c.esp;  // 00607D6B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00607D6D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00607D71 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00607D78);  // 00607D73 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00607D78 add esp, 0x08
    Push(c, 0x7F4904u);  // 00607D7B push 0x7F4904
    c.ecx = c.esp + 0x4u;  // 00607D80 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00607D89);  // 00607D84 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00607D89 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 00607D8E mov eax, [eax+0x960]
    Push(c, 0x0u);  // 00607D94 push 0x00
    Push(c, 0x0u);  // 00607D96 push 0x00
    c.ecx = c.esp + 0x8u;  // 00607D98 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00607D9C push ecx
    Push(c, c.eax);  // 00607D9D push eax
    W32(c.esp + 0x20u, 0x0u);  // 00607D9E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x00607DAC);  // 00607DA6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00607DAC add esp, 0x10
    c.ecx = c.esp;  // 00607DAF lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00607DB2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607DBF);  // 00607DBA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00607DBF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00607DC3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00607DCA add esp, 0x14
    return Ret(c);  // 00607DCD ret
}

// BroLvl_pianlupo_EndOn_Client_GetVelocity_6083A0 (006083A0): calls the script interface's Scr_EndOn, the script interface's Client_GetVelocity, the script interface's Player_Call24EBF0, Scr_WaitFrames (the same code as BroLvl_oran_EndOn_Client_GetVelocity_46CFE0, 0x0046CFE0, of ORAN)
void BroLvl_pianlupo_EndOn_Client_GetVelocity_6083A0(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x921F04u);  // 006083A0 mov eax, [0x00921F04]
    c.esp = c.esp - 0x18u;  // 006083A5 sub esp, 0x18
    if (c.eax != 0) {  // 006083AA jz 0x006083B1
        c.eax = c.eax + 0x4u;  // 006083AC add eax, 0x04
        goto loc_006083B3;  // 006083AF jmp 0x006083B3
    }
    c.eax = 0u;  // 006083B1 xor eax, eax
loc_006083B3:
    c.eax = R32(c.eax);  // 006083B3 mov eax, [eax]
    Push(c, 0x4CEAB38Du);  // 006083B5 push 0x4CEAB38D
    Push(c, c.eax);  // 006083BA push eax
    CallAt(c, R32(0x922188u), 0x006083C1);  // 006083BB call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 006083C1 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006083C9 add esp, 0x08
    W32(c.esp, c.xmm[0].u[0]);  // 006083CC movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006083D1 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006083D7 movss [esp+0x08], xmm0
    c.ecx = c.ecx;  // 006083DD lea ecx, [ecx]
loc_006083E0:
    c.eax = R32(0x921F04u);  // 006083E0 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 006083E5 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006083EB push eax
    c.ecx = c.esp + 0x10u;  // 006083EC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006083F0 push ecx
    CallAt(c, R32(0x922800u), 0x006083F7);  // 006083F1 call [0x00922800]
    c.edx = R32(c.eax);  // 006083F7 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006083F9 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x8u, c.edx);  // 00608401 mov [esp+0x08], edx
    c.ecx = R32(c.eax + 0x4u);  // 00608405 mov ecx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00608408 movss xmm1, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 0060840E mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00608412 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00608415 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.edx);  // 0060841B mov [esp+0x08], edx
    if (fa > fb) {  // 0060841F jbe 0x00608440
        c.ecx = R32(0x921F04u);  // 00608421 mov ecx, [0x00921F04]
        c.eax = c.esp;  // 00608427 lea eax, [esp]
        W32(c.esp, c.xmm[0].u[0]);  // 0060842A movss [esp], xmm0
        c.edx = R32(c.ecx + 0x7F8u);  // 0060842F mov edx, [ecx+0x7F8]
        Push(c, c.eax);  // 00608435 push eax
        Push(c, c.edx);  // 00608436 push edx
        CallAt(c, R32(0x9227FCu), 0x0060843D);  // 00608437 call [0x009227FC]
        c.esp = c.esp + 0x8u;  // 0060843D add esp, 0x08
    }
    Push(c, 0x0u);  // 00608440 push 0x00
    CallAt(c, 0x0011E540, 0x00608447);  // 00608442 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00608447 add esp, 0x04
    goto loc_006083E0;  // 0060844A jmp 0x006083E0
}

// BroLvl_pianlupo_ScrWait_NotifyName_ScrEnt_GetScriptNoteworthy_trigger (0060E570): calls ScrWait_NotifyName ("trigger"), ScrCall_ScrEnt_GetScriptNoteworthy, Scr_HashScriptString, the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrWait_NotifyName_ScrEnt_GetScriptNoteworthy_trigger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060E570 push 0xFFFFFFFF
    Push(c, 0x353C4Cu);  // 0060E572 push 0x353C4C
    c.eax = R32(c.fs_base);  // 0060E577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060E57D push eax
    W32(c.fs_base, c.esp);  // 0060E57E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0060E585 sub esp, 0x08
    Push(c, c.esi);  // 0060E588 push esi
    Push(c, 0x83AA58u);  // 0060E589 push 0x83AA58
    Push(c, c.ecx);  // 0060E58E push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0060E58F mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0060E593 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060E595 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0060E599 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060E5A0);  // 0060E59B call 0x0011E750
    c.eax = R32(0x921F04u);  // 0060E5A0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060E5A5 add esp, 0x08
    if (c.eax != 0) {  // 0060E5AA jz 0x0060E5B1
        c.esi = c.eax + 0x4u;  // 0060E5AC lea esi, [eax+0x04]
        goto loc_0060E5B3;  // 0060E5AF jmp 0x0060E5B3
    }
    c.esi = 0u;  // 0060E5B1 xor esi, esi
loc_0060E5B3:
    c.edx = c.esp + 0x4u;  // 0060E5B3 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0060E5B7 push edx
    c.ecx = c.esp + 0x20u;  // 0060E5B8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A0D0, 0x0060E5C1);  // 0060E5BC call 0x0011A0D0
    Push(c, c.eax);  // 0060E5C1 push eax
    c.eax = c.esp + 0x20u;  // 0060E5C2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060E5C6 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0060E5C7 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D8B0, 0x0060E5D4);  // 0060E5CF call 0x0011D8B0
    c.eax = R32(c.eax);  // 0060E5D4 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0060E5D6 mov ecx, [esi]
    Push(c, c.eax);  // 0060E5D8 push eax
    Push(c, c.ecx);  // 0060E5D9 push ecx
    CallAt(c, R32(0x9221A4u), 0x0060E5E0);  // 0060E5DA call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0060E5E0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0060E5E3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060E5E7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060E5F4);  // 0060E5EF call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0060E5F4 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0060E5F8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060E5FF pop esi
    c.esp = c.esp + 0x14u;  // 0060E600 add esp, 0x14
    return Ret(c);  // 0060E603 ret
}

// BroLvl_pianlupo_EndOnString_Wait (0060F820): calls Scr_EndOnString, Scr_Wait, the script interface's GScr_PlaySoundWithNotify; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_Wait(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060F820 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060F826 push 0xFFFFFFFF
    Push(c, 0x353D78u);  // 0060F828 push 0x353D78
    Push(c, c.eax);  // 0060F82D push eax
    W32(c.fs_base, c.esp);  // 0060F82E mov fs:[0x00000000], esp
    c.eax = R32(0x921F04u);  // 0060F835 mov eax, [0x00921F04]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x1u);  // 0060F83C mov dword ptr [esp+0x08], 0x01
    if (ua != 0) {  // 0060F844 jz 0x0060F84B
        c.eax = c.eax + 0x4u;  // 0060F846 add eax, 0x04
        goto loc_0060F84D;  // 0060F849 jmp 0x0060F84D
    }
    c.eax = 0u;  // 0060F84B xor eax, eax
loc_0060F84D:
    c.ecx = R32(c.eax);  // 0060F84D mov ecx, [eax]
    c.eax = R32(c.esp + 0x1Cu);  // 0060F84F mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 0060F855 jz 0x0060F85C
        c.eax = c.eax + 0x6u;  // 0060F857 add eax, 0x06
        goto loc_0060F85E;  // 0060F85A jmp 0x0060F85E
    }
    c.eax = 0u;  // 0060F85C xor eax, eax
loc_0060F85E:
    Push(c, c.eax);  // 0060F85E push eax
    Push(c, c.ecx);  // 0060F85F push ecx
    c.eax = c.esp;  // 0060F860 mov eax, esp
    W32(c.eax, c.ecx);  // 0060F862 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0060F869);  // 0060F864 call 0x0011D930
    c.eax = R32(c.esp + 0x20u);  // 0060F869 mov eax, [esp+0x20]
    Push(c, c.eax);  // 0060F86D push eax
    CallAt(c, 0x0011E4F0, 0x0060F873);  // 0060F86E call 0x0011E4F0
    c.edx = R32(c.esp + 0x1Cu);  // 0060F873 mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 0060F877 push 0x00
    Push(c, 0x0u);  // 0060F879 push 0x00
    c.ecx = c.esp + 0x28u;  // 0060F87B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0060F87F push ecx
    Push(c, c.edx);  // 0060F880 push edx
    CallAt(c, R32(0x92220Cu), 0x0060F887);  // 0060F881 call [0x0092220C]
    c.esp = c.esp + 0x1Cu;  // 0060F887 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0060F88A lea ecx, [esp+0x14]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0060F88E mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x0060F898);  // 0060F893 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0060F898 lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0060F89C mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F8A9);  // 0060F8A4 call 0x0011D640
    c.ecx = R32(c.esp);  // 0060F8A9 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0060F8AC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0060F8B3 add esp, 0x0C
    return Ret(c);  // 0060F8B6 ret
}

// BroLvl_pianlupo_EndOnString_EndOn_medic_moveup_6 (0060F8C0): calls Scr_EndOnString ("medic moveup 6"), the script interface's Scr_EndOn, Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrActor_SetFloat_82c
void BroLvl_pianlupo_EndOnString_EndOn_medic_moveup_6(X86Context& c) {
    c.eax = R32(0x921F04u);  // 0060F8C0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060F8C7 jz 0x0060F8CE
        c.eax = c.eax + 0x4u;  // 0060F8C9 add eax, 0x04
        goto loc_0060F8D0;  // 0060F8CC jmp 0x0060F8D0
    }
    c.eax = 0u;  // 0060F8CE xor eax, eax
loc_0060F8D0:
    c.eax = R32(c.eax);  // 0060F8D0 mov eax, [eax]
    Push(c, 0x80ED54u);  // 0060F8D2 push 0x80ED54
    Push(c, c.ecx);  // 0060F8D7 push ecx
    c.ecx = c.esp;  // 0060F8D8 mov ecx, esp
    W32(c.ecx, c.eax);  // 0060F8DA mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0060F8E1);  // 0060F8DC call 0x0011D930
    c.ecx = R32(0x921F04u);  // 0060F8E1 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x958u);  // 0060F8E7 mov eax, [ecx+0x958]
    Push(c, 0x6730AE8u);  // 0060F8ED push 0x6730AE8
    Push(c, c.eax);  // 0060F8F2 push eax
    CallAt(c, R32(0x922188u), 0x0060F8F9);  // 0060F8F3 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0060F8F9 add esp, 0x10
    c.esp = c.esp;  // 0060F8FC lea esp, [esp]
loc_0060F900:
    Push(c, 0x3F800000u);  // 0060F900 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0060F90A);  // 0060F905 call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 0060F90A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 0060F910 mov eax, [edx+0x958]
    Push(c, 0x1u);  // 0060F916 push 0x01
    Push(c, c.eax);  // 0060F918 push eax
    CallAt(c, R32(0x922D14u), 0x0060F91F);  // 0060F919 call [0x00922D14]
    c.ecx = R32(0x921F04u);  // 0060F91F mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x958u);  // 0060F925 mov edx, [ecx+0x958]
    Push(c, 0x0u);  // 0060F92B push 0x00
    Push(c, c.edx);  // 0060F92D push edx
    CallAt(c, R32(0x922D1Cu), 0x0060F934);  // 0060F92E call [0x00922D1C]
    c.eax = R32(0x921F04u);  // 0060F934 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x958u);  // 0060F939 mov ecx, [eax+0x958]
    Push(c, 0x40800000u);  // 0060F93F push 0x40800000
    Push(c, c.ecx);  // 0060F944 push ecx
    CallAt(c, R32(0x922C8Cu), 0x0060F94B);  // 0060F945 call [0x00922C8C]
    c.esp = c.esp + 0x1Cu;  // 0060F94B add esp, 0x1C
    goto loc_0060F900;  // 0060F94E jmp 0x0060F900
}

// BroLvl_pianlupo_EndOnString_WaitTill_ev5_mg_end_60F950 (0060F950): calls Scr_EndOnString ("ev5_mg end"), Scr_WaitTill, Scr_Wait, the script interface's GScr_MissionFailed; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_WaitTill_ev5_mg_end_60F950(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060F950 push 0xFFFFFFFF
    Push(c, 0x353D8Au);  // 0060F952 push 0x353D8A
    c.eax = R32(c.fs_base);  // 0060F957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060F95D push eax
    W32(c.fs_base, c.esp);  // 0060F95E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060F965 push ecx
    c.eax = R32(0x921F04u);  // 0060F966 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060F96D jz 0x0060F974
        c.ecx = c.eax + 0x4u;  // 0060F96F lea ecx, [eax+0x04]
        goto loc_0060F976;  // 0060F972 jmp 0x0060F976
    }
    c.ecx = 0u;  // 0060F974 xor ecx, ecx
loc_0060F976:
    Push(c, 0x80ED04u);  // 0060F976 push 0x80ED04
    Push(c, c.ecx);  // 0060F97B push ecx
    c.ecx = R32(c.ecx);  // 0060F97C mov ecx, [ecx]
    c.eax = c.esp;  // 0060F97E mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0060F980 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0060F984 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0060F98B);  // 0060F986 call 0x0011D930
    c.edx = R32(c.esp + 0x1Cu);  // 0060F98B mov edx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0060F98F add esp, 0x08
    c.eax = 0x6730AE8u;  // 0060F992 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0060F997 push eax
    Push(c, c.ecx);  // 0060F998 push ecx
    c.eax = c.esp;  // 0060F999 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0060F99B mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0060F99F mov [eax], edx
    CallAt(c, 0x0011E570, 0x0060F9A6);  // 0060F9A1 call 0x0011E570
    Push(c, 0x40000000u);  // 0060F9A6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0060F9B0);  // 0060F9AB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060F9B0 add esp, 0x0C
    Push(c, 0x80ED3Cu);  // 0060F9B3 push 0x80ED3C
    c.ecx = c.esp + 0x18u;  // 0060F9B8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060F9C1);  // 0060F9BC call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0060F9C1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0060F9C5 push eax
    W32(c.esp + 0x10u, 0x0u);  // 0060F9C6 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922438u), 0x0060F9D4);  // 0060F9CE call [0x00922438]
    c.esp = c.esp + 0x4u;  // 0060F9D4 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0060F9D7 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0060F9DB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F9E8);  // 0060F9E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0060F9E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060F9EC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0060F9F3 add esp, 0x10
    return Ret(c);  // 0060F9F6 ret
}

// BroLvl_pianlupo_EndOnString_WaitTill_ev5_mg_end (00620E20): calls Scr_EndOnString ("ev5_mg end"), Scr_WaitTill, Scr_StartThreadFunctor1
void BroLvl_pianlupo_EndOnString_WaitTill_ev5_mg_end(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00620E20 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00620E27 jz 0x00620E2E
        c.ecx = c.eax + 0x4u;  // 00620E29 lea ecx, [eax+0x04]
        goto loc_00620E30;  // 00620E2C jmp 0x00620E30
    }
    c.ecx = 0u;  // 00620E2E xor ecx, ecx
loc_00620E30:
    Push(c, 0x80ED04u);  // 00620E30 push 0x80ED04
    Push(c, c.ecx);  // 00620E35 push ecx
    c.ecx = R32(c.ecx);  // 00620E36 mov ecx, [ecx]
    c.eax = c.esp;  // 00620E38 mov eax, esp
    W32(c.eax, c.ecx);  // 00620E3A mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00620E41);  // 00620E3C call 0x0011D930
    c.edx = R32(c.esp + 0xCu);  // 00620E41 mov edx, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00620E45 add esp, 0x08
    c.eax = 0x6730AE8u;  // 00620E48 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00620E4D push eax
    Push(c, c.ecx);  // 00620E4E push ecx
    c.eax = c.esp;  // 00620E4F mov eax, esp
    W32(c.eax, c.edx);  // 00620E51 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00620E58);  // 00620E53 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00620E58 mov eax, [0x00921F04]
    W32(c.eax + 0x91Cu, 0x4u);  // 00620E5D mov dword ptr [eax+0x91C], 0x04
    c.ecx = R32(0x921F04u);  // 00620E67 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00620E6D add esp, 0x04
    c.eax = c.esp;  // 00620E70 mov eax, esp
    Push(c, 0x62BEF0u);  // 00620E72 push 0x62BEF0
    Push(c, 0x0u);  // 00620E77 push 0x00
    W8(c.ecx + 0x934u, uint8_t(0x0u));  // 00620E79 mov byte ptr [ecx+0x934], 0x00
    c.edx = R32(0x921F04u);  // 00620E80 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x4u);  // 00620E86 mov ecx, [edx+0x04]
    Push(c, 0x0u);  // 00620E89 push 0x00
    Push(c, 0x0u);  // 00620E8B push 0x00
    Push(c, 0x0u);  // 00620E8D push 0x00
    W32(c.eax, c.ecx);  // 00620E8F mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00620E96);  // 00620E91 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00620E96 add esp, 0x18
    return Ret(c);  // 00620E99 ret
}

// BroLvl_pianlupo_Call (00626F50): calls 0x626DD0; in an SEH frame, its script strings released
void BroLvl_pianlupo_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00626F50 push 0xFFFFFFFF
    Push(c, 0x35543Du);  // 00626F52 push 0x35543D
    c.eax = R32(c.fs_base);  // 00626F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00626F5D push eax
    W32(c.fs_base, c.esp);  // 00626F5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00626F65 push ecx
    c.eax = R32(0x922EA4u);  // 00626F66 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 00626F6B mov edx, [esp+0x20]
    Push(c, c.eax);  // 00626F6F push eax
    Push(c, c.ecx);  // 00626F70 push ecx
    c.ecx = R32(0x922E84u);  // 00626F71 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00626F77 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00626F79 mov [esp+0x08], esp
    Push(c, c.edx);  // 00626F7D push edx
    Push(c, c.ecx);  // 00626F7E push ecx
    W32(c.eax, c.ecx);  // 00626F7F mov [eax], ecx
    c.eax = c.esp + 0x2Cu;  // 00626F81 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00626F85 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00626F87 mov [esp+0x30], esp
    Push(c, c.eax);  // 00626F8B push eax
    W32(c.esp + 0x20u, 0x0u);  // 00626F8C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00626F99);  // 00626F94 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 00626F99 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00626F9D mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00626FA1 push ecx
    Push(c, c.ecx);  // 00626FA2 push ecx
    c.eax = c.esp;  // 00626FA3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00626FA5 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00626FA9 mov [eax], edx
    CallAt(c, 0x00626DD0, 0x00626FB0);  // 00626FAB call 0x00626DD0
    c.esp = c.esp + 0x18u;  // 00626FB0 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00626FB3 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00626FB7 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00626FC4);  // 00626FBF call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00626FC4 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00626FC8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00626FCF add esp, 0x10
    return Ret(c);  // 00626FD2 ret
}

// BroLvl_pianlupo_Call_6271C0 (006271C0): calls 0x627030; in an SEH frame, its script strings released
void BroLvl_pianlupo_Call_6271C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006271C0 push 0xFFFFFFFF
    Push(c, 0x35547Bu);  // 006271C2 push 0x35547B
    c.eax = R32(c.fs_base);  // 006271C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006271CD push eax
    W32(c.fs_base, c.esp);  // 006271CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006271D5 push ecx
    c.eax = R32(0x922EA4u);  // 006271D6 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 006271DB mov edx, [esp+0x20]
    Push(c, c.eax);  // 006271DF push eax
    Push(c, c.ecx);  // 006271E0 push ecx
    c.ecx = R32(0x922E84u);  // 006271E1 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006271E7 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006271E9 mov [esp+0x08], esp
    Push(c, c.ecx);  // 006271ED push ecx
    W32(c.eax, c.ecx);  // 006271EE mov [eax], ecx
    c.eax = c.esp;  // 006271F0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006271F2 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 006271F6 push ecx
    W32(c.eax, c.edx);  // 006271F7 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 006271F9 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 006271FD mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006271FF mov [esp+0x30], esp
    Push(c, c.eax);  // 00627203 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00627204 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00627211);  // 0062720C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 00627211 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00627215 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00627219 push ecx
    Push(c, c.ecx);  // 0062721A push ecx
    c.eax = c.esp;  // 0062721B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062721D mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00627221 mov [eax], edx
    CallAt(c, 0x00627030, 0x00627228);  // 00627223 call 0x00627030
    c.esp = c.esp + 0x18u;  // 00627228 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0062722B lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0062722F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062723C);  // 00627237 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0062723C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00627240 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00627247 add esp, 0x10
    return Ret(c);  // 0062724A ret
}

// BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free (0062F440): calls PtrVector_Assign_PROLOGUE_45C270, 0x6264F0, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062F440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062F446 push 0xFFFFFFFF
    Push(c, 0x355C9Fu);  // 0062F448 push 0x355C9F
    Push(c, c.eax);  // 0062F44D push eax
    W32(c.fs_base, c.esp);  // 0062F44E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 0062F455 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 0062F45A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0062F45E push eax
    Push(c, c.ecx);  // 0062F45F push ecx
    c.esp = c.esp - 0xCu;  // 0062F460 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F463 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F465 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 0062F469 mov [esp+0x34], esp
    Push(c, c.edx);  // 0062F46D push edx
    W32(c.esp + 0x20u, 0x0u);  // 0062F46E mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 0062F476 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0062F47C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0062F483 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0062F48F);  // 0062F48A call 0x0045C270
    Push(c, c.ecx);  // 0062F48F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0062F490 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0062F494 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062F496 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062F49A mov [eax], ecx
    CallAt(c, 0x006264F0, 0x0062F4A1);  // 0062F49C call 0x006264F0
    c.eax = R32(c.esp + 0x2Cu);  // 0062F4A1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0062F4A5 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0062F4AA mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 0062F4B2 jz 0x0062F4BD
        Push(c, c.eax);  // 0062F4B4 push eax
        CallAt(c, 0x002F5E10, 0x0062F4BA);  // 0062F4B5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062F4BA add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 0062F4BD mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0062F4C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0062F4C7 add esp, 0x0C
    return Ret(c);  // 0062F4CA ret
}

// BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F4D0 (0062F4D0): calls PtrVector_Assign_PROLOGUE_45C270, 0x626750, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F4D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062F4D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062F4D6 push 0xFFFFFFFF
    Push(c, 0x355CB1u);  // 0062F4D8 push 0x355CB1
    Push(c, c.eax);  // 0062F4DD push eax
    W32(c.fs_base, c.esp);  // 0062F4DE mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 0062F4E5 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 0062F4EA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0062F4EE push eax
    Push(c, c.ecx);  // 0062F4EF push ecx
    c.esp = c.esp - 0xCu;  // 0062F4F0 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F4F3 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F4F5 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 0062F4F9 mov [esp+0x34], esp
    Push(c, c.edx);  // 0062F4FD push edx
    W32(c.esp + 0x20u, 0x0u);  // 0062F4FE mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 0062F506 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0062F50C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0062F513 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0062F51F);  // 0062F51A call 0x0045C270
    Push(c, c.ecx);  // 0062F51F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0062F520 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0062F524 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062F526 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062F52A mov [eax], ecx
    CallAt(c, 0x00626750, 0x0062F531);  // 0062F52C call 0x00626750
    c.eax = R32(c.esp + 0x2Cu);  // 0062F531 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0062F535 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0062F53A mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 0062F542 jz 0x0062F54D
        Push(c, c.eax);  // 0062F544 push eax
        CallAt(c, 0x002F5E10, 0x0062F54A);  // 0062F545 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062F54A add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 0062F54D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0062F550 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0062F557 add esp, 0x0C
    return Ret(c);  // 0062F55A ret
}

// BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F560 (0062F560): calls PtrVector_Assign_PROLOGUE_45C270, 0x626860, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F560(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062F560 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062F566 push 0xFFFFFFFF
    Push(c, 0x355CC3u);  // 0062F568 push 0x355CC3
    Push(c, c.eax);  // 0062F56D push eax
    W32(c.fs_base, c.esp);  // 0062F56E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 0062F575 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 0062F57A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0062F57E push eax
    Push(c, c.ecx);  // 0062F57F push ecx
    c.esp = c.esp - 0xCu;  // 0062F580 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F583 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F585 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 0062F589 mov [esp+0x34], esp
    Push(c, c.edx);  // 0062F58D push edx
    W32(c.esp + 0x20u, 0x0u);  // 0062F58E mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 0062F596 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0062F59C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0062F5A3 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0062F5AF);  // 0062F5AA call 0x0045C270
    Push(c, c.ecx);  // 0062F5AF push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0062F5B0 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0062F5B4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062F5B6 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062F5BA mov [eax], ecx
    CallAt(c, 0x00626860, 0x0062F5C1);  // 0062F5BC call 0x00626860
    c.eax = R32(c.esp + 0x2Cu);  // 0062F5C1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0062F5C5 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0062F5CA mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 0062F5D2 jz 0x0062F5DD
        Push(c, c.eax);  // 0062F5D4 push eax
        CallAt(c, 0x002F5E10, 0x0062F5DA);  // 0062F5D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062F5DA add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 0062F5DD mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0062F5E0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0062F5E7 add esp, 0x0C
    return Ret(c);  // 0062F5EA ret
}

// BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F5F0 (0062F5F0): calls PtrVector_Assign_PROLOGUE_45C270, 0x626970, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F5F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062F5F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062F5F6 push 0xFFFFFFFF
    Push(c, 0x355CD5u);  // 0062F5F8 push 0x355CD5
    Push(c, c.eax);  // 0062F5FD push eax
    W32(c.fs_base, c.esp);  // 0062F5FE mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 0062F605 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 0062F60A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0062F60E push eax
    Push(c, c.ecx);  // 0062F60F push ecx
    c.esp = c.esp - 0xCu;  // 0062F610 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F613 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F615 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 0062F619 mov [esp+0x34], esp
    Push(c, c.edx);  // 0062F61D push edx
    W32(c.esp + 0x20u, 0x0u);  // 0062F61E mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 0062F626 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0062F62C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0062F633 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0062F63F);  // 0062F63A call 0x0045C270
    Push(c, c.ecx);  // 0062F63F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0062F640 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0062F644 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062F646 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062F64A mov [eax], ecx
    CallAt(c, 0x00626970, 0x0062F651);  // 0062F64C call 0x00626970
    c.eax = R32(c.esp + 0x2Cu);  // 0062F651 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0062F655 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0062F65A mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 0062F662 jz 0x0062F66D
        Push(c, c.eax);  // 0062F664 push eax
        CallAt(c, 0x002F5E10, 0x0062F66A);  // 0062F665 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062F66A add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 0062F66D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0062F670 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0062F677 add esp, 0x0C
    return Ret(c);  // 0062F67A ret
}

// BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F680 (0062F680): calls PtrVector_Assign_PROLOGUE_45C270, 0x626A80, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F680(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062F680 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062F686 push 0xFFFFFFFF
    Push(c, 0x355CE7u);  // 0062F688 push 0x355CE7
    Push(c, c.eax);  // 0062F68D push eax
    W32(c.fs_base, c.esp);  // 0062F68E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 0062F695 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 0062F69A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0062F69E push eax
    Push(c, c.ecx);  // 0062F69F push ecx
    c.esp = c.esp - 0xCu;  // 0062F6A0 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F6A3 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F6A5 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 0062F6A9 mov [esp+0x34], esp
    Push(c, c.edx);  // 0062F6AD push edx
    W32(c.esp + 0x20u, 0x0u);  // 0062F6AE mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 0062F6B6 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0062F6BC mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0062F6C3 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0062F6CF);  // 0062F6CA call 0x0045C270
    Push(c, c.ecx);  // 0062F6CF push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0062F6D0 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0062F6D4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062F6D6 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062F6DA mov [eax], ecx
    CallAt(c, 0x00626A80, 0x0062F6E1);  // 0062F6DC call 0x00626A80
    c.eax = R32(c.esp + 0x2Cu);  // 0062F6E1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0062F6E5 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0062F6EA mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 0062F6F2 jz 0x0062F6FD
        Push(c, c.eax);  // 0062F6F4 push eax
        CallAt(c, 0x002F5E10, 0x0062F6FA);  // 0062F6F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062F6FA add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 0062F6FD mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0062F700 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0062F707 add esp, 0x0C
    return Ret(c);  // 0062F70A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00606D90) { decomp::BroLvl_pianlupo_EndOnString_GetOrigin_death(ctx); }
DECOMP_FUNC(00607170) { decomp::BroLvl_pianlupo_RandomFloatRange_Wait_Mons1_event1_jeep_start(ctx); }
DECOMP_FUNC(00607D40) { decomp::BroLvl_pianlupo_WaitTill_PlaySoundWithNotify_SQD_DEN_SIT_08_ManDownMed(ctx); }
DECOMP_FUNC(006083A0) { decomp::BroLvl_pianlupo_EndOn_Client_GetVelocity_6083A0(ctx); }
DECOMP_FUNC(0060E570) { decomp::BroLvl_pianlupo_ScrWait_NotifyName_ScrEnt_GetScriptNoteworthy_trigger(ctx); }
DECOMP_FUNC(0060F820) { decomp::BroLvl_pianlupo_EndOnString_Wait(ctx); }
DECOMP_FUNC(0060F8C0) { decomp::BroLvl_pianlupo_EndOnString_EndOn_medic_moveup_6(ctx); }
DECOMP_FUNC(0060F950) { decomp::BroLvl_pianlupo_EndOnString_WaitTill_ev5_mg_end_60F950(ctx); }
DECOMP_FUNC(00620E20) { decomp::BroLvl_pianlupo_EndOnString_WaitTill_ev5_mg_end(ctx); }
DECOMP_FUNC(00626F50) { decomp::BroLvl_pianlupo_Call(ctx); }
DECOMP_FUNC(006271C0) { decomp::BroLvl_pianlupo_Call_6271C0(ctx); }
DECOMP_FUNC(0062F440) { decomp::BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free(ctx); }
DECOMP_FUNC(0062F4D0) { decomp::BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F4D0(ctx); }
DECOMP_FUNC(0062F560) { decomp::BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F560(ctx); }
DECOMP_FUNC(0062F5F0) { decomp::BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F5F0(ctx); }
DECOMP_FUNC(0062F680) { decomp::BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free_62F680(ctx); }
