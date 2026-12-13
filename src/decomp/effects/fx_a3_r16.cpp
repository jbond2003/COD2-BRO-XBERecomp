// effects / fx, agent 3 round 16: small functions (0x298BF0, 0x299190).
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

// FX_MaxSegmentLength (00298BF0): (edx the effect; ret 4) the longest of its two segment lists' spans
void FX_MaxSegmentLength(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00298BF0 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00298BF3 push ebx
    Push(c, c.esi);  // 00298BF4 push esi
    c.esi = R32(c.esp + 0xCu);  // 00298BF5 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00298BF9 push edi
    c.edx = c.edx + 0x8u;  // 00298BFA add edx, 0x08
    c.edi = 0x2u;  // 00298BFD mov edi, 0x02
loc_00298C02:
    c.ecx = R32(c.edx);  // 00298C02 mov ecx, [edx]
    if (c.ecx != 0) {  // 00298C06 jz 0x00298C0C
        c.eax = R32(c.ecx);  // 00298C08 mov eax, [ecx]
        goto loc_00298C0E;  // 00298C0A jmp 0x00298C0E
    }
    c.eax = 0u;  // 00298C0C xor eax, eax
loc_00298C0E:
    c.ebx = c.edx + 0x4u;  // 00298C0E lea ebx, [edx+0x04]
    if (c.ecx == c.ebx) goto loc_00298C41;  // 00298C13 jz 0x00298C41
    if (c.eax == 0) goto loc_00298C41;  // 00298C17 jz 0x00298C41
    c.esp = c.esp;  // 00298C19 lea esp, [esp]
loc_00298C20:
    if (R32(c.ecx + 0x8u) != c.esi) {  // 00298C23 jz 0x00298C2F
        c.ecx = c.eax;  // 00298C25 mov ecx, eax
        c.eax = R32(c.eax);  // 00298C27 mov eax, [eax]
        if (c.eax != 0) goto loc_00298C20;  // 00298C2B jnz 0x00298C20
        goto loc_00298C41;  // 00298C2D jmp 0x00298C41
    }
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 00298C2F movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0xCu);  // 00298C34 subss xmm1, [ecx+0x0C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00298C41;  // 00298C3C jbe 0x00298C41
    c.xmm[0] = c.xmm[1];  // 00298C3E movaps xmm0, xmm1
loc_00298C41:
    c.edx = c.edx + 0x10u;  // 00298C41 add edx, 0x10
    c.edi = c.edi - 1u;  // 00298C44 dec edi
    if (c.edi != 0) goto loc_00298C02;  // 00298C45 jnz 0x00298C02
    c.edi = Pop(c);  // 00298C47 pop edi
    c.esi = Pop(c);  // 00298C48 pop esi
    c.ebx = Pop(c);  // 00298C49 pop ebx
    return Ret(c, 0x4);  // 00298C4A ret 0x04
}

// FX_FlagFirstActive (00299190): (esi the list) the first set entry flagged (+0x50 bit 0)
void FX_FlagFirstActive(X86Context& c) {
    c.ecx = R32(c.esi);  // 00299190 mov ecx, [esi]
    c.eax = 0u;  // 00299192 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002991BE;  // 00299196 jbe 0x002991BE
    Push(c, c.ebx);  // 00299198 push ebx
    c.edx = c.esi + 0x4u;  // 00299199 lea edx, [esi+0x04]
    c.esp = c.esp;  // 0029919C lea esp, [esp]
loc_002991A0:
    c.ebx = R32(c.edx);  // 002991A0 mov ebx, [edx]
    if (R32(c.ebx + 0x4Cu) != c.edi) {  // 002991A5 jz 0x002991B1
        c.eax = c.eax + 1u;  // 002991A7 inc eax
        c.edx = c.edx + 0x4u;  // 002991A8 add edx, 0x04
        if (c.eax < c.ecx) goto loc_002991A0;  // 002991AD jb 0x002991A0
        c.ebx = Pop(c);  // 002991AF pop ebx
        return Ret(c);  // 002991B0 ret
    }
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);  // 002991B1 mov eax, [esi+eax*4+0x04]
    if (c.eax != 0) {  // 002991B7 jz 0x002991BD
        W32(c.eax + 0x50u, R32(c.eax + 0x50u) | 0x1u);  // 002991B9 or dword ptr [eax+0x50], 0x01
    }
    c.ebx = Pop(c);  // 002991BD pop ebx
loc_002991BE:
    return Ret(c);  // 002991BE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00298BF0) { decomp::FX_MaxSegmentLength(ctx); }
DECOMP_FUNC(00299190) { decomp::FX_FlagFirstActive(ctx); }
