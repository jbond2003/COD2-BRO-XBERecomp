// script / DRAGEETH mission section, agent 2 round 45: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_dragons_teeth_InternalMain (007A7360): calls the script interface's GScr_SetCvar ("r_znear"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's GameApi_SetFloat897954, the script interface's GameApi_SetFloat897958, the script interface's GameApi_SetFloat89795C, the script interface's GameApi_SetGlobal897960, the script interface's GScr_SetCvar ("enemy_radar"), the script interface's GScr_GetCvarInt ("artist"), the script interface's GScr_GetCvarInt ("create_spline_files"), Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("flk88_02_drones_start"), DynArray_ReserveString_PROLOGUE ("flk88_01_drones_start"), DynArray_ReserveString_PROLOGUE ("Event15a_drones_start"), DynArray_ReserveString_PROLOGUE ("Event15b_drones_start"), DynArray_ReserveString_PROLOGUE ("Event15_drones_start"), DynArray_ReserveString_PROLOGUE ("Event16_drones_start"), DynArray_AssignString_KASSPASS ("Event17_drones_start", "dragons_teeth"), BroScr_BuildDroneSplinesForEntArrays, ScrStringVector_Free_PROLOGUE, Bro__load_gmi__main, BroScr_Nop, BroLvl_dragons_teeth_SetupDrones, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_StartLoopingFxThreads, BroLvl_drageeth_GetEntArrayFirst ("delaney"), DynArray_PushBack, the script interface's ScrActor_SetString_ec ("Cpt. Delaney"), the script interface's ScrEnt_SetAnimname ("delaney"), Scr_StartThread_ent_i_f_i_i_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_drageeth_GetEntArrayFirst ("bloomfield") (2 times), DynArray_PushBack, the script interface's ScrActor_SetString_ec ("Cpl. Bloomfield"), the script interface's ScrEnt_SetAnimname ("bloomfield"), Scr_StartThread_ent_i_f_i_i_PROLOGUE, Scr_StartThreadFunctor1, ScrThread_StartFunctor170, BroLvl_drageeth_GetEntArrayFirst ("kelly"), DynArray_PushBack, the script interface's ScrActor_SetString_ec ("Sgt. Kelly"), the script interface's ScrEnt_SetAnimname ("kelly"), Scr_StartThread_ent_i_f_i_i_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_drageeth_GetEntArrayFirst ("smith"), DynArray_PushBack, the script interface's ScrActor_SetString_ec ("Cpl. Smith"), the script interface's ScrEnt_SetAnimname ("smith"), Scr_StartThread_ent_i_f_i_i_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_drageeth_GetEntArrayFirst ("soldier1"), DynArray_PushBack, the script interface's ScrEnt_SetAnimname ("tank commander"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's GScr_GetAI ("allies"), DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, BroLvl_dragons_teeth_HandleSkipto, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_RunOn_7A71B0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroScr_PlayLevelMusic ("BG_Drag_Snow1"); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); threads of BroLvl_dragons_teeth_BridgeLookAt, BroScr_MagicBulletShield, BroLvl_dragons_teeth_IntroIgc; in an SEH frame, its script strings released
void LevelScript_dragons_teeth_InternalMain(X86Context& c) {
    c.eax = R32(c.fs_base);  // 007A7360 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A7366 push 0xFFFFFFFF
    Push(c, 0x36AED4u);  // 007A7368 push 0x36AED4
    Push(c, c.eax);  // 007A736D push eax
    W32(c.fs_base, c.esp);  // 007A736E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 007A7375 sub esp, 0x24
    Push(c, c.ebx);  // 007A7378 push ebx
    Push(c, c.ebp);  // 007A7379 push ebp
    Push(c, c.esi);  // 007A737A push esi
    Push(c, c.edi);  // 007A737B push edi
    Push(c, 0x8234CCu);  // 007A737C push 0x8234CC
    Push(c, 0x83C35Cu);  // 007A7381 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x007A738C);  // 007A7386 call [0x009222E4]
    Push(c, 0x45ABE000u);  // 007A738C push 0x45ABE000
    Push(c, 0x43C80000u);  // 007A7391 push 0x43C80000
    CallAt(c, R32(0x922A08u), 0x007A739C);  // 007A7396 call [0x00922A08]
    Push(c, 0x3F0F9DB2u);  // 007A739C push 0x3F0F9DB2
    Push(c, 0x3F0D9168u);  // 007A73A1 push 0x3F0D9168
    Push(c, 0x3F0872B0u);  // 007A73A6 push 0x3F0872B0
    CallAt(c, R32(0x922A10u), 0x007A73B1);  // 007A73AB call [0x00922A10]
    Push(c, 0x3FC00000u);  // 007A73B1 push 0x3FC00000
    CallAt(c, R32(0x922A14u), 0x007A73BC);  // 007A73B6 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 007A73BC push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x007A73C7);  // 007A73C1 call [0x00922A18]
    Push(c, 0x3F59999Au);  // 007A73C7 push 0x3F59999A
    CallAt(c, R32(0x922A1Cu), 0x007A73D2);  // 007A73CC call [0x00922A1C]
    Push(c, 0x6u);  // 007A73D2 push 0x06
    CallAt(c, R32(0x922A20u), 0x007A73DA);  // 007A73D4 call [0x00922A20]
    c.eax = R32(0x9220D8u);  // 007A73DA mov eax, [0x009220D8]
    Push(c, 0x82E058u);  // 007A73DF push 0x82E058
    c.edi = 0u;  // 007A73E4 xor edi, edi
    Push(c, 0x83B5B0u);  // 007A73E6 push 0x83B5B0
    W32(c.eax + 0x878u, c.edi);  // 007A73EB mov [eax+0x878], edi
    CallAt(c, R32(0x9222E4u), 0x007A73F7);  // 007A73F1 call [0x009222E4]
    c.ecx = R32(0x9220D8u);  // 007A73F7 mov ecx, [0x009220D8]
    c.ebx = 0x5u;  // 007A73FD mov ebx, 0x05
    W32(c.ecx + 0xF8u, c.ebx);  // 007A7402 mov [ecx+0xF8], ebx
    c.edx = R32(0x9220D8u);  // 007A7408 mov edx, [0x009220D8]
    Push(c, 0x7F4CC4u);  // 007A740E push 0x7F4CC4
    W32(c.edx + 0x158u, c.ebx);  // 007A7413 mov [edx+0x158], ebx
    CallAt(c, R32(0x9222DCu), 0x007A741F);  // 007A7419 call [0x009222DC]
    c.esp = c.esp + 0x38u;  // 007A741F add esp, 0x38
    if (int32_t(c.eax) > 0) goto loc_007A8087;  // 007A7424 jnle 0x007A8087
    Push(c, 0x802344u);  // 007A742A push 0x802344
    CallAt(c, R32(0x9222DCu), 0x007A7435);  // 007A742F call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 007A7435 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_007A75D1;  // 007A743A jle 0x007A75D1
    Push(c, 0x3F800000u);  // 007A7440 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007A744A);  // 007A7445 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007A744A add esp, 0x04
    W32(c.esp + 0x28u, c.edi);  // 007A744D mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 007A7451 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 007A7455 mov [esp+0x30], edi
    Push(c, 0xAu);  // 007A7459 push 0x0A
    Push(c, 0x7u);  // 007A745B push 0x07
    c.ecx = c.esp + 0x30u;  // 007A745D lea ecx, [esp+0x30]
    W32(c.esp + 0x44u, c.edi);  // 007A7461 mov [esp+0x44], edi
    CallAt(c, 0x0045C2E0, 0x007A746A);  // 007A7465 call 0x0045C2E0
    c.esi = R32(c.esp + 0x28u);  // 007A746A mov esi, [esp+0x28]
    c.ecx = c.esi + 0x18u;  // 007A746E lea ecx, [esi+0x18]
    Push(c, 0x8228ECu);  // 007A7471 push 0x8228EC
    CallAt(c, 0x0011DD20, 0x007A747B);  // 007A7476 call 0x0011DD20
    if (R32(c.esp + 0x30u) <= c.ebx) {  // 007A747F jnbe 0x007A7492
        Push(c, 0x9u);  // 007A7481 push 0x09
        Push(c, 0x6u);  // 007A7483 push 0x06
        c.ecx = c.esp + 0x30u;  // 007A7485 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x007A748E);  // 007A7489 call 0x0045C2E0
        c.esi = R32(c.esp + 0x28u);  // 007A748E mov esi, [esp+0x28]
    }
    c.ecx = c.esi + 0x14u;  // 007A7492 lea ecx, [esi+0x14]
    Push(c, 0x8228C4u);  // 007A7495 push 0x8228C4
    CallAt(c, 0x0011DD20, 0x007A749F);  // 007A749A call 0x0011DD20
    if (R32(c.esp + 0x30u) <= 0x4u) {  // 007A74A4 jnbe 0x007A74B6
        Push(c, 0x8u);  // 007A74A6 push 0x08
        Push(c, c.ebx);  // 007A74A8 push ebx
        c.ecx = c.esp + 0x30u;  // 007A74A9 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x007A74B2);  // 007A74AD call 0x0045C2E0
        c.esi = R32(c.esp + 0x28u);  // 007A74B2 mov esi, [esp+0x28]
    }
    c.ecx = c.esi + 0x10u;  // 007A74B6 lea ecx, [esi+0x10]
    Push(c, 0x822EF0u);  // 007A74B9 push 0x822EF0
    CallAt(c, 0x0011DD20, 0x007A74C3);  // 007A74BE call 0x0011DD20
    if (R32(c.esp + 0x30u) <= 0x3u) {  // 007A74C8 jnbe 0x007A74DB
        Push(c, 0x7u);  // 007A74CA push 0x07
        Push(c, 0x4u);  // 007A74CC push 0x04
        c.ecx = c.esp + 0x30u;  // 007A74CE lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x007A74D7);  // 007A74D2 call 0x0045C2E0
        c.esi = R32(c.esp + 0x28u);  // 007A74D7 mov esi, [esp+0x28]
    }
    c.ecx = c.esi + 0xCu;  // 007A74DB lea ecx, [esi+0x0C]
    Push(c, 0x82286Cu);  // 007A74DE push 0x82286C
    CallAt(c, 0x0011DD20, 0x007A74E8);  // 007A74E3 call 0x0011DD20
    if (R32(c.esp + 0x30u) <= 0x2u) {  // 007A74ED jnbe 0x007A7500
        Push(c, 0x6u);  // 007A74EF push 0x06
        Push(c, 0x3u);  // 007A74F1 push 0x03
        c.ecx = c.esp + 0x30u;  // 007A74F3 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x007A74FC);  // 007A74F7 call 0x0045C2E0
        c.esi = R32(c.esp + 0x28u);  // 007A74FC mov esi, [esp+0x28]
    }
    c.ecx = c.esi + 0x8u;  // 007A7500 lea ecx, [esi+0x08]
    Push(c, 0x822854u);  // 007A7503 push 0x822854
    CallAt(c, 0x0011DD20, 0x007A750D);  // 007A7508 call 0x0011DD20
    if (R32(c.esp + 0x30u) <= 0x1u) {  // 007A7512 jnbe 0x007A7524
        Push(c, c.ebx);  // 007A7514 push ebx
        Push(c, 0x2u);  // 007A7515 push 0x02
        c.ecx = c.esp + 0x30u;  // 007A7517 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x007A7520);  // 007A751B call 0x0045C2E0
        c.esi = R32(c.esp + 0x28u);  // 007A7520 mov esi, [esp+0x28]
    }
    c.ecx = c.esi + 0x4u;  // 007A7524 lea ecx, [esi+0x04]
    Push(c, 0x82334Cu);  // 007A7527 push 0x82334C
    CallAt(c, 0x0011DD20, 0x007A7531);  // 007A752C call 0x0011DD20
    if (R32(c.esp + 0x30u) <= c.edi) {  // 007A7535 jnbe 0x007A7548
        Push(c, 0x4u);  // 007A7537 push 0x04
        Push(c, 0x1u);  // 007A7539 push 0x01
        c.ecx = c.esp + 0x30u;  // 007A753B lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x007A7544);  // 007A753F call 0x0045C2E0
        c.esi = R32(c.esp + 0x28u);  // 007A7544 mov esi, [esp+0x28]
    }
    Push(c, 0x82289Cu);  // 007A7548 push 0x82289C
    c.ecx = c.esi;  // 007A754D mov ecx, esi
    CallAt(c, 0x0011DD20, 0x007A7554);  // 007A754F call 0x0011DD20
    c.eax = R32(0x9220D8u);  // 007A7554 mov eax, [0x009220D8]
    if (c.eax != c.edi) {  // 007A755B jz 0x007A7562
        c.esi = c.eax + 0x4u;  // 007A755D lea esi, [eax+0x04]
        goto loc_007A7564;  // 007A7560 jmp 0x007A7564
    }
    c.esi = 0u;  // 007A7562 xor esi, esi
loc_007A7564:
    Push(c, c.ecx);  // 007A7564 push ecx
    c.ecx = c.esp;  // 007A7565 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007A7567 mov [esp+0x24], esp
    Push(c, 0x82BC90u);  // 007A756B push 0x82BC90
    CallAt(c, 0x0011EB50, 0x007A7575);  // 007A7570 call 0x0011EB50
    c.esp = c.esp - 0xCu;  // 007A7575 sub esp, 0x0C
    c.ecx = c.esp;  // 007A7578 mov ecx, esp
    c.eax = c.esp + 0x38u;  // 007A757A lea eax, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esp);  // 007A757E mov [esp+0x2C], esp
    Push(c, c.eax);  // 007A7582 push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 007A7583 mov byte ptr [esp+0x50], 0x01
    W32(c.ecx, c.edi);  // 007A7588 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 007A758A mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 007A758D mov [ecx+0x08], edi
    CallAt(c, 0x0052D4A0, 0x007A7595);  // 007A7590 call 0x0052D4A0
    Push(c, c.ecx);  // 007A7595 push ecx
    c.ecx = R32(c.esi);  // 007A7596 mov ecx, [esi]
    c.eax = c.esp;  // 007A7598 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007A759A mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 007A759E mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 007A75A0 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x001525A0, 0x007A75AA);  // 007A75A5 call 0x001525A0
    c.esp = c.esp + 0x14u;  // 007A75AA add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 007A75AD lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 007A75B1 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0045C9C0, 0x007A75BE);  // 007A75B9 call 0x0045C9C0
    c.ecx = R32(c.esp + 0x34u);  // 007A75BE mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 007A75C2 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 007A75C9 pop edi
    c.esi = Pop(c);  // 007A75CA pop esi
    c.ebp = Pop(c);  // 007A75CB pop ebp
    c.ebx = Pop(c);  // 007A75CC pop ebx
    c.esp = c.esp + 0x30u;  // 007A75CD add esp, 0x30
    return Ret(c);  // 007A75D0 ret
loc_007A75D1:
    CallAt(c, 0x00148D10, 0x007A75D6);  // 007A75D1 call 0x00148D10
    CallAt(c, 0x0011FF70, 0x007A75DB);  // 007A75D6 call 0x0011FF70
    CallAt(c, 0x007A50F0, 0x007A75E0);  // 007A75DB call 0x007A50F0
    c.eax = R32(0x9220D8u);  // 007A75E0 mov eax, [0x009220D8]
    if (c.eax != c.edi) {  // 007A75E7 jz 0x007A75EE
        c.eax = c.eax + 0x4u;  // 007A75E9 add eax, 0x04
        goto loc_007A75F0;  // 007A75EC jmp 0x007A75F0
    }
    c.eax = 0u;  // 007A75EE xor eax, eax
loc_007A75F0:
    c.esi = R32(c.eax);  // 007A75F0 mov esi, [eax]
    Push(c, 0xCu);  // 007A75F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A75FA);  // 007A75F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A75FA add esp, 0x04
    if (c.eax != c.edi) {  // 007A75FF jz 0x007A7613
        W32(c.eax, 0x7F5BA0u);  // 007A7601 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79AD50u);  // 007A7607 mov dword ptr [eax+0x04], 0x79AD50
        W32(c.eax + 0x8u, c.esi);  // 007A760E mov [eax+0x08], esi
        goto loc_007A7615;  // 007A7611 jmp 0x007A7615
    }
    c.eax = 0u;  // 007A7613 xor eax, eax
loc_007A7615:
    Push(c, c.edi);  // 007A7615 push edi
    Push(c, c.eax);  // 007A7616 push eax
    Push(c, c.esi);  // 007A7617 push esi
    Push(c, c.edi);  // 007A7618 push edi
    Push(c, c.edi);  // 007A7619 push edi
    Push(c, c.edi);  // 007A761A push edi
    CallAt(c, R32(0x92216Cu), 0x007A7621);  // 007A761B call [0x0092216C]
    CallAt(c, 0x007940D0, 0x007A7626);  // 007A7621 call 0x007940D0
    c.esp = c.esp + 0x14u;  // 007A7626 add esp, 0x14
    c.ecx = c.esp;  // 007A7629 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007A762B mov [esp+0x24], esp
    Push(c, 0x7F5FB4u);  // 007A762F push 0x7F5FB4
    CallAt(c, 0x0011EB50, 0x007A7639);  // 007A7634 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 007A7639 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007A763D push edx
    CallAt(c, 0x007942F0, 0x007A7643);  // 007A763E call 0x007942F0
    c.eax = R32(c.eax);  // 007A7643 mov eax, [eax]
    c.ecx = R32(0x9220D8u);  // 007A7645 mov ecx, [0x009220D8]
    W32(c.ecx + 0x914u, c.eax);  // 007A764B mov [ecx+0x914], eax
    c.eax = R32(0x9220D8u);  // 007A7651 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A7656 add esp, 0x08
    c.edx = c.eax + 0x914u;  // 007A7659 lea edx, [eax+0x914]
    c.ecx = c.eax + 0x8FCu;  // 007A765F lea ecx, [eax+0x8FC]
    Push(c, c.edx);  // 007A7665 push edx
    CallAt(c, 0x00015B50, 0x007A766B);  // 007A7666 call 0x00015B50
    Push(c, 0x8207C0u);  // 007A766B push 0x8207C0
    c.ecx = c.esp + 0x18u;  // 007A7670 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7679);  // 007A7674 call 0x0011EB50
    c.esi = R32(0x9220D8u);  // 007A7679 mov esi, [0x009220D8]
    Push(c, c.ecx);  // 007A767F push ecx
    c.edx = c.esp + 0x18u;  // 007A7680 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007A7684 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007A7686 mov [esp+0x24], esp
    Push(c, c.edx);  // 007A768A push edx
    W32(c.esp + 0x44u, 0x2u);  // 007A768B mov dword ptr [esp+0x44], 0x02
    c.esi = c.esi + 0x914u;  // 007A7693 add esi, 0x914
    CallAt(c, 0x0011D5E0, 0x007A769E);  // 007A7699 call 0x0011D5E0
    c.eax = R32(c.esi);  // 007A769E mov eax, [esi]
    Push(c, c.eax);  // 007A76A0 push eax
    CallAt(c, R32(0x922D2Cu), 0x007A76A7);  // 007A76A1 call [0x00922D2C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 007A76A7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 007A76AA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A76AD lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A76B1 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A76BA);  // 007A76B5 call 0x0011D640
    Push(c, 0x7F5FB4u);  // 007A76BA push 0x7F5FB4
    c.ecx = c.esp + 0x18u;  // 007A76BF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A76C8);  // 007A76C3 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007A76C8 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007A76CE push ecx
    c.edx = c.esp + 0x18u;  // 007A76CF lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007A76D3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007A76D5 mov [esp+0x24], esp
    Push(c, c.edx);  // 007A76D9 push edx
    W32(c.esp + 0x44u, 0x3u);  // 007A76DA mov dword ptr [esp+0x44], 0x03
    c.edi = c.edi + 0x914u;  // 007A76E2 add edi, 0x914
    CallAt(c, 0x0011D5E0, 0x007A76ED);  // 007A76E8 call 0x0011D5E0
    c.eax = R32(c.edi);  // 007A76ED mov eax, [edi]
    Push(c, c.eax);  // 007A76EF push eax
    CallAt(c, R32(0x922C44u), 0x007A76F6);  // 007A76F0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007A76F6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A76F9 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A76FD mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7706);  // 007A7701 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 007A7706 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x14u;  // 007A770E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007A7712 push ecx
    c.edx = c.esp + 0x1Cu;  // 007A7713 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007A7717 push edx
    c.eax = c.esp + 0x24u;  // 007A7718 lea eax, [esp+0x24]
    c.ebp = 0x1u;  // 007A771C mov ebp, 0x01
    c.ebx = 0xF4240u;  // 007A7721 mov ebx, 0xF4240
    Push(c, c.eax);  // 007A7726 push eax
    c.ecx = c.esp + 0x2Cu;  // 007A7727 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.ebp);  // 007A772B mov [esp+0x20], ebp
    W32(c.esp + 0x24u, 0x12Cu);  // 007A772F mov dword ptr [esp+0x24], 0x12C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A7737 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.ebx);  // 007A773D mov [esp+0x2C], ebx
    Push(c, c.ecx);  // 007A7741 push ecx
    c.edx = R32(0x9220D8u);  // 007A7742 mov edx, [0x009220D8]
    Push(c, c.ecx);  // 007A7748 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 007A7749 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 007A774F mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 007A7751 mov [esp+0x38], esp
    Push(c, 0x19BBF0u);  // 007A7755 push 0x19BBF0
    Push(c, 0x0u);  // 007A775A push 0x00
    Push(c, 0x0u);  // 007A775C push 0x00
    Push(c, 0x0u);  // 007A775E push 0x00
    Push(c, 0x0u);  // 007A7760 push 0x00
    W32(c.eax, c.ecx);  // 007A7762 mov [eax], ecx
    CallAt(c, 0x0045A5B0, 0x007A7769);  // 007A7764 call 0x0045A5B0
    c.edx = R32(0x9220D8u);  // 007A7769 mov edx, [0x009220D8]
    c.edi = R32(c.edx + 0x914u);  // 007A776F mov edi, [edx+0x914]
    Push(c, 0xCu);  // 007A7775 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A777D);  // 007A7777 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 007A777D add esp, 0x2C
    if (c.eax != 0) {  // 007A7782 jz 0x007A7796
        W32(c.eax, 0x7F5BA0u);  // 007A7784 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791290u);  // 007A778A mov dword ptr [eax+0x04], 0x791290
        W32(c.eax + 0x8u, c.edi);  // 007A7791 mov [eax+0x08], edi
        goto loc_007A7798;  // 007A7794 jmp 0x007A7798
    }
    c.eax = 0u;  // 007A7796 xor eax, eax
loc_007A7798:
    Push(c, 0x0u);  // 007A7798 push 0x00
    Push(c, c.eax);  // 007A779A push eax
    Push(c, c.edi);  // 007A779B push edi
    Push(c, 0x0u);  // 007A779C push 0x00
    Push(c, 0x0u);  // 007A779E push 0x00
    Push(c, 0x0u);  // 007A77A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A77A8);  // 007A77A2 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A77A8 mov eax, [0x009220D8]
    c.edi = R32(c.eax + 0x914u);  // 007A77AD mov edi, [eax+0x914]
    c.eax = c.edi;  // 007A77B3 mov eax, edi
    Push(c, 0xCu);  // 007A77B5 push 0x0C
    W32(c.esp + 0x3Cu, c.eax);  // 007A77B7 mov [esp+0x3C], eax
    CallAt(c, R32(0x922928u), 0x007A77C1);  // 007A77BB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007A77C1 add esp, 0x1C
    if (c.eax != 0) {  // 007A77C6 jz 0x007A77DA
        W32(c.eax, 0x7F5BA0u);  // 007A77C8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F920u);  // 007A77CE mov dword ptr [eax+0x04], 0x78F920
        W32(c.eax + 0x8u, c.edi);  // 007A77D5 mov [eax+0x08], edi
        goto loc_007A77DC;  // 007A77D8 jmp 0x007A77DC
    }
    c.eax = 0u;  // 007A77DA xor eax, eax
loc_007A77DC:
    c.ecx = R32(c.esp + 0x20u);  // 007A77DC mov ecx, [esp+0x20]
    Push(c, c.eax);  // 007A77E0 push eax
    Push(c, 0x6730AE8u);  // 007A77E1 push 0x6730AE8
    Push(c, c.ecx);  // 007A77E6 push ecx
    Push(c, c.edi);  // 007A77E7 push edi
    Push(c, 0x0u);  // 007A77E8 push 0x00
    Push(c, 0x0u);  // 007A77EA push 0x00
    Push(c, 0x0u);  // 007A77EC push 0x00
    CallAt(c, R32(0x922170u), 0x007A77F4);  // 007A77EE call [0x00922170]
    c.esp = c.esp + 0x18u;  // 007A77F4 add esp, 0x18
    c.ecx = c.esp;  // 007A77F7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A77F9 mov [esp+0x28], esp
    Push(c, 0x7F602Cu);  // 007A77FD push 0x7F602C
    CallAt(c, 0x0011EB50, 0x007A7807);  // 007A7802 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 007A7807 lea edx, [esp+0x28]
    Push(c, c.edx);  // 007A780B push edx
    CallAt(c, 0x007942F0, 0x007A7811);  // 007A780C call 0x007942F0
    c.eax = R32(c.eax);  // 007A7811 mov eax, [eax]
    Push(c, c.eax);  // 007A7813 push eax
    CallAt(c, R32(0x922214u), 0x007A781A);  // 007A7814 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007A781A add esp, 0x0C
    if (c.eax != 0) {  // 007A781F jz 0x007A79C6
        Push(c, c.ecx);  // 007A7825 push ecx
        c.ecx = c.esp;  // 007A7826 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 007A7828 mov [esp+0x28], esp
        Push(c, 0x7F602Cu);  // 007A782C push 0x7F602C
        CallAt(c, 0x0011EB50, 0x007A7836);  // 007A7831 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 007A7836 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 007A783A push ecx
        CallAt(c, 0x007942F0, 0x007A7840);  // 007A783B call 0x007942F0
        c.edx = R32(c.eax);  // 007A7840 mov edx, [eax]
        c.eax = R32(0x9220D8u);  // 007A7842 mov eax, [0x009220D8]
        W32(c.eax + 0x854u, c.edx);  // 007A7847 mov [eax+0x854], edx
        c.eax = R32(0x9220D8u);  // 007A784D mov eax, [0x009220D8]
        c.esp = c.esp + 0x8u;  // 007A7852 add esp, 0x08
        c.edx = c.eax + 0x854u;  // 007A7855 lea edx, [eax+0x854]
        c.ecx = c.eax + 0x8FCu;  // 007A785B lea ecx, [eax+0x8FC]
        Push(c, c.edx);  // 007A7861 push edx
        CallAt(c, 0x00015B50, 0x007A7867);  // 007A7862 call 0x00015B50
        Push(c, 0x7F5FC8u);  // 007A7867 push 0x7F5FC8
        c.ecx = c.esp + 0x18u;  // 007A786C lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x007A7875);  // 007A7870 call 0x0011EB50
        c.edi = R32(0x9220D8u);  // 007A7875 mov edi, [0x009220D8]
        Push(c, c.ecx);  // 007A787B push ecx
        c.edx = c.esp + 0x18u;  // 007A787C lea edx, [esp+0x18]
        c.ecx = c.esp;  // 007A7880 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 007A7882 mov [esp+0x28], esp
        Push(c, c.edx);  // 007A7886 push edx
        W32(c.esp + 0x44u, 0x4u);  // 007A7887 mov dword ptr [esp+0x44], 0x04
        c.edi = c.edi + 0x854u;  // 007A788F add edi, 0x854
        CallAt(c, 0x0011D5E0, 0x007A789A);  // 007A7895 call 0x0011D5E0
        c.eax = R32(c.edi);  // 007A789A mov eax, [edi]
        Push(c, c.eax);  // 007A789C push eax
        CallAt(c, R32(0x922D2Cu), 0x007A78A3);  // 007A789D call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 007A78A3 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 007A78A6 lea ecx, [esp+0x14]
        W32(c.esp + 0x3Cu, c.esi);  // 007A78AA mov [esp+0x3C], esi
        CallAt(c, 0x0011D640, 0x007A78B3);  // 007A78AE call 0x0011D640
        Push(c, 0x7F602Cu);  // 007A78B3 push 0x7F602C
        c.ecx = c.esp + 0x18u;  // 007A78B8 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x007A78C1);  // 007A78BC call 0x0011EB50
        c.edi = R32(0x9220D8u);  // 007A78C1 mov edi, [0x009220D8]
        Push(c, c.ecx);  // 007A78C7 push ecx
        c.edx = c.esp + 0x18u;  // 007A78C8 lea edx, [esp+0x18]
        c.ecx = c.esp;  // 007A78CC mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 007A78CE mov [esp+0x28], esp
        Push(c, c.edx);  // 007A78D2 push edx
        W32(c.esp + 0x44u, 0x5u);  // 007A78D3 mov dword ptr [esp+0x44], 0x05
        c.edi = c.edi + 0x854u;  // 007A78DB add edi, 0x854
        CallAt(c, 0x0011D5E0, 0x007A78E6);  // 007A78E1 call 0x0011D5E0
        c.eax = R32(c.edi);  // 007A78E6 mov eax, [edi]
        Push(c, c.eax);  // 007A78E8 push eax
        CallAt(c, R32(0x922C44u), 0x007A78EF);  // 007A78E9 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 007A78EF add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 007A78F2 lea ecx, [esp+0x14]
        W32(c.esp + 0x3Cu, c.esi);  // 007A78F6 mov [esp+0x3C], esi
        CallAt(c, 0x0011D640, 0x007A78FF);  // 007A78FA call 0x0011D640
        LoadSS(c, 0, R32(0x83EB20u));  // 007A78FF movss xmm0, dword ptr [0x0083EB20]
        c.ecx = c.esp + 0x20u;  // 007A7907 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 007A790B push ecx
        c.edx = c.esp + 0x20u;  // 007A790C lea edx, [esp+0x20]
        Push(c, c.edx);  // 007A7910 push edx
        c.edx = R32(0x9220D8u);  // 007A7911 mov edx, [0x009220D8]
        c.eax = c.esp + 0x20u;  // 007A7917 lea eax, [esp+0x20]
        Push(c, c.eax);  // 007A791B push eax
        c.ecx = c.esp + 0x20u;  // 007A791C lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 007A7920 push ecx
        Push(c, c.ecx);  // 007A7921 push ecx
        c.ecx = R32(c.edx + 0x854u);  // 007A7922 mov ecx, [edx+0x854]
        c.eax = c.esp;  // 007A7928 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 007A792A mov [esp+0x38], esp
        Push(c, 0x19BBF0u);  // 007A792E push 0x19BBF0
        Push(c, 0x0u);  // 007A7933 push 0x00
        Push(c, 0x0u);  // 007A7935 push 0x00
        Push(c, 0x0u);  // 007A7937 push 0x00
        W32(c.esp + 0x44u, c.ebp);  // 007A7939 mov [esp+0x44], ebp
        W32(c.esp + 0x40u, 0x12Cu);  // 007A793D mov dword ptr [esp+0x40], 0x12C
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A7945 movss [esp+0x3C], xmm0
        W32(c.esp + 0x38u, c.ebx);  // 007A794B mov [esp+0x38], ebx
        W32(c.eax, c.ecx);  // 007A794F mov [eax], ecx
        Push(c, 0x0u);  // 007A7951 push 0x00
        CallAt(c, 0x0045A5B0, 0x007A7958);  // 007A7953 call 0x0045A5B0
        c.edx = R32(0x9220D8u);  // 007A7958 mov edx, [0x009220D8]
        c.ecx = R32(c.edx + 0x854u);  // 007A795E mov ecx, [edx+0x854]
        c.esp = c.esp + 0x24u;  // 007A7964 add esp, 0x24
        c.eax = c.esp;  // 007A7967 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 007A7969 mov [esp+0x28], esp
        Push(c, 0x791290u);  // 007A796D push 0x791290
        Push(c, 0x0u);  // 007A7972 push 0x00
        Push(c, 0x0u);  // 007A7974 push 0x00
        Push(c, 0x0u);  // 007A7976 push 0x00
        Push(c, 0x0u);  // 007A7978 push 0x00
        W32(c.eax, c.ecx);  // 007A797A mov [eax], ecx
        CallAt(c, 0x0011A910, 0x007A7981);  // 007A797C call 0x0011A910
        c.edx = R32(0x9220D8u);  // 007A7981 mov edx, [0x009220D8]
        c.ecx = R32(c.edx + 0x854u);  // 007A7987 mov ecx, [edx+0x854]
        c.esp = c.esp + 0x14u;  // 007A798D add esp, 0x14
        c.eax = c.esp;  // 007A7990 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 007A7992 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 007A7996 mov [eax], ecx
        c.edx = R32(0x9220D8u);  // 007A7998 mov edx, [0x009220D8]
        Push(c, 0x78F920u);  // 007A799E push 0x78F920
        c.eax = 0x6730AE8u;  // 007A79A3 mov eax, 0x6730AE8
        Push(c, c.eax);  // 007A79A8 push eax
        Push(c, c.ecx);  // 007A79A9 push ecx
        c.ecx = R32(c.edx + 0x854u);  // 007A79AA mov ecx, [edx+0x854]
        c.eax = c.esp;  // 007A79B0 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 007A79B2 mov [esp+0x34], esp
        Push(c, 0x0u);  // 007A79B6 push 0x00
        Push(c, 0x0u);  // 007A79B8 push 0x00
        Push(c, 0x0u);  // 007A79BA push 0x00
        W32(c.eax, c.ecx);  // 007A79BC mov [eax], ecx
        CallAt(c, 0x0011A960, 0x007A79C3);  // 007A79BE call 0x0011A960
        c.esp = c.esp + 0x1Cu;  // 007A79C3 add esp, 0x1C
    }
    Push(c, c.ecx);  // 007A79C6 push ecx
    c.ecx = c.esp;  // 007A79C7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A79C9 mov [esp+0x28], esp
    Push(c, 0x7F6024u);  // 007A79CD push 0x7F6024
    CallAt(c, 0x0011EB50, 0x007A79D7);  // 007A79D2 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 007A79D7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 007A79DB push edx
    CallAt(c, 0x007942F0, 0x007A79E1);  // 007A79DC call 0x007942F0
    c.eax = R32(c.eax);  // 007A79E1 mov eax, [eax]
    c.ecx = R32(0x9220D8u);  // 007A79E3 mov ecx, [0x009220D8]
    W32(c.ecx + 0x840u, c.eax);  // 007A79E9 mov [ecx+0x840], eax
    c.eax = R32(0x9220D8u);  // 007A79EF mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A79F4 add esp, 0x08
    c.edx = c.eax + 0x840u;  // 007A79F7 lea edx, [eax+0x840]
    c.ecx = c.eax + 0x8FCu;  // 007A79FD lea ecx, [eax+0x8FC]
    Push(c, c.edx);  // 007A7A03 push edx
    CallAt(c, 0x00015B50, 0x007A7A09);  // 007A7A04 call 0x00015B50
    Push(c, 0x81EAB4u);  // 007A7A09 push 0x81EAB4
    c.ecx = c.esp + 0x18u;  // 007A7A0E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7A17);  // 007A7A12 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007A7A17 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007A7A1D push ecx
    c.edx = c.esp + 0x18u;  // 007A7A1E lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007A7A22 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7A24 mov [esp+0x28], esp
    Push(c, c.edx);  // 007A7A28 push edx
    W32(c.esp + 0x44u, 0x6u);  // 007A7A29 mov dword ptr [esp+0x44], 0x06
    c.edi = c.edi + 0x840u;  // 007A7A31 add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x007A7A3C);  // 007A7A37 call 0x0011D5E0
    c.eax = R32(c.edi);  // 007A7A3C mov eax, [edi]
    Push(c, c.eax);  // 007A7A3E push eax
    CallAt(c, R32(0x922D2Cu), 0x007A7A45);  // 007A7A3F call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 007A7A45 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A7A48 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A7A4C mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7A55);  // 007A7A50 call 0x0011D640
    Push(c, 0x7F6024u);  // 007A7A55 push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 007A7A5A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7A63);  // 007A7A5E call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007A7A63 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007A7A69 push ecx
    c.edx = c.esp + 0x18u;  // 007A7A6A lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007A7A6E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7A70 mov [esp+0x28], esp
    Push(c, c.edx);  // 007A7A74 push edx
    W32(c.esp + 0x44u, 0x7u);  // 007A7A75 mov dword ptr [esp+0x44], 0x07
    c.edi = c.edi + 0x840u;  // 007A7A7D add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x007A7A88);  // 007A7A83 call 0x0011D5E0
    c.eax = R32(c.edi);  // 007A7A88 mov eax, [edi]
    Push(c, c.eax);  // 007A7A8A push eax
    CallAt(c, R32(0x922C44u), 0x007A7A91);  // 007A7A8B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007A7A91 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A7A94 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A7A98 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7AA1);  // 007A7A9C call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 007A7AA1 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x20u;  // 007A7AA9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007A7AAD push ecx
    c.edx = c.esp + 0x20u;  // 007A7AAE lea edx, [esp+0x20]
    Push(c, c.edx);  // 007A7AB2 push edx
    c.edx = R32(0x9220D8u);  // 007A7AB3 mov edx, [0x009220D8]
    c.eax = c.esp + 0x20u;  // 007A7AB9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007A7ABD push eax
    c.ecx = c.esp + 0x20u;  // 007A7ABE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007A7AC2 push ecx
    Push(c, c.ecx);  // 007A7AC3 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 007A7AC4 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 007A7ACA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 007A7ACC mov [esp+0x38], esp
    Push(c, 0x19BBF0u);  // 007A7AD0 push 0x19BBF0
    Push(c, 0x0u);  // 007A7AD5 push 0x00
    Push(c, 0x0u);  // 007A7AD7 push 0x00
    Push(c, 0x0u);  // 007A7AD9 push 0x00
    W32(c.esp + 0x44u, c.ebp);  // 007A7ADB mov [esp+0x44], ebp
    W32(c.esp + 0x40u, 0x12Cu);  // 007A7ADF mov dword ptr [esp+0x40], 0x12C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A7AE7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.ebx);  // 007A7AED mov [esp+0x38], ebx
    W32(c.eax, c.ecx);  // 007A7AF1 mov [eax], ecx
    Push(c, 0x0u);  // 007A7AF3 push 0x00
    CallAt(c, 0x0045A5B0, 0x007A7AFA);  // 007A7AF5 call 0x0045A5B0
    c.edx = R32(0x9220D8u);  // 007A7AFA mov edx, [0x009220D8]
    c.edi = R32(c.edx + 0x840u);  // 007A7B00 mov edi, [edx+0x840]
    Push(c, 0xCu);  // 007A7B06 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7B0E);  // 007A7B08 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 007A7B0E add esp, 0x2C
    if (c.eax != 0) {  // 007A7B13 jz 0x007A7B27
        W32(c.eax, 0x7F5BA0u);  // 007A7B15 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791290u);  // 007A7B1B mov dword ptr [eax+0x04], 0x791290
        W32(c.eax + 0x8u, c.edi);  // 007A7B22 mov [eax+0x08], edi
        goto loc_007A7B29;  // 007A7B25 jmp 0x007A7B29
    }
    c.eax = 0u;  // 007A7B27 xor eax, eax
loc_007A7B29:
    Push(c, 0x0u);  // 007A7B29 push 0x00
    Push(c, c.eax);  // 007A7B2B push eax
    Push(c, c.edi);  // 007A7B2C push edi
    Push(c, 0x0u);  // 007A7B2D push 0x00
    Push(c, 0x0u);  // 007A7B2F push 0x00
    Push(c, 0x0u);  // 007A7B31 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7B39);  // 007A7B33 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A7B39 mov eax, [0x009220D8]
    c.edi = R32(c.eax + 0x840u);  // 007A7B3E mov edi, [eax+0x840]
    Push(c, 0xCu);  // 007A7B44 push 0x0C
    c.ebp = c.edi;  // 007A7B46 mov ebp, edi
    CallAt(c, R32(0x922928u), 0x007A7B4E);  // 007A7B48 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007A7B4E add esp, 0x1C
    if (c.eax != 0) {  // 007A7B53 jz 0x007A7B67
        W32(c.eax, 0x7F5BA0u);  // 007A7B55 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F920u);  // 007A7B5B mov dword ptr [eax+0x04], 0x78F920
        W32(c.eax + 0x8u, c.edi);  // 007A7B62 mov [eax+0x08], edi
        goto loc_007A7B69;  // 007A7B65 jmp 0x007A7B69
    }
    c.eax = 0u;  // 007A7B67 xor eax, eax
loc_007A7B69:
    Push(c, c.eax);  // 007A7B69 push eax
    Push(c, 0x6730AE8u);  // 007A7B6A push 0x6730AE8
    Push(c, c.ebp);  // 007A7B6F push ebp
    Push(c, c.edi);  // 007A7B70 push edi
    Push(c, 0x0u);  // 007A7B71 push 0x00
    Push(c, 0x0u);  // 007A7B73 push 0x00
    Push(c, 0x0u);  // 007A7B75 push 0x00
    CallAt(c, R32(0x922170u), 0x007A7B7D);  // 007A7B77 call [0x00922170]
    c.esp = c.esp + 0x18u;  // 007A7B7D add esp, 0x18
    c.ecx = c.esp;  // 007A7B80 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7B82 mov [esp+0x28], esp
    Push(c, 0x816A7Cu);  // 007A7B86 push 0x816A7C
    CallAt(c, 0x0011EB50, 0x007A7B90);  // 007A7B8B call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 007A7B90 lea eax, [esp+0x28]
    Push(c, c.eax);  // 007A7B94 push eax
    CallAt(c, 0x007942F0, 0x007A7B9A);  // 007A7B95 call 0x007942F0
    c.ecx = R32(c.eax);  // 007A7B9A mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 007A7B9C mov edx, [0x009220D8]
    W32(c.edx + 0x8D4u, c.ecx);  // 007A7BA2 mov [edx+0x8D4], ecx
    c.eax = R32(0x9220D8u);  // 007A7BA8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A7BAD add esp, 0x08
    c.edx = c.eax + 0x8D4u;  // 007A7BB0 lea edx, [eax+0x8D4]
    c.ecx = c.eax + 0x8FCu;  // 007A7BB6 lea ecx, [eax+0x8FC]
    Push(c, c.edx);  // 007A7BBC push edx
    CallAt(c, 0x00015B50, 0x007A7BC2);  // 007A7BBD call 0x00015B50
    Push(c, 0x81EAC0u);  // 007A7BC2 push 0x81EAC0
    c.ecx = c.esp + 0x18u;  // 007A7BC7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7BD0);  // 007A7BCB call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007A7BD0 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007A7BD6 push ecx
    c.eax = c.esp + 0x18u;  // 007A7BD7 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 007A7BDB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7BDD mov [esp+0x28], esp
    Push(c, c.eax);  // 007A7BE1 push eax
    W32(c.esp + 0x44u, 0x8u);  // 007A7BE2 mov dword ptr [esp+0x44], 0x08
    c.edi = c.edi + 0x8D4u;  // 007A7BEA add edi, 0x8D4
    CallAt(c, 0x0011D5E0, 0x007A7BF5);  // 007A7BF0 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 007A7BF5 mov ecx, [edi]
    Push(c, c.ecx);  // 007A7BF7 push ecx
    CallAt(c, R32(0x922D2Cu), 0x007A7BFE);  // 007A7BF8 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 007A7BFE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A7C01 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A7C05 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7C0E);  // 007A7C09 call 0x0011D640
    Push(c, 0x816A7Cu);  // 007A7C0E push 0x816A7C
    c.ecx = c.esp + 0x18u;  // 007A7C13 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7C1C);  // 007A7C17 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007A7C1C mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007A7C22 push ecx
    c.edx = c.esp + 0x18u;  // 007A7C23 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007A7C27 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7C29 mov [esp+0x28], esp
    Push(c, c.edx);  // 007A7C2D push edx
    W32(c.esp + 0x44u, 0x9u);  // 007A7C2E mov dword ptr [esp+0x44], 0x09
    c.edi = c.edi + 0x8D4u;  // 007A7C36 add edi, 0x8D4
    CallAt(c, 0x0011D5E0, 0x007A7C41);  // 007A7C3C call 0x0011D5E0
    c.eax = R32(c.edi);  // 007A7C41 mov eax, [edi]
    Push(c, c.eax);  // 007A7C43 push eax
    CallAt(c, R32(0x922C44u), 0x007A7C4A);  // 007A7C44 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007A7C4A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A7C4D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A7C51 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7C5A);  // 007A7C55 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 007A7C5A movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x20u;  // 007A7C62 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007A7C66 push ecx
    c.edx = c.esp + 0x20u;  // 007A7C67 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007A7C6B push edx
    c.eax = c.esp + 0x20u;  // 007A7C6C lea eax, [esp+0x20]
    Push(c, c.eax);  // 007A7C70 push eax
    c.ecx = c.esp + 0x20u;  // 007A7C71 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007A7C75 push ecx
    Push(c, c.ecx);  // 007A7C76 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 007A7C77 mov dword ptr [esp+0x34], 0x01
    W32(c.esp + 0x30u, 0x12Cu);  // 007A7C7F mov dword ptr [esp+0x30], 0x12C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007A7C87 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.ebx);  // 007A7C8D mov [esp+0x28], ebx
    W32(c.esp + 0x38u, c.esp);  // 007A7C91 mov [esp+0x38], esp
    c.eax = c.esp;  // 007A7C95 mov eax, esp
    c.edx = R32(0x9220D8u);  // 007A7C97 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x8D4u);  // 007A7C9D mov ecx, [edx+0x8D4]
    Push(c, 0x19BBF0u);  // 007A7CA3 push 0x19BBF0
    Push(c, 0x0u);  // 007A7CA8 push 0x00
    Push(c, 0x0u);  // 007A7CAA push 0x00
    Push(c, 0x0u);  // 007A7CAC push 0x00
    Push(c, 0x0u);  // 007A7CAE push 0x00
    W32(c.eax, c.ecx);  // 007A7CB0 mov [eax], ecx
    CallAt(c, 0x0045A5B0, 0x007A7CB7);  // 007A7CB2 call 0x0045A5B0
    c.edx = R32(0x9220D8u);  // 007A7CB7 mov edx, [0x009220D8]
    c.edi = R32(c.edx + 0x8D4u);  // 007A7CBD mov edi, [edx+0x8D4]
    Push(c, 0xCu);  // 007A7CC3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7CCB);  // 007A7CC5 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 007A7CCB add esp, 0x2C
    if (c.eax != 0) {  // 007A7CD0 jz 0x007A7CE4
        W32(c.eax, 0x7F5BA0u);  // 007A7CD2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791290u);  // 007A7CD8 mov dword ptr [eax+0x04], 0x791290
        W32(c.eax + 0x8u, c.edi);  // 007A7CDF mov [eax+0x08], edi
        goto loc_007A7CE6;  // 007A7CE2 jmp 0x007A7CE6
    }
    c.eax = 0u;  // 007A7CE4 xor eax, eax
loc_007A7CE6:
    Push(c, 0x0u);  // 007A7CE6 push 0x00
    Push(c, c.eax);  // 007A7CE8 push eax
    Push(c, c.edi);  // 007A7CE9 push edi
    Push(c, 0x0u);  // 007A7CEA push 0x00
    Push(c, 0x0u);  // 007A7CEC push 0x00
    Push(c, 0x0u);  // 007A7CEE push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7CF6);  // 007A7CF0 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A7CF6 mov eax, [0x009220D8]
    c.edi = R32(c.eax + 0x8D4u);  // 007A7CFB mov edi, [eax+0x8D4]
    Push(c, 0xCu);  // 007A7D01 push 0x0C
    c.ebx = c.edi;  // 007A7D03 mov ebx, edi
    CallAt(c, R32(0x922928u), 0x007A7D0B);  // 007A7D05 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007A7D0B add esp, 0x1C
    if (c.eax != 0) {  // 007A7D10 jz 0x007A7D24
        W32(c.eax, 0x7F5BA0u);  // 007A7D12 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F920u);  // 007A7D18 mov dword ptr [eax+0x04], 0x78F920
        W32(c.eax + 0x8u, c.edi);  // 007A7D1F mov [eax+0x08], edi
        goto loc_007A7D26;  // 007A7D22 jmp 0x007A7D26
    }
    c.eax = 0u;  // 007A7D24 xor eax, eax
loc_007A7D26:
    Push(c, c.eax);  // 007A7D26 push eax
    Push(c, 0x6730AE8u);  // 007A7D27 push 0x6730AE8
    Push(c, c.ebx);  // 007A7D2C push ebx
    Push(c, c.edi);  // 007A7D2D push edi
    Push(c, 0x0u);  // 007A7D2E push 0x00
    Push(c, 0x0u);  // 007A7D30 push 0x00
    Push(c, 0x0u);  // 007A7D32 push 0x00
    CallAt(c, R32(0x922170u), 0x007A7D3A);  // 007A7D34 call [0x00922170]
    c.esp = c.esp + 0x18u;  // 007A7D3A add esp, 0x18
    c.ecx = c.esp;  // 007A7D3D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7D3F mov [esp+0x28], esp
    Push(c, 0x8207B4u);  // 007A7D43 push 0x8207B4
    CallAt(c, 0x0011EB50, 0x007A7D4D);  // 007A7D48 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 007A7D4D lea eax, [esp+0x28]
    Push(c, c.eax);  // 007A7D51 push eax
    CallAt(c, 0x007942F0, 0x007A7D57);  // 007A7D52 call 0x007942F0
    c.ecx = R32(c.eax);  // 007A7D57 mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 007A7D59 mov edx, [0x009220D8]
    W32(c.edx + 0x928u, c.ecx);  // 007A7D5F mov [edx+0x928], ecx
    c.eax = R32(0x9220D8u);  // 007A7D65 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A7D6A add esp, 0x08
    c.edx = c.eax + 0x928u;  // 007A7D6D lea edx, [eax+0x928]
    c.ecx = c.eax + 0x8FCu;  // 007A7D73 lea ecx, [eax+0x8FC]
    Push(c, c.edx);  // 007A7D79 push edx
    CallAt(c, 0x00015B50, 0x007A7D7F);  // 007A7D7A call 0x00015B50
    Push(c, 0x8234BCu);  // 007A7D7F push 0x8234BC
    c.ecx = c.esp + 0x18u;  // 007A7D84 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7D8D);  // 007A7D88 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007A7D8D mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007A7D93 push ecx
    c.eax = c.esp + 0x18u;  // 007A7D94 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 007A7D98 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A7D9A mov [esp+0x28], esp
    Push(c, c.eax);  // 007A7D9E push eax
    W32(c.esp + 0x44u, 0xAu);  // 007A7D9F mov dword ptr [esp+0x44], 0x0A
    c.edi = c.edi + 0x928u;  // 007A7DA7 add edi, 0x928
    CallAt(c, 0x0011D5E0, 0x007A7DB2);  // 007A7DAD call 0x0011D5E0
    c.ecx = R32(c.edi);  // 007A7DB2 mov ecx, [edi]
    Push(c, c.ecx);  // 007A7DB4 push ecx
    CallAt(c, R32(0x922C44u), 0x007A7DBB);  // 007A7DB5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007A7DBB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A7DBE lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A7DC2 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7DCB);  // 007A7DC6 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 007A7DCB mov edx, [0x009220D8]
    c.edi = R32(c.edx + 0x928u);  // 007A7DD1 mov edi, [edx+0x928]
    Push(c, 0xCu);  // 007A7DD7 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7DDF);  // 007A7DD9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A7DDF add esp, 0x04
    if (c.eax != 0) {  // 007A7DE4 jz 0x007A7DF8
        W32(c.eax, 0x7F5BA0u);  // 007A7DE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791290u);  // 007A7DEC mov dword ptr [eax+0x04], 0x791290
        W32(c.eax + 0x8u, c.edi);  // 007A7DF3 mov [eax+0x08], edi
        goto loc_007A7DFA;  // 007A7DF6 jmp 0x007A7DFA
    }
    c.eax = 0u;  // 007A7DF8 xor eax, eax
loc_007A7DFA:
    Push(c, 0x0u);  // 007A7DFA push 0x00
    Push(c, c.eax);  // 007A7DFC push eax
    Push(c, c.edi);  // 007A7DFD push edi
    Push(c, 0x0u);  // 007A7DFE push 0x00
    Push(c, 0x0u);  // 007A7E00 push 0x00
    Push(c, 0x0u);  // 007A7E02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7E0A);  // 007A7E04 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A7E0A mov eax, [0x009220D8]
    c.edi = R32(c.eax + 0x928u);  // 007A7E0F mov edi, [eax+0x928]
    Push(c, 0xCu);  // 007A7E15 push 0x0C
    c.ebx = c.edi;  // 007A7E17 mov ebx, edi
    CallAt(c, R32(0x922928u), 0x007A7E1F);  // 007A7E19 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007A7E1F add esp, 0x1C
    if (c.eax != 0) {  // 007A7E24 jz 0x007A7E38
        W32(c.eax, 0x7F5BA0u);  // 007A7E26 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F920u);  // 007A7E2C mov dword ptr [eax+0x04], 0x78F920
        W32(c.eax + 0x8u, c.edi);  // 007A7E33 mov [eax+0x08], edi
        goto loc_007A7E3A;  // 007A7E36 jmp 0x007A7E3A
    }
    c.eax = 0u;  // 007A7E38 xor eax, eax
loc_007A7E3A:
    Push(c, c.eax);  // 007A7E3A push eax
    Push(c, 0x6730AE8u);  // 007A7E3B push 0x6730AE8
    Push(c, c.ebx);  // 007A7E40 push ebx
    Push(c, c.edi);  // 007A7E41 push edi
    Push(c, 0x0u);  // 007A7E42 push 0x00
    Push(c, 0x0u);  // 007A7E44 push 0x00
    Push(c, 0x0u);  // 007A7E46 push 0x00
    CallAt(c, R32(0x922170u), 0x007A7E4E);  // 007A7E48 call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 007A7E4E add esp, 0x1C
    Push(c, 0x832084u);  // 007A7E51 push 0x832084
    c.ecx = c.esp + 0x18u;  // 007A7E56 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007A7E5F);  // 007A7E5A call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 007A7E5F mov eax, [0x009220D8]
    c.ecx = c.esp + 0x14u;  // 007A7E64 lea ecx, [esp+0x14]
    c.eax = c.eax + 0x8FCu;  // 007A7E68 add eax, 0x8FC
    Push(c, c.ecx);  // 007A7E6D push ecx
    Push(c, c.eax);  // 007A7E6E push eax
    W32(c.esp + 0x44u, 0xBu);  // 007A7E6F mov dword ptr [esp+0x44], 0x0B
    CallAt(c, R32(0x9223D0u), 0x007A7E7D);  // 007A7E77 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 007A7E7D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A7E80 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 007A7E84 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x007A7E8D);  // 007A7E88 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 007A7E8D mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x904u);  // 007A7E92 mov ecx, [eax+0x904]
    if (int32_t(c.ecx) <= 0) goto loc_007A7F2F;  // 007A7E9A jle 0x007A7F2F
    c.ebp = 0u;  // 007A7EA0 xor ebp, ebp
    c.esi = 0x1u;  // 007A7EA2 mov esi, 0x01
    goto loc_007A7EB0;  // 007A7EA7 jmp 0x007A7EB0
loc_007A7EB0:
    c.edi = c.eax + 0x8FCu;  // 007A7EB0 lea edi, [eax+0x8FC]
    c.eax = R32(c.edi + 0x8u);  // 007A7EB6 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 007A7EB9 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 007A7EBE jb 0x007A7ECC
        c.edx = c.esi + 0x3u;  // 007A7EC0 lea edx, [esi+0x03]
        Push(c, c.edx);  // 007A7EC3 push edx
        Push(c, c.esi);  // 007A7EC4 push esi
        c.ecx = c.edi;  // 007A7EC5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x007A7ECC);  // 007A7EC7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 007A7ECC mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 007A7ECE add eax, ebp
    c.eax = R32(c.eax);  // 007A7ED0 mov eax, [eax]
    Push(c, 0x3F000000u);  // 007A7ED2 push 0x3F000000
    Push(c, c.eax);  // 007A7ED7 push eax
    CallAt(c, R32(0x922C5Cu), 0x007A7EDE);  // 007A7ED8 call [0x00922C5C]
    c.edi = R32(0x9220D8u);  // 007A7EDE mov edi, [0x009220D8]
    c.eax = R32(c.edi + 0x904u);  // 007A7EE4 mov eax, [edi+0x904]
    c.edi = c.edi + 0x8FCu;  // 007A7EEA add edi, 0x8FC
    c.esp = c.esp + 0x8u;  // 007A7EF0 add esp, 0x08
    if (c.ebx >= c.eax) {  // 007A7EF5 jb 0x007A7F03
        c.ecx = c.esi + 0x3u;  // 007A7EF7 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 007A7EFA push ecx
        Push(c, c.esi);  // 007A7EFB push esi
        c.ecx = c.edi;  // 007A7EFC mov ecx, edi
        CallAt(c, 0x00015A90, 0x007A7F03);  // 007A7EFE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 007A7F03 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 007A7F05 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 007A7F08 add eax, ebp
    Push(c, 0x41200000u);  // 007A7F0A push 0x41200000
    Push(c, c.edx);  // 007A7F0F push edx
    CallAt(c, R32(0x922DF4u), 0x007A7F16);  // 007A7F10 call [0x00922DF4]
    c.eax = R32(0x9220D8u);  // 007A7F16 mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x904u);  // 007A7F1B mov edx, [eax+0x904]
    c.esp = c.esp + 0x8u;  // 007A7F21 add esp, 0x08
    c.esi = c.esi + 1u;  // 007A7F24 inc esi
    c.ecx = c.esi - 0x1u;  // 007A7F25 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 007A7F28 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_007A7EB0;  // 007A7F2D jl 0x007A7EB0
loc_007A7F2F:
    c.edx = c.esp + 0x13u;  // 007A7F2F lea edx, [esp+0x13]
    Push(c, c.edx);  // 007A7F33 push edx
    W32(c.eax + 0x18Cu, 0x794FE0u);  // 007A7F34 mov dword ptr [eax+0x18C], 0x794FE0
    CallAt(c, 0x007A6D80, 0x007A7F43);  // 007A7F3E call 0x007A6D80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A7F43 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A7F45 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_007A8087;  // 007A7F4A jnz 0x007A8087
    c.eax = R32(0x9220D8u);  // 007A7F50 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A7F57 jz 0x007A7F5E
        c.eax = c.eax + 0x4u;  // 007A7F59 add eax, 0x04
        goto loc_007A7F60;  // 007A7F5C jmp 0x007A7F60
    }
    c.eax = 0u;  // 007A7F5E xor eax, eax
loc_007A7F60:
    c.esi = R32(c.eax);  // 007A7F60 mov esi, [eax]
    Push(c, 0xCu);  // 007A7F62 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7F6A);  // 007A7F64 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A7F6A add esp, 0x04
    if (c.eax != 0) {  // 007A7F6F jz 0x007A7F83
        W32(c.eax, 0x7F5BA0u);  // 007A7F71 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79E0B0u);  // 007A7F77 mov dword ptr [eax+0x04], 0x79E0B0
        W32(c.eax + 0x8u, c.esi);  // 007A7F7E mov [eax+0x08], esi
        goto loc_007A7F85;  // 007A7F81 jmp 0x007A7F85
    }
    c.eax = 0u;  // 007A7F83 xor eax, eax
loc_007A7F85:
    Push(c, 0x0u);  // 007A7F85 push 0x00
    Push(c, c.eax);  // 007A7F87 push eax
    Push(c, c.esi);  // 007A7F88 push esi
    Push(c, 0x0u);  // 007A7F89 push 0x00
    Push(c, 0x0u);  // 007A7F8B push 0x00
    Push(c, 0x0u);  // 007A7F8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7F95);  // 007A7F8F call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A7F95 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A7F9A add esp, 0x18
    if (c.eax != 0) {  // 007A7F9F jz 0x007A7FA6
        c.eax = c.eax + 0x4u;  // 007A7FA1 add eax, 0x04
        goto loc_007A7FA8;  // 007A7FA4 jmp 0x007A7FA8
    }
    c.eax = 0u;  // 007A7FA6 xor eax, eax
loc_007A7FA8:
    c.esi = R32(c.eax);  // 007A7FA8 mov esi, [eax]
    Push(c, 0xCu);  // 007A7FAA push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7FB2);  // 007A7FAC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A7FB2 add esp, 0x04
    if (c.eax != 0) {  // 007A7FB7 jz 0x007A7FCB
        W32(c.eax, 0x7F5BA0u);  // 007A7FB9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7958D0u);  // 007A7FBF mov dword ptr [eax+0x04], 0x7958D0
        W32(c.eax + 0x8u, c.esi);  // 007A7FC6 mov [eax+0x08], esi
        goto loc_007A7FCD;  // 007A7FC9 jmp 0x007A7FCD
    }
    c.eax = 0u;  // 007A7FCB xor eax, eax
loc_007A7FCD:
    Push(c, 0x0u);  // 007A7FCD push 0x00
    Push(c, c.eax);  // 007A7FCF push eax
    Push(c, c.esi);  // 007A7FD0 push esi
    Push(c, 0x0u);  // 007A7FD1 push 0x00
    Push(c, 0x0u);  // 007A7FD3 push 0x00
    Push(c, 0x0u);  // 007A7FD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7FDD);  // 007A7FD7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A7FDD add esp, 0x18
    CallAt(c, 0x007A71B0, 0x007A7FE5);  // 007A7FE0 call 0x007A71B0
    c.eax = R32(0x9220D8u);  // 007A7FE5 mov eax, [0x009220D8]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x844u)));  // 007A7FEA mov cl, byte ptr [eax+0x844]
    if ((c.ecx & 0xFF) != 0) goto loc_007A8055;  // 007A7FF2 jnz 0x007A8055
    LoadSS(c, 0, R32(0x83EB20u));  // 007A7FF4 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x5ACu, c.xmm[0].u[0]);  // 007A7FFC movss [eax+0x5AC], xmm0
    c.eax = R32(0x9220D8u);  // 007A8004 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x4u);  // 007A8009 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 007A800C push 0x0C
    CallAt(c, R32(0x922928u), 0x007A8014);  // 007A800E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A8014 add esp, 0x04
    if (c.eax != 0) {  // 007A8019 jz 0x007A802D
        W32(c.eax, 0x7F5BA0u);  // 007A801B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79A2C0u);  // 007A8021 mov dword ptr [eax+0x04], 0x79A2C0
        W32(c.eax + 0x8u, c.esi);  // 007A8028 mov [eax+0x08], esi
        goto loc_007A802F;  // 007A802B jmp 0x007A802F
    }
    c.eax = 0u;  // 007A802D xor eax, eax
loc_007A802F:
    Push(c, 0x0u);  // 007A802F push 0x00
    Push(c, c.eax);  // 007A8031 push eax
    Push(c, c.esi);  // 007A8032 push esi
    Push(c, 0x0u);  // 007A8033 push 0x00
    Push(c, 0x0u);  // 007A8035 push 0x00
    Push(c, 0x0u);  // 007A8037 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A803F);  // 007A8039 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A803F add esp, 0x18
    c.ecx = R32(c.esp + 0x34u);  // 007A8042 mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 007A8046 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 007A804D pop edi
    c.esi = Pop(c);  // 007A804E pop esi
    c.ebp = Pop(c);  // 007A804F pop ebp
    c.ebx = Pop(c);  // 007A8050 pop ebx
    c.esp = c.esp + 0x30u;  // 007A8051 add esp, 0x30
    return Ret(c);  // 007A8054 ret
loc_007A8055:
    Push(c, 0x3F800000u);  // 007A8055 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007A805F);  // 007A805A call 0x0011E4F0
    c.ecx = c.esp;  // 007A805F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A8061 mov [esp+0x28], esp
    Push(c, 0x822584u);  // 007A8065 push 0x822584
    CallAt(c, 0x0011EB50, 0x007A806F);  // 007A806A call 0x0011EB50
    CallAt(c, 0x00182670, 0x007A8074);  // 007A806F call 0x00182670
    c.ecx = R32(0x9220D8u);  // 007A8074 mov ecx, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A807A add esp, 0x04
    W32(c.ecx + 0x8E0u, 0x0u);  // 007A807D mov dword ptr [ecx+0x8E0], 0x00
loc_007A8087:
    c.ecx = R32(c.esp + 0x34u);  // 007A8087 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 007A808B pop edi
    c.esi = Pop(c);  // 007A808C pop esi
    c.ebp = Pop(c);  // 007A808D pop ebp
    W32(c.fs_base, c.ecx);  // 007A808E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A8095 pop ebx
    c.esp = c.esp + 0x30u;  // 007A8096 add esp, 0x30
    return Ret(c);  // 007A8099 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A7360) { decomp::LevelScript_dragons_teeth_InternalMain(ctx); }
