// script / EILEDORF mission section, agent 2 round 36: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_eiledorf_ScrWait_NotifyName_RandomFloatRange_finished_spawning (0073E1E0): calls ScrWait_NotifyName ("finished spawning"), the script interface's Scr_RandomFloatRange, ScrField_h2ebdbc24, the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7b0 (2 times), the script interface's ScrActor_SetInt_7b4, the script interface's ScrEnt_SetGroupname ("friendly_wave"), the script interface's GScr_SetGoalEntity; in an SEH frame, its script strings released
void BroLvl_eiledorf_ScrWait_NotifyName_RandomFloatRange_finished_spawning(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0073E1E0 push 0xFFFFFFFF
    Push(c, 0x365576u);  // 0073E1E2 push 0x365576
    c.eax = R32(c.fs_base);  // 0073E1E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073E1ED push eax
    W32(c.fs_base, c.esp);  // 0073E1EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073E1F5 push ecx
    Push(c, c.esi);  // 0073E1F6 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0073E1F7 mov esi, [esp+0x1C]
    Push(c, 0x7F6000u);  // 0073E1FB push 0x7F6000
    Push(c, c.ecx);  // 0073E200 push ecx
    c.eax = c.esp;  // 0073E201 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0073E203 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0073E207 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0073E20E);  // 0073E209 call 0x0011E750
    Push(c, 0x3F800000u);  // 0073E20E push 0x3F800000
    Push(c, 0x0u);  // 0073E213 push 0x00
    CallAt(c, R32(0x922238u), 0x0073E21B);  // 0073E215 call [0x00922238]
    x87_push(c, double(F(0x83ECA4u)));  // 0073E21B fld [0x0083ECA4]
    c.esp = c.esp + 0x10u;  // 0073E221 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0073E224 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0073E226 fstp st0
    if (da > db) {  // 0073E228 jbe 0x0073E241
        Push(c, c.ecx);  // 0073E22A push ecx
        c.eax = c.esp;  // 0073E22B mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0073E22D mov [esp+0x08], esp
        W32(c.eax, c.esi);  // 0073E231 mov [eax], esi
        CallAt(c, 0x0018E3C0, 0x0073E238);  // 0073E233 call 0x0018E3C0
        c.esp = c.esp + 0x4u;  // 0073E238 add esp, 0x04
        W32(c.eax, 0x1u);  // 0073E23B mov dword ptr [eax], 0x01
    }
    Push(c, 0x0u);  // 0073E241 push 0x00
    Push(c, c.esi);  // 0073E243 push esi
    CallAt(c, R32(0x922D24u), 0x0073E24A);  // 0073E244 call [0x00922D24]
    Push(c, 0x43000000u);  // 0073E24A push 0x43000000
    Push(c, c.esi);  // 0073E24F push esi
    CallAt(c, R32(0x922DF4u), 0x0073E256);  // 0073E250 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 0073E256 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x895u)));  // 0073E25B mov cl, byte ptr [eax+0x895]
    c.esp = c.esp + 0x10u;  // 0073E261 add esp, 0x10
    ua = (c.ecx & 0xFF);
    Push(c, 0xFFFFFFFEu);  // 0073E266 push 0xFFFFFFFE
    Push(c, c.esi);  // 0073E268 push esi
    if (ua != 0) {  // 0073E269 jz 0x0073E275
        CallAt(c, R32(0x922CA4u), 0x0073E271);  // 0073E26B call [0x00922CA4]
        Push(c, 0x0u);  // 0073E271 push 0x00
        goto loc_0073E27D;  // 0073E273 jmp 0x0073E27D
    }
    CallAt(c, R32(0x922CA4u), 0x0073E27B);  // 0073E275 call [0x00922CA4]
    Push(c, 0x2u);  // 0073E27B push 0x02
loc_0073E27D:
    Push(c, c.esi);  // 0073E27D push esi
    CallAt(c, R32(0x922CACu), 0x0073E284);  // 0073E27E call [0x00922CAC]
    c.esp = c.esp + 0x10u;  // 0073E284 add esp, 0x10
    Push(c, 0x81351Cu);  // 0073E287 push 0x81351C
    c.ecx = c.esp + 0x20u;  // 0073E28C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0073E295);  // 0073E290 call 0x0011EB50
    Push(c, c.ecx);  // 0073E295 push ecx
    c.edx = c.esp + 0x20u;  // 0073E296 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0073E29A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E29C mov [esp+0x08], esp
    Push(c, c.edx);  // 0073E2A0 push edx
    W32(c.esp + 0x18u, 0x0u);  // 0073E2A1 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0073E2AE);  // 0073E2A9 call 0x0011D5E0
    Push(c, c.esi);  // 0073E2AE push esi
    CallAt(c, R32(0x922C1Cu), 0x0073E2B5);  // 0073E2AF call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0073E2B5 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0073E2B8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E2BC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E2C9);  // 0073E2C4 call 0x0011D640
    c.eax = R32(0x922044u);  // 0073E2C9 mov eax, [0x00922044]
    Push(c, c.eax);  // 0073E2CE push eax
    Push(c, c.esi);  // 0073E2CF push esi
    CallAt(c, R32(0x92268Cu), 0x0073E2D6);  // 0073E2D0 call [0x0092268C]
    c.ecx = R32(c.esp + 0x10u);  // 0073E2D6 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0073E2DA add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0073E2DD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073E2E4 pop esi
    c.esp = c.esp + 0x10u;  // 0073E2E5 add esp, 0x10
    return Ret(c);  // 0073E2E8 ret
}

// BroLvl_eiledorf_EndOn_ScrWait_NotifyName_bunker1_clear (0073F4D0): calls the script interface's Scr_EndOn, ScrWait_NotifyName ("bunker1_clear"), the script interface's GScr_GetNode ("targetname", "pre_intersection_chain"), the script interface's GScr_SetGoalNode; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_EndOn_ScrWait_NotifyName_bunker1_clear(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0073F4D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073F4D6 push 0xFFFFFFFF
    Push(c, 0x3656C6u);  // 0073F4D8 push 0x3656C6
    Push(c, c.eax);  // 0073F4DD push eax
    c.eax = R32(0x922030u);  // 0073F4DE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0073F4E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0073F4EA sub esp, 0x10
    if (c.eax != 0) {  // 0073F4EF jz 0x0073F4F6
        c.eax = c.eax + 0x4u;  // 0073F4F1 add eax, 0x04
        goto loc_0073F4F8;  // 0073F4F4 jmp 0x0073F4F8
    }
    c.eax = 0u;  // 0073F4F6 xor eax, eax
loc_0073F4F8:
    c.eax = R32(c.eax);  // 0073F4F8 mov eax, [eax]
    Push(c, 0x653ADF3Au);  // 0073F4FA push 0x653ADF3A
    Push(c, c.eax);  // 0073F4FF push eax
    CallAt(c, R32(0x922188u), 0x0073F506);  // 0073F500 call [0x00922188]
    c.eax = R32(0x922030u);  // 0073F506 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x941u)));  // 0073F50B mov cl, byte ptr [eax+0x941]
    c.esp = c.esp + 0x8u;  // 0073F511 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0073F516 jnz 0x0073F531
        c.eax = R32(c.eax + 0x4u);  // 0073F518 mov eax, [eax+0x04]
        Push(c, 0x81E28Cu);  // 0073F51B push 0x81E28C
        Push(c, c.ecx);  // 0073F520 push ecx
        c.ecx = c.esp;  // 0073F521 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0073F523 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 0073F527 mov [ecx], eax
        CallAt(c, 0x0011E750, 0x0073F52E);  // 0073F529 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0073F52E add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0073F531 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0073F536 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073F53F);  // 0073F53A call 0x0011EB50
    Push(c, 0x81E274u);  // 0073F53F push 0x81E274
    c.ecx = c.esp + 0x8u;  // 0073F544 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0073F548 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0073F555);  // 0073F550 call 0x0011EB50
    Push(c, 0x0u);  // 0073F555 push 0x00
    Push(c, 0x0u);  // 0073F557 push 0x00
    c.ecx = c.esp + 0x10u;  // 0073F559 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0073F55D push ecx
    c.edx = c.esp + 0x10u;  // 0073F55E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073F562 push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0073F563 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x0073F56E);  // 0073F568 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0073F56E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp, c.eax);  // 0073F574 mov [esp], eax
    if (ua == ub) {  // 0073F577 jnz 0x0073F580
        W32(c.esp, 0x0u);  // 0073F579 mov dword ptr [esp], 0x00
    }
    c.ecx = R32(0x922044u);  // 0073F580 mov ecx, [0x00922044]
    c.eax = c.esp;  // 0073F586 lea eax, [esp]
    Push(c, c.eax);  // 0073F589 push eax
    Push(c, c.ecx);  // 0073F58A push ecx
    CallAt(c, R32(0x922618u), 0x0073F591);  // 0073F58B call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0073F591 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0073F594 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0073F598 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0073F5A2);  // 0073F59D call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073F5A2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0073F5A6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073F5B3);  // 0073F5AE call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0073F5B3 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0073F5B7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0073F5BE add esp, 0x1C
    return Ret(c);  // 0073F5C1 ret
}

// BroLvl_eilendorf_SetupCemeteryTriggers (00740740): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("cemetary_germans2a_trigger"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("t_e7_move_friendlies_into_cemetary"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("spawn_cemetary3"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetupCemeteryTriggers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00740740 push 0xFFFFFFFF
    Push(c, 0x36586Eu);  // 00740742 push 0x36586E
    c.eax = R32(c.fs_base);  // 00740747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074074D push eax
    W32(c.fs_base, c.esp);  // 0074074E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00740755 sub esp, 0x08
    c.eax = R32(0x922030u);  // 00740758 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x984u);  // 0074075D mov ecx, [eax+0x984]
    Push(c, c.ecx);  // 00740763 push ecx
    CallAt(c, 0x0011E780, 0x00740769);  // 00740764 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00740769 add esp, 0x04
    Push(c, 0x81E664u);  // 0074076C push 0x81E664
    c.ecx = c.esp + 0x4u;  // 00740771 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0074077A);  // 00740775 call 0x0011EB50
    Push(c, 0x0u);  // 0074077A push 0x00
    Push(c, 0x0u);  // 0074077C push 0x00
    Push(c, 0x0u);  // 0074077E push 0x00
    c.edx = c.esp + 0xCu;  // 00740780 lea edx, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00740784 push 0xD786B4C
    Push(c, c.edx);  // 00740789 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0074078A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00740798);  // 00740792 call [0x009221C4]
    Push(c, c.eax);  // 00740798 push eax
    CallAt(c, R32(0x922540u), 0x0074079F);  // 00740799 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074079F add esp, 0x18
    c.ecx = c.esp;  // 007407A2 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007407A5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007407B2);  // 007407AD call 0x0011D640
    Push(c, 0x81E640u);  // 007407B2 push 0x81E640
    c.ecx = c.esp + 0x4u;  // 007407B7 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007407C0);  // 007407BB call 0x0011EB50
    Push(c, 0x0u);  // 007407C0 push 0x00
    Push(c, 0x0u);  // 007407C2 push 0x00
    Push(c, 0x0u);  // 007407C4 push 0x00
    c.eax = c.esp + 0xCu;  // 007407C6 lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 007407CA push 0xD786B4C
    Push(c, c.eax);  // 007407CF push eax
    W32(c.esp + 0x24u, 0x1u);  // 007407D0 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x007407DE);  // 007407D8 call [0x009221C4]
    Push(c, c.eax);  // 007407DE push eax
    CallAt(c, R32(0x922540u), 0x007407E5);  // 007407DF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007407E5 add esp, 0x18
    c.ecx = c.esp;  // 007407E8 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007407EB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007407F8);  // 007407F3 call 0x0011D640
    Push(c, 0x81E630u);  // 007407F8 push 0x81E630
    c.ecx = c.esp + 0x8u;  // 007407FD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740806);  // 00740801 call 0x0011EB50
    Push(c, 0x0u);  // 00740806 push 0x00
    Push(c, 0x0u);  // 00740808 push 0x00
    Push(c, 0x0u);  // 0074080A push 0x00
    c.ecx = c.esp + 0x10u;  // 0074080C lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740810 push 0xD786B4C
    Push(c, c.ecx);  // 00740815 push ecx
    W32(c.esp + 0x24u, 0x2u);  // 00740816 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221C4u), 0x00740824);  // 0074081E call [0x009221C4]
    Push(c, c.eax);  // 00740824 push eax
    CallAt(c, R32(0x922540u), 0x0074082B);  // 00740825 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074082B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0074082E lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00740832 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074083F);  // 0074083A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0074083F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00740843 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0074084A add esp, 0x14
    return Ret(c);  // 0074084D ret
}

// BroLvl_eilendorf_SetupCemeteryTriggers_EILEDORF_740850 (00740850): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("cemetary4_mg_guy"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("spawn_cemetary4"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("chk2"), the script interface's GScr_Delete; in an SEH frame, its script strings released (the same code as BroLvl_eilendorf_SetupCemeteryTriggers, 0x00740740, of EILEDORF)
void BroLvl_eilendorf_SetupCemeteryTriggers_EILEDORF_740850(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00740850 push 0xFFFFFFFF
    Push(c, 0x365890u);  // 00740852 push 0x365890
    c.eax = R32(c.fs_base);  // 00740857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074085D push eax
    W32(c.fs_base, c.esp);  // 0074085E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00740865 sub esp, 0x08
    c.eax = R32(0x922030u);  // 00740868 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x984u);  // 0074086D mov ecx, [eax+0x984]
    Push(c, c.ecx);  // 00740873 push ecx
    CallAt(c, 0x0011E780, 0x00740879);  // 00740874 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00740879 add esp, 0x04
    Push(c, 0x81E690u);  // 0074087C push 0x81E690
    c.ecx = c.esp + 0x4u;  // 00740881 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0074088A);  // 00740885 call 0x0011EB50
    Push(c, 0x0u);  // 0074088A push 0x00
    Push(c, 0x0u);  // 0074088C push 0x00
    Push(c, 0x0u);  // 0074088E push 0x00
    c.edx = c.esp + 0xCu;  // 00740890 lea edx, [esp+0x0C]
    Push(c, 0xEE2890D4u);  // 00740894 push 0xEE2890D4
    Push(c, c.edx);  // 00740899 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0074089A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x007408A8);  // 007408A2 call [0x009221C4]
    Push(c, c.eax);  // 007408A8 push eax
    CallAt(c, R32(0x922540u), 0x007408AF);  // 007408A9 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007408AF add esp, 0x18
    c.ecx = c.esp;  // 007408B2 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007408B5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007408C2);  // 007408BD call 0x0011D640
    Push(c, 0x81E680u);  // 007408C2 push 0x81E680
    c.ecx = c.esp + 0x4u;  // 007408C7 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007408D0);  // 007408CB call 0x0011EB50
    Push(c, 0x0u);  // 007408D0 push 0x00
    Push(c, 0x0u);  // 007408D2 push 0x00
    Push(c, 0x0u);  // 007408D4 push 0x00
    c.eax = c.esp + 0xCu;  // 007408D6 lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 007408DA push 0xD786B4C
    Push(c, c.eax);  // 007408DF push eax
    W32(c.esp + 0x24u, 0x1u);  // 007408E0 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x007408EE);  // 007408E8 call [0x009221C4]
    Push(c, c.eax);  // 007408EE push eax
    CallAt(c, R32(0x922540u), 0x007408F5);  // 007408EF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007408F5 add esp, 0x18
    c.ecx = c.esp;  // 007408F8 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007408FB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00740908);  // 00740903 call 0x0011D640
    Push(c, 0x800C98u);  // 00740908 push 0x800C98
    c.ecx = c.esp + 0x8u;  // 0074090D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740916);  // 00740911 call 0x0011EB50
    Push(c, 0x0u);  // 00740916 push 0x00
    Push(c, 0x0u);  // 00740918 push 0x00
    Push(c, 0x0u);  // 0074091A push 0x00
    c.ecx = c.esp + 0x10u;  // 0074091C lea ecx, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 00740920 push 0xEE2890D4
    Push(c, c.ecx);  // 00740925 push ecx
    W32(c.esp + 0x24u, 0x2u);  // 00740926 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221C4u), 0x00740934);  // 0074092E call [0x009221C4]
    Push(c, c.eax);  // 00740934 push eax
    CallAt(c, R32(0x922540u), 0x0074093B);  // 00740935 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074093B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0074093E lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00740942 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074094F);  // 0074094A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0074094F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00740953 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0074095A add esp, 0x14
    return Ret(c);  // 0074095D ret
}

// BroLvl_eilendorf_SetLod0Characters_2 (007427C0): calls the script interface's GScr_FindZone ("Eilendorf_LOD0_Characters"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_1stInffall_Lod1_Multi_4"), the script interface's GScr_SetModel ("c_kellyeur1_lod0"), the script interface's GScr_SetModel ("c_schmiteur1_lod0"); in an SEH frame, its script strings released
void BroLvl_eilendorf_SetLod0Characters_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007427C0 push 0xFFFFFFFF
    Push(c, 0x365BDAu);  // 007427C2 push 0x365BDA
    c.eax = R32(c.fs_base);  // 007427C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007427CD push eax
    W32(c.fs_base, c.esp);  // 007427CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007427D5 sub esp, 0x08
    Push(c, c.esi);  // 007427D8 push esi
    Push(c, c.edi);  // 007427D9 push edi
    Push(c, 0x81E9D8u);  // 007427DA push 0x81E9D8
    c.ecx = c.esp + 0xCu;  // 007427DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007427E8);  // 007427E3 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007427E8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007427EC push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 007427ED mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x007427FB);  // 007427F5 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 007427FB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 007427FE add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00742801 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00742805 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00742807 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00742810);  // 0074280B call 0x0011D640
    Push(c, 0x0u);  // 00742810 push 0x00
    Push(c, c.esi);  // 00742812 push esi
    CallAt(c, R32(0x9224A4u), 0x00742819);  // 00742813 call [0x009224A4]
    Push(c, c.esi);  // 00742819 push esi
    CallAt(c, 0x0011E780, 0x0074281F);  // 0074281A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0074281F add esp, 0x0C
    Push(c, 0x81E9BCu);  // 00742822 push 0x81E9BC
    c.ecx = c.esp + 0xCu;  // 00742827 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00742830);  // 0074282B call 0x0011EB50
    c.ecx = R32(0x922030u);  // 00742830 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x974u);  // 00742836 mov eax, [ecx+0x974]
    Push(c, c.esi);  // 0074283C push esi
    c.edx = c.esp + 0xCu;  // 0074283D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00742841 push edx
    Push(c, c.eax);  // 00742842 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00742843 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00742851);  // 0074284B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00742851 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00742854 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00742858 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00742861);  // 0074285C call 0x0011D640
    Push(c, 0x81A974u);  // 00742861 push 0x81A974
    c.ecx = c.esp + 0xCu;  // 00742866 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074286F);  // 0074286A call 0x0011EB50
    c.eax = R32(0x922030u);  // 0074286F mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00742874 mov eax, [eax+0x848]
    Push(c, c.esi);  // 0074287A push esi
    c.ecx = c.esp + 0xCu;  // 0074287B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074287F push ecx
    Push(c, c.eax);  // 00742880 push eax
    W32(c.esp + 0x24u, 0x2u);  // 00742881 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x0074288F);  // 00742889 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074288F add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00742892 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00742896 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0074289F);  // 0074289A call 0x0011D640
    Push(c, 0x81E9A8u);  // 0074289F push 0x81E9A8
    c.ecx = c.esp + 0x10u;  // 007428A4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007428AD);  // 007428A8 call 0x0011EB50
    c.edx = R32(0x922030u);  // 007428AD mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 007428B3 mov eax, [edx+0x908]
    Push(c, c.esi);  // 007428B9 push esi
    c.ecx = c.esp + 0x10u;  // 007428BA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007428BE push ecx
    Push(c, c.eax);  // 007428BF push eax
    W32(c.esp + 0x24u, 0x3u);  // 007428C0 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x007428CE);  // 007428C8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007428CE add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007428D1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 007428D5 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x007428DE);  // 007428D9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007428DE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 007428E2 pop edi
    c.esi = Pop(c);  // 007428E3 pop esi
    W32(c.fs_base, c.ecx);  // 007428E4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007428EB add esp, 0x14
    return Ret(c);  // 007428EE ret
}

// BroLvl_eiledorf_PlaySound_Wait_Shell_incoming (00742BC0): calls the script interface's GScr_PlaySound ("Shell_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake; in an SEH frame, its script strings released
void BroLvl_eiledorf_PlaySound_Wait_Shell_incoming(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742BC0 push 0xFFFFFFFF
    Push(c, 0x365C2Au);  // 00742BC2 push 0x365C2A
    c.eax = R32(c.fs_base);  // 00742BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00742BCD push eax
    W32(c.fs_base, c.esp);  // 00742BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00742BD5 sub esp, 0x1C
    Push(c, c.esi);  // 00742BD8 push esi
    Push(c, 0x81EA94u);  // 00742BD9 push 0x81EA94
    c.ecx = c.esp + 0x8u;  // 00742BDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742BE7);  // 00742BE2 call 0x0011EB50
    c.esi = R32(c.esp + 0x34u);  // 00742BE7 mov esi, [esp+0x34]
    Push(c, 0x0u);  // 00742BEB push 0x00
    Push(c, 0x0u);  // 00742BED push 0x00
    Push(c, 0x0u);  // 00742BEF push 0x00
    c.eax = c.esp + 0x10u;  // 00742BF1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00742BF5 push eax
    Push(c, c.esi);  // 00742BF6 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 00742BF7 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00742C05);  // 00742BFF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00742C05 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00742C08 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00742C0C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742C19);  // 00742C14 call 0x0011D640
    Push(c, 0x3F666666u);  // 00742C19 push 0x3F666666
    CallAt(c, 0x0011E4F0, 0x00742C23);  // 00742C1E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00742C23 add esp, 0x04
    Push(c, 0x7F7ABCu);  // 00742C26 push 0x7F7ABC
    c.ecx = c.esp + 0x8u;  // 00742C2B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742C34);  // 00742C2F call 0x0011EB50
    Push(c, 0x0u);  // 00742C34 push 0x00
    Push(c, 0x0u);  // 00742C36 push 0x00
    Push(c, 0x0u);  // 00742C38 push 0x00
    c.ecx = c.esp + 0x10u;  // 00742C3A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00742C3E push ecx
    Push(c, c.esi);  // 00742C3F push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 00742C40 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00742C4E);  // 00742C48 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00742C4E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00742C51 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00742C55 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742C62);  // 00742C5D call 0x0011D640
    c.edx = R32(0x922030u);  // 00742C62 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x97Cu);  // 00742C68 mov eax, [edx+0x97C]
    c.ecx = c.esp + 0x14u;  // 00742C6E lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00742C72 push esi
    Push(c, c.ecx);  // 00742C73 push ecx
    W32(c.esp + 0xCu, c.eax);  // 00742C74 mov [esp+0x0C], eax
    CallAt(c, R32(0x922B20u), 0x00742C7E);  // 00742C78 call [0x00922B20]
    c.edx = R32(c.eax);  // 00742C7E mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00742C80 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00742C84 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00742C87 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00742C8B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00742C8E mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00742C92 push eax
    c.ecx = c.esp + 0x14u;  // 00742C93 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00742C97 push ecx
    Push(c, 0x40400000u);  // 00742C98 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00742C9D push 0x3F0CCCCD
    W32(c.esp + 0x28u, c.edx);  // 00742CA2 mov [esp+0x28], edx
    CallAt(c, R32(0x922444u), 0x00742CAC);  // 00742CA6 call [0x00922444]
    c.ecx = R32(c.esp + 0x38u);  // 00742CAC mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00742CB0 add esp, 0x18
    c.esi = Pop(c);  // 00742CB3 pop esi
    W32(c.fs_base, c.ecx);  // 00742CB4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00742CBB add esp, 0x28
    return Ret(c);  // 00742CBE ret
}

// BroLvl_eiledorf_PlaySound_Wait_Shell_incoming_742CC0 (00742CC0): calls the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake; in an SEH frame, its script strings released (the same code as BroLvl_eiledorf_PlaySound_Wait_Shell_incoming, 0x00742BC0, of EILEDORF)
void BroLvl_eiledorf_PlaySound_Wait_Shell_incoming_742CC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742CC0 push 0xFFFFFFFF
    Push(c, 0x365C44u);  // 00742CC2 push 0x365C44
    c.eax = R32(c.fs_base);  // 00742CC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00742CCD push eax
    W32(c.fs_base, c.esp);  // 00742CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00742CD5 sub esp, 0x1C
    Push(c, c.esi);  // 00742CD8 push esi
    Push(c, 0x81EAA4u);  // 00742CD9 push 0x81EAA4
    c.ecx = c.esp + 0x8u;  // 00742CDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742CE7);  // 00742CE2 call 0x0011EB50
    c.esi = R32(c.esp + 0x34u);  // 00742CE7 mov esi, [esp+0x34]
    Push(c, 0x0u);  // 00742CEB push 0x00
    Push(c, 0x0u);  // 00742CED push 0x00
    Push(c, 0x0u);  // 00742CEF push 0x00
    c.eax = c.esp + 0x10u;  // 00742CF1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00742CF5 push eax
    Push(c, c.esi);  // 00742CF6 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 00742CF7 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00742D05);  // 00742CFF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00742D05 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00742D08 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00742D0C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742D19);  // 00742D14 call 0x0011D640
    Push(c, 0x3F666666u);  // 00742D19 push 0x3F666666
    CallAt(c, 0x0011E4F0, 0x00742D23);  // 00742D1E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00742D23 add esp, 0x04
    Push(c, 0x7F50F0u);  // 00742D26 push 0x7F50F0
    c.ecx = c.esp + 0x8u;  // 00742D2B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742D34);  // 00742D2F call 0x0011EB50
    Push(c, 0x0u);  // 00742D34 push 0x00
    Push(c, 0x0u);  // 00742D36 push 0x00
    Push(c, 0x0u);  // 00742D38 push 0x00
    c.ecx = c.esp + 0x10u;  // 00742D3A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00742D3E push ecx
    Push(c, c.esi);  // 00742D3F push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 00742D40 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00742D4E);  // 00742D48 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00742D4E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00742D51 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00742D55 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742D62);  // 00742D5D call 0x0011D640
    c.edx = R32(0x922030u);  // 00742D62 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x97Cu);  // 00742D68 mov eax, [edx+0x97C]
    c.ecx = c.esp + 0x14u;  // 00742D6E lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00742D72 push esi
    Push(c, c.ecx);  // 00742D73 push ecx
    W32(c.esp + 0xCu, c.eax);  // 00742D74 mov [esp+0x0C], eax
    CallAt(c, R32(0x922B20u), 0x00742D7E);  // 00742D78 call [0x00922B20]
    c.edx = R32(c.eax);  // 00742D7E mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00742D80 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00742D84 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00742D87 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00742D8B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00742D8E mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00742D92 push eax
    c.ecx = c.esp + 0x14u;  // 00742D93 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00742D97 push ecx
    Push(c, 0x40400000u);  // 00742D98 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00742D9D push 0x3F0CCCCD
    W32(c.esp + 0x28u, c.edx);  // 00742DA2 mov [esp+0x28], edx
    CallAt(c, R32(0x922444u), 0x00742DAC);  // 00742DA6 call [0x00922444]
    c.ecx = R32(c.esp + 0x38u);  // 00742DAC mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00742DB0 add esp, 0x18
    c.esi = Pop(c);  // 00742DB3 pop esi
    W32(c.fs_base, c.ecx);  // 00742DB4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00742DBB add esp, 0x28
    return Ret(c);  // 00742DBE ret
}

// BroLvl_eiledorf_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_7484A0 (007484A0): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, 0x004735D0, of ORAN)
void BroLvl_eiledorf_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_7484A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007484A0 push 0xFFFFFFFF
    Push(c, 0x366278u);  // 007484A2 push 0x366278
    c.eax = R32(c.fs_base);  // 007484A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007484AD push eax
    W32(c.fs_base, c.esp);  // 007484AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007484B5 sub esp, 0x0C
    Push(c, c.ebx);  // 007484B8 push ebx
    Push(c, c.esi);  // 007484B9 push esi
    Push(c, c.edi);  // 007484BA push edi
    c.ebx = 0u;  // 007484BB xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 007484BD mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 007484C1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 007484C5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 007484C9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 007484CD push 0x04
    Push(c, 0x1u);  // 007484CF push 0x01
    c.ecx = c.esp + 0x14u;  // 007484D1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 007484D5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x007484DF);  // 007484DA call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 007484DF mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 007484E3 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 007484E7 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 007484EB push ecx
    c.eax = c.esp;  // 007484EC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007484EE mov [esp+0x2C], esp
    W32(c.edi, c.esi);  // 007484F2 mov [edi], esi
    c.ecx = R32(0x922E84u);  // 007484F4 mov ecx, [0x00922E84]
    Push(c, c.edx);  // 007484FA push edx
    Push(c, c.ecx);  // 007484FB push ecx
    W32(c.eax, c.ecx);  // 007484FC mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 007484FE lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00748502 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00748504 mov [esp+0x34], esp
    Push(c, c.eax);  // 00748508 push eax
    CallAt(c, 0x0011D5E0, 0x0074850E);  // 00748509 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0074850E mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00748512 push ecx
    c.esp = c.esp - 0xCu;  // 00748513 sub esp, 0x0C
    c.ecx = c.esp;  // 00748516 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 00748518 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 0074851C mov [esp+0x50], esp
    Push(c, c.edx);  // 00748520 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00748521 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 00748526 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00748528 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0074852B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00748533);  // 0074852E call 0x0045C270
    Push(c, c.ecx);  // 00748533 push ecx
    c.eax = c.esp;  // 00748534 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00748536 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0074853A mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0074853C mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x00748546);  // 00748541 call 0x0016CE40
    Push(c, c.edi);  // 00748546 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00748547 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x00748550);  // 0074854B call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00748550 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 00748553 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00748557 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00748564);  // 0074855F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00748564 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00748568 pop edi
    c.esi = Pop(c);  // 00748569 pop esi
    W32(c.fs_base, c.ecx);  // 0074856A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00748571 pop ebx
    c.esp = c.esp + 0x18u;  // 00748572 add esp, 0x18
    return Ret(c);  // 00748575 ret
}

// BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 (007497F0): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_eiledorf_CountAliveSentients, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x3F800000); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_67A670, 0x0067A670, of TROINA)
void BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007497F0 push 0xFFFFFFFF
    Push(c, 0x366420u);  // 007497F2 push 0x366420
    c.eax = R32(c.fs_base);  // 007497F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007497FD push eax
    W32(c.fs_base, c.esp);  // 007497FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00749805 sub esp, 0x14
    Push(c, c.ebx);  // 00749808 push ebx
    Push(c, c.esi);  // 00749809 push esi
    c.ebx = 0u;  // 0074980A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 0074980C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749810 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00749814 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00749818 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 0074981C push ebx
    c.ecx = c.esp + 0x14u;  // 0074981D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00749821 push ecx
    c.eax = 0x2D36ED4Eu;  // 00749822 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00749827 push eax
    c.edx = c.esp + 0x3Cu;  // 00749828 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0074982C push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0074982D mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00749837);  // 00749832 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 00749837 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0074983B add esp, 0x10
    if (c.eax == c.ebx) goto loc_0074988C;  // 00749840 jz 0x0074988C
    c.esi = R32(c.esp + 0x34u);  // 00749842 mov esi, [esp+0x34]
loc_00749846:
    c.esp = c.esp - 0xCu;  // 00749846 sub esp, 0x0C
    c.ecx = c.esp;  // 00749849 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 0074984B lea eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 0074984F mov [esp+0x14], esp
    Push(c, c.eax);  // 00749853 push eax
    W32(c.ecx, c.ebx);  // 00749854 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00749856 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00749859 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00749861);  // 0074985C call 0x0045C270
    c.ecx = c.esp + 0x18u;  // 00749861 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00749865 push ecx
    CallAt(c, 0x00749610, 0x0074986B);  // 00749866 call 0x00749610
    c.eax = R32(c.eax);  // 0074986B mov eax, [eax]
    c.edx = 0u;  // 0074986D xor edx, edx
    c.esp = c.esp + 0x10u;  // 0074986F add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 00749874 setl dl
    c.eax = c.edx;  // 00749877 mov eax, edx
    if (c.eax != c.ebx) goto loc_0074988C;  // 0074987B jnz 0x0074988C
    Push(c, 0x3F800000u);  // 0074987D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00749887);  // 00749882 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00749887 add esp, 0x04
    goto loc_00749846;  // 0074988A jmp 0x00749846
loc_0074988C:
    c.eax = R32(0x922030u);  // 0074988C mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 00749893 jz 0x0074989A
        c.eax = c.eax + 0x4u;  // 00749895 add eax, 0x04
        goto loc_0074989C;  // 00749898 jmp 0x0074989C
    }
    c.eax = 0u;  // 0074989A xor eax, eax
loc_0074989C:
    c.ecx = R32(c.esp + 0x38u);  // 0074989C mov ecx, [esp+0x38]
    c.eax = R32(c.eax);  // 007498A0 mov eax, [eax]
    Push(c, c.ecx);  // 007498A2 push ecx
    Push(c, c.eax);  // 007498A3 push eax
    CallAt(c, R32(0x9221A4u), 0x007498AA);  // 007498A4 call [0x009221A4]
    c.eax = R32(c.esp + 0x18u);  // 007498AA mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 007498AE add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007498B3 mov byte ptr [esp+0x24], bl
    if (ua != ub) {  // 007498B7 jz 0x007498C2
        Push(c, c.eax);  // 007498B9 push eax
        CallAt(c, 0x002F5E10, 0x007498BF);  // 007498BA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007498BF add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 007498C2 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007498C6 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007498D3);  // 007498CE call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 007498D3 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 007498D7 pop esi
    W32(c.fs_base, c.ecx);  // 007498D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007498DF pop ebx
    c.esp = c.esp + 0x20u;  // 007498E0 add esp, 0x20
    return Ret(c);  // 007498E3 ret
}

// BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 (00749A00): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_eiledorf_CountAliveSentients, Scr_Wait, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270, 0x0067A770, of TROINA)
void BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749A00 push 0xFFFFFFFF
    Push(c, 0x36645Cu);  // 00749A02 push 0x36645C
    c.eax = R32(c.fs_base);  // 00749A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00749A0D push eax
    W32(c.fs_base, c.esp);  // 00749A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00749A15 sub esp, 0x14
    Push(c, c.ebx);  // 00749A18 push ebx
    Push(c, c.esi);  // 00749A19 push esi
    c.ebx = 0u;  // 00749A1A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 00749A1C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749A20 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00749A24 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00749A28 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 00749A2C push ebx
    c.ecx = c.esp + 0x14u;  // 00749A2D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00749A31 push ecx
    c.eax = 0x2D36ED4Eu;  // 00749A32 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00749A37 push eax
    c.edx = c.esp + 0x3Cu;  // 00749A38 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00749A3C push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00749A3D mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00749A47);  // 00749A42 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 00749A47 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00749A4B add esp, 0x10
    if (c.eax == c.ebx) goto loc_00749A9C;  // 00749A50 jz 0x00749A9C
    c.esi = R32(c.esp + 0x34u);  // 00749A52 mov esi, [esp+0x34]
loc_00749A56:
    c.esp = c.esp - 0xCu;  // 00749A56 sub esp, 0x0C
    c.ecx = c.esp;  // 00749A59 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 00749A5B lea eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 00749A5F mov [esp+0x14], esp
    Push(c, c.eax);  // 00749A63 push eax
    W32(c.ecx, c.ebx);  // 00749A64 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00749A66 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00749A69 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00749A71);  // 00749A6C call 0x0045C270
    c.ecx = c.esp + 0x18u;  // 00749A71 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00749A75 push ecx
    CallAt(c, 0x00749610, 0x00749A7B);  // 00749A76 call 0x00749610
    c.eax = R32(c.eax);  // 00749A7B mov eax, [eax]
    c.edx = 0u;  // 00749A7D xor edx, edx
    c.esp = c.esp + 0x10u;  // 00749A7F add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 00749A84 setl dl
    c.eax = c.edx;  // 00749A87 mov eax, edx
    if (c.eax != c.ebx) goto loc_00749A9C;  // 00749A8B jnz 0x00749A9C
    Push(c, 0x3F800000u);  // 00749A8D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00749A97);  // 00749A92 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00749A97 add esp, 0x04
    goto loc_00749A56;  // 00749A9A jmp 0x00749A56
loc_00749A9C:
    c.eax = R32(c.esp + 0x10u);  // 00749A9C mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00749AA2 mov byte ptr [esp+0x24], bl
    if (ua != ub) {  // 00749AA6 jz 0x00749AB1
        Push(c, c.eax);  // 00749AA8 push eax
        CallAt(c, 0x002F5E10, 0x00749AAE);  // 00749AA9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00749AAE add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 00749AB1 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00749AB5 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00749AC2);  // 00749ABD call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00749AC2 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00749AC6 pop esi
    W32(c.fs_base, c.ecx);  // 00749AC7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00749ACE pop ebx
    c.esp = c.esp + 0x20u;  // 00749ACF add esp, 0x20
    return Ret(c);  // 00749AD2 ret
}

// BroLvl_eiledorf_WaitTill_SpawnGroupByTargetname_cemetery_germans2 (0075B270): calls Scr_WaitTill, BroLvl_eilendorf_SpawnGroupByTargetname ("cemetery_germans2"), Scr_WaitTill, BroLvl_eilendorf_SpawnGroupByTargetname ("cemetery_germans3"), 0x75AB10 (2 times)
void BroLvl_eiledorf_WaitTill_SpawnGroupByTargetname_cemetery_germans2(X86Context& c) {
    Push(c, c.ecx);  // 0075B270 push ecx
    c.ecx = R32(0x922030u);  // 0075B271 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x988u)));  // 0075B277 mov al, byte ptr [ecx+0x988]
    if ((c.eax & 0xFF) == 0) {  // 0075B27F jnz 0x0075B29B
        c.eax = 0xA8CDEE5u;  // 0075B281 mov eax, 0xA8CDEE5
        Push(c, c.eax);  // 0075B286 push eax
        Push(c, c.ecx);  // 0075B287 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0075B288 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0075B28B mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0075B28D mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0075B291 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0075B298);  // 0075B293 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075B298 add esp, 0x08
    }
    Push(c, c.ecx);  // 0075B29B push ecx
    W32(c.esp + 0x4u, c.esp);  // 0075B29C mov [esp+0x04], esp
    c.eax = c.esp;  // 0075B2A0 mov eax, esp
    Push(c, c.ecx);  // 0075B2A2 push ecx
    c.ecx = c.esp;  // 0075B2A3 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0075B2A5 mov [esp+0x08], esp
    Push(c, 0x820378u);  // 0075B2A9 push 0x820378
    W8(c.eax, uint8_t(0x1u));  // 0075B2AE mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075B2B6);  // 0075B2B1 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0075B2BB);  // 0075B2B6 call 0x0074A5D0
    c.eax = R32(0x922030u);  // 0075B2BB mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Au)));  // 0075B2C0 mov cl, byte ptr [eax+0x96A]
    c.esp = c.esp + 0x8u;  // 0075B2C6 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0075B2CB jnz 0x0075B2E7
        c.edx = R32(c.eax + 0x4u);  // 0075B2CD mov edx, [eax+0x04]
        c.ecx = 0x88CDEE5u;  // 0075B2D0 mov ecx, 0x88CDEE5
        Push(c, c.ecx);  // 0075B2D5 push ecx
        Push(c, c.ecx);  // 0075B2D6 push ecx
        c.ecx = c.esp;  // 0075B2D7 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0075B2D9 mov [esp+0x08], esp
        W32(c.ecx, c.edx);  // 0075B2DD mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0075B2E4);  // 0075B2DF call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075B2E4 add esp, 0x08
    }
    Push(c, c.ecx);  // 0075B2E7 push ecx
    W32(c.esp + 0x4u, c.esp);  // 0075B2E8 mov [esp+0x04], esp
    c.eax = c.esp;  // 0075B2EC mov eax, esp
    Push(c, c.ecx);  // 0075B2EE push ecx
    c.ecx = c.esp;  // 0075B2EF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0075B2F1 mov [esp+0x08], esp
    Push(c, 0x820364u);  // 0075B2F5 push 0x820364
    W8(c.eax, uint8_t(0x1u));  // 0075B2FA mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075B302);  // 0075B2FD call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0075B307);  // 0075B302 call 0x0074A5D0
    c.eax = R32(0x922030u);  // 0075B307 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075B30C add esp, 0x08
    if (c.eax != 0) {  // 0075B311 jz 0x0075B32A
        Push(c, c.ecx);  // 0075B313 push ecx
        c.eax = c.eax + 0x4u;  // 0075B314 add eax, 0x04
        c.eax = R32(c.eax);  // 0075B317 mov eax, [eax]
        c.ecx = c.esp;  // 0075B319 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0075B31B mov [esp+0x04], esp
        W32(c.ecx, c.eax);  // 0075B31F mov [ecx], eax
        CallAt(c, 0x0075AB10, 0x0075B326);  // 0075B321 call 0x0075AB10
        c.esp = c.esp + 0x8u;  // 0075B326 add esp, 0x08
        return Ret(c);  // 0075B329 ret
    }
    Push(c, c.ecx);  // 0075B32A push ecx
    c.eax = 0u;  // 0075B32B xor eax, eax
    c.eax = R32(c.eax);  // 0075B32D mov eax, [eax]
    c.ecx = c.esp;  // 0075B32F mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0075B331 mov [esp+0x04], esp
    W32(c.ecx, c.eax);  // 0075B335 mov [ecx], eax
    CallAt(c, 0x0075AB10, 0x0075B33C);  // 0075B337 call 0x0075AB10
    c.esp = c.esp + 0x8u;  // 0075B33C add esp, 0x08
    return Ret(c);  // 0075B33F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073E1E0) { decomp::BroLvl_eiledorf_ScrWait_NotifyName_RandomFloatRange_finished_spawning(ctx); }
DECOMP_FUNC(0073F4D0) { decomp::BroLvl_eiledorf_EndOn_ScrWait_NotifyName_bunker1_clear(ctx); }
DECOMP_FUNC(00740740) { decomp::BroLvl_eilendorf_SetupCemeteryTriggers(ctx); }
DECOMP_FUNC(00740850) { decomp::BroLvl_eilendorf_SetupCemeteryTriggers_EILEDORF_740850(ctx); }
DECOMP_FUNC(007427C0) { decomp::BroLvl_eilendorf_SetLod0Characters_2(ctx); }
DECOMP_FUNC(00742BC0) { decomp::BroLvl_eiledorf_PlaySound_Wait_Shell_incoming(ctx); }
DECOMP_FUNC(00742CC0) { decomp::BroLvl_eiledorf_PlaySound_Wait_Shell_incoming_742CC0(ctx); }
DECOMP_FUNC(007484A0) { decomp::BroLvl_eiledorf_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_7484A0(ctx); }
DECOMP_FUNC(007497F0) { decomp::BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0(ctx); }
DECOMP_FUNC(00749A00) { decomp::BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00(ctx); }
DECOMP_FUNC(0075B270) { decomp::BroLvl_eiledorf_WaitTill_SpawnGroupByTargetname_cemetery_germans2(ctx); }
