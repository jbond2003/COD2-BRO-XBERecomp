// server / sv, agent 3 round 16: small functions (0x2980B0).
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

// SV_FindListEntry (002980B0): (edx the list; the key; ret 4) the entry that matches the key, else 0
void SV_FindListEntry(X86Context& c) {
    c.eax = R32(c.edx + 0x10u);  // 002980B0 mov eax, [edx+0x10]
    if (c.eax != 0) {  // 002980B5 jz 0x002980BB
        c.ecx = R32(c.eax);  // 002980B7 mov ecx, [eax]
        goto loc_002980BD;  // 002980B9 jmp 0x002980BD
    }
    c.ecx = 0u;  // 002980BB xor ecx, ecx
loc_002980BD:
    c.edx = c.edx + 0x14u;  // 002980BD add edx, 0x14
    if (c.eax == c.edx) goto loc_002980DD;  // 002980C2 jz 0x002980DD
    if (c.ecx == 0) goto loc_002980DD;  // 002980C6 jz 0x002980DD
    c.edx = R32(c.esp + 0x4u);  // 002980C8 mov edx, [esp+0x04]
    c.edx = R32(c.edx);  // 002980CC mov edx, [edx]
    c.edi = c.edi;  // 002980CE mov edi, edi
loc_002980D0:
    if (R32(c.eax + 0x8u) == c.edx) goto loc_002980DF;  // 002980D3 jz 0x002980DF
    c.eax = c.ecx;  // 002980D5 mov eax, ecx
    c.ecx = R32(c.ecx);  // 002980D7 mov ecx, [ecx]
    if (c.ecx != 0) goto loc_002980D0;  // 002980DB jnz 0x002980D0
loc_002980DD:
    c.eax = 0u;  // 002980DD xor eax, eax
loc_002980DF:
    return Ret(c, 0x4);  // 002980DF ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002980B0) { decomp::SV_FindListEntry(ctx); }
