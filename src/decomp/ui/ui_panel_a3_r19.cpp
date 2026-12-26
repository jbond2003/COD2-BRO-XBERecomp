// ui / ui_panel, agent 3 round 19: small functions (0x3100E0, 0x3100F0, 0x310100, 0x3102A0, 0x310300, 0x310390).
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

// UI_PanelNop (003100E0): an empty method
void UI_PanelNop(X86Context& c) {
    return Ret(c);  // 003100E0 ret
}

// UI_PanelNop2 (003100F0): an empty method
void UI_PanelNop2(X86Context& c) {
    return Ret(c);  // 003100F0 ret
}

// UI_PanelNop3 (00310100): an empty method
void UI_PanelNop3(X86Context& c) {
    return Ret(c);  // 00310100 ret
}

// UI_LerpCorners (003102A0): (eax the panel) the four +0x40.. corners lerped toward xmm0 by xmm1
void UI_LerpCorners(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 003102A0 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003102A5 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003102A9 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003102AD addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 003102B1 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 003102B6 movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003102BB subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003102BF mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003102C3 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 003102C7 movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 003102CC movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003102D1 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003102D5 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003102D9 addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 003102DD movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 003102E2 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003102E7 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003102EB mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003102EF addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 003102F3 movss [eax+0x7C], xmm2
    return Ret(c);  // 003102F8 ret
}

// UI_LerpCornersClamped (00310300): (eax the panel) the target taken from the four corner x values and the corners
// lerped
void UI_LerpCornersClamped(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB9Cu));  // 00310300 movss xmm0, dword ptr [0x0083EB9C]
    if (c.xmm[0].f[0] > F(c.eax)) {  // 0031030B jbe 0x00310311
        LoadSS(c, 0, R32(c.eax));  // 0031030D movss xmm0, dword ptr [eax]
    }
    if (c.xmm[0].f[0] > F(c.eax + 0xCu)) {  // 00310315 jbe 0x0031031C
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 00310317 movss xmm0, dword ptr [eax+0x0C]
    }
    if (c.xmm[0].f[0] > F(c.eax + 0x18u)) {  // 00310320 jbe 0x00310327
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 00310322 movss xmm0, dword ptr [eax+0x18]
    }
    if (c.xmm[0].f[0] > F(c.eax + 0x24u)) {  // 0031032B jbe 0x00310332
        LoadSS(c, 0, R32(c.eax + 0x24u));  // 0031032D movss xmm0, dword ptr [eax+0x24]
    }
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 00310332 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00310337 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0031033B mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0031033F addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 00310343 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 00310348 movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031034D subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00310351 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00310355 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 00310359 movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 0031035E movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00310363 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00310367 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0031036B addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 0031036F movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00310374 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00310379 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0031037D mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00310381 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00310385 movss [eax+0x7C], xmm2
    return Ret(c);  // 0031038A ret
}

// UI_OffsetCorners (00310390): (eax the quad; xmm0 and [esp+4] the offset) the four corners moved
void UI_OffsetCorners(X86Context& c) {
    LoadSS(c, 1, R32(c.eax));  // 00310390 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00310394 addss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 00310398 movss [eax], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0031039C movss xmm1, dword ptr [esp+0x04]
    c.xmm[2] = c.xmm[1];  // 003103A2 movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x4u));  // 003103A5 addss xmm2, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 003103AA movss [eax+0x04], xmm2
    c.xmm[2] = c.xmm[0];  // 003103AF movaps xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0xCu));  // 003103B2 addss xmm2, [eax+0x0C]
    W32(c.eax + 0xCu, c.xmm[2].u[0]);  // 003103B7 movss [eax+0x0C], xmm2
    c.xmm[2] = c.xmm[1];  // 003103BC movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 003103BF addss xmm2, [eax+0x10]
    W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 003103C4 movss [eax+0x10], xmm2
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 003103C9 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003103CE addss xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x24u));  // 003103D2 addss xmm0, [eax+0x24]
    W32(c.eax + 0x18u, c.xmm[2].u[0]);  // 003103D7 movss [eax+0x18], xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 003103DC movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003103E1 addss xmm2, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x28u));  // 003103E5 addss xmm1, [eax+0x28]
    W32(c.eax + 0x1Cu, c.xmm[2].u[0]);  // 003103EA movss [eax+0x1C], xmm2
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 003103EF movss [eax+0x24], xmm0
    W32(c.eax + 0x28u, c.xmm[1].u[0]);  // 003103F4 movss [eax+0x28], xmm1
    return Ret(c, 0x4);  // 003103F9 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(003100E0) { decomp::UI_PanelNop(ctx); }
DECOMP_FUNC(003100F0) { decomp::UI_PanelNop2(ctx); }
DECOMP_FUNC(00310100) { decomp::UI_PanelNop3(ctx); }
DECOMP_FUNC(003102A0) { decomp::UI_LerpCorners(ctx); }
DECOMP_FUNC(00310300) { decomp::UI_LerpCornersClamped(ctx); }
DECOMP_FUNC(00310390) { decomp::UI_OffsetCorners(ctx); }
