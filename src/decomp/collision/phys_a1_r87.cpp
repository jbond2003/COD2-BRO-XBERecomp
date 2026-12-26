// collision / phys, agent 1 round 87: the physics solver's rows made from shape pairs, contacts and joints, its
// iterations, and the islands of touching bodies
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

// Phys_ShapeContact (000B2A90): (shape a and its matrix, shape b and its matrix, the closest point record, where to write the contact points and normal) one contact between two convex shapes: Gjk_ClosestPoints on them; far apart, al 0; apart but touching with their margins, the points moved along the unit normal and al 1; overlapping, a direction out is asked of shape b (its method +0x10), shape a moved along it and the distance taken again up to five times
void Phys_ShapeContact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B2A90 push ebp
    c.ebp = c.esp;  // 000B2A91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B2A93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x104u;  // 000B2A96 sub esp, 0x104
    Push(c, c.ebx);  // 000B2A9C push ebx
    Push(c, c.esi);  // 000B2A9D push esi
    Push(c, c.edi);  // 000B2A9E push edi
    c.edi = R32(c.ebp + 0x14u);  // 000B2A9F mov edi, [ebp+0x14]
    c.esi = R32(c.ebp + 0xCu);  // 000B2AA2 mov esi, [ebp+0x0C]
    c.ebx = c.edi + 0x20u;  // 000B2AA5 lea ebx, [edi+0x20]
    c.eax = c.ebx;  // 000B2AA8 mov eax, ebx
    c.ecx = R32(c.eax);  // 000B2AAA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B2AAC mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 000B2AAF mov [esp+0x60], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B2AB3 mov ecx, [eax+0x08]
    W32(c.esp + 0x64u, c.edx);  // 000B2AB6 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0xCu);  // 000B2ABA mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x24u);  // 000B2ABD mov eax, [ebp+0x24]
    Push(c, c.eax);  // 000B2AC0 push eax
    c.eax = R32(c.ebp + 0x18u);  // 000B2AC1 mov eax, [ebp+0x18]
    W32(c.esp + 0x6Cu, c.ecx);  // 000B2AC4 mov [esp+0x6C], ecx
    c.ecx = R32(c.ebp + 0x20u);  // 000B2AC8 mov ecx, [ebp+0x20]
    Push(c, c.ecx);  // 000B2ACB push ecx
    c.ecx = R32(0x8BD430u);  // 000B2ACC mov ecx, [0x008BD430]
    W32(c.esp + 0x74u, c.edx);  // 000B2AD2 mov [esp+0x74], edx
    c.edx = R32(c.ebp + 0x1Cu);  // 000B2AD6 mov edx, [ebp+0x1C]
    Push(c, c.edx);  // 000B2AD9 push edx
    Push(c, c.eax);  // 000B2ADA push eax
    c.eax = R32(c.ebp + 0x10u);  // 000B2ADB mov eax, [ebp+0x10]
    Push(c, 0x0u);  // 000B2ADE push 0x00
    Push(c, c.ecx);  // 000B2AE0 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000B2AE1 mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x58u;  // 000B2AE4 lea edx, [esp+0x58]
    Push(c, c.edx);  // 000B2AE8 push edx
    Push(c, c.eax);  // 000B2AE9 push eax
    Push(c, c.esi);  // 000B2AEA push esi
    Push(c, c.ecx);  // 000B2AEB push ecx
    CallAt(c, 0x000B1B40, 0x000B2AF1);  // 000B2AEC call 0x000B1B40
    c.ecx = R32(c.esp + 0x88u);  // 000B2AF1 mov ecx, [esp+0x88]
    c.edx = c.ebx;  // 000B2AF8 mov edx, ebx
    W32(c.edx, c.ecx);  // 000B2AFA mov [edx], ecx
    c.ecx = R32(c.esp + 0x8Cu);  // 000B2AFC mov ecx, [esp+0x8C]
    W32(c.edx + 0x4u, c.ecx);  // 000B2B03 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x90u);  // 000B2B06 mov ecx, [esp+0x90]
    W32(c.edx + 0x8u, c.ecx);  // 000B2B0D mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x94u);  // 000B2B10 mov ecx, [esp+0x94]
    c.esp = c.esp + 0x28u;  // 000B2B17 add esp, 0x28
    ua = c.eax;
    W32(c.edx + 0xCu, c.ecx);  // 000B2B1C mov [edx+0x0C], ecx
    if (ua == 0) goto loc_000B2D51;  // 000B2B1F jz 0x000B2D51
    if (c.eax != 0x1u) goto loc_000B2BD4;  // 000B2B28 jnz 0x000B2BD4
    c.xmm[0] = M128(c.ebx);  // 000B2B2E movaps xmm0, [ebx]
    MulPs(c.xmm[0], c.xmm[0]);  // 000B2B31 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000B2B34 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B2B37 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B2B3A shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B2B3E shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B2B42 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B2B46 addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B2B4A movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B2B4F movss xmm0, dword ptr [esp+0x30]
    if (!(c.xmm[0].f[0] > F(0x8BD434u))) goto loc_000B2BD4;  // 000B2B5C jbe 0x000B2BD4
    x87_push(c, double(F(c.esp + 0x30u)));  // 000B2B5E fld [esp+0x30]
    c.edi = c.edi + 0x10u;  // 000B2B62 add edi, 0x10
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B2B65 fsqrt
    FstpF(c, c.esp + 0x1Cu);  // 000B2B67 fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000B2B6B movss xmm0, dword ptr [esp+0x1C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B2B71 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000B2B75 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000B2B78 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.ebx);  // 000B2B7C movaps xmm0, [ebx]
    DivPs(c.xmm[0], c.xmm[1]);  // 000B2B7F divps xmm0, xmm1
    LoadSS(c, 1, R32(0x7CCE08u));  // 000B2B82 movss xmm1, dword ptr [0x007CCE08]
    M128(c.ebx) = c.xmm[0];  // 000B2B8A movaps [ebx], xmm0
    c.xmm[0] = M128(c.ebx);  // 000B2B8D movaps xmm0, [ebx]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B2B90 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B2B94 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 000B2B97 movaps xmm1, [esp+0x40]
    SubPs(c.xmm[1], c.xmm[0]);  // 000B2B9C subps xmm1, xmm0
    M128(c.edi + 0xFFFFFFF0u) = c.xmm[1];  // 000B2B9F movups [edi-0x10], xmm1
    c.xmm[1] = M128(c.esp + 0x50u);  // 000B2BA3 movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[0]);  // 000B2BA8 addps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 000B2BAB movaps [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 000B2BB0 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 000B2BB4 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 000B2BB8 mov ecx, [esp+0x28]
    W32(c.edi, c.edx);  // 000B2BBC mov [edi], edx
    c.edx = R32(c.esp + 0x2Cu);  // 000B2BBE mov edx, [esp+0x2C]
    W32(c.edi + 0x4u, c.eax);  // 000B2BC2 mov [edi+0x04], eax
    W32(c.edi + 0x8u, c.ecx);  // 000B2BC5 mov [edi+0x08], ecx
    W32(c.edi + 0xCu, c.edx);  // 000B2BC8 mov [edi+0x0C], edx
    SetLow8(c.eax, 0x1u);  // 000B2BCB mov al, 0x01
    c.edi = Pop(c);  // 000B2BCD pop edi
    c.esi = Pop(c);  // 000B2BCE pop esi
    c.ebx = Pop(c);  // 000B2BCF pop ebx
    c.esp = c.ebp;  // 000B2BD0 mov esp, ebp
    c.ebp = Pop(c);  // 000B2BD2 pop ebp
    return Ret(c);  // 000B2BD3 ret
loc_000B2BD4:
    c.ecx = 0x10u;  // 000B2BD4 mov ecx, 0x10
    c.edi = c.esp + 0xD0u;  // 000B2BD9 lea edi, [esp+0xD0]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B2BE0 rep movsd
    c.edi = R32(c.ebp + 0x8u);  // 000B2BE2 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x1Cu);  // 000B2BE5 mov eax, [edi+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 000B2BE8 mov [esp+0x18], eax
    c.ecx = c.edi + 0x10u;  // 000B2BEC lea ecx, [edi+0x10]
    c.edx = R32(c.ecx);  // 000B2BEF mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000B2BF1 mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 000B2BF4 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2BF8 mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000B2BFB mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 000B2BFF mov eax, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000B2C02 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 000B2C06 mov [esp+0x2C], eax
    c.eax = R32(c.ebp + 0xCu);  // 000B2C0A mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 000B2C0D mov ecx, eax
    c.edx = R32(c.ecx);  // 000B2C0F mov edx, [ecx]
    W32(c.esp + 0xB0u, c.edx);  // 000B2C11 mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B2C18 mov edx, [ecx+0x04]
    W32(c.esp + 0xB4u, c.edx);  // 000B2C1B mov [esp+0xB4], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2C22 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B2C25 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xB8u, c.edx);  // 000B2C28 mov [esp+0xB8], edx
    c.xmm[0] = M128(c.esp + 0x20u);  // 000B2C2F movaps xmm0, [esp+0x20]
    W32(c.esp + 0xBCu, c.ecx);  // 000B2C34 mov [esp+0xBC], ecx
    c.edx = c.eax + 0x10u;  // 000B2C3B lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000B2C3E mov ecx, [edx]
    W32(c.esp + 0xA0u, c.ecx);  // 000B2C40 mov [esp+0xA0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B2C47 mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0xB0u);  // 000B2C4A movaps xmm2, [esp+0xB0]
    W32(c.esp + 0xA4u, c.ecx);  // 000B2C52 mov [esp+0xA4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B2C59 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B2C5C mov edx, [edx+0x0C]
    W32(c.esp + 0xA8u, c.ecx);  // 000B2C5F mov [esp+0xA8], ecx
    c.ecx = c.eax + 0x20u;  // 000B2C66 lea ecx, [eax+0x20]
    W32(c.esp + 0xACu, c.edx);  // 000B2C69 mov [esp+0xAC], edx
    c.edx = R32(c.ecx);  // 000B2C70 mov edx, [ecx]
    c.xmm[3] = M128(c.esp + 0xA0u);  // 000B2C72 movaps xmm3, [esp+0xA0]
    c.esi = R32(c.ebp + 0x10u);  // 000B2C7A mov esi, [ebp+0x10]
    W32(c.esp + 0x30u, c.edx);  // 000B2C7D mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B2C81 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000B2C84 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2C88 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B2C8B mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 000B2C8E add eax, 0x30
    W32(c.esp + 0x1Cu, c.eax);  // 000B2C91 mov [esp+0x1C], eax
    W32(c.esp + 0x38u, c.edx);  // 000B2C95 mov [esp+0x38], edx
    c.edx = R32(c.eax);  // 000B2C99 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 000B2C9B mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B2C9F mov ecx, [eax+0x04]
    W32(c.esp + 0xC0u, c.edx);  // 000B2CA2 mov [esp+0xC0], edx
    c.edx = R32(c.eax + 0x8u);  // 000B2CA9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B2CAC mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000B2CAF movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000B2CB2 shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 000B2CB6 mulps xmm2, xmm1
    W32(c.esp + 0xC4u, c.ecx);  // 000B2CB9 mov [esp+0xC4], ecx
    W32(c.esp + 0xCCu, c.eax);  // 000B2CC0 mov [esp+0xCC], eax
    W32(c.esp + 0xC8u, c.edx);  // 000B2CC7 mov [esp+0xC8], edx
    c.xmm[1] = M128(c.esp + 0xC0u);  // 000B2CCE movaps xmm1, [esp+0xC0]
    c.edx = R32(c.esi);  // 000B2CD6 mov edx, [esi]
    AddPs(c.xmm[1], c.xmm[2]);  // 000B2CD8 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000B2CDB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B2CDE shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 000B2CE2 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000B2CE5 movaps xmm2, xmm0
    c.eax = c.esp + 0x7Cu;  // 000B2CE8 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 000B2CEC push eax
    c.eax = R32(c.esp + 0x1Cu);  // 000B2CED mov eax, [esp+0x1C]
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B2CF1 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x34u);  // 000B2CF5 movaps xmm0, [esp+0x34]
    c.ecx = c.esp + 0x84u;  // 000B2CFA lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 000B2D01 push ecx
    AddPs(c.xmm[1], c.xmm[3]);  // 000B2D02 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000B2D05 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 000B2D08 addps xmm1, xmm0
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 000B2D0B mov dword ptr [esp+0x84], 0xFFFFFFFF
    M128(c.esp + 0x38u) = c.xmm[1];  // 000B2D16 movaps [esp+0x38], xmm1
    Push(c, c.eax);  // 000B2D1B push eax
    c.ecx = c.esp + 0x3Cu;  // 000B2D1C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 000B2D20 push ecx
    c.ecx = c.esi;  // 000B2D21 mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x000B2D26);  // 000B2D23 call [edx+0x10]
    if ((c.eax & 0xFF) != 0) goto loc_000B2D5A;  // 000B2D28 jnz 0x000B2D5A
    c.edx = R32(c.esp + 0x90u);  // 000B2D2A mov edx, [esp+0x90]
    c.eax = R32(c.esp + 0x94u);  // 000B2D31 mov eax, [esp+0x94]
    c.ecx = R32(c.esp + 0x98u);  // 000B2D38 mov ecx, [esp+0x98]
    W32(c.ebx, c.edx);  // 000B2D3F mov [ebx], edx
    c.edx = R32(c.esp + 0x9Cu);  // 000B2D41 mov edx, [esp+0x9C]
    W32(c.ebx + 0x4u, c.eax);  // 000B2D48 mov [ebx+0x04], eax
    W32(c.ebx + 0x8u, c.ecx);  // 000B2D4B mov [ebx+0x08], ecx
    W32(c.ebx + 0xCu, c.edx);  // 000B2D4E mov [ebx+0x0C], edx
loc_000B2D51:
    SetLow8(c.eax, 0u);  // 000B2D51 xor al, al
    c.edi = Pop(c);  // 000B2D53 pop edi
    c.esi = Pop(c);  // 000B2D54 pop esi
    c.ebx = Pop(c);  // 000B2D55 pop ebx
    c.esp = c.ebp;  // 000B2D56 mov esp, ebp
    c.ebp = Pop(c);  // 000B2D58 pop ebp
    return Ret(c);  // 000B2D59 ret
loc_000B2D5A:
    c.ecx = R32(c.esp + 0x90u);  // 000B2D5A mov ecx, [esp+0x90]
    c.edx = R32(c.esp + 0x94u);  // 000B2D61 mov edx, [esp+0x94]
    LoadSS(c, 0, R32(0x7CCE18u));  // 000B2D68 movss xmm0, dword ptr [0x007CCE18]
    c.eax = c.ebx;  // 000B2D70 mov eax, ebx
    W32(c.eax, c.ecx);  // 000B2D72 mov [eax], ecx
    c.ecx = R32(c.esp + 0x98u);  // 000B2D74 mov ecx, [esp+0x98]
    W32(c.eax + 0x4u, c.edx);  // 000B2D7B mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x9Cu);  // 000B2D7E mov edx, [esp+0x9C]
    W32(c.eax + 0x8u, c.ecx);  // 000B2D85 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 000B2D88 mov [eax+0x0C], edx
loc_000B2D8B:
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000B2D8B movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, 0x0u);  // 000B2D91 mov dword ptr [esp+0x14], 0x00
    // 000B2D99 lea esp, [esp] (filler)
loc_000B2DA0:
    c.xmm[0] = M128(c.esp + 0x100u);  // 000B2DA0 movaps xmm0, [esp+0x100]
    c.xmm[1] = M128(c.esp + 0x90u);  // 000B2DA8 movaps xmm1, [esp+0x90]
    AddPs(c.xmm[0], c.xmm[1]);  // 000B2DB0 addps xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 000B2DB3 movaps [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 000B2DB8 mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x20u);  // 000B2DBC mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x28u);  // 000B2DC0 mov edx, [esp+0x28]
    W32(c.esp + 0x104u, c.ecx);  // 000B2DC4 mov [esp+0x104], ecx
    W32(c.esp + 0x100u, c.eax);  // 000B2DCB mov [esp+0x100], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000B2DD2 mov eax, [esp+0x2C]
    W32(c.esp + 0x108u, c.edx);  // 000B2DD6 mov [esp+0x108], edx
    W32(c.esp + 0x10Cu, c.eax);  // 000B2DDD mov [esp+0x10C], eax
    c.ecx = c.ebx;  // 000B2DE4 mov ecx, ebx
    c.edx = R32(c.ecx);  // 000B2DE6 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000B2DE8 mov eax, [ecx+0x04]
    W32(c.esp + 0x60u, c.edx);  // 000B2DEB mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2DEF mov edx, [ecx+0x08]
    W32(c.esp + 0x64u, c.eax);  // 000B2DF2 mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0xCu);  // 000B2DF6 mov eax, [ecx+0x0C]
    c.ecx = R32(c.ebp + 0x24u);  // 000B2DF9 mov ecx, [ebp+0x24]
    Push(c, c.ecx);  // 000B2DFC push ecx
    c.ecx = R32(c.ebp + 0x18u);  // 000B2DFD mov ecx, [ebp+0x18]
    W32(c.esp + 0x6Cu, c.edx);  // 000B2E00 mov [esp+0x6C], edx
    c.edx = R32(c.ebp + 0x20u);  // 000B2E04 mov edx, [ebp+0x20]
    Push(c, c.edx);  // 000B2E07 push edx
    c.edx = R32(0x8BD430u);  // 000B2E08 mov edx, [0x008BD430]
    W32(c.esp + 0x74u, c.eax);  // 000B2E0E mov [esp+0x74], eax
    c.eax = R32(c.ebp + 0x1Cu);  // 000B2E12 mov eax, [ebp+0x1C]
    Push(c, c.eax);  // 000B2E15 push eax
    Push(c, c.ecx);  // 000B2E16 push ecx
    Push(c, 0x1u);  // 000B2E17 push 0x01
    Push(c, c.edx);  // 000B2E19 push edx
    c.eax = c.esp + 0x58u;  // 000B2E1A lea eax, [esp+0x58]
    Push(c, c.eax);  // 000B2E1E push eax
    Push(c, c.esi);  // 000B2E1F push esi
    c.ecx = c.esp + 0xF0u;  // 000B2E20 lea ecx, [esp+0xF0]
    Push(c, c.ecx);  // 000B2E27 push ecx
    Push(c, c.edi);  // 000B2E28 push edi
    CallAt(c, 0x000B1B40, 0x000B2E2E);  // 000B2E29 call 0x000B1B40
    c.ecx = R32(c.esp + 0x88u);  // 000B2E2E mov ecx, [esp+0x88]
    c.edx = c.ebx;  // 000B2E35 mov edx, ebx
    W32(c.edx, c.ecx);  // 000B2E37 mov [edx], ecx
    c.ecx = R32(c.esp + 0x8Cu);  // 000B2E39 mov ecx, [esp+0x8C]
    W32(c.edx + 0x4u, c.ecx);  // 000B2E40 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x90u);  // 000B2E43 mov ecx, [esp+0x90]
    W32(c.edx + 0x8u, c.ecx);  // 000B2E4A mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x94u);  // 000B2E4D mov ecx, [esp+0x94]
    W32(c.edx + 0xCu, c.ecx);  // 000B2E54 mov [edx+0x0C], ecx
    c.xmm[0] = M128(c.ebx);  // 000B2E57 movaps xmm0, [ebx]
    MulPs(c.xmm[0], c.xmm[0]);  // 000B2E5A mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000B2E5D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B2E60 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B2E63 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B2E67 shufps xmm2, xmm0, 0x55
    c.esp = c.esp + 0x28u;  // 000B2E6B add esp, 0x28
    ua = c.eax;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B2E70 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B2E74 addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B2E78 movaps [esp+0x30], xmm0
    if (ua != 0) {  // 000B2E7D jz 0x000B2E9A
        c.eax = R32(c.esp + 0x14u);  // 000B2E7F mov eax, [esp+0x14]
        c.eax = c.eax + 1u;  // 000B2E83 inc eax
        ua = c.eax; ub = 0x5u;
        W32(c.esp + 0x14u, c.eax);  // 000B2E87 mov [esp+0x14], eax
        if (int32_t(ua) <= int32_t(ub)) goto loc_000B2DA0;  // 000B2E8B jle 0x000B2DA0
        SetLow8(c.eax, 0u);  // 000B2E91 xor al, al
        c.edi = Pop(c);  // 000B2E93 pop edi
        c.esi = Pop(c);  // 000B2E94 pop esi
        c.ebx = Pop(c);  // 000B2E95 pop ebx
        c.esp = c.ebp;  // 000B2E96 mov esp, ebp
        c.ebp = Pop(c);  // 000B2E98 pop ebp
        return Ret(c);  // 000B2E99 ret
    }
    c.edx = R32(c.esp + 0x14u);  // 000B2E9A mov edx, [esp+0x14]
    c.edx = c.edx + 1u;  // 000B2E9E inc edx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000B2E9F cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7CCE00u));  // 000B2EA3 addss xmm0, [0x007CCE00]
    c.xmm[1] = c.xmm[0];  // 000B2EAB movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B2EAE mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B2EB2 movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_000B2D51;  // 000B2EBB jnbe 0x000B2D51
    x87_push(c, double(F(c.esp + 0x30u)));  // 000B2EC1 fld [esp+0x30]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B2EC5 fsqrt
    FstpF(c, c.esp + 0x14u);  // 000B2EC7 fstp [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000B2ECB movss xmm0, dword ptr [esp+0x14]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B2ED1 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000B2ED5 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000B2ED8 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.ebx);  // 000B2EDC movaps xmm0, [ebx]
    DivPs(c.xmm[0], c.xmm[1]);  // 000B2EDF divps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x90u);  // 000B2EE2 movaps xmm1, [esp+0x90]
    M128(c.ebx) = c.xmm[0];  // 000B2EEA movaps [ebx], xmm0
    c.xmm[0] = M128(c.ebx);  // 000B2EED movaps xmm0, [ebx]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B2EF0 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000B2EF3 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B2EF6 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B2EF9 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B2EFD shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B2F01 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B2F05 addss xmm0, xmm1
    M128(c.esp + 0xA0u) = c.xmm[0];  // 000B2F09 movaps [esp+0xA0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 000B2F11 movss xmm0, dword ptr [esp+0xA0]
    if (c.xmm[0].f[0] > F(0x7CCE14u)) goto loc_000B2F92;  // 000B2F21 jnbe 0x000B2F92
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 000B2F23 movss xmm2, dword ptr [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 000B2F29 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB88u);  // 000B2F2C subss xmm1, [0x0083EB88]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_000B2F92;  // 000B2F37 jnbe 0x000B2F92
    c.eax = c.ebx;  // 000B2F39 mov eax, ebx
    c.ecx = R32(c.eax);  // 000B2F3B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B2F3D mov edx, [eax+0x04]
    W32(c.esp + 0x90u, c.ecx);  // 000B2F40 mov [esp+0x90], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B2F47 mov ecx, [eax+0x08]
    W32(c.esp + 0x94u, c.edx);  // 000B2F4A mov [esp+0x94], edx
    c.edx = R32(c.eax + 0xCu);  // 000B2F51 mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x1Cu);  // 000B2F54 mov eax, [esp+0x1C]
    W32(c.esp + 0x98u, c.ecx);  // 000B2F58 mov [esp+0x98], ecx
    c.ecx = R32(c.eax);  // 000B2F5F mov ecx, [eax]
    W32(c.esp + 0x9Cu, c.edx);  // 000B2F61 mov [esp+0x9C], edx
    c.edx = R32(c.eax + 0x4u);  // 000B2F68 mov edx, [eax+0x04]
    W32(c.esp + 0x100u, c.ecx);  // 000B2F6B mov [esp+0x100], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B2F72 mov ecx, [eax+0x08]
    W32(c.esp + 0x104u, c.edx);  // 000B2F75 mov [esp+0x104], edx
    c.edx = R32(c.eax + 0xCu);  // 000B2F7C mov edx, [eax+0x0C]
    W32(c.esp + 0x108u, c.ecx);  // 000B2F7F mov [esp+0x108], ecx
    W32(c.esp + 0x10Cu, c.edx);  // 000B2F86 mov [esp+0x10C], edx
    goto loc_000B2D8B;  // 000B2F8D jmp 0x000B2D8B
loc_000B2F92:
    LoadSS(c, 0, R32(0x7CCE08u));  // 000B2F92 movss xmm0, dword ptr [0x007CCE08]
    c.xmm[1] = M128(c.ebx);  // 000B2F9A movaps xmm1, [ebx]
    c.eax = R32(c.esp + 0x1Cu);  // 000B2F9D mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x50u);  // 000B2FA1 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 000B2FA5 mov edx, [esp+0x54]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B2FA9 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B2FAD mulps xmm1, xmm0
    c.xmm[0] = M128(c.eax);  // 000B2FB0 movaps xmm0, [eax]
    SubPs(c.xmm[0], M128(c.esp + 0x20u));  // 000B2FB3 subps xmm0, [esp+0x20]
    c.eax = R32(c.ebp + 0x14u);  // 000B2FB8 mov eax, [ebp+0x14]
    SubPs(c.xmm[0], c.xmm[1]);  // 000B2FBB subps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 000B2FBE movaps xmm1, [esp+0x40]
    c.eax = c.eax + 0x10u;  // 000B2FC3 add eax, 0x10
    AddPs(c.xmm[1], c.xmm[0]);  // 000B2FC6 addps xmm1, xmm0
    M128(c.eax + 0xFFFFFFF0u) = c.xmm[1];  // 000B2FC9 movups [eax-0x10], xmm1
    W32(c.eax, c.ecx);  // 000B2FCD mov [eax], ecx
    c.ecx = R32(c.esp + 0x58u);  // 000B2FCF mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 000B2FD3 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x5Cu);  // 000B2FD6 mov edx, [esp+0x5C]
    c.edi = Pop(c);  // 000B2FDA pop edi
    W32(c.eax + 0x8u, c.ecx);  // 000B2FDB mov [eax+0x08], ecx
    c.esi = Pop(c);  // 000B2FDE pop esi
    W32(c.eax + 0xCu, c.edx);  // 000B2FDF mov [eax+0x0C], edx
    SetLow8(c.eax, 0x1u);  // 000B2FE2 mov al, 0x01
    c.ebx = Pop(c);  // 000B2FE4 pop ebx
    c.esp = c.ebp;  // 000B2FE5 mov esp, ebp
    c.ebp = Pop(c);  // 000B2FE7 pop ebp
    return Ret(c);  // 000B2FE8 ret
}

// PhysStrut_AddRows (000B68A0): (ecx a strut between two bodies with its on flags at +0xA4 and state at +0xA0, stack the world and the time step; ret 8) its solver rows made: the anchors and axis turned to the world (PhysBody_RotateVector), a friction row with a position bias (PhysContact_GetSeparation), a row along the axis across it, the travel over its length kept at +0x8C, and past the travel limit the two rows tied together, else a spring row with its softness and limits; the rows kept at +0xC8, +0xCC and +0xD0
void PhysStrut_AddRows(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B68A0 push ebp
    c.ebp = c.esp;  // 000B68A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B68A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 000B68A6 sub esp, 0xB4
    c.xmm[0] = X86Xmm{};  // 000B68AC xorps xmm0, xmm0
    Push(c, c.ebx);  // 000B68AF push ebx
    Push(c, c.esi);  // 000B68B0 push esi
    c.esi = c.ecx;  // 000B68B1 mov esi, ecx
    c.ecx = R32(c.esi + 0xA4u);  // 000B68B3 mov ecx, [esi+0xA4]
    c.eax = 0u;  // 000B68B9 xor eax, eax
    c.ecx = c.ecx & 0xFFFFFFFBu;  // 000B68BB and ecx, 0xFFFFFFFB
    W32(c.esi + 0xC8u, c.eax);  // 000B68BE mov [esi+0xC8], eax
    W32(c.esi + 0xCCu, c.eax);  // 000B68C4 mov [esi+0xCC], eax
    W32(c.esi + 0xD0u, c.eax);  // 000B68CA mov [esi+0xD0], eax
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000B68D0 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.edi);  // 000B68D4 push edi
    W32(c.esi + 0x90u, c.xmm[0].u[0]);  // 000B68D5 movss [esi+0x90], xmm0
    W32(c.esi + 0xA4u, c.ecx);  // 000B68DD mov [esi+0xA4], ecx
    if ((ua & ub) == 0) goto loc_000B700D;  // 000B68E3 jz 0x000B700D
    c.edi = R32(c.esi);  // 000B68E9 mov edi, [esi]
    c.eax = c.esi + 0x40u;  // 000B68EB lea eax, [esi+0x40]
    Push(c, c.eax);  // 000B68EE push eax
    c.ecx = c.esp + 0x14u;  // 000B68EF lea ecx, [esp+0x14]
    Push(c, c.edi);  // 000B68F3 push edi
    Push(c, c.ecx);  // 000B68F4 push ecx
    CallAt(c, 0x0002AC30, 0x000B68FA);  // 000B68F5 call 0x0002AC30
    LoadSS(c, 0, R32(c.esi + 0x60u));  // 000B68FA movss xmm0, dword ptr [esi+0x60]
    c.edx = c.esi + 0x30u;  // 000B68FF lea edx, [esi+0x30]
    Push(c, c.edx);  // 000B6902 push edx
    c.eax = c.esp + 0x40u;  // 000B6903 lea eax, [esp+0x40]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B6907 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], M128(c.esp + 0x20u));  // 000B690B mulps xmm0, [esp+0x20]
    Push(c, c.edi);  // 000B6910 push edi
    Push(c, c.eax);  // 000B6911 push eax
    M128(c.esp + 0xB8u) = c.xmm[0];  // 000B6912 movaps [esp+0xB8], xmm0
    CallAt(c, 0x0002AC30, 0x000B691F);  // 000B691A call 0x0002AC30
    c.ecx = R32(c.eax);  // 000B691F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B6921 mov edx, [eax+0x04]
    c.ebx = R32(c.esi + 0x4u);  // 000B6924 mov ebx, [esi+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 000B6927 mov [esp+0x38], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B692B mov ecx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 000B692E mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0xCu);  // 000B6932 mov edx, [eax+0x0C]
    c.eax = c.esi + 0x10u;  // 000B6935 lea eax, [esi+0x10]
    Push(c, c.eax);  // 000B6938 push eax
    W32(c.esp + 0x44u, c.ecx);  // 000B6939 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000B693D mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x3Cu);  // 000B6941 movaps xmm0, [esp+0x3C]
    AddPs(c.xmm[0], M128(c.esp + 0xBCu));  // 000B6946 addps xmm0, [esp+0xBC]
    c.ecx = c.esp + 0x6Cu;  // 000B694E lea ecx, [esp+0x6C]
    Push(c, c.ebx);  // 000B6952 push ebx
    Push(c, c.ecx);  // 000B6953 push ecx
    M128(c.esp + 0x84u) = c.xmm[0];  // 000B6954 movaps [esp+0x84], xmm0
    CallAt(c, 0x0002AC30, 0x000B6961);  // 000B695C call 0x0002AC30
    c.edx = c.esp + 0x74u;  // 000B6961 lea edx, [esp+0x74]
    Push(c, c.edx);  // 000B6965 push edx
    c.eax = c.esp + 0x58u;  // 000B6966 lea eax, [esp+0x58]
    Push(c, c.ebx);  // 000B696A push ebx
    Push(c, c.eax);  // 000B696B push eax
    CallAt(c, 0x000B71D0, 0x000B6971);  // 000B696C call 0x000B71D0
    c.ecx = c.esp + 0x90u;  // 000B6971 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 000B6978 push ecx
    c.edx = c.esp + 0xA4u;  // 000B6979 lea edx, [esp+0xA4]
    Push(c, c.edi);  // 000B6980 push edi
    Push(c, c.edx);  // 000B6981 push edx
    W32(c.esp + 0x48u, c.eax);  // 000B6982 mov [esp+0x48], eax
    CallAt(c, 0x000B71D0, 0x000B698B);  // 000B6986 call 0x000B71D0
    c.xmm[0] = M128(c.eax);  // 000B698B movaps xmm0, [eax]
    c.ecx = R32(c.esp + 0x48u);  // 000B698E mov ecx, [esp+0x48]
    c.xmm[1] = M128(c.ecx);  // 000B6992 movaps xmm1, [ecx]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xA4u)));  // 000B6995 mov al, byte ptr [esi+0xA4]
    c.esp = c.esp + 0x3Cu;  // 000B699B add esp, 0x3C
    ua = (c.eax & 0xFF); ub = 0x2u;
    SubPs(c.xmm[0], c.xmm[1]);  // 000B69A0 subps xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B69A3 movaps [esp+0x30], xmm0
    if ((ua & ub) != 0) {  // 000B69A8 jz 0x000B6A78
        c.edx = c.esi + 0x20u;  // 000B69AE lea edx, [esi+0x20]
        Push(c, c.edx);  // 000B69B1 push edx
        c.eax = c.esp + 0x74u;  // 000B69B2 lea eax, [esp+0x74]
        Push(c, c.ebx);  // 000B69B6 push ebx
        Push(c, c.eax);  // 000B69B7 push eax
        CallAt(c, 0x0002AC30, 0x000B69BD);  // 000B69B8 call 0x0002AC30
        c.xmm[0] = M128(c.eax);  // 000B69BD movaps xmm0, [eax]
        c.xmm[1] = M128(0x7CD350u);  // 000B69C0 movaps xmm1, [0x007CD350]
        c.ecx = R32(c.ebp + 0x8u);  // 000B69C7 mov ecx, [ebp+0x08]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B69CA xorps xmm1, xmm0
        c.esp = c.esp + 0xCu;  // 000B69CD add esp, 0x0C
        M128(c.esp + 0xA0u) = c.xmm[1];  // 000B69D0 movaps [esp+0xA0], xmm1
        CallAt(c, 0x0002ADE0, 0x000B69DD);  // 000B69D8 call 0x0002ADE0
        c.edx = R32(0x7CD3B4u);  // 000B69DD mov edx, [0x007CD3B4]
        c.ecx = R32(0x7CD3B0u);  // 000B69E3 mov ecx, [0x007CD3B0]
        LoadSS(c, 0, R32(c.esi + 0x74u));  // 000B69E9 movss xmm0, dword ptr [esi+0x74]
        c.xmm[1] = M128(c.esp + 0x60u);  // 000B69EE movaps xmm1, [esp+0x60]
        c.edi = c.eax;  // 000B69F3 mov edi, eax
        c.eax = R32(0x7CD3B8u);  // 000B69F5 mov eax, [0x007CD3B8]
        W32(c.esp + 0x20u, c.ecx);  // 000B69FA mov [esp+0x20], ecx
        c.ecx = R32(0x7CD3BCu);  // 000B69FE mov ecx, [0x007CD3BC]
        W32(c.esp + 0x24u, c.edx);  // 000B6A04 mov [esp+0x24], edx
        W32(c.esp + 0x28u, c.eax);  // 000B6A08 mov [esp+0x28], eax
        c.edx = c.esp + 0x20u;  // 000B6A0C lea edx, [esp+0x20]
        Push(c, c.edx);  // 000B6A10 push edx
        W32(c.esp + 0x30u, c.ecx);  // 000B6A11 mov [esp+0x30], ecx
        c.eax = c.esi + 0xA8u;  // 000B6A15 lea eax, [esi+0xA8]
        Push(c, c.eax);  // 000B6A1B push eax
        c.eax = R32(c.esi + 0x4u);  // 000B6A1C mov eax, [esi+0x04]
        c.ecx = c.esp + 0xA8u;  // 000B6A1F lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 000B6A26 push ecx
        c.edx = c.esp + 0x5Cu;  // 000B6A27 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 000B6A2B push edx
        c.edx = R32(c.esi);  // 000B6A2C mov edx, [esi]
        Push(c, c.eax);  // 000B6A2E push eax
        c.ecx = c.esp + 0x84u;  // 000B6A2F lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 000B6A36 push ecx
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B6A37 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[0], M128(c.esp + 0x28u));  // 000B6A3B mulps xmm0, [esp+0x28]
        SubPs(c.xmm[1], c.xmm[0]);  // 000B6A40 subps xmm1, xmm0
        Push(c, c.edx);  // 000B6A43 push edx
        c.ecx = c.edi;  // 000B6A44 mov ecx, edi
        M128(c.esp + 0x8Cu) = c.xmm[1];  // 000B6A46 movaps [esp+0x8C], xmm1
        CallAt(c, 0x000BDDD0, 0x000B6A53);  // 000B6A4E call 0x000BDDD0
        LoadSS(c, 0, R32(0x83EB74u));  // 000B6A53 movss xmm0, dword ptr [0x0083EB74]
        c.eax = R32(c.ebp + 0xCu);  // 000B6A5B mov eax, [ebp+0x0C]
        Push(c, 0x40A00000u);  // 000B6A5E push 0x40A00000
        W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 000B6A63 movss [edi+0x60], xmm0
        c.xmm[0] = X86Xmm{};  // 000B6A68 xorps xmm0, xmm0
        Push(c, c.eax);  // 000B6A6B push eax
        c.ecx = c.edi;  // 000B6A6C mov ecx, edi
        W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 000B6A6E movss [edi+0x64], xmm0
        CallAt(c, 0x0002AD30, 0x000B6A78);  // 000B6A73 call 0x0002AD30
    }
    c.edx = R32(c.esi + 0x4u);  // 000B6A78 mov edx, [esi+0x04]
    c.ecx = c.esi + 0x20u;  // 000B6A7B lea ecx, [esi+0x20]
    Push(c, c.ecx);  // 000B6A7E push ecx
    Push(c, c.edx);  // 000B6A7F push edx
    c.eax = c.esp + 0x78u;  // 000B6A80 lea eax, [esp+0x78]
    Push(c, c.eax);  // 000B6A84 push eax
    CallAt(c, 0x0002AC30, 0x000B6A8A);  // 000B6A85 call 0x0002AC30
    c.xmm[0] = M128(c.eax);  // 000B6A8A movaps xmm0, [eax]
    c.xmm[1] = M128(0x7CD350u);  // 000B6A8D movaps xmm1, [0x007CD350]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B6A94 xorps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x3Cu);  // 000B6A97 movaps xmm0, [esp+0x3C]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B6A9C mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B6A9F movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B6AA2 movaps xmm3, xmm0
    c.ecx = R32(c.ebp + 0x8u);  // 000B6AA5 mov ecx, [ebp+0x08]
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B6AA8 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B6AAC shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B6AB0 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B6AB4 addss xmm0, xmm2
    M128(c.esp + 0x3Cu) = c.xmm[0];  // 000B6AB8 movaps [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000B6ABD movss xmm0, dword ptr [esp+0x3C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B6AC3 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B6AC7 mulps xmm0, xmm1
    M128(c.esp + 0x8Cu) = c.xmm[1];  // 000B6ACA movaps [esp+0x8C], xmm1
    c.xmm[1] = M128(c.esp + 0x6Cu);  // 000B6AD2 movaps xmm1, [esp+0x6C]
    SubPs(c.xmm[1], c.xmm[0]);  // 000B6AD7 subps xmm1, xmm0
    M128(c.esp + 0x6Cu) = c.xmm[1];  // 000B6ADA movaps [esp+0x6C], xmm1
    c.xmm[1] = M128(c.esp + 0x5Cu);  // 000B6ADF movaps xmm1, [esp+0x5C]
    SubPs(c.xmm[1], c.xmm[0]);  // 000B6AE4 subps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 000B6AE7 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x78u);  // 000B6AEA subss xmm0, [esi+0x78]
    c.esp = c.esp + 0xCu;  // 000B6AEF add esp, 0x0C
    M128(c.esp + 0x50u) = c.xmm[1];  // 000B6AF2 movaps [esp+0x50], xmm1
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B6AF7 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], M128(c.esp + 0x10u));  // 000B6AFB mulps xmm0, [esp+0x10]
    M128(c.esp + 0x90u) = c.xmm[0];  // 000B6B00 movaps [esp+0x90], xmm0
    CallAt(c, 0x000B7370, 0x000B6B0D);  // 000B6B08 call 0x000B7370
    c.ebx = c.eax;  // 000B6B0D mov ebx, eax
    c.eax = 0u;  // 000B6B0F xor eax, eax
    W32(c.ebx + 0xB0u, c.eax);  // 000B6B11 mov [ebx+0xB0], eax
    W32(c.ebx + 0xB4u, c.eax);  // 000B6B17 mov [ebx+0xB4], eax
    c.edx = c.esp + 0x90u;  // 000B6B1D lea edx, [esp+0x90]
    Push(c, c.edx);  // 000B6B24 push edx
    c.eax = c.esi + 0xB0u;  // 000B6B25 lea eax, [esi+0xB0]
    Push(c, c.eax);  // 000B6B2B push eax
    c.edx = c.esp + 0x88u;  // 000B6B2C lea edx, [esp+0x88]
    Push(c, c.edx);  // 000B6B33 push edx
    c.edx = R32(c.esi + 0x4u);  // 000B6B34 mov edx, [esi+0x04]
    c.eax = c.esp + 0x5Cu;  // 000B6B37 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 000B6B3B push eax
    Push(c, c.edx);  // 000B6B3C push edx
    c.edx = R32(c.esi);  // 000B6B3D mov edx, [esi]
    c.eax = c.esp + 0x74u;  // 000B6B3F lea eax, [esp+0x74]
    Push(c, c.eax);  // 000B6B43 push eax
    c.ecx = c.ebx + 0x10u;  // 000B6B44 lea ecx, [ebx+0x10]
    Push(c, c.edx);  // 000B6B47 push edx
    W32(c.esi + 0xC8u, c.ecx);  // 000B6B48 mov [esi+0xC8], ecx
    CallAt(c, 0x000BDDD0, 0x000B6B53);  // 000B6B4E call 0x000BDDD0
    c.eax = R32(c.esi + 0xC8u);  // 000B6B53 mov eax, [esi+0xC8]
    LoadSS(c, 0, R32(0x83EB74u));  // 000B6B59 movss xmm0, dword ptr [0x0083EB74]
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 000B6B61 movss xmm1, dword ptr [ebp+0x0C]
    W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B6B66 movss [eax+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 000B6B6B xorps xmm0, xmm0
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B6B6E movss [eax+0x64], xmm0
    LoadSS(c, 0, R32(c.esi + 0x6Cu));  // 000B6B73 movss xmm0, dword ptr [esi+0x6C]
    LoadSS(c, 2, R32(c.esi + 0x70u));  // 000B6B78 movss xmm2, dword ptr [esi+0x70]
    c.edi = R32(c.esi + 0xC8u);  // 000B6B7D mov edi, [esi+0xC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B6B83 mulss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000B6B87 movss [esp+0x4C], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B6B8D mulss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000B6B91 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B6B95 addss xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000B6B99 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000B6BA1 divss xmm0, xmm2
    c.ecx = c.edi;  // 000B6BA5 mov ecx, edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000B6BA7 movss [esp+0x0C], xmm0
    CallAt(c, 0x000BC510, 0x000B6BB2);  // 000B6BAD call 0x000BC510
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 000B6BB2 fld [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B6BB6 fmul [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ebp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B6BBA fmul [ebp+0x0C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 000B6BBD fmulp st1, st0
    c.xmm[0] = X86Xmm{};  // 000B6BBF xorps xmm0, xmm0
    x87_push(c, double(F(0x83EB34u)));  // 000B6BC2 fld [0x0083EB34]
    LoadSS(c, 1, R32(c.edi + 0x84u));  // 000B6BC8 movss xmm1, dword ptr [edi+0x84]
    { uint32_t ea = (uint32_t)(c.ebp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B6BD0 fdiv [ebp+0x0C]
    W32(c.edi + 0x7Cu, c.xmm[0].u[0]);  // 000B6BD3 movss [edi+0x7C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000B6BD8 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B6BDE addss xmm1, xmm0
    c.eax = c.esi + 0x50u;  // 000B6BE2 lea eax, [esi+0x50]
    W32(c.edi + 0x80u, c.xmm[0].u[0]);  // 000B6BE5 movss [edi+0x80], xmm0
    W32(c.edi + 0x84u, c.xmm[1].u[0]);  // 000B6BED movss [edi+0x84], xmm1
    Push(c, c.eax);  // 000B6BF5 push eax
    c.edx = c.esp + 0x34u;  // 000B6BF6 lea edx, [esp+0x34]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 000B6BFA fmulp st1, st0
    FstpF(c, c.edi + 0x78u);  // 000B6BFC fstp [edi+0x78]
    c.ecx = R32(c.esi);  // 000B6BFF mov ecx, [esi]
    Push(c, c.ecx);  // 000B6C01 push ecx
    Push(c, c.edx);  // 000B6C02 push edx
    CallAt(c, 0x0002AC30, 0x000B6C08);  // 000B6C03 call 0x0002AC30
    c.xmm[1] = M128(c.esp + 0x3Cu);  // 000B6C08 movaps xmm1, [esp+0x3C]
    c.xmm[2] = M128(c.esp + 0x8Cu);  // 000B6C0D movaps xmm2, [esp+0x8C]
    c.xmm[0] = c.xmm[1];  // 000B6C15 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 000B6C18 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000B6C1B movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B6C1E shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000B6C22 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B6C25 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B6C29 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B6C2D addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000B6C31 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000B6C34 shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000B6C38 mulps xmm2, xmm3
    SubPs(c.xmm[1], c.xmm[2]);  // 000B6C3B subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000B6C3E movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B6C41 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B6C44 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B6C47 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B6C4A shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B6C4E shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B6C52 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B6C56 addss xmm0, xmm2
    c.xmm[2] = M128(0x7CD3B0u);  // 000B6C5A movaps xmm2, [0x007CD3B0]
    c.esp = c.esp + 0xCu;  // 000B6C61 add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B6C67 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 000B6C6C jnz 0x000B6C90
        c.eax = R32(c.esp + 0x10u);  // 000B6C6E mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 000B6C72 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 000B6C76 mov edx, [esp+0x18]
        W32(c.esp + 0x20u, c.eax);  // 000B6C7A mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x1Cu);  // 000B6C7E mov eax, [esp+0x1C]
        W32(c.esp + 0x24u, c.ecx);  // 000B6C82 mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 000B6C86 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 000B6C8A mov [esp+0x2C], eax
        goto loc_000B6CCE;  // 000B6C8E jmp 0x000B6CCE
    }
    c.xmm[3] = M128(0x7CD3A0u);  // 000B6C90 movaps xmm3, [0x007CD3A0]
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B6C97 movaps [esp+0x10], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000B6C9C rsqrtss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 000B6CA0 movss [esp+0x10], xmm2
    c.xmm[2] = M128(c.esp + 0x10u);  // 000B6CA6 movaps xmm2, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B6CAB mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B6CAF movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000B6CB2 mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CD390u);  // 000B6CB6 movaps xmm2, [0x007CD390]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000B6CBD subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B6CC1 mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000B6CC5 mulss xmm2, xmm3
    M128(c.esp + 0x20u) = c.xmm[2];  // 000B6CC9 movaps [esp+0x20], xmm2
loc_000B6CCE:
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 000B6CCE movss xmm2, dword ptr [esp+0x20]
    if (!(c.xmm[2].f[0] > F(0x83EB4Cu))) goto loc_000B700D;  // 000B6CDB jbe 0x000B700D
    LoadSS(c, 0, R32(0x83EB20u));  // 000B6CE1 movss xmm0, dword ptr [0x0083EB20]
    c.edi = R32(c.ebp + 0x8u);  // 000B6CE9 mov edi, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000B6CEC divss xmm0, xmm2
    Push(c, c.edi);  // 000B6CF0 push edi
    c.ecx = c.ebx;  // 000B6CF1 mov ecx, ebx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B6CF3 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B6CF7 mulps xmm1, xmm0
    M128(c.esp + 0xB4u) = c.xmm[1];  // 000B6CFA movaps [esp+0xB4], xmm1
    CallAt(c, 0x000B72F0, 0x000B6D07);  // 000B6D02 call 0x000B72F0
    c.ecx = c.esp + 0x90u;  // 000B6D07 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 000B6D0E push ecx
    c.edx = c.esi + 0xB8u;  // 000B6D0F lea edx, [esi+0xB8]
    Push(c, c.edx);  // 000B6D15 push edx
    c.ecx = c.esp + 0xB8u;  // 000B6D16 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 000B6D1D push ecx
    c.ecx = R32(c.esi + 0x4u);  // 000B6D1E mov ecx, [esi+0x04]
    c.edx = c.esp + 0x5Cu;  // 000B6D21 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 000B6D25 push edx
    Push(c, c.ecx);  // 000B6D26 push ecx
    c.ecx = R32(c.esi);  // 000B6D27 mov ecx, [esi]
    c.edx = c.esp + 0x74u;  // 000B6D29 lea edx, [esp+0x74]
    Push(c, c.edx);  // 000B6D2D push edx
    Push(c, c.ecx);  // 000B6D2E push ecx
    c.ecx = c.eax;  // 000B6D2F mov ecx, eax
    W32(c.esi + 0xCCu, c.eax);  // 000B6D31 mov [esi+0xCC], eax
    CallAt(c, 0x000BDDD0, 0x000B6D3C);  // 000B6D37 call 0x000BDDD0
    c.eax = R32(c.esi + 0xCCu);  // 000B6D3C mov eax, [esi+0xCC]
    c.xmm[0] = X86Xmm{};  // 000B6D42 xorps xmm0, xmm0
    W32(c.eax + 0x78u, c.xmm[0].u[0]);  // 000B6D45 movss [eax+0x78], xmm0
    W32(c.eax + 0x7Cu, c.xmm[0].u[0]);  // 000B6D4A movss [eax+0x7C], xmm0
    W32(c.eax + 0x80u, c.xmm[0].u[0]);  // 000B6D4F movss [eax+0x80], xmm0
    c.xmm[1] = M128(c.esp + 0x80u);  // 000B6D57 movaps xmm1, [esp+0x80]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000B6D5F movaps xmm0, [esp+0xB0]
    c.ecx = R32(c.esi + 0xC8u);  // 000B6D67 mov ecx, [esi+0xC8]
    c.xmm[2] = c.xmm[0];  // 000B6D6D movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000B6D70 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000B6D74 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000B6D77 shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 000B6D7B mulps xmm2, xmm1
    c.xmm[1] = M128(0x7CD350u);  // 000B6D7E movaps xmm1, [0x007CD350]
    MulPs(c.xmm[0], c.xmm[3]);  // 000B6D85 mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 000B6D88 subps xmm0, xmm2
    c.edx = c.esp + 0x30u;  // 000B6D8B lea edx, [esp+0x30]
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000B6D8F shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B6D93 xorps xmm1, xmm0
    Push(c, c.edx);  // 000B6D96 push edx
    M128(c.esp + 0x14u) = c.xmm[1];  // 000B6D97 movaps [esp+0x14], xmm1
    CallAt(c, 0x000BCA50, 0x000B6DA1);  // 000B6D9C call 0x000BCA50
    c.xmm[0] = M128(c.eax);  // 000B6DA1 movaps xmm0, [eax]
    c.xmm[1] = M128(c.esp + 0x10u);  // 000B6DA4 movaps xmm1, [esp+0x10]
    c.eax = R32(c.esi + 0xA0u);  // 000B6DA9 mov eax, [esi+0xA0]
    ua = c.eax;
    MulPs(c.xmm[0], c.xmm[1]);  // 000B6DB1 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000B6DB4 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B6DB7 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000B6DBB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B6DBE shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B6DC2 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B6DC6 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000B6DCA movss xmm1, dword ptr [esi+0x60]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000B6DCF shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000B6DD3 divss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B6DD7 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B6DDC movss xmm0, dword ptr [esp+0x30]
    W32(c.esi + 0x8Cu, c.xmm[0].u[0]);  // 000B6DE2 movss [esi+0x8C], xmm0
    if (ua == 0) {  // 000B6DEA jnz 0x000B6DFD
        LoadSS(c, 0, R32(0x83ED50u));  // 000B6DEC movss xmm0, dword ptr [0x0083ED50]
        if (c.xmm[0].f[0] > F(c.esi + 0x84u)) goto loc_000B6E13;  // 000B6DFB jnbe 0x000B6E13
    }
    if (c.eax != 0x1u) goto loc_000B6E57;  // 000B6E00 jnz 0x000B6E57
    LoadSS(c, 0, R32(0x83ED50u));  // 000B6E02 movss xmm0, dword ptr [0x0083ED50]
    if (!(c.xmm[0].f[0] > F(c.esi + 0x88u))) goto loc_000B6E57;  // 000B6E11 jbe 0x000B6E57
loc_000B6E13:
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000B6E13 movss xmm0, dword ptr [esi+0x68]
    c.eax = R32(c.esi + 0xC8u);  // 000B6E18 mov eax, [esi+0xC8]
    c.esi = R32(c.esi + 0xCCu);  // 000B6E1E mov esi, [esi+0xCC]
    c.ecx = R32(c.esi + 0x8Cu);  // 000B6E24 mov ecx, [esi+0x8C]
    c.ecx = c.ecx | 0x1u;  // 000B6E2A or ecx, 0x01
    W32(c.esi + 0x88u, c.xmm[0].u[0]);  // 000B6E2D movss [esi+0x88], xmm0
    c.xmm[0] = X86Xmm{};  // 000B6E35 xorps xmm0, xmm0
    W32(c.esi + 0x8Cu, c.ecx);  // 000B6E38 mov [esi+0x8C], ecx
    W32(c.esi + 0x90u, c.eax);  // 000B6E3E mov [esi+0x90], eax
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 000B6E44 movss [esi+0x60], xmm0
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 000B6E49 movss [esi+0x64], xmm0
    c.edi = Pop(c);  // 000B6E4E pop edi
    c.esi = Pop(c);  // 000B6E4F pop esi
    c.ebx = Pop(c);  // 000B6E50 pop ebx
    c.esp = c.ebp;  // 000B6E51 mov esp, ebp
    c.ebp = Pop(c);  // 000B6E53 pop ebp
    return Ret(c, 0x8);  // 000B6E54 ret 0x08
loc_000B6E57:
    c.eax = R32(c.esi + 0xCCu);  // 000B6E57 mov eax, [esi+0xCC]
    LoadSS(c, 0, R32(0x83EB74u));  // 000B6E5D movss xmm0, dword ptr [0x0083EB74]
    W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B6E65 movss [eax+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB70u));  // 000B6E6A movss xmm0, dword ptr [0x0083EB70]
    Push(c, c.edi);  // 000B6E72 push edi
    c.ecx = c.ebx;  // 000B6E73 mov ecx, ebx
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B6E75 movss [eax+0x64], xmm0
    CallAt(c, 0x000B7330, 0x000B6E7F);  // 000B6E7A call 0x000B7330
    c.ecx = c.esp + 0x90u;  // 000B6E7F lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 000B6E86 push ecx
    c.edx = c.esi + 0xC0u;  // 000B6E87 lea edx, [esi+0xC0]
    Push(c, c.edx);  // 000B6E8D push edx
    c.ecx = c.esp + 0x18u;  // 000B6E8E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 000B6E92 push ecx
    c.ecx = R32(c.esi + 0x4u);  // 000B6E93 mov ecx, [esi+0x04]
    c.edx = c.esp + 0x5Cu;  // 000B6E96 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 000B6E9A push edx
    Push(c, c.ecx);  // 000B6E9B push ecx
    c.ecx = R32(c.esi);  // 000B6E9C mov ecx, [esi]
    c.edx = c.esp + 0x74u;  // 000B6E9E lea edx, [esp+0x74]
    Push(c, c.edx);  // 000B6EA2 push edx
    Push(c, c.ecx);  // 000B6EA3 push ecx
    c.ecx = c.eax;  // 000B6EA4 mov ecx, eax
    W32(c.esi + 0xD0u, c.eax);  // 000B6EA6 mov [esi+0xD0], eax
    CallAt(c, 0x000BDDD0, 0x000B6EB1);  // 000B6EAC call 0x000BDDD0
    c.eax = R32(c.esi + 0xA0u);  // 000B6EB1 mov eax, [esi+0xA0]
    ua = c.eax;
    c.eax = R32(c.esi + 0xD0u);  // 000B6EB9 mov eax, [esi+0xD0]
    if (ua != 0) goto loc_000B6F71;  // 000B6EBF jnz 0x000B6F71
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000B6EC5 movss xmm1, dword ptr [esi+0x60]
    LoadSS(c, 2, R32(c.esi + 0x84u));  // 000B6ECA movss xmm2, dword ptr [esi+0x84]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x7Cu));  // 000B6ED2 mulss xmm2, [esi+0x7C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ebp + 0xCu));  // 000B6ED7 mulss xmm2, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esi + 0x80u));  // 000B6EDC movss xmm0, dword ptr [esi+0x80]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x7Cu));  // 000B6EE4 mulss xmm0, [esi+0x7C]
    fa = c.xmm[0].f[0]; fb = F(0x83ED50u);
    c.xmm[3] = c.xmm[1];  // 000B6EF0 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000B6EF3 mulss xmm3, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000B6EF7 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 000B6EFF divss xmm2, xmm3
    LoadSS(c, 3, R32(c.eax + 0x84u));  // 000B6F03 movss xmm3, dword ptr [eax+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000B6F0B divss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x60u));  // 000B6F0F movss xmm2, dword ptr [esi+0x60]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B6F14 mulss xmm2, xmm0
    W32(c.eax + 0x78u, c.xmm[2].u[0]);  // 000B6F18 movss [eax+0x78], xmm2
    c.xmm[2] = X86Xmm{};  // 000B6F1D xorps xmm2, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000B6F20 addss xmm3, xmm1
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 000B6F24 movss [eax+0x7C], xmm2
    W32(c.eax + 0x80u, c.xmm[1].u[0]);  // 000B6F29 movss [eax+0x80], xmm1
    W32(c.eax + 0x84u, c.xmm[3].u[0]);  // 000B6F31 movss [eax+0x84], xmm3
    c.eax = R32(c.esi + 0xD0u);  // 000B6F39 mov eax, [esi+0xD0]
    if (!(fa > fb)) goto loc_000B6F50;  // 000B6F3F jbe 0x000B6F50
    W32(c.eax + 0x60u, c.xmm[2].u[0]);  // 000B6F41 movss [eax+0x60], xmm2
loc_000B6F46:
    LoadSS(c, 0, R32(0x83EB70u));  // 000B6F46 movss xmm0, dword ptr [0x0083EB70]
    goto loc_000B6FA2;  // 000B6F4E jmp 0x000B6FA2
loc_000B6F50:
    LoadSS(c, 1, R32(0x7CD5E4u));  // 000B6F50 movss xmm1, dword ptr [0x007CD5E4]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB74u));  // 000B6F5B movss xmm0, dword ptr [0x0083EB74]
    W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B6F63 movss [eax+0x60], xmm0
    if (!(fa > fb)) goto loc_000B6F46;  // 000B6F68 jbe 0x000B6F46
    W32(c.eax + 0x64u, c.xmm[2].u[0]);  // 000B6F6A movss [eax+0x64], xmm2
    goto loc_000B6FA7;  // 000B6F6F jmp 0x000B6FA7
loc_000B6F71:
    c.xmm[1] = X86Xmm{};  // 000B6F71 xorps xmm1, xmm1
    W32(c.eax + 0x78u, c.xmm[1].u[0]);  // 000B6F74 movss [eax+0x78], xmm1
    W32(c.eax + 0x7Cu, c.xmm[1].u[0]);  // 000B6F79 movss [eax+0x7C], xmm1
    W32(c.eax + 0x80u, c.xmm[1].u[0]);  // 000B6F7E movss [eax+0x80], xmm1
    LoadSS(c, 0, R32(c.esi + 0x88u));  // 000B6F86 movss xmm0, dword ptr [esi+0x88]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 000B6F8E mulss xmm0, [ebp+0x0C]
    c.eax = R32(c.esi + 0xD0u);  // 000B6F93 mov eax, [esi+0xD0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000B6F99 subss xmm1, xmm0
    W32(c.eax + 0x60u, c.xmm[1].u[0]);  // 000B6F9D movss [eax+0x60], xmm1
loc_000B6FA2:
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B6FA2 movss [eax+0x64], xmm0
loc_000B6FA7:
    c.edx = R32(c.ebx + 0xB0u);  // 000B6FA7 mov edx, [ebx+0xB0]
    c.eax = R32(c.esi + 0x68u);  // 000B6FAD mov eax, [esi+0x68]
    LoadSS(c, 0, R32(c.esi + 0x64u));  // 000B6FB0 movss xmm0, dword ptr [esi+0x64]
    W32(c.edx + 0x88u, c.eax);  // 000B6FB5 mov [edx+0x88], eax
    c.ecx = R32(c.ebx + 0xB4u);  // 000B6FBB mov ecx, [ebx+0xB4]
    c.edx = c.esp + 0x30u;  // 000B6FC1 lea edx, [esp+0x30]
    W32(c.ecx + 0x88u, c.xmm[0].u[0]);  // 000B6FC5 movss [ecx+0x88], xmm0
    c.ecx = R32(c.esi + 0xD0u);  // 000B6FCD mov ecx, [esi+0xD0]
    Push(c, c.edx);  // 000B6FD3 push edx
    CallAt(c, 0x000BC990, 0x000B6FD9);  // 000B6FD4 call 0x000BC990
    c.xmm[0] = M128(c.eax);  // 000B6FD9 movaps xmm0, [eax]
    c.xmm[1] = M128(c.esp + 0x10u);  // 000B6FDC movaps xmm1, [esp+0x10]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B6FE1 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000B6FE4 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B6FE7 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B6FEA shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B6FEE shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B6FF2 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B6FF6 addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B6FFA movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B6FFF movss xmm0, dword ptr [esp+0x30]
    W32(c.esi + 0x90u, c.xmm[0].u[0]);  // 000B7005 movss [esi+0x90], xmm0
loc_000B700D:
    c.edi = Pop(c);  // 000B700D pop edi
    c.esi = Pop(c);  // 000B700E pop esi
    c.ebx = Pop(c);  // 000B700F pop ebx
    c.esp = c.ebp;  // 000B7010 mov esp, ebp
    c.ebp = Pop(c);  // 000B7012 pop ebp
    return Ret(c, 0x8);  // 000B7013 ret 0x08
}

// PhysJoint_AddRows (000B8200): (ecx the joint, stack the world and the time step; ret 8) a joint's solver rows by its flags (+0x30): the point rows at the anchors +0x10 and +0x20 (PhysWorld_AddContact140), a distance row between the bodies (0x100, soft with 0x800), the hinge rows (0x10, PhysContacts_AddPair), the limit rows (0xC0, PhysJoint_AddLimitContact) and the swing limits of its list at +0x190 (0x20) with their bias (PhysContact_ComputeBias)
void PhysJoint_AddRows(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B8200 push ebp
    c.ebp = c.esp;  // 000B8201 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B8203 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 000B8206 sub esp, 0xE4
    c.eax = R32(c.ebp + 0xCu);  // 000B820C mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 000B820F push ebx
    Push(c, c.esi);  // 000B8210 push esi
    Push(c, c.edi);  // 000B8211 push edi
    c.esi = c.ecx;  // 000B8212 mov esi, ecx
    c.edi = R32(c.esi + 0x4u);  // 000B8214 mov edi, [esi+0x04]
    c.ebx = R32(c.esi);  // 000B8217 mov ebx, [esi]
    Push(c, c.eax);  // 000B8219 push eax
    c.ecx = c.esi + 0x34u;  // 000B821A lea ecx, [esi+0x34]
    Push(c, c.ecx);  // 000B821D push ecx
    c.edx = c.esi + 0x20u;  // 000B821E lea edx, [esi+0x20]
    Push(c, c.edx);  // 000B8221 push edx
    c.eax = c.esp + 0x7Cu;  // 000B8222 lea eax, [esp+0x7C]
    Push(c, c.edi);  // 000B8226 push edi
    Push(c, c.eax);  // 000B8227 push eax
    CallAt(c, 0x0002AC30, 0x000B822D);  // 000B8228 call 0x0002AC30
    c.esp = c.esp + 0xCu;  // 000B822D add esp, 0x0C
    Push(c, c.eax);  // 000B8230 push eax
    Push(c, c.edi);  // 000B8231 push edi
    c.ecx = c.esi + 0x10u;  // 000B8232 lea ecx, [esi+0x10]
    Push(c, c.ecx);  // 000B8235 push ecx
    c.edx = c.esp + 0x94u;  // 000B8236 lea edx, [esp+0x94]
    Push(c, c.ebx);  // 000B823D push ebx
    Push(c, c.edx);  // 000B823E push edx
    CallAt(c, 0x0002AC30, 0x000B8244);  // 000B823F call 0x0002AC30
    c.ecx = R32(c.ebp + 0x8u);  // 000B8244 mov ecx, [ebp+0x08]
    c.esp = c.esp + 0xCu;  // 000B8247 add esp, 0x0C
    Push(c, c.eax);  // 000B824A push eax
    Push(c, c.ebx);  // 000B824B push ebx
    CallAt(c, 0x000B8CB0, 0x000B8251);  // 000B824C call 0x000B8CB0
    c.eax = R32(c.esi + 0x30u);  // 000B8251 mov eax, [esi+0x30]
    if ((((c.eax >> 8) & 0xFF) & 0x1u) == 0) goto loc_000B8438;  // 000B8257 jz 0x000B8438
    c.eax = R32(c.esi + 0x4u);  // 000B825D mov eax, [esi+0x04]
    c.ebx = R32(c.esi);  // 000B8260 mov ebx, [esi]
    c.xmm[0] = M128(c.ebx + 0xE0u);  // 000B8262 movaps xmm0, [ebx+0xE0]
    c.xmm[1] = M128(c.eax + 0xE0u);  // 000B8269 movaps xmm1, [eax+0xE0]
    SubPs(c.xmm[1], c.xmm[0]);  // 000B8270 subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000B8273 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B8276 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B8279 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B827C movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B827F shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B8283 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B8287 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B828B addss xmm0, xmm2
    c.xmm[2] = M128(0x7CD650u);  // 000B828F movaps xmm2, [0x007CD650]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.eax);  // 000B8299 mov [esp+0x0C], eax
    M128(c.esp + 0x40u) = c.xmm[0];  // 000B829D movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 000B82A2 jnz 0x000B82C6
        c.eax = R32(c.esp + 0x40u);  // 000B82A4 mov eax, [esp+0x40]
        c.ecx = R32(c.esp + 0x44u);  // 000B82A8 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x48u);  // 000B82AC mov edx, [esp+0x48]
        W32(c.esp + 0x10u, c.eax);  // 000B82B0 mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x4Cu);  // 000B82B4 mov eax, [esp+0x4C]
        W32(c.esp + 0x14u, c.ecx);  // 000B82B8 mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 000B82BC mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 000B82C0 mov [esp+0x1C], eax
        goto loc_000B8304;  // 000B82C4 jmp 0x000B8304
    }
    c.xmm[3] = M128(0x7CD640u);  // 000B82C6 movaps xmm3, [0x007CD640]
    M128(c.esp + 0x20u) = c.xmm[0];  // 000B82CD movaps [esp+0x20], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000B82D2 rsqrtss xmm2, xmm0
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 000B82D6 movss [esp+0x20], xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 000B82DC movaps xmm2, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B82E1 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B82E5 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000B82E8 mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CD630u);  // 000B82EC movaps xmm2, [0x007CD630]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000B82F3 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B82F7 mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000B82FB mulss xmm2, xmm3
    M128(c.esp + 0x10u) = c.xmm[2];  // 000B82FF movaps [esp+0x10], xmm2
loc_000B8304:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000B8304 movss xmm2, dword ptr [esp+0x10]
    if (c.xmm[2].f[0] > F(0x83ED50u)) {  // 000B8311 jbe 0x000B832D
        LoadSS(c, 0, R32(0x83EB20u));  // 000B8313 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000B831B divss xmm0, xmm2
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B831F shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 000B8323 mulps xmm1, xmm0
        M128(c.esp + 0x20u) = c.xmm[1];  // 000B8326 movaps [esp+0x20], xmm1
        goto loc_000B834A;  // 000B832B jmp 0x000B834A
    }
    c.xmm[0] = M128(0x7CD680u);  // 000B832D movaps xmm0, [0x007CD680]
    c.xmm[1] = c.xmm[0];  // 000B8334 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000B8337 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(0x7CD6B0u);  // 000B833B movaps xmm0, [0x007CD6B0]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B8342 mulps xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 000B8345 movaps [esp+0x20], xmm0
loc_000B834A:
    c.ecx = R32(0x7CD654u);  // 000B834A mov ecx, [0x007CD654]
    c.edx = R32(0x7CD658u);  // 000B8350 mov edx, [0x007CD658]
    c.eax = R32(0x7CD650u);  // 000B8356 mov eax, [0x007CD650]
    c.edi = R32(0x7CD65Cu);  // 000B835B mov edi, [0x007CD65C]
    W32(c.esp + 0x44u, c.ecx);  // 000B8361 mov [esp+0x44], ecx
    W32(c.esp + 0x14u, c.ecx);  // 000B8365 mov [esp+0x14], ecx
    W32(c.esp + 0x48u, c.edx);  // 000B8369 mov [esp+0x48], edx
    W32(c.esp + 0x18u, c.edx);  // 000B836D mov [esp+0x18], edx
    c.ecx = c.esi + 0x4Cu;  // 000B8371 lea ecx, [esi+0x4C]
    Push(c, c.ecx);  // 000B8374 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 000B8375 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x24u;  // 000B8379 lea edx, [esp+0x24]
    Push(c, c.edx);  // 000B837D push edx
    W32(c.esp + 0x48u, c.eax);  // 000B837E mov [esp+0x48], eax
    W32(c.esp + 0x18u, c.eax);  // 000B8382 mov [esp+0x18], eax
    c.eax = c.esp + 0x48u;  // 000B8386 lea eax, [esp+0x48]
    Push(c, c.eax);  // 000B838A push eax
    Push(c, c.ecx);  // 000B838B push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000B838C mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x20u;  // 000B838F lea edx, [esp+0x20]
    Push(c, c.edx);  // 000B8393 push edx
    Push(c, c.ebx);  // 000B8394 push ebx
    W32(c.esp + 0x64u, c.edi);  // 000B8395 mov [esp+0x64], edi
    W32(c.esp + 0x34u, c.edi);  // 000B8399 mov [esp+0x34], edi
    CallAt(c, 0x0002AE40, 0x000B83A2);  // 000B839D call 0x0002AE40
    c.ecx = R32(c.esi + 0x30u);  // 000B83A2 mov ecx, [esi+0x30]
    if ((((c.ecx >> 8) & 0xFF) & 0x8u) != 0) {  // 000B83A8 jz 0x000B8408
        LoadSS(c, 0, R32(0x83EB74u));  // 000B83AA movss xmm0, dword ptr [0x0083EB74]
        W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B83B2 movss [eax+0x60], xmm0
        LoadSS(c, 0, R32(0x83EB70u));  // 000B83B7 movss xmm0, dword ptr [0x0083EB70]
        W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B83BF movss [eax+0x64], xmm0
        LoadSS(c, 1, R32(c.esi + 0x1A0u));  // 000B83C4 movss xmm1, dword ptr [esi+0x1A0]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp + 0xCu));  // 000B83CC mulss xmm1, [ebp+0x0C]
        LoadSS(c, 0, R32(0x83EB20u));  // 000B83D1 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000B83D9 divss xmm0, xmm1
        c.xmm[1] = X86Xmm{};  // 000B83DD xorps xmm1, xmm1
        W32(c.eax + 0x78u, c.xmm[1].u[0]);  // 000B83E0 movss [eax+0x78], xmm1
        W32(c.eax + 0x7Cu, c.xmm[1].u[0]);  // 000B83E5 movss [eax+0x7C], xmm1
        LoadSS(c, 1, R32(c.eax + 0x84u));  // 000B83EA movss xmm1, dword ptr [eax+0x84]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B83F2 addss xmm1, xmm0
        W32(c.eax + 0x80u, c.xmm[0].u[0]);  // 000B83F6 movss [eax+0x80], xmm0
        W32(c.eax + 0x84u, c.xmm[1].u[0]);  // 000B83FE movss [eax+0x84], xmm1
        goto loc_000B8438;  // 000B8406 jmp 0x000B8438
    }
    c.xmm[1] = X86Xmm{};  // 000B8408 xorps xmm1, xmm1
    W32(c.eax + 0x78u, c.xmm[1].u[0]);  // 000B840B movss [eax+0x78], xmm1
    W32(c.eax + 0x7Cu, c.xmm[1].u[0]);  // 000B8410 movss [eax+0x7C], xmm1
    W32(c.eax + 0x80u, c.xmm[1].u[0]);  // 000B8415 movss [eax+0x80], xmm1
    LoadSS(c, 0, R32(c.esi + 0x1A0u));  // 000B841D movss xmm0, dword ptr [esi+0x1A0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 000B8425 mulss xmm0, [ebp+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000B842A subss xmm1, xmm0
    W32(c.eax + 0x60u, c.xmm[1].u[0]);  // 000B842E movss [eax+0x60], xmm1
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B8433 movss [eax+0x64], xmm0
loc_000B8438:
    c.edi = R32(c.esi);  // 000B8438 mov edi, [esi]
    c.eax = c.esi + 0xA0u;  // 000B843A lea eax, [esi+0xA0]
    Push(c, c.eax);  // 000B8440 push eax
    c.ecx = c.esp + 0x44u;  // 000B8441 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 000B8445 push edi
    Push(c, c.ecx);  // 000B8446 push ecx
    CallAt(c, 0x0002AC30, 0x000B844C);  // 000B8447 call 0x0002AC30
    c.ebx = R32(c.esi + 0x4u);  // 000B844C mov ebx, [esi+0x04]
    c.edx = c.esi + 0xB0u;  // 000B844F lea edx, [esi+0xB0]
    Push(c, c.edx);  // 000B8455 push edx
    c.eax = c.esp + 0x60u;  // 000B8456 lea eax, [esp+0x60]
    Push(c, c.ebx);  // 000B845A push ebx
    Push(c, c.eax);  // 000B845B push eax
    CallAt(c, 0x0002AC30, 0x000B8461);  // 000B845C call 0x0002AC30
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 000B8461 mov al, byte ptr [esi+0x30]
    c.esp = c.esp + 0x18u;  // 000B8464 add esp, 0x18
    if (((c.eax & 0xFF) & 0x10u) == 0) goto loc_000B84EA;  // 000B8469 jz 0x000B84EA
    c.ecx = R32(c.ebp + 0xCu);  // 000B846B mov ecx, [ebp+0x0C]
    Push(c, c.ecx);  // 000B846E push ecx
    c.edx = c.esi + 0x54u;  // 000B846F lea edx, [esi+0x54]
    Push(c, c.edx);  // 000B8472 push edx
    c.eax = c.esi + 0xD0u;  // 000B8473 lea eax, [esi+0xD0]
    Push(c, c.eax);  // 000B8479 push eax
    c.ecx = c.esp + 0x7Cu;  // 000B847A lea ecx, [esp+0x7C]
    Push(c, c.edi);  // 000B847E push edi
    Push(c, c.ecx);  // 000B847F push ecx
    CallAt(c, 0x0002AC30, 0x000B8485);  // 000B8480 call 0x0002AC30
    c.esp = c.esp + 0xCu;  // 000B8485 add esp, 0x0C
    Push(c, c.eax);  // 000B8488 push eax
    c.edx = c.esi + 0xC0u;  // 000B8489 lea edx, [esi+0xC0]
    Push(c, c.edx);  // 000B848F push edx
    c.eax = c.esp + 0x90u;  // 000B8490 lea eax, [esp+0x90]
    Push(c, c.edi);  // 000B8497 push edi
    Push(c, c.eax);  // 000B8498 push eax
    CallAt(c, 0x0002AC30, 0x000B849E);  // 000B8499 call 0x0002AC30
    c.esp = c.esp + 0xCu;  // 000B849E add esp, 0x0C
    Push(c, c.eax);  // 000B84A1 push eax
    c.ecx = c.esp + 0x60u;  // 000B84A2 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 000B84A6 push ecx
    Push(c, c.ebx);  // 000B84A7 push ebx
    c.edx = c.esp + 0x58u;  // 000B84A8 lea edx, [esp+0x58]
    Push(c, c.edx);  // 000B84AC push edx
    Push(c, c.edi);  // 000B84AD push edi
    c.edi = R32(c.ebp + 0x8u);  // 000B84AE mov edi, [ebp+0x08]
    c.ecx = c.edi;  // 000B84B1 mov ecx, edi
    CallAt(c, 0x000B8D40, 0x000B84B8);  // 000B84B3 call 0x000B8D40
    if ((uint32_t(R8(c.esi + 0x30u)) & 0xC0u) == 0) goto loc_000B84EA;  // 000B84BC jz 0x000B84EA
    c.eax = R32(c.ebp + 0xCu);  // 000B84BE mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 000B84C1 push eax
    c.eax = R32(c.esi);  // 000B84C2 mov eax, [esi]
    c.ecx = c.esp + 0x54u;  // 000B84C4 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 000B84C8 push ecx
    c.edx = c.esi + 0xE0u;  // 000B84C9 lea edx, [esi+0xE0]
    Push(c, c.edx);  // 000B84CF push edx
    Push(c, c.eax);  // 000B84D0 push eax
    c.ecx = c.esp + 0x80u;  // 000B84D1 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 000B84D8 push ecx
    CallAt(c, 0x0002AC30, 0x000B84DE);  // 000B84D9 call 0x0002AC30
    c.esp = c.esp + 0xCu;  // 000B84DE add esp, 0x0C
    Push(c, c.eax);  // 000B84E1 push eax
    Push(c, c.edi);  // 000B84E2 push edi
    c.ecx = c.esi;  // 000B84E3 mov ecx, esi
    CallAt(c, 0x000B7810, 0x000B84EA);  // 000B84E5 call 0x000B7810
loc_000B84EA:
    c.eax = R32(c.esi + 0x30u);  // 000B84EA mov eax, [esi+0x30]
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_000B8807;  // 000B84EF jz 0x000B8807
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_000B872C;  // 000B84F8 jnz 0x000B872C
    c.eax = R32(c.esi + 0x194u);  // 000B84FE mov eax, [esi+0x194]
    c.ecx = 0u;  // 000B8504 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.ecx);  // 000B8508 mov [esp+0x0C], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_000B872C;  // 000B850C jle 0x000B872C
    c.edx = c.esi + 0x74u;  // 000B8512 lea edx, [esi+0x74]
    W32(c.esp + 0x38u, c.ecx);  // 000B8515 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000B8519 mov [esp+0x3C], edx
    // 000B851D lea ecx, [ecx] (filler)
loc_000B8520:
    c.edi = R32(c.esi + 0x190u);  // 000B8520 mov edi, [esi+0x190]
    c.ebx = R32(c.esp + 0x38u);  // 000B8526 mov ebx, [esp+0x38]
    c.eax = 0x1u;  // 000B852A mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 000B852F shl eax, cl
    c.ecx = R32(c.esi + 0x30u);  // 000B8531 mov ecx, [esi+0x30]
    c.edi = c.edi + c.ebx;  // 000B8534 add edi, ebx
    if ((c.ecx & c.eax) == 0) goto loc_000B86FF;  // 000B8538 jz 0x000B86FF
    c.ebx = R32(c.esi);  // 000B853E mov ebx, [esi]
    Push(c, c.edi);  // 000B8540 push edi
    c.ecx = c.esp + 0xA4u;  // 000B8541 lea ecx, [esp+0xA4]
    Push(c, c.ebx);  // 000B8548 push ebx
    Push(c, c.ecx);  // 000B8549 push ecx
    CallAt(c, 0x0002AC30, 0x000B854F);  // 000B854A call 0x0002AC30
    c.xmm[2] = M128(c.esp + 0x5Cu);  // 000B854F movaps xmm2, [esp+0x5C]
    c.xmm[1] = M128(c.esp + 0xACu);  // 000B8554 movaps xmm1, [esp+0xAC]
    c.xmm[0] = c.xmm[2];  // 000B855C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 000B855F mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000B8562 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B8565 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000B8569 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B856C shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B8570 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B8574 addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000B8578 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000B857B shufps xmm3, xmm0, 0x00
    c.xmm[0] = c.xmm[1];  // 000B857F movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000B8582 mulps xmm0, xmm3
    SubPs(c.xmm[2], c.xmm[0]);  // 000B8585 subps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 000B8588 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000B858B mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000B858E movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000B8591 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B8594 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B8598 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B859C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B85A0 addss xmm0, xmm3
    c.esp = c.esp + 0xCu;  // 000B85A4 add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(0x7CD650u);
    M128(c.esp + 0x60u) = c.xmm[0];  // 000B85AE movaps [esp+0x60], xmm0
    if (!((fa < fb || fa > fb))) {  // 000B85B3 jnz 0x000B85D7
        c.edx = R32(c.esp + 0x60u);  // 000B85B5 mov edx, [esp+0x60]
        c.eax = R32(c.esp + 0x64u);  // 000B85B9 mov eax, [esp+0x64]
        c.ecx = R32(c.esp + 0x68u);  // 000B85BD mov ecx, [esp+0x68]
        W32(c.esp + 0x10u, c.edx);  // 000B85C1 mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x6Cu);  // 000B85C5 mov edx, [esp+0x6C]
        W32(c.esp + 0x14u, c.eax);  // 000B85C9 mov [esp+0x14], eax
        W32(c.esp + 0x18u, c.ecx);  // 000B85CD mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000B85D1 mov [esp+0x1C], edx
        goto loc_000B861B;  // 000B85D5 jmp 0x000B861B
    }
    M128(c.esp + 0x90u) = c.xmm[0];  // 000B85D7 movaps [esp+0x90], xmm0
    { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000B85DF rsqrtss xmm3, xmm0
    W32(c.esp + 0x90u, c.xmm[3].u[0]);  // 000B85E3 movss [esp+0x90], xmm3
    c.xmm[3] = M128(c.esp + 0x90u);  // 000B85EC movaps xmm3, [esp+0x90]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B85F4 mulss xmm0, xmm3
    c.xmm[4] = c.xmm[0];  // 000B85F8 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000B85FB mulss xmm4, xmm3
    c.xmm[3] = M128(0x7CD630u);  // 000B85FF movaps xmm3, [0x007CD630]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000B8606 subss xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000B860A mulss xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7CD640u));  // 000B860E mulss xmm3, [0x007CD640]
    M128(c.esp + 0x10u) = c.xmm[3];  // 000B8616 movaps [esp+0x10], xmm3
loc_000B861B:
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 000B861B movss xmm4, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(0x83ED50u));  // 000B8621 movss xmm0, dword ptr [0x0083ED50]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) goto loc_000B86FF;  // 000B862C jnbe 0x000B86FF
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 000B8632 movss xmm0, dword ptr [edi+0x10]
    c.ecx = R32(c.esp + 0x54u);  // 000B8637 mov ecx, [esp+0x54]
    c.eax = R32(c.esp + 0x50u);  // 000B863B mov eax, [esp+0x50]
    c.edx = R32(c.esp + 0x58u);  // 000B863F mov edx, [esp+0x58]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B8643 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B8647 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000B864A movaps xmm3, xmm0
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 000B864D movss xmm0, dword ptr [edi+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 000B8652 divss xmm0, xmm4
    W32(c.esp + 0x24u, c.ecx);  // 000B8656 mov [esp+0x24], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000B865A mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 000B865E push ecx
    c.ecx = R32(c.esi + 0x4u);  // 000B865F mov ecx, [esi+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000B8662 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x60u);  // 000B8666 mov eax, [esp+0x60]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B866A shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000B866E mulps xmm0, xmm2
    AddPs(c.xmm[0], c.xmm[3]);  // 000B8671 addps xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 000B8674 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000B8677 shufps xmm2, xmm0, 0xC9
    M128(c.esp + 0x74u) = c.xmm[0];  // 000B867B movaps [esp+0x74], xmm0
    c.xmm[3] = c.xmm[1];  // 000B8680 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000B8683 shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[3]);  // 000B8687 mulps xmm0, xmm3
    MulPs(c.xmm[2], c.xmm[1]);  // 000B868A mulps xmm2, xmm1
    SubPs(c.xmm[0], c.xmm[2]);  // 000B868D subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000B8690 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 000B8693 shufps xmm1, xmm0, 0xC9
    LoadSS(c, 0, R32(0x83EB20u));  // 000B8697 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edi + 0x14u);  // 000B869F divss xmm0, [edi+0x14]
    W32(c.esp + 0x2Cu, c.edx);  // 000B86A4 mov [esp+0x2C], edx
    c.edx = c.esp + 0x84u;  // 000B86A8 lea edx, [esp+0x84]
    Push(c, c.edx);  // 000B86AF push edx
    W32(c.esp + 0x34u, c.eax);  // 000B86B0 mov [esp+0x34], eax
    c.eax = c.esp + 0x28u;  // 000B86B4 lea eax, [esp+0x28]
    Push(c, c.eax);  // 000B86B8 push eax
    Push(c, c.ecx);  // 000B86B9 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000B86BA mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x80u;  // 000B86BD lea edx, [esp+0x80]
    Push(c, c.edx);  // 000B86C4 push edx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B86C5 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B86C9 mulps xmm0, xmm1
    Push(c, c.ebx);  // 000B86CC push ebx
    M128(c.esp + 0x98u) = c.xmm[0];  // 000B86CD movaps [esp+0x98], xmm0
    CallAt(c, 0x0002AE40, 0x000B86DA);  // 000B86D5 call 0x0002AE40
    LoadSS(c, 0, R32(0x83EB74u));  // 000B86DA movss xmm0, dword ptr [0x0083EB74]
    c.ecx = R32(c.ebp + 0xCu);  // 000B86E2 mov ecx, [ebp+0x0C]
    Push(c, 0x40A00000u);  // 000B86E5 push 0x40A00000
    W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 000B86EA movss [eax+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 000B86EF xorps xmm0, xmm0
    Push(c, c.ecx);  // 000B86F2 push ecx
    c.ecx = c.eax;  // 000B86F3 mov ecx, eax
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000B86F5 movss [eax+0x64], xmm0
    CallAt(c, 0x000B8810, 0x000B86FF);  // 000B86FA call 0x000B8810
loc_000B86FF:
    c.ecx = R32(c.esp + 0xCu);  // 000B86FF mov ecx, [esp+0x0C]
    c.edi = R32(c.esp + 0x38u);  // 000B8703 mov edi, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 000B8707 mov edx, [esp+0x3C]
    c.eax = R32(c.esi + 0x194u);  // 000B870B mov eax, [esi+0x194]
    c.ecx = c.ecx + 1u;  // 000B8711 inc ecx
    c.edi = c.edi + 0x20u;  // 000B8712 add edi, 0x20
    c.edx = c.edx + 0x8u;  // 000B8715 add edx, 0x08
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 000B871A mov [esp+0x0C], ecx
    W32(c.esp + 0x38u, c.edi);  // 000B871E mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edx);  // 000B8722 mov [esp+0x3C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000B8520;  // 000B8726 jl 0x000B8520
loc_000B872C:
    if ((uint32_t(R8(c.esi + 0x30u)) & 0xC0u) == 0) goto loc_000B8807;  // 000B8730 jz 0x000B8807
    c.edx = R32(c.esp + 0x50u);  // 000B8736 mov edx, [esp+0x50]
    c.ecx = R32(c.esp + 0x58u);  // 000B873A mov ecx, [esp+0x58]
    c.eax = R32(c.esp + 0x54u);  // 000B873E mov eax, [esp+0x54]
    W32(c.esp + 0x20u, c.edx);  // 000B8742 mov [esp+0x20], edx
    c.edx = R32(c.esp + 0x5Cu);  // 000B8746 mov edx, [esp+0x5C]
    W32(c.esp + 0x24u, c.eax);  // 000B874A mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x40u);  // 000B874E mov eax, [esp+0x40]
    W32(c.esp + 0x28u, c.ecx);  // 000B8752 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x44u);  // 000B8756 mov ecx, [esp+0x44]
    W32(c.esp + 0x2Cu, c.edx);  // 000B875A mov [esp+0x2C], edx
    c.edx = R32(c.esp + 0x48u);  // 000B875E mov edx, [esp+0x48]
    W32(c.esp + 0x60u, c.eax);  // 000B8762 mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x4Cu);  // 000B8766 mov eax, [esp+0x4C]
    W32(c.esp + 0x64u, c.ecx);  // 000B876A mov [esp+0x64], ecx
    c.ecx = c.esp + 0x20u;  // 000B876E lea ecx, [esp+0x20]
    W32(c.esp + 0x68u, c.edx);  // 000B8772 mov [esp+0x68], edx
    Push(c, c.ecx);  // 000B8776 push ecx
    c.edx = c.esp + 0x64u;  // 000B8777 lea edx, [esp+0x64]
    W32(c.esp + 0x70u, c.eax);  // 000B877B mov [esp+0x70], eax
    Push(c, c.edx);  // 000B877F push edx
    c.eax = c.esp + 0xB8u;  // 000B8780 lea eax, [esp+0xB8]
    Push(c, c.eax);  // 000B8787 push eax
    CallAt(c, 0x000B9180, 0x000B878D);  // 000B8788 call 0x000B9180
    c.edx = R32(c.esi);  // 000B878D mov edx, [esi]
    c.ecx = c.esi + 0xE0u;  // 000B878F lea ecx, [esi+0xE0]
    Push(c, c.ecx);  // 000B8795 push ecx
    Push(c, c.edx);  // 000B8796 push edx
    c.eax = c.esp + 0x94u;  // 000B8797 lea eax, [esp+0x94]
    Push(c, c.eax);  // 000B879E push eax
    CallAt(c, 0x0002AC30, 0x000B87A4);  // 000B879F call 0x0002AC30
    c.xmm[0] = M128(c.eax);  // 000B87A4 movaps xmm0, [eax]
    c.xmm[2] = M128(c.esp + 0xE8u);  // 000B87A7 movaps xmm2, [esp+0xE8]
    c.ecx = R32(c.ebp + 0xCu);  // 000B87AF mov ecx, [ebp+0x0C]
    c.xmm[3] = M128(c.esp + 0xD8u);  // 000B87B2 movaps xmm3, [esp+0xD8]
    c.xmm[1] = c.xmm[0];  // 000B87BA movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B87BD shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 000B87C1 mulps xmm2, xmm1
    c.esp = c.esp + 0x18u;  // 000B87C4 add esp, 0x18
    c.xmm[1] = c.xmm[0];  // 000B87C7 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 000B87CA shufps xmm1, xmm0, 0x55
    Push(c, c.ecx);  // 000B87CE push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000B87CF mov ecx, [ebp+0x08]
    MulPs(c.xmm[3], c.xmm[1]);  // 000B87D2 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000B87D5 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000B87D8 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0xB4u);  // 000B87DC movaps xmm0, [esp+0xB4]
    c.edx = c.esp + 0x54u;  // 000B87E4 lea edx, [esp+0x54]
    Push(c, c.edx);  // 000B87E8 push edx
    c.eax = c.esp + 0x78u;  // 000B87E9 lea eax, [esp+0x78]
    MulPs(c.xmm[0], c.xmm[1]);  // 000B87ED mulps xmm0, xmm1
    Push(c, c.eax);  // 000B87F0 push eax
    AddPs(c.xmm[0], c.xmm[3]);  // 000B87F1 addps xmm0, xmm3
    Push(c, c.ecx);  // 000B87F4 push ecx
    AddPs(c.xmm[0], c.xmm[2]);  // 000B87F5 addps xmm0, xmm2
    c.ecx = c.esi;  // 000B87F8 mov ecx, esi
    M128(c.esp + 0x80u) = c.xmm[0];  // 000B87FA movaps [esp+0x80], xmm0
    CallAt(c, 0x000B7810, 0x000B8807);  // 000B8802 call 0x000B7810
loc_000B8807:
    c.edi = Pop(c);  // 000B8807 pop edi
    c.esi = Pop(c);  // 000B8808 pop esi
    c.ebx = Pop(c);  // 000B8809 pop ebx
    c.esp = c.ebp;  // 000B880A mov esp, ebp
    c.ebp = Pop(c);  // 000B880C pop ebp
    return Ret(c, 0x8);  // 000B880D ret 0x08
}

// PhysRope_AddRows (000B9A40): (ecx a rope or rod between two bodies, on by bit 0 of +0x44, stack the world and the time step; ret 8) a row along the line between its anchors (+0x10, +0x20) with its force limits (+0x30, +0x34) and bias (+0x3C, PhysContact_ComputeBias_3), and with bit 1 a friction row (+0x40) once the rope is at its length
void PhysRope_AddRows(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B9A40 push ebp
    c.ebp = c.esp;  // 000B9A41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9A43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000B9A46 sub esp, 0xA4
    Push(c, c.ebx);  // 000B9A4C push ebx
    Push(c, c.esi);  // 000B9A4D push esi
    c.esi = c.ecx;  // 000B9A4E mov esi, ecx
    ua = uint32_t(R8(c.esi + 0x44u)); ub = 0x1u;
    Push(c, c.edi);  // 000B9A54 push edi
    if ((ua & ub) == 0) goto loc_000BA00D;  // 000B9A55 jz 0x000BA00D
    c.edi = R32(c.esi);  // 000B9A5B mov edi, [esi]
    c.eax = c.esi + 0x10u;  // 000B9A5D lea eax, [esi+0x10]
    Push(c, c.eax);  // 000B9A60 push eax
    c.ecx = c.esp + 0x74u;  // 000B9A61 lea ecx, [esp+0x74]
    Push(c, c.edi);  // 000B9A65 push edi
    Push(c, c.ecx);  // 000B9A66 push ecx
    CallAt(c, 0x0002AC30, 0x000B9A6C);  // 000B9A67 call 0x0002AC30
    c.ebx = R32(c.esi + 0x4u);  // 000B9A6C mov ebx, [esi+0x04]
    c.edx = c.esi + 0x20u;  // 000B9A6F lea edx, [esi+0x20]
    Push(c, c.edx);  // 000B9A72 push edx
    c.eax = c.esp + 0x60u;  // 000B9A73 lea eax, [esp+0x60]
    Push(c, c.ebx);  // 000B9A77 push ebx
    Push(c, c.eax);  // 000B9A78 push eax
    CallAt(c, 0x0002AC30, 0x000B9A7E);  // 000B9A79 call 0x0002AC30
    c.ecx = c.esp + 0x88u;  // 000B9A7E lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 000B9A85 push ecx
    c.edx = c.esp + 0xBCu;  // 000B9A86 lea edx, [esp+0xBC]
    Push(c, c.edi);  // 000B9A8D push edi
    Push(c, c.edx);  // 000B9A8E push edx
    CallAt(c, 0x000B71D0, 0x000B9A94);  // 000B9A8F call 0x000B71D0
    c.eax = c.esp + 0x74u;  // 000B9A94 lea eax, [esp+0x74]
    Push(c, c.eax);  // 000B9A98 push eax
    c.ecx = c.esp + 0xB8u;  // 000B9A99 lea ecx, [esp+0xB8]
    Push(c, c.ebx);  // 000B9AA0 push ebx
    Push(c, c.ecx);  // 000B9AA1 push ecx
    CallAt(c, 0x000B71D0, 0x000B9AA7);  // 000B9AA2 call 0x000B71D0
    c.xmm[0] = M128(c.esp + 0xD0u);  // 000B9AA7 movaps xmm0, [esp+0xD0]
    c.xmm[1] = M128(c.esp + 0xC0u);  // 000B9AAF movaps xmm1, [esp+0xC0]
    SubPs(c.xmm[1], c.xmm[0]);  // 000B9AB7 subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000B9ABA movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B9ABD mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B9AC0 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B9AC3 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B9AC6 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B9ACA shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B9ACE addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B9AD2 addss xmm0, xmm2
    M128(c.esp + 0x60u) = c.xmm[0];  // 000B9AD6 movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EFDCu));  // 000B9ADB movss xmm0, dword ptr [0x0083EFDC]
    c.esp = c.esp + 0x30u;  // 000B9AE3 add esp, 0x30
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) goto loc_000BA00D;  // 000B9AEB jnbe 0x000BA00D
    x87_push(c, double(F(c.esp + 0x30u)));  // 000B9AF1 fld [esp+0x30]
    c.ebx = R32(c.ebp + 0x8u);  // 000B9AF5 mov ebx, [ebp+0x08]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B9AF8 fsqrt
    c.ecx = c.ebx;  // 000B9AFA mov ecx, ebx
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B9AFC fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x6Cu);  // 000B9B02 fstp [esp+0x6C]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 000B9B06 movss xmm0, dword ptr [esp+0x6C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B9B0C shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B9B10 mulps xmm0, xmm1
    M128(c.esp + 0x80u) = c.xmm[0];  // 000B9B13 movaps [esp+0x80], xmm0
    CallAt(c, 0x0002ADE0, 0x000B9B20);  // 000B9B1B call 0x0002ADE0
    c.edx = R32(0x7CD8F0u);  // 000B9B20 mov edx, [0x007CD8F0]
    c.ecx = R32(0x7CD8F8u);  // 000B9B26 mov ecx, [0x007CD8F8]
    c.xmm[0] = M128(c.esp + 0x80u);  // 000B9B2C movaps xmm0, [esp+0x80]
    c.xmm[1] = M128(0x7CD890u);  // 000B9B34 movaps xmm1, [0x007CD890]
    c.edi = c.eax;  // 000B9B3B mov edi, eax
    c.eax = R32(0x7CD8F4u);  // 000B9B3D mov eax, [0x007CD8F4]
    W32(c.esp + 0x14u, c.eax);  // 000B9B42 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.edx);  // 000B9B46 mov [esp+0x10], edx
    c.edx = R32(0x7CD8FCu);  // 000B9B4A mov edx, [0x007CD8FC]
    W32(c.esp + 0x18u, c.ecx);  // 000B9B50 mov [esp+0x18], ecx
    c.eax = c.esp + 0x10u;  // 000B9B54 lea eax, [esp+0x10]
    Push(c, c.eax);  // 000B9B58 push eax
    W32(c.esp + 0x20u, c.edx);  // 000B9B59 mov [esp+0x20], edx
    c.ecx = c.esi + 0x48u;  // 000B9B5D lea ecx, [esi+0x48]
    Push(c, c.ecx);  // 000B9B60 push ecx
    c.ecx = R32(c.esi + 0x4u);  // 000B9B61 mov ecx, [esi+0x04]
    c.edx = c.esp + 0x28u;  // 000B9B64 lea edx, [esp+0x28]
    Push(c, c.edx);  // 000B9B68 push edx
    c.eax = c.esp + 0x5Cu;  // 000B9B69 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 000B9B6D push eax
    c.eax = R32(c.esi);  // 000B9B6E mov eax, [esi]
    Push(c, c.ecx);  // 000B9B70 push ecx
    c.edx = c.esp + 0x84u;  // 000B9B71 lea edx, [esp+0x84]
    Push(c, c.edx);  // 000B9B78 push edx
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000B9B79 xorps xmm1, xmm0
    Push(c, c.eax);  // 000B9B7C push eax
    c.ecx = c.edi;  // 000B9B7D mov ecx, edi
    M128(c.esp + 0x3Cu) = c.xmm[1];  // 000B9B7F movaps [esp+0x3C], xmm1
    CallAt(c, 0x000BDDD0, 0x000B9B89);  // 000B9B84 call 0x000BDDD0
    LoadSS(c, 0, R32(0x83EB74u));  // 000B9B89 movss xmm0, dword ptr [0x0083EB74]
    W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 000B9B91 movss [edi+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 000B9B96 xorps xmm0, xmm0
    Push(c, 0x42480000u);  // 000B9B99 push 0x42480000
    Push(c, c.ecx);  // 000B9B9E push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 000B9B9F mov ecx, [ebp+0x0C]
    W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 000B9BA2 movss [edi+0x64], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x34u);  // 000B9BA7 subss xmm0, [esi+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 000B9BAC movss [esp], xmm0
    Push(c, c.ecx);  // 000B9BB1 push ecx
    c.ecx = c.edi;  // 000B9BB2 mov ecx, edi
    CallAt(c, 0x000BAA30, 0x000B9BB9);  // 000B9BB4 call 0x000BAA30
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 000B9BB9 movss xmm0, dword ptr [esi+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x78u));  // 000B9BBE addss xmm0, [edi+0x78]
    W32(c.edi + 0x78u, c.xmm[0].u[0]);  // 000B9BC3 movss [edi+0x78], xmm0
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 000B9BC8 movss xmm0, dword ptr [esi+0x30]
    if (c.xmm[0].f[0] > F(0x83EB94u)) {  // 000B9BD4 jbe 0x000B9C62
        c.ecx = c.ebx;  // 000B9BDA mov ecx, ebx
        CallAt(c, 0x0002ADE0, 0x000B9BE1);  // 000B9BDC call 0x0002ADE0
        c.edx = R32(0x7CD8F0u);  // 000B9BE1 mov edx, [0x007CD8F0]
        c.ecx = R32(0x7CD8F8u);  // 000B9BE7 mov ecx, [0x007CD8F8]
        c.ebx = c.eax;  // 000B9BED mov ebx, eax
        c.eax = R32(0x7CD8F4u);  // 000B9BEF mov eax, [0x007CD8F4]
        W32(c.esp + 0x14u, c.eax);  // 000B9BF4 mov [esp+0x14], eax
        W32(c.esp + 0x10u, c.edx);  // 000B9BF8 mov [esp+0x10], edx
        c.edx = R32(0x7CD8FCu);  // 000B9BFC mov edx, [0x007CD8FC]
        W32(c.esp + 0x18u, c.ecx);  // 000B9C02 mov [esp+0x18], ecx
        c.eax = c.esp + 0x10u;  // 000B9C06 lea eax, [esp+0x10]
        Push(c, c.eax);  // 000B9C0A push eax
        W32(c.esp + 0x20u, c.edx);  // 000B9C0B mov [esp+0x20], edx
        c.ecx = c.esi + 0x50u;  // 000B9C0F lea ecx, [esi+0x50]
        Push(c, c.ecx);  // 000B9C12 push ecx
        c.ecx = R32(c.esi + 0x4u);  // 000B9C13 mov ecx, [esi+0x04]
        c.edx = c.esp + 0x88u;  // 000B9C16 lea edx, [esp+0x88]
        Push(c, c.edx);  // 000B9C1D push edx
        c.eax = c.esp + 0x5Cu;  // 000B9C1E lea eax, [esp+0x5C]
        Push(c, c.eax);  // 000B9C22 push eax
        c.eax = R32(c.esi);  // 000B9C23 mov eax, [esi]
        Push(c, c.ecx);  // 000B9C25 push ecx
        c.edx = c.esp + 0x84u;  // 000B9C26 lea edx, [esp+0x84]
        Push(c, c.edx);  // 000B9C2D push edx
        Push(c, c.eax);  // 000B9C2E push eax
        c.ecx = c.ebx;  // 000B9C2F mov ecx, ebx
        CallAt(c, 0x000BDDD0, 0x000B9C36);  // 000B9C31 call 0x000BDDD0
        LoadSS(c, 0, R32(0x83EB74u));  // 000B9C36 movss xmm0, dword ptr [0x0083EB74]
        c.edx = R32(c.ebp + 0xCu);  // 000B9C3E mov edx, [ebp+0x0C]
        W32(c.ebx + 0x60u, c.xmm[0].u[0]);  // 000B9C41 movss [ebx+0x60], xmm0
        c.xmm[0] = X86Xmm{};  // 000B9C46 xorps xmm0, xmm0
        W32(c.ebx + 0x64u, c.xmm[0].u[0]);  // 000B9C49 movss [ebx+0x64], xmm0
        c.ecx = R32(c.esi + 0x30u);  // 000B9C4E mov ecx, [esi+0x30]
        Push(c, 0x42480000u);  // 000B9C51 push 0x42480000
        Push(c, c.ecx);  // 000B9C56 push ecx
        Push(c, c.edx);  // 000B9C57 push edx
        c.ecx = c.ebx;  // 000B9C58 mov ecx, ebx
        CallAt(c, 0x000BAA30, 0x000B9C5F);  // 000B9C5A call 0x000BAA30
        c.ebx = R32(c.ebp + 0x8u);  // 000B9C5F mov ebx, [ebp+0x08]
    }
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 000B9C62 movss xmm0, dword ptr [esi+0x40]
    if (!(c.xmm[0].f[0] > F(0x83EFFCu))) goto loc_000BA00D;  // 000B9C6E jbe 0x000BA00D
    LoadSS(c, 0, R32(c.esi + 0x34u));  // 000B9C74 movss xmm0, dword ptr [esi+0x34]
    LoadSS(c, 1, R32(0x83EBF8u));  // 000B9C79 movss xmm1, dword ptr [0x0083EBF8]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 000B9C81 movss xmm2, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000B9C87 subss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000B9C8B movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000B9C8E mulss xmm3, xmm0
    if (!(c.xmm[2].f[0] >= c.xmm[3].f[0])) goto loc_000BA00D;  // 000B9C95 jb 0x000BA00D
    LoadSS(c, 0, R32(c.esi + 0x34u));  // 000B9C9B movss xmm0, dword ptr [esi+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B9CA0 addss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000B9CA4 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B9CA7 mulss xmm1, xmm0
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) goto loc_000BA00D;  // 000B9CAE jb 0x000BA00D
    c.eax = c.esp + 0x40u;  // 000B9CB4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 000B9CB8 push eax
    c.ecx = c.edi;  // 000B9CB9 mov ecx, edi
    CallAt(c, 0x000BCA50, 0x000B9CC0);  // 000B9CBB call 0x000BCA50
    c.xmm[1] = M128(c.esp + 0x40u);  // 000B9CC0 movaps xmm1, [esp+0x40]
    c.xmm[2] = M128(c.esp + 0x80u);  // 000B9CC5 movaps xmm2, [esp+0x80]
    c.xmm[0] = c.xmm[1];  // 000B9CCD movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 000B9CD0 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000B9CD3 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B9CD6 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000B9CDA movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B9CDD shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B9CE1 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B9CE5 addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000B9CE9 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000B9CEC shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000B9CF0 mulps xmm2, xmm3
    SubPs(c.xmm[1], c.xmm[2]);  // 000B9CF3 subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000B9CF6 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B9CF9 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B9CFC movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B9CFF movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B9D02 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B9D06 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B9D0A addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B9D0E addss xmm0, xmm2
    c.xmm[2] = M128(0x7CD8F0u);  // 000B9D12 movaps xmm2, [0x007CD8F0]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x40u) = c.xmm[1];  // 000B9D1C movaps [esp+0x40], xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 000B9D21 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 000B9D26 jnz 0x000B9D4A
        c.ecx = R32(c.esp + 0x20u);  // 000B9D28 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 000B9D2C mov edx, [esp+0x24]
        c.eax = R32(c.esp + 0x28u);  // 000B9D30 mov eax, [esp+0x28]
        W32(c.esp + 0x10u, c.ecx);  // 000B9D34 mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 000B9D38 mov ecx, [esp+0x2C]
        W32(c.esp + 0x14u, c.edx);  // 000B9D3C mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.eax);  // 000B9D40 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ecx);  // 000B9D44 mov [esp+0x1C], ecx
        goto loc_000B9D88;  // 000B9D48 jmp 0x000B9D88
    }
    c.xmm[3] = M128(0x7CD8E0u);  // 000B9D4A movaps xmm3, [0x007CD8E0]
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B9D51 movaps [esp+0x30], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000B9D56 rsqrtss xmm2, xmm0
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 000B9D5A movss [esp+0x30], xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 000B9D60 movaps xmm2, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B9D65 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B9D69 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000B9D6C mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CD8D0u);  // 000B9D70 movaps xmm2, [0x007CD8D0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000B9D77 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B9D7B mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000B9D7F mulss xmm2, xmm3
    M128(c.esp + 0x10u) = c.xmm[2];  // 000B9D83 movaps [esp+0x10], xmm2
loc_000B9D88:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000B9D88 movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(0x83ED50u));  // 000B9D8E movss xmm0, dword ptr [0x0083ED50]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_000B9E8F;  // 000B9D99 jbe 0x000B9E8F
    c.edx = c.esp + 0x30u;  // 000B9D9F lea edx, [esp+0x30]
    Push(c, c.edx);  // 000B9DA3 push edx
    c.ecx = c.edi;  // 000B9DA4 mov ecx, edi
    CallAt(c, 0x000BC990, 0x000B9DAB);  // 000B9DA6 call 0x000BC990
    c.ecx = R32(c.eax);  // 000B9DAB mov ecx, [eax]
    c.xmm[2] = M128(c.esp + 0x80u);  // 000B9DAD movaps xmm2, [esp+0x80]
    W32(c.esp + 0x40u, c.ecx);  // 000B9DB5 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 000B9DB9 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000B9DBC mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x8u);  // 000B9DC0 mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 000B9DC3 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0xCu);  // 000B9DC7 mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 000B9DCA mov [esp+0x4C], edx
    c.xmm[1] = M128(c.esp + 0x40u);  // 000B9DCE movaps xmm1, [esp+0x40]
    c.xmm[0] = c.xmm[1];  // 000B9DD3 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 000B9DD6 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000B9DD9 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000B9DDC shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000B9DE0 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000B9DE3 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B9DE7 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B9DEB addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000B9DEF movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000B9DF2 shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000B9DF6 mulps xmm2, xmm3
    SubPs(c.xmm[1], c.xmm[2]);  // 000B9DF9 subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000B9DFC movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B9DFF mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B9E02 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B9E05 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B9E08 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B9E0C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B9E10 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B9E14 addss xmm0, xmm2
    c.xmm[2] = M128(0x7CD8F0u);  // 000B9E18 movaps xmm2, [0x007CD8F0]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x20u) = c.xmm[0];  // 000B9E22 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 000B9E27 jnz 0x000B9E4B
        c.eax = R32(c.esp + 0x20u);  // 000B9E29 mov eax, [esp+0x20]
        c.ecx = R32(c.esp + 0x24u);  // 000B9E2D mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x28u);  // 000B9E31 mov edx, [esp+0x28]
        W32(c.esp + 0x10u, c.eax);  // 000B9E35 mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x2Cu);  // 000B9E39 mov eax, [esp+0x2C]
        W32(c.esp + 0x14u, c.ecx);  // 000B9E3D mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 000B9E41 mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 000B9E45 mov [esp+0x1C], eax
        goto loc_000B9E89;  // 000B9E49 jmp 0x000B9E89
    }
    c.xmm[3] = M128(0x7CD8E0u);  // 000B9E4B movaps xmm3, [0x007CD8E0]
    M128(c.esp + 0x30u) = c.xmm[0];  // 000B9E52 movaps [esp+0x30], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000B9E57 rsqrtss xmm2, xmm0
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 000B9E5B movss [esp+0x30], xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 000B9E61 movaps xmm2, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B9E66 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B9E6A movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000B9E6D mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CD8D0u);  // 000B9E71 movaps xmm2, [0x007CD8D0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000B9E78 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B9E7C mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000B9E80 mulss xmm2, xmm3
    M128(c.esp + 0x10u) = c.xmm[2];  // 000B9E84 movaps [esp+0x10], xmm2
loc_000B9E89:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000B9E89 movss xmm2, dword ptr [esp+0x10]
loc_000B9E8F:
    if (!(c.xmm[2].f[0] > F(0x83ED50u))) goto loc_000BA00D;  // 000B9E96 jbe 0x000BA00D
    LoadSS(c, 0, R32(0x83EB20u));  // 000B9E9C movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000B9EA4 divss xmm0, xmm2
    c.ecx = c.ebx;  // 000B9EA8 mov ecx, ebx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B9EAA shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B9EAE mulps xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 000B9EB1 movaps [esp+0x40], xmm1
    CallAt(c, 0x0002ADE0, 0x000B9EBB);  // 000B9EB6 call 0x0002ADE0
    c.edi = c.eax;  // 000B9EBB mov edi, eax
    if ((uint32_t(R8(c.esi + 0x44u)) & 0x2u) != 0) {  // 000B9EC1 jz 0x000B9F14
        c.edx = R32(c.esi);  // 000B9EC3 mov edx, [esi]
        c.ecx = c.esp + 0x90u;  // 000B9EC5 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 000B9ECC push ecx
        Push(c, c.edx);  // 000B9ECD push edx
        c.eax = c.esp + 0xA8u;  // 000B9ECE lea eax, [esp+0xA8]
        Push(c, c.eax);  // 000B9ED5 push eax
        CallAt(c, 0x000BA9D0, 0x000B9EDB);  // 000B9ED6 call 0x000BA9D0
        c.ecx = R32(c.eax);  // 000B9EDB mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 000B9EDD mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 000B9EE1 mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000B9EE4 mov [esp+0x20], edx
        c.ecx = R32(c.eax + 0x8u);  // 000B9EE8 mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 000B9EEB mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0xCu);  // 000B9EEF mov edx, [eax+0x0C]
        c.eax = R32(c.esp + 0x5Cu);  // 000B9EF2 mov eax, [esp+0x5C]
        c.ecx = R32(c.esp + 0x60u);  // 000B9EF6 mov ecx, [esp+0x60]
        W32(c.esp + 0x28u, c.edx);  // 000B9EFA mov [esp+0x28], edx
        c.edx = R32(c.esp + 0x64u);  // 000B9EFE mov edx, [esp+0x64]
        W32(c.esp + 0x2Cu, c.eax);  // 000B9F02 mov [esp+0x2C], eax
        c.eax = R32(c.esp + 0x68u);  // 000B9F06 mov eax, [esp+0x68]
        W32(c.esp + 0x30u, c.ecx);  // 000B9F0A mov [esp+0x30], ecx
        W32(c.esp + 0x34u, c.edx);  // 000B9F0E mov [esp+0x34], edx
        goto loc_000B9F64;  // 000B9F12 jmp 0x000B9F64
    }
    c.edx = R32(c.esp + 0x74u);  // 000B9F14 mov edx, [esp+0x74]
    c.ecx = R32(c.esp + 0x70u);  // 000B9F18 mov ecx, [esp+0x70]
    c.eax = R32(c.esp + 0x78u);  // 000B9F1C mov eax, [esp+0x78]
    W32(c.esp + 0x10u, c.ecx);  // 000B9F20 mov [esp+0x10], ecx
    c.ecx = R32(c.esp + 0x7Cu);  // 000B9F24 mov ecx, [esp+0x7C]
    W32(c.esp + 0x14u, c.edx);  // 000B9F28 mov [esp+0x14], edx
    c.edx = c.esp + 0xA0u;  // 000B9F2C lea edx, [esp+0xA0]
    W32(c.esp + 0x18u, c.eax);  // 000B9F33 mov [esp+0x18], eax
    c.eax = R32(c.esi + 0x4u);  // 000B9F37 mov eax, [esi+0x04]
    Push(c, c.edx);  // 000B9F3A push edx
    W32(c.esp + 0x20u, c.ecx);  // 000B9F3B mov [esp+0x20], ecx
    Push(c, c.eax);  // 000B9F3F push eax
    c.ecx = c.esp + 0x98u;  // 000B9F40 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 000B9F47 push ecx
    CallAt(c, 0x000BA9D0, 0x000B9F4D);  // 000B9F48 call 0x000BA9D0
    c.edx = R32(c.eax);  // 000B9F4D mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 000B9F4F mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 000B9F53 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000B9F56 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 000B9F5A mov edx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000B9F5D mov [esp+0x34], edx
    c.eax = R32(c.eax + 0xCu);  // 000B9F61 mov eax, [eax+0x0C]
loc_000B9F64:
    c.edx = R32(0x7CD8F4u);  // 000B9F64 mov edx, [0x007CD8F4]
    c.ecx = R32(0x7CD8F0u);  // 000B9F6A mov ecx, [0x007CD8F0]
    c.esp = c.esp + 0xCu;  // 000B9F70 add esp, 0x0C
    W32(c.esp + 0x2Cu, c.eax);  // 000B9F73 mov [esp+0x2C], eax
    c.eax = R32(0x7CD8F8u);  // 000B9F77 mov eax, [0x007CD8F8]
    W32(c.esp + 0x30u, c.ecx);  // 000B9F7C mov [esp+0x30], ecx
    c.ecx = R32(0x7CD8FCu);  // 000B9F80 mov ecx, [0x007CD8FC]
    W32(c.esp + 0x34u, c.edx);  // 000B9F86 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 000B9F8A mov [esp+0x38], eax
    c.edx = c.esp + 0x30u;  // 000B9F8E lea edx, [esp+0x30]
    Push(c, c.edx);  // 000B9F92 push edx
    W32(c.esp + 0x40u, c.ecx);  // 000B9F93 mov [esp+0x40], ecx
    c.eax = c.esi + 0x58u;  // 000B9F97 lea eax, [esi+0x58]
    Push(c, c.eax);  // 000B9F9A push eax
    c.eax = R32(c.esi + 0x4u);  // 000B9F9B mov eax, [esi+0x04]
    c.ecx = c.esp + 0x48u;  // 000B9F9E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 000B9FA2 push ecx
    c.edx = c.esp + 0x2Cu;  // 000B9FA3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 000B9FA7 push edx
    c.edx = R32(c.esi);  // 000B9FA8 mov edx, [esi]
    Push(c, c.eax);  // 000B9FAA push eax
    c.ecx = c.esp + 0x24u;  // 000B9FAB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 000B9FAF push ecx
    Push(c, c.edx);  // 000B9FB0 push edx
    c.ecx = c.edi;  // 000B9FB1 mov ecx, edi
    CallAt(c, 0x000BDDD0, 0x000B9FB8);  // 000B9FB3 call 0x000BDDD0
    LoadSS(c, 1, R32(c.esi + 0x40u));  // 000B9FB8 movss xmm1, dword ptr [esi+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp + 0xCu));  // 000B9FBD mulss xmm1, [ebp+0x0C]
    LoadSS(c, 0, R32(0x83EB20u));  // 000B9FC2 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000B9FCA divss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 000B9FCE xorps xmm1, xmm1
    W32(c.edi + 0x80u, c.xmm[0].u[0]);  // 000B9FD1 movss [edi+0x80], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x84u));  // 000B9FD9 addss xmm0, [edi+0x84]
    W32(c.edi + 0x84u, c.xmm[0].u[0]);  // 000B9FE1 movss [edi+0x84], xmm0
    LoadSS(c, 0, R32(0x83EB74u));  // 000B9FE9 movss xmm0, dword ptr [0x0083EB74]
    W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 000B9FF1 movss [edi+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB70u));  // 000B9FF6 movss xmm0, dword ptr [0x0083EB70]
    W32(c.edi + 0x78u, c.xmm[1].u[0]);  // 000B9FFE movss [edi+0x78], xmm1
    W32(c.edi + 0x7Cu, c.xmm[1].u[0]);  // 000BA003 movss [edi+0x7C], xmm1
    W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 000BA008 movss [edi+0x64], xmm0
loc_000BA00D:
    c.edi = Pop(c);  // 000BA00D pop edi
    c.esi = Pop(c);  // 000BA00E pop esi
    c.ebx = Pop(c);  // 000BA00F pop ebx
    c.esp = c.ebp;  // 000BA010 mov esp, ebp
    c.ebp = Pop(c);  // 000BA012 pop ebp
    return Ret(c, 0x8);  // 000BA013 ret 0x08
}

// PhysMotorJoint_AddRows (000BA2C0): (ecx the joint, stack the world and the time step; ret 8) the joint's kept impulses (+0xB0, +0xB8, +0xC0) scaled down, and with its motor on (+0xA8) three angular rows added (PhysContacts_Add), one for each axis of its frame, their limits the motor's torque times the time step and their bias from the triple product of the axes (PhysContact_TripleProductNeg) and the wanted spin (+0x90)
void PhysMotorJoint_AddRows(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000BA2C0 push ebp
    c.ebp = c.esp;  // 000BA2C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BA2C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xF4u;  // 000BA2C6 sub esp, 0xF4
    LoadSS(c, 0, R32(0x83EC18u));  // 000BA2CC movss xmm0, dword ptr [0x0083EC18]
    Push(c, c.ebx);  // 000BA2D4 push ebx
    c.ebx = c.ecx;  // 000BA2D5 mov ebx, ecx
    LoadSS(c, 1, R32(c.ebx + 0xB0u));  // 000BA2D7 movss xmm1, dword ptr [ebx+0xB0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BA2DF mulss xmm1, xmm0
    W32(c.ebx + 0xB0u, c.xmm[1].u[0]);  // 000BA2E3 movss [ebx+0xB0], xmm1
    LoadSS(c, 1, R32(c.ebx + 0xB8u));  // 000BA2EB movss xmm1, dword ptr [ebx+0xB8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BA2F3 mulss xmm1, xmm0
    W32(c.ebx + 0xB8u, c.xmm[1].u[0]);  // 000BA2F7 movss [ebx+0xB8], xmm1
    LoadSS(c, 1, R32(c.ebx + 0xC0u));  // 000BA2FF movss xmm1, dword ptr [ebx+0xC0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BA307 mulss xmm1, xmm0
    W32(c.ebx + 0xC0u, c.xmm[1].u[0]);  // 000BA30B movss [ebx+0xC0], xmm1
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0xA8u)));  // 000BA313 mov al, byte ptr [ebx+0xA8]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 000BA31B push esi
    Push(c, c.edi);  // 000BA31C push edi
    if (ua != 0) {  // 000BA31D jz 0x000BA84C
        c.eax = R32(c.ebx);  // 000BA323 mov eax, [ebx]
        LoadSS(c, 0, R32(c.ebx + 0xA4u));  // 000BA325 movss xmm0, dword ptr [ebx+0xA4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0xA0u));  // 000BA32D mulss xmm0, [ebx+0xA0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 000BA335 mulss xmm0, [ebp+0x0C]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000BA33A movss [esp+0x3C], xmm0
        c.ecx = 0xCu;  // 000BA340 mov ecx, 0x0C
        c.esi = c.eax;  // 000BA345 mov esi, eax
        c.edi = c.esp + 0xD0u;  // 000BA347 lea edi, [esp+0xD0]
        x86_rep_movs(c, kernel::g_base, 4);  // 000BA34E rep movsd
        c.esi = c.ebx + 0x10u;  // 000BA350 lea esi, [ebx+0x10]
        c.ecx = 0xCu;  // 000BA353 mov ecx, 0x0C
        c.edi = c.esp + 0x90u;  // 000BA358 lea edi, [esp+0x90]
        x86_rep_movs(c, kernel::g_base, 4);  // 000BA35F rep movsd
        c.xmm[0] = M128(c.esp + 0x90u);  // 000BA361 movaps xmm0, [esp+0x90]
        c.xmm[1] = c.xmm[0];  // 000BA369 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BA36C shufps xmm1, xmm0, 0xAA
        c.xmm[2] = c.xmm[1];  // 000BA370 movaps xmm2, xmm1
        c.xmm[1] = M128(c.esp + 0xF0u);  // 000BA373 movaps xmm1, [esp+0xF0]
        c.xmm[3] = c.xmm[1];  // 000BA37B movaps xmm3, xmm1
        MulPs(c.xmm[3], c.xmm[2]);  // 000BA37E mulps xmm3, xmm2
        c.xmm[4] = c.xmm[3];  // 000BA381 movaps xmm4, xmm3
        c.xmm[2] = c.xmm[0];  // 000BA384 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000BA387 shufps xmm2, xmm0, 0x55
        c.xmm[3] = c.xmm[2];  // 000BA38B movaps xmm3, xmm2
        c.xmm[2] = M128(c.esp + 0xE0u);  // 000BA38E movaps xmm2, [esp+0xE0]
        c.xmm[5] = c.xmm[2];  // 000BA396 movaps xmm5, xmm2
        MulPs(c.xmm[5], c.xmm[3]);  // 000BA399 mulps xmm5, xmm3
        c.xmm[3] = c.xmm[0];  // 000BA39C movaps xmm3, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000BA39F shufps xmm3, xmm0, 0x00
        c.xmm[0] = c.xmm[3];  // 000BA3A3 movaps xmm0, xmm3
        c.xmm[3] = M128(c.esp + 0xD0u);  // 000BA3A6 movaps xmm3, [esp+0xD0]
        c.edx = R32(c.ebx + 0x4u);  // 000BA3AE mov edx, [ebx+0x04]
        c.xmm[6] = c.xmm[3];  // 000BA3B1 movaps xmm6, xmm3
        MulPs(c.xmm[6], c.xmm[0]);  // 000BA3B4 mulps xmm6, xmm0
        c.xmm[0] = M128(c.esp + 0xA0u);  // 000BA3B7 movaps xmm0, [esp+0xA0]
        AddPs(c.xmm[6], c.xmm[5]);  // 000BA3BF addps xmm6, xmm5
        AddPs(c.xmm[6], c.xmm[4]);  // 000BA3C2 addps xmm6, xmm4
        c.xmm[4] = c.xmm[0];  // 000BA3C5 movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000BA3C8 shufps xmm4, xmm0, 0xAA
        M128(c.esp + 0x80u) = c.xmm[6];  // 000BA3CC movaps [esp+0x80], xmm6
        c.esi = R32(c.esp + 0x84u);  // 000BA3D4 mov esi, [esp+0x84]
        c.ecx = R32(c.esp + 0x80u);  // 000BA3DB mov ecx, [esp+0x80]
        c.xmm[5] = c.xmm[1];  // 000BA3E2 movaps xmm5, xmm1
        MulPs(c.xmm[5], c.xmm[4]);  // 000BA3E5 mulps xmm5, xmm4
        c.xmm[4] = c.xmm[0];  // 000BA3E8 movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000BA3EB shufps xmm4, xmm0, 0x55
        c.xmm[6] = c.xmm[2];  // 000BA3EF movaps xmm6, xmm2
        MulPs(c.xmm[6], c.xmm[4]);  // 000BA3F2 mulps xmm6, xmm4
        c.xmm[4] = c.xmm[0];  // 000BA3F5 movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000BA3F8 shufps xmm4, xmm0, 0x00
        c.xmm[0] = c.xmm[3];  // 000BA3FC movaps xmm0, xmm3
        MulPs(c.xmm[0], c.xmm[4]);  // 000BA3FF mulps xmm0, xmm4
        W32(c.esp + 0x94u, c.esi);  // 000BA402 mov [esp+0x94], esi
        c.esi = R32(c.esp + 0x88u);  // 000BA409 mov esi, [esp+0x88]
        AddPs(c.xmm[0], c.xmm[6]);  // 000BA410 addps xmm0, xmm6
        AddPs(c.xmm[0], c.xmm[5]);  // 000BA413 addps xmm0, xmm5
        M128(c.esp + 0x60u) = c.xmm[0];  // 000BA416 movaps [esp+0x60], xmm0
        c.xmm[0] = M128(c.esp + 0xB0u);  // 000BA41B movaps xmm0, [esp+0xB0]
        W32(c.esp + 0x98u, c.esi);  // 000BA423 mov [esp+0x98], esi
        c.esi = R32(c.esp + 0x8Cu);  // 000BA42A mov esi, [esp+0x8C]
        c.xmm[4] = c.xmm[0];  // 000BA431 movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000BA434 shufps xmm4, xmm0, 0xAA
        MulPs(c.xmm[1], c.xmm[4]);  // 000BA438 mulps xmm1, xmm4
        W32(c.esp + 0x9Cu, c.esi);  // 000BA43B mov [esp+0x9C], esi
        c.esi = R32(c.esp + 0x60u);  // 000BA442 mov esi, [esp+0x60]
        c.xmm[4] = c.xmm[0];  // 000BA446 movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000BA449 shufps xmm4, xmm0, 0x55
        MulPs(c.xmm[2], c.xmm[4]);  // 000BA44D mulps xmm2, xmm4
        W32(c.esp + 0xA0u, c.esi);  // 000BA450 mov [esp+0xA0], esi
        c.esi = R32(c.esp + 0x64u);  // 000BA457 mov esi, [esp+0x64]
        c.xmm[4] = c.xmm[0];  // 000BA45B movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000BA45E shufps xmm4, xmm0, 0x00
        MulPs(c.xmm[3], c.xmm[4]);  // 000BA462 mulps xmm3, xmm4
        W32(c.esp + 0xA4u, c.esi);  // 000BA465 mov [esp+0xA4], esi
        c.esi = R32(c.esp + 0x68u);  // 000BA46C mov esi, [esp+0x68]
        AddPs(c.xmm[3], c.xmm[2]);  // 000BA470 addps xmm3, xmm2
        AddPs(c.xmm[3], c.xmm[1]);  // 000BA473 addps xmm3, xmm1
        W32(c.esp + 0x78u, c.edx);  // 000BA476 mov [esp+0x78], edx
        M128(c.esp + 0x40u) = c.xmm[3];  // 000BA47A movaps [esp+0x40], xmm3
        W32(c.esp + 0x90u, c.ecx);  // 000BA47F mov [esp+0x90], ecx
        W32(c.esp + 0xA8u, c.esi);  // 000BA486 mov [esp+0xA8], esi
        c.esi = R32(c.esp + 0x6Cu);  // 000BA48D mov esi, [esp+0x6C]
        W32(c.esp + 0xACu, c.esi);  // 000BA491 mov [esp+0xAC], esi
        c.esi = R32(c.esp + 0x40u);  // 000BA498 mov esi, [esp+0x40]
        W32(c.esp + 0xB0u, c.esi);  // 000BA49C mov [esp+0xB0], esi
        c.esi = R32(c.esp + 0x44u);  // 000BA4A3 mov esi, [esp+0x44]
        W32(c.esp + 0xB4u, c.esi);  // 000BA4A7 mov [esp+0xB4], esi
        c.esi = R32(c.esp + 0x48u);  // 000BA4AE mov esi, [esp+0x48]
        W32(c.esp + 0xB8u, c.esi);  // 000BA4B2 mov [esp+0xB8], esi
        c.esi = R32(c.esp + 0x4Cu);  // 000BA4B9 mov esi, [esp+0x4C]
        W32(c.esp + 0xBCu, c.esi);  // 000BA4BD mov [esp+0xBC], esi
        c.esi = c.ebx + 0x90u;  // 000BA4C4 lea esi, [ebx+0x90]
        c.edi = R32(c.esi);  // 000BA4CA mov edi, [esi]
        W32(c.esp + 0x40u, c.edi);  // 000BA4CC mov [esp+0x40], edi
        c.edi = R32(c.esi + 0x4u);  // 000BA4D0 mov edi, [esi+0x04]
        W32(c.esp + 0x44u, c.edi);  // 000BA4D3 mov [esp+0x44], edi
        c.edi = R32(c.esi + 0x8u);  // 000BA4D7 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000BA4DA mov esi, [esi+0x0C]
        W32(c.esp + 0x4Cu, c.esi);  // 000BA4DD mov [esp+0x4C], esi
        W32(c.esp + 0x48u, c.edi);  // 000BA4E1 mov [esp+0x48], edi
        c.xmm[0] = M128(c.esp + 0x40u);  // 000BA4E5 movaps xmm0, [esp+0x40]
        c.esi = c.eax;  // 000BA4EA mov esi, eax
        c.edi = R32(c.esi);  // 000BA4EC mov edi, [esi]
        W32(c.esp + 0x20u, c.edi);  // 000BA4EE mov [esp+0x20], edi
        c.edi = R32(c.esi + 0x4u);  // 000BA4F2 mov edi, [esi+0x04]
        W32(c.esp + 0x24u, c.edi);  // 000BA4F5 mov [esp+0x24], edi
        c.edi = R32(c.esi + 0x8u);  // 000BA4F9 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000BA4FC mov esi, [esi+0x0C]
        W32(c.esp + 0x2Cu, c.esi);  // 000BA4FF mov [esp+0x2C], esi
        W32(c.esp + 0x28u, c.edi);  // 000BA503 mov [esp+0x28], edi
        c.esi = c.eax + 0x10u;  // 000BA507 lea esi, [eax+0x10]
        c.edi = R32(c.esi);  // 000BA50A mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 000BA50C mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 000BA510 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 000BA513 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 000BA517 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000BA51A mov esi, [esi+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 000BA51D mov [esp+0x1C], esi
        W32(c.esp + 0x18u, c.edi);  // 000BA521 mov [esp+0x18], edi
        c.xmm[3] = M128(c.esp + 0x10u);  // 000BA525 movaps xmm3, [esp+0x10]
        c.esi = c.eax + 0x20u;  // 000BA52A lea esi, [eax+0x20]
        c.edi = R32(c.esi);  // 000BA52D mov edi, [esi]
        W32(c.esp + 0x60u, c.edi);  // 000BA52F mov [esp+0x60], edi
        c.edi = R32(c.esi + 0x4u);  // 000BA533 mov edi, [esi+0x04]
        W32(c.esp + 0x64u, c.edi);  // 000BA536 mov [esp+0x64], edi
        c.edi = R32(c.esi + 0x8u);  // 000BA53A mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000BA53D mov esi, [esi+0x0C]
        W32(c.esp + 0x6Cu, c.esi);  // 000BA540 mov [esp+0x6C], esi
        c.xmm[1] = c.xmm[0];  // 000BA544 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BA547 shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x68u, c.edi);  // 000BA54B mov [esp+0x68], edi
        c.xmm[2] = M128(c.esp + 0x60u);  // 000BA54F movaps xmm2, [esp+0x60]
        MulPs(c.xmm[2], c.xmm[1]);  // 000BA554 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 000BA557 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 000BA55A shufps xmm1, xmm0, 0x55
        W32(c.esp + 0x10u, c.ecx);  // 000BA55E mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0x84u);  // 000BA562 mov ecx, [esp+0x84]
        MulPs(c.xmm[3], c.xmm[1]);  // 000BA569 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 000BA56C movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000BA56F shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x20u);  // 000BA573 movaps xmm0, [esp+0x20]
        W32(c.esp + 0x14u, c.ecx);  // 000BA578 mov [esp+0x14], ecx
        c.ecx = R32(c.esp + 0x88u);  // 000BA57C mov ecx, [esp+0x88]
        c.esi = c.edx;  // 000BA583 mov esi, edx
        c.edi = R32(c.esi);  // 000BA585 mov edi, [esi]
        W32(c.esp + 0x20u, c.edi);  // 000BA587 mov [esp+0x20], edi
        c.edi = R32(c.esi + 0x4u);  // 000BA58B mov edi, [esi+0x04]
        W32(c.esp + 0x18u, c.ecx);  // 000BA58E mov [esp+0x18], ecx
        c.ecx = R32(c.esp + 0x8Cu);  // 000BA592 mov ecx, [esp+0x8C]
        W32(c.esp + 0x24u, c.edi);  // 000BA599 mov [esp+0x24], edi
        c.edi = R32(c.esi + 0x8u);  // 000BA59D mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 000BA5A0 mov esi, [esi+0x0C]
        W32(c.esp + 0x1Cu, c.ecx);  // 000BA5A3 mov [esp+0x1C], ecx
        MulPs(c.xmm[0], c.xmm[1]);  // 000BA5A7 mulps xmm0, xmm1
        c.ecx = c.ebx + 0xACu;  // 000BA5AA lea ecx, [ebx+0xAC]
        AddPs(c.xmm[0], c.xmm[3]);  // 000BA5B0 addps xmm0, xmm3
        AddPs(c.xmm[0], c.xmm[2]);  // 000BA5B3 addps xmm0, xmm2
        Push(c, c.ecx);  // 000BA5B6 push ecx
        M128(c.esp + 0x44u) = c.xmm[0];  // 000BA5B7 movaps [esp+0x44], xmm0
        W32(c.esp + 0x2Cu, c.edi);  // 000BA5BC mov [esp+0x2C], edi
        W32(c.esp + 0x30u, c.esi);  // 000BA5C0 mov [esp+0x30], esi
        c.ecx = c.esp + 0xA4u;  // 000BA5C4 lea ecx, [esp+0xA4]
        c.edi = R32(c.ebp + 0x8u);  // 000BA5CB mov edi, [ebp+0x08]
        Push(c, c.ecx);  // 000BA5CE push ecx
        c.ecx = c.esp + 0x28u;  // 000BA5CF lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 000BA5D3 push ecx
        Push(c, c.edx);  // 000BA5D4 push edx
        c.edx = c.esp + 0x20u;  // 000BA5D5 lea edx, [esp+0x20]
        Push(c, c.edx);  // 000BA5D9 push edx
        Push(c, c.eax);  // 000BA5DA push eax
        c.ecx = c.edi;  // 000BA5DB mov ecx, edi
        CallAt(c, 0x0002AE40, 0x000BA5E2);  // 000BA5DD call 0x0002AE40
        x87_push(c, double(F(0x83EB20u)));  // 000BA5E2 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.ebp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA5E8 fdiv [ebp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 000BA5EB movss xmm1, dword ptr [esp+0x3C]
        c.xmm[0] = X86Xmm{};  // 000BA5F1 xorps xmm0, xmm0
        c.esi = c.eax;  // 000BA5F4 mov esi, eax
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000BA5F6 subss xmm0, xmm1
        c.ecx = c.esi;  // 000BA5FA mov ecx, esi
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 000BA5FC movss [esp+0x7C], xmm0
        W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 000BA602 movss [esi+0x60], xmm0
        W32(c.esi + 0x64u, c.xmm[1].u[0]);  // 000BA607 movss [esi+0x64], xmm1
        FstpF(c, c.esp + 0x5Cu);  // 000BA60C fstp [esp+0x5C]
        CallAt(c, 0x000BCC60, 0x000BA615);  // 000BA610 call 0x000BCC60
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA615 fmul [esp+0x5C]
        c.xmm[0] = X86Xmm{};  // 000BA619 xorps xmm0, xmm0
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000BA61C movss [esi+0x7C], xmm0
        W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000BA621 movss [esi+0x80], xmm0
        { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA629 fmul [0x0083EB34]
        c.xmm[0] = M128(c.esp + 0x40u);  // 000BA62F movaps xmm0, [esp+0x40]
        c.eax = R32(c.esp + 0x78u);  // 000BA634 mov eax, [esp+0x78]
        c.eax = c.eax + 0x10u;  // 000BA638 add eax, 0x10
        { uint32_t ea = (uint32_t)(c.esi + 0x78u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BA63B fst [esi+0x78]
        c.xmm[1] = M128(c.esp + 0xA0u);  // 000BA63E movaps xmm1, [esp+0xA0]
        MulPs(c.xmm[0], c.xmm[1]);  // 000BA646 mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000BA649 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BA64C shufps xmm1, xmm0, 0xAA
        c.xmm[2] = c.xmm[0];  // 000BA650 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000BA653 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000BA657 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000BA65B addss xmm0, xmm1
        c.xmm[1] = M128(0x7CD890u);  // 000BA65F movaps xmm1, [0x007CD890]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000BA666 xorps xmm1, xmm0
        M128(c.esp + 0x60u) = c.xmm[1];  // 000BA669 movaps [esp+0x60], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA66E fadd [esp+0x60]
        FstpF(c, c.esi + 0x78u);  // 000BA672 fstp [esi+0x78]
        c.ecx = R32(c.eax);  // 000BA675 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000BA677 mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 000BA67A mov [esp+0x20], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000BA67E mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.edx);  // 000BA681 mov [esp+0x24], edx
        c.edx = R32(c.eax + 0xCu);  // 000BA685 mov edx, [eax+0x0C]
        c.eax = R32(c.esp + 0xA0u);  // 000BA688 mov eax, [esp+0xA0]
        W32(c.esp + 0x10u, c.eax);  // 000BA68F mov [esp+0x10], eax
        c.eax = R32(c.esp + 0xACu);  // 000BA693 mov eax, [esp+0xAC]
        W32(c.esp + 0x28u, c.ecx);  // 000BA69A mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0xA4u);  // 000BA69E mov ecx, [esp+0xA4]
        W32(c.esp + 0x2Cu, c.edx);  // 000BA6A5 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0xA8u);  // 000BA6A9 mov edx, [esp+0xA8]
        W32(c.esp + 0x1Cu, c.eax);  // 000BA6B0 mov [esp+0x1C], eax
        W32(c.esp + 0x14u, c.ecx);  // 000BA6B4 mov [esp+0x14], ecx
        c.eax = c.ebx + 0xB4u;  // 000BA6B8 lea eax, [ebx+0xB4]
        Push(c, c.eax);  // 000BA6BE push eax
        c.eax = R32(c.ebx + 0x4u);  // 000BA6BF mov eax, [ebx+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 000BA6C2 mov [esp+0x1C], edx
        c.ecx = c.esp + 0xB4u;  // 000BA6C6 lea ecx, [esp+0xB4]
        Push(c, c.ecx);  // 000BA6CD push ecx
        c.edx = c.esp + 0x28u;  // 000BA6CE lea edx, [esp+0x28]
        Push(c, c.edx);  // 000BA6D2 push edx
        c.edx = R32(c.ebx);  // 000BA6D3 mov edx, [ebx]
        Push(c, c.eax);  // 000BA6D5 push eax
        c.ecx = c.esp + 0x20u;  // 000BA6D6 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000BA6DA push ecx
        Push(c, c.edx);  // 000BA6DB push edx
        c.ecx = c.edi;  // 000BA6DC mov ecx, edi
        CallAt(c, 0x0002AE40, 0x000BA6E3);  // 000BA6DE call 0x0002AE40
        LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 000BA6E3 movss xmm0, dword ptr [esp+0x7C]
        c.esi = c.eax;  // 000BA6E9 mov esi, eax
        W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 000BA6EB movss [esi+0x60], xmm0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000BA6F0 movss xmm0, dword ptr [esp+0x3C]
        c.ecx = c.esi;  // 000BA6F6 mov ecx, esi
        W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 000BA6F8 movss [esi+0x64], xmm0
        CallAt(c, 0x000BCC60, 0x000BA702);  // 000BA6FD call 0x000BCC60
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA702 fmul [esp+0x5C]
        c.xmm[0] = X86Xmm{};  // 000BA706 xorps xmm0, xmm0
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000BA709 movss [esi+0x7C], xmm0
        W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000BA70E movss [esi+0x80], xmm0
        { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA716 fmul [0x0083EB34]
        c.xmm[0] = M128(c.esp + 0x40u);  // 000BA71C movaps xmm0, [esp+0x40]
        c.eax = R32(c.esp + 0x78u);  // 000BA721 mov eax, [esp+0x78]
        c.eax = c.eax + 0x20u;  // 000BA725 add eax, 0x20
        { uint32_t ea = (uint32_t)(c.esi + 0x78u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BA728 fst [esi+0x78]
        c.xmm[1] = M128(c.esp + 0xB0u);  // 000BA72B movaps xmm1, [esp+0xB0]
        MulPs(c.xmm[0], c.xmm[1]);  // 000BA733 mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000BA736 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BA739 shufps xmm1, xmm0, 0xAA
        c.xmm[2] = c.xmm[0];  // 000BA73D movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000BA740 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000BA744 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000BA748 addss xmm0, xmm1
        c.xmm[1] = M128(0x7CD890u);  // 000BA74C movaps xmm1, [0x007CD890]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000BA753 xorps xmm1, xmm0
        M128(c.esp + 0x60u) = c.xmm[1];  // 000BA756 movaps [esp+0x60], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA75B fadd [esp+0x60]
        FstpF(c, c.esi + 0x78u);  // 000BA75F fstp [esi+0x78]
        c.ecx = R32(c.eax);  // 000BA762 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000BA764 mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 000BA767 mov [esp+0x20], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000BA76B mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.edx);  // 000BA76E mov [esp+0x24], edx
        c.edx = R32(c.eax + 0xCu);  // 000BA772 mov edx, [eax+0x0C]
        c.eax = R32(c.esp + 0xB0u);  // 000BA775 mov eax, [esp+0xB0]
        W32(c.esp + 0x10u, c.eax);  // 000BA77C mov [esp+0x10], eax
        c.eax = R32(c.esp + 0xBCu);  // 000BA780 mov eax, [esp+0xBC]
        W32(c.esp + 0x28u, c.ecx);  // 000BA787 mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0xB4u);  // 000BA78B mov ecx, [esp+0xB4]
        W32(c.esp + 0x2Cu, c.edx);  // 000BA792 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0xB8u);  // 000BA796 mov edx, [esp+0xB8]
        W32(c.esp + 0x1Cu, c.eax);  // 000BA79D mov [esp+0x1C], eax
        W32(c.esp + 0x14u, c.ecx);  // 000BA7A1 mov [esp+0x14], ecx
        c.eax = c.ebx + 0xBCu;  // 000BA7A5 lea eax, [ebx+0xBC]
        Push(c, c.eax);  // 000BA7AB push eax
        c.eax = R32(c.ebx + 0x4u);  // 000BA7AC mov eax, [ebx+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 000BA7AF mov [esp+0x1C], edx
        c.ecx = c.esp + 0x94u;  // 000BA7B3 lea ecx, [esp+0x94]
        Push(c, c.ecx);  // 000BA7BA push ecx
        c.edx = c.esp + 0x28u;  // 000BA7BB lea edx, [esp+0x28]
        Push(c, c.edx);  // 000BA7BF push edx
        c.edx = R32(c.ebx);  // 000BA7C0 mov edx, [ebx]
        Push(c, c.eax);  // 000BA7C2 push eax
        c.ecx = c.esp + 0x20u;  // 000BA7C3 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 000BA7C7 push ecx
        Push(c, c.edx);  // 000BA7C8 push edx
        c.ecx = c.edi;  // 000BA7C9 mov ecx, edi
        CallAt(c, 0x0002AE40, 0x000BA7D0);  // 000BA7CB call 0x0002AE40
        LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 000BA7D0 movss xmm0, dword ptr [esp+0x7C]
        c.esi = c.eax;  // 000BA7D6 mov esi, eax
        W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 000BA7D8 movss [esi+0x60], xmm0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000BA7DD movss xmm0, dword ptr [esp+0x3C]
        c.ecx = c.esi;  // 000BA7E3 mov ecx, esi
        W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 000BA7E5 movss [esi+0x64], xmm0
        CallAt(c, 0x000BCC60, 0x000BA7EF);  // 000BA7EA call 0x000BCC60
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA7EF fmul [esp+0x5C]
        c.xmm[0] = X86Xmm{};  // 000BA7F3 xorps xmm0, xmm0
        W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000BA7F6 movss [esi+0x7C], xmm0
        { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BA7FB fmul [0x0083EB34]
        W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000BA801 movss [esi+0x80], xmm0
        c.xmm[0] = M128(c.esp + 0x40u);  // 000BA809 movaps xmm0, [esp+0x40]
        { uint32_t ea = (uint32_t)(c.esi + 0x78u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BA80E fst [esi+0x78]
        c.xmm[1] = M128(c.esp + 0x90u);  // 000BA811 movaps xmm1, [esp+0x90]
        MulPs(c.xmm[0], c.xmm[1]);  // 000BA819 mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000BA81C movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BA81F shufps xmm1, xmm0, 0xAA
        c.xmm[2] = c.xmm[0];  // 000BA823 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000BA826 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000BA82A addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000BA82E addss xmm0, xmm1
        c.xmm[1] = M128(0x7CD890u);  // 000BA832 movaps xmm1, [0x007CD890]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000BA839 xorps xmm1, xmm0
        M128(c.esp + 0x40u) = c.xmm[1];  // 000BA83C movaps [esp+0x40], xmm1
        x87_push(c, double(F(c.esp + 0x40u)));  // 000BA841 fld [esp+0x40]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 000BA845 fadd st0, st1
        FstpF(c, c.esi + 0x78u);  // 000BA847 fstp [esi+0x78]
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000BA84A fstp st0
    }
    c.edi = Pop(c);  // 000BA84C pop edi
    c.esi = Pop(c);  // 000BA84D pop esi
    c.ebx = Pop(c);  // 000BA84E pop ebx
    c.esp = c.ebp;  // 000BA84F mov esp, ebp
    c.ebp = Pop(c);  // 000BA851 pop ebp
    return Ret(c, 0x8);  // 000BA852 ret 0x08
}

// PhysBodies_LaunchTowardTarget (000BAD60): (the bodies, their count, a target point, where to write the squared distance) a set of bodies thrown at a target: the launch speed that takes their centre of mass (PhysBodies_GetCenterOfMass) to the target under gravity found by up to 100 Newton steps, and the change of velocity added to every body (+0x110) by its mass
void PhysBodies_LaunchTowardTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000BAD60 push ebp
    c.ebp = c.esp;  // 000BAD61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BAD63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 000BAD66 sub esp, 0xC4
    Push(c, c.ebx);  // 000BAD6C push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 000BAD6D mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 000BAD70 push esi
    Push(c, c.edi);  // 000BAD71 push edi
    c.edi = R32(c.ebp + 0x8u);  // 000BAD72 mov edi, [ebp+0x08]
    c.eax = c.esp + 0x48u;  // 000BAD75 lea eax, [esp+0x48]
    Push(c, c.eax);  // 000BAD79 push eax
    c.ecx = c.esp + 0x84u;  // 000BAD7A lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 000BAD81 push ecx
    c.edx = c.esp + 0x18u;  // 000BAD82 lea edx, [esp+0x18]
    Push(c, c.edx);  // 000BAD86 push edx
    Push(c, c.ebx);  // 000BAD87 push ebx
    Push(c, c.edi);  // 000BAD88 push edi
    CallAt(c, 0x000BAB40, 0x000BAD8E);  // 000BAD89 call 0x000BAB40
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 000BAD8E movss xmm0, dword ptr [esp+0x5C]
    c.eax = R32(c.ebp + 0x10u);  // 000BAD94 mov eax, [ebp+0x10]
    c.xmm[2] = M128(c.eax);  // 000BAD97 movaps xmm2, [eax]
    c.ecx = R32(c.ebp + 0x14u);  // 000BAD9A mov ecx, [ebp+0x14]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BAD9D shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000BADA1 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000BADA4 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x94u);  // 000BADA8 movaps xmm0, [esp+0x94]
    DivPs(c.xmm[0], c.xmm[1]);  // 000BADB0 divps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x24u);  // 000BADB3 movaps xmm1, [esp+0x24]
    SubPs(c.xmm[2], c.xmm[1]);  // 000BADB8 subps xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 000BADBB movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[2]);  // 000BADBE mulps xmm1, xmm2
    c.xmm[4] = c.xmm[1];  // 000BADC1 movaps xmm4, xmm1
    c.xmm[3] = c.xmm[1];  // 000BADC4 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000BADC7 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 000BADCB shufps xmm4, xmm1, 0x55
    c.xmm[5] = c.xmm[1];  // 000BADCF movaps xmm5, xmm1
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000BADD2 addss xmm5, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000BADD6 addss xmm5, xmm3
    M128(c.esp + 0x44u) = c.xmm[5];  // 000BADDA movaps [esp+0x44], xmm5
    LoadSS(c, 3, R32(c.esp + 0x44u));  // 000BADDF movss xmm3, dword ptr [esp+0x44]
    W32(c.ecx, c.xmm[3].u[0]);  // 000BADE5 movss [ecx], xmm3
    c.xmm[3] = c.xmm[1];  // 000BADE9 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000BADEC shufps xmm3, xmm1, 0x55
    c.xmm[1] = c.xmm[2];  // 000BADF0 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000BADF3 mulss xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 000BADF7 addps xmm1, xmm3
    M128(c.esp + 0x44u) = c.xmm[1];  // 000BADFA movaps [esp+0x44], xmm1
    x87_push(c, double(F(c.esp + 0x44u)));  // 000BADFF fld [esp+0x44]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BAE03 fsqrt
    c.esp = c.esp + 0x14u;  // 000BAE05 add esp, 0x14
    M128(c.esp + 0x80u) = c.xmm[0];  // 000BAE08 movaps [esp+0x80], xmm0
    M128(c.esp + 0x10u) = c.xmm[2];  // 000BAE10 movaps [esp+0x10], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BAE15 fst [esp+0x0C]
    x87_push(c, double(F(0x83EB94u)));  // 000BAE19 fld [0x0083EB94]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000BAE1F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000BAE21 fstp st0
    if (da > db) goto loc_000BB26B;  // 000BAE23 jnbe 0x000BB26B
    c.edx = R32(c.edi);  // 000BAE29 mov edx, [edi]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 000BAE2B movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 4, R32(c.edx + 0x134u));  // 000BAE31 movss xmm4, dword ptr [edx+0x134]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x7CDDB4u));  // 000BAE39 mulss xmm4, [0x007CDDB4]
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 000BAE41 movss xmm5, dword ptr [esp+0x18]
    LoadSS(c, 6, R32(c.esp + 0x14u));  // 000BAE47 movss xmm6, dword ptr [esp+0x14]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000BAE4D mulss xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EB24u));  // 000BAE51 mulss xmm4, [0x0083EB24]
    c.xmm[5].f[0] = c.xmm[5].f[0] / c.xmm[1].f[0];  // 000BAE59 divss xmm5, xmm1
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000BAE5D movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000BAE61 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[1];  // 000BAE65 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000BAE68 shufps xmm2, xmm1, 0x00
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000BAE6C movss xmm1, dword ptr [esp+0x10]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 000BAE72 movss [esp+0x5C], xmm1
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 000BAE78 movss [esp+0x50], xmm1
    c.xmm[3] = c.xmm[2];  // 000BAE7E movaps xmm3, xmm2
    c.xmm[2] = X86Xmm{};  // 000BAE81 xorps xmm2, xmm2
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 000BAE84 movss [esp+0x58], xmm2
    W32(c.esp + 0x54u, c.xmm[6].u[0]);  // 000BAE8A movss [esp+0x54], xmm6
    c.xmm[1] = M128(c.esp + 0x50u);  // 000BAE90 movaps xmm1, [esp+0x50]
    DivPs(c.xmm[1], c.xmm[3]);  // 000BAE95 divps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[1]);  // 000BAE98 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000BAE9B movaps xmm3, xmm0
    M128(c.esp + 0xC0u) = c.xmm[1];  // 000BAE9E movaps [esp+0xC0], xmm1
    c.xmm[1] = c.xmm[0];  // 000BAEA6 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BAEA9 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000BAEAD shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000BAEB1 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000BAEB5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 000BAEB9 movss xmm1, dword ptr [esp+0x88]
    M128(c.esp + 0x10u) = c.xmm[0];  // 000BAEC2 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000BAEC7 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000BAECD movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000BAED3 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000BAED9 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x83EB90u));  // 000BAEDF movss xmm1, dword ptr [0x0083EB90]
    c.xmm[0] = c.xmm[4];  // 000BAEE7 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC5Cu));  // 000BAEEA mulss xmm0, [0x0083EC5C]
    c.ecx = 0u;  // 000BAEF2 xor ecx, ecx
    W32(c.esp + 0x4Cu, c.xmm[5].u[0]);  // 000BAEF4 movss [esp+0x4C], xmm5
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 000BAEFA movss [esp+0x34], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 000BAF00 movss [esp+0x2C], xmm1
    c.eax = 0u;  // 000BAF06 xor eax, eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000BAF08 movss [esp+0x6C], xmm0
    goto loc_000BAF16;  // 000BAF0E jmp 0x000BAF16
loc_000BAF10:
    LoadSS(c, 5, R32(c.esp + 0x4Cu));  // 000BAF10 movss xmm5, dword ptr [esp+0x4C]
loc_000BAF16:
    LoadSS(c, 6, R32(0x83EB20u));  // 000BAF16 movss xmm6, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[1];  // 000BAF1E movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000BAF21 mulss xmm0, xmm5
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 000BAF25 movss [esp+0x5C], xmm1
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 000BAF2B movss [esp+0x50], xmm1
    c.xmm[3] = c.xmm[4];  // 000BAF31 movaps xmm3, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[1].f[0];  // 000BAF34 divss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000BAF38 subss xmm0, xmm3
    c.xmm[3] = c.xmm[1];  // 000BAF3C movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000BAF3F mulss xmm3, xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 000BAF43 movss [esp+0x58], xmm0
    W32(c.esp + 0x7Cu, c.xmm[6].u[0]);  // 000BAF49 movss [esp+0x7C], xmm6
    W32(c.esp + 0x70u, c.xmm[6].u[0]);  // 000BAF4F movss [esp+0x70], xmm6
    c.xmm[6] = M128(c.esp + 0x30u);  // 000BAF55 movaps xmm6, [esp+0x30]
    c.xmm[7] = c.xmm[4];  // 000BAF5A movaps xmm7, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] / c.xmm[3].f[0];  // 000BAF5D divss xmm7, xmm3
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 000BAF61 addss xmm7, xmm5
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 000BAF65 movss [esp+0x54], xmm2
    c.xmm[0] = M128(c.esp + 0x50u);  // 000BAF6B movaps xmm0, [esp+0x50]
    SubPs(c.xmm[0], c.xmm[6]);  // 000BAF70 subps xmm0, xmm6
    c.xmm[6] = c.xmm[0];  // 000BAF73 movaps xmm6, xmm0
    W32(c.esp + 0x78u, c.xmm[7].u[0]);  // 000BAF76 movss [esp+0x78], xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000BAF7C mulss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 000BAF80 movss xmm1, dword ptr [esp+0x6C]
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 000BAF86 movss [esp+0x74], xmm2
    c.xmm[5] = M128(c.esp + 0x70u);  // 000BAF8C movaps xmm5, [esp+0x70]
    c.xmm[0] = c.xmm[5];  // 000BAF91 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[6]);  // 000BAF94 mulps xmm0, xmm6
    c.xmm[7] = c.xmm[0];  // 000BAF97 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000BAF9A shufps xmm7, xmm0, 0x55
    M128(c.esp + 0xB0u) = c.xmm[6];  // 000BAF9E movaps [esp+0xB0], xmm6
    c.xmm[6] = c.xmm[0];  // 000BAFA6 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000BAFA9 shufps xmm6, xmm0, 0xAA
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 000BAFAD divss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000BAFB1 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000BAFB5 addss xmm0, xmm6
    M128(c.esp + 0x90u) = c.xmm[0];  // 000BAFB9 movaps [esp+0x90], xmm0
    x87_push(c, double(F(c.esp + 0x90u)));  // 000BAFC1 fld [esp+0x90]
    c.xmm[0] = c.xmm[5];  // 000BAFC8 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[5]);  // 000BAFCB mulps xmm0, xmm5
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000BAFCE movss [esp+0x18], xmm1
    c.xmm[3] = c.xmm[0];  // 000BAFD4 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000BAFD7 shufps xmm3, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 000BAFDB movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000BAFDE shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000BAFE2 addss xmm0, xmm5
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000BAFE6 movss [esp+0x1C], xmm2
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000BAFEC movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 000BAFF2 movss [esp+0x10], xmm2
    c.xmm[1] = M128(c.esp + 0x10u);  // 000BAFF8 movaps xmm1, [esp+0x10]
    MulPs(c.xmm[1], M128(c.esp + 0xB0u));  // 000BAFFD mulps xmm1, [esp+0xB0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000BB005 addss xmm0, xmm3
    c.xmm[3] = c.xmm[1];  // 000BB009 movaps xmm3, xmm1
    c.xmm[5] = c.xmm[1];  // 000BB00C movaps xmm5, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000BB00F shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 000BB013 shufps xmm5, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000BB017 addss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000BB01B addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BB01F addss xmm1, xmm0
    M128(c.esp + 0xA0u) = c.xmm[1];  // 000BB023 movaps [esp+0xA0], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB02B fdiv [esp+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB032 fsubr [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BB036 fst [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB03A fsub [esp+0x2C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BB03E fabs
    x87_push(c, double(F(0x83EB94u)));  // 000BB040 fld [0x0083EB94]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000BB046 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000BB048 fstp st0
    if (da > db) {  // 000BB04A jbe 0x000BB051
        c.eax = 0x1u;  // 000BB04C mov eax, 0x01
    }
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 000BB051 movss xmm1, dword ptr [esp+0x0C]
    c.ecx = c.ecx + 1u;  // 000BB057 inc ecx
    ua = c.ecx; ub = 0x64u;
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 000BB05B movss [esp+0x2C], xmm1
    if (int32_t(ua) <= int32_t(ub)) {  // 000BB061 jnle 0x000BB06B
        if (c.eax == 0) goto loc_000BAF10;  // 000BB065 jz 0x000BAF10
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 000BB06B fld [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BB06F fabs
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BB071 fst [esp+0x0C]
    x87_push(c, double(F(0x83EB20u)));  // 000BB075 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000BB07B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000BB07D fstp st0
    if (!(da > db)) goto loc_000BB0AC;  // 000BB07F jbe 0x000BB0AC
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000BB081 movss xmm0, dword ptr [esp+0x0C]
    if (!(c.xmm[0].f[0] > F(0x83EB4Cu))) goto loc_000BB0AC;  // 000BB08E jbe 0x000BB0AC
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(0x83EB20u));  // 000BB093 movss xmm0, dword ptr [0x0083EB20]
    if (fa >= fb) {  // 000BB09B jb 0x000BB0A2
        c.xmm[1] = c.xmm[0];  // 000BB09D movaps xmm1, xmm0
        goto loc_000BB0B4;  // 000BB0A0 jmp 0x000BB0B4
    }
    LoadSS(c, 1, R32(0x83EB34u));  // 000BB0A2 movss xmm1, dword ptr [0x0083EB34]
    goto loc_000BB0B4;  // 000BB0AA jmp 0x000BB0B4
loc_000BB0AC:
    LoadSS(c, 0, R32(0x83EB20u));  // 000BB0AC movss xmm0, dword ptr [0x0083EB20]
loc_000BB0B4:
    c.xmm[3] = c.xmm[1];  // 000BB0B4 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x4Cu));  // 000BB0B7 mulss xmm3, [esp+0x4C]
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[1].f[0];  // 000BB0BD divss xmm4, xmm1
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000BB0C1 movss xmm1, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000BB0C5 subss xmm3, xmm4
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000BB0C9 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[1], M128(c.esp + 0xC0u));  // 000BB0CD mulps xmm1, [esp+0xC0]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000BB0D5 movss [esp+0x1C], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 000BB0DB movss [esp+0x18], xmm3
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000BB0E1 movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 000BB0E7 movss [esp+0x10], xmm2
    c.xmm[3] = M128(c.esp + 0x10u);  // 000BB0ED movaps xmm3, [esp+0x10]
    c.esi = 0u;  // 000BB0F2 xor esi, esi
    ua = c.ebx; ub = 0x4u;
    AddPs(c.xmm[1], c.xmm[3]);  // 000BB0F7 addps xmm1, xmm3
    if (int32_t(ua) < int32_t(ub)) goto loc_000BB1AA;  // 000BB0FA jl 0x000BB1AA
    c.ecx = c.ebx - 0x4u;  // 000BB100 lea ecx, [ebx-0x04]
    c.ecx = c.ecx >> 2u;  // 000BB103 shr ecx, 0x02
    c.ecx = c.ecx + 1u;  // 000BB106 inc ecx
    c.eax = c.edi + 0x8u;  // 000BB107 lea eax, [edi+0x08]
    c.esi = c.ecx * 4;  // 000BB10A lea esi, [ecx*4]
loc_000BB111:
    c.edx = R32(c.eax - 0x8u);  // 000BB111 mov edx, [eax-0x08]
    if (c.edx != 0) {  // 000BB116 jz 0x000BB135
        LoadSS(c, 3, R32(c.edx + 0x130u));  // 000BB118 movss xmm3, dword ptr [edx+0x130]
        c.xmm[4] = c.xmm[3];  // 000BB120 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000BB123 mulss xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 000BB127 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 000BB12A divss xmm3, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000BB12E addss xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 000BB132 movaps xmm2, xmm3
    }
    c.edx = R32(c.eax - 0x4u);  // 000BB135 mov edx, [eax-0x04]
    if (c.edx != 0) {  // 000BB13A jz 0x000BB159
        LoadSS(c, 3, R32(c.edx + 0x130u));  // 000BB13C movss xmm3, dword ptr [edx+0x130]
        c.xmm[4] = c.xmm[3];  // 000BB144 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000BB147 mulss xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 000BB14B movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 000BB14E divss xmm3, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000BB152 addss xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 000BB156 movaps xmm2, xmm3
    }
    c.edx = R32(c.eax);  // 000BB159 mov edx, [eax]
    if (c.edx != 0) {  // 000BB15D jz 0x000BB17C
        LoadSS(c, 3, R32(c.edx + 0x130u));  // 000BB15F movss xmm3, dword ptr [edx+0x130]
        c.xmm[4] = c.xmm[3];  // 000BB167 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000BB16A mulss xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 000BB16E movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 000BB171 divss xmm3, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000BB175 addss xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 000BB179 movaps xmm2, xmm3
    }
    c.edx = R32(c.eax + 0x4u);  // 000BB17C mov edx, [eax+0x04]
    if (c.edx != 0) {  // 000BB181 jz 0x000BB1A0
        LoadSS(c, 3, R32(c.edx + 0x130u));  // 000BB183 movss xmm3, dword ptr [edx+0x130]
        c.xmm[4] = c.xmm[3];  // 000BB18B movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000BB18E mulss xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 000BB192 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 000BB195 divss xmm3, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000BB199 addss xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 000BB19D movaps xmm2, xmm3
    }
    c.eax = c.eax + 0x10u;  // 000BB1A0 add eax, 0x10
    c.ecx = c.ecx - 1u;  // 000BB1A3 dec ecx
    if (c.ecx != 0) goto loc_000BB111;  // 000BB1A4 jnz 0x000BB111
loc_000BB1AA:
    if (int32_t(c.esi) >= int32_t(c.ebx)) goto loc_000BB1D9;  // 000BB1AC jnl 0x000BB1D9
    // 000BB1AE mov edi, edi (filler)
loc_000BB1B0:
    c.eax = R32(c.edi + c.esi * 4);  // 000BB1B0 mov eax, [edi+esi*4]
    if (c.eax != 0) {  // 000BB1B5 jz 0x000BB1D4
        LoadSS(c, 3, R32(c.eax + 0x130u));  // 000BB1B7 movss xmm3, dword ptr [eax+0x130]
        c.xmm[4] = c.xmm[3];  // 000BB1BF movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000BB1C2 mulss xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 000BB1C6 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 000BB1C9 divss xmm3, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000BB1CD addss xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 000BB1D1 movaps xmm2, xmm3
    }
    c.esi = c.esi + 1u;  // 000BB1D4 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_000BB1B0;  // 000BB1D7 jl 0x000BB1B0
loc_000BB1D9:
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 000BB1D9 movss xmm0, dword ptr [esp+0x48]
    SubPs(c.xmm[1], M128(c.esp + 0x80u));  // 000BB1DF subps xmm1, [esp+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000BB1E7 divss xmm0, xmm2
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000BB1EB movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BB1EF shufps xmm0, xmm0, 0x00
    c.ecx = 0u;  // 000BB1F3 xor ecx, ecx
    ua = c.ebx;
    MulPs(c.xmm[0], c.xmm[1]);  // 000BB1F7 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000BB1FA movaps xmm2, xmm0
    if (int32_t(ua) <= 0) goto loc_000BB26B;  // 000BB1FD jle 0x000BB26B
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 000BB1FF movss xmm1, dword ptr [esp+0x3C]
loc_000BB205:
    c.eax = R32(c.edi + c.ecx * 4);  // 000BB205 mov eax, [edi+ecx*4]
    if (c.eax != 0) {  // 000BB20A jz 0x000BB266
        LoadSS(c, 0, R32(c.eax + 0x130u));  // 000BB20C movss xmm0, dword ptr [eax+0x130]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 000BB214 mulss xmm0, xmm0
        c.edx = c.esp + 0x30u;  // 000BB218 lea edx, [esp+0x30]
        c.eax = c.eax + 0x110u;  // 000BB21C add eax, 0x110
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BB221 shufps xmm0, xmm0, 0x00
        c.xmm[3] = c.xmm[0];  // 000BB225 movaps xmm3, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000BB228 shufps xmm3, xmm0, 0x00
        c.xmm[0] = c.xmm[2];  // 000BB22C movaps xmm0, xmm2
        DivPs(c.xmm[0], c.xmm[3]);  // 000BB22F divps xmm0, xmm3
        M128(c.edx) = c.xmm[0];  // 000BB232 movups [edx], xmm0
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 000BB235 movss [esp+0x3C], xmm1
        c.xmm[0] = M128(c.edx);  // 000BB23B movups xmm0, [edx]
        c.edx = c.eax;  // 000BB23E mov edx, eax
        c.esi = R32(c.edx);  // 000BB240 mov esi, [edx]
        W32(c.esp + 0x10u, c.esi);  // 000BB242 mov [esp+0x10], esi
        c.esi = R32(c.edx + 0x4u);  // 000BB246 mov esi, [edx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 000BB249 mov [esp+0x14], esi
        c.esi = R32(c.edx + 0x8u);  // 000BB24D mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000BB250 mov edx, [edx+0x0C]
        W32(c.esp + 0x18u, c.esi);  // 000BB253 mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.edx);  // 000BB257 mov [esp+0x1C], edx
        c.xmm[3] = M128(c.esp + 0x10u);  // 000BB25B movaps xmm3, [esp+0x10]
        AddPs(c.xmm[3], c.xmm[0]);  // 000BB260 addps xmm3, xmm0
        M128(c.eax) = c.xmm[3];  // 000BB263 movaps [eax], xmm3
    }
    c.ecx = c.ecx + 1u;  // 000BB266 inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_000BB205;  // 000BB269 jl 0x000BB205
loc_000BB26B:
    c.edi = Pop(c);  // 000BB26B pop edi
    c.esi = Pop(c);  // 000BB26C pop esi
    c.ebx = Pop(c);  // 000BB26D pop ebx
    c.esp = c.ebp;  // 000BB26E mov esp, ebp
    c.ebp = Pop(c);  // 000BB270 pop ebp
    return Ret(c);  // 000BB271 ret
}

// Mat34_AngularVelocityBetween (000BB4F0): (the rotation before, the rotation after, the time step, where to write the angular velocity and the angle) the angular velocity that turns one matrix into the other in the time step: their relative matrix as a quaternion by its greatest diagonal term, then its axis and angle by a polynomial arc cosine
void Mat34_AngularVelocityBetween(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000BB4F0 push ebp
    c.ebp = c.esp;  // 000BB4F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BB4F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x118u;  // 000BB4F6 sub esp, 0x118
    c.eax = R32(c.ebp + 0x8u);  // 000BB4FC mov eax, [ebp+0x08]
    LoadSS(c, 4, R32(0x83EB20u));  // 000BB4FF movss xmm4, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 000BB507 push esi
    Push(c, c.edi);  // 000BB508 push edi
    c.xmm[0] = c.xmm[4];  // 000BB509 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ebp + 0x10u);  // 000BB50C divss xmm0, [ebp+0x10]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000BB511 movss [esp+0x4C], xmm0
    c.ecx = 0xCu;  // 000BB517 mov ecx, 0x0C
    c.esi = c.eax;  // 000BB51C mov esi, eax
    c.edi = c.esp + 0x50u;  // 000BB51E lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BB522 rep movsd
    c.xmm[3] = M128(c.esp + 0x60u);  // 000BB524 movaps xmm3, [esp+0x60]
    c.xmm[1] = M128(c.esp + 0x50u);  // 000BB529 movaps xmm1, [esp+0x50]
    c.xmm[2] = M128(c.esp + 0x70u);  // 000BB52E movaps xmm2, [esp+0x70]
    c.xmm[0] = c.xmm[1];  // 000BB533 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[3], 0x44u);  // 000BB536 shufps xmm0, xmm3, 0x44
    c.xmm[5] = c.xmm[0];  // 000BB53A movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[2], 0x08u);  // 000BB53D shufps xmm5, xmm2, 0x08
    M128(c.esp + 0x10u) = c.xmm[5];  // 000BB541 movaps [esp+0x10], xmm5
    c.ecx = R32(c.esp + 0x10u);  // 000BB546 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 000BB54A mov edx, [esp+0x14]
    W32(c.esp + 0x50u, c.ecx);  // 000BB54E mov [esp+0x50], ecx
    c.ecx = R32(c.esp + 0x18u);  // 000BB552 mov ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edx);  // 000BB556 mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000BB55A mov edx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ecx);  // 000BB55E mov [esp+0x58], ecx
    ShufPs(c.xmm[0], c.xmm[2], 0x5Du);  // 000BB562 shufps xmm0, xmm2, 0x5D
    M128(c.esp + 0x30u) = c.xmm[0];  // 000BB566 movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 000BB56B mov ecx, [esp+0x30]
    ShufPs(c.xmm[1], c.xmm[3], 0xEEu);  // 000BB56F shufps xmm1, xmm3, 0xEE
    W32(c.esp + 0x5Cu, c.edx);  // 000BB573 mov [esp+0x5C], edx
    c.edx = R32(c.esp + 0x34u);  // 000BB577 mov edx, [esp+0x34]
    W32(c.esp + 0x60u, c.ecx);  // 000BB57B mov [esp+0x60], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000BB57F mov ecx, [esp+0x38]
    ShufPs(c.xmm[1], c.xmm[2], 0xA8u);  // 000BB583 shufps xmm1, xmm2, 0xA8
    W32(c.esp + 0x64u, c.edx);  // 000BB587 mov [esp+0x64], edx
    c.edx = R32(c.esp + 0x3Cu);  // 000BB58B mov edx, [esp+0x3C]
    W32(c.esp + 0x68u, c.ecx);  // 000BB58F mov [esp+0x68], ecx
    M128(c.esp + 0x20u) = c.xmm[1];  // 000BB593 movaps [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 000BB598 mov ecx, [esp+0x20]
    W32(c.esp + 0x6Cu, c.edx);  // 000BB59C mov [esp+0x6C], edx
    c.edx = R32(c.esp + 0x24u);  // 000BB5A0 mov edx, [esp+0x24]
    W32(c.esp + 0x70u, c.ecx);  // 000BB5A4 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x28u);  // 000BB5A8 mov ecx, [esp+0x28]
    W32(c.esp + 0x74u, c.edx);  // 000BB5AC mov [esp+0x74], edx
    c.edx = R32(c.esp + 0x2Cu);  // 000BB5B0 mov edx, [esp+0x2C]
    W32(c.esp + 0x78u, c.ecx);  // 000BB5B4 mov [esp+0x78], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 000BB5B8 mov [esp+0x7C], edx
    c.edx = R32(c.ebp + 0xCu);  // 000BB5BC mov edx, [ebp+0x0C]
    c.ecx = 0xCu;  // 000BB5BF mov ecx, 0x0C
    c.esi = c.esp + 0x50u;  // 000BB5C4 lea esi, [esp+0x50]
    c.edi = c.esp + 0x80u;  // 000BB5C8 lea edi, [esp+0x80]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BB5CF rep movsd
    c.ecx = 0xCu;  // 000BB5D1 mov ecx, 0x0C
    c.esi = c.edx;  // 000BB5D6 mov esi, edx
    c.edi = c.esp + 0xF0u;  // 000BB5D8 lea edi, [esp+0xF0]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BB5DF rep movsd
    c.ecx = 0xCu;  // 000BB5E1 mov ecx, 0x0C
    c.esi = c.esp + 0x50u;  // 000BB5E6 lea esi, [esp+0x50]
    c.edi = c.esp + 0xC0u;  // 000BB5EA lea edi, [esp+0xC0]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BB5F1 rep movsd
    c.xmm[0] = M128(c.esp + 0xC0u);  // 000BB5F3 movaps xmm0, [esp+0xC0]
    c.xmm[1] = c.xmm[0];  // 000BB5FB movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BB5FE shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 000BB602 movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x110u);  // 000BB605 movaps xmm1, [esp+0x110]
    c.xmm[3] = c.xmm[1];  // 000BB60D movaps xmm3, xmm1
    MulPs(c.xmm[3], c.xmm[2]);  // 000BB610 mulps xmm3, xmm2
    c.xmm[5] = c.xmm[3];  // 000BB613 movaps xmm5, xmm3
    c.xmm[2] = c.xmm[0];  // 000BB616 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000BB619 shufps xmm2, xmm0, 0x55
    c.xmm[3] = c.xmm[2];  // 000BB61D movaps xmm3, xmm2
    c.xmm[2] = M128(c.esp + 0x100u);  // 000BB620 movaps xmm2, [esp+0x100]
    c.xmm[6] = c.xmm[2];  // 000BB628 movaps xmm6, xmm2
    MulPs(c.xmm[6], c.xmm[3]);  // 000BB62B mulps xmm6, xmm3
    c.xmm[3] = c.xmm[0];  // 000BB62E movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000BB631 shufps xmm3, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 000BB635 movaps xmm0, xmm3
    c.xmm[3] = M128(c.esp + 0xF0u);  // 000BB638 movaps xmm3, [esp+0xF0]
    c.xmm[7] = c.xmm[3];  // 000BB640 movaps xmm7, xmm3
    MulPs(c.xmm[7], c.xmm[0]);  // 000BB643 mulps xmm7, xmm0
    c.xmm[0] = M128(c.esp + 0xD0u);  // 000BB646 movaps xmm0, [esp+0xD0]
    AddPs(c.xmm[7], c.xmm[6]);  // 000BB64E addps xmm7, xmm6
    AddPs(c.xmm[7], c.xmm[5]);  // 000BB651 addps xmm7, xmm5
    c.xmm[5] = c.xmm[0];  // 000BB654 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 000BB657 shufps xmm5, xmm0, 0xAA
    M128(c.esp + 0x20u) = c.xmm[7];  // 000BB65B movaps [esp+0x20], xmm7
    c.ecx = R32(c.esp + 0x20u);  // 000BB660 mov ecx, [esp+0x20]
    W32(c.esp + 0x80u, c.ecx);  // 000BB664 mov [esp+0x80], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000BB66B mov ecx, [esp+0x24]
    W32(c.esp + 0x84u, c.ecx);  // 000BB66F mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x28u);  // 000BB676 mov ecx, [esp+0x28]
    c.xmm[6] = c.xmm[1];  // 000BB67A movaps xmm6, xmm1
    MulPs(c.xmm[6], c.xmm[5]);  // 000BB67D mulps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 000BB680 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000BB683 shufps xmm5, xmm0, 0x55
    W32(c.esp + 0x88u, c.ecx);  // 000BB687 mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000BB68E mov ecx, [esp+0x2C]
    c.xmm[7] = c.xmm[2];  // 000BB692 movaps xmm7, xmm2
    MulPs(c.xmm[7], c.xmm[5]);  // 000BB695 mulps xmm7, xmm5
    c.xmm[5] = c.xmm[0];  // 000BB698 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000BB69B shufps xmm5, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 000BB69F movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[5]);  // 000BB6A2 mulps xmm0, xmm5
    W32(c.esp + 0x8Cu, c.ecx);  // 000BB6A5 mov [esp+0x8C], ecx
    AddPs(c.xmm[0], c.xmm[7]);  // 000BB6AC addps xmm0, xmm7
    AddPs(c.xmm[0], c.xmm[6]);  // 000BB6AF addps xmm0, xmm6
    M128(c.esp + 0x10u) = c.xmm[0];  // 000BB6B2 movaps [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0xE0u);  // 000BB6B7 movaps xmm0, [esp+0xE0]
    c.ecx = R32(c.esp + 0x10u);  // 000BB6BF mov ecx, [esp+0x10]
    W32(c.esp + 0x90u, c.ecx);  // 000BB6C3 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x14u);  // 000BB6CA mov ecx, [esp+0x14]
    c.xmm[5] = c.xmm[0];  // 000BB6CE movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 000BB6D1 shufps xmm5, xmm0, 0xAA
    MulPs(c.xmm[1], c.xmm[5]);  // 000BB6D5 mulps xmm1, xmm5
    W32(c.esp + 0x94u, c.ecx);  // 000BB6D8 mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x18u);  // 000BB6DF mov ecx, [esp+0x18]
    c.xmm[5] = c.xmm[0];  // 000BB6E3 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000BB6E6 shufps xmm5, xmm0, 0x55
    MulPs(c.xmm[2], c.xmm[5]);  // 000BB6EA mulps xmm2, xmm5
    W32(c.esp + 0x98u, c.ecx);  // 000BB6ED mov [esp+0x98], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000BB6F4 mov ecx, [esp+0x1C]
    c.xmm[5] = c.xmm[0];  // 000BB6F8 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000BB6FB shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[3], c.xmm[5]);  // 000BB6FF mulps xmm3, xmm5
    W32(c.esp + 0x9Cu, c.ecx);  // 000BB702 mov [esp+0x9C], ecx
    AddPs(c.xmm[3], c.xmm[2]);  // 000BB709 addps xmm3, xmm2
    AddPs(c.xmm[3], c.xmm[1]);  // 000BB70C addps xmm3, xmm1
    M128(c.esp + 0x30u) = c.xmm[3];  // 000BB70F movaps [esp+0x30], xmm3
    c.ecx = R32(c.esp + 0x30u);  // 000BB714 mov ecx, [esp+0x30]
    W32(c.esp + 0xA0u, c.ecx);  // 000BB718 mov [esp+0xA0], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000BB71F mov ecx, [esp+0x34]
    W32(c.esp + 0xA4u, c.ecx);  // 000BB723 mov [esp+0xA4], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000BB72A mov ecx, [esp+0x38]
    W32(c.esp + 0xA8u, c.ecx);  // 000BB72E mov [esp+0xA8], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000BB735 mov ecx, [esp+0x3C]
    W32(c.esp + 0xACu, c.ecx);  // 000BB739 mov [esp+0xAC], ecx
    c.ecx = 0xCu;  // 000BB740 mov ecx, 0x0C
    c.esi = c.esp + 0x80u;  // 000BB745 lea esi, [esp+0x80]
    c.edi = c.esp + 0x50u;  // 000BB74C lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000BB750 rep movsd
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 000BB752 movss xmm1, dword ptr [esp+0x78]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 000BB758 movss xmm2, dword ptr [esp+0x64]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 000BB75E movss xmm3, dword ptr [esp+0x50]
    c.xmm[0] = c.xmm[1];  // 000BB764 movaps xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000BB767 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000BB76B addss xmm0, xmm3
    if (c.xmm[0].f[0] >= F(0x83EFB8u)) {  // 000BB776 jb 0x000BB7EB
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000BB778 addss xmm0, xmm4
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BB77C movss [esp+0x0C], xmm0
        x87_push(c, double(F(c.esp + 0xCu)));  // 000BB782 fld [esp+0x0C]
        c.xmm[2] = M128(c.esp + 0x50u);  // 000BB786 movaps xmm2, [esp+0x50]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BB78B fsqrt
        c.xmm[3] = c.xmm[2];  // 000BB78D movaps xmm3, xmm2
        ShufPs(c.xmm[3], c.xmm[2], 0x55u);  // 000BB790 shufps xmm3, xmm2, 0x55
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 000BB794 movss xmm0, xmm0
        c.xmm[4] = c.xmm[3];  // 000BB798 movaps xmm4, xmm3
        c.xmm[3] = M128(c.esp + 0x60u);  // 000BB79B movaps xmm3, [esp+0x60]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BB7A0 shufps xmm0, xmm0, 0x00
        c.xmm[5] = c.xmm[3];  // 000BB7A4 movaps xmm5, xmm3
        SubPs(c.xmm[5], c.xmm[4]);  // 000BB7A7 subps xmm5, xmm4
        ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000BB7AA shufps xmm5, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x70u);  // 000BB7AE movaps xmm0, [esp+0x70]
        c.xmm[4] = c.xmm[2];  // 000BB7B3 movaps xmm4, xmm2
        ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 000BB7B6 shufps xmm4, xmm2, 0xAA
        SubPs(c.xmm[4], c.xmm[0]);  // 000BB7BA subps xmm4, xmm0
        c.xmm[2] = c.xmm[3];  // 000BB7BD movaps xmm2, xmm3
        ShufPs(c.xmm[2], c.xmm[3], 0xAAu);  // 000BB7C0 shufps xmm2, xmm3, 0xAA
        SubPs(c.xmm[0], c.xmm[2]);  // 000BB7C4 subps xmm0, xmm2
        ShufPs(c.xmm[0], c.xmm[4], 0x01u);  // 000BB7C7 shufps xmm0, xmm4, 0x01
        ShufPs(c.xmm[0], c.xmm[5], 0x88u);  // 000BB7CB shufps xmm0, xmm5, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB7CF fdivr [0x0083EB24]
        FstpF(c, c.esp + 0xCu);  // 000BB7D5 fstp [esp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 000BB7D9 movss xmm1, dword ptr [esp+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000BB7DF shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[0], c.xmm[1]);  // 000BB7E3 mulps xmm0, xmm1
        goto loc_000BB96D;  // 000BB7E6 jmp 0x000BB96D
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 000BB7EE jbe 0x000BB875
        if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000BB8EE;  // 000BB7F7 jbe 0x000BB8EE
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 000BB7FD subss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000BB801 subss xmm2, xmm1
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 000BB805 addss xmm2, xmm4
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 000BB809 movss [esp+0x0C], xmm2
        x87_push(c, double(F(c.esp + 0xCu)));  // 000BB80F fld [esp+0x0C]
        c.xmm[4] = M128(c.esp + 0x50u);  // 000BB813 movaps xmm4, [esp+0x50]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BB818 fsqrt
        c.xmm[3] = M128(c.esp + 0x70u);  // 000BB81A movaps xmm3, [esp+0x70]
        c.xmm[0] = c.xmm[4];  // 000BB81F movaps xmm0, xmm4
        ShufPs(c.xmm[0], c.xmm[4], 0xAAu);  // 000BB822 shufps xmm0, xmm4, 0xAA
        SubPs(c.xmm[0], c.xmm[3]);  // 000BB826 subps xmm0, xmm3
        c.xmm[5] = c.xmm[0];  // 000BB829 movaps xmm5, xmm0
        c.xmm[0] = M128(c.esp + 0x60u);  // 000BB82C movaps xmm0, [esp+0x60]
        c.xmm[6] = c.xmm[0];  // 000BB831 movaps xmm6, xmm0
        ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000BB834 shufps xmm6, xmm0, 0xAA
        AddPs(c.xmm[3], c.xmm[6]);  // 000BB838 addps xmm3, xmm6
        ShufPs(c.xmm[3], c.xmm[5], 0x01u);  // 000BB83B shufps xmm3, xmm5, 0x01
        c.xmm[5] = c.xmm[4];  // 000BB83F movaps xmm5, xmm4
        c.xmm[2].u[0] = c.xmm[2].u[0];  // 000BB842 movss xmm2, xmm2
        ShufPs(c.xmm[5], c.xmm[4], 0x55u);  // 000BB846 shufps xmm5, xmm4, 0x55
        AddPs(c.xmm[0], c.xmm[5]);  // 000BB84A addps xmm0, xmm5
        ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000BB84D shufps xmm2, xmm2, 0x00
        ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 000BB851 shufps xmm0, xmm2, 0x00
        ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000BB855 shufps xmm0, xmm3, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB859 fdivr [0x0083EB24]
        FstpF(c, c.esp + 0xCu);  // 000BB85F fstp [esp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 000BB863 movss xmm1, dword ptr [esp+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000BB869 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[0], c.xmm[1]);  // 000BB86D mulps xmm0, xmm1
        goto loc_000BB96D;  // 000BB870 jmp 0x000BB96D
    }
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_000BB8EE;  // 000BB878 jbe 0x000BB8EE
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 000BB87A subss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000BB87E subss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000BB882 addss xmm3, xmm4
    c.xmm[0] = c.xmm[3];  // 000BB886 movaps xmm0, xmm3
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BB889 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 000BB88F fld [esp+0x0C]
    c.xmm[1] = M128(c.esp + 0x60u);  // 000BB893 movaps xmm1, [esp+0x60]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BB898 fsqrt
    c.xmm[4] = M128(c.esp + 0x70u);  // 000BB89A movaps xmm4, [esp+0x70]
    c.xmm[3] = c.xmm[1];  // 000BB89F movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000BB8A2 shufps xmm3, xmm1, 0xAA
    c.xmm[5] = c.xmm[4];  // 000BB8A6 movaps xmm5, xmm4
    SubPs(c.xmm[5], c.xmm[3]);  // 000BB8A9 subps xmm5, xmm3
    c.xmm[3] = c.xmm[5];  // 000BB8AC movaps xmm3, xmm5
    c.xmm[5] = M128(c.esp + 0x50u);  // 000BB8AF movaps xmm5, [esp+0x50]
    c.xmm[6] = c.xmm[5];  // 000BB8B4 movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[5], 0xAAu);  // 000BB8B7 shufps xmm6, xmm5, 0xAA
    AddPs(c.xmm[4], c.xmm[6]);  // 000BB8BB addps xmm4, xmm6
    ShufPs(c.xmm[4], c.xmm[3], 0x10u);  // 000BB8BE shufps xmm4, xmm3, 0x10
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000BB8C2 movss xmm0, xmm0
    c.xmm[3] = c.xmm[5];  // 000BB8C6 movaps xmm3, xmm5
    ShufPs(c.xmm[3], c.xmm[5], 0x55u);  // 000BB8C9 shufps xmm3, xmm5, 0x55
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BB8CD shufps xmm0, xmm0, 0x00
    AddPs(c.xmm[1], c.xmm[3]);  // 000BB8D1 addps xmm1, xmm3
    ShufPs(c.xmm[0], c.xmm[1], 0x00u);  // 000BB8D4 shufps xmm0, xmm1, 0x00
    ShufPs(c.xmm[0], c.xmm[4], 0x88u);  // 000BB8D8 shufps xmm0, xmm4, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB8DC fdivr [0x0083EB24]
    FstpF(c, c.esp + 0xCu);  // 000BB8E2 fstp [esp+0x0C]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 000BB8E6 movss xmm2, dword ptr [esp+0x0C]
    goto loc_000BB966;  // 000BB8EC jmp 0x000BB966
loc_000BB8EE:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000BB8EE subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000BB8F2 subss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000BB8F6 addss xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 000BB8FA movaps xmm0, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000BB8FD movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 000BB903 fld [esp+0x0C]
    c.xmm[3] = M128(c.esp + 0x50u);  // 000BB907 movaps xmm3, [esp+0x50]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BB90C fsqrt
    c.xmm[4] = M128(c.esp + 0x60u);  // 000BB90E movaps xmm4, [esp+0x60]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000BB913 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BB917 shufps xmm0, xmm0, 0x00
    c.xmm[5] = c.xmm[4];  // 000BB91B movaps xmm5, xmm4
    c.xmm[1] = c.xmm[3];  // 000BB91E movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[3], 0x55u);  // 000BB921 shufps xmm1, xmm3, 0x55
    SubPs(c.xmm[5], c.xmm[1]);  // 000BB925 subps xmm5, xmm1
    ShufPs(c.xmm[0], c.xmm[5], 0x00u);  // 000BB928 shufps xmm0, xmm5, 0x00
    c.xmm[1] = c.xmm[0];  // 000BB92C movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000BB92F movaps xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[4], 0xAAu);  // 000BB932 shufps xmm0, xmm4, 0xAA
    c.xmm[4] = c.xmm[0];  // 000BB936 movaps xmm4, xmm0
    c.xmm[0] = M128(c.esp + 0x70u);  // 000BB939 movaps xmm0, [esp+0x70]
    c.xmm[5] = c.xmm[0];  // 000BB93E movaps xmm5, xmm0
    AddPs(c.xmm[5], c.xmm[4]);  // 000BB941 addps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 000BB944 movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0xAAu);  // 000BB947 shufps xmm4, xmm3, 0xAA
    AddPs(c.xmm[0], c.xmm[4]);  // 000BB94B addps xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[5], 0x10u);  // 000BB94E shufps xmm0, xmm5, 0x10
    ShufPs(c.xmm[0], c.xmm[1], 0x88u);  // 000BB952 shufps xmm0, xmm1, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB956 fdivr [0x0083EB24]
    FstpF(c, c.esp + 0xCu);  // 000BB95C fstp [esp+0x0C]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 000BB960 movss xmm2, dword ptr [esp+0x0C]
loc_000BB966:
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000BB966 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000BB96A mulps xmm0, xmm2
loc_000BB96D:
    LoadSS(c, 6, R32(0x83EBA8u));  // 000BB96D movss xmm6, dword ptr [0x0083EBA8]
    M128(c.esp + 0x30u) = c.xmm[0];  // 000BB975 movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 000BB97A mov ecx, [esp+0x30]
    W32(c.esp + 0x10u, c.ecx);  // 000BB97E mov [esp+0x10], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000BB982 mov ecx, [esp+0x34]
    W32(c.esp + 0x14u, c.ecx);  // 000BB986 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000BB98A mov ecx, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 000BB98E mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000BB992 mov ecx, [esp+0x3C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000BB996 mov [esp+0x1C], ecx
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 000BB99A fld [esp+0x1C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BB99E fabs
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BB9A0 fst [esp+0x0C]
    x87_push(c, double(F(0x83EB24u)));  // 000BB9A4 fld [0x0083EB24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000BB9AA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000BB9AC fstp st0
    if (da > db) {  // 000BB9AE jbe 0x000BB9F5
        LoadSS(c, 4, R32(c.esp + 0xCu));  // 000BB9B0 movss xmm4, dword ptr [esp+0x0C]
        c.xmm[1] = c.xmm[4];  // 000BB9B6 movaps xmm1, xmm4
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000BB9B9 mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 000BB9BD movaps xmm2, xmm1
        c.xmm[3] = c.xmm[1];  // 000BB9C0 movaps xmm3, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 000BB9C3 mulss xmm2, xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000BB9C7 mulss xmm3, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE9Cu));  // 000BB9CB mulss xmm2, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000BB9D3 mulss xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE94u));  // 000BB9D7 mulss xmm1, [0x0083EE94]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE98u));  // 000BB9DF mulss xmm3, [0x0083EE98]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000BB9E7 addss xmm1, xmm3
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000BB9EB addss xmm1, xmm2
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000BB9EF addss xmm1, xmm4
        goto loc_000BBA5F;  // 000BB9F3 jmp 0x000BBA5F
    }
    x87_push(c, double(F(0x83EB20u)));  // 000BB9F5 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB9FB fsub [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BB9FF fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BBA05 fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000BBA07 fsqrt
    FstpF(c, c.esp + 0xCu);  // 000BBA09 fstp [esp+0x0C]
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 000BBA0D movss xmm4, dword ptr [esp+0x0C]
    c.xmm[5] = c.xmm[4];  // 000BBA13 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000BBA16 mulss xmm5, xmm4
    c.xmm[2] = c.xmm[5];  // 000BBA1A movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 000BBA1D mulss xmm2, xmm4
    c.xmm[3] = c.xmm[2];  // 000BBA21 movaps xmm3, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE90u));  // 000BBA24 mulss xmm2, [0x0083EE90]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 000BBA2C mulss xmm3, xmm5
    c.xmm[1] = c.xmm[3];  // 000BBA30 movaps xmm1, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83ED2Cu));  // 000BBA33 mulss xmm3, [0x0083ED2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000BBA3B mulss xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE8Cu));  // 000BBA3F mulss xmm1, [0x0083EE8C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000BBA47 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000BBA4B subss xmm1, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 000BBA4F mulss xmm4, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 000BBA53 subss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EE88u));  // 000BBA57 addss xmm1, [0x0083EE88]
loc_000BBA5F:
    c.xmm[2] = X86Xmm{};  // 000BBA5F xorps xmm2, xmm2
    if (c.xmm[2].f[0] > F(c.esp + 0x1Cu)) {  // 000BBA67 jbe 0x000BBA70
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000BBA69 subss xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 000BBA6D movaps xmm1, xmm2
    }
    LoadSS(c, 2, R32(0x83ED0Cu));  // 000BBA70 movss xmm2, dword ptr [0x0083ED0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000BBA78 subss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000BBA7C movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[0]);  // 000BBA7F mulps xmm1, xmm0
    c.xmm[3] = c.xmm[1];  // 000BBA82 movaps xmm3, xmm1
    c.xmm[4] = c.xmm[1];  // 000BBA85 movaps xmm4, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000BBA88 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 000BBA8C shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000BBA90 addss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000BBA94 addss xmm1, xmm3
    c.xmm[3] = M128(0x7CDB90u);  // 000BBA98 movaps xmm3, [0x007CDB90]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 000BBAA2 mulss xmm2, xmm6
    M128(c.esp + 0x20u) = c.xmm[1];  // 000BBAA6 movaps [esp+0x20], xmm1
    if (!((fa < fb || fa > fb))) {  // 000BBAAB jnz 0x000BBACF
        c.ecx = R32(c.esp + 0x20u);  // 000BBAAD mov ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.ecx);  // 000BBAB1 mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0x24u);  // 000BBAB5 mov ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ecx);  // 000BBAB9 mov [esp+0x14], ecx
        c.ecx = R32(c.esp + 0x28u);  // 000BBABD mov ecx, [esp+0x28]
        W32(c.esp + 0x18u, c.ecx);  // 000BBAC1 mov [esp+0x18], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 000BBAC5 mov ecx, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.ecx);  // 000BBAC9 mov [esp+0x1C], ecx
        goto loc_000BBB0D;  // 000BBACD jmp 0x000BBB0D
    }
    c.xmm[4] = M128(0x7CDB80u);  // 000BBACF movaps xmm4, [0x007CDB80]
    M128(c.esp + 0x20u) = c.xmm[1];  // 000BBAD6 movaps [esp+0x20], xmm1
    { float a = c.xmm[3].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000BBADB rsqrtss xmm3, xmm1
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 000BBADF movss [esp+0x20], xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 000BBAE5 movaps xmm3, [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000BBAEA mulss xmm1, xmm3
    c.xmm[5] = c.xmm[1];  // 000BBAEE movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000BBAF1 mulss xmm5, xmm3
    c.xmm[3] = M128(0x7CDB70u);  // 000BBAF5 movaps xmm3, [0x007CDB70]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 000BBAFC subss xmm3, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000BBB00 mulss xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000BBB04 mulss xmm3, xmm4
    M128(c.esp + 0x10u) = c.xmm[3];  // 000BBB08 movaps [esp+0x10], xmm3
loc_000BBB0D:
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 000BBB0D movss xmm3, dword ptr [esp+0x10]
    fa = c.xmm[3].f[0]; fb = F(0x83ED50u);
    c.ecx = R32(c.ebp + 0x18u);  // 000BBB1A mov ecx, [ebp+0x18]
    if (fa > fb) {  // 000BBB1D jbe 0x000BBB41
        LoadSS(c, 1, R32(0x83EB34u));  // 000BBB1F movss xmm1, dword ptr [0x0083EB34]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 000BBB27 divss xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000BBB2B mulss xmm1, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4Cu));  // 000BBB2F mulss xmm1, [esp+0x4C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000BBB35 shufps xmm1, xmm1, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 000BBB39 mulps xmm1, xmm0
        M128(c.ecx) = c.xmm[1];  // 000BBB3C movaps [ecx], xmm1
        goto loc_000BBB64;  // 000BBB3F jmp 0x000BBB64
    }
    c.esi = R32(0x7CDB90u);  // 000BBB41 mov esi, [0x007CDB90]
    W32(c.ecx, c.esi);  // 000BBB47 mov [ecx], esi
    c.esi = R32(0x7CDB94u);  // 000BBB49 mov esi, [0x007CDB94]
    W32(c.ecx + 0x4u, c.esi);  // 000BBB4F mov [ecx+0x04], esi
    c.esi = R32(0x7CDB98u);  // 000BBB52 mov esi, [0x007CDB98]
    W32(c.ecx + 0x8u, c.esi);  // 000BBB58 mov [ecx+0x08], esi
    c.esi = R32(0x7CDB9Cu);  // 000BBB5B mov esi, [0x007CDB9C]
    W32(c.ecx + 0xCu, c.esi);  // 000BBB61 mov [ecx+0x0C], esi
loc_000BBB64:
    c.xmm[0] = M128(c.eax + 0x30u);  // 000BBB64 movaps xmm0, [eax+0x30]
    c.xmm[1] = M128(c.edx + 0x30u);  // 000BBB68 movaps xmm1, [edx+0x30]
    c.edx = R32(c.ebp + 0x14u);  // 000BBB6C mov edx, [ebp+0x14]
    SubPs(c.xmm[1], c.xmm[0]);  // 000BBB6F subps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 000BBB72 movss xmm0, dword ptr [esp+0x4C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BBB78 shufps xmm0, xmm0, 0x00
    c.edi = Pop(c);  // 000BBB7C pop edi
    MulPs(c.xmm[0], c.xmm[1]);  // 000BBB7D mulps xmm0, xmm1
    M128(c.edx) = c.xmm[0];  // 000BBB80 movaps [edx], xmm0
    c.esi = Pop(c);  // 000BBB83 pop esi
    c.esp = c.ebp;  // 000BBB84 mov esp, ebp
    c.ebp = Pop(c);  // 000BBB86 pop ebp
    return Ret(c);  // 000BBB87 ret
}

// PhysContact_SolveImpulses (000BCCC0): (ecx the island, stack the least and most iterations and the error to stop at; ret 0xC) the solver's iterations over an island's lists: joint rows (+0x2CC), body corrections (+0x2D8), contact rows (+0x2E4) and friction contacts (+0x2F0), each row's impulse changed by its velocity error and held to its limits, until the greatest change is small enough
void PhysContact_SolveImpulses(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000BCCC0 push ebp
    c.ebp = c.esp;  // 000BCCC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000BCCC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 000BCCC6 sub esp, 0x74
    c.xmm[2] = X86Xmm{};  // 000BCCC9 xorps xmm2, xmm2
    LoadSS(c, 0, R32(0x83EB90u));  // 000BCCCC movss xmm0, dword ptr [0x0083EB90]
    Push(c, c.ebx);  // 000BCCD4 push ebx
    Push(c, c.esi);  // 000BCCD5 push esi
    c.eax = 0u;  // 000BCCD6 xor eax, eax
    Push(c, c.edi);  // 000BCCD8 push edi
    W32(c.esp + 0x28u, c.ecx);  // 000BCCD9 mov [esp+0x28], ecx
    W32(c.esp + 0x30u, c.eax);  // 000BCCDD mov [esp+0x30], eax
    W32(c.esp + 0x2Cu, c.eax);  // 000BCCE1 mov [esp+0x2C], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000BCCE5 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000BCCEB movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 000BCCF1 movss [esp+0x20], xmm2
    c.edi = c.ecx;  // 000BCCF7 mov edi, ecx
    goto loc_000BCCFE;  // 000BCCF9 jmp 0x000BCCFE
loc_000BCCFB:
    c.xmm[2] = X86Xmm{};  // 000BCCFB xorps xmm2, xmm2
loc_000BCCFE:
    c.eax = R32(c.esp + 0x2Cu);  // 000BCCFE mov eax, [esp+0x2C]
loc_000BCD02:
    c.ecx = R32(c.esp + 0x30u);  // 000BCD02 mov ecx, [esp+0x30]
    if (int32_t(c.ecx) <= int32_t(R32(c.ebp + 0x8u))) {  // 000BCD09 jnle 0x000BCD17
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BCD0B movss xmm0, dword ptr [esp+0x18]
        if (c.xmm[0].f[0] > F(c.ebp + 0x10u)) goto loc_000BCD20;  // 000BCD15 jnbe 0x000BCD20
    }
    if (int32_t(c.eax) >= int32_t(0x1u)) goto loc_000BD35C;  // 000BCD1A jnl 0x000BD35C
loc_000BCD20:
    c.ecx = c.ecx + 1u;  // 000BCD20 inc ecx
    c.eax = c.eax + 1u;  // 000BCD21 inc eax
    W32(c.esp + 0x30u, c.ecx);  // 000BCD22 mov [esp+0x30], ecx
    SetLow8(c.ebx, (int32_t(c.eax) > int32_t(R32(c.ebp + 0xCu))) ? 1u : 0u);  // 000BCD29 setnle bl
    ua = (c.ebx & 0xFF);
    W32(c.esp + 0x2Cu, c.eax);  // 000BCD2E mov [esp+0x2C], eax
    if (ua != 0) {  // 000BCD32 jz 0x000BCD40
        W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000BCD34 movss [esp+0x1C], xmm2
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 000BCD3A movss [esp+0x20], xmm2
    }
    c.esi = R32(c.edi + 0x2CCu);  // 000BCD40 mov esi, [edi+0x2CC]
    ua = c.esi;
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 000BCD48 movss [esp+0x18], xmm2
    if (ua == 0) goto loc_000BCEB3;  // 000BCD4E jz 0x000BCEB3
loc_000BCD54:
    c.eax = R32(c.esi + 0x70u);  // 000BCD54 mov eax, [esi+0x70]
    c.ecx = c.esi;  // 000BCD57 mov ecx, esi
    W32(c.esi + 0x74u, c.eax);  // 000BCD59 mov [esi+0x74], eax
    CallAt(c, 0x000BF880, 0x000BCD61);  // 000BCD5C call 0x000BF880
    x87_push(c, double(F(c.esi + 0x80u)));  // 000BCD61 fld [esi+0x80]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BCD67 fmul [esi+0x68]
    c.eax = R32(c.esi + 0x8Cu);  // 000BCD6A mov eax, [esi+0x8C]
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.ecx = R32(c.esi + 0x68u);  // 000BCD72 mov ecx, [esi+0x68]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000BCD75 faddp st1, st0
    W32(c.esi + 0x6Cu, c.ecx);  // 000BCD77 mov [esi+0x6C], ecx
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BCD7A fsub [esi+0x78]
    { uint32_t ea = (uint32_t)(c.esi + 0x70u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BCD7D fst [esi+0x70]
    { uint32_t ea = (uint32_t)(c.esi + 0x84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BCD80 fdiv [esi+0x84]
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BCD86 fsubr [esi+0x68]
    FstpF(c, c.esp + 0x34u);  // 000BCD89 fstp [esp+0x34]
    if ((ua & ub) != 0) {  // 000BCD8D jz 0x000BCDA8
        c.edx = R32(c.esi + 0x90u);  // 000BCD8F mov edx, [esi+0x90]
        x87_push(c, double(F(c.edx + 0x68u)));  // 000BCD95 fld [edx+0x68]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BCD98 fabs
        { uint32_t ea = (uint32_t)(c.esi + 0x88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BCD9A fmul [esi+0x88]
        { uint32_t ea = (uint32_t)(c.esi + 0x64u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BCDA0 fst [esi+0x64]
        { ST(c, 0) = -ST(c, 0); }  // 000BCDA3 fchs
        FstpF(c, c.esi + 0x60u);  // 000BCDA5 fstp [esi+0x60]
    }
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000BCDA8 movss xmm1, dword ptr [esi+0x60]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 000BCDAD movss xmm0, dword ptr [esp+0x34]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000BCDB6 jbe 0x000BCDC0
        c.eax = c.eax | 0x2u;  // 000BCDB8 or eax, 0x02
        c.xmm[0] = c.xmm[1];  // 000BCDBB movaps xmm0, xmm1
        goto loc_000BCDD3;  // 000BCDBE jmp 0x000BCDD3
    }
    if (c.xmm[0].f[0] > F(c.esi + 0x64u)) {  // 000BCDC4 jbe 0x000BCDD0
        LoadSS(c, 0, R32(c.esi + 0x64u));  // 000BCDC6 movss xmm0, dword ptr [esi+0x64]
        c.eax = c.eax | 0x2u;  // 000BCDCB or eax, 0x02
        goto loc_000BCDD3;  // 000BCDCE jmp 0x000BCDD3
    }
    c.eax = c.eax & 0xFFFFFFFDu;  // 000BCDD0 and eax, 0xFFFFFFFD
loc_000BCDD3:
    W32(c.esi + 0x8Cu, c.eax);  // 000BCDD3 mov [esi+0x8C], eax
    c.eax = c.esp + 0x38u;  // 000BCDD9 lea eax, [esp+0x38]
    W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 000BCDDD movss [esi+0x68], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000BCDE2 subss xmm0, [esi+0x6C]
    Push(c, c.eax);  // 000BCDE7 push eax
    c.ecx = c.esi;  // 000BCDE8 mov ecx, esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000BCDEA movss [esp+0x3C], xmm0
    CallAt(c, 0x000BF960, 0x000BCDF5);  // 000BCDF0 call 0x000BF960
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000BCDF5 movss xmm0, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000BCDFA subss xmm0, [esi+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x84u));  // 000BCDFF mulss xmm0, [esi+0x84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 000BCE07 mulss xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 000BCE10 jbe 0x000BCE18
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000BCE12 movss [esp+0x18], xmm0
    }
    if ((c.ebx & 0xFF) == 0) goto loc_000BCEA9;  // 000BCE1A jz 0x000BCEA9
    LoadSS(c, 1, R32(c.esi + 0x84u));  // 000BCE20 movss xmm1, dword ptr [esi+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x80u);  // 000BCE28 subss xmm1, [esi+0x80]
    LoadSS(c, 0, R32(0x83ECA0u));  // 000BCE30 movss xmm0, dword ptr [0x0083ECA0]
    LoadSS(c, 2, R32(c.esi + 0x68u));  // 000BCE38 movss xmm2, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BCE3D divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000BCE41 movss xmm1, dword ptr [esi+0x60]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BCE46 addss xmm1, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000BCE9A;  // 000BCE4D jbe 0x000BCE9A
    LoadSS(c, 1, R32(c.esi + 0x64u));  // 000BCE4F movss xmm1, dword ptr [esi+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BCE54 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000BCE9A;  // 000BCE5B jbe 0x000BCE9A
    LoadSS(c, 0, R32(c.esi + 0x70u));  // 000BCE5D movss xmm0, dword ptr [esi+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x74u);  // 000BCE62 subss xmm0, [esi+0x74]
    LoadSS(c, 1, R32(c.esi + 0x74u));  // 000BCE67 movss xmm1, dword ptr [esi+0x74]
    c.eax = R32(c.esi + 0x8Cu);  // 000BCE6C mov eax, [esi+0x8C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BCE72 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 000BCE76 addss xmm1, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000BCE7C movss [esp+0x20], xmm1
    c.xmm[1] = c.xmm[0];  // 000BCE82 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BCE85 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 000BCE89 addss xmm1, [esp+0x1C]
    c.eax = c.eax | 0x8u;  // 000BCE8F or eax, 0x08
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000BCE92 movss [esp+0x1C], xmm1
    goto loc_000BCEA3;  // 000BCE98 jmp 0x000BCEA3
loc_000BCE9A:
    c.eax = R32(c.esi + 0x8Cu);  // 000BCE9A mov eax, [esi+0x8C]
    c.eax = c.eax & 0xFFFFFFF7u;  // 000BCEA0 and eax, 0xFFFFFFF7
loc_000BCEA3:
    W32(c.esi + 0x8Cu, c.eax);  // 000BCEA3 mov [esi+0x8C], eax
loc_000BCEA9:
    c.esi = R32(c.esi);  // 000BCEA9 mov esi, [esi]
    if (c.esi != 0) goto loc_000BCD54;  // 000BCEAD jnz 0x000BCD54
loc_000BCEB3:
    c.esi = R32(c.edi + 0x2D8u);  // 000BCEB3 mov esi, [edi+0x2D8]
    if (c.esi == 0) goto loc_000BCEE7;  // 000BCEBB jz 0x000BCEE7
    // 000BCEBD lea ecx, [ecx] (filler)
loc_000BCEC0:
    c.ecx = c.esp + 0x18u;  // 000BCEC0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 000BCEC4 push ecx
    c.ecx = c.esi;  // 000BCEC5 mov ecx, esi
    CallAt(c, 0x000BFE30, 0x000BCECC);  // 000BCEC7 call 0x000BFE30
    if ((c.ebx & 0xFF) != 0) {  // 000BCECE jz 0x000BCEE1
        c.edx = c.esp + 0x20u;  // 000BCED0 lea edx, [esp+0x20]
        Push(c, c.edx);  // 000BCED4 push edx
        c.eax = c.esp + 0x20u;  // 000BCED5 lea eax, [esp+0x20]
        Push(c, c.eax);  // 000BCED9 push eax
        c.ecx = c.esi;  // 000BCEDA mov ecx, esi
        CallAt(c, 0x000BF400, 0x000BCEE1);  // 000BCEDC call 0x000BF400
    }
    c.esi = R32(c.esi);  // 000BCEE1 mov esi, [esi]
    if (c.esi != 0) goto loc_000BCEC0;  // 000BCEE5 jnz 0x000BCEC0
loc_000BCEE7:
    c.esi = R32(c.edi + 0x2E4u);  // 000BCEE7 mov esi, [edi+0x2E4]
    if (c.esi == 0) goto loc_000BD091;  // 000BCEEF jz 0x000BD091
    goto loc_000BCF00;  // 000BCEF5 jmp 0x000BCF00
loc_000BCF00:
    c.ecx = R32(c.esi + 0x70u);  // 000BCF00 mov ecx, [esi+0x70]
    c.edx = R32(c.esi + 0x8Cu);  // 000BCF03 mov edx, [esi+0x8C]
    c.edx = c.edx + 0x20u;  // 000BCF09 add edx, 0x20
    W32(c.esi + 0x74u, c.ecx);  // 000BCF0C mov [esi+0x74], ecx
    c.eax = R32(c.edx);  // 000BCF0F mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000BCF11 mov ecx, [edx+0x04]
    W32(c.esp + 0x40u, c.eax);  // 000BCF14 mov [esp+0x40], eax
    c.eax = R32(c.edx + 0x8u);  // 000BCF18 mov eax, [edx+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 000BCF1B mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000BCF1F mov ecx, [edx+0x0C]
    W32(c.esp + 0x48u, c.eax);  // 000BCF22 mov [esp+0x48], eax
    c.eax = R32(c.esi + 0x90u);  // 000BCF26 mov eax, [esi+0x90]
    ua = c.eax;
    W32(c.esp + 0x4Cu, c.ecx);  // 000BCF2E mov [esp+0x4C], ecx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000BCF32 movaps xmm0, [esp+0x40]
    if (ua != 0) {  // 000BCF37 jz 0x000BCF45
        c.xmm[1] = M128(c.eax + 0x20u);  // 000BCF39 movaps xmm1, [eax+0x20]
        SubPs(c.xmm[0], c.xmm[1]);  // 000BCF3D subps xmm0, xmm1
        M128(c.esp + 0x40u) = c.xmm[0];  // 000BCF40 movaps [esp+0x40], xmm0
    }
    c.xmm[1] = M128(c.esi + 0x10u);  // 000BCF45 movaps xmm1, [esi+0x10]
    c.edx = R32(c.esi + 0x68u);  // 000BCF49 mov edx, [esi+0x68]
    MulPs(c.xmm[0], c.xmm[1]);  // 000BCF4C mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000BCF4F movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000BCF52 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000BCF56 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000BCF59 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000BCF5D addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000BCF61 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x68u));  // 000BCF65 movss xmm1, dword ptr [esi+0x68]
    M128(c.esp + 0x60u) = c.xmm[0];  // 000BCF6A movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esi + 0x80u));  // 000BCF6F movss xmm0, dword ptr [esi+0x80]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x68u));  // 000BCF77 mulss xmm0, [esi+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 000BCF7C addss xmm0, [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x78u);  // 000BCF82 subss xmm0, [esi+0x78]
    W32(c.esi + 0x70u, c.xmm[0].u[0]);  // 000BCF87 movss [esi+0x70], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x84u);  // 000BCF8C divss xmm0, [esi+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BCF94 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x60u));  // 000BCF98 movss xmm0, dword ptr [esi+0x60]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x6Cu, c.edx);  // 000BCFA0 mov [esi+0x6C], edx
    if (fa > fb) {  // 000BCFA3 jbe 0x000BCFA7
        goto loc_000BCFB7;  // 000BCFA5 jmp 0x000BCFB7
    }
    if (c.xmm[1].f[0] > F(c.esi + 0x64u)) {  // 000BCFAB jbe 0x000BCFB4
        LoadSS(c, 0, R32(c.esi + 0x64u));  // 000BCFAD movss xmm0, dword ptr [esi+0x64]
        goto loc_000BCFB7;  // 000BCFB2 jmp 0x000BCFB7
    }
    c.xmm[0] = c.xmm[1];  // 000BCFB4 movaps xmm0, xmm1
loc_000BCFB7:
    c.eax = c.esp + 0x3Cu;  // 000BCFB7 lea eax, [esp+0x3C]
    W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 000BCFBB movss [esi+0x68], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000BCFC0 subss xmm0, [esi+0x6C]
    Push(c, c.eax);  // 000BCFC5 push eax
    c.ecx = c.esi;  // 000BCFC6 mov ecx, esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 000BCFC8 movss [esp+0x40], xmm0
    CallAt(c, 0x000BFF80, 0x000BCFD3);  // 000BCFCE call 0x000BFF80
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000BCFD3 movss xmm0, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x6Cu);  // 000BCFD8 subss xmm0, [esi+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x84u));  // 000BCFDD mulss xmm0, [esi+0x84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 000BCFE5 mulss xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 000BCFEE jbe 0x000BCFF6
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000BCFF0 movss [esp+0x18], xmm0
    }
    if ((c.ebx & 0xFF) == 0) goto loc_000BD087;  // 000BCFF8 jz 0x000BD087
    LoadSS(c, 1, R32(c.esi + 0x84u));  // 000BCFFE movss xmm1, dword ptr [esi+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x80u);  // 000BD006 subss xmm1, [esi+0x80]
    LoadSS(c, 0, R32(0x83ECA0u));  // 000BD00E movss xmm0, dword ptr [0x0083ECA0]
    LoadSS(c, 2, R32(c.esi + 0x68u));  // 000BD016 movss xmm2, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BD01B divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000BD01F movss xmm1, dword ptr [esi+0x60]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BD024 addss xmm1, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000BD078;  // 000BD02B jbe 0x000BD078
    LoadSS(c, 1, R32(c.esi + 0x64u));  // 000BD02D movss xmm1, dword ptr [esi+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000BD032 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000BD078;  // 000BD039 jbe 0x000BD078
    LoadSS(c, 0, R32(c.esi + 0x70u));  // 000BD03B movss xmm0, dword ptr [esi+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x74u);  // 000BD040 subss xmm0, [esi+0x74]
    LoadSS(c, 1, R32(c.esi + 0x74u));  // 000BD045 movss xmm1, dword ptr [esi+0x74]
    c.eax = R32(c.esi + 0x88u);  // 000BD04A mov eax, [esi+0x88]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BD050 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 000BD054 addss xmm1, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000BD05A movss [esp+0x20], xmm1
    c.xmm[1] = c.xmm[0];  // 000BD060 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BD063 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 000BD067 addss xmm1, [esp+0x1C]
    c.eax = c.eax | 0x1u;  // 000BD06D or eax, 0x01
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000BD070 movss [esp+0x1C], xmm1
    goto loc_000BD081;  // 000BD076 jmp 0x000BD081
loc_000BD078:
    c.eax = R32(c.esi + 0x88u);  // 000BD078 mov eax, [esi+0x88]
    c.eax = c.eax & 0xFFFFFFFEu;  // 000BD07E and eax, 0xFFFFFFFE
loc_000BD081:
    W32(c.esi + 0x88u, c.eax);  // 000BD081 mov [esi+0x88], eax
loc_000BD087:
    c.esi = R32(c.esi);  // 000BD087 mov esi, [esi]
    if (c.esi != 0) goto loc_000BCF00;  // 000BD08B jnz 0x000BCF00
loc_000BD091:
    c.esi = R32(c.edi + 0x2F0u);  // 000BD091 mov esi, [edi+0x2F0]
    if (c.esi == 0) goto loc_000BD0C7;  // 000BD099 jz 0x000BD0C7
    goto loc_000BD0A0;  // 000BD09B jmp 0x000BD0A0
loc_000BD0A0:
    c.ecx = c.esp + 0x18u;  // 000BD0A0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 000BD0A4 push ecx
    c.ecx = c.esi;  // 000BD0A5 mov ecx, esi
    CallAt(c, 0x000C0080, 0x000BD0AC);  // 000BD0A7 call 0x000C0080
    if ((c.ebx & 0xFF) != 0) {  // 000BD0AE jz 0x000BD0C1
        c.edx = c.esp + 0x20u;  // 000BD0B0 lea edx, [esp+0x20]
        Push(c, c.edx);  // 000BD0B4 push edx
        c.eax = c.esp + 0x20u;  // 000BD0B5 lea eax, [esp+0x20]
        Push(c, c.eax);  // 000BD0B9 push eax
        c.ecx = c.esi;  // 000BD0BA mov ecx, esi
        CallAt(c, 0x000BF1B0, 0x000BD0C1);  // 000BD0BC call 0x000BF1B0
    }
    c.esi = R32(c.esi);  // 000BD0C1 mov esi, [esi]
    if (c.esi != 0) goto loc_000BD0A0;  // 000BD0C5 jnz 0x000BD0A0
loc_000BD0C7:
    if ((c.ebx & 0xFF) == 0) goto loc_000BCCFB;  // 000BD0C9 jz 0x000BCCFB
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BD0CF movss xmm0, dword ptr [esp+0x1C]
    if (!(c.xmm[0].f[0] >= F(0x7CE2F4u))) goto loc_000BCCFB;  // 000BD0DC jb 0x000BCCFB
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 000BD0E2 movss xmm1, dword ptr [esp+0x20]
    c.xmm[2] = X86Xmm{};  // 000BD0E8 xorps xmm2, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000BD0EB divss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 000BD0EF movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000BD0F2 subss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000BD0F6 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000BD0FE subss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(0x8BD5D0u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000BD109 movss [esp+0x24], xmm0
    if (fa > fb) {  // 000BD10F jbe 0x000BD119
        W32(0x8BD5D0u, c.xmm[0].u[0]);  // 000BD111 movss [0x008BD5D0], xmm0
    }
    LoadSS(c, 3, R32(0x8BD5D4u));  // 000BD119 movss xmm3, dword ptr [0x008BD5D4]
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 000BD124 jbe 0x000BD12E
        W32(0x8BD5D4u, c.xmm[0].u[0]);  // 000BD126 movss [0x008BD5D4], xmm0
    }
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_000BCCFE;  // 000BD131 jb 0x000BCCFE
    c.eax = R32(0x8BD610u);  // 000BD137 mov eax, [0x008BD610]
    if (c.eax == 0) goto loc_000BCCFE;  // 000BD13E jz 0x000BCCFE
    c.eax = R32(c.edi + 0x2C0u);  // 000BD144 mov eax, [edi+0x2C0]
    if (c.eax == 0) goto loc_000BD1A2;  // 000BD14C jz 0x000BD1A2
    // 000BD14E mov edi, edi (filler)
loc_000BD150:
    c.edx = R32(0x7CE0C0u);  // 000BD150 mov edx, [0x007CE0C0]
    c.ecx = c.eax + 0x10u;  // 000BD156 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 000BD159 mov [ecx], edx
    c.edx = R32(0x7CE0C4u);  // 000BD15B mov edx, [0x007CE0C4]
    W32(c.ecx + 0x4u, c.edx);  // 000BD161 mov [ecx+0x04], edx
    c.edx = R32(0x7CE0C8u);  // 000BD164 mov edx, [0x007CE0C8]
    W32(c.ecx + 0x8u, c.edx);  // 000BD16A mov [ecx+0x08], edx
    c.edx = R32(0x7CE0CCu);  // 000BD16D mov edx, [0x007CE0CC]
    W32(c.ecx + 0xCu, c.edx);  // 000BD173 mov [ecx+0x0C], edx
    c.edx = R32(0x7CE0C0u);  // 000BD176 mov edx, [0x007CE0C0]
    c.ecx = c.eax + 0x20u;  // 000BD17C lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 000BD17F mov [ecx], edx
    c.edx = R32(0x7CE0C4u);  // 000BD181 mov edx, [0x007CE0C4]
    W32(c.ecx + 0x4u, c.edx);  // 000BD187 mov [ecx+0x04], edx
    c.edx = R32(0x7CE0C8u);  // 000BD18A mov edx, [0x007CE0C8]
    W32(c.ecx + 0x8u, c.edx);  // 000BD190 mov [ecx+0x08], edx
    c.edx = R32(0x7CE0CCu);  // 000BD193 mov edx, [0x007CE0CC]
    W32(c.ecx + 0xCu, c.edx);  // 000BD199 mov [ecx+0x0C], edx
    c.eax = R32(c.eax);  // 000BD19C mov eax, [eax]
    if (c.eax != 0) goto loc_000BD150;  // 000BD1A0 jnz 0x000BD150
loc_000BD1A2:
    c.esi = R32(c.edi + 0x2CCu);  // 000BD1A2 mov esi, [edi+0x2CC]
    if (c.esi == 0) goto loc_000BD23E;  // 000BD1AA jz 0x000BD23E
loc_000BD1B0:
    c.eax = R32(c.esi + 0x8Cu);  // 000BD1B0 mov eax, [esi+0x8C]
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 000BD1B8 jz 0x000BD1D2
        LoadSS(c, 1, R32(c.esi + 0x68u));  // 000BD1BA movss xmm1, dword ptr [esi+0x68]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x6Cu);  // 000BD1BF subss xmm1, [esi+0x6C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BD1C4 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x6Cu));  // 000BD1C8 addss xmm1, [esi+0x6C]
        W32(c.esi + 0x68u, c.xmm[1].u[0]);  // 000BD1CD movss [esi+0x68], xmm1
    }
    ua = (c.eax & 0xFF); ub = 0x1u;
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000BD1D4 movss xmm0, dword ptr [esi+0x68]
    c.ecx = c.esi + 0x68u;  // 000BD1D9 lea ecx, [esi+0x68]
    if ((ua & ub) != 0) {  // 000BD1DC jz 0x000BD1F7
        c.edx = R32(c.esi + 0x90u);  // 000BD1DE mov edx, [esi+0x90]
        x87_push(c, double(F(c.edx + 0x68u)));  // 000BD1E4 fld [edx+0x68]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000BD1E7 fabs
        { uint32_t ea = (uint32_t)(c.esi + 0x88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000BD1E9 fmul [esi+0x88]
        { uint32_t ea = (uint32_t)(c.esi + 0x64u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000BD1EF fst [esi+0x64]
        { ST(c, 0) = -ST(c, 0); }  // 000BD1F2 fchs
        FstpF(c, c.esi + 0x60u);  // 000BD1F4 fstp [esi+0x60]
    }
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000BD1F7 movss xmm1, dword ptr [esi+0x60]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000BD1FF jbe 0x000BD209
        c.eax = c.eax | 0x2u;  // 000BD201 or eax, 0x02
        c.xmm[0] = c.xmm[1];  // 000BD204 movaps xmm0, xmm1
        goto loc_000BD21C;  // 000BD207 jmp 0x000BD21C
    }
    if (c.xmm[0].f[0] > F(c.esi + 0x64u)) {  // 000BD20D jbe 0x000BD219
        LoadSS(c, 0, R32(c.esi + 0x64u));  // 000BD20F movss xmm0, dword ptr [esi+0x64]
        c.eax = c.eax | 0x2u;  // 000BD214 or eax, 0x02
        goto loc_000BD21C;  // 000BD217 jmp 0x000BD21C
    }
    c.eax = c.eax & 0xFFFFFFFDu;  // 000BD219 and eax, 0xFFFFFFFD
loc_000BD21C:
    W32(c.ecx, c.xmm[0].u[0]);  // 000BD21C movss [ecx], xmm0
    Push(c, c.ecx);  // 000BD220 push ecx
    c.ecx = c.esi;  // 000BD221 mov ecx, esi
    W32(c.esi + 0x8Cu, c.eax);  // 000BD223 mov [esi+0x8C], eax
    CallAt(c, 0x000BF960, 0x000BD22E);  // 000BD229 call 0x000BF960
    c.esi = R32(c.esi);  // 000BD22E mov esi, [esi]
    ua = c.esi;
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 000BD232 movss xmm0, dword ptr [esp+0x24]
    if (ua != 0) goto loc_000BD1B0;  // 000BD238 jnz 0x000BD1B0
loc_000BD23E:
    c.eax = R32(c.esp + 0x28u);  // 000BD23E mov eax, [esp+0x28]
    c.esi = R32(c.eax + 0x2D8u);  // 000BD242 mov esi, [eax+0x2D8]
    if (c.esi == 0) goto loc_000BD2C1;  // 000BD24A jz 0x000BD2C1
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000BD24C movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000BD250 shufps xmm0, xmm0, 0x00
    M128(c.esp + 0x70u) = c.xmm[0];  // 000BD254 movaps [esp+0x70], xmm0
    goto loc_000BD260;  // 000BD259 jmp 0x000BD260
loc_000BD25B:
    c.xmm[0] = M128(c.esp + 0x70u);  // 000BD25B movaps xmm0, [esp+0x70]
loc_000BD260:
    c.ecx = R32(c.esi + 0xA0u);  // 000BD260 mov ecx, [esi+0xA0]
    c.edx = R32(c.esi + 0xA4u);  // 000BD266 mov edx, [esi+0xA4]
    c.xmm[1] = M128(c.esi + 0x90u);  // 000BD26C movaps xmm1, [esi+0x90]
    c.xmm[2] = M128(c.esi + 0xA0u);  // 000BD273 movaps xmm2, [esi+0xA0]
    c.eax = c.esi + 0x90u;  // 000BD27A lea eax, [esi+0x90]
    W32(c.esp + 0x50u, c.ecx);  // 000BD280 mov [esp+0x50], ecx
    c.ecx = R32(c.esi + 0xA8u);  // 000BD284 mov ecx, [esi+0xA8]
    W32(c.esp + 0x54u, c.edx);  // 000BD28A mov [esp+0x54], edx
    c.edx = R32(c.esi + 0xACu);  // 000BD28E mov edx, [esi+0xAC]
    SubPs(c.xmm[1], c.xmm[2]);  // 000BD294 subps xmm1, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 000BD297 mulps xmm0, xmm1
    W32(c.esp + 0x58u, c.ecx);  // 000BD29A mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 000BD29E mov [esp+0x5C], edx
    c.xmm[1] = M128(c.esp + 0x50u);  // 000BD2A2 movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[0]);  // 000BD2A7 addps xmm1, xmm0
    Push(c, c.eax);  // 000BD2AA push eax
    c.ecx = c.esi;  // 000BD2AB mov ecx, esi
    M128(c.eax) = c.xmm[1];  // 000BD2AD movups [eax], xmm1
    CallAt(c, 0x000BFC20, 0x000BD2B5);  // 000BD2B0 call 0x000BFC20
    c.esi = R32(c.esi);  // 000BD2B5 mov esi, [esi]
    if (c.esi != 0) goto loc_000BD25B;  // 000BD2B9 jnz 0x000BD25B
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 000BD2BB movss xmm0, dword ptr [esp+0x24]
loc_000BD2C1:
    c.eax = R32(c.esp + 0x28u);  // 000BD2C1 mov eax, [esp+0x28]
    c.esi = R32(c.eax + 0x2E4u);  // 000BD2C5 mov esi, [eax+0x2E4]
    if (c.esi == 0) goto loc_000BD32C;  // 000BD2CD jz 0x000BD32C
    goto loc_000BD2D7;  // 000BD2CF jmp 0x000BD2D7
loc_000BD2D1:
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 000BD2D1 movss xmm0, dword ptr [esp+0x24]
loc_000BD2D7:
    if ((uint32_t(R8(c.esi + 0x88u)) & 0x1u) != 0) {  // 000BD2DE jz 0x000BD2F8
        LoadSS(c, 1, R32(c.esi + 0x68u));  // 000BD2E0 movss xmm1, dword ptr [esi+0x68]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x6Cu);  // 000BD2E5 subss xmm1, [esi+0x6C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000BD2EA mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x6Cu));  // 000BD2EE addss xmm1, [esi+0x6C]
        W32(c.esi + 0x68u, c.xmm[1].u[0]);  // 000BD2F3 movss [esi+0x68], xmm1
    }
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000BD2F8 movss xmm0, dword ptr [esi+0x68]
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000BD2FD movss xmm1, dword ptr [esi+0x60]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = c.esi + 0x68u;  // 000BD305 lea eax, [esi+0x68]
    if (fa > fb) {  // 000BD308 jbe 0x000BD30F
        c.xmm[0] = c.xmm[1];  // 000BD30A movaps xmm0, xmm1
        goto loc_000BD31A;  // 000BD30D jmp 0x000BD31A
    }
    if (!(c.xmm[0].f[0] > F(c.esi + 0x64u))) goto loc_000BD31A;  // 000BD313 jbe 0x000BD31A
    LoadSS(c, 0, R32(c.esi + 0x64u));  // 000BD315 movss xmm0, dword ptr [esi+0x64]
loc_000BD31A:
    Push(c, c.eax);  // 000BD31A push eax
    c.ecx = c.esi;  // 000BD31B mov ecx, esi
    W32(c.eax, c.xmm[0].u[0]);  // 000BD31D movss [eax], xmm0
    CallAt(c, 0x000BFF80, 0x000BD326);  // 000BD321 call 0x000BFF80
    c.esi = R32(c.esi);  // 000BD326 mov esi, [esi]
    if (c.esi != 0) goto loc_000BD2D1;  // 000BD32A jnz 0x000BD2D1
loc_000BD32C:
    c.ecx = R32(c.esp + 0x28u);  // 000BD32C mov ecx, [esp+0x28]
    c.esi = R32(c.ecx + 0x2F0u);  // 000BD330 mov esi, [ecx+0x2F0]
    if (c.esi == 0) goto loc_000BD34E;  // 000BD338 jz 0x000BD34E
    c.edi = R32(c.esp + 0x24u);  // 000BD33A mov edi, [esp+0x24]
    // 000BD33E mov edi, edi (filler)
loc_000BD340:
    Push(c, c.edi);  // 000BD340 push edi
    c.ecx = c.esi;  // 000BD341 mov ecx, esi
    CallAt(c, 0x000C01E0, 0x000BD348);  // 000BD343 call 0x000C01E0
    c.esi = R32(c.esi);  // 000BD348 mov esi, [esi]
    if (c.esi != 0) goto loc_000BD340;  // 000BD34C jnz 0x000BD340
loc_000BD34E:
    c.xmm[2] = X86Xmm{};  // 000BD34E xorps xmm2, xmm2
    c.edi = R32(c.esp + 0x28u);  // 000BD351 mov edi, [esp+0x28]
    c.eax = 0u;  // 000BD355 xor eax, eax
    goto loc_000BCD02;  // 000BD357 jmp 0x000BCD02
loc_000BD35C:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BD35C movss xmm0, dword ptr [esp+0x18]
    c.edi = Pop(c);  // 000BD362 pop edi
    c.esi = Pop(c);  // 000BD363 pop esi
    W32(0x90A860u, c.ecx);  // 000BD364 mov [0x0090A860], ecx
    W32(0x90A858u, c.xmm[0].u[0]);  // 000BD36A movss [0x0090A858], xmm0
    c.ebx = Pop(c);  // 000BD372 pop ebx
    c.esp = c.ebp;  // 000BD373 mov esp, ebp
    c.ebp = Pop(c);  // 000BD375 pop ebp
    return Ret(c, 0xC);  // 000BD376 ret 0x0C
}

// PhysWorld_BuildIslands (000BD380): (ecx the world, stack where the head of the island list goes; ret 4) the bodies parted into islands: an island (0x3C bytes, from the pool at +0x1C8) for every body, the islands of the two bodies of each row of the eight row lists joined (the smaller into the larger), then the islands with bodies linked (+0x38) and the rows hung on the lists of their island
void PhysWorld_BuildIslands(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000BD380 push ecx
    Push(c, c.ebp);  // 000BD381 push ebp
    c.ebp = 0u;  // 000BD382 xor ebp, ebp
    W32(c.ecx + 0x1D0u, c.ebp);  // 000BD384 mov [ecx+0x1D0], ebp
    W32(c.ecx + 0x198u, c.ebp);  // 000BD38A mov [ecx+0x198], ebp
    W32(c.ecx + 0x19Cu, c.ebp);  // 000BD390 mov [ecx+0x19C], ebp
    c.edx = R32(c.ecx + 0x1D8u);  // 000BD396 mov edx, [ecx+0x1D8]
    Push(c, c.esi);  // 000BD39C push esi
    W32(c.ecx + 0x194u, c.ebp);  // 000BD39D mov [ecx+0x194], ebp
    c.eax = R32(c.ecx + 0x1E4u);  // 000BD3A3 mov eax, [ecx+0x1E4]
    c.esi = c.edx;  // 000BD3A9 mov esi, edx
    c.esi = c.esi + c.eax * 4;  // 000BD3AB lea esi, [esi+eax*4]
    ua = c.esi; ub = c.edx;
    Push(c, c.edi);  // 000BD3B0 push edi
    W32(c.esp + 0xCu, c.ecx);  // 000BD3B1 mov [esp+0x0C], ecx
    if (ua == ub) goto loc_000BD3D2;  // 000BD3B5 jz 0x000BD3D2
loc_000BD3B7:
    c.eax = R32(c.edx);  // 000BD3B7 mov eax, [edx]
    c.edx = c.edx + 0x4u;  // 000BD3B9 add edx, 0x04
    ua = c.edx; ub = c.esi;
    W32(c.eax + 0x158u, c.ebp);  // 000BD3BE mov [eax+0x158], ebp
    W32(c.eax + 0x15Cu, c.ebp);  // 000BD3C4 mov [eax+0x15C], ebp
    W32(c.eax + 0x154u, c.ebp);  // 000BD3CA mov [eax+0x154], ebp
    if (ua != ub) goto loc_000BD3B7;  // 000BD3D0 jnz 0x000BD3B7
loc_000BD3D2:
    c.esi = R32(c.ecx + 0x1ECu);  // 000BD3D2 mov esi, [ecx+0x1EC]
    c.edx = R32(c.ecx + 0x1F8u);  // 000BD3D8 mov edx, [ecx+0x1F8]
    c.eax = c.esi;  // 000BD3DE mov eax, esi
    Push(c, c.ebx);  // 000BD3E0 push ebx
    c.ebx = c.eax + c.edx * 4;  // 000BD3E1 lea ebx, [eax+edx*4]
    if (c.ebx == c.esi) goto loc_000BD43F;  // 000BD3E6 jz 0x000BD43F
    goto loc_000BD3F0;  // 000BD3E8 jmp 0x000BD3F0
loc_000BD3F0:
    c.edx = R32(c.esi);  // 000BD3F0 mov edx, [esi]
    W32(c.edx + 0x158u, c.ebp);  // 000BD3F2 mov [edx+0x158], ebp
    W32(c.edx + 0x15Cu, c.ebp);  // 000BD3F8 mov [edx+0x15C], ebp
    c.edi = R32(c.ecx + 0x1D0u);  // 000BD3FE mov edi, [ecx+0x1D0]
    if (int32_t(c.edi) >= int32_t(R32(c.ecx + 0x1CCu))) {  // 000BD40A jl 0x000BD410
        c.eax = 0u;  // 000BD40C xor eax, eax
        goto loc_000BD422;  // 000BD40E jmp 0x000BD422
    }
    c.eax = c.edi;  // 000BD410 mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Cu));  // 000BD412 imul eax, eax, 0x3C
    c.eax = c.eax + R32(c.ecx + 0x1C8u);  // 000BD415 add eax, [ecx+0x1C8]
    c.edi = c.edi + 1u;  // 000BD41B inc edi
    W32(c.ecx + 0x1D0u, c.edi);  // 000BD41C mov [ecx+0x1D0], edi
loc_000BD422:
    c.esi = c.esi + 0x4u;  // 000BD422 add esi, 0x04
    ua = c.esi; ub = c.ebx;
    W32(c.eax + 0x20u, c.edx);  // 000BD427 mov [eax+0x20], edx
    W32(c.edx + 0x154u, c.eax);  // 000BD42A mov [edx+0x154], eax
    W32(c.eax + 0x28u, c.eax);  // 000BD430 mov [eax+0x28], eax
    W32(c.eax + 0x24u, c.ebp);  // 000BD433 mov [eax+0x24], ebp
    W32(c.eax + 0x2Cu, 0x1u);  // 000BD436 mov dword ptr [eax+0x2C], 0x01
    if (ua != ub) goto loc_000BD3F0;  // 000BD43D jnz 0x000BD3F0
loc_000BD43F:
    c.edi = R32(c.ecx + 0x200u);  // 000BD43F mov edi, [ecx+0x200]
    c.edx = R32(c.ecx + 0x20Cu);  // 000BD445 mov edx, [ecx+0x20C]
    c.eax = c.edi;  // 000BD44B mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD44D lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BD536;  // 000BD452 jz 0x000BD536
loc_000BD458:
    c.eax = R32(c.edi);  // 000BD458 mov eax, [edi]
    c.edx = R32(c.eax + 0x28u);  // 000BD45A mov edx, [eax+0x28]
    c.edx = R32(c.edx + 0x8u);  // 000BD45D mov edx, [edx+0x08]
    c.esi = R32(c.eax + 0x24u);  // 000BD460 mov esi, [eax+0x24]
    c.esi = R32(c.esi + 0x8u);  // 000BD463 mov esi, [esi+0x08]
    if (int32_t(c.esi) <= int32_t(c.edx)) c.esi = c.edx;  // 000BD468 cmovle esi, edx
    c.edx = R32(c.eax);  // 000BD46B mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD46F jz 0x000BD477
        W32(c.edx + 0x15Cu, R32(c.edx + 0x15Cu) + c.esi);  // 000BD471 add [edx+0x15C], esi
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD477 mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BD47C jz 0x000BD484
        W32(c.eax + 0x15Cu, R32(c.eax + 0x15Cu) + c.esi);  // 000BD47E add [eax+0x15C], esi
    }
    c.eax = R32(c.edi);  // 000BD484 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD486 mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BD52B;  // 000BD48A jz 0x000BD52B
    c.eax = R32(c.eax + 0x4u);  // 000BD490 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD52B;  // 000BD495 jz 0x000BD52B
    c.edx = R32(c.edx + 0x154u);  // 000BD49B mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BD52B;  // 000BD4A3 jz 0x000BD52B
    c.eax = R32(c.eax + 0x154u);  // 000BD4A9 mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BD52B;  // 000BD4B1 jz 0x000BD52B
    if (c.edx == c.eax) goto loc_000BD52B;  // 000BD4B5 jz 0x000BD52B
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD4B7 mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BD4F8;  // 000BD4BD jl 0x000BD4F8
    c.ecx = R32(c.edx + 0x28u);  // 000BD4BF mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BD4C2 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BD4C5 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BD4C8 mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BD4CB mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BD4CE mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD4D1 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BD4D3 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BD4D6 mov esi, eax
    goto loc_000BD4E0;  // 000BD4D8 jmp 0x000BD4E0
loc_000BD4E0:
    c.ecx = R32(c.esi + 0x20u);  // 000BD4E0 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BD4E3 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BD4E9 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD4E0;  // 000BD4EE jnz 0x000BD4E0
    W32(c.eax + 0x28u, c.ebp);  // 000BD4F0 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BD4F3 mov [eax+0x2C], ebp
    goto loc_000BD527;  // 000BD4F6 jmp 0x000BD527
loc_000BD4F8:
    c.ecx = R32(c.eax + 0x28u);  // 000BD4F8 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BD4FB mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BD4FE mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BD501 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BD504 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD507 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD50A add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BD50C mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BD50F mov esi, edx
loc_000BD511:
    c.ecx = R32(c.esi + 0x20u);  // 000BD511 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BD514 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BD51A mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD511;  // 000BD51F jnz 0x000BD511
    W32(c.edx + 0x28u, c.ebp);  // 000BD521 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BD524 mov [edx+0x2C], ebp
loc_000BD527:
    c.ecx = R32(c.esp + 0x10u);  // 000BD527 mov ecx, [esp+0x10]
loc_000BD52B:
    c.edi = c.edi + 0x4u;  // 000BD52B add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD458;  // 000BD530 jnz 0x000BD458
loc_000BD536:
    c.edi = R32(c.ecx + 0x22Cu);  // 000BD536 mov edi, [ecx+0x22C]
    c.edx = R32(c.ecx + 0x238u);  // 000BD53C mov edx, [ecx+0x238]
    c.eax = c.edi;  // 000BD542 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD544 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BD616;  // 000BD549 jz 0x000BD616
loc_000BD550:
    c.eax = R32(c.edi);  // 000BD550 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD552 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD556 jz 0x000BD55E
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD558 inc [edx+0x158]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD55E mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BD563 jz 0x000BD56B
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000BD565 inc [eax+0x158]
    }
    c.eax = R32(c.edi);  // 000BD56B mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD56D mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BD60B;  // 000BD571 jz 0x000BD60B
    c.eax = R32(c.eax + 0x4u);  // 000BD577 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD60B;  // 000BD57C jz 0x000BD60B
    c.edx = R32(c.edx + 0x154u);  // 000BD582 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BD60B;  // 000BD58A jz 0x000BD60B
    c.eax = R32(c.eax + 0x154u);  // 000BD58C mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BD60B;  // 000BD594 jz 0x000BD60B
    if (c.edx == c.eax) goto loc_000BD60B;  // 000BD598 jz 0x000BD60B
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD59A mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BD5D8;  // 000BD5A0 jl 0x000BD5D8
    c.ecx = R32(c.edx + 0x28u);  // 000BD5A2 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BD5A5 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BD5A8 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BD5AB mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BD5AE mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BD5B1 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD5B4 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BD5B6 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BD5B9 mov esi, eax
    goto loc_000BD5C0;  // 000BD5BB jmp 0x000BD5C0
loc_000BD5C0:
    c.ecx = R32(c.esi + 0x20u);  // 000BD5C0 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BD5C3 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BD5C9 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD5C0;  // 000BD5CE jnz 0x000BD5C0
    W32(c.eax + 0x28u, c.ebp);  // 000BD5D0 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BD5D3 mov [eax+0x2C], ebp
    goto loc_000BD607;  // 000BD5D6 jmp 0x000BD607
loc_000BD5D8:
    c.ecx = R32(c.eax + 0x28u);  // 000BD5D8 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BD5DB mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BD5DE mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BD5E1 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BD5E4 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD5E7 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD5EA add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BD5EC mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BD5EF mov esi, edx
loc_000BD5F1:
    c.ecx = R32(c.esi + 0x20u);  // 000BD5F1 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BD5F4 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BD5FA mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD5F1;  // 000BD5FF jnz 0x000BD5F1
    W32(c.edx + 0x28u, c.ebp);  // 000BD601 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BD604 mov [edx+0x2C], ebp
loc_000BD607:
    c.ecx = R32(c.esp + 0x10u);  // 000BD607 mov ecx, [esp+0x10]
loc_000BD60B:
    c.edi = c.edi + 0x4u;  // 000BD60B add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD550;  // 000BD610 jnz 0x000BD550
loc_000BD616:
    c.edi = R32(c.ecx + 0x240u);  // 000BD616 mov edi, [ecx+0x240]
    c.edx = R32(c.ecx + 0x24Cu);  // 000BD61C mov edx, [ecx+0x24C]
    c.eax = c.edi;  // 000BD622 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD624 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BD6F6;  // 000BD629 jz 0x000BD6F6
loc_000BD630:
    c.eax = R32(c.edi);  // 000BD630 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD632 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD636 jz 0x000BD63E
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD638 inc [edx+0x158]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD63E mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BD643 jz 0x000BD64B
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000BD645 inc [eax+0x158]
    }
    c.eax = R32(c.edi);  // 000BD64B mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD64D mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BD6EB;  // 000BD651 jz 0x000BD6EB
    c.eax = R32(c.eax + 0x4u);  // 000BD657 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD6EB;  // 000BD65C jz 0x000BD6EB
    c.edx = R32(c.edx + 0x154u);  // 000BD662 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BD6EB;  // 000BD66A jz 0x000BD6EB
    c.eax = R32(c.eax + 0x154u);  // 000BD66C mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BD6EB;  // 000BD674 jz 0x000BD6EB
    if (c.edx == c.eax) goto loc_000BD6EB;  // 000BD678 jz 0x000BD6EB
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD67A mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BD6B8;  // 000BD680 jl 0x000BD6B8
    c.ecx = R32(c.edx + 0x28u);  // 000BD682 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BD685 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BD688 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BD68B mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BD68E mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BD691 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD694 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BD696 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BD699 mov esi, eax
    goto loc_000BD6A0;  // 000BD69B jmp 0x000BD6A0
loc_000BD6A0:
    c.ecx = R32(c.esi + 0x20u);  // 000BD6A0 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BD6A3 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BD6A9 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD6A0;  // 000BD6AE jnz 0x000BD6A0
    W32(c.eax + 0x28u, c.ebp);  // 000BD6B0 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BD6B3 mov [eax+0x2C], ebp
    goto loc_000BD6E7;  // 000BD6B6 jmp 0x000BD6E7
loc_000BD6B8:
    c.ecx = R32(c.eax + 0x28u);  // 000BD6B8 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BD6BB mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BD6BE mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BD6C1 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BD6C4 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD6C7 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD6CA add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BD6CC mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BD6CF mov esi, edx
loc_000BD6D1:
    c.ecx = R32(c.esi + 0x20u);  // 000BD6D1 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BD6D4 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BD6DA mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD6D1;  // 000BD6DF jnz 0x000BD6D1
    W32(c.edx + 0x28u, c.ebp);  // 000BD6E1 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BD6E4 mov [edx+0x2C], ebp
loc_000BD6E7:
    c.ecx = R32(c.esp + 0x10u);  // 000BD6E7 mov ecx, [esp+0x10]
loc_000BD6EB:
    c.edi = c.edi + 0x4u;  // 000BD6EB add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD630;  // 000BD6F0 jnz 0x000BD630
loc_000BD6F6:
    c.edi = R32(c.ecx + 0x254u);  // 000BD6F6 mov edi, [ecx+0x254]
    c.edx = R32(c.ecx + 0x260u);  // 000BD6FC mov edx, [ecx+0x260]
    c.eax = c.edi;  // 000BD702 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD704 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BD7D6;  // 000BD709 jz 0x000BD7D6
loc_000BD710:
    c.eax = R32(c.edi);  // 000BD710 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD712 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD716 jz 0x000BD71E
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD718 inc [edx+0x158]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD71E mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BD723 jz 0x000BD72B
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000BD725 inc [eax+0x158]
    }
    c.eax = R32(c.edi);  // 000BD72B mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD72D mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BD7CB;  // 000BD731 jz 0x000BD7CB
    c.eax = R32(c.eax + 0x4u);  // 000BD737 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD7CB;  // 000BD73C jz 0x000BD7CB
    c.edx = R32(c.edx + 0x154u);  // 000BD742 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BD7CB;  // 000BD74A jz 0x000BD7CB
    c.eax = R32(c.eax + 0x154u);  // 000BD74C mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BD7CB;  // 000BD754 jz 0x000BD7CB
    if (c.edx == c.eax) goto loc_000BD7CB;  // 000BD758 jz 0x000BD7CB
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD75A mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BD798;  // 000BD760 jl 0x000BD798
    c.ecx = R32(c.edx + 0x28u);  // 000BD762 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BD765 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BD768 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BD76B mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BD76E mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BD771 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD774 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BD776 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BD779 mov esi, eax
    goto loc_000BD780;  // 000BD77B jmp 0x000BD780
loc_000BD780:
    c.ecx = R32(c.esi + 0x20u);  // 000BD780 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BD783 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BD789 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD780;  // 000BD78E jnz 0x000BD780
    W32(c.eax + 0x28u, c.ebp);  // 000BD790 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BD793 mov [eax+0x2C], ebp
    goto loc_000BD7C7;  // 000BD796 jmp 0x000BD7C7
loc_000BD798:
    c.ecx = R32(c.eax + 0x28u);  // 000BD798 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BD79B mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BD79E mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BD7A1 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BD7A4 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD7A7 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD7AA add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BD7AC mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BD7AF mov esi, edx
loc_000BD7B1:
    c.ecx = R32(c.esi + 0x20u);  // 000BD7B1 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BD7B4 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BD7BA mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD7B1;  // 000BD7BF jnz 0x000BD7B1
    W32(c.edx + 0x28u, c.ebp);  // 000BD7C1 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BD7C4 mov [edx+0x2C], ebp
loc_000BD7C7:
    c.ecx = R32(c.esp + 0x10u);  // 000BD7C7 mov ecx, [esp+0x10]
loc_000BD7CB:
    c.edi = c.edi + 0x4u;  // 000BD7CB add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD710;  // 000BD7D0 jnz 0x000BD710
loc_000BD7D6:
    c.edi = R32(c.ecx + 0x268u);  // 000BD7D6 mov edi, [ecx+0x268]
    c.edx = R32(c.ecx + 0x274u);  // 000BD7DC mov edx, [ecx+0x274]
    c.eax = c.edi;  // 000BD7E2 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD7E4 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BD8B6;  // 000BD7E9 jz 0x000BD8B6
loc_000BD7F0:
    c.eax = R32(c.edi);  // 000BD7F0 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD7F2 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD7F6 jz 0x000BD7FE
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD7F8 inc [edx+0x158]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD7FE mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BD803 jz 0x000BD80B
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000BD805 inc [eax+0x158]
    }
    c.eax = R32(c.edi);  // 000BD80B mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD80D mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BD8AB;  // 000BD811 jz 0x000BD8AB
    c.eax = R32(c.eax + 0x4u);  // 000BD817 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD8AB;  // 000BD81C jz 0x000BD8AB
    c.edx = R32(c.edx + 0x154u);  // 000BD822 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BD8AB;  // 000BD82A jz 0x000BD8AB
    c.eax = R32(c.eax + 0x154u);  // 000BD82C mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BD8AB;  // 000BD834 jz 0x000BD8AB
    if (c.edx == c.eax) goto loc_000BD8AB;  // 000BD838 jz 0x000BD8AB
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD83A mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BD878;  // 000BD840 jl 0x000BD878
    c.ecx = R32(c.edx + 0x28u);  // 000BD842 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BD845 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BD848 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BD84B mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BD84E mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BD851 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD854 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BD856 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BD859 mov esi, eax
    goto loc_000BD860;  // 000BD85B jmp 0x000BD860
loc_000BD860:
    c.ecx = R32(c.esi + 0x20u);  // 000BD860 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BD863 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BD869 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD860;  // 000BD86E jnz 0x000BD860
    W32(c.eax + 0x28u, c.ebp);  // 000BD870 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BD873 mov [eax+0x2C], ebp
    goto loc_000BD8A7;  // 000BD876 jmp 0x000BD8A7
loc_000BD878:
    c.ecx = R32(c.eax + 0x28u);  // 000BD878 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BD87B mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BD87E mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BD881 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BD884 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD887 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD88A add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BD88C mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BD88F mov esi, edx
loc_000BD891:
    c.ecx = R32(c.esi + 0x20u);  // 000BD891 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BD894 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BD89A mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD891;  // 000BD89F jnz 0x000BD891
    W32(c.edx + 0x28u, c.ebp);  // 000BD8A1 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BD8A4 mov [edx+0x2C], ebp
loc_000BD8A7:
    c.ecx = R32(c.esp + 0x10u);  // 000BD8A7 mov ecx, [esp+0x10]
loc_000BD8AB:
    c.edi = c.edi + 0x4u;  // 000BD8AB add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD7F0;  // 000BD8B0 jnz 0x000BD7F0
loc_000BD8B6:
    c.edi = R32(c.ecx + 0x27Cu);  // 000BD8B6 mov edi, [ecx+0x27C]
    c.edx = R32(c.ecx + 0x288u);  // 000BD8BC mov edx, [ecx+0x288]
    c.eax = c.edi;  // 000BD8C2 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD8C4 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BD996;  // 000BD8C9 jz 0x000BD996
loc_000BD8D0:
    c.eax = R32(c.edi);  // 000BD8D0 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD8D2 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD8D6 jz 0x000BD8DE
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD8D8 inc [edx+0x158]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD8DE mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BD8E3 jz 0x000BD8EB
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000BD8E5 inc [eax+0x158]
    }
    c.eax = R32(c.edi);  // 000BD8EB mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD8ED mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BD98B;  // 000BD8F1 jz 0x000BD98B
    c.eax = R32(c.eax + 0x4u);  // 000BD8F7 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD98B;  // 000BD8FC jz 0x000BD98B
    c.edx = R32(c.edx + 0x154u);  // 000BD902 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BD98B;  // 000BD90A jz 0x000BD98B
    c.eax = R32(c.eax + 0x154u);  // 000BD90C mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BD98B;  // 000BD914 jz 0x000BD98B
    if (c.edx == c.eax) goto loc_000BD98B;  // 000BD918 jz 0x000BD98B
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD91A mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BD958;  // 000BD920 jl 0x000BD958
    c.ecx = R32(c.edx + 0x28u);  // 000BD922 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BD925 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BD928 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BD92B mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BD92E mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BD931 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD934 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BD936 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BD939 mov esi, eax
    goto loc_000BD940;  // 000BD93B jmp 0x000BD940
loc_000BD940:
    c.ecx = R32(c.esi + 0x20u);  // 000BD940 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BD943 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BD949 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD940;  // 000BD94E jnz 0x000BD940
    W32(c.eax + 0x28u, c.ebp);  // 000BD950 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BD953 mov [eax+0x2C], ebp
    goto loc_000BD987;  // 000BD956 jmp 0x000BD987
loc_000BD958:
    c.ecx = R32(c.eax + 0x28u);  // 000BD958 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BD95B mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BD95E mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BD961 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BD964 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BD967 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BD96A add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BD96C mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BD96F mov esi, edx
loc_000BD971:
    c.ecx = R32(c.esi + 0x20u);  // 000BD971 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BD974 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BD97A mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BD971;  // 000BD97F jnz 0x000BD971
    W32(c.edx + 0x28u, c.ebp);  // 000BD981 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BD984 mov [edx+0x2C], ebp
loc_000BD987:
    c.ecx = R32(c.esp + 0x10u);  // 000BD987 mov ecx, [esp+0x10]
loc_000BD98B:
    c.edi = c.edi + 0x4u;  // 000BD98B add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD8D0;  // 000BD990 jnz 0x000BD8D0
loc_000BD996:
    c.edi = R32(c.ecx + 0x290u);  // 000BD996 mov edi, [ecx+0x290]
    c.edx = R32(c.ecx + 0x29Cu);  // 000BD99C mov edx, [ecx+0x29C]
    c.eax = c.edi;  // 000BD9A2 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BD9A4 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BDA96;  // 000BD9A9 jz 0x000BDA96
loc_000BD9B0:
    c.eax = R32(c.edi);  // 000BD9B0 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD9B2 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD9B6 jz 0x000BD9BE
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD9B8 inc [edx+0x158]
    }
    c.edx = R32(c.eax + 0x4u);  // 000BD9BE mov edx, [eax+0x04]
    if (c.edx != c.ebp) {  // 000BD9C3 jz 0x000BD9CB
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BD9C5 inc [edx+0x158]
    }
    if ((uint32_t(R8(c.eax + 0xA4u)) & 0x1u) == 0) goto loc_000BD9ED;  // 000BD9D2 jz 0x000BD9ED
    c.edx = R32(c.eax);  // 000BD9D4 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BD9D8 jz 0x000BD9E0
        W32(c.edx + 0x15Cu, R32(c.edx + 0x15Cu) + 1u);  // 000BD9DA inc [edx+0x15C]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BD9E0 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BD9ED;  // 000BD9E5 jz 0x000BD9ED
    W32(c.eax + 0x15Cu, R32(c.eax + 0x15Cu) + 1u);  // 000BD9E7 inc [eax+0x15C]
loc_000BD9ED:
    c.eax = R32(c.edi);  // 000BD9ED mov eax, [edi]
    c.edx = R32(c.eax);  // 000BD9EF mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BDA8B;  // 000BD9F3 jz 0x000BDA8B
    c.eax = R32(c.eax + 0x4u);  // 000BD9F9 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BDA8B;  // 000BD9FE jz 0x000BDA8B
    c.edx = R32(c.edx + 0x154u);  // 000BDA04 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BDA8B;  // 000BDA0C jz 0x000BDA8B
    c.eax = R32(c.eax + 0x154u);  // 000BDA0E mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BDA8B;  // 000BDA16 jz 0x000BDA8B
    if (c.edx == c.eax) goto loc_000BDA8B;  // 000BDA1A jz 0x000BDA8B
    c.ecx = R32(c.edx + 0x2Cu);  // 000BDA1C mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BDA58;  // 000BDA22 jl 0x000BDA58
    c.ecx = R32(c.edx + 0x28u);  // 000BDA24 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BDA27 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BDA2A mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BDA2D mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BDA30 mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BDA33 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BDA36 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BDA38 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BDA3B mov esi, eax
    // 000BDA3D lea ecx, [ecx] (filler)
loc_000BDA40:
    c.ecx = R32(c.esi + 0x20u);  // 000BDA40 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BDA43 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BDA49 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BDA40;  // 000BDA4E jnz 0x000BDA40
    W32(c.eax + 0x28u, c.ebp);  // 000BDA50 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BDA53 mov [eax+0x2C], ebp
    goto loc_000BDA87;  // 000BDA56 jmp 0x000BDA87
loc_000BDA58:
    c.ecx = R32(c.eax + 0x28u);  // 000BDA58 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BDA5B mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BDA5E mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BDA61 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BDA64 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BDA67 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BDA6A add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BDA6C mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BDA6F mov esi, edx
loc_000BDA71:
    c.ecx = R32(c.esi + 0x20u);  // 000BDA71 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BDA74 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BDA7A mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BDA71;  // 000BDA7F jnz 0x000BDA71
    W32(c.edx + 0x28u, c.ebp);  // 000BDA81 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BDA84 mov [edx+0x2C], ebp
loc_000BDA87:
    c.ecx = R32(c.esp + 0x10u);  // 000BDA87 mov ecx, [esp+0x10]
loc_000BDA8B:
    c.edi = c.edi + 0x4u;  // 000BDA8B add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BD9B0;  // 000BDA90 jnz 0x000BD9B0
loc_000BDA96:
    c.edi = R32(c.ecx + 0x2A4u);  // 000BDA96 mov edi, [ecx+0x2A4]
    c.edx = R32(c.ecx + 0x2B0u);  // 000BDA9C mov edx, [ecx+0x2B0]
    c.eax = c.edi;  // 000BDAA2 mov eax, edi
    c.ebx = c.eax + c.edx * 4;  // 000BDAA4 lea ebx, [eax+edx*4]
    if (c.ebx == c.edi) goto loc_000BDB76;  // 000BDAA9 jz 0x000BDB76
loc_000BDAB0:
    c.eax = R32(c.edi);  // 000BDAB0 mov eax, [edi]
    c.edx = R32(c.eax);  // 000BDAB2 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDAB6 jz 0x000BDABE
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000BDAB8 inc [edx+0x158]
    }
    c.eax = R32(c.eax + 0x4u);  // 000BDABE mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000BDAC3 jz 0x000BDACB
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000BDAC5 inc [eax+0x158]
    }
    c.eax = R32(c.edi);  // 000BDACB mov eax, [edi]
    c.edx = R32(c.eax);  // 000BDACD mov edx, [eax]
    if (c.edx == c.ebp) goto loc_000BDB6B;  // 000BDAD1 jz 0x000BDB6B
    c.eax = R32(c.eax + 0x4u);  // 000BDAD7 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000BDB6B;  // 000BDADC jz 0x000BDB6B
    c.edx = R32(c.edx + 0x154u);  // 000BDAE2 mov edx, [edx+0x154]
    if (c.edx == c.ebp) goto loc_000BDB6B;  // 000BDAEA jz 0x000BDB6B
    c.eax = R32(c.eax + 0x154u);  // 000BDAEC mov eax, [eax+0x154]
    if (c.eax == c.ebp) goto loc_000BDB6B;  // 000BDAF4 jz 0x000BDB6B
    if (c.edx == c.eax) goto loc_000BDB6B;  // 000BDAF8 jz 0x000BDB6B
    c.ecx = R32(c.edx + 0x2Cu);  // 000BDAFA mov ecx, [edx+0x2C]
    if (int32_t(c.ecx) < int32_t(R32(c.eax + 0x2Cu))) goto loc_000BDB38;  // 000BDB00 jl 0x000BDB38
    c.ecx = R32(c.edx + 0x28u);  // 000BDB02 mov ecx, [edx+0x28]
    W32(c.ecx + 0x24u, c.eax);  // 000BDB05 mov [ecx+0x24], eax
    c.ecx = R32(c.eax + 0x28u);  // 000BDB08 mov ecx, [eax+0x28]
    c.esi = R32(c.edx + 0x2Cu);  // 000BDB0B mov esi, [edx+0x2C]
    W32(c.edx + 0x28u, c.ecx);  // 000BDB0E mov [edx+0x28], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 000BDB11 mov ecx, [eax+0x2C]
    c.esi = c.esi + c.ecx;  // 000BDB14 add esi, ecx
    W32(c.edx + 0x2Cu, c.esi);  // 000BDB16 mov [edx+0x2C], esi
    c.esi = c.eax;  // 000BDB19 mov esi, eax
    goto loc_000BDB20;  // 000BDB1B jmp 0x000BDB20
loc_000BDB20:
    c.ecx = R32(c.esi + 0x20u);  // 000BDB20 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.edx);  // 000BDB23 mov [ecx+0x154], edx
    c.esi = R32(c.esi + 0x24u);  // 000BDB29 mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BDB20;  // 000BDB2E jnz 0x000BDB20
    W32(c.eax + 0x28u, c.ebp);  // 000BDB30 mov [eax+0x28], ebp
    W32(c.eax + 0x2Cu, c.ebp);  // 000BDB33 mov [eax+0x2C], ebp
    goto loc_000BDB67;  // 000BDB36 jmp 0x000BDB67
loc_000BDB38:
    c.ecx = R32(c.eax + 0x28u);  // 000BDB38 mov ecx, [eax+0x28]
    W32(c.ecx + 0x24u, c.edx);  // 000BDB3B mov [ecx+0x24], edx
    c.ecx = R32(c.edx + 0x28u);  // 000BDB3E mov ecx, [edx+0x28]
    c.esi = R32(c.eax + 0x2Cu);  // 000BDB41 mov esi, [eax+0x2C]
    W32(c.eax + 0x28u, c.ecx);  // 000BDB44 mov [eax+0x28], ecx
    c.ecx = R32(c.edx + 0x2Cu);  // 000BDB47 mov ecx, [edx+0x2C]
    c.esi = c.esi + c.ecx;  // 000BDB4A add esi, ecx
    W32(c.eax + 0x2Cu, c.esi);  // 000BDB4C mov [eax+0x2C], esi
    c.esi = c.edx;  // 000BDB4F mov esi, edx
loc_000BDB51:
    c.ecx = R32(c.esi + 0x20u);  // 000BDB51 mov ecx, [esi+0x20]
    W32(c.ecx + 0x154u, c.eax);  // 000BDB54 mov [ecx+0x154], eax
    c.esi = R32(c.esi + 0x24u);  // 000BDB5A mov esi, [esi+0x24]
    if (c.esi != c.ebp) goto loc_000BDB51;  // 000BDB5F jnz 0x000BDB51
    W32(c.edx + 0x28u, c.ebp);  // 000BDB61 mov [edx+0x28], ebp
    W32(c.edx + 0x2Cu, c.ebp);  // 000BDB64 mov [edx+0x2C], ebp
loc_000BDB67:
    c.ecx = R32(c.esp + 0x10u);  // 000BDB67 mov ecx, [esp+0x10]
loc_000BDB6B:
    c.edi = c.edi + 0x4u;  // 000BDB6B add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BDAB0;  // 000BDB70 jnz 0x000BDAB0
loc_000BDB76:
    c.esi = R32(c.esp + 0x18u);  // 000BDB76 mov esi, [esp+0x18]
    W32(c.esi, c.ebp);  // 000BDB7A mov [esi], ebp
    c.edx = R32(c.ecx + 0x1D0u);  // 000BDB7C mov edx, [ecx+0x1D0]
    c.eax = R32(c.ecx + 0x1C8u);  // 000BDB82 mov eax, [ecx+0x1C8]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3Cu));  // 000BDB88 imul edx, edx, 0x3C
    c.ebx = c.eax;  // 000BDB8B mov ebx, eax
    c.edx = c.edx + c.ebx;  // 000BDB8D add edx, ebx
    if (c.edx == c.eax) goto loc_000BDBBD;  // 000BDB91 jz 0x000BDBBD
loc_000BDB93:
    if (int32_t(R32(c.eax + 0x2Cu)) > int32_t(c.ebp)) {  // 000BDB96 jle 0x000BDBB6
        c.edi = R32(c.esi);  // 000BDB98 mov edi, [esi]
        W32(c.eax + 0x38u, c.edi);  // 000BDB9A mov [eax+0x38], edi
        W32(c.esi, c.eax);  // 000BDB9D mov [esi], eax
        W32(c.eax, c.ebp);  // 000BDB9F mov [eax], ebp
        W32(c.eax + 0x4u, c.ebp);  // 000BDBA1 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.ebp);  // 000BDBA4 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebp);  // 000BDBA7 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ebp);  // 000BDBAA mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.ebp);  // 000BDBAD mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebp);  // 000BDBB0 mov [eax+0x18], ebp
        W32(c.eax + 0x1Cu, c.ebp);  // 000BDBB3 mov [eax+0x1C], ebp
    }
    c.eax = c.eax + 0x3Cu;  // 000BDBB6 add eax, 0x3C
    if (c.eax != c.edx) goto loc_000BDB93;  // 000BDBBB jnz 0x000BDB93
loc_000BDBBD:
    c.esi = R32(c.ecx + 0x200u);  // 000BDBBD mov esi, [ecx+0x200]
    c.edx = R32(c.ecx + 0x20Cu);  // 000BDBC3 mov edx, [ecx+0x20C]
    c.eax = c.esi;  // 000BDBC9 mov eax, esi
    c.edi = c.eax + c.edx * 4;  // 000BDBCB lea edi, [eax+edx*4]
    if (c.edi == c.esi) goto loc_000BDBFB;  // 000BDBD0 jz 0x000BDBFB
loc_000BDBD2:
    c.eax = R32(c.esi);  // 000BDBD2 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDBD4 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDBD8 jz 0x000BDBE4
        c.edx = R32(c.edx + 0x154u);  // 000BDBDA mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDBED;  // 000BDBE2 jnz 0x000BDBED
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDBE4 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDBE7 mov edx, [edx+0x154]
loc_000BDBED:
    c.ebx = R32(c.edx);  // 000BDBED mov ebx, [edx]
    c.esi = c.esi + 0x4u;  // 000BDBEF add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDBF4 mov [eax+0x08], ebx
    W32(c.edx, c.eax);  // 000BDBF7 mov [edx], eax
    if (ua != ub) goto loc_000BDBD2;  // 000BDBF9 jnz 0x000BDBD2
loc_000BDBFB:
    c.esi = R32(c.ecx + 0x22Cu);  // 000BDBFB mov esi, [ecx+0x22C]
    c.eax = R32(c.ecx + 0x238u);  // 000BDC01 mov eax, [ecx+0x238]
    c.edx = c.esi;  // 000BDC07 mov edx, esi
    c.edi = c.edx + c.eax * 4;  // 000BDC09 lea edi, [edx+eax*4]
    if (c.edi == c.esi) goto loc_000BDC3B;  // 000BDC0E jz 0x000BDC3B
loc_000BDC10:
    c.eax = R32(c.esi);  // 000BDC10 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDC12 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDC16 jz 0x000BDC22
        c.edx = R32(c.edx + 0x154u);  // 000BDC18 mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDC2B;  // 000BDC20 jnz 0x000BDC2B
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDC22 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDC25 mov edx, [edx+0x154]
loc_000BDC2B:
    c.ebx = R32(c.edx + 0x4u);  // 000BDC2B mov ebx, [edx+0x04]
    c.esi = c.esi + 0x4u;  // 000BDC2E add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDC33 mov [eax+0x08], ebx
    W32(c.edx + 0x4u, c.eax);  // 000BDC36 mov [edx+0x04], eax
    if (ua != ub) goto loc_000BDC10;  // 000BDC39 jnz 0x000BDC10
loc_000BDC3B:
    c.esi = R32(c.ecx + 0x240u);  // 000BDC3B mov esi, [ecx+0x240]
    c.eax = R32(c.ecx + 0x24Cu);  // 000BDC41 mov eax, [ecx+0x24C]
    c.edx = c.esi;  // 000BDC47 mov edx, esi
    c.edi = c.edx + c.eax * 4;  // 000BDC49 lea edi, [edx+eax*4]
    if (c.edi == c.esi) goto loc_000BDC7B;  // 000BDC4E jz 0x000BDC7B
loc_000BDC50:
    c.eax = R32(c.esi);  // 000BDC50 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDC52 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDC56 jz 0x000BDC62
        c.edx = R32(c.edx + 0x154u);  // 000BDC58 mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDC6B;  // 000BDC60 jnz 0x000BDC6B
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDC62 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDC65 mov edx, [edx+0x154]
loc_000BDC6B:
    c.ebx = R32(c.edx + 0x8u);  // 000BDC6B mov ebx, [edx+0x08]
    c.esi = c.esi + 0x4u;  // 000BDC6E add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDC73 mov [eax+0x08], ebx
    W32(c.edx + 0x8u, c.eax);  // 000BDC76 mov [edx+0x08], eax
    if (ua != ub) goto loc_000BDC50;  // 000BDC79 jnz 0x000BDC50
loc_000BDC7B:
    c.esi = R32(c.ecx + 0x254u);  // 000BDC7B mov esi, [ecx+0x254]
    c.eax = R32(c.ecx + 0x260u);  // 000BDC81 mov eax, [ecx+0x260]
    c.edx = c.esi;  // 000BDC87 mov edx, esi
    c.edi = c.edx + c.eax * 4;  // 000BDC89 lea edi, [edx+eax*4]
    if (c.edi == c.esi) goto loc_000BDCBB;  // 000BDC8E jz 0x000BDCBB
loc_000BDC90:
    c.eax = R32(c.esi);  // 000BDC90 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDC92 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDC96 jz 0x000BDCA2
        c.edx = R32(c.edx + 0x154u);  // 000BDC98 mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDCAB;  // 000BDCA0 jnz 0x000BDCAB
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDCA2 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDCA5 mov edx, [edx+0x154]
loc_000BDCAB:
    c.ebx = R32(c.edx + 0xCu);  // 000BDCAB mov ebx, [edx+0x0C]
    c.esi = c.esi + 0x4u;  // 000BDCAE add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDCB3 mov [eax+0x08], ebx
    W32(c.edx + 0xCu, c.eax);  // 000BDCB6 mov [edx+0x0C], eax
    if (ua != ub) goto loc_000BDC90;  // 000BDCB9 jnz 0x000BDC90
loc_000BDCBB:
    c.esi = R32(c.ecx + 0x268u);  // 000BDCBB mov esi, [ecx+0x268]
    c.eax = R32(c.ecx + 0x274u);  // 000BDCC1 mov eax, [ecx+0x274]
    c.edx = c.esi;  // 000BDCC7 mov edx, esi
    c.edi = c.edx + c.eax * 4;  // 000BDCC9 lea edi, [edx+eax*4]
    if (c.edi == c.esi) goto loc_000BDCFB;  // 000BDCCE jz 0x000BDCFB
loc_000BDCD0:
    c.eax = R32(c.esi);  // 000BDCD0 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDCD2 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDCD6 jz 0x000BDCE2
        c.edx = R32(c.edx + 0x154u);  // 000BDCD8 mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDCEB;  // 000BDCE0 jnz 0x000BDCEB
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDCE2 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDCE5 mov edx, [edx+0x154]
loc_000BDCEB:
    c.ebx = R32(c.edx + 0x10u);  // 000BDCEB mov ebx, [edx+0x10]
    c.esi = c.esi + 0x4u;  // 000BDCEE add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDCF3 mov [eax+0x08], ebx
    W32(c.edx + 0x10u, c.eax);  // 000BDCF6 mov [edx+0x10], eax
    if (ua != ub) goto loc_000BDCD0;  // 000BDCF9 jnz 0x000BDCD0
loc_000BDCFB:
    c.esi = R32(c.ecx + 0x27Cu);  // 000BDCFB mov esi, [ecx+0x27C]
    c.eax = R32(c.ecx + 0x288u);  // 000BDD01 mov eax, [ecx+0x288]
    c.edx = c.esi;  // 000BDD07 mov edx, esi
    c.edi = c.edx + c.eax * 4;  // 000BDD09 lea edi, [edx+eax*4]
    if (c.edi == c.esi) goto loc_000BDD3B;  // 000BDD0E jz 0x000BDD3B
loc_000BDD10:
    c.eax = R32(c.esi);  // 000BDD10 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDD12 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDD16 jz 0x000BDD22
        c.edx = R32(c.edx + 0x154u);  // 000BDD18 mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDD2B;  // 000BDD20 jnz 0x000BDD2B
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDD22 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDD25 mov edx, [edx+0x154]
loc_000BDD2B:
    c.ebx = R32(c.edx + 0x14u);  // 000BDD2B mov ebx, [edx+0x14]
    c.esi = c.esi + 0x4u;  // 000BDD2E add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDD33 mov [eax+0x08], ebx
    W32(c.edx + 0x14u, c.eax);  // 000BDD36 mov [edx+0x14], eax
    if (ua != ub) goto loc_000BDD10;  // 000BDD39 jnz 0x000BDD10
loc_000BDD3B:
    c.esi = R32(c.ecx + 0x290u);  // 000BDD3B mov esi, [ecx+0x290]
    c.eax = R32(c.ecx + 0x29Cu);  // 000BDD41 mov eax, [ecx+0x29C]
    c.edx = c.esi;  // 000BDD47 mov edx, esi
    c.edi = c.edx + c.eax * 4;  // 000BDD49 lea edi, [edx+eax*4]
    if (c.edi == c.esi) goto loc_000BDD7B;  // 000BDD4E jz 0x000BDD7B
loc_000BDD50:
    c.eax = R32(c.esi);  // 000BDD50 mov eax, [esi]
    c.edx = R32(c.eax);  // 000BDD52 mov edx, [eax]
    if (c.edx != c.ebp) {  // 000BDD56 jz 0x000BDD62
        c.edx = R32(c.edx + 0x154u);  // 000BDD58 mov edx, [edx+0x154]
        if (c.edx != c.ebp) goto loc_000BDD6B;  // 000BDD60 jnz 0x000BDD6B
    }
    c.edx = R32(c.eax + 0x4u);  // 000BDD62 mov edx, [eax+0x04]
    c.edx = R32(c.edx + 0x154u);  // 000BDD65 mov edx, [edx+0x154]
loc_000BDD6B:
    c.ebx = R32(c.edx + 0x18u);  // 000BDD6B mov ebx, [edx+0x18]
    c.esi = c.esi + 0x4u;  // 000BDD6E add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.eax + 0x8u, c.ebx);  // 000BDD73 mov [eax+0x08], ebx
    W32(c.edx + 0x18u, c.eax);  // 000BDD76 mov [edx+0x18], eax
    if (ua != ub) goto loc_000BDD50;  // 000BDD79 jnz 0x000BDD50
loc_000BDD7B:
    c.edx = R32(c.ecx + 0x2A4u);  // 000BDD7B mov edx, [ecx+0x2A4]
    c.eax = R32(c.ecx + 0x2B0u);  // 000BDD81 mov eax, [ecx+0x2B0]
    c.ecx = c.edx;  // 000BDD87 mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000BDD89 lea esi, [ecx+eax*4]
    ua = c.esi; ub = c.edx;
    c.ebx = Pop(c);  // 000BDD8E pop ebx
    if (ua == ub) goto loc_000BDDBC;  // 000BDD8F jz 0x000BDDBC
loc_000BDD91:
    c.eax = R32(c.edx);  // 000BDD91 mov eax, [edx]
    c.ecx = R32(c.eax);  // 000BDD93 mov ecx, [eax]
    if (c.ecx != c.ebp) {  // 000BDD97 jz 0x000BDDA3
        c.ecx = R32(c.ecx + 0x154u);  // 000BDD99 mov ecx, [ecx+0x154]
        if (c.ecx != c.ebp) goto loc_000BDDAC;  // 000BDDA1 jnz 0x000BDDAC
    }
    c.ecx = R32(c.eax + 0x4u);  // 000BDDA3 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x154u);  // 000BDDA6 mov ecx, [ecx+0x154]
loc_000BDDAC:
    c.edi = R32(c.ecx + 0x1Cu);  // 000BDDAC mov edi, [ecx+0x1C]
    c.edx = c.edx + 0x4u;  // 000BDDAF add edx, 0x04
    ua = c.edx; ub = c.esi;
    W32(c.eax + 0x8u, c.edi);  // 000BDDB4 mov [eax+0x08], edi
    W32(c.ecx + 0x1Cu, c.eax);  // 000BDDB7 mov [ecx+0x1C], eax
    if (ua != ub) goto loc_000BDD91;  // 000BDDBA jnz 0x000BDD91
loc_000BDDBC:
    c.edi = Pop(c);  // 000BDDBC pop edi
    c.esi = Pop(c);  // 000BDDBD pop esi
    c.ebp = Pop(c);  // 000BDDBE pop ebp
    c.ecx = Pop(c);  // 000BDDBF pop ecx
    return Ret(c, 0x4);  // 000BDDC0 ret 0x04
}

// PhysJoint_BuildEffectiveMass (000C0E80): (ecx the joint) the joint's 3 by 3 effective mass: for each world axis the cross product with both anchors (+0x10, +0x20) taken through the bodies' inverse inertia (PhysBody_MulInvInertia, kept at +0x30 to +0x80), the inverse masses added, and the matrix inverted
void PhysJoint_BuildEffectiveMass(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000C0E80 push ebp
    c.ebp = c.esp;  // 000C0E81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C0E83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 000C0E86 sub esp, 0x74
    c.xmm[1] = M128(0x7CE250u);  // 000C0E89 movaps xmm1, [0x007CE250]
    Push(c, c.ebx);  // 000C0E90 push ebx
    Push(c, c.esi);  // 000C0E91 push esi
    c.esi = c.ecx;  // 000C0E92 mov esi, ecx
    c.ecx = R32(c.esi + 0x130u);  // 000C0E94 mov ecx, [esi+0x130]
    c.xmm[0] = M128(c.esi + 0x10u);  // 000C0E9A movaps xmm0, [esi+0x10]
    c.edx = R32(c.ecx + 0x34u);  // 000C0E9E mov edx, [ecx+0x34]
    Push(c, c.edi);  // 000C0EA1 push edi
    c.eax = c.esp + 0x40u;  // 000C0EA2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 000C0EA6 push eax
    c.xmm[2] = c.xmm[0];  // 000C0EA7 movaps xmm2, xmm0
    Push(c, c.edx);  // 000C0EAA push edx
    c.eax = c.esp + 0x38u;  // 000C0EAB lea eax, [esp+0x38]
    ShufPs(c.xmm[2], c.xmm[0], 0xD8u);  // 000C0EAF shufps xmm2, xmm0, 0xD8
    MulPs(c.xmm[2], c.xmm[1]);  // 000C0EB3 mulps xmm2, xmm1
    Push(c, c.eax);  // 000C0EB6 push eax
    M128(c.esp + 0x4Cu) = c.xmm[2];  // 000C0EB7 movaps [esp+0x4C], xmm2
    CallAt(c, 0x000C0540, 0x000C0EC1);  // 000C0EBC call 0x000C0540
    c.edi = R32(c.eax);  // 000C0EC1 mov edi, [eax]
    c.ecx = c.esi + 0x30u;  // 000C0EC3 lea ecx, [esi+0x30]
    c.edx = c.ecx;  // 000C0EC6 mov edx, ecx
    W32(c.edx, c.edi);  // 000C0EC8 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 000C0ECA mov edi, [eax+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000C0ECD mov [edx+0x04], edi
    c.edi = R32(c.eax + 0x8u);  // 000C0ED0 mov edi, [eax+0x08]
    W32(c.edx + 0x8u, c.edi);  // 000C0ED3 mov [edx+0x08], edi
    c.eax = R32(c.eax + 0xCu);  // 000C0ED6 mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000C0ED9 mov [edx+0x0C], eax
    c.xmm[1] = M128(c.esi + 0x10u);  // 000C0EDC movaps xmm1, [esi+0x10]
    c.xmm[0] = M128(c.ecx);  // 000C0EE0 movaps xmm0, [ecx]
    c.eax = R32(c.esi + 0x130u);  // 000C0EE3 mov eax, [esi+0x130]
    c.edx = R32(c.eax + 0x34u);  // 000C0EE9 mov edx, [eax+0x34]
    c.xmm[2] = c.xmm[0];  // 000C0EEC movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C0EEF shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 000C0EF3 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000C0EF6 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000C0EF9 shufps xmm3, xmm1, 0xC9
    LoadSS(c, 1, R32(c.eax + 0x30u));  // 000C0EFD movss xmm1, dword ptr [eax+0x30]
    MulPs(c.xmm[0], c.xmm[3]);  // 000C0F02 mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 000C0F05 subps xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 000C0F08 xorps xmm2, xmm2
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 000C0F0B movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 000C0F11 movss [esp+0x20], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000C0F17 movss [esp+0x28], xmm1
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000C0F1D movss [esp+0x1C], xmm1
    c.xmm[1] = M128(c.esp + 0x1Cu);  // 000C0F23 movaps xmm1, [esp+0x1C]
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000C0F28 shufps xmm0, xmm0, 0xC9
    AddPs(c.xmm[1], c.xmm[0]);  // 000C0F2C addps xmm1, xmm0
    c.xmm[0] = M128(c.esi + 0x10u);  // 000C0F2F movaps xmm0, [esi+0x10]
    c.ecx = c.esp + 0x3Cu;  // 000C0F33 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 000C0F37 push ecx
    M128(c.esp + 0x50u) = c.xmm[1];  // 000C0F38 movaps [esp+0x50], xmm1
    c.xmm[1] = M128(0x7CE260u);  // 000C0F3D movaps xmm1, [0x007CE260]
    c.xmm[2] = c.xmm[0];  // 000C0F44 movaps xmm2, xmm0
    Push(c, c.edx);  // 000C0F47 push edx
    c.eax = c.esp + 0x34u;  // 000C0F48 lea eax, [esp+0x34]
    ShufPs(c.xmm[2], c.xmm[0], 0xC6u);  // 000C0F4C shufps xmm2, xmm0, 0xC6
    MulPs(c.xmm[2], c.xmm[1]);  // 000C0F50 mulps xmm2, xmm1
    Push(c, c.eax);  // 000C0F53 push eax
    M128(c.esp + 0x48u) = c.xmm[2];  // 000C0F54 movaps [esp+0x48], xmm2
    CallAt(c, 0x000C0540, 0x000C0F5E);  // 000C0F59 call 0x000C0540
    c.edi = R32(c.eax);  // 000C0F5E mov edi, [eax]
    c.ecx = c.esi + 0x50u;  // 000C0F60 lea ecx, [esi+0x50]
    c.edx = c.ecx;  // 000C0F63 mov edx, ecx
    W32(c.edx, c.edi);  // 000C0F65 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 000C0F67 mov edi, [eax+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000C0F6A mov [edx+0x04], edi
    c.edi = R32(c.eax + 0x8u);  // 000C0F6D mov edi, [eax+0x08]
    W32(c.edx + 0x8u, c.edi);  // 000C0F70 mov [edx+0x08], edi
    c.eax = R32(c.eax + 0xCu);  // 000C0F73 mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000C0F76 mov [edx+0x0C], eax
    c.xmm[0] = M128(c.ecx);  // 000C0F79 movaps xmm0, [ecx]
    c.xmm[1] = M128(c.esi + 0x10u);  // 000C0F7C movaps xmm1, [esi+0x10]
    c.xmm[2] = c.xmm[0];  // 000C0F80 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C0F83 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000C0F87 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000C0F8A shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[3]);  // 000C0F8E mulps xmm0, xmm3
    MulPs(c.xmm[2], c.xmm[1]);  // 000C0F91 mulps xmm2, xmm1
    SubPs(c.xmm[0], c.xmm[2]);  // 000C0F94 subps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000C0F97 shufps xmm0, xmm0, 0xC9
    c.eax = R32(c.esi + 0x130u);  // 000C0F9B mov eax, [esi+0x130]
    c.xmm[1] = X86Xmm{};  // 000C0FA1 xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.eax + 0x30u));  // 000C0FA4 movss xmm2, dword ptr [eax+0x30]
    c.edx = R32(c.eax + 0x34u);  // 000C0FA9 mov edx, [eax+0x34]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 000C0FAC movss [esp+0x2C], xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000C0FB2 movss [esp+0x34], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 000C0FB8 movss [esp+0x30], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000C0FBE movss [esp+0x28], xmm1
    c.xmm[1] = M128(c.esp + 0x28u);  // 000C0FC4 movaps xmm1, [esp+0x28]
    AddPs(c.xmm[1], c.xmm[0]);  // 000C0FC9 addps xmm1, xmm0
    c.xmm[0] = M128(c.esi + 0x10u);  // 000C0FCC movaps xmm0, [esi+0x10]
    c.ecx = c.esp + 0x38u;  // 000C0FD0 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 000C0FD4 push ecx
    M128(c.esp + 0x4Cu) = c.xmm[1];  // 000C0FD5 movaps [esp+0x4C], xmm1
    c.xmm[1] = M128(0x7CE270u);  // 000C0FDA movaps xmm1, [0x007CE270]
    c.xmm[2] = c.xmm[0];  // 000C0FE1 movaps xmm2, xmm0
    Push(c, c.edx);  // 000C0FE4 push edx
    c.eax = c.esp + 0x70u;  // 000C0FE5 lea eax, [esp+0x70]
    ShufPs(c.xmm[2], c.xmm[0], 0xE1u);  // 000C0FE9 shufps xmm2, xmm0, 0xE1
    MulPs(c.xmm[2], c.xmm[1]);  // 000C0FED mulps xmm2, xmm1
    Push(c, c.eax);  // 000C0FF0 push eax
    M128(c.esp + 0x44u) = c.xmm[2];  // 000C0FF1 movaps [esp+0x44], xmm2
    CallAt(c, 0x000C0540, 0x000C0FFB);  // 000C0FF6 call 0x000C0540
    c.edi = R32(c.eax);  // 000C0FFB mov edi, [eax]
    c.ecx = c.esi + 0x70u;  // 000C0FFD lea ecx, [esi+0x70]
    c.edx = c.ecx;  // 000C1000 mov edx, ecx
    W32(c.edx, c.edi);  // 000C1002 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 000C1004 mov edi, [eax+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000C1007 mov [edx+0x04], edi
    c.edi = R32(c.eax + 0x8u);  // 000C100A mov edi, [eax+0x08]
    W32(c.edx + 0x8u, c.edi);  // 000C100D mov [edx+0x08], edi
    c.eax = R32(c.eax + 0xCu);  // 000C1010 mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000C1013 mov [edx+0x0C], eax
    c.xmm[1] = M128(c.esi + 0x10u);  // 000C1016 movaps xmm1, [esi+0x10]
    c.xmm[0] = M128(c.ecx);  // 000C101A movaps xmm0, [ecx]
    c.ecx = R32(c.esi + 0x130u);  // 000C101D mov ecx, [esi+0x130]
    c.eax = R32(c.esi + 0x134u);  // 000C1023 mov eax, [esi+0x134]
    c.xmm[2] = c.xmm[0];  // 000C1029 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C102C shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 000C1030 movaps xmm3, xmm1
    MulPs(c.xmm[2], c.xmm[1]);  // 000C1033 mulps xmm2, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000C1036 shufps xmm3, xmm1, 0xC9
    c.xmm[1] = X86Xmm{};  // 000C103A xorps xmm1, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000C103D mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 000C1040 subps xmm0, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x30u));  // 000C1043 movss xmm2, dword ptr [ecx+0x30]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000C1048 movss [esp+0x40], xmm1
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000C104E movss [esp+0x38], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000C1054 movss [esp+0x34], xmm1
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 000C105A movss [esp+0x3C], xmm2
    c.xmm[1] = M128(c.esp + 0x34u);  // 000C1060 movaps xmm1, [esp+0x34]
    c.esp = c.esp + 0x24u;  // 000C1065 add esp, 0x24
    ua = c.eax;
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000C106A shufps xmm0, xmm0, 0xC9
    AddPs(c.xmm[1], c.xmm[0]);  // 000C106E addps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 000C1071 movaps [esp+0x20], xmm1
    if (ua != 0) {  // 000C1076 jz 0x000C1279
        c.xmm[0] = M128(c.esi + 0x20u);  // 000C107C movaps xmm0, [esi+0x20]
        c.eax = R32(c.eax + 0x34u);  // 000C1080 mov eax, [eax+0x34]
        c.xmm[1] = M128(0x7CE250u);  // 000C1083 movaps xmm1, [0x007CE250]
        c.edx = c.esp + 0x10u;  // 000C108A lea edx, [esp+0x10]
        Push(c, c.edx);  // 000C108E push edx
        c.xmm[2] = c.xmm[0];  // 000C108F movaps xmm2, xmm0
        Push(c, c.eax);  // 000C1092 push eax
        c.ecx = c.esp + 0x58u;  // 000C1093 lea ecx, [esp+0x58]
        ShufPs(c.xmm[2], c.xmm[0], 0xD8u);  // 000C1097 shufps xmm2, xmm0, 0xD8
        MulPs(c.xmm[2], c.xmm[1]);  // 000C109B mulps xmm2, xmm1
        Push(c, c.ecx);  // 000C109E push ecx
        M128(c.esp + 0x1Cu) = c.xmm[2];  // 000C109F movaps [esp+0x1C], xmm2
        CallAt(c, 0x000C0540, 0x000C10A9);  // 000C10A4 call 0x000C0540
        c.edi = R32(c.eax);  // 000C10A9 mov edi, [eax]
        c.ecx = c.esi + 0x40u;  // 000C10AB lea ecx, [esi+0x40]
        c.edx = c.ecx;  // 000C10AE mov edx, ecx
        W32(c.edx, c.edi);  // 000C10B0 mov [edx], edi
        c.edi = R32(c.eax + 0x4u);  // 000C10B2 mov edi, [eax+0x04]
        W32(c.edx + 0x4u, c.edi);  // 000C10B5 mov [edx+0x04], edi
        c.edi = R32(c.eax + 0x8u);  // 000C10B8 mov edi, [eax+0x08]
        W32(c.edx + 0x8u, c.edi);  // 000C10BB mov [edx+0x08], edi
        c.eax = R32(c.eax + 0xCu);  // 000C10BE mov eax, [eax+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 000C10C1 mov [edx+0x0C], eax
        c.xmm[1] = M128(c.esi + 0x20u);  // 000C10C4 movaps xmm1, [esi+0x20]
        c.xmm[0] = M128(c.ecx);  // 000C10C8 movaps xmm0, [ecx]
        c.eax = R32(c.esi + 0x134u);  // 000C10CB mov eax, [esi+0x134]
        c.edx = R32(c.eax + 0x34u);  // 000C10D1 mov edx, [eax+0x34]
        c.xmm[2] = c.xmm[0];  // 000C10D4 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C10D7 shufps xmm2, xmm0, 0xC9
        MulPs(c.xmm[2], c.xmm[1]);  // 000C10DB mulps xmm2, xmm1
        c.xmm[3] = c.xmm[1];  // 000C10DE movaps xmm3, xmm1
        ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000C10E1 shufps xmm3, xmm1, 0xC9
        LoadSS(c, 1, R32(c.eax + 0x30u));  // 000C10E5 movss xmm1, dword ptr [eax+0x30]
        MulPs(c.xmm[0], c.xmm[3]);  // 000C10EA mulps xmm0, xmm3
        SubPs(c.xmm[0], c.xmm[2]);  // 000C10ED subps xmm0, xmm2
        c.xmm[2] = X86Xmm{};  // 000C10F0 xorps xmm2, xmm2
        W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 000C10F3 movss [esp+0x24], xmm2
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 000C10F9 movss [esp+0x20], xmm2
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000C10FF movss [esp+0x28], xmm1
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000C1105 movss [esp+0x1C], xmm1
        c.xmm[1] = M128(c.esp + 0x1Cu);  // 000C110B movaps xmm1, [esp+0x1C]
        ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000C1110 shufps xmm0, xmm0, 0xC9
        AddPs(c.xmm[1], c.xmm[0]);  // 000C1114 addps xmm1, xmm0
        c.xmm[0] = M128(c.esp + 0x4Cu);  // 000C1117 movaps xmm0, [esp+0x4C]
        AddPs(c.xmm[0], c.xmm[1]);  // 000C111C addps xmm0, xmm1
        c.xmm[1] = M128(0x7CE260u);  // 000C111F movaps xmm1, [0x007CE260]
        c.ecx = c.esp + 0x1Cu;  // 000C1126 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 000C112A push ecx
        M128(c.esp + 0x50u) = c.xmm[0];  // 000C112B movaps [esp+0x50], xmm0
        c.xmm[0] = M128(c.esi + 0x20u);  // 000C1130 movaps xmm0, [esi+0x20]
        c.xmm[2] = c.xmm[0];  // 000C1134 movaps xmm2, xmm0
        Push(c, c.edx);  // 000C1137 push edx
        c.eax = c.esp + 0x74u;  // 000C1138 lea eax, [esp+0x74]
        ShufPs(c.xmm[2], c.xmm[0], 0xC6u);  // 000C113C shufps xmm2, xmm0, 0xC6
        MulPs(c.xmm[2], c.xmm[1]);  // 000C1140 mulps xmm2, xmm1
        Push(c, c.eax);  // 000C1143 push eax
        M128(c.esp + 0x28u) = c.xmm[2];  // 000C1144 movaps [esp+0x28], xmm2
        CallAt(c, 0x000C0540, 0x000C114E);  // 000C1149 call 0x000C0540
        c.edi = R32(c.eax);  // 000C114E mov edi, [eax]
        c.ecx = c.esi + 0x60u;  // 000C1150 lea ecx, [esi+0x60]
        c.edx = c.ecx;  // 000C1153 mov edx, ecx
        W32(c.edx, c.edi);  // 000C1155 mov [edx], edi
        c.edi = R32(c.eax + 0x4u);  // 000C1157 mov edi, [eax+0x04]
        W32(c.edx + 0x4u, c.edi);  // 000C115A mov [edx+0x04], edi
        c.edi = R32(c.eax + 0x8u);  // 000C115D mov edi, [eax+0x08]
        W32(c.edx + 0x8u, c.edi);  // 000C1160 mov [edx+0x08], edi
        c.eax = R32(c.eax + 0xCu);  // 000C1163 mov eax, [eax+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 000C1166 mov [edx+0x0C], eax
        c.xmm[1] = M128(c.esi + 0x20u);  // 000C1169 movaps xmm1, [esi+0x20]
        c.xmm[0] = M128(c.ecx);  // 000C116D movaps xmm0, [ecx]
        c.eax = R32(c.esi + 0x134u);  // 000C1170 mov eax, [esi+0x134]
        c.xmm[2] = c.xmm[0];  // 000C1176 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C1179 shufps xmm2, xmm0, 0xC9
        c.xmm[3] = c.xmm[1];  // 000C117D movaps xmm3, xmm1
        ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000C1180 shufps xmm3, xmm1, 0xC9
        MulPs(c.xmm[2], c.xmm[1]);  // 000C1184 mulps xmm2, xmm1
        c.xmm[1] = X86Xmm{};  // 000C1187 xorps xmm1, xmm1
        MulPs(c.xmm[0], c.xmm[3]);  // 000C118A mulps xmm0, xmm3
        SubPs(c.xmm[0], c.xmm[2]);  // 000C118D subps xmm0, xmm2
        ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000C1190 shufps xmm0, xmm0, 0xC9
        W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000C1194 movss [esp+0x34], xmm1
        LoadSS(c, 2, R32(c.eax + 0x30u));  // 000C119A movss xmm2, dword ptr [eax+0x30]
        c.edx = R32(c.eax + 0x34u);  // 000C119F mov edx, [eax+0x34]
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 000C11A2 movss [esp+0x2C], xmm2
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 000C11A8 movss [esp+0x30], xmm1
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000C11AE movss [esp+0x28], xmm1
        c.xmm[1] = M128(c.esp + 0x28u);  // 000C11B4 movaps xmm1, [esp+0x28]
        AddPs(c.xmm[1], c.xmm[0]);  // 000C11B9 addps xmm1, xmm0
        c.xmm[0] = M128(c.esp + 0x48u);  // 000C11BC movaps xmm0, [esp+0x48]
        AddPs(c.xmm[0], c.xmm[1]);  // 000C11C1 addps xmm0, xmm1
        c.xmm[1] = M128(0x7CE270u);  // 000C11C4 movaps xmm1, [0x007CE270]
        c.ecx = c.esp + 0x28u;  // 000C11CB lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 000C11CF push ecx
        M128(c.esp + 0x4Cu) = c.xmm[0];  // 000C11D0 movaps [esp+0x4C], xmm0
        c.xmm[0] = M128(c.esi + 0x20u);  // 000C11D5 movaps xmm0, [esi+0x20]
        c.xmm[2] = c.xmm[0];  // 000C11D9 movaps xmm2, xmm0
        Push(c, c.edx);  // 000C11DC push edx
        c.eax = c.esp + 0x90u;  // 000C11DD lea eax, [esp+0x90]
        ShufPs(c.xmm[2], c.xmm[0], 0xE1u);  // 000C11E4 shufps xmm2, xmm0, 0xE1
        MulPs(c.xmm[2], c.xmm[1]);  // 000C11E8 mulps xmm2, xmm1
        Push(c, c.eax);  // 000C11EB push eax
        M128(c.esp + 0x34u) = c.xmm[2];  // 000C11EC movaps [esp+0x34], xmm2
        CallAt(c, 0x000C0540, 0x000C11F6);  // 000C11F1 call 0x000C0540
        c.edi = R32(c.eax);  // 000C11F6 mov edi, [eax]
        c.ecx = c.esi + 0x80u;  // 000C11F8 lea ecx, [esi+0x80]
        c.edx = c.ecx;  // 000C11FE mov edx, ecx
        W32(c.edx, c.edi);  // 000C1200 mov [edx], edi
        c.edi = R32(c.eax + 0x4u);  // 000C1202 mov edi, [eax+0x04]
        W32(c.edx + 0x4u, c.edi);  // 000C1205 mov [edx+0x04], edi
        c.edi = R32(c.eax + 0x8u);  // 000C1208 mov edi, [eax+0x08]
        W32(c.edx + 0x8u, c.edi);  // 000C120B mov [edx+0x08], edi
        c.eax = R32(c.eax + 0xCu);  // 000C120E mov eax, [eax+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 000C1211 mov [edx+0x0C], eax
        c.xmm[1] = M128(c.esi + 0x20u);  // 000C1214 movaps xmm1, [esi+0x20]
        c.xmm[0] = M128(c.ecx);  // 000C1218 movaps xmm0, [ecx]
        c.ecx = R32(c.esi + 0x134u);  // 000C121B mov ecx, [esi+0x134]
        c.xmm[2] = c.xmm[0];  // 000C1221 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C1224 shufps xmm2, xmm0, 0xC9
        c.xmm[3] = c.xmm[1];  // 000C1228 movaps xmm3, xmm1
        MulPs(c.xmm[2], c.xmm[1]);  // 000C122B mulps xmm2, xmm1
        ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 000C122E shufps xmm3, xmm1, 0xC9
        c.xmm[1] = X86Xmm{};  // 000C1232 xorps xmm1, xmm1
        MulPs(c.xmm[0], c.xmm[3]);  // 000C1235 mulps xmm0, xmm3
        SubPs(c.xmm[0], c.xmm[2]);  // 000C1238 subps xmm0, xmm2
        LoadSS(c, 2, R32(c.ecx + 0x30u));  // 000C123B movss xmm2, dword ptr [ecx+0x30]
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000C1240 movss [esp+0x40], xmm1
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000C1246 movss [esp+0x38], xmm1
        W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 000C124C movss [esp+0x34], xmm1
        ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000C1252 shufps xmm0, xmm0, 0xC9
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 000C1256 movss [esp+0x3C], xmm2
        c.xmm[1] = M128(c.esp + 0x34u);  // 000C125C movaps xmm1, [esp+0x34]
        AddPs(c.xmm[1], c.xmm[0]);  // 000C1261 addps xmm1, xmm0
        c.xmm[0] = M128(c.esp + 0x44u);  // 000C1264 movaps xmm0, [esp+0x44]
        AddPs(c.xmm[0], c.xmm[1]);  // 000C1269 addps xmm0, xmm1
        M128(c.esp + 0x44u) = c.xmm[0];  // 000C126C movaps [esp+0x44], xmm0
        c.xmm[1] = M128(c.esp + 0x44u);  // 000C1271 movaps xmm1, [esp+0x44]
        c.esp = c.esp + 0x24u;  // 000C1276 add esp, 0x24
    }
    c.xmm[5] = M128(c.esp + 0x30u);  // 000C1279 movaps xmm5, [esp+0x30]
    c.xmm[4] = c.xmm[5];  // 000C127E movaps xmm4, xmm5
    ShufPs(c.xmm[4], c.xmm[5], 0xC9u);  // 000C1281 shufps xmm4, xmm5, 0xC9
    c.xmm[0] = c.xmm[1];  // 000C1285 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 000C1288 shufps xmm0, xmm1, 0xC9
    c.xmm[2] = c.xmm[4];  // 000C128C movaps xmm2, xmm4
    MulPs(c.xmm[2], c.xmm[1]);  // 000C128F mulps xmm2, xmm1
    c.xmm[3] = c.xmm[2];  // 000C1292 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[5];  // 000C1295 movaps xmm2, xmm5
    MulPs(c.xmm[2], c.xmm[0]);  // 000C1298 mulps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[3]);  // 000C129B subps xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 000C129E movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 000C12A1 shufps xmm3, xmm2, 0xC9
    M128(c.esp + 0x10u) = c.xmm[3];  // 000C12A5 movaps [esp+0x10], xmm3
    c.eax = R32(c.esp + 0x10u);  // 000C12AA mov eax, [esp+0x10]
    c.xmm[3] = M128(c.esp + 0x40u);  // 000C12AE movaps xmm3, [esp+0x40]
    c.ecx = c.esi + 0xF0u;  // 000C12B3 lea ecx, [esi+0xF0]
    MulPs(c.xmm[0], c.xmm[3]);  // 000C12B9 mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 000C12BC movaps xmm6, xmm0
    c.edx = c.ecx;  // 000C12BF mov edx, ecx
    W32(c.edx, c.eax);  // 000C12C1 mov [edx], eax
    c.eax = R32(c.esp + 0x14u);  // 000C12C3 mov eax, [esp+0x14]
    W32(c.edx + 0x4u, c.eax);  // 000C12C7 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x18u);  // 000C12CA mov eax, [esp+0x18]
    W32(c.edx + 0x8u, c.eax);  // 000C12CE mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000C12D1 mov eax, [esp+0x1C]
    c.xmm[2] = c.xmm[3];  // 000C12D5 movaps xmm2, xmm3
    ShufPs(c.xmm[2], c.xmm[3], 0xC9u);  // 000C12D8 shufps xmm2, xmm3, 0xC9
    W32(c.edx + 0xCu, c.eax);  // 000C12DC mov [edx+0x0C], eax
    c.xmm[0] = c.xmm[1];  // 000C12DF movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 000C12E2 mulps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[6]);  // 000C12E5 subps xmm0, xmm6
    c.xmm[6] = c.xmm[0];  // 000C12E8 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xC9u);  // 000C12EB shufps xmm6, xmm0, 0xC9
    c.edx = c.esi + 0x100u;  // 000C12EF lea edx, [esi+0x100]
    M128(c.esp + 0x10u) = c.xmm[6];  // 000C12F5 movaps [esp+0x10], xmm6
    c.edi = R32(c.esp + 0x10u);  // 000C12FA mov edi, [esp+0x10]
    c.eax = c.edx;  // 000C12FE mov eax, edx
    W32(c.eax, c.edi);  // 000C1300 mov [eax], edi
    c.edi = R32(c.esp + 0x14u);  // 000C1302 mov edi, [esp+0x14]
    W32(c.eax + 0x4u, c.edi);  // 000C1306 mov [eax+0x04], edi
    c.edi = R32(c.esp + 0x18u);  // 000C1309 mov edi, [esp+0x18]
    W32(c.eax + 0x8u, c.edi);  // 000C130D mov [eax+0x08], edi
    c.edi = R32(c.esp + 0x1Cu);  // 000C1310 mov edi, [esp+0x1C]
    W32(c.eax + 0xCu, c.edi);  // 000C1314 mov [eax+0x0C], edi
    MulPs(c.xmm[2], c.xmm[5]);  // 000C1317 mulps xmm2, xmm5
    c.xmm[0] = c.xmm[3];  // 000C131A movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[4]);  // 000C131D mulps xmm0, xmm4
    SubPs(c.xmm[0], c.xmm[2]);  // 000C1320 subps xmm0, xmm2
    c.eax = c.esi + 0x110u;  // 000C1323 lea eax, [esi+0x110]
    c.xmm[2] = c.xmm[0];  // 000C1329 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 000C132C shufps xmm2, xmm0, 0xC9
    M128(c.esp + 0x10u) = c.xmm[2];  // 000C1330 movaps [esp+0x10], xmm2
    c.ebx = R32(c.esp + 0x10u);  // 000C1335 mov ebx, [esp+0x10]
    c.edi = c.eax;  // 000C1339 mov edi, eax
    W32(c.edi, c.ebx);  // 000C133B mov [edi], ebx
    c.ebx = R32(c.esp + 0x14u);  // 000C133D mov ebx, [esp+0x14]
    W32(c.edi + 0x4u, c.ebx);  // 000C1341 mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x18u);  // 000C1344 mov ebx, [esp+0x18]
    W32(c.edi + 0x8u, c.ebx);  // 000C1348 mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 000C134B mov ebx, [esp+0x1C]
    W32(c.edi + 0xCu, c.ebx);  // 000C134F mov [edi+0x0C], ebx
    c.xmm[0] = M128(c.eax);  // 000C1352 movaps xmm0, [eax]
    ShufPs(c.xmm[3], c.xmm[5], 0x10u);  // 000C1355 shufps xmm3, xmm5, 0x10
    ShufPs(c.xmm[3], c.xmm[1], 0xA8u);  // 000C1359 shufps xmm3, xmm1, 0xA8
    M128(c.esp + 0x10u) = c.xmm[3];  // 000C135D movaps [esp+0x10], xmm3
    c.edi = R32(c.esp + 0x10u);  // 000C1362 mov edi, [esp+0x10]
    c.esi = c.esi + 0x120u;  // 000C1366 add esi, 0x120
    W32(c.esi, c.edi);  // 000C136C mov [esi], edi
    c.edi = R32(c.esp + 0x14u);  // 000C136E mov edi, [esp+0x14]
    W32(c.esi + 0x4u, c.edi);  // 000C1372 mov [esi+0x04], edi
    c.edi = R32(c.esp + 0x18u);  // 000C1375 mov edi, [esp+0x18]
    MulPs(c.xmm[0], c.xmm[1]);  // 000C1379 mulps xmm0, xmm1
    W32(c.esi + 0x8u, c.edi);  // 000C137C mov [esi+0x08], edi
    c.edi = R32(c.esp + 0x1Cu);  // 000C137F mov edi, [esp+0x1C]
    c.xmm[1] = c.xmm[0];  // 000C1383 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000C1386 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000C1389 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000C138D shufps xmm2, xmm0, 0x55
    W32(c.esi + 0xCu, c.edi);  // 000C1391 mov [esi+0x0C], edi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C1394 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C1398 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000C139C movss xmm1, dword ptr [0x0083EB20]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000C13A4 shufps xmm1, xmm1, 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000C13A8 divss xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 000C13AC movaps [esp+0x40], xmm1
    c.xmm[1] = M128(c.ecx);  // 000C13B1 movaps xmm1, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 000C13B4 movss xmm0, dword ptr [esp+0x40]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000C13BA shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000C13BE mulps xmm1, xmm0
    M128(c.ecx) = c.xmm[1];  // 000C13C1 movaps [ecx], xmm1
    c.xmm[1] = M128(c.edx);  // 000C13C4 movaps xmm1, [edx]
    MulPs(c.xmm[1], c.xmm[0]);  // 000C13C7 mulps xmm1, xmm0
    M128(c.edx) = c.xmm[1];  // 000C13CA movaps [edx], xmm1
    c.xmm[1] = M128(c.eax);  // 000C13CD movaps xmm1, [eax]
    c.edi = Pop(c);  // 000C13D0 pop edi
    c.esi = Pop(c);  // 000C13D1 pop esi
    MulPs(c.xmm[1], c.xmm[0]);  // 000C13D2 mulps xmm1, xmm0
    M128(c.eax) = c.xmm[1];  // 000C13D5 movaps [eax], xmm1
    c.ebx = Pop(c);  // 000C13D8 pop ebx
    c.esp = c.ebp;  // 000C13D9 mov esp, ebp
    c.ebp = Pop(c);  // 000C13DB pop ebp
    return Ret(c);  // 000C13DC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000B2A90) { decomp::Phys_ShapeContact(ctx); }
DECOMP_FUNC(000B68A0) { decomp::PhysStrut_AddRows(ctx); }
DECOMP_FUNC(000B8200) { decomp::PhysJoint_AddRows(ctx); }
DECOMP_FUNC(000B9A40) { decomp::PhysRope_AddRows(ctx); }
DECOMP_FUNC(000BA2C0) { decomp::PhysMotorJoint_AddRows(ctx); }
DECOMP_FUNC(000BAD60) { decomp::PhysBodies_LaunchTowardTarget(ctx); }
DECOMP_FUNC(000BB4F0) { decomp::Mat34_AngularVelocityBetween(ctx); }
DECOMP_FUNC(000BCCC0) { decomp::PhysContact_SolveImpulses(ctx); }
DECOMP_FUNC(000BD380) { decomp::PhysWorld_BuildIslands(ctx); }
DECOMP_FUNC(000C0E80) { decomp::PhysJoint_BuildEffectiveMass(ctx); }
