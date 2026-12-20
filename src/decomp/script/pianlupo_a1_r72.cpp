// script / PIANLUPO mission section, agent 1 round 72: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_piano_lupo_Wait_603DC0 (00603DC0): a piece of FUN_00603ba0 (+0x220); calls Scr_Wait
void BroLvl_piano_lupo_Wait_603DC0(X86Context& c) {
    Push(c, 0x42B40000u);  // 00603DC0 push 0x42B40000
    CallAt(c, 0x0011E4F0, 0x00603DCA);  // 00603DC5 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00603DCA mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00603DCF add esp, 0x04
    W32(c.eax + 0x9B4u, 0x0u);  // 00603DD2 mov dword ptr [eax+0x9B4], 0x00
    return Ret(c);  // 00603DDC ret
}

// BroLvl_piano_lupo_WaitTill_603DE0 (00603DE0): a piece of FUN_00603ba0 (+0x240); calls Scr_WaitTill
void BroLvl_piano_lupo_WaitTill_603DE0(X86Context& c) {
    c.eax = 0x6730AE8u;  // 00603DE0 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00603DE5 push eax
    Push(c, c.ecx);  // 00603DE6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00603DE7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00603DEB mov eax, esp
    W32(c.eax, c.ecx);  // 00603DED mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00603DF4);  // 00603DEF call 0x0011E570
    c.eax = R32(0x921F04u);  // 00603DF4 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 00603DF9 mov ecx, [eax+0x938]
    c.esp = c.esp + 0x8u;  // 00603DFF add esp, 0x08
    c.ecx = c.ecx - 1u;  // 00603E02 dec ecx
    W32(c.eax + 0x938u, c.ecx);  // 00603E03 mov [eax+0x938], ecx
    return Ret(c);  // 00603E09 ret
}

// BroLvl_piano_lupo_WaitNotifyLoop_606FC0 (00606FC0): a piece of FUN_00606e10 (+0x1B0); the texts damage; calls ScrWait_NotifyName; the script interface's 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitNotifyLoop_606FC0(X86Context& c) {
    Push(c, c.esi);  // 00606FC0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00606FC1 mov esi, [esp+0x08]
loc_00606FC5:
    Push(c, 0x836254u);  // 00606FC5 push 0x836254
    Push(c, c.ecx);  // 00606FCA push ecx
    c.eax = c.esp;  // 00606FCB mov eax, esp
    W32(c.eax, c.esi);  // 00606FCD mov [eax], esi
    CallAt(c, 0x0011E750, 0x00606FD4);  // 00606FCF call 0x0011E750
    Push(c, 0x64u);  // 00606FD4 push 0x64
    Push(c, c.esi);  // 00606FD6 push esi
    CallAt(c, R32(0x922B94u), 0x00606FDD);  // 00606FD7 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 00606FDD add esp, 0x10
    goto loc_00606FC5;  // 00606FE0 jmp 0x00606FC5
}

// BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B70 (00608B70): a piece of BroLvl_piano_lupo_GiveDefaultWeapons (+0x110); calls Scr_Wait; a loop
void BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B70(X86Context& c) {
    Push(c, c.esi);  // 00608B70 push esi
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 00608B71 cvttss2si esi, [esp+0x08]
    if (int32_t(c.esi) <= 0) goto loc_00608B90;  // 00608B79 jle 0x00608B90
    goto loc_00608B80;  // 00608B7B jmp 0x00608B80
loc_00608B80:
    Push(c, 0x3F800000u);  // 00608B80 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00608B8A);  // 00608B85 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00608B8A add esp, 0x04
    c.esi = c.esi - 1u;  // 00608B8D dec esi
    if (c.esi != 0) goto loc_00608B80;  // 00608B8E jnz 0x00608B80
loc_00608B90:
    c.esi = Pop(c);  // 00608B90 pop esi
    return Ret(c);  // 00608B91 ret
}

// BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B7D (00608B7D): a piece of BroLvl_piano_lupo_GiveDefaultWeapons (+0x11D); calls Scr_Wait; a loop
void BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B7D(X86Context& c) {
    c.ecx = c.ecx;  // 00608B7D lea ecx, [ecx]
loc_00608B80:
    Push(c, 0x3F800000u);  // 00608B80 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00608B8A);  // 00608B85 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00608B8A add esp, 0x04
    c.esi = c.esi - 1u;  // 00608B8D dec esi
    if (c.esi != 0) goto loc_00608B80;  // 00608B8E jnz 0x00608B80
    c.esi = Pop(c);  // 00608B90 pop esi
    return Ret(c);  // 00608B91 ret
}

// BroLvl_piano_lupo_WaitTillLoop_60ADED (0060ADED): a piece of FUN_0060ade0 (+0xD); calls Scr_WaitTill; the script interface's 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_60ADED(X86Context& c) {
    c.ecx = c.ecx;  // 0060ADED lea ecx, [ecx]
loc_0060ADF0:
    Push(c, c.edi);  // 0060ADF0 push edi
    Push(c, c.ecx);  // 0060ADF1 push ecx
    c.eax = c.esp;  // 0060ADF2 mov eax, esp
    W32(c.eax, c.esi);  // 0060ADF4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060ADFB);  // 0060ADF6 call 0x0011E570
    Push(c, 0x493E0u);  // 0060ADFB push 0x493E0
    Push(c, c.esi);  // 0060AE00 push esi
    CallAt(c, R32(0x922B94u), 0x0060AE07);  // 0060AE01 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 0060AE07 add esp, 0x10
    goto loc_0060ADF0;  // 0060AE0A jmp 0x0060ADF0
}

// BroLvl_piano_lupo_WaitNotify_60C870 (0060C870): a piece of FUN_0060c5b0 (+0x2C0); the texts goal; calls ScrWait_NotifyName
void BroLvl_piano_lupo_WaitNotify_60C870(X86Context& c) {
    Push(c, 0x83AD18u);  // 0060C870 push 0x83AD18
    Push(c, c.ecx);  // 0060C875 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0060C876 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0060C87A mov eax, esp
    W32(c.eax, c.ecx);  // 0060C87C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060C883);  // 0060C87E call 0x0011E750
    c.eax = R32(0x921F04u);  // 0060C883 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 0060C888 mov ecx, [eax+0x938]
    c.esp = c.esp + 0x8u;  // 0060C88E add esp, 0x08
    c.ecx = c.ecx - 1u;  // 0060C891 dec ecx
    W32(c.eax + 0x938u, c.ecx);  // 0060C892 mov [eax+0x938], ecx
    return Ret(c);  // 0060C898 ret
}

// BroLvl_piano_lupo_WaitNotify_60C8A0 (0060C8A0): a piece of FUN_0060c5b0 (+0x2F0); the texts goal; calls ScrWait_NotifyName
void BroLvl_piano_lupo_WaitNotify_60C8A0(X86Context& c) {
    Push(c, 0x83AD18u);  // 0060C8A0 push 0x83AD18
    Push(c, c.ecx);  // 0060C8A5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0060C8A6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0060C8AA mov eax, esp
    W32(c.eax, c.ecx);  // 0060C8AC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060C8B3);  // 0060C8AE call 0x0011E750
    c.eax = R32(0x921F04u);  // 0060C8B3 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x93Cu);  // 0060C8B8 mov ecx, [eax+0x93C]
    c.esp = c.esp + 0x8u;  // 0060C8BE add esp, 0x08
    c.ecx = c.ecx - 1u;  // 0060C8C1 dec ecx
    W32(c.eax + 0x93Cu, c.ecx);  // 0060C8C2 mov [eax+0x93C], ecx
    return Ret(c);  // 0060C8C8 ret
}

// BroLvl_piano_lupo_RadioBinocularsNotetracks_Wait_60DC80 (0060DC80): a piece of BroLvl_piano_lupo_RadioBinocularsNotetracks (+0x250); calls Scr_Wait; the script interface's 0x922820
void BroLvl_piano_lupo_RadioBinocularsNotetracks_Wait_60DC80(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0060DC80 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0060DC84 push eax
    CallAt(c, 0x0011E4F0, 0x0060DC8A);  // 0060DC85 call 0x0011E4F0
    c.ecx = R32(c.esp + 0xCu);  // 0060DC8A mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0060DC8E mov edx, [esp+0x08]
    Push(c, c.ecx);  // 0060DC92 push ecx
    Push(c, c.edx);  // 0060DC93 push edx
    CallAt(c, R32(0x922820u), 0x0060DC9A);  // 0060DC94 call [0x00922820]
    c.esp = c.esp + 0xCu;  // 0060DC9A add esp, 0x0C
    return Ret(c);  // 0060DC9D ret
}

// BroLvl_piano_lupo_WaitLoop_60F37D (0060F37D): a piece of FUN_0060f2d0 (+0xAD); calls Scr_Wait; the script interface's 0x92272C, 0x922584; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitLoop_60F37D(X86Context& c) {
    c.ecx = c.ecx;  // 0060F37D lea ecx, [ecx]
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

// BroLvl_piano_lupo_WaitFrames_611E20 (00611E20): a piece of FUN_00611d30 (+0xF0); calls Scr_WaitFrames; the script interface's 0x922214
void BroLvl_piano_lupo_WaitFrames_611E20(X86Context& c) {
    Push(c, 0x0u);  // 00611E20 push 0x00
    CallAt(c, 0x0011E540, 0x00611E27);  // 00611E22 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00611E27 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x95Cu);  // 00611E2C mov ecx, [eax+0x95C]
    Push(c, c.ecx);  // 00611E32 push ecx
    CallAt(c, R32(0x922214u), 0x00611E39);  // 00611E33 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00611E39 add esp, 0x08
    return Ret(c);  // 00611E3C ret
}

// BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616379 (00616379): a piece of BroLvl_piano_lupo_Event8BunkerGoals (+0x249); calls Scr_Wait; a loop
void BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616379(X86Context& c) {
    c.esp = c.esp;  // 00616379 lea esp, [esp]
loc_00616380:
    Push(c, 0x3DCCCCCDu);  // 00616380 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061638A);  // 00616385 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0061638A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x93Cu);  // 00616390 mov eax, [ecx+0x93C]
    c.esp = c.esp + 0x4u;  // 00616396 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00616380;  // 0061639B jnle 0x00616380
    c.ecx = R32(c.esp + 0x18u);  // 0061639D mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006163A1 pop edi
    W32(c.fs_base, c.ecx);  // 006163A2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006163A9 pop esi
    c.esp = c.esp + 0x1Cu;  // 006163AA add esp, 0x1C
    return Ret(c);  // 006163AD ret
}

// BroLvl_piano_lupo_WaitLoop_620D7D (00620D7D): a piece of FUN_00620d20 (+0x5D); calls Scr_Wait; the script interface's 0x922DF4; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitLoop_620D7D(X86Context& c) {
    c.ecx = c.ecx;  // 00620D7D lea ecx, [ecx]
loc_00620D80:
    Push(c, 0x40800000u);  // 00620D80 push 0x40800000
    Push(c, c.esi);  // 00620D85 push esi
    CallAt(c, R32(0x922DF4u), 0x00620D8C);  // 00620D86 call [0x00922DF4]
    Push(c, 0x3F000000u);  // 00620D8C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00620D96);  // 00620D91 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00620D96 add esp, 0x0C
    goto loc_00620D80;  // 00620D99 jmp 0x00620D80
}

// BroLvl_piano_lupo_RunOn_627000 (00627000): a piece of FUN_00626f50 (+0xB0); calls ScriptString_Copy, FUN_00626dd0
void BroLvl_piano_lupo_RunOn_627000(X86Context& c) {
    W32(c.esp + 0x10u, c.esp);  // 00627000 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 00627004 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0062700E);  // 00627009 call 0x0011D5E0
    c.eax = R32(c.esp + 0x1Cu);  // 0062700E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00627012 push eax
    Push(c, c.ecx);  // 00627013 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00627014 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00627018 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0062701A mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0062701E mov [eax], ecx
    CallAt(c, 0x00626DD0, 0x00627025);  // 00627020 call 0x00626DD0
    c.esp = c.esp + 0x1Cu;  // 00627025 add esp, 0x1C
    return Ret(c);  // 00627028 ret
}

// BroLvl_pianlupo_WaitFramesLoop_608390 (00608390): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_pianlupo_WaitFramesLoop_608390(X86Context& c) {
loc_00608390:
    Push(c, 0x0u);  // 00608390 push 0x00
    CallAt(c, 0x0011E540, 0x00608397);  // 00608392 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00608397 add esp, 0x04
    goto loc_00608390;  // 0060839A jmp 0x00608390
}

// BroLvl_pianlupo_WaitFramesLoop_608D30 (00608D30): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_pianlupo_WaitFramesLoop_608D30(X86Context& c) {
loc_00608D30:
    Push(c, 0x0u);  // 00608D30 push 0x00
    CallAt(c, 0x0011E540, 0x00608D37);  // 00608D32 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00608D37 add esp, 0x04
    goto loc_00608D30;  // 00608D3A jmp 0x00608D30
}

// BroLvl_kasserine_pass_Wait_608450_PIANLUPO (00608450): a piece of FUN_004ed830 (+0x20); calls Scr_Wait; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_pass_Wait_4ED850, 0x004ED850, of KASSPASS)
void BroLvl_kasserine_pass_Wait_608450_PIANLUPO(X86Context& c) {
    Push(c, 0x40000000u);  // 00608450 push 0x40000000
    CallAt(c, 0x0011E4B0, 0x0060845A);  // 00608455 call 0x0011E4B0
    c.esp = c.esp + 0x4u;  // 0060845A add esp, 0x04
    return Jump(c, R32(0x922540u));  // 0060845D jmp [0x00922540]
}

// BroLvl_liberator_Wait_60DCA0_PIANLUPO (0060DCA0): a piece of FUN_00569550 (+0x1C0); calls Scr_Wait; the script interface's 0x922364; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_Wait_569710, 0x00569710, of LIBEATOR)
void BroLvl_liberator_Wait_60DCA0_PIANLUPO(X86Context& c) {
    Push(c, 0xFD76D599u);  // 0060DCA0 push 0xFD76D599
    CallAt(c, R32(0x922364u), 0x0060DCAB);  // 0060DCA5 call [0x00922364]
    Push(c, 0x40A00000u);  // 0060DCAB push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0060DCB5);  // 0060DCB0 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0060DCB5 add esp, 0x08
    W32(c.esp + 0x4u, 0xAEDAB30Du);  // 0060DCB8 mov dword ptr [esp+0x04], 0xAEDAB30D
    return Jump(c, R32(0x922364u));  // 0060DCC0 jmp [0x00922364]
}

// BroLvl_piano_lupo_WaitLoop_60F5BD_PIANLUPO (0060F5BD): a piece of FUN_0060f2d0 (+0xAD); calls Scr_Wait; the script interface's 0x92272C, 0x922584; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_piano_lupo_WaitLoop_60F37D, 0x0060F37D, of PIANLUPO)
void BroLvl_piano_lupo_WaitLoop_60F5BD_PIANLUPO(X86Context& c) {
    c.ecx = c.ecx;  // 0060F5BD lea ecx, [ecx]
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

// BroLvl_pianlupo_HandleSkipto_WaitTill_607BE0 (00607BE0): a piece of BroLvl_tunisia_HandleSkipto (+0x110); calls Scr_WaitTill; the script interface's 0x9221F4 (the same code as BroLvl_tunisia_HandleSkipto_WaitTill_4B4760, 0x004B4760, of TUNISIA)
void BroLvl_pianlupo_HandleSkipto_WaitTill_607BE0(X86Context& c) {
    c.eax = 0xCA3285D2u;  // 00607BE0 mov eax, 0xCA3285D2
    Push(c, c.eax);  // 00607BE5 push eax
    Push(c, c.ecx);  // 00607BE6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00607BE7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00607BEB mov eax, esp
    W32(c.eax, c.ecx);  // 00607BED mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00607BF4);  // 00607BEF call 0x0011E570
    c.edx = R32(c.esp + 0x10u);  // 00607BF4 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00607BF8 push edx
    CallAt(c, R32(0x9221F4u), 0x00607BFF);  // 00607BF9 call [0x009221F4]
    c.esp = c.esp + 0xCu;  // 00607BFF add esp, 0x0C
    return Ret(c);  // 00607C02 ret
}

// BroLvl_kasserine_pass_WaitNotify_60AF70_PIANLUPO (0060AF70): the texts reached_end_node; calls ScrWait_NotifyName; the script interface's 0x922540 (the same code as BroLvl_kasserine_pass_WaitNotify_4ED810, 0x004ED810, of KASSPASS)
void BroLvl_kasserine_pass_WaitNotify_60AF70_PIANLUPO(X86Context& c) {
    Push(c, c.esi);  // 0060AF70 push esi
    c.esi = R32(c.esp + 0x8u);  // 0060AF71 mov esi, [esp+0x08]
    Push(c, 0x83AD18u);  // 0060AF75 push 0x83AD18
    Push(c, c.ecx);  // 0060AF7A push ecx
    c.eax = c.esp;  // 0060AF7B mov eax, esp
    W32(c.eax, c.esi);  // 0060AF7D mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060AF84);  // 0060AF7F call 0x0011E750
    Push(c, c.esi);  // 0060AF84 push esi
    CallAt(c, R32(0x922540u), 0x0060AF8B);  // 0060AF85 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0060AF8B add esp, 0x0C
    c.esi = Pop(c);  // 0060AF8E pop esi
    return Ret(c);  // 0060AF8F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00603DC0) { decomp::BroLvl_piano_lupo_Wait_603DC0(ctx); }
DECOMP_FUNC(00603DE0) { decomp::BroLvl_piano_lupo_WaitTill_603DE0(ctx); }
DECOMP_FUNC(00606FC0) { decomp::BroLvl_piano_lupo_WaitNotifyLoop_606FC0(ctx); }
DECOMP_FUNC(00608B70) { decomp::BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B70(ctx); }
DECOMP_FUNC(00608B7D) { decomp::BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B7D(ctx); }
DECOMP_FUNC(0060ADED) { decomp::BroLvl_piano_lupo_WaitTillLoop_60ADED(ctx); }
DECOMP_FUNC(0060C870) { decomp::BroLvl_piano_lupo_WaitNotify_60C870(ctx); }
DECOMP_FUNC(0060C8A0) { decomp::BroLvl_piano_lupo_WaitNotify_60C8A0(ctx); }
DECOMP_FUNC(0060DC80) { decomp::BroLvl_piano_lupo_RadioBinocularsNotetracks_Wait_60DC80(ctx); }
DECOMP_FUNC(0060F37D) { decomp::BroLvl_piano_lupo_WaitLoop_60F37D(ctx); }
DECOMP_FUNC(00611E20) { decomp::BroLvl_piano_lupo_WaitFrames_611E20(ctx); }
DECOMP_FUNC(00616379) { decomp::BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616379(ctx); }
DECOMP_FUNC(00620D7D) { decomp::BroLvl_piano_lupo_WaitLoop_620D7D(ctx); }
DECOMP_FUNC(00627000) { decomp::BroLvl_piano_lupo_RunOn_627000(ctx); }
DECOMP_FUNC(00608390) { decomp::BroLvl_pianlupo_WaitFramesLoop_608390(ctx); }
DECOMP_FUNC(00608D30) { decomp::BroLvl_pianlupo_WaitFramesLoop_608D30(ctx); }
DECOMP_FUNC(00608450) { decomp::BroLvl_kasserine_pass_Wait_608450_PIANLUPO(ctx); }
DECOMP_FUNC(0060DCA0) { decomp::BroLvl_liberator_Wait_60DCA0_PIANLUPO(ctx); }
DECOMP_FUNC(0060F5BD) { decomp::BroLvl_piano_lupo_WaitLoop_60F5BD_PIANLUPO(ctx); }
DECOMP_FUNC(00607BE0) { decomp::BroLvl_pianlupo_HandleSkipto_WaitTill_607BE0(ctx); }
DECOMP_FUNC(0060AF70) { decomp::BroLvl_kasserine_pass_WaitNotify_60AF70_PIANLUPO(ctx); }
