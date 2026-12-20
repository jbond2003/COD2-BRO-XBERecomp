// script / KASSPASS mission section, agent 1 round 72: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_Wait_4EBED0 (004EBED0): calls Scr_Wait, ScrField_Default_4D917BA7; the script interface's 0x922188
void BroLvl_kasserine_pass_Wait_4EBED0(X86Context& c) {
    Push(c, c.esi);  // 004EBED0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EBED1 mov esi, [esp+0x08]
    Push(c, 0x2F9D0580u);  // 004EBED5 push 0x2F9D0580
    Push(c, c.esi);  // 004EBEDA push esi
    CallAt(c, R32(0x922188u), 0x004EBEE1);  // 004EBEDB call [0x00922188]
    Push(c, 0x40E00000u);  // 004EBEE1 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x004EBEEB);  // 004EBEE6 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004EBEEB add esp, 0x08
    c.eax = c.esp;  // 004EBEEE mov eax, esp
    W32(c.eax, c.esi);  // 004EBEF0 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004EBEF7);  // 004EBEF2 call 0x0012DAB0
    c.esp = c.esp + 0x4u;  // 004EBEF7 add esp, 0x04
    W32(c.eax, 0xFFFFFFFFu);  // 004EBEFA mov dword ptr [eax], 0xFFFFFFFF
    c.esi = Pop(c);  // 004EBF00 pop esi
    return Ret(c);  // 004EBF01 ret
}

// BroLvl_kasserine_pass_Wait_4EBFA0 (004EBFA0): a piece of FUN_004ebf10 (+0x90); calls Scr_Wait; the script interface's 0x922540
void BroLvl_kasserine_pass_Wait_4EBFA0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004EBFA0 mov eax, [esp+0x08]
    Push(c, c.eax);  // 004EBFA4 push eax
    CallAt(c, 0x0011E4F0, 0x004EBFAA);  // 004EBFA5 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x8u);  // 004EBFAA mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EBFAE push ecx
    CallAt(c, R32(0x922540u), 0x004EBFB5);  // 004EBFAF call [0x00922540]
    c.esp = c.esp + 0x8u;  // 004EBFB5 add esp, 0x08
    return Ret(c);  // 004EBFB8 ret
}

// BroLvl_kasserine_pass_WaitNotify_4ED810 (004ED810): the texts reached_end_node; calls ScrWait_NotifyName; the script interface's 0x922540
void BroLvl_kasserine_pass_WaitNotify_4ED810(X86Context& c) {
    Push(c, c.esi);  // 004ED810 push esi
    c.esi = R32(c.esp + 0x8u);  // 004ED811 mov esi, [esp+0x08]
    Push(c, 0x83ABFCu);  // 004ED815 push 0x83ABFC
    Push(c, c.ecx);  // 004ED81A push ecx
    c.eax = c.esp;  // 004ED81B mov eax, esp
    W32(c.eax, c.esi);  // 004ED81D mov [eax], esi
    CallAt(c, 0x0011E750, 0x004ED824);  // 004ED81F call 0x0011E750
    Push(c, c.esi);  // 004ED824 push esi
    CallAt(c, R32(0x922540u), 0x004ED82B);  // 004ED825 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004ED82B add esp, 0x0C
    c.esi = Pop(c);  // 004ED82E pop esi
    return Ret(c);  // 004ED82F ret
}

// BroLvl_kasserine_pass_Wait_4ED850 (004ED850): a piece of FUN_004ed830 (+0x20); calls Scr_Wait; the script interface's 0x922540; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_Wait_4ED850(X86Context& c) {
    Push(c, 0x40A00000u);  // 004ED850 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004ED85A);  // 004ED855 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004ED85A add esp, 0x04
    return Jump(c, R32(0x922540u));  // 004ED85D jmp [0x00922540]
}

// BroLvl_kasserine_pass_Wait_4F1790 (004F1790): a piece of FUN_004f1700 (+0x90); calls Scr_Wait; the script interface's 0x9221EC
void BroLvl_kasserine_pass_Wait_4F1790(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004F1790 mov eax, [esp+0x08]
    Push(c, c.eax);  // 004F1794 push eax
    CallAt(c, R32(0x9221ECu), 0x004F179B);  // 004F1795 call [0x009221EC]
    Push(c, 0x3DCCCCCDu);  // 004F179B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004F17A5);  // 004F17A0 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x14u);  // 004F17A5 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F17A9 push ecx
    CallAt(c, R32(0x9221ECu), 0x004F17B0);  // 004F17AA call [0x009221EC]
    c.esp = c.esp + 0xCu;  // 004F17B0 add esp, 0x0C
    return Ret(c);  // 004F17B3 ret
}

// BroLvl_kasserine_pass_Wait_4F1890 (004F1890): a piece of FUN_004f17c0 (+0xD0); calls Scr_Wait; the script interface's 0x9221EC, 0x9221F4
void BroLvl_kasserine_pass_Wait_4F1890(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 004F1890 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 004F1895 push esi
    c.esi = R32(c.esp + 0xCu);  // 004F1896 mov esi, [esp+0x0C]
    if (c.esi != c.eax) {  // 004F189C jz 0x004F18B6
        Push(c, c.esi);  // 004F189E push esi
        CallAt(c, R32(0x9221ECu), 0x004F18A5);  // 004F189F call [0x009221EC]
        Push(c, 0x0u);  // 004F18A5 push 0x00
        CallAt(c, 0x0011E4F0, 0x004F18AC);  // 004F18A7 call 0x0011E4F0
        Push(c, c.esi);  // 004F18AC push esi
        CallAt(c, R32(0x9221F4u), 0x004F18B3);  // 004F18AD call [0x009221F4]
        c.esp = c.esp + 0xCu;  // 004F18B3 add esp, 0x0C
    }
    c.esi = Pop(c);  // 004F18B6 pop esi
    return Ret(c);  // 004F18B7 ret
}

// BroLvl_kasserine_pass_Wait_4F2350 (004F2350): a piece of FUN_004f2240 (+0x110); calls Scr_Wait; the script interface's 0x9221EC
void BroLvl_kasserine_pass_Wait_4F2350(X86Context& c) {
    Push(c, 0x40800000u);  // 004F2350 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x004F235A);  // 004F2355 call 0x0011E4F0
    c.eax = R32(c.esp + 0xCu);  // 004F235A mov eax, [esp+0x0C]
    Push(c, c.eax);  // 004F235E push eax
    CallAt(c, R32(0x9221ECu), 0x004F2365);  // 004F235F call [0x009221EC]
    c.esp = c.esp + 0x8u;  // 004F2365 add esp, 0x08
    return Ret(c);  // 004F2368 ret
}

// BroLvl_kasserine_pass_HowitzerShell_Wait_4F28D0 (004F28D0): a piece of BroLvl_kasserine_pass_HowitzerShell (+0x2A0); calls Scr_Wait; the script interface's 0x9221A4
void BroLvl_kasserine_pass_HowitzerShell_Wait_4F28D0(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x8u)));  // 004F28D0 cvtsi2ss xmm0, [esp+0x08]
    Push(c, c.ecx);  // 004F28D6 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 004F28D7 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004F28E1);  // 004F28DC call 0x0011E4F0
    c.eax = R32(c.esp + 0x10u);  // 004F28E1 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x8u);  // 004F28E5 mov ecx, [esp+0x08]
    Push(c, c.eax);  // 004F28E9 push eax
    Push(c, c.ecx);  // 004F28EA push ecx
    CallAt(c, R32(0x9221A4u), 0x004F28F1);  // 004F28EB call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004F28F1 add esp, 0x0C
    return Ret(c);  // 004F28F4 ret
}

// BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_4FBF30 (004FBF30): the texts BAN_DEN_KEL_Watchthatf; calls ScriptString_FromText, FUN_004fbb80
void BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_4FBF30(X86Context& c) {
    Push(c, c.ecx);  // 004FBF30 push ecx
    Push(c, c.ecx);  // 004FBF31 push ecx
    c.ecx = c.esp;  // 004FBF32 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004FBF34 mov [esp+0x04], esp
    Push(c, 0x800870u);  // 004FBF38 push 0x800870
    CallAt(c, 0x0011EB50, 0x004FBF42);  // 004FBF3D call 0x0011EB50
    Push(c, c.ecx);  // 004FBF42 push ecx
    c.ecx = R32(0x921DBCu);  // 004FBF43 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004FBF49 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004FBF4F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004FBF51 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 004FBF55 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x004FBF5C);  // 004FBF57 call 0x004FBB80
    c.esp = c.esp + 0xCu;  // 004FBF5C add esp, 0x0C
    return Ret(c);  // 004FBF5F ret
}

// BroLvl_kasserine_pass_RunOn_507A00 (00507A00): a piece of FUN_005078b0 (+0x150); calls FUN_004fb4f0
void BroLvl_kasserine_pass_RunOn_507A00(X86Context& c) {
    Push(c, c.ecx);  // 00507A00 push ecx
    c.eax = c.esp;  // 00507A01 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00507A03 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0xCu);  // 00507A06 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00507A0A push eax
    CallAt(c, 0x004FB4F0, 0x00507A10);  // 00507A0B call 0x004FB4F0
    c.esp = c.esp + 0x8u;  // 00507A10 add esp, 0x08
    return Ret(c);  // 00507A13 ret
}

// BroLvl_kasserine_pass_RunOn_5080A0 (005080A0): a piece of FUN_00507f00 (+0x1A0); calls BroLvl_kasserine_pass_SpawnEvent2Panzers, BroLvl_kasserine_pass_SpawnEvent2Stuarts, BroLvl_kasserine_pass_DestroyMeVehicleDeath, BroLvl_kasserine_pass_Event3TigerDeath, BroLvl_kasserine_pass_SpawnLevelJeep; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_RunOn_5080A0(X86Context& c) {
    Push(c, c.ecx);  // 005080A0 push ecx
    c.eax = c.esp;  // 005080A1 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005080A3 mov byte ptr [eax], 0x00
    CallAt(c, 0x004FC430, 0x005080AB);  // 005080A6 call 0x004FC430
    c.esp = c.esp + 0x4u;  // 005080AB add esp, 0x04
    CallAt(c, 0x004FC750, 0x005080B3);  // 005080AE call 0x004FC750
    CallAt(c, 0x004F4BE0, 0x005080B8);  // 005080B3 call 0x004F4BE0
    CallAt(c, 0x004EECA0, 0x005080BD);  // 005080B8 call 0x004EECA0
    return Jump(c, 0x004FC1D0);  // 005080BD jmp 0x004FC1D0
}

// BroLvl_kasserine_pass_Wait_4F0090_KASSPASS (004F0090): a piece of FUN_004ebf10 (+0x90); calls Scr_Wait; the script interface's 0x922540 (the same code as BroLvl_kasserine_pass_Wait_4EBFA0, 0x004EBFA0, of KASSPASS)
void BroLvl_kasserine_pass_Wait_4F0090_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004F0090 mov eax, [esp+0x08]
    Push(c, c.eax);  // 004F0094 push eax
    CallAt(c, 0x0011E4F0, 0x004F009A);  // 004F0095 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x8u);  // 004F009A mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F009E push ecx
    CallAt(c, R32(0x922540u), 0x004F00A5);  // 004F009F call [0x00922540]
    c.esp = c.esp + 0x8u;  // 004F00A5 add esp, 0x08
    return Ret(c);  // 004F00A8 ret
}

// BroLvl_kasspass_RunOn_5245C0 (005245C0): a piece of FUN_00491240 (+0x120); calls sub_005211B0 (the same code as BroLvl_oran_RunOn_491360, 0x00491360, of ORAN)
void BroLvl_kasspass_RunOn_5245C0(X86Context& c) {
    Push(c, c.ecx);  // 005245C0 push ecx
    c.eax = c.esp;  // 005245C1 mov eax, esp
    Push(c, c.ecx);  // 005245C3 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 005245C4 mov ecx, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 005245C8 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005245CB mov eax, esp
    W32(c.eax, c.ecx);  // 005245CD mov [eax], ecx
    CallAt(c, 0x005211B0, 0x005245D4);  // 005245CF call 0x005211B0
    c.esp = c.esp + 0x8u;  // 005245D4 add esp, 0x08
    return Ret(c);  // 005245D7 ret
}

// BroLvl_kasspass_RunOn_5258C0 (005258C0): a piece of FUN_00491240 (+0x120); calls sub_00522750 (the same code as BroLvl_oran_RunOn_491360, 0x00491360, of ORAN)
void BroLvl_kasspass_RunOn_5258C0(X86Context& c) {
    Push(c, c.ecx);  // 005258C0 push ecx
    c.eax = c.esp;  // 005258C1 mov eax, esp
    Push(c, c.ecx);  // 005258C3 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 005258C4 mov ecx, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 005258C8 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005258CB mov eax, esp
    W32(c.eax, c.ecx);  // 005258CD mov [eax], ecx
    CallAt(c, 0x00522750, 0x005258D4);  // 005258CF call 0x00522750
    c.esp = c.esp + 0x8u;  // 005258D4 add esp, 0x08
    return Ret(c);  // 005258D7 ret
}

// BroLvl_kasspass_WaitTill_4EADB0 (004EADB0): calls Scr_WaitTill; the script interface's 0x922540 (the same code as BroLvl_oran_WaitTill_466540, 0x00466540, of ORAN)
void BroLvl_kasspass_WaitTill_4EADB0(X86Context& c) {
    Push(c, c.esi);  // 004EADB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EADB1 mov esi, [esp+0x08]
    c.eax = 0x75180FFu;  // 004EADB5 mov eax, 0x75180FF
    Push(c, c.eax);  // 004EADBA push eax
    Push(c, c.ecx);  // 004EADBB push ecx
    c.eax = c.esp;  // 004EADBC mov eax, esp
    W32(c.eax, c.esi);  // 004EADBE mov [eax], esi
    CallAt(c, 0x0011E570, 0x004EADC5);  // 004EADC0 call 0x0011E570
    Push(c, c.esi);  // 004EADC5 push esi
    CallAt(c, R32(0x922540u), 0x004EADCC);  // 004EADC6 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004EADCC add esp, 0x0C
    c.esi = Pop(c);  // 004EADCF pop esi
    return Ret(c);  // 004EADD0 ret
}

// BroLvl_kasspass_WaitTill_4EDC10 (004EDC10): calls Scr_WaitTill; the script interface's 0x9228C4 (the same code as BroLvl_oran_WaitTill_466540, 0x00466540, of ORAN)
void BroLvl_kasspass_WaitTill_4EDC10(X86Context& c) {
    Push(c, c.esi);  // 004EDC10 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDC11 mov esi, [esp+0x08]
    c.eax = 0x6730AE8u;  // 004EDC15 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004EDC1A push eax
    Push(c, c.ecx);  // 004EDC1B push ecx
    c.eax = c.esp;  // 004EDC1C mov eax, esp
    W32(c.eax, c.esi);  // 004EDC1E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004EDC25);  // 004EDC20 call 0x0011E570
    Push(c, c.esi);  // 004EDC25 push esi
    CallAt(c, R32(0x9228C4u), 0x004EDC2C);  // 004EDC26 call [0x009228C4]
    c.esp = c.esp + 0xCu;  // 004EDC2C add esp, 0x0C
    c.esi = Pop(c);  // 004EDC2F pop esi
    return Ret(c);  // 004EDC30 ret
}

// BroLvl_kasspass_WaitTill_4EDE80 (004EDE80): calls Scr_WaitTill; the script interface's 0x922540 (the same code as BroLvl_oran_WaitTill_466540, 0x00466540, of ORAN)
void BroLvl_kasspass_WaitTill_4EDE80(X86Context& c) {
    Push(c, c.esi);  // 004EDE80 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDE81 mov esi, [esp+0x08]
    c.eax = 0x485DE552u;  // 004EDE85 mov eax, 0x485DE552
    Push(c, c.eax);  // 004EDE8A push eax
    Push(c, c.ecx);  // 004EDE8B push ecx
    c.eax = c.esp;  // 004EDE8C mov eax, esp
    W32(c.eax, c.esi);  // 004EDE8E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004EDE95);  // 004EDE90 call 0x0011E570
    Push(c, c.esi);  // 004EDE95 push esi
    CallAt(c, R32(0x922540u), 0x004EDE9C);  // 004EDE96 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004EDE9C add esp, 0x0C
    c.esi = Pop(c);  // 004EDE9F pop esi
    return Ret(c);  // 004EDEA0 ret
}

// BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_5035D0_KASSPASS (005035D0): the texts BAN_DEN_KEL_Watchthatf; calls ScriptString_FromText, FUN_004fbb80 (the same code as BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_4FBF30, 0x004FBF30, of KASSPASS)
void BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_5035D0_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 005035D0 push ecx
    Push(c, c.ecx);  // 005035D1 push ecx
    c.ecx = c.esp;  // 005035D2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005035D4 mov [esp+0x04], esp
    Push(c, 0x800EFCu);  // 005035D8 push 0x800EFC
    CallAt(c, 0x0011EB50, 0x005035E2);  // 005035DD call 0x0011EB50
    Push(c, c.ecx);  // 005035E2 push ecx
    c.ecx = R32(0x921DBCu);  // 005035E3 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 005035E9 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 005035EF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005035F1 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 005035F5 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x005035FC);  // 005035F7 call 0x004FBB80
    c.esp = c.esp + 0xCu;  // 005035FC add esp, 0x0C
    return Ret(c);  // 005035FF ret
}

// BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_503C70_KASSPASS (00503C70): the texts BAN_DEN_KEL_Watchthatf; calls ScriptString_FromText, FUN_004fbb80 (the same code as BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_4FBF30, 0x004FBF30, of KASSPASS)
void BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_503C70_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 00503C70 push ecx
    Push(c, c.ecx);  // 00503C71 push ecx
    c.ecx = c.esp;  // 00503C72 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00503C74 mov [esp+0x04], esp
    Push(c, 0x800F9Cu);  // 00503C78 push 0x800F9C
    CallAt(c, 0x0011EB50, 0x00503C82);  // 00503C7D call 0x0011EB50
    Push(c, c.ecx);  // 00503C82 push ecx
    c.ecx = R32(0x921DBCu);  // 00503C83 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00503C89 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00503C8F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00503C91 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00503C95 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x00503C9C);  // 00503C97 call 0x004FBB80
    c.esp = c.esp + 0xCu;  // 00503C9C add esp, 0x0C
    return Ret(c);  // 00503C9F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EBED0) { decomp::BroLvl_kasserine_pass_Wait_4EBED0(ctx); }
DECOMP_FUNC(004EBFA0) { decomp::BroLvl_kasserine_pass_Wait_4EBFA0(ctx); }
DECOMP_FUNC(004ED810) { decomp::BroLvl_kasserine_pass_WaitNotify_4ED810(ctx); }
DECOMP_FUNC(004ED850) { decomp::BroLvl_kasserine_pass_Wait_4ED850(ctx); }
DECOMP_FUNC(004F1790) { decomp::BroLvl_kasserine_pass_Wait_4F1790(ctx); }
DECOMP_FUNC(004F1890) { decomp::BroLvl_kasserine_pass_Wait_4F1890(ctx); }
DECOMP_FUNC(004F2350) { decomp::BroLvl_kasserine_pass_Wait_4F2350(ctx); }
DECOMP_FUNC(004F28D0) { decomp::BroLvl_kasserine_pass_HowitzerShell_Wait_4F28D0(ctx); }
DECOMP_FUNC(004FBF30) { decomp::BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_4FBF30(ctx); }
DECOMP_FUNC(00507A00) { decomp::BroLvl_kasserine_pass_RunOn_507A00(ctx); }
DECOMP_FUNC(005080A0) { decomp::BroLvl_kasserine_pass_RunOn_5080A0(ctx); }
DECOMP_FUNC(004F0090) { decomp::BroLvl_kasserine_pass_Wait_4F0090_KASSPASS(ctx); }
DECOMP_FUNC(005245C0) { decomp::BroLvl_kasspass_RunOn_5245C0(ctx); }
DECOMP_FUNC(005258C0) { decomp::BroLvl_kasspass_RunOn_5258C0(ctx); }
DECOMP_FUNC(004EADB0) { decomp::BroLvl_kasspass_WaitTill_4EADB0(ctx); }
DECOMP_FUNC(004EDC10) { decomp::BroLvl_kasspass_WaitTill_4EDC10(ctx); }
DECOMP_FUNC(004EDE80) { decomp::BroLvl_kasspass_WaitTill_4EDE80(ctx); }
DECOMP_FUNC(005035D0) { decomp::BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_5035D0_KASSPASS(ctx); }
DECOMP_FUNC(00503C70) { decomp::BroLvl_kasserine_pass_kelly_event4_moveup14_RunOn_503C70_KASSPASS(ctx); }
