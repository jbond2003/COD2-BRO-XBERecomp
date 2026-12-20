// script / DRAGEETH mission section, agent 2 round 33: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_Wait_PlaySound_PROL_Event1_Tank_Scrape_790AC0 (00790AC0): calls Scr_Wait, the script interface's GScr_PlaySound ("fire_fuel_area_medium_a"); in an SEH frame, its script strings released (the same code as BroLvl_prologue_Wait_PlaySound_PROL_Event1_Tank_Scrape, 0x0041CE90, of PROLOGUE)
void BroLvl_drageeth_Wait_PlaySound_PROL_Event1_Tank_Scrape_790AC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790AC0 push 0xFFFFFFFF
    Push(c, 0x369CD9u);  // 00790AC2 push 0x369CD9
    c.eax = R32(c.fs_base);  // 00790AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00790ACD push eax
    W32(c.fs_base, c.esp);  // 00790ACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00790AD5 push ecx
    Push(c, 0x3E4CCCCDu);  // 00790AD6 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00790AE0);  // 00790ADB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00790AE0 add esp, 0x04
    Push(c, 0x8222DCu);  // 00790AE3 push 0x8222DC
    c.ecx = c.esp + 0x4u;  // 00790AE8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00790AF1);  // 00790AEC call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 00790AF1 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00790AF5 push 0x00
    Push(c, 0x0u);  // 00790AF7 push 0x00
    Push(c, 0x0u);  // 00790AF9 push 0x00
    c.eax = c.esp + 0xCu;  // 00790AFB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00790AFF push eax
    Push(c, c.ecx);  // 00790B00 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00790B01 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00790B0F);  // 00790B09 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00790B0F add esp, 0x14
    c.ecx = c.esp;  // 00790B12 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00790B15 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00790B22);  // 00790B1D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00790B22 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00790B26 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00790B2D add esp, 0x10
    return Ret(c);  // 00790B30 ret
}

// BroLvl_drageeth_MusicStop_Wait (00792070): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay; in an SEH frame, its script strings released
void BroLvl_drageeth_MusicStop_Wait(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00792070 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00792076 push 0xFFFFFFFF
    Push(c, 0x369F2Du);  // 00792078 push 0x369F2D
    Push(c, c.eax);  // 0079207D push eax
    W32(c.fs_base, c.esp);  // 0079207E mov fs:[0x00000000], esp
    Push(c, 0x0u);  // 00792085 push 0x00
    W32(c.esp + 0xCu, 0x0u);  // 00792087 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x92230Cu), 0x00792095);  // 0079208F call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 00792095 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0079209F);  // 0079209A call 0x0011E4F0
    c.eax = c.esp + 0x18u;  // 0079209F lea eax, [esp+0x18]
    Push(c, c.eax);  // 007920A3 push eax
    CallAt(c, R32(0x922308u), 0x007920AA);  // 007920A4 call [0x00922308]
    c.esp = c.esp + 0xCu;  // 007920AA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 007920AD lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 007920B1 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007920BE);  // 007920B9 call 0x0011D640
    c.ecx = R32(c.esp);  // 007920BE mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 007920C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 007920C8 add esp, 0x0C
    return Ret(c);  // 007920CB ret
}

// BroLvl_drageeth_WaitTillTimeout_StartThreadFunctor1 (007938F0): calls Scr_WaitTillTimeout, Scr_StartThreadFunctor1
void BroLvl_drageeth_WaitTillTimeout_StartThreadFunctor1(X86Context& c) {
    c.eax = 0x447332CDu;  // 007938F0 mov eax, 0x447332CD
    Push(c, 0x42540000u);  // 007938F5 push 0x42540000
    Push(c, c.eax);  // 007938FA push eax
    Push(c, c.ecx);  // 007938FB push ecx
    c.ecx = R32(0x9220D8u);  // 007938FC mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 00793902 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 00793908 mov eax, esp
    W32(c.eax, c.edx);  // 0079390A mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x00793911);  // 0079390C call 0x0011E5E0
    c.eax = R32(0x9220D8u);  // 00793911 mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 00793916 add esp, 0x0C
    if (c.eax != 0) {  // 0079391B jz 0x00793922
        c.eax = c.eax + 0x4u;  // 0079391D add eax, 0x04
        goto loc_00793924;  // 00793920 jmp 0x00793924
    }
    c.eax = 0u;  // 00793922 xor eax, eax
loc_00793924:
    c.eax = R32(c.eax);  // 00793924 mov eax, [eax]
    Push(c, c.ecx);  // 00793926 push ecx
    c.ecx = c.esp;  // 00793927 mov ecx, esp
    Push(c, 0x790B40u);  // 00793929 push 0x790B40
    Push(c, 0x0u);  // 0079392E push 0x00
    Push(c, 0x0u);  // 00793930 push 0x00
    Push(c, 0x0u);  // 00793932 push 0x00
    Push(c, 0x0u);  // 00793934 push 0x00
    W32(c.ecx, c.eax);  // 00793936 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0079393D);  // 00793938 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079393D add esp, 0x18
    return Ret(c);  // 00793940 ret
}

// BroLvl_drageeth_Wait_StartThreadFunctor1 (00795940): calls Scr_Wait, Scr_StartThreadFunctor1
void BroLvl_drageeth_Wait_StartThreadFunctor1(X86Context& c) {
    Push(c, 0x41F00000u);  // 00795940 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x0079594A);  // 00795945 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079594A mov eax, [0x009220D8]
    W32(c.eax + 0x908u, 0x1u);  // 0079594F mov dword ptr [eax+0x908], 0x01
    c.ecx = R32(0x9220D8u);  // 00795959 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x4u);  // 0079595F mov edx, [ecx+0x04]
    c.eax = c.esp;  // 00795962 mov eax, esp
    Push(c, 0x793A00u);  // 00795964 push 0x793A00
    Push(c, 0x0u);  // 00795969 push 0x00
    Push(c, 0x0u);  // 0079596B push 0x00
    Push(c, 0x0u);  // 0079596D push 0x00
    Push(c, 0x0u);  // 0079596F push 0x00
    W32(c.eax, c.edx);  // 00795971 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00795978);  // 00795973 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00795978 add esp, 0x18
    return Ret(c);  // 0079597B ret
}

// BroLvl_drageeth_Wait_GetEntArrayFirst_p47_bridge_org (00796AA0): calls Scr_Wait, BroLvl_drageeth_GetEntArrayFirst ("p47_bridge_org")
void BroLvl_drageeth_Wait_GetEntArrayFirst_p47_bridge_org(X86Context& c) {
    Push(c, c.ecx);  // 00796AA0 push ecx
    Push(c, 0x3F800000u);  // 00796AA1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00796AAB);  // 00796AA6 call 0x0011E4F0
    c.ecx = c.esp;  // 00796AAB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00796AAD mov [esp+0x04], esp
    Push(c, 0x822738u);  // 00796AB1 push 0x822738
    CallAt(c, 0x0011EB50, 0x00796ABB);  // 00796AB6 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00796ABB lea eax, [esp+0x04]
    Push(c, c.eax);  // 00796ABF push eax
    CallAt(c, 0x007942F0, 0x00796AC5);  // 00796AC0 call 0x007942F0
    c.ecx = R32(c.eax);  // 00796AC5 mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 00796AC7 mov edx, [0x009220D8]
    W32(c.edx + 0x860u, c.ecx);  // 00796ACD mov [edx+0x860], ecx
    c.esp = c.esp + 0xCu;  // 00796AD3 add esp, 0x0C
    return Ret(c);  // 00796AD6 ret
}

// BroLvl_drageeth_Wait_StartThreadFunctor1_797960 (00797960): calls Scr_Wait, Scr_StartThreadFunctor1 (the same code as BroLvl_drageeth_Wait_StartThreadFunctor1, 0x00795940, of DRAGEETH)
void BroLvl_drageeth_Wait_StartThreadFunctor1_797960(X86Context& c) {
    Push(c, 0x41700000u);  // 00797960 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0079796A);  // 00797965 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079796A mov eax, [0x009220D8]
    W32(c.eax + 0x908u, 0x1u);  // 0079796F mov dword ptr [eax+0x908], 0x01
    c.ecx = R32(0x9220D8u);  // 00797979 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x4u);  // 0079797F mov edx, [ecx+0x04]
    c.eax = c.esp;  // 00797982 mov eax, esp
    Push(c, 0x793A00u);  // 00797984 push 0x793A00
    Push(c, 0x0u);  // 00797989 push 0x00
    Push(c, 0x0u);  // 0079798B push 0x00
    Push(c, 0x0u);  // 0079798D push 0x00
    Push(c, 0x0u);  // 0079798F push 0x00
    W32(c.eax, c.edx);  // 00797991 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00797998);  // 00797993 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00797998 add esp, 0x18
    return Ret(c);  // 0079799B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00790AC0) { decomp::BroLvl_drageeth_Wait_PlaySound_PROL_Event1_Tank_Scrape_790AC0(ctx); }
DECOMP_FUNC(00792070) { decomp::BroLvl_drageeth_MusicStop_Wait(ctx); }
DECOMP_FUNC(007938F0) { decomp::BroLvl_drageeth_WaitTillTimeout_StartThreadFunctor1(ctx); }
DECOMP_FUNC(00795940) { decomp::BroLvl_drageeth_Wait_StartThreadFunctor1(ctx); }
DECOMP_FUNC(00796AA0) { decomp::BroLvl_drageeth_Wait_GetEntArrayFirst_p47_bridge_org(ctx); }
DECOMP_FUNC(00797960) { decomp::BroLvl_drageeth_Wait_StartThreadFunctor1_797960(ctx); }
