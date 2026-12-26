// collision / cm, agent 1 round 87: segments and points against boxes, and the GJK distance of two convex shapes
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// packed SSE: a op= b lane by lane, and shufps (the low two lanes picked from a, the high two from b)
inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }
inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// PhysBox_ClipSegmentSimd (000AD140): (ecx the box: its half size +0x10 and centre +0x20; stack the start, the end, a radius, the direction; ret 0x10) a segment against an axis aligned box grown by the radius: a quick reject on the segment's bounds, then for each axis the face the segment enters by, its crossing point and whether it lies on the face; the end point pulled back to the crossing, less the radius, on a hit; al 1 for a hit
void PhysBox_ClipSegmentSimd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000AD140 push ebp
    c.ebp = c.esp;  // 000AD141 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AD143 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 000AD146 sub esp, 0xD4
    Push(c, c.ebx);  // 000AD14C push ebx
    Push(c, c.esi);  // 000AD14D push esi
    Push(c, c.edi);  // 000AD14E push edi
    c.edx = R32(c.ecx + 0x20u);  // 000AD14F mov edx, [ecx+0x20]
    c.xmm[0] = M128(c.ecx + 0x20u);  // 000AD152 movaps xmm0, [ecx+0x20]
    c.xmm[4] = M128(c.ecx + 0x10u);  // 000AD156 movaps xmm4, [ecx+0x10]
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 000AD15A movss xmm2, dword ptr [ebp+0x10]
    c.eax = c.ecx + 0x20u;  // 000AD15F lea eax, [ecx+0x20]
    c.xmm[7] = M128(0x7CC4D0u);  // 000AD162 movaps xmm7, [0x007CC4D0]
    W32(c.esp + 0x40u, c.edx);  // 000AD169 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000AD16D mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000AD170 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000AD174 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AD177 mov eax, [eax+0x0C]
    c.ecx = c.ecx + 0x10u;  // 000AD17A add ecx, 0x10
    SubPs(c.xmm[4], c.xmm[0]);  // 000AD17D subps xmm4, xmm0
    W32(c.esp + 0x48u, c.edx);  // 000AD180 mov [esp+0x48], edx
    c.edx = R32(c.ecx);  // 000AD184 mov edx, [ecx]
    W32(c.esp + 0x4Cu, c.eax);  // 000AD186 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x4u);  // 000AD18A mov eax, [ecx+0x04]
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AD18D movaps xmm0, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 000AD192 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AD196 mov edx, [ecx+0x08]
    W32(c.esp + 0x54u, c.eax);  // 000AD199 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xCu);  // 000AD19D mov eax, [ecx+0x0C]
    c.ecx = R32(c.ebp + 0xCu);  // 000AD1A0 mov ecx, [ebp+0x0C]
    c.xmm[3] = M128(c.ecx);  // 000AD1A3 movaps xmm3, [ecx]
    W32(c.esp + 0x58u, c.edx);  // 000AD1A6 mov [esp+0x58], edx
    c.edi = R32(c.ebp + 0x8u);  // 000AD1AA mov edi, [ebp+0x08]
    c.xmm[6] = M128(c.edi);  // 000AD1AD movaps xmm6, [edi]
    W32(c.esp + 0x5Cu, c.eax);  // 000AD1B0 mov [esp+0x5C], eax
    c.xmm[5] = M128(c.esp + 0x50u);  // 000AD1B4 movaps xmm5, [esp+0x50]
    AddPs(c.xmm[5], c.xmm[0]);  // 000AD1B9 addps xmm5, xmm0
    c.xmm[1].u[0] = c.xmm[2].u[0];  // 000AD1BC movss xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000AD1C0 shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[6];  // 000AD1C4 movaps xmm0, xmm6
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 000AD1C7 maxps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[1]);  // 000AD1CA addps xmm0, xmm1
    M128(c.esp + 0x80u) = c.xmm[4];  // 000AD1CD movaps [esp+0x80], xmm4
    SubPs(c.xmm[4], c.xmm[0]);  // 000AD1D5 subps xmm4, xmm0
    c.xmm[0] = c.xmm[6];  // 000AD1D8 movaps xmm0, xmm6
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 000AD1DB minps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[1]);  // 000AD1DE subps xmm0, xmm1
    SubPs(c.xmm[0], c.xmm[5]);  // 000AD1E1 subps xmm0, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 000AD1E4 maxps xmm0, xmm4
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000AD1E7 cmpps xmm0, xmm7, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AD1EB movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 000AD1EE and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    M128(c.esp + 0x40u) = c.xmm[5];  // 000AD1F4 movaps [esp+0x40], xmm5
    if (ua != ub) goto loc_000AD75F;  // 000AD1F9 jnz 0x000AD75F
    c.xmm[4] = X86Xmm{};  // 000AD1FF xorps xmm4, xmm4
    c.eax = c.esp + 0xB0u;  // 000AD202 lea eax, [esp+0xB0]
    W32(c.esp + 0x14u, c.eax);  // 000AD209 mov [esp+0x14], eax
    c.eax = R32(c.ebp + 0x14u);  // 000AD20D mov eax, [ebp+0x14]
    c.edi = c.edi - c.eax;  // 000AD210 sub edi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 000AD212 mov [esp+0x7C], edi
    c.edi = c.esp + 0x40u;  // 000AD216 lea edi, [esp+0x40]
    c.edi = c.edi - c.eax;  // 000AD21A sub edi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 000AD21C mov [esp+0x3C], edi
    c.edx = 0u;  // 000AD220 xor edx, edx
    c.edi = c.esp + 0x50u;  // 000AD222 lea edi, [esp+0x50]
    c.edi = c.edi - c.eax;  // 000AD226 sub edi, eax
    c.xmm[7] = c.xmm[2];  // 000AD228 movaps xmm7, xmm2
    W32(c.esp + 0x18u, c.edx);  // 000AD22B mov [esp+0x18], edx
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000AD22F mulss xmm7, xmm2
    W32(c.esp + 0x1Cu, 0x1u);  // 000AD233 mov dword ptr [esp+0x1C], 0x01
    c.esi = 0x2u;  // 000AD23B mov esi, 0x02
    c.ecx = 0x4u;  // 000AD240 mov ecx, 0x04
    W32(c.esp + 0x78u, c.edi);  // 000AD245 mov [esp+0x78], edi
    // 000AD249 lea esp, [esp] (filler)
loc_000AD250:
    LoadSS(c, 0, R32(c.eax));  // 000AD250 movss xmm0, dword ptr [eax]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 000AD257 jbe 0x000AD394
        c.edi = R32(c.esp + 0x7Cu);  // 000AD25D mov edi, [esp+0x7C]
        LoadSS(c, 0, R32(c.esp + c.edx * 4 + 0x80u));  // 000AD261 movss xmm0, dword ptr [esp+edx*4+0x80]
        if (!(c.xmm[0].f[0] > F(c.edi + c.eax * 1))) goto loc_000AD4AF;  // 000AD26E jbe 0x000AD4AF
        c.edi = R32(c.ebp + 0x8u);  // 000AD274 mov edi, [ebp+0x08]
        c.ebx = R32(c.edi);  // 000AD277 mov ebx, [edi]
        W32(c.esp + 0x60u, c.ebx);  // 000AD279 mov [esp+0x60], ebx
        c.ebx = R32(c.edi + 0x4u);  // 000AD27D mov ebx, [edi+0x04]
        W32(c.esp + 0x64u, c.ebx);  // 000AD280 mov [esp+0x64], ebx
        c.ebx = R32(c.edi + 0x8u);  // 000AD284 mov ebx, [edi+0x08]
        c.edi = R32(c.edi + 0xCu);  // 000AD287 mov edi, [edi+0x0C]
        W32(c.esp + 0x68u, c.ebx);  // 000AD28A mov [esp+0x68], ebx
        W32(c.esp + 0x6Cu, c.edi);  // 000AD28E mov [esp+0x6C], edi
        c.xmm[0] = c.xmm[2];  // 000AD292 movaps xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.edx * 4 + 0x60u));  // 000AD295 addss xmm0, [esp+edx*4+0x60]
        W32(c.esp + c.edx * 4 + 0x60u, c.xmm[0].u[0]);  // 000AD29B movss [esp+edx*4+0x60], xmm0
        LoadSS(c, 0, R32(c.esp + c.edx * 4 + 0x80u));  // 000AD2A1 movss xmm0, dword ptr [esp+edx*4+0x80]
        if (c.xmm[0].f[0] > F(c.esp + c.edx * 4 + 0x60u)) {  // 000AD2AF jbe 0x000AD366
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.edx * 4 + 0x60u);  // 000AD2B5 subss xmm0, [esp+edx*4+0x60]
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.eax);  // 000AD2BB divss xmm0, [eax]
            c.edi = R32(c.ebp + 0x14u);  // 000AD2BF mov edi, [ebp+0x14]
            c.xmm[1] = M128(c.edi);  // 000AD2C2 movaps xmm1, [edi]
            c.edi = c.esp + c.ecx * 1 + 0x20u;  // 000AD2C5 lea edi, [esp+ecx*1+0x20]
            ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AD2C9 shufps xmm0, xmm0, 0x00
            MulPs(c.xmm[1], c.xmm[0]);  // 000AD2CD mulps xmm1, xmm0
            c.xmm[0] = M128(c.esp + 0x60u);  // 000AD2D0 movaps xmm0, [esp+0x60]
            AddPs(c.xmm[0], c.xmm[1]);  // 000AD2D5 addps xmm0, xmm1
            M128(c.esp + 0x20u) = c.xmm[0];  // 000AD2D8 movaps [esp+0x20], xmm0
            LoadSS(c, 0, R32(c.edi));  // 000AD2DD movss xmm0, dword ptr [edi]
            if (!(c.xmm[0].f[0] >= F(c.esp + c.ecx * 1 + 0x80u))) goto loc_000AD458;  // 000AD2E9 jb 0x000AD458
            LoadSS(c, 0, R32(c.esp + c.ecx * 1 + 0x40u));  // 000AD2EF movss xmm0, dword ptr [esp+ecx*1+0x40]
            if (!(c.xmm[0].f[0] >= F(c.edi))) goto loc_000AD458;  // 000AD2F8 jb 0x000AD458
            LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x20u));  // 000AD2FE movss xmm0, dword ptr [esp+esi*4+0x20]
            if (!(c.xmm[0].f[0] >= F(c.esp + c.esi * 4 + 0x80u))) goto loc_000AD458;  // 000AD30C jb 0x000AD458
            LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x40u));  // 000AD312 movss xmm0, dword ptr [esp+esi*4+0x40]
            if (!(c.xmm[0].f[0] >= F(c.esp + c.esi * 4 + 0x20u))) goto loc_000AD458;  // 000AD31D jb 0x000AD458
            c.eax = R32(c.ebp + 0xCu);  // 000AD323 mov eax, [ebp+0x0C]
            c.edi = R32(c.esp + 0x20u);  // 000AD326 mov edi, [esp+0x20]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x7CC6E8u));  // 000AD32A addss xmm2, [0x007CC6E8]
            c.ecx = c.eax;  // 000AD332 mov ecx, eax
            W32(c.ecx, c.edi);  // 000AD334 mov [ecx], edi
            c.edi = R32(c.esp + 0x24u);  // 000AD336 mov edi, [esp+0x24]
            W32(c.ecx + 0x4u, c.edi);  // 000AD33A mov [ecx+0x04], edi
            c.edi = R32(c.esp + 0x28u);  // 000AD33D mov edi, [esp+0x28]
            W32(c.ecx + 0x8u, c.edi);  // 000AD341 mov [ecx+0x08], edi
            c.edi = R32(c.esp + 0x2Cu);  // 000AD344 mov edi, [esp+0x2C]
            W32(c.ecx + 0xCu, c.edi);  // 000AD348 mov [ecx+0x0C], edi
            LoadSS(c, 0, R32(c.eax + c.edx * 4));  // 000AD34B movss xmm0, dword ptr [eax+edx*4]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000AD350 subss xmm0, xmm2
            W32(c.eax + c.edx * 4, c.xmm[0].u[0]);  // 000AD354 movss [eax+edx*4], xmm0
            LoadSS(c, 0, R32(0x83EB34u));  // 000AD359 movss xmm0, dword ptr [0x0083EB34]
            goto loc_000AD6E5;  // 000AD361 jmp 0x000AD6E5
        }
        c.ecx = R32(c.esp + c.edx * 4 + 0x80u);  // 000AD366 mov ecx, [esp+edx*4+0x80]
        W32(c.esp + c.edx * 4 + 0x60u, c.ecx);  // 000AD36D mov [esp+edx*4+0x60], ecx
        c.ecx = R32(c.esp + 0x14u);  // 000AD371 mov ecx, [esp+0x14]
        c.ebx = R32(c.esp + 0x60u);  // 000AD375 mov ebx, [esp+0x60]
        c.edi = c.ecx;  // 000AD379 mov edi, ecx
        W32(c.edi, c.ebx);  // 000AD37B mov [edi], ebx
        c.ebx = R32(c.esp + 0x64u);  // 000AD37D mov ebx, [esp+0x64]
        W32(c.edi + 0x4u, c.ebx);  // 000AD381 mov [edi+0x04], ebx
        c.ebx = R32(c.esp + 0x68u);  // 000AD384 mov ebx, [esp+0x68]
        W32(c.edi + 0x8u, c.ebx);  // 000AD388 mov [edi+0x08], ebx
        c.ebx = R32(c.esp + 0x6Cu);  // 000AD38B mov ebx, [esp+0x6C]
        goto loc_000AD49C;  // 000AD38F jmp 0x000AD49C
    }
    if (!(c.xmm[4].f[0] > F(c.eax))) goto loc_000AD4AF;  // 000AD397 jbe 0x000AD4AF
    c.edi = R32(c.esp + 0x7Cu);  // 000AD39D mov edi, [esp+0x7C]
    LoadSS(c, 0, R32(c.edi + c.eax * 1));  // 000AD3A1 movss xmm0, dword ptr [edi+eax*1]
    c.edi = R32(c.esp + 0x3Cu);  // 000AD3A6 mov edi, [esp+0x3C]
    if (!(c.xmm[0].f[0] > F(c.edi + c.eax * 1))) goto loc_000AD4AF;  // 000AD3AE jbe 0x000AD4AF
    c.edi = R32(c.ebp + 0x8u);  // 000AD3B4 mov edi, [ebp+0x08]
    c.ebx = R32(c.edi);  // 000AD3B7 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 000AD3B9 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000AD3BD mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 000AD3C0 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000AD3C4 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000AD3C7 mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 000AD3CA mov [esp+0x5C], edi
    c.edi = R32(c.esp + 0x78u);  // 000AD3CE mov edi, [esp+0x78]
    W32(c.esp + 0x58u, c.ebx);  // 000AD3D2 mov [esp+0x58], ebx
    LoadSS(c, 0, R32(c.edi + c.eax * 1));  // 000AD3D6 movss xmm0, dword ptr [edi+eax*1]
    c.ebx = R32(c.esp + 0x3Cu);  // 000AD3DB mov ebx, [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000AD3DF subss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = F(c.ebx + c.eax * 1);
    W32(c.edi + c.eax * 1, c.xmm[0].u[0]);  // 000AD3E7 movss [edi+eax*1], xmm0
    if (!(fa > fb)) goto loc_000AD478;  // 000AD3EC jbe 0x000AD478
    LoadSS(c, 0, R32(c.ebx + c.eax * 1));  // 000AD3F2 movss xmm0, dword ptr [ebx+eax*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + c.eax * 1);  // 000AD3F7 subss xmm0, [edi+eax*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.eax);  // 000AD3FC divss xmm0, [eax]
    c.edi = R32(c.ebp + 0x14u);  // 000AD400 mov edi, [ebp+0x14]
    c.xmm[1] = M128(c.edi);  // 000AD403 movaps xmm1, [edi]
    c.edi = c.esp + c.ecx * 1 + 0x20u;  // 000AD406 lea edi, [esp+ecx*1+0x20]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AD40A shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000AD40E mulps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x50u);  // 000AD411 movaps xmm0, [esp+0x50]
    AddPs(c.xmm[0], c.xmm[1]);  // 000AD416 addps xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AD419 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.edi));  // 000AD41E movss xmm0, dword ptr [edi]
    if (!(c.xmm[0].f[0] >= F(c.esp + c.ecx * 1 + 0x80u))) goto loc_000AD458;  // 000AD42A jb 0x000AD458
    LoadSS(c, 0, R32(c.esp + c.ecx * 1 + 0x40u));  // 000AD42C movss xmm0, dword ptr [esp+ecx*1+0x40]
    if (!(c.xmm[0].f[0] >= F(c.edi))) goto loc_000AD458;  // 000AD435 jb 0x000AD458
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x20u));  // 000AD437 movss xmm0, dword ptr [esp+esi*4+0x20]
    if (!(c.xmm[0].f[0] >= F(c.esp + c.esi * 4 + 0x80u))) goto loc_000AD458;  // 000AD445 jb 0x000AD458
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x40u));  // 000AD447 movss xmm0, dword ptr [esp+esi*4+0x40]
    if (c.xmm[0].f[0] >= F(c.esp + c.esi * 4 + 0x20u)) goto loc_000AD6AB;  // 000AD452 jnb 0x000AD6AB
loc_000AD458:
    c.ecx = R32(c.esp + 0x14u);  // 000AD458 mov ecx, [esp+0x14]
    c.ebx = R32(c.esp + 0x20u);  // 000AD45C mov ebx, [esp+0x20]
    c.edi = c.ecx;  // 000AD460 mov edi, ecx
    W32(c.edi, c.ebx);  // 000AD462 mov [edi], ebx
    c.ebx = R32(c.esp + 0x24u);  // 000AD464 mov ebx, [esp+0x24]
    W32(c.edi + 0x4u, c.ebx);  // 000AD468 mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 000AD46B mov ebx, [esp+0x28]
    W32(c.edi + 0x8u, c.ebx);  // 000AD46F mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 000AD472 mov ebx, [esp+0x2C]
    goto loc_000AD49C;  // 000AD476 jmp 0x000AD49C
loc_000AD478:
    c.ecx = R32(c.ebx + c.eax * 1);  // 000AD478 mov ecx, [ebx+eax*1]
    W32(c.edi + c.eax * 1, c.ecx);  // 000AD47B mov [edi+eax*1], ecx
    c.ecx = R32(c.esp + 0x14u);  // 000AD47E mov ecx, [esp+0x14]
    c.ebx = R32(c.esp + 0x50u);  // 000AD482 mov ebx, [esp+0x50]
    c.edi = c.ecx;  // 000AD486 mov edi, ecx
    W32(c.edi, c.ebx);  // 000AD488 mov [edi], ebx
    c.ebx = R32(c.esp + 0x54u);  // 000AD48A mov ebx, [esp+0x54]
    W32(c.edi + 0x4u, c.ebx);  // 000AD48E mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x58u);  // 000AD491 mov ebx, [esp+0x58]
    W32(c.edi + 0x8u, c.ebx);  // 000AD495 mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 000AD498 mov ebx, [esp+0x5C]
loc_000AD49C:
    W32(c.edi + 0xCu, c.ebx);  // 000AD49C mov [edi+0x0C], ebx
    c.ebx = R32(c.esp + 0x18u);  // 000AD49F mov ebx, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 000AD4A3 inc ebx
    c.ecx = c.ecx + 0x10u;  // 000AD4A4 add ecx, 0x10
    W32(c.esp + 0x18u, c.ebx);  // 000AD4A7 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.ecx);  // 000AD4AB mov [esp+0x14], ecx
loc_000AD4AF:
    W32(c.esp + 0x1Cu, c.esi);  // 000AD4AF mov [esp+0x1C], esi
    c.ecx = c.esi * 4;  // 000AD4B3 lea ecx, [esi*4]
    c.esi = c.edx;  // 000AD4BA mov esi, edx
    c.edx = c.edx + 1u;  // 000AD4BC inc edx
    c.eax = c.eax + 0x4u;  // 000AD4BD add eax, 0x04
    if (int32_t(c.edx) < int32_t(0x3u)) goto loc_000AD250;  // 000AD4C3 jl 0x000AD250
    c.edx = R32(c.esp + 0x18u);  // 000AD4C9 mov edx, [esp+0x18]
    if (c.edx == 0) goto loc_000AD75F;  // 000AD4CF jz 0x000AD75F
    c.xmm[5] = c.xmm[6];  // 000AD4D5 movaps xmm5, xmm6
    SubPs(c.xmm[5], c.xmm[3]);  // 000AD4D8 subps xmm5, xmm3
    c.xmm[0] = c.xmm[5];  // 000AD4DB movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[5]);  // 000AD4DE mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 000AD4E1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000AD4E4 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AD4E7 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000AD4EB shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AD4EF addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AD4F3 addss xmm0, xmm1
    M128(c.esp + 0x60u) = c.xmm[0];  // 000AD4F7 movaps [esp+0x60], xmm0
    x87_push(c, double(F(c.esp + 0x60u)));  // 000AD4FC fld [esp+0x60]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000AD500 fsqrt
    FstpF(c, c.esp + 0x1Cu);  // 000AD502 fstp [esp+0x1C]
    c.eax = R32(c.esp + 0x1Cu);  // 000AD506 mov eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 000AD50A mov [esp+0x14], eax
    c.eax = 0u;  // 000AD50E xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_000AD654;  // 000AD512 jle 0x000AD654
    c.ecx = c.esp + 0xB0u;  // 000AD518 lea ecx, [esp+0xB0]
loc_000AD520:
    ua = c.eax;
    c.xmm[0] = M128(c.ecx);  // 000AD522 movaps xmm0, [ecx]
    c.xmm[1] = M128(c.esp + 0x80u);  // 000AD525 movaps xmm1, [esp+0x80]
    c.xmm[2] = M128(c.esp + 0x40u);  // 000AD52D movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000AD532 maxps xmm1, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 000AD535 minps xmm2, xmm1
    M128(c.ecx) = c.xmm[2];  // 000AD538 movaps [ecx], xmm2
    if (ua != 0) {  // 000AD53B jz 0x000AD57C
        c.xmm[0] = M128(c.esp + 0x50u);  // 000AD53D movaps xmm0, [esp+0x50]
        SubPs(c.xmm[0], c.xmm[2]);  // 000AD542 subps xmm0, xmm2
        MulPs(c.xmm[0], c.xmm[0]);  // 000AD545 mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 000AD548 movaps xmm1, xmm0
        c.xmm[3] = c.xmm[0];  // 000AD54B movaps xmm3, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AD54E shufps xmm1, xmm0, 0xAA
        ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000AD552 shufps xmm3, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AD556 addss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AD55A addss xmm0, xmm1
        M128(c.esp + 0x90u) = c.xmm[0];  // 000AD55E movaps [esp+0x90], xmm0
        LoadSS(c, 0, R32(0x83EFFCu));  // 000AD566 movss xmm0, dword ptr [0x0083EFFC]
        if (c.xmm[0].f[0] > F(c.esp + 0x90u)) goto loc_000AD648;  // 000AD576 jnbe 0x000AD648
    }
    c.xmm[1] = c.xmm[6];  // 000AD57C movaps xmm1, xmm6
    SubPs(c.xmm[1], c.xmm[2]);  // 000AD57F subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000AD582 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000AD585 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000AD588 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000AD58B movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000AD58E shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000AD592 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AD596 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AD59A addss xmm0, xmm2
    M128(c.esp + 0xA0u) = c.xmm[0];  // 000AD59E movaps [esp+0xA0], xmm0
    LoadSS(c, 2, R32(c.esp + 0xA0u));  // 000AD5A6 movss xmm2, dword ptr [esp+0xA0]
    if (!(c.xmm[2].f[0] > c.xmm[7].f[0])) goto loc_000AD62B;  // 000AD5B2 jbe 0x000AD62B
    c.xmm[0] = c.xmm[5];  // 000AD5B4 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 000AD5B7 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000AD5BA movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 000AD5BD movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AD5C0 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000AD5C4 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AD5C8 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AD5CC addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AD5D0 movaps [esp+0x20], xmm0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 000AD5D5 movss xmm1, dword ptr [esp+0x20]
    if (!(c.xmm[1].f[0] > c.xmm[4].f[0])) goto loc_000AD62B;  // 000AD5DE jbe 0x000AD62B
    c.xmm[0] = c.xmm[7];  // 000AD5E0 movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000AD5E3 subss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 000AD5E7 mulss xmm0, [esp+0x60]
    c.xmm[2] = c.xmm[1];  // 000AD5ED movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000AD5F0 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AD5F4 addss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 000AD5FB movss [esp+0x78], xmm0
    if (!(fa >= fb)) goto loc_000AD62B;  // 000AD601 jb 0x000AD62B
    x87_push(c, double(F(c.esp + 0x78u)));  // 000AD603 fld [esp+0x78]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000AD607 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000AD609 fsubr [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000AD60D fdiv [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000AD611 fst [esp+0x3C]
    x87_push(c, double(F(c.esp + 0x14u)));  // 000AD615 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000AD619 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000AD61B fstp st0
    if (!(da > db)) goto loc_000AD62B;  // 000AD61D jbe 0x000AD62B
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000AD61F movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000AD625 movss [esp+0x14], xmm0
loc_000AD62B:
    c.esi = c.ecx;  // 000AD62B mov esi, ecx
    c.edi = R32(c.esi);  // 000AD62D mov edi, [esi]
    W32(c.esp + 0x50u, c.edi);  // 000AD62F mov [esp+0x50], edi
    c.edi = R32(c.esi + 0x4u);  // 000AD633 mov edi, [esi+0x04]
    W32(c.esp + 0x54u, c.edi);  // 000AD636 mov [esp+0x54], edi
    c.edi = R32(c.esi + 0x8u);  // 000AD63A mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000AD63D mov esi, [esi+0x0C]
    W32(c.esp + 0x58u, c.edi);  // 000AD640 mov [esp+0x58], edi
    W32(c.esp + 0x5Cu, c.esi);  // 000AD644 mov [esp+0x5C], esi
loc_000AD648:
    c.eax = c.eax + 1u;  // 000AD648 inc eax
    c.ecx = c.ecx + 0x10u;  // 000AD649 add ecx, 0x10
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_000AD520;  // 000AD64E jl 0x000AD520
loc_000AD654:
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000AD654 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000AD65A movss xmm0, dword ptr [esp+0x14]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000AD75F;  // 000AD663 jbe 0x000AD75F
    fa = c.xmm[4].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.ebp + 0x8u);  // 000AD66C mov eax, [ebp+0x08]
    if (!(fa > fb)) goto loc_000AD706;  // 000AD66F jbe 0x000AD706
    c.ecx = R32(c.eax);  // 000AD675 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000AD677 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 000AD67A mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AD67E mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 000AD681 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 000AD685 mov edx, [eax+0x0C]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000AD688 movss xmm0, xmm0
    W32(c.esp + 0x48u, c.ecx);  // 000AD68C mov [esp+0x48], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 000AD690 mov ecx, [ebp+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 000AD693 mov [esp+0x4C], edx
    c.xmm[1] = M128(c.esp + 0x40u);  // 000AD697 movaps xmm1, [esp+0x40]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AD69C shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[5]);  // 000AD6A0 mulps xmm0, xmm5
    AddPs(c.xmm[1], c.xmm[0]);  // 000AD6A3 addps xmm1, xmm0
    M128(c.ecx) = c.xmm[1];  // 000AD6A6 movups [ecx], xmm1
    goto loc_000AD721;  // 000AD6A9 jmp 0x000AD721
loc_000AD6AB:
    c.eax = R32(c.ebp + 0xCu);  // 000AD6AB mov eax, [ebp+0x0C]
    c.edi = R32(c.esp + 0x20u);  // 000AD6AE mov edi, [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x7CC6E8u));  // 000AD6B2 addss xmm2, [0x007CC6E8]
    LoadSS(c, 0, R32(0x83EB20u));  // 000AD6BA movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.eax;  // 000AD6C2 mov ecx, eax
    W32(c.ecx, c.edi);  // 000AD6C4 mov [ecx], edi
    c.edi = R32(c.esp + 0x24u);  // 000AD6C6 mov edi, [esp+0x24]
    W32(c.ecx + 0x4u, c.edi);  // 000AD6CA mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x28u);  // 000AD6CD mov edi, [esp+0x28]
    W32(c.ecx + 0x8u, c.edi);  // 000AD6D1 mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x2Cu);  // 000AD6D4 mov edi, [esp+0x2C]
    W32(c.ecx + 0xCu, c.edi);  // 000AD6D8 mov [ecx+0x0C], edi
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + c.edx * 4));  // 000AD6DB addss xmm2, [eax+edx*4]
    W32(c.eax + c.edx * 4, c.xmm[2].u[0]);  // 000AD6E0 movss [eax+edx*4], xmm2
loc_000AD6E5:
    W32(c.eax + c.edx * 4 + 0x10u, c.xmm[0].u[0]);  // 000AD6E5 movss [eax+edx*4+0x10], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 000AD6EB mov edx, [esp+0x1C]
    W32(c.eax + c.esi * 4 + 0x10u, c.xmm[4].u[0]);  // 000AD6EF movss [eax+esi*4+0x10], xmm4
    W32(c.eax + c.edx * 4 + 0x10u, c.xmm[4].u[0]);  // 000AD6F5 movss [eax+edx*4+0x10], xmm4
    SetLow8(c.eax, 0x1u);  // 000AD6FB mov al, 0x01
    c.edi = Pop(c);  // 000AD6FD pop edi
    c.esi = Pop(c);  // 000AD6FE pop esi
    c.ebx = Pop(c);  // 000AD6FF pop ebx
    c.esp = c.ebp;  // 000AD700 mov esp, ebp
    c.ebp = Pop(c);  // 000AD702 pop ebp
    return Ret(c, 0x10);  // 000AD703 ret 0x10
loc_000AD706:
    c.esi = R32(c.eax);  // 000AD706 mov esi, [eax]
    c.ecx = R32(c.ebp + 0xCu);  // 000AD708 mov ecx, [ebp+0x0C]
    c.edx = c.ecx;  // 000AD70B mov edx, ecx
    W32(c.edx, c.esi);  // 000AD70D mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 000AD70F mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000AD712 mov [edx+0x04], esi
    c.esi = R32(c.eax + 0x8u);  // 000AD715 mov esi, [eax+0x08]
    W32(c.edx + 0x8u, c.esi);  // 000AD718 mov [edx+0x08], esi
    c.eax = R32(c.eax + 0xCu);  // 000AD71B mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000AD71E mov [edx+0x0C], eax
loc_000AD721:
    c.xmm[1] = M128(0x7CC470u);  // 000AD721 movaps xmm1, [0x007CC470]
    c.edx = R32(c.ebp + 0x14u);  // 000AD728 mov edx, [ebp+0x14]
    c.xmm[0] = M128(c.edx);  // 000AD72B movaps xmm0, [edx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000AD72E xorps xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 000AD731 movaps [esp+0x40], xmm1
    c.eax = R32(c.esp + 0x40u);  // 000AD736 mov eax, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 000AD73A mov edx, [esp+0x44]
    c.ecx = c.ecx + 0x10u;  // 000AD73E add ecx, 0x10
    W32(c.ecx, c.eax);  // 000AD741 mov [ecx], eax
    c.eax = R32(c.esp + 0x48u);  // 000AD743 mov eax, [esp+0x48]
    W32(c.ecx + 0x4u, c.edx);  // 000AD747 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000AD74A mov edx, [esp+0x4C]
    W32(c.ecx + 0x8u, c.eax);  // 000AD74E mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 000AD751 mov [ecx+0x0C], edx
    SetLow8(c.eax, 0x1u);  // 000AD754 mov al, 0x01
    c.edi = Pop(c);  // 000AD756 pop edi
    c.esi = Pop(c);  // 000AD757 pop esi
    c.ebx = Pop(c);  // 000AD758 pop ebx
    c.esp = c.ebp;  // 000AD759 mov esp, ebp
    c.ebp = Pop(c);  // 000AD75B pop ebp
    return Ret(c, 0x10);  // 000AD75C ret 0x10
loc_000AD75F:
    c.edi = Pop(c);  // 000AD75F pop edi
    c.esi = Pop(c);  // 000AD760 pop esi
    SetLow8(c.eax, 0u);  // 000AD761 xor al, al
    c.ebx = Pop(c);  // 000AD763 pop ebx
    c.esp = c.ebp;  // 000AD764 mov esp, ebp
    c.ebp = Pop(c);  // 000AD766 pop ebp
    return Ret(c, 0x10);  // 000AD767 ret 0x10
}

// PhysShape_SupportSimd (000AE970): (ecx the box: half size +0x10, centre +0x20; stack a point, a radius, where to write the result; ret 0x10) the point against the box grown by the radius: outside, the axis that separates them written as the normal and al 0; inside, the nearest point of the box or the face with the least way out, its normal and distance
void PhysShape_SupportSimd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000AE970 push ebp
    c.ebp = c.esp;  // 000AE971 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AE973 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000AE976 sub esp, 0x34
    c.edx = R32(c.ebp + 0x10u);  // 000AE979 mov edx, [ebp+0x10]
    Push(c, c.ebx);  // 000AE97C push ebx
    Push(c, c.esi);  // 000AE97D push esi
    c.esi = R32(c.ebp + 0x8u);  // 000AE97E mov esi, [ebp+0x08]
    Push(c, c.edi);  // 000AE981 push edi
    c.eax = c.esi;  // 000AE982 mov eax, esi
    c.ebx = R32(c.eax);  // 000AE984 mov ebx, [eax]
    c.edi = c.edx;  // 000AE986 mov edi, edx
    W32(c.edi, c.ebx);  // 000AE988 mov [edi], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000AE98A mov ebx, [eax+0x04]
    W32(c.edi + 0x4u, c.ebx);  // 000AE98D mov [edi+0x04], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000AE990 mov ebx, [eax+0x08]
    W32(c.edi + 0x8u, c.ebx);  // 000AE993 mov [edi+0x08], ebx
    c.eax = R32(c.eax + 0xCu);  // 000AE996 mov eax, [eax+0x0C]
    W32(c.edi + 0xCu, c.eax);  // 000AE999 mov [edi+0x0C], eax
    c.edi = R32(c.ecx + 0x20u);  // 000AE99C mov edi, [ecx+0x20]
    c.xmm[0] = M128(c.ecx + 0x20u);  // 000AE99F movaps xmm0, [ecx+0x20]
    c.xmm[2] = M128(c.ecx + 0x10u);  // 000AE9A3 movaps xmm2, [ecx+0x10]
    c.eax = c.ecx + 0x20u;  // 000AE9A7 lea eax, [ecx+0x20]
    W32(c.esp + 0x20u, c.edi);  // 000AE9AA mov [esp+0x20], edi
    c.edi = R32(c.eax + 0x4u);  // 000AE9AE mov edi, [eax+0x04]
    LoadSS(c, 6, R32(c.ebp + 0xCu));  // 000AE9B1 movss xmm6, dword ptr [ebp+0x0C]
    c.ecx = c.ecx + 0x10u;  // 000AE9B6 add ecx, 0x10
    W32(c.esp + 0x24u, c.edi);  // 000AE9B9 mov [esp+0x24], edi
    c.edi = R32(c.eax + 0x8u);  // 000AE9BD mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AE9C0 mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000AE9C3 mov [esp+0x2C], eax
    c.eax = R32(c.ecx);  // 000AE9C7 mov eax, [ecx]
    W32(c.esp + 0x10u, c.eax);  // 000AE9C9 mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x4u);  // 000AE9CD mov eax, [ecx+0x04]
    W32(c.esp + 0x14u, c.eax);  // 000AE9D0 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0x8u);  // 000AE9D4 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AE9D7 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 000AE9DA mov [esp+0x18], eax
    SubPs(c.xmm[2], c.xmm[0]);  // 000AE9DE subps xmm2, xmm0
    W32(c.esp + 0x1Cu, c.ecx);  // 000AE9E1 mov [esp+0x1C], ecx
    c.xmm[1] = M128(c.esp + 0x10u);  // 000AE9E5 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 000AE9EA mov [esp+0x28], edi
    c.xmm[0] = M128(c.esp + 0x20u);  // 000AE9EE movaps xmm0, [esp+0x20]
    c.eax = c.esi;  // 000AE9F3 mov eax, esi
    c.ecx = R32(c.eax);  // 000AE9F5 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 000AE9F7 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AE9FB mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 000AE9FE mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AEA02 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AEA05 mov eax, [eax+0x0C]
    AddPs(c.xmm[1], c.xmm[0]);  // 000AEA08 addps xmm1, xmm0
    W32(c.esp + 0x28u, c.ecx);  // 000AEA0B mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 000AEA0F mov [esp+0x2C], eax
    c.xmm[0] = M128(c.esp + 0x20u);  // 000AEA13 movaps xmm0, [esp+0x20]
    c.xmm[5].u[0] = c.xmm[6].u[0];  // 000AEA18 movss xmm5, xmm6
    ShufPs(c.xmm[5], c.xmm[5], 0x00u);  // 000AEA1C shufps xmm5, xmm5, 0x00
    AddPs(c.xmm[0], c.xmm[5]);  // 000AEA20 addps xmm0, xmm5
    SubPs(c.xmm[0], c.xmm[2]);  // 000AEA23 subps xmm0, xmm2
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AEA26 movaps [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 000AEA2B xorps xmm0, xmm0
    if (c.xmm[0].f[0] >= F(c.esp + 0x20u)) {  // 000AEA33 jb 0x000AEA4F
        c.xmm[0] = M128(0x7CC510u);  // 000AEA35 movaps xmm0, [0x007CC510]
        c.xmm[1] = c.xmm[0];  // 000AEA3C movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AEA3F shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(0x7CC520u);  // 000AEA43 movaps xmm0, [0x007CC520]
        goto loc_000AEAF5;  // 000AEA4A jmp 0x000AEAF5
    }
    if (c.xmm[0].f[0] >= F(c.esp + 0x24u)) {  // 000AEA54 jb 0x000AEA70
        c.xmm[0] = M128(0x7CC510u);  // 000AEA56 movaps xmm0, [0x007CC510]
        c.xmm[1] = c.xmm[0];  // 000AEA5D movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AEA60 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(0x7CC530u);  // 000AEA64 movaps xmm0, [0x007CC530]
        goto loc_000AEAF5;  // 000AEA6B jmp 0x000AEAF5
    }
    if (c.xmm[0].f[0] >= F(c.esp + 0x28u)) {  // 000AEA75 jb 0x000AEA80
        c.xmm[0] = M128(0x7CC510u);  // 000AEA77 movaps xmm0, [0x007CC510]
        goto loc_000AEAE7;  // 000AEA7E jmp 0x000AEAE7
    }
    c.xmm[3] = M128(c.esi);  // 000AEA80 movaps xmm3, [esi]
    c.xmm[4] = c.xmm[3];  // 000AEA83 movaps xmm4, xmm3
    SubPs(c.xmm[4], c.xmm[5]);  // 000AEA86 subps xmm4, xmm5
    SubPs(c.xmm[4], c.xmm[1]);  // 000AEA89 subps xmm4, xmm1
    M128(c.esp + 0x20u) = c.xmm[4];  // 000AEA8C movaps [esp+0x20], xmm4
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 000AEA91 movss xmm4, dword ptr [esp+0x20]
    if (c.xmm[4].f[0] >= c.xmm[0].f[0]) {  // 000AEA9A jb 0x000AEAB3
        c.xmm[0] = M128(0x7CC500u);  // 000AEA9C movaps xmm0, [0x007CC500]
        c.xmm[1] = c.xmm[0];  // 000AEAA3 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AEAA6 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(0x7CC520u);  // 000AEAAA movaps xmm0, [0x007CC520]
        goto loc_000AEAF5;  // 000AEAB1 jmp 0x000AEAF5
    }
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 000AEAB3 movss xmm4, dword ptr [esp+0x24]
    if (c.xmm[4].f[0] >= c.xmm[0].f[0]) {  // 000AEABC jb 0x000AEAD5
        c.xmm[0] = M128(0x7CC500u);  // 000AEABE movaps xmm0, [0x007CC500]
        c.xmm[1] = c.xmm[0];  // 000AEAC5 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AEAC8 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(0x7CC530u);  // 000AEACC movaps xmm0, [0x007CC530]
        goto loc_000AEAF5;  // 000AEAD3 jmp 0x000AEAF5
    }
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 000AEAD5 movss xmm4, dword ptr [esp+0x28]
    if (!(c.xmm[4].f[0] >= c.xmm[0].f[0])) goto loc_000AEB26;  // 000AEADE jb 0x000AEB26
    c.xmm[0] = M128(0x7CC500u);  // 000AEAE0 movaps xmm0, [0x007CC500]
loc_000AEAE7:
    c.xmm[1] = c.xmm[0];  // 000AEAE7 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AEAEA shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(0x7CC540u);  // 000AEAEE movaps xmm0, [0x007CC540]
loc_000AEAF5:
    c.edx = c.edx + 0x10u;  // 000AEAF5 add edx, 0x10
    MulPs(c.xmm[0], c.xmm[1]);  // 000AEAF8 mulps xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AEAFB movaps [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 000AEB00 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 000AEB04 mov eax, [esp+0x24]
    W32(c.edx, c.ecx);  // 000AEB08 mov [edx], ecx
    c.ecx = R32(c.esp + 0x28u);  // 000AEB0A mov ecx, [esp+0x28]
    W32(c.edx + 0x4u, c.eax);  // 000AEB0E mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000AEB11 mov eax, [esp+0x2C]
    W32(c.edx + 0x8u, c.ecx);  // 000AEB15 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.eax);  // 000AEB18 mov [edx+0x0C], eax
    SetLow8(c.eax, 0u);  // 000AEB1B xor al, al
    c.edi = Pop(c);  // 000AEB1D pop edi
    c.esi = Pop(c);  // 000AEB1E pop esi
    c.ebx = Pop(c);  // 000AEB1F pop ebx
    c.esp = c.ebp;  // 000AEB20 mov esp, ebp
    c.ebp = Pop(c);  // 000AEB22 pop ebp
    return Ret(c, 0x10);  // 000AEB23 ret 0x10
loc_000AEB26:
    LoadSS(c, 5, R32(0x83EB20u));  // 000AEB26 movss xmm5, dword ptr [0x0083EB20]
    c.ecx = c.esi;  // 000AEB2E mov ecx, esi
    c.eax = R32(c.ecx);  // 000AEB30 mov eax, [ecx]
    W32(c.esp + 0x10u, c.eax);  // 000AEB32 mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x4u);  // 000AEB36 mov eax, [ecx+0x04]
    W32(c.esp + 0x14u, c.eax);  // 000AEB39 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0x8u);  // 000AEB3D mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AEB40 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000AEB43 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000AEB49 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000AEB4F movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000AEB55 movss [esp+0x20], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000AEB5B movaps xmm0, [esp+0x20]
    W32(c.esp + 0x1Cu, c.ecx);  // 000AEB60 mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.eax);  // 000AEB64 mov [esp+0x18], eax
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AEB68 movaps [esp+0x20], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 000AEB6D movaps xmm0, [esp+0x10]
    c.xmm[4] = c.xmm[2];  // 000AEB72 movaps xmm4, xmm2
    { c.xmm[4].u[0] = sse_cmp(c.xmm[4].f[0], c.xmm[0].f[0], 2); }  // 000AEB75 cmpss xmm4, xmm0, 0x02
    M128(c.esp + 0x30u) = c.xmm[0];  // 000AEB7A movaps [esp+0x30], xmm0
    W32(c.esp + 0x30u, c.xmm[4].u[0]);  // 000AEB7F movss [esp+0x30], xmm4
    c.xmm[4] = M128(c.esp + 0x30u);  // 000AEB85 movaps xmm4, [esp+0x30]
    { c.ecx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 000AEB8A movmskps ecx, xmm4
    LoadSS(c, 4, R32(0x83EB34u));  // 000AEB8D movss xmm4, dword ptr [0x0083EB34]
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 000AEB95 xor cl, 0xFF
    c.eax = 0u;  // 000AEB98 xor eax, eax
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 000AEB9D jz 0x000AEBAA
        c.xmm[7] = c.xmm[2];  // 000AEB9F movaps xmm7, xmm2
        W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 000AEBA2 movss [esp+0x20], xmm4
        goto loc_000AEBD6;  // 000AEBA8 jmp 0x000AEBD6
    }
    c.xmm[7] = c.xmm[0];  // 000AEBAA movaps xmm7, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 000AEBAD movaps [esp+0x30], xmm1
    { c.xmm[7].u[0] = sse_cmp(c.xmm[7].f[0], c.xmm[1].f[0], 2); }  // 000AEBB2 cmpss xmm7, xmm1, 0x02
    W32(c.esp + 0x30u, c.xmm[7].u[0]);  // 000AEBB7 movss [esp+0x30], xmm7
    c.xmm[7] = M128(c.esp + 0x30u);  // 000AEBBD movaps xmm7, [esp+0x30]
    { c.ecx = (uint32_t)((c.xmm[7].u[0] >> 31) | (c.xmm[7].u[1] >> 31) << 1 | (c.xmm[7].u[2] >> 31) << 2 | (c.xmm[7].u[3] >> 31) << 3); }  // 000AEBC2 movmskps ecx, xmm7
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 000AEBC5 xor cl, 0xFF
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_000AEBEB;  // 000AEBCB jz 0x000AEBEB
    c.xmm[7] = c.xmm[1];  // 000AEBCD movaps xmm7, xmm1
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 000AEBD0 movss [esp+0x20], xmm5
loc_000AEBD6:
    ShufPs(c.xmm[7], c.xmm[0], 0x50u);  // 000AEBD6 shufps xmm7, xmm0, 0x50
    ShufPs(c.xmm[7], c.xmm[0], 0xE8u);  // 000AEBDA shufps xmm7, xmm0, 0xE8
    c.xmm[0] = c.xmm[7];  // 000AEBDE movaps xmm0, xmm7
    M128(c.esp + 0x10u) = c.xmm[0];  // 000AEBE1 movaps [esp+0x10], xmm0
    c.eax = 0x1u;  // 000AEBE6 mov eax, 0x01
loc_000AEBEB:
    c.xmm[7] = c.xmm[0];  // 000AEBEB movaps xmm7, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[7].u[i] = sse_cmp(c.xmm[7].f[i], v.f[i], 1); }  // 000AEBEE cmpps xmm7, xmm2, 0x01
    { c.ecx = (uint32_t)((c.xmm[7].u[0] >> 31) | (c.xmm[7].u[1] >> 31) << 1 | (c.xmm[7].u[2] >> 31) << 2 | (c.xmm[7].u[3] >> 31) << 3); }  // 000AEBF2 movmskps ecx, xmm7
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000AEBF8 jz 0x000AEC09
        c.xmm[7] = c.xmm[0];  // 000AEBFA movaps xmm7, xmm0
        ShufPs(c.xmm[7], c.xmm[2], 0x50u);  // 000AEBFD shufps xmm7, xmm2, 0x50
        W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 000AEC01 movss [esp+0x24], xmm4
        goto loc_000AEC25;  // 000AEC07 jmp 0x000AEC25
    }
    c.xmm[7] = c.xmm[1];  // 000AEC09 movaps xmm7, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[7].u[i] = sse_cmp(c.xmm[7].f[i], v.f[i], 1); }  // 000AEC0C cmpps xmm7, xmm0, 0x01
    { c.ecx = (uint32_t)((c.xmm[7].u[0] >> 31) | (c.xmm[7].u[1] >> 31) << 1 | (c.xmm[7].u[2] >> 31) << 2 | (c.xmm[7].u[3] >> 31) << 3); }  // 000AEC10 movmskps ecx, xmm7
    if (((c.ecx & 0xFF) & 0x2u) == 0) goto loc_000AEC32;  // 000AEC16 jz 0x000AEC32
    c.xmm[7] = c.xmm[0];  // 000AEC18 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[1], 0x50u);  // 000AEC1B shufps xmm7, xmm1, 0x50
    W32(c.esp + 0x24u, c.xmm[5].u[0]);  // 000AEC1F movss [esp+0x24], xmm5
loc_000AEC25:
    ShufPs(c.xmm[7], c.xmm[0], 0xE8u);  // 000AEC25 shufps xmm7, xmm0, 0xE8
    c.xmm[0] = c.xmm[7];  // 000AEC29 movaps xmm0, xmm7
    M128(c.esp + 0x10u) = c.xmm[0];  // 000AEC2C movaps [esp+0x10], xmm0
    c.eax = c.eax + 1u;  // 000AEC31 inc eax
loc_000AEC32:
    c.xmm[7] = c.xmm[0];  // 000AEC32 movaps xmm7, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[7].u[i] = sse_cmp(c.xmm[7].f[i], v.f[i], 1); }  // 000AEC35 cmpps xmm7, xmm2, 0x01
    { c.ecx = (uint32_t)((c.xmm[7].u[0] >> 31) | (c.xmm[7].u[1] >> 31) << 1 | (c.xmm[7].u[2] >> 31) << 2 | (c.xmm[7].u[3] >> 31) << 3); }  // 000AEC39 movmskps ecx, xmm7
    if (((c.ecx & 0xFF) & 0x4u) != 0) {  // 000AEC3F jz 0x000AEC54
        c.xmm[5] = c.xmm[2];  // 000AEC41 movaps xmm5, xmm2
        ShufPs(c.xmm[5], c.xmm[0], 0xFAu);  // 000AEC44 shufps xmm5, xmm0, 0xFA
        ShufPs(c.xmm[0], c.xmm[5], 0x84u);  // 000AEC48 shufps xmm0, xmm5, 0x84
        W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 000AEC4C movss [esp+0x28], xmm4
        goto loc_000AEC74;  // 000AEC52 jmp 0x000AEC74
    }
    c.xmm[4] = c.xmm[1];  // 000AEC54 movaps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 000AEC57 cmpps xmm4, xmm0, 0x01
    { c.ecx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 000AEC5B movmskps ecx, xmm4
    if (((c.ecx & 0xFF) & 0x4u) == 0) goto loc_000AEC7A;  // 000AEC61 jz 0x000AEC7A
    c.xmm[4] = c.xmm[1];  // 000AEC63 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[0], 0xFAu);  // 000AEC66 shufps xmm4, xmm0, 0xFA
    ShufPs(c.xmm[0], c.xmm[4], 0x84u);  // 000AEC6A shufps xmm0, xmm4, 0x84
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 000AEC6E movss [esp+0x28], xmm5
loc_000AEC74:
    M128(c.esp + 0x10u) = c.xmm[0];  // 000AEC74 movaps [esp+0x10], xmm0
    c.eax = c.eax + 1u;  // 000AEC79 inc eax
loc_000AEC7A:
    if (c.eax == 0) goto loc_000AEDEA;  // 000AEC7C jz 0x000AEDEA
    SubPs(c.xmm[3], c.xmm[0]);  // 000AEC82 subps xmm3, xmm0
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEC85 movaps [esp+0x30], xmm3
    c.edi = R32(c.esp + 0x30u);  // 000AEC8A mov edi, [esp+0x30]
    c.ecx = c.edx + 0x10u;  // 000AEC8E lea ecx, [edx+0x10]
    c.esi = c.ecx;  // 000AEC91 mov esi, ecx
    W32(c.esi, c.edi);  // 000AEC93 mov [esi], edi
    c.edi = R32(c.esp + 0x34u);  // 000AEC95 mov edi, [esp+0x34]
    W32(c.esi + 0x4u, c.edi);  // 000AEC99 mov [esi+0x04], edi
    c.edi = R32(c.esp + 0x38u);  // 000AEC9C mov edi, [esp+0x38]
    W32(c.esi + 0x8u, c.edi);  // 000AECA0 mov [esi+0x08], edi
    c.edi = R32(c.esp + 0x3Cu);  // 000AECA3 mov edi, [esp+0x3C]
    W32(c.esi + 0xCu, c.edi);  // 000AECA7 mov [esi+0x0C], edi
    c.xmm[0] = M128(c.ecx);  // 000AECAA movaps xmm0, [ecx]
    MulPs(c.xmm[0], c.xmm[0]);  // 000AECAD mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000AECB0 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AECB3 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000AECB7 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000AECBA shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AECBE addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AECC2 addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 000AECC6 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000AECCB movss xmm0, dword ptr [esp+0x30]
    c.xmm[1] = c.xmm[6];  // 000AECD1 movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 000AECD4 mulss xmm1, xmm6
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000AECDB jbe 0x000AED37
        if (c.eax == 0x1u) {  // 000AECE0 jnz 0x000AED08
            c.edx = R32(c.esp + 0x20u);  // 000AECE2 mov edx, [esp+0x20]
            c.eax = R32(c.esp + 0x24u);  // 000AECE6 mov eax, [esp+0x24]
            W32(c.ecx, c.edx);  // 000AECEA mov [ecx], edx
            c.edx = R32(c.esp + 0x28u);  // 000AECEC mov edx, [esp+0x28]
            W32(c.ecx + 0x4u, c.eax);  // 000AECF0 mov [ecx+0x04], eax
            c.eax = R32(c.esp + 0x2Cu);  // 000AECF3 mov eax, [esp+0x2C]
            W32(c.ecx + 0x8u, c.edx);  // 000AECF7 mov [ecx+0x08], edx
            W32(c.ecx + 0xCu, c.eax);  // 000AECFA mov [ecx+0x0C], eax
            SetLow8(c.eax, 0u);  // 000AECFD xor al, al
            c.edi = Pop(c);  // 000AECFF pop edi
            c.esi = Pop(c);  // 000AED00 pop esi
            c.ebx = Pop(c);  // 000AED01 pop ebx
            c.esp = c.ebp;  // 000AED02 mov esp, ebp
            c.ebp = Pop(c);  // 000AED04 pop ebp
            return Ret(c, 0x10);  // 000AED05 ret 0x10
        }
        x87_push(c, double(F(c.esp + 0x30u)));  // 000AED08 fld [esp+0x30]
        SetLow8(c.eax, 0u);  // 000AED0C xor al, al
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000AED0E fsqrt
        FstpF(c, c.esp + 0xCu);  // 000AED10 fstp [esp+0x0C]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 000AED14 movss xmm0, dword ptr [esp+0x0C]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AED1A shufps xmm0, xmm0, 0x00
        c.xmm[1] = c.xmm[0];  // 000AED1E movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AED21 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.ecx);  // 000AED25 movaps xmm0, [ecx]
        DivPs(c.xmm[0], c.xmm[1]);  // 000AED28 divps xmm0, xmm1
        M128(c.ecx) = c.xmm[0];  // 000AED2B movaps [ecx], xmm0
        c.edi = Pop(c);  // 000AED2E pop edi
        c.esi = Pop(c);  // 000AED2F pop esi
        c.ebx = Pop(c);  // 000AED30 pop ebx
        c.esp = c.ebp;  // 000AED31 mov esp, ebp
        c.ebp = Pop(c);  // 000AED33 pop ebp
        return Ret(c, 0x10);  // 000AED34 ret 0x10
    }
    ua = c.eax; ub = 0x1u;
    c.esi = R32(c.esp + 0x10u);  // 000AED3A mov esi, [esp+0x10]
    W32(c.edx, c.esi);  // 000AED3E mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 000AED40 mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 000AED44 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 000AED47 mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 000AED4B mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 000AED4E mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 000AED52 mov [edx+0x0C], esi
    if (ua == ub) goto loc_000AED93;  // 000AED55 jz 0x000AED93
    LoadSS(c, 1, R32(0x83ED50u));  // 000AED57 movss xmm1, dword ptr [0x0083ED50]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_000AED93;  // 000AED62 jnbe 0x000AED93
    x87_push(c, double(F(c.esp + 0x30u)));  // 000AED64 fld [esp+0x30]
    SetLow8(c.eax, 0x1u);  // 000AED68 mov al, 0x01
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000AED6A fsqrt
    FstpF(c, c.esp + 0xCu);  // 000AED6C fstp [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000AED70 movss xmm0, dword ptr [esp+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AED76 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000AED7A movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AED7D shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.ecx);  // 000AED81 movaps xmm0, [ecx]
    DivPs(c.xmm[0], c.xmm[1]);  // 000AED84 divps xmm0, xmm1
    M128(c.ecx) = c.xmm[0];  // 000AED87 movaps [ecx], xmm0
    c.edi = Pop(c);  // 000AED8A pop edi
    c.esi = Pop(c);  // 000AED8B pop esi
    c.ebx = Pop(c);  // 000AED8C pop ebx
    c.esp = c.ebp;  // 000AED8D mov esp, ebp
    c.ebp = Pop(c);  // 000AED8F pop ebp
    return Ret(c, 0x10);  // 000AED90 ret 0x10
loc_000AED93:
    ua = c.eax; ub = 0x1u;
    c.esi = R32(c.esp + 0x20u);  // 000AED96 mov esi, [esp+0x20]
    c.edx = c.ecx;  // 000AED9A mov edx, ecx
    W32(c.edx, c.esi);  // 000AED9C mov [edx], esi
    c.esi = R32(c.esp + 0x24u);  // 000AED9E mov esi, [esp+0x24]
    W32(c.edx + 0x4u, c.esi);  // 000AEDA2 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x28u);  // 000AEDA5 mov esi, [esp+0x28]
    W32(c.edx + 0x8u, c.esi);  // 000AEDA9 mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x2Cu);  // 000AEDAC mov esi, [esp+0x2C]
    W32(c.edx + 0xCu, c.esi);  // 000AEDB0 mov [edx+0x0C], esi
    if (ua == ub) goto loc_000AEF89;  // 000AEDB3 jz 0x000AEF89
    ua = c.eax; ub = 0x2u;
    LoadSS(c, 0, R32(0x7CC6F0u));  // 000AEDBC movss xmm0, dword ptr [0x007CC6F0]
    if (ua != ub) {  // 000AEDC4 jz 0x000AEDCE
        LoadSS(c, 0, R32(0x7CC6ECu));  // 000AEDC6 movss xmm0, dword ptr [0x007CC6EC]
    }
    c.xmm[1] = M128(c.ecx);  // 000AEDCE movaps xmm1, [ecx]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000AEDD1 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AEDD5 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000AEDD9 mulps xmm1, xmm0
    M128(c.ecx) = c.xmm[1];  // 000AEDDC movaps [ecx], xmm1
    SetLow8(c.eax, 0x1u);  // 000AEDDF mov al, 0x01
    c.edi = Pop(c);  // 000AEDE1 pop edi
    c.esi = Pop(c);  // 000AEDE2 pop esi
    c.ebx = Pop(c);  // 000AEDE3 pop ebx
    c.esp = c.ebp;  // 000AEDE4 mov esp, ebp
    c.ebp = Pop(c);  // 000AEDE6 pop ebp
    return Ret(c, 0x10);  // 000AEDE7 ret 0x10
loc_000AEDEA:
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 000AEDEA subss xmm3, xmm2
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEDEE movaps [esp+0x30], xmm3
    c.xmm[3] = M128(0x7CC510u);  // 000AEDF3 movaps xmm3, [0x007CC510]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000AEDFA movss xmm0, dword ptr [esp+0x30]
    c.xmm[4] = c.xmm[3];  // 000AEE00 movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 000AEE03 shufps xmm4, xmm3, 0x00
    c.xmm[3] = M128(0x7CC520u);  // 000AEE07 movaps xmm3, [0x007CC520]
    MulPs(c.xmm[3], c.xmm[4]);  // 000AEE0E mulps xmm3, xmm4
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEE11 movaps [esp+0x30], xmm3
    c.edi = R32(c.esp + 0x30u);  // 000AEE16 mov edi, [esp+0x30]
    c.eax = c.edx + 0x10u;  // 000AEE1A lea eax, [edx+0x10]
    c.ecx = c.eax;  // 000AEE1D mov ecx, eax
    W32(c.ecx, c.edi);  // 000AEE1F mov [ecx], edi
    c.edi = R32(c.esp + 0x34u);  // 000AEE21 mov edi, [esp+0x34]
    W32(c.ecx + 0x4u, c.edi);  // 000AEE25 mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x38u);  // 000AEE28 mov edi, [esp+0x38]
    W32(c.ecx + 0x8u, c.edi);  // 000AEE2C mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x3Cu);  // 000AEE2F mov edi, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edi);  // 000AEE33 mov [ecx+0x0C], edi
    c.xmm[4] = M128(c.esi);  // 000AEE36 movaps xmm4, [esi]
    c.xmm[3] = c.xmm[1];  // 000AEE39 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000AEE3C subss xmm3, xmm4
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEE40 movaps [esp+0x30], xmm3
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 000AEE4A jbe 0x000AEE72
        M128(c.esp + 0x30u) = c.xmm[3];  // 000AEE4C movaps [esp+0x30], xmm3
        c.xmm[3] = M128(0x7CC500u);  // 000AEE51 movaps xmm3, [0x007CC500]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 000AEE58 movss xmm0, dword ptr [esp+0x30]
        c.xmm[4] = c.xmm[3];  // 000AEE5E movaps xmm4, xmm3
        ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 000AEE61 shufps xmm4, xmm3, 0x00
        c.xmm[3] = M128(0x7CC520u);  // 000AEE65 movaps xmm3, [0x007CC520]
        MulPs(c.xmm[3], c.xmm[4]);  // 000AEE6C mulps xmm3, xmm4
        M128(c.eax) = c.xmm[3];  // 000AEE6F movups [eax], xmm3
    }
    c.xmm[3] = M128(c.esi);  // 000AEE72 movaps xmm3, [esi]
    SubPs(c.xmm[3], c.xmm[2]);  // 000AEE75 subps xmm3, xmm2
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEE78 movaps [esp+0x30], xmm3
    if (c.xmm[0].f[0] > F(c.esp + 0x34u)) {  // 000AEE82 jbe 0x000AEEAA
        M128(c.esp + 0x30u) = c.xmm[3];  // 000AEE84 movaps [esp+0x30], xmm3
        c.xmm[3] = M128(0x7CC510u);  // 000AEE89 movaps xmm3, [0x007CC510]
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 000AEE90 movss xmm0, dword ptr [esp+0x34]
        c.xmm[4] = c.xmm[3];  // 000AEE96 movaps xmm4, xmm3
        ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 000AEE99 shufps xmm4, xmm3, 0x00
        c.xmm[3] = M128(0x7CC530u);  // 000AEE9D movaps xmm3, [0x007CC530]
        MulPs(c.xmm[3], c.xmm[4]);  // 000AEEA4 mulps xmm3, xmm4
        M128(c.eax) = c.xmm[3];  // 000AEEA7 movups [eax], xmm3
    }
    c.xmm[4] = M128(c.esi);  // 000AEEAA movaps xmm4, [esi]
    c.xmm[3] = c.xmm[1];  // 000AEEAD movaps xmm3, xmm1
    SubPs(c.xmm[3], c.xmm[4]);  // 000AEEB0 subps xmm3, xmm4
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEEB3 movaps [esp+0x30], xmm3
    if (c.xmm[0].f[0] > F(c.esp + 0x34u)) {  // 000AEEBD jbe 0x000AEEE5
        M128(c.esp + 0x30u) = c.xmm[3];  // 000AEEBF movaps [esp+0x30], xmm3
        c.xmm[3] = M128(0x7CC500u);  // 000AEEC4 movaps xmm3, [0x007CC500]
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 000AEECB movss xmm0, dword ptr [esp+0x34]
        c.xmm[4] = c.xmm[3];  // 000AEED1 movaps xmm4, xmm3
        ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 000AEED4 shufps xmm4, xmm3, 0x00
        c.xmm[3] = M128(0x7CC530u);  // 000AEED8 movaps xmm3, [0x007CC530]
        MulPs(c.xmm[3], c.xmm[4]);  // 000AEEDF mulps xmm3, xmm4
        M128(c.eax) = c.xmm[3];  // 000AEEE2 movups [eax], xmm3
    }
    c.xmm[3] = M128(c.esi);  // 000AEEE5 movaps xmm3, [esi]
    SubPs(c.xmm[3], c.xmm[2]);  // 000AEEE8 subps xmm3, xmm2
    M128(c.esp + 0x30u) = c.xmm[3];  // 000AEEEB movaps [esp+0x30], xmm3
    if (c.xmm[0].f[0] > F(c.esp + 0x38u)) {  // 000AEEF5 jbe 0x000AEF1D
        c.xmm[2] = M128(0x7CC510u);  // 000AEEF7 movaps xmm2, [0x007CC510]
        M128(c.esp + 0x30u) = c.xmm[3];  // 000AEEFE movaps [esp+0x30], xmm3
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 000AEF03 movss xmm0, dword ptr [esp+0x38]
        c.xmm[3] = c.xmm[2];  // 000AEF09 movaps xmm3, xmm2
        ShufPs(c.xmm[3], c.xmm[2], 0x00u);  // 000AEF0C shufps xmm3, xmm2, 0x00
        c.xmm[2] = M128(0x7CC540u);  // 000AEF10 movaps xmm2, [0x007CC540]
        MulPs(c.xmm[2], c.xmm[3]);  // 000AEF17 mulps xmm2, xmm3
        M128(c.eax) = c.xmm[2];  // 000AEF1A movups [eax], xmm2
    }
    c.xmm[2] = M128(c.esi);  // 000AEF1D movaps xmm2, [esi]
    SubPs(c.xmm[1], c.xmm[2]);  // 000AEF20 subps xmm1, xmm2
    M128(c.esp + 0x30u) = c.xmm[1];  // 000AEF23 movaps [esp+0x30], xmm1
    if (c.xmm[0].f[0] > F(c.esp + 0x38u)) {  // 000AEF2D jbe 0x000AEF55
        M128(c.esp + 0x30u) = c.xmm[1];  // 000AEF2F movaps [esp+0x30], xmm1
        c.xmm[1] = M128(0x7CC500u);  // 000AEF34 movaps xmm1, [0x007CC500]
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 000AEF3B movss xmm0, dword ptr [esp+0x38]
        c.xmm[2] = c.xmm[1];  // 000AEF41 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000AEF44 shufps xmm2, xmm1, 0x00
        c.xmm[1] = M128(0x7CC540u);  // 000AEF48 movaps xmm1, [0x007CC540]
        MulPs(c.xmm[1], c.xmm[2]);  // 000AEF4F mulps xmm1, xmm2
        M128(c.eax) = c.xmm[1];  // 000AEF52 movups [eax], xmm1
    }
    c.xmm[1] = M128(c.eax);  // 000AEF55 movaps xmm1, [eax]
    c.eax = R32(c.esi);  // 000AEF58 mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 000AEF5A mov ecx, [esi+0x04]
    W32(c.esp + 0x30u, c.eax);  // 000AEF5D mov [esp+0x30], eax
    c.eax = R32(c.esi + 0x8u);  // 000AEF61 mov eax, [esi+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 000AEF64 mov [esp+0x34], ecx
    c.ecx = R32(c.esi + 0xCu);  // 000AEF68 mov ecx, [esi+0x0C]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000AEF6B movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000AEF6F shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000AEF73 mulps xmm0, xmm1
    W32(c.esp + 0x38u, c.eax);  // 000AEF76 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 000AEF7A mov [esp+0x3C], ecx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000AEF7E movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[0]);  // 000AEF83 addps xmm1, xmm0
    M128(c.edx) = c.xmm[1];  // 000AEF86 movups [edx], xmm1
loc_000AEF89:
    c.edi = Pop(c);  // 000AEF89 pop edi
    c.esi = Pop(c);  // 000AEF8A pop esi
    SetLow8(c.eax, 0x1u);  // 000AEF8B mov al, 0x01
    c.ebx = Pop(c);  // 000AEF8D pop ebx
    c.esp = c.ebp;  // 000AEF8E mov esp, ebp
    c.ebp = Pop(c);  // 000AEF90 pop ebp
    return Ret(c, 0x10);  // 000AEF91 ret 0x10
}

// Phys_ShapesOverlapGjk (000B0A00): (shape a and its matrix, shape b and its matrix, the closest point record) whether two convex shapes touch: the bounding spheres first, then the shapes' relative matrix made and Gjk_ClosestPoints run on them; al 1 when they overlap
void Phys_ShapesOverlapGjk(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000B0A00 push ebp
    c.ebp = c.esp;  // 000B0A01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B0A03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x134u;  // 000B0A06 sub esp, 0x134
    Push(c, c.ebx);  // 000B0A0C push ebx
    Push(c, c.esi);  // 000B0A0D push esi
    Push(c, c.edi);  // 000B0A0E push edi
    c.edx = R32(c.ebp + 0x8u);  // 000B0A0F mov edx, [ebp+0x08]
    c.eax = R32(c.ebp + 0x10u);  // 000B0A12 mov eax, [ebp+0x10]
    LoadSS(c, 1, R32(c.edx + 0x1Cu));  // 000B0A15 movss xmm1, dword ptr [edx+0x1C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x1Cu));  // 000B0A1A addss xmm1, [eax+0x1C]
    c.eax = c.eax + 0x10u;  // 000B0A1F add eax, 0x10
    c.ecx = R32(c.eax);  // 000B0A22 mov ecx, [eax]
    W32(c.esp + 0xD0u, c.ecx);  // 000B0A24 mov [esp+0xD0], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B0A2B mov ecx, [eax+0x04]
    W32(c.esp + 0xD4u, c.ecx);  // 000B0A2E mov [esp+0xD4], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B0A35 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B0A38 mov eax, [eax+0x0C]
    W32(c.esp + 0xD8u, c.ecx);  // 000B0A3B mov [esp+0xD8], ecx
    W32(c.esp + 0xDCu, c.eax);  // 000B0A42 mov [esp+0xDC], eax
    c.eax = R32(c.ebp + 0x14u);  // 000B0A49 mov eax, [ebp+0x14]
    c.ecx = c.eax;  // 000B0A4C mov ecx, eax
    c.esi = R32(c.ecx);  // 000B0A4E mov esi, [ecx]
    W32(c.esp + 0xE0u, c.esi);  // 000B0A50 mov [esp+0xE0], esi
    c.esi = R32(c.ecx + 0x4u);  // 000B0A57 mov esi, [ecx+0x04]
    W32(c.esp + 0xE4u, c.esi);  // 000B0A5A mov [esp+0xE4], esi
    c.esi = R32(c.ecx + 0x8u);  // 000B0A61 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B0A64 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xECu, c.ecx);  // 000B0A67 mov [esp+0xEC], ecx
    W32(c.esp + 0xE8u, c.esi);  // 000B0A6E mov [esp+0xE8], esi
    c.ecx = c.eax + 0x10u;  // 000B0A75 lea ecx, [eax+0x10]
    c.esi = R32(c.ecx);  // 000B0A78 mov esi, [ecx]
    W32(c.esp + 0xF0u, c.esi);  // 000B0A7A mov [esp+0xF0], esi
    c.esi = R32(c.ecx + 0x4u);  // 000B0A81 mov esi, [ecx+0x04]
    W32(c.esp + 0xF4u, c.esi);  // 000B0A84 mov [esp+0xF4], esi
    c.esi = R32(c.ecx + 0x8u);  // 000B0A8B mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B0A8E mov ecx, [ecx+0x0C]
    W32(c.esp + 0xFCu, c.ecx);  // 000B0A91 mov [esp+0xFC], ecx
    c.ecx = c.eax + 0x20u;  // 000B0A98 lea ecx, [eax+0x20]
    W32(c.esp + 0xF8u, c.esi);  // 000B0A9B mov [esp+0xF8], esi
    c.esi = R32(c.ecx);  // 000B0AA2 mov esi, [ecx]
    W32(c.esp + 0xC0u, c.esi);  // 000B0AA4 mov [esp+0xC0], esi
    c.esi = R32(c.ecx + 0x4u);  // 000B0AAB mov esi, [ecx+0x04]
    W32(c.esp + 0xC4u, c.esi);  // 000B0AAE mov [esp+0xC4], esi
    c.esi = R32(c.ecx + 0x8u);  // 000B0AB5 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B0AB8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xCCu, c.ecx);  // 000B0ABB mov [esp+0xCC], ecx
    c.eax = c.eax + 0x30u;  // 000B0AC2 add eax, 0x30
    W32(c.esp + 0x7Cu, c.eax);  // 000B0AC5 mov [esp+0x7C], eax
    c.ecx = R32(c.eax);  // 000B0AC9 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 000B0ACB mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B0ACF mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 000B0AD2 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B0AD6 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B0AD9 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000B0ADC mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 000B0AE0 mov [esp+0x3C], eax
    c.edx = c.edx + 0x10u;  // 000B0AE4 add edx, 0x10
    c.ecx = c.edx;  // 000B0AE7 mov ecx, edx
    c.eax = R32(c.ecx);  // 000B0AE9 mov eax, [ecx]
    W32(c.esp + 0x50u, c.eax);  // 000B0AEB mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x4u);  // 000B0AEF mov eax, [ecx+0x04]
    W32(c.esp + 0x54u, c.eax);  // 000B0AF2 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x8u);  // 000B0AF6 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B0AF9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x5Cu, c.ecx);  // 000B0AFC mov [esp+0x5C], ecx
    W32(c.esp + 0xC8u, c.esi);  // 000B0B00 mov [esp+0xC8], esi
    W32(c.esp + 0x58u, c.eax);  // 000B0B07 mov [esp+0x58], eax
    c.eax = R32(c.ebp + 0xCu);  // 000B0B0B mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 000B0B0E mov ecx, eax
    c.esi = R32(c.ecx);  // 000B0B10 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 000B0B12 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 000B0B16 mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 000B0B19 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 000B0B1D mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B0B20 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 000B0B23 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.ecx);  // 000B0B27 mov [esp+0x2C], ecx
    c.ecx = c.eax + 0x10u;  // 000B0B2B lea ecx, [eax+0x10]
    c.esi = c.ecx;  // 000B0B2E mov esi, ecx
    c.edi = R32(c.esi);  // 000B0B30 mov edi, [esi]
    W32(c.esp + 0x60u, c.edi);  // 000B0B32 mov [esp+0x60], edi
    c.edi = R32(c.esi + 0x4u);  // 000B0B36 mov edi, [esi+0x04]
    W32(c.esp + 0x64u, c.edi);  // 000B0B39 mov [esp+0x64], edi
    c.edi = R32(c.esi + 0x8u);  // 000B0B3D mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000B0B40 mov esi, [esi+0x0C]
    c.xmm[0] = M128(c.esp + 0xD0u);  // 000B0B43 movaps xmm0, [esp+0xD0]
    c.xmm[3] = M128(c.esp + 0xC0u);  // 000B0B4B movaps xmm3, [esp+0xC0]
    c.xmm[4] = M128(c.esp + 0xF0u);  // 000B0B53 movaps xmm4, [esp+0xF0]
    W32(c.esp + 0x6Cu, c.esi);  // 000B0B5B mov [esp+0x6C], esi
    c.xmm[2] = c.xmm[0];  // 000B0B5F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B0B62 shufps xmm2, xmm0, 0xAA
    MulPs(c.xmm[3], c.xmm[2]);  // 000B0B66 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000B0B69 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B0B6C shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x68u, c.edi);  // 000B0B70 mov [esp+0x68], edi
    c.xmm[5] = M128(c.esp + 0x60u);  // 000B0B74 movaps xmm5, [esp+0x60]
    c.edi = c.eax + 0x20u;  // 000B0B79 lea edi, [eax+0x20]
    MulPs(c.xmm[4], c.xmm[2]);  // 000B0B7C mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 000B0B7F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000B0B82 shufps xmm2, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0xE0u);  // 000B0B86 movaps xmm0, [esp+0xE0]
    MulPs(c.xmm[0], c.xmm[2]);  // 000B0B8E mulps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 000B0B91 movaps xmm2, [esp+0x30]
    c.esi = c.edi;  // 000B0B96 mov esi, edi
    c.ebx = R32(c.esi);  // 000B0B98 mov ebx, [esi]
    W32(c.esp + 0x40u, c.ebx);  // 000B0B9A mov [esp+0x40], ebx
    c.ebx = R32(c.esi + 0x4u);  // 000B0B9E mov ebx, [esi+0x04]
    AddPs(c.xmm[2], c.xmm[0]);  // 000B0BA1 addps xmm2, xmm0
    c.xmm[0] = M128(c.esp + 0x50u);  // 000B0BA4 movaps xmm0, [esp+0x50]
    W32(c.esp + 0x44u, c.ebx);  // 000B0BA9 mov [esp+0x44], ebx
    c.ebx = R32(c.esi + 0x8u);  // 000B0BAD mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000B0BB0 mov esi, [esi+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 000B0BB3 mov [esp+0x4C], esi
    c.esi = c.eax + 0x30u;  // 000B0BB7 lea esi, [eax+0x30]
    AddPs(c.xmm[2], c.xmm[4]);  // 000B0BBA addps xmm2, xmm4
    AddPs(c.xmm[2], c.xmm[3]);  // 000B0BBD addps xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 000B0BC0 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B0BC3 shufps xmm3, xmm0, 0xAA
    W32(c.esp + 0x48u, c.ebx);  // 000B0BC7 mov [esp+0x48], ebx
    c.xmm[4] = M128(c.esp + 0x40u);  // 000B0BCB movaps xmm4, [esp+0x40]
    MulPs(c.xmm[4], c.xmm[3]);  // 000B0BD0 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[0];  // 000B0BD3 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B0BD6 shufps xmm3, xmm0, 0x55
    W32(c.esp + 0x78u, c.esi);  // 000B0BDA mov [esp+0x78], esi
    c.ebx = R32(c.esi);  // 000B0BDE mov ebx, [esi]
    W32(c.esp + 0x10u, c.ebx);  // 000B0BE0 mov [esp+0x10], ebx
    c.ebx = R32(c.esi + 0x4u);  // 000B0BE4 mov ebx, [esi+0x04]
    MulPs(c.xmm[5], c.xmm[3]);  // 000B0BE7 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 000B0BEA movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000B0BED shufps xmm3, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x20u);  // 000B0BF1 movaps xmm0, [esp+0x20]
    MulPs(c.xmm[0], c.xmm[3]);  // 000B0BF6 mulps xmm0, xmm3
    W32(c.esp + 0x14u, c.ebx);  // 000B0BF9 mov [esp+0x14], ebx
    c.ebx = R32(c.esi + 0x8u);  // 000B0BFD mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000B0C00 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 000B0C03 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 000B0C07 mov [esp+0x1C], esi
    c.xmm[3] = M128(c.esp + 0x10u);  // 000B0C0B movaps xmm3, [esp+0x10]
    AddPs(c.xmm[3], c.xmm[0]);  // 000B0C10 addps xmm3, xmm0
    AddPs(c.xmm[3], c.xmm[5]);  // 000B0C13 addps xmm3, xmm5
    c.xmm[0] = c.xmm[3];  // 000B0C16 movaps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[4]);  // 000B0C19 addps xmm0, xmm4
    SubPs(c.xmm[0], c.xmm[2]);  // 000B0C1C subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 000B0C1F mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 000B0C22 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B0C25 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B0C28 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B0C2C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B0C30 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B0C34 addss xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B0C38 movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[1];  // 000B0C3D movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B0C40 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000B0C44 movss xmm1, dword ptr [esp+0x10]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000B0C4D jbe 0x000B0C58
        SetLow8(c.eax, 0u);  // 000B0C4F xor al, al
        c.edi = Pop(c);  // 000B0C51 pop edi
        c.esi = Pop(c);  // 000B0C52 pop esi
        c.ebx = Pop(c);  // 000B0C53 pop ebx
        c.esp = c.ebp;  // 000B0C54 mov esp, ebp
        c.ebp = Pop(c);  // 000B0C56 pop ebp
        return Ret(c);  // 000B0C57 ret
    }
    c.esi = R32(c.eax);  // 000B0C58 mov esi, [eax]
    W32(c.esp + 0x40u, c.esi);  // 000B0C5A mov [esp+0x40], esi
    c.esi = R32(c.eax + 0x4u);  // 000B0C5E mov esi, [eax+0x04]
    W32(c.esp + 0x44u, c.esi);  // 000B0C61 mov [esp+0x44], esi
    c.esi = R32(c.eax + 0x8u);  // 000B0C65 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B0C68 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000B0C6B mov [esp+0x4C], eax
    c.eax = R32(c.ecx);  // 000B0C6F mov eax, [ecx]
    W32(c.esp + 0x60u, c.eax);  // 000B0C71 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x4u);  // 000B0C75 mov eax, [ecx+0x04]
    W32(c.esp + 0x64u, c.eax);  // 000B0C78 mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0x8u);  // 000B0C7C mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B0C7F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 000B0C82 mov [esp+0x6C], ecx
    c.ecx = R32(c.edi + 0x4u);  // 000B0C86 mov ecx, [edi+0x04]
    W32(c.esp + 0x68u, c.eax);  // 000B0C89 mov [esp+0x68], eax
    c.eax = R32(c.edi);  // 000B0C8D mov eax, [edi]
    W32(c.esp + 0x24u, c.ecx);  // 000B0C8F mov [esp+0x24], ecx
    c.ecx = R32(c.edi + 0xCu);  // 000B0C93 mov ecx, [edi+0x0C]
    W32(c.esp + 0x20u, c.eax);  // 000B0C96 mov [esp+0x20], eax
    c.eax = R32(c.edi + 0x8u);  // 000B0C9A mov eax, [edi+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 000B0C9D mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.eax);  // 000B0CA1 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x78u);  // 000B0CA5 mov eax, [esp+0x78]
    c.ecx = R32(c.eax);  // 000B0CA9 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 000B0CAB mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B0CAF mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000B0CB2 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B0CB6 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B0CB9 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000B0CBC mov [esp+0x18], ecx
    W32(c.esp + 0x48u, c.esi);  // 000B0CC0 mov [esp+0x48], esi
    c.esi = R32(c.ebp + 0x14u);  // 000B0CC4 mov esi, [ebp+0x14]
    c.ecx = 0xCu;  // 000B0CC7 mov ecx, 0x0C
    c.edi = c.esp + 0x80u;  // 000B0CCC lea edi, [esp+0x80]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B0CD3 rep movsd
    c.xmm[5] = M128(c.esp + 0x90u);  // 000B0CD5 movaps xmm5, [esp+0x90]
    c.xmm[1] = M128(c.esp + 0x80u);  // 000B0CDD movaps xmm1, [esp+0x80]
    c.xmm[4] = M128(c.esp + 0xA0u);  // 000B0CE5 movaps xmm4, [esp+0xA0]
    c.ecx = R32(c.esp + 0x7Cu);  // 000B0CED mov ecx, [esp+0x7C]
    c.xmm[2] = c.xmm[1];  // 000B0CF1 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[5], 0x44u);  // 000B0CF4 shufps xmm2, xmm5, 0x44
    c.xmm[0] = c.xmm[2];  // 000B0CF8 movaps xmm0, xmm2
    ShufPs(c.xmm[2], c.xmm[4], 0x5Du);  // 000B0CFB shufps xmm2, xmm4, 0x5D
    ShufPs(c.xmm[0], c.xmm[4], 0x08u);  // 000B0CFF shufps xmm0, xmm4, 0x08
    c.xmm[3] = c.xmm[2];  // 000B0D03 movaps xmm3, xmm2
    ShufPs(c.xmm[1], c.xmm[5], 0xEEu);  // 000B0D06 shufps xmm1, xmm5, 0xEE
    ShufPs(c.xmm[1], c.xmm[4], 0xA8u);  // 000B0D0A shufps xmm1, xmm4, 0xA8
    c.xmm[4] = M128(c.ecx);  // 000B0D0E movaps xmm4, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 000B0D11 mov [esp+0x1C], eax
    c.xmm[2] = M128(c.esp + 0x10u);  // 000B0D15 movaps xmm2, [esp+0x10]
    SubPs(c.xmm[2], c.xmm[4]);  // 000B0D1A subps xmm2, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0D1D movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 000B0D20 shufps xmm4, xmm2, 0xAA
    c.xmm[5] = c.xmm[1];  // 000B0D24 movaps xmm5, xmm1
    MulPs(c.xmm[5], c.xmm[4]);  // 000B0D27 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0D2A movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 000B0D2D shufps xmm4, xmm2, 0x55
    c.xmm[6] = c.xmm[3];  // 000B0D31 movaps xmm6, xmm3
    MulPs(c.xmm[6], c.xmm[4]);  // 000B0D34 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0D37 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x00u);  // 000B0D3A shufps xmm4, xmm2, 0x00
    c.xmm[2] = c.xmm[0];  // 000B0D3E movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[4]);  // 000B0D41 mulps xmm2, xmm4
    AddPs(c.xmm[2], c.xmm[6]);  // 000B0D44 addps xmm2, xmm6
    AddPs(c.xmm[2], c.xmm[5]);  // 000B0D47 addps xmm2, xmm5
    M128(c.esp + 0x30u) = c.xmm[2];  // 000B0D4A movaps [esp+0x30], xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 000B0D4F movaps xmm2, [esp+0x20]
    c.xmm[4] = c.xmm[2];  // 000B0D54 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 000B0D57 shufps xmm4, xmm2, 0xAA
    c.xmm[5] = c.xmm[1];  // 000B0D5B movaps xmm5, xmm1
    MulPs(c.xmm[5], c.xmm[4]);  // 000B0D5E mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0D61 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 000B0D64 shufps xmm4, xmm2, 0x55
    c.xmm[6] = c.xmm[3];  // 000B0D68 movaps xmm6, xmm3
    MulPs(c.xmm[6], c.xmm[4]);  // 000B0D6B mulps xmm6, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0D6E movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x00u);  // 000B0D71 shufps xmm4, xmm2, 0x00
    c.xmm[2] = c.xmm[0];  // 000B0D75 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[4]);  // 000B0D78 mulps xmm2, xmm4
    AddPs(c.xmm[2], c.xmm[6]);  // 000B0D7B addps xmm2, xmm6
    AddPs(c.xmm[2], c.xmm[5]);  // 000B0D7E addps xmm2, xmm5
    M128(c.esp + 0x50u) = c.xmm[2];  // 000B0D81 movaps [esp+0x50], xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 000B0D86 movaps xmm2, [esp+0x60]
    c.xmm[4] = c.xmm[2];  // 000B0D8B movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 000B0D8E shufps xmm4, xmm2, 0xAA
    c.xmm[5] = c.xmm[1];  // 000B0D92 movaps xmm5, xmm1
    MulPs(c.xmm[5], c.xmm[4]);  // 000B0D95 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0D98 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 000B0D9B shufps xmm4, xmm2, 0x55
    c.xmm[6] = c.xmm[3];  // 000B0D9F movaps xmm6, xmm3
    MulPs(c.xmm[6], c.xmm[4]);  // 000B0DA2 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0DA5 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x00u);  // 000B0DA8 shufps xmm4, xmm2, 0x00
    c.xmm[2] = c.xmm[0];  // 000B0DAC movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[4]);  // 000B0DAF mulps xmm2, xmm4
    AddPs(c.xmm[2], c.xmm[6]);  // 000B0DB2 addps xmm2, xmm6
    AddPs(c.xmm[2], c.xmm[5]);  // 000B0DB5 addps xmm2, xmm5
    M128(c.esp + 0x20u) = c.xmm[2];  // 000B0DB8 movaps [esp+0x20], xmm2
    c.xmm[2] = M128(c.esp + 0x40u);  // 000B0DBD movaps xmm2, [esp+0x40]
    c.xmm[4] = c.xmm[2];  // 000B0DC2 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 000B0DC5 shufps xmm4, xmm2, 0xAA
    MulPs(c.xmm[1], c.xmm[4]);  // 000B0DC9 mulps xmm1, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0DCC movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 000B0DCF shufps xmm4, xmm2, 0x55
    MulPs(c.xmm[3], c.xmm[4]);  // 000B0DD3 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[2];  // 000B0DD6 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x00u);  // 000B0DD9 shufps xmm4, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[4]);  // 000B0DDD mulps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[3]);  // 000B0DE0 addps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[1]);  // 000B0DE3 addps xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B0DE6 movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 000B0DEB mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 000B0DEF mov eax, [esp+0x10]
    W32(c.esp + 0x84u, c.ecx);  // 000B0DF3 mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000B0DFA mov ecx, [esp+0x1C]
    W32(c.esp + 0x80u, c.eax);  // 000B0DFE mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x18u);  // 000B0E05 mov eax, [esp+0x18]
    W32(c.esp + 0x8Cu, c.ecx);  // 000B0E09 mov [esp+0x8C], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000B0E10 mov ecx, [esp+0x24]
    W32(c.esp + 0x88u, c.eax);  // 000B0E14 mov [esp+0x88], eax
    c.eax = R32(c.esp + 0x20u);  // 000B0E1B mov eax, [esp+0x20]
    W32(c.esp + 0x94u, c.ecx);  // 000B0E1F mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000B0E26 mov ecx, [esp+0x2C]
    W32(c.esp + 0x90u, c.eax);  // 000B0E2A mov [esp+0x90], eax
    c.eax = R32(c.esp + 0x28u);  // 000B0E31 mov eax, [esp+0x28]
    W32(c.esp + 0x9Cu, c.ecx);  // 000B0E35 mov [esp+0x9C], ecx
    c.ecx = R32(c.esp + 0x54u);  // 000B0E3C mov ecx, [esp+0x54]
    W32(c.esp + 0x98u, c.eax);  // 000B0E40 mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x50u);  // 000B0E47 mov eax, [esp+0x50]
    W32(c.esp + 0xA4u, c.ecx);  // 000B0E4B mov [esp+0xA4], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 000B0E52 mov ecx, [esp+0x5C]
    W32(c.esp + 0xA0u, c.eax);  // 000B0E56 mov [esp+0xA0], eax
    c.eax = R32(c.esp + 0x58u);  // 000B0E5D mov eax, [esp+0x58]
    W32(c.esp + 0xACu, c.ecx);  // 000B0E61 mov [esp+0xAC], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000B0E68 mov ecx, [esp+0x34]
    W32(c.esp + 0xA8u, c.eax);  // 000B0E6C mov [esp+0xA8], eax
    c.eax = R32(c.esp + 0x30u);  // 000B0E73 mov eax, [esp+0x30]
    W32(c.esp + 0xB4u, c.ecx);  // 000B0E77 mov [esp+0xB4], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000B0E7E mov ecx, [esp+0x3C]
    W32(c.esp + 0xB0u, c.eax);  // 000B0E82 mov [esp+0xB0], eax
    c.eax = R32(c.esp + 0x38u);  // 000B0E89 mov eax, [esp+0x38]
    W32(c.esp + 0xBCu, c.ecx);  // 000B0E8D mov [esp+0xBC], ecx
    W32(c.esp + 0xB8u, c.eax);  // 000B0E94 mov [esp+0xB8], eax
    c.eax = R32(c.edx);  // 000B0E9B mov eax, [edx]
    c.ecx = 0x10u;  // 000B0E9D mov ecx, 0x10
    c.esi = c.esp + 0x80u;  // 000B0EA2 lea esi, [esp+0x80]
    c.edi = c.esp + 0x100u;  // 000B0EA9 lea edi, [esp+0x100]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B0EB0 rep movsd
    c.ecx = R32(c.edx + 0x4u);  // 000B0EB2 mov ecx, [edx+0x04]
    c.xmm[3] = M128(c.esp + 0x120u);  // 000B0EB5 movaps xmm3, [esp+0x120]
    W32(c.esp + 0x10u, c.eax);  // 000B0EBD mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x8u);  // 000B0EC1 mov eax, [edx+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 000B0EC4 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000B0EC8 mov ecx, [edx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 000B0ECB mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x10u);  // 000B0ECF mov eax, [ebp+0x10]
    c.xmm[1] = M128(c.eax + 0x10u);  // 000B0ED2 movaps xmm1, [eax+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 000B0ED6 mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 000B0EDA movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 000B0EDF movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B0EE2 shufps xmm2, xmm0, 0xAA
    c.xmm[4] = M128(c.esp + 0x110u);  // 000B0EE6 movaps xmm4, [esp+0x110]
    MulPs(c.xmm[3], c.xmm[2]);  // 000B0EEE mulps xmm3, xmm2
    Push(c, 0x0u);  // 000B0EF1 push 0x00
    c.xmm[2] = c.xmm[0];  // 000B0EF3 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B0EF6 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[4], c.xmm[2]);  // 000B0EFA mulps xmm4, xmm2
    Push(c, 0x0u);  // 000B0EFD push 0x00
    c.xmm[2] = c.xmm[0];  // 000B0EFF movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000B0F02 shufps xmm2, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x108u);  // 000B0F06 movaps xmm0, [esp+0x108]
    MulPs(c.xmm[0], c.xmm[2]);  // 000B0F0E mulps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x138u);  // 000B0F11 movaps xmm2, [esp+0x138]
    Push(c, 0x0u);  // 000B0F19 push 0x00
    Push(c, 0x0u);  // 000B0F1B push 0x00
    AddPs(c.xmm[2], c.xmm[0]);  // 000B0F1D addps xmm2, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 000B0F20 movss xmm0, dword ptr [ebp+0x18]
    Push(c, 0x1u);  // 000B0F25 push 0x01
    Push(c, c.ecx);  // 000B0F27 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000B0F28 mov ecx, [ebp+0x08]
    AddPs(c.xmm[2], c.xmm[4]);  // 000B0F2B addps xmm2, xmm4
    AddPs(c.xmm[2], c.xmm[3]);  // 000B0F2E addps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[1]);  // 000B0F31 subps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000B0F34 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B0F37 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 000B0F3B movss [esp], xmm1
    c.edx = c.esp + 0x98u;  // 000B0F40 lea edx, [esp+0x98]
    Push(c, c.edx);  // 000B0F47 push edx
    Push(c, c.eax);  // 000B0F48 push eax
    c.eax = c.esp + 0x120u;  // 000B0F49 lea eax, [esp+0x120]
    Push(c, c.eax);  // 000B0F50 push eax
    Push(c, c.ecx);  // 000B0F51 push ecx
    M128(c.esp + 0xC8u) = c.xmm[2];  // 000B0F52 movaps [esp+0xC8], xmm2
    CallAt(c, 0x000B1B40, 0x000B0F5F);  // 000B0F5A call 0x000B1B40
    c.esp = c.esp + 0x28u;  // 000B0F5F add esp, 0x28
    c.edi = Pop(c);  // 000B0F62 pop edi
    ua = c.eax;
    c.esi = Pop(c);  // 000B0F65 pop esi
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 000B0F66 setnz al
    c.ebx = Pop(c);  // 000B0F69 pop ebx
    c.esp = c.ebp;  // 000B0F6A mov esp, ebp
    c.ebp = Pop(c);  // 000B0F6C pop ebp
    return Ret(c);  // 000B0F6D ret
}

// PhysBox_IntersectSegmentInFrame (000B0F70): (ebx unused but kept; stack the box, its matrix, the segment's start and end) whether a segment touches a box in a frame of its own: both ends taken into the box's frame, a quick reject on the bounds, a very short segment tested as a point (PhysBox_ContainsPointInFrame), then its crossing of each face (RayPlaneIntersectFrac) tested against the other two axes
void PhysBox_IntersectSegmentInFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000B0F70 push ebp
    c.ebp = c.esp;  // 000B0F71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B0F73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 000B0F76 sub esp, 0xB4
    c.edx = R32(c.ebp + 0x10u);  // 000B0F7C mov edx, [ebp+0x10]
    c.eax = c.edx;  // 000B0F7F mov eax, edx
    c.ecx = R32(c.eax);  // 000B0F81 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 000B0F83 mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B0F87 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 000B0F8A mov [esp+0x28], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B0F8E mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B0F91 mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 000B0F94 mov [esp+0x2C], ecx
    Push(c, c.ebx);  // 000B0F98 push ebx
    Push(c, c.esi);  // 000B0F99 push esi
    W32(c.esp + 0x38u, c.eax);  // 000B0F9A mov [esp+0x38], eax
    c.eax = R32(c.ebp + 0xCu);  // 000B0F9E mov eax, [ebp+0x0C]
    Push(c, c.edi);  // 000B0FA1 push edi
    c.ecx = 0xCu;  // 000B0FA2 mov ecx, 0x0C
    c.esi = c.eax;  // 000B0FA7 mov esi, eax
    c.edi = c.esp + 0x90u;  // 000B0FA9 lea edi, [esp+0x90]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B0FB0 rep movsd
    c.xmm[5] = M128(c.esp + 0xA0u);  // 000B0FB2 movaps xmm5, [esp+0xA0]
    c.xmm[2] = M128(c.esp + 0x90u);  // 000B0FBA movaps xmm2, [esp+0x90]
    c.xmm[4] = M128(c.esp + 0xB0u);  // 000B0FC2 movaps xmm4, [esp+0xB0]
    c.ecx = R32(c.ebp + 0x14u);  // 000B0FCA mov ecx, [ebp+0x14]
    c.esi = R32(c.ecx);  // 000B0FCD mov esi, [ecx]
    c.xmm[0] = c.xmm[2];  // 000B0FCF movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[5], 0x44u);  // 000B0FD2 shufps xmm0, xmm5, 0x44
    ShufPs(c.xmm[2], c.xmm[5], 0xEEu);  // 000B0FD6 shufps xmm2, xmm5, 0xEE
    c.xmm[5] = M128(c.eax + 0x30u);  // 000B0FDA movaps xmm5, [eax+0x30]
    c.xmm[1] = c.xmm[0];  // 000B0FDE movaps xmm1, xmm0
    ShufPs(c.xmm[0], c.xmm[4], 0x5Du);  // 000B0FE1 shufps xmm0, xmm4, 0x5D
    ShufPs(c.xmm[1], c.xmm[4], 0x08u);  // 000B0FE5 shufps xmm1, xmm4, 0x08
    ShufPs(c.xmm[2], c.xmm[4], 0xA8u);  // 000B0FE9 shufps xmm2, xmm4, 0xA8
    c.xmm[3] = c.xmm[0];  // 000B0FED movaps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 000B0FF0 movaps xmm0, [esp+0x30]
    SubPs(c.xmm[0], c.xmm[5]);  // 000B0FF5 subps xmm0, xmm5
    c.xmm[4] = c.xmm[0];  // 000B0FF8 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000B0FFB shufps xmm4, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[4]);  // 000B0FFF mulps xmm2, xmm4
    W32(c.esp + 0x20u, c.esi);  // 000B1002 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 000B1006 mov esi, [ecx+0x04]
    c.xmm[4] = c.xmm[0];  // 000B1009 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B100C shufps xmm4, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[4]);  // 000B1010 mulps xmm3, xmm4
    W32(c.esp + 0x24u, c.esi);  // 000B1013 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 000B1017 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B101A mov ecx, [ecx+0x0C]
    c.xmm[4] = c.xmm[0];  // 000B101D movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000B1020 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000B1024 mulps xmm1, xmm4
    AddPs(c.xmm[1], c.xmm[3]);  // 000B1027 addps xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 000B102A movaps xmm4, xmm1
    W32(c.esp + 0x28u, c.esi);  // 000B102D mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.ecx);  // 000B1031 mov [esp+0x2C], ecx
    AddPs(c.xmm[4], c.xmm[2]);  // 000B1035 addps xmm4, xmm2
    c.ecx = 0xCu;  // 000B1038 mov ecx, 0x0C
    c.esi = c.eax;  // 000B103D mov esi, eax
    c.edi = c.esp + 0x90u;  // 000B103F lea edi, [esp+0x90]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B1046 rep movsd
    c.xmm[2] = M128(c.esp + 0x90u);  // 000B1048 movaps xmm2, [esp+0x90]
    c.xmm[7] = M128(c.esp + 0xA0u);  // 000B1050 movaps xmm7, [esp+0xA0]
    c.xmm[6] = M128(c.esp + 0xB0u);  // 000B1058 movaps xmm6, [esp+0xB0]
    c.xmm[0] = c.xmm[2];  // 000B1060 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[7], 0x44u);  // 000B1063 shufps xmm0, xmm7, 0x44
    c.xmm[1] = c.xmm[0];  // 000B1067 movaps xmm1, xmm0
    ShufPs(c.xmm[0], c.xmm[6], 0x5Du);  // 000B106A shufps xmm0, xmm6, 0x5D
    c.xmm[3] = c.xmm[0];  // 000B106E movaps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000B1071 movaps xmm0, [esp+0x20]
    SubPs(c.xmm[0], c.xmm[5]);  // 000B1076 subps xmm0, xmm5
    ShufPs(c.xmm[2], c.xmm[7], 0xEEu);  // 000B1079 shufps xmm2, xmm7, 0xEE
    c.xmm[5] = c.xmm[0];  // 000B107D movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 000B1080 shufps xmm5, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[6], 0xA8u);  // 000B1084 shufps xmm2, xmm6, 0xA8
    MulPs(c.xmm[2], c.xmm[5]);  // 000B1088 mulps xmm2, xmm5
    c.xmm[5] = c.xmm[0];  // 000B108B movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000B108E shufps xmm5, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[5]);  // 000B1092 mulps xmm3, xmm5
    ShufPs(c.xmm[1], c.xmm[6], 0x08u);  // 000B1095 shufps xmm1, xmm6, 0x08
    c.xmm[5] = c.xmm[0];  // 000B1099 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000B109C shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[5]);  // 000B10A0 mulps xmm1, xmm5
    M128(c.esp + 0x30u) = c.xmm[4];  // 000B10A3 movaps [esp+0x30], xmm4
    AddPs(c.xmm[1], c.xmm[3]);  // 000B10A8 addps xmm1, xmm3
    c.ecx = R32(c.ebp + 0x8u);  // 000B10AB mov ecx, [ebp+0x08]
    c.xmm[5] = M128(c.ecx + 0x10u);  // 000B10AE movaps xmm5, [ecx+0x10]
    c.xmm[0] = c.xmm[1];  // 000B10B2 movaps xmm0, xmm1
    c.xmm[1] = M128(c.ecx + 0x20u);  // 000B10B5 movaps xmm1, [ecx+0x20]
    SubPs(c.xmm[5], c.xmm[1]);  // 000B10B9 subps xmm5, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 000B10BC addps xmm0, xmm2
    c.xmm[1] = c.xmm[4];  // 000B10BF movaps xmm1, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000B10C2 maxps xmm1, xmm0
    c.xmm[2] = c.xmm[5];  // 000B10C5 movaps xmm2, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 000B10C8 cmpps xmm2, xmm1, 0x01
    { c.ebx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000B10CC movmskps ebx, xmm2
    c.ebx = c.ebx & 0x7u;  // 000B10CF and ebx, 0x07
    ua = (c.ebx & 0xFF); ub = 0x7u;
    M128(c.esp + 0x70u) = c.xmm[5];  // 000B10D5 movaps [esp+0x70], xmm5
    if (ua != ub) goto loc_000B14F7;  // 000B10DA jnz 0x000B14F7
    c.esi = R32(c.ecx + 0x20u);  // 000B10E0 mov esi, [ecx+0x20]
    W32(c.esp + 0x20u, c.esi);  // 000B10E3 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x24u);  // 000B10E7 mov esi, [ecx+0x24]
    W32(c.esp + 0x24u, c.esi);  // 000B10EA mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x28u);  // 000B10EE mov esi, [ecx+0x28]
    W32(c.esp + 0x28u, c.esi);  // 000B10F1 mov [esp+0x28], esi
    c.esi = R32(c.ecx + 0x2Cu);  // 000B10F5 mov esi, [ecx+0x2C]
    W32(c.esp + 0x2Cu, c.esi);  // 000B10F8 mov [esp+0x2C], esi
    c.esi = R32(c.ecx + 0x10u);  // 000B10FC mov esi, [ecx+0x10]
    c.xmm[1] = M128(c.esp + 0x20u);  // 000B10FF movaps xmm1, [esp+0x20]
    W32(c.esp + 0x50u, c.esi);  // 000B1104 mov [esp+0x50], esi
    c.esi = R32(c.ecx + 0x14u);  // 000B1108 mov esi, [ecx+0x14]
    W32(c.esp + 0x54u, c.esi);  // 000B110B mov [esp+0x54], esi
    c.esi = R32(c.ecx + 0x18u);  // 000B110F mov esi, [ecx+0x18]
    W32(c.esp + 0x58u, c.esi);  // 000B1112 mov [esp+0x58], esi
    c.esi = R32(c.ecx + 0x1Cu);  // 000B1116 mov esi, [ecx+0x1C]
    W32(c.esp + 0x5Cu, c.esi);  // 000B1119 mov [esp+0x5C], esi
    c.xmm[6] = M128(c.esp + 0x50u);  // 000B111D movaps xmm6, [esp+0x50]
    AddPs(c.xmm[6], c.xmm[1]);  // 000B1122 addps xmm6, xmm1
    c.xmm[1] = c.xmm[4];  // 000B1125 movaps xmm1, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 000B1128 minps xmm1, xmm0
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B112B cmpps xmm1, xmm6, 0x01
    { c.ebx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B112F movmskps ebx, xmm1
    c.ebx = c.ebx & 0x7u;  // 000B1132 and ebx, 0x07
    ua = (c.ebx & 0xFF); ub = 0x7u;
    M128(c.esp + 0x50u) = c.xmm[6];  // 000B1138 movaps [esp+0x50], xmm6
    if (ua != ub) goto loc_000B14F7;  // 000B113D jnz 0x000B14F7
    SubPs(c.xmm[0], c.xmm[4]);  // 000B1143 subps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 000B1146 movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[0]);  // 000B1149 mulps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 000B114C movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000B114F movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000B1152 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000B1156 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000B115A addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000B115E addss xmm1, xmm2
    M128(c.esp + 0x20u) = c.xmm[1];  // 000B1162 movaps [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x83ED50u));  // 000B1167 movss xmm1, dword ptr [0x0083ED50]
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 000B1174 jbe 0x000B1188
        Push(c, c.edx);  // 000B1176 push edx
        Push(c, c.eax);  // 000B1177 push eax
        Push(c, c.ecx);  // 000B1178 push ecx
        CallAt(c, 0x000B07A0, 0x000B117E);  // 000B1179 call 0x000B07A0
        c.esp = c.esp + 0xCu;  // 000B117E add esp, 0x0C
        c.edi = Pop(c);  // 000B1181 pop edi
        c.esi = Pop(c);  // 000B1182 pop esi
        c.ebx = Pop(c);  // 000B1183 pop ebx
        c.esp = c.ebp;  // 000B1184 mov esp, ebp
        c.ebp = Pop(c);  // 000B1186 pop ebp
        return Ret(c);  // 000B1187 ret
    }
    x87_push(c, double(F(c.esp + 0x20u)));  // 000B1188 fld [esp+0x20]
    c.edx = c.esp + 0x20u;  // 000B118C lea edx, [esp+0x20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B1190 fsqrt
    Push(c, c.edx);  // 000B1192 push edx
    c.eax = c.esp + 0x34u;  // 000B1193 lea eax, [esp+0x34]
    Push(c, c.eax);  // 000B1197 push eax
    c.ecx = c.esp + 0x68u;  // 000B1198 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 000B119C push ecx
    c.edx = c.esp + 0x7Cu;  // 000B119D lea edx, [esp+0x7C]
    Push(c, c.edx);  // 000B11A1 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000B11A2 fst [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 000B11A6 fstp [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 000B11AA movss xmm1, dword ptr [esp+0x28]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B11B0 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[1];  // 000B11B4 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000B11B7 shufps xmm2, xmm1, 0x00
    c.xmm[1] = M128(0x7CC7D0u);  // 000B11BB movaps xmm1, [0x007CC7D0]
    DivPs(c.xmm[0], c.xmm[2]);  // 000B11C2 divps xmm0, xmm2
    c.xmm[7] = c.xmm[0];  // 000B11C5 movaps xmm7, xmm0
    c.xmm[0] = M128(0x7CC790u);  // 000B11C8 movaps xmm0, [0x007CC790]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B11CF shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B11D3 mulps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[7];  // 000B11D6 movaps [esp+0x30], xmm7
    M128(c.esp + 0x90u) = c.xmm[0];  // 000B11DB movaps [esp+0x90], xmm0
    M128(c.esp + 0x50u) = c.xmm[1];  // 000B11E3 movaps [esp+0x50], xmm1
    M128(c.esp + 0x70u) = c.xmm[1];  // 000B11E8 movaps [esp+0x70], xmm1
    CallAt(c, 0x000AFF30, 0x000B11F2);  // 000B11ED call 0x000AFF30
    FstpF(c, c.esp + 0x28u);  // 000B11F2 fstp [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 000B11F6 fld [0x0083EAFC]
    c.esp = c.esp + 0x10u;  // 000B11FC add esp, 0x10
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B11FF fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B1203 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B1205 fstp st0
    if (!(da >= db)) goto loc_000B1252;  // 000B1207 jb 0x000B1252
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B1209 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000B120F movss xmm1, dword ptr [esp+0x1C]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000B1252;  // 000B1218 jb 0x000B1252
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B121A movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B121E shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[7]);  // 000B1222 mulps xmm0, xmm7
    c.xmm[1] = c.xmm[0];  // 000B1225 movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000B1228 movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[1]);  // 000B122B addps xmm0, xmm1
    c.xmm[1] = c.xmm[6];  // 000B122E movaps xmm1, xmm6
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B1231 cmpps xmm1, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B1235 movmskps eax, xmm1
    c.eax = c.eax & 0x3u;  // 000B1238 and eax, 0x03
    if ((c.eax & 0xFF) == 0x3u) goto loc_000B1252;  // 000B123D jz 0x000B1252
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000B123F cmpps xmm0, xmm5, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000B1243 movmskps ecx, xmm0
    c.ecx = c.ecx & 0x3u;  // 000B1246 and ecx, 0x03
    if ((c.ecx & 0xFF) != 0x3u) goto loc_000B14EE;  // 000B124C jnz 0x000B14EE
loc_000B1252:
    c.xmm[0] = M128(c.esp + 0x40u);  // 000B1252 movaps xmm0, [esp+0x40]
    c.edx = c.esp + 0x20u;  // 000B1257 lea edx, [esp+0x20]
    Push(c, c.edx);  // 000B125B push edx
    c.eax = c.esp + 0x34u;  // 000B125C lea eax, [esp+0x34]
    Push(c, c.eax);  // 000B1260 push eax
    c.ecx = c.esp + 0x48u;  // 000B1261 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000B1265 push ecx
    c.edx = c.esp + 0x5Cu;  // 000B1266 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 000B126A push edx
    M128(c.esp + 0x50u) = c.xmm[0];  // 000B126B movaps [esp+0x50], xmm0
    CallAt(c, 0x000AFF30, 0x000B1275);  // 000B1270 call 0x000AFF30
    FstpF(c, c.esp + 0x28u);  // 000B1275 fstp [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 000B1279 fld [0x0083EAFC]
    c.esp = c.esp + 0x10u;  // 000B127F add esp, 0x10
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B1282 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B1286 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B1288 fstp st0
    if (!(da >= db)) goto loc_000B12D5;  // 000B128A jb 0x000B12D5
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B128C movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000B1292 movss xmm1, dword ptr [esp+0x1C]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000B12D5;  // 000B129B jb 0x000B12D5
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B129D movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B12A1 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[7]);  // 000B12A5 mulps xmm0, xmm7
    c.xmm[1] = c.xmm[0];  // 000B12A8 movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000B12AB movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[1]);  // 000B12AE addps xmm0, xmm1
    c.xmm[1] = c.xmm[6];  // 000B12B1 movaps xmm1, xmm6
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B12B4 cmpps xmm1, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B12B8 movmskps eax, xmm1
    c.eax = c.eax & 0x3u;  // 000B12BB and eax, 0x03
    if ((c.eax & 0xFF) == 0x3u) goto loc_000B12D5;  // 000B12C0 jz 0x000B12D5
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000B12C2 cmpps xmm0, xmm5, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000B12C6 movmskps ecx, xmm0
    c.ecx = c.ecx & 0x3u;  // 000B12C9 and ecx, 0x03
    if ((c.ecx & 0xFF) != 0x3u) goto loc_000B14EE;  // 000B12CF jnz 0x000B14EE
loc_000B12D5:
    c.xmm[0] = M128(0x7CC7C0u);  // 000B12D5 movaps xmm0, [0x007CC7C0]
    MulPs(c.xmm[0], M128(c.esp + 0x80u));  // 000B12DC mulps xmm0, [esp+0x80]
    c.edx = c.esp + 0x20u;  // 000B12E4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 000B12E8 push edx
    c.eax = c.esp + 0x34u;  // 000B12E9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 000B12ED push eax
    c.ecx = c.esp + 0x48u;  // 000B12EE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000B12F2 push ecx
    c.edx = c.esp + 0x7Cu;  // 000B12F3 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 000B12F7 push edx
    M128(c.esp + 0x70u) = c.xmm[0];  // 000B12F8 movaps [esp+0x70], xmm0
    M128(c.esp + 0x50u) = c.xmm[0];  // 000B12FD movaps [esp+0x50], xmm0
    CallAt(c, 0x000AFF30, 0x000B1307);  // 000B1302 call 0x000AFF30
    FstpF(c, c.esp + 0x28u);  // 000B1307 fstp [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 000B130B fld [0x0083EAFC]
    c.esp = c.esp + 0x10u;  // 000B1311 add esp, 0x10
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B1314 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B1318 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B131A fstp st0
    if (!(da >= db)) goto loc_000B1367;  // 000B131C jb 0x000B1367
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B131E movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000B1324 movss xmm1, dword ptr [esp+0x1C]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000B1367;  // 000B132D jb 0x000B1367
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B132F movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B1333 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[7]);  // 000B1337 mulps xmm0, xmm7
    c.xmm[1] = c.xmm[0];  // 000B133A movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000B133D movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[1]);  // 000B1340 addps xmm0, xmm1
    c.xmm[1] = c.xmm[6];  // 000B1343 movaps xmm1, xmm6
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B1346 cmpps xmm1, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B134A movmskps eax, xmm1
    c.eax = c.eax & 0x5u;  // 000B134D and eax, 0x05
    if ((c.eax & 0xFF) == 0x5u) goto loc_000B1367;  // 000B1352 jz 0x000B1367
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000B1354 cmpps xmm0, xmm5, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000B1358 movmskps ecx, xmm0
    c.ecx = c.ecx & 0x5u;  // 000B135B and ecx, 0x05
    if ((c.ecx & 0xFF) != 0x5u) goto loc_000B14EE;  // 000B1361 jnz 0x000B14EE
loc_000B1367:
    c.xmm[0] = M128(c.esp + 0x60u);  // 000B1367 movaps xmm0, [esp+0x60]
    c.edx = c.esp + 0x20u;  // 000B136C lea edx, [esp+0x20]
    Push(c, c.edx);  // 000B1370 push edx
    c.eax = c.esp + 0x34u;  // 000B1371 lea eax, [esp+0x34]
    Push(c, c.eax);  // 000B1375 push eax
    c.ecx = c.esp + 0x48u;  // 000B1376 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000B137A push ecx
    c.edx = c.esp + 0x5Cu;  // 000B137B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 000B137F push edx
    M128(c.esp + 0x50u) = c.xmm[0];  // 000B1380 movaps [esp+0x50], xmm0
    CallAt(c, 0x000AFF30, 0x000B138A);  // 000B1385 call 0x000AFF30
    FstpF(c, c.esp + 0x28u);  // 000B138A fstp [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 000B138E fld [0x0083EAFC]
    c.esp = c.esp + 0x10u;  // 000B1394 add esp, 0x10
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B1397 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B139B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B139D fstp st0
    if (!(da >= db)) goto loc_000B13EA;  // 000B139F jb 0x000B13EA
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B13A1 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000B13A7 movss xmm1, dword ptr [esp+0x1C]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000B13EA;  // 000B13B0 jb 0x000B13EA
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B13B2 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B13B6 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[7]);  // 000B13BA mulps xmm0, xmm7
    c.xmm[1] = c.xmm[0];  // 000B13BD movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000B13C0 movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[1]);  // 000B13C3 addps xmm0, xmm1
    c.xmm[1] = c.xmm[6];  // 000B13C6 movaps xmm1, xmm6
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B13C9 cmpps xmm1, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B13CD movmskps eax, xmm1
    c.eax = c.eax & 0x5u;  // 000B13D0 and eax, 0x05
    if ((c.eax & 0xFF) == 0x5u) goto loc_000B13EA;  // 000B13D5 jz 0x000B13EA
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000B13D7 cmpps xmm0, xmm5, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000B13DB movmskps ecx, xmm0
    c.ecx = c.ecx & 0x5u;  // 000B13DE and ecx, 0x05
    if ((c.ecx & 0xFF) != 0x5u) goto loc_000B14EE;  // 000B13E4 jnz 0x000B14EE
loc_000B13EA:
    c.xmm[0] = M128(0x7CC7B0u);  // 000B13EA movaps xmm0, [0x007CC7B0]
    MulPs(c.xmm[0], M128(c.esp + 0x80u));  // 000B13F1 mulps xmm0, [esp+0x80]
    c.edx = c.esp + 0x20u;  // 000B13F9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 000B13FD push edx
    c.eax = c.esp + 0x34u;  // 000B13FE lea eax, [esp+0x34]
    Push(c, c.eax);  // 000B1402 push eax
    c.ecx = c.esp + 0x48u;  // 000B1403 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000B1407 push ecx
    c.edx = c.esp + 0x7Cu;  // 000B1408 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 000B140C push edx
    M128(c.esp + 0x70u) = c.xmm[0];  // 000B140D movaps [esp+0x70], xmm0
    M128(c.esp + 0x50u) = c.xmm[0];  // 000B1412 movaps [esp+0x50], xmm0
    CallAt(c, 0x000AFF30, 0x000B141C);  // 000B1417 call 0x000AFF30
    FstpF(c, c.esp + 0x28u);  // 000B141C fstp [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 000B1420 fld [0x0083EAFC]
    c.esp = c.esp + 0x10u;  // 000B1426 add esp, 0x10
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B1429 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B142D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B142F fstp st0
    if (!(da >= db)) goto loc_000B1478;  // 000B1431 jb 0x000B1478
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B1433 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000B1439 movss xmm1, dword ptr [esp+0x1C]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000B1478;  // 000B1442 jb 0x000B1478
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B1444 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B1448 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[7]);  // 000B144C mulps xmm0, xmm7
    c.xmm[1] = c.xmm[0];  // 000B144F movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000B1452 movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[1]);  // 000B1455 addps xmm0, xmm1
    c.xmm[1] = c.xmm[6];  // 000B1458 movaps xmm1, xmm6
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B145B cmpps xmm1, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B145F movmskps eax, xmm1
    c.eax = c.eax & 0x6u;  // 000B1462 and eax, 0x06
    if ((c.eax & 0xFF) == 0x6u) goto loc_000B1478;  // 000B1467 jz 0x000B1478
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000B1469 cmpps xmm0, xmm5, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000B146D movmskps ecx, xmm0
    c.ecx = c.ecx & 0x6u;  // 000B1470 and ecx, 0x06
    if ((c.ecx & 0xFF) != 0x6u) goto loc_000B14EE;  // 000B1476 jnz 0x000B14EE
loc_000B1478:
    c.xmm[0] = M128(c.esp + 0x60u);  // 000B1478 movaps xmm0, [esp+0x60]
    c.edx = c.esp + 0x20u;  // 000B147D lea edx, [esp+0x20]
    Push(c, c.edx);  // 000B1481 push edx
    c.eax = c.esp + 0x34u;  // 000B1482 lea eax, [esp+0x34]
    Push(c, c.eax);  // 000B1486 push eax
    c.ecx = c.esp + 0x48u;  // 000B1487 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000B148B push ecx
    c.edx = c.esp + 0x5Cu;  // 000B148C lea edx, [esp+0x5C]
    Push(c, c.edx);  // 000B1490 push edx
    M128(c.esp + 0x50u) = c.xmm[0];  // 000B1491 movaps [esp+0x50], xmm0
    CallAt(c, 0x000AFF30, 0x000B149B);  // 000B1496 call 0x000AFF30
    FstpF(c, c.esp + 0x28u);  // 000B149B fstp [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 000B149F fld [0x0083EAFC]
    c.esp = c.esp + 0x10u;  // 000B14A5 add esp, 0x10
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B14A8 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B14AC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B14AE fstp st0
    if (!(da >= db)) goto loc_000B14F7;  // 000B14B0 jb 0x000B14F7
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B14B2 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000B14B8 movss xmm1, dword ptr [esp+0x1C]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000B14F7;  // 000B14C1 jb 0x000B14F7
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000B14C3 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B14C7 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[7]);  // 000B14CB mulps xmm0, xmm7
    AddPs(c.xmm[4], c.xmm[0]);  // 000B14CE addps xmm4, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) c.xmm[6].u[i] = sse_cmp(c.xmm[6].f[i], v.f[i], 1); }  // 000B14D1 cmpps xmm6, xmm4, 0x01
    { c.eax = (uint32_t)((c.xmm[6].u[0] >> 31) | (c.xmm[6].u[1] >> 31) << 1 | (c.xmm[6].u[2] >> 31) << 2 | (c.xmm[6].u[3] >> 31) << 3); }  // 000B14D5 movmskps eax, xmm6
    c.eax = c.eax & 0x6u;  // 000B14D8 and eax, 0x06
    if ((c.eax & 0xFF) == 0x6u) goto loc_000B14F7;  // 000B14DD jz 0x000B14F7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 000B14DF cmpps xmm4, xmm5, 0x01
    { c.ecx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 000B14E3 movmskps ecx, xmm4
    c.ecx = c.ecx & 0x6u;  // 000B14E6 and ecx, 0x06
    if ((c.ecx & 0xFF) == 0x6u) goto loc_000B14F7;  // 000B14EC jz 0x000B14F7
loc_000B14EE:
    SetLow8(c.eax, 0x1u);  // 000B14EE mov al, 0x01
    c.edi = Pop(c);  // 000B14F0 pop edi
    c.esi = Pop(c);  // 000B14F1 pop esi
    c.ebx = Pop(c);  // 000B14F2 pop ebx
    c.esp = c.ebp;  // 000B14F3 mov esp, ebp
    c.ebp = Pop(c);  // 000B14F5 pop ebp
    return Ret(c);  // 000B14F6 ret
loc_000B14F7:
    c.edi = Pop(c);  // 000B14F7 pop edi
    c.esi = Pop(c);  // 000B14F8 pop esi
    SetLow8(c.eax, 0u);  // 000B14F9 xor al, al
    c.ebx = Pop(c);  // 000B14FB pop ebx
    c.esp = c.ebp;  // 000B14FC mov esp, ebp
    c.ebp = Pop(c);  // 000B14FE pop ebp
    return Ret(c);  // 000B14FF ret
}

// Gjk_ClosestPoints (000B1B40): (shape a, shape b, their relative matrices, the simplex kept between calls, the results) the GJK distance loop: the support points of both shapes along the search direction (each shape's method +8) added to a simplex of up to four, the sub-simplex closest to the origin found by Johnson's determinants (Gjk_ComputeDeterminants), until the distance no longer gets smaller or the simplex is full; returns whether the shapes are apart
void Gjk_ClosestPoints(X86Context& c) {
    bool f_B1ED7 = false, f_B1FFF = false, f_B204A = false, f_B21C8 = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B1B40 push ebp
    c.ebp = c.esp;  // 000B1B41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B1B43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x154u;  // 000B1B46 sub esp, 0x154
    Push(c, c.ebx);  // 000B1B4C push ebx
    Push(c, c.esi);  // 000B1B4D push esi
    Push(c, c.edi);  // 000B1B4E push edi
    c.eax = R32(c.ebp + 0x14u);  // 000B1B4F mov eax, [ebp+0x14]
    c.ecx = c.eax + 0x20u;  // 000B1B52 lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.ecx);  // 000B1B55 mov [esp+0x4C], ecx
    c.edx = R32(c.ecx);  // 000B1B59 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000B1B5B mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B1B5F mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000B1B62 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B1B66 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B1B69 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 000B1B6C mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000B1B70 mov [esp+0x3C], ecx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000B1B74 movaps xmm1, [esp+0x30]
    c.xmm[0] = c.xmm[1];  // 000B1B79 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B1B7C mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B1B7F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B1B82 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000B1B86 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B1B89 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B1B8D addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B1B91 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 000B1B95 xorps xmm2, xmm2
    c.ebx = 0u;  // 000B1B98 xor ebx, ebx
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B1B9A movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B1B9F movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 000B1BA5 movss [esp+0x48], xmm2
    LoadSS(c, 2, R32(0x8BD438u));  // 000B1BAB movss xmm2, dword ptr [0x008BD438]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000B1BB6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 000B1BBC mov [esp+0x44], ebx
    W32(0x90A748u, c.ebx);  // 000B1BC0 mov [0x0090A748], ebx
    W32(0x90A740u, c.ebx);  // 000B1BC6 mov [0x0090A740], ebx
    if (fa > fb) goto loc_000B1EDD;  // 000B1BCC jnbe 0x000B1EDD
loc_000B1BD2:
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 000B1BD2 movss xmm0, dword ptr [esp+0x2C]
    if (!(c.xmm[0].f[0] > F(0x8BD438u))) goto loc_000B1ED4;  // 000B1BDF jbe 0x000B1ED4
    c.eax = 0x1u;  // 000B1BE5 mov eax, 0x01
    c.ecx = 0u;  // 000B1BEA xor ecx, ecx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W32(0x90A744u, c.ecx);  // 000B1BEE mov [0x0090A744], ecx
    W32(0x90A630u, c.eax);  // 000B1BF4 mov [0x0090A630], eax
    if ((ua & ub) == 0) goto loc_000B1C12;  // 000B1BF9 jz 0x000B1C12
    goto loc_000B1C00;  // 000B1BFB jmp 0x000B1C00
loc_000B1C00:
    c.eax = c.eax << 1u;  // 000B1C00 shl eax, 0x01
    c.ecx = c.ecx + 1u;  // 000B1C02 inc ecx
    if ((c.ebx & c.eax) != 0) goto loc_000B1C00;  // 000B1C05 jnz 0x000B1C00
    W32(0x90A630u, c.eax);  // 000B1C07 mov [0x0090A630], eax
    W32(0x90A744u, c.ecx);  // 000B1C0C mov [0x0090A744], ecx
loc_000B1C12:
    c.ebx = R32(c.ebp + 0xCu);  // 000B1C12 mov ebx, [ebp+0x0C]
    c.xmm[0] = M128(0x7CCBB0u);  // 000B1C15 movaps xmm0, [0x007CCBB0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 000B1C1C xorps xmm0, xmm1
    c.ecx = 0xCu;  // 000B1C1F mov ecx, 0x0C
    c.esi = c.ebx;  // 000B1C24 mov esi, ebx
    c.edi = c.esp + 0x110u;  // 000B1C26 lea edi, [esp+0x110]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B1C2D rep movsd
    c.xmm[5] = M128(c.esp + 0x120u);  // 000B1C2F movaps xmm5, [esp+0x120]
    c.xmm[3] = M128(c.esp + 0x110u);  // 000B1C37 movaps xmm3, [esp+0x110]
    c.xmm[4] = M128(c.esp + 0x130u);  // 000B1C3F movaps xmm4, [esp+0x130]
    c.ecx = R32(c.ebp + 0x8u);  // 000B1C47 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 000B1C4A mov edx, [ecx]
    c.xmm[1] = c.xmm[3];  // 000B1C4C movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000B1C4F shufps xmm1, xmm5, 0x44
    c.xmm[2] = c.xmm[1];  // 000B1C53 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[4], 0x08u);  // 000B1C56 shufps xmm2, xmm4, 0x08
    ShufPs(c.xmm[1], c.xmm[4], 0x5Du);  // 000B1C5A shufps xmm1, xmm4, 0x5D
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000B1C5E shufps xmm3, xmm5, 0xEE
    ShufPs(c.xmm[3], c.xmm[4], 0xA8u);  // 000B1C62 shufps xmm3, xmm4, 0xA8
    c.xmm[4] = c.xmm[0];  // 000B1C66 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000B1C69 shufps xmm4, xmm0, 0xAA
    MulPs(c.xmm[3], c.xmm[4]);  // 000B1C6D mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B1C70 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B1C73 shufps xmm4, xmm0, 0x55
    MulPs(c.xmm[1], c.xmm[4]);  // 000B1C77 mulps xmm1, xmm4
    c.eax = c.esp + 0xE0u;  // 000B1C7A lea eax, [esp+0xE0]
    c.xmm[4] = c.xmm[0];  // 000B1C81 movaps xmm4, xmm0
    Push(c, c.eax);  // 000B1C84 push eax
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000B1C85 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[4]);  // 000B1C89 mulps xmm2, xmm4
    c.eax = c.esp + 0x144u;  // 000B1C8C lea eax, [esp+0x144]
    AddPs(c.xmm[2], c.xmm[1]);  // 000B1C93 addps xmm2, xmm1
    AddPs(c.xmm[2], c.xmm[3]);  // 000B1C96 addps xmm2, xmm3
    Push(c, c.eax);  // 000B1C99 push eax
    M128(c.esp + 0xE8u) = c.xmm[2];  // 000B1C9A movaps [esp+0xE8], xmm2
    CallAt(c, R32(c.edx + 0x8u), 0x000B1CA5);  // 000B1CA2 call [edx+0x08]
    c.ecx = c.ebx;  // 000B1CA5 mov ecx, ebx
    c.edx = R32(c.ecx);  // 000B1CA7 mov edx, [ecx]
    W32(c.esp + 0x80u, c.edx);  // 000B1CA9 mov [esp+0x80], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B1CB0 mov edx, [ecx+0x04]
    W32(c.esp + 0x84u, c.edx);  // 000B1CB3 mov [esp+0x84], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B1CBA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B1CBD mov ecx, [ecx+0x0C]
    c.xmm[0] = M128(c.eax);  // 000B1CC0 movaps xmm0, [eax]
    W32(c.esp + 0x88u, c.edx);  // 000B1CC3 mov [esp+0x88], edx
    W32(c.esp + 0x8Cu, c.ecx);  // 000B1CCA mov [esp+0x8C], ecx
    c.edx = c.ebx + 0x10u;  // 000B1CD1 lea edx, [ebx+0x10]
    c.ecx = R32(c.edx);  // 000B1CD4 mov ecx, [edx]
    W32(c.esp + 0x90u, c.ecx);  // 000B1CD6 mov [esp+0x90], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B1CDD mov ecx, [edx+0x04]
    W32(c.esp + 0x94u, c.ecx);  // 000B1CE0 mov [esp+0x94], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B1CE7 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B1CEA mov edx, [edx+0x0C]
    W32(c.esp + 0x98u, c.ecx);  // 000B1CED mov [esp+0x98], ecx
    c.ecx = c.ebx + 0x20u;  // 000B1CF4 lea ecx, [ebx+0x20]
    W32(c.esp + 0x9Cu, c.edx);  // 000B1CF7 mov [esp+0x9C], edx
    c.edx = R32(c.ecx);  // 000B1CFE mov edx, [ecx]
    c.xmm[3] = M128(c.esp + 0x90u);  // 000B1D00 movaps xmm3, [esp+0x90]
    W32(c.esp + 0x70u, c.edx);  // 000B1D08 mov [esp+0x70], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B1D0C mov edx, [ecx+0x04]
    W32(c.esp + 0x74u, c.edx);  // 000B1D0F mov [esp+0x74], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B1D13 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B1D16 mov ecx, [ecx+0x0C]
    c.ebx = c.ebx + 0x30u;  // 000B1D19 add ebx, 0x30
    W32(c.esp + 0x78u, c.edx);  // 000B1D1C mov [esp+0x78], edx
    c.edx = R32(c.ebx);  // 000B1D20 mov edx, [ebx]
    W32(c.esp + 0x7Cu, c.ecx);  // 000B1D22 mov [esp+0x7C], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 000B1D26 mov ecx, [ebx+0x04]
    c.xmm[2] = M128(c.esp + 0x70u);  // 000B1D29 movaps xmm2, [esp+0x70]
    W32(c.esp + 0x60u, c.edx);  // 000B1D2E mov [esp+0x60], edx
    c.edx = R32(c.ebx + 0x8u);  // 000B1D32 mov edx, [ebx+0x08]
    c.xmm[1] = c.xmm[0];  // 000B1D35 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B1D38 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 000B1D3C mulps xmm2, xmm1
    W32(c.esp + 0x64u, c.ecx);  // 000B1D3F mov [esp+0x64], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 000B1D43 mov ecx, [ebx+0x0C]
    c.xmm[1] = c.xmm[0];  // 000B1D46 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 000B1D49 shufps xmm1, xmm0, 0x55
    W32(c.esp + 0x68u, c.edx);  // 000B1D4D mov [esp+0x68], edx
    W32(c.esp + 0x6Cu, c.ecx);  // 000B1D51 mov [esp+0x6C], ecx
    MulPs(c.xmm[3], c.xmm[1]);  // 000B1D55 mulps xmm3, xmm1
    c.edx = R32(0x90A744u);  // 000B1D58 mov edx, [0x0090A744]
    c.xmm[1] = c.xmm[0];  // 000B1D5E movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000B1D61 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x80u);  // 000B1D65 movaps xmm0, [esp+0x80]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B1D6D mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x60u);  // 000B1D70 movaps xmm1, [esp+0x60]
    c.edx = c.edx << 4u;  // 000B1D75 shl edx, 0x04
    AddPs(c.xmm[1], c.xmm[0]);  // 000B1D78 addps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[3]);  // 000B1D7B addps xmm1, xmm3
    c.edx = c.edx + 0x90A750u;  // 000B1D7E add edx, 0x90A750
    AddPs(c.xmm[1], c.xmm[2]);  // 000B1D84 addps xmm1, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 000B1D87 movaps [esp+0x10], xmm1
    c.eax = R32(c.esp + 0x10u);  // 000B1D8C mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 000B1D90 mov ecx, [esp+0x14]
    W32(c.edx, c.eax);  // 000B1D94 mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 000B1D96 mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 000B1D9A mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000B1D9D mov ecx, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 000B1DA1 mov [edx+0x08], eax
    c.eax = c.esp + 0x30u;  // 000B1DA4 lea eax, [esp+0x30]
    W32(c.edx + 0xCu, c.ecx);  // 000B1DA8 mov [edx+0x0C], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 000B1DAB mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 000B1DAE mov edx, [ecx]
    Push(c, c.eax);  // 000B1DB0 push eax
    c.eax = c.esp + 0x154u;  // 000B1DB1 lea eax, [esp+0x154]
    Push(c, c.eax);  // 000B1DB8 push eax
    CallAt(c, R32(c.edx + 0x8u), 0x000B1DBC);  // 000B1DB9 call [edx+0x08]
    c.esi = R32(0x90A744u);  // 000B1DBC mov esi, [0x0090A744]
    c.ebx = R32(c.eax);  // 000B1DC2 mov ebx, [eax]
    c.ecx = c.esi;  // 000B1DC4 mov ecx, esi
    c.ecx = c.ecx << 4u;  // 000B1DC6 shl ecx, 0x04
    c.xmm[1] = M128(c.ecx + 0x90A750u);  // 000B1DC9 movaps xmm1, [ecx+0x90A750]
    c.edx = c.ecx + 0x90A7D0u;  // 000B1DD0 lea edx, [ecx+0x90A7D0]
    c.edi = c.edx;  // 000B1DD6 mov edi, edx
    W32(c.edi, c.ebx);  // 000B1DD8 mov [edi], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000B1DDA mov ebx, [eax+0x04]
    W32(c.edi + 0x4u, c.ebx);  // 000B1DDD mov [edi+0x04], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000B1DE0 mov ebx, [eax+0x08]
    W32(c.edi + 0x8u, c.ebx);  // 000B1DE3 mov [edi+0x08], ebx
    c.eax = R32(c.eax + 0xCu);  // 000B1DE6 mov eax, [eax+0x0C]
    W32(c.edi + 0xCu, c.eax);  // 000B1DE9 mov [edi+0x0C], eax
    c.xmm[0] = M128(c.edx);  // 000B1DEC movaps xmm0, [edx]
    SubPs(c.xmm[1], c.xmm[0]);  // 000B1DEF subps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 000B1DF2 movaps xmm0, [esp+0x30]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B1DF7 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B1DFA movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B1DFD movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B1E00 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B1E04 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B1E08 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B1E0C addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 000B1E10 movss xmm2, dword ptr [esp+0x2C]
    M128(c.esp + 0xC0u) = c.xmm[0];  // 000B1E16 movaps [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 000B1E1E movss xmm0, dword ptr [esp+0xC0]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    M128(c.esp + 0x50u) = c.xmm[1];  // 000B1E2E movaps [esp+0x50], xmm1
    if (!(fa > fb)) goto loc_000B1E52;  // 000B1E33 jbe 0x000B1E52
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 000B1E35 movss xmm3, dword ptr [esp+0x48]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 000B1E3B mulss xmm0, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000B1E3F mulss xmm3, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_000B1E52;  // 000B1E46 jbe 0x000B1E52
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000B1E48 divss xmm0, xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000B1E4C movss [esp+0x48], xmm0
loc_000B1E52:
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 000B1E52 movss xmm0, dword ptr [esp+0x48]
    if (c.xmm[0].f[0] > F(c.ebp + 0x18u)) {  // 000B1E5C jbe 0x000B1E69
        SetLow8(c.eax, uint32_t(R8(c.ebp + 0x1Cu)));  // 000B1E5E mov al, byte ptr [ebp+0x1C]
        if ((c.eax & 0xFF) == 0) goto loc_000B225D;  // 000B1E63 jz 0x000B225D
    }
    c.edx = R32(c.esp + 0x44u);  // 000B1E69 mov edx, [esp+0x44]
    if (c.edx != 0) {  // 000B1E6F jz 0x000B1E82
        LoadSS(c, 3, R32(0x8BD43Cu));  // 000B1E71 movss xmm3, dword ptr [0x008BD43C]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000B1E79 mulss xmm3, xmm2
        if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_000B1ECB;  // 000B1E80 jnbe 0x000B1ECB
    }
    SetLow8(c.eax, uint32_t(R8(0x90A740u)));  // 000B1E82 mov al, byte ptr [0x0090A740]
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_000B1EE9;  // 000B1E89 jz 0x000B1EE9
    c.xmm[2] = M128(0x90A790u);  // 000B1E8B movaps xmm2, [0x0090A790]
    c.xmm[0] = c.xmm[1];  // 000B1E92 movaps xmm0, xmm1
    SubPs(c.xmm[0], c.xmm[2]);  // 000B1E95 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 000B1E98 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 000B1E9B movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B1E9E movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B1EA1 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B1EA5 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B1EA9 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B1EAD addss xmm0, xmm2
    LoadSS(c, 2, R32(0x83ED50u));  // 000B1EB1 movss xmm2, dword ptr [0x0083ED50]
    M128(c.esp + 0x100u) = c.xmm[0];  // 000B1EB9 movaps [esp+0x100], xmm0
    if (!(c.xmm[2].f[0] > F(c.esp + 0x100u))) goto loc_000B1EF1;  // 000B1EC9 jbe 0x000B1EF1
loc_000B1ECB:
    c.ebx = R32(0x90A748u);  // 000B1ECB mov ebx, [0x0090A748]
loc_000B1ED1:
    c.eax = R32(c.ebp + 0x14u);  // 000B1ED1 mov eax, [ebp+0x14]
loc_000B1ED4:
    f_B1ED7 = c.ebx != 0xFu;  // 000B1ED4 cmp ebx, 0x0F (the flags 000B1ED7 uses)
loc_000B1ED7:
    if (f_B1ED7) goto loc_000B22C8;  // 000B1ED7 jnz 0x000B22C8
loc_000B1EDD:
    c.eax = 0x2u;  // 000B1EDD mov eax, 0x02
    c.edi = Pop(c);  // 000B1EE2 pop edi
    c.esi = Pop(c);  // 000B1EE3 pop esi
    c.ebx = Pop(c);  // 000B1EE4 pop ebx
    c.esp = c.ebp;  // 000B1EE5 mov esp, ebp
    c.ebp = Pop(c);  // 000B1EE7 pop ebp
    return Ret(c);  // 000B1EE8 ret
loc_000B1EE9:
    LoadSS(c, 2, R32(0x83ED50u));  // 000B1EE9 movss xmm2, dword ptr [0x0083ED50]
loc_000B1EF1:
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 000B1EF3 jz 0x000B1F2D
        c.xmm[3] = M128(0x90A7A0u);  // 000B1EF5 movaps xmm3, [0x0090A7A0]
        c.xmm[0] = c.xmm[1];  // 000B1EFC movaps xmm0, xmm1
        SubPs(c.xmm[0], c.xmm[3]);  // 000B1EFF subps xmm0, xmm3
        MulPs(c.xmm[0], c.xmm[0]);  // 000B1F02 mulps xmm0, xmm0
        c.xmm[3] = c.xmm[0];  // 000B1F05 movaps xmm3, xmm0
        c.xmm[4] = c.xmm[0];  // 000B1F08 movaps xmm4, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B1F0B shufps xmm3, xmm0, 0xAA
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B1F0F shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B1F13 addss xmm0, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B1F17 addss xmm0, xmm3
        M128(c.esp + 0xA0u) = c.xmm[0];  // 000B1F1B movaps [esp+0xA0], xmm0
        if (c.xmm[2].f[0] > F(c.esp + 0xA0u)) goto loc_000B1ECB;  // 000B1F2B jnbe 0x000B1ECB
    }
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 000B1F2F jz 0x000B1F6D
        c.xmm[3] = M128(0x90A7B0u);  // 000B1F31 movaps xmm3, [0x0090A7B0]
        c.xmm[0] = c.xmm[1];  // 000B1F38 movaps xmm0, xmm1
        SubPs(c.xmm[0], c.xmm[3]);  // 000B1F3B subps xmm0, xmm3
        MulPs(c.xmm[0], c.xmm[0]);  // 000B1F3E mulps xmm0, xmm0
        c.xmm[3] = c.xmm[0];  // 000B1F41 movaps xmm3, xmm0
        c.xmm[4] = c.xmm[0];  // 000B1F44 movaps xmm4, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B1F47 shufps xmm3, xmm0, 0xAA
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B1F4B shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B1F4F addss xmm0, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B1F53 addss xmm0, xmm3
        M128(c.esp + 0xF0u) = c.xmm[0];  // 000B1F57 movaps [esp+0xF0], xmm0
        if (c.xmm[2].f[0] > F(c.esp + 0xF0u)) goto loc_000B1ECB;  // 000B1F67 jnbe 0x000B1ECB
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 000B1F6F jz 0x000B1FAD
        c.xmm[0] = M128(0x90A7C0u);  // 000B1F71 movaps xmm0, [0x0090A7C0]
        SubPs(c.xmm[1], c.xmm[0]);  // 000B1F78 subps xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 000B1F7B movaps xmm0, xmm1
        MulPs(c.xmm[0], c.xmm[0]);  // 000B1F7E mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 000B1F81 movaps xmm1, xmm0
        c.xmm[3] = c.xmm[0];  // 000B1F84 movaps xmm3, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B1F87 shufps xmm1, xmm0, 0xAA
        ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B1F8B shufps xmm3, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B1F8F addss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B1F93 addss xmm0, xmm1
        M128(c.esp + 0xB0u) = c.xmm[0];  // 000B1F97 movaps [esp+0xB0], xmm0
        if (c.xmm[2].f[0] > F(c.esp + 0xB0u)) goto loc_000B1ECB;  // 000B1FA7 jnbe 0x000B1ECB
    }
    c.eax = R32(c.esp + 0x50u);  // 000B1FAD mov eax, [esp+0x50]
    c.esi = R32(0x90A630u);  // 000B1FB1 mov esi, [0x0090A630]
    c.ebx = R32(0x90A748u);  // 000B1FB7 mov ebx, [0x0090A748]
    c.ecx = c.ecx + 0x90A790u;  // 000B1FBD lea ecx, [ecx+0x90A790]
    W32(c.ecx, c.eax);  // 000B1FC3 mov [ecx], eax
    c.eax = R32(c.esp + 0x54u);  // 000B1FC5 mov eax, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 000B1FC9 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x58u);  // 000B1FCC mov eax, [esp+0x58]
    c.edi = c.esi;  // 000B1FD0 mov edi, esi
    c.edi = c.edi | c.ebx;  // 000B1FD2 or edi, ebx
    W32(c.ecx + 0x8u, c.eax);  // 000B1FD4 mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000B1FD7 mov eax, [esp+0x5C]
    c.edx = c.edx + 1u;  // 000B1FDB inc edx
    ua = c.edx; ub = 0x14u;
    W32(c.ecx + 0xCu, c.eax);  // 000B1FDF mov [ecx+0x0C], eax
    W32(0x90A740u, c.edi);  // 000B1FE2 mov [0x0090A740], edi
    W32(c.esp + 0x44u, c.edx);  // 000B1FE8 mov [esp+0x44], edx
    if (ua > ub) goto loc_000B1ED1;  // 000B1FEC jnbe 0x000B1ED1
    CallAt(c, 0x000B16B0, 0x000B1FF7);  // 000B1FF2 call 0x000B16B0
    c.eax = c.ebx;  // 000B1FF7 mov eax, ebx
    f_B1FFF = c.ebx == 0;  // 000B1FF9 test ebx, ebx (the flags 000B1FFF uses)
loc_000B1FFB:
    W32(c.esp + 0x40u, c.eax);  // 000B1FFB mov [esp+0x40], eax
    if (f_B1FFF) goto loc_000B218D;  // 000B1FFF jz 0x000B218D
    c.ecx = c.eax;  // 000B2005 mov ecx, eax
    c.ecx = c.ecx & c.ebx;  // 000B2007 and ecx, ebx
    if (c.ecx != c.eax) goto loc_000B2060;  // 000B200B jnz 0x000B2060
    c.eax = c.eax | c.esi;  // 000B200D or eax, esi
    c.ecx = 0u;  // 000B200F xor ecx, ecx
    c.edx = 0x1u;  // 000B2011 mov edx, 0x01
loc_000B2016:
    if ((c.edi & c.edx) == 0) goto loc_000B204C;  // 000B2018 jz 0x000B204C
    if ((c.eax & c.edx) != 0) {  // 000B201C jz 0x000B2033
        LoadSS(c, 0, R32(0x83EB4Cu));  // 000B201E movss xmm0, dword ptr [0x0083EB4C]
        c.edi = c.ecx + c.eax * 4;  // 000B2026 lea edi, [ecx+eax*4]
        f_B204A = c.xmm[0].f[0] > F(c.edi * 4 + 0x90A640u);  // 000B2029 comiss xmm0, [edi*4+0x90A640] (the flags 000B204A uses)
        goto loc_000B204A;  // 000B2031 jmp 0x000B204A
    }
    c.edi = c.edx;  // 000B2033 mov edi, edx
    c.edi = c.edi | c.eax;  // 000B2035 or edi, eax
    c.edi = c.ecx + c.edi * 4;  // 000B2037 lea edi, [ecx+edi*4]
    LoadSS(c, 0, R32(c.edi * 4 + 0x90A640u));  // 000B203A movss xmm0, dword ptr [edi*4+0x90A640]
    f_B204A = c.xmm[0].f[0] > F(0x83EAFCu);  // 000B2043 comiss xmm0, [0x0083EAFC] (the flags 000B204A uses)
loc_000B204A:
    if (f_B204A) goto loc_000B205C;  // 000B204A jnbe 0x000B205C
loc_000B204C:
    c.ecx = c.ecx + 1u;  // 000B204C inc ecx
    c.edx = c.edx << 1u;  // 000B204D shl edx, 0x01
    if (int32_t(c.ecx) >= int32_t(0x4u)) goto loc_000B2069;  // 000B2052 jnl 0x000B2069
    c.edi = R32(0x90A740u);  // 000B2054 mov edi, [0x0090A740]
    goto loc_000B2016;  // 000B205A jmp 0x000B2016
loc_000B205C:
    c.eax = R32(c.esp + 0x40u);  // 000B205C mov eax, [esp+0x40]
loc_000B2060:
    c.edi = R32(0x90A740u);  // 000B2060 mov edi, [0x0090A740]
    c.eax = c.eax - 1u;  // 000B2066 dec eax
    f_B1FFF = c.eax == 0;  // 000B2066 dec eax (the flags 000B1FFF uses)
    goto loc_000B1FFB;  // 000B2067 jmp 0x000B1FFB
loc_000B2069:
    c.edx = R32(0x7CCC10u);  // 000B2069 mov edx, [0x007CCC10]
    c.ebx = R32(c.esp + 0x40u);  // 000B206F mov ebx, [esp+0x40]
    c.eax = R32(0x7CCC14u);  // 000B2073 mov eax, [0x007CCC14]
    c.ecx = R32(0x7CCC18u);  // 000B2078 mov ecx, [0x007CCC18]
    c.xmm[2] = X86Xmm{};  // 000B207E xorps xmm2, xmm2
    c.ebx = c.ebx | c.esi;  // 000B2081 or ebx, esi
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x30u, c.edx);  // 000B2086 mov [esp+0x30], edx
    c.edx = R32(0x7CCC1Cu);  // 000B208A mov edx, [0x007CCC1C]
    W32(0x90A748u, c.ebx);  // 000B2090 mov [0x0090A748], ebx
    W32(c.esp + 0x34u, c.eax);  // 000B2096 mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.ecx);  // 000B209A mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000B209E mov [esp+0x3C], edx
    if ((ua & ub) != 0) {  // 000B20A2 jz 0x000B20D5
        c.xmm[1] = M128(0x90A790u);  // 000B20A4 movaps xmm1, [0x0090A790]
        c.eax = c.ebx;  // 000B20AB mov eax, ebx
        c.eax = c.eax << 4u;  // 000B20AD shl eax, 0x04
        LoadSS(c, 2, R32(c.eax + 0x90A640u));  // 000B20B0 movss xmm2, dword ptr [eax+0x90A640]
        c.eax = c.eax + 0x90A640u;  // 000B20B8 lea eax, [eax+0x90A640]
        c.xmm[0].u[0] = c.xmm[2].u[0];  // 000B20BE movss xmm0, xmm2
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B20C2 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 000B20C6 mulps xmm1, xmm0
        c.xmm[0] = M128(0x7CCC10u);  // 000B20C9 movaps xmm0, [0x007CCC10]
        AddPs(c.xmm[0], c.xmm[1]);  // 000B20D0 addps xmm0, xmm1
        goto loc_000B20DA;  // 000B20D3 jmp 0x000B20DA
    }
    c.xmm[0] = M128(c.esp + 0x30u);  // 000B20D5 movaps xmm0, [esp+0x30]
loc_000B20DA:
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 000B20DD jz 0x000B210B
        c.xmm[3] = M128(0x90A7A0u);  // 000B20DF movaps xmm3, [0x0090A7A0]
        c.ecx = c.ebx;  // 000B20E6 mov ecx, ebx
        c.ecx = c.ecx << 4u;  // 000B20E8 shl ecx, 0x04
        LoadSS(c, 1, R32(c.ecx + 0x90A644u));  // 000B20EB movss xmm1, dword ptr [ecx+0x90A644]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ecx + 0x90A644u));  // 000B20F3 addss xmm2, [ecx+0x90A644]
        c.eax = c.ecx + 0x90A644u;  // 000B20FB lea eax, [ecx+0x90A644]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2101 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[3], c.xmm[1]);  // 000B2105 mulps xmm3, xmm1
        AddPs(c.xmm[0], c.xmm[3]);  // 000B2108 addps xmm0, xmm3
    }
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 000B210E jz 0x000B213C
        c.xmm[3] = M128(0x90A7B0u);  // 000B2110 movaps xmm3, [0x0090A7B0]
        c.edx = c.ebx;  // 000B2117 mov edx, ebx
        c.edx = c.edx << 4u;  // 000B2119 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x90A648u));  // 000B211C movss xmm1, dword ptr [edx+0x90A648]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.edx + 0x90A648u));  // 000B2124 addss xmm2, [edx+0x90A648]
        c.eax = c.edx + 0x90A648u;  // 000B212C lea eax, [edx+0x90A648]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2132 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[3], c.xmm[1]);  // 000B2136 mulps xmm3, xmm1
        AddPs(c.xmm[0], c.xmm[3]);  // 000B2139 addps xmm0, xmm3
    }
    if (((c.ebx & 0xFF) & 0x8u) != 0) {  // 000B213F jz 0x000B216D
        c.xmm[3] = M128(0x90A7C0u);  // 000B2141 movaps xmm3, [0x0090A7C0]
        c.eax = c.ebx;  // 000B2148 mov eax, ebx
        c.eax = c.eax << 4u;  // 000B214A shl eax, 0x04
        LoadSS(c, 1, R32(c.eax + 0x90A64Cu));  // 000B214D movss xmm1, dword ptr [eax+0x90A64C]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x90A64Cu));  // 000B2155 addss xmm2, [eax+0x90A64C]
        c.eax = c.eax + 0x90A64Cu;  // 000B215D lea eax, [eax+0x90A64C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2163 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[3], c.xmm[1]);  // 000B2167 mulps xmm3, xmm1
        AddPs(c.xmm[0], c.xmm[3]);  // 000B216A addps xmm0, xmm3
    }
    LoadSS(c, 1, R32(0x83EB20u));  // 000B216D movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000B2175 divss xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2179 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B217D mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000B2180 movaps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 000B2183 movaps [esp+0x30], xmm1
    goto loc_000B2203;  // 000B2188 jmp 0x000B2203
loc_000B218D:
    LoadSS(c, 0, R32(0x83EB4Cu));  // 000B218D movss xmm0, dword ptr [0x0083EB4C]
    c.xmm[1] = X86Xmm{};  // 000B2195 xorps xmm1, xmm1
    c.eax = 0u;  // 000B2198 xor eax, eax
    c.ecx = 0x1u;  // 000B219A mov ecx, 0x01
loc_000B21A0:
    if ((c.edi & c.ecx) == 0) goto loc_000B21CE;  // 000B21A2 jz 0x000B21CE
    if ((c.esi & c.ecx) != 0) {  // 000B21A6 jz 0x000B21B5
        c.edx = c.eax + c.esi * 4;  // 000B21A8 lea edx, [eax+esi*4]
        f_B21C8 = c.xmm[0].f[0] > F(c.edx * 4 + 0x90A640u);  // 000B21AB comiss xmm0, [edx*4+0x90A640] (the flags 000B21C8 uses)
        goto loc_000B21C8;  // 000B21B3 jmp 0x000B21C8
    }
    c.edx = c.ecx;  // 000B21B5 mov edx, ecx
    c.edx = c.edx | c.esi;  // 000B21B7 or edx, esi
    c.edx = c.eax + c.edx * 4;  // 000B21B9 lea edx, [eax+edx*4]
    LoadSS(c, 2, R32(c.edx * 4 + 0x90A640u));  // 000B21BC movss xmm2, dword ptr [edx*4+0x90A640]
    f_B21C8 = c.xmm[2].f[0] > c.xmm[1].f[0];  // 000B21C5 comiss xmm2, xmm1 (the flags 000B21C8 uses)
loc_000B21C8:
    if (f_B21C8) goto loc_000B1EDD;  // 000B21C8 jnbe 0x000B1EDD
loc_000B21CE:
    c.eax = c.eax + 1u;  // 000B21CE inc eax
    c.ecx = c.ecx << 1u;  // 000B21CF shl ecx, 0x01
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_000B21A0;  // 000B21D4 jl 0x000B21A0
    c.eax = R32(c.esp + 0x50u);  // 000B21D6 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 000B21DA mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 000B21DE mov edx, [esp+0x58]
    W32(c.esp + 0x30u, c.eax);  // 000B21E2 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000B21E6 mov eax, [esp+0x5C]
    c.ebx = c.esi;  // 000B21EA mov ebx, esi
    W32(c.esp + 0x34u, c.ecx);  // 000B21EC mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000B21F0 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 000B21F4 mov [esp+0x3C], eax
    c.xmm[1] = M128(c.esp + 0x30u);  // 000B21F8 movaps xmm1, [esp+0x30]
    W32(0x90A748u, c.ebx);  // 000B21FD mov [0x0090A748], ebx
loc_000B2203:
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 000B2203 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[0] = c.xmm[1];  // 000B2209 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B220C mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000B220F movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000B2212 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B2215 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B2219 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B221D addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B2221 addss xmm0, xmm3
    M128(c.esp + 0xD0u) = c.xmm[0];  // 000B2225 movaps [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD0u));  // 000B222D movss xmm0, dword ptr [esp+0xD0]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000B2239 movss [esp+0x2C], xmm0
    if (fa > fb) {  // 000B223F jbe 0x000B224C
        if (R32(c.esp + 0x44u) > 0x1u) goto loc_000B1EDD;  // 000B2246 jnbe 0x000B1EDD
    }
    ua = c.ebx; ub = 0xFu;
    f_B1ED7 = c.ebx != 0xFu;  // 000B224C cmp ebx, 0x0F (the flags 000B1ED7 uses)
    c.eax = R32(c.ebp + 0x14u);  // 000B224F mov eax, [ebp+0x14]
    if (int32_t(ua) >= int32_t(ub)) goto loc_000B1ED7;  // 000B2252 jnl 0x000B1ED7
    goto loc_000B1BD2;  // 000B2258 jmp 0x000B1BD2
loc_000B225D:
    c.eax = R32(c.ebp + 0x14u);  // 000B225D mov eax, [ebp+0x14]
    c.esi = c.esi << 4u;  // 000B2260 shl esi, 0x04
    c.edx = c.eax;  // 000B2263 mov edx, eax
    c.ecx = c.esi + 0x90A750u;  // 000B2265 lea ecx, [esi+0x90A750]
    c.edi = R32(c.ecx);  // 000B226B mov edi, [ecx]
    W32(c.edx, c.edi);  // 000B226D mov [edx], edi
    c.edi = R32(c.ecx + 0x4u);  // 000B226F mov edi, [ecx+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000B2272 mov [edx+0x04], edi
    c.edi = R32(c.ecx + 0x8u);  // 000B2275 mov edi, [ecx+0x08]
    W32(c.edx + 0x8u, c.edi);  // 000B2278 mov [edx+0x08], edi
    c.ecx = R32(c.ecx + 0xCu);  // 000B227B mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000B227E mov [edx+0x0C], ecx
    c.edx = c.esi + 0x90A7D0u;  // 000B2281 lea edx, [esi+0x90A7D0]
    c.ecx = R32(c.edx);  // 000B2287 mov ecx, [edx]
    c.eax = c.eax + 0x10u;  // 000B2289 add eax, 0x10
    W32(c.eax, c.ecx);  // 000B228C mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B228E mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 000B2291 mov [eax+0x04], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B2294 mov ecx, [edx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 000B2297 mov [eax+0x08], ecx
    c.edx = R32(c.edx + 0xCu);  // 000B229A mov edx, [edx+0x0C]
    c.ecx = R32(c.esp + 0x30u);  // 000B229D mov ecx, [esp+0x30]
    W32(c.eax + 0xCu, c.edx);  // 000B22A1 mov [eax+0x0C], edx
    c.eax = R32(c.esp + 0x4Cu);  // 000B22A4 mov eax, [esp+0x4C]
    c.edx = R32(c.esp + 0x34u);  // 000B22A8 mov edx, [esp+0x34]
    W32(c.eax, c.ecx);  // 000B22AC mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000B22AE mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 000B22B2 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 000B22B5 mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 000B22B9 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 000B22BC mov [eax+0x0C], edx
loc_000B22BF:
    c.eax = 0u;  // 000B22BF xor eax, eax
    c.edi = Pop(c);  // 000B22C1 pop edi
    c.esi = Pop(c);  // 000B22C2 pop esi
    c.ebx = Pop(c);  // 000B22C3 pop ebx
    c.esp = c.ebp;  // 000B22C4 mov esp, ebp
    c.ebp = Pop(c);  // 000B22C6 pop ebp
    return Ret(c);  // 000B22C7 ret
loc_000B22C8:
    ua = (c.ebx & 0xFF); ub = 0x1u;
    c.esi = R32(0x7CCD90u);  // 000B22CB mov esi, [0x007CCD90]
    c.xmm[0] = X86Xmm{};  // 000B22D1 xorps xmm0, xmm0
    c.edx = c.eax;  // 000B22D4 mov edx, eax
    W32(c.edx, c.esi);  // 000B22D6 mov [edx], esi
    c.esi = R32(0x7CCD94u);  // 000B22D8 mov esi, [0x007CCD94]
    W32(c.edx + 0x4u, c.esi);  // 000B22DE mov [edx+0x04], esi
    c.esi = R32(0x7CCD98u);  // 000B22E1 mov esi, [0x007CCD98]
    W32(c.edx + 0x8u, c.esi);  // 000B22E7 mov [edx+0x08], esi
    c.esi = R32(0x7CCD9Cu);  // 000B22EA mov esi, [0x007CCD9C]
    W32(c.edx + 0xCu, c.esi);  // 000B22F0 mov [edx+0x0C], esi
    c.esi = R32(0x7CCD90u);  // 000B22F3 mov esi, [0x007CCD90]
    c.ecx = c.eax + 0x10u;  // 000B22F9 lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 000B22FC mov edx, ecx
    W32(c.edx, c.esi);  // 000B22FE mov [edx], esi
    c.esi = R32(0x7CCD94u);  // 000B2300 mov esi, [0x007CCD94]
    W32(c.edx + 0x4u, c.esi);  // 000B2306 mov [edx+0x04], esi
    c.esi = R32(0x7CCD98u);  // 000B2309 mov esi, [0x007CCD98]
    W32(c.edx + 0x8u, c.esi);  // 000B230F mov [edx+0x08], esi
    c.esi = R32(0x7CCD9Cu);  // 000B2312 mov esi, [0x007CCD9C]
    W32(c.edx + 0xCu, c.esi);  // 000B2318 mov [edx+0x0C], esi
    if ((ua & ub) != 0) {  // 000B231B jz 0x000B23A8
        c.xmm[2] = M128(0x90A750u);  // 000B2321 movaps xmm2, [0x0090A750]
        c.esi = c.eax;  // 000B2328 mov esi, eax
        c.edi = R32(c.esi);  // 000B232A mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000B232C mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000B2330 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000B2333 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000B2337 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000B233A mov esi, [esi+0x0C]
        c.edx = c.ebx;  // 000B233D mov edx, ebx
        c.edx = c.edx << 4u;  // 000B233F shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x90A640u));  // 000B2342 movss xmm0, dword ptr [edx+0x90A640]
        W32(c.esp + 0x1Cu, c.esi);  // 000B234A mov [esp+0x1C], esi
        c.edx = c.edx + 0x90A640u;  // 000B234E lea edx, [edx+0x90A640]
        W32(c.esp + 0x18u, c.edi);  // 000B2354 mov [esp+0x18], edi
        c.xmm[1].u[0] = c.xmm[0].u[0];  // 000B2358 movss xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B235C shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B2360 mulps xmm2, xmm1
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B2363 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B2368 addps xmm1, xmm2
        M128(c.eax) = c.xmm[1];  // 000B236B movaps [eax], xmm1
        LoadSS(c, 1, R32(c.edx));  // 000B236E movss xmm1, dword ptr [edx]
        c.xmm[2] = M128(0x90A7D0u);  // 000B2372 movaps xmm2, [0x0090A7D0]
        c.esi = c.ecx;  // 000B2379 mov esi, ecx
        c.edi = R32(c.esi);  // 000B237B mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000B237D mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000B2381 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000B2384 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000B2388 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000B238B mov esi, [esi+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B238E shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B2392 mulps xmm2, xmm1
        W32(c.esp + 0x18u, c.edi);  // 000B2395 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.esi);  // 000B2399 mov [esp+0x1C], esi
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B239D movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B23A2 addps xmm1, xmm2
        M128(c.ecx) = c.xmm[1];  // 000B23A5 movaps [ecx], xmm1
    }
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 000B23AB jz 0x000B243C
        c.xmm[2] = M128(0x90A760u);  // 000B23B1 movaps xmm2, [0x0090A760]
        c.esi = c.eax;  // 000B23B8 mov esi, eax
        c.edi = R32(c.esi);  // 000B23BA mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000B23BC mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000B23C0 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000B23C3 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000B23C7 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000B23CA mov esi, [esi+0x0C]
        c.edx = c.ebx;  // 000B23CD mov edx, ebx
        W32(c.esp + 0x1Cu, c.esi);  // 000B23CF mov [esp+0x1C], esi
        c.edx = c.edx << 4u;  // 000B23D3 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x90A644u));  // 000B23D6 movss xmm1, dword ptr [edx+0x90A644]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + 0x90A644u));  // 000B23DE addss xmm0, [edx+0x90A644]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B23E6 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B23EA mulps xmm2, xmm1
        c.edx = c.edx + 0x90A644u;  // 000B23ED lea edx, [edx+0x90A644]
        W32(c.esp + 0x18u, c.edi);  // 000B23F3 mov [esp+0x18], edi
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B23F7 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B23FC addps xmm1, xmm2
        M128(c.eax) = c.xmm[1];  // 000B23FF movaps [eax], xmm1
        LoadSS(c, 1, R32(c.edx));  // 000B2402 movss xmm1, dword ptr [edx]
        c.xmm[2] = M128(0x90A7E0u);  // 000B2406 movaps xmm2, [0x0090A7E0]
        c.esi = c.ecx;  // 000B240D mov esi, ecx
        c.edi = R32(c.esi);  // 000B240F mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000B2411 mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000B2415 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000B2418 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000B241C mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000B241F mov esi, [esi+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2422 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B2426 mulps xmm2, xmm1
        W32(c.esp + 0x18u, c.edi);  // 000B2429 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.esi);  // 000B242D mov [esp+0x1C], esi
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B2431 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B2436 addps xmm1, xmm2
        M128(c.ecx) = c.xmm[1];  // 000B2439 movaps [ecx], xmm1
    }
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 000B243F jz 0x000B24D0
        c.xmm[2] = M128(0x90A770u);  // 000B2445 movaps xmm2, [0x0090A770]
        c.esi = c.eax;  // 000B244C mov esi, eax
        c.edi = R32(c.esi);  // 000B244E mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000B2450 mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000B2454 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000B2457 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000B245B mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000B245E mov esi, [esi+0x0C]
        c.edx = c.ebx;  // 000B2461 mov edx, ebx
        W32(c.esp + 0x1Cu, c.esi);  // 000B2463 mov [esp+0x1C], esi
        c.edx = c.edx << 4u;  // 000B2467 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x90A648u));  // 000B246A movss xmm1, dword ptr [edx+0x90A648]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + 0x90A648u));  // 000B2472 addss xmm0, [edx+0x90A648]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B247A shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B247E mulps xmm2, xmm1
        c.edx = c.edx + 0x90A648u;  // 000B2481 lea edx, [edx+0x90A648]
        W32(c.esp + 0x18u, c.edi);  // 000B2487 mov [esp+0x18], edi
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B248B movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B2490 addps xmm1, xmm2
        M128(c.eax) = c.xmm[1];  // 000B2493 movaps [eax], xmm1
        LoadSS(c, 1, R32(c.edx));  // 000B2496 movss xmm1, dword ptr [edx]
        c.xmm[2] = M128(0x90A7F0u);  // 000B249A movaps xmm2, [0x0090A7F0]
        c.esi = c.ecx;  // 000B24A1 mov esi, ecx
        c.edi = R32(c.esi);  // 000B24A3 mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000B24A5 mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000B24A9 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000B24AC mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000B24B0 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000B24B3 mov esi, [esi+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B24B6 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B24BA mulps xmm2, xmm1
        W32(c.esp + 0x18u, c.edi);  // 000B24BD mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.esi);  // 000B24C1 mov [esp+0x1C], esi
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B24C5 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B24CA addps xmm1, xmm2
        M128(c.ecx) = c.xmm[1];  // 000B24CD movaps [ecx], xmm1
    }
    if (((c.ebx & 0xFF) & 0x8u) != 0) {  // 000B24D3 jz 0x000B2562
        c.xmm[2] = M128(0x90A780u);  // 000B24D9 movaps xmm2, [0x0090A780]
        c.edx = c.eax;  // 000B24E0 mov edx, eax
        c.esi = R32(c.edx);  // 000B24E2 mov esi, [edx]
        W32(c.esp + 0x10u, c.esi);  // 000B24E4 mov [esp+0x10], esi
        c.esi = R32(c.edx + 0x4u);  // 000B24E8 mov esi, [edx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 000B24EB mov [esp+0x14], esi
        c.esi = R32(c.edx + 0x8u);  // 000B24EF mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000B24F2 mov edx, [edx+0x0C]
        W32(c.esp + 0x1Cu, c.edx);  // 000B24F5 mov [esp+0x1C], edx
        c.ebx = c.ebx << 4u;  // 000B24F9 shl ebx, 0x04
        LoadSS(c, 1, R32(c.ebx + 0x90A64Cu));  // 000B24FC movss xmm1, dword ptr [ebx+0x90A64C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x90A64Cu));  // 000B2504 addss xmm0, [ebx+0x90A64C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B250C shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B2510 mulps xmm2, xmm1
        c.ebx = c.ebx + 0x90A64Cu;  // 000B2513 lea ebx, [ebx+0x90A64C]
        W32(c.esp + 0x18u, c.esi);  // 000B2519 mov [esp+0x18], esi
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B251D movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B2522 addps xmm1, xmm2
        M128(c.eax) = c.xmm[1];  // 000B2525 movaps [eax], xmm1
        LoadSS(c, 1, R32(c.ebx));  // 000B2528 movss xmm1, dword ptr [ebx]
        c.xmm[2] = M128(0x90A800u);  // 000B252C movaps xmm2, [0x0090A800]
        c.edx = c.ecx;  // 000B2533 mov edx, ecx
        c.esi = R32(c.edx);  // 000B2535 mov esi, [edx]
        W32(c.esp + 0x10u, c.esi);  // 000B2537 mov [esp+0x10], esi
        c.esi = R32(c.edx + 0x4u);  // 000B253B mov esi, [edx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 000B253E mov [esp+0x14], esi
        c.esi = R32(c.edx + 0x8u);  // 000B2542 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000B2545 mov edx, [edx+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2548 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 000B254C mulps xmm2, xmm1
        W32(c.esp + 0x18u, c.esi);  // 000B254F mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.edx);  // 000B2553 mov [esp+0x1C], edx
        c.xmm[1] = M128(c.esp + 0x10u);  // 000B2557 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[2]);  // 000B255C addps xmm1, xmm2
        M128(c.ecx) = c.xmm[1];  // 000B255F movaps [ecx], xmm1
    }
    LoadSS(c, 1, R32(0x83EB20u));  // 000B2562 movss xmm1, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x34u);  // 000B256A mov edx, [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000B256E divss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000B2572 movaps xmm0, xmm1
    c.xmm[1] = M128(c.eax);  // 000B2575 movaps xmm1, [eax]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B2578 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B257C mulps xmm1, xmm0
    M128(c.eax) = c.xmm[1];  // 000B257F movaps [eax], xmm1
    c.xmm[1] = M128(c.ecx);  // 000B2582 movaps xmm1, [ecx]
    c.eax = R32(c.esp + 0x4Cu);  // 000B2585 mov eax, [esp+0x4C]
    MulPs(c.xmm[1], c.xmm[0]);  // 000B2589 mulps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 000B258C movss xmm0, dword ptr [esp+0x2C]
    fa = c.xmm[0].f[0]; fb = F(c.ebp + 0x18u);
    M128(c.ecx) = c.xmm[1];  // 000B2596 movaps [ecx], xmm1
    c.ecx = R32(c.esp + 0x30u);  // 000B2599 mov ecx, [esp+0x30]
    W32(c.eax, c.ecx);  // 000B259D mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000B259F mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 000B25A3 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 000B25A6 mov edx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 000B25AA mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 000B25AD mov [eax+0x0C], edx
    if (fa > fb) goto loc_000B22BF;  // 000B25B0 jnbe 0x000B22BF
    c.edi = Pop(c);  // 000B25B6 pop edi
    c.esi = Pop(c);  // 000B25B7 pop esi
    c.eax = 0x1u;  // 000B25B8 mov eax, 0x01
    c.ebx = Pop(c);  // 000B25BD pop ebx
    c.esp = c.ebp;  // 000B25BE mov esp, ebp
    c.ebp = Pop(c);  // 000B25C0 pop ebp
    return Ret(c);  // 000B25C1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000AD140) { decomp::PhysBox_ClipSegmentSimd(ctx); }
DECOMP_FUNC(000AE970) { decomp::PhysShape_SupportSimd(ctx); }
DECOMP_FUNC(000B0A00) { decomp::Phys_ShapesOverlapGjk(ctx); }
DECOMP_FUNC(000B0F70) { decomp::PhysBox_IntersectSegmentInFrame(ctx); }
DECOMP_FUNC(000B1B40) { decomp::Gjk_ClosestPoints(ctx); }
