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

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CM_TriMesh_Dtor (0001BDC0)
// CM_TriMesh_Dtor: a triangle mesh's four arrays (pointer at +0x4c, +0x44, +0x3c, +0x34, count before each) freed and
// cleared, its vtable set back to 0x0083270c
void CM_TriMesh_Dtor(X86Context& c) {
    Push(c, c.esi);  // 0001BDC0 push esi
    c.esi = c.ecx;  // 0001BDC1 mov esi, ecx
    Push(c, c.edi);  // 0001BDC3 push edi
    W32(c.esi, 0x83270Cu);  // 0001BDC4 mov dword ptr [esi], 0x83270C
    c.eax = R32(c.esi + 0x4Cu);  // 0001BDCA mov eax, [esi+0x4C]
    c.edi = 0u;  // 0001BDCD xor edi, edi
    if (c.eax != c.edi) {  // 0001BDD1 jz 0x0001BDDC
        Push(c, c.eax);  // 0001BDD3 push eax
        CallAt(c, 0x000939B0, 0x0001BDD9);  // 0001BDD4 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0001BDD9 add esp, 0x04
    }
    W32(c.esi + 0x4Cu, c.edi);  // 0001BDDC mov [esi+0x4C], edi
    W32(c.esi + 0x48u, c.edi);  // 0001BDDF mov [esi+0x48], edi
    c.eax = R32(c.esi + 0x44u);  // 0001BDE2 mov eax, [esi+0x44]
    if (c.eax != c.edi) {  // 0001BDE7 jz 0x0001BDF2
        Push(c, c.eax);  // 0001BDE9 push eax
        CallAt(c, 0x000939B0, 0x0001BDEF);  // 0001BDEA call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0001BDEF add esp, 0x04
    }
    W32(c.esi + 0x44u, c.edi);  // 0001BDF2 mov [esi+0x44], edi
    W32(c.esi + 0x40u, c.edi);  // 0001BDF5 mov [esi+0x40], edi
    c.eax = R32(c.esi + 0x3Cu);  // 0001BDF8 mov eax, [esi+0x3C]
    if (c.eax != c.edi) {  // 0001BDFD jz 0x0001BE08
        Push(c, c.eax);  // 0001BDFF push eax
        CallAt(c, 0x000939B0, 0x0001BE05);  // 0001BE00 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0001BE05 add esp, 0x04
    }
    W32(c.esi + 0x3Cu, c.edi);  // 0001BE08 mov [esi+0x3C], edi
    W32(c.esi + 0x38u, c.edi);  // 0001BE0B mov [esi+0x38], edi
    c.eax = R32(c.esi + 0x34u);  // 0001BE0E mov eax, [esi+0x34]
    if (c.eax != c.edi) {  // 0001BE13 jz 0x0001BE1E
        Push(c, c.eax);  // 0001BE15 push eax
        CallAt(c, 0x000939B0, 0x0001BE1B);  // 0001BE16 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0001BE1B add esp, 0x04
    }
    W32(c.esi + 0x34u, c.edi);  // 0001BE1E mov [esi+0x34], edi
    W32(c.esi + 0x30u, c.edi);  // 0001BE21 mov [esi+0x30], edi
    c.edi = Pop(c);  // 0001BE24 pop edi
    c.esi = Pop(c);  // 0001BE25 pop esi
    return Ret(c);  // 0001BE26 ret
}

// CM_TriMesh_DeletingDtor (0001BEC0)
// thiscall (ecx; flags), ret 4; the object in eax
void CM_TriMesh_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001BEC0 push esi
    c.esi = c.ecx;  // 0001BEC1 mov esi, ecx
    CallAt(c, 0x0001BDC0, 0x0001BEC8);  // 0001BEC3 call 0x0001BDC0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001BECD jz 0x0001BED8
        Push(c, c.esi);  // 0001BECF push esi
        CallAt(c, 0x000428D0, 0x0001BED5);  // 0001BED0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001BED5 add esp, 0x04
    }
    c.eax = c.esi;  // 0001BED8 mov eax, esi
    c.esi = Pop(c);  // 0001BEDA pop esi
    return Ret(c, 0x4);  // 0001BEDB ret 0x04
}

// CM_Mesh_DeletingDtor (0001C0C0)
// a mesh (vtable 0x00832680) is a triangle mesh
void CM_Mesh_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001C0C0 push esi
    c.esi = c.ecx;  // 0001C0C1 mov esi, ecx
    W32(c.esi, 0x832680u);  // 0001C0C3 mov dword ptr [esi], 0x832680
    CallAt(c, 0x0001BDC0, 0x0001C0CE);  // 0001C0C9 call 0x0001BDC0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001C0D3 jz 0x0001C0DE
        Push(c, c.esi);  // 0001C0D5 push esi
        CallAt(c, 0x000428D0, 0x0001C0DB);  // 0001C0D6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001C0DB add esp, 0x04
    }
    c.eax = c.esi;  // 0001C0DE mov eax, esi
    c.esi = Pop(c);  // 0001C0E0 pop esi
    return Ret(c, 0x4);  // 0001C0E1 ret 0x04
}

// CM_Brush_DeletingDtor (0001C100)
// a brush (vtable 0x008325ec): its one array (+0x34, count +0x30)
void CM_Brush_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0001C100 push esi
    c.esi = c.ecx;  // 0001C101 mov esi, ecx
    W32(c.esi, 0x8325ECu);  // 0001C103 mov dword ptr [esi], 0x8325EC
    c.eax = R32(c.esi + 0x34u);  // 0001C109 mov eax, [esi+0x34]
    if (c.eax != 0) {  // 0001C10E jz 0x0001C119
        Push(c, c.eax);  // 0001C110 push eax
        CallAt(c, 0x000939B0, 0x0001C116);  // 0001C111 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0001C116 add esp, 0x04
    }
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi + 0x34u, 0x0u);  // 0001C11E mov dword ptr [esi+0x34], 0x00
    W32(c.esi + 0x30u, 0x0u);  // 0001C125 mov dword ptr [esi+0x30], 0x00
    if ((ua & ub) != 0) {  // 0001C12C jz 0x0001C137
        Push(c, c.esi);  // 0001C12E push esi
        CallAt(c, 0x000428D0, 0x0001C134);  // 0001C12F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001C134 add esp, 0x04
    }
    c.eax = c.esi;  // 0001C137 mov eax, esi
    c.esi = Pop(c);  // 0001C139 pop esi
    return Ret(c, 0x4);  // 0001C13A ret 0x04
}

// CM_SphereTriangleContact (0001D340)
// CM_SphereTriangleContact: the contact of a sphere (center, radius) with a triangle v0 v1 v2 of plane `plane`, on
// packed SSE. With d0, d1, d2 the corners less the center (four lanes) and every dot product summed x + y, then + z:
// none (al 0) when the center's distance to the plane, dist = d0.plane, is above 0 or below -radius. Else the point
// of the triangle nearest the center, relative to it, goes to `normal`: a corner (di.di at most both other di.dj), an
// edge (the two corners' weights from the 2x2 Gram determinants, (u d_i + w d_j) / (u + w) by the reciprocal of
// 0x0083eb20) or, when inside, the face: then `point` is center + dist * plane and `normal` the plane (al 1). An edge
// or corner contact needs its squared length above 0x0083ed50 and at most radius squared: `point` is center plus it
// and `normal` it over minus its length (an x87 square root), al 1; else al 0. Returns al
void CM_SphereTriangleContact(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0001D340 push ebp
    c.ebp = c.esp;  // 0001D341 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0001D343 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x7Cu;  // 0001D346 sub esp, 0x7C
    c.ecx = R32(c.ebp + 0x8u);  // 0001D349 mov ecx, [ebp+0x08]
    c.xmm[1] = M128(c.ecx);  // 0001D34C movaps xmm1, [ecx]
    c.xmm[2] = M128(c.edx);  // 0001D34F movaps xmm2, [edx]
    Push(c, c.edi);  // 0001D352 push edi
    c.edi = R32(c.ebp + 0x10u);  // 0001D353 mov edi, [ebp+0x10]
    c.xmm[3] = M128(c.edi);  // 0001D356 movaps xmm3, [edi]
    SubPs(c.xmm[3], c.xmm[1]);  // 0001D359 subps xmm3, xmm1
    c.xmm[0] = c.xmm[3];  // 0001D35C movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 0001D35F mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 0001D362 movaps xmm2, xmm0
    c.xmm[4] = c.xmm[0];  // 0001D365 movaps xmm4, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0001D368 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0001D36C shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0001D370 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D374 addss xmm0, xmm2
    M128(c.esp + 0x60u) = c.xmm[0];  // 0001D378 movaps [esp+0x60], xmm0
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 0001D37D movss xmm2, dword ptr [esp+0x60]
    c.xmm[0] = X86Xmm{};  // 0001D383 xorps xmm0, xmm0
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    M128(c.esp + 0x40u) = c.xmm[3];  // 0001D389 movaps [esp+0x40], xmm3
    if (fa > fb) goto loc_0001D821;  // 0001D38E jnbe 0x0001D821
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0xCu);  // 0001D394 subss xmm0, [ebp+0x0C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0001D821;  // 0001D39C jnbe 0x0001D821
    c.edi = R32(c.ebp + 0x14u);  // 0001D3A2 mov edi, [ebp+0x14]
    c.xmm[4] = M128(c.edi);  // 0001D3A5 movaps xmm4, [edi]
    c.edi = R32(c.ebp + 0x18u);  // 0001D3A8 mov edi, [ebp+0x18]
    c.xmm[5] = M128(c.edi);  // 0001D3AB movaps xmm5, [edi]
    SubPs(c.xmm[4], c.xmm[1]);  // 0001D3AE subps xmm4, xmm1
    SubPs(c.xmm[5], c.xmm[1]);  // 0001D3B1 subps xmm5, xmm1
    c.xmm[0] = c.xmm[3];  // 0001D3B4 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 0001D3B7 mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 0001D3BA movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0001D3BD shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 0001D3C1 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0001D3C4 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D3C8 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0001D3CC addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 0001D3D0 movaps [esp+0x20], xmm0
    c.xmm[0] = c.xmm[3];  // 0001D3D5 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 0001D3D8 mulps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 0001D3DB movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0001D3DE shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 0001D3E2 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0001D3E5 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D3E9 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0001D3ED addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 0001D3F1 movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[3];  // 0001D3F6 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[5]);  // 0001D3F9 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 0001D3FC movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0001D3FF movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0001D402 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0001D406 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D40A addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0001D40E addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0001D412 movss xmm1, dword ptr [esp+0x30]
    M128(c.esp + 0x70u) = c.xmm[0];  // 0001D418 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0001D41D movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 0001D426 movss xmm2, dword ptr [esp+0x70]
    M128(c.esp + 0x10u) = c.xmm[4];  // 0001D42C movaps [esp+0x10], xmm4
    M128(c.esp + 0x50u) = c.xmm[5];  // 0001D431 movaps [esp+0x50], xmm5
    if (!(fa >= fb)) goto loc_0001D45F;  // 0001D436 jb 0x0001D45F
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_0001D45F;  // 0001D43B jb 0x0001D45F
    c.edi = R32(c.esp + 0x40u);  // 0001D43D mov edi, [esp+0x40]
    c.edx = c.eax;  // 0001D441 mov edx, eax
    W32(c.edx, c.edi);  // 0001D443 mov [edx], edi
    c.edi = R32(c.esp + 0x44u);  // 0001D445 mov edi, [esp+0x44]
    W32(c.edx + 0x4u, c.edi);  // 0001D449 mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x48u);  // 0001D44C mov edi, [esp+0x48]
    W32(c.edx + 0x8u, c.edi);  // 0001D450 mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x4Cu);  // 0001D453 mov edi, [esp+0x4C]
    W32(c.edx + 0xCu, c.edi);  // 0001D457 mov [edx+0x0C], edi
    goto loc_0001D731;  // 0001D45A jmp 0x0001D731
loc_0001D45F:
    c.xmm[0] = c.xmm[4];  // 0001D45F movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[4]);  // 0001D462 mulps xmm0, xmm4
    c.xmm[6] = c.xmm[0];  // 0001D465 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 0001D468 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 0001D46C movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 0001D46F shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0001D473 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D477 addss xmm0, xmm6
    M128(c.esp + 0x30u) = c.xmm[0];  // 0001D47B movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[4];  // 0001D480 movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[5]);  // 0001D483 mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 0001D486 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 0001D489 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 0001D48C shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 0001D490 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0001D494 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D498 addss xmm0, xmm6
    M128(c.esp + 0x40u) = c.xmm[0];  // 0001D49C movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0001D4A1 movss xmm0, dword ptr [esp+0x30]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_0001D4D9;  // 0001D4AA jb 0x0001D4D9
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 0001D4AC movss xmm6, dword ptr [esp+0x40]
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_0001D4D9;  // 0001D4B5 jb 0x0001D4D9
    c.edi = R32(c.esp + 0x10u);  // 0001D4B7 mov edi, [esp+0x10]
    c.edx = c.eax;  // 0001D4BB mov edx, eax
    W32(c.edx, c.edi);  // 0001D4BD mov [edx], edi
    c.edi = R32(c.esp + 0x14u);  // 0001D4BF mov edi, [esp+0x14]
    W32(c.edx + 0x4u, c.edi);  // 0001D4C3 mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x18u);  // 0001D4C6 mov edi, [esp+0x18]
    W32(c.edx + 0x8u, c.edi);  // 0001D4CA mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x1Cu);  // 0001D4CD mov edi, [esp+0x1C]
    W32(c.edx + 0xCu, c.edi);  // 0001D4D1 mov [edx+0x0C], edi
    goto loc_0001D731;  // 0001D4D4 jmp 0x0001D731
loc_0001D4D9:
    c.xmm[0] = c.xmm[5];  // 0001D4D9 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[5]);  // 0001D4DC mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 0001D4DF movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 0001D4E2 movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 0001D4E5 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 0001D4E9 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0001D4ED addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D4F1 addss xmm0, xmm6
    M128(c.esp + 0x10u) = c.xmm[0];  // 0001D4F5 movaps [esp+0x10], xmm0
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0001D4FA movss xmm6, dword ptr [esp+0x10]
    fa = c.xmm[2].f[0]; fb = c.xmm[6].f[0];
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0001D503 movss xmm0, dword ptr [esp+0x40]
    if (!(fa >= fb)) goto loc_0001D535;  // 0001D509 jb 0x0001D535
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_0001D535;  // 0001D50E jb 0x0001D535
    c.edi = R32(c.esp + 0x50u);  // 0001D510 mov edi, [esp+0x50]
    c.edx = c.eax;  // 0001D514 mov edx, eax
    W32(c.edx, c.edi);  // 0001D516 mov [edx], edi
    c.edi = R32(c.esp + 0x54u);  // 0001D518 mov edi, [esp+0x54]
    W32(c.edx + 0x4u, c.edi);  // 0001D51C mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x58u);  // 0001D51F mov edi, [esp+0x58]
    W32(c.edx + 0x8u, c.edi);  // 0001D523 mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x5Cu);  // 0001D526 mov edi, [esp+0x5C]
    W32(c.edx + 0xCu, c.edi);  // 0001D52A mov [edx+0x0C], edi
    c.xmm[0] = c.xmm[6];  // 0001D52D movaps xmm0, xmm6
    goto loc_0001D731;  // 0001D530 jmp 0x0001D731
loc_0001D535:
    LoadSS(c, 7, R32(c.esp + 0x30u));  // 0001D535 movss xmm7, dword ptr [esp+0x30]
    if (c.xmm[7].f[0] >= c.xmm[1].f[0]) {  // 0001D53E jb 0x0001D5E5
        LoadSS(c, 6, R32(c.esp + 0x20u));  // 0001D544 movss xmm6, dword ptr [esp+0x20]
        if (c.xmm[6].f[0] >= c.xmm[1].f[0]) {  // 0001D54D jb 0x0001D5DF
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 0001D553 subss xmm6, xmm1
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D557 mulss xmm0, xmm6
            W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 0001D55B movss [esp+0x0C], xmm6
            c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 0001D561 subss xmm7, xmm1
            c.xmm[6] = c.xmm[2];  // 0001D565 movaps xmm6, xmm2
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0001D568 mulss xmm6, xmm7
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D56C addss xmm0, xmm6
            LoadSS(c, 6, R32(c.esp + 0x30u));  // 0001D570 movss xmm6, dword ptr [esp+0x30]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x20u));  // 0001D576 mulss xmm6, [esp+0x20]
            W32(c.esp + 0x8u, c.xmm[7].u[0]);  // 0001D57C movss [esp+0x08], xmm7
            c.xmm[7] = c.xmm[1];  // 0001D582 movaps xmm7, xmm1
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0001D585 mulss xmm7, xmm1
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0001D589 subss xmm6, xmm7
            if (c.xmm[0].f[0] >= c.xmm[6].f[0]) {  // 0001D590 jb 0x0001D5D3
                LoadSS(c, 5, R32(c.esp + 0xCu));  // 0001D592 movss xmm5, dword ptr [esp+0x0C]
                LoadSS(c, 2, R32(c.esp + 0x8u));  // 0001D598 movss xmm2, dword ptr [esp+0x08]
                LoadSS(c, 1, R32(0x83EB20u));  // 0001D59E movss xmm1, dword ptr [0x0083EB20]
                c.xmm[0] = c.xmm[5];  // 0001D5A6 movaps xmm0, xmm5
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D5A9 addss xmm0, xmm2
                c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0001D5AD divss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 0001D5B1 movaps xmm0, xmm1
                c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0001D5B4 mulss xmm0, xmm5
                c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0001D5B8 mulss xmm1, xmm2
                c.xmm[1].u[0] = c.xmm[1].u[0];  // 0001D5BC movss xmm1, xmm1
                ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0001D5C0 shufps xmm1, xmm1, 0x00
                MulPs(c.xmm[1], c.xmm[3]);  // 0001D5C4 mulps xmm1, xmm3
                ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0001D5C7 shufps xmm0, xmm0, 0x00
                MulPs(c.xmm[0], c.xmm[4]);  // 0001D5CB mulps xmm0, xmm4
                goto loc_0001D704;  // 0001D5CE jmp 0x0001D704
            }
            LoadSS(c, 7, R32(c.esp + 0x30u));  // 0001D5D3 movss xmm7, dword ptr [esp+0x30]
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 0001D5D9 movss xmm0, dword ptr [esp+0x40]
        }
        LoadSS(c, 6, R32(c.esp + 0x10u));  // 0001D5DF movss xmm6, dword ptr [esp+0x10]
    }
    if (c.xmm[6].f[0] >= c.xmm[2].f[0]) {  // 0001D5E8 jb 0x0001D68E
        LoadSS(c, 6, R32(c.esp + 0x20u));  // 0001D5EE movss xmm6, dword ptr [esp+0x20]
        if (c.xmm[6].f[0] >= c.xmm[2].f[0]) {  // 0001D5F7 jb 0x0001D688
            LoadSS(c, 7, R32(c.esp + 0x10u));  // 0001D5FD movss xmm7, dword ptr [esp+0x10]
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 0001D603 subss xmm6, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D607 mulss xmm0, xmm6
            W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 0001D60B movss [esp+0x0C], xmm6
            c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 0001D611 subss xmm7, xmm2
            c.xmm[6] = c.xmm[1];  // 0001D615 movaps xmm6, xmm1
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0001D618 mulss xmm6, xmm7
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D61C addss xmm0, xmm6
            LoadSS(c, 6, R32(c.esp + 0x10u));  // 0001D620 movss xmm6, dword ptr [esp+0x10]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x20u));  // 0001D626 mulss xmm6, [esp+0x20]
            W32(c.esp + 0x8u, c.xmm[7].u[0]);  // 0001D62C movss [esp+0x08], xmm7
            c.xmm[7] = c.xmm[2];  // 0001D632 movaps xmm7, xmm2
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 0001D635 mulss xmm7, xmm2
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0001D639 subss xmm6, xmm7
            if (c.xmm[0].f[0] >= c.xmm[6].f[0]) {  // 0001D640 jb 0x0001D67C
                LoadSS(c, 4, R32(c.esp + 0xCu));  // 0001D642 movss xmm4, dword ptr [esp+0x0C]
                LoadSS(c, 2, R32(c.esp + 0x8u));  // 0001D648 movss xmm2, dword ptr [esp+0x08]
                LoadSS(c, 1, R32(0x83EB20u));  // 0001D64E movss xmm1, dword ptr [0x0083EB20]
                c.xmm[0] = c.xmm[4];  // 0001D656 movaps xmm0, xmm4
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D659 addss xmm0, xmm2
                c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0001D65D divss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 0001D661 movaps xmm0, xmm1
                c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0001D664 mulss xmm1, xmm2
                c.xmm[1].u[0] = c.xmm[1].u[0];  // 0001D668 movss xmm1, xmm1
                ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0001D66C shufps xmm1, xmm1, 0x00
                c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0001D670 mulss xmm0, xmm4
                MulPs(c.xmm[1], c.xmm[3]);  // 0001D674 mulps xmm1, xmm3
                goto loc_0001D6FD;  // 0001D677 jmp 0x0001D6FD
            }
            LoadSS(c, 7, R32(c.esp + 0x30u));  // 0001D67C movss xmm7, dword ptr [esp+0x30]
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 0001D682 movss xmm0, dword ptr [esp+0x40]
        }
        LoadSS(c, 6, R32(c.esp + 0x10u));  // 0001D688 movss xmm6, dword ptr [esp+0x10]
    }
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_0001D7CE;  // 0001D691 jb 0x0001D7CE
    if (!(c.xmm[7].f[0] >= c.xmm[0].f[0])) goto loc_0001D7CE;  // 0001D69A jb 0x0001D7CE
    c.xmm[3] = c.xmm[6];  // 0001D6A0 movaps xmm3, xmm6
    c.xmm[6] = c.xmm[7];  // 0001D6A3 movaps xmm6, xmm7
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x10u));  // 0001D6A6 mulss xmm7, [esp+0x10]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 0001D6AC subss xmm3, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0001D6B0 mulss xmm1, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 0001D6B4 subss xmm6, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0001D6B8 mulss xmm2, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0001D6BC addss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0001D6C0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0001D6C3 mulss xmm1, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 0001D6C7 subss xmm7, xmm1
    if (!(c.xmm[2].f[0] >= c.xmm[7].f[0])) goto loc_0001D7CE;  // 0001D6CE jb 0x0001D7CE
    LoadSS(c, 1, R32(0x83EB20u));  // 0001D6D4 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[6];  // 0001D6DC movaps xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0001D6DF addss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0001D6E3 divss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0001D6E7 movaps xmm0, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0001D6EA mulss xmm1, xmm3
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 0001D6EE movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0001D6F2 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0001D6F6 mulss xmm0, xmm6
    MulPs(c.xmm[1], c.xmm[4]);  // 0001D6FA mulps xmm1, xmm4
loc_0001D6FD:
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0001D6FD shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[5]);  // 0001D701 mulps xmm0, xmm5
loc_0001D704:
    AddPs(c.xmm[1], c.xmm[0]);  // 0001D704 addps xmm1, xmm0
    M128(c.eax) = c.xmm[1];  // 0001D707 movaps [eax], xmm1
    c.xmm[0] = M128(c.eax);  // 0001D70A movaps xmm0, [eax]
    MulPs(c.xmm[0], c.xmm[0]);  // 0001D70D mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0001D710 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0001D713 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0001D716 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0001D71A shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0001D71E addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0001D722 addss xmm0, xmm1
    M128(c.esp + 0x70u) = c.xmm[0];  // 0001D726 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0001D72B movss xmm0, dword ptr [esp+0x70]
loc_0001D731:
    fa = c.xmm[0].f[0]; fb = F(0x83ED50u);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0001D738 movss [esp+0x08], xmm0
    if (!(fa > fb)) goto loc_0001D821;  // 0001D73E jbe 0x0001D821
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 0001D744 movss xmm1, dword ptr [ebp+0x0C]
    c.xmm[2] = c.xmm[1];  // 0001D749 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0001D74C mulss xmm2, xmm1
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_0001D821;  // 0001D753 jb 0x0001D821
    x87_push(c, double(F(c.esp + 0x8u)));  // 0001D759 fld [esp+0x08]
    c.edx = c.eax;  // 0001D75D mov edx, eax
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0001D75F fsqrt
    c.edi = R32(c.edx);  // 0001D761 mov edi, [edx]
    W32(c.esp + 0x50u, c.edi);  // 0001D763 mov [esp+0x50], edi
    c.edi = R32(c.edx + 0x4u);  // 0001D767 mov edi, [edx+0x04]
    W32(c.esp + 0x54u, c.edi);  // 0001D76A mov [esp+0x54], edi
    c.edi = R32(c.edx + 0x8u);  // 0001D76E mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0001D771 mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 0001D774 mov [esp+0x5C], edx
    c.edx = R32(c.ecx);  // 0001D778 mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 0001D77A mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 0001D77E mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0001D781 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 0001D785 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0001D788 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edi);  // 0001D78B mov [esp+0x58], edi
    c.xmm[0] = M128(c.esp + 0x50u);  // 0001D78F movaps xmm0, [esp+0x50]
    W32(c.esp + 0x48u, c.edx);  // 0001D794 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.ecx);  // 0001D798 mov [esp+0x4C], ecx
    c.xmm[1] = M128(c.esp + 0x40u);  // 0001D79C movaps xmm1, [esp+0x40]
    AddPs(c.xmm[1], c.xmm[0]);  // 0001D7A1 addps xmm1, xmm0
    M128(c.esi) = c.xmm[1];  // 0001D7A4 movaps [esi], xmm1
    { ST(c, 0) = -ST(c, 0); }  // 0001D7A7 fchs
    FstpF(c, c.esp + 0xCu);  // 0001D7A9 fstp [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0001D7AD movss xmm0, dword ptr [esp+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0001D7B3 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 0001D7B7 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0001D7BA shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.eax);  // 0001D7BE movaps xmm0, [eax]
    DivPs(c.xmm[0], c.xmm[1]);  // 0001D7C1 divps xmm0, xmm1
    M128(c.eax) = c.xmm[0];  // 0001D7C4 movaps [eax], xmm0
    SetLow8(c.eax, 0x1u);  // 0001D7C7 mov al, 0x01
    c.edi = Pop(c);  // 0001D7C9 pop edi
    c.esp = c.ebp;  // 0001D7CA mov esp, ebp
    c.ebp = Pop(c);  // 0001D7CC pop ebp
    return Ret(c);  // 0001D7CD ret
loc_0001D7CE:
    c.edi = R32(c.ecx);  // 0001D7CE mov edi, [ecx]
    c.xmm[1] = M128(c.edx);  // 0001D7D0 movaps xmm1, [edx]
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0001D7D3 movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x50u, c.edi);  // 0001D7D9 mov [esp+0x50], edi
    c.edi = R32(c.ecx + 0x4u);  // 0001D7DD mov edi, [ecx+0x04]
    W32(c.esp + 0x54u, c.edi);  // 0001D7E0 mov [esp+0x54], edi
    c.edi = R32(c.ecx + 0x8u);  // 0001D7E4 mov edi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0001D7E7 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x5Cu, c.ecx);  // 0001D7EA mov [esp+0x5C], ecx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0001D7EE shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 0001D7F2 mulps xmm0, xmm1
    W32(c.esp + 0x58u, c.edi);  // 0001D7F5 mov [esp+0x58], edi
    c.xmm[1] = M128(c.esp + 0x50u);  // 0001D7F9 movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[0]);  // 0001D7FE addps xmm1, xmm0
    M128(c.esi) = c.xmm[1];  // 0001D801 movaps [esi], xmm1
    c.ecx = R32(c.edx);  // 0001D804 mov ecx, [edx]
    W32(c.eax, c.ecx);  // 0001D806 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0001D808 mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0001D80B mov [eax+0x04], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0001D80E mov ecx, [edx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0001D811 mov [eax+0x08], ecx
    c.edx = R32(c.edx + 0xCu);  // 0001D814 mov edx, [edx+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 0001D817 mov [eax+0x0C], edx
    SetLow8(c.eax, 0x1u);  // 0001D81A mov al, 0x01
    c.edi = Pop(c);  // 0001D81C pop edi
    c.esp = c.ebp;  // 0001D81D mov esp, ebp
    c.ebp = Pop(c);  // 0001D81F pop ebp
    return Ret(c);  // 0001D820 ret
loc_0001D821:
    SetLow8(c.eax, 0u);  // 0001D821 xor al, al
    c.edi = Pop(c);  // 0001D823 pop edi
    c.esp = c.ebp;  // 0001D824 mov esp, ebp
    c.ebp = Pop(c);  // 0001D826 pop ebp
    return Ret(c);  // 0001D827 ret
}

// AnimScriptManager_DeletingDtor (0001D8B0)
// the manager's deleting destructor: empties its list at +0x190 (0x0001fda0) first; this in eax
void AnimScriptManager_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001D8B0 push esi
    Push(c, c.edi);  // 0001D8B1 push edi
    c.edi = c.ecx;  // 0001D8B2 mov edi, ecx
    c.esi = c.edi + 0x190u;  // 0001D8B4 lea esi, [edi+0x190]
    W32(c.edi, 0x832734u);  // 0001D8BA mov dword ptr [edi], 0x832734
    CallAt(c, 0x0001FDA0, 0x0001D8C5);  // 0001D8C0 call 0x0001FDA0
    c.ecx = c.edi;  // 0001D8C5 mov ecx, edi
    CallAt(c, 0x0028D7D0, 0x0001D8CC);  // 0001D8C7 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0xCu)) & 0x1u) != 0) {  // 0001D8D1 jz 0x0001D8DC
        Push(c, c.edi);  // 0001D8D3 push edi
        CallAt(c, 0x000428D0, 0x0001D8D9);  // 0001D8D4 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001D8D9 add esp, 0x04
    }
    c.eax = c.edi;  // 0001D8DC mov eax, edi
    c.edi = Pop(c);  // 0001D8DE pop edi
    c.esi = Pop(c);  // 0001D8DF pop esi
    return Ret(c, 0x4);  // 0001D8E0 ret 0x04
}

// AnimScriptCmd_DeletingDtor (0001D8F0)
// the command handler's deleting destructor: removes its console command (0x00833520) first; this in eax
void AnimScriptCmd_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001D8F0 push esi
    c.esi = c.ecx;  // 0001D8F1 mov esi, ecx
    Push(c, 0x833520u);  // 0001D8F3 push 0x833520
    W32(c.esi, 0x832788u);  // 0001D8F8 mov dword ptr [esi], 0x832788
    CallAt(c, 0x002B1DC0, 0x0001D903);  // 0001D8FE call 0x002B1DC0
    c.esp = c.esp + 0x4u;  // 0001D903 add esp, 0x04
    c.ecx = c.esi;  // 0001D906 mov ecx, esi
    CallAt(c, 0x0028D7D0, 0x0001D90D);  // 0001D908 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001D912 jz 0x0001D91D
        Push(c, c.esi);  // 0001D914 push esi
        CallAt(c, 0x000428D0, 0x0001D91A);  // 0001D915 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001D91A add esp, 0x04
    }
    c.eax = c.esi;  // 0001D91D mov eax, esi
    c.esi = Pop(c);  // 0001D91F pop esi
    return Ret(c, 0x4);  // 0001D920 ret 0x04
}

// CM_BrushArray_Alloc (0001FA90)
// CM_BrushArray_Alloc: a brush array (eax) freed, then given count new brushes (0x40 bytes each, aligned 16, from
// 0x93950): each constructed in place (base vtable 0x0083263c, then 0x008325ec; +0x10 the vector 0x0082e290 with w 0,
// +4/+8/+0xc -1, +0x30/+0x34 0), skipping a null address as the game's placement new does; the count stored when the
// block was got
void CM_BrushArray_Alloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0001FA90 push ebp
    c.ebp = c.esp;  // 0001FA91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0001FA93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0001FA96 sub esp, 0x24
    Push(c, c.ebx);  // 0001FA99 push ebx
    Push(c, c.esi);  // 0001FA9A push esi
    Push(c, c.edi);  // 0001FA9B push edi
    c.esi = c.eax;  // 0001FA9C mov esi, eax
    CallAt(c, 0x0001FDA0, 0x0001FAA3);  // 0001FA9E call 0x0001FDA0
    c.ebx = R32(c.ebp + 0x8u);  // 0001FAA3 mov ebx, [ebp+0x08]
    c.edi = 0u;  // 0001FAA6 xor edi, edi
    if (c.ebx == c.edi) goto loc_0001FD88;  // 0001FAAA jz 0x0001FD88
    Push(c, c.edi);  // 0001FAB0 push edi
    c.eax = c.ebx;  // 0001FAB1 mov eax, ebx
    c.eax = c.eax << 6u;  // 0001FAB3 shl eax, 0x06
    Push(c, 0x10u);  // 0001FAB6 push 0x10
    Push(c, c.eax);  // 0001FAB8 push eax
    CallAt(c, 0x00093950, 0x0001FABE);  // 0001FAB9 call 0x00093950
    c.xmm[0] = X86Xmm{};  // 0001FABE xorps xmm0, xmm0
    W32(c.esi + 0x4u, c.eax);  // 0001FAC1 mov [esi+0x04], eax
    c.esp = c.esp + 0xCu;  // 0001FAC4 add esp, 0x0C
    c.eax = 0u;  // 0001FAC7 xor eax, eax
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 0001FAC9 or ecx, 0xFFFFFFFF
    if (int32_t(c.ebx) < int32_t(0x4u)) goto loc_0001FCE6;  // 0001FACF jl 0x0001FCE6
    c.eax = R32(c.ebp + 0x8u);  // 0001FAD5 mov eax, [ebp+0x08]
    c.eax = c.eax + 0xFFFFFFFCu;  // 0001FAD8 add eax, 0xFFFFFFFC
    c.ebx = 0u;  // 0001FADB xor ebx, ebx
    c.eax = c.eax >> 2u;  // 0001FADD shr eax, 0x02
    c.eax = c.eax + 1u;  // 0001FAE0 inc eax
    c.edx = c.eax * 4;  // 0001FAE1 lea edx, [eax*4]
    W32(c.esp + 0x14u, c.ebx);  // 0001FAE8 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.eax);  // 0001FAEC mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.edx);  // 0001FAF0 mov [esp+0x1C], edx
loc_0001FAF4:
    c.eax = R32(c.esi + 0x4u);  // 0001FAF4 mov eax, [esi+0x04]
    c.eax = c.eax + c.ebx;  // 0001FAF7 add eax, ebx
    if (c.eax != 0) {  // 0001FAF9 jz 0x0001FB64
        W32(c.eax, 0x83263Cu);  // 0001FAFB mov dword ptr [eax], 0x83263C
        c.edx = R32(0x82E290u);  // 0001FB01 mov edx, [0x0082E290]
        W32(c.esp + 0x20u, c.edx);  // 0001FB07 mov [esp+0x20], edx
        c.edx = R32(0x82E294u);  // 0001FB0B mov edx, [0x0082E294]
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 0001FB11 movss xmm1, dword ptr [esp+0x20]
        W32(c.esp + 0x24u, c.edx);  // 0001FB17 mov [esp+0x24], edx
        c.edx = R32(0x82E298u);  // 0001FB1B mov edx, [0x0082E298]
        W32(c.esp + 0x28u, c.edx);  // 0001FB21 mov [esp+0x28], edx
        c.edx = R32(0x82E29Cu);  // 0001FB25 mov edx, [0x0082E29C]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0001FB2B movss [eax+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0001FB30 movss xmm1, dword ptr [esp+0x24]
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0001FB36 movss [eax+0x14], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0001FB3B movss xmm1, dword ptr [esp+0x28]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0001FB41 movss [eax+0x18], xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0001FB46 movss [eax+0x1C], xmm0
        W32(c.eax + 0x4u, c.ecx);  // 0001FB4B mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0001FB4E mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0001FB51 mov [eax+0x0C], ecx
        W32(c.eax, 0x8325ECu);  // 0001FB54 mov dword ptr [eax], 0x8325EC
        W32(c.esp + 0x2Cu, c.edx);  // 0001FB5A mov [esp+0x2C], edx
        W32(c.eax + 0x30u, c.edi);  // 0001FB5E mov [eax+0x30], edi
        W32(c.eax + 0x34u, c.edi);  // 0001FB61 mov [eax+0x34], edi
    }
    c.eax = R32(c.esi + 0x4u);  // 0001FB64 mov eax, [esi+0x04]
    c.eax = c.ebx + c.eax * 1 + 0x40u;  // 0001FB67 lea eax, [ebx+eax*1+0x40]
    if (c.eax != c.edi) {  // 0001FB6D jz 0x0001FBD8
        W32(c.eax, 0x83263Cu);  // 0001FB6F mov dword ptr [eax], 0x83263C
        c.edx = R32(0x82E290u);  // 0001FB75 mov edx, [0x0082E290]
        W32(c.esp + 0x20u, c.edx);  // 0001FB7B mov [esp+0x20], edx
        c.edx = R32(0x82E294u);  // 0001FB7F mov edx, [0x0082E294]
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 0001FB85 movss xmm1, dword ptr [esp+0x20]
        W32(c.esp + 0x24u, c.edx);  // 0001FB8B mov [esp+0x24], edx
        c.edx = R32(0x82E298u);  // 0001FB8F mov edx, [0x0082E298]
        W32(c.esp + 0x28u, c.edx);  // 0001FB95 mov [esp+0x28], edx
        c.edx = R32(0x82E29Cu);  // 0001FB99 mov edx, [0x0082E29C]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0001FB9F movss [eax+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0001FBA4 movss xmm1, dword ptr [esp+0x24]
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0001FBAA movss [eax+0x14], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0001FBAF movss xmm1, dword ptr [esp+0x28]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0001FBB5 movss [eax+0x18], xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0001FBBA movss [eax+0x1C], xmm0
        W32(c.eax + 0x4u, c.ecx);  // 0001FBBF mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0001FBC2 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0001FBC5 mov [eax+0x0C], ecx
        W32(c.eax, 0x8325ECu);  // 0001FBC8 mov dword ptr [eax], 0x8325EC
        W32(c.esp + 0x2Cu, c.edx);  // 0001FBCE mov [esp+0x2C], edx
        W32(c.eax + 0x30u, c.edi);  // 0001FBD2 mov [eax+0x30], edi
        W32(c.eax + 0x34u, c.edi);  // 0001FBD5 mov [eax+0x34], edi
    }
    c.eax = R32(c.esi + 0x4u);  // 0001FBD8 mov eax, [esi+0x04]
    c.edx = c.ebx + 0xC0u;  // 0001FBDB lea edx, [ebx+0xC0]
    c.eax = c.edx + c.eax * 1 - 0x40u;  // 0001FBE1 lea eax, [edx+eax*1-0x40]
    if (c.eax != c.edi) {  // 0001FBE7 jz 0x0001FC56
        W32(c.eax, 0x83263Cu);  // 0001FBE9 mov dword ptr [eax], 0x83263C
        c.ebx = R32(0x82E290u);  // 0001FBEF mov ebx, [0x0082E290]
        W32(c.esp + 0x20u, c.ebx);  // 0001FBF5 mov [esp+0x20], ebx
        c.ebx = R32(0x82E294u);  // 0001FBF9 mov ebx, [0x0082E294]
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 0001FBFF movss xmm1, dword ptr [esp+0x20]
        W32(c.esp + 0x24u, c.ebx);  // 0001FC05 mov [esp+0x24], ebx
        c.ebx = R32(0x82E298u);  // 0001FC09 mov ebx, [0x0082E298]
        W32(c.esp + 0x28u, c.ebx);  // 0001FC0F mov [esp+0x28], ebx
        c.ebx = R32(0x82E29Cu);  // 0001FC13 mov ebx, [0x0082E29C]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0001FC19 movss [eax+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0001FC1E movss xmm1, dword ptr [esp+0x24]
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0001FC24 movss [eax+0x14], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0001FC29 movss xmm1, dword ptr [esp+0x28]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0001FC2F movss [eax+0x18], xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0001FC34 movss [eax+0x1C], xmm0
        W32(c.eax + 0x4u, c.ecx);  // 0001FC39 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0001FC3C mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0001FC3F mov [eax+0x0C], ecx
        W32(c.eax, 0x8325ECu);  // 0001FC42 mov dword ptr [eax], 0x8325EC
        W32(c.esp + 0x2Cu, c.ebx);  // 0001FC48 mov [esp+0x2C], ebx
        c.ebx = R32(c.esp + 0x14u);  // 0001FC4C mov ebx, [esp+0x14]
        W32(c.eax + 0x30u, c.edi);  // 0001FC50 mov [eax+0x30], edi
        W32(c.eax + 0x34u, c.edi);  // 0001FC53 mov [eax+0x34], edi
    }
    c.eax = R32(c.esi + 0x4u);  // 0001FC56 mov eax, [esi+0x04]
    c.eax = c.eax + c.edx;  // 0001FC59 add eax, edx
    if (c.eax != 0) {  // 0001FC5B jz 0x0001FCC6
        W32(c.eax, 0x83263Cu);  // 0001FC5D mov dword ptr [eax], 0x83263C
        c.edx = R32(0x82E290u);  // 0001FC63 mov edx, [0x0082E290]
        W32(c.esp + 0x20u, c.edx);  // 0001FC69 mov [esp+0x20], edx
        c.edx = R32(0x82E294u);  // 0001FC6D mov edx, [0x0082E294]
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 0001FC73 movss xmm1, dword ptr [esp+0x20]
        W32(c.esp + 0x24u, c.edx);  // 0001FC79 mov [esp+0x24], edx
        c.edx = R32(0x82E298u);  // 0001FC7D mov edx, [0x0082E298]
        W32(c.esp + 0x28u, c.edx);  // 0001FC83 mov [esp+0x28], edx
        c.edx = R32(0x82E29Cu);  // 0001FC87 mov edx, [0x0082E29C]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0001FC8D movss [eax+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0001FC92 movss xmm1, dword ptr [esp+0x24]
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0001FC98 movss [eax+0x14], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0001FC9D movss xmm1, dword ptr [esp+0x28]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0001FCA3 movss [eax+0x18], xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0001FCA8 movss [eax+0x1C], xmm0
        W32(c.eax + 0x4u, c.ecx);  // 0001FCAD mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0001FCB0 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0001FCB3 mov [eax+0x0C], ecx
        W32(c.eax, 0x8325ECu);  // 0001FCB6 mov dword ptr [eax], 0x8325EC
        W32(c.esp + 0x2Cu, c.edx);  // 0001FCBC mov [esp+0x2C], edx
        W32(c.eax + 0x30u, c.edi);  // 0001FCC0 mov [eax+0x30], edi
        W32(c.eax + 0x34u, c.edi);  // 0001FCC3 mov [eax+0x34], edi
    }
    c.eax = R32(c.esp + 0x18u);  // 0001FCC6 mov eax, [esp+0x18]
    c.ebx = c.ebx + 0x100u;  // 0001FCCA add ebx, 0x100
    c.eax = c.eax - 1u;  // 0001FCD0 dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.ebx);  // 0001FCD1 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.eax);  // 0001FCD5 mov [esp+0x18], eax
    if (ua != 0) goto loc_0001FAF4;  // 0001FCD9 jnz 0x0001FAF4
    c.eax = R32(c.esp + 0x1Cu);  // 0001FCDF mov eax, [esp+0x1C]
    c.ebx = R32(c.ebp + 0x8u);  // 0001FCE3 mov ebx, [ebp+0x08]
loc_0001FCE6:
    if (c.eax >= c.ebx) goto loc_0001FD81;  // 0001FCE8 jnb 0x0001FD81
    c.edx = c.eax;  // 0001FCEE mov edx, eax
    c.edx = c.edx << 6u;  // 0001FCF0 shl edx, 0x06
    c.ebx = c.ebx - c.eax;  // 0001FCF3 sub ebx, eax
    W32(c.esp + 0x18u, c.ebx);  // 0001FCF5 mov [esp+0x18], ebx
    // 0001FCF9 lea esp, [esp] (filler)
loc_0001FD00:
    c.eax = R32(c.esi + 0x4u);  // 0001FD00 mov eax, [esi+0x04]
    c.eax = c.eax + c.edx;  // 0001FD03 add eax, edx
    if (c.eax != 0) {  // 0001FD05 jz 0x0001FD70
        W32(c.eax, 0x83263Cu);  // 0001FD07 mov dword ptr [eax], 0x83263C
        c.ebx = R32(0x82E290u);  // 0001FD0D mov ebx, [0x0082E290]
        W32(c.esp + 0x20u, c.ebx);  // 0001FD13 mov [esp+0x20], ebx
        c.ebx = R32(0x82E294u);  // 0001FD17 mov ebx, [0x0082E294]
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 0001FD1D movss xmm1, dword ptr [esp+0x20]
        W32(c.esp + 0x24u, c.ebx);  // 0001FD23 mov [esp+0x24], ebx
        c.ebx = R32(0x82E298u);  // 0001FD27 mov ebx, [0x0082E298]
        W32(c.esp + 0x28u, c.ebx);  // 0001FD2D mov [esp+0x28], ebx
        c.ebx = R32(0x82E29Cu);  // 0001FD31 mov ebx, [0x0082E29C]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0001FD37 movss [eax+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0001FD3C movss xmm1, dword ptr [esp+0x24]
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0001FD42 movss [eax+0x14], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0001FD47 movss xmm1, dword ptr [esp+0x28]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 0001FD4D movss [eax+0x18], xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0001FD52 movss [eax+0x1C], xmm0
        W32(c.eax + 0x4u, c.ecx);  // 0001FD57 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0001FD5A mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0001FD5D mov [eax+0x0C], ecx
        W32(c.eax, 0x8325ECu);  // 0001FD60 mov dword ptr [eax], 0x8325EC
        W32(c.esp + 0x2Cu, c.ebx);  // 0001FD66 mov [esp+0x2C], ebx
        W32(c.eax + 0x30u, c.edi);  // 0001FD6A mov [eax+0x30], edi
        W32(c.eax + 0x34u, c.edi);  // 0001FD6D mov [eax+0x34], edi
    }
    c.eax = R32(c.esp + 0x18u);  // 0001FD70 mov eax, [esp+0x18]
    c.edx = c.edx + 0x40u;  // 0001FD74 add edx, 0x40
    c.eax = c.eax - 1u;  // 0001FD77 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0001FD78 mov [esp+0x18], eax
    if (ua != 0) goto loc_0001FD00;  // 0001FD7C jnz 0x0001FD00
    c.ebx = R32(c.ebp + 0x8u);  // 0001FD7E mov ebx, [ebp+0x08]
loc_0001FD81:
    if (R32(c.esi + 0x4u) == c.edi) goto loc_0001FD88;  // 0001FD84 jz 0x0001FD88
    W32(c.esi, c.ebx);  // 0001FD86 mov [esi], ebx
loc_0001FD88:
    c.edi = Pop(c);  // 0001FD88 pop edi
    c.esi = Pop(c);  // 0001FD89 pop esi
    c.ebx = Pop(c);  // 0001FD8A pop ebx
    c.esp = c.ebp;  // 0001FD8B mov esp, ebp
    c.ebp = Pop(c);  // 0001FD8D pop ebp
    return Ret(c, 0x4);  // 0001FD8E ret 0x04
}

// CM_BrushArray_Free (0001FDA0)
// CM_BrushArray_Free: a brush array's (count, 0x40-byte brushes) brushes destroyed (each one's virtual destructor,
// slot +0x24, not freeing) and its block freed; count and block cleared
void CM_BrushArray_Free(X86Context& c) {
    c.eax = R32(c.esi + 0x4u);  // 0001FDA0 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_0001FDD6;  // 0001FDA5 jz 0x0001FDD6
    c.eax = R32(c.esi);  // 0001FDA7 mov eax, [esi]
    Push(c, c.edi);  // 0001FDA9 push edi
    c.edi = 0u;  // 0001FDAA xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0001FDC9;  // 0001FDAE jbe 0x0001FDC9
    Push(c, c.ebx);  // 0001FDB0 push ebx
    c.ebx = 0u;  // 0001FDB1 xor ebx, ebx
loc_0001FDB3:
    c.ecx = R32(c.esi + 0x4u);  // 0001FDB3 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx + c.ebx * 1);  // 0001FDB6 mov eax, [ecx+ebx*1]
    c.ecx = c.ecx + c.ebx;  // 0001FDB9 add ecx, ebx
    Push(c, 0x0u);  // 0001FDBB push 0x00
    c.edi = c.edi + 1u;  // 0001FDBD inc edi
    c.ebx = c.ebx + 0x40u;  // 0001FDBE add ebx, 0x40
    CallAt(c, R32(c.eax + 0x24u), 0x0001FDC4);  // 0001FDC1 call [eax+0x24]
    if (c.edi < R32(c.esi)) goto loc_0001FDB3;  // 0001FDC6 jb 0x0001FDB3
    c.ebx = Pop(c);  // 0001FDC8 pop ebx
loc_0001FDC9:
    c.ecx = R32(c.esi + 0x4u);  // 0001FDC9 mov ecx, [esi+0x04]
    Push(c, c.ecx);  // 0001FDCC push ecx
    CallAt(c, 0x000939B0, 0x0001FDD2);  // 0001FDCD call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0001FDD2 add esp, 0x04
    c.edi = Pop(c);  // 0001FDD5 pop edi
loc_0001FDD6:
    W32(c.esi + 0x4u, 0x0u);  // 0001FDD6 mov dword ptr [esi+0x04], 0x00
    W32(c.esi, 0x0u);  // 0001FDDD mov dword ptr [esi], 0x00
    return Ret(c);  // 0001FDE3 ret
}

// CM_PushCapsuleOutOfListedObjects (00259990)
// CM_PushCapsuleOutOfListedObjects (no caller in the game): three spheres up a capsule at the origin (z + radius, z +
// radius + 0x0083f09c, z + 0x0083eda0 - radius) each pushed out of, in turn, the listed entities' brush models (count
// +0, handles from +0x30; a live entity (0x0097a968 slots, the handle's high bits its serial) with brushes at +0xdc:
// the point turned into its frame (G_GetEntityMatrix 0x002de120), pushed out of each brush (0x002c6400) and turned
// back), the listed brushes (+0x800, count +0x804) and the listed triangles (+0x1000 {mesh, triangle}, count +0x1004:
// its plane from mesh +0x44, its corners from the packed indexes at +0x3c into +0x34; 0x002d1f30); the origin is
// written back after each sphere. al: anything pushed (eax 0 above it). The vectors in the game's own aligned frame
void CM_PushCapsuleOutOfListedObjects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00259990 push ebp
    c.ebp = c.esp;  // 00259991 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00259993 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xF4u;  // 00259996 sub esp, 0xF4
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0025999C movss xmm0, dword ptr [ebp+0x0C]
    Push(c, c.ebx);  // 002599A1 push ebx
    c.xmm[1] = c.xmm[0];  // 002599A2 movaps xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83F09Cu));  // 002599A5 addss xmm1, [0x0083F09C]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002599AD movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(0x83EDA0u));  // 002599B3 movss xmm1, dword ptr [0x0083EDA0]
    Push(c, c.esi);  // 002599BB push esi
    c.eax = 0u;  // 002599BC xor eax, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002599BE subss xmm1, xmm0
    Push(c, c.edi);  // 002599C2 push edi
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 002599C3 mov byte ptr [esp+0x0F], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002599C8 movss [esp+0x34], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 002599CE movss [esp+0x3C], xmm1
    W32(c.esp + 0x2Cu, c.eax);  // 002599D4 mov [esp+0x2C], eax
    goto loc_002599E0;  // 002599D8 jmp 0x002599E0
loc_002599E0:
    c.ecx = R32(c.ebp + 0x8u);  // 002599E0 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 002599E3 mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x34u));  // 002599E5 movss xmm0, dword ptr [esp+eax*4+0x34]
    W32(c.esp + 0x10u, c.edx);  // 002599EB mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002599EF mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002599F2 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002599F6 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002599F9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002599FC mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x18u);  // 00259A00 mov edx, [ebp+0x18]
    ua = R32(c.edx); ub = 0x0u;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00259A06 addss xmm0, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ecx);  // 00259A0C mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00259A10 movss [esp+0x18], xmm0
    W32(c.esp + 0x30u, 0x0u);  // 00259A16 mov dword ptr [esp+0x30], 0x00
    if (int32_t(ua) <= int32_t(ub)) goto loc_00259BD4;  // 00259A1E jle 0x00259BD4
    c.eax = c.edx + 0x30u;  // 00259A24 lea eax, [edx+0x30]
    W32(c.esp + 0x28u, c.eax);  // 00259A27 mov [esp+0x28], eax
    goto loc_00259A30;  // 00259A2B jmp 0x00259A30
loc_00259A30:
    c.ecx = R32(c.esp + 0x28u);  // 00259A30 mov ecx, [esp+0x28]
    c.ecx = R32(c.ecx);  // 00259A34 mov ecx, [ecx]
    c.eax = c.ecx;  // 00259A36 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00259A38 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00259BB6;  // 00259A42 jnl 0x00259BB6
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00259A48 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00259A4F shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00259BB6;  // 00259A54 jnz 0x00259BB6
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00259A5A mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_00259BB6;  // 00259A63 jz 0x00259BB6
    c.eax = R32(c.ebx + 0xDCu);  // 00259A69 mov eax, [ebx+0xDC]
    if (c.eax == 0) goto loc_00259BB6;  // 00259A71 jz 0x00259BB6
    c.edx = c.esp + 0x90u;  // 00259A77 lea edx, [esp+0x90]
    Push(c, c.edx);  // 00259A7E push edx
    Push(c, c.ebx);  // 00259A7F push ebx
    CallAt(c, 0x002DE120, 0x00259A85);  // 00259A80 call 0x002DE120
    c.ecx = 0xCu;  // 00259A85 mov ecx, 0x0C
    c.esi = c.esp + 0x90u;  // 00259A8A lea esi, [esp+0x90]
    c.edi = c.esp + 0xD0u;  // 00259A91 lea edi, [esp+0xD0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00259A98 rep movsd
    c.xmm[4] = M128(c.esp + 0xE0u);  // 00259A9A movaps xmm4, [esp+0xE0]
    c.xmm[3] = M128(c.esp + 0xD0u);  // 00259AA2 movaps xmm3, [esp+0xD0]
    c.xmm[1] = M128(c.esp + 0xF0u);  // 00259AAA movaps xmm1, [esp+0xF0]
    c.edi = R32(c.ebx + 0xDCu);  // 00259AB2 mov edi, [ebx+0xDC]
    c.eax = R32(c.edi);  // 00259AB8 mov eax, [edi]
    c.xmm[0] = c.xmm[3];  // 00259ABA movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 00259ABD shufps xmm0, xmm4, 0x44
    c.xmm[2] = c.xmm[0];  // 00259AC1 movaps xmm2, xmm0
    ShufPs(c.xmm[0], c.xmm[1], 0x5Du);  // 00259AC4 shufps xmm0, xmm1, 0x5D
    ShufPs(c.xmm[2], c.xmm[1], 0x08u);  // 00259AC8 shufps xmm2, xmm1, 0x08
    ShufPs(c.xmm[3], c.xmm[4], 0xEEu);  // 00259ACC shufps xmm3, xmm4, 0xEE
    c.xmm[4] = M128(c.esp + 0xC0u);  // 00259AD0 movaps xmm4, [esp+0xC0]
    ShufPs(c.xmm[3], c.xmm[1], 0xA8u);  // 00259AD8 shufps xmm3, xmm1, 0xA8
    c.xmm[1] = M128(c.esp + 0x10u);  // 00259ADC movaps xmm1, [esp+0x10]
    SubPs(c.xmm[1], c.xmm[4]);  // 00259AE1 subps xmm1, xmm4
    c.xmm[5] = c.xmm[1];  // 00259AE4 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0xAAu);  // 00259AE7 shufps xmm5, xmm1, 0xAA
    MulPs(c.xmm[3], c.xmm[5]);  // 00259AEB mulps xmm3, xmm5
    c.xmm[5] = c.xmm[1];  // 00259AEE movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 00259AF1 shufps xmm5, xmm1, 0x55
    MulPs(c.xmm[0], c.xmm[5]);  // 00259AF5 mulps xmm0, xmm5
    c.xmm[5] = c.xmm[1];  // 00259AF8 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x00u);  // 00259AFB shufps xmm5, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[5]);  // 00259AFF mulps xmm2, xmm5
    AddPs(c.xmm[2], c.xmm[0]);  // 00259B02 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 00259B05 movaps xmm0, xmm2
    c.ebx = 0u;  // 00259B08 xor ebx, ebx
    ua = c.eax;
    AddPs(c.xmm[0], c.xmm[3]);  // 00259B0C addps xmm0, xmm3
    M128(c.esp + 0x80u) = c.xmm[0];  // 00259B0F movaps [esp+0x80], xmm0
    if (int32_t(ua) == 0) goto loc_00259B6C;  // 00259B17 jbe 0x00259B6C
    W32(c.esp + 0x24u, c.ebx);  // 00259B19 mov [esp+0x24], ebx
    // 00259B1D lea ecx, [ecx] (filler)
loc_00259B20:
    c.eax = R32(c.edi + 0x4u);  // 00259B20 mov eax, [edi+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00259B23 mov ecx, [esp+0x24]
    LoadSS(c, 2, R32(c.ebp + 0xCu));  // 00259B27 movss xmm2, dword ptr [ebp+0x0C]
    c.eax = c.eax + c.ecx;  // 00259B2C add eax, ecx
    c.ecx = c.esp + 0x80u;  // 00259B2E lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00259B35 push ecx
    c.esi = c.ecx;  // 00259B36 mov esi, ecx
    CallAt(c, 0x002C6400, 0x00259B3D);  // 00259B38 call 0x002C6400
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 00259B3D mov cl, byte ptr [esp+0x13]
    SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 00259B41 or cl, al
    c.eax = R32(c.edi);  // 00259B43 mov eax, [edi]
    W8(c.esp + 0x13u, uint8_t((c.ecx & 0xFF)));  // 00259B45 mov byte ptr [esp+0x13], cl
    c.ecx = R32(c.esp + 0x28u);  // 00259B49 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00259B4D add esp, 0x04
    c.ebx = c.ebx + 1u;  // 00259B50 inc ebx
    c.ecx = c.ecx + 0x40u;  // 00259B51 add ecx, 0x40
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x24u, c.ecx);  // 00259B56 mov [esp+0x24], ecx
    if (ua < ub) goto loc_00259B20;  // 00259B5A jb 0x00259B20
    c.xmm[0] = M128(c.esp + 0x80u);  // 00259B5C movaps xmm0, [esp+0x80]
    c.xmm[4] = M128(c.esp + 0xC0u);  // 00259B64 movaps xmm4, [esp+0xC0]
loc_00259B6C:
    c.xmm[2] = M128(c.esp + 0xB0u);  // 00259B6C movaps xmm2, [esp+0xB0]
    c.xmm[3] = M128(c.esp + 0xA0u);  // 00259B74 movaps xmm3, [esp+0xA0]
    c.edx = R32(c.ebp + 0x18u);  // 00259B7C mov edx, [ebp+0x18]
    c.xmm[1] = c.xmm[0];  // 00259B7F movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00259B82 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 00259B86 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00259B89 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00259B8C shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 00259B90 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00259B93 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00259B96 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x90u);  // 00259B9A movaps xmm0, [esp+0x90]
    MulPs(c.xmm[0], c.xmm[1]);  // 00259BA2 mulps xmm0, xmm1
    AddPs(c.xmm[4], c.xmm[0]);  // 00259BA5 addps xmm4, xmm0
    AddPs(c.xmm[4], c.xmm[3]);  // 00259BA8 addps xmm4, xmm3
    c.xmm[0] = c.xmm[4];  // 00259BAB movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[2]);  // 00259BAE addps xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[0];  // 00259BB1 movaps [esp+0x10], xmm0
loc_00259BB6:
    c.eax = R32(c.esp + 0x30u);  // 00259BB6 mov eax, [esp+0x30]
    c.esi = R32(c.esp + 0x28u);  // 00259BBA mov esi, [esp+0x28]
    c.ecx = R32(c.edx);  // 00259BBE mov ecx, [edx]
    c.eax = c.eax + 1u;  // 00259BC0 inc eax
    c.esi = c.esi + 0x4u;  // 00259BC1 add esi, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x30u, c.eax);  // 00259BC6 mov [esp+0x30], eax
    W32(c.esp + 0x28u, c.esi);  // 00259BCA mov [esp+0x28], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00259A30;  // 00259BCE jl 0x00259A30
loc_00259BD4:
    c.edx = R32(c.ebp + 0x14u);  // 00259BD4 mov edx, [ebp+0x14]
    c.edi = R32(c.edx + 0x804u);  // 00259BD7 mov edi, [edx+0x804]
    c.ebx = 0u;  // 00259BDD xor ebx, ebx
    if (int32_t(c.edi) <= 0) goto loc_00259C12;  // 00259BE1 jle 0x00259C12
loc_00259BE3:
    c.eax = R32(c.ebp + 0x14u);  // 00259BE3 mov eax, [ebp+0x14]
    c.ecx = R32(c.eax + 0x800u);  // 00259BE6 mov ecx, [eax+0x800]
    c.eax = R32(c.ecx + c.ebx * 4);  // 00259BEC mov eax, [ecx+ebx*4]
    LoadSS(c, 2, R32(c.ebp + 0xCu));  // 00259BEF movss xmm2, dword ptr [ebp+0x0C]
    c.edx = c.esp + 0x10u;  // 00259BF4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00259BF8 push edx
    c.esi = c.edx;  // 00259BF9 mov esi, edx
    CallAt(c, 0x002C6400, 0x00259C00);  // 00259BFB call 0x002C6400
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x13u)));  // 00259C00 mov dl, byte ptr [esp+0x13]
    SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 00259C04 or dl, al
    c.esp = c.esp + 0x4u;  // 00259C06 add esp, 0x04
    c.ebx = c.ebx + 1u;  // 00259C09 inc ebx
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00259C0C mov byte ptr [esp+0x0F], dl
    if (int32_t(ua) < int32_t(ub)) goto loc_00259BE3;  // 00259C10 jl 0x00259BE3
loc_00259C12:
    c.eax = R32(c.ebp + 0x10u);  // 00259C12 mov eax, [ebp+0x10]
    c.ebx = R32(c.eax + 0x1004u);  // 00259C15 mov ebx, [eax+0x1004]
    if (int32_t(c.ebx) <= 0) goto loc_00259D13;  // 00259C1D jle 0x00259D13
    c.esi = R32(c.eax + 0x1000u);  // 00259C23 mov esi, [eax+0x1000]
    // 00259C29 lea esp, [esp] (filler)
loc_00259C30:
    c.eax = R32(c.esi + 0x4u);  // 00259C30 mov eax, [esi+0x04]
    c.ecx = R32(c.esi);  // 00259C33 mov ecx, [esi]
    c.edi = R32(c.ecx + 0x44u);  // 00259C35 mov edi, [ecx+0x44]
    c.edx = c.eax;  // 00259C38 mov edx, eax
    c.edx = c.edx << 4u;  // 00259C3A shl edx, 0x04
    c.edx = c.edx + c.edi;  // 00259C3D add edx, edi
    c.edi = R32(c.edx);  // 00259C3F mov edi, [edx]
    W32(c.esp + 0x40u, c.edi);  // 00259C41 mov [esp+0x40], edi
    c.edi = R32(c.edx + 0x4u);  // 00259C45 mov edi, [edx+0x04]
    W32(c.esp + 0x44u, c.edi);  // 00259C48 mov [esp+0x44], edi
    c.edi = R32(c.edx + 0x8u);  // 00259C4C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00259C4F mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00259C52 mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0x3Cu);  // 00259C56 mov edx, [ecx+0x3C]
    c.eax = R32(c.edx + c.eax * 4);  // 00259C59 mov eax, [edx+eax*4]
    c.ecx = R32(c.ecx + 0x34u);  // 00259C5C mov ecx, [ecx+0x34]
    c.edx = c.eax;  // 00259C5F mov edx, eax
    c.edx = c.edx & 0x3Fu;  // 00259C61 and edx, 0x3F
    c.edx = c.edx << 4u;  // 00259C64 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 00259C67 add edx, ecx
    W32(c.esp + 0x48u, c.edi);  // 00259C69 mov [esp+0x48], edi
    c.edi = R32(c.edx);  // 00259C6D mov edi, [edx]
    W32(c.esp + 0x50u, c.edi);  // 00259C6F mov [esp+0x50], edi
    c.edi = R32(c.edx + 0x4u);  // 00259C73 mov edi, [edx+0x04]
    W32(c.esp + 0x54u, c.edi);  // 00259C76 mov [esp+0x54], edi
    c.edi = R32(c.edx + 0x8u);  // 00259C7A mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00259C7D mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 00259C80 mov [esp+0x5C], edx
    c.edx = c.eax;  // 00259C84 mov edx, eax
    c.edx = c.edx >> 6u;  // 00259C86 shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 00259C89 and edx, 0x3F
    c.edx = c.edx << 4u;  // 00259C8C shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 00259C8F add edx, ecx
    c.eax = c.eax >> 12u;  // 00259C91 shr eax, 0x0C
    c.eax = c.eax & 0x3Fu;  // 00259C94 and eax, 0x3F
    W32(c.esp + 0x58u, c.edi);  // 00259C97 mov [esp+0x58], edi
    c.edi = R32(c.edx);  // 00259C9B mov edi, [edx]
    c.eax = c.eax << 4u;  // 00259C9D shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 00259CA0 add eax, ecx
    c.ecx = R32(c.eax);  // 00259CA2 mov ecx, [eax]
    W32(c.esp + 0x60u, c.edi);  // 00259CA4 mov [esp+0x60], edi
    c.edi = R32(c.edx + 0x4u);  // 00259CA8 mov edi, [edx+0x04]
    W32(c.esp + 0x64u, c.edi);  // 00259CAB mov [esp+0x64], edi
    c.edi = R32(c.edx + 0x8u);  // 00259CAF mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00259CB2 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 00259CB5 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x4u);  // 00259CB9 mov edx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 00259CBC mov [esp+0x70], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00259CC0 mov ecx, [eax+0x08]
    W32(c.esp + 0x74u, c.edx);  // 00259CC3 mov [esp+0x74], edx
    c.edx = R32(c.eax + 0xCu);  // 00259CC7 mov edx, [eax+0x0C]
    W32(c.esp + 0x78u, c.ecx);  // 00259CCA mov [esp+0x78], ecx
    c.eax = c.esp + 0x40u;  // 00259CCE lea eax, [esp+0x40]
    Push(c, c.eax);  // 00259CD2 push eax
    c.ecx = c.esp + 0x74u;  // 00259CD3 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00259CD7 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 00259CD8 mov ecx, [ebp+0x0C]
    W32(c.esp + 0x84u, c.edx);  // 00259CDB mov [esp+0x84], edx
    c.edx = c.esp + 0x68u;  // 00259CE2 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00259CE6 push edx
    c.eax = c.esp + 0x5Cu;  // 00259CE7 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00259CEB push eax
    Push(c, c.ecx);  // 00259CEC push ecx
    c.ecx = c.esp + 0x24u;  // 00259CED lea ecx, [esp+0x24]
    c.eax = c.ecx;  // 00259CF1 mov eax, ecx
    W32(c.esp + 0x7Cu, c.edi);  // 00259CF3 mov [esp+0x7C], edi
    CallAt(c, 0x002D1F30, 0x00259CFC);  // 00259CF7 call 0x002D1F30
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x23u)));  // 00259CFC mov dl, byte ptr [esp+0x23]
    SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 00259D00 or dl, al
    c.esp = c.esp + 0x14u;  // 00259D02 add esp, 0x14
    c.esi = c.esi + 0x8u;  // 00259D05 add esi, 0x08
    c.ebx = c.ebx - 1u;  // 00259D08 dec ebx
    ua = c.ebx;
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00259D09 mov byte ptr [esp+0x0F], dl
    if (ua != 0) goto loc_00259C30;  // 00259D0D jnz 0x00259C30
loc_00259D13:
    c.ecx = R32(c.ebp + 0x8u);  // 00259D13 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00259D16 mov eax, [esp+0x10]
    c.edx = c.ecx;  // 00259D1A mov edx, ecx
    W32(c.edx, c.eax);  // 00259D1C mov [edx], eax
    c.eax = R32(c.esp + 0x14u);  // 00259D1E mov eax, [esp+0x14]
    W32(c.edx + 0x4u, c.eax);  // 00259D22 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x18u);  // 00259D25 mov eax, [esp+0x18]
    W32(c.edx + 0x8u, c.eax);  // 00259D29 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00259D2C mov eax, [esp+0x1C]
    W32(c.edx + 0xCu, c.eax);  // 00259D30 mov [edx+0x0C], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00259D33 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00259D37 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.eax * 4 + 0x34u);  // 00259D3C subss xmm0, [esp+eax*4+0x34]
    c.eax = c.eax + 1u;  // 00259D42 inc eax
    ua = c.eax; ub = 0x3u;
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00259D46 movss [ecx+0x08], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 00259D4B mov [esp+0x2C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002599E0;  // 00259D4F jl 0x002599E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 00259D55 mov al, byte ptr [esp+0x0F]
    c.edi = Pop(c);  // 00259D59 pop edi
    c.esi = Pop(c);  // 00259D5A pop esi
    c.ebx = Pop(c);  // 00259D5B pop ebx
    c.esp = c.ebp;  // 00259D5C mov esp, ebp
    c.ebp = Pop(c);  // 00259D5E pop ebp
    return Ret(c);  // 00259D5F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001BDC0) { decomp::exact::CM_TriMesh_Dtor(ctx); }
DECOMP_FUNC(0001BEC0) { decomp::exact::CM_TriMesh_DeletingDtor(ctx); }
DECOMP_FUNC(0001C0C0) { decomp::exact::CM_Mesh_DeletingDtor(ctx); }
DECOMP_FUNC(0001C100) { decomp::exact::CM_Brush_DeletingDtor(ctx); }
DECOMP_FUNC(0001D340) { decomp::exact::CM_SphereTriangleContact(ctx); }
DECOMP_FUNC(0001D8B0) { decomp::exact::AnimScriptManager_DeletingDtor(ctx); }
DECOMP_FUNC(0001D8F0) { decomp::exact::AnimScriptCmd_DeletingDtor(ctx); }
DECOMP_FUNC(0001FA90) { decomp::exact::CM_BrushArray_Alloc(ctx); }
DECOMP_FUNC(0001FDA0) { decomp::exact::CM_BrushArray_Free(ctx); }
DECOMP_FUNC(00259990) { decomp::exact::CM_PushCapsuleOutOfListedObjects(ctx); }
