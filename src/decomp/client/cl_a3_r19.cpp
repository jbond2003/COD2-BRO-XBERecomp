// client / cl, agent 3 round 19: small functions (0x2F0AB0, 0x2F2B20).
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

// CL_ShutdownCallbacks (002F0AB0): 0x2B4910 and 0x2F0750 called, the 0x9284E8 callback called with 0, and 0x92BE80
// cleared
void CL_ShutdownCallbacks(X86Context& c) {
    CallAt(c, 0x002B4910, 0x002F0AB5);  // 002F0AB0 call 0x002B4910
    CallAt(c, 0x002F0750, 0x002F0ABA);  // 002F0AB5 call 0x002F0750
    c.eax = R32(0x9284E8u);  // 002F0ABA mov eax, [0x009284E8]
    if (c.eax != 0) {  // 002F0AC1 jz 0x002F0ACA
        Push(c, 0x0u);  // 002F0AC3 push 0x00
        CallAt(c, c.eax, 0x002F0AC7);  // 002F0AC5 call eax
        c.esp = c.esp + 0x4u;  // 002F0AC7 add esp, 0x04
    }
    W32(0x92BE80u, 0x0u);  // 002F0ACA mov dword ptr [0x0092BE80], 0x00
    return Ret(c);  // 002F0AD4 ret
}

// CL_SetPendingCommand (002F2B20): (eax the string) copied into 0x92E84C (or the old one kept), 0x2F2930 called with
// 0xBF when it is set, then 0x2C1E00
void CL_SetPendingCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F2B20 push ecx
    c.ecx = c.eax;  // 002F2B21 mov ecx, eax
    Push(c, c.esi);  // 002F2B23 push esi
    c.esi = c.ecx + 0x1u;  // 002F2B24 lea esi, [ecx+0x01]
loc_002F2B27:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002F2B27 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002F2B29 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002F2B27;  // 002F2B2C jnz 0x002F2B27
    ua = c.ecx; ub = c.esi;
    c.ecx = c.ecx - c.esi;  // 002F2B2E sub ecx, esi
    W32(c.esp + 0x4u, c.ecx);  // 002F2B30 mov [esp+0x04], ecx
    if (ua == ub) goto loc_002F2B4C;  // 002F2B34 jz 0x002F2B4C
    c.edx = 0x92E84Cu;  // 002F2B36 mov edx, 0x92E84C
    c.edx = c.edx - c.eax;  // 002F2B3B sub edx, eax
    c.ecx = c.ecx;  // 002F2B3D lea ecx, [ecx]
loc_002F2B40:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002F2B40 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002F2B42 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002F2B45 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002F2B40;  // 002F2B48 jnz 0x002F2B40
    goto loc_002F2B63;  // 002F2B4A jmp 0x002F2B63
loc_002F2B4C:
    c.eax = 0x92E84Cu;  // 002F2B4C mov eax, 0x92E84C
    c.edx = c.eax + 0x1u;  // 002F2B51 lea edx, [eax+0x01]
loc_002F2B54:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002F2B54 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002F2B56 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002F2B54;  // 002F2B59 jnz 0x002F2B54
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 002F2B5B sub eax, edx
    W32(c.esp + 0x4u, c.eax);  // 002F2B5D mov [esp+0x04], eax
    if (ua == ub) goto loc_002F2B6D;  // 002F2B61 jz 0x002F2B6D
loc_002F2B63:
    c.eax = 0xBFu;  // 002F2B63 mov eax, 0xBF
    CallAt(c, 0x002F2930, 0x002F2B6D);  // 002F2B68 call 0x002F2930
loc_002F2B6D:
    c.esi = 0x92E830u;  // 002F2B6D mov esi, 0x92E830
    CallAt(c, 0x002C1E00, 0x002F2B77);  // 002F2B72 call 0x002C1E00
    c.esi = Pop(c);  // 002F2B77 pop esi
    c.ecx = Pop(c);  // 002F2B78 pop ecx
    return Ret(c);  // 002F2B79 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002F0AB0) { decomp::CL_ShutdownCallbacks(ctx); }
DECOMP_FUNC(002F2B20) { decomp::CL_SetPendingCommand(ctx); }
