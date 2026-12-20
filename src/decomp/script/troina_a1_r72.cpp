// script / TROINA mission section, agent 1 round 72: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_WaitLoop_662120 (00662120): a piece of FUN_00661d60 (+0x3C0); calls Scr_Wait; a loop
void BroLvl_troina_WaitLoop_662120(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F4Cu);  // 00662120 mov eax, [0x00921F4C]
    Push(c, c.esi);  // 00662125 push esi
    c.esi = R32(c.esp + 0x8u);  // 00662126 mov esi, [esp+0x08]
    ua = c.esi;
    W8(c.eax + 0x8B6u, uint8_t(0x0u));  // 0066212C mov byte ptr [eax+0x8B6], 0x00
    if (int32_t(ua) <= 0) goto loc_00662145;  // 00662133 jle 0x00662145
loc_00662135:
    Push(c, 0x3F800000u);  // 00662135 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066213F);  // 0066213A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066213F add esp, 0x04
    c.esi = c.esi - 1u;  // 00662142 dec esi
    if (c.esi != 0) goto loc_00662135;  // 00662143 jnz 0x00662135
loc_00662145:
    c.esi = Pop(c);  // 00662145 pop esi
    return Ret(c);  // 00662146 ret
}

// BroLvl_troina_WaitLoop_663A30 (00663A30): a piece of FUN_00662b80 (+0xEB0); calls Scr_Wait; a loop
void BroLvl_troina_WaitLoop_663A30(X86Context& c) {
    Push(c, c.esi);  // 00663A30 push esi
    c.esi = R32(c.esp + 0x8u);  // 00663A31 mov esi, [esp+0x08]
    if (int32_t(c.esi) <= 0) goto loc_00663A50;  // 00663A37 jle 0x00663A50
    c.esp = c.esp;  // 00663A39 lea esp, [esp]
loc_00663A40:
    Push(c, 0x3F800000u);  // 00663A40 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00663A4A);  // 00663A45 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00663A4A add esp, 0x04
    c.esi = c.esi - 1u;  // 00663A4D dec esi
    if (c.esi != 0) goto loc_00663A40;  // 00663A4E jnz 0x00663A40
loc_00663A50:
    c.esi = Pop(c);  // 00663A50 pop esi
    return Ret(c);  // 00663A51 ret
}

// BroLvl_troina_WaitLoop_66907E (0066907E): a piece of FUN_00668e60 (+0x21E); calls Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_66907E(X86Context& c) {
    c.edi = c.edi;  // 0066907E mov edi, edi
loc_00669080:
    Push(c, 0x3D4CCCCDu);  // 00669080 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0066908A);  // 00669085 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066908A add esp, 0x04
    goto loc_00669080;  // 0066908D jmp 0x00669080
}

// BroLvl_troina_WaitLoop_6690EA (006690EA): a piece of FUN_00668e60 (+0x28A); calls Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_6690EA(X86Context& c) {
    c.ebx = c.ebx;  // 006690EA lea ebx, [ebx]
loc_006690F0:
    Push(c, 0x3D4CCCCDu);  // 006690F0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006690FA);  // 006690F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006690FA add esp, 0x04
    goto loc_006690F0;  // 006690FD jmp 0x006690F0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00662120) { decomp::BroLvl_troina_WaitLoop_662120(ctx); }
DECOMP_FUNC(00663A30) { decomp::BroLvl_troina_WaitLoop_663A30(ctx); }
DECOMP_FUNC(0066907E) { decomp::BroLvl_troina_WaitLoop_66907E(ctx); }
DECOMP_FUNC(006690EA) { decomp::BroLvl_troina_WaitLoop_6690EA(ctx); }
