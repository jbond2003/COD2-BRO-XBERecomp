// renderer/tr_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// R_ClipPortalWinding (00238C50)
// eax the point count, then cdecl (int *count, points); the points 16 bytes apart. The registers the game leaves:
// eax the planes, ecx and edx by exit, xmm0-7 (lanes 1-3 zero) as its last loop leaves them.
void R_ClipPortalWinding(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x360u;  // 00238C50 sub esp, 0x360
    Push(c, c.ebx);  // 00238C56 push ebx
    Push(c, c.ebp);  // 00238C57 push ebp
    c.ebp = R32(c.esp + 0x370u);  // 00238C58 mov ebp, [esp+0x370]
    c.ebx = c.eax;  // 00238C5F mov ebx, eax
    c.eax = R32(0x95E6E0u);  // 00238C61 mov eax, [0x0095E6E0]
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00238C66 movss xmm0, dword ptr [eax+0x1C]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    Push(c, c.esi);  // 00238C72 push esi
    Push(c, c.edi);  // 00238C73 push edi
    if (!(fa > fb)) goto loc_002392B4;  // 00238C74 jbe 0x002392B4
    Push(c, 0x17Fu);  // 00238C7A push 0x17F
    Push(c, 0x83C504u);  // 00238C7F push 0x83C504
    c.ecx = c.ebx + c.ebx * 4 + 0x14u;  // 00238C84 lea ecx, [ebx+ebx*4+0x14]
    c.ecx = c.ecx << 2u;  // 00238C88 shl ecx, 0x02
    Push(c, 0x83C4F8u);  // 00238C8B push 0x83C4F8
    Push(c, c.ecx);  // 00238C90 push ecx
    CallAt(c, 0x00042C20, 0x00238C96);  // 00238C91 call 0x00042C20
    LoadSS(c, 6, R32(0x83EB20u));  // 00238C96 movss xmm6, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(0x83EB34u));  // 00238C9E movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 3, R32(0x95E2F4u));  // 00238CA6 movss xmm3, dword ptr [0x0095E2F4]
    LoadSS(c, 4, R32(0x95E2F0u));  // 00238CAE movss xmm4, dword ptr [0x0095E2F0]
    c.esp = c.esp + 0x10u;  // 00238CB6 add esp, 0x10
    c.edx = 0u;  // 00238CB9 xor edx, edx
    ua = c.ebx; ub = 0x4u;
    W32(c.esp + 0x24u, c.eax);  // 00238CBE mov [esp+0x24], eax
    c.xmm[7] = c.xmm[6];  // 00238CC2 movaps xmm7, xmm6
    W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 00238CC5 movss [esp+0x1C], xmm6
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00238CCB movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00238CD1 movss [esp+0x14], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002390B7;  // 00238CD7 jl 0x002390B7
    c.ecx = c.ebx - 0x4u;  // 00238CDD lea ecx, [ebx-0x04]
    c.ecx = c.ecx >> 2u;  // 00238CE0 shr ecx, 0x02
    c.ecx = c.ecx + 1u;  // 00238CE3 inc ecx
    c.eax = c.ebp + 0x4u;  // 00238CE4 lea eax, [ebp+0x04]
    c.edx = c.ecx * 4;  // 00238CE7 lea edx, [ecx*4]
    // 00238CEE mov edi, edi (filler)
loc_00238CF0:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00238CF0 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E310u));  // 00238CF5 mulss xmm0, [0x0095E310]
    LoadSS(c, 1, R32(c.eax));  // 00238CFD movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E30Cu));  // 00238D01 mulss xmm1, [0x0095E30C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238D09 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E308u));  // 00238D0D movss xmm1, dword ptr [0x0095E308]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 00238D15 mulss xmm1, [eax-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238D1A addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E314u));  // 00238D1E addss xmm0, [0x0095E314]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) goto loc_00238DE1;  // 00238D2D jnbe 0x00238DE1
    LoadSS(c, 1, R32(c.eax));  // 00238D33 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2DCu));  // 00238D37 mulss xmm1, [0x0095E2DC]
    c.xmm[2] = c.xmm[6];  // 00238D3F movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 00238D42 divss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00238D46 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E2E0u));  // 00238D4B mulss xmm0, [0x0095E2E0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238D53 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E2D8u));  // 00238D57 movss xmm1, dword ptr [0x0095E2D8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 00238D5F mulss xmm1, [eax-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238D64 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00238D68 movss xmm1, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E2E4u));  // 00238D6D addss xmm0, [0x0095E2E4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00238D75 mulss xmm1, xmm4
    LoadSS(c, 4, R32(c.eax));  // 00238D79 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x95E2ECu));  // 00238D7D mulss xmm4, [0x0095E2EC]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00238D85 addss xmm1, xmm4
    LoadSS(c, 4, R32(0x95E2E8u));  // 00238D89 movss xmm4, dword ptr [0x0095E2E8]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.eax - 0x4u));  // 00238D91 mulss xmm4, [eax-0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00238D96 addss xmm1, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00238D9A mulss xmm0, xmm2
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00238DA1 addss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00238DA5 mulss xmm1, xmm2
    if (fa > fb) {  // 00238DA9 jbe 0x00238DAE
        c.xmm[7] = c.xmm[0];  // 00238DAB movaps xmm7, xmm0
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00238DB3 jbe 0x00238DBB
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00238DB5 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00238DBB movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00238DC4 jbe 0x00238DCC
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00238DC6 movss [esp+0x1C], xmm1
    }
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x14u);
    LoadSS(c, 4, R32(0x95E2F0u));  // 00238DD1 movss xmm4, dword ptr [0x0095E2F0]
    if (!(fa > fb)) goto loc_00238DE1;  // 00238DD9 jbe 0x00238DE1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00238DDB movss [esp+0x14], xmm1
loc_00238DE1:
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00238DE1 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E308u));  // 00238DE6 mulss xmm0, [0x0095E308]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 00238DEE movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E310u));  // 00238DF3 mulss xmm1, [0x0095E310]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238DFB addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E30Cu));  // 00238DFF movss xmm1, dword ptr [0x0095E30C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00238E07 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238E0C addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E314u));  // 00238E10 addss xmm0, [0x0095E314]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) goto loc_00238ECD;  // 00238E1F jnbe 0x00238ECD
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 00238E25 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E0u));  // 00238E2A mulss xmm1, [0x0095E2E0]
    LoadSS(c, 5, R32(c.eax + 0x14u));  // 00238E32 movss xmm5, dword ptr [eax+0x14]
    c.xmm[2] = c.xmm[6];  // 00238E37 movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 00238E3A divss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00238E3E movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E2D8u));  // 00238E43 mulss xmm0, [0x0095E2D8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238E4B addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E2DCu));  // 00238E4F movss xmm1, dword ptr [0x0095E2DC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00238E57 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238E5C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 00238E60 movss xmm1, dword ptr [eax+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E8u));  // 00238E65 mulss xmm1, [0x0095E2E8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E2E4u));  // 00238E6D addss xmm0, [0x0095E2E4]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00238E75 mulss xmm5, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00238E79 addss xmm1, xmm5
    LoadSS(c, 5, R32(0x95E2ECu));  // 00238E7D movss xmm5, dword ptr [0x0095E2EC]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.eax + 0x10u));  // 00238E85 mulss xmm5, [eax+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00238E8A addss xmm1, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00238E8E mulss xmm0, xmm2
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00238E95 addss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00238E99 mulss xmm1, xmm2
    if (fa > fb) {  // 00238E9D jbe 0x00238EA2
        c.xmm[7] = c.xmm[0];  // 00238E9F movaps xmm7, xmm0
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00238EA7 jbe 0x00238EAF
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00238EA9 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00238EAF movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00238EB8 jbe 0x00238EC0
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00238EBA movss [esp+0x1C], xmm1
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_00238ECD;  // 00238EC5 jbe 0x00238ECD
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00238EC7 movss [esp+0x14], xmm1
loc_00238ECD:
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00238ECD movss xmm0, dword ptr [eax+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E308u));  // 00238ED2 mulss xmm0, [0x0095E308]
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 00238EDA movss xmm1, dword ptr [eax+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E310u));  // 00238EDF mulss xmm1, [0x0095E310]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238EE7 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E30Cu));  // 00238EEB movss xmm1, dword ptr [0x0095E30C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x20u));  // 00238EF3 mulss xmm1, [eax+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238EF8 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E314u));  // 00238EFC addss xmm0, [0x0095E314]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) goto loc_00238FB9;  // 00238F0B jnbe 0x00238FB9
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 00238F11 movss xmm1, dword ptr [eax+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E0u));  // 00238F16 mulss xmm1, [0x0095E2E0]
    LoadSS(c, 5, R32(c.eax + 0x24u));  // 00238F1E movss xmm5, dword ptr [eax+0x24]
    c.xmm[2] = c.xmm[6];  // 00238F23 movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 00238F26 divss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00238F2A movss xmm0, dword ptr [eax+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E2D8u));  // 00238F2F mulss xmm0, [0x0095E2D8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238F37 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E2DCu));  // 00238F3B movss xmm1, dword ptr [0x0095E2DC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x20u));  // 00238F43 mulss xmm1, [eax+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238F48 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 00238F4C movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E8u));  // 00238F51 mulss xmm1, [0x0095E2E8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E2E4u));  // 00238F59 addss xmm0, [0x0095E2E4]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00238F61 mulss xmm5, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00238F65 addss xmm1, xmm5
    LoadSS(c, 5, R32(0x95E2ECu));  // 00238F69 movss xmm5, dword ptr [0x0095E2EC]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.eax + 0x20u));  // 00238F71 mulss xmm5, [eax+0x20]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00238F76 addss xmm1, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00238F7A mulss xmm0, xmm2
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00238F81 addss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00238F85 mulss xmm1, xmm2
    if (fa > fb) {  // 00238F89 jbe 0x00238F8E
        c.xmm[7] = c.xmm[0];  // 00238F8B movaps xmm7, xmm0
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00238F93 jbe 0x00238F9B
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00238F95 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00238F9B movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00238FA4 jbe 0x00238FAC
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00238FA6 movss [esp+0x1C], xmm1
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_00238FB9;  // 00238FB1 jbe 0x00238FB9
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00238FB3 movss [esp+0x14], xmm1
loc_00238FB9:
    LoadSS(c, 0, R32(c.eax + 0x2Cu));  // 00238FB9 movss xmm0, dword ptr [eax+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E308u));  // 00238FBE mulss xmm0, [0x0095E308]
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 00238FC6 movss xmm1, dword ptr [eax+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E310u));  // 00238FCB mulss xmm1, [0x0095E310]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238FD3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x30u));  // 00238FD7 movss xmm1, dword ptr [eax+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E30Cu));  // 00238FDC mulss xmm1, [0x0095E30C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238FE4 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E314u));  // 00238FE8 addss xmm0, [0x0095E314]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) goto loc_002390AD;  // 00238FF7 jnbe 0x002390AD
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 00238FFD movss xmm1, dword ptr [eax+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E0u));  // 00239002 mulss xmm1, [0x0095E2E0]
    LoadSS(c, 5, R32(c.eax + 0x34u));  // 0023900A movss xmm5, dword ptr [eax+0x34]
    c.xmm[2] = c.xmm[6];  // 0023900F movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 00239012 divss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0x2Cu));  // 00239016 movss xmm0, dword ptr [eax+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E2D8u));  // 0023901B mulss xmm0, [0x0095E2D8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239023 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x30u));  // 00239027 movss xmm1, dword ptr [eax+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2DCu));  // 0023902C mulss xmm1, [0x0095E2DC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239034 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x2Cu));  // 00239038 movss xmm1, dword ptr [eax+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E8u));  // 0023903D mulss xmm1, [0x0095E2E8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E2E4u));  // 00239045 addss xmm0, [0x0095E2E4]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0023904D mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.eax + 0x30u));  // 00239051 movss xmm4, dword ptr [eax+0x30]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x95E2ECu));  // 00239056 mulss xmm4, [0x0095E2EC]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0023905E addss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00239062 addss xmm1, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239066 mulss xmm0, xmm2
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0023906D addss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00239071 mulss xmm1, xmm2
    if (fa > fb) {  // 00239075 jbe 0x0023907A
        c.xmm[7] = c.xmm[0];  // 00239077 movaps xmm7, xmm0
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 0023907F jbe 0x00239087
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00239081 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00239087 movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00239090 jbe 0x00239098
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00239092 movss [esp+0x1C], xmm1
    }
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x14u);
    LoadSS(c, 4, R32(0x95E2F0u));  // 0023909D movss xmm4, dword ptr [0x0095E2F0]
    if (!(fa > fb)) goto loc_002390AD;  // 002390A5 jbe 0x002390AD
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002390A7 movss [esp+0x14], xmm1
loc_002390AD:
    c.eax = c.eax + 0x40u;  // 002390AD add eax, 0x40
    c.ecx = c.ecx - 1u;  // 002390B0 dec ecx
    if (c.ecx != 0) goto loc_00238CF0;  // 002390B1 jnz 0x00238CF0
loc_002390B7:
    if (int32_t(c.edx) >= int32_t(c.ebx)) goto loc_002391C3;  // 002390B9 jnl 0x002391C3
    c.eax = c.edx;  // 002390BF mov eax, edx
    c.eax = c.eax << 4u;  // 002390C1 shl eax, 0x04
    c.ecx = c.ebx;  // 002390C4 mov ecx, ebx
    c.eax = c.eax + c.ebp * 1 + 0x4u;  // 002390C6 lea eax, [eax+ebp*1+0x04]
    c.ecx = c.ecx - c.edx;  // 002390CA sub ecx, edx
    // 002390CC lea esp, [esp] (filler)
loc_002390D0:
    LoadSS(c, 0, R32(c.eax));  // 002390D0 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E30Cu));  // 002390D4 mulss xmm0, [0x0095E30C]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002390DC movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E310u));  // 002390E1 mulss xmm1, [0x0095E310]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002390E9 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E308u));  // 002390ED movss xmm1, dword ptr [0x0095E308]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 002390F5 mulss xmm1, [eax-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002390FA addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E314u));  // 002390FE addss xmm0, [0x0095E314]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) goto loc_002391B9;  // 0023910D jnbe 0x002391B9
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00239113 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2E0u));  // 00239118 mulss xmm1, [0x0095E2E0]
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 00239120 movss xmm5, dword ptr [eax+0x04]
    c.xmm[2] = c.xmm[6];  // 00239125 movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 00239128 divss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax));  // 0023912C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E2DCu));  // 00239130 mulss xmm0, [0x0095E2DC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239138 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E2D8u));  // 0023913C movss xmm1, dword ptr [0x0095E2D8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x4u));  // 00239144 mulss xmm1, [eax-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239149 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0023914D movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E2ECu));  // 00239151 mulss xmm1, [0x0095E2EC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E2E4u));  // 00239159 addss xmm0, [0x0095E2E4]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00239161 mulss xmm5, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00239165 addss xmm1, xmm5
    LoadSS(c, 5, R32(0x95E2E8u));  // 00239169 movss xmm5, dword ptr [0x0095E2E8]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.eax - 0x4u));  // 00239171 mulss xmm5, [eax-0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00239176 addss xmm1, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023917A mulss xmm0, xmm2
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00239181 addss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00239185 mulss xmm1, xmm2
    if (fa > fb) {  // 00239189 jbe 0x0023918E
        c.xmm[7] = c.xmm[0];  // 0023918B movaps xmm7, xmm0
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00239193 jbe 0x0023919B
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00239195 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0023919B movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002391A4 jbe 0x002391AC
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002391A6 movss [esp+0x1C], xmm1
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_002391B9;  // 002391B1 jbe 0x002391B9
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002391B3 movss [esp+0x14], xmm1
loc_002391B9:
    c.eax = c.eax + 0x10u;  // 002391B9 add eax, 0x10
    c.ecx = c.ecx - 1u;  // 002391BC dec ecx
    if (c.ecx != 0) goto loc_002390D0;  // 002391BD jnz 0x002390D0
loc_002391C3:
    c.eax = 0u;  // 002391C3 xor eax, eax
    c.ecx = c.esp + 0x2Cu;  // 002391C5 lea ecx, [esp+0x2C]
    // 002391C9 lea esp, [esp] (filler)
loc_002391D0:
    ua = c.eax; ub = 0x2u;
    c.xmm[5] = c.xmm[7];  // 002391D3 movaps xmm5, xmm7
    if (int32_t(ua) >= int32_t(ub)) {  // 002391D6 jl 0x002391DE
        LoadSS(c, 5, R32(c.esp + 0x10u));  // 002391D8 movss xmm5, dword ptr [esp+0x10]
    }
    if (c.eax != 0x1u) {  // 002391E1 jz 0x002391EE
        ua = c.eax; ub = 0x2u;
        LoadSS(c, 4, R32(c.esp + 0x14u));  // 002391E6 movss xmm4, dword ptr [esp+0x14]
        if (ua != ub) goto loc_002391F4;  // 002391EC jnz 0x002391F4
    }
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 002391EE movss xmm4, dword ptr [esp+0x1C]
loc_002391F4:
    LoadSS(c, 0, R32(0x95E328u));  // 002391F4 movss xmm0, dword ptr [0x0095E328]
    LoadSS(c, 1, R32(0x95E318u));  // 002391FC movss xmm1, dword ptr [0x0095E318]
    LoadSS(c, 2, R32(0x95E31Cu));  // 00239204 movss xmm2, dword ptr [0x0095E31C]
    LoadSS(c, 3, R32(0x95E320u));  // 0023920C movss xmm3, dword ptr [0x0095E320]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00239214 mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00239218 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023921C addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E32Cu));  // 00239220 movss xmm1, dword ptr [0x0095E32C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x95E348u));  // 00239228 addss xmm0, [0x0095E348]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00239230 mulss xmm1, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00239234 mulss xmm2, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00239238 addss xmm1, xmm2
    LoadSS(c, 2, R32(0x95E330u));  // 0023923C movss xmm2, dword ptr [0x0095E330]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x95E34Cu));  // 00239244 addss xmm1, [0x0095E34C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0023924C mulss xmm2, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 00239250 mulss xmm3, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00239254 addss xmm2, xmm3
    LoadSS(c, 3, R32(0x95E334u));  // 00239258 movss xmm3, dword ptr [0x0095E334]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x95E350u));  // 00239260 addss xmm2, [0x0095E350]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00239268 mulss xmm3, xmm4
    LoadSS(c, 4, R32(0x95E324u));  // 0023926C movss xmm4, dword ptr [0x0095E324]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00239274 mulss xmm4, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00239278 addss xmm3, xmm4
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(0x95E354u));  // 0023927C addss xmm3, [0x0095E354]
    c.xmm[4] = c.xmm[6];  // 00239284 movaps xmm4, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 00239287 divss xmm4, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0023928B mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0023928F mulss xmm1, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00239293 mulss xmm2, xmm4
    W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 00239297 movss [ecx-0x04], xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 0023929C movss [ecx], xmm1
    W32(c.ecx + 0x4u, c.xmm[2].u[0]);  // 002392A0 movss [ecx+0x04], xmm2
    c.eax = c.eax + 1u;  // 002392A5 inc eax
    c.ecx = c.ecx + 0xCu;  // 002392A6 add ecx, 0x0C
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_002391D0;  // 002392AC jl 0x002391D0
    goto loc_002392D6;  // 002392B2 jmp 0x002392D6
loc_002392B4:
    Push(c, 0x1B4u);  // 002392B4 push 0x1B4
    Push(c, 0x83C504u);  // 002392B9 push 0x83C504
    c.ecx = c.ebx + c.ebx * 4;  // 002392BE lea ecx, [ebx+ebx*4]
    c.ecx = c.ecx << 2u;  // 002392C1 shl ecx, 0x02
    Push(c, 0x83534Cu);  // 002392C4 push 0x83534C
    Push(c, c.ecx);  // 002392C9 push ecx
    CallAt(c, 0x00042C20, 0x002392CF);  // 002392CA call 0x00042C20
    c.esp = c.esp + 0x10u;  // 002392CF add esp, 0x10
    W32(c.esp + 0x24u, c.eax);  // 002392D2 mov [esp+0x24], eax
loc_002392D6:
    LoadSS(c, 5, R32(0x95E248u));  // 002392D6 movss xmm5, dword ptr [0x0095E248]
    LoadSS(c, 7, R32(0x95E240u));  // 002392DE movss xmm7, dword ptr [0x0095E240]
    c.edi = 0u;  // 002392E6 xor edi, edi
    c.edx = 0u;  // 002392E8 xor edx, edx
    if (int32_t(c.ebx) < int32_t(0x4u)) goto loc_002393CB;  // 002392ED jl 0x002393CB
    c.esi = c.ebx - 0x4u;  // 002392F3 lea esi, [ebx-0x04]
    c.esi = c.esi >> 2u;  // 002392F6 shr esi, 0x02
    c.esi = c.esi + 1u;  // 002392F9 inc esi
    c.ecx = c.esp + 0x68u;  // 002392FA lea ecx, [esp+0x68]
    c.eax = c.ebp + 0x8u;  // 002392FE lea eax, [ebp+0x08]
    c.edx = c.esi * 4;  // 00239301 lea edx, [esi*4]
    goto loc_00239310;  // 00239308 jmp 0x00239310
loc_00239310:
    LoadSS(c, 0, R32(c.eax - 0x8u));  // 00239310 movss xmm0, dword ptr [eax-0x08]
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 00239315 movss xmm1, dword ptr [eax-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 0023931A subss xmm0, xmm7
    W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 0023931E movss [ecx-0x04], xmm0
    LoadSS(c, 0, R32(0x95E244u));  // 00239323 movss xmm0, dword ptr [0x0095E244]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0023932B subss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 0023932F movss [ecx], xmm1
    LoadSS(c, 1, R32(c.eax));  // 00239333 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00239337 subss xmm1, xmm5
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 0023933B movss [ecx+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00239340 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00239345 subss xmm1, xmm7
    W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 00239349 movss [ecx+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 0023934E movss xmm1, dword ptr [eax+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00239353 subss xmm1, xmm0
    W32(c.ecx + 0xCu, c.xmm[1].u[0]);  // 00239357 movss [ecx+0x0C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 0023935C movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00239361 subss xmm1, xmm5
    W32(c.ecx + 0x10u, c.xmm[1].u[0]);  // 00239365 movss [ecx+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0023936A movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0023936F subss xmm1, xmm7
    W32(c.ecx + 0x14u, c.xmm[1].u[0]);  // 00239373 movss [ecx+0x14], xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 00239378 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0023937D subss xmm1, xmm0
    W32(c.ecx + 0x18u, c.xmm[1].u[0]);  // 00239381 movss [ecx+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 00239386 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 0023938B subss xmm1, xmm5
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 0023938F movss [ecx+0x1C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 00239394 movss xmm1, dword ptr [eax+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00239399 subss xmm1, xmm7
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 0023939D movss [ecx+0x20], xmm1
    LoadSS(c, 1, R32(c.eax + 0x2Cu));  // 002393A2 movss xmm1, dword ptr [eax+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002393A7 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 002393AB movss xmm0, dword ptr [eax+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 002393B0 subss xmm0, xmm5
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 002393B4 movss [ecx+0x24], xmm1
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 002393B9 movss [ecx+0x28], xmm0
    c.eax = c.eax + 0x40u;  // 002393BE add eax, 0x40
    c.ecx = c.ecx + 0x30u;  // 002393C1 add ecx, 0x30
    c.esi = c.esi - 1u;  // 002393C4 dec esi
    if (c.esi != 0) goto loc_00239310;  // 002393C5 jnz 0x00239310
loc_002393CB:
    if (int32_t(c.edx) >= int32_t(c.ebx)) goto loc_00239425;  // 002393CD jnl 0x00239425
    c.eax = c.edx;  // 002393CF mov eax, edx
    c.esi = c.ebx;  // 002393D1 mov esi, ebx
    c.ecx = c.edx + c.edx * 2;  // 002393D3 lea ecx, [edx+edx*2]
    c.eax = c.eax << 4u;  // 002393D6 shl eax, 0x04
    c.esi = c.esi - c.edx;  // 002393D9 sub esi, edx
    c.ecx = c.esp + c.ecx * 4 + 0x68u;  // 002393DB lea ecx, [esp+ecx*4+0x68]
    c.eax = c.eax + c.ebp * 1 + 0x8u;  // 002393DF lea eax, [eax+ebp*1+0x08]
    c.edx = c.edx + c.esi;  // 002393E3 add edx, esi
    goto loc_002393F0;  // 002393E5 jmp 0x002393F0
loc_002393F0:
    LoadSS(c, 0, R32(c.eax - 0x8u));  // 002393F0 movss xmm0, dword ptr [eax-0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002393F5 subss xmm0, xmm7
    W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 002393F9 movss [ecx-0x04], xmm0
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 002393FE movss xmm0, dword ptr [eax-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x95E244u);  // 00239403 subss xmm0, [0x0095E244]
    W32(c.ecx, c.xmm[0].u[0]);  // 0023940B movss [ecx], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0023940F movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00239413 subss xmm0, xmm5
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00239417 movss [ecx+0x04], xmm0
    c.eax = c.eax + 0x10u;  // 0023941C add eax, 0x10
    c.ecx = c.ecx + 0xCu;  // 0023941F add ecx, 0x0C
    c.esi = c.esi - 1u;  // 00239422 dec esi
    if (c.esi != 0) goto loc_002393F0;  // 00239423 jnz 0x002393F0
loc_00239425:
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00239425 movss xmm0, dword ptr [esp+0x64]
    LoadSS(c, 1, R32(0x83EB24u));  // 0023942B movss xmm1, dword ptr [0x0083EB24]
    LoadSS(c, 2, R32(0x83EAF4u));  // 00239433 movss xmm2, dword ptr [0x0083EAF4]
    c.eax = c.edx + c.edx * 2;  // 0023943B lea eax, [edx+edx*2]
    c.eax = c.eax << 2u;  // 0023943E shl eax, 0x02
    W32(c.esp + c.eax * 1 + 0x64u, c.xmm[0].u[0]);  // 00239441 movss [esp+eax*1+0x64], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 00239447 movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + c.eax * 1 + 0x68u, c.xmm[0].u[0]);  // 0023944D movss [esp+eax*1+0x68], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00239453 movss xmm0, dword ptr [esp+0x6C]
    c.edx = 0u;  // 00239459 xor edx, edx
    ua = c.ebx; ub = 0x4u;
    W32(c.esp + c.eax * 1 + 0x6Cu, c.xmm[0].u[0]);  // 0023945E movss [esp+eax*1+0x6C], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_00239939;  // 00239464 jl 0x00239939
    c.ecx = c.ebx - 0x4u;  // 0023946A lea ecx, [ebx-0x04]
    c.ecx = c.ecx >> 2u;  // 0023946D shr ecx, 0x02
    c.eax = 0u;  // 00239470 xor eax, eax
    c.ecx = c.ecx + 1u;  // 00239472 inc ecx
    c.edx = c.ecx * 4;  // 00239473 lea edx, [ecx*4]
    // 0023947A lea ebx, [ebx] (filler)
loc_00239480:
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x74u));  // 00239480 movss xmm0, dword ptr [esp+eax*1+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x6Cu));  // 00239486 mulss xmm0, [esp+eax*1+0x6C]
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x78u));  // 0023948C movss xmm3, dword ptr [esp+eax*1+0x78]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x68u));  // 00239492 mulss xmm3, [esp+eax*1+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239498 subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x1F0u, c.xmm[0].u[0]);  // 0023949C movss [esp+eax*1+0x1F0], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x78u));  // 002394A5 movss xmm0, dword ptr [esp+eax*1+0x78]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x64u));  // 002394AB mulss xmm0, [esp+eax*1+0x64]
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x6Cu));  // 002394B1 movss xmm3, dword ptr [esp+eax*1+0x6C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x70u));  // 002394B7 mulss xmm3, [esp+eax*1+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002394BD subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x1F4u, c.xmm[0].u[0]);  // 002394C1 movss [esp+eax*1+0x1F4], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x70u));  // 002394CA movss xmm0, dword ptr [esp+eax*1+0x70]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x68u));  // 002394D0 mulss xmm0, [esp+eax*1+0x68]
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x64u));  // 002394D6 movss xmm3, dword ptr [esp+eax*1+0x64]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x74u));  // 002394DC mulss xmm3, [esp+eax*1+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002394E2 subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x1F8u, c.xmm[0].u[0]);  // 002394E6 movss [esp+eax*1+0x1F8], xmm0
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1F4u));  // 002394EF movss xmm3, dword ptr [esp+eax*1+0x1F4]
    LoadSS(c, 4, R32(c.esp + c.eax * 1 + 0x1F0u));  // 002394F8 movss xmm4, dword ptr [esp+eax*1+0x1F0]
    c.xmm[6] = c.xmm[3];  // 00239501 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00239504 mulss xmm6, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00239508 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0023950C addss xmm0, xmm6
    c.xmm[3] = c.xmm[4];  // 00239510 movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00239513 mulss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00239517 addss xmm0, xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0023951B movss [esp+0x20], xmm0
    c.esi = R32(c.esp + 0x20u);  // 00239521 mov esi, [esp+0x20]
    c.xmm[3] = c.xmm[0];  // 00239525 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00239528 mulss xmm3, xmm1
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 0023952C sar esi, 0x01
    c.ebp = 0x5F3759DFu;  // 0023952E mov ebp, 0x5F3759DF
    c.ebp = c.ebp - c.esi;  // 00239533 sub ebp, esi
    W32(c.esp + 0x18u, c.ebp);  // 00239535 mov [esp+0x18], ebp
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 00239539 movss xmm4, dword ptr [esp+0x18]
    c.xmm[6] = c.xmm[4];  // 0023953F movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00239542 mulss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00239546 mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1F0u));  // 0023954A movss xmm3, dword ptr [esp+eax*1+0x1F0]
    c.xmm[0] = c.xmm[2];  // 00239553 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00239556 subss xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0023955A mulss xmm0, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023955E mulss xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x1F0u, c.xmm[3].u[0]);  // 00239562 movss [esp+eax*1+0x1F0], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1F4u));  // 0023956B movss xmm3, dword ptr [esp+eax*1+0x1F4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00239574 mulss xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x1F4u, c.xmm[3].u[0]);  // 00239578 movss [esp+eax*1+0x1F4], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1F8u));  // 00239581 movss xmm3, dword ptr [esp+eax*1+0x1F8]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023958A mulss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x78u));  // 0023958E movss xmm0, dword ptr [esp+eax*1+0x78]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x80u));  // 00239594 mulss xmm0, [esp+eax*1+0x80]
    W32(c.esp + c.eax * 1 + 0x1F8u, c.xmm[3].u[0]);  // 0023959D movss [esp+eax*1+0x1F8], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x84u));  // 002395A6 movss xmm3, dword ptr [esp+eax*1+0x84]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x74u));  // 002395AF mulss xmm3, [esp+eax*1+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002395B5 subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x78u));  // 002395B9 movss xmm3, dword ptr [esp+eax*1+0x78]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x7Cu));  // 002395BF mulss xmm3, [esp+eax*1+0x7C]
    W32(c.esp + c.eax * 1 + 0x1FCu, c.xmm[0].u[0]);  // 002395C5 movss [esp+eax*1+0x1FC], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x84u));  // 002395CE movss xmm0, dword ptr [esp+eax*1+0x84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x70u));  // 002395D7 mulss xmm0, [esp+eax*1+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002395DD subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x80u));  // 002395E1 movss xmm3, dword ptr [esp+eax*1+0x80]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x70u));  // 002395EA mulss xmm3, [esp+eax*1+0x70]
    W32(c.esp + c.eax * 1 + 0x200u, c.xmm[0].u[0]);  // 002395F0 movss [esp+eax*1+0x200], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x74u));  // 002395F9 movss xmm0, dword ptr [esp+eax*1+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x7Cu));  // 002395FF mulss xmm0, [esp+eax*1+0x7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239605 subss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 00239609 movaps xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x204u, c.xmm[0].u[0]);  // 0023960C movss [esp+eax*1+0x204], xmm0
    LoadSS(c, 4, R32(c.esp + c.eax * 1 + 0x200u));  // 00239615 movss xmm4, dword ptr [esp+eax*1+0x200]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x1FCu));  // 0023961E movss xmm0, dword ptr [esp+eax*1+0x1FC]
    c.xmm[6] = c.xmm[3];  // 00239627 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0023962A mulss xmm6, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0023962E mulss xmm0, xmm0
    c.xmm[3] = c.xmm[4];  // 00239632 movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00239635 mulss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00239639 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0023963D addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 00239641 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00239644 mulss xmm3, xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00239648 movss [esp+0x20], xmm0
    c.esi = R32(c.esp + 0x20u);  // 0023964E mov esi, [esp+0x20]
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 00239652 sar esi, 0x01
    c.ebp = 0x5F3759DFu;  // 00239654 mov ebp, 0x5F3759DF
    c.ebp = c.ebp - c.esi;  // 00239659 sub ebp, esi
    W32(c.esp + 0x18u, c.ebp);  // 0023965B mov [esp+0x18], ebp
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 0023965F movss xmm4, dword ptr [esp+0x18]
    c.xmm[6] = c.xmm[4];  // 00239665 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00239668 mulss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0023966C mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1FCu));  // 00239670 movss xmm3, dword ptr [esp+eax*1+0x1FC]
    c.xmm[0] = c.xmm[2];  // 00239679 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0023967C subss xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00239680 mulss xmm0, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00239684 mulss xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x1FCu, c.xmm[3].u[0]);  // 00239688 movss [esp+eax*1+0x1FC], xmm3
    c.xmm[3] = c.xmm[0];  // 00239691 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x200u));  // 00239694 mulss xmm3, [esp+eax*1+0x200]
    W32(c.esp + c.eax * 1 + 0x200u, c.xmm[3].u[0]);  // 0023969D movss [esp+eax*1+0x200], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x204u));  // 002396A6 movss xmm3, dword ptr [esp+eax*1+0x204]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002396AF mulss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x84u));  // 002396B3 movss xmm0, dword ptr [esp+eax*1+0x84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x8Cu));  // 002396BC mulss xmm0, [esp+eax*1+0x8C]
    W32(c.esp + c.eax * 1 + 0x204u, c.xmm[3].u[0]);  // 002396C5 movss [esp+eax*1+0x204], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x90u));  // 002396CE movss xmm3, dword ptr [esp+eax*1+0x90]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x80u));  // 002396D7 mulss xmm3, [esp+eax*1+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002396E0 subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x88u));  // 002396E4 movss xmm3, dword ptr [esp+eax*1+0x88]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x84u));  // 002396ED mulss xmm3, [esp+eax*1+0x84]
    W32(c.esp + c.eax * 1 + 0x208u, c.xmm[0].u[0]);  // 002396F6 movss [esp+eax*1+0x208], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x90u));  // 002396FF movss xmm0, dword ptr [esp+eax*1+0x90]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x7Cu));  // 00239708 mulss xmm0, [esp+eax*1+0x7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0023970E subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x8Cu));  // 00239712 movss xmm3, dword ptr [esp+eax*1+0x8C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x7Cu));  // 0023971B mulss xmm3, [esp+eax*1+0x7C]
    W32(c.esp + c.eax * 1 + 0x20Cu, c.xmm[0].u[0]);  // 00239721 movss [esp+eax*1+0x20C], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x88u));  // 0023972A movss xmm0, dword ptr [esp+eax*1+0x88]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x80u));  // 00239733 mulss xmm0, [esp+eax*1+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0023973C subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x210u, c.xmm[0].u[0]);  // 00239740 movss [esp+eax*1+0x210], xmm0
    LoadSS(c, 4, R32(c.esp + c.eax * 1 + 0x20Cu));  // 00239749 movss xmm4, dword ptr [esp+eax*1+0x20C]
    c.xmm[3] = c.xmm[0];  // 00239752 movaps xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x208u));  // 00239755 movss xmm0, dword ptr [esp+eax*1+0x208]
    c.xmm[6] = c.xmm[3];  // 0023975E movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00239761 mulss xmm6, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00239765 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00239769 addss xmm0, xmm6
    c.xmm[3] = c.xmm[4];  // 0023976D movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00239770 mulss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00239774 addss xmm0, xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00239778 movss [esp+0x20], xmm0
    c.esi = R32(c.esp + 0x20u);  // 0023977E mov esi, [esp+0x20]
    c.xmm[3] = c.xmm[0];  // 00239782 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00239785 mulss xmm3, xmm1
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 00239789 sar esi, 0x01
    c.ebp = 0x5F3759DFu;  // 0023978B mov ebp, 0x5F3759DF
    c.ebp = c.ebp - c.esi;  // 00239790 sub ebp, esi
    W32(c.esp + 0x18u, c.ebp);  // 00239792 mov [esp+0x18], ebp
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 00239796 movss xmm4, dword ptr [esp+0x18]
    c.xmm[6] = c.xmm[4];  // 0023979C movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0023979F mulss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 002397A3 mulss xmm6, xmm3
    c.xmm[0] = c.xmm[2];  // 002397A7 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 002397AA subss xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002397AE mulss xmm0, xmm4
    c.xmm[3] = c.xmm[0];  // 002397B2 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x208u));  // 002397B5 mulss xmm3, [esp+eax*1+0x208]
    W32(c.esp + c.eax * 1 + 0x208u, c.xmm[3].u[0]);  // 002397BE movss [esp+eax*1+0x208], xmm3
    c.xmm[3] = c.xmm[0];  // 002397C7 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x20Cu));  // 002397CA mulss xmm3, [esp+eax*1+0x20C]
    W32(c.esp + c.eax * 1 + 0x20Cu, c.xmm[3].u[0]);  // 002397D3 movss [esp+eax*1+0x20C], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x210u));  // 002397DC movss xmm3, dword ptr [esp+eax*1+0x210]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002397E5 mulss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x90u));  // 002397E9 movss xmm0, dword ptr [esp+eax*1+0x90]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x98u));  // 002397F2 mulss xmm0, [esp+eax*1+0x98]
    W32(c.esp + c.eax * 1 + 0x210u, c.xmm[3].u[0]);  // 002397FB movss [esp+eax*1+0x210], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x9Cu));  // 00239804 movss xmm3, dword ptr [esp+eax*1+0x9C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x8Cu));  // 0023980D mulss xmm3, [esp+eax*1+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239816 subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x214u, c.xmm[0].u[0]);  // 0023981A movss [esp+eax*1+0x214], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x88u));  // 00239823 movss xmm0, dword ptr [esp+eax*1+0x88]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x9Cu));  // 0023982C mulss xmm0, [esp+eax*1+0x9C]
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x94u));  // 00239835 movss xmm3, dword ptr [esp+eax*1+0x94]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x90u));  // 0023983E mulss xmm3, [esp+eax*1+0x90]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239847 subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x88u));  // 0023984B movss xmm3, dword ptr [esp+eax*1+0x88]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x98u));  // 00239854 mulss xmm3, [esp+eax*1+0x98]
    W32(c.esp + c.eax * 1 + 0x218u, c.xmm[0].u[0]);  // 0023985D movss [esp+eax*1+0x218], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x94u));  // 00239866 movss xmm0, dword ptr [esp+eax*1+0x94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x8Cu));  // 0023986F mulss xmm0, [esp+eax*1+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239878 subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x21Cu, c.xmm[0].u[0]);  // 0023987C movss [esp+eax*1+0x21C], xmm0
    LoadSS(c, 4, R32(c.esp + c.eax * 1 + 0x218u));  // 00239885 movss xmm4, dword ptr [esp+eax*1+0x218]
    c.xmm[3] = c.xmm[0];  // 0023988E movaps xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x214u));  // 00239891 movss xmm0, dword ptr [esp+eax*1+0x214]
    c.xmm[6] = c.xmm[3];  // 0023989A movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0023989D mulss xmm6, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002398A1 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002398A5 addss xmm0, xmm6
    c.xmm[3] = c.xmm[4];  // 002398A9 movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002398AC mulss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002398B0 addss xmm0, xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002398B4 movss [esp+0x20], xmm0
    c.esi = R32(c.esp + 0x20u);  // 002398BA mov esi, [esp+0x20]
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 002398BE sar esi, 0x01
    c.ebp = 0x5F3759DFu;  // 002398C0 mov ebp, 0x5F3759DF
    c.ebp = c.ebp - c.esi;  // 002398C5 sub ebp, esi
    c.xmm[3] = c.xmm[0];  // 002398C7 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002398CA mulss xmm3, xmm1
    W32(c.esp + 0x18u, c.ebp);  // 002398CE mov [esp+0x18], ebp
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 002398D2 movss xmm4, dword ptr [esp+0x18]
    c.xmm[6] = c.xmm[4];  // 002398D8 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 002398DB mulss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 002398DF mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x214u));  // 002398E3 movss xmm3, dword ptr [esp+eax*1+0x214]
    c.xmm[0] = c.xmm[2];  // 002398EC movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 002398EF subss xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002398F3 mulss xmm0, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002398F7 mulss xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x214u, c.xmm[3].u[0]);  // 002398FB movss [esp+eax*1+0x214], xmm3
    c.xmm[3] = c.xmm[0];  // 00239904 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x218u));  // 00239907 mulss xmm3, [esp+eax*1+0x218]
    W32(c.esp + c.eax * 1 + 0x218u, c.xmm[3].u[0]);  // 00239910 movss [esp+eax*1+0x218], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x21Cu));  // 00239919 movss xmm3, dword ptr [esp+eax*1+0x21C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00239922 mulss xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x21Cu, c.xmm[3].u[0]);  // 00239926 movss [esp+eax*1+0x21C], xmm3
    c.eax = c.eax + 0x30u;  // 0023992F add eax, 0x30
    c.ecx = c.ecx - 1u;  // 00239932 dec ecx
    if (c.ecx != 0) goto loc_00239480;  // 00239933 jnz 0x00239480
loc_00239939:
    if (int32_t(c.edx) >= int32_t(c.ebx)) goto loc_00239A70;  // 0023993B jnl 0x00239A70
    c.eax = c.edx + c.edx * 2;  // 00239941 lea eax, [edx+edx*2]
    c.ecx = c.ebx;  // 00239944 mov ecx, ebx
    c.eax = c.eax << 2u;  // 00239946 shl eax, 0x02
    c.ecx = c.ecx - c.edx;  // 00239949 sub ecx, edx
    goto loc_00239950;  // 0023994B jmp 0x00239950
loc_00239950:
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x74u));  // 00239950 movss xmm0, dword ptr [esp+eax*1+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x6Cu));  // 00239956 mulss xmm0, [esp+eax*1+0x6C]
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x78u));  // 0023995C movss xmm3, dword ptr [esp+eax*1+0x78]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x68u));  // 00239962 mulss xmm3, [esp+eax*1+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239968 subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x70u));  // 0023996C movss xmm3, dword ptr [esp+eax*1+0x70]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x6Cu));  // 00239972 mulss xmm3, [esp+eax*1+0x6C]
    W32(c.esp + c.eax * 1 + 0x1F0u, c.xmm[0].u[0]);  // 00239978 movss [esp+eax*1+0x1F0], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x64u));  // 00239981 movss xmm0, dword ptr [esp+eax*1+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x78u));  // 00239987 mulss xmm0, [esp+eax*1+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0023998D subss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x64u));  // 00239991 movss xmm3, dword ptr [esp+eax*1+0x64]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + c.eax * 1 + 0x74u));  // 00239997 mulss xmm3, [esp+eax*1+0x74]
    W32(c.esp + c.eax * 1 + 0x1F4u, c.xmm[0].u[0]);  // 0023999D movss [esp+eax*1+0x1F4], xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x70u));  // 002399A6 movss xmm0, dword ptr [esp+eax*1+0x70]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x68u));  // 002399AC mulss xmm0, [esp+eax*1+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002399B2 subss xmm0, xmm3
    W32(c.esp + c.eax * 1 + 0x1F8u, c.xmm[0].u[0]);  // 002399B6 movss [esp+eax*1+0x1F8], xmm0
    LoadSS(c, 4, R32(c.esp + c.eax * 1 + 0x1F4u));  // 002399BF movss xmm4, dword ptr [esp+eax*1+0x1F4]
    c.xmm[3] = c.xmm[0];  // 002399C8 movaps xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x1F0u));  // 002399CB movss xmm0, dword ptr [esp+eax*1+0x1F0]
    c.xmm[6] = c.xmm[3];  // 002399D4 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 002399D7 mulss xmm6, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002399DB mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002399DF addss xmm0, xmm6
    c.xmm[3] = c.xmm[4];  // 002399E3 movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002399E6 mulss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002399EA addss xmm0, xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002399EE movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 002399F4 mov edx, [esp+0x20]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 002399F8 sar edx, 0x01
    c.esi = 0x5F3759DFu;  // 002399FA mov esi, 0x5F3759DF
    c.esi = c.esi - c.edx;  // 002399FF sub esi, edx
    c.xmm[3] = c.xmm[0];  // 00239A01 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00239A04 mulss xmm3, xmm1
    W32(c.esp + 0x18u, c.esi);  // 00239A08 mov [esp+0x18], esi
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 00239A0C movss xmm4, dword ptr [esp+0x18]
    c.xmm[6] = c.xmm[4];  // 00239A12 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00239A15 mulss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00239A19 mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1F0u));  // 00239A1D movss xmm3, dword ptr [esp+eax*1+0x1F0]
    c.xmm[0] = c.xmm[2];  // 00239A26 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00239A29 subss xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00239A2D mulss xmm0, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00239A31 mulss xmm3, xmm0
    W32(c.esp + c.eax * 1 + 0x1F0u, c.xmm[3].u[0]);  // 00239A35 movss [esp+eax*1+0x1F0], xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x1F4u));  // 00239A3E movss xmm3, dword ptr [esp+eax*1+0x1F4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00239A47 mulss xmm3, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0x1F8u));  // 00239A4B mulss xmm0, [esp+eax*1+0x1F8]
    W32(c.esp + c.eax * 1 + 0x1F4u, c.xmm[3].u[0]);  // 00239A54 movss [esp+eax*1+0x1F4], xmm3
    W32(c.esp + c.eax * 1 + 0x1F8u, c.xmm[0].u[0]);  // 00239A5D movss [esp+eax*1+0x1F8], xmm0
    c.eax = c.eax + 0xCu;  // 00239A66 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00239A69 dec ecx
    if (c.ecx != 0) goto loc_00239950;  // 00239A6A jnz 0x00239950
loc_00239A70:
    c.ebp = R32(0x95E6E0u);  // 00239A70 mov ebp, [0x0095E6E0]
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 00239A76 movss xmm0, dword ptr [ebp+0x1C]
    c.xmm[3] = X86Xmm{};  // 00239A7B xorps xmm3, xmm3
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 6, R32(0x83EB88u));  // 00239A81 movss xmm6, dword ptr [0x0083EB88]
    if (!(fa > fb)) goto loc_00239D64;  // 00239A89 jbe 0x00239D64
    LoadSS(c, 6, R32(c.esp + 0x34u));  // 00239A8F movss xmm6, dword ptr [esp+0x34]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 00239A95 subss xmm6, xmm7
    W32(c.esp + 0x70u, c.xmm[6].u[0]);  // 00239A99 movss [esp+0x70], xmm6
    LoadSS(c, 6, R32(c.esp + 0x38u));  // 00239A9F movss xmm6, dword ptr [esp+0x38]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x95E244u);  // 00239AA5 subss xmm6, [0x0095E244]
    W32(c.esp + 0x74u, c.xmm[6].u[0]);  // 00239AAD movss [esp+0x74], xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00239AB3 movss xmm6, dword ptr [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00239AB9 movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 00239ABF movss xmm3, dword ptr [esp+0x2C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(0x95E244u);  // 00239AC5 subss xmm3, [0x0095E244]
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 00239ACD movss xmm4, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x24u);  // 00239AD3 mov eax, [esp+0x24]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 00239AD7 subss xmm6, xmm5
    W32(c.esp + 0x78u, c.xmm[6].u[0]);  // 00239ADB movss [esp+0x78], xmm6
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 00239AE1 movss xmm6, dword ptr [esp+0x40]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x95E240u);  // 00239AE7 subss xmm6, [0x0095E240]
    W32(c.esp + 0x7Cu, c.xmm[6].u[0]);  // 00239AEF movss [esp+0x7C], xmm6
    LoadSS(c, 6, R32(c.esp + 0x44u));  // 00239AF5 movss xmm6, dword ptr [esp+0x44]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x95E244u);  // 00239AFB subss xmm6, [0x0095E244]
    W32(c.esp + 0x80u, c.xmm[6].u[0]);  // 00239B03 movss [esp+0x80], xmm6
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 00239B0C movss xmm6, dword ptr [esp+0x48]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 00239B12 subss xmm6, xmm5
    W32(c.esp + 0x84u, c.xmm[6].u[0]);  // 00239B16 movss [esp+0x84], xmm6
    LoadSS(c, 6, R32(c.esp + 0x4Cu));  // 00239B1F movss xmm6, dword ptr [esp+0x4C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x95E240u);  // 00239B25 subss xmm6, [0x0095E240]
    W32(c.esp + 0x88u, c.xmm[6].u[0]);  // 00239B2D movss [esp+0x88], xmm6
    LoadSS(c, 6, R32(c.esp + 0x50u));  // 00239B36 movss xmm6, dword ptr [esp+0x50]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x95E244u);  // 00239B3C subss xmm6, [0x0095E244]
    W32(c.esp + 0x8Cu, c.xmm[6].u[0]);  // 00239B44 movss [esp+0x8C], xmm6
    LoadSS(c, 6, R32(c.esp + 0x54u));  // 00239B4D movss xmm6, dword ptr [esp+0x54]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 00239B53 subss xmm6, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 00239B57 subss xmm0, xmm7
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 00239B5B subss xmm4, xmm5
    W32(c.esp + 0x90u, c.xmm[6].u[0]);  // 00239B5F movss [esp+0x90], xmm6
    LoadSS(c, 6, R32(0x83EB88u));  // 00239B68 movss xmm6, dword ptr [0x0083EB88]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00239B70 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[3].u[0]);  // 00239B76 movss [esp+0x68], xmm3
    W32(c.esp + 0x6Cu, c.xmm[4].u[0]);  // 00239B7C movss [esp+0x6C], xmm4
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00239B82 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[3].u[0]);  // 00239B8B movss [esp+0x98], xmm3
    W32(c.esp + 0x9Cu, c.xmm[4].u[0]);  // 00239B94 movss [esp+0x9C], xmm4
    c.eax = c.eax + 0x4u;  // 00239B9D add eax, 0x04
    c.ecx = c.esp + 0x6Cu;  // 00239BA0 lea ecx, [esp+0x6C]
    W32(c.esp + 0x18u, 0x4u);  // 00239BA4 mov dword ptr [esp+0x18], 0x04
    // 00239BAC lea esp, [esp] (filler)
loc_00239BB0:
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00239BB0 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00239BB5 mulss xmm0, [ecx]
    LoadSS(c, 3, R32(c.ecx + 0xCu));  // 00239BB9 movss xmm3, dword ptr [ecx+0x0C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx - 0x4u));  // 00239BBE mulss xmm3, [ecx-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239BC3 subss xmm0, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x4u));  // 00239BC7 movss xmm3, dword ptr [ecx+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx));  // 00239BCC mulss xmm3, [ecx]
    W32(c.eax - 0x4u, c.xmm[0].u[0]);  // 00239BD0 movss [eax-0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00239BD5 movss xmm0, dword ptr [ecx+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx - 0x8u));  // 00239BDA mulss xmm0, [ecx-0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239BDF subss xmm0, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 00239BE3 movss xmm3, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx - 0x8u));  // 00239BE8 mulss xmm3, [ecx-0x08]
    W32(c.eax, c.xmm[0].u[0]);  // 00239BED movss [eax], xmm0
    LoadSS(c, 0, R32(c.ecx - 0x4u));  // 00239BF1 movss xmm0, dword ptr [ecx-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00239BF6 mulss xmm0, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00239BFB subss xmm0, xmm3
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00239BFF movss [eax+0x04], xmm0
    LoadSS(c, 4, R32(c.eax - 0x4u));  // 00239C04 movss xmm4, dword ptr [eax-0x04]
    c.xmm[3] = c.xmm[0];  // 00239C09 movaps xmm3, xmm0
    LoadSS(c, 0, R32(c.eax));  // 00239C0C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00239C10 mulss xmm0, xmm0
    c.xmm[5] = c.xmm[4];  // 00239C14 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00239C17 mulss xmm5, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00239C1B addss xmm0, xmm5
    c.xmm[4] = c.xmm[3];  // 00239C1F movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00239C22 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00239C26 addss xmm0, xmm4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00239C2A movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00239C30 mov edx, [esp+0x20]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 00239C34 sar edx, 0x01
    c.esi = 0x5F3759DFu;  // 00239C36 mov esi, 0x5F3759DF
    c.esi = c.esi - c.edx;  // 00239C3B sub esi, edx
    c.xmm[3] = c.xmm[0];  // 00239C3D movaps xmm3, xmm0
    W32(c.esp + 0x10u, c.esi);  // 00239C40 mov [esp+0x10], esi
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 00239C44 movss xmm4, dword ptr [esp+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00239C4A mulss xmm3, xmm1
    c.xmm[5] = c.xmm[4];  // 00239C4E movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00239C51 mulss xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 00239C55 mulss xmm5, xmm3
    c.xmm[0] = c.xmm[2];  // 00239C59 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00239C5C subss xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00239C60 mulss xmm0, xmm4
    c.xmm[3] = c.xmm[0];  // 00239C64 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax - 0x4u));  // 00239C67 mulss xmm3, [eax-0x04]
    W32(c.eax - 0x4u, c.xmm[3].u[0]);  // 00239C6C movss [eax-0x04], xmm3
    c.xmm[3] = c.xmm[0];  // 00239C71 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax));  // 00239C74 mulss xmm3, [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00239C78 mulss xmm0, [eax+0x04]
    c.esi = 0u;  // 00239C7D xor esi, esi
    ua = c.ebx;
    W32(c.eax, c.xmm[3].u[0]);  // 00239C81 movss [eax], xmm3
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00239C85 movss [eax+0x04], xmm0
    if (int32_t(ua) <= 0) goto loc_00239CD6;  // 00239C8A jle 0x00239CD6
    c.edx = c.esp + 0x1F4u;  // 00239C8C lea edx, [esp+0x1F4]
    goto loc_00239CA0;  // 00239C93 jmp 0x00239CA0
loc_00239CA0:
    LoadSS(c, 0, R32(c.edx - 0x4u));  // 00239CA0 movss xmm0, dword ptr [edx-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x4u));  // 00239CA5 mulss xmm0, [eax-0x04]
    LoadSS(c, 3, R32(c.edx + 0x4u));  // 00239CAA movss xmm3, dword ptr [edx+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x4u));  // 00239CAF mulss xmm3, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00239CB4 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.edx));  // 00239CB8 movss xmm3, dword ptr [edx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax));  // 00239CBC mulss xmm3, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00239CC0 addss xmm0, xmm3
    if (c.xmm[0].f[0] > F(c.ebp + 0x1Cu)) goto loc_00239D4F;  // 00239CC8 jnbe 0x00239D4F
    c.esi = c.esi + 1u;  // 00239CCE inc esi
    c.edx = c.edx + 0xCu;  // 00239CCF add edx, 0x0C
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00239CA0;  // 00239CD4 jl 0x00239CA0
loc_00239CD6:
    LoadSS(c, 0, R32(0x95E248u));  // 00239CD6 movss xmm0, dword ptr [0x0095E248]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00239CDE mulss xmm0, [eax+0x04]
    LoadSS(c, 3, R32(0x95E244u));  // 00239CE3 movss xmm3, dword ptr [0x0095E244]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax));  // 00239CEB mulss xmm3, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00239CEF addss xmm0, xmm3
    LoadSS(c, 3, R32(0x95E240u));  // 00239CF3 movss xmm3, dword ptr [0x0095E240]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax - 0x4u));  // 00239CFB mulss xmm3, [eax-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00239D00 addss xmm0, xmm3
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00239D04 movss [eax+0x08], xmm0
    c.edx = R32(c.eax - 0x4u);  // 00239D09 mov edx, [eax-0x04]
    SetLow8(c.edx, (int32_t(c.edx) <= 0) ? 1u : 0u);  // 00239D0E setle dl
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);  // 00239D11 dec dl
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00239D13 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00239D18 subss xmm0, xmm6
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00239D1C movss [eax+0x08], xmm0
    c.edx = c.edx & 0xCu;  // 00239D21 and edx, 0x0C
    W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 00239D24 mov byte ptr [eax+0x0C], dl
    SetLow8(c.edx, (int32_t(R32(c.eax)) <= int32_t(0x0u)) ? 1u : 0u);  // 00239D2A setle dl
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);  // 00239D2D dec dl
    SetLow8(c.edx, (c.edx & 0xFF) & 0xCu);  // 00239D2F and dl, 0x0C
    SetLow8(c.edx, (c.edx & 0xFF) + 0x4u);  // 00239D32 add dl, 0x04
    W8(c.eax + 0xDu, uint8_t((c.edx & 0xFF)));  // 00239D35 mov byte ptr [eax+0x0D], dl
    c.edx = R32(c.eax + 0x4u);  // 00239D38 mov edx, [eax+0x04]
    SetLow8(c.edx, (int32_t(c.edx) <= 0) ? 1u : 0u);  // 00239D3D setle dl
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);  // 00239D40 dec dl
    SetLow8(c.edx, (c.edx & 0xFF) & 0xCu);  // 00239D42 and dl, 0x0C
    SetLow8(c.edx, (c.edx & 0xFF) + 0x8u);  // 00239D45 add dl, 0x08
    W8(c.eax + 0xEu, uint8_t((c.edx & 0xFF)));  // 00239D48 mov byte ptr [eax+0x0E], dl
    c.edi = c.edi + 1u;  // 00239D4B inc edi
    c.eax = c.eax + 0x14u;  // 00239D4C add eax, 0x14
loc_00239D4F:
    c.edx = R32(c.esp + 0x18u);  // 00239D4F mov edx, [esp+0x18]
    c.ecx = c.ecx + 0xCu;  // 00239D53 add ecx, 0x0C
    c.edx = c.edx - 1u;  // 00239D56 dec edx
    ua = c.edx;
    W32(c.esp + 0x18u, c.edx);  // 00239D57 mov [esp+0x18], edx
    if (ua != 0) goto loc_00239BB0;  // 00239D5B jnz 0x00239BB0
    c.xmm[3] = X86Xmm{};  // 00239D61 xorps xmm3, xmm3
loc_00239D64:
    c.ebp = 0u;  // 00239D64 xor ebp, ebp
    if (int32_t(c.ebx) < int32_t(0x4u)) goto loc_0023A088;  // 00239D69 jl 0x0023A088
    c.ecx = R32(c.esp + 0x24u);  // 00239D6F mov ecx, [esp+0x24]
    c.esi = c.ebx - 0x4u;  // 00239D73 lea esi, [ebx-0x04]
    c.esi = c.esi >> 2u;  // 00239D76 shr esi, 0x02
    c.eax = c.edi + c.edi * 4;  // 00239D79 lea eax, [edi+edi*4]
    c.esi = c.esi + 1u;  // 00239D7C inc esi
    c.ecx = c.ecx + c.eax * 4;  // 00239D7D lea ecx, [ecx+eax*4]
    c.edx = c.esp + 0x1F4u;  // 00239D80 lea edx, [esp+0x1F4]
    c.ebp = c.esi * 4;  // 00239D87 lea ebp, [esi*4]
    // 00239D8E mov edi, edi (filler)
loc_00239D90:
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 00239D90 movss xmm0, dword ptr [edx+0x04]
    LoadSS(c, 2, R32(c.edx - 0x4u));  // 00239D95 movss xmm2, dword ptr [edx-0x04]
    LoadSS(c, 1, R32(c.edx));  // 00239D9A movss xmm1, dword ptr [edx]
    c.xmm[4] = c.xmm[0];  // 00239D9E movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00239DA1 mulss xmm4, xmm0
    c.xmm[0] = c.xmm[2];  // 00239DA5 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239DA8 mulss xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00239DAC addss xmm4, xmm0
    c.xmm[0] = c.xmm[1];  // 00239DB0 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239DB3 mulss xmm0, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00239DB7 addss xmm4, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 00239DBE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00239DC2 jnp 0x00239E4D
        LoadSS(c, 0, R32(c.edx + 0x4u));  // 00239DC8 movss xmm0, dword ptr [edx+0x04]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00239DCD movss [ecx+0x08], xmm0
        c.xmm[1] = c.xmm[2];  // 00239DD2 movaps xmm1, xmm2
        LoadSS(c, 2, R32(c.edx));  // 00239DD5 movss xmm2, dword ptr [edx]
        W32(c.ecx, c.xmm[1].u[0]);  // 00239DD9 movss [ecx], xmm1
        W32(c.ecx + 0x4u, c.xmm[2].u[0]);  // 00239DDD movss [ecx+0x04], xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E248u));  // 00239DE2 mulss xmm0, [0x0095E248]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E240u));  // 00239DEA mulss xmm1, [0x0095E240]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239DF2 addss xmm0, xmm1
        LoadSS(c, 1, R32(0x95E244u));  // 00239DF6 movss xmm1, dword ptr [0x0095E244]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00239DFE mulss xmm1, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239E02 addss xmm0, xmm1
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00239E06 movss [ecx+0x0C], xmm0
        SetLow8(c.eax, (int32_t(R32(c.ecx)) <= int32_t(0x0u)) ? 1u : 0u);  // 00239E0E setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239E11 dec al
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00239E13 movss xmm0, dword ptr [ecx+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00239E18 subss xmm0, xmm6
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00239E1C movss [ecx+0x0C], xmm0
        c.eax = c.eax & 0xCu;  // 00239E21 and eax, 0x0C
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00239E24 mov byte ptr [ecx+0x10], al
        c.eax = R32(c.ecx + 0x4u);  // 00239E27 mov eax, [ecx+0x04]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00239E2C setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239E2F dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00239E31 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x4u);  // 00239E33 add al, 0x04
        W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));  // 00239E35 mov byte ptr [ecx+0x11], al
        c.eax = R32(c.ecx + 0x8u);  // 00239E38 mov eax, [ecx+0x08]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00239E3D setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239E40 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00239E42 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x8u);  // 00239E44 add al, 0x08
        W8(c.ecx + 0x12u, uint8_t((c.eax & 0xFF)));  // 00239E46 mov byte ptr [ecx+0x12], al
        c.edi = c.edi + 1u;  // 00239E49 inc edi
        c.ecx = c.ecx + 0x14u;  // 00239E4A add ecx, 0x14
    }
    LoadSS(c, 1, R32(c.edx + 0x10u));  // 00239E4D movss xmm1, dword ptr [edx+0x10]
    LoadSS(c, 0, R32(c.edx + 0xCu));  // 00239E52 movss xmm0, dword ptr [edx+0x0C]
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 00239E57 movss xmm2, dword ptr [edx+0x08]
    c.xmm[4] = c.xmm[1];  // 00239E5C movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00239E5F mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 00239E63 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00239E66 mulss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 00239E6A movaps xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00239E6D addss xmm4, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239E71 mulss xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00239E75 addss xmm4, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 00239E7C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00239E80 jnp 0x00239F08
        LoadSS(c, 0, R32(c.edx + 0x10u));  // 00239E86 movss xmm0, dword ptr [edx+0x10]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00239E8B movss [ecx+0x08], xmm0
        c.xmm[1] = c.xmm[2];  // 00239E90 movaps xmm1, xmm2
        LoadSS(c, 2, R32(c.edx + 0xCu));  // 00239E93 movss xmm2, dword ptr [edx+0x0C]
        W32(c.ecx, c.xmm[1].u[0]);  // 00239E98 movss [ecx], xmm1
        W32(c.ecx + 0x4u, c.xmm[2].u[0]);  // 00239E9C movss [ecx+0x04], xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E248u));  // 00239EA1 mulss xmm0, [0x0095E248]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x95E244u));  // 00239EA9 mulss xmm2, [0x0095E244]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E240u));  // 00239EB1 mulss xmm1, [0x0095E240]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239EB9 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239EBD addss xmm0, xmm1
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00239EC1 movss [ecx+0x0C], xmm0
        SetLow8(c.eax, (int32_t(R32(c.ecx)) <= int32_t(0x0u)) ? 1u : 0u);  // 00239EC9 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239ECC dec al
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00239ECE movss xmm0, dword ptr [ecx+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00239ED3 subss xmm0, xmm6
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00239ED7 movss [ecx+0x0C], xmm0
        c.eax = c.eax & 0xCu;  // 00239EDC and eax, 0x0C
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00239EDF mov byte ptr [ecx+0x10], al
        c.eax = R32(c.ecx + 0x4u);  // 00239EE2 mov eax, [ecx+0x04]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00239EE7 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239EEA dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00239EEC and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x4u);  // 00239EEE add al, 0x04
        W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));  // 00239EF0 mov byte ptr [ecx+0x11], al
        c.eax = R32(c.ecx + 0x8u);  // 00239EF3 mov eax, [ecx+0x08]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00239EF8 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239EFB dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00239EFD and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x8u);  // 00239EFF add al, 0x08
        W8(c.ecx + 0x12u, uint8_t((c.eax & 0xFF)));  // 00239F01 mov byte ptr [ecx+0x12], al
        c.edi = c.edi + 1u;  // 00239F04 inc edi
        c.ecx = c.ecx + 0x14u;  // 00239F05 add ecx, 0x14
    }
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 00239F08 movss xmm1, dword ptr [edx+0x1C]
    LoadSS(c, 0, R32(c.edx + 0x18u));  // 00239F0D movss xmm0, dword ptr [edx+0x18]
    LoadSS(c, 2, R32(c.edx + 0x14u));  // 00239F12 movss xmm2, dword ptr [edx+0x14]
    c.xmm[4] = c.xmm[1];  // 00239F17 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00239F1A mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 00239F1E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00239F21 mulss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 00239F25 movaps xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00239F28 addss xmm4, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239F2C mulss xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00239F30 addss xmm4, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 00239F37 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00239F3B jnp 0x00239FC3
        LoadSS(c, 0, R32(c.edx + 0x1Cu));  // 00239F41 movss xmm0, dword ptr [edx+0x1C]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00239F46 movss [ecx+0x08], xmm0
        c.xmm[1] = c.xmm[2];  // 00239F4B movaps xmm1, xmm2
        LoadSS(c, 2, R32(c.edx + 0x18u));  // 00239F4E movss xmm2, dword ptr [edx+0x18]
        W32(c.ecx, c.xmm[1].u[0]);  // 00239F53 movss [ecx], xmm1
        W32(c.ecx + 0x4u, c.xmm[2].u[0]);  // 00239F57 movss [ecx+0x04], xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E248u));  // 00239F5C mulss xmm0, [0x0095E248]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x95E244u));  // 00239F64 mulss xmm2, [0x0095E244]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E240u));  // 00239F6C mulss xmm1, [0x0095E240]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239F74 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00239F78 addss xmm0, xmm1
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00239F7C movss [ecx+0x0C], xmm0
        SetLow8(c.eax, (int32_t(R32(c.ecx)) <= int32_t(0x0u)) ? 1u : 0u);  // 00239F84 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239F87 dec al
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00239F89 movss xmm0, dword ptr [ecx+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00239F8E subss xmm0, xmm6
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00239F92 movss [ecx+0x0C], xmm0
        c.eax = c.eax & 0xCu;  // 00239F97 and eax, 0x0C
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00239F9A mov byte ptr [ecx+0x10], al
        c.eax = R32(c.ecx + 0x4u);  // 00239F9D mov eax, [ecx+0x04]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00239FA2 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239FA5 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00239FA7 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x4u);  // 00239FA9 add al, 0x04
        W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));  // 00239FAB mov byte ptr [ecx+0x11], al
        c.eax = R32(c.ecx + 0x8u);  // 00239FAE mov eax, [ecx+0x08]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00239FB3 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00239FB6 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00239FB8 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x8u);  // 00239FBA add al, 0x08
        W8(c.ecx + 0x12u, uint8_t((c.eax & 0xFF)));  // 00239FBC mov byte ptr [ecx+0x12], al
        c.edi = c.edi + 1u;  // 00239FBF inc edi
        c.ecx = c.ecx + 0x14u;  // 00239FC0 add ecx, 0x14
    }
    LoadSS(c, 1, R32(c.edx + 0x28u));  // 00239FC3 movss xmm1, dword ptr [edx+0x28]
    LoadSS(c, 0, R32(c.edx + 0x24u));  // 00239FC8 movss xmm0, dword ptr [edx+0x24]
    LoadSS(c, 2, R32(c.edx + 0x20u));  // 00239FCD movss xmm2, dword ptr [edx+0x20]
    c.xmm[4] = c.xmm[1];  // 00239FD2 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00239FD5 mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 00239FD9 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00239FDC mulss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 00239FE0 movaps xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00239FE3 addss xmm4, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00239FE7 mulss xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00239FEB addss xmm4, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 00239FF2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00239FF6 jnp 0x0023A07E
        LoadSS(c, 0, R32(c.edx + 0x28u));  // 00239FFC movss xmm0, dword ptr [edx+0x28]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0023A001 movss [ecx+0x08], xmm0
        c.xmm[1] = c.xmm[2];  // 0023A006 movaps xmm1, xmm2
        LoadSS(c, 2, R32(c.edx + 0x24u));  // 0023A009 movss xmm2, dword ptr [edx+0x24]
        W32(c.ecx, c.xmm[1].u[0]);  // 0023A00E movss [ecx], xmm1
        W32(c.ecx + 0x4u, c.xmm[2].u[0]);  // 0023A012 movss [ecx+0x04], xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E248u));  // 0023A017 mulss xmm0, [0x0095E248]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x95E244u));  // 0023A01F mulss xmm2, [0x0095E244]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E240u));  // 0023A027 mulss xmm1, [0x0095E240]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023A02F addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023A033 addss xmm0, xmm1
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 0023A037 movss [ecx+0x0C], xmm0
        SetLow8(c.eax, (int32_t(R32(c.ecx)) <= int32_t(0x0u)) ? 1u : 0u);  // 0023A03F setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023A042 dec al
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0023A044 movss xmm0, dword ptr [ecx+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0023A049 subss xmm0, xmm6
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 0023A04D movss [ecx+0x0C], xmm0
        c.eax = c.eax & 0xCu;  // 0023A052 and eax, 0x0C
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0023A055 mov byte ptr [ecx+0x10], al
        c.eax = R32(c.ecx + 0x4u);  // 0023A058 mov eax, [ecx+0x04]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0023A05D setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023A060 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 0023A062 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x4u);  // 0023A064 add al, 0x04
        W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));  // 0023A066 mov byte ptr [ecx+0x11], al
        c.eax = R32(c.ecx + 0x8u);  // 0023A069 mov eax, [ecx+0x08]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0023A06E setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023A071 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 0023A073 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x8u);  // 0023A075 add al, 0x08
        W8(c.ecx + 0x12u, uint8_t((c.eax & 0xFF)));  // 0023A077 mov byte ptr [ecx+0x12], al
        c.edi = c.edi + 1u;  // 0023A07A inc edi
        c.ecx = c.ecx + 0x14u;  // 0023A07B add ecx, 0x14
    }
    c.edx = c.edx + 0x30u;  // 0023A07E add edx, 0x30
    c.esi = c.esi - 1u;  // 0023A081 dec esi
    if (c.esi != 0) goto loc_00239D90;  // 0023A082 jnz 0x00239D90
loc_0023A088:
    ua = c.ebp; ub = c.ebx;
    c.eax = R32(c.esp + 0x24u);  // 0023A08A mov eax, [esp+0x24]
    if (int32_t(ua) >= int32_t(ub)) goto loc_0023A189;  // 0023A08E jnl 0x0023A189
    c.edx = c.ebp + c.ebp * 2;  // 0023A094 lea edx, [ebp+ebp*2]
    c.ecx = c.edi + c.edi * 4;  // 0023A098 lea ecx, [edi+edi*4]
    c.ebx = c.ebx - c.ebp;  // 0023A09B sub ebx, ebp
    c.edx = c.esp + c.edx * 4 + 0x1F4u;  // 0023A09D lea edx, [esp+edx*4+0x1F4]
    c.ecx = c.eax + c.ecx * 4 + 0x4u;  // 0023A0A4 lea ecx, [eax+ecx*4+0x04]
    c.esi = c.ebx;  // 0023A0A8 mov esi, ebx
    // 0023A0AA lea ebx, [ebx] (filler)
loc_0023A0B0:
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 0023A0B0 movss xmm0, dword ptr [edx+0x04]
    LoadSS(c, 1, R32(c.edx));  // 0023A0B5 movss xmm1, dword ptr [edx]
    LoadSS(c, 2, R32(c.edx - 0x4u));  // 0023A0B9 movss xmm2, dword ptr [edx-0x04]
    c.xmm[4] = c.xmm[0];  // 0023A0BE movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0023A0C1 mulss xmm4, xmm0
    c.xmm[0] = c.xmm[1];  // 0023A0C5 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023A0C8 mulss xmm0, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0023A0CC addss xmm4, xmm0
    c.xmm[0] = c.xmm[2];  // 0023A0D0 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023A0D3 mulss xmm0, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0023A0D7 addss xmm4, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 0023A0DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0023A0E2 jnp 0x0023A167
        LoadSS(c, 0, R32(c.edx + 0x4u));  // 0023A0E8 movss xmm0, dword ptr [edx+0x04]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0023A0ED movss [ecx+0x04], xmm0
        W32(c.ecx - 0x4u, c.xmm[2].u[0]);  // 0023A0F2 movss [ecx-0x04], xmm2
        W32(c.ecx, c.xmm[1].u[0]);  // 0023A0F7 movss [ecx], xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E248u));  // 0023A0FB mulss xmm0, [0x0095E248]
        LoadSS(c, 4, R32(0x95E240u));  // 0023A103 movss xmm4, dword ptr [0x0095E240]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95E244u));  // 0023A10B mulss xmm1, [0x0095E244]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0023A113 mulss xmm4, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0023A117 addss xmm0, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023A11B addss xmm0, xmm1
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0023A11F movss [ecx+0x08], xmm0
        c.eax = R32(c.ecx - 0x4u);  // 0023A124 mov eax, [ecx-0x04]
        c.ebp = R32(c.ecx);  // 0023A127 mov ebp, [ecx]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0023A12B setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023A12E dec al
        LoadSS(c, 0, R32(c.ecx + 0x8u));  // 0023A130 movss xmm0, dword ptr [ecx+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0023A135 subss xmm0, xmm6
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0023A139 movss [ecx+0x08], xmm0
        c.eax = c.eax & 0xCu;  // 0023A13E and eax, 0x0C
        W8(c.ecx + 0xCu, uint8_t((c.eax & 0xFF)));  // 0023A141 mov byte ptr [ecx+0x0C], al
        SetLow8(c.eax, (int32_t(c.ebp) <= 0) ? 1u : 0u);  // 0023A146 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023A149 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 0023A14B and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x4u);  // 0023A14D add al, 0x04
        W8(c.ecx + 0xDu, uint8_t((c.eax & 0xFF)));  // 0023A14F mov byte ptr [ecx+0x0D], al
        c.eax = R32(c.ecx + 0x4u);  // 0023A152 mov eax, [ecx+0x04]
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0023A157 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023A15A dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 0023A15C and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x8u);  // 0023A15E add al, 0x08
        W8(c.ecx + 0xEu, uint8_t((c.eax & 0xFF)));  // 0023A160 mov byte ptr [ecx+0x0E], al
        c.edi = c.edi + 1u;  // 0023A163 inc edi
        c.ecx = c.ecx + 0x14u;  // 0023A164 add ecx, 0x14
    }
    c.edx = c.edx + 0xCu;  // 0023A167 add edx, 0x0C
    c.esi = c.esi - 1u;  // 0023A16A dec esi
    if (c.esi != 0) goto loc_0023A0B0;  // 0023A16B jnz 0x0023A0B0
    c.ecx = R32(c.esp + 0x374u);  // 0023A171 mov ecx, [esp+0x374]
    c.eax = R32(c.esp + 0x24u);  // 0023A178 mov eax, [esp+0x24]
    W32(c.ecx, c.edi);  // 0023A17C mov [ecx], edi
    c.edi = Pop(c);  // 0023A17E pop edi
    c.esi = Pop(c);  // 0023A17F pop esi
    c.ebp = Pop(c);  // 0023A180 pop ebp
    c.ebx = Pop(c);  // 0023A181 pop ebx
    c.esp = c.esp + 0x360u;  // 0023A182 add esp, 0x360
    return Ret(c);  // 0023A188 ret
loc_0023A189:
    c.edx = R32(c.esp + 0x374u);  // 0023A189 mov edx, [esp+0x374]
    W32(c.edx, c.edi);  // 0023A190 mov [edx], edi
    c.edi = Pop(c);  // 0023A192 pop edi
    c.esi = Pop(c);  // 0023A193 pop esi
    c.ebp = Pop(c);  // 0023A194 pop ebp
    c.ebx = Pop(c);  // 0023A195 pop ebx
    c.esp = c.esp + 0x360u;  // 0023A196 add esp, 0x360
    return Ret(c);  // 0023A19C ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00238C50) { decomp::exact::R_ClipPortalWinding(ctx); }
