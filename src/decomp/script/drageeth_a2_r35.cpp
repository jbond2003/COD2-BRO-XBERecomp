// script / DRAGEETH mission section, agent 2 round 35: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_ScrEnt_GetScriptNoteworthy_HashScriptString_delete_791DC0 (00791DC0): calls ScrCall_ScrEnt_GetScriptNoteworthy (2 times), Scr_HashScriptString, Scr_HashName ("delete"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released (the same code as BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_HashScriptString_delete, 0x00697430, of OMAHEACH)
void BroLvl_drageeth_ScrEnt_GetScriptNoteworthy_HashScriptString_delete_791DC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00791DC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791DC6 push 0xFFFFFFFF
    Push(c, 0x369EF9u);  // 00791DC8 push 0x369EF9
    Push(c, c.eax);  // 00791DCD push eax
    W32(c.fs_base, c.esp);  // 00791DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00791DD5 sub esp, 0x0C
    Push(c, c.ebx);  // 00791DD8 push ebx
    c.eax = c.esp + 0x4u;  // 00791DD9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00791DDD push eax
    c.ecx = c.esp + 0x24u;  // 00791DDE lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x00791DE7);  // 00791DE2 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 00791DEA lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00791DEE setnz bl
    CallAt(c, 0x0011D640, 0x00791DF6);  // 00791DF1 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00791DF8 pop ebx
    if (ua == 0) goto loc_00791E64;  // 00791DF9 jz 0x00791E64
    Push(c, c.esi);  // 00791DFB push esi
    c.ecx = c.esp + 0x4u;  // 00791DFC lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00791E00 push ecx
    c.ecx = c.esp + 0x24u;  // 00791E01 lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x00791E0A);  // 00791E05 call 0x0011A0D0
    Push(c, c.eax);  // 00791E0A push eax
    c.edx = c.esp + 0xCu;  // 00791E0B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00791E0F push edx
    W32(c.esp + 0x20u, 0x0u);  // 00791E10 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D8B0, 0x00791E1D);  // 00791E18 call 0x0011D8B0
    c.esi = R32(c.eax);  // 00791E1D mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 00791E1F add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00791E22 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00791E26 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00791E33);  // 00791E2E call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00791E33 lea eax, [esp+0x0C]
    Push(c, 0x7F513Cu);  // 00791E37 push 0x7F513C
    Push(c, c.eax);  // 00791E3C push eax
    CallAt(c, 0x0011D890, 0x00791E42);  // 00791E3D call 0x0011D890
    c.ecx = R32(c.eax);  // 00791E42 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00791E44 add esp, 0x08
    ua = c.esi; ub = c.ecx;
    c.esi = Pop(c);  // 00791E49 pop esi
    if (ua != ub) goto loc_00791E64;  // 00791E4A jnz 0x00791E64
    Push(c, 0x3F800000u);  // 00791E4C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00791E56);  // 00791E51 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 00791E56 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00791E5A push ecx
    CallAt(c, R32(0x922540u), 0x00791E61);  // 00791E5B call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00791E61 add esp, 0x08
loc_00791E64:
    c.ecx = R32(c.esp + 0xCu);  // 00791E64 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00791E68 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00791E6F add esp, 0x18
    return Ret(c);  // 00791E72 ret
}

// BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning (00792C90): calls the script interface's Scr_EndOn, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_pathnode_PROLOGUE, Scr_StartThreadFunctor1, Scr_WaitTill
void BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x9220D8u);  // 00792C90 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 00792C97 push esi
    Push(c, c.edi);  // 00792C98 push edi
    if (ua != 0) {  // 00792C99 jz 0x00792CA0
        c.eax = c.eax + 0x4u;  // 00792C9B add eax, 0x04
        goto loc_00792CA2;  // 00792C9E jmp 0x00792CA2
    }
    c.eax = 0u;  // 00792CA0 xor eax, eax
loc_00792CA2:
    c.eax = R32(c.eax);  // 00792CA2 mov eax, [eax]
    Push(c, 0xCEC43F41u);  // 00792CA4 push 0xCEC43F41
    Push(c, c.eax);  // 00792CA9 push eax
    CallAt(c, R32(0x922188u), 0x00792CB0);  // 00792CAA call [0x00922188]
    c.edi = R32(c.esp + 0x18u);  // 00792CB0 mov edi, [esp+0x18]
loc_00792CB4:
    c.esp = c.esp + 0x8u;  // 00792CB4 add esp, 0x08
    Push(c, 0x0u);  // 00792CB7 push 0x00
    Push(c, c.edi);  // 00792CB9 push edi
    CallAt(c, R32(0x922520u), 0x00792CC0);  // 00792CBA call [0x00922520]
    c.esi = c.eax;  // 00792CC0 mov esi, eax
    Push(c, c.esi);  // 00792CC2 push esi
    CallAt(c, R32(0x922214u), 0x00792CC9);  // 00792CC3 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00792CC9 add esp, 0x0C
    if (c.eax != 0) {  // 00792CCE jz 0x00792D2C
        Push(c, 0x7F6000u);  // 00792CD0 push 0x7F6000
        Push(c, c.ecx);  // 00792CD5 push ecx
        c.eax = c.esp;  // 00792CD6 mov eax, esp
        W32(c.eax, c.esi);  // 00792CD8 mov [eax], esi
        CallAt(c, 0x0011E750, 0x00792CDF);  // 00792CDA call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00792CDF add esp, 0x08
        c.eax = c.esp + 0x14u;  // 00792CE2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00792CE6 push eax
        Push(c, c.ecx);  // 00792CE7 push ecx
        c.eax = c.esp;  // 00792CE8 mov eax, esp
        Push(c, 0x78FA70u);  // 00792CEA push 0x78FA70
        Push(c, 0x0u);  // 00792CEF push 0x00
        Push(c, 0x0u);  // 00792CF1 push 0x00
        Push(c, 0x0u);  // 00792CF3 push 0x00
        Push(c, 0x0u);  // 00792CF5 push 0x00
        W32(c.eax, c.esi);  // 00792CF7 mov [eax], esi
        CallAt(c, 0x0045AAD0, 0x00792CFE);  // 00792CF9 call 0x0045AAD0
        c.esp = c.esp + 0x18u;  // 00792CFE add esp, 0x18
        c.eax = c.esp;  // 00792D01 mov eax, esp
        Push(c, 0x78FB60u);  // 00792D03 push 0x78FB60
        Push(c, 0x0u);  // 00792D08 push 0x00
        Push(c, 0x0u);  // 00792D0A push 0x00
        Push(c, 0x0u);  // 00792D0C push 0x00
        Push(c, 0x0u);  // 00792D0E push 0x00
        W32(c.eax, c.esi);  // 00792D10 mov [eax], esi
        CallAt(c, 0x0011A910, 0x00792D17);  // 00792D12 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00792D17 add esp, 0x18
        c.eax = 0x93412035u;  // 00792D1A mov eax, 0x93412035
        Push(c, c.eax);  // 00792D1F push eax
        Push(c, c.ecx);  // 00792D20 push ecx
        c.eax = c.esp;  // 00792D21 mov eax, esp
        W32(c.eax, c.esi);  // 00792D23 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00792D2A);  // 00792D25 call 0x0011E570
        goto loc_00792CB4;  // 00792D2A jmp 0x00792CB4
    }
    c.edi = Pop(c);  // 00792D2C pop edi
    c.esi = Pop(c);  // 00792D2D pop esi
    return Ret(c);  // 00792D2E ret
}

// BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning_7933D0 (007933D0): calls the script interface's Scr_EndOn, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_pathnode_PROLOGUE, Scr_StartThreadFunctor1, Scr_WaitTill (the same code as BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning, 0x00792C90, of DRAGEETH)
void BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning_7933D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x9220D8u);  // 007933D0 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 007933D7 push esi
    Push(c, c.edi);  // 007933D8 push edi
    if (ua != 0) {  // 007933D9 jz 0x007933E0
        c.eax = c.eax + 0x4u;  // 007933DB add eax, 0x04
        goto loc_007933E2;  // 007933DE jmp 0x007933E2
    }
    c.eax = 0u;  // 007933E0 xor eax, eax
loc_007933E2:
    c.eax = R32(c.eax);  // 007933E2 mov eax, [eax]
    Push(c, 0x7B17741Du);  // 007933E4 push 0x7B17741D
    Push(c, c.eax);  // 007933E9 push eax
    CallAt(c, R32(0x922188u), 0x007933F0);  // 007933EA call [0x00922188]
    c.edi = R32(c.esp + 0x18u);  // 007933F0 mov edi, [esp+0x18]
loc_007933F4:
    c.esp = c.esp + 0x8u;  // 007933F4 add esp, 0x08
    Push(c, 0x0u);  // 007933F7 push 0x00
    Push(c, c.edi);  // 007933F9 push edi
    CallAt(c, R32(0x922520u), 0x00793400);  // 007933FA call [0x00922520]
    c.esi = c.eax;  // 00793400 mov esi, eax
    Push(c, c.esi);  // 00793402 push esi
    CallAt(c, R32(0x922214u), 0x00793409);  // 00793403 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00793409 add esp, 0x0C
    if (c.eax != 0) {  // 0079340E jz 0x0079346C
        Push(c, 0x7F6000u);  // 00793410 push 0x7F6000
        Push(c, c.ecx);  // 00793415 push ecx
        c.eax = c.esp;  // 00793416 mov eax, esp
        W32(c.eax, c.esi);  // 00793418 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0079341F);  // 0079341A call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0079341F add esp, 0x08
        c.eax = c.esp + 0x14u;  // 00793422 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00793426 push eax
        Push(c, c.ecx);  // 00793427 push ecx
        c.eax = c.esp;  // 00793428 mov eax, esp
        Push(c, 0x78FEB0u);  // 0079342A push 0x78FEB0
        Push(c, 0x0u);  // 0079342F push 0x00
        Push(c, 0x0u);  // 00793431 push 0x00
        Push(c, 0x0u);  // 00793433 push 0x00
        Push(c, 0x0u);  // 00793435 push 0x00
        W32(c.eax, c.esi);  // 00793437 mov [eax], esi
        CallAt(c, 0x0045AAD0, 0x0079343E);  // 00793439 call 0x0045AAD0
        c.esp = c.esp + 0x18u;  // 0079343E add esp, 0x18
        c.eax = c.esp;  // 00793441 mov eax, esp
        Push(c, 0x78FFA0u);  // 00793443 push 0x78FFA0
        Push(c, 0x0u);  // 00793448 push 0x00
        Push(c, 0x0u);  // 0079344A push 0x00
        Push(c, 0x0u);  // 0079344C push 0x00
        Push(c, 0x0u);  // 0079344E push 0x00
        W32(c.eax, c.esi);  // 00793450 mov [eax], esi
        CallAt(c, 0x0011A910, 0x00793457);  // 00793452 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00793457 add esp, 0x18
        c.eax = 0x93412035u;  // 0079345A mov eax, 0x93412035
        Push(c, c.eax);  // 0079345F push eax
        Push(c, c.ecx);  // 00793460 push ecx
        c.eax = c.esp;  // 00793461 mov eax, esp
        W32(c.eax, c.esi);  // 00793463 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0079346A);  // 00793465 call 0x0011E570
        goto loc_007933F4;  // 0079346A jmp 0x007933F4
    }
    c.edi = Pop(c);  // 0079346C pop edi
    c.esi = Pop(c);  // 0079346D pop esi
    return Ret(c);  // 0079346E ret
}

// BroLvl_drageeth_ScrWait_NotifyName_PlaySound_fuel_truck_explo (007935D0): calls ScrWait_NotifyName ("fuel truck explo"), the script interface's GScr_PlaySound ("flak88_exp"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_drageeth_ScrWait_NotifyName_PlaySound_fuel_truck_explo(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007935D0 push 0xFFFFFFFF
    Push(c, 0x36A005u);  // 007935D2 push 0x36A005
    c.eax = R32(c.fs_base);  // 007935D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007935DD push eax
    W32(c.fs_base, c.esp);  // 007935DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007935E5 push ecx
    Push(c, c.esi);  // 007935E6 push esi
    Push(c, 0x822548u);  // 007935E7 push 0x822548
    Push(c, c.ecx);  // 007935EC push ecx
    c.ecx = R32(0x9220D8u);  // 007935ED mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 007935F3 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 007935F9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007935FB mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007935FF mov [eax], edx
    CallAt(c, 0x0011E750, 0x00793606);  // 00793601 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00793606 add esp, 0x08
    Push(c, 0x814A80u);  // 00793609 push 0x814A80
    c.ecx = c.esp + 0x8u;  // 0079360E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00793617);  // 00793612 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00793617 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x848u);  // 0079361C mov eax, [eax+0x848]
    Push(c, 0x0u);  // 00793622 push 0x00
    Push(c, 0x0u);  // 00793624 push 0x00
    Push(c, 0x0u);  // 00793626 push 0x00
    c.ecx = c.esp + 0x10u;  // 00793628 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079362C push ecx
    Push(c, c.eax);  // 0079362D push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079362E mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079363C);  // 00793636 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079363C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0079363F lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00793643 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00793650);  // 0079364B call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00793650 mov edx, [0x009220D8]
    c.esi = R32(c.edx + 0x848u);  // 00793656 mov esi, [edx+0x848]
    Push(c, 0xCu);  // 0079365C push 0x0C
    CallAt(c, R32(0x922928u), 0x00793664);  // 0079365E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00793664 add esp, 0x04
    if (c.eax != 0) {  // 00793669 jz 0x0079367D
        W32(c.eax, 0x7F5BA0u);  // 0079366B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790AC0u);  // 00793671 mov dword ptr [eax+0x04], 0x790AC0
        W32(c.eax + 0x8u, c.esi);  // 00793678 mov [eax+0x08], esi
        goto loc_0079367F;  // 0079367B jmp 0x0079367F
    }
    c.eax = 0u;  // 0079367D xor eax, eax
loc_0079367F:
    Push(c, 0x0u);  // 0079367F push 0x00
    Push(c, c.eax);  // 00793681 push eax
    Push(c, c.esi);  // 00793682 push esi
    Push(c, 0x0u);  // 00793683 push 0x00
    Push(c, 0x0u);  // 00793685 push 0x00
    Push(c, 0x0u);  // 00793687 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079368F);  // 00793689 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 0079368F mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00793693 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00793696 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079369D pop esi
    c.esp = c.esp + 0x10u;  // 0079369E add esp, 0x10
    return Ret(c);  // 007936A1 ret
}

// BroLvl_drageeth_Call_794B20 (00794B20): calls 0x791850; in an SEH frame, its script strings released (the same code as BroLvl_mons1_Call, 0x006E2A40, of MONS1)
void BroLvl_drageeth_Call_794B20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00794B20 push 0xFFFFFFFF
    Push(c, 0x36A1E9u);  // 00794B22 push 0x36A1E9
    c.eax = R32(c.fs_base);  // 00794B27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00794B2D push eax
    W32(c.fs_base, c.esp);  // 00794B2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00794B35 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00794B36 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 00794B3E mov ecx, [0x00922EB4]
    c.edx = R32(c.esp + 0x34u);  // 00794B44 mov edx, [esp+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 00794B48 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00794B4D mov eax, [esp]
    Push(c, c.eax);  // 00794B50 push eax
    Push(c, c.ecx);  // 00794B51 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00794B52 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 00794B56 push edx
    c.edx = R32(c.esp + 0x38u);  // 00794B57 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00794B5B sub esp, 0x0C
    c.eax = c.esp;  // 00794B5E mov eax, esp
    W32(c.eax, c.ecx);  // 00794B60 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00794B62 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00794B66 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00794B69 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794B6A mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 00794B6D lea edx, [esp+0x40]
    c.ecx = c.esp;  // 00794B71 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 00794B73 mov [esp+0x50], esp
    Push(c, c.edx);  // 00794B77 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 00794B78 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00794B85);  // 00794B80 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 00794B85 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00794B89 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00794B8D sub esp, 0x0C
    c.eax = c.esp;  // 00794B90 mov eax, esp
    W32(c.eax, c.ecx);  // 00794B92 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00794B94 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00794B98 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00794B9B mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00794B9F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794BA0 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00794BA3 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00794BA5 mov [esp+0x60], esp
    W32(c.eax, c.edx);  // 00794BA9 mov [eax], edx
    CallAt(c, 0x00791850, 0x00794BB0);  // 00794BAB call 0x00791850
    c.esp = c.esp + 0x2Cu;  // 00794BB0 add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00794BB3 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00794BB7 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00794BC4);  // 00794BBF call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00794BC4 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00794BC8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00794BCF add esp, 0x10
    return Ret(c);  // 00794BD2 ret
}

// BroLvl_dragons_teeth_LineClearItOut (0079A710): calls BroLvl_drageeth_PrintScriptMessageB ("dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E13L03_DEL_ClearItOut"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_LineClearItOut(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079A710 push 0xFFFFFFFF
    Push(c, 0x36A7D1u);  // 0079A712 push 0x36A7D1
    c.eax = R32(c.fs_base);  // 0079A717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079A71D push eax
    W32(c.fs_base, c.esp);  // 0079A71E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079A725 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079A728 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0079A730 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079A731 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079A735 mov eax, esp
    Push(c, c.ecx);  // 0079A737 push ecx
    c.ecx = c.esp;  // 0079A738 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079A73A mov [esp+0x0C], esp
    Push(c, 0x822AF4u);  // 0079A73E push 0x822AF4
    W32(c.eax, c.xmm[0].u[0]);  // 0079A743 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079A74C);  // 0079A747 call 0x0011EB50
    Push(c, c.ecx);  // 0079A74C push ecx
    c.ecx = c.esp;  // 0079A74D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A74F mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079A753 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079A758 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079A765);  // 0079A760 call 0x0011EB50
    Push(c, c.ecx);  // 0079A765 push ecx
    c.ecx = R32(0x9220D8u);  // 0079A766 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079A76C mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079A772 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A774 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079A778 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079A77A mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079A787);  // 0079A782 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079A787 add esp, 0x10
    Push(c, 0x822AD8u);  // 0079A78A push 0x822AD8
    c.ecx = c.esp + 0x4u;  // 0079A78F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079A798);  // 0079A793 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079A798 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x914u);  // 0079A79D mov eax, [eax+0x914]
    Push(c, 0x0u);  // 0079A7A3 push 0x00
    Push(c, 0xC569A492u);  // 0079A7A5 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079A7AA lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079A7AE push ecx
    Push(c, c.eax);  // 0079A7AF push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079A7B0 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079A7BE);  // 0079A7B8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079A7BE add esp, 0x10
    c.ecx = c.esp;  // 0079A7C1 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079A7C4 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079A7D1);  // 0079A7CC call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079A7D1 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079A7D7 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079A7DC push eax
    Push(c, c.ecx);  // 0079A7DD push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079A7DE mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079A7E4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079A7E6 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079A7EA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079A7F1);  // 0079A7EC call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 0079A7F1 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0079A7F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0079A7FC add esp, 0x20
    return Ret(c);  // 0079A7FF ret
}

// BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79A800 (0079A800): calls BroLvl_drageeth_PrintScriptMessageB ("We can't stay here!  Move!!", "dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E14L03_DEL_WeCantSta"), Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_dragons_teeth_LineClearItOut, 0x0079A710, of DRAGEETH)
void BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79A800(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079A800 push 0xFFFFFFFF
    Push(c, 0x36A7EBu);  // 0079A802 push 0x36A7EB
    c.eax = R32(c.fs_base);  // 0079A807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079A80D push eax
    W32(c.fs_base, c.esp);  // 0079A80E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079A815 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079A818 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0079A820 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079A821 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079A825 mov eax, esp
    Push(c, c.ecx);  // 0079A827 push ecx
    c.ecx = c.esp;  // 0079A828 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079A82A mov [esp+0x0C], esp
    Push(c, 0x822B20u);  // 0079A82E push 0x822B20
    W32(c.eax, c.xmm[0].u[0]);  // 0079A833 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079A83C);  // 0079A837 call 0x0011EB50
    Push(c, c.ecx);  // 0079A83C push ecx
    c.ecx = c.esp;  // 0079A83D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A83F mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079A843 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079A848 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079A855);  // 0079A850 call 0x0011EB50
    Push(c, c.ecx);  // 0079A855 push ecx
    c.ecx = R32(0x9220D8u);  // 0079A856 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079A85C mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079A862 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A864 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079A868 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079A86A mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079A877);  // 0079A872 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079A877 add esp, 0x10
    Push(c, 0x822B04u);  // 0079A87A push 0x822B04
    c.ecx = c.esp + 0x4u;  // 0079A87F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079A888);  // 0079A883 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079A888 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x914u);  // 0079A88D mov eax, [eax+0x914]
    Push(c, 0x0u);  // 0079A893 push 0x00
    Push(c, 0xC569A492u);  // 0079A895 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079A89A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079A89E push ecx
    Push(c, c.eax);  // 0079A89F push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079A8A0 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079A8AE);  // 0079A8A8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079A8AE add esp, 0x10
    c.ecx = c.esp;  // 0079A8B1 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079A8B4 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079A8C1);  // 0079A8BC call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079A8C1 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079A8C7 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079A8CC push eax
    Push(c, c.ecx);  // 0079A8CD push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079A8CE mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079A8D4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079A8D6 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079A8DA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079A8E1);  // 0079A8DC call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 0079A8E1 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0079A8E5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0079A8EC add esp, 0x20
    return Ret(c);  // 0079A8EF ret
}

// BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79A8F0 (0079A8F0): calls BroLvl_drageeth_PrintScriptMessageB ("dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E14L07_DEL_FindCover"), Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_dragons_teeth_LineClearItOut, 0x0079A710, of DRAGEETH)
void BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79A8F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079A8F0 push 0xFFFFFFFF
    Push(c, 0x36A805u);  // 0079A8F2 push 0x36A805
    c.eax = R32(c.fs_base);  // 0079A8F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079A8FD push eax
    W32(c.fs_base, c.esp);  // 0079A8FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079A905 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079A908 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0079A910 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079A911 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079A915 mov eax, esp
    Push(c, c.ecx);  // 0079A917 push ecx
    c.ecx = c.esp;  // 0079A918 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079A91A mov [esp+0x0C], esp
    Push(c, 0x822B58u);  // 0079A91E push 0x822B58
    W32(c.eax, c.xmm[0].u[0]);  // 0079A923 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079A92C);  // 0079A927 call 0x0011EB50
    Push(c, c.ecx);  // 0079A92C push ecx
    c.ecx = c.esp;  // 0079A92D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079A92F mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079A933 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079A938 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079A945);  // 0079A940 call 0x0011EB50
    Push(c, c.ecx);  // 0079A945 push ecx
    c.ecx = R32(0x9220D8u);  // 0079A946 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079A94C mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079A952 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079A954 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079A958 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079A95A mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079A967);  // 0079A962 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079A967 add esp, 0x10
    Push(c, 0x822B3Cu);  // 0079A96A push 0x822B3C
    c.ecx = c.esp + 0x4u;  // 0079A96F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079A978);  // 0079A973 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079A978 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x914u);  // 0079A97D mov eax, [eax+0x914]
    Push(c, 0x0u);  // 0079A983 push 0x00
    Push(c, 0xC569A492u);  // 0079A985 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079A98A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079A98E push ecx
    Push(c, c.eax);  // 0079A98F push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079A990 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079A99E);  // 0079A998 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079A99E add esp, 0x10
    c.ecx = c.esp;  // 0079A9A1 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079A9A4 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079A9B1);  // 0079A9AC call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079A9B1 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079A9B7 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079A9BC push eax
    Push(c, c.ecx);  // 0079A9BD push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079A9BE mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079A9C4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079A9C6 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079A9CA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079A9D1);  // 0079A9CC call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 0079A9D1 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0079A9D5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0079A9DC add esp, 0x20
    return Ret(c);  // 0079A9DF ret
}

// BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79AB40 (0079AB40): calls BroLvl_drageeth_PrintScriptMessageB ("Keep moving.", "dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E16L01_DEL_KeepMoving"), Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_dragons_teeth_LineClearItOut, 0x0079A710, of DRAGEETH)
void BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79AB40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079AB40 push 0xFFFFFFFF
    Push(c, 0x36A839u);  // 0079AB42 push 0x36A839
    c.eax = R32(c.fs_base);  // 0079AB47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079AB4D push eax
    W32(c.fs_base, c.esp);  // 0079AB4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079AB55 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079AB58 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0079AB60 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079AB61 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079AB65 mov eax, esp
    Push(c, c.ecx);  // 0079AB67 push ecx
    c.ecx = c.esp;  // 0079AB68 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079AB6A mov [esp+0x0C], esp
    Push(c, 0x822BE4u);  // 0079AB6E push 0x822BE4
    W32(c.eax, c.xmm[0].u[0]);  // 0079AB73 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079AB7C);  // 0079AB77 call 0x0011EB50
    Push(c, c.ecx);  // 0079AB7C push ecx
    c.ecx = c.esp;  // 0079AB7D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079AB7F mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079AB83 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079AB88 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079AB95);  // 0079AB90 call 0x0011EB50
    Push(c, c.ecx);  // 0079AB95 push ecx
    c.ecx = R32(0x9220D8u);  // 0079AB96 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079AB9C mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079ABA2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079ABA4 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079ABA8 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079ABAA mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079ABB7);  // 0079ABB2 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079ABB7 add esp, 0x10
    Push(c, 0x822BC8u);  // 0079ABBA push 0x822BC8
    c.ecx = c.esp + 0x4u;  // 0079ABBF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079ABC8);  // 0079ABC3 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079ABC8 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x914u);  // 0079ABCD mov eax, [eax+0x914]
    Push(c, 0x0u);  // 0079ABD3 push 0x00
    Push(c, 0xC569A492u);  // 0079ABD5 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079ABDA lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079ABDE push ecx
    Push(c, c.eax);  // 0079ABDF push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079ABE0 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079ABEE);  // 0079ABE8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079ABEE add esp, 0x10
    c.ecx = c.esp;  // 0079ABF1 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079ABF4 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079AC01);  // 0079ABFC call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079AC01 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079AC07 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079AC0C push eax
    Push(c, c.ecx);  // 0079AC0D push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079AC0E mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079AC14 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079AC16 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079AC1A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079AC21);  // 0079AC1C call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 0079AC21 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0079AC25 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0079AC2C add esp, 0x20
    return Ret(c);  // 0079AC2F ret
}

// Bro_dragons_teeth_16__FirstBunkerDoor (0079C910): calls Scr_HashName ("dragons_teeth_16::FirstBunkerDoor"), the script interface's GScr_GetEntVar, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS ("bunker1_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_dragons_teeth_LineKeepMoving
void Bro_dragons_teeth_16__FirstBunkerDoor(X86Context& c) {
    Push(c, c.ecx);  // 0079C910 push ecx
    Push(c, c.esi);  // 0079C911 push esi
    c.eax = c.esp + 0x4u;  // 0079C912 lea eax, [esp+0x04]
    Push(c, 0x822F18u);  // 0079C916 push 0x822F18
    Push(c, c.eax);  // 0079C91B push eax
    CallAt(c, 0x0011D890, 0x0079C921);  // 0079C91C call 0x0011D890
    c.eax = R32(c.eax);  // 0079C921 mov eax, [eax]
    c.ecx = R32(c.esp + 0x14u);  // 0079C923 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 0079C927 push eax
    Push(c, 0xE2A210CFu);  // 0079C928 push 0xE2A210CF
    Push(c, c.ecx);  // 0079C92D push ecx
    CallAt(c, R32(0x9221C0u), 0x0079C934);  // 0079C92E call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 0079C934 add esp, 0x10
    W32(c.esp + 0x8u, c.esp);  // 0079C937 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079C93B mov eax, esp
    Push(c, c.ecx);  // 0079C93D push ecx
    c.ecx = c.esp;  // 0079C93E mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079C940 mov [esp+0x0C], esp
    Push(c, 0x822F08u);  // 0079C944 push 0x822F08
    W32(c.eax, 0x1u);  // 0079C949 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0079C954);  // 0079C94F call 0x0011EB50
    CallAt(c, 0x007950B0, 0x0079C959);  // 0079C954 call 0x007950B0
    c.eax = R32(0x9220D8u);  // 0079C959 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079C95E add esp, 0x08
    if (c.eax != 0) {  // 0079C963 jz 0x0079C96A
        c.eax = c.eax + 0x4u;  // 0079C965 add eax, 0x04
        goto loc_0079C96C;  // 0079C968 jmp 0x0079C96C
    }
    c.eax = 0u;  // 0079C96A xor eax, eax
loc_0079C96C:
    c.esi = R32(c.eax);  // 0079C96C mov esi, [eax]
    Push(c, 0xCu);  // 0079C96E push 0x0C
    CallAt(c, R32(0x922928u), 0x0079C976);  // 0079C970 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079C976 add esp, 0x04
    if (c.eax != 0) {  // 0079C97B jz 0x0079C98F
        W32(c.eax, 0x7F5BA0u);  // 0079C97D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79AB40u);  // 0079C983 mov dword ptr [eax+0x04], 0x79AB40
        W32(c.eax + 0x8u, c.esi);  // 0079C98A mov [eax+0x08], esi
        goto loc_0079C991;  // 0079C98D jmp 0x0079C991
    }
    c.eax = 0u;  // 0079C98F xor eax, eax
loc_0079C991:
    Push(c, 0x0u);  // 0079C991 push 0x00
    Push(c, c.eax);  // 0079C993 push eax
    Push(c, c.esi);  // 0079C994 push esi
    Push(c, 0x0u);  // 0079C995 push 0x00
    Push(c, 0x0u);  // 0079C997 push 0x00
    Push(c, 0x0u);  // 0079C999 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079C9A1);  // 0079C99B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0079C9A1 add esp, 0x18
    c.esi = Pop(c);  // 0079C9A4 pop esi
    c.ecx = Pop(c);  // 0079C9A5 pop ecx
    return Ret(c);  // 0079C9A6 ret
}

// Bro_drageeth_flakgun__GuyPain_79DD40 (0079DD40): calls ScrField_0032BC4B_IsDefined_DRAGEETH, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, BroLvl_drageeth_SetKeyFieldAndNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, 0x79BAB0 (the same code as Bro_tunisia_flakgun__GuyPain, 0x004CEC40, of TUNISIA)
void Bro_drageeth_flakgun__GuyPain_79DD40(X86Context& c) {
    Push(c, c.esi);  // 0079DD40 push esi
    Push(c, c.edi);  // 0079DD41 push edi
    c.edi = R32(c.esp + 0xCu);  // 0079DD42 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0079DD46 push ecx
    c.eax = c.esp;  // 0079DD47 mov eax, esp
    c.esi = c.esp + 0x10u;  // 0079DD49 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 0079DD4D mov [eax], edi
    CallAt(c, 0x00794F80, 0x0079DD54);  // 0079DD4F call 0x00794F80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0079DD54 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0079DD56 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0079DD5B jz 0x0079DDEE
        Push(c, c.edi);  // 0079DD61 push edi
        CallAt(c, 0x0011DB20, 0x0079DD67);  // 0079DD62 call 0x0011DB20
        c.esi = c.eax;  // 0079DD67 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0079DD69 add esp, 0x04
        if (c.esi == 0) {  // 0079DD6E jnz 0x0079DD75
            c.esi = 0x922E94u;  // 0079DD70 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 0079DD75 push 0x32BC4B
        c.ecx = c.esi;  // 0079DD7A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0079DD81);  // 0079DD7C call 0x0011DB70
        if (c.eax == 0) {  // 0079DD83 jnz 0x0079DD9A
            W32(c.esp + 0xCu, c.eax);  // 0079DD85 mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 0079DD89 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0079DD8D push eax
            Push(c, 0x32BC4Bu);  // 0079DD8E push 0x32BC4B
            c.ecx = c.esi;  // 0079DD93 mov ecx, esi
            CallAt(c, 0x00458E10, 0x0079DD9A);  // 0079DD95 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0079DD9A mov edx, [eax]
        Push(c, c.ecx);  // 0079DD9C push ecx
        c.ecx = c.esp;  // 0079DD9D mov ecx, esp
        W32(c.ecx, c.edx);  // 0079DD9F mov [ecx], edx
        CallAt(c, 0x00793D40, 0x0079DDA6);  // 0079DDA1 call 0x00793D40
        Push(c, c.edi);  // 0079DDA6 push edi
        CallAt(c, 0x0011DB20, 0x0079DDAC);  // 0079DDA7 call 0x0011DB20
        c.esi = c.eax;  // 0079DDAC mov esi, eax
        c.esp = c.esp + 0x8u;  // 0079DDAE add esp, 0x08
        if (c.esi == 0) {  // 0079DDB3 jnz 0x0079DDBA
            c.esi = 0x922E94u;  // 0079DDB5 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 0079DDBA push 0x32BC4B
        c.ecx = c.esi;  // 0079DDBF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0079DDC6);  // 0079DDC1 call 0x0011DB70
        if (c.eax == 0) {  // 0079DDC8 jnz 0x0079DDDF
            W32(c.esp + 0xCu, c.eax);  // 0079DDCA mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 0079DDCE lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0079DDD2 push eax
            Push(c, 0x32BC4Bu);  // 0079DDD3 push 0x32BC4B
            c.ecx = c.esi;  // 0079DDD8 mov ecx, esi
            CallAt(c, 0x00458E10, 0x0079DDDF);  // 0079DDDA call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0079DDDF mov edx, [eax]
        Push(c, c.ecx);  // 0079DDE1 push ecx
        c.ecx = c.esp;  // 0079DDE2 mov ecx, esp
        W32(c.ecx, c.edx);  // 0079DDE4 mov [ecx], edx
        CallAt(c, 0x0079BAB0, 0x0079DDEB);  // 0079DDE6 call 0x0079BAB0
        c.esp = c.esp + 0x4u;  // 0079DDEB add esp, 0x04
    }
    c.edi = Pop(c);  // 0079DDEE pop edi
    c.esi = Pop(c);  // 0079DDEF pop esi
    return Ret(c);  // 0079DDF0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00791DC0) { decomp::BroLvl_drageeth_ScrEnt_GetScriptNoteworthy_HashScriptString_delete_791DC0(ctx); }
DECOMP_FUNC(00792C90) { decomp::BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning(ctx); }
DECOMP_FUNC(007933D0) { decomp::BroLvl_drageeth_EndOn_ForceSpawn_finished_spawning_7933D0(ctx); }
DECOMP_FUNC(007935D0) { decomp::BroLvl_drageeth_ScrWait_NotifyName_PlaySound_fuel_truck_explo(ctx); }
DECOMP_FUNC(00794B20) { decomp::BroLvl_drageeth_Call_794B20(ctx); }
DECOMP_FUNC(0079A710) { decomp::BroLvl_dragons_teeth_LineClearItOut(ctx); }
DECOMP_FUNC(0079A800) { decomp::BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79A800(ctx); }
DECOMP_FUNC(0079A8F0) { decomp::BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79A8F0(ctx); }
DECOMP_FUNC(0079AB40) { decomp::BroLvl_dragons_teeth_LineClearItOut_DRAGEETH_79AB40(ctx); }
DECOMP_FUNC(0079C910) { decomp::Bro_dragons_teeth_16__FirstBunkerDoor(ctx); }
DECOMP_FUNC(0079DD40) { decomp::Bro_drageeth_flakgun__GuyPain_79DD40(ctx); }
