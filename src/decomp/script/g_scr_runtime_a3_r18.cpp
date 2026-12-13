// script / g_scr_runtime, agent 3 round 18: small functions (0x2BA4B0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Scr_GetFieldValue (002BA4B0): (esi the class, ax the field) the field's value
void Scr_GetFieldValue(X86Context& c) {
    c.ecx = c.esi;  // 002BA4B0 mov ecx, esi
    c.ecx = c.ecx << 4u;  // 002BA4B2 shl ecx, 0x04
    c.ecx = c.ecx + 0x8D3990u;  // 002BA4B5 add ecx, 0x8D3990
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA500;  // 002BA4BE jz 0x002BA500
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA500;  // 002BA4C4 jz 0x002BA500
    c.edx = 0u;  // 002BA4C6 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 002BA4C8 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 002BA4CB shr dx, 0x09
    Push(c, c.edi);  // 002BA4CF push edi
    c.edi = R32(0x95F4F4u);  // 002BA4D0 mov edi, [0x0095F4F4]
    c.edx = c.edx - 1u;  // 002BA4D6 dec edx
    c.edx = (c.edx & 0xFFFF);  // 002BA4D7 movzx edx, dx
    c.edx = R32(c.edi + c.edx * 4 + 0x8u);  // 002BA4DA mov edx, [edi+edx*4+0x08]
    if (c.edx == 0) goto loc_002BA4FF;  // 002BA4E0 jz 0x002BA4FF
    c.edi = R32(c.edx + 0x10u);  // 002BA4E2 mov edi, [edx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002BA4E5 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA4EA shl eax, 0x07
    c.eax = c.eax + c.edi;  // 002BA4ED add eax, edi
    if (c.eax == 0) goto loc_002BA4FF;  // 002BA4EF jz 0x002BA4FF
    c.ecx = R32(c.ecx + 0xCu);  // 002BA4F1 mov ecx, [ecx+0x0C]
    if (c.ecx == 0) goto loc_002BA4FF;  // 002BA4F6 jz 0x002BA4FF
    Push(c, c.esi);  // 002BA4F8 push esi
    Push(c, c.eax);  // 002BA4F9 push eax
    CallAt(c, c.ecx, 0x002BA4FC);  // 002BA4FA call ecx
    c.esp = c.esp + 0x8u;  // 002BA4FC add esp, 0x08
loc_002BA4FF:
    c.edi = Pop(c);  // 002BA4FF pop edi
loc_002BA500:
    return Ret(c);  // 002BA500 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002BA4B0) { decomp::Scr_GetFieldValue(ctx); }
