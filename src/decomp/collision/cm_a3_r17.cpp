// collision / cm, agent 3 round 17: small functions (0x2AB150, 0x2AB1E0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// CM_PointsCentroid (002AB150): (esi the points, eax the out) the average of the points
void CM_PointsCentroid(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002AB150 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 002AB153 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002AB157 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002AB15C movss [eax+0x08], xmm0
    c.ecx = R32(c.esi);  // 002AB161 mov ecx, [esi]
    c.edx = 0u;  // 002AB163 xor edx, edx
    if (int32_t(c.ecx) <= 0) goto loc_002AB1A5;  // 002AB167 jle 0x002AB1A5
    c.ecx = c.esi + 0x8u;  // 002AB169 lea ecx, [esi+0x08]
    Push(c, c.edi);  // 002AB16C push edi
    c.ecx = c.ecx;  // 002AB16D lea ecx, [ecx]
loc_002AB170:
    LoadSS(c, 0, R32(c.ecx - 0x4u));  // 002AB170 movss xmm0, dword ptr [ecx-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 002AB175 addss xmm0, [eax]
    W32(c.eax, c.xmm[0].u[0]);  // 002AB179 movss [eax], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 002AB17D movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 002AB181 addss xmm0, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002AB186 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002AB18B movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 002AB190 addss xmm0, [eax+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002AB195 movss [eax+0x08], xmm0
    c.edi = R32(c.esi);  // 002AB19A mov edi, [esi]
    c.edx = c.edx + 1u;  // 002AB19C inc edx
    c.ecx = c.ecx + 0xCu;  // 002AB19D add ecx, 0x0C
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_002AB170;  // 002AB1A2 jl 0x002AB170
    c.edi = Pop(c);  // 002AB1A4 pop edi
loc_002AB1A5:
    c.xmm[1].f[0] = float(int32_t(R32(c.esi)));  // 002AB1A5 cvtsi2ss xmm1, [esi]
    LoadSS(c, 0, R32(0x83EB20u));  // 002AB1A9 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002AB1B1 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 002AB1B5 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AB1B9 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 002AB1BD movss [eax], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002AB1C1 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AB1C6 mulss xmm1, xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002AB1CA movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002AB1CF movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AB1D4 mulss xmm1, xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 002AB1D8 movss [eax+0x08], xmm1
    return Ret(c);  // 002AB1DD ret
}

// CM_PointsBounds (002AB1E0): (edi the points, eax and edx the outs) the bounds of the points
void CM_PointsBounds(X86Context& c) {
    LoadSS(c, 0, R32(0x83EC04u));  // 002AB1E0 movss xmm0, dword ptr [0x0083EC04]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002AB1E8 movss [eax+0x08], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002AB1ED movss [eax+0x04], xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 002AB1F2 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC00u));  // 002AB1F6 movss xmm0, dword ptr [0x0083EC00]
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002AB1FE movss [edx+0x08], xmm0
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002AB203 movss [edx+0x04], xmm0
    W32(c.edx, c.xmm[0].u[0]);  // 002AB208 movss [edx], xmm0
    c.ecx = R32(c.edi);  // 002AB20C mov ecx, [edi]
    Push(c, c.esi);  // 002AB20E push esi
    c.esi = 0u;  // 002AB20F xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_002AB283;  // 002AB213 jle 0x002AB283
    c.ecx = c.edi + 0x8u;  // 002AB215 lea ecx, [edi+0x08]
    Push(c, c.ebx);  // 002AB218 push ebx
    c.esp = c.esp;  // 002AB219 lea esp, [esp]
loc_002AB220:
    LoadSS(c, 0, R32(c.ecx - 0x4u));  // 002AB220 movss xmm0, dword ptr [ecx-0x04]
    LoadSS(c, 1, R32(c.eax));  // 002AB225 movss xmm1, dword ptr [eax]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002AB22C jbe 0x002AB232
        W32(c.eax, c.xmm[0].u[0]);  // 002AB22E movss [eax], xmm0
    }
    if (c.xmm[0].f[0] > F(c.edx)) {  // 002AB235 jbe 0x002AB23B
        W32(c.edx, c.xmm[0].u[0]);  // 002AB237 movss [edx], xmm0
    }
    LoadSS(c, 0, R32(c.ecx));  // 002AB23B movss xmm0, dword ptr [ecx]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002AB23F movss xmm1, dword ptr [eax+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002AB247 jbe 0x002AB24E
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002AB249 movss [eax+0x04], xmm0
    }
    if (c.xmm[0].f[0] > F(c.edx + 0x4u)) {  // 002AB252 jbe 0x002AB259
        W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002AB254 movss [edx+0x04], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002AB259 movss xmm0, dword ptr [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002AB25E movss xmm1, dword ptr [eax+0x08]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002AB266 jbe 0x002AB26D
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002AB268 movss [eax+0x08], xmm0
    }
    if (c.xmm[0].f[0] > F(c.edx + 0x8u)) {  // 002AB271 jbe 0x002AB278
        W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002AB273 movss [edx+0x08], xmm0
    }
    c.ebx = R32(c.edi);  // 002AB278 mov ebx, [edi]
    c.esi = c.esi + 1u;  // 002AB27A inc esi
    c.ecx = c.ecx + 0xCu;  // 002AB27B add ecx, 0x0C
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002AB220;  // 002AB280 jl 0x002AB220
    c.ebx = Pop(c);  // 002AB282 pop ebx
loc_002AB283:
    c.esi = Pop(c);  // 002AB283 pop esi
    return Ret(c);  // 002AB284 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002AB150) { decomp::CM_PointsCentroid(ctx); }
DECOMP_FUNC(002AB1E0) { decomp::CM_PointsBounds(ctx); }
