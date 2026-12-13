// anim / nal_anim, agent 3 round 18: small functions (0x2B7D90).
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

// Anim_ResetNotes (002B7D90): (edi the animation) its notes reset
void Anim_ResetNotes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.edi + 0x28u);  // 002B7D90 mov ecx, [edi+0x28]
    c.eax = 0u;  // 002B7D93 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.edi + 0x24u, c.eax);  // 002B7D97 mov [edi+0x24], eax
    W16(c.edi + 0x20u, uint16_t((c.eax & 0xFFFF)));  // 002B7D9A mov word ptr [edi+0x20], ax
    if (ua == ub) goto loc_002B7DD3;  // 002B7D9E jz 0x002B7DD3
    c.eax = R32(c.ecx - 0x4u);  // 002B7DA0 mov eax, [ecx-0x04]
    Push(c, c.ebp);  // 002B7DA3 push ebp
    c.ebp = c.ecx - 0x4u;  // 002B7DA4 lea ebp, [ecx-0x04]
    c.edx = c.eax + c.eax * 2;  // 002B7DA7 lea edx, [eax+eax*2]
    c.eax = c.eax - 1u;  // 002B7DAA dec eax
    ua = c.eax;
    Push(c, c.esi);  // 002B7DAB push esi
    c.esi = c.ecx + c.edx * 4;  // 002B7DAC lea esi, [ecx+edx*4]
    if (int32_t(ua) < 0) goto loc_002B7DC3;  // 002B7DAF js 0x002B7DC3
    Push(c, c.ebx);  // 002B7DB1 push ebx
    c.ebx = c.eax + 0x1u;  // 002B7DB2 lea ebx, [eax+0x01]
loc_002B7DB5:
    c.esi = c.esi - 0xCu;  // 002B7DB5 sub esi, 0x0C
    c.ecx = c.esi;  // 002B7DB8 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002B7DBF);  // 002B7DBA call 0x0011D640
    c.ebx = c.ebx - 1u;  // 002B7DBF dec ebx
    if (c.ebx != 0) goto loc_002B7DB5;  // 002B7DC0 jnz 0x002B7DB5
    c.ebx = Pop(c);  // 002B7DC2 pop ebx
loc_002B7DC3:
    Push(c, c.ebp);  // 002B7DC3 push ebp
    CallAt(c, 0x000428D0, 0x002B7DC9);  // 002B7DC4 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002B7DC9 add esp, 0x04
    c.eax = 0u;  // 002B7DCC xor eax, eax
    c.esi = Pop(c);  // 002B7DCE pop esi
    W32(c.edi + 0x28u, c.eax);  // 002B7DCF mov [edi+0x28], eax
    c.ebp = Pop(c);  // 002B7DD2 pop ebp
loc_002B7DD3:
    W32(c.edi + 0x2Cu, c.eax);  // 002B7DD3 mov [edi+0x2C], eax
    return Ret(c);  // 002B7DD6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002B7D90) { decomp::Anim_ResetNotes(ctx); }
