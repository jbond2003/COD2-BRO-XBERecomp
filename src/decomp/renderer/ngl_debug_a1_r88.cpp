// renderer / ngl_debug, agent 1 round 88: the debug lines' draw and the debug meshes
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
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglDebugLineBatch_Draw (0006D390): (ecx the batch) a batch of debug lines or points drawn: depths turned to z buffer values for a 2D one, else the batch's matrix times the camera's given to the vertex shader; the blend mode, the shaders and the vertices (DrawVerticesUP)
void nglDebugLineBatch_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0006D390 push ebp
    c.ebp = c.esp;  // 0006D391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006D393 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x104u;  // 0006D396 sub esp, 0x104
    c.eax = R32(0x902FACu);  // 0006D39C mov eax, [0x00902FAC]
    Push(c, c.ebx);  // 0006D3A1 push ebx
    Push(c, c.esi);  // 0006D3A2 push esi
    Push(c, c.edi);  // 0006D3A3 push edi
    c.edi = 0u;  // 0006D3A4 xor edi, edi
    ua = c.eax; ub = c.edi;
    c.ebx = c.ecx;  // 0006D3A8 mov ebx, ecx
    if (ua != ub) {  // 0006D3AA jz 0x0006D3B8
        Push(c, c.edi);  // 0006D3AC push edi
        CallAt(c, 0x003E80F0, 0x0006D3B2);  // 0006D3AD call 0x003E80F0
        W32(0x902FACu, c.edi);  // 0006D3B2 mov [0x00902FAC], edi
    }
    Push(c, c.edi);  // 0006D3B8 push edi
    Push(c, c.edi);  // 0006D3B9 push edi
    Push(c, c.edi);  // 0006D3BA push edi
    c.ecx = 0x902F08u;  // 0006D3BB mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x0006D3C5);  // 0006D3C0 call 0x00075AC0
    if (R32(c.ebx + 0x18u) == c.edi) goto loc_0006D409;  // 0006D3C8 jz 0x0006D409
    if (R32(c.ebx + 0x14u) <= c.edi) goto loc_0006D3FF;  // 0006D3CD jbe 0x0006D3FF
    W32(c.esp + 0x6Cu, c.edi);  // 0006D3CF mov [esp+0x6C], edi
loc_0006D3D3:
    c.edx = R32(c.esp + 0x6Cu);  // 0006D3D3 mov edx, [esp+0x6C]
    c.esi = R32(c.ebx + 0x10u);  // 0006D3D7 mov esi, [ebx+0x10]
    c.eax = R32(c.esi + c.edx * 1 + 0x8u);  // 0006D3DA mov eax, [esi+edx*1+0x08]
    c.esi = c.esi + c.edx;  // 0006D3DE add esi, edx
    Push(c, c.eax);  // 0006D3E0 push eax
    CallAt(c, 0x0006E860, 0x0006D3E6);  // 0006D3E1 call 0x0006E860
    FstpF(c, c.esi + 0x8u);  // 0006D3E6 fstp [esi+0x08]
    c.ecx = R32(c.esp + 0x70u);  // 0006D3E9 mov ecx, [esp+0x70]
    c.eax = R32(c.ebx + 0x14u);  // 0006D3ED mov eax, [ebx+0x14]
    c.esp = c.esp + 0x4u;  // 0006D3F0 add esp, 0x04
    c.edi = c.edi + 1u;  // 0006D3F3 inc edi
    c.ecx = c.ecx + 0x10u;  // 0006D3F4 add ecx, 0x10
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x6Cu, c.ecx);  // 0006D3F9 mov [esp+0x6C], ecx
    if (ua < ub) goto loc_0006D3D3;  // 0006D3FD jb 0x0006D3D3
loc_0006D3FF:
    Push(c, 0x903C9Cu);  // 0006D3FF push 0x903C9C
    goto loc_0006D9AB;  // 0006D404 jmp 0x0006D9AB
loc_0006D409:
    c.eax = R32(0x90259Cu);  // 0006D409 mov eax, [0x0090259C]
    c.ecx = R32(c.ebx + 0xCu);  // 0006D40E mov ecx, [ebx+0x0C]
    c.eax = c.eax + 0x190u;  // 0006D411 add eax, 0x190
    if (c.ecx != c.edi) {  // 0006D418 jz 0x0006D803
        c.edx = c.ecx;  // 0006D41E mov edx, ecx
        c.esi = R32(c.edx);  // 0006D420 mov esi, [edx]
        W32(c.esp + 0xC0u, c.esi);  // 0006D422 mov [esp+0xC0], esi
        c.esi = R32(c.edx + 0x4u);  // 0006D429 mov esi, [edx+0x04]
        W32(c.esp + 0xC4u, c.esi);  // 0006D42C mov [esp+0xC4], esi
        c.esi = R32(c.edx + 0x8u);  // 0006D433 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0006D436 mov edx, [edx+0x0C]
        W32(c.esp + 0xCCu, c.edx);  // 0006D439 mov [esp+0xCC], edx
        W32(c.esp + 0xC8u, c.esi);  // 0006D440 mov [esp+0xC8], esi
        c.edx = c.ecx + 0x10u;  // 0006D447 lea edx, [ecx+0x10]
        c.esi = R32(c.edx);  // 0006D44A mov esi, [edx]
        W32(c.esp + 0x20u, c.esi);  // 0006D44C mov [esp+0x20], esi
        c.esi = R32(c.edx + 0x4u);  // 0006D450 mov esi, [edx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 0006D453 mov [esp+0x24], esi
        c.esi = R32(c.edx + 0x8u);  // 0006D457 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0006D45A mov edx, [edx+0x0C]
        W32(c.esp + 0x2Cu, c.edx);  // 0006D45D mov [esp+0x2C], edx
        W32(c.esp + 0x28u, c.esi);  // 0006D461 mov [esp+0x28], esi
        c.edx = c.ecx + 0x20u;  // 0006D465 lea edx, [ecx+0x20]
        c.esi = R32(c.edx);  // 0006D468 mov esi, [edx]
        W32(c.esp + 0x30u, c.esi);  // 0006D46A mov [esp+0x30], esi
        c.esi = R32(c.edx + 0x4u);  // 0006D46E mov esi, [edx+0x04]
        W32(c.esp + 0x34u, c.esi);  // 0006D471 mov [esp+0x34], esi
        c.esi = R32(c.edx + 0x8u);  // 0006D475 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0006D478 mov edx, [edx+0x0C]
        W32(c.esp + 0x3Cu, c.edx);  // 0006D47B mov [esp+0x3C], edx
        c.ecx = c.ecx + 0x30u;  // 0006D47F add ecx, 0x30
        c.edx = R32(c.ecx);  // 0006D482 mov edx, [ecx]
        W32(c.esp + 0x50u, c.edx);  // 0006D484 mov [esp+0x50], edx
        c.edx = R32(c.ecx + 0x4u);  // 0006D488 mov edx, [ecx+0x04]
        W32(c.esp + 0x54u, c.edx);  // 0006D48B mov [esp+0x54], edx
        c.edx = R32(c.ecx + 0x8u);  // 0006D48F mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 0006D492 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x58u, c.edx);  // 0006D495 mov [esp+0x58], edx
        W32(c.esp + 0x5Cu, c.ecx);  // 0006D499 mov [esp+0x5C], ecx
        c.edx = c.eax;  // 0006D49D mov edx, eax
        c.ecx = R32(c.edx);  // 0006D49F mov ecx, [edx]
        W32(c.esp + 0x10u, c.ecx);  // 0006D4A1 mov [esp+0x10], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0006D4A5 mov ecx, [edx+0x04]
        c.xmm[0] = M128(c.esp + 0xC0u);  // 0006D4A8 movaps xmm0, [esp+0xC0]
        W32(c.esp + 0x14u, c.ecx);  // 0006D4B0 mov [esp+0x14], ecx
        c.ecx = R32(c.edx + 0x8u);  // 0006D4B4 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0006D4B7 mov edx, [edx+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 0006D4BA mov [esp+0x38], esi
        W32(c.esp + 0x1Cu, c.edx);  // 0006D4BE mov [esp+0x1C], edx
        W32(c.esp + 0x18u, c.ecx);  // 0006D4C2 mov [esp+0x18], ecx
        c.ecx = c.eax + 0x10u;  // 0006D4C6 lea ecx, [eax+0x10]
        c.edx = c.ecx;  // 0006D4C9 mov edx, ecx
        c.esi = R32(c.edx);  // 0006D4CB mov esi, [edx]
        W32(c.esp + 0x40u, c.esi);  // 0006D4CD mov [esp+0x40], esi
        c.esi = R32(c.edx + 0x4u);  // 0006D4D1 mov esi, [edx+0x04]
        W32(c.esp + 0x44u, c.esi);  // 0006D4D4 mov [esp+0x44], esi
        c.esi = R32(c.edx + 0x8u);  // 0006D4D8 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0006D4DB mov edx, [edx+0x0C]
        W32(c.esp + 0x48u, c.esi);  // 0006D4DE mov [esp+0x48], esi
        W32(c.esp + 0x4Cu, c.edx);  // 0006D4E2 mov [esp+0x4C], edx
        c.xmm[3] = M128(c.esp + 0x40u);  // 0006D4E6 movaps xmm3, [esp+0x40]
        c.edx = c.eax + 0x20u;  // 0006D4EB lea edx, [eax+0x20]
        c.esi = c.edx;  // 0006D4EE mov esi, edx
        c.edi = R32(c.esi);  // 0006D4F0 mov edi, [esi]
        W32(c.esp + 0x70u, c.edi);  // 0006D4F2 mov [esp+0x70], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D4F6 mov edi, [esi+0x04]
        W32(c.esp + 0x74u, c.edi);  // 0006D4F9 mov [esp+0x74], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D4FD mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D500 mov esi, [esi+0x0C]
        c.xmm[1] = c.xmm[0];  // 0006D503 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0006D506 shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x7Cu, c.esi);  // 0006D50A mov [esp+0x7C], esi
        W32(c.esp + 0x78u, c.edi);  // 0006D50E mov [esp+0x78], edi
        c.xmm[2] = M128(c.esp + 0x70u);  // 0006D512 movaps xmm2, [esp+0x70]
        MulPs(c.xmm[2], c.xmm[1]);  // 0006D517 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 0006D51A movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 0006D51D shufps xmm1, xmm0, 0x55
        MulPs(c.xmm[3], c.xmm[1]);  // 0006D521 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 0006D524 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0006D527 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x10u);  // 0006D52B movaps xmm0, [esp+0x10]
        MulPs(c.xmm[0], c.xmm[1]);  // 0006D530 mulps xmm0, xmm1
        AddPs(c.xmm[0], c.xmm[3]);  // 0006D533 addps xmm0, xmm3
        AddPs(c.xmm[0], c.xmm[2]);  // 0006D536 addps xmm0, xmm2
        c.esi = c.eax;  // 0006D539 mov esi, eax
        c.edi = R32(c.esi);  // 0006D53B mov edi, [esi]
        W32(c.esp + 0x70u, c.edi);  // 0006D53D mov [esp+0x70], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D541 mov edi, [esi+0x04]
        W32(c.esp + 0x74u, c.edi);  // 0006D544 mov [esp+0x74], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D548 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D54B mov esi, [esi+0x0C]
        W32(c.esp + 0x7Cu, c.esi);  // 0006D54E mov [esp+0x7C], esi
        W32(c.esp + 0x78u, c.edi);  // 0006D552 mov [esp+0x78], edi
        c.esi = c.ecx;  // 0006D556 mov esi, ecx
        c.edi = R32(c.esi);  // 0006D558 mov edi, [esi]
        W32(c.esp + 0x40u, c.edi);  // 0006D55A mov [esp+0x40], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D55E mov edi, [esi+0x04]
        W32(c.esp + 0x44u, c.edi);  // 0006D561 mov [esp+0x44], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D565 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D568 mov esi, [esi+0x0C]
        W32(c.esp + 0x4Cu, c.esi);  // 0006D56B mov [esp+0x4C], esi
        W32(c.esp + 0x48u, c.edi);  // 0006D56F mov [esp+0x48], edi
        c.xmm[4] = M128(c.esp + 0x40u);  // 0006D573 movaps xmm4, [esp+0x40]
        c.xmm[1] = M128(c.esp + 0x20u);  // 0006D578 movaps xmm1, [esp+0x20]
        c.esi = c.edx;  // 0006D57D mov esi, edx
        c.edi = R32(c.esi);  // 0006D57F mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 0006D581 mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D585 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 0006D588 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D58C mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D58F mov esi, [esi+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0006D592 mov [esp+0x1C], esi
        W32(c.esp + 0x18u, c.edi);  // 0006D596 mov [esp+0x18], edi
        c.xmm[3] = M128(c.esp + 0x10u);  // 0006D59A movaps xmm3, [esp+0x10]
        c.esi = c.eax;  // 0006D59F mov esi, eax
        c.edi = R32(c.esi);  // 0006D5A1 mov edi, [esi]
        W32(c.esp + 0x40u, c.edi);  // 0006D5A3 mov [esp+0x40], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D5A7 mov edi, [esi+0x04]
        W32(c.esp + 0x44u, c.edi);  // 0006D5AA mov [esp+0x44], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D5AE mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D5B1 mov esi, [esi+0x0C]
        W32(c.esp + 0x4Cu, c.esi);  // 0006D5B4 mov [esp+0x4C], esi
        W32(c.esp + 0x48u, c.edi);  // 0006D5B8 mov [esp+0x48], edi
        c.esi = c.ecx;  // 0006D5BC mov esi, ecx
        c.edi = R32(c.esi);  // 0006D5BE mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 0006D5C0 mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D5C4 mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 0006D5C7 mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D5CB mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D5CE mov esi, [esi+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0006D5D1 mov [esp+0x1C], esi
        c.xmm[2] = c.xmm[1];  // 0006D5D5 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 0006D5D8 shufps xmm2, xmm1, 0xAA
        MulPs(c.xmm[3], c.xmm[2]);  // 0006D5DC mulps xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 0006D5DF movaps xmm2, xmm3
        W32(c.esp + 0x18u, c.edi);  // 0006D5E2 mov [esp+0x18], edi
        c.xmm[5] = M128(c.esp + 0x10u);  // 0006D5E6 movaps xmm5, [esp+0x10]
        c.xmm[3] = c.xmm[1];  // 0006D5EB movaps xmm3, xmm1
        ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 0006D5EE shufps xmm3, xmm1, 0x55
        MulPs(c.xmm[4], c.xmm[3]);  // 0006D5F2 mulps xmm4, xmm3
        c.esi = c.edx;  // 0006D5F5 mov esi, edx
        c.edi = R32(c.esi);  // 0006D5F7 mov edi, [esi]
        c.xmm[3] = c.xmm[1];  // 0006D5F9 movaps xmm3, xmm1
        ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 0006D5FC shufps xmm3, xmm1, 0x00
        c.xmm[1] = M128(c.esp + 0x70u);  // 0006D600 movaps xmm1, [esp+0x70]
        W32(c.esp + 0x20u, c.edi);  // 0006D605 mov [esp+0x20], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D609 mov edi, [esi+0x04]
        MulPs(c.xmm[1], c.xmm[3]);  // 0006D60C mulps xmm1, xmm3
        W32(c.esp + 0x24u, c.edi);  // 0006D60F mov [esp+0x24], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D613 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D616 mov esi, [esi+0x0C]
        c.xmm[3] = c.xmm[1];  // 0006D619 movaps xmm3, xmm1
        c.xmm[1] = M128(c.esp + 0x30u);  // 0006D61C movaps xmm1, [esp+0x30]
        AddPs(c.xmm[3], c.xmm[4]);  // 0006D621 addps xmm3, xmm4
        AddPs(c.xmm[3], c.xmm[2]);  // 0006D624 addps xmm3, xmm2
        W32(c.esp + 0x28u, c.edi);  // 0006D627 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.esi);  // 0006D62B mov [esp+0x2C], esi
        c.xmm[4] = M128(c.esp + 0x20u);  // 0006D62F movaps xmm4, [esp+0x20]
        c.xmm[2] = c.xmm[1];  // 0006D634 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 0006D637 shufps xmm2, xmm1, 0xAA
        MulPs(c.xmm[4], c.xmm[2]);  // 0006D63B mulps xmm4, xmm2
        c.xmm[2] = c.xmm[1];  // 0006D63E movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0x55u);  // 0006D641 shufps xmm2, xmm1, 0x55
        MulPs(c.xmm[5], c.xmm[2]);  // 0006D645 mulps xmm5, xmm2
        c.xmm[2] = c.xmm[1];  // 0006D648 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 0006D64B shufps xmm2, xmm1, 0x00
        c.xmm[1] = M128(c.esp + 0x40u);  // 0006D64F movaps xmm1, [esp+0x40]
        c.esi = c.eax;  // 0006D654 mov esi, eax
        c.edi = R32(c.esi);  // 0006D656 mov edi, [esi]
        W32(c.esp + 0x10u, c.edi);  // 0006D658 mov [esp+0x10], edi
        c.edi = R32(c.esi + 0x4u);  // 0006D65C mov edi, [esi+0x04]
        W32(c.esp + 0x14u, c.edi);  // 0006D65F mov [esp+0x14], edi
        c.edi = R32(c.esi + 0x8u);  // 0006D663 mov edi, [esi+0x08]
        c.esi = R32(c.esi + 0xCu);  // 0006D666 mov esi, [esi+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0006D669 mov [esp+0x1C], esi
        c.esi = R32(c.ecx);  // 0006D66D mov esi, [ecx]
        W32(c.esp + 0x20u, c.esi);  // 0006D66F mov [esp+0x20], esi
        c.esi = R32(c.ecx + 0x4u);  // 0006D673 mov esi, [ecx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 0006D676 mov [esp+0x24], esi
        c.esi = R32(c.ecx + 0x8u);  // 0006D67A mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 0006D67D mov ecx, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 0006D680 mov [esp+0x2C], ecx
        c.ecx = R32(c.edx);  // 0006D684 mov ecx, [edx]
        W32(c.esp + 0x30u, c.ecx);  // 0006D686 mov [esp+0x30], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0006D68A mov ecx, [edx+0x04]
        MulPs(c.xmm[1], c.xmm[2]);  // 0006D68D mulps xmm1, xmm2
        c.xmm[2] = M128(c.esp + 0x50u);  // 0006D690 movaps xmm2, [esp+0x50]
        W32(c.esp + 0x34u, c.ecx);  // 0006D695 mov [esp+0x34], ecx
        c.ecx = R32(c.edx + 0x8u);  // 0006D699 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0006D69C mov edx, [edx+0x0C]
        AddPs(c.xmm[1], c.xmm[5]);  // 0006D69F addps xmm1, xmm5
        AddPs(c.xmm[1], c.xmm[4]);  // 0006D6A2 addps xmm1, xmm4
        c.xmm[4] = c.xmm[2];  // 0006D6A5 movaps xmm4, xmm2
        ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 0006D6A8 shufps xmm4, xmm2, 0xAA
        W32(c.esp + 0x38u, c.ecx);  // 0006D6AC mov [esp+0x38], ecx
        c.eax = c.eax + 0x30u;  // 0006D6B0 add eax, 0x30
        c.ecx = R32(c.eax);  // 0006D6B3 mov ecx, [eax]
        W32(c.esp + 0x3Cu, c.edx);  // 0006D6B5 mov [esp+0x3C], edx
        c.edx = R32(c.eax + 0x4u);  // 0006D6B9 mov edx, [eax+0x04]
        c.xmm[5] = M128(c.esp + 0x30u);  // 0006D6BC movaps xmm5, [esp+0x30]
        MulPs(c.xmm[5], c.xmm[4]);  // 0006D6C1 mulps xmm5, xmm4
        c.xmm[4] = c.xmm[2];  // 0006D6C4 movaps xmm4, xmm2
        ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 0006D6C7 shufps xmm4, xmm2, 0x55
        W32(c.esp + 0x40u, c.ecx);  // 0006D6CB mov [esp+0x40], ecx
        c.ecx = R32(c.eax + 0x8u);  // 0006D6CF mov ecx, [eax+0x08]
        W32(c.esp + 0x28u, c.esi);  // 0006D6D2 mov [esp+0x28], esi
        c.xmm[6] = M128(c.esp + 0x20u);  // 0006D6D6 movaps xmm6, [esp+0x20]
        MulPs(c.xmm[6], c.xmm[4]);  // 0006D6DB mulps xmm6, xmm4
        c.xmm[4] = c.xmm[2];  // 0006D6DE movaps xmm4, xmm2
        ShufPs(c.xmm[4], c.xmm[2], 0x00u);  // 0006D6E1 shufps xmm4, xmm2, 0x00
        W32(c.esp + 0x44u, c.edx);  // 0006D6E5 mov [esp+0x44], edx
        c.edx = R32(c.eax + 0xCu);  // 0006D6E9 mov edx, [eax+0x0C]
        W32(c.esp + 0x18u, c.edi);  // 0006D6EC mov [esp+0x18], edi
        c.xmm[2] = M128(c.esp + 0x10u);  // 0006D6F0 movaps xmm2, [esp+0x10]
        MulPs(c.xmm[2], c.xmm[4]);  // 0006D6F5 mulps xmm2, xmm4
        W32(c.esp + 0x48u, c.ecx);  // 0006D6F8 mov [esp+0x48], ecx
        W32(c.esp + 0x4Cu, c.edx);  // 0006D6FC mov [esp+0x4C], edx
        c.xmm[4] = M128(c.esp + 0x40u);  // 0006D700 movaps xmm4, [esp+0x40]
        AddPs(c.xmm[4], c.xmm[2]);  // 0006D705 addps xmm4, xmm2
        c.xmm[2] = c.xmm[0];  // 0006D708 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[3], 0x44u);  // 0006D70B shufps xmm2, xmm3, 0x44
        ShufPs(c.xmm[0], c.xmm[3], 0xEEu);  // 0006D70F shufps xmm0, xmm3, 0xEE
        AddPs(c.xmm[4], c.xmm[6]);  // 0006D713 addps xmm4, xmm6
        AddPs(c.xmm[4], c.xmm[5]);  // 0006D716 addps xmm4, xmm5
        c.xmm[3] = c.xmm[2];  // 0006D719 movaps xmm3, xmm2
        c.xmm[5] = c.xmm[1];  // 0006D71C movaps xmm5, xmm1
        ShufPs(c.xmm[5], c.xmm[4], 0x44u);  // 0006D71F shufps xmm5, xmm4, 0x44
        ShufPs(c.xmm[3], c.xmm[5], 0x88u);  // 0006D723 shufps xmm3, xmm5, 0x88
        M128(c.esp + 0x50u) = c.xmm[3];  // 0006D727 movaps [esp+0x50], xmm3
        c.eax = R32(c.esp + 0x50u);  // 0006D72C mov eax, [esp+0x50]
        c.ecx = R32(c.esp + 0x54u);  // 0006D730 mov ecx, [esp+0x54]
        c.edx = R32(c.esp + 0x58u);  // 0006D734 mov edx, [esp+0x58]
        ShufPs(c.xmm[2], c.xmm[5], 0xDDu);  // 0006D738 shufps xmm2, xmm5, 0xDD
        M128(c.esp + 0x30u) = c.xmm[2];  // 0006D73C movaps [esp+0x30], xmm2
        ShufPs(c.xmm[1], c.xmm[4], 0xEEu);  // 0006D741 shufps xmm1, xmm4, 0xEE
        c.xmm[2] = c.xmm[0];  // 0006D745 movaps xmm2, xmm0
        W32(c.esp + 0x80u, c.eax);  // 0006D748 mov [esp+0x80], eax
        c.eax = R32(c.esp + 0x5Cu);  // 0006D74F mov eax, [esp+0x5C]
        W32(c.esp + 0x84u, c.ecx);  // 0006D753 mov [esp+0x84], ecx
        c.ecx = R32(c.esp + 0x30u);  // 0006D75A mov ecx, [esp+0x30]
        ShufPs(c.xmm[2], c.xmm[1], 0x88u);  // 0006D75E shufps xmm2, xmm1, 0x88
        ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 0006D762 shufps xmm0, xmm1, 0xDD
        M128(c.esp + 0x20u) = c.xmm[2];  // 0006D766 movaps [esp+0x20], xmm2
        M128(c.esp + 0x10u) = c.xmm[0];  // 0006D76B movaps [esp+0x10], xmm0
        W32(c.esp + 0x88u, c.edx);  // 0006D770 mov [esp+0x88], edx
        W32(c.esp + 0x8Cu, c.eax);  // 0006D777 mov [esp+0x8C], eax
        W32(c.esp + 0x90u, c.ecx);  // 0006D77E mov [esp+0x90], ecx
        c.edx = R32(c.esp + 0x34u);  // 0006D785 mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 0006D789 mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x3Cu);  // 0006D78D mov ecx, [esp+0x3C]
        W32(c.esp + 0x94u, c.edx);  // 0006D791 mov [esp+0x94], edx
        c.edx = R32(c.esp + 0x20u);  // 0006D798 mov edx, [esp+0x20]
        W32(c.esp + 0x98u, c.eax);  // 0006D79C mov [esp+0x98], eax
        c.eax = R32(c.esp + 0x24u);  // 0006D7A3 mov eax, [esp+0x24]
        W32(c.esp + 0x9Cu, c.ecx);  // 0006D7A7 mov [esp+0x9C], ecx
        c.ecx = R32(c.esp + 0x28u);  // 0006D7AE mov ecx, [esp+0x28]
        W32(c.esp + 0xA0u, c.edx);  // 0006D7B2 mov [esp+0xA0], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0006D7B9 mov edx, [esp+0x2C]
        W32(c.esp + 0xA4u, c.eax);  // 0006D7BD mov [esp+0xA4], eax
        c.eax = R32(c.esp + 0x10u);  // 0006D7C4 mov eax, [esp+0x10]
        W32(c.esp + 0xA8u, c.ecx);  // 0006D7C8 mov [esp+0xA8], ecx
        c.ecx = R32(c.esp + 0x14u);  // 0006D7CF mov ecx, [esp+0x14]
        W32(c.esp + 0xACu, c.edx);  // 0006D7D3 mov [esp+0xAC], edx
        c.edx = R32(c.esp + 0x18u);  // 0006D7DA mov edx, [esp+0x18]
        W32(c.esp + 0xB0u, c.eax);  // 0006D7DE mov [esp+0xB0], eax
        c.eax = R32(c.esp + 0x1Cu);  // 0006D7E5 mov eax, [esp+0x1C]
        W32(c.esp + 0xB4u, c.ecx);  // 0006D7E9 mov [esp+0xB4], ecx
        W32(c.esp + 0xB8u, c.edx);  // 0006D7F0 mov [esp+0xB8], edx
        W32(c.esp + 0xBCu, c.eax);  // 0006D7F7 mov [esp+0xBC], eax
        goto loc_0006D97E;  // 0006D7FE jmp 0x0006D97E
    }
    c.ecx = c.eax;  // 0006D803 mov ecx, eax
    c.edx = R32(c.ecx);  // 0006D805 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0006D807 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006D80B mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0006D80E mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006D812 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006D815 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0006D818 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0006D81C mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 0006D820 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 0006D823 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 0006D825 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0006D829 mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0006D82C mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0006D830 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006D833 mov edx, [edx+0x0C]
    c.xmm[2] = M128(c.esp + 0x30u);  // 0006D836 movaps xmm2, [esp+0x30]
    W32(c.esp + 0x58u, c.ecx);  // 0006D83B mov [esp+0x58], ecx
    c.ecx = c.eax + 0x20u;  // 0006D83F lea ecx, [eax+0x20]
    W32(c.esp + 0x5Cu, c.edx);  // 0006D842 mov [esp+0x5C], edx
    c.edx = R32(c.ecx);  // 0006D846 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x50u);  // 0006D848 movaps xmm4, [esp+0x50]
    W32(c.esp + 0x10u, c.edx);  // 0006D84D mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006D851 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0006D854 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006D858 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006D85B mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 0006D85E add eax, 0x30
    W32(c.esp + 0x18u, c.edx);  // 0006D861 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0006D865 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0006D867 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0006D86B mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x10u);  // 0006D86E movaps xmm3, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 0006D873 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0006D877 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006D87A mov eax, [eax+0x0C]
    W32(c.esp + 0x24u, c.ecx);  // 0006D87D mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0006D881 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0006D885 mov [esp+0x2C], eax
    c.xmm[5] = M128(c.esp + 0x20u);  // 0006D889 movaps xmm5, [esp+0x20]
    c.xmm[0] = c.xmm[2];  // 0006D88E movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 0006D891 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 0006D895 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 0006D899 movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 0006D89C movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 0006D89F shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 0006D8A3 shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x50u) = c.xmm[4];  // 0006D8A7 movaps [esp+0x50], xmm4
    c.ecx = R32(c.esp + 0x50u);  // 0006D8AC mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 0006D8B0 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 0006D8B4 mov eax, [esp+0x58]
    W32(c.esp + 0x80u, c.ecx);  // 0006D8B8 mov [esp+0x80], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0006D8BF mov ecx, [esp+0x5C]
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 0006D8C3 shufps xmm0, xmm1, 0xDD
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006D8C7 movaps [esp+0x30], xmm0
    W32(c.esp + 0x84u, c.edx);  // 0006D8CC mov [esp+0x84], edx
    c.edx = R32(c.esp + 0x30u);  // 0006D8D3 mov edx, [esp+0x30]
    W32(c.esp + 0x88u, c.eax);  // 0006D8D7 mov [esp+0x88], eax
    c.eax = R32(c.esp + 0x34u);  // 0006D8DE mov eax, [esp+0x34]
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 0006D8E2 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 0006D8E6 movaps xmm0, xmm2
    W32(c.esp + 0x8Cu, c.ecx);  // 0006D8E9 mov [esp+0x8C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0006D8F0 mov ecx, [esp+0x38]
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 0006D8F4 shufps xmm0, xmm3, 0x88
    M128(c.esp + 0x20u) = c.xmm[0];  // 0006D8F8 movaps [esp+0x20], xmm0
    W32(c.esp + 0x90u, c.edx);  // 0006D8FD mov [esp+0x90], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0006D904 mov edx, [esp+0x3C]
    W32(c.esp + 0x94u, c.eax);  // 0006D908 mov [esp+0x94], eax
    c.eax = R32(c.esp + 0x20u);  // 0006D90F mov eax, [esp+0x20]
    W32(c.esp + 0x98u, c.ecx);  // 0006D913 mov [esp+0x98], ecx
    c.ecx = R32(c.esp + 0x24u);  // 0006D91A mov ecx, [esp+0x24]
    W32(c.esp + 0x9Cu, c.edx);  // 0006D91E mov [esp+0x9C], edx
    c.edx = R32(c.esp + 0x28u);  // 0006D925 mov edx, [esp+0x28]
    W32(c.esp + 0xA0u, c.eax);  // 0006D929 mov [esp+0xA0], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0006D930 mov eax, [esp+0x2C]
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 0006D934 shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x10u) = c.xmm[2];  // 0006D938 movaps [esp+0x10], xmm2
    W32(c.esp + 0xA4u, c.ecx);  // 0006D93D mov [esp+0xA4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0006D944 mov ecx, [esp+0x10]
    W32(c.esp + 0xA8u, c.edx);  // 0006D948 mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.eax);  // 0006D94F mov [esp+0xAC], eax
    c.edx = R32(c.esp + 0x14u);  // 0006D956 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0006D95A mov eax, [esp+0x18]
    W32(c.esp + 0xB0u, c.ecx);  // 0006D95E mov [esp+0xB0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0006D965 mov ecx, [esp+0x1C]
    W32(c.esp + 0xB4u, c.edx);  // 0006D969 mov [esp+0xB4], edx
    W32(c.esp + 0xB8u, c.eax);  // 0006D970 mov [esp+0xB8], eax
    W32(c.esp + 0xBCu, c.ecx);  // 0006D977 mov [esp+0xBC], ecx
loc_0006D97E:
    c.esi = c.esp + 0x80u;  // 0006D97E lea esi, [esp+0x80]
    c.edi = c.esp + 0xD0u;  // 0006D985 lea edi, [esp+0xD0]
    c.ecx = 0x10u;  // 0006D98C mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0006D991 rep movsd
    Push(c, 0x10u);  // 0006D993 push 0x10
    c.edx = c.esp + 0xD4u;  // 0006D995 lea edx, [esp+0xD4]
    c.ecx = 0x6u;  // 0006D99C mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0006D9A6);  // 0006D9A1 call 0x003E7490
    Push(c, 0x903CC8u);  // 0006D9A6 push 0x903CC8
loc_0006D9AB:
    CallAt(c, 0x000760C0, 0x0006D9B0);  // 0006D9AB call 0x000760C0
    c.esp = c.esp + 0x4u;  // 0006D9B0 add esp, 0x04
    Push(c, 0x903CB4u);  // 0006D9B3 push 0x903CB4
    CallAt(c, 0x000760A0, 0x0006D9BD);  // 0006D9B8 call 0x000760A0
    c.eax = R32(c.ebx + 0x1Cu);  // 0006D9BD mov eax, [ebx+0x1C]
    c.edi = R32(c.ebx + 0x14u);  // 0006D9C0 mov edi, [ebx+0x14]
    c.esp = c.esp + 0x4u;  // 0006D9C3 add esp, 0x04
    if (c.eax == 0x1u) {  // 0006D9C9 jnz 0x0006D9D3
        c.esi = 0x4u;  // 0006D9CB mov esi, 0x04
        c.edi = c.edi - 1u;  // 0006D9D0 dec edi
        goto loc_0006D9DA;  // 0006D9D1 jmp 0x0006D9DA
    }
    c.esi = 0x2u;  // 0006D9D3 mov esi, 0x02
    c.edi = c.edi >> 1u;  // 0006D9D8 shr edi, 0x01
loc_0006D9DA:
    c.ebx = R32(c.ebx + 0x10u);  // 0006D9DA mov ebx, [ebx+0x10]
    c.eax = 0u;  // 0006D9DD xor eax, eax
    Push(c, c.eax);  // 0006D9DF push eax
    Push(c, c.eax);  // 0006D9E0 push eax
    Push(c, c.eax);  // 0006D9E1 push eax
    W32(0x903C88u, c.eax);  // 0006D9E2 mov [0x00903C88], eax
    W32(0x903C8Cu, c.eax);  // 0006D9E7 mov [0x00903C8C], eax
    W32(0x903C90u, c.eax);  // 0006D9EC mov [0x00903C90], eax
    CallAt(c, 0x003E75E0, 0x0006D9F6);  // 0006D9F1 call 0x003E75E0
    c.edx = R32(c.esi * 8 + 0x831780u);  // 0006D9F6 mov edx, [esi*8+0x831780]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.edi));  // 0006D9FD imul edx, edi
    c.edi = R32(c.esi * 8 + 0x831784u);  // 0006DA00 mov edi, [esi*8+0x831784]
    Push(c, 0x10u);  // 0006DA07 push 0x10
    Push(c, c.ebx);  // 0006DA09 push ebx
    c.edx = c.edx + c.edi;  // 0006DA0A add edx, edi
    Push(c, c.edx);  // 0006DA0C push edx
    Push(c, c.esi);  // 0006DA0D push esi
    CallAt(c, 0x003E9710, 0x0006DA13);  // 0006DA0E call 0x003E9710
    c.edi = Pop(c);  // 0006DA13 pop edi
    c.esi = Pop(c);  // 0006DA14 pop esi
    c.ebx = Pop(c);  // 0006DA15 pop ebx
    c.esp = c.ebp;  // 0006DA16 mov esp, ebp
    c.ebp = Pop(c);  // 0006DA18 pop ebp
    return Ret(c);  // 0006DA19 ret
}

// nglInitDebugMeshes (0006DA20): the four debug meshes built once with the mesh builder (nglMeshBuilder_Begin, nglMeshBuilder_AddSection, nglMeshBuilder_End): a box (nglDebugMesh_AddBox), the twelve edges of a box each as a thin box, a sphere in steps of 20 degrees (its sines and cosines by polynomials) and a small mesh of five strips
void nglInitDebugMeshes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0006DA20 push ebp
    c.ebp = c.esp;  // 0006DA21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006DA23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 0006DA26 sub esp, 0xA4
    Push(c, c.ebx);  // 0006DA2C push ebx
    Push(c, c.esi);  // 0006DA2D push esi
    Push(c, c.edi);  // 0006DA2E push edi
    Push(c, 0x0u);  // 0006DA2F push 0x00
    Push(c, 0x0u);  // 0006DA31 push 0x00
    Push(c, 0x1u);  // 0006DA33 push 0x01
    Push(c, 0x80000u);  // 0006DA35 push 0x80000
    CallAt(c, 0x00066DA0, 0x0006DA3F);  // 0006DA3A call 0x00066DA0
    c.eax = R32(0x7BE720u);  // 0006DA3F mov eax, [0x007BE720]
    c.ecx = R32(0x7BE724u);  // 0006DA44 mov ecx, [0x007BE724]
    c.edx = R32(0x7BE728u);  // 0006DA4A mov edx, [0x007BE728]
    Push(c, 0x0u);  // 0006DA50 push 0x00
    W32(c.esp + 0x94u, c.eax);  // 0006DA52 mov [esp+0x94], eax
    c.eax = R32(0x7BE72Cu);  // 0006DA59 mov eax, [0x007BE72C]
    Push(c, 0x4u);  // 0006DA5E push 0x04
    Push(c, 0x8u);  // 0006DA60 push 0x08
    W32(c.esp + 0xA0u, c.ecx);  // 0006DA62 mov [esp+0xA0], ecx
    W32(c.esp + 0xA4u, c.edx);  // 0006DA69 mov [esp+0xA4], edx
    W32(c.esp + 0xA8u, c.eax);  // 0006DA70 mov [esp+0xA8], eax
    CallAt(c, R32(0x902928u), 0x0006DA7D);  // 0006DA77 call [0x00902928]
    c.esi = c.eax;  // 0006DA7D mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0006DA7F add esp, 0x1C
    if (c.esi != 0) {  // 0006DA84 jz 0x0006DA8C
        W32(c.esi, 0x7BE7F4u);  // 0006DA86 mov dword ptr [esi], 0x7BE7F4
    }
    Push(c, 0xCu);  // 0006DA8C push 0x0C
    Push(c, 0x0u);  // 0006DA8E push 0x00
    Push(c, 0x0u);  // 0006DA90 push 0x00
    Push(c, 0x6u);  // 0006DA92 push 0x06
    Push(c, 0x18u);  // 0006DA94 push 0x18
    Push(c, 0x902CACu);  // 0006DA96 push 0x902CAC
    Push(c, c.esi);  // 0006DA9B push esi
    CallAt(c, 0x00066F40, 0x0006DAA1);  // 0006DA9C call 0x00066F40
    c.eax = R32(c.esi + 0x4u);  // 0006DAA1 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0006DAA4 mov ecx, [eax+0x24]
    c.ebx = 0x40000u;  // 0006DAA7 mov ebx, 0x40000
    c.esp = c.esp + 0x1Cu;  // 0006DAAC add esp, 0x1C
    if ((c.ebx & c.ecx) == 0) {  // 0006DAB1 jnz 0x0006DAC5
        Push(c, 0x0u);  // 0006DAB3 push 0x00
        Push(c, 0x0u);  // 0006DAB5 push 0x00
        c.ecx = c.eax + 0x44u;  // 0006DAB7 lea ecx, [eax+0x44]
        CallAt(c, 0x00066940, 0x0006DABF);  // 0006DABA call 0x00066940
        c.ecx = R32(c.esi + 0x4u);  // 0006DABF mov ecx, [esi+0x04]
        W32(c.ecx + 0x44u, c.eax);  // 0006DAC2 mov [ecx+0x44], eax
    }
    c.eax = R32(0x7BE5A4u);  // 0006DAC5 mov eax, [0x007BE5A4]
    c.edx = R32(0x7BE5A0u);  // 0006DACA mov edx, [0x007BE5A0]
    c.ecx = R32(0x7BE5A8u);  // 0006DAD0 mov ecx, [0x007BE5A8]
    W32(c.esp + 0x54u, c.eax);  // 0006DAD6 mov [esp+0x54], eax
    c.eax = R32(0x7BE560u);  // 0006DADA mov eax, [0x007BE560]
    W32(c.esp + 0x50u, c.edx);  // 0006DADF mov [esp+0x50], edx
    c.edx = R32(0x7BE5ACu);  // 0006DAE3 mov edx, [0x007BE5AC]
    W32(c.esp + 0x10u, c.eax);  // 0006DAE9 mov [esp+0x10], eax
    c.eax = R32(0x7BE56Cu);  // 0006DAED mov eax, [0x007BE56C]
    W32(c.esp + 0x58u, c.ecx);  // 0006DAF2 mov [esp+0x58], ecx
    c.ecx = R32(0x7BE564u);  // 0006DAF6 mov ecx, [0x007BE564]
    W32(c.esp + 0x5Cu, c.edx);  // 0006DAFC mov [esp+0x5C], edx
    c.edx = R32(0x7BE568u);  // 0006DB00 mov edx, [0x007BE568]
    W32(c.esp + 0x44u, c.esi);  // 0006DB06 mov [esp+0x44], esi
    W32(c.esp + 0x1Cu, c.eax);  // 0006DB0A mov [esp+0x1C], eax
    c.eax = c.esp + 0x10u;  // 0006DB0E lea eax, [esp+0x10]
    c.edi = c.esp + 0x50u;  // 0006DB12 lea edi, [esp+0x50]
    c.esi = c.esp + 0x40u;  // 0006DB16 lea esi, [esp+0x40]
    W32(c.esp + 0x48u, 0x0u);  // 0006DB1A mov dword ptr [esp+0x48], 0x00
    W32(c.esp + 0x40u, 0x7BE7D8u);  // 0006DB22 mov dword ptr [esp+0x40], 0x7BE7D8
    W32(c.esp + 0x14u, c.ecx);  // 0006DB2A mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0006DB2E mov [esp+0x18], edx
    CallAt(c, 0x0006C2B0, 0x0006DB37);  // 0006DB32 call 0x0006C2B0
    c.ecx = R32(c.esp + 0x44u);  // 0006DB37 mov ecx, [esp+0x44]
    c.eax = R32(c.ecx + 0x4u);  // 0006DB3B mov eax, [ecx+0x04]
    if ((R32(c.eax + 0x24u) & c.ebx) == 0) {  // 0006DB41 jnz 0x0006DB4B
        c.ecx = c.eax + 0x44u;  // 0006DB43 lea ecx, [eax+0x44]
        CallAt(c, 0x00066960, 0x0006DB4B);  // 0006DB46 call 0x00066960
    }
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 0006DB4B fld [0x0083ECB0]
    c.edx = c.esp + 0x80u;  // 0006DB51 lea edx, [esp+0x80]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0006DB58 fsqrt
    FstpF(c, c.esp + 0x2Cu);  // 0006DB5A fstp [esp+0x2C]
    c.ebx = R32(c.esp + 0x2Cu);  // 0006DB5E mov ebx, [esp+0x2C]
    Push(c, c.ebx);  // 0006DB62 push ebx
    Push(c, c.edx);  // 0006DB63 push edx
    CallAt(c, 0x00066A40, 0x0006DB69);  // 0006DB64 call 0x00066A40
    CallAt(c, 0x00067250, 0x0006DB6E);  // 0006DB69 call 0x00067250
    LoadSS(c, 0, R32(0x8A2F04u));  // 0006DB6E movss xmm0, dword ptr [0x008A2F04]
    Push(c, 0x0u);  // 0006DB76 push 0x00
    c.xmm[1] = c.xmm[0];  // 0006DB78 movaps xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0006DB7B movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0006DB81 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x0u);  // 0006DB89 push 0x00
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0006DB8B mulss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0006DB8F subss xmm0, xmm1
    Push(c, 0x1u);  // 0006DB93 push 0x01
    Push(c, 0x80000u);  // 0006DB95 push 0x80000
    W32(0x902C90u, c.eax);  // 0006DB9A mov [0x00902C90], eax
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0006DB9F movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0006DBA8 movss [esp+0x8C], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0006DBB1 movss [esp+0x84], xmm0
    CallAt(c, 0x00066DA0, 0x0006DBBF);  // 0006DBBA call 0x00066DA0
    Push(c, 0x0u);  // 0006DBBF push 0x00
    Push(c, 0x4u);  // 0006DBC1 push 0x04
    Push(c, 0x8u);  // 0006DBC3 push 0x08
    CallAt(c, R32(0x902928u), 0x0006DBCB);  // 0006DBC5 call [0x00902928]
    c.esi = c.eax;  // 0006DBCB mov esi, eax
    c.esp = c.esp + 0x24u;  // 0006DBCD add esp, 0x24
    if (c.esi != 0) {  // 0006DBD2 jz 0x0006DBDA
        W32(c.esi, 0x7BE7F4u);  // 0006DBD4 mov dword ptr [esi], 0x7BE7F4
    }
    Push(c, 0xCu);  // 0006DBDA push 0x0C
    Push(c, 0x0u);  // 0006DBDC push 0x00
    Push(c, 0x0u);  // 0006DBDE push 0x00
    Push(c, 0x48u);  // 0006DBE0 push 0x48
    Push(c, 0x120u);  // 0006DBE2 push 0x120
    Push(c, 0x902CACu);  // 0006DBE7 push 0x902CAC
    Push(c, c.esi);  // 0006DBEC push esi
    CallAt(c, 0x00066F40, 0x0006DBF2);  // 0006DBED call 0x00066F40
    c.eax = R32(c.esi + 0x4u);  // 0006DBF2 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0006DBF5 mov ecx, [eax+0x24]
    c.esp = c.esp + 0x1Cu;  // 0006DBF8 add esp, 0x1C
    if ((c.ecx & 0x40000u) == 0) {  // 0006DC01 jnz 0x0006DC15
        Push(c, 0x0u);  // 0006DC03 push 0x00
        Push(c, 0x0u);  // 0006DC05 push 0x00
        c.ecx = c.eax + 0x44u;  // 0006DC07 lea ecx, [eax+0x44]
        CallAt(c, 0x00066940, 0x0006DC0F);  // 0006DC0A call 0x00066940
        c.ecx = R32(c.esi + 0x4u);  // 0006DC0F mov ecx, [esi+0x04]
        W32(c.ecx + 0x44u, c.eax);  // 0006DC12 mov [ecx+0x44], eax
    }
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0006DC15 movss xmm0, dword ptr [esp+0x68]
    LoadSS(c, 1, R32(0x83EB20u));  // 0006DC1B movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(c.esp + 0x6Cu));  // 0006DC23 movss xmm2, dword ptr [esp+0x6C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DC29 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0006DC2F movss [esp+0x18], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DC35 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DC3B movss [esp+0x14], xmm1
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DC41 movaps xmm0, [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 0006DC46 xorps xmm1, xmm1
    M128(c.esp + 0x50u) = c.xmm[0];  // 0006DC49 movaps [esp+0x50], xmm0
    c.xmm[0] = c.xmm[1];  // 0006DC4E movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x70u);  // 0006DC51 subss xmm0, [esp+0x70]
    W32(c.esp + 0x44u, c.esi);  // 0006DC57 mov [esp+0x44], esi
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0006DC5B movss [esp+0x7C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DC61 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0006DC67 movss [esp+0x18], xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DC6D movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DC73 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DC79 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DC7E lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DC82 lea edi, [esp+0x30]
    c.esi = c.esp + 0x40u;  // 0006DC86 lea esi, [esp+0x40]
    W32(c.esp + 0x48u, 0x0u);  // 0006DC8A mov dword ptr [esp+0x48], 0x00
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DC92 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DC9C);  // 0006DC97 call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0006DC9C movss xmm1, dword ptr [esp+0x6C]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0006DCA2 movss xmm0, dword ptr [esp+0x70]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DCA8 movss [esp+0x18], xmm1
    c.xmm[1] = X86Xmm{};  // 0006DCAE xorps xmm1, xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DCB1 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DCB7 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DCBD movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DCC3 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DCC8 lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DCCC lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DCD0 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DCDA);  // 0006DCD5 call 0x0006C2B0
    c.xmm[1] = X86Xmm{};  // 0006DCDA xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 0006DCDD movss xmm2, dword ptr [esp+0x70]
    c.xmm[0] = c.xmm[1];  // 0006DCE3 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x6Cu);  // 0006DCE6 subss xmm0, [esp+0x6C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0006DCEC movss [esp+0x2C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0006DCF2 movss [esp+0x1C], xmm2
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0006DCF8 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DCFE movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0006DD04 movss [esp+0x10], xmm2
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DD0A movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DD0F lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DD13 lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DD17 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DD21);  // 0006DD1C call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0006DD21 movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0006DD27 movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DD2D movss [esp+0x18], xmm1
    c.xmm[1] = X86Xmm{};  // 0006DD33 xorps xmm1, xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DD36 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DD3C movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DD42 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DD48 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DD4D lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DD51 lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DD55 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DD5F);  // 0006DD5A call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0006DD5F movss xmm1, dword ptr [esp+0x68]
    LoadSS(c, 0, R32(0x83EB20u));  // 0006DD65 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2] = c.xmm[1];  // 0006DD6D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 0006DD70 mulss xmm2, [0x0083EBA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0006DD78 subss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 0006DD7C movss xmm2, dword ptr [esp+0x7C]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0006DD82 movss [esp+0x78], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0006DD88 movss [esp+0x1C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0006DD8E movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DD94 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0006DD9A movss [esp+0x10], xmm1
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DDA0 movaps xmm0, [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 0006DDA5 xorps xmm1, xmm1
    M128(c.esp + 0x50u) = c.xmm[0];  // 0006DDA8 movaps [esp+0x50], xmm0
    c.xmm[0] = c.xmm[1];  // 0006DDAD movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x74u);  // 0006DDB0 subss xmm0, [esp+0x74]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0006DDB6 movss [esp+0x64], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0006DDBC movss [esp+0x1C], xmm2
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DDC2 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0006DDC8 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0006DDCE movss [esp+0x10], xmm2
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DDD4 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DDD9 lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DDDD lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DDE1 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DDEB);  // 0006DDE6 call 0x0006C2B0
    c.xmm[1] = X86Xmm{};  // 0006DDEB xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0006DDEE movss xmm0, dword ptr [esp+0x70]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DDF4 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0006DDFA movss xmm1, dword ptr [esp+0x64]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DE00 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DE06 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DE0C movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DE12 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DE17 lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DE1B lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DE1F movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DE29);  // 0006DE24 call 0x0006C2B0
    c.xmm[1] = X86Xmm{};  // 0006DE29 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0006DE2C movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DE32 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0006DE38 movss xmm1, dword ptr [esp+0x74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DE3E movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DE44 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DE4A movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DE50 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DE55 lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DE59 lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DE5D movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DE67);  // 0006DE62 call 0x0006C2B0
    c.xmm[1] = X86Xmm{};  // 0006DE67 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0006DE6A movss xmm0, dword ptr [esp+0x70]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DE70 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0006DE76 movss xmm1, dword ptr [esp+0x74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DE7C movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DE82 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DE88 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DE8E movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DE93 lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DE97 lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DE9B movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DEA5);  // 0006DEA0 call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0006DEA5 movss xmm1, dword ptr [esp+0x78]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0006DEAB movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0006DEB1 movss [esp+0x1C], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0006DEB7 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0006DEBD movss xmm1, dword ptr [esp+0x6C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0006DEC3 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0006DEC9 movss [esp+0x14], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DECF movaps xmm0, [esp+0x10]
    M128(c.esp + 0x50u) = c.xmm[0];  // 0006DED4 movaps [esp+0x50], xmm0
    c.xmm[0] = X86Xmm{};  // 0006DED9 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DEDC movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0006DEE2 movss xmm1, dword ptr [esp+0x64]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DEE8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DEEE movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DEF4 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DEFA movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DEFF lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DF03 lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DF07 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DF11);  // 0006DF0C call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0006DF11 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[0] = X86Xmm{};  // 0006DF17 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DF1A movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0006DF20 movss xmm1, dword ptr [esp+0x64]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DF26 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DF2C movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DF32 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DF38 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DF3D lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DF41 lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DF45 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DF4F);  // 0006DF4A call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0006DF4F movss xmm1, dword ptr [esp+0x6C]
    c.xmm[0] = X86Xmm{};  // 0006DF55 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DF58 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0006DF5E movss xmm1, dword ptr [esp+0x74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DF64 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DF6A movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DF70 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DF76 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DF7B lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DF7F lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DF83 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DF8D);  // 0006DF88 call 0x0006C2B0
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0006DF8D movss xmm1, dword ptr [esp+0x2C]
    c.xmm[0] = X86Xmm{};  // 0006DF93 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0006DF96 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0006DF9C movss xmm1, dword ptr [esp+0x74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0006DFA2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0006DFA8 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006DFAE movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006DFB4 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x50u;  // 0006DFB9 lea eax, [esp+0x50]
    c.edi = c.esp + 0x30u;  // 0006DFBD lea edi, [esp+0x30]
    M128(c.esp + 0x30u) = c.xmm[0];  // 0006DFC1 movaps [esp+0x30], xmm0
    CallAt(c, 0x0006C2B0, 0x0006DFCB);  // 0006DFC6 call 0x0006C2B0
    c.edx = R32(c.esp + 0x44u);  // 0006DFCB mov edx, [esp+0x44]
    c.eax = R32(c.edx + 0x4u);  // 0006DFCF mov eax, [edx+0x04]
    if ((R32(c.eax + 0x24u) & 0x40000u) == 0) {  // 0006DFD9 jnz 0x0006DFE3
        c.ecx = c.eax + 0x44u;  // 0006DFDB lea ecx, [eax+0x44]
        CallAt(c, 0x00066960, 0x0006DFE3);  // 0006DFDE call 0x00066960
    }
    c.eax = c.esp + 0x80u;  // 0006DFE3 lea eax, [esp+0x80]
    Push(c, c.ebx);  // 0006DFEA push ebx
    Push(c, c.eax);  // 0006DFEB push eax
    CallAt(c, 0x00066A40, 0x0006DFF1);  // 0006DFEC call 0x00066A40
    c.esp = c.esp + 0x8u;  // 0006DFF1 add esp, 0x08
    CallAt(c, 0x00067250, 0x0006DFF9);  // 0006DFF4 call 0x00067250
    W32(0x902C94u, c.eax);  // 0006DFF9 mov [0x00902C94], eax
    c.esi = 0u;  // 0006DFFE xor esi, esi
    c.eax = 0xFFFFFFA6u;  // 0006E000 mov eax, 0xFFFFFFA6
loc_0006E005:
    c.ecx = 0x12u;  // 0006E005 mov ecx, 0x12
    // 0006E00A lea ebx, [ebx] (filler)
loc_0006E010:
    if (int32_t(c.eax) <= int32_t(0xFFFFFFA6u)) goto loc_0006E01F;  // 0006E013 jle 0x0006E01F
    if (int32_t(c.eax) >= int32_t(0x5Au)) goto loc_0006E01F;  // 0006E018 jnl 0x0006E01F
    c.esi = c.esi + 0x4u;  // 0006E01A add esi, 0x04
    goto loc_0006E022;  // 0006E01D jmp 0x0006E022
loc_0006E01F:
    c.esi = c.esi + 0x3u;  // 0006E01F add esi, 0x03
loc_0006E022:
    c.ecx = c.ecx - 1u;  // 0006E022 dec ecx
    if (c.ecx != 0) goto loc_0006E010;  // 0006E023 jnz 0x0006E010
    c.eax = c.eax + 0x14u;  // 0006E025 add eax, 0x14
    if (int32_t(c.eax) <= int32_t(0x46u)) goto loc_0006E005;  // 0006E02B jle 0x0006E005
    Push(c, 0x0u);  // 0006E02D push 0x00
    Push(c, 0x0u);  // 0006E02F push 0x00
    Push(c, 0x1u);  // 0006E031 push 0x01
    Push(c, 0x80000u);  // 0006E033 push 0x80000
    CallAt(c, 0x00066DA0, 0x0006E03D);  // 0006E038 call 0x00066DA0
    Push(c, 0x0u);  // 0006E03D push 0x00
    Push(c, 0x4u);  // 0006E03F push 0x04
    Push(c, 0x8u);  // 0006E041 push 0x08
    CallAt(c, R32(0x902928u), 0x0006E049);  // 0006E043 call [0x00902928]
    c.edi = c.eax;  // 0006E049 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0006E04B add esp, 0x1C
    if (c.edi != 0) {  // 0006E050 jz 0x0006E058
        W32(c.edi, 0x7BE7F4u);  // 0006E052 mov dword ptr [edi], 0x7BE7F4
    }
    Push(c, 0xCu);  // 0006E058 push 0x0C
    Push(c, 0x0u);  // 0006E05A push 0x00
    Push(c, 0x0u);  // 0006E05C push 0x00
    Push(c, 0xA2u);  // 0006E05E push 0xA2
    Push(c, c.esi);  // 0006E063 push esi
    Push(c, 0x902CACu);  // 0006E064 push 0x902CAC
    Push(c, c.edi);  // 0006E069 push edi
    CallAt(c, 0x00066F40, 0x0006E06F);  // 0006E06A call 0x00066F40
    c.eax = R32(c.edi + 0x4u);  // 0006E06F mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0006E072 mov ecx, [eax+0x24]
    c.esp = c.esp + 0x1Cu;  // 0006E075 add esp, 0x1C
    if ((c.ecx & 0x40000u) == 0) {  // 0006E07E jnz 0x0006E092
        Push(c, 0x0u);  // 0006E080 push 0x00
        Push(c, 0x0u);  // 0006E082 push 0x00
        c.ecx = c.eax + 0x44u;  // 0006E084 lea ecx, [eax+0x44]
        CallAt(c, 0x00066940, 0x0006E08C);  // 0006E087 call 0x00066940
        c.ecx = R32(c.edi + 0x4u);  // 0006E08C mov ecx, [edi+0x04]
        W32(c.ecx + 0x44u, c.eax);  // 0006E08F mov [ecx+0x44], eax
    }
    LoadSS(c, 0, R32(0x83EDD8u));  // 0006E092 movss xmm0, dword ptr [0x0083EDD8]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0006E09A shufps xmm0, xmm0, 0x00
    c.esi = 0u;  // 0006E09E xor esi, esi
    c.ebx = 0xFFFFFFA6u;  // 0006E0A0 mov ebx, 0xFFFFFFA6
    M128(c.esp + 0xA0u) = c.xmm[0];  // 0006E0A5 movaps [esp+0xA0], xmm0
    // 0006E0AD lea ecx, [ecx] (filler)
loc_0006E0B0:
    c.ecx = c.ebx + 0x14u;  // 0006E0B0 lea ecx, [ebx+0x14]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0006E0B3 cvtsi2ss xmm0, ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0006E0B7 movss [esp+0x78], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0006E0BD cvtsi2ss xmm0, ebx
    c.eax = 0u;  // 0006E0C1 xor eax, eax
    W32(c.esp + 0x68u, c.ecx);  // 0006E0C3 mov [esp+0x68], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0006E0C7 movss [esp+0x2C], xmm0
    // 0006E0CD lea ecx, [ecx] (filler)
loc_0006E0D0:
    c.xmm[2] = M128(0x7BE540u);  // 0006E0D0 movaps xmm2, [0x007BE540]
    c.xmm[4] = M128(0x8A2F30u);  // 0006E0D7 movaps xmm4, [0x008A2F30]
    c.ecx = c.eax + 0x14u;  // 0006E0DE lea ecx, [eax+0x14]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0006E0E1 cvtsi2ss xmm0, ecx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0006E0E5 movss [esp+0x9C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0006E0EE cvtsi2ss xmm0, eax
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0006E0F2 movss [esp+0x98], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0006E0FB movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0006E101 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0006E10A movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0006E110 movss [esp+0x90], xmm0
    c.xmm[3] = M128(c.esp + 0x90u);  // 0006E119 movaps xmm3, [esp+0x90]
    MulPs(c.xmm[3], M128(c.esp + 0xA0u));  // 0006E121 mulps xmm3, [esp+0xA0]
    c.xmm[0] = c.xmm[2];  // 0006E129 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 0006E12C andnps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 0006E12F movaps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 0006E132 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0006E135 xorps xmm0, xmm1
    MulPs(c.xmm[0], M128(0x7BE670u));  // 0006E138 mulps xmm0, [0x007BE670]
    c.xmm[1] = c.xmm[0];  // 0006E13F movaps xmm1, xmm0
    SubPs(c.xmm[1], c.xmm[4]);  // 0006E142 subps xmm1, xmm4
    AddPs(c.xmm[1], c.xmm[4]);  // 0006E145 addps xmm1, xmm4
    SubPs(c.xmm[1], c.xmm[0]);  // 0006E148 subps xmm1, xmm0
    SubPs(c.xmm[1], M128(0x7BE680u));  // 0006E14B subps xmm1, [0x007BE680]
    c.xmm[0] = c.xmm[2];  // 0006E152 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 0006E155 andnps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0006E158 movaps xmm1, xmm0
    SubPs(c.xmm[1], M128(0x7BE690u));  // 0006E15B subps xmm1, [0x007BE690]
    c.xmm[4] = c.xmm[1];  // 0006E162 movaps xmm4, xmm1
    MulPs(c.xmm[4], c.xmm[1]);  // 0006E165 mulps xmm4, xmm1
    c.xmm[0] = c.xmm[1];  // 0006E168 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[4]);  // 0006E16B mulps xmm0, xmm4
    c.xmm[5] = c.xmm[4];  // 0006E16E movaps xmm5, xmm4
    MulPs(c.xmm[5], c.xmm[4]);  // 0006E171 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[1];  // 0006E174 movaps xmm4, xmm1
    MulPs(c.xmm[1], M128(0x7BE6A0u));  // 0006E177 mulps xmm1, [0x007BE6A0]
    MulPs(c.xmm[4], c.xmm[5]);  // 0006E17E mulps xmm4, xmm5
    c.xmm[6] = c.xmm[4];  // 0006E181 movaps xmm6, xmm4
    MulPs(c.xmm[6], c.xmm[5]);  // 0006E184 mulps xmm6, xmm5
    MulPs(c.xmm[6], M128(0x7BE6E0u));  // 0006E187 mulps xmm6, [0x007BE6E0]
    c.xmm[7] = c.xmm[0];  // 0006E18E movaps xmm7, xmm0
    MulPs(c.xmm[0], M128(0x7BE6B0u));  // 0006E191 mulps xmm0, [0x007BE6B0]
    MulPs(c.xmm[7], c.xmm[5]);  // 0006E198 mulps xmm7, xmm5
    MulPs(c.xmm[7], M128(0x7BE6D0u));  // 0006E19B mulps xmm7, [0x007BE6D0]
    AddPs(c.xmm[6], c.xmm[7]);  // 0006E1A2 addps xmm6, xmm7
    c.xmm[7] = M128(0x7BE6C0u);  // 0006E1A5 movaps xmm7, [0x007BE6C0]
    MulPs(c.xmm[4], c.xmm[7]);  // 0006E1AC mulps xmm4, xmm7
    AddPs(c.xmm[6], c.xmm[4]);  // 0006E1AF addps xmm6, xmm4
    c.xmm[4] = M128(0x8A2F30u);  // 0006E1B2 movaps xmm4, [0x008A2F30]
    AddPs(c.xmm[6], c.xmm[0]);  // 0006E1B9 addps xmm6, xmm0
    c.xmm[0] = c.xmm[6];  // 0006E1BC movaps xmm0, xmm6
    AddPs(c.xmm[0], c.xmm[1]);  // 0006E1BF addps xmm0, xmm1
    c.xmm[1] = M128(0x7BE6F0u);  // 0006E1C2 movaps xmm1, [0x007BE6F0]
    AddPs(c.xmm[3], c.xmm[1]);  // 0006E1C9 addps xmm3, xmm1
    c.xmm[1] = c.xmm[2];  // 0006E1CC movaps xmm1, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 0006E1CF andnps xmm1, xmm3
    c.xmm[3] = c.xmm[1];  // 0006E1D2 movaps xmm3, xmm1
    c.xmm[1] = c.xmm[2];  // 0006E1D5 movaps xmm1, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0006E1D8 xorps xmm1, xmm3
    MulPs(c.xmm[1], M128(0x7BE670u));  // 0006E1DB mulps xmm1, [0x007BE670]
    c.xmm[3] = c.xmm[1];  // 0006E1E2 movaps xmm3, xmm1
    SubPs(c.xmm[3], c.xmm[4]);  // 0006E1E5 subps xmm3, xmm4
    AddPs(c.xmm[3], c.xmm[4]);  // 0006E1E8 addps xmm3, xmm4
    SubPs(c.xmm[3], c.xmm[1]);  // 0006E1EB subps xmm3, xmm1
    SubPs(c.xmm[3], M128(0x7BE680u));  // 0006E1EE subps xmm3, [0x007BE680]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 0006E1F5 andnps xmm2, xmm3
    c.xmm[1] = c.xmm[2];  // 0006E1F8 movaps xmm1, xmm2
    SubPs(c.xmm[1], M128(0x7BE690u));  // 0006E1FB subps xmm1, [0x007BE690]
    c.xmm[3] = c.xmm[1];  // 0006E202 movaps xmm3, xmm1
    MulPs(c.xmm[3], c.xmm[1]);  // 0006E205 mulps xmm3, xmm1
    c.xmm[4] = c.xmm[3];  // 0006E208 movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[3]);  // 0006E20B mulps xmm4, xmm3
    c.xmm[2] = c.xmm[1];  // 0006E20E movaps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 0006E211 mulps xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 0006E214 movaps xmm3, xmm1
    MulPs(c.xmm[3], c.xmm[4]);  // 0006E217 mulps xmm3, xmm4
    c.xmm[5] = c.xmm[3];  // 0006E21A movaps xmm5, xmm3
    MulPs(c.xmm[5], c.xmm[4]);  // 0006E21D mulps xmm5, xmm4
    MulPs(c.xmm[5], M128(0x7BE6E0u));  // 0006E220 mulps xmm5, [0x007BE6E0]
    W32(c.esp + 0x64u, c.ecx);  // 0006E227 mov [esp+0x64], ecx
    c.xmm[6] = c.xmm[2];  // 0006E22B movaps xmm6, xmm2
    ua = c.ebx; ub = 0xFFFFFFA6u;
    MulPs(c.xmm[2], M128(0x7BE6B0u));  // 0006E231 mulps xmm2, [0x007BE6B0]
    MulPs(c.xmm[1], M128(0x7BE6A0u));  // 0006E238 mulps xmm1, [0x007BE6A0]
    MulPs(c.xmm[3], c.xmm[7]);  // 0006E23F mulps xmm3, xmm7
    MulPs(c.xmm[6], c.xmm[4]);  // 0006E242 mulps xmm6, xmm4
    MulPs(c.xmm[6], M128(0x7BE6D0u));  // 0006E245 mulps xmm6, [0x007BE6D0]
    AddPs(c.xmm[5], c.xmm[6]);  // 0006E24C addps xmm5, xmm6
    AddPs(c.xmm[5], c.xmm[3]);  // 0006E24F addps xmm5, xmm3
    AddPs(c.xmm[5], c.xmm[2]);  // 0006E252 addps xmm5, xmm2
    AddPs(c.xmm[5], c.xmm[1]);  // 0006E255 addps xmm5, xmm1
    c.xmm[1] = c.xmm[5];  // 0006E258 movaps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 0006E25B movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 0006E25E shufps xmm2, xmm1, 0xAA
    c.xmm[3] = c.xmm[0];  // 0006E262 movaps xmm3, xmm0
    MulPs(c.xmm[3], c.xmm[2]);  // 0006E265 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0006E268 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0006E26B shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[2];  // 0006E26F movaps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 0006E272 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[4]);  // 0006E275 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[2];  // 0006E278 movaps xmm4, xmm2
    ShufPs(c.xmm[2], c.xmm[3], 0x11u);  // 0006E27B shufps xmm2, xmm3, 0x11
    ShufPs(c.xmm[2], c.xmm[1], 0x58u);  // 0006E27F shufps xmm2, xmm1, 0x58
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 0006E283 shufps xmm4, xmm3, 0x00
    M128(c.esp + 0x40u) = c.xmm[2];  // 0006E287 movaps [esp+0x40], xmm2
    c.xmm[2] = c.xmm[1];  // 0006E28C movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0006E28F shufps xmm2, xmm1, 0xFF
    c.xmm[3] = c.xmm[2];  // 0006E293 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0006E296 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 0006E299 mulps xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 0006E29C movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xFFu);  // 0006E29F shufps xmm3, xmm0, 0xFF
    MulPs(c.xmm[0], c.xmm[3]);  // 0006E2A3 mulps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 0006E2A6 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[2], 0x11u);  // 0006E2A9 shufps xmm3, xmm2, 0x11
    ShufPs(c.xmm[4], c.xmm[1], 0x08u);  // 0006E2AD shufps xmm4, xmm1, 0x08
    ShufPs(c.xmm[3], c.xmm[1], 0x58u);  // 0006E2B1 shufps xmm3, xmm1, 0x58
    M128(c.esp + 0x50u) = c.xmm[4];  // 0006E2B5 movaps [esp+0x50], xmm4
    M128(c.esp + 0x10u) = c.xmm[3];  // 0006E2BA movaps [esp+0x10], xmm3
    if (int32_t(ua) <= int32_t(ub)) goto loc_0006E37B;  // 0006E2BF jle 0x0006E37B
    if (int32_t(c.ebx) >= int32_t(0x5Au)) goto loc_0006E37B;  // 0006E2C8 jnl 0x0006E37B
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 0006E2CE shufps xmm0, xmm2, 0x00
    Push(c, 0xCu);  // 0006E2D2 push 0x0C
    ShufPs(c.xmm[0], c.xmm[1], 0x08u);  // 0006E2D4 shufps xmm0, xmm1, 0x08
    Push(c, 0x4u);  // 0006E2D8 push 0x04
    M128(c.esp + 0x38u) = c.xmm[0];  // 0006E2DA movaps [esp+0x38], xmm0
    CallAt(c, 0x0001D280, 0x0006E2E4);  // 0006E2DF call 0x0001D280
    c.eax = R32(c.edi + 0x4u);  // 0006E2E4 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x44u);  // 0006E2E7 mov ecx, [eax+0x44]
    c.edx = R32(c.eax + 0x54u);  // 0006E2EA mov edx, [eax+0x54]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0006E2ED movss xmm0, dword ptr [esp+0x58]
    c.edx = c.edx + c.ecx;  // 0006E2F3 add edx, ecx
    c.eax = c.esi + c.esi * 2;  // 0006E2F5 lea eax, [esi+esi*2]
    W32(c.edx + c.eax * 4, c.xmm[0].u[0]);  // 0006E2F8 movss [edx+eax*4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0006E2FD movss xmm0, dword ptr [esp+0x5C]
    W32(c.edx + c.eax * 4 + 0x4u, c.xmm[0].u[0]);  // 0006E303 movss [edx+eax*4+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0006E309 movss xmm0, dword ptr [esp+0x60]
    W32(c.edx + c.eax * 4 + 0x8u, c.xmm[0].u[0]);  // 0006E30F movss [edx+eax*4+0x08], xmm0
    c.ecx = R32(c.edi + 0x4u);  // 0006E315 mov ecx, [edi+0x04]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0006E318 movss xmm0, dword ptr [esp+0x48]
    c.eax = c.edx + c.eax * 4;  // 0006E31E lea eax, [edx+eax*4]
    c.eax = R32(c.ecx + 0x54u);  // 0006E321 mov eax, [ecx+0x54]
    c.esp = c.esp + 0x8u;  // 0006E324 add esp, 0x08
    c.esi = c.esi + 1u;  // 0006E327 inc esi
    c.edx = c.esi + c.esi * 2;  // 0006E328 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 0006E32B lea eax, [eax+edx*4]
    c.edx = R32(c.ecx + 0x44u);  // 0006E32E mov edx, [ecx+0x44]
    W32(c.eax + c.edx * 1, c.xmm[0].u[0]);  // 0006E331 movss [eax+edx*1], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0006E336 movss xmm0, dword ptr [esp+0x44]
    c.eax = c.eax + c.edx;  // 0006E33C add eax, edx
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E33E movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0006E343 movss xmm0, dword ptr [esp+0x48]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E349 movss [eax+0x08], xmm0
    c.ecx = R32(c.edi + 0x4u);  // 0006E34E mov ecx, [edi+0x04]
    c.eax = R32(c.ecx + 0x54u);  // 0006E351 mov eax, [ecx+0x54]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0006E354 movss xmm0, dword ptr [esp+0x30]
    c.esi = c.esi + 1u;  // 0006E35A inc esi
    c.edx = c.esi + c.esi * 2;  // 0006E35B lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 0006E35E lea eax, [eax+edx*4]
    c.eax = c.eax + R32(c.ecx + 0x44u);  // 0006E361 add eax, [ecx+0x44]
    W32(c.eax, c.xmm[0].u[0]);  // 0006E364 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0006E368 movss xmm0, dword ptr [esp+0x34]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E36E movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0006E373 movss xmm0, dword ptr [esp+0x38]
    goto loc_0006E3E4;  // 0006E379 jmp 0x0006E3E4
loc_0006E37B:
    Push(c, 0xCu);  // 0006E37B push 0x0C
    Push(c, 0x3u);  // 0006E37D push 0x03
    CallAt(c, 0x0001D280, 0x0006E384);  // 0006E37F call 0x0001D280
    c.ecx = R32(c.edi + 0x4u);  // 0006E384 mov ecx, [edi+0x04]
    c.eax = R32(c.ecx + 0x54u);  // 0006E387 mov eax, [ecx+0x54]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0006E38A movss xmm0, dword ptr [esp+0x58]
    c.edx = c.esi + c.esi * 2;  // 0006E390 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 0006E393 lea eax, [eax+edx*4]
    c.edx = R32(c.ecx + 0x44u);  // 0006E396 mov edx, [ecx+0x44]
    W32(c.eax + c.edx * 1, c.xmm[0].u[0]);  // 0006E399 movss [eax+edx*1], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0006E39E movss xmm0, dword ptr [esp+0x5C]
    c.eax = c.eax + c.edx;  // 0006E3A4 add eax, edx
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E3A6 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0006E3AB movss xmm0, dword ptr [esp+0x60]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E3B1 movss [eax+0x08], xmm0
    c.ecx = R32(c.edi + 0x4u);  // 0006E3B6 mov ecx, [edi+0x04]
    c.eax = R32(c.ecx + 0x54u);  // 0006E3B9 mov eax, [ecx+0x54]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0006E3BC movss xmm0, dword ptr [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0006E3C2 add esp, 0x08
    c.esi = c.esi + 1u;  // 0006E3C5 inc esi
    c.edx = c.esi + c.esi * 2;  // 0006E3C6 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 0006E3C9 lea eax, [eax+edx*4]
    c.eax = c.eax + R32(c.ecx + 0x44u);  // 0006E3CC add eax, [ecx+0x44]
    W32(c.eax, c.xmm[0].u[0]);  // 0006E3CF movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0006E3D3 movss xmm0, dword ptr [esp+0x44]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E3D9 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0006E3DE movss xmm0, dword ptr [esp+0x48]
loc_0006E3E4:
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E3E4 movss [eax+0x08], xmm0
    c.ecx = R32(c.edi + 0x4u);  // 0006E3E9 mov ecx, [edi+0x04]
    c.eax = R32(c.ecx + 0x54u);  // 0006E3EC mov eax, [ecx+0x54]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0006E3EF movss xmm0, dword ptr [esp+0x10]
    c.esi = c.esi + 1u;  // 0006E3F5 inc esi
    c.edx = c.esi + c.esi * 2;  // 0006E3F6 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 0006E3F9 lea eax, [eax+edx*4]
    c.eax = c.eax + R32(c.ecx + 0x44u);  // 0006E3FC add eax, [ecx+0x44]
    W32(c.eax, c.xmm[0].u[0]);  // 0006E3FF movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0006E403 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E409 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0006E40E movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E414 movss [eax+0x08], xmm0
    c.eax = R32(c.esp + 0x64u);  // 0006E419 mov eax, [esp+0x64]
    c.esi = c.esi + 1u;  // 0006E41D inc esi
    if (int32_t(c.eax) <= int32_t(0x154u)) goto loc_0006E0D0;  // 0006E423 jle 0x0006E0D0
    c.ebx = R32(c.esp + 0x68u);  // 0006E429 mov ebx, [esp+0x68]
    if (int32_t(c.ebx) <= int32_t(0x46u)) goto loc_0006E0B0;  // 0006E430 jle 0x0006E0B0
    c.edi = R32(c.edi + 0x4u);  // 0006E436 mov edi, [edi+0x04]
    c.eax = R32(c.edi + 0x24u);  // 0006E439 mov eax, [edi+0x24]
    c.ebx = 0x40000u;  // 0006E43C mov ebx, 0x40000
    if ((c.ebx & c.eax) == 0) {  // 0006E443 jnz 0x0006E44D
        c.ecx = c.edi + 0x44u;  // 0006E445 lea ecx, [edi+0x44]
        CallAt(c, 0x00066960, 0x0006E44D);  // 0006E448 call 0x00066960
    }
    c.ecx = c.esp + 0x80u;  // 0006E44D lea ecx, [esp+0x80]
    Push(c, 0x3F800000u);  // 0006E454 push 0x3F800000
    Push(c, c.ecx);  // 0006E459 push ecx
    CallAt(c, 0x00066A40, 0x0006E45F);  // 0006E45A call 0x00066A40
    CallAt(c, 0x00067250, 0x0006E464);  // 0006E45F call 0x00067250
    Push(c, 0x0u);  // 0006E464 push 0x00
    Push(c, 0x0u);  // 0006E466 push 0x00
    Push(c, 0x1u);  // 0006E468 push 0x01
    Push(c, 0x80000u);  // 0006E46A push 0x80000
    W32(0x902C98u, c.eax);  // 0006E46F mov [0x00902C98], eax
    CallAt(c, 0x00066DA0, 0x0006E479);  // 0006E474 call 0x00066DA0
    Push(c, 0x0u);  // 0006E479 push 0x00
    Push(c, 0x4u);  // 0006E47B push 0x04
    Push(c, 0x8u);  // 0006E47D push 0x08
    CallAt(c, R32(0x902928u), 0x0006E485);  // 0006E47F call [0x00902928]
    c.esi = c.eax;  // 0006E485 mov esi, eax
    c.esp = c.esp + 0x24u;  // 0006E487 add esp, 0x24
    if (c.esi != 0) {  // 0006E48C jz 0x0006E494
        W32(c.esi, 0x7BE7F4u);  // 0006E48E mov dword ptr [esi], 0x7BE7F4
    }
    Push(c, 0xCu);  // 0006E494 push 0x0C
    Push(c, 0x0u);  // 0006E496 push 0x00
    Push(c, 0x0u);  // 0006E498 push 0x00
    Push(c, 0x5u);  // 0006E49A push 0x05
    Push(c, 0x10u);  // 0006E49C push 0x10
    Push(c, 0x902CACu);  // 0006E49E push 0x902CAC
    Push(c, c.esi);  // 0006E4A3 push esi
    CallAt(c, 0x00066F40, 0x0006E4A9);  // 0006E4A4 call 0x00066F40
    c.eax = R32(c.esi + 0x4u);  // 0006E4A9 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0006E4AC mov ecx, [eax+0x24]
    c.esp = c.esp + 0x1Cu;  // 0006E4AF add esp, 0x1C
    if ((c.ebx & c.ecx) == 0) {  // 0006E4B4 jnz 0x0006E4C8
        Push(c, 0x0u);  // 0006E4B6 push 0x00
        Push(c, 0x0u);  // 0006E4B8 push 0x00
        c.ecx = c.eax + 0x44u;  // 0006E4BA lea ecx, [eax+0x44]
        CallAt(c, 0x00066940, 0x0006E4C2);  // 0006E4BD call 0x00066940
        c.edx = R32(c.esi + 0x4u);  // 0006E4C2 mov edx, [esi+0x04]
        W32(c.edx + 0x44u, c.eax);  // 0006E4C5 mov [edx+0x44], eax
    }
    Push(c, 0xCu);  // 0006E4C8 push 0x0C
    Push(c, 0x4u);  // 0006E4CA push 0x04
    CallAt(c, 0x0001D280, 0x0006E4D1);  // 0006E4CC call 0x0001D280
    c.ecx = R32(c.esi + 0x4u);  // 0006E4D1 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x44u);  // 0006E4D4 mov edx, [ecx+0x44]
    c.eax = R32(c.ecx + 0x54u);  // 0006E4D7 mov eax, [ecx+0x54]
    LoadSS(c, 0, R32(0x83EB34u));  // 0006E4DA movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 1, R32(0x83EB20u));  // 0006E4E2 movss xmm1, dword ptr [0x0083EB20]
    W32(c.eax + c.edx * 1, c.xmm[0].u[0]);  // 0006E4EA movss [eax+edx*1], xmm0
    W32(c.eax + c.edx * 1 + 0x4u, c.xmm[1].u[0]);  // 0006E4EF movss [eax+edx*1+0x04], xmm1
    W32(c.eax + c.edx * 1 + 0x8u, c.xmm[0].u[0]);  // 0006E4F5 movss [eax+edx*1+0x08], xmm0
    c.eax = c.eax + c.edx;  // 0006E4FB add eax, edx
    c.eax = R32(c.esi + 0x4u);  // 0006E4FD mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E500 mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E503 mov edx, [eax+0x44]
    W32(c.ecx + c.edx * 1 + 0xCu, c.xmm[1].u[0]);  // 0006E506 movss [ecx+edx*1+0x0C], xmm1
    W32(c.ecx + c.edx * 1 + 0x10u, c.xmm[1].u[0]);  // 0006E50C movss [ecx+edx*1+0x10], xmm1
    W32(c.ecx + c.edx * 1 + 0x14u, c.xmm[0].u[0]);  // 0006E512 movss [ecx+edx*1+0x14], xmm0
    c.eax = c.ecx + c.edx * 1 + 0xCu;  // 0006E518 lea eax, [ecx+edx*1+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 0006E51C mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E51F mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E522 mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x18u;  // 0006E525 lea eax, [ecx+edx*1+0x18]
    W32(c.eax, c.xmm[0].u[0]);  // 0006E529 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E52D movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E532 movss [eax+0x08], xmm0
    c.eax = R32(c.esi + 0x4u);  // 0006E537 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E53A mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E53D mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x24u;  // 0006E540 lea eax, [ecx+edx*1+0x24]
    Push(c, 0xCu);  // 0006E544 push 0x0C
    Push(c, 0x3u);  // 0006E546 push 0x03
    W32(c.eax, c.xmm[1].u[0]);  // 0006E548 movss [eax], xmm1
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E54C movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E551 movss [eax+0x08], xmm0
    CallAt(c, 0x0001D280, 0x0006E55B);  // 0006E556 call 0x0001D280
    c.eax = R32(c.esi + 0x4u);  // 0006E55B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E55E mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E561 mov edx, [eax+0x44]
    LoadSS(c, 0, R32(0x83EB34u));  // 0006E564 movss xmm0, dword ptr [0x0083EB34]
    c.xmm[1] = X86Xmm{};  // 0006E56C xorps xmm1, xmm1
    W32(c.ecx + c.edx * 1 + 0x30u, c.xmm[0].u[0]);  // 0006E56F movss [ecx+edx*1+0x30], xmm0
    W32(c.ecx + c.edx * 1 + 0x34u, c.xmm[0].u[0]);  // 0006E575 movss [ecx+edx*1+0x34], xmm0
    W32(c.ecx + c.edx * 1 + 0x38u, c.xmm[0].u[0]);  // 0006E57B movss [ecx+edx*1+0x38], xmm0
    c.eax = c.ecx + c.edx * 1 + 0x30u;  // 0006E581 lea eax, [ecx+edx*1+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0006E585 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E588 mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E58B mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x3Cu;  // 0006E58E lea eax, [ecx+edx*1+0x3C]
    W32(c.eax, c.xmm[1].u[0]);  // 0006E592 movss [eax], xmm1
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0006E596 movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 0006E59B movss xmm1, dword ptr [0x0083EB20]
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0006E5A3 movss [eax+0x08], xmm1
    c.eax = R32(c.esi + 0x4u);  // 0006E5A8 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E5AB mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E5AE mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x48u;  // 0006E5B1 lea eax, [ecx+edx*1+0x48]
    Push(c, 0xCu);  // 0006E5B5 push 0x0C
    Push(c, 0x3u);  // 0006E5B7 push 0x03
    W32(c.eax, c.xmm[1].u[0]);  // 0006E5B9 movss [eax], xmm1
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E5BD movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E5C2 movss [eax+0x08], xmm0
    CallAt(c, 0x0001D280, 0x0006E5CC);  // 0006E5C7 call 0x0001D280
    c.eax = R32(c.esi + 0x4u);  // 0006E5CC mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E5CF mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E5D2 mov edx, [eax+0x44]
    LoadSS(c, 0, R32(0x83EB34u));  // 0006E5D5 movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 1, R32(0x83EB20u));  // 0006E5DD movss xmm1, dword ptr [0x0083EB20]
    c.xmm[2] = X86Xmm{};  // 0006E5E5 xorps xmm2, xmm2
    c.eax = c.ecx + c.edx * 1 + 0x54u;  // 0006E5E8 lea eax, [ecx+edx*1+0x54]
    W32(c.eax, c.xmm[0].u[0]);  // 0006E5EC movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0006E5F0 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E5F5 movss [eax+0x08], xmm0
    c.eax = R32(c.esi + 0x4u);  // 0006E5FA mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E5FD mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E600 mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x60u;  // 0006E603 lea eax, [ecx+edx*1+0x60]
    W32(c.eax, c.xmm[2].u[0]);  // 0006E607 movss [eax], xmm2
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 0006E60B movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0006E610 movss [eax+0x08], xmm1
    c.eax = R32(c.esi + 0x4u);  // 0006E615 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E618 mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E61B mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x6Cu;  // 0006E61E lea eax, [ecx+edx*1+0x6C]
    Push(c, 0xCu);  // 0006E622 push 0x0C
    Push(c, 0x3u);  // 0006E624 push 0x03
    W32(c.eax, c.xmm[0].u[0]);  // 0006E626 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E62A movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E62F movss [eax+0x08], xmm0
    CallAt(c, 0x0001D280, 0x0006E639);  // 0006E634 call 0x0001D280
    c.eax = R32(c.esi + 0x4u);  // 0006E639 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E63C mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E63F mov edx, [eax+0x44]
    LoadSS(c, 1, R32(0x83EB34u));  // 0006E642 movss xmm1, dword ptr [0x0083EB34]
    LoadSS(c, 0, R32(0x83EB20u));  // 0006E64A movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + c.edx * 1 + 0x78u, c.xmm[1].u[0]);  // 0006E652 movss [ecx+edx*1+0x78], xmm1
    W32(c.ecx + c.edx * 1 + 0x80u, c.xmm[1].u[0]);  // 0006E658 movss [ecx+edx*1+0x80], xmm1
    W32(c.ecx + c.edx * 1 + 0x7Cu, c.xmm[0].u[0]);  // 0006E661 movss [ecx+edx*1+0x7C], xmm0
    c.eax = c.ecx + c.edx * 1 + 0x78u;  // 0006E667 lea eax, [ecx+edx*1+0x78]
    c.eax = R32(c.esi + 0x4u);  // 0006E66B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E66E mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E671 mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x84u;  // 0006E674 lea eax, [ecx+edx*1+0x84]
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0006E67B movss [eax+0x08], xmm1
    c.xmm[1] = X86Xmm{};  // 0006E680 xorps xmm1, xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 0006E683 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006E687 movss [eax+0x04], xmm0
    c.eax = R32(c.esi + 0x4u);  // 0006E68C mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E68F mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E692 mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0x90u;  // 0006E695 lea eax, [ecx+edx*1+0x90]
    Push(c, 0xCu);  // 0006E69C push 0x0C
    Push(c, 0x3u);  // 0006E69E push 0x03
    W32(c.eax, c.xmm[1].u[0]);  // 0006E6A0 movss [eax], xmm1
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0006E6A4 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E6A9 movss [eax+0x08], xmm0
    CallAt(c, 0x0001D280, 0x0006E6B3);  // 0006E6AE call 0x0001D280
    c.eax = R32(c.esi + 0x4u);  // 0006E6B3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E6B6 mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E6B9 mov edx, [eax+0x44]
    LoadSS(c, 0, R32(0x83EB20u));  // 0006E6BC movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EB34u));  // 0006E6C4 movss xmm1, dword ptr [0x0083EB34]
    W32(c.ecx + c.edx * 1 + 0xA4u, c.xmm[1].u[0]);  // 0006E6CC movss [ecx+edx*1+0xA4], xmm1
    W32(c.ecx + c.edx * 1 + 0x9Cu, c.xmm[0].u[0]);  // 0006E6D5 movss [ecx+edx*1+0x9C], xmm0
    W32(c.ecx + c.edx * 1 + 0xA0u, c.xmm[0].u[0]);  // 0006E6DE movss [ecx+edx*1+0xA0], xmm0
    c.eax = c.ecx + c.edx * 1 + 0x9Cu;  // 0006E6E7 lea eax, [ecx+edx*1+0x9C]
    c.eax = R32(c.esi + 0x4u);  // 0006E6EE mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E6F1 mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E6F4 mov edx, [eax+0x44]
    W32(c.ecx + c.edx * 1 + 0xACu, c.xmm[1].u[0]);  // 0006E6F7 movss [ecx+edx*1+0xAC], xmm1
    W32(c.ecx + c.edx * 1 + 0xB0u, c.xmm[1].u[0]);  // 0006E700 movss [ecx+edx*1+0xB0], xmm1
    c.xmm[1] = X86Xmm{};  // 0006E709 xorps xmm1, xmm1
    W32(c.ecx + c.edx * 1 + 0xA8u, c.xmm[0].u[0]);  // 0006E70C movss [ecx+edx*1+0xA8], xmm0
    c.eax = c.ecx + c.edx * 1 + 0xA8u;  // 0006E715 lea eax, [ecx+edx*1+0xA8]
    c.eax = R32(c.esi + 0x4u);  // 0006E71C mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 0006E71F mov ecx, [eax+0x54]
    c.edx = R32(c.eax + 0x44u);  // 0006E722 mov edx, [eax+0x44]
    c.eax = c.ecx + c.edx * 1 + 0xB4u;  // 0006E725 lea eax, [ecx+edx*1+0xB4]
    W32(c.eax, c.xmm[1].u[0]);  // 0006E72C movss [eax], xmm1
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0006E730 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006E735 movss [eax+0x08], xmm0
    c.esi = R32(c.esi + 0x4u);  // 0006E73A mov esi, [esi+0x04]
    c.eax = R32(c.esi + 0x24u);  // 0006E73D mov eax, [esi+0x24]
    c.esp = c.esp + 0x28u;  // 0006E740 add esp, 0x28
    if ((c.ebx & c.eax) == 0) {  // 0006E745 jnz 0x0006E74F
        c.ecx = c.esi + 0x44u;  // 0006E747 lea ecx, [esi+0x44]
        CallAt(c, 0x00066960, 0x0006E74F);  // 0006E74A call 0x00066960
    }
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 0006E74F fld [0x0083ED38]
    Push(c, c.ecx);  // 0006E755 push ecx
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0006E756 fsqrt
    c.eax = c.esp + 0x84u;  // 0006E758 lea eax, [esp+0x84]
    FstpF(c, c.esp);  // 0006E75F fstp [esp]
    Push(c, c.eax);  // 0006E762 push eax
    CallAt(c, 0x00066A40, 0x0006E768);  // 0006E763 call 0x00066A40
    c.esp = c.esp + 0x8u;  // 0006E768 add esp, 0x08
    CallAt(c, 0x00067250, 0x0006E770);  // 0006E76B call 0x00067250
    c.edi = Pop(c);  // 0006E770 pop edi
    c.esi = Pop(c);  // 0006E771 pop esi
    W32(0x902C9Cu, c.eax);  // 0006E772 mov [0x00902C9C], eax
    c.ebx = Pop(c);  // 0006E777 pop ebx
    c.esp = c.ebp;  // 0006E778 mov esp, ebp
    c.ebp = Pop(c);  // 0006E77A pop ebp
    return Ret(c);  // 0006E77B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0006D390) { decomp::nglDebugLineBatch_Draw(ctx); }
DECOMP_FUNC(0006DA20) { decomp::nglInitDebugMeshes(ctx); }
