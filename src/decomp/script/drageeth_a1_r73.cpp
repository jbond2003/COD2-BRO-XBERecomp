// script / DRAGEETH mission section, agent 1 round 73: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_WaitTill_78F9C0 (0078F9C0): a piece of FUN_0078f920 (+0xA0); calls Scr_WaitTill; the script interface's 0x92268C
void BroLvl_drageeth_WaitTill_78F9C0(X86Context& c) {
    c.eax = 0x32304Cu;  // 0078F9C0 mov eax, 0x32304C
    Push(c, c.eax);  // 0078F9C5 push eax
    Push(c, c.ecx);  // 0078F9C6 push ecx
    c.ecx = R32(0x9220D8u);  // 0078F9C7 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0078F9CD mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0078F9D3 mov eax, esp
    W32(c.eax, c.edx);  // 0078F9D5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0078F9DC);  // 0078F9D7 call 0x0011E570
    c.eax = R32(0x9220ECu);  // 0078F9DC mov eax, [0x009220EC]
    c.ecx = R32(0x9220D8u);  // 0078F9E1 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 0078F9E7 mov edx, [ecx+0x840]
    Push(c, c.eax);  // 0078F9ED push eax
    Push(c, c.edx);  // 0078F9EE push edx
    CallAt(c, R32(0x92268Cu), 0x0078F9F5);  // 0078F9EF call [0x0092268C]
    c.eax = R32(0x9220ECu);  // 0078F9F5 mov eax, [0x009220EC]
    c.ecx = R32(0x9220D8u);  // 0078F9FA mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8D4u);  // 0078FA00 mov edx, [ecx+0x8D4]
    Push(c, c.eax);  // 0078FA06 push eax
    Push(c, c.edx);  // 0078FA07 push edx
    CallAt(c, R32(0x92268Cu), 0x0078FA0E);  // 0078FA08 call [0x0092268C]
    c.eax = R32(0x9220ECu);  // 0078FA0E mov eax, [0x009220EC]
    c.ecx = R32(0x9220D8u);  // 0078FA13 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0078FA19 mov edx, [ecx+0x914]
    Push(c, c.eax);  // 0078FA1F push eax
    Push(c, c.edx);  // 0078FA20 push edx
    CallAt(c, R32(0x92268Cu), 0x0078FA27);  // 0078FA21 call [0x0092268C]
    c.esp = c.esp + 0x20u;  // 0078FA27 add esp, 0x20
    return Ret(c);  // 0078FA2A ret
}

// BroLvl_drageeth_RunOn_792BA0 (00792BA0): a piece of FUN_007929c0 (+0x1E0); the texts BG_Drag_Snow2; calls ScriptString_FromText, FUN_00792070
void BroLvl_drageeth_RunOn_792BA0(X86Context& c) {
    Push(c, c.ecx);  // 00792BA0 push ecx
    c.eax = R32(0x9220D8u);  // 00792BA1 mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x890u);  // 00792BA6 mov edx, [eax+0x890]
    c.ecx = 0x4u;  // 00792BAC mov ecx, 0x04
    if (c.edx != c.ecx) {  // 00792BB3 jz 0x00792BD4
        Push(c, c.ecx);  // 00792BB5 push ecx
        W32(c.eax + 0x890u, c.ecx);  // 00792BB6 mov [eax+0x890], ecx
        c.ecx = c.esp;  // 00792BBC mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 00792BBE mov [esp+0x04], esp
        Push(c, 0x8224D0u);  // 00792BC2 push 0x8224D0
        CallAt(c, 0x0011EB50, 0x00792BCC);  // 00792BC7 call 0x0011EB50
        CallAt(c, 0x00792070, 0x00792BD1);  // 00792BCC call 0x00792070
        c.esp = c.esp + 0x4u;  // 00792BD1 add esp, 0x04
    }
    c.ecx = Pop(c);  // 00792BD4 pop ecx
    return Ret(c);  // 00792BD5 ret
}

// BroLvl_drageeth_teeth_16_SecondBunkerDoor_RunOn_7965F0 (007965F0): the texts dragons_teeth_16::SecondBunkerDoor, bunker2_door; calls Scr_HashName, ScriptString_FromText, FUN_007950b0; the script interface's 0x9221C0
void BroLvl_drageeth_teeth_16_SecondBunkerDoor_RunOn_7965F0(X86Context& c) {
    Push(c, c.ecx);  // 007965F0 push ecx
    c.eax = c.esp;  // 007965F1 lea eax, [esp]
    Push(c, 0x8226F0u);  // 007965F4 push 0x8226F0
    Push(c, c.eax);  // 007965F9 push eax
    CallAt(c, 0x0011D890, 0x007965FF);  // 007965FA call 0x0011D890
    c.eax = R32(c.eax);  // 007965FF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 00796601 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 00796605 push eax
    Push(c, 0xE2A210CFu);  // 00796606 push 0xE2A210CF
    Push(c, c.ecx);  // 0079660B push ecx
    CallAt(c, R32(0x9221C0u), 0x00796612);  // 0079660C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 00796612 add esp, 0x10
    W32(c.esp + 0x4u, c.esp);  // 00796615 mov [esp+0x04], esp
    c.eax = c.esp;  // 00796619 mov eax, esp
    Push(c, c.ecx);  // 0079661B push ecx
    c.ecx = c.esp;  // 0079661C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079661E mov [esp+0x08], esp
    Push(c, 0x8226E0u);  // 00796622 push 0x8226E0
    W32(c.eax, 0x1u);  // 00796627 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00796632);  // 0079662D call 0x0011EB50
    CallAt(c, 0x007950B0, 0x00796637);  // 00796632 call 0x007950B0
    c.esp = c.esp + 0xCu;  // 00796637 add esp, 0x0C
    return Ret(c);  // 0079663A ret
}

// BroLvl_drageeth_WaitLoop_791760 (00791760): a piece of FUN_00762b10 (+0x2C0); calls Scr_Wait; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_buchholz_WaitLoop_762DD0, 0x00762DD0, of BUCHHOLZ)
void BroLvl_drageeth_WaitLoop_791760(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00791760 mov eax, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00791764 push 0x6730AE8
    Push(c, c.eax);  // 00791769 push eax
    CallAt(c, R32(0x922188u), 0x00791770);  // 0079176A call [0x00922188]
    c.ecx = R32(c.esp + 0x20u);  // 00791770 mov ecx, [esp+0x20]
    c.eax = R32(0x922EB4u);  // 00791774 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00791779 add esp, 0x08
    if (c.ecx == c.eax) goto loc_007917A0;  // 0079177E jz 0x007917A0
    c.eax = R32(0x9220D8u);  // 00791780 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00791787 jz 0x0079178E
        c.eax = c.eax + 0x4u;  // 00791789 add eax, 0x04
        goto loc_00791790;  // 0079178C jmp 0x00791790
    }
    c.eax = 0u;  // 0079178E xor eax, eax
loc_00791790:
    c.eax = R32(c.eax);  // 00791790 mov eax, [eax]
    Push(c, c.ecx);  // 00791792 push ecx
    Push(c, c.eax);  // 00791793 push eax
    CallAt(c, R32(0x922188u), 0x0079179A);  // 00791794 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0079179A add esp, 0x08
    c.ecx = c.ecx;  // 0079179D lea ecx, [ecx]
loc_007917A0:
    Push(c, 0x0u);  // 007917A0 push 0x00
    CallAt(c, 0x0011E4F0, 0x007917A7);  // 007917A2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007917A7 add esp, 0x04
    goto loc_007917A0;  // 007917AA jmp 0x007917A0
}

// BroLvl_drageeth_BroScr_SetWheelSmokeFxCall_DRAGEETH_2_RunOnLoop_7A2CBD (007A2CBD): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x23BD); the texts end; calls Scr_WaitTillOutputStr_ORAN, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD, 0x004DBDFD, of TUNISIA)
void BroLvl_drageeth_BroScr_SetWheelSmokeFxCall_DRAGEETH_2_RunOnLoop_7A2CBD(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.ecx = c.ecx;  // 007A2CBD lea ecx, [ecx]
loc_007A2CC0:
    c.edx = c.esp + 0xCu;  // 007A2CC0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007A2CC4 push edx
    Push(c, c.edi);  // 007A2CC5 push edi
    Push(c, c.ecx);  // 007A2CC6 push ecx
    c.eax = c.esp;  // 007A2CC7 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 007A2CC9 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 007A2CCD mov [eax], esi
    CallAt(c, 0x004B14F0, 0x007A2CD4);  // 007A2CCF call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 007A2CD4 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 007A2CD8 push 0x832B28
    Push(c, c.eax);  // 007A2CDD push eax
    CallAt(c, 0x0011D7C0, 0x007A2CE3);  // 007A2CDE call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 007A2CE3 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_007A2CC0;  // 007A2CE8 jz 0x007A2CC0
    Push(c, 0x6EE43305u);  // 007A2CEA push 0x6EE43305
    Push(c, c.ebx);  // 007A2CEF push ebx
    CallAt(c, R32(0x9221A4u), 0x007A2CF6);  // 007A2CF0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007A2CF6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007A2CF9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 007A2CFD mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A2D0A);  // 007A2D05 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 007A2D0A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 007A2D0E pop edi
    c.esi = Pop(c);  // 007A2D0F pop esi
    W32(c.fs_base, c.ecx);  // 007A2D10 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A2D17 pop ebx
    c.esp = c.esp + 0x44u;  // 007A2D18 add esp, 0x44
    return Ret(c);  // 007A2D1B ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_drageeth_WaitLoop_791700 (00791700): a piece of FUN_00762b10 (+0x260); calls Scr_Wait; the script interface's 0x9221A4, 0x922188; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_buchholz_WaitLoop_762D70, 0x00762D70, of BUCHHOLZ)
void BroLvl_drageeth_WaitLoop_791700(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00791700 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 00791705 push esi
    c.esi = R32(c.esp + 0x24u);  // 00791706 mov esi, [esp+0x24]
    if (c.esi == c.eax) goto loc_00791748;  // 0079170C jz 0x00791748
    c.eax = R32(0x9220D8u);  // 0079170E mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00791715 jz 0x0079171C
        c.eax = c.eax + 0x4u;  // 00791717 add eax, 0x04
        goto loc_0079171E;  // 0079171A jmp 0x0079171E
    }
    c.eax = 0u;  // 0079171C xor eax, eax
loc_0079171E:
    c.eax = R32(c.eax);  // 0079171E mov eax, [eax]
    Push(c, c.esi);  // 00791720 push esi
    Push(c, c.eax);  // 00791721 push eax
    CallAt(c, R32(0x9221A4u), 0x00791728);  // 00791722 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 00791728 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079172D add esp, 0x08
    if (c.eax != 0) {  // 00791732 jz 0x00791739
        c.eax = c.eax + 0x4u;  // 00791734 add eax, 0x04
        goto loc_0079173B;  // 00791737 jmp 0x0079173B
    }
    c.eax = 0u;  // 00791739 xor eax, eax
loc_0079173B:
    c.eax = R32(c.eax);  // 0079173B mov eax, [eax]
    Push(c, c.esi);  // 0079173D push esi
    Push(c, c.eax);  // 0079173E push eax
    CallAt(c, R32(0x922188u), 0x00791745);  // 0079173F call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00791745 add esp, 0x08
loc_00791748:
    Push(c, 0x0u);  // 00791748 push 0x00
    CallAt(c, 0x0011E4F0, 0x0079174F);  // 0079174A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0079174F add esp, 0x04
    goto loc_00791748;  // 00791752 jmp 0x00791748
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0078F9C0) { decomp::BroLvl_drageeth_WaitTill_78F9C0(ctx); }
DECOMP_FUNC(00792BA0) { decomp::BroLvl_drageeth_RunOn_792BA0(ctx); }
DECOMP_FUNC(007965F0) { decomp::BroLvl_drageeth_teeth_16_SecondBunkerDoor_RunOn_7965F0(ctx); }
DECOMP_FUNC(00791760) { decomp::BroLvl_drageeth_WaitLoop_791760(ctx); }
DECOMP_FUNC(007A2CBD) { decomp::BroLvl_drageeth_BroScr_SetWheelSmokeFxCall_DRAGEETH_2_RunOnLoop_7A2CBD(ctx); }
DECOMP_FUNC(00791700) { decomp::BroLvl_drageeth_WaitLoop_791700(ctx); }
