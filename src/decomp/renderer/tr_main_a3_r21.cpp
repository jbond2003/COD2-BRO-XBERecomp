// renderer / tr_main, agent 3 round 21: small functions (0x234FE0, 0x236500).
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

// R_TestMaskBit (00236500): (eax the object, cl the bit) 1 when that bit of its +0x30 mask is set
void R_TestMaskBit(X86Context& c) {
    c.eax = R32(c.eax + 0x30u);  // 00236500 mov eax, [eax+0x30]
    c.edx = 0x1u;  // 00236503 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 00236508 shl edx, cl
    c.eax = c.eax & c.edx;  // 0023650A and eax, edx
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0023650C neg eax; sbb eax, eax
    c.eax = 0u - c.eax;  // 00236510 neg eax
    return Ret(c);  // 00236512 ret
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// R_SortPairsByKey (00234FE0): (the 8-byte pairs from edi to eax) a selection sort: the pair with the largest key
// swapped to the end, repeated
static void R_SortPairsByKey(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax <= c.esi) goto loc_00235023;  // 00234FE2 jbe 0x00235023
    Push(c, c.ebx);  // 00234FE4 push ebx
    Push(c, c.edi);  // 00234FE5 push edi
    c.edi = c.esi + 0x8u;  // 00234FE6 lea edi, [esi+0x08]
    c.esp = c.esp;  // 00234FE9 lea esp, [esp]
loc_00234FF0:
    c.edx = c.edi;  // 00234FF0 mov edx, edi
    ua = c.edx; ub = c.eax;
    c.ecx = c.esi;  // 00234FF4 mov ecx, esi
    if (ua > ub) goto loc_00235006;  // 00234FF6 jnbe 0x00235006
loc_00234FF8:
    c.ebx = R32(c.edx);  // 00234FF8 mov ebx, [edx]
    if (c.ebx > R32(c.ecx)) c.ecx = c.edx;  // 00234FFC cmovnbe ecx, edx
    c.edx = c.edx + 0x8u;  // 00234FFF add edx, 0x08
    if (c.edx <= c.eax) goto loc_00234FF8;  // 00235004 jbe 0x00234FF8
loc_00235006:
    c.ebx = R32(c.eax);  // 00235006 mov ebx, [eax]
    c.edx = R32(c.ecx);  // 00235008 mov edx, [ecx]
    W32(c.ecx, c.ebx);  // 0023500A mov [ecx], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0023500C mov ebx, [eax+0x04]
    W32(c.eax, c.edx);  // 0023500F mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00235011 mov edx, [ecx+0x04]
    W32(c.ecx + 0x4u, c.ebx);  // 00235014 mov [ecx+0x04], ebx
    W32(c.eax + 0x4u, c.edx);  // 00235017 mov [eax+0x04], edx
    c.eax = c.eax - 0x8u;  // 0023501A sub eax, 0x08
    if (c.eax > c.esi) goto loc_00234FF0;  // 0023501F jnbe 0x00234FF0
    c.edi = Pop(c);  // 00235021 pop edi
    c.ebx = Pop(c);  // 00235022 pop ebx
loc_00235023:
    return Ret(c);  // 00235023 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00234FE0) { decomp::exact::R_SortPairsByKey(ctx); }
DECOMP_FUNC(00236500) { decomp::R_TestMaskBit(ctx); }
