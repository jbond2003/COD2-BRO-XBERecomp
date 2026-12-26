// renderer / shaders, agent 1 round 95: the ocean's matrices
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// packed SSE: a op= b lane by lane, and shufps (the low two lanes picked from a, the high two from b)
inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }
inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// cdOcean_SetTransform (00050910): (ecx the mesh) the ocean's matrices for this frame made once: 0x40 bytes taken from the scratch memory, the inverse of the mesh's matrix (scaled or not) multiplied out
void cdOcean_SetTransform(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00050910 push ebp
    c.ebp = c.esp;  // 00050911 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00050913 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xF8u;  // 00050916 sub esp, 0xF8
    c.edx = c.ecx;  // 0005091C mov edx, ecx
    c.eax = R32(c.edx + 0x84u);  // 0005091E mov eax, [edx+0x84]
    ua = c.eax;
    Push(c, c.esi);  // 00050926 push esi
    Push(c, c.edi);  // 00050927 push edi
    if (ua != 0) goto loc_00050D35;  // 00050928 jnz 0x00050D35
    c.eax = R32(0x9025A8u);  // 0005092E mov eax, [0x009025A8]
    c.eax = c.eax + 0x3Fu;  // 00050933 add eax, 0x3F
    c.eax = c.eax & 0xFFFFFFC0u;  // 00050936 and eax, 0xFFFFFFC0
    c.ecx = c.eax + 0x40u;  // 00050939 lea ecx, [eax+0x40]
    W32(0x9025A8u, c.ecx);  // 0005093C mov [0x009025A8], ecx
    c.ecx = R32(c.edx + 0x90u);  // 00050942 mov ecx, [edx+0x90]
    W32(c.edx + 0x84u, c.eax);  // 00050948 mov [edx+0x84], eax
    ua = uint32_t(R8(c.ecx)); ub = 0x2u;
    c.esi = c.edx;  // 00050951 mov esi, edx
    if ((ua & ub) != 0) {  // 00050953 jz 0x00050B78
        c.xmm[0] = M128(c.ecx + 0x10u);  // 00050959 movaps xmm0, [ecx+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = 1.0f / b; } }  // 0005095D rcpps xmm2, xmm0
        c.xmm[1] = c.xmm[2];  // 00050960 movaps xmm1, xmm2
        MulPs(c.xmm[1], c.xmm[0]);  // 00050963 mulps xmm1, xmm0
        c.xmm[0] = M128(0x7B6710u);  // 00050966 movaps xmm0, [0x007B6710]
        SubPs(c.xmm[0], c.xmm[1]);  // 0005096D subps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 00050970 movaps xmm1, xmm0
        MulPs(c.xmm[1], c.xmm[2]);  // 00050973 mulps xmm1, xmm2
        c.ecx = 0xCu;  // 00050976 mov ecx, 0x0C
        c.edi = c.esp + 0x20u;  // 0005097B lea edi, [esp+0x20]
        x86_rep_movs(c, kernel::g_base, 4);  // 0005097F rep movsd
        c.xmm[4] = M128(c.esp + 0x30u);  // 00050981 movaps xmm4, [esp+0x30]
        c.xmm[2] = M128(c.esp + 0x20u);  // 00050986 movaps xmm2, [esp+0x20]
        c.xmm[3] = M128(c.esp + 0x40u);  // 0005098B movaps xmm3, [esp+0x40]
        c.xmm[0] = c.xmm[2];  // 00050990 movaps xmm0, xmm2
        ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 00050993 shufps xmm0, xmm4, 0x44
        c.xmm[5] = c.xmm[0];  // 00050997 movaps xmm5, xmm0
        ShufPs(c.xmm[5], c.xmm[3], 0x08u);  // 0005099A shufps xmm5, xmm3, 0x08
        M128(c.esp + 0x60u) = c.xmm[5];  // 0005099E movaps [esp+0x60], xmm5
        c.ecx = R32(c.esp + 0x60u);  // 000509A3 mov ecx, [esp+0x60]
        W32(c.esp + 0x20u, c.ecx);  // 000509A7 mov [esp+0x20], ecx
        c.ecx = R32(c.esp + 0x64u);  // 000509AB mov ecx, [esp+0x64]
        W32(c.esp + 0x24u, c.ecx);  // 000509AF mov [esp+0x24], ecx
        c.ecx = R32(c.esp + 0x68u);  // 000509B3 mov ecx, [esp+0x68]
        W32(c.esp + 0x28u, c.ecx);  // 000509B7 mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0x6Cu);  // 000509BB mov ecx, [esp+0x6C]
        W32(c.esp + 0x2Cu, c.ecx);  // 000509BF mov [esp+0x2C], ecx
        ShufPs(c.xmm[0], c.xmm[3], 0x5Du);  // 000509C3 shufps xmm0, xmm3, 0x5D
        M128(c.esp + 0x50u) = c.xmm[0];  // 000509C7 movaps [esp+0x50], xmm0
        c.ecx = R32(c.esp + 0x50u);  // 000509CC mov ecx, [esp+0x50]
        W32(c.esp + 0x30u, c.ecx);  // 000509D0 mov [esp+0x30], ecx
        c.ecx = R32(c.esp + 0x54u);  // 000509D4 mov ecx, [esp+0x54]
        W32(c.esp + 0x34u, c.ecx);  // 000509D8 mov [esp+0x34], ecx
        c.ecx = R32(c.esp + 0x58u);  // 000509DC mov ecx, [esp+0x58]
        c.xmm[0] = M128(0x7B66E0u);  // 000509E0 movaps xmm0, [0x007B66E0]
        W32(c.esp + 0x38u, c.ecx);  // 000509E7 mov [esp+0x38], ecx
        c.ecx = R32(c.esp + 0x5Cu);  // 000509EB mov ecx, [esp+0x5C]
        ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000509EF shufps xmm2, xmm4, 0xEE
        ShufPs(c.xmm[2], c.xmm[3], 0xA8u);  // 000509F3 shufps xmm2, xmm3, 0xA8
        M128(c.esp + 0x10u) = c.xmm[2];  // 000509F7 movaps [esp+0x10], xmm2
        c.xmm[2] = M128(c.edx + 0x30u);  // 000509FC movaps xmm2, [edx+0x30]
        W32(c.esp + 0x3Cu, c.ecx);  // 00050A00 mov [esp+0x3C], ecx
        c.ecx = R32(c.esp + 0x10u);  // 00050A04 mov ecx, [esp+0x10]
        W32(c.esp + 0x40u, c.ecx);  // 00050A08 mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00050A0C mov ecx, [esp+0x14]
        W32(c.esp + 0x44u, c.ecx);  // 00050A10 mov [esp+0x44], ecx
        c.ecx = R32(c.esp + 0x18u);  // 00050A14 mov ecx, [esp+0x18]
        W32(c.esp + 0x48u, c.ecx);  // 00050A18 mov [esp+0x48], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 00050A1C mov ecx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.ecx);  // 00050A20 mov [esp+0x4C], ecx
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 00050A24 xorps xmm0, xmm2
        c.ecx = 0xCu;  // 00050A27 mov ecx, 0x0C
        c.esi = c.esp + 0x20u;  // 00050A2C lea esi, [esp+0x20]
        c.edi = c.esp + 0xC0u;  // 00050A30 lea edi, [esp+0xC0]
        x86_rep_movs(c, kernel::g_base, 4);  // 00050A37 rep movsd
        c.xmm[2] = c.xmm[0];  // 00050A39 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00050A3C shufps xmm2, xmm0, 0xAA
        c.ecx = 0xCu;  // 00050A40 mov ecx, 0x0C
        c.esi = c.esp + 0x20u;  // 00050A45 lea esi, [esp+0x20]
        c.edi = c.esp + 0x70u;  // 00050A49 lea edi, [esp+0x70]
        x86_rep_movs(c, kernel::g_base, 4);  // 00050A4D rep movsd
        c.xmm[3] = M128(c.esp + 0x90u);  // 00050A4F movaps xmm3, [esp+0x90]
        c.xmm[4] = M128(c.esp + 0x80u);  // 00050A57 movaps xmm4, [esp+0x80]
        MulPs(c.xmm[3], c.xmm[2]);  // 00050A5F mulps xmm3, xmm2
        c.xmm[2] = c.xmm[0];  // 00050A62 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00050A65 shufps xmm2, xmm0, 0x55
        MulPs(c.xmm[4], c.xmm[2]);  // 00050A69 mulps xmm4, xmm2
        c.xmm[2] = c.xmm[0];  // 00050A6C movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 00050A6F shufps xmm2, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x70u);  // 00050A73 movaps xmm0, [esp+0x70]
        MulPs(c.xmm[0], c.xmm[2]);  // 00050A78 mulps xmm0, xmm2
        AddPs(c.xmm[0], c.xmm[4]);  // 00050A7B addps xmm0, xmm4
        AddPs(c.xmm[0], c.xmm[3]);  // 00050A7E addps xmm0, xmm3
        M128(c.esp + 0xF0u) = c.xmm[0];  // 00050A81 movaps [esp+0xF0], xmm0
        c.ecx = 0x10u;  // 00050A89 mov ecx, 0x10
        c.esi = c.esp + 0xC0u;  // 00050A8E lea esi, [esp+0xC0]
        c.edi = c.esp + 0x70u;  // 00050A95 lea edi, [esp+0x70]
        MulPs(c.xmm[1], c.xmm[1]);  // 00050A99 mulps xmm1, xmm1
        x86_rep_movs(c, kernel::g_base, 4);  // 00050A9C rep movsd
        c.xmm[0] = M128(c.esp + 0x70u);  // 00050A9E movaps xmm0, [esp+0x70]
        M128(c.esp + 0xB0u) = c.xmm[1];  // 00050AA3 movaps [esp+0xB0], xmm1
        MulPs(c.xmm[0], c.xmm[1]);  // 00050AAB mulps xmm0, xmm1
        M128(c.esp + 0x10u) = c.xmm[0];  // 00050AAE movaps [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 00050AB3 mov ecx, [esp+0x10]
        c.xmm[0] = M128(c.esp + 0x80u);  // 00050AB7 movaps xmm0, [esp+0x80]
        W32(c.esp + 0x20u, c.ecx);  // 00050ABF mov [esp+0x20], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00050AC3 mov ecx, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 00050AC7 mov [esp+0x24], ecx
        c.ecx = R32(c.esp + 0x18u);  // 00050ACB mov ecx, [esp+0x18]
        W32(c.esp + 0x28u, c.ecx);  // 00050ACF mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 00050AD3 mov ecx, [esp+0x1C]
        W32(c.esp + 0x2Cu, c.ecx);  // 00050AD7 mov [esp+0x2C], ecx
        MulPs(c.xmm[0], c.xmm[1]);  // 00050ADB mulps xmm0, xmm1
        M128(c.esp + 0x50u) = c.xmm[0];  // 00050ADE movaps [esp+0x50], xmm0
        c.ecx = R32(c.esp + 0x50u);  // 00050AE3 mov ecx, [esp+0x50]
        c.xmm[0] = M128(c.esp + 0x90u);  // 00050AE7 movaps xmm0, [esp+0x90]
        W32(c.esp + 0x30u, c.ecx);  // 00050AEF mov [esp+0x30], ecx
        c.ecx = R32(c.esp + 0x54u);  // 00050AF3 mov ecx, [esp+0x54]
        W32(c.esp + 0x34u, c.ecx);  // 00050AF7 mov [esp+0x34], ecx
        c.ecx = R32(c.esp + 0x58u);  // 00050AFB mov ecx, [esp+0x58]
        W32(c.esp + 0x38u, c.ecx);  // 00050AFF mov [esp+0x38], ecx
        c.ecx = R32(c.esp + 0x5Cu);  // 00050B03 mov ecx, [esp+0x5C]
        W32(c.esp + 0x3Cu, c.ecx);  // 00050B07 mov [esp+0x3C], ecx
        MulPs(c.xmm[0], c.xmm[1]);  // 00050B0B mulps xmm0, xmm1
        M128(c.esp + 0x60u) = c.xmm[0];  // 00050B0E movaps [esp+0x60], xmm0
        c.ecx = R32(c.esp + 0x60u);  // 00050B13 mov ecx, [esp+0x60]
        W32(c.esp + 0x40u, c.ecx);  // 00050B17 mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0x64u);  // 00050B1B mov ecx, [esp+0x64]
        W32(c.esp + 0x44u, c.ecx);  // 00050B1F mov [esp+0x44], ecx
        c.ecx = R32(c.esp + 0x68u);  // 00050B23 mov ecx, [esp+0x68]
        W32(c.esp + 0x48u, c.ecx);  // 00050B27 mov [esp+0x48], ecx
        c.ecx = R32(c.esp + 0x6Cu);  // 00050B2B mov ecx, [esp+0x6C]
        W32(c.esp + 0x4Cu, c.ecx);  // 00050B2F mov [esp+0x4C], ecx
        c.edi = c.eax;  // 00050B33 mov edi, eax
        c.ecx = 0xCu;  // 00050B35 mov ecx, 0x0C
        c.esi = c.esp + 0x20u;  // 00050B3A lea esi, [esp+0x20]
        x86_rep_movs(c, kernel::g_base, 4);  // 00050B3E rep movsd
        c.xmm[0] = M128(c.esp + 0xB0u);  // 00050B40 movaps xmm0, [esp+0xB0]
        c.xmm[1] = M128(c.esp + 0xA0u);  // 00050B48 movaps xmm1, [esp+0xA0]
        MulPs(c.xmm[1], c.xmm[0]);  // 00050B50 mulps xmm1, xmm0
        M128(c.esp + 0x10u) = c.xmm[1];  // 00050B53 movaps [esp+0x10], xmm1
        c.ecx = R32(c.esp + 0x10u);  // 00050B58 mov ecx, [esp+0x10]
        c.eax = c.eax + 0x30u;  // 00050B5C add eax, 0x30
        W32(c.eax, c.ecx);  // 00050B5F mov [eax], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00050B61 mov ecx, [esp+0x14]
        W32(c.eax + 0x4u, c.ecx);  // 00050B65 mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x18u);  // 00050B68 mov ecx, [esp+0x18]
        W32(c.eax + 0x8u, c.ecx);  // 00050B6C mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 00050B6F mov ecx, [esp+0x1C]
        goto loc_00050D32;  // 00050B73 jmp 0x00050D32
    }
    c.ecx = 0xCu;  // 00050B78 mov ecx, 0x0C
    c.edi = c.esp + 0x70u;  // 00050B7D lea edi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 00050B81 rep movsd
    c.xmm[3] = M128(c.esp + 0x80u);  // 00050B83 movaps xmm3, [esp+0x80]
    c.xmm[1] = M128(c.esp + 0x70u);  // 00050B8B movaps xmm1, [esp+0x70]
    c.xmm[2] = M128(c.esp + 0x90u);  // 00050B90 movaps xmm2, [esp+0x90]
    c.xmm[0] = c.xmm[1];  // 00050B98 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[3], 0x44u);  // 00050B9B shufps xmm0, xmm3, 0x44
    c.xmm[4] = c.xmm[0];  // 00050B9F movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[2], 0x08u);  // 00050BA2 shufps xmm4, xmm2, 0x08
    M128(c.esp + 0x10u) = c.xmm[4];  // 00050BA6 movaps [esp+0x10], xmm4
    c.ecx = R32(c.esp + 0x10u);  // 00050BAB mov ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ecx);  // 00050BAF mov [esp+0x20], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00050BB3 mov ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ecx);  // 00050BB7 mov [esp+0x24], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00050BBB mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ecx);  // 00050BBF mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00050BC3 mov ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00050BC7 mov [esp+0x2C], ecx
    ShufPs(c.xmm[0], c.xmm[2], 0x5Du);  // 00050BCB shufps xmm0, xmm2, 0x5D
    M128(c.esp + 0x50u) = c.xmm[0];  // 00050BCF movaps [esp+0x50], xmm0
    c.ecx = R32(c.esp + 0x50u);  // 00050BD4 mov ecx, [esp+0x50]
    W32(c.esp + 0x30u, c.ecx);  // 00050BD8 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x54u);  // 00050BDC mov ecx, [esp+0x54]
    W32(c.esp + 0x34u, c.ecx);  // 00050BE0 mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00050BE4 mov ecx, [esp+0x58]
    W32(c.esp + 0x38u, c.ecx);  // 00050BE8 mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 00050BEC mov ecx, [esp+0x5C]
    c.xmm[0] = M128(0x7B66E0u);  // 00050BF0 movaps xmm0, [0x007B66E0]
    W32(c.esp + 0x3Cu, c.ecx);  // 00050BF7 mov [esp+0x3C], ecx
    ShufPs(c.xmm[1], c.xmm[3], 0xEEu);  // 00050BFB shufps xmm1, xmm3, 0xEE
    ShufPs(c.xmm[1], c.xmm[2], 0xA8u);  // 00050BFF shufps xmm1, xmm2, 0xA8
    M128(c.esp + 0x60u) = c.xmm[1];  // 00050C03 movaps [esp+0x60], xmm1
    c.ecx = R32(c.esp + 0x60u);  // 00050C08 mov ecx, [esp+0x60]
    c.xmm[1] = M128(c.edx + 0x30u);  // 00050C0C movaps xmm1, [edx+0x30]
    W32(c.esp + 0x40u, c.ecx);  // 00050C10 mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x64u);  // 00050C14 mov ecx, [esp+0x64]
    W32(c.esp + 0x44u, c.ecx);  // 00050C18 mov [esp+0x44], ecx
    c.ecx = R32(c.esp + 0x68u);  // 00050C1C mov ecx, [esp+0x68]
    W32(c.esp + 0x48u, c.ecx);  // 00050C20 mov [esp+0x48], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00050C24 mov ecx, [esp+0x6C]
    W32(c.esp + 0x4Cu, c.ecx);  // 00050C28 mov [esp+0x4C], ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 00050C2C xorps xmm0, xmm1
    c.ecx = 0xCu;  // 00050C2F mov ecx, 0x0C
    c.esi = c.esp + 0x20u;  // 00050C34 lea esi, [esp+0x20]
    c.edi = c.esp + 0xC0u;  // 00050C38 lea edi, [esp+0xC0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00050C3F rep movsd
    c.xmm[1] = c.xmm[0];  // 00050C41 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00050C44 shufps xmm1, xmm0, 0xAA
    c.ecx = 0xCu;  // 00050C48 mov ecx, 0x0C
    c.esi = c.esp + 0x20u;  // 00050C4D lea esi, [esp+0x20]
    c.edi = c.esp + 0x70u;  // 00050C51 lea edi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 00050C55 rep movsd
    c.xmm[2] = M128(c.esp + 0x90u);  // 00050C57 movaps xmm2, [esp+0x90]
    c.xmm[3] = M128(c.esp + 0x80u);  // 00050C5F movaps xmm3, [esp+0x80]
    MulPs(c.xmm[2], c.xmm[1]);  // 00050C67 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00050C6A movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00050C6D shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 00050C71 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00050C74 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00050C77 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x70u);  // 00050C7B movaps xmm0, [esp+0x70]
    MulPs(c.xmm[0], c.xmm[1]);  // 00050C80 mulps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[3]);  // 00050C83 addps xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[2]);  // 00050C86 addps xmm0, xmm2
    c.ecx = 0x10u;  // 00050C89 mov ecx, 0x10
    c.esi = c.esp + 0xC0u;  // 00050C8E lea esi, [esp+0xC0]
    c.edi = c.esp + 0x70u;  // 00050C95 lea edi, [esp+0x70]
    M128(c.esp + 0xF0u) = c.xmm[0];  // 00050C99 movaps [esp+0xF0], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 00050CA1 rep movsd
    c.ecx = 0xCu;  // 00050CA3 mov ecx, 0x0C
    c.esi = c.esp + 0x70u;  // 00050CA8 lea esi, [esp+0x70]
    c.edi = c.esp + 0x20u;  // 00050CAC lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 00050CB0 rep movsd
    c.esi = R32(c.esp + 0x20u);  // 00050CB2 mov esi, [esp+0x20]
    c.ecx = c.eax;  // 00050CB6 mov ecx, eax
    W32(c.ecx, c.esi);  // 00050CB8 mov [ecx], esi
    c.esi = R32(c.esp + 0x24u);  // 00050CBA mov esi, [esp+0x24]
    W32(c.ecx + 0x4u, c.esi);  // 00050CBE mov [ecx+0x04], esi
    c.esi = R32(c.esp + 0x28u);  // 00050CC1 mov esi, [esp+0x28]
    W32(c.ecx + 0x8u, c.esi);  // 00050CC5 mov [ecx+0x08], esi
    c.esi = R32(c.esp + 0x2Cu);  // 00050CC8 mov esi, [esp+0x2C]
    W32(c.ecx + 0xCu, c.esi);  // 00050CCC mov [ecx+0x0C], esi
    c.esi = R32(c.esp + 0x30u);  // 00050CCF mov esi, [esp+0x30]
    c.ecx = c.eax + 0x10u;  // 00050CD3 lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 00050CD6 mov [ecx], esi
    c.esi = R32(c.esp + 0x34u);  // 00050CD8 mov esi, [esp+0x34]
    W32(c.ecx + 0x4u, c.esi);  // 00050CDC mov [ecx+0x04], esi
    c.esi = R32(c.esp + 0x38u);  // 00050CDF mov esi, [esp+0x38]
    W32(c.ecx + 0x8u, c.esi);  // 00050CE3 mov [ecx+0x08], esi
    c.esi = R32(c.esp + 0x3Cu);  // 00050CE6 mov esi, [esp+0x3C]
    W32(c.ecx + 0xCu, c.esi);  // 00050CEA mov [ecx+0x0C], esi
    c.esi = R32(c.esp + 0x40u);  // 00050CED mov esi, [esp+0x40]
    c.ecx = c.eax + 0x20u;  // 00050CF1 lea ecx, [eax+0x20]
    W32(c.ecx, c.esi);  // 00050CF4 mov [ecx], esi
    c.esi = R32(c.esp + 0x44u);  // 00050CF6 mov esi, [esp+0x44]
    W32(c.ecx + 0x4u, c.esi);  // 00050CFA mov [ecx+0x04], esi
    c.esi = R32(c.esp + 0x48u);  // 00050CFD mov esi, [esp+0x48]
    W32(c.ecx + 0x8u, c.esi);  // 00050D01 mov [ecx+0x08], esi
    c.esi = R32(c.esp + 0x4Cu);  // 00050D04 mov esi, [esp+0x4C]
    W32(c.ecx + 0xCu, c.esi);  // 00050D08 mov [ecx+0x0C], esi
    c.ecx = R32(c.esp + 0xA0u);  // 00050D0B mov ecx, [esp+0xA0]
    c.eax = c.eax + 0x30u;  // 00050D12 add eax, 0x30
    W32(c.eax, c.ecx);  // 00050D15 mov [eax], ecx
    c.ecx = R32(c.esp + 0xA4u);  // 00050D17 mov ecx, [esp+0xA4]
    W32(c.eax + 0x4u, c.ecx);  // 00050D1E mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0xA8u);  // 00050D21 mov ecx, [esp+0xA8]
    W32(c.eax + 0x8u, c.ecx);  // 00050D28 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xACu);  // 00050D2B mov ecx, [esp+0xAC]
loc_00050D32:
    W32(c.eax + 0xCu, c.ecx);  // 00050D32 mov [eax+0x0C], ecx
loc_00050D35:
    c.eax = R32(c.ebp + 0x8u);  // 00050D35 mov eax, [ebp+0x08]
    c.esi = R32(c.edx + 0x84u);  // 00050D38 mov esi, [edx+0x84]
    c.ecx = 0x10u;  // 00050D3E mov ecx, 0x10
    c.edi = c.eax;  // 00050D43 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00050D45 rep movsd
    c.edi = Pop(c);  // 00050D47 pop edi
    c.esi = Pop(c);  // 00050D48 pop esi
    c.esp = c.ebp;  // 00050D49 mov esp, ebp
    c.ebp = Pop(c);  // 00050D4B pop ebp
    return Ret(c, 0x4);  // 00050D4C ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00050910) { decomp::cdOcean_SetTransform(ctx); }
