// cgame / cg_main, agent 3 round 21: small functions (0x276920).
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

// st(i) of the x87 stack
inline double& ST_a3_r21(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// CG_ClampViewOffsets (00276920): (edx and ecx the two offsets) each moved by its rate and clamped to the limits
void CG_ClampViewOffsets(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    x87_push(c, double(F(c.edx)));  // 00276920 fld [edx]
    c.eax = 0u;  // 00276922 xor eax, eax
    { ST_a3_r21(c, 0) = std::fabs(ST_a3_r21(c, 0)); }  // 00276924 fabs
    x87_push(c, double(F(0x83EC24u)));  // 00276926 fld [0x0083EC24]
    da = ST_a3_r21(c, 0); db = ST_a3_r21(c, 1); x87_pop(c);  // 0027692C fcomip st0, st1
    { ST_a3_r21(c, 0) = ST_a3_r21(c, 0); x87_pop(c); }  // 0027692E fstp st0
    if (!(da > db)) goto loc_00276953;  // 00276930 jbe 0x00276953
    x87_push(c, double(F(c.ecx)));  // 00276932 fld [ecx]
    { ST_a3_r21(c, 0) = std::fabs(ST_a3_r21(c, 0)); }  // 00276934 fabs
    x87_push(c, double(F(0x83EB20u)));  // 00276936 fld [0x0083EB20]
    da = ST_a3_r21(c, 0); db = ST_a3_r21(c, 1); x87_pop(c);  // 0027693C fcomip st0, st1
    { ST_a3_r21(c, 0) = ST_a3_r21(c, 0); x87_pop(c); }  // 0027693E fstp st0
    if (!(da > db)) goto loc_00276953;  // 00276940 jbe 0x00276953
    c.xmm[0] = X86Xmm{};  // 00276942 xorps xmm0, xmm0
    W32(c.edx, c.xmm[0].u[0]);  // 00276945 movss [edx], xmm0
    c.eax = 0x1u;  // 00276949 mov eax, 0x01
    W32(c.ecx, c.xmm[0].u[0]);  // 0027694E movss [ecx], xmm0
    return Ret(c);  // 00276952 ret
loc_00276953:
    LoadSS(c, 1, R32(c.ecx));  // 00276953 movss xmm1, dword ptr [ecx]
    c.xmm[0] = X86Xmm{};  // 00276957 xorps xmm0, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0027695A mulss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx));  // 0027695E addss xmm1, [edx]
    fa = c.xmm[1].f[0]; fb = c.xmm[4].f[0];
    W32(c.edx, c.xmm[1].u[0]);  // 00276965 movss [edx], xmm1
    if (fa > fb) {  // 00276969 jbe 0x00276978
        W32(c.edx, c.xmm[4].u[0]);  // 0027696B movss [edx], xmm4
        LoadSS(c, 1, R32(c.ecx));  // 0027696F movss xmm1, dword ptr [ecx]
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];  // 00276973 comiss xmm1, xmm0
        goto loc_0027698B;  // 00276976 jmp 0x0027698B
    }
    c.xmm[3] = c.xmm[0];  // 00276978 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0027697B subss xmm3, xmm4
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_00276991;  // 00276982 jbe 0x00276991
    W32(c.edx, c.xmm[3].u[0]);  // 00276984 movss [edx], xmm3
    fa = c.xmm[0].f[0]; fb = F(c.ecx);  // 00276988 comiss xmm0, [ecx]
loc_0027698B:
    if (fa > fb) {  // 0027698B jbe 0x00276991
        W32(c.ecx, c.xmm[0].u[0]);  // 0027698D movss [ecx], xmm0
    }
loc_00276991:
    LoadSS(c, 1, R32(c.edx));  // 00276991 movss xmm1, dword ptr [edx]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00276998 jbe 0x002769B1
        LoadSS(c, 3, R32(c.ecx));  // 0027699A movss xmm3, dword ptr [ecx]
        c.xmm[1] = c.xmm[2];  // 0027699E movaps xmm1, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 002769A1 mulss xmm1, [esp+0x04]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002769A7 subss xmm3, xmm1
        W32(c.ecx, c.xmm[3].u[0]);  // 002769AB movss [ecx], xmm3
        goto loc_002769C7;  // 002769AF jmp 0x002769C7
    }
    if (!(c.xmm[0].f[0] > F(c.edx))) goto loc_002769C7;  // 002769B4 jbe 0x002769C7
    c.xmm[1] = c.xmm[2];  // 002769B6 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 002769B9 mulss xmm1, [esp+0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx));  // 002769BF addss xmm1, [ecx]
    W32(c.ecx, c.xmm[1].u[0]);  // 002769C3 movss [ecx], xmm1
loc_002769C7:
    LoadSS(c, 3, R32(c.ecx));  // 002769C7 movss xmm3, dword ptr [ecx]
    LoadSS(c, 1, R32(c.ecx));  // 002769CB movss xmm1, dword ptr [ecx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002769CF mulss xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0xCu));  // 002769D3 mulss xmm3, [esp+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x10u));  // 002769D9 mulss xmm2, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002769DF subss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx, c.xmm[1].u[0]);  // 002769E6 movss [ecx], xmm1
    if (fa > fb) {  // 002769EA jbe 0x002769F9
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002769EC subss xmm1, xmm2
        W32(c.ecx, c.xmm[1].u[0]);  // 002769F0 movss [ecx], xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];  // 002769F4 comiss xmm0, xmm1
        goto loc_00276A04;  // 002769F7 jmp 0x00276A04
    }
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002769F9 addss xmm2, xmm1
    W32(c.ecx, c.xmm[2].u[0]);  // 002769FD movss [ecx], xmm2
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];  // 00276A01 comiss xmm2, xmm0
loc_00276A04:
    if (fa > fb) {  // 00276A04 jbe 0x00276A0A
        W32(c.ecx, c.xmm[0].u[0]);  // 00276A06 movss [ecx], xmm0
    }
    LoadSS(c, 2, R32(c.ecx));  // 00276A0A movss xmm2, dword ptr [ecx]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00276A0E movss xmm1, dword ptr [esp+0x08]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 00276A17 jbe 0x00276A1E
        W32(c.ecx, c.xmm[1].u[0]);  // 00276A19 movss [ecx], xmm1
        return Ret(c);  // 00276A1D ret
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00276A1E subss xmm0, xmm1
    if (c.xmm[0].f[0] > F(c.ecx)) {  // 00276A25 jbe 0x00276A2B
        W32(c.ecx, c.xmm[0].u[0]);  // 00276A27 movss [ecx], xmm0
    }
    return Ret(c);  // 00276A2B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00276920) { decomp::CG_ClampViewOffsets(ctx); }
