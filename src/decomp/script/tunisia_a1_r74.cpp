// script / TUNISIA mission section, agent 1 round 74: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_WaitNotifyLoop_4B3D00 (004B3D00): a piece of FUN_004b3950 (+0x3B0); the texts damage; calls ScrWait_NotifyName; the script interface's 0x922B90, 0x922B94; a loop
void BroLvl_tunisia_WaitNotifyLoop_4B3D00(X86Context& c) {
    Push(c, c.esi);  // 004B3D00 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B3D01 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004B3D05 push edi
    Push(c, c.esi);  // 004B3D06 push esi
    CallAt(c, R32(0x922B90u), 0x004B3D0D);  // 004B3D07 call [0x00922B90]
    Push(c, c.esi);  // 004B3D0D push esi
    c.edi = c.eax;  // 004B3D0E mov edi, eax
    CallAt(c, R32(0x922B90u), 0x004B3D16);  // 004B3D10 call [0x00922B90]
    c.ecx = 0u;  // 004B3D16 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004B3D18 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004B3D1D setnle cl
    c.eax = c.ecx;  // 004B3D20 mov eax, ecx
    if (c.eax == 0) goto loc_004B3D5C;  // 004B3D24 jz 0x004B3D5C
loc_004B3D26:
    Push(c, 0x836254u);  // 004B3D26 push 0x836254
    Push(c, c.ecx);  // 004B3D2B push ecx
    c.eax = c.esp;  // 004B3D2C mov eax, esp
    W32(c.eax, c.esi);  // 004B3D2E mov [eax], esi
    CallAt(c, 0x0011E750, 0x004B3D35);  // 004B3D30 call 0x0011E750
    Push(c, c.esi);  // 004B3D35 push esi
    CallAt(c, R32(0x922B90u), 0x004B3D3C);  // 004B3D36 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004B3D3C add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 004B3D41 jle 0x004B3D4E
        Push(c, c.edi);  // 004B3D43 push edi
        Push(c, c.esi);  // 004B3D44 push esi
        CallAt(c, R32(0x922B94u), 0x004B3D4B);  // 004B3D45 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004B3D4B add esp, 0x08
    }
    Push(c, c.esi);  // 004B3D4E push esi
    CallAt(c, R32(0x922B90u), 0x004B3D55);  // 004B3D4F call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004B3D55 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004B3D26;  // 004B3D5A jnle 0x004B3D26
loc_004B3D5C:
    c.edi = Pop(c);  // 004B3D5C pop edi
    c.esi = Pop(c);  // 004B3D5D pop esi
    return Ret(c);  // 004B3D5E ret
}

// BroLvl_tunisia_RunOn_4B85E0 (004B85E0): calls Mission_Call128430_Undef; the script interface's 0x922214, 0x922210, 0x922280
void BroLvl_tunisia_RunOn_4B85E0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 004B85E0 sub esp, 0x0C
    Push(c, c.esi);  // 004B85E3 push esi
    c.esi = R32(c.esp + 0x14u);  // 004B85E4 mov esi, [esp+0x14]
    Push(c, c.esi);  // 004B85E8 push esi
    CallAt(c, R32(0x922214u), 0x004B85EF);  // 004B85E9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004B85EF add esp, 0x04
    if (c.eax == 0) goto loc_004B8665;  // 004B85F4 jz 0x004B8665
    Push(c, c.esi);  // 004B85F6 push esi
    CallAt(c, R32(0x922210u), 0x004B85FD);  // 004B85F7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004B85FD add esp, 0x04
    if (c.eax == 0) goto loc_004B8665;  // 004B8602 jz 0x004B8665
    LoadSS(c, 0, R32(0x922EB8u));  // 004B8604 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 004B860C lea eax, [esp+0x18]
    Push(c, c.eax);  // 004B8610 push eax
    c.ecx = c.esp + 0x8u;  // 004B8611 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B8615 push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004B8616 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004B861C movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004B8622 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922280u), 0x004B862E);  // 004B8628 call [0x00922280]
    LoadSS(c, 0, R32(0x7F6180u));  // 004B862E movss xmm0, dword ptr [0x007F6180]
    c.esp = c.esp + 0x4u;  // 004B8636 add esp, 0x04
    c.eax = c.esp;  // 004B8639 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004B863B movss [eax], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 004B863F mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 004B8643 mov ecx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 004B8647 sub esp, 0x0C
    c.edx = c.esp;  // 004B864A mov edx, esp
    W32(c.edx, c.eax);  // 004B864C mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 004B864E mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 004B8652 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004B8655 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004B8656 mov [edx+0x08], eax
    c.eax = c.esp;  // 004B8659 mov eax, esp
    W32(c.eax, c.esi);  // 004B865B mov [eax], esi
    CallAt(c, 0x00132B40, 0x004B8662);  // 004B865D call 0x00132B40
    c.esp = c.esp + 0x14u;  // 004B8662 add esp, 0x14
loc_004B8665:
    c.esi = Pop(c);  // 004B8665 pop esi
    c.esp = c.esp + 0xCu;  // 004B8666 add esp, 0x0C
    return Ret(c);  // 004B8669 ret
}

// BroLvl_tunisia__event2_DestroyWall_c_Wait_4BB410 (004BB410): the texts tunisia::event2_DestroyWall_c, event2dustc; calls Scr_HashName, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder; the script interface's 0x9221C0
void BroLvl_tunisia__event2_DestroyWall_c_Wait_4BB410(X86Context& c) {
    Push(c, c.ecx);  // 004BB410 push ecx
    c.eax = c.esp;  // 004BB411 lea eax, [esp]
    Push(c, 0x7FD7D4u);  // 004BB414 push 0x7FD7D4
    Push(c, c.eax);  // 004BB419 push eax
    CallAt(c, 0x0011D890, 0x004BB41F);  // 004BB41A call 0x0011D890
    c.eax = R32(c.eax);  // 004BB41F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BB421 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BB425 push eax
    Push(c, 0xE2A210CFu);  // 004BB426 push 0xE2A210CF
    Push(c, c.ecx);  // 004BB42B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB432);  // 004BB42C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BB432 add esp, 0x10
    c.ecx = c.esp;  // 004BB435 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB437 mov [esp+0x04], esp
    Push(c, 0x7FD7C8u);  // 004BB43B push 0x7FD7C8
    CallAt(c, 0x0011EB50, 0x004BB445);  // 004BB440 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB44A);  // 004BB445 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BB44A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BB454);  // 004BB44F call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BB454 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BB459 add esp, 0x08
    if (c.eax != 0) {  // 004BB45E jz 0x004BB465
        c.eax = c.eax + 0x4u;  // 004BB460 add eax, 0x04
        goto loc_004BB467;  // 004BB463 jmp 0x004BB467
    }
    c.eax = 0u;  // 004BB465 xor eax, eax
loc_004BB467:
    Push(c, c.ecx);  // 004BB467 push ecx
    c.ecx = c.esp;  // 004BB468 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB46A mov [esp+0x04], esp
    W32(c.ecx, 0xCAu);  // 004BB46E mov dword ptr [ecx], 0xCA
    c.edx = R32(c.eax);  // 004BB474 mov edx, [eax]
    Push(c, c.ecx);  // 004BB476 push ecx
    c.ecx = c.esp;  // 004BB477 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB479 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BB47D mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BB484);  // 004BB47F call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BB484 add esp, 0x0C
    return Ret(c);  // 004BB487 ret
}

// BroLvl_tunisia__event2_DestroyGarage_b_Wait_4BB510 (004BB510): the texts tunisia::event2_DestroyGarage_b, event2_garagedust_b; calls Scr_HashName, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder; the script interface's 0x9221C0
void BroLvl_tunisia__event2_DestroyGarage_b_Wait_4BB510(X86Context& c) {
    Push(c, c.ecx);  // 004BB510 push ecx
    c.eax = c.esp;  // 004BB511 lea eax, [esp]
    Push(c, 0x7FD83Cu);  // 004BB514 push 0x7FD83C
    Push(c, c.eax);  // 004BB519 push eax
    CallAt(c, 0x0011D890, 0x004BB51F);  // 004BB51A call 0x0011D890
    c.eax = R32(c.eax);  // 004BB51F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BB521 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BB525 push eax
    Push(c, 0xE2A210CFu);  // 004BB526 push 0xE2A210CF
    Push(c, c.ecx);  // 004BB52B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB532);  // 004BB52C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BB532 add esp, 0x10
    c.ecx = c.esp;  // 004BB535 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB537 mov [esp+0x04], esp
    Push(c, 0x7FD828u);  // 004BB53B push 0x7FD828
    CallAt(c, 0x0011EB50, 0x004BB545);  // 004BB540 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB54A);  // 004BB545 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BB54A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BB554);  // 004BB54F call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BB554 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BB559 add esp, 0x08
    if (c.eax != 0) {  // 004BB55E jz 0x004BB565
        c.eax = c.eax + 0x4u;  // 004BB560 add eax, 0x04
        goto loc_004BB567;  // 004BB563 jmp 0x004BB567
    }
    c.eax = 0u;  // 004BB565 xor eax, eax
loc_004BB567:
    Push(c, c.ecx);  // 004BB567 push ecx
    c.ecx = c.esp;  // 004BB568 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB56A mov [esp+0x04], esp
    W32(c.ecx, 0xFBu);  // 004BB56E mov dword ptr [ecx], 0xFB
    c.edx = R32(c.eax);  // 004BB574 mov edx, [eax]
    Push(c, c.ecx);  // 004BB576 push ecx
    c.ecx = c.esp;  // 004BB577 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB579 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BB57D mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BB584);  // 004BB57F call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BB584 add esp, 0x0C
    return Ret(c);  // 004BB587 ret
}

// BroLvl_tunisia__event5_DestroyRubbleA_Wait_4BCFC0 (004BCFC0): the texts tunisia2::event5_DestroyRubbleA, event5_RubbleA_dust; calls Scr_HashName, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder; the script interface's 0x9221C0
void BroLvl_tunisia__event5_DestroyRubbleA_Wait_4BCFC0(X86Context& c) {
    Push(c, c.ecx);  // 004BCFC0 push ecx
    c.eax = c.esp;  // 004BCFC1 lea eax, [esp]
    Push(c, 0x7FDC28u);  // 004BCFC4 push 0x7FDC28
    Push(c, c.eax);  // 004BCFC9 push eax
    CallAt(c, 0x0011D890, 0x004BCFCF);  // 004BCFCA call 0x0011D890
    c.eax = R32(c.eax);  // 004BCFCF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BCFD1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BCFD5 push eax
    Push(c, 0xE2A210CFu);  // 004BCFD6 push 0xE2A210CF
    Push(c, c.ecx);  // 004BCFDB push ecx
    CallAt(c, R32(0x9221C0u), 0x004BCFE2);  // 004BCFDC call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BCFE2 add esp, 0x10
    c.ecx = c.esp;  // 004BCFE5 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BCFE7 mov [esp+0x04], esp
    Push(c, 0x7FDC14u);  // 004BCFEB push 0x7FDC14
    CallAt(c, 0x0011EB50, 0x004BCFF5);  // 004BCFF0 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BCFFA);  // 004BCFF5 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BCFFA push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BD004);  // 004BCFFF call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BD004 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BD009 add esp, 0x08
    if (c.eax != 0) {  // 004BD00E jz 0x004BD015
        c.eax = c.eax + 0x4u;  // 004BD010 add eax, 0x04
        goto loc_004BD017;  // 004BD013 jmp 0x004BD017
    }
    c.eax = 0u;  // 004BD015 xor eax, eax
loc_004BD017:
    Push(c, c.ecx);  // 004BD017 push ecx
    c.ecx = c.esp;  // 004BD018 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD01A mov [esp+0x04], esp
    W32(c.ecx, 0x1F4u);  // 004BD01E mov dword ptr [ecx], 0x1F4
    c.edx = R32(c.eax);  // 004BD024 mov edx, [eax]
    Push(c, c.ecx);  // 004BD026 push ecx
    c.ecx = c.esp;  // 004BD027 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD029 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BD02D mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BD034);  // 004BD02F call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BD034 add esp, 0x0C
    return Ret(c);  // 004BD037 ret
}

// BroLvl_tunisia__event4_DestroySouthBuildingCorner_Wait_4BD0C0 (004BD0C0): the texts tunisia2::event4_DestroySouthBuildingCorner, event4_southbuildingcorner_dust; calls Scr_HashName, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder; the script interface's 0x9221C0
void BroLvl_tunisia__event4_DestroySouthBuildingCorner_Wait_4BD0C0(X86Context& c) {
    Push(c, c.ecx);  // 004BD0C0 push ecx
    c.eax = c.esp;  // 004BD0C1 lea eax, [esp]
    Push(c, 0x7FDC9Cu);  // 004BD0C4 push 0x7FDC9C
    Push(c, c.eax);  // 004BD0C9 push eax
    CallAt(c, 0x0011D890, 0x004BD0CF);  // 004BD0CA call 0x0011D890
    c.eax = R32(c.eax);  // 004BD0CF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BD0D1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BD0D5 push eax
    Push(c, 0xE2A210CFu);  // 004BD0D6 push 0xE2A210CF
    Push(c, c.ecx);  // 004BD0DB push ecx
    CallAt(c, R32(0x9221C0u), 0x004BD0E2);  // 004BD0DC call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BD0E2 add esp, 0x10
    c.ecx = c.esp;  // 004BD0E5 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD0E7 mov [esp+0x04], esp
    Push(c, 0x7FDC7Cu);  // 004BD0EB push 0x7FDC7C
    CallAt(c, 0x0011EB50, 0x004BD0F5);  // 004BD0F0 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BD0FA);  // 004BD0F5 call 0x004B8370
    Push(c, 0x3DCCCCCDu);  // 004BD0FA push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004BD104);  // 004BD0FF call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BD104 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BD109 add esp, 0x08
    if (c.eax != 0) {  // 004BD10E jz 0x004BD115
        c.eax = c.eax + 0x4u;  // 004BD110 add eax, 0x04
        goto loc_004BD117;  // 004BD113 jmp 0x004BD117
    }
    c.eax = 0u;  // 004BD115 xor eax, eax
loc_004BD117:
    Push(c, c.ecx);  // 004BD117 push ecx
    c.ecx = c.esp;  // 004BD118 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD11A mov [esp+0x04], esp
    W32(c.ecx, 0x190u);  // 004BD11E mov dword ptr [ecx], 0x190
    c.edx = R32(c.eax);  // 004BD124 mov edx, [eax]
    Push(c, c.ecx);  // 004BD126 push ecx
    c.ecx = c.esp;  // 004BD127 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD129 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BD12D mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BD134);  // 004BD12F call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BD134 add esp, 0x0C
    return Ret(c);  // 004BD137 ret
}

// BroLvl_tunisia__event4_DestroyWestBuildingDoorway_Wait_4BD1C0 (004BD1C0): the texts tunisia2::event4_DestroyWestBuildingDoorway, event4_WestBuilding_DoorDust; calls Scr_HashName, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder; the script interface's 0x9221C0
void BroLvl_tunisia__event4_DestroyWestBuildingDoorway_Wait_4BD1C0(X86Context& c) {
    Push(c, c.ecx);  // 004BD1C0 push ecx
    c.eax = c.esp;  // 004BD1C1 lea eax, [esp]
    Push(c, 0x7FDD20u);  // 004BD1C4 push 0x7FDD20
    Push(c, c.eax);  // 004BD1C9 push eax
    CallAt(c, 0x0011D890, 0x004BD1CF);  // 004BD1CA call 0x0011D890
    c.eax = R32(c.eax);  // 004BD1CF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BD1D1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BD1D5 push eax
    Push(c, 0xE2A210CFu);  // 004BD1D6 push 0xE2A210CF
    Push(c, c.ecx);  // 004BD1DB push ecx
    CallAt(c, R32(0x9221C0u), 0x004BD1E2);  // 004BD1DC call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BD1E2 add esp, 0x10
    c.ecx = c.esp;  // 004BD1E5 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD1E7 mov [esp+0x04], esp
    Push(c, 0x7FDD00u);  // 004BD1EB push 0x7FDD00
    CallAt(c, 0x0011EB50, 0x004BD1F5);  // 004BD1F0 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BD1FA);  // 004BD1F5 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BD1FA push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BD204);  // 004BD1FF call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BD204 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BD209 add esp, 0x08
    if (c.eax != 0) {  // 004BD20E jz 0x004BD215
        c.eax = c.eax + 0x4u;  // 004BD210 add eax, 0x04
        goto loc_004BD217;  // 004BD213 jmp 0x004BD217
    }
    c.eax = 0u;  // 004BD215 xor eax, eax
loc_004BD217:
    Push(c, c.ecx);  // 004BD217 push ecx
    c.ecx = c.esp;  // 004BD218 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BD21A mov [esp+0x04], esp
    W32(c.ecx, 0x193u);  // 004BD21E mov dword ptr [ecx], 0x193
    c.edx = R32(c.eax);  // 004BD224 mov edx, [eax]
    Push(c, c.ecx);  // 004BD226 push ecx
    c.ecx = c.esp;  // 004BD227 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD229 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BD22D mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BD234);  // 004BD22F call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BD234 add esp, 0x0C
    return Ret(c);  // 004BD237 ret
}

// BroLvl_tunisia_Wait_4C0A50 (004C0A50): the texts targetname, event2_stairsguy_destination; calls Scr_Wait, ScriptString_FromText, FUN_004bed20; the script interface's 0x922D6C; an SEH frame
void BroLvl_tunisia_Wait_4C0A50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C0A50 push 0xFFFFFFFF
    Push(c, 0x343FFBu);  // 004C0A52 push 0x343FFB
    c.eax = R32(c.fs_base);  // 004C0A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C0A5D push eax
    W32(c.fs_base, c.esp);  // 004C0A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004C0A65 sub esp, 0x08
    Push(c, c.esi);  // 004C0A68 push esi
    Push(c, 0x40000000u);  // 004C0A69 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004C0A73);  // 004C0A6E call 0x0011E4F0
    W32(c.esp + 0x8u, c.esp);  // 004C0A73 mov [esp+0x08], esp
    c.eax = c.esp;  // 004C0A77 mov eax, esp
    Push(c, c.ecx);  // 004C0A79 push ecx
    c.ecx = c.esp;  // 004C0A7A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004C0A7C mov [esp+0x0C], esp
    Push(c, 0x82DDA8u);  // 004C0A80 push 0x82DDA8
    W32(c.eax, 0x5u);  // 004C0A85 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x004C0A90);  // 004C0A8B call 0x0011EB50
    Push(c, c.ecx);  // 004C0A90 push ecx
    c.ecx = c.esp;  // 004C0A91 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004C0A93 mov [esp+0x14], esp
    Push(c, 0x7FE084u);  // 004C0A97 push 0x7FE084
    W32(c.esp + 0x24u, 0x0u);  // 004C0A9C mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x004C0AA9);  // 004C0AA4 call 0x0011EB50
    c.esi = R32(c.esp + 0x28u);  // 004C0AA9 mov esi, [esp+0x28]
    Push(c, c.ecx);  // 004C0AAD push ecx
    c.eax = c.esp;  // 004C0AAE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C0AB0 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C0AB4 mov [eax], esi
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C0AB6 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x004BED20, 0x004C0AC3);  // 004C0ABE call 0x004BED20
    Push(c, 0x7A69u);  // 004C0AC3 push 0x7A69
    Push(c, c.esi);  // 004C0AC8 push esi
    CallAt(c, R32(0x922D6Cu), 0x004C0ACF);  // 004C0AC9 call [0x00922D6C]
    c.ecx = R32(c.esp + 0x24u);  // 004C0ACF mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 004C0AD3 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004C0AD6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C0ADD pop esi
    c.esp = c.esp + 0x14u;  // 004C0ADE add esp, 0x14
    return Ret(c);  // 004C0AE1 ret
}

// BroLvl_tunisia_WaitNotifyLoop_4B4350 (004B4350): a piece of FUN_004b3950 (+0x3B0); the texts damage; calls ScrWait_NotifyName; the script interface's 0x922B90, 0x922B94; a loop (the same code as BroLvl_tunisia_WaitNotifyLoop_4B3D00, 0x004B3D00, of TUNISIA)
void BroLvl_tunisia_WaitNotifyLoop_4B4350(X86Context& c) {
    Push(c, c.esi);  // 004B4350 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B4351 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004B4355 push edi
    Push(c, c.esi);  // 004B4356 push esi
    CallAt(c, R32(0x922B90u), 0x004B435D);  // 004B4357 call [0x00922B90]
    Push(c, c.esi);  // 004B435D push esi
    c.edi = c.eax;  // 004B435E mov edi, eax
    CallAt(c, R32(0x922B90u), 0x004B4366);  // 004B4360 call [0x00922B90]
    c.ecx = 0u;  // 004B4366 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004B4368 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004B436D setnle cl
    c.eax = c.ecx;  // 004B4370 mov eax, ecx
    if (c.eax == 0) goto loc_004B43AC;  // 004B4374 jz 0x004B43AC
loc_004B4376:
    Push(c, 0x836254u);  // 004B4376 push 0x836254
    Push(c, c.ecx);  // 004B437B push ecx
    c.eax = c.esp;  // 004B437C mov eax, esp
    W32(c.eax, c.esi);  // 004B437E mov [eax], esi
    CallAt(c, 0x0011E750, 0x004B4385);  // 004B4380 call 0x0011E750
    Push(c, c.esi);  // 004B4385 push esi
    CallAt(c, R32(0x922B90u), 0x004B438C);  // 004B4386 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004B438C add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 004B4391 jle 0x004B439E
        Push(c, c.edi);  // 004B4393 push edi
        Push(c, c.esi);  // 004B4394 push esi
        CallAt(c, R32(0x922B94u), 0x004B439B);  // 004B4395 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004B439B add esp, 0x08
    }
    Push(c, c.esi);  // 004B439E push esi
    CallAt(c, R32(0x922B90u), 0x004B43A5);  // 004B439F call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004B43A5 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004B4376;  // 004B43AA jnle 0x004B4376
loc_004B43AC:
    c.edi = Pop(c);  // 004B43AC pop edi
    c.esi = Pop(c);  // 004B43AD pop esi
    return Ret(c);  // 004B43AE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B3D00) { decomp::BroLvl_tunisia_WaitNotifyLoop_4B3D00(ctx); }
DECOMP_FUNC(004B85E0) { decomp::BroLvl_tunisia_RunOn_4B85E0(ctx); }
DECOMP_FUNC(004BB410) { decomp::BroLvl_tunisia__event2_DestroyWall_c_Wait_4BB410(ctx); }
DECOMP_FUNC(004BB510) { decomp::BroLvl_tunisia__event2_DestroyGarage_b_Wait_4BB510(ctx); }
DECOMP_FUNC(004BCFC0) { decomp::BroLvl_tunisia__event5_DestroyRubbleA_Wait_4BCFC0(ctx); }
DECOMP_FUNC(004BD0C0) { decomp::BroLvl_tunisia__event4_DestroySouthBuildingCorner_Wait_4BD0C0(ctx); }
DECOMP_FUNC(004BD1C0) { decomp::BroLvl_tunisia__event4_DestroyWestBuildingDoorway_Wait_4BD1C0(ctx); }
DECOMP_FUNC(004C0A50) { decomp::BroLvl_tunisia_Wait_4C0A50(ctx); }
DECOMP_FUNC(004B4350) { decomp::BroLvl_tunisia_WaitNotifyLoop_4B4350(ctx); }
