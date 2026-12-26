// renderer / tr_main, agent 3 round 16: small functions (0x235030, 0x235150, 0x2353C0, 0x235590, 0x236560, 0x2365E0,
// 0x237BD0, 0x248570, 0x2485B0).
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

// R_ProjectOntoAxes (00235030): (eax the out, ecx, edx and esi vectors) the vector projected on the axes of a matrix
void R_ProjectOntoAxes(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00235030 xorps xmm0, xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00235033 movss [eax+0x08], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00235038 movss [eax+0x04], xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 0023503D movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x14u));  // 00235041 movss xmm0, dword ptr [edx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00235046 mulss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.edx + 0x10u));  // 0023504B movss xmm1, dword ptr [edx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 00235050 mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235055 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0xCu));  // 00235059 movss xmm1, dword ptr [edx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0023505E mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235062 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00235066 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023506B mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 0023506F movss [eax], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 00235073 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00235078 mulss xmm1, xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0023507C movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 00235081 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00235086 mulss xmm1, xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0023508A movss [eax+0x08], xmm1
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 0023508F movss xmm0, dword ptr [edx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00235094 mulss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 00235099 movss xmm1, dword ptr [edx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 0023509E mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002350A3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x18u));  // 002350A7 movss xmm1, dword ptr [edx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 002350AC mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002350B0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 002350B4 movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002350B9 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax));  // 002350BD addss xmm1, [eax]
    W32(c.eax, c.xmm[1].u[0]);  // 002350C1 movss [eax], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 002350C5 movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002350CA mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002350CE addss xmm1, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002350D3 movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 002350D8 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002350DD mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002350E1 addss xmm1, [eax+0x08]
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 002350E6 movss [eax+0x08], xmm1
    LoadSS(c, 0, R32(c.edx + 0x2Cu));  // 002350EB movss xmm0, dword ptr [edx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 002350F0 mulss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.edx + 0x28u));  // 002350F5 movss xmm1, dword ptr [edx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 002350FA mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002350FF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x24u));  // 00235103 movss xmm1, dword ptr [edx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 00235108 mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023510C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00235110 movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00235115 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax));  // 00235119 addss xmm1, [eax]
    W32(c.eax, c.xmm[1].u[0]);  // 0023511D movss [eax], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 00235121 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00235126 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0023512A addss xmm1, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0023512F movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x2Cu));  // 00235134 movss xmm1, dword ptr [ecx+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00235139 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 0023513D addss xmm1, [eax+0x08]
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 00235142 movss [eax+0x08], xmm1
    return Ret(c);  // 00235147 ret
}

// R_TransformPointByAxis (00235150): (eax, ecx, esi) a point moved into a frame of axes
void R_TransformPointByAxis(X86Context& c) {
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 00235150 movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);  // 00235155 subss xmm2, [ecx+0x04]
    LoadSS(c, 3, R32(c.esi + 0x8u));  // 0023515A movss xmm3, dword ptr [esi+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);  // 0023515F subss xmm3, [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00235164 movss xmm0, dword ptr [ecx+0x14]
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 00235169 movss xmm4, dword ptr [ecx+0x10]
    LoadSS(c, 1, R32(c.esi));  // 0023516E movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 00235172 subss xmm1, [ecx]
    LoadSS(c, 5, R32(c.eax + 0xCu));  // 00235176 movss xmm5, dword ptr [eax+0x0C]
    LoadSS(c, 6, R32(c.eax + 0x10u));  // 0023517B movss xmm6, dword ptr [eax+0x10]
    LoadSS(c, 7, R32(c.eax + 0x14u));  // 00235180 movss xmm7, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00235185 mulss xmm0, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00235189 mulss xmm4, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0023518D addss xmm0, xmm4
    LoadSS(c, 4, R32(c.ecx + 0xCu));  // 00235191 movss xmm4, dword ptr [ecx+0x0C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00235196 mulss xmm4, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0023519A addss xmm0, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x1Cu));  // 0023519E movss xmm4, dword ptr [ecx+0x1C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002351A3 mulss xmm5, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002351A7 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 002351AB mulss xmm7, xmm0
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 002351AF movss xmm0, dword ptr [ecx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002351B4 mulss xmm0, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002351B8 mulss xmm4, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002351BC addss xmm0, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x18u));  // 002351C0 movss xmm4, dword ptr [ecx+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002351C5 mulss xmm4, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002351C9 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.eax + 0x18u));  // 002351CD movss xmm4, dword ptr [eax+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002351D2 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002351D6 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.eax + 0x1Cu));  // 002351DA movss xmm5, dword ptr [eax+0x1C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002351DF mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002351E3 addss xmm5, xmm6
    LoadSS(c, 6, R32(c.eax + 0x20u));  // 002351E7 movss xmm6, dword ptr [eax+0x20]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002351EC mulss xmm6, xmm0
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));  // 002351F0 movss xmm0, dword ptr [ecx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002351F5 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x28u));  // 002351F9 movss xmm3, dword ptr [ecx+0x28]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002351FE mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x24u));  // 00235202 movss xmm2, dword ptr [ecx+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00235207 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x2Cu));  // 0023520B movss xmm3, dword ptr [eax+0x2C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00235210 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 00235214 movss xmm1, dword ptr [eax+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00235219 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax + 0x28u));  // 0023521D movss xmm2, dword ptr [eax+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00235222 mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00235226 mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023522A mulss xmm3, xmm0
    LoadSS(c, 0, R32(c.eax));  // 0023522E movss xmm0, dword ptr [eax]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00235232 addss xmm1, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235236 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 0023523A movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023523E movss xmm0, dword ptr [eax+0x04]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00235243 addss xmm2, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00235247 addss xmm0, xmm2
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 0023524B movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00235250 movss xmm0, dword ptr [eax+0x08]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00235255 addss xmm6, xmm7
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00235259 addss xmm3, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0023525D addss xmm0, xmm3
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 00235261 movss [edx+0x08], xmm0
    return Ret(c);  // 00235266 ret
}

// R_TransformVec4 (002353C0): (eax the out, edx the matrix; the vector) a 4-vector times a 4x4 matrix
void R_TransformVec4(X86Context& c) {
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 002353C0 movss xmm0, dword ptr [edx+0x20]
    LoadSS(c, 1, R32(c.edx + 0x10u));  // 002353C5 movss xmm1, dword ptr [edx+0x10]
    Push(c, c.esi);  // 002353CA push esi
    c.esi = R32(c.esp + 0x8u);  // 002353CB mov esi, [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 002353CF mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 002353D4 mulss xmm0, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002353D9 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x30u));  // 002353DD movss xmm1, dword ptr [edx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0xCu));  // 002353E2 mulss xmm1, [esi+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002353E7 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi));  // 002353EB movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 002353EF mulss xmm1, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002353F3 addss xmm0, xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 002353F7 movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x24u));  // 002353FB movss xmm0, dword ptr [edx+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00235400 mulss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.edx + 0x14u));  // 00235405 movss xmm1, dword ptr [edx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 0023540A mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023540F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 00235413 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 00235418 mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023541C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x34u));  // 00235420 movss xmm1, dword ptr [edx+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0xCu));  // 00235425 mulss xmm1, [esi+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023542A addss xmm0, xmm1
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0023542E movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x28u));  // 00235433 movss xmm0, dword ptr [edx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00235438 mulss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.edx + 0x18u));  // 0023543D movss xmm1, dword ptr [edx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 00235442 mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235447 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0023544B movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 00235450 mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235454 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x38u));  // 00235458 movss xmm1, dword ptr [edx+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0xCu));  // 0023545D mulss xmm1, [esi+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235462 addss xmm0, xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00235466 movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(c.edx + 0x2Cu));  // 0023546B movss xmm0, dword ptr [edx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 00235470 mulss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 00235475 movss xmm1, dword ptr [edx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 0023547A mulss xmm1, [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023547F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0xCu));  // 00235483 movss xmm1, dword ptr [edx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 00235488 mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023548C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x3Cu));  // 00235490 movss xmm1, dword ptr [edx+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0xCu));  // 00235495 mulss xmm1, [esi+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023549A addss xmm0, xmm1
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0023549E movss [eax+0x0C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 002354A3 movss xmm0, dword ptr [ecx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 002354A8 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002354AD movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002354B2 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002354B7 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x30u));  // 002354BB movss xmm1, dword ptr [ecx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 002354C0 mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002354C5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 002354C9 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002354CD mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002354D1 addss xmm0, xmm1
    W32(c.edi, c.xmm[0].u[0]);  // 002354D5 movss [edi], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002354D9 movss xmm0, dword ptr [ecx+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 002354DE mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002354E3 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002354E8 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002354ED addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002354F1 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002354F6 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002354FA addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x34u));  // 002354FE movss xmm1, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 00235503 mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235508 addss xmm0, xmm1
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 0023550C movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 00235511 movss xmm0, dword ptr [ecx+0x28]
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 00235516 movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0023551B mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00235520 mulss xmm0, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235525 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00235529 movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0023552E mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235532 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00235536 movss xmm1, dword ptr [ecx+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 0023553B mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235540 addss xmm0, xmm1
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00235544 movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));  // 00235549 movss xmm0, dword ptr [ecx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 0023554E mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 00235553 movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00235558 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023555D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00235561 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00235566 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023556A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x3Cu));  // 0023556E movss xmm1, dword ptr [ecx+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 00235573 mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235578 addss xmm0, xmm1
    W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 0023557C movss [edi+0x0C], xmm0
    c.esi = Pop(c);  // 00235581 pop esi
    return Ret(c);  // 00235582 ret
}

// R_TransformPoint43 (00235590): (eax the out, edx the matrix; the point) a point times a 4x3 matrix plus its
// translation
void R_TransformPoint43(X86Context& c) {
    LoadSS(c, 0, R32(c.edx + 0x10u));  // 00235590 movss xmm0, dword ptr [edx+0x10]
    LoadSS(c, 1, R32(c.edx + 0x20u));  // 00235595 movss xmm1, dword ptr [edx+0x20]
    Push(c, c.esi);  // 0023559A push esi
    c.esi = R32(c.esp + 0x8u);  // 0023559B mov esi, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 0023559F mulss xmm0, [esi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 002355A4 mulss xmm1, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002355A9 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi));  // 002355AD movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 002355B1 mulss xmm1, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002355B5 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + 0x30u));  // 002355B9 addss xmm0, [edx+0x30]
    W32(c.eax, c.xmm[0].u[0]);  // 002355BE movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x14u));  // 002355C2 movss xmm0, dword ptr [edx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 002355C7 mulss xmm0, [esi+0x04]
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 002355CC movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 002355D1 mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002355D5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x24u));  // 002355D9 movss xmm1, dword ptr [edx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 002355DE mulss xmm1, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002355E3 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + 0x34u));  // 002355E7 addss xmm0, [edx+0x34]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002355EC movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x18u));  // 002355F1 movss xmm0, dword ptr [edx+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 002355F6 mulss xmm0, [esi+0x04]
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 002355FB movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 00235600 mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235604 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x28u));  // 00235608 movss xmm1, dword ptr [edx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 0023560D mulss xmm1, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235612 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + 0x38u));  // 00235616 addss xmm0, [edx+0x38]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0023561B movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(c.edx + 0x1Cu));  // 00235620 movss xmm0, dword ptr [edx+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 00235625 mulss xmm0, [esi+0x04]
    LoadSS(c, 1, R32(c.edx + 0xCu));  // 0023562A movss xmm1, dword ptr [edx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0023562F mulss xmm1, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235633 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x2Cu));  // 00235637 movss xmm1, dword ptr [edx+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 0023563C mulss xmm1, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235641 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + 0x3Cu));  // 00235645 addss xmm0, [edx+0x3C]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0023564A movss [eax+0x0C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x30u));  // 0023564F movss xmm0, dword ptr [ecx+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 00235654 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 00235659 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 0023565E mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235663 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 00235667 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0023566C mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235671 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 00235675 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00235679 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023567D addss xmm0, xmm1
    W32(c.edi, c.xmm[0].u[0]);  // 00235681 movss [edi], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 00235685 movss xmm0, dword ptr [ecx+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 0023568A mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0023568F movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00235694 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235698 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 0023569C movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002356A1 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002356A6 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002356AA movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002356AF mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002356B4 addss xmm0, xmm1
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002356B8 movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 002356BD movss xmm0, dword ptr [ecx+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002356C2 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 002356C7 movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002356CC mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002356D0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 002356D4 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002356D9 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002356DE addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 002356E2 movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002356E7 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002356EC addss xmm0, xmm1
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002356F0 movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x3Cu));  // 002356F5 movss xmm0, dword ptr [ecx+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002356FA mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 002356FF movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00235704 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235708 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x2Cu));  // 0023570C movss xmm1, dword ptr [ecx+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00235711 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235716 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 0023571A movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0023571F mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00235724 addss xmm0, xmm1
    W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 00235728 movss [edi+0x0C], xmm0
    c.esi = Pop(c);  // 0023572D pop esi
    return Ret(c);  // 0023572E ret
}

// R_OffsetTexCoords (00236560): (the surface; ebx, edi indexes; ecx, edx the offset and scale) the surface's texture
// coordinates scaled and moved
void R_OffsetTexCoords(X86Context& c) {
    Push(c, c.esi);  // 00236560 push esi
    c.esi = R32(c.esp + 0x8u);  // 00236561 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x24u);  // 00236565 mov eax, [esi+0x24]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x2u)))));  // 00236568 movsx esi, word ptr [esi+0x02]
    if (c.esi == 0) goto loc_0023659B;  // 0023656E jz 0x0023659B
loc_00236570:
    LoadSS(c, 1, R32(c.eax + c.ebx * 4));  // 00236570 movss xmm1, dword ptr [eax+ebx*4]
    LoadSS(c, 0, R32(c.eax + c.edi * 4));  // 00236575 movss xmm0, dword ptr [eax+edi*4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 0023657A mulss xmm1, [edx]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx));  // 0023657E addss xmm1, [ecx]
    W32(c.eax, c.xmm[1].u[0]);  // 00236582 movss [eax], xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x4u));  // 00236586 mulss xmm0, [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 0023658B addss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00236590 movss [eax+0x04], xmm0
    c.eax = c.eax + 0x8u;  // 00236595 add eax, 0x08
    c.esi = c.esi - 1u;  // 00236598 dec esi
    if (c.esi != 0) goto loc_00236570;  // 00236599 jnz 0x00236570
loc_0023659B:
    c.esi = Pop(c);  // 0023659B pop esi
    return Ret(c);  // 0023659C ret
}

// R_FindVisibleFacePlane (00237BD0): (eax the faces, edx the points) the first face whose plane distance passes the
// bound, else from 0x95E2C4
void R_FindVisibleFacePlane(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = 0u;  // 00237BD0 xor ecx, ecx
    ua = c.esi;
    Push(c, c.edi);  // 00237BD4 push edi
    if (int32_t(ua) <= 0) goto loc_00237C27;  // 00237BD5 jle 0x00237C27
    c.eax = c.eax + 0x8u;  // 00237BD7 add eax, 0x08
    c.ebx = c.ebx;  // 00237BDA lea ebx, [ebx]
loc_00237BE0:
    c.edi = uint32_t(R8(c.eax + 0x8u));  // 00237BE0 movzx edi, byte ptr [eax+0x08]
    LoadSS(c, 0, R32(c.edi + c.edx * 1));  // 00237BE4 movss xmm0, dword ptr [edi+edx*1]
    c.edi = uint32_t(R8(c.eax + 0x9u));  // 00237BE9 movzx edi, byte ptr [eax+0x09]
    LoadSS(c, 1, R32(c.edi + c.edx * 1));  // 00237BED movss xmm1, dword ptr [edi+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 00237BF2 mulss xmm1, [eax-0x04]
    c.edi = uint32_t(R8(c.eax + 0xAu));  // 00237BF7 movzx edi, byte ptr [eax+0x0A]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x8u));  // 00237BFB mulss xmm0, [eax-0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237C00 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edi + c.edx * 1));  // 00237C04 movss xmm1, dword ptr [edi+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00237C09 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237C0D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00237C11 movss xmm1, dword ptr [eax+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00237CAB;  // 00237C19 jnbe 0x00237CAB
    c.ecx = c.ecx + 1u;  // 00237C1F inc ecx
    c.eax = c.eax + 0x14u;  // 00237C20 add eax, 0x14
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00237BE0;  // 00237C25 jl 0x00237BE0
loc_00237C27:
    c.eax = R32(0x95E2C4u);  // 00237C27 mov eax, [0x0095E2C4]
    c.ecx = uint32_t(R8(c.eax + 0x12u));  // 00237C2C movzx ecx, byte ptr [eax+0x12]
    LoadSS(c, 0, R32(c.ecx + c.edx * 1));  // 00237C30 movss xmm0, dword ptr [ecx+edx*1]
    c.ecx = uint32_t(R8(c.eax + 0x11u));  // 00237C35 movzx ecx, byte ptr [eax+0x11]
    LoadSS(c, 1, R32(c.ecx + c.edx * 1));  // 00237C39 movss xmm1, dword ptr [ecx+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00237C3E mulss xmm1, [eax+0x04]
    c.ecx = uint32_t(R8(c.eax + 0x10u));  // 00237C43 movzx ecx, byte ptr [eax+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00237C47 mulss xmm0, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237C4C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + c.edx * 1));  // 00237C50 movss xmm1, dword ptr [ecx+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00237C55 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237C59 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 00237C5D movss xmm1, dword ptr [eax+0x0C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00237CAB;  // 00237C65 jnbe 0x00237CAB
    c.eax = R32(0x95E2C8u);  // 00237C67 mov eax, [0x0095E2C8]
    if (c.eax == 0) goto loc_00237CB2;  // 00237C6E jz 0x00237CB2
    c.ecx = uint32_t(R8(c.eax + 0x12u));  // 00237C70 movzx ecx, byte ptr [eax+0x12]
    LoadSS(c, 0, R32(c.ecx + c.edx * 1));  // 00237C74 movss xmm0, dword ptr [ecx+edx*1]
    c.ecx = uint32_t(R8(c.eax + 0x11u));  // 00237C79 movzx ecx, byte ptr [eax+0x11]
    LoadSS(c, 1, R32(c.ecx + c.edx * 1));  // 00237C7D movss xmm1, dword ptr [ecx+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00237C82 mulss xmm1, [eax+0x04]
    c.ecx = uint32_t(R8(c.eax + 0x10u));  // 00237C87 movzx ecx, byte ptr [eax+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00237C8B mulss xmm0, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237C90 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + c.edx * 1));  // 00237C94 movss xmm1, dword ptr [ecx+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00237C99 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237C9D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 00237CA1 movss xmm1, dword ptr [eax+0x0C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00237CB2;  // 00237CA9 jbe 0x00237CB2
loc_00237CAB:
    c.eax = 0x1u;  // 00237CAB mov eax, 0x01
    c.edi = Pop(c);  // 00237CB0 pop edi
    return Ret(c);  // 00237CB1 ret
loc_00237CB2:
    c.eax = 0u;  // 00237CB2 xor eax, eax
    c.edi = Pop(c);  // 00237CB4 pop edi
    return Ret(c);  // 00237CB5 ret
}

// G_FindEntityByNum (00248570): (eax the number; the out) true with the entity word written when found in the table at
// 0x985428 (count 0x985420)
void G_FindEntityByNum(X86Context& c) {
    c.ecx = R32(0x985420u);  // 00248570 mov ecx, [0x00985420]
    c.eax = 0u;  // 00248576 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0024858E;  // 0024857A jle 0x0024858E
    c.esp = c.esp;  // 0024857C lea esp, [esp]
loc_00248580:
    if (c.edx == R32(c.eax * 8 + 0x985424u)) goto loc_00248591;  // 00248587 jz 0x00248591
    c.eax = c.eax + 1u;  // 00248589 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00248580;  // 0024858C jl 0x00248580
loc_0024858E:
    SetLow8(c.eax, 0u);  // 0024858E xor al, al
    return Ret(c);  // 00248590 ret
loc_00248591:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 00248591 mov eax, [eax*8+0x985428]
    c.ecx = R32(c.esp + 0x4u);  // 00248598 mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 0024859C mov [ecx], eax
    SetLow8(c.eax, 0x1u);  // 0024859E mov al, 0x01
    return Ret(c);  // 002485A0 ret
}

// G_FindEntityByNumOr (002485B0): (esi the out; the default) as G_FindEntityByNum, the default written when not found
void G_FindEntityByNumOr(X86Context& c) {
    c.ecx = R32(0x985420u);  // 002485B0 mov ecx, [0x00985420]
    c.eax = 0u;  // 002485B6 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002485CE;  // 002485BA jle 0x002485CE
    c.esp = c.esp;  // 002485BC lea esp, [esp]
loc_002485C0:
    if (c.edx == R32(c.eax * 8 + 0x985424u)) goto loc_002485D7;  // 002485C7 jz 0x002485D7
    c.eax = c.eax + 1u;  // 002485C9 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002485C0;  // 002485CC jl 0x002485C0
loc_002485CE:
    c.ecx = R32(c.esp + 0x4u);  // 002485CE mov ecx, [esp+0x04]
    W32(c.esi, c.ecx);  // 002485D2 mov [esi], ecx
    c.eax = 0u;  // 002485D4 xor eax, eax
    return Ret(c);  // 002485D6 ret
loc_002485D7:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 002485D7 mov eax, [eax*8+0x985428]
    W32(c.esi, c.eax);  // 002485DE mov [esi], eax
    c.eax = 0x1u;  // 002485E0 mov eax, 0x01
    return Ret(c);  // 002485E5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00235030) { decomp::R_ProjectOntoAxes(ctx); }
DECOMP_FUNC(00235150) { decomp::R_TransformPointByAxis(ctx); }
DECOMP_FUNC(002353C0) { decomp::R_TransformVec4(ctx); }
DECOMP_FUNC(00235590) { decomp::R_TransformPoint43(ctx); }
DECOMP_FUNC(00236560) { decomp::R_OffsetTexCoords(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// R_OffsetIndices (002365E0): (eax the out, cx the base, edx the surface) the surface's index pairs copied with the
// base added
static void R_OffsetIndices(X86Context& c) {
    uint32_t ua = 0;
    ua = (c.ecx & 0xFFFF);
    Push(c, c.esi);  // 002365E3 push esi
    Push(c, c.edi);  // 002365E4 push edi
    c.esi = c.edx;  // 002365E5 mov esi, edx
    if (ua == 0) goto loc_0023662C;  // 002365E7 jz 0x0023662C
    c.ecx = (c.ecx & 0xFFFF);  // 002365E9 movzx ecx, cx
    c.edx = c.ecx;  // 002365EC mov edx, ecx
    c.edx = c.edx << 16u;  // 002365EE shl edx, 0x10
    c.edx = c.edx | c.ecx;  // 002365F1 or edx, ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 002365F3 mov ecx, [esi+0x1C]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 002365F6 movsx esi, word ptr [esi+0x04]
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 002365FA sar esi, 0x01
    c.esp = c.esp;  // 002365FC lea esp, [esp]
loc_00236600:
    c.edi = R32(c.ecx);  // 00236600 mov edi, [ecx]
    c.edi = c.edi + c.edx;  // 00236602 add edi, edx
    W32(c.eax, c.edi);  // 00236604 mov [eax], edi
    c.edi = R32(c.ecx + 0x4u);  // 00236606 mov edi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 00236609 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 0023660C add eax, 0x04
    c.edi = c.edi + c.edx;  // 0023660F add edi, edx
    W32(c.eax, c.edi);  // 00236611 mov [eax], edi
    c.edi = R32(c.ecx + 0x4u);  // 00236613 mov edi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 00236616 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 00236619 add eax, 0x04
    c.edi = c.edi + c.edx;  // 0023661C add edi, edx
    W32(c.eax, c.edi);  // 0023661E mov [eax], edi
    c.eax = c.eax + 0x4u;  // 00236620 add eax, 0x04
    c.ecx = c.ecx + 0x4u;  // 00236623 add ecx, 0x04
    c.esi = c.esi - 1u;  // 00236626 dec esi
    if (c.esi != 0) goto loc_00236600;  // 00236627 jnz 0x00236600
    c.edi = Pop(c);  // 00236629 pop edi
    c.esi = Pop(c);  // 0023662A pop esi
    return Ret(c);  // 0023662B ret
loc_0023662C:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 0023662C movsx ecx, word ptr [esi+0x04]
    c.esi = R32(c.esi + 0x1Cu);  // 00236630 mov esi, [esi+0x1C]
    c.ecx = c.ecx + c.ecx * 2;  // 00236633 lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 1u;  // 00236636 shl ecx, 0x01
    c.edi = c.eax;  // 00236638 mov edi, eax
    c.eax = c.ecx;  // 0023663A mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0023663C shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0023663F rep movsd
    c.ecx = c.eax;  // 00236641 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00236643 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00236646 rep movsb
    c.edi = Pop(c);  // 00236648 pop edi
    c.esi = Pop(c);  // 00236649 pop esi
    return Ret(c);  // 0023664A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002365E0) { decomp::exact::R_OffsetIndices(ctx); }
DECOMP_FUNC(00237BD0) { decomp::R_FindVisibleFacePlane(ctx); }
DECOMP_FUNC(00248570) { decomp::G_FindEntityByNum(ctx); }
DECOMP_FUNC(002485B0) { decomp::G_FindEntityByNumOr(ctx); }
