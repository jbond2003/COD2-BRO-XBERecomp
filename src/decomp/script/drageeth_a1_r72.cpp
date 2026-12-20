// script / DRAGEETH mission section, agent 1 round 72: drageeth functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_WaitLoop_7916EE (007916EE): a piece of FUN_00762b10 (+0x24E); calls Scr_Wait; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_buchholz_WaitLoop_762D5E, 0x00762D5E, of BUCHHOLZ)
void BroLvl_drageeth_WaitLoop_7916EE(X86Context& c) {
    c.edi = c.edi;  // 007916EE mov edi, edi
loc_007916F0:
    Push(c, 0x0u);  // 007916F0 push 0x00
    CallAt(c, 0x0011E4F0, 0x007916F7);  // 007916F2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007916F7 add esp, 0x04
    goto loc_007916F0;  // 007916FA jmp 0x007916F0
}

// BroLvl_drageeth_WaitLoop_79199C (0079199C): a piece of FUN_00762e20 (+0x14C); calls Scr_Wait; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_buchholz_WaitLoop_762F6C, 0x00762F6C, of BUCHHOLZ)
void BroLvl_drageeth_WaitLoop_79199C(X86Context& c) {
    c.esp = c.esp;  // 0079199C lea esp, [esp]
loc_007919A0:
    Push(c, 0x0u);  // 007919A0 push 0x00
    CallAt(c, 0x0011E4F0, 0x007919A7);  // 007919A2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007919A7 add esp, 0x04
    goto loc_007919A0;  // 007919AA jmp 0x007919A0
}

// BroLvl_kasserine_WaitTill_78FB60_DRAGEETH (0078FB60): calls Scr_WaitTill; the script interface's 0x9221A4 (the same code as BroLvl_kasserine_WaitTill_5344F0, 0x005344F0, of KASSRINE)
void BroLvl_kasserine_WaitTill_78FB60_DRAGEETH(X86Context& c) {
    Push(c, c.esi);  // 0078FB60 push esi
    c.esi = R32(c.esp + 0x8u);  // 0078FB61 mov esi, [esp+0x08]
    c.eax = 0x6730AE8u;  // 0078FB65 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0078FB6A push eax
    Push(c, c.ecx);  // 0078FB6B push ecx
    c.eax = c.esp;  // 0078FB6C mov eax, esp
    W32(c.eax, c.esi);  // 0078FB6E mov [eax], esi
    CallAt(c, 0x0011E570, 0x0078FB75);  // 0078FB70 call 0x0011E570
    Push(c, 0x93412035u);  // 0078FB75 push 0x93412035
    Push(c, c.esi);  // 0078FB7A push esi
    CallAt(c, R32(0x9221A4u), 0x0078FB81);  // 0078FB7B call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0078FB81 add esp, 0x10
    c.esi = Pop(c);  // 0078FB84 pop esi
    return Ret(c);  // 0078FB85 ret
}

// BroLvl_kasserine_WaitTill_78FFA0_DRAGEETH (0078FFA0): calls Scr_WaitTill; the script interface's 0x9221A4 (the same code as BroLvl_kasserine_WaitTill_5344F0, 0x005344F0, of KASSRINE)
void BroLvl_kasserine_WaitTill_78FFA0_DRAGEETH(X86Context& c) {
    Push(c, c.esi);  // 0078FFA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0078FFA1 mov esi, [esp+0x08]
    c.eax = 0x6730AE8u;  // 0078FFA5 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0078FFAA push eax
    Push(c, c.ecx);  // 0078FFAB push ecx
    c.eax = c.esp;  // 0078FFAC mov eax, esp
    W32(c.eax, c.esi);  // 0078FFAE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0078FFB5);  // 0078FFB0 call 0x0011E570
    Push(c, 0x93412035u);  // 0078FFB5 push 0x93412035
    Push(c, c.esi);  // 0078FFBA push esi
    CallAt(c, R32(0x9221A4u), 0x0078FFC1);  // 0078FFBB call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0078FFC1 add esp, 0x10
    c.esi = Pop(c);  // 0078FFC4 pop esi
    return Ret(c);  // 0078FFC5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007916EE) { decomp::BroLvl_drageeth_WaitLoop_7916EE(ctx); }
DECOMP_FUNC(0079199C) { decomp::BroLvl_drageeth_WaitLoop_79199C(ctx); }
DECOMP_FUNC(0078FB60) { decomp::BroLvl_kasserine_WaitTill_78FB60_DRAGEETH(ctx); }
DECOMP_FUNC(0078FFA0) { decomp::BroLvl_kasserine_WaitTill_78FFA0_DRAGEETH(ctx); }
