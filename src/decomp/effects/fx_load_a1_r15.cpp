// effects / fx_load, agent 1 round 15: drafted by tools/decomp/draft.py and reviewed line by line against the game's
// listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
// Named by Ghidra.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// EntHandleTable_ReportFull (000299C0): (esi the 42-word entity handle table) when the table has a report callback (+0x2AA8), every free handle (the complement of the used bits, EntBits_Invert, walked by EntBits_IterNext) passed to it with its entry (+0xA8 + 8 * handle); then Sys_DebugBreak
void EntHandleTable_ReportFull(X86Context& c) {
    c.eax = R32(c.esi + 0x2AA8u);  // 000299C0 mov eax, [esi+0x2AA8]
    c.esp = c.esp - 0xB8u;  // 000299C6 sub esp, 0xB8
    if (c.eax == 0) goto loc_00029A28;  // 000299CE jz 0x00029A28
    c.eax = c.esp + 0x10u;  // 000299D0 lea eax, [esp+0x10]
    c.edx = c.esi;  // 000299D4 mov edx, esi
    CallAt(c, 0x00014CA0, 0x000299DB);  // 000299D6 call 0x00014CA0
    c.ecx = R32(c.esp + 0x10u);  // 000299DB mov ecx, [esp+0x10]
    c.eax = c.esp + 0x10u;  // 000299DF lea eax, [esp+0x10]
    W32(c.esp, c.eax);  // 000299E3 mov [esp], eax
    W32(c.esp + 0x4u, c.ecx);  // 000299E6 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, 0x0u);  // 000299EA mov dword ptr [esp+0x08], 0x00
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 000299F2 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    c.edx = c.esp;  // 000299FA lea edx, [esp]
loc_000299FD:
    CallAt(c, 0x00014BD0, 0x00029A02);  // 000299FD call 0x00014BD0
    c.eax = R32(c.esp + 0xCu);  // 00029A02 mov eax, [esp+0x0C]
    if (c.eax == 0xFFFFFFFFu) {  // 00029A09 jnz 0x00029A11
        if (R32(c.esp + 0x8u) == c.eax) goto loc_00029A28;  // 00029A0F jz 0x00029A28
    }
    c.edx = R32(c.esi + c.eax * 8 + 0xA8u);  // 00029A11 mov edx, [esi+eax*8+0xA8]
    Push(c, c.edx);  // 00029A18 push edx
    Push(c, c.eax);  // 00029A19 push eax
    CallAt(c, R32(c.esi + 0x2AA8u), 0x00029A20);  // 00029A1A call [esi+0x2AA8]
    c.esp = c.esp + 0x8u;  // 00029A20 add esp, 0x08
    c.edx = c.esp;  // 00029A23 lea edx, [esp]
    goto loc_000299FD;  // 00029A26 jmp 0x000299FD
loc_00029A28:
    CallAt(c, 0x00042460, 0x00029A2D);  // 00029A28 call 0x00042460
    c.esp = c.esp + 0xB8u;  // 00029A2D add esp, 0xB8
    return Ret(c);  // 00029A33 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000299C0) { decomp::EntHandleTable_ReportFull(ctx); }
