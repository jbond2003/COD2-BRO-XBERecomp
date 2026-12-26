// collision/cm: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// ClosestPointOnTriangle (000B0190)
// ClosestPointOnTriangle (Ericson's Voronoi region walk, on packed SSE): out gets the point of the triangle a, b, c
// nearest to p, all four lanes. With ab = b - a, ca = a - c, ap = p - a, bp = p - b, bc = c - b and every dot product
// summed x + y, then + z: vertex a, b or c (copied), else edge ab, bc or ca where the edge's normal in the plane
// (ca * |ab|^2 - ab * (ca.ab), ab * |bc|^2 - bc * (ab.bc), -ab * |ca|^2 + ca * (ca.ab)) puts p outside it and the
// projection's fraction is within [0, 1] (a + ab * t, b + bc * t, c + ca * t), else p itself. eax is out
void ClosestPointOnTriangle(X86Context& c) {
    Push(c, c.ebp);  // 000B0190 push ebp
    c.ebp = c.esp;  // 000B0191 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B0193 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 000B0196 sub esp, 0x78
    c.edx = R32(c.ebp + 0xCu);  // 000B0199 mov edx, [ebp+0x0C]
    c.xmm[2] = M128(c.edx);  // 000B019C movaps xmm2, [edx]
    c.ecx = R32(c.ebp + 0x10u);  // 000B019F mov ecx, [ebp+0x10]
    c.xmm[1] = M128(c.ecx);  // 000B01A2 movaps xmm1, [ecx]
    Push(c, c.esi);  // 000B01A5 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000B01A6 mov esi, [ebp+0x14]
    Push(c, c.edi);  // 000B01A9 push edi
    c.edi = R32(c.ebp + 0x18u);  // 000B01AA mov edi, [ebp+0x18]
    c.xmm[4] = M128(c.edi);  // 000B01AD movaps xmm4, [edi]
    c.xmm[3] = c.xmm[4];  // 000B01B0 movaps xmm3, xmm4
    SubPs(c.xmm[3], c.xmm[2]);  // 000B01B3 subps xmm3, xmm2
    SubPs(c.xmm[1], c.xmm[2]);  // 000B01B6 subps xmm1, xmm2
    c.xmm[0] = c.xmm[3];  // 000B01B9 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[1]);  // 000B01BC mulps xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 000B01BF movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 000B01C2 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000B01C5 shufps xmm6, xmm0, 0x55
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 000B01C9 shufps xmm5, xmm0, 0xAA
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B01CD addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000B01D1 addss xmm0, xmm5
    c.xmm[5] = M128(c.esi);  // 000B01D5 movaps xmm5, [esi]
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B01D8 movaps [esp+0x10], xmm0
    SubPs(c.xmm[2], c.xmm[5]);  // 000B01DD subps xmm2, xmm5
    c.xmm[0] = c.xmm[3];  // 000B01E0 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000B01E3 mulps xmm0, xmm2
    c.xmm[6] = c.xmm[0];  // 000B01E6 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 000B01E9 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000B01EC shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000B01F0 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B01F4 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B01F8 addss xmm0, xmm6
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B01FC movaps [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 000B0201 xorps xmm0, xmm0
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 000B0204 movss xmm6, dword ptr [esp+0x30]
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_000B0237;  // 000B020D jb 0x000B0237
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x10u))) goto loc_000B0237;  // 000B0214 jb 0x000B0237
    c.esi = R32(c.edx);  // 000B0216 mov esi, [edx]
    c.eax = R32(c.ebp + 0x8u);  // 000B0218 mov eax, [ebp+0x08]
    c.ecx = c.eax;  // 000B021B mov ecx, eax
    W32(c.ecx, c.esi);  // 000B021D mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000B021F mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000B0222 mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000B0225 mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000B0228 mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000B022B mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000B022E mov [ecx+0x0C], edx
    c.edi = Pop(c);  // 000B0231 pop edi
    c.esi = Pop(c);  // 000B0232 pop esi
    c.esp = c.ebp;  // 000B0233 mov esp, ebp
    c.ebp = Pop(c);  // 000B0235 pop ebp
    return Ret(c);  // 000B0236 ret
loc_000B0237:
    c.xmm[0] = c.xmm[2];  // 000B0237 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000B023A mulps xmm0, xmm2
    c.xmm[6] = c.xmm[0];  // 000B023D movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000B0240 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000B0244 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000B0247 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B024B addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B024F addss xmm0, xmm6
    M128(c.esp + 0x50u) = c.xmm[0];  // 000B0253 movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 000B0258 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 000B025E addss xmm0, [esp+0x30]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000B0264 movss [esp+0x0C], xmm0
    c.xmm[0] = c.xmm[1];  // 000B026A movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B026D mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000B0270 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000B0273 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000B0277 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000B027A shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B027E addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B0282 addss xmm0, xmm6
    M128(c.esp + 0x40u) = c.xmm[0];  // 000B0286 movaps [esp+0x40], xmm0
    c.xmm[0] = M128(c.ecx);  // 000B028B movaps xmm0, [ecx]
    LoadSS(c, 7, R32(c.esp + 0x40u));  // 000B028E movss xmm7, dword ptr [esp+0x40]
    SubPs(c.xmm[4], c.xmm[0]);  // 000B0294 subps xmm4, xmm0
    SubPs(c.xmm[5], c.xmm[0]);  // 000B0297 subps xmm5, xmm0
    c.xmm[0] = c.xmm[4];  // 000B029A movaps xmm0, xmm4
    M128(c.esp + 0x70u) = c.xmm[0];  // 000B029D movaps [esp+0x70], xmm0
    MulPs(c.xmm[0], c.xmm[5]);  // 000B02A2 mulps xmm0, xmm5
    c.xmm[4] = c.xmm[0];  // 000B02A5 movaps xmm4, xmm0
    c.xmm[6] = c.xmm[0];  // 000B02A8 movaps xmm6, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000B02AB shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000B02AF shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B02B3 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B02B7 addss xmm0, xmm4
    M128(c.esp + 0x20u) = c.xmm[0];  // 000B02BB movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B02C0 movss xmm0, dword ptr [esp+0x10]
    if (!(c.xmm[0].f[0] >= c.xmm[7].f[0])) goto loc_000B02F6;  // 000B02C9 jb 0x000B02F6
    c.xmm[0] = X86Xmm{};  // 000B02CB xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x20u))) goto loc_000B02F6;  // 000B02D3 jb 0x000B02F6
    c.esi = R32(c.ecx);  // 000B02D5 mov esi, [ecx]
    c.eax = R32(c.ebp + 0x8u);  // 000B02D7 mov eax, [ebp+0x08]
    c.edx = c.eax;  // 000B02DA mov edx, eax
    W32(c.edx, c.esi);  // 000B02DC mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000B02DE mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000B02E1 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 000B02E4 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 000B02E7 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 000B02EA mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000B02ED mov [edx+0x0C], ecx
    c.edi = Pop(c);  // 000B02F0 pop edi
    c.esi = Pop(c);  // 000B02F1 pop esi
    c.esp = c.ebp;  // 000B02F2 mov esp, ebp
    c.ebp = Pop(c);  // 000B02F4 pop ebp
    return Ret(c);  // 000B02F5 ret
loc_000B02F6:
    c.xmm[0] = c.xmm[5];  // 000B02F6 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[5]);  // 000B02F9 mulps xmm0, xmm5
    c.xmm[4] = c.xmm[0];  // 000B02FC movaps xmm4, xmm0
    c.xmm[6] = c.xmm[0];  // 000B02FF movaps xmm6, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000B0302 shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000B0306 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B030A addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B030E addss xmm0, xmm4
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B0312 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000B0317 movss xmm0, dword ptr [esp+0x20]
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x30u))) goto loc_000B034F;  // 000B0322 jb 0x000B034F
    c.xmm[0] = X86Xmm{};  // 000B0324 xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] >= F(c.esp + 0xCu))) goto loc_000B034F;  // 000B032C jb 0x000B034F
    c.ecx = R32(c.esi);  // 000B032E mov ecx, [esi]
    c.eax = R32(c.ebp + 0x8u);  // 000B0330 mov eax, [ebp+0x08]
    c.edx = c.eax;  // 000B0333 mov edx, eax
    W32(c.edx, c.ecx);  // 000B0335 mov [edx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 000B0337 mov ecx, [esi+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000B033A mov [edx+0x04], ecx
    c.ecx = R32(c.esi + 0x8u);  // 000B033D mov ecx, [esi+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000B0340 mov [edx+0x08], ecx
    c.ecx = R32(c.esi + 0xCu);  // 000B0343 mov ecx, [esi+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000B0346 mov [edx+0x0C], ecx
    c.edi = Pop(c);  // 000B0349 pop edi
    c.esi = Pop(c);  // 000B034A pop esi
    c.esp = c.ebp;  // 000B034B mov esp, ebp
    c.ebp = Pop(c);  // 000B034D pop ebp
    return Ret(c);  // 000B034E ret
loc_000B034F:
    c.xmm[0] = c.xmm[2];  // 000B034F movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 000B0352 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000B0355 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000B0358 shufps xmm4, xmm0, 0xAA
    c.xmm[6] = c.xmm[0];  // 000B035C movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000B035F shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B0363 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B0367 addss xmm0, xmm4
    M128(c.esp + 0x60u) = c.xmm[0];  // 000B036B movaps [esp+0x60], xmm0
    LoadSS(c, 4, R32(c.esp + 0x60u));  // 000B0370 movss xmm4, dword ptr [esp+0x60]
    c.xmm[7].u[0] = c.xmm[7].u[0];  // 000B0376 movss xmm7, xmm7
    ShufPs(c.xmm[7], c.xmm[7], 0x00u);  // 000B037A shufps xmm7, xmm7, 0x00
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000B037E shufps xmm4, xmm4, 0x00
    c.xmm[6] = c.xmm[4];  // 000B0382 movaps xmm6, xmm4
    MulPs(c.xmm[6], c.xmm[1]);  // 000B0385 mulps xmm6, xmm1
    c.xmm[0] = c.xmm[2];  // 000B0388 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[7]);  // 000B038B mulps xmm0, xmm7
    SubPs(c.xmm[0], c.xmm[6]);  // 000B038E subps xmm0, xmm6
    c.xmm[6] = c.xmm[0];  // 000B0391 movaps xmm6, xmm0
    c.xmm[0] = c.xmm[3];  // 000B0394 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[6]);  // 000B0397 mulps xmm0, xmm6
    c.xmm[6] = c.xmm[0];  // 000B039A movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 000B039D movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000B03A0 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000B03A4 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B03A8 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B03AC addss xmm0, xmm6
    c.xmm[6] = X86Xmm{};  // 000B03B0 xorps xmm6, xmm6
    M128(c.esp + 0x60u) = c.xmm[0];  // 000B03B3 movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 000B03B8 movss xmm0, dword ptr [esp+0x60]
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_000B0417;  // 000B03C1 jb 0x000B0417
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B03C3 movss xmm0, dword ptr [esp+0x10]
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_000B0417;  // 000B03CC jb 0x000B0417
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 000B03CE movss xmm6, dword ptr [esp+0x40]
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_000B0417;  // 000B03D7 jb 0x000B0417
    c.eax = R32(c.edx);  // 000B03D9 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000B03DB mov ecx, [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[6].f[0];  // 000B03DE divss xmm0, xmm6
    W32(c.esp + 0x10u, c.eax);  // 000B03E2 mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x8u);  // 000B03E6 mov eax, [edx+0x08]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B03E9 movss xmm0, xmm0
    W32(c.esp + 0x14u, c.ecx);  // 000B03ED mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000B03F1 mov ecx, [edx+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B03F4 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B03F8 mulps xmm1, xmm0
    W32(c.esp + 0x18u, c.eax);  // 000B03FB mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x8u);  // 000B03FF mov eax, [ebp+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 000B0402 mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 000B0406 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[0], c.xmm[1]);  // 000B040B addps xmm0, xmm1
    M128(c.eax) = c.xmm[0];  // 000B040E movups [eax], xmm0
    c.edi = Pop(c);  // 000B0411 pop edi
    c.esi = Pop(c);  // 000B0412 pop esi
    c.esp = c.ebp;  // 000B0413 mov esp, ebp
    c.ebp = Pop(c);  // 000B0415 pop ebp
    return Ret(c);  // 000B0416 ret
loc_000B0417:
    c.xmm[0] = c.xmm[1];  // 000B0417 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[5]);  // 000B041A mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 000B041D movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000B0420 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000B0424 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000B0427 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B042B addss xmm0, xmm7
    LoadSS(c, 7, R32(c.esp + 0x30u));  // 000B042F movss xmm7, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B0435 addss xmm0, xmm6
    c.xmm[6] = c.xmm[0];  // 000B0439 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 000B043C shufps xmm6, xmm0, 0x00
    c.xmm[0] = c.xmm[6];  // 000B0440 movaps xmm0, xmm6
    c.xmm[6] = c.xmm[5];  // 000B0443 movaps xmm6, xmm5
    MulPs(c.xmm[6], c.xmm[0]);  // 000B0446 mulps xmm6, xmm0
    ShufPs(c.xmm[7], c.xmm[7], 0x00u);  // 000B0449 shufps xmm7, xmm7, 0x00
    c.xmm[0] = c.xmm[1];  // 000B044D movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[7]);  // 000B0450 mulps xmm0, xmm7
    SubPs(c.xmm[0], c.xmm[6]);  // 000B0453 subps xmm0, xmm6
    c.xmm[6] = M128(c.esp + 0x70u);  // 000B0456 movaps xmm6, [esp+0x70]
    MulPs(c.xmm[6], c.xmm[0]);  // 000B045B mulps xmm6, xmm0
    c.xmm[0] = c.xmm[6];  // 000B045E movaps xmm0, xmm6
    c.xmm[7] = c.xmm[0];  // 000B0461 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000B0464 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000B0468 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B046C addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B0470 addss xmm0, xmm6
    c.xmm[6] = X86Xmm{};  // 000B0474 xorps xmm6, xmm6
    M128(c.esp + 0x70u) = c.xmm[0];  // 000B0477 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 000B047C movss xmm0, dword ptr [esp+0x70]
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_000B04DB;  // 000B0485 jb 0x000B04DB
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000B0487 movss xmm0, dword ptr [esp+0x20]
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_000B04DB;  // 000B0490 jb 0x000B04DB
    LoadSS(c, 7, R32(c.esp + 0x30u));  // 000B0492 movss xmm7, dword ptr [esp+0x30]
    if (!(c.xmm[7].f[0] >= c.xmm[0].f[0])) goto loc_000B04DB;  // 000B049B jb 0x000B04DB
    c.edx = R32(c.ecx);  // 000B049D mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000B049F mov eax, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[7].f[0];  // 000B04A2 divss xmm0, xmm7
    W32(c.esp + 0x14u, c.eax);  // 000B04A6 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 000B04AA mov eax, [ecx+0x0C]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B04AD movss xmm0, xmm0
    W32(c.esp + 0x10u, c.edx);  // 000B04B1 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B04B5 mov edx, [ecx+0x08]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B04B8 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[5], c.xmm[0]);  // 000B04BC mulps xmm5, xmm0
    W32(c.esp + 0x1Cu, c.eax);  // 000B04BF mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000B04C3 mov eax, [ebp+0x08]
    W32(c.esp + 0x18u, c.edx);  // 000B04C6 mov [esp+0x18], edx
    c.xmm[0] = M128(c.esp + 0x10u);  // 000B04CA movaps xmm0, [esp+0x10]
    AddPs(c.xmm[0], c.xmm[5]);  // 000B04CF addps xmm0, xmm5
    M128(c.eax) = c.xmm[0];  // 000B04D2 movups [eax], xmm0
    c.edi = Pop(c);  // 000B04D5 pop edi
    c.esi = Pop(c);  // 000B04D6 pop esi
    c.esp = c.ebp;  // 000B04D7 mov esp, ebp
    c.ebp = Pop(c);  // 000B04D9 pop ebp
    return Ret(c);  // 000B04DA ret
loc_000B04DB:
    c.xmm[0] = M128(0x7CC700u);  // 000B04DB movaps xmm0, [0x007CC700]
    LoadSS(c, 5, R32(c.esp + 0x50u));  // 000B04E2 movss xmm5, dword ptr [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 000B04E8 xorps xmm0, xmm1
    c.xmm[1].u[0] = c.xmm[5].u[0];  // 000B04EB movss xmm1, xmm5
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B04EF shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B04F3 mulps xmm0, xmm1
    MulPs(c.xmm[4], c.xmm[2]);  // 000B04F6 mulps xmm4, xmm2
    AddPs(c.xmm[0], c.xmm[4]);  // 000B04F9 addps xmm0, xmm4
    MulPs(c.xmm[3], c.xmm[0]);  // 000B04FC mulps xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 000B04FF movaps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 000B0502 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B0505 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B0509 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B050D addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B0511 addss xmm0, xmm1
    M128(c.esp + 0x70u) = c.xmm[0];  // 000B0515 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 000B051A movss xmm0, dword ptr [esp+0x70]
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_000B0573;  // 000B0523 jb 0x000B0573
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B0525 movss xmm0, dword ptr [esp+0x0C]
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_000B0573;  // 000B052E jb 0x000B0573
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) goto loc_000B0573;  // 000B0533 jb 0x000B0573
    c.ecx = R32(c.esi);  // 000B0535 mov ecx, [esi]
    c.eax = R32(c.esi + 0x8u);  // 000B0537 mov eax, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000B053A mov edx, [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[5].f[0];  // 000B053D divss xmm0, xmm5
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B0541 movss xmm0, xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000B0545 mov [esp+0x10], ecx
    c.ecx = R32(c.esi + 0xCu);  // 000B0549 mov ecx, [esi+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B054C shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[0]);  // 000B0550 mulps xmm2, xmm0
    W32(c.esp + 0x18u, c.eax);  // 000B0553 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x8u);  // 000B0557 mov eax, [ebp+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000B055A mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 000B055E mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 000B0562 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[0], c.xmm[2]);  // 000B0567 addps xmm0, xmm2
    M128(c.eax) = c.xmm[0];  // 000B056A movups [eax], xmm0
    c.edi = Pop(c);  // 000B056D pop edi
    c.esi = Pop(c);  // 000B056E pop esi
    c.esp = c.ebp;  // 000B056F mov esp, ebp
    c.ebp = Pop(c);  // 000B0571 pop ebp
    return Ret(c);  // 000B0572 ret
loc_000B0573:
    c.ecx = R32(c.edi);  // 000B0573 mov ecx, [edi]
    c.eax = R32(c.ebp + 0x8u);  // 000B0575 mov eax, [ebp+0x08]
    c.edx = c.eax;  // 000B0578 mov edx, eax
    W32(c.edx, c.ecx);  // 000B057A mov [edx], ecx
    c.ecx = R32(c.edi + 0x4u);  // 000B057C mov ecx, [edi+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 000B057F mov [edx+0x04], ecx
    c.ecx = R32(c.edi + 0x8u);  // 000B0582 mov ecx, [edi+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000B0585 mov [edx+0x08], ecx
    c.ecx = R32(c.edi + 0xCu);  // 000B0588 mov ecx, [edi+0x0C]
    c.edi = Pop(c);  // 000B058B pop edi
    W32(c.edx + 0xCu, c.ecx);  // 000B058C mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 000B058F pop esi
    c.esp = c.ebp;  // 000B0590 mov esp, ebp
    c.ebp = Pop(c);  // 000B0592 pop ebp
    return Ret(c);  // 000B0593 ret
}

// CM_QuadTreeLeaf (000B15C0)
// the cell of a 2D quad tree holding a point: from the root (+0x10 center, 16 bytes; +0x20 half size) down the child
// indexes (+4, words; above 0 a node whose children are at index + 0..3, + 2 for x and + 1 for y at or past the
// center), each step halving the size (every lane) and moving the center by it towards the point (the sign of point -
// center, every lane); the cell's center and half size out; returns the leaf (+0xc less 8 times its last index)
void CM_QuadTreeLeaf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B15C0 push ebp
    c.ebp = c.esp;  // 000B15C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B15C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000B15C6 sub esp, 0x24
    LoadSS(c, 2, R32(0x83EB24u));  // 000B15C9 movss xmm2, dword ptr [0x0083EB24]
    Push(c, c.ebx);  // 000B15D1 push ebx
    c.eax = c.ecx + 0x10u;  // 000B15D2 lea eax, [ecx+0x10]
    Push(c, c.esi);  // 000B15D5 push esi
    Push(c, c.edi);  // 000B15D6 push edi
    c.edx = c.eax;  // 000B15D7 mov edx, eax
    c.ebx = R32(c.edx);  // 000B15D9 mov ebx, [edx]
    c.eax = R32(c.ebp + 0xCu);  // 000B15DB mov eax, [ebp+0x0C]
    c.edi = c.eax;  // 000B15DE mov edi, eax
    W32(c.edi, c.ebx);  // 000B15E0 mov [edi], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000B15E2 mov ebx, [edx+0x04]
    W32(c.edi + 0x4u, c.ebx);  // 000B15E5 mov [edi+0x04], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000B15E8 mov ebx, [edx+0x08]
    W32(c.edi + 0x8u, c.ebx);  // 000B15EB mov [edi+0x08], ebx
    c.edx = R32(c.edx + 0xCu);  // 000B15EE mov edx, [edx+0x0C]
    W32(c.edi + 0xCu, c.edx);  // 000B15F1 mov [edi+0x0C], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B15F4 mov edx, [ecx+0x04]
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 000B15F7 movss xmm1, dword ptr [ecx+0x20]
    c.esi = 0u;  // 000B15FC xor esi, esi
    ua = uint32_t(R16(c.edx)); ub = (c.esi & 0xFFFF);
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B1601 shufps xmm1, xmm1, 0x00
    M128(c.esp + 0x20u) = c.xmm[1];  // 000B1605 movaps [esp+0x20], xmm1
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000B160A shufps xmm2, xmm2, 0x00
    if (int16_t(ua) <= int16_t(ub)) goto loc_000B167F;  // 000B160E jle 0x000B167F
    c.edi = R32(c.ebp + 0x8u);  // 000B1610 mov edi, [ebp+0x08]
loc_000B1613:
    LoadSS(c, 0, R32(c.edi));  // 000B1613 movss xmm0, dword ptr [edi]
    fa = c.xmm[0].f[0]; fb = F(c.eax);
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.esi * 2)))));  // 000B161A movsx esi, word ptr [edx+esi*2]
    MulPs(c.xmm[1], c.xmm[2]);  // 000B161E mulps xmm1, xmm2
    if (fa >= fb) {  // 000B1621 jb 0x000B1626
        c.esi = c.esi + 0x2u;  // 000B1623 add esi, 0x02
    }
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 000B1626 movss xmm0, dword ptr [edi+0x04]
    if (c.xmm[0].f[0] >= F(c.eax + 0x4u)) {  // 000B162F jb 0x000B1632
        c.esi = c.esi + 1u;  // 000B1631 inc esi
    }
    c.xmm[3] = M128(c.eax);  // 000B1632 movaps xmm3, [eax]
    c.xmm[0] = M128(c.edi);  // 000B1635 movaps xmm0, [edi]
    c.edx = c.eax;  // 000B1638 mov edx, eax
    c.ebx = R32(c.edx);  // 000B163A mov ebx, [edx]
    W32(c.esp + 0x10u, c.ebx);  // 000B163C mov [esp+0x10], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000B1640 mov ebx, [edx+0x04]
    SubPs(c.xmm[0], c.xmm[3]);  // 000B1643 subps xmm0, xmm3
    c.xmm[3] = M128(0x7CC960u);  // 000B1646 movaps xmm3, [0x007CC960]
    W32(c.esp + 0x14u, c.ebx);  // 000B164D mov [esp+0x14], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000B1651 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B1654 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a & b; } }  // 000B1657 andps xmm0, xmm3
    W32(c.esp + 0x1Cu, c.edx);  // 000B165A mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.ebx);  // 000B165E mov [esp+0x18], ebx
    c.xmm[3] = M128(c.esp + 0x10u);  // 000B1662 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 000B1667 xorps xmm0, xmm1
    AddPs(c.xmm[3], c.xmm[0]);  // 000B166A addps xmm3, xmm0
    M128(c.eax) = c.xmm[3];  // 000B166D movaps [eax], xmm3
    c.edx = R32(c.ecx + 0x4u);  // 000B1670 mov edx, [ecx+0x04]
    if (int16_t(uint32_t(R16(c.edx + c.esi * 2))) > int16_t(0x0u)) goto loc_000B1613;  // 000B1678 jnle 0x000B1613
    M128(c.esp + 0x20u) = c.xmm[1];  // 000B167A movaps [esp+0x20], xmm1
loc_000B167F:
    c.eax = R32(c.ebp + 0x10u);  // 000B167F mov eax, [ebp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 000B1682 movss xmm0, dword ptr [esp+0x20]
    W32(c.eax, c.xmm[0].u[0]);  // 000B1688 movss [eax], xmm0
    c.edx = R32(c.ecx + 0x4u);  // 000B168C mov edx, [ecx+0x04]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.esi * 2)))));  // 000B168F movsx eax, word ptr [edx+esi*2]
    c.eax = c.eax << 3u;  // 000B1693 shl eax, 0x03
    c.edi = Pop(c);  // 000B1696 pop edi
    c.edx = c.eax;  // 000B1697 mov edx, eax
    c.eax = R32(c.ecx + 0xCu);  // 000B1699 mov eax, [ecx+0x0C]
    c.esi = Pop(c);  // 000B169C pop esi
    c.eax = c.eax - c.edx;  // 000B169D sub eax, edx
    c.ebx = Pop(c);  // 000B169F pop ebx
    c.esp = c.ebp;  // 000B16A0 mov esp, ebp
    c.ebp = Pop(c);  // 000B16A2 pop ebp
    return Ret(c, 0xC);  // 000B16A3 ret 0x0C
}

// CM_RayHitsTriangle (002CAF70)
// Moller-Trumbore: the segment from origin along dir (unnormalized) against the triangle a, b, c: a determinant whose
// size (x87) is below 0x0083ed50 misses; the fraction t in [0, max], the barycentrics u, v at or above 0 with u + v at
// most 1; a hit stores t. The game leaves the answer in al over the direction's address
void CM_RayHitsTriangle(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002CAF70 push ebp
    c.ebp = c.esp;  // 002CAF71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CAF73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 002CAF76 sub esp, 0x20
    c.xmm[3] = M128(c.eax);  // 002CAF79 movaps xmm3, [eax]
    c.edx = R32(c.ebp + 0x10u);  // 002CAF7C mov edx, [ebp+0x10]
    c.eax = R32(c.ebp + 0xCu);  // 002CAF7F mov eax, [ebp+0x0C]
    c.xmm[4] = M128(c.edx);  // 002CAF82 movaps xmm4, [edx]
    c.xmm[0] = M128(c.eax);  // 002CAF85 movaps xmm0, [eax]
    c.xmm[5] = M128(c.ecx);  // 002CAF88 movaps xmm5, [ecx]
    c.xmm[2] = M128(0x82E0B0u);  // 002CAF8B movaps xmm2, [0x0082E0B0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 002CAF92 xorps xmm2, xmm0
    SubPs(c.xmm[4], c.xmm[3]);  // 002CAF95 subps xmm4, xmm3
    SubPs(c.xmm[5], c.xmm[3]);  // 002CAF98 subps xmm5, xmm3
    c.xmm[1] = c.xmm[4];  // 002CAF9B movaps xmm1, xmm4
    ShufPs(c.xmm[1], c.xmm[4], 0xC9u);  // 002CAF9E shufps xmm1, xmm4, 0xC9
    c.xmm[0] = c.xmm[5];  // 002CAFA2 movaps xmm0, xmm5
    ShufPs(c.xmm[0], c.xmm[5], 0xC9u);  // 002CAFA5 shufps xmm0, xmm5, 0xC9
    MulPs(c.xmm[0], c.xmm[4]);  // 002CAFA9 mulps xmm0, xmm4
    c.xmm[6] = c.xmm[5];  // 002CAFAC movaps xmm6, xmm5
    MulPs(c.xmm[6], c.xmm[1]);  // 002CAFAF mulps xmm6, xmm1
    c.xmm[1] = c.xmm[6];  // 002CAFB2 movaps xmm1, xmm6
    SubPs(c.xmm[1], c.xmm[0]);  // 002CAFB5 subps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 002CAFB8 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 002CAFBC movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 002CAFBF mulps xmm0, xmm2
    c.xmm[6] = c.xmm[0];  // 002CAFC2 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002CAFC5 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002CAFC8 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CAFCC shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CAFD0 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CAFD4 addss xmm0, xmm6
    M128(c.esp) = c.xmm[0];  // 002CAFD8 movaps [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 002CAFDC fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002CAFDF fabs
    x87_push(c, double(F(0x83ED50u)));  // 002CAFE1 fld [0x0083ED50]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002CAFE7 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002CAFE9 fstp st0
    if (da > db) goto loc_002CB0E7;  // 002CAFEB jnbe 0x002CB0E7
    c.ecx = R32(c.ebp + 0x8u);  // 002CAFF1 mov ecx, [ebp+0x08]
    c.xmm[0] = M128(c.ecx);  // 002CAFF4 movaps xmm0, [ecx]
    SubPs(c.xmm[0], c.xmm[3]);  // 002CAFF7 subps xmm0, xmm3
    MulPs(c.xmm[1], c.xmm[0]);  // 002CAFFA mulps xmm1, xmm0
    c.xmm[3] = c.xmm[1];  // 002CAFFD movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 002CB000 shufps xmm3, xmm1, 0xAA
    c.xmm[6] = c.xmm[1];  // 002CB004 movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 002CB007 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002CB00B addss xmm1, xmm6
    c.xmm[6] = X86Xmm{};  // 002CB00F xorps xmm6, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CB012 addss xmm1, xmm3
    LoadSS(c, 3, R32(c.esp));  // 002CB016 movss xmm3, dword ptr [esp]
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 002CB01B shufps xmm3, xmm3, 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 002CB01F divss xmm1, xmm3
    M128(c.esp) = c.xmm[1];  // 002CB023 movaps [esp], xmm1
    LoadSS(c, 1, R32(c.esp));  // 002CB027 movss xmm1, dword ptr [esp]
    if (c.xmm[6].f[0] > c.xmm[1].f[0]) goto loc_002CB0E7;  // 002CB02F jnbe 0x002CB0E7
    if (c.xmm[1].f[0] > F(c.ebp + 0x14u)) goto loc_002CB0E7;  // 002CB039 jnbe 0x002CB0E7
    c.xmm[1] = c.xmm[0];  // 002CB03F movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 002CB042 shufps xmm1, xmm0, 0xC9
    MulPs(c.xmm[1], c.xmm[2]);  // 002CB046 mulps xmm1, xmm2
    c.xmm[7] = c.xmm[2];  // 002CB049 movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0xC9u);  // 002CB04C shufps xmm7, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[7]);  // 002CB050 mulps xmm0, xmm7
    SubPs(c.xmm[0], c.xmm[1]);  // 002CB053 subps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002CB056 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 002CB059 shufps xmm1, xmm0, 0xC9
    c.xmm[0] = c.xmm[1];  // 002CB05D movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[4]);  // 002CB060 mulps xmm0, xmm4
    c.xmm[2] = c.xmm[0];  // 002CB063 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002CB066 shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002CB06A movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002CB06D shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002CB071 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CB075 addss xmm0, xmm2
    c.xmm[2] = M128(0x82E620u);  // 002CB079 movaps xmm2, [0x0082E620]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 002CB080 xorps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002CB083 divss xmm2, xmm3
    M128(c.esp + 0x10u) = c.xmm[2];  // 002CB087 movaps [esp+0x10], xmm2
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002CB08C movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[6].f[0] > c.xmm[0].f[0]) goto loc_002CB0E7;  // 002CB095 jnbe 0x002CB0E7
    MulPs(c.xmm[1], c.xmm[5]);  // 002CB097 mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 002CB09A movaps xmm2, xmm1
    c.xmm[4] = c.xmm[1];  // 002CB09D movaps xmm4, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 002CB0A0 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 002CB0A4 shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002CB0A8 addss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002CB0AC addss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 002CB0B0 divss xmm1, xmm3
    M128(c.esp + 0x10u) = c.xmm[1];  // 002CB0B4 movaps [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002CB0B9 movss xmm1, dword ptr [esp+0x10]
    if (!(c.xmm[1].f[0] >= c.xmm[6].f[0])) goto loc_002CB0E7;  // 002CB0C2 jb 0x002CB0E7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CB0C4 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 002CB0C8 movss xmm1, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002CB0E7;  // 002CB0D3 jb 0x002CB0E7
    c.edx = R32(c.ebp + 0x18u);  // 002CB0D5 mov edx, [ebp+0x18]
    LoadSS(c, 0, R32(c.esp));  // 002CB0D8 movss xmm0, dword ptr [esp]
    W32(c.edx, c.xmm[0].u[0]);  // 002CB0DD movss [edx], xmm0
    SetLow8(c.eax, 0x1u);  // 002CB0E1 mov al, 0x01
    c.esp = c.ebp;  // 002CB0E3 mov esp, ebp
    c.ebp = Pop(c);  // 002CB0E5 pop ebp
    return Ret(c);  // 002CB0E6 ret
loc_002CB0E7:
    SetLow8(c.eax, 0u);  // 002CB0E7 xor al, al
    c.esp = c.ebp;  // 002CB0E9 mov esp, ebp
    c.ebp = Pop(c);  // 002CB0EB pop ebp
    return Ret(c);  // 002CB0EC ret
}

// CM_GatherBoxCandidates (002CB0F0)
// the world quad trees (record 0x0095f4fc: count +0xc, trees from +0x10) whose bounds (+0x40 mins, +0x50 maxs) meet
// the box: both candidate lists cleared (triangles +0x1004, brushes +0x804), the clip map's checkcount (+0x60) bumped,
// and each such tree walked (0x002c6840); returns the tree count (the clip map when there are none), as the game leaves
// it in eax
void CM_GatherBoxCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CB0F0 push ebp
    c.ebp = c.esp;  // 002CB0F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CB0F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x8u;  // 002CB0F6 sub esp, 0x08
    c.eax = R32(c.ebp + 0xCu);  // 002CB0F9 mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x10u);  // 002CB0FC mov ecx, [ebp+0x10]
    Push(c, c.ebx);  // 002CB0FF push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002CB100 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 002CB103 push esi
    c.esi = 0u;  // 002CB104 xor esi, esi
    W32(c.eax + 0x1004u, c.esi);  // 002CB106 mov [eax+0x1004], esi
    c.eax = R32(0x95F6B8u);  // 002CB10C mov eax, [0x0095F6B8]
    W32(c.ecx + 0x804u, c.esi);  // 002CB111 mov [ecx+0x804], esi
    W32(c.eax + 0x60u, R32(c.eax + 0x60u) + 1u);  // 002CB117 inc [eax+0x60]
    c.ecx = R32(0x95F4FCu);  // 002CB11A mov ecx, [0x0095F4FC]
    if (int32_t(R32(c.ecx + 0xCu)) <= int32_t(c.esi)) goto loc_002CB19A;  // 002CB123 jle 0x002CB19A
    W32(c.esp + 0xCu, 0x10u);  // 002CB125 mov dword ptr [esp+0x0C], 0x10
    // 002CB12D lea ecx, [ecx] (filler)
loc_002CB130:
    c.edx = R32(c.esp + 0xCu);  // 002CB130 mov edx, [esp+0x0C]
    c.eax = R32(c.edx + c.ecx * 1);  // 002CB134 mov eax, [edx+ecx*1]
    c.xmm[0] = M128(c.eax + 0x50u);  // 002CB137 movaps xmm0, [eax+0x50]
    c.xmm[1] = M128(c.ebx);  // 002CB13B movaps xmm1, [ebx]
    c.xmm[2] = M128(c.eax + 0x40u);  // 002CB13E movaps xmm2, [eax+0x40]
    SubPs(c.xmm[1], c.xmm[0]);  // 002CB142 subps xmm1, xmm0
    c.xmm[0] = M128(c.edi);  // 002CB145 movaps xmm0, [edi]
    SubPs(c.xmm[2], c.xmm[0]);  // 002CB148 subps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002CB14B maxps xmm2, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002CB14E cmpps xmm2, [0x0082E3C0], 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002CB156 movmskps edx, xmm2
    c.edx = c.edx & 0x7u;  // 002CB159 and edx, 0x07
    if ((c.edx & 0xFF) == 0x7u) {  // 002CB15F jnz 0x002CB187
        c.ecx = R32(c.ebp + 0x10u);  // 002CB161 mov ecx, [ebp+0x10]
        c.edx = R32(c.ebp + 0xCu);  // 002CB164 mov edx, [ebp+0x0C]
        Push(c, c.ecx);  // 002CB167 push ecx
        c.ecx = R32(c.eax + 0x20u);  // 002CB168 mov ecx, [eax+0x20]
        Push(c, c.edx);  // 002CB16B push edx
        Push(c, c.edi);  // 002CB16C push edi
        Push(c, c.ebx);  // 002CB16D push ebx
        Push(c, c.ecx);  // 002CB16E push ecx
        c.ecx = R32(c.eax + 0x4u);  // 002CB16F mov ecx, [eax+0x04]
        c.edx = c.eax + 0x10u;  // 002CB172 lea edx, [eax+0x10]
        Push(c, c.edx);  // 002CB175 push edx
        Push(c, c.ecx);  // 002CB176 push ecx
        Push(c, c.esi);  // 002CB177 push esi
        Push(c, c.eax);  // 002CB178 push eax
        CallAt(c, 0x002C6840, 0x002CB17E);  // 002CB179 call 0x002C6840
        c.ecx = R32(0x95F4FCu);  // 002CB17E mov ecx, [0x0095F4FC]
        c.esp = c.esp + 0x24u;  // 002CB184 add esp, 0x24
    }
    c.edx = R32(c.esp + 0xCu);  // 002CB187 mov edx, [esp+0x0C]
    c.eax = R32(c.ecx + 0xCu);  // 002CB18B mov eax, [ecx+0x0C]
    c.esi = c.esi + 1u;  // 002CB18E inc esi
    c.edx = c.edx + 0x4u;  // 002CB18F add edx, 0x04
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0xCu, c.edx);  // 002CB194 mov [esp+0x0C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002CB130;  // 002CB198 jl 0x002CB130
loc_002CB19A:
    c.esi = Pop(c);  // 002CB19A pop esi
    c.ebx = Pop(c);  // 002CB19B pop ebx
    c.esp = c.ebp;  // 002CB19C mov esp, ebp
    c.ebp = Pop(c);  // 002CB19E pop ebp
    return Ret(c);  // 002CB19F ret
}

// CM_TestBoxInBrush (002CB1A0)
// Q3's CM_TestBoxInBrush: the brush's bounds (+0x10 center, +0x20 half size) against the trace's (+0x20 maxs, +0x30
// mins) within the margins at 0x0082e3c0; then each side plane (+0x34, count +0x30, {normal, dist}): for a capsule
// (+0x160) the start (+0) moved by the capsule offset (+0x140) away from the plane, against dist plus the radius
// (+0x164); for a box the box's corner rows (+0x60, chosen by the normal's negative signs) and the start; any side
// in front ends it. Inside all: startsolid, allsolid, fraction 0 and the brush's contents (+8 into +0x128)
void CM_TestBoxInBrush(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002CB1A0 push ebp
    c.ebp = c.esp;  // 002CB1A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CB1A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 002CB1A6 sub esp, 0x44
    Push(c, c.ebx);  // 002CB1A9 push ebx
    Push(c, c.esi);  // 002CB1AA push esi
    Push(c, c.edi);  // 002CB1AB push edi
    c.edi = R32(c.ebp + 0x8u);  // 002CB1AC mov edi, [ebp+0x08]
    c.eax = c.edi + 0x20u;  // 002CB1AF lea eax, [edi+0x20]
    c.xmm[3] = M128(c.eax);  // 002CB1B2 movaps xmm3, [eax]
    c.edx = c.eax;  // 002CB1B5 mov edx, eax
    c.esi = R32(c.edx);  // 002CB1B7 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 002CB1B9 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002CB1BD mov esi, [edx+0x04]
    c.xmm[4] = M128(c.edi + 0x10u);  // 002CB1C0 movaps xmm4, [edi+0x10]
    W32(c.esp + 0x14u, c.esi);  // 002CB1C4 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 002CB1C8 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002CB1CB mov edx, [edx+0x0C]
    c.xmm[0] = M128(0x82E3C0u);  // 002CB1CE movaps xmm0, [0x0082E3C0]
    W32(c.esp + 0x18u, c.esi);  // 002CB1D5 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edx);  // 002CB1D9 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002CB1DD movaps xmm1, [esp+0x10]
    c.edx = c.edi + 0x10u;  // 002CB1E2 lea edx, [edi+0x10]
    c.esi = c.edx;  // 002CB1E5 mov esi, edx
    c.ebx = R32(c.esi);  // 002CB1E7 mov ebx, [esi]
    W32(c.esp + 0x20u, c.ebx);  // 002CB1E9 mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002CB1ED mov ebx, [esi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002CB1F0 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002CB1F4 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002CB1F7 mov esi, [esi+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 002CB1FA mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.esi);  // 002CB1FE mov [esp+0x2C], esi
    c.xmm[2] = M128(c.esp + 0x20u);  // 002CB202 movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[1]);  // 002CB207 addps xmm2, xmm1
    c.xmm[1] = M128(c.ecx + 0x20u);  // 002CB20A movaps xmm1, [ecx+0x20]
    SubPs(c.xmm[1], c.xmm[2]);  // 002CB20E subps xmm1, xmm2
    c.xmm[2] = M128(c.ecx + 0x30u);  // 002CB211 movaps xmm2, [ecx+0x30]
    SubPs(c.xmm[4], c.xmm[3]);  // 002CB215 subps xmm4, xmm3
    SubPs(c.xmm[4], c.xmm[2]);  // 002CB218 subps xmm4, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 002CB21B maxps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002CB21E cmpps xmm4, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002CB222 movmskps eax, xmm4
    c.eax = c.eax & 0x7u;  // 002CB225 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002CB412;  // 002CB22A jnz 0x002CB412
    c.eax = R32(c.ecx + 0x160u);  // 002CB230 mov eax, [ecx+0x160]
    ua = c.eax;
    c.xmm[2] = X86Xmm{};  // 002CB238 xorps xmm2, xmm2
    if (ua == 0) goto loc_002CB33C;  // 002CB23B jz 0x002CB33C
    c.esi = R32(c.edi + 0x30u);  // 002CB241 mov esi, [edi+0x30]
    c.edx = 0u;  // 002CB244 xor edx, edx
    if (int32_t(c.esi) == 0) goto loc_002CB3F3;  // 002CB248 jbe 0x002CB3F3
    c.xmm[4] = M128(c.ecx + 0x140u);  // 002CB24E movaps xmm4, [ecx+0x140]
    c.eax = R32(c.edi + 0x34u);  // 002CB255 mov eax, [edi+0x34]
    goto loc_002CB260;  // 002CB258 jmp 0x002CB260
loc_002CB260:
    c.xmm[3] = M128(c.eax);  // 002CB260 movaps xmm3, [eax]
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 002CB263 movss xmm1, dword ptr [eax+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0x164u));  // 002CB268 addss xmm1, [ecx+0x164]
    c.xmm[0] = c.xmm[3];  // 002CB270 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 002CB273 mulps xmm0, xmm4
    c.xmm[5] = c.xmm[0];  // 002CB276 movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 002CB279 movaps xmm6, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 002CB27C shufps xmm5, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 002CB280 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CB284 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002CB288 addss xmm0, xmm5
    M128(c.esp + 0x30u) = c.xmm[0];  // 002CB28C movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002CB291 movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002CB29A jbe 0x002CB2A4
        c.xmm[0] = M128(c.ecx);  // 002CB29C movaps xmm0, [ecx]
        SubPs(c.xmm[0], c.xmm[4]);  // 002CB29F subps xmm0, xmm4
        goto loc_002CB2F2;  // 002CB2A2 jmp 0x002CB2F2
    }
    c.edi = c.ecx + 0x140u;  // 002CB2A4 lea edi, [ecx+0x140]
    c.ebx = R32(c.edi);  // 002CB2AA mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 002CB2AC mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002CB2B0 mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002CB2B3 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002CB2B7 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002CB2BA mov edi, [edi+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 002CB2BD mov [esp+0x2C], edi
    W32(c.esp + 0x28u, c.ebx);  // 002CB2C1 mov [esp+0x28], ebx
    c.xmm[5] = M128(c.esp + 0x20u);  // 002CB2C5 movaps xmm5, [esp+0x20]
    c.edi = c.ecx;  // 002CB2CA mov edi, ecx
    c.ebx = R32(c.edi);  // 002CB2CC mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 002CB2CE mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002CB2D2 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 002CB2D5 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002CB2D9 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002CB2DC mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 002CB2DF mov [esp+0x1C], edi
    c.edi = R32(c.ebp + 0x8u);  // 002CB2E3 mov edi, [ebp+0x08]
    W32(c.esp + 0x18u, c.ebx);  // 002CB2E6 mov [esp+0x18], ebx
    c.xmm[0] = M128(c.esp + 0x10u);  // 002CB2EA movaps xmm0, [esp+0x10]
    AddPs(c.xmm[0], c.xmm[5]);  // 002CB2EF addps xmm0, xmm5
loc_002CB2F2:
    MulPs(c.xmm[0], c.xmm[3]);  // 002CB2F2 mulps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002CB2F5 movaps xmm3, xmm0
    c.xmm[5] = c.xmm[0];  // 002CB2F8 movaps xmm5, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002CB2FB shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 002CB2FF shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002CB303 addss xmm0, xmm5
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002CB307 movss xmm1, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CB30B addss xmm0, xmm3
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002CB30F shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CB313 subss xmm0, xmm1
    M128(c.esp + 0x40u) = c.xmm[0];  // 002CB317 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002CB31C movss xmm0, dword ptr [esp+0x40]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002CB412;  // 002CB325 jnbe 0x002CB412
    c.edx = c.edx + 1u;  // 002CB32B inc edx
    c.eax = c.eax + 0x10u;  // 002CB32C add eax, 0x10
    if (c.edx < c.esi) goto loc_002CB260;  // 002CB331 jb 0x002CB260
    goto loc_002CB3F3;  // 002CB337 jmp 0x002CB3F3
loc_002CB33C:
    c.ebx = R32(c.edi + 0x30u);  // 002CB33C mov ebx, [edi+0x30]
    c.esi = 0u;  // 002CB33F xor esi, esi
    if (int32_t(c.ebx) == 0) goto loc_002CB3F3;  // 002CB343 jbe 0x002CB3F3
    c.xmm[4] = M128(c.ecx);  // 002CB349 movaps xmm4, [ecx]
    c.eax = R32(c.edi + 0x34u);  // 002CB34C mov eax, [edi+0x34]
loc_002CB350:
    LoadSS(c, 3, R32(c.eax + 0xCu));  // 002CB350 movss xmm3, dword ptr [eax+0x0C]
    c.edx = 0u;  // 002CB355 xor edx, edx
    if (c.xmm[2].f[0] > F(c.eax)) {  // 002CB35A jbe 0x002CB361
        c.edx = 0x1u;  // 002CB35C mov edx, 0x01
    }
    if (c.xmm[2].f[0] > F(c.eax + 0x4u)) {  // 002CB365 jbe 0x002CB36A
        c.edx = c.edx | 0x2u;  // 002CB367 or edx, 0x02
    }
    if (c.xmm[2].f[0] > F(c.eax + 0x8u)) {  // 002CB36E jbe 0x002CB373
        c.edx = c.edx | 0x4u;  // 002CB370 or edx, 0x04
    }
    c.xmm[1] = M128(c.eax);  // 002CB373 movaps xmm1, [eax]
    c.edx = c.edx + 0x6u;  // 002CB376 add edx, 0x06
    c.edx = c.edx << 4u;  // 002CB379 shl edx, 0x04
    c.xmm[0] = M128(c.edx + c.ecx);  // 002CB37C movaps xmm0, [edx+ecx*1]
    MulPs(c.xmm[0], c.xmm[1]);  // 002CB380 mulps xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 002CB383 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 002CB386 shufps xmm5, xmm0, 0xAA
    c.xmm[6] = c.xmm[0];  // 002CB38A movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 002CB38D shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CB391 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002CB395 addss xmm0, xmm5
    c.xmm[5] = c.xmm[0];  // 002CB399 movaps xmm5, xmm0
    c.xmm[0].u[0] = c.xmm[3].u[0];  // 002CB39C movss xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002CB3A0 shufps xmm0, xmm0, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 002CB3A4 subss xmm0, xmm5
    M128(c.esp + 0x40u) = c.xmm[0];  // 002CB3A8 movaps [esp+0x40], xmm0
    c.xmm[0] = c.xmm[4];  // 002CB3AD movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[1]);  // 002CB3B0 mulps xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 002CB3B3 movss xmm1, dword ptr [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 002CB3B9 movaps xmm3, xmm0
    c.xmm[5] = c.xmm[0];  // 002CB3BC movaps xmm5, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002CB3BF shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 002CB3C3 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002CB3C7 addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CB3CB addss xmm0, xmm3
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002CB3CF shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CB3D3 subss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 002CB3D7 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002CB3DC movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002CB412;  // 002CB3E5 jnbe 0x002CB412
    c.esi = c.esi + 1u;  // 002CB3E7 inc esi
    c.eax = c.eax + 0x10u;  // 002CB3E8 add eax, 0x10
    if (c.esi < c.ebx) goto loc_002CB350;  // 002CB3ED jb 0x002CB350
loc_002CB3F3:
    W8(c.ecx + 0x13Cu, uint8_t(0x1u));  // 002CB3F3 mov byte ptr [ecx+0x13C], 0x01
    W8(c.ecx + 0x13Du, uint8_t(0x1u));  // 002CB3FA mov byte ptr [ecx+0x13D], 0x01
    W32(c.ecx + 0x120u, c.xmm[2].u[0]);  // 002CB401 movss [ecx+0x120], xmm2
    c.edx = R32(c.edi + 0x8u);  // 002CB409 mov edx, [edi+0x08]
    W32(c.ecx + 0x128u, c.edx);  // 002CB40C mov [ecx+0x128], edx
loc_002CB412:
    c.edi = Pop(c);  // 002CB412 pop edi
    c.esi = Pop(c);  // 002CB413 pop esi
    c.ebx = Pop(c);  // 002CB414 pop ebx
    c.esp = c.ebp;  // 002CB415 mov esp, ebp
    c.ebp = Pop(c);  // 002CB417 pop ebp
    return Ret(c);  // 002CB418 ret
}

// CM_BrushPointTest (002CB420)
// whether a point (16-byte aligned) is outside a brush's bounds (+0x10 center, +0x20 half size; per axis the larger of
// center - half - p and p - center - half not below 0x0082e680) or behind every side plane (+0x30 count, +0x34 sides
// {normal, dist}, the dot product summed x, y, z): 1; 0 at the first side with p . normal - dist at or above 0. The
// game leaves the answer in al over what eax held (the point, or the side index)
void CM_BrushPointTest(X86Context& c) {
    Push(c, c.ebp);  // 002CB420 push ebp
    c.ebp = c.esp;  // 002CB421 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CB423 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 002CB426 sub esp, 0x38
    Push(c, c.esi);  // 002CB429 push esi
    c.xmm[2] = M128(c.ecx + 0x20u);  // 002CB42A movaps xmm2, [ecx+0x20]
    c.eax = c.ecx + 0x20u;  // 002CB42E lea eax, [ecx+0x20]
    c.edx = c.eax;  // 002CB431 mov edx, eax
    c.esi = R32(c.edx);  // 002CB433 mov esi, [edx]
    W32(c.esp + 0xCu, c.esi);  // 002CB435 mov [esp+0x0C], esi
    c.esi = R32(c.edx + 0x4u);  // 002CB439 mov esi, [edx+0x04]
    c.eax = R32(c.ebp + 0x8u);  // 002CB43C mov eax, [ebp+0x08]
    W32(c.esp + 0x10u, c.esi);  // 002CB43F mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x8u);  // 002CB443 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002CB446 mov edx, [edx+0x0C]
    c.xmm[3] = M128(0x82E680u);  // 002CB449 movaps xmm3, [0x0082E680]
    W32(c.esp + 0x14u, c.esi);  // 002CB450 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.edx);  // 002CB454 mov [esp+0x18], edx
    c.xmm[0] = M128(c.esp + 0xCu);  // 002CB458 movaps xmm0, [esp+0x0C]
    c.edx = c.ecx + 0x10u;  // 002CB45D lea edx, [ecx+0x10]
    c.esi = c.edx;  // 002CB460 mov esi, edx
    Push(c, c.edi);  // 002CB462 push edi
    c.edi = R32(c.esi);  // 002CB463 mov edi, [esi]
    W32(c.esp + 0x20u, c.edi);  // 002CB465 mov [esp+0x20], edi
    c.edi = R32(c.esi + 0x4u);  // 002CB469 mov edi, [esi+0x04]
    W32(c.esp + 0x24u, c.edi);  // 002CB46C mov [esp+0x24], edi
    c.edi = R32(c.esi + 0x8u);  // 002CB470 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002CB473 mov esi, [esi+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 002CB476 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.esi);  // 002CB47A mov [esp+0x2C], esi
    c.xmm[1] = M128(c.esp + 0x20u);  // 002CB47E movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[0]);  // 002CB483 addps xmm1, xmm0
    c.xmm[0] = M128(c.edx);  // 002CB486 movaps xmm0, [edx]
    SubPs(c.xmm[0], c.xmm[2]);  // 002CB489 subps xmm0, xmm2
    c.xmm[2] = M128(c.eax);  // 002CB48C movaps xmm2, [eax]
    c.xmm[4] = c.xmm[2];  // 002CB48F movaps xmm4, xmm2
    SubPs(c.xmm[0], c.xmm[2]);  // 002CB492 subps xmm0, xmm2
    SubPs(c.xmm[4], c.xmm[1]);  // 002CB495 subps xmm4, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002CB498 maxps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002CB49B cmpps xmm0, xmm3, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002CB49F movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002CB4A2 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_002CB546;  // 002CB4A8 jnz 0x002CB546
    c.edx = R32(c.ecx + 0x30u);  // 002CB4AE mov edx, [ecx+0x30]
    c.eax = 0u;  // 002CB4B1 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_002CB546;  // 002CB4B5 jbe 0x002CB546
    c.ecx = R32(c.ecx + 0x34u);  // 002CB4BB mov ecx, [ecx+0x34]
    c.xmm[3] = X86Xmm{};  // 002CB4BE xorps xmm3, xmm3
loc_002CB4C1:
    c.esi = c.ecx;  // 002CB4C1 mov esi, ecx
    c.edi = R32(c.esi);  // 002CB4C3 mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 002CB4C5 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 002CB4C9 mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 002CB4CC mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 002CB4D0 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002CB4D3 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 002CB4D6 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 002CB4DA mov [esp+0x18], edi
    c.esi = c.ecx;  // 002CB4DE mov esi, ecx
    c.edi = R32(c.esi);  // 002CB4E0 mov edi, [esi]
    W32(c.esp + 0x20u, c.edi);  // 002CB4E2 mov [esp+0x20], edi
    c.edi = R32(c.esi + 0x4u);  // 002CB4E6 mov edi, [esi+0x04]
    W32(c.esp + 0x24u, c.edi);  // 002CB4E9 mov [esp+0x24], edi
    c.edi = R32(c.esi + 0x8u);  // 002CB4ED mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002CB4F0 mov esi, [esi+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 002CB4F3 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.esi);  // 002CB4F7 mov [esp+0x2C], esi
    c.xmm[1] = M128(c.esp + 0x20u);  // 002CB4FB movaps xmm1, [esp+0x20]
    c.xmm[0] = c.xmm[2];  // 002CB500 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002CB503 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002CB506 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CB509 shufps xmm1, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002CB50D movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002CB510 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002CB514 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CB518 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002CB51C movss xmm1, dword ptr [esp+0x1C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002CB522 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CB526 subss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 002CB52A movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002CB52F movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_002CB54E;  // 002CB538 jnb 0x002CB54E
    c.eax = c.eax + 1u;  // 002CB53A inc eax
    c.ecx = c.ecx + 0x10u;  // 002CB53B add ecx, 0x10
    if (c.eax < c.edx) goto loc_002CB4C1;  // 002CB540 jb 0x002CB4C1
loc_002CB546:
    SetLow8(c.eax, 0x1u);  // 002CB546 mov al, 0x01
    c.edi = Pop(c);  // 002CB548 pop edi
    c.esi = Pop(c);  // 002CB549 pop esi
    c.esp = c.ebp;  // 002CB54A mov esp, ebp
    c.ebp = Pop(c);  // 002CB54C pop ebp
    return Ret(c);  // 002CB54D ret
loc_002CB54E:
    c.edi = Pop(c);  // 002CB54E pop edi
    SetLow8(c.eax, 0u);  // 002CB54F xor al, al
    c.esi = Pop(c);  // 002CB551 pop esi
    c.esp = c.ebp;  // 002CB552 mov esp, ebp
    c.ebp = Pop(c);  // 002CB554 pop ebp
    return Ret(c);  // 002CB555 ret
}

// CM_TestInBrushes (002CB560)
// CM_TestBoxInBrush on each brush of a model ({count, brushes of 0x40 bytes}) until the trace work (+0x13c) starts
// solid
void CM_TestInBrushes(X86Context& c) {
    if (c.esi == 0) goto loc_002CB594;  // 002CB562 jz 0x002CB594
    c.eax = R32(c.esi);  // 002CB564 mov eax, [esi]
    Push(c, c.ebx);  // 002CB566 push ebx
    c.ebx = 0u;  // 002CB567 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_002CB593;  // 002CB56B jle 0x002CB593
    Push(c, c.edi);  // 002CB56D push edi
    c.edi = 0u;  // 002CB56E xor edi, edi
loc_002CB570:
    c.eax = R32(c.esi + 0x4u);  // 002CB570 mov eax, [esi+0x04]
    c.eax = c.eax + c.edi;  // 002CB573 add eax, edi
    Push(c, c.eax);  // 002CB575 push eax
    CallAt(c, 0x002CB1A0, 0x002CB57B);  // 002CB576 call 0x002CB1A0
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x13Cu)));  // 002CB57B mov al, byte ptr [ecx+0x13C]
    c.esp = c.esp + 0x4u;  // 002CB581 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 002CB586 jnz 0x002CB592
        c.eax = R32(c.esi);  // 002CB588 mov eax, [esi]
        c.ebx = c.ebx + 1u;  // 002CB58A inc ebx
        c.edi = c.edi + 0x40u;  // 002CB58B add edi, 0x40
        if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002CB570;  // 002CB590 jl 0x002CB570
    }
    c.edi = Pop(c);  // 002CB592 pop edi
loc_002CB593:
    c.ebx = Pop(c);  // 002CB593 pop ebx
loc_002CB594:
    return Ret(c);  // 002CB594 ret
}

// CM_TestCapsuleInCapsule (002CB5A0)
// Q3's CM_TestCapsuleInCapsule against the temporary box model's capsule (its middle, radius min(x, z) of the half
// size, end spheres hz = half z - radius above and below): each of the trace's end spheres (start +/- the capsule
// offset +0x140) against each of the box's within the summed radius (+0x164 plus its own), then, when the start's
// height is within the summed half heights (+0x168 + hz - +0x164), the flat distance of the upper sphere's center
// to the box's axis. Each overlap sets startsolid, allsolid and fraction 0
void CM_TestCapsuleInCapsule(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002CB5A0 push ebp
    c.ebp = c.esp;  // 002CB5A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CB5A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002CB5A6 sub esp, 0x54
    Push(c, c.ebx);  // 002CB5A9 push ebx
    Push(c, c.esi);  // 002CB5AA push esi
    Push(c, c.edi);  // 002CB5AB push edi
    c.ecx = c.eax + 0x140u;  // 002CB5AC lea ecx, [eax+0x140]
    c.edx = c.ecx;  // 002CB5B2 mov edx, ecx
    c.esi = R32(c.edx);  // 002CB5B4 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 002CB5B6 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 002CB5BA mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 002CB5BD mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 002CB5C1 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002CB5C4 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.esi);  // 002CB5C7 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.edx);  // 002CB5CB mov [esp+0x4C], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 002CB5CF movaps xmm0, [esp+0x40]
    c.edx = c.eax;  // 002CB5D4 mov edx, eax
    c.esi = R32(c.edx);  // 002CB5D6 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002CB5D8 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002CB5DC mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002CB5DF mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002CB5E3 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002CB5E6 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 002CB5E9 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.edx);  // 002CB5ED mov [esp+0x2C], edx
    c.xmm[2] = M128(c.esp + 0x20u);  // 002CB5F1 movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002CB5F6 addps xmm2, xmm0
    c.xmm[0] = M128(c.ecx);  // 002CB5F9 movaps xmm0, [ecx]
    c.ecx = R32(0x95F504u);  // 002CB5FC mov ecx, [0x0095F504]
    c.xmm[5] = M128(c.eax);  // 002CB602 movaps xmm5, [eax]
    c.edx = c.ecx + 0x20u;  // 002CB605 lea edx, [ecx+0x20]
    c.esi = c.edx;  // 002CB608 mov esi, edx
    c.edi = R32(c.esi);  // 002CB60A mov edi, [esi]
    W32(c.esp + 0x40u, c.edi);  // 002CB60C mov [esp+0x40], edi
    c.edi = R32(c.esi + 0x4u);  // 002CB610 mov edi, [esi+0x04]
    W32(c.esp + 0x44u, c.edi);  // 002CB613 mov [esp+0x44], edi
    c.edi = R32(c.esi + 0x8u);  // 002CB617 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002CB61A mov esi, [esi+0x0C]
    c.ecx = c.ecx + 0x10u;  // 002CB61D add ecx, 0x10
    W32(c.esp + 0x4Cu, c.esi);  // 002CB620 mov [esp+0x4C], esi
    c.esi = R32(c.ecx);  // 002CB624 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 002CB626 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 002CB62A mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002CB62D mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 002CB631 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002CB634 mov ecx, [ecx+0x0C]
    SubPs(c.xmm[5], c.xmm[0]);  // 002CB637 subps xmm5, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002CB63A movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x48u, c.edi);  // 002CB642 mov [esp+0x48], edi
    c.xmm[1] = M128(c.esp + 0x40u);  // 002CB646 movaps xmm1, [esp+0x40]
    W32(c.esp + 0x28u, c.esi);  // 002CB64B mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.ecx);  // 002CB64F mov [esp+0x2C], ecx
    c.xmm[3] = M128(c.esp + 0x20u);  // 002CB653 movaps xmm3, [esp+0x20]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002CB658 shufps xmm0, xmm0, 0x00
    AddPs(c.xmm[3], c.xmm[1]);  // 002CB65C addps xmm3, xmm1
    c.xmm[1] = c.xmm[3];  // 002CB65F movaps xmm1, xmm3
    MulPs(c.xmm[1], c.xmm[0]);  // 002CB662 mulps xmm1, xmm0
    c.xmm[0] = M128(c.edx);  // 002CB665 movaps xmm0, [edx]
    SubPs(c.xmm[0], c.xmm[1]);  // 002CB668 subps xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 002CB66B movaps [esp+0x30], xmm0
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 002CB670 movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002CB676 movss xmm0, dword ptr [esp+0x38]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    M128(c.esp + 0x50u) = c.xmm[2];  // 002CB67F movaps [esp+0x50], xmm2
    M128(c.esp + 0x40u) = c.xmm[1];  // 002CB684 movaps [esp+0x40], xmm1
    if (fa > fb) {  // 002CB689 jbe 0x002CB68E
        c.xmm[3] = c.xmm[0];  // 002CB68B movaps xmm3, xmm0
    }
    c.esi = R32(c.esp + 0x48u);  // 002CB68E mov esi, [esp+0x48]
    c.ecx = R32(c.esp + 0x40u);  // 002CB692 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 002CB696 mov edx, [esp+0x44]
    c.edi = R32(c.esp + 0x4Cu);  // 002CB69A mov edi, [esp+0x4C]
    LoadSS(c, 1, R32(c.eax + 0x164u));  // 002CB69E movss xmm1, dword ptr [eax+0x164]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002CB6A6 subss xmm0, xmm3
    c.xmm[4] = c.xmm[0];  // 002CB6AA movaps xmm4, xmm0
    W32(c.esp + 0x18u, c.esi);  // 002CB6AD mov [esp+0x18], esi
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002CB6B1 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002CB6B7 addss xmm0, xmm4
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002CB6BB movss [esp+0x18], xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CB6C1 addss xmm1, xmm3
    W32(c.esp + 0x10u, c.ecx);  // 002CB6C5 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 002CB6C9 mov [esp+0x14], edx
    W32(c.esp + 0x1Cu, c.edi);  // 002CB6CD mov [esp+0x1C], edi
    c.xmm[3] = M128(c.esp + 0x10u);  // 002CB6D1 movaps xmm3, [esp+0x10]
    c.xmm[0] = c.xmm[3];  // 002CB6D6 movaps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 002CB6D9 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 002CB6DC mulps xmm0, xmm0
    c.xmm[6] = c.xmm[0];  // 002CB6DF movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002CB6E2 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002CB6E5 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CB6E9 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CB6ED addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CB6F1 addss xmm0, xmm6
    c.xmm[6] = X86Xmm{};  // 002CB6F5 xorps xmm6, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002CB6F8 mulss xmm1, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CB6FC movaps [esp+0x20], xmm0
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x20u);
    SetLow8(c.ebx, 0x1u);  // 002CB706 mov bl, 0x01
    if (fa > fb) {  // 002CB708 jbe 0x002CB71E
        W8(c.eax + 0x13Cu, uint8_t((c.ebx & 0xFF)));  // 002CB70A mov byte ptr [eax+0x13C], bl
        W8(c.eax + 0x13Du, uint8_t((c.ebx & 0xFF)));  // 002CB710 mov byte ptr [eax+0x13D], bl
        W32(c.eax + 0x120u, c.xmm[6].u[0]);  // 002CB716 movss [eax+0x120], xmm6
    }
    SubPs(c.xmm[3], c.xmm[5]);  // 002CB71E subps xmm3, xmm5
    c.xmm[0] = c.xmm[3];  // 002CB721 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[0]);  // 002CB724 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 002CB727 movaps xmm3, xmm0
    c.xmm[7] = c.xmm[0];  // 002CB72A movaps xmm7, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002CB72D shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CB731 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CB735 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CB739 addss xmm0, xmm3
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CB73D movaps [esp+0x20], xmm0
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 002CB747 jbe 0x002CB75D
        W8(c.eax + 0x13Cu, uint8_t((c.ebx & 0xFF)));  // 002CB749 mov byte ptr [eax+0x13C], bl
        W8(c.eax + 0x13Du, uint8_t((c.ebx & 0xFF)));  // 002CB74F mov byte ptr [eax+0x13D], bl
        W32(c.eax + 0x120u, c.xmm[6].u[0]);  // 002CB755 movss [eax+0x120], xmm6
    }
    W32(c.esp + 0x28u, c.esi);  // 002CB75D mov [esp+0x28], esi
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002CB761 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002CB767 subss xmm0, xmm4
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002CB76B movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.ecx);  // 002CB771 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 002CB775 mov [esp+0x24], edx
    W32(c.esp + 0x2Cu, c.edi);  // 002CB779 mov [esp+0x2C], edi
    c.xmm[3] = M128(c.esp + 0x20u);  // 002CB77D movaps xmm3, [esp+0x20]
    c.xmm[0] = c.xmm[3];  // 002CB782 movaps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 002CB785 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 002CB788 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002CB78B movaps xmm2, xmm0
    c.xmm[7] = c.xmm[0];  // 002CB78E movaps xmm7, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002CB791 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CB795 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CB799 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CB79D addss xmm0, xmm2
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CB7A1 movaps [esp+0x20], xmm0
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 002CB7AB jbe 0x002CB7C1
        W8(c.eax + 0x13Cu, uint8_t((c.ebx & 0xFF)));  // 002CB7AD mov byte ptr [eax+0x13C], bl
        W8(c.eax + 0x13Du, uint8_t((c.ebx & 0xFF)));  // 002CB7B3 mov byte ptr [eax+0x13D], bl
        W32(c.eax + 0x120u, c.xmm[6].u[0]);  // 002CB7B9 movss [eax+0x120], xmm6
    }
    SubPs(c.xmm[3], c.xmm[5]);  // 002CB7C1 subps xmm3, xmm5
    c.xmm[0] = c.xmm[3];  // 002CB7C4 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[0]);  // 002CB7C7 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002CB7CA movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002CB7CD movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002CB7D0 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002CB7D4 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CB7D8 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CB7DC addss xmm0, xmm2
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CB7E0 movaps [esp+0x20], xmm0
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 002CB7EA jbe 0x002CB800
        W8(c.eax + 0x13Cu, uint8_t((c.ebx & 0xFF)));  // 002CB7EC mov byte ptr [eax+0x13C], bl
        W8(c.eax + 0x13Du, uint8_t((c.ebx & 0xFF)));  // 002CB7F2 mov byte ptr [eax+0x13D], bl
        W32(c.eax + 0x120u, c.xmm[6].u[0]);  // 002CB7F8 movss [eax+0x120], xmm6
    }
    LoadSS(c, 0, R32(c.eax + 0x168u));  // 002CB800 movss xmm0, dword ptr [eax+0x168]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002CB808 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x48u);  // 002CB80D subss xmm2, [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002CB813 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x164u);  // 002CB817 subss xmm0, [eax+0x164]
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_002CB882;  // 002CB822 jb 0x002CB882
    c.xmm[3] = c.xmm[6];  // 002CB824 movaps xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002CB827 subss xmm3, xmm0
    if (!(c.xmm[2].f[0] >= c.xmm[3].f[0])) goto loc_002CB882;  // 002CB82E jb 0x002CB882
    W32(c.esp + 0x58u, c.xmm[6].u[0]);  // 002CB830 movss [esp+0x58], xmm6
    c.xmm[0] = M128(c.esp + 0x50u);  // 002CB836 movaps xmm0, [esp+0x50]
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 002CB83B movss [esp+0x18], xmm6
    c.xmm[2] = M128(c.esp + 0x10u);  // 002CB841 movaps xmm2, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[2]);  // 002CB846 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 002CB849 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002CB84C movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002CB84F movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002CB852 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002CB856 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CB85A addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CB85E addss xmm0, xmm2
    M128(c.esp + 0x50u) = c.xmm[0];  // 002CB862 movaps [esp+0x50], xmm0
    if (!(c.xmm[1].f[0] > F(c.esp + 0x50u))) goto loc_002CB882;  // 002CB86C jbe 0x002CB882
    W8(c.eax + 0x13Cu, uint8_t((c.ebx & 0xFF)));  // 002CB86E mov byte ptr [eax+0x13C], bl
    W8(c.eax + 0x13Du, uint8_t((c.ebx & 0xFF)));  // 002CB874 mov byte ptr [eax+0x13D], bl
    W32(c.eax + 0x120u, c.xmm[6].u[0]);  // 002CB87A movss [eax+0x120], xmm6
loc_002CB882:
    c.edi = Pop(c);  // 002CB882 pop edi
    c.esi = Pop(c);  // 002CB883 pop esi
    c.ebx = Pop(c);  // 002CB884 pop ebx
    c.esp = c.ebp;  // 002CB885 mov esp, ebp
    c.ebp = Pop(c);  // 002CB887 pop ebp
    return Ret(c);  // 002CB888 ret
}

// CM_TraceCapsuleThroughBrush (002CB890)
// CM_TraceCapsuleThroughBrush: Q3's trace through a brush for the capsule trace (work ecx): the six box faces
// (center +0x10, half size +0x20; normal 0x0083eb34 on mins, then 0x0083eb20 on maxs) less the work's extents
// (+0x150), then the side planes (+0x34, count +0x30) pushed out by the radius (+0x164) with the capsule's offset
// (+0x140) toward or away from each; enter and leave fractions with the epsilon 0x0083ec68, leave from the work's
// fraction (+0x120). A facing plane sets the fraction and plane (+0x110, else 0x0082e110); otherwise the start is
// solid (+0x13d), and all solid at fraction 0 when inside every plane. eax as the game leaves it
void CM_TraceCapsuleThroughBrush(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002CB890 push ebp
    c.ebp = c.esp;  // 002CB891 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CB893 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 002CB896 sub esp, 0x84
    c.edx = R32(0x82E110u);  // 002CB89C mov edx, [0x0082E110]
    c.eax = R32(c.ebp + 0x8u);  // 002CB8A2 mov eax, [ebp+0x08]
    c.xmm[1] = M128(c.eax + 0x10u);  // 002CB8A5 movaps xmm1, [eax+0x10]
    W32(c.esp + 0x14u, c.edx);  // 002CB8A9 mov [esp+0x14], edx
    c.edx = R32(0x82E114u);  // 002CB8AD mov edx, [0x0082E114]
    W32(c.esp + 0x18u, c.edx);  // 002CB8B3 mov [esp+0x18], edx
    c.edx = R32(0x82E118u);  // 002CB8B7 mov edx, [0x0082E118]
    Push(c, c.ebx);  // 002CB8BD push ebx
    Push(c, c.esi);  // 002CB8BE push esi
    W32(c.esp + 0x24u, c.edx);  // 002CB8BF mov [esp+0x24], edx
    c.edx = R32(0x82E11Cu);  // 002CB8C3 mov edx, [0x0082E11C]
    Push(c, c.edi);  // 002CB8C9 push edi
    c.edi = c.ecx;  // 002CB8CA mov edi, ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002CB8CC mov [esp+0x2C], edx
    c.edx = c.eax + 0x20u;  // 002CB8D0 lea edx, [eax+0x20]
    SetLow8(c.ecx, 0u);  // 002CB8D3 xor cl, cl
    c.eax = c.eax + 0x10u;  // 002CB8D5 add eax, 0x10
    c.eax = c.edi;  // 002CB8D8 mov eax, edi
    c.esi = R32(c.eax);  // 002CB8DA mov esi, [eax]
    W32(c.esp + 0x30u, c.esi);  // 002CB8DC mov [esp+0x30], esi
    c.esi = R32(c.eax + 0x4u);  // 002CB8E0 mov esi, [eax+0x04]
    W32(c.esp + 0x34u, c.esi);  // 002CB8E3 mov [esp+0x34], esi
    c.esi = R32(c.eax + 0x8u);  // 002CB8E7 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CB8EA mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 002CB8ED mov [esp+0x3C], eax
    c.xmm[4] = X86Xmm{};  // 002CB8F1 xorps xmm4, xmm4
    LoadSS(c, 3, R32(c.edi + 0x120u));  // 002CB8F4 movss xmm3, dword ptr [edi+0x120]
    c.xmm[0] = M128(c.edx);  // 002CB8FC movaps xmm0, [edx]
    LoadSS(c, 6, R32(0x83EB34u));  // 002CB8FF movss xmm6, dword ptr [0x0083EB34]
    LoadSS(c, 7, R32(0x83EC68u));  // 002CB907 movss xmm7, dword ptr [0x0083EC68]
    W32(c.esp + 0x38u, c.esi);  // 002CB90F mov [esp+0x38], esi
    c.eax = c.edi + 0x10u;  // 002CB913 lea eax, [edi+0x10]
    c.esi = R32(c.eax);  // 002CB916 mov esi, [eax]
    W32(c.esp + 0x40u, c.esi);  // 002CB918 mov [esp+0x40], esi
    c.esi = R32(c.eax + 0x4u);  // 002CB91C mov esi, [eax+0x04]
    W32(c.esp + 0x44u, c.esi);  // 002CB91F mov [esp+0x44], esi
    c.esi = R32(c.eax + 0x8u);  // 002CB923 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CB926 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 002CB929 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.esi);  // 002CB92D mov [esp+0x48], esi
    c.eax = c.edi + 0x140u;  // 002CB931 lea eax, [edi+0x140]
    c.esi = R32(c.eax);  // 002CB937 mov esi, [eax]
    W32(c.esp + 0x50u, c.esi);  // 002CB939 mov [esp+0x50], esi
    c.esi = R32(c.eax + 0x4u);  // 002CB93D mov esi, [eax+0x04]
    W32(c.esp + 0x54u, c.esi);  // 002CB940 mov [esp+0x54], esi
    c.esi = R32(c.eax + 0x8u);  // 002CB944 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CB947 mov eax, [eax+0x0C]
    c.xmm[5] = c.xmm[4];  // 002CB94A movaps xmm5, xmm4
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002CB94D movss [esp+0x18], xmm3
    W8(c.esp + 0x17u, uint8_t(0x1u));  // 002CB953 mov byte ptr [esp+0x17], 0x01
    SubPs(c.xmm[1], c.xmm[0]);  // 002CB958 subps xmm1, xmm0
    W32(c.esp + 0x1Cu, 0x0u);  // 002CB95B mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x58u, c.esi);  // 002CB963 mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.eax);  // 002CB967 mov [esp+0x5C], eax
loc_002CB96B:
    M128(c.esp + 0x80u) = c.xmm[1];  // 002CB96B movaps [esp+0x80], xmm1
    c.esi = c.edi + 0x150u;  // 002CB973 lea esi, [edi+0x150]
    c.eax = 0u;  // 002CB979 xor eax, eax
    goto loc_002CB980;  // 002CB97B jmp 0x002CB980
loc_002CB980:
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x30u));  // 002CB980 movss xmm0, dword ptr [esp+eax*1+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.eax * 1 + 0x80u);  // 002CB986 subss xmm0, [esp+eax*1+0x80]
    LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0x40u));  // 002CB98F movss xmm1, dword ptr [esp+eax*1+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.eax * 1 + 0x80u);  // 002CB995 subss xmm1, [esp+eax*1+0x80]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CB99E mulss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 002CB9A2 subss xmm0, [esi]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002CB9A9 mulss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 002CB9AD subss xmm1, [esi]
    if (fa > fb) {  // 002CB9B1 jbe 0x002CBA0E
        fa = c.xmm[1].f[0]; fb = c.xmm[4].f[0];
        c.xmm[2] = c.xmm[0];  // 002CB9B6 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CB9B9 subss xmm2, xmm1
        if (fa > fb) {  // 002CB9BD jbe 0x002CB9D6
            if (c.xmm[4].f[0] >= c.xmm[2].f[0]) goto loc_002CBC8F;  // 002CB9C2 jnb 0x002CBC8F
            if (c.xmm[1].f[0] >= c.xmm[7].f[0]) goto loc_002CBC8F;  // 002CB9CB jnb 0x002CBC8F
            W8(c.esp + 0x17u, uint8_t(0x0u));  // 002CB9D1 mov byte ptr [esp+0x17], 0x00
        }
        c.xmm[1] = c.xmm[2];  // 002CB9D6 movaps xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002CB9D9 subss xmm0, xmm7
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002CB9DD mulss xmm1, xmm5
        if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002CB9E4 jbe 0x002CBA00
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002CB9E6 divss xmm0, xmm2
            c.xmm[5] = c.xmm[0];  // 002CB9EA movaps xmm5, xmm0
            if (c.xmm[5].f[0] >= c.xmm[3].f[0]) goto loc_002CBC8F;  // 002CB9F0 jnb 0x002CBC8F
            SetLow8(c.ecx, 0x1u);  // 002CB9F6 mov cl, 0x01
            W32(c.esp + c.eax * 1 + 0x20u, c.xmm[6].u[0]);  // 002CB9F8 movss [esp+eax*1+0x20], xmm6
            goto loc_002CBA41;  // 002CB9FE jmp 0x002CBA41
        }
        if ((c.ecx & 0xFF) != 0) goto loc_002CBA41;  // 002CBA02 jnz 0x002CBA41
        SetLow8(c.ecx, 0x1u);  // 002CBA04 mov cl, 0x01
        W32(c.esp + c.eax * 1 + 0x20u, c.xmm[6].u[0]);  // 002CBA06 movss [esp+eax*1+0x20], xmm6
        goto loc_002CBA41;  // 002CBA0C jmp 0x002CBA41
    }
    if (!(c.xmm[1].f[0] > c.xmm[4].f[0])) goto loc_002CBA41;  // 002CBA11 jbe 0x002CBA41
    c.xmm[2] = c.xmm[0];  // 002CBA13 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CBA16 subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 002CBA1A movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CBA1D mulss xmm1, xmm3
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 002CBA24 mov byte ptr [esp+0x17], 0x00
    if (!(fa > fb)) goto loc_002CBA41;  // 002CBA29 jbe 0x002CBA41
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002CBA2B divss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002CBA2F movaps xmm3, xmm0
    fa = c.xmm[5].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002CBA35 movss [esp+0x18], xmm3
    if (fa >= fb) goto loc_002CBC8F;  // 002CBA3B jnb 0x002CBC8F
loc_002CBA41:
    c.eax = c.eax + 0x4u;  // 002CBA41 add eax, 0x04
    c.esi = c.esi + 0x4u;  // 002CBA44 add esi, 0x04
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_002CB980;  // 002CBA4A jl 0x002CB980
    c.eax = R32(c.esp + 0x1Cu);  // 002CBA50 mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 002CBA56 jnz 0x002CBAB8
        LoadSS(c, 6, R32(0x83EB20u));  // 002CBA58 movss xmm6, dword ptr [0x0083EB20]
        c.eax = c.edx;  // 002CBA60 mov eax, edx
        c.esi = R32(c.eax);  // 002CBA62 mov esi, [eax]
        W32(c.esp + 0x60u, c.esi);  // 002CBA64 mov [esp+0x60], esi
        c.esi = R32(c.eax + 0x4u);  // 002CBA68 mov esi, [eax+0x04]
        W32(c.esp + 0x64u, c.esi);  // 002CBA6B mov [esp+0x64], esi
        c.esi = R32(c.eax + 0x8u);  // 002CBA6F mov esi, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002CBA72 mov eax, [eax+0x0C]
        W32(c.esp + 0x6Cu, c.eax);  // 002CBA75 mov [esp+0x6C], eax
        c.eax = R32(c.ebp + 0x8u);  // 002CBA79 mov eax, [ebp+0x08]
        c.eax = c.eax + 0x10u;  // 002CBA7C add eax, 0x10
        W32(c.esp + 0x68u, c.esi);  // 002CBA7F mov [esp+0x68], esi
        c.esi = R32(c.eax);  // 002CBA83 mov esi, [eax]
        c.xmm[0] = M128(c.esp + 0x60u);  // 002CBA85 movaps xmm0, [esp+0x60]
        W32(c.esp + 0x70u, c.esi);  // 002CBA8A mov [esp+0x70], esi
        c.esi = R32(c.eax + 0x4u);  // 002CBA8E mov esi, [eax+0x04]
        W32(c.esp + 0x74u, c.esi);  // 002CBA91 mov [esp+0x74], esi
        c.esi = R32(c.eax + 0x8u);  // 002CBA95 mov esi, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002CBA98 mov eax, [eax+0x0C]
        W32(c.esp + 0x78u, c.esi);  // 002CBA9B mov [esp+0x78], esi
        W32(c.esp + 0x7Cu, c.eax);  // 002CBA9F mov [esp+0x7C], eax
        c.xmm[1] = M128(c.esp + 0x70u);  // 002CBAA3 movaps xmm1, [esp+0x70]
        AddPs(c.xmm[1], c.xmm[0]);  // 002CBAA8 addps xmm1, xmm0
        W32(c.esp + 0x1Cu, 0x1u);  // 002CBAAB mov dword ptr [esp+0x1C], 0x01
        goto loc_002CB96B;  // 002CBAB3 jmp 0x002CB96B
    }
    c.eax = R32(c.ebp + 0x8u);  // 002CBAB8 mov eax, [ebp+0x08]
    c.edx = R32(c.eax + 0x30u);  // 002CBABB mov edx, [eax+0x30]
    c.esi = 0u;  // 002CBABE xor esi, esi
    ua = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 002CBAC2 mov [esp+0x1C], edx
    if (int32_t(ua) == 0) goto loc_002CBC3D;  // 002CBAC6 jbe 0x002CBC3D
    c.eax = R32(c.eax + 0x34u);  // 002CBACC mov eax, [eax+0x34]
loc_002CBACF:
    c.xmm[3] = M128(c.eax);  // 002CBACF movaps xmm3, [eax]
    c.xmm[6] = M128(c.esp + 0x50u);  // 002CBAD2 movaps xmm6, [esp+0x50]
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 002CBAD7 movss xmm2, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.edi + 0x164u));  // 002CBADC addss xmm2, [edi+0x164]
    c.xmm[0] = c.xmm[3];  // 002CBAE4 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[6]);  // 002CBAE7 mulps xmm0, xmm6
    c.xmm[1] = c.xmm[0];  // 002CBAEA movaps xmm1, xmm0
    c.xmm[7] = c.xmm[0];  // 002CBAED movaps xmm7, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CBAF0 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CBAF4 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CBAF8 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CBAFC addss xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 002CBB00 movaps xmm1, [esp+0x40]
    M128(c.esp + 0x70u) = c.xmm[0];  // 002CBB05 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002CBB0A movss xmm0, dword ptr [esp+0x70]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.xmm[0] = M128(c.esp + 0x30u);  // 002CBB13 movaps xmm0, [esp+0x30]
    if (fa > fb) {  // 002CBB18 jbe 0x002CBB22
        SubPs(c.xmm[0], c.xmm[6]);  // 002CBB1A subps xmm0, xmm6
        SubPs(c.xmm[1], c.xmm[6]);  // 002CBB1D subps xmm1, xmm6
        goto loc_002CBB28;  // 002CBB20 jmp 0x002CBB28
    }
    AddPs(c.xmm[0], c.xmm[6]);  // 002CBB22 addps xmm0, xmm6
    AddPs(c.xmm[1], c.xmm[6]);  // 002CBB25 addps xmm1, xmm6
loc_002CBB28:
    MulPs(c.xmm[0], c.xmm[3]);  // 002CBB28 mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 002CBB2B movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002CBB2E movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002CBB31 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CBB35 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CBB39 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CBB3D addss xmm0, xmm6
    c.xmm[2].u[0] = c.xmm[2].u[0];  // 002CBB41 movss xmm2, xmm2
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002CBB45 shufps xmm2, xmm2, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002CBB49 subss xmm0, xmm2
    M128(c.esp + 0x60u) = c.xmm[0];  // 002CBB4D movaps [esp+0x60], xmm0
    MulPs(c.xmm[1], c.xmm[3]);  // 002CBB52 mulps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002CBB55 movaps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002CBB58 movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CBB5B shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002CBB5F shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CBB63 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CBB67 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002CBB6B subss xmm0, xmm2
    M128(c.esp + 0x80u) = c.xmm[0];  // 002CBB6F movaps [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002CBB77 movss xmm0, dword ptr [esp+0x60]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 002CBB80 movss xmm2, dword ptr [esp+0x80]
    if (!(fa > fb)) goto loc_002CBC03;  // 002CBB89 jbe 0x002CBC03
    fa = c.xmm[2].f[0]; fb = c.xmm[4].f[0];
    c.xmm[1] = c.xmm[0];  // 002CBB8E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002CBB91 subss xmm1, xmm2
    if (fa > fb) {  // 002CBB95 jbe 0x002CBBB2
        if (c.xmm[4].f[0] >= c.xmm[1].f[0]) goto loc_002CBC8F;  // 002CBB9A jnb 0x002CBC8F
        if (c.xmm[2].f[0] >= F(0x83EC68u)) goto loc_002CBC8F;  // 002CBBA7 jnb 0x002CBC8F
        W8(c.esp + 0x17u, uint8_t(0x0u));  // 002CBBAD mov byte ptr [esp+0x17], 0x00
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC68u);  // 002CBBB2 subss xmm0, [0x0083EC68]
    c.xmm[2] = c.xmm[1];  // 002CBBBA movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002CBBBD mulss xmm2, xmm5
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002CBBC4 jbe 0x002CBBDA
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CBBC6 divss xmm0, xmm1
        c.xmm[5] = c.xmm[0];  // 002CBBCA movaps xmm5, xmm0
        if (c.xmm[5].f[0] >= F(c.esp + 0x18u)) goto loc_002CBC8F;  // 002CBBD2 jnb 0x002CBC8F
        goto loc_002CBBDE;  // 002CBBD8 jmp 0x002CBBDE
    }
    if ((c.ecx & 0xFF) != 0) goto loc_002CBC31;  // 002CBBDC jnz 0x002CBC31
loc_002CBBDE:
    c.edx = c.eax;  // 002CBBDE mov edx, eax
    c.ebx = R32(c.edx);  // 002CBBE0 mov ebx, [edx]
    W32(c.esp + 0x20u, c.ebx);  // 002CBBE2 mov [esp+0x20], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002CBBE6 mov ebx, [edx+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002CBBE9 mov [esp+0x24], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002CBBED mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002CBBF0 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002CBBF3 mov [esp+0x2C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002CBBF7 mov edx, [esp+0x1C]
    SetLow8(c.ecx, 0x1u);  // 002CBBFB mov cl, 0x01
    W32(c.esp + 0x28u, c.ebx);  // 002CBBFD mov [esp+0x28], ebx
    goto loc_002CBC31;  // 002CBC01 jmp 0x002CBC31
loc_002CBC03:
    if (!(c.xmm[2].f[0] > c.xmm[4].f[0])) goto loc_002CBC31;  // 002CBC06 jbe 0x002CBC31
    c.xmm[1] = c.xmm[0];  // 002CBC08 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002CBC0B subss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 002CBC0F movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x18u));  // 002CBC12 mulss xmm2, [esp+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 002CBC1B mov byte ptr [esp+0x17], 0x00
    if (!(fa > fb)) goto loc_002CBC31;  // 002CBC20 jbe 0x002CBC31
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CBC22 divss xmm0, xmm1
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002CBC29 movss [esp+0x18], xmm0
    if (fa >= fb) goto loc_002CBC8F;  // 002CBC2F jnb 0x002CBC8F
loc_002CBC31:
    c.esi = c.esi + 1u;  // 002CBC31 inc esi
    c.eax = c.eax + 0x10u;  // 002CBC32 add eax, 0x10
    if (c.esi < c.edx) goto loc_002CBACF;  // 002CBC37 jb 0x002CBACF
loc_002CBC3D:
    if ((c.ecx & 0xFF) == 0) {  // 002CBC3F jnz 0x002CBC66
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x17u)));  // 002CBC41 mov cl, byte ptr [esp+0x17]
        ua = (c.ecx & 0xFF);
        SetLow8(c.eax, 0x1u);  // 002CBC47 mov al, 0x01
        W8(c.edi + 0x13Du, uint8_t((c.eax & 0xFF)));  // 002CBC49 mov byte ptr [edi+0x13D], al
        if (ua == 0) goto loc_002CBC8F;  // 002CBC4F jz 0x002CBC8F
        W8(c.edi + 0x13Cu, uint8_t((c.eax & 0xFF)));  // 002CBC51 mov byte ptr [edi+0x13C], al
        W32(c.edi + 0x120u, c.xmm[4].u[0]);  // 002CBC57 movss [edi+0x120], xmm4
        c.edi = Pop(c);  // 002CBC5F pop edi
        c.esi = Pop(c);  // 002CBC60 pop esi
        c.ebx = Pop(c);  // 002CBC61 pop ebx
        c.esp = c.ebp;  // 002CBC62 mov esp, ebp
        c.ebp = Pop(c);  // 002CBC64 pop ebp
        return Ret(c);  // 002CBC65 ret
    }
    c.eax = R32(c.esp + 0x20u);  // 002CBC66 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 002CBC6A mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 002CBC6E mov edx, [esp+0x28]
    W32(c.edi + 0x120u, c.xmm[5].u[0]);  // 002CBC72 movss [edi+0x120], xmm5
    c.edi = c.edi + 0x110u;  // 002CBC7A add edi, 0x110
    W32(c.edi, c.eax);  // 002CBC80 mov [edi], eax
    c.eax = R32(c.esp + 0x2Cu);  // 002CBC82 mov eax, [esp+0x2C]
    W32(c.edi + 0x4u, c.ecx);  // 002CBC86 mov [edi+0x04], ecx
    W32(c.edi + 0x8u, c.edx);  // 002CBC89 mov [edi+0x08], edx
    W32(c.edi + 0xCu, c.eax);  // 002CBC8C mov [edi+0x0C], eax
loc_002CBC8F:
    c.edi = Pop(c);  // 002CBC8F pop edi
    c.esi = Pop(c);  // 002CBC90 pop esi
    c.ebx = Pop(c);  // 002CBC91 pop ebx
    c.esp = c.ebp;  // 002CBC92 mov esp, ebp
    c.ebp = Pop(c);  // 002CBC94 pop ebp
    return Ret(c);  // 002CBC95 ret
}

// CM_TraceBoxThroughBrush (002CBCA0)
// CM_TraceBoxThroughBrush: Q3's trace through a brush for box traces (work eax): the six box faces (center +0x10,
// half size +0x20; normal 0x0083eb34 on mins, then 0x0083eb20 on maxs) less the work's extents (+0x50), then the
// side planes (+0x34, count +0x30) moved by the box corner (+0x60, picked by the normal's signs); enter and leave
// fractions with the epsilon 0x0083ec68, leave from the work's fraction (+0x120). A facing plane sets the fraction
// and plane (+0x110, else 0x0082e110); otherwise the start is solid (+0x13d), and all solid at fraction 0 when
// inside every plane. al 0 on a miss, else 1; the rest of eax the game's
void CM_TraceBoxThroughBrush(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002CBCA0 push ebp
    c.ebp = c.esp;  // 002CBCA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CBCA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 002CBCA6 sub esp, 0xA4
    c.ecx = R32(0x82E114u);  // 002CBCAC mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 002CBCB2 mov edx, [0x0082E118]
    Push(c, c.ebx);  // 002CBCB8 push ebx
    W32(c.esp + 0x2Cu, c.ecx);  // 002CBCB9 mov [esp+0x2C], ecx
    c.xmm[4] = X86Xmm{};  // 002CBCBD xorps xmm4, xmm4
    LoadSS(c, 6, R32(0x83EB34u));  // 002CBCC0 movss xmm6, dword ptr [0x0083EB34]
    LoadSS(c, 7, R32(0x83EC68u));  // 002CBCC8 movss xmm7, dword ptr [0x0083EC68]
    Push(c, c.esi);  // 002CBCD0 push esi
    c.esi = c.eax;  // 002CBCD1 mov esi, eax
    c.eax = R32(0x82E110u);  // 002CBCD3 mov eax, [0x0082E110]
    LoadSS(c, 5, R32(c.esi + 0x120u));  // 002CBCD8 movss xmm5, dword ptr [esi+0x120]
    W32(c.esp + 0x2Cu, c.eax);  // 002CBCE0 mov [esp+0x2C], eax
    c.eax = R32(0x82E11Cu);  // 002CBCE4 mov eax, [0x0082E11C]
    W32(c.esp + 0x34u, c.edx);  // 002CBCE9 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 002CBCED mov [esp+0x38], eax
    c.ecx = c.esi;  // 002CBCF1 mov ecx, esi
    c.edx = R32(c.ecx);  // 002CBCF3 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002CBCF5 mov eax, [ecx+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 002CBCF8 mov [esp+0x6C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002CBCFC mov edx, [ecx+0x08]
    W32(c.esp + 0x70u, c.eax);  // 002CBCFF mov [esp+0x70], eax
    c.eax = R32(c.ecx + 0xCu);  // 002CBD03 mov eax, [ecx+0x0C]
    c.ecx = c.esi + 0x10u;  // 002CBD06 lea ecx, [esi+0x10]
    W32(c.esp + 0x74u, c.edx);  // 002CBD09 mov [esp+0x74], edx
    c.edx = R32(c.ecx);  // 002CBD0D mov edx, [ecx]
    W32(c.esp + 0x78u, c.eax);  // 002CBD0F mov [esp+0x78], eax
    c.eax = R32(c.ecx + 0x4u);  // 002CBD13 mov eax, [ecx+0x04]
    W32(c.esp + 0x7Cu, c.edx);  // 002CBD16 mov [esp+0x7C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002CBD1A mov edx, [ecx+0x08]
    W32(c.esp + 0x80u, c.eax);  // 002CBD1D mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0xCu);  // 002CBD24 mov eax, [ecx+0x0C]
    W32(c.esp + 0x88u, c.eax);  // 002CBD27 mov [esp+0x88], eax
    c.eax = R32(c.ebp + 0x8u);  // 002CBD2E mov eax, [ebp+0x08]
    c.xmm[0] = M128(c.eax + 0x20u);  // 002CBD31 movaps xmm0, [eax+0x20]
    c.xmm[1] = M128(c.eax + 0x10u);  // 002CBD35 movaps xmm1, [eax+0x10]
    Push(c, c.edi);  // 002CBD39 push edi
    c.edi = c.eax + 0x20u;  // 002CBD3A lea edi, [eax+0x20]
    SetLow8(c.ebx, 0u);  // 002CBD3D xor bl, bl
    c.eax = c.eax + 0x10u;  // 002CBD3F add eax, 0x10
    c.xmm[3] = c.xmm[4];  // 002CBD42 movaps xmm3, xmm4
    W8(c.esp + 0x1Bu, uint8_t(0x1u));  // 002CBD45 mov byte ptr [esp+0x1B], 0x01
    W32(c.esp + 0x88u, c.edx);  // 002CBD4A mov [esp+0x88], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002CBD51 mov [esp+0x1C], eax
    SubPs(c.xmm[1], c.xmm[0]);  // 002CBD55 subps xmm1, xmm0
    W32(c.esp + 0x4Cu, 0x0u);  // 002CBD58 mov dword ptr [esp+0x4C], 0x00
loc_002CBD60:
    M128(c.esp + 0x60u) = c.xmm[1];  // 002CBD60 movaps [esp+0x60], xmm1
    c.edx = c.esi + 0x50u;  // 002CBD65 lea edx, [esi+0x50]
    c.ecx = 0u;  // 002CBD68 xor ecx, ecx
    // 002CBD6A lea ebx, [ebx] (filler)
loc_002CBD70:
    LoadSS(c, 0, R32(c.esp + c.ecx * 1 + 0x70u));  // 002CBD70 movss xmm0, dword ptr [esp+ecx*1+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.ecx * 1 + 0x60u);  // 002CBD76 subss xmm0, [esp+ecx*1+0x60]
    LoadSS(c, 1, R32(c.esp + c.ecx * 1 + 0x80u));  // 002CBD7C movss xmm1, dword ptr [esp+ecx*1+0x80]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.ecx * 1 + 0x60u);  // 002CBD85 subss xmm1, [esp+ecx*1+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CBD8B mulss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx);  // 002CBD8F subss xmm0, [edx]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002CBD96 mulss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx);  // 002CBD9A subss xmm1, [edx]
    if (!(fa > fb)) goto loc_002CBDEE;  // 002CBD9E jbe 0x002CBDEE
    fa = c.xmm[1].f[0]; fb = c.xmm[4].f[0];
    c.xmm[2] = c.xmm[0];  // 002CBDA3 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CBDA6 subss xmm2, xmm1
    if (fa > fb) {  // 002CBDAA jbe 0x002CBDBB
        if (c.xmm[4].f[0] >= c.xmm[2].f[0]) goto loc_002CBDD7;  // 002CBDAF jnb 0x002CBDD7
        if (c.xmm[1].f[0] >= c.xmm[7].f[0]) goto loc_002CBDD7;  // 002CBDB4 jnb 0x002CBDD7
        W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CBDB6 mov byte ptr [esp+0x1B], 0x00
    }
    c.xmm[1] = c.xmm[2];  // 002CBDBB movaps xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002CBDBE subss xmm0, xmm7
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CBDC2 mulss xmm1, xmm3
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002CBDE0;  // 002CBDC9 jbe 0x002CBDE0
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002CBDCB divss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002CBDCF movaps xmm3, xmm0
    if (!(c.xmm[3].f[0] >= c.xmm[5].f[0])) goto loc_002CBDE4;  // 002CBDD5 jb 0x002CBDE4
loc_002CBDD7:
    SetLow8(c.eax, 0u);  // 002CBDD7 xor al, al
    c.edi = Pop(c);  // 002CBDD9 pop edi
    c.esi = Pop(c);  // 002CBDDA pop esi
    c.ebx = Pop(c);  // 002CBDDB pop ebx
    c.esp = c.ebp;  // 002CBDDC mov esp, ebp
    c.ebp = Pop(c);  // 002CBDDE pop ebp
    return Ret(c);  // 002CBDDF ret
loc_002CBDE0:
    if ((c.ebx & 0xFF) != 0) goto loc_002CBE17;  // 002CBDE2 jnz 0x002CBE17
loc_002CBDE4:
    SetLow8(c.ebx, 0x1u);  // 002CBDE4 mov bl, 0x01
    W32(c.esp + c.ecx * 1 + 0x30u, c.xmm[6].u[0]);  // 002CBDE6 movss [esp+ecx*1+0x30], xmm6
    goto loc_002CBE17;  // 002CBDEC jmp 0x002CBE17
loc_002CBDEE:
    if (!(c.xmm[1].f[0] > c.xmm[4].f[0])) goto loc_002CBE17;  // 002CBDF1 jbe 0x002CBE17
    c.xmm[2] = c.xmm[0];  // 002CBDF3 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CBDF6 subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 002CBDFA movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002CBDFD mulss xmm1, xmm5
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CBE04 mov byte ptr [esp+0x1B], 0x00
    if (!(fa > fb)) goto loc_002CBE17;  // 002CBE09 jbe 0x002CBE17
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002CBE0B divss xmm0, xmm2
    c.xmm[5] = c.xmm[0];  // 002CBE0F movaps xmm5, xmm0
    if (c.xmm[3].f[0] >= c.xmm[5].f[0]) goto loc_002CBDD7;  // 002CBE15 jnb 0x002CBDD7
loc_002CBE17:
    c.ecx = c.ecx + 0x4u;  // 002CBE17 add ecx, 0x04
    c.edx = c.edx + 0x4u;  // 002CBE1A add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0xCu)) goto loc_002CBD70;  // 002CBE20 jl 0x002CBD70
    c.eax = R32(c.esp + 0x4Cu);  // 002CBE26 mov eax, [esp+0x4C]
    if (c.eax == 0) {  // 002CBE2C jnz 0x002CBE8C
        LoadSS(c, 6, R32(0x83EB20u));  // 002CBE2E movss xmm6, dword ptr [0x0083EB20]
        c.ecx = c.edi;  // 002CBE36 mov ecx, edi
        c.edx = R32(c.ecx);  // 002CBE38 mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 002CBE3A mov eax, [ecx+0x04]
        W32(c.esp + 0x20u, c.edx);  // 002CBE3D mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x8u);  // 002CBE41 mov edx, [ecx+0x08]
        W32(c.esp + 0x24u, c.eax);  // 002CBE44 mov [esp+0x24], eax
        c.eax = R32(c.ecx + 0xCu);  // 002CBE48 mov eax, [ecx+0x0C]
        c.ecx = R32(c.esp + 0x1Cu);  // 002CBE4B mov ecx, [esp+0x1C]
        W32(c.esp + 0x28u, c.edx);  // 002CBE4F mov [esp+0x28], edx
        c.edx = R32(c.ecx);  // 002CBE53 mov edx, [ecx]
        W32(c.esp + 0x2Cu, c.eax);  // 002CBE55 mov [esp+0x2C], eax
        c.eax = R32(c.ecx + 0x4u);  // 002CBE59 mov eax, [ecx+0x04]
        c.xmm[0] = M128(c.esp + 0x20u);  // 002CBE5C movaps xmm0, [esp+0x20]
        W32(c.esp + 0x50u, c.edx);  // 002CBE61 mov [esp+0x50], edx
        c.edx = R32(c.ecx + 0x8u);  // 002CBE65 mov edx, [ecx+0x08]
        W32(c.esp + 0x54u, c.eax);  // 002CBE68 mov [esp+0x54], eax
        c.eax = R32(c.ecx + 0xCu);  // 002CBE6C mov eax, [ecx+0x0C]
        W32(c.esp + 0x58u, c.edx);  // 002CBE6F mov [esp+0x58], edx
        W32(c.esp + 0x5Cu, c.eax);  // 002CBE73 mov [esp+0x5C], eax
        c.xmm[1] = M128(c.esp + 0x50u);  // 002CBE77 movaps xmm1, [esp+0x50]
        AddPs(c.xmm[1], c.xmm[0]);  // 002CBE7C addps xmm1, xmm0
        W32(c.esp + 0x4Cu, 0x1u);  // 002CBE7F mov dword ptr [esp+0x4C], 0x01
        goto loc_002CBD60;  // 002CBE87 jmp 0x002CBD60
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002CBE8C mov ecx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x30u);  // 002CBE8F mov eax, [ecx+0x30]
    c.edi = 0u;  // 002CBE92 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002CBE96 mov [esp+0x1C], eax
    if (int32_t(ua) == 0) goto loc_002CC076;  // 002CBE9A jbe 0x002CC076
    c.edx = R32(c.ecx + 0x34u);  // 002CBEA0 mov edx, [ecx+0x34]
loc_002CBEA3:
    c.ecx = c.edx;  // 002CBEA3 mov ecx, edx
    c.eax = R32(c.ecx);  // 002CBEA5 mov eax, [ecx]
    W32(c.esp + 0x20u, c.eax);  // 002CBEA7 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x4u);  // 002CBEAB mov eax, [ecx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 002CBEAE mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8u);  // 002CBEB2 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002CBEB5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 002CBEB8 mov [esp+0x2C], ecx
    c.ecx = 0u;  // 002CBEBC xor ecx, ecx
    fa = c.xmm[4].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0x28u, c.eax);  // 002CBEC3 mov [esp+0x28], eax
    if (fa > fb) {  // 002CBEC7 jbe 0x002CBECE
        c.ecx = 0x1u;  // 002CBEC9 mov ecx, 0x01
    }
    if (c.xmm[4].f[0] > F(c.esp + 0x24u)) {  // 002CBED3 jbe 0x002CBED8
        c.ecx = c.ecx | 0x2u;  // 002CBED5 or ecx, 0x02
    }
    if (c.xmm[4].f[0] > F(c.esp + 0x28u)) {  // 002CBEDD jbe 0x002CBEE2
        c.ecx = c.ecx | 0x4u;  // 002CBEDF or ecx, 0x04
    }
    c.xmm[2] = M128(c.esp + 0x20u);  // 002CBEE2 movaps xmm2, [esp+0x20]
    c.eax = c.ecx + 0x6u;  // 002CBEE7 lea eax, [ecx+0x06]
    c.ecx = c.ecx << 4u;  // 002CBEEA shl ecx, 0x04
    LoadSS(c, 1, R32(c.ecx + c.esi * 1 + 0x68u));  // 002CBEED movss xmm1, dword ptr [ecx+esi*1+0x68]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002CBEF3 movss [esp+0x58], xmm1
    LoadSS(c, 1, R32(c.ecx + c.esi * 1 + 0x64u));  // 002CBEF9 movss xmm1, dword ptr [ecx+esi*1+0x64]
    c.ecx = c.ecx + c.esi;  // 002CBEFF add ecx, esi
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 002CBF01 movss [esp+0x54], xmm1
    c.eax = c.eax << 4u;  // 002CBF07 shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + c.esi * 1));  // 002CBF0A movss xmm0, dword ptr [eax+esi*1]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002CBF0F movss [esp+0x5C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002CBF15 movss [esp+0x50], xmm0
    c.xmm[0] = M128(c.esp + 0x50u);  // 002CBF1B movaps xmm0, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[2]);  // 002CBF20 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002CBF23 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CBF26 shufps xmm1, xmm0, 0xAA
    c.xmm[6] = c.xmm[0];  // 002CBF2A movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 002CBF2D shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CBF31 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CBF35 addss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002CBF39 movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002CBF3C movss xmm0, dword ptr [esp+0x2C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002CBF42 shufps xmm0, xmm0, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CBF46 subss xmm0, xmm1
    M128(c.esp + 0x90u) = c.xmm[0];  // 002CBF4A movaps [esp+0x90], xmm0
    c.xmm[0] = M128(c.esp + 0x70u);  // 002CBF52 movaps xmm0, [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 002CBF57 movss xmm1, dword ptr [esp+0x90]
    MulPs(c.xmm[0], c.xmm[2]);  // 002CBF60 mulps xmm0, xmm2
    c.xmm[6] = c.xmm[0];  // 002CBF63 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002CBF66 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 002CBF6A movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CBF6D shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CBF71 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CBF75 addss xmm0, xmm6
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002CBF79 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CBF7D subss xmm0, xmm1
    M128(c.esp + 0xA0u) = c.xmm[0];  // 002CBF81 movaps [esp+0xA0], xmm0
    c.xmm[0] = M128(c.esp + 0x80u);  // 002CBF89 movaps xmm0, [esp+0x80]
    MulPs(c.xmm[0], c.xmm[2]);  // 002CBF91 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002CBF94 movaps xmm2, xmm0
    c.xmm[6] = c.xmm[0];  // 002CBF97 movaps xmm6, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002CBF9A shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 002CBF9E shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CBFA2 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CBFA6 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CBFAA subss xmm0, xmm1
    M128(c.esp + 0x60u) = c.xmm[0];  // 002CBFAE movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002CBFB3 movss xmm0, dword ptr [esp+0xA0]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 002CBFBF movss xmm2, dword ptr [esp+0x60]
    if (!(fa > fb)) goto loc_002CC039;  // 002CBFC5 jbe 0x002CC039
    fa = c.xmm[2].f[0]; fb = c.xmm[4].f[0];
    c.xmm[1] = c.xmm[0];  // 002CBFCA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002CBFCD subss xmm1, xmm2
    if (fa > fb) {  // 002CBFD1 jbe 0x002CBFEE
        if (c.xmm[4].f[0] >= c.xmm[1].f[0]) goto loc_002CBDD7;  // 002CBFD6 jnb 0x002CBDD7
        if (c.xmm[2].f[0] >= F(0x83EC68u)) goto loc_002CBDD7;  // 002CBFE3 jnb 0x002CBDD7
        W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CBFE9 mov byte ptr [esp+0x1B], 0x00
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC68u);  // 002CBFEE subss xmm0, [0x0083EC68]
    c.xmm[2] = c.xmm[1];  // 002CBFF6 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002CBFF9 mulss xmm2, xmm3
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002CC000 jbe 0x002CC014
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CC002 divss xmm0, xmm1
        c.xmm[3] = c.xmm[0];  // 002CC006 movaps xmm3, xmm0
        if (c.xmm[3].f[0] >= c.xmm[5].f[0]) goto loc_002CBDD7;  // 002CC00C jnb 0x002CBDD7
        goto loc_002CC018;  // 002CC012 jmp 0x002CC018
    }
    if ((c.ebx & 0xFF) != 0) goto loc_002CC066;  // 002CC016 jnz 0x002CC066
loc_002CC018:
    c.ecx = c.edx;  // 002CC018 mov ecx, edx
    c.eax = R32(c.ecx);  // 002CC01A mov eax, [ecx]
    W32(c.esp + 0x30u, c.eax);  // 002CC01C mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x4u);  // 002CC020 mov eax, [ecx+0x04]
    W32(c.esp + 0x34u, c.eax);  // 002CC023 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0x8u);  // 002CC027 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002CC02A mov ecx, [ecx+0x0C]
    SetLow8(c.ebx, 0x1u);  // 002CC02D mov bl, 0x01
    W32(c.esp + 0x38u, c.eax);  // 002CC02F mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 002CC033 mov [esp+0x3C], ecx
    goto loc_002CC066;  // 002CC037 jmp 0x002CC066
loc_002CC039:
    if (!(c.xmm[2].f[0] > c.xmm[4].f[0])) goto loc_002CC066;  // 002CC03C jbe 0x002CC066
    c.xmm[1] = c.xmm[0];  // 002CC03E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002CC041 subss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 002CC045 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002CC048 mulss xmm2, xmm5
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CC04F mov byte ptr [esp+0x1B], 0x00
    if (!(fa > fb)) goto loc_002CC066;  // 002CC054 jbe 0x002CC066
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CC056 divss xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 002CC05A movaps xmm5, xmm0
    if (c.xmm[3].f[0] >= c.xmm[5].f[0]) goto loc_002CBDD7;  // 002CC060 jnb 0x002CBDD7
loc_002CC066:
    c.eax = R32(c.esp + 0x1Cu);  // 002CC066 mov eax, [esp+0x1C]
    c.edi = c.edi + 1u;  // 002CC06A inc edi
    c.edx = c.edx + 0x10u;  // 002CC06B add edx, 0x10
    if (c.edi < c.eax) goto loc_002CBEA3;  // 002CC070 jb 0x002CBEA3
loc_002CC076:
    if ((c.ebx & 0xFF) == 0) {  // 002CC078 jnz 0x002CC0A1
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 002CC07A mov al, byte ptr [esp+0x1B]
        ua = (c.eax & 0xFF);
        W8(c.esi + 0x13Du, uint8_t(0x1u));  // 002CC080 mov byte ptr [esi+0x13D], 0x01
        if (ua == 0) goto loc_002CC0CA;  // 002CC087 jz 0x002CC0CA
        W8(c.esi + 0x13Cu, uint8_t(0x1u));  // 002CC089 mov byte ptr [esi+0x13C], 0x01
        W32(c.esi + 0x120u, c.xmm[4].u[0]);  // 002CC090 movss [esi+0x120], xmm4
        SetLow8(c.eax, 0x1u);  // 002CC098 mov al, 0x01
        c.edi = Pop(c);  // 002CC09A pop edi
        c.esi = Pop(c);  // 002CC09B pop esi
        c.ebx = Pop(c);  // 002CC09C pop ebx
        c.esp = c.ebp;  // 002CC09D mov esp, ebp
        c.ebp = Pop(c);  // 002CC09F pop ebp
        return Ret(c);  // 002CC0A0 ret
    }
    c.edx = R32(c.esp + 0x30u);  // 002CC0A1 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 002CC0A5 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 002CC0A9 mov ecx, [esp+0x38]
    W32(c.esi + 0x120u, c.xmm[3].u[0]);  // 002CC0AD movss [esi+0x120], xmm3
    c.esi = c.esi + 0x110u;  // 002CC0B5 add esi, 0x110
    W32(c.esi, c.edx);  // 002CC0BB mov [esi], edx
    c.edx = R32(c.esp + 0x3Cu);  // 002CC0BD mov edx, [esp+0x3C]
    W32(c.esi + 0x4u, c.eax);  // 002CC0C1 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.ecx);  // 002CC0C4 mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.edx);  // 002CC0C7 mov [esi+0x0C], edx
loc_002CC0CA:
    c.edi = Pop(c);  // 002CC0CA pop edi
    c.esi = Pop(c);  // 002CC0CB pop esi
    SetLow8(c.eax, 0x1u);  // 002CC0CC mov al, 0x01
    c.ebx = Pop(c);  // 002CC0CE pop ebx
    c.esp = c.ebp;  // 002CC0CF mov esp, ebp
    c.ebp = Pop(c);  // 002CC0D1 pop ebp
    return Ret(c);  // 002CC0D2 ret
}

// CM_ClipSegmentToBrush (002CC0E0)
// CM_ClipSegmentToBrush: Q3's clip of a segment against a brush without a work block: the six box faces (mins
// with normal 0x0083eb34, then maxs with 0x0083eb20, center +0x10 and half size +0x20) and the side planes (+0x34,
// count +0x30), enter and leave fractions with the epsilon 0x0083ec68, leave starting at *fraction. A miss is 0;
// else 1 with *fraction = enter after a facing plane, 0 when the start is inside, untouched otherwise. The answer is
// in al; the rest of eax is the game's (a frame address in the box pass, the side index after, the fraction
// pointer when inside)
void CM_ClipSegmentToBrush(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002CC0E0 push ebp
    c.ebp = c.esp;  // 002CC0E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CC0E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002CC0E6 sub esp, 0x54
    c.eax = R32(c.ebp + 0x14u);  // 002CC0E9 mov eax, [ebp+0x14]
    LoadSS(c, 4, R32(c.eax));  // 002CC0EC movss xmm4, dword ptr [eax]
    c.eax = R32(c.ebp + 0x10u);  // 002CC0F0 mov eax, [ebp+0x10]
    c.xmm[0] = M128(c.eax + 0x20u);  // 002CC0F3 movaps xmm0, [eax+0x20]
    c.xmm[5] = X86Xmm{};  // 002CC0F7 xorps xmm5, xmm5
    c.xmm[1] = M128(c.eax + 0x10u);  // 002CC0FA movaps xmm1, [eax+0x10]
    LoadSS(c, 6, R32(0x83EB34u));  // 002CC0FE movss xmm6, dword ptr [0x0083EB34]
    LoadSS(c, 7, R32(0x83EC68u));  // 002CC106 movss xmm7, dword ptr [0x0083EC68]
    Push(c, c.ebx);  // 002CC10E push ebx
    Push(c, c.esi);  // 002CC10F push esi
    c.esi = R32(c.ebp + 0x8u);  // 002CC110 mov esi, [ebp+0x08]
    c.ecx = c.eax + 0x20u;  // 002CC113 lea ecx, [eax+0x20]
    Push(c, c.edi);  // 002CC116 push edi
    c.edi = R32(c.ebp + 0xCu);  // 002CC117 mov edi, [ebp+0x0C]
    c.eax = c.eax + 0x10u;  // 002CC11A add eax, 0x10
    c.ecx = c.esp + 0x40u;  // 002CC11D lea ecx, [esp+0x40]
    SetLow8(c.ebx, 0u);  // 002CC121 xor bl, bl
    c.esi = c.esi - c.edi;  // 002CC123 sub esi, edi
    c.xmm[3] = c.xmm[5];  // 002CC125 movaps xmm3, xmm5
    W8(c.esp + 0x1Bu, uint8_t(0x1u));  // 002CC128 mov byte ptr [esp+0x1B], 0x01
    SubPs(c.xmm[1], c.xmm[0]);  // 002CC12D subps xmm1, xmm0
    W32(c.esp + 0x1Cu, 0x0u);  // 002CC130 mov dword ptr [esp+0x1C], 0x00
    c.edi = c.edi - c.ecx;  // 002CC138 sub edi, ecx
loc_002CC13A:
    M128(c.esp + 0x40u) = c.xmm[1];  // 002CC13A movaps [esp+0x40], xmm1
    c.edx = 0u;  // 002CC13F xor edx, edx
loc_002CC141:
    c.eax = c.esp + c.edx * 1 + 0x40u;  // 002CC141 lea eax, [esp+edx*1+0x40]
    LoadSS(c, 1, R32(c.edi + c.eax * 1));  // 002CC145 movss xmm1, dword ptr [edi+eax*1]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);  // 002CC14A subss xmm1, [eax]
    c.ecx = c.edi + c.eax * 1;  // 002CC14E lea ecx, [edi+eax*1]
    LoadSS(c, 0, R32(c.ecx + c.esi * 1));  // 002CC151 movss xmm0, dword ptr [ecx+esi*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 002CC156 subss xmm0, [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CC15A mulss xmm0, xmm6
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002CC161 mulss xmm1, xmm6
    if (!(fa > fb)) goto loc_002CC1B5;  // 002CC165 jbe 0x002CC1B5
    fa = c.xmm[1].f[0]; fb = c.xmm[5].f[0];
    c.xmm[2] = c.xmm[0];  // 002CC16A movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CC16D subss xmm2, xmm1
    if (fa > fb) {  // 002CC171 jbe 0x002CC182
        if (c.xmm[5].f[0] >= c.xmm[2].f[0]) goto loc_002CC19E;  // 002CC176 jnb 0x002CC19E
        if (c.xmm[1].f[0] >= c.xmm[7].f[0]) goto loc_002CC19E;  // 002CC17B jnb 0x002CC19E
        W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CC17D mov byte ptr [esp+0x1B], 0x00
    }
    c.xmm[1] = c.xmm[2];  // 002CC182 movaps xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002CC185 subss xmm0, xmm7
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CC189 mulss xmm1, xmm3
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002CC1A7;  // 002CC190 jbe 0x002CC1A7
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002CC192 divss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002CC196 movaps xmm3, xmm0
    if (!(c.xmm[3].f[0] >= c.xmm[4].f[0])) goto loc_002CC1AB;  // 002CC19C jb 0x002CC1AB
loc_002CC19E:
    SetLow8(c.eax, 0u);  // 002CC19E xor al, al
    c.edi = Pop(c);  // 002CC1A0 pop edi
    c.esi = Pop(c);  // 002CC1A1 pop esi
    c.ebx = Pop(c);  // 002CC1A2 pop ebx
    c.esp = c.ebp;  // 002CC1A3 mov esp, ebp
    c.ebp = Pop(c);  // 002CC1A5 pop ebp
    return Ret(c);  // 002CC1A6 ret
loc_002CC1A7:
    if ((c.ebx & 0xFF) != 0) goto loc_002CC1DE;  // 002CC1A9 jnz 0x002CC1DE
loc_002CC1AB:
    SetLow8(c.ebx, 0x1u);  // 002CC1AB mov bl, 0x01
    W32(c.esp + c.edx * 1 + 0x50u, c.xmm[6].u[0]);  // 002CC1AD movss [esp+edx*1+0x50], xmm6
    goto loc_002CC1DE;  // 002CC1B3 jmp 0x002CC1DE
loc_002CC1B5:
    if (!(c.xmm[1].f[0] > c.xmm[5].f[0])) goto loc_002CC1DE;  // 002CC1B8 jbe 0x002CC1DE
    c.xmm[2] = c.xmm[0];  // 002CC1BA movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CC1BD subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 002CC1C1 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002CC1C4 mulss xmm1, xmm4
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CC1CB mov byte ptr [esp+0x1B], 0x00
    if (!(fa > fb)) goto loc_002CC1DE;  // 002CC1D0 jbe 0x002CC1DE
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002CC1D2 divss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002CC1D6 movaps xmm4, xmm0
    if (c.xmm[3].f[0] >= c.xmm[4].f[0]) goto loc_002CC19E;  // 002CC1DC jnb 0x002CC19E
loc_002CC1DE:
    c.edx = c.edx + 0x4u;  // 002CC1DE add edx, 0x04
    if (int32_t(c.edx) < int32_t(0xCu)) goto loc_002CC141;  // 002CC1E4 jl 0x002CC141
    c.eax = R32(c.esp + 0x1Cu);  // 002CC1EA mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 002CC1F0 jnz 0x002CC253
        c.eax = R32(c.ebp + 0x10u);  // 002CC1F2 mov eax, [ebp+0x10]
        LoadSS(c, 6, R32(0x83EB20u));  // 002CC1F5 movss xmm6, dword ptr [0x0083EB20]
        c.ecx = c.eax + 0x20u;  // 002CC1FD lea ecx, [eax+0x20]
        c.edx = R32(c.ecx);  // 002CC200 mov edx, [ecx]
        W32(c.esp + 0x20u, c.edx);  // 002CC202 mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x4u);  // 002CC206 mov edx, [ecx+0x04]
        W32(c.esp + 0x24u, c.edx);  // 002CC209 mov [esp+0x24], edx
        c.edx = R32(c.ecx + 0x8u);  // 002CC20D mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002CC210 mov ecx, [ecx+0x0C]
        c.eax = c.eax + 0x10u;  // 002CC213 add eax, 0x10
        W32(c.esp + 0x28u, c.edx);  // 002CC216 mov [esp+0x28], edx
        c.edx = R32(c.eax);  // 002CC21A mov edx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 002CC21C mov [esp+0x2C], ecx
        c.ecx = R32(c.eax + 0x4u);  // 002CC220 mov ecx, [eax+0x04]
        c.xmm[0] = M128(c.esp + 0x20u);  // 002CC223 movaps xmm0, [esp+0x20]
        W32(c.esp + 0x30u, c.edx);  // 002CC228 mov [esp+0x30], edx
        c.edx = R32(c.eax + 0x8u);  // 002CC22C mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002CC22F mov eax, [eax+0x0C]
        W32(c.esp + 0x34u, c.ecx);  // 002CC232 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 002CC236 mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.eax);  // 002CC23A mov [esp+0x3C], eax
        c.xmm[1] = M128(c.esp + 0x30u);  // 002CC23E movaps xmm1, [esp+0x30]
        AddPs(c.xmm[1], c.xmm[0]);  // 002CC243 addps xmm1, xmm0
        W32(c.esp + 0x1Cu, 0x1u);  // 002CC246 mov dword ptr [esp+0x1C], 0x01
        goto loc_002CC13A;  // 002CC24E jmp 0x002CC13A
    }
    c.ecx = R32(c.ebp + 0x10u);  // 002CC253 mov ecx, [ebp+0x10]
    c.esi = R32(c.ecx + 0x30u);  // 002CC256 mov esi, [ecx+0x30]
    c.eax = 0u;  // 002CC259 xor eax, eax
    if (int32_t(c.esi) == 0) goto loc_002CC390;  // 002CC25D jbe 0x002CC390
    c.edx = R32(c.ebp + 0x8u);  // 002CC263 mov edx, [ebp+0x08]
    c.xmm[6] = M128(c.edx);  // 002CC266 movaps xmm6, [edx]
    c.edx = R32(c.ebp + 0xCu);  // 002CC269 mov edx, [ebp+0x0C]
    c.xmm[0] = M128(c.edx);  // 002CC26C movaps xmm0, [edx]
    c.ecx = R32(c.ecx + 0x34u);  // 002CC26F mov ecx, [ecx+0x34]
    M128(c.esp + 0x30u) = c.xmm[0];  // 002CC272 movaps [esp+0x30], xmm0
loc_002CC277:
    c.edx = c.ecx;  // 002CC277 mov edx, ecx
    c.edi = R32(c.edx);  // 002CC279 mov edi, [edx]
    W32(c.esp + 0x20u, c.edi);  // 002CC27B mov [esp+0x20], edi
    c.edi = R32(c.edx + 0x4u);  // 002CC27F mov edi, [edx+0x04]
    W32(c.esp + 0x24u, c.edi);  // 002CC282 mov [esp+0x24], edi
    c.edi = R32(c.edx + 0x8u);  // 002CC286 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002CC289 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002CC28C mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.edi);  // 002CC290 mov [esp+0x28], edi
    c.xmm[2] = M128(c.esp + 0x20u);  // 002CC294 movaps xmm2, [esp+0x20]
    c.xmm[0] = c.xmm[6];  // 002CC299 movaps xmm0, xmm6
    MulPs(c.xmm[0], c.xmm[2]);  // 002CC29C mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002CC29F movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CC2A2 shufps xmm1, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 002CC2A6 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CC2A9 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CC2AD addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CC2B1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 002CC2B5 movss xmm1, dword ptr [esp+0x2C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002CC2BB shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CC2BF subss xmm0, xmm1
    M128(c.esp + 0x50u) = c.xmm[0];  // 002CC2C3 movaps [esp+0x50], xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 002CC2C8 movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[2]);  // 002CC2CD mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002CC2D0 movaps xmm2, xmm0
    c.xmm[7] = c.xmm[0];  // 002CC2D3 movaps xmm7, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002CC2D6 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CC2DA shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CC2DE addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CC2E2 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CC2E6 subss xmm0, xmm1
    M128(c.esp + 0x40u) = c.xmm[0];  // 002CC2EA movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002CC2EF movss xmm0, dword ptr [esp+0x50]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 002CC2F8 movss xmm2, dword ptr [esp+0x40]
    if (fa > fb) {  // 002CC2FE jbe 0x002CC357
        fa = c.xmm[2].f[0]; fb = c.xmm[5].f[0];
        c.xmm[1] = c.xmm[0];  // 002CC303 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002CC306 subss xmm1, xmm2
        if (fa > fb) {  // 002CC30A jbe 0x002CC327
            if (c.xmm[5].f[0] >= c.xmm[1].f[0]) goto loc_002CC19E;  // 002CC30F jnb 0x002CC19E
            if (c.xmm[2].f[0] >= F(0x83EC68u)) goto loc_002CC19E;  // 002CC31C jnb 0x002CC19E
            W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CC322 mov byte ptr [esp+0x1B], 0x00
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC68u);  // 002CC327 subss xmm0, [0x0083EC68]
        c.xmm[2] = c.xmm[1];  // 002CC32F movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002CC332 mulss xmm2, xmm3
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002CC339 jbe 0x002CC34F
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CC33B divss xmm0, xmm1
            c.xmm[3] = c.xmm[0];  // 002CC33F movaps xmm3, xmm0
            if (c.xmm[3].f[0] >= c.xmm[4].f[0]) goto loc_002CC19E;  // 002CC345 jnb 0x002CC19E
            SetLow8(c.ebx, 0x1u);  // 002CC34B mov bl, 0x01
            goto loc_002CC384;  // 002CC34D jmp 0x002CC384
        }
        if ((c.ebx & 0xFF) != 0) goto loc_002CC384;  // 002CC351 jnz 0x002CC384
        SetLow8(c.ebx, 0x1u);  // 002CC353 mov bl, 0x01
        goto loc_002CC384;  // 002CC355 jmp 0x002CC384
    }
    if (!(c.xmm[2].f[0] > c.xmm[5].f[0])) goto loc_002CC384;  // 002CC35A jbe 0x002CC384
    c.xmm[1] = c.xmm[0];  // 002CC35C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002CC35F subss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 002CC363 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002CC366 mulss xmm2, xmm4
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002CC36D mov byte ptr [esp+0x1B], 0x00
    if (!(fa > fb)) goto loc_002CC384;  // 002CC372 jbe 0x002CC384
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CC374 divss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002CC378 movaps xmm4, xmm0
    if (c.xmm[3].f[0] >= c.xmm[4].f[0]) goto loc_002CC19E;  // 002CC37E jnb 0x002CC19E
loc_002CC384:
    c.eax = c.eax + 1u;  // 002CC384 inc eax
    c.ecx = c.ecx + 0x10u;  // 002CC385 add ecx, 0x10
    if (c.eax < c.esi) goto loc_002CC277;  // 002CC38A jb 0x002CC277
loc_002CC390:
    if ((c.ebx & 0xFF) == 0) {  // 002CC392 jnz 0x002CC3AC
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 002CC394 mov al, byte ptr [esp+0x1B]
        if ((c.eax & 0xFF) == 0) goto loc_002CC3B3;  // 002CC39A jz 0x002CC3B3
        c.eax = R32(c.ebp + 0x14u);  // 002CC39C mov eax, [ebp+0x14]
        W32(c.eax, c.xmm[5].u[0]);  // 002CC39F movss [eax], xmm5
        SetLow8(c.eax, 0x1u);  // 002CC3A3 mov al, 0x01
        c.edi = Pop(c);  // 002CC3A5 pop edi
        c.esi = Pop(c);  // 002CC3A6 pop esi
        c.ebx = Pop(c);  // 002CC3A7 pop ebx
        c.esp = c.ebp;  // 002CC3A8 mov esp, ebp
        c.ebp = Pop(c);  // 002CC3AA pop ebp
        return Ret(c);  // 002CC3AB ret
    }
    c.ecx = R32(c.ebp + 0x14u);  // 002CC3AC mov ecx, [ebp+0x14]
    W32(c.ecx, c.xmm[3].u[0]);  // 002CC3AF movss [ecx], xmm3
loc_002CC3B3:
    c.edi = Pop(c);  // 002CC3B3 pop edi
    c.esi = Pop(c);  // 002CC3B4 pop esi
    SetLow8(c.eax, 0x1u);  // 002CC3B5 mov al, 0x01
    c.ebx = Pop(c);  // 002CC3B7 pop ebx
    c.esp = c.ebp;  // 002CC3B8 mov esp, ebp
    c.ebp = Pop(c);  // 002CC3BA pop ebp
    return Ret(c);  // 002CC3BB ret
}

// CM_QuadTreeTraceLeafs (002CC3C0): the leaf list at 0x960030 cleared, its buffer set to 0x9638C0 and filled
// (CM_QuadTreeTraceLeafs_r); returned (in: EAX)
void CM_QuadTreeTraceLeafs(X86Context& c) {
    W32(0x960030u, 0x0u);  // 002CC3C0 mov dword ptr [0x00960030], 0x00
    W32(0x960034u, 0x9638C0u);  // 002CC3CA mov dword ptr [0x00960034], 0x9638C0
    c.ecx = R32(c.eax + 0x20u);  // 002CC3D4 mov ecx, [eax+0x20]
    Push(c, c.ecx);  // 002CC3D7 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 002CC3D8 mov ecx, [esp+0x0C]
    c.edx = c.eax + 0x10u;  // 002CC3DC lea edx, [eax+0x10]
    Push(c, c.edx);  // 002CC3DF push edx
    c.edx = R32(c.esp + 0xCu);  // 002CC3E0 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 002CC3E4 push ecx
    Push(c, c.edx);  // 002CC3E5 push edx
    Push(c, 0x0u);  // 002CC3E6 push 0x00
    Push(c, c.eax);  // 002CC3E8 push eax
    CallAt(c, 0x002C6BF0, 0x002CC3EE);  // 002CC3E9 call 0x002C6BF0
    c.esp = c.esp + 0x18u;  // 002CC3EE add esp, 0x18
    c.eax = 0x960030u;  // 002CC3F1 mov eax, 0x960030
    return Ret(c);  // 002CC3F6 ret
}

// CM_PointContents (002CC480)
// Q3's CM_PointContents: with a model, the contents (+8) of every brush (count +0, 0x40-byte brushes from +4) that
// CM_BrushPointTest (0x002cb420) accepts, the point's w lane the game's never-set slot; without, each world quad tree
// (count +0xc of 0x0095f4fc, trees from +0x10) whose bounds (+0x40 mins, +0x50 maxs) hold the packed point {x, y, z, x}:
// the leaf's objects (index below +0x30: 0x50-byte records at +0x34, else 0x40-byte brushes at +0x3c) whose vtable
// slot 8 says 9, inside their bounds and in front of no side, add their contents. The leaf's half size is written
// over the packed point in the game's frame (+0x7c over +0x80), and the game reads the point back from there
void CM_PointContents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CC480 push ebp
    c.ebp = c.esp;  // 002CC481 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CC483 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 002CC486 sub esp, 0xA4
    LoadSS(c, 0, R32(c.eax));  // 002CC48C movss xmm0, dword ptr [eax]
    Push(c, c.ebx);  // 002CC490 push ebx
    c.ebx = 0u;  // 002CC491 xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    Push(c, c.esi);  // 002CC495 push esi
    Push(c, c.edi);  // 002CC496 push edi
    W32(c.esp + 0x10u, c.ebx);  // 002CC497 mov [esp+0x10], ebx
    if (ua == ub) goto loc_002CC4ED;  // 002CC49B jz 0x002CC4ED
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002CC49D movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002CC4A3 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002CC4A8 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002CC4AE movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.ecx);  // 002CC4B3 mov eax, [ecx]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002CC4B7 movss [esp+0x38], xmm0
    if (int32_t(ua) <= int32_t(ub)) goto loc_002CC5D2;  // 002CC4BD jle 0x002CC5D2
    c.esi = R32(c.ecx + 0x4u);  // 002CC4C3 mov esi, [ecx+0x04]
    c.edi = c.eax;  // 002CC4C6 mov edi, eax
loc_002CC4C8:
    c.eax = c.esp + 0x30u;  // 002CC4C8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 002CC4CC push eax
    c.ecx = c.esi;  // 002CC4CD mov ecx, esi
    CallAt(c, 0x002CB420, 0x002CC4D4);  // 002CC4CF call 0x002CB420
    c.esp = c.esp + 0x4u;  // 002CC4D4 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 002CC4D9 jz 0x002CC4DE
        c.ebx = c.ebx | R32(c.esi + 0x8u);  // 002CC4DB or ebx, [esi+0x08]
    }
    c.esi = c.esi + 0x40u;  // 002CC4DE add esi, 0x40
    c.edi = c.edi - 1u;  // 002CC4E1 dec edi
    if (c.edi != 0) goto loc_002CC4C8;  // 002CC4E2 jnz 0x002CC4C8
    c.eax = c.ebx;  // 002CC4E4 mov eax, ebx
    c.edi = Pop(c);  // 002CC4E6 pop edi
    c.esi = Pop(c);  // 002CC4E7 pop esi
    c.ebx = Pop(c);  // 002CC4E8 pop ebx
    c.esp = c.ebp;  // 002CC4E9 mov esp, ebp
    c.ebp = Pop(c);  // 002CC4EB pop ebp
    return Ret(c);  // 002CC4EC ret
loc_002CC4ED:
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002CC4ED movss xmm1, dword ptr [eax+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002CC4F2 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002CC4F8 movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(0x95F4FCu);  // 002CC4FD mov eax, [0x0095F4FC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002CC502 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002CC508 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002CC50E movss [esp+0x20], xmm0
    c.xmm[2] = M128(c.esp + 0x20u);  // 002CC514 movaps xmm2, [esp+0x20]
    M128(c.esp + 0x80u) = c.xmm[2];  // 002CC519 movaps [esp+0x80], xmm2
    ua = R32(c.eax + 0xCu); ub = c.ebx;
    W32(c.esp + 0x1Cu, c.ebx);  // 002CC524 mov [esp+0x1C], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002CC5D2;  // 002CC528 jle 0x002CC5D2
    W32(c.esp + 0x14u, 0x10u);  // 002CC52E mov dword ptr [esp+0x14], 0x10
    goto loc_002CC540;  // 002CC536 jmp 0x002CC540
loc_002CC540:
    c.ecx = R32(c.esp + 0x14u);  // 002CC540 mov ecx, [esp+0x14]
    c.edi = R32(c.ecx + c.eax * 1);  // 002CC544 mov edi, [ecx+eax*1]
    c.xmm[0] = M128(c.edi + 0x50u);  // 002CC547 movaps xmm0, [edi+0x50]
    c.xmm[1] = c.xmm[2];  // 002CC54B movaps xmm1, xmm2
    SubPs(c.xmm[1], c.xmm[0]);  // 002CC54E subps xmm1, xmm0
    c.xmm[0] = M128(c.edi + 0x40u);  // 002CC551 movaps xmm0, [edi+0x40]
    SubPs(c.xmm[0], c.xmm[2]);  // 002CC555 subps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002CC558 maxps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002CC55B cmpps xmm0, [0x0082E680], 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002CC563 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002CC566 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    W32(c.esp + 0x44u, c.edi);  // 002CC56C mov [esp+0x44], edi
    if (ua != ub) goto loc_002CC5AE;  // 002CC570 jnz 0x002CC5AE
    c.eax = c.esp + 0x7Cu;  // 002CC572 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 002CC576 push eax
    c.ecx = c.esp + 0xA4u;  // 002CC577 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 002CC57E push ecx
    c.edx = c.esp + 0x88u;  // 002CC57F lea edx, [esp+0x88]
    Push(c, c.edx);  // 002CC586 push edx
    c.ecx = c.edi;  // 002CC587 mov ecx, edi
    CallAt(c, 0x000B15C0, 0x002CC58E);  // 002CC589 call 0x000B15C0
    c.ecx = R32(c.eax);  // 002CC58E mov ecx, [eax]
    c.ebx = 0u;  // 002CC590 xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x4Cu, c.eax);  // 002CC594 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.ecx);  // 002CC598 mov [esp+0x48], ecx
    W32(c.esp + 0x18u, c.ebx);  // 002CC59C mov [esp+0x18], ebx
    if (int32_t(ua) > 0) goto loc_002CC5E0;  // 002CC5A0 jnle 0x002CC5E0
    c.xmm[2] = M128(c.esp + 0x80u);  // 002CC5A2 movaps xmm2, [esp+0x80]
loc_002CC5AA:
    c.ebx = R32(c.esp + 0x10u);  // 002CC5AA mov ebx, [esp+0x10]
loc_002CC5AE:
    c.ecx = R32(c.esp + 0x1Cu);  // 002CC5AE mov ecx, [esp+0x1C]
    c.esi = R32(c.esp + 0x14u);  // 002CC5B2 mov esi, [esp+0x14]
    c.eax = R32(0x95F4FCu);  // 002CC5B6 mov eax, [0x0095F4FC]
    c.edx = R32(c.eax + 0xCu);  // 002CC5BB mov edx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002CC5BE inc ecx
    c.esi = c.esi + 0x4u;  // 002CC5BF add esi, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x1Cu, c.ecx);  // 002CC5C4 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.esi);  // 002CC5C8 mov [esp+0x14], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002CC540;  // 002CC5CC jl 0x002CC540
loc_002CC5D2:
    c.edi = Pop(c);  // 002CC5D2 pop edi
    c.esi = Pop(c);  // 002CC5D3 pop esi
    c.eax = c.ebx;  // 002CC5D4 mov eax, ebx
    c.ebx = Pop(c);  // 002CC5D6 pop ebx
    c.esp = c.ebp;  // 002CC5D7 mov esp, ebp
    c.ebp = Pop(c);  // 002CC5D9 pop ebp
    return Ret(c);  // 002CC5DA ret
loc_002CC5DB:
    c.eax = R32(c.esp + 0x4Cu);  // 002CC5DB mov eax, [esp+0x4C]
loc_002CC5E0:
    c.eax = R32(c.eax + 0x4u);  // 002CC5E0 mov eax, [eax+0x04]
    c.eax = uint32_t(R16(c.eax + c.ebx * 2));  // 002CC5E3 movzx eax, word ptr [eax+ebx*2]
    c.ecx = R32(c.edi + 0x30u);  // 002CC5E7 mov ecx, [edi+0x30]
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 002CC5EC jnl 0x002CC5FB
        c.esi = c.eax + c.eax * 4;  // 002CC5EE lea esi, [eax+eax*4]
        c.eax = R32(c.edi + 0x34u);  // 002CC5F1 mov eax, [edi+0x34]
        c.esi = c.esi << 4u;  // 002CC5F4 shl esi, 0x04
        c.esi = c.esi + c.eax;  // 002CC5F7 add esi, eax
        goto loc_002CC607;  // 002CC5F9 jmp 0x002CC607
    }
    c.eax = c.eax - c.ecx;  // 002CC5FB sub eax, ecx
    c.ecx = R32(c.edi + 0x3Cu);  // 002CC5FD mov ecx, [edi+0x3C]
    c.eax = c.eax << 6u;  // 002CC600 shl eax, 0x06
    c.eax = c.eax + c.ecx;  // 002CC603 add eax, ecx
    c.esi = c.eax;  // 002CC605 mov esi, eax
loc_002CC607:
    c.edx = R32(c.esi);  // 002CC607 mov edx, [esi]
    c.ecx = c.esi;  // 002CC609 mov ecx, esi
    CallAt(c, R32(c.edx + 0x20u), 0x002CC60E);  // 002CC60B call [edx+0x20]
    ua = c.eax; ub = 0x9u;
    c.xmm[2] = M128(c.esp + 0x80u);  // 002CC611 movaps xmm2, [esp+0x80]
    if (ua != ub) goto loc_002CC736;  // 002CC619 jnz 0x002CC736
    c.eax = R32(c.esi + 0x20u);  // 002CC61F mov eax, [esi+0x20]
    c.ecx = R32(c.esi + 0x24u);  // 002CC622 mov ecx, [esi+0x24]
    c.edx = R32(c.esi + 0x28u);  // 002CC625 mov edx, [esi+0x28]
    c.xmm[1] = M128(c.esi + 0x20u);  // 002CC628 movaps xmm1, [esi+0x20]
    c.xmm[0] = M128(c.esi + 0x10u);  // 002CC62C movaps xmm0, [esi+0x10]
    W32(c.esp + 0x20u, c.eax);  // 002CC630 mov [esp+0x20], eax
    c.eax = R32(c.esi + 0x2Cu);  // 002CC634 mov eax, [esi+0x2C]
    W32(c.esp + 0x24u, c.ecx);  // 002CC637 mov [esp+0x24], ecx
    c.ecx = R32(c.esi + 0x10u);  // 002CC63B mov ecx, [esi+0x10]
    W32(c.esp + 0x28u, c.edx);  // 002CC63E mov [esp+0x28], edx
    c.edx = R32(c.esi + 0x14u);  // 002CC642 mov edx, [esi+0x14]
    SubPs(c.xmm[0], c.xmm[1]);  // 002CC645 subps xmm0, xmm1
    W32(c.esp + 0x2Cu, c.eax);  // 002CC648 mov [esp+0x2C], eax
    c.eax = R32(c.esi + 0x18u);  // 002CC64C mov eax, [esi+0x18]
    c.xmm[3] = M128(c.esp + 0x20u);  // 002CC64F movaps xmm3, [esp+0x20]
    W32(c.esp + 0x50u, c.ecx);  // 002CC654 mov [esp+0x50], ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 002CC658 mov ecx, [esi+0x1C]
    W32(c.esp + 0x54u, c.edx);  // 002CC65B mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 002CC65F mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 002CC663 mov [esp+0x5C], ecx
    c.xmm[1] = M128(c.esp + 0x50u);  // 002CC667 movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[3]);  // 002CC66C addps xmm1, xmm3
    c.xmm[3] = c.xmm[2];  // 002CC66F movaps xmm3, xmm2
    SubPs(c.xmm[0], c.xmm[2]);  // 002CC672 subps xmm0, xmm2
    SubPs(c.xmm[3], c.xmm[1]);  // 002CC675 subps xmm3, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002CC678 maxps xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x82E680u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002CC67B cmpps xmm0, [0x0082E680], 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002CC683 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002CC686 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_002CC736;  // 002CC68C jnz 0x002CC736
    c.ecx = R32(c.esi + 0x30u);  // 002CC692 mov ecx, [esi+0x30]
    c.eax = 0u;  // 002CC695 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002CC725;  // 002CC699 jle 0x002CC725
    c.edx = R32(c.esi + 0x34u);  // 002CC69F mov edx, [esi+0x34]
loc_002CC6A2:
    c.edi = c.edx;  // 002CC6A2 mov edi, edx
    c.ebx = R32(c.edi);  // 002CC6A4 mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 002CC6A6 mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002CC6AA mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 002CC6AD mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002CC6B1 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002CC6B4 mov edi, [edi+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 002CC6B7 mov [esp+0x3C], edi
    W32(c.esp + 0x38u, c.ebx);  // 002CC6BB mov [esp+0x38], ebx
    c.edi = c.edx;  // 002CC6BF mov edi, edx
    c.ebx = R32(c.edi);  // 002CC6C1 mov ebx, [edi]
    W32(c.esp + 0x60u, c.ebx);  // 002CC6C3 mov [esp+0x60], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002CC6C7 mov ebx, [edi+0x04]
    W32(c.esp + 0x64u, c.ebx);  // 002CC6CA mov [esp+0x64], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002CC6CE mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002CC6D1 mov edi, [edi+0x0C]
    W32(c.esp + 0x68u, c.ebx);  // 002CC6D4 mov [esp+0x68], ebx
    W32(c.esp + 0x6Cu, c.edi);  // 002CC6D8 mov [esp+0x6C], edi
    c.xmm[1] = M128(c.esp + 0x60u);  // 002CC6DC movaps xmm1, [esp+0x60]
    c.xmm[0] = c.xmm[2];  // 002CC6E1 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002CC6E4 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002CC6E7 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 002CC6EA movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CC6ED shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002CC6F1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CC6F5 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CC6F9 addss xmm0, xmm1
    M128(c.esp + 0x90u) = c.xmm[0];  // 002CC6FD movaps [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 002CC705 movss xmm0, dword ptr [esp+0x90]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x3Cu))) {  // 002CC713 jnbe 0x002CC71D
        c.eax = c.eax + 1u;  // 002CC715 inc eax
        c.edx = c.edx + 0x10u;  // 002CC716 add edx, 0x10
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002CC6A2;  // 002CC71B jl 0x002CC6A2
    }
    c.edi = R32(c.esp + 0x44u);  // 002CC71D mov edi, [esp+0x44]
    c.ebx = R32(c.esp + 0x18u);  // 002CC721 mov ebx, [esp+0x18]
loc_002CC725:
    if (c.eax != c.ecx) goto loc_002CC736;  // 002CC727 jnz 0x002CC736
    c.ecx = R32(c.esp + 0x10u);  // 002CC729 mov ecx, [esp+0x10]
    c.eax = R32(c.esi + 0x8u);  // 002CC72D mov eax, [esi+0x08]
    c.ecx = c.ecx | c.eax;  // 002CC730 or ecx, eax
    W32(c.esp + 0x10u, c.ecx);  // 002CC732 mov [esp+0x10], ecx
loc_002CC736:
    c.eax = R32(c.esp + 0x48u);  // 002CC736 mov eax, [esp+0x48]
    c.ebx = c.ebx + 1u;  // 002CC73A inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.ebx);  // 002CC73D mov [esp+0x18], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_002CC5DB;  // 002CC741 jl 0x002CC5DB
    goto loc_002CC5AA;  // 002CC747 jmp 0x002CC5AA
}

// CM_TempBoxModel (002CCC50)
// Q3's CM_TempBoxModel: the temporary box model (0x0095f504) gets the bounds (+0x10 mins, +0x20 maxs; their w lanes
// are what the game's frame held at those slots, never set) and the box or capsule mark (+0x48 0x1ff, 0x1fe with the
// capsule flag); its brush (+4) the center (+0x10), the half size (+0x20, all four lanes), the contents (+8) and the
// half size's length (+0x1c, by rsqrtss and one Newton step; a zero or NaN square copied as is). Returns the model
void CM_TempBoxModel(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002CCC50 push ebp
    c.ebp = c.esp;  // 002CCC51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CCC53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002CCC56 sub esp, 0x24
    c.ecx = R32(c.ebp + 0x8u);  // 002CCC59 mov ecx, [ebp+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 002CCC5C movss xmm0, dword ptr [ecx]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CCC60 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002CCC66 movss xmm0, dword ptr [ecx+0x04]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002CCC6B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002CCC71 movss xmm0, dword ptr [ecx+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002CCC76 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.eax));  // 002CCC7C movss xmm0, dword ptr [eax]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002CCC80 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002CCC86 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002CCC8B movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002CCC91 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(0x95F504u);  // 002CCC96 mov eax, [0x0095F504]
    LoadSS(c, 2, R32(0x83EB24u));  // 002CCC9B movss xmm2, dword ptr [0x0083EB24]
    Push(c, c.ebx);  // 002CCCA3 push ebx
    Push(c, c.esi);  // 002CCCA4 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 002CCCA5 mov esi, [esp+0x1C]
    c.ecx = c.eax + 0x10u;  // 002CCCA9 lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 002CCCAC mov [ecx], esi
    c.esi = R32(c.esp + 0x20u);  // 002CCCAE mov esi, [esp+0x20]
    W32(c.ecx + 0x4u, c.esi);  // 002CCCB2 mov [ecx+0x04], esi
    c.esi = R32(c.esp + 0x24u);  // 002CCCB5 mov esi, [esp+0x24]
    W32(c.ecx + 0x8u, c.esi);  // 002CCCB9 mov [ecx+0x08], esi
    c.esi = R32(c.esp + 0x28u);  // 002CCCBC mov esi, [esp+0x28]
    W32(c.ecx + 0xCu, c.esi);  // 002CCCC0 mov [ecx+0x0C], esi
    c.esi = R32(c.esp + 0xCu);  // 002CCCC3 mov esi, [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CCCC7 movss [esp+0x14], xmm0
    c.xmm[1] = M128(c.esp + 0xCu);  // 002CCCCD movaps xmm1, [esp+0x0C]
    c.xmm[0] = M128(c.esp + 0x1Cu);  // 002CCCD2 movaps xmm0, [esp+0x1C]
    c.ecx = c.eax + 0x20u;  // 002CCCD7 lea ecx, [eax+0x20]
    W32(c.ecx, c.esi);  // 002CCCDA mov [ecx], esi
    c.esi = R32(c.esp + 0x10u);  // 002CCCDC mov esi, [esp+0x10]
    W32(c.ecx + 0x4u, c.esi);  // 002CCCE0 mov [ecx+0x04], esi
    c.esi = R32(c.esp + 0x14u);  // 002CCCE3 mov esi, [esp+0x14]
    W32(c.ecx + 0x8u, c.esi);  // 002CCCE7 mov [ecx+0x08], esi
    c.esi = R32(c.esp + 0x18u);  // 002CCCEA mov esi, [esp+0x18]
    W32(c.ecx + 0xCu, c.esi);  // 002CCCEE mov [ecx+0x0C], esi
    c.ecx = R32(c.eax + 0x4u);  // 002CCCF1 mov ecx, [eax+0x04]
    AddPs(c.xmm[0], c.xmm[1]);  // 002CCCF4 addps xmm0, xmm1
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002CCCF7 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 002CCCFB mulps xmm0, xmm2
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 002CCCFE movaps [esp+0x1C], xmm0
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 002CCD03 movss xmm2, dword ptr [esp+0x1C]
    W32(c.ecx + 0x10u, c.xmm[2].u[0]);  // 002CCD09 movss [ecx+0x10], xmm2
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 002CCD0E movss xmm2, dword ptr [esp+0x20]
    W32(c.ecx + 0x14u, c.xmm[2].u[0]);  // 002CCD14 movss [ecx+0x14], xmm2
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 002CCD19 movss xmm2, dword ptr [esp+0x24]
    SubPs(c.xmm[1], c.xmm[0]);  // 002CCD1F subps xmm1, xmm0
    M128(c.esp + 0x1Cu) = c.xmm[1];  // 002CCD22 movaps [esp+0x1C], xmm1
    c.ebx = R32(c.esp + 0x1Cu);  // 002CCD27 mov ebx, [esp+0x1C]
    W32(c.ecx + 0x18u, c.xmm[2].u[0]);  // 002CCD2B movss [ecx+0x18], xmm2
    Push(c, c.edi);  // 002CCD30 push edi
    c.esi = c.ecx + 0x20u;  // 002CCD31 lea esi, [ecx+0x20]
    c.edi = c.esi;  // 002CCD34 mov edi, esi
    W32(c.edi, c.ebx);  // 002CCD36 mov [edi], ebx
    c.ebx = R32(c.esp + 0x24u);  // 002CCD38 mov ebx, [esp+0x24]
    W32(c.edi + 0x4u, c.ebx);  // 002CCD3C mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 002CCD3F mov ebx, [esp+0x28]
    W32(c.edi + 0x8u, c.ebx);  // 002CCD43 mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 002CCD46 mov ebx, [esp+0x2C]
    W32(c.edi + 0xCu, c.ebx);  // 002CCD4A mov [edi+0x0C], ebx
    c.xmm[0] = M128(c.esi);  // 002CCD4D movaps xmm0, [esi]
    MulPs(c.xmm[0], c.xmm[0]);  // 002CCD50 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002CCD53 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002CCD56 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CCD59 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002CCD5D shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CCD61 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CCD65 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E680u);  // 002CCD69 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 002CCD73 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 002CCD78 jnz 0x002CCD9C
        c.esi = R32(c.esp + 0x10u);  // 002CCD7A mov esi, [esp+0x10]
        W32(c.esp + 0x20u, c.esi);  // 002CCD7E mov [esp+0x20], esi
        c.esi = R32(c.esp + 0x14u);  // 002CCD82 mov esi, [esp+0x14]
        W32(c.esp + 0x24u, c.esi);  // 002CCD86 mov [esp+0x24], esi
        c.esi = R32(c.esp + 0x18u);  // 002CCD8A mov esi, [esp+0x18]
        W32(c.esp + 0x28u, c.esi);  // 002CCD8E mov [esp+0x28], esi
        c.esi = R32(c.esp + 0x1Cu);  // 002CCD92 mov esi, [esp+0x1C]
        W32(c.esp + 0x2Cu, c.esi);  // 002CCD96 mov [esp+0x2C], esi
        goto loc_002CCDDA;  // 002CCD9A jmp 0x002CCDDA
    }
    c.xmm[2] = M128(0x82E670u);  // 002CCD9C movaps xmm2, [0x0082E670]
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CCDA3 movaps [esp+0x20], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002CCDA8 rsqrtss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002CCDAC movss [esp+0x20], xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 002CCDB2 movaps xmm1, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CCDB7 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002CCDBB movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002CCDBE mulss xmm3, xmm1
    c.xmm[1] = M128(0x82E660u);  // 002CCDC2 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002CCDC9 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CCDCD mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002CCDD1 mulss xmm1, xmm2
    M128(c.esp + 0x20u) = c.xmm[1];  // 002CCDD5 movaps [esp+0x20], xmm1
loc_002CCDDA:
    c.esi = R32(c.ebp + 0xCu);  // 002CCDDA mov esi, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002CCDDD movss xmm0, dword ptr [esp+0x20]
    c.edx = 0u - c.edx;  // 002CCDE3 neg edx
    ua = c.edx;
    c.edi = Pop(c);  // 002CCDE5 pop edi
    W32(c.ecx + 0x8u, c.esi);  // 002CCDE6 mov [ecx+0x08], esi
    c.edx = c.edx != 0 ? 0xFFFFFFFFu : 0u;  // 002CCDE9 sbb edx, edx (the carry of the neg)
    c.edx = c.edx + 0x1FFu;  // 002CCDEB add edx, 0x1FF
    c.esi = Pop(c);  // 002CCDF1 pop esi
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002CCDF2 movss [ecx+0x1C], xmm0
    W32(c.eax + 0x48u, c.edx);  // 002CCDF7 mov [eax+0x48], edx
    c.ebx = Pop(c);  // 002CCDFA pop ebx
    c.esp = c.ebp;  // 002CCDFB mov esp, ebp
    c.ebp = Pop(c);  // 002CCDFD pop ebp
    return Ret(c);  // 002CCDFE ret
}

// StaticInit_Vec4x4_95ff30 (00376480)
// the static constant matrices of 0x0083eb34 (a), 1 and 0
void StaticInit_Vec4x4_95ff30(X86Context& c) {
    Push(c, c.ebp);  // 00376480 push ebp
    c.ebp = c.esp;  // 00376481 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376483 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376486 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EB34u));  // 00376489 movss xmm0, dword ptr [0x0083EB34]
    c.xmm[2] = X86Xmm{};  // 00376491 xorps xmm2, xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376494 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0037649A movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003764A0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003764A6 movss [esp], xmm0
    c.xmm[1] = M128(c.esp);  // 003764AB movaps xmm1, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003764AF movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 003764B5 movss [esp+0x08], xmm2
    W32(c.esp, c.xmm[0].u[0]);  // 003764BB movss [esp], xmm0
    M128(0x95FF30u) = c.xmm[1];  // 003764C0 movaps [0x0095FF30], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 003764C7 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003764CF movss [esp+0x04], xmm1
    c.xmm[3] = M128(c.esp);  // 003764D5 movaps xmm3, [esp]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 003764D9 movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 003764DF movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003764E5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 003764EB movss [esp], xmm1
    c.xmm[0] = M128(c.esp);  // 003764F0 movaps xmm0, [esp]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 003764F4 movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 003764FA movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00376500 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 00376506 movss [esp], xmm1
    M128(0x95FF50u) = c.xmm[0];  // 0037650B movaps [0x0095FF50], xmm0
    c.xmm[0] = M128(c.esp);  // 00376512 movaps xmm0, [esp]
    M128(0x95FF40u) = c.xmm[3];  // 00376516 movaps [0x0095FF40], xmm3
    M128(0x95FF60u) = c.xmm[0];  // 0037651D movaps [0x0095FF60], xmm0
    c.esp = c.ebp;  // 00376524 mov esp, ebp
    c.ebp = Pop(c);  // 00376526 pop ebp
    return Ret(c);  // 00376527 ret
}

// StaticInit_Vec4x4_963870 (00376530)
void StaticInit_Vec4x4_963870(X86Context& c) {
    Push(c, c.ebp);  // 00376530 push ebp
    c.ebp = c.esp;  // 00376531 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376533 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376536 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 00376539 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0037653C movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00376544 movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0037654A movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00376550 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 00376556 movss [esp], xmm1
    c.xmm[2] = M128(c.esp);  // 0037655B movaps xmm2, [esp]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0037655F movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00376565 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0037656B movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00376571 movss [esp], xmm1
    M128(0x963870u) = c.xmm[2];  // 00376576 movaps [0x00963870], xmm2
    c.xmm[2] = M128(c.esp);  // 0037657D movaps xmm2, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376581 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00376587 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0037658D movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 00376593 movss [esp], xmm0
    c.xmm[1] = M128(c.esp);  // 00376598 movaps xmm1, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0037659C movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003765A2 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003765A8 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003765AE movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 003765B3 movaps xmm0, [esp]
    M128(0x963880u) = c.xmm[2];  // 003765B7 movaps [0x00963880], xmm2
    M128(0x963890u) = c.xmm[1];  // 003765BE movaps [0x00963890], xmm1
    M128(0x9638A0u) = c.xmm[0];  // 003765C5 movaps [0x009638A0], xmm0
    c.esp = c.ebp;  // 003765CC mov esp, ebp
    c.ebp = Pop(c);  // 003765CE pop ebp
    return Ret(c);  // 003765CF ret
}

// StaticInit_Vec4x4_960120 (003765D0)
void StaticInit_Vec4x4_960120(X86Context& c) {
    Push(c, c.ebp);  // 003765D0 push ebp
    c.ebp = c.esp;  // 003765D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003765D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003765D6 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 003765D9 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003765DC movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003765E2 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003765E8 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003765EE movss [esp], xmm0
    c.xmm[1] = M128(c.esp);  // 003765F3 movaps xmm1, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003765F7 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003765FD movss [esp+0x08], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00376603 movss [esp], xmm0
    M128(0x960120u) = c.xmm[1];  // 00376608 movaps [0x00960120], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 0037660F movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00376617 movss [esp+0x04], xmm1
    c.xmm[2] = M128(c.esp);  // 0037661D movaps xmm2, [esp]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00376621 movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00376627 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0037662D movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00376633 movss [esp], xmm1
    M128(0x960130u) = c.xmm[2];  // 00376638 movaps [0x00960130], xmm2
    c.xmm[2] = M128(c.esp);  // 0037663F movaps xmm2, [esp]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00376643 movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00376649 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0037664F movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 00376655 movss [esp], xmm1
    c.xmm[0] = M128(c.esp);  // 0037665A movaps xmm0, [esp]
    M128(0x960140u) = c.xmm[2];  // 0037665E movaps [0x00960140], xmm2
    M128(0x960150u) = c.xmm[0];  // 00376665 movaps [0x00960150], xmm0
    c.esp = c.ebp;  // 0037666C mov esp, ebp
    c.ebp = Pop(c);  // 0037666E pop ebp
    return Ret(c);  // 0037666F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000B0190) { decomp::exact::ClosestPointOnTriangle(ctx); }
DECOMP_FUNC(000B15C0) { decomp::exact::CM_QuadTreeLeaf(ctx); }
DECOMP_FUNC(002CAF70) { decomp::exact::CM_RayHitsTriangle(ctx); }
DECOMP_FUNC(002CB0F0) { decomp::exact::CM_GatherBoxCandidates(ctx); }
DECOMP_FUNC(002CB1A0) { decomp::exact::CM_TestBoxInBrush(ctx); }
DECOMP_FUNC(002CB420) { decomp::exact::CM_BrushPointTest(ctx); }
DECOMP_FUNC(002CB560) { decomp::exact::CM_TestInBrushes(ctx); }
DECOMP_FUNC(002CB5A0) { decomp::exact::CM_TestCapsuleInCapsule(ctx); }
DECOMP_FUNC(002CB890) { decomp::exact::CM_TraceCapsuleThroughBrush(ctx); }
DECOMP_FUNC(002CBCA0) { decomp::exact::CM_TraceBoxThroughBrush(ctx); }
DECOMP_FUNC(002CC0E0) { decomp::exact::CM_ClipSegmentToBrush(ctx); }
DECOMP_FUNC(002CC3C0) { decomp::exact::CM_QuadTreeTraceLeafs(ctx); }
DECOMP_FUNC(002CC480) { decomp::exact::CM_PointContents(ctx); }
DECOMP_FUNC(002CCC50) { decomp::exact::CM_TempBoxModel(ctx); }
DECOMP_FUNC(00376480) { decomp::exact::StaticInit_Vec4x4_95ff30(ctx); }
DECOMP_FUNC(00376530) { decomp::exact::StaticInit_Vec4x4_963870(ctx); }
DECOMP_FUNC(003765D0) { decomp::exact::StaticInit_Vec4x4_960120(ctx); }
