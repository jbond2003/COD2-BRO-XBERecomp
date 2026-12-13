// qcommon / q_math, agent 3 round 16: small functions (0x2382C0).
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

// XAnim_HasNotify (002382C0): (the tree) 1 when no part of it has a notify set at +8, else 0
void XAnim_HasNotify(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 002382C0 mov edx, [esp+0x04]
    if (c.edx == 0) goto loc_002382EE;  // 002382C6 jz 0x002382EE
    c.eax = c.edx + 0x24u;  // 002382C8 lea eax, [edx+0x24]
    Push(c, c.esi);  // 002382CB push esi
    c.esi = R32(c.eax);  // 002382CC mov esi, [eax]
    c.ecx = 0u;  // 002382CE xor ecx, ecx
    if (c.esi != 0) goto loc_002382DF;  // 002382D2 jnz 0x002382DF
loc_002382D4:
    c.esi = R32(c.eax + 0x4u);  // 002382D4 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002382D7 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002382DA inc ecx
    if (c.esi == 0) goto loc_002382D4;  // 002382DD jz 0x002382D4
loc_002382DF:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 002382DF mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002382E3 mov ecx, [eax+0x08]
    ua = c.ecx;
    c.esi = Pop(c);  // 002382E8 pop esi
    if (ua == 0) goto loc_002382EE;  // 002382E9 jz 0x002382EE
    c.eax = 0u;  // 002382EB xor eax, eax
    return Ret(c);  // 002382ED ret
loc_002382EE:
    c.eax = 0x1u;  // 002382EE mov eax, 0x01
    return Ret(c);  // 002382F3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002382C0) { decomp::XAnim_HasNotify(ctx); }
