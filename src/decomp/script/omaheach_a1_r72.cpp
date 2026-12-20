// script / OMAHEACH mission section, agent 1 round 72: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaha_beach_WaitLoop_69C119 (0069C119): a piece of FUN_0069c070 (+0xA9); the texts player would be killed now!; calls Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR; a loop
void BroLvl_omaha_beach_WaitLoop_69C119(X86Context& c) {
    c.esp = c.esp;  // 0069C119 lea esp, [esp]
loc_0069C120:
    Push(c, 0x3F800000u);  // 0069C120 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069C12A);  // 0069C125 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0069C12A add esp, 0x04
    c.esi = c.esi - 1u;  // 0069C12D dec esi
    if (c.esi != 0) goto loc_0069C120;  // 0069C12E jnz 0x0069C120
    Push(c, 0x816750u);  // 0069C130 push 0x816750
    CallAt(c, 0x005B45B0, 0x0069C13A);  // 0069C135 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 0069C13A mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 0069C13F add esp, 0x04
    W32(c.eax + 0xA30u, 0x1u);  // 0069C142 mov dword ptr [eax+0xA30], 0x01
    c.esi = Pop(c);  // 0069C14C pop esi
    return Ret(c);  // 0069C14D ret
}

// BroLvl_kasserine_pass_Wait_697410_OMAHEACH (00697410): a piece of FUN_004ebf10 (+0x90); calls Scr_Wait; the script interface's 0x922540 (the same code as BroLvl_kasserine_pass_Wait_4EBFA0, 0x004EBFA0, of KASSPASS)
void BroLvl_kasserine_pass_Wait_697410_OMAHEACH(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00697410 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00697414 push eax
    CallAt(c, 0x0011E4F0, 0x0069741A);  // 00697415 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x8u);  // 0069741A mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0069741E push ecx
    CallAt(c, R32(0x922540u), 0x00697425);  // 0069741F call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00697425 add esp, 0x08
    return Ret(c);  // 00697428 ret
}

// BroLvl_omaheach_WaitLoop_694BD0 (00694BD0): a piece of FUN_00662b80 (+0xEB0); calls Scr_Wait; a loop (the same code as BroLvl_troina_WaitLoop_663A30, 0x00663A30, of TROINA)
void BroLvl_omaheach_WaitLoop_694BD0(X86Context& c) {
    Push(c, c.esi);  // 00694BD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00694BD1 mov esi, [esp+0x08]
    if (int32_t(c.esi) <= 0) goto loc_00694BF0;  // 00694BD7 jle 0x00694BF0
    c.esp = c.esp;  // 00694BD9 lea esp, [esp]
loc_00694BE0:
    Push(c, 0x3F800000u);  // 00694BE0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00694BEA);  // 00694BE5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00694BEA add esp, 0x04
    c.esi = c.esi - 1u;  // 00694BED dec esi
    if (c.esi != 0) goto loc_00694BE0;  // 00694BEE jnz 0x00694BE0
loc_00694BF0:
    c.esi = Pop(c);  // 00694BF0 pop esi
    return Ret(c);  // 00694BF1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069C119) { decomp::BroLvl_omaha_beach_WaitLoop_69C119(ctx); }
DECOMP_FUNC(00697410) { decomp::BroLvl_kasserine_pass_Wait_697410_OMAHEACH(ctx); }
DECOMP_FUNC(00694BD0) { decomp::BroLvl_omaheach_WaitLoop_694BD0(ctx); }
