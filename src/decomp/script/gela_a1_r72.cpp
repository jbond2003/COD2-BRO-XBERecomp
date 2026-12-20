// script / GELA mission section, agent 1 round 72: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_gela_WaitNotify_5B86E0 (005B86E0): a piece of FUN_005b8660 (+0x80); the texts goal; calls ScrWait_NotifyName
void BroLvl_gela_WaitNotify_5B86E0(X86Context& c) {
    Push(c, 0x83AD18u);  // 005B86E0 push 0x83AD18
    Push(c, c.ecx);  // 005B86E5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 005B86E6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 005B86EA mov eax, esp
    W32(c.eax, c.ecx);  // 005B86EC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005B86F3);  // 005B86EE call 0x0011E750
    c.eax = R32(0x921EBCu);  // 005B86F3 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8A0u);  // 005B86F8 mov ecx, [eax+0x8A0]
    c.esp = c.esp + 0x8u;  // 005B86FE add esp, 0x08
    c.ecx = c.ecx - 1u;  // 005B8701 dec ecx
    W32(c.eax + 0x8A0u, c.ecx);  // 005B8702 mov [eax+0x8A0], ecx
    return Ret(c);  // 005B8708 ret
}

// BroLvl_gela_HanomagBredaMg_WaitFrames_5BAC80 (005BAC80): a piece of BroLvl_gela_HanomagBredaMg (+0x4C0); calls Scr_WaitFrames; no return of its own (runs on or jumps on)
void BroLvl_gela_HanomagBredaMg_WaitFrames_5BAC80(X86Context& c) {
    W32(c.esp + 0x4u, 0x0u);  // 005BAC80 mov dword ptr [esp+0x04], 0x00
    return Jump(c, 0x0011E540);  // 005BAC88 jmp 0x0011E540
}

// BroLvl_gela_DroneGarandFire_Wait_5BE1B0 (005BE1B0): a piece of BroLvl_gela_DroneGarandFire (+0x210); calls Scr_Wait; the script interface's 0x92255C; no return of its own (runs on or jumps on)
void BroLvl_gela_DroneGarandFire_Wait_5BE1B0(X86Context& c) {
    c.eax = R32(0x921EBCu);  // 005BE1B0 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005BE1B5 mov ecx, [eax+0x7F8]
    Push(c, 0x0u);  // 005BE1BB push 0x00
    Push(c, c.ecx);  // 005BE1BD push ecx
    CallAt(c, R32(0x92255Cu), 0x005BE1C4);  // 005BE1BE call [0x0092255C]
    c.edx = R32(c.esp + 0x10u);  // 005BE1C4 mov edx, [esp+0x10]
    Push(c, c.edx);  // 005BE1C8 push edx
    CallAt(c, 0x0011E4F0, 0x005BE1CE);  // 005BE1C9 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005BE1CE mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005BE1D3 mov ecx, [eax+0x7F8]
    c.esp = c.esp + 0xCu;  // 005BE1D9 add esp, 0x0C
    W32(c.esp + 0x8u, 0x1u);  // 005BE1DC mov dword ptr [esp+0x08], 0x01
    W32(c.esp + 0x4u, c.ecx);  // 005BE1E4 mov [esp+0x04], ecx
    return Jump(c, R32(0x92255Cu));  // 005BE1E8 jmp [0x0092255C]
}

// BroLvl_gela_WaitNotify_5BE370 (005BE370): a piece of FUN_005be2c0 (+0xB0); the texts stop c47s; calls ScrWait_NotifyName; the script interface's 0x922540; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitNotify_5BE370(X86Context& c) {
    c.eax = R32(0x921EBCu);  // 005BE370 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BE377 jz 0x005BE37E
        c.eax = c.eax + 0x4u;  // 005BE379 add eax, 0x04
        goto loc_005BE380;  // 005BE37C jmp 0x005BE380
    }
    c.eax = 0u;  // 005BE37E xor eax, eax
loc_005BE380:
    c.eax = R32(c.eax);  // 005BE380 mov eax, [eax]
    Push(c, 0x808D10u);  // 005BE382 push 0x808D10
    Push(c, c.ecx);  // 005BE387 push ecx
    c.ecx = c.esp;  // 005BE388 mov ecx, esp
    W32(c.ecx, c.eax);  // 005BE38A mov [ecx], eax
    CallAt(c, 0x0011E750, 0x005BE391);  // 005BE38C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005BE391 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 005BE394 jmp [0x00922540]
}

// BroLvl_gela_Event1MinesLines_Wait_5BED60 (005BED60): a piece of BroLvl_gela_Event1MinesLines (+0x460); calls Scr_Wait; the script interface's 0x9221A4
void BroLvl_gela_Event1MinesLines_Wait_5BED60(X86Context& c) {
    Push(c, 0x41A00000u);  // 005BED60 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x005BED6A);  // 005BED65 call 0x0011E4F0
    c.eax = R32(c.esp + 0x8u);  // 005BED6A mov eax, [esp+0x08]
    Push(c, 0xE2A210CFu);  // 005BED6E push 0xE2A210CF
    Push(c, c.eax);  // 005BED73 push eax
    CallAt(c, R32(0x9221A4u), 0x005BED7A);  // 005BED74 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 005BED7A add esp, 0x0C
    return Ret(c);  // 005BED7D ret
}

// BroLvl_gela_Event4BanterLines_RunOn_5BFE20 (005BFE20): a piece of BroLvl_gela_Event4BanterLines (+0x170); the texts trig_evnt04_smoke_end; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff; the script interface's 0x9221F4; no return of its own (runs on or jumps on)
void BroLvl_gela_Event4BanterLines_RunOn_5BFE20(X86Context& c) {
    Push(c, c.ecx);  // 005BFE20 push ecx
    Push(c, c.ecx);  // 005BFE21 push ecx
    c.ecx = c.esp;  // 005BFE22 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005BFE24 mov [esp+0x04], esp
    Push(c, 0x809034u);  // 005BFE28 push 0x809034
    CallAt(c, 0x0011EB50, 0x005BFE32);  // 005BFE2D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005BFE37);  // 005BFE32 call 0x005BD600
    c.esp = c.esp + 0x8u;  // 005BFE37 add esp, 0x08
    return Jump(c, R32(0x9221F4u));  // 005BFE3A jmp [0x009221F4]
}

// BroLvl_gela_Event3PillboxC_2_RunOn_5E4F80 (005E4F80): a piece of BroLvl_gela_Event3PillboxC_2 (+0x180); the texts gela_zone08; calls ScriptString_FromText, BroLvl_gela_WaitOnZone, BroLvl_gela_Event4Start, BroLvl_gela_Event4SmokePosCheck, BroLvl_gela_Event4Smoke; no return of its own (runs on or jumps on)
void BroLvl_gela_Event3PillboxC_2_RunOn_5E4F80(X86Context& c) {
    Push(c, c.ecx);  // 005E4F80 push ecx
    Push(c, c.ecx);  // 005E4F81 push ecx
    c.ecx = c.esp;  // 005E4F82 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005E4F84 mov [esp+0x04], esp
    Push(c, 0x808FC4u);  // 005E4F88 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005E4F92);  // 005E4F8D call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005E4F97);  // 005E4F92 call 0x005BD7B0
    CallAt(c, 0x005E0420, 0x005E4F9C);  // 005E4F97 call 0x005E0420
    CallAt(c, 0x005DADF0, 0x005E4FA1);  // 005E4F9C call 0x005DADF0
    c.esp = c.esp + 0x8u;  // 005E4FA1 add esp, 0x08
    return Jump(c, 0x005CE690);  // 005E4FA4 jmp 0x005CE690
}

// BroLvl_gela_WaitTill_5C0000 (005C0000): calls Scr_WaitTill; the script interface's 0x922540 (the same code as BroLvl_oran_WaitTill_466540, 0x00466540, of ORAN)
void BroLvl_gela_WaitTill_5C0000(X86Context& c) {
    Push(c, c.esi);  // 005C0000 push esi
    c.esi = R32(c.esp + 0x8u);  // 005C0001 mov esi, [esp+0x08]
    c.eax = 0x32304Cu;  // 005C0005 mov eax, 0x32304C
    Push(c, c.eax);  // 005C000A push eax
    Push(c, c.ecx);  // 005C000B push ecx
    c.eax = c.esp;  // 005C000C mov eax, esp
    W32(c.eax, c.esi);  // 005C000E mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C0015);  // 005C0010 call 0x0011E570
    Push(c, c.esi);  // 005C0015 push esi
    CallAt(c, R32(0x922540u), 0x005C001C);  // 005C0016 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 005C001C add esp, 0x0C
    c.esi = Pop(c);  // 005C001F pop esi
    return Ret(c);  // 005C0020 ret
}

// BroLvl_gela_WaitTill_5C0AE0 (005C0AE0): calls Scr_WaitTill; the script interface's 0x922540 (the same code as BroLvl_oran_WaitTill_466540, 0x00466540, of ORAN)
void BroLvl_gela_WaitTill_5C0AE0(X86Context& c) {
    Push(c, c.esi);  // 005C0AE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 005C0AE1 mov esi, [esp+0x08]
    c.eax = 0x485DE552u;  // 005C0AE5 mov eax, 0x485DE552
    Push(c, c.eax);  // 005C0AEA push eax
    Push(c, c.ecx);  // 005C0AEB push ecx
    c.eax = c.esp;  // 005C0AEC mov eax, esp
    W32(c.eax, c.esi);  // 005C0AEE mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C0AF5);  // 005C0AF0 call 0x0011E570
    Push(c, c.esi);  // 005C0AF5 push esi
    CallAt(c, R32(0x922540u), 0x005C0AFC);  // 005C0AF6 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 005C0AFC add esp, 0x0C
    c.esi = Pop(c);  // 005C0AFF pop esi
    return Ret(c);  // 005C0B00 ret
}

// BroLvl_gela_WaitNotify_5BEF20 (005BEF20): a piece of FUN_005be2c0 (+0xB0); the texts stop c47s; calls ScrWait_NotifyName; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_WaitNotify_5BE370, 0x005BE370, of GELA)
void BroLvl_gela_WaitNotify_5BEF20(X86Context& c) {
    c.eax = R32(0x921EBCu);  // 005BEF20 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BEF27 jz 0x005BEF2E
        c.eax = c.eax + 0x4u;  // 005BEF29 add eax, 0x04
        goto loc_005BEF30;  // 005BEF2C jmp 0x005BEF30
    }
    c.eax = 0u;  // 005BEF2E xor eax, eax
loc_005BEF30:
    c.eax = R32(c.eax);  // 005BEF30 mov eax, [eax]
    Push(c, 0x808DE4u);  // 005BEF32 push 0x808DE4
    Push(c, c.ecx);  // 005BEF37 push ecx
    c.ecx = c.esp;  // 005BEF38 mov ecx, esp
    W32(c.ecx, c.eax);  // 005BEF3A mov [ecx], eax
    CallAt(c, 0x0011E750, 0x005BEF41);  // 005BEF3C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005BEF41 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 005BEF44 jmp [0x00922540]
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B86E0) { decomp::BroLvl_gela_WaitNotify_5B86E0(ctx); }
DECOMP_FUNC(005BAC80) { decomp::BroLvl_gela_HanomagBredaMg_WaitFrames_5BAC80(ctx); }
DECOMP_FUNC(005BE1B0) { decomp::BroLvl_gela_DroneGarandFire_Wait_5BE1B0(ctx); }
DECOMP_FUNC(005BE370) { decomp::BroLvl_gela_WaitNotify_5BE370(ctx); }
DECOMP_FUNC(005BED60) { decomp::BroLvl_gela_Event1MinesLines_Wait_5BED60(ctx); }
DECOMP_FUNC(005BFE20) { decomp::BroLvl_gela_Event4BanterLines_RunOn_5BFE20(ctx); }
DECOMP_FUNC(005E4F80) { decomp::BroLvl_gela_Event3PillboxC_2_RunOn_5E4F80(ctx); }
DECOMP_FUNC(005C0000) { decomp::BroLvl_gela_WaitTill_5C0000(ctx); }
DECOMP_FUNC(005C0AE0) { decomp::BroLvl_gela_WaitTill_5C0AE0(ctx); }
DECOMP_FUNC(005BEF20) { decomp::BroLvl_gela_WaitNotify_5BEF20(ctx); }
