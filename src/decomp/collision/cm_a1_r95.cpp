// collision / cm, agent 1 round 95: a debug draw callback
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

// NavMesh_DrawDebugThunk (0001D0D0): () installed as a debug draw callback (0x2D8A3D): [0x95F4FC] to ecx and on into 0x2D0680, which draws the edges of the brushes or cells near the view
void NavMesh_DrawDebugThunk(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(0x95F4FCu);  // 0001D0D0 mov ecx, [0x0095F4FC]
    goto loc_002D0680;  // 0001D0D6 jmp 0x002D0680
loc_002D0680:
    Push(c, c.ebp);  // 002D0680 push ebp
    c.ebp = c.esp;  // 002D0681 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D0683 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x154u;  // 002D0686 sub esp, 0x154
    c.eax = R32(0x95F534u);  // 002D068C mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x4u);  // 002D0691 mov eax, [eax+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 002D0696 push ebx
    Push(c, c.esi);  // 002D0697 push esi
    Push(c, c.edi);  // 002D0698 push edi
    if (ua == 0) goto loc_002D0C4F;  // 002D0699 jz 0x002D0C4F
    LoadSS(c, 1, R32(c.eax + 0x148u));  // 002D069F movss xmm1, dword ptr [eax+0x148]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002D06A7 movss xmm0, dword ptr [eax+0x140]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002D06AF movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 002D06B5 movss xmm1, dword ptr [eax+0x144]
    ua = uint32_t(R8(c.ecx + 0x4u)); ub = 0x1u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002D06C1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002D06C7 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002D06CD movss [esp+0x20], xmm0
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D06D3 movaps xmm2, [esp+0x20]
    M128(c.esp + 0xC0u) = c.xmm[2];  // 002D06D8 movaps [esp+0xC0], xmm2
    if ((ua & ub) == 0) goto loc_002D0C4F;  // 002D06E0 jz 0x002D0C4F
    c.eax = R32(0x95F6B8u);  // 002D06E6 mov eax, [0x0095F6B8]
    c.ecx = R32(c.eax + 0x60u);  // 002D06EB mov ecx, [eax+0x60]
    c.edx = R32(0x95F4FCu);  // 002D06EE mov edx, [0x0095F4FC]
    c.ecx = c.ecx + 1u;  // 002D06F4 inc ecx
    W32(c.eax + 0x60u, c.ecx);  // 002D06F5 mov [eax+0x60], ecx
    W32(c.esp + 0x4Cu, c.eax);  // 002D06F8 mov [esp+0x4C], eax
    c.eax = R32(c.edx + 0xCu);  // 002D06FC mov eax, [edx+0x0C]
    c.ecx = 0u;  // 002D06FF xor ecx, ecx
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 002D0703 mov [esp+0x3C], ecx
    if (int32_t(ua) <= 0) goto loc_002D0C4F;  // 002D0707 jle 0x002D0C4F
    W32(c.esp + 0x14u, 0x10u);  // 002D070D mov dword ptr [esp+0x14], 0x10
loc_002D0715:
    c.eax = R32(0x8FEF14u);  // 002D0715 mov eax, [0x008FEF14]
    if (c.eax != 0xFFFFFFFFu) {  // 002D071D jz 0x002D0727
        if (c.ecx != c.eax) goto loc_002D0C34;  // 002D0721 jnz 0x002D0C34
    }
    c.eax = R32(c.esp + 0x14u);  // 002D0727 mov eax, [esp+0x14]
    c.edi = R32(c.eax + c.edx * 1);  // 002D072B mov edi, [eax+edx*1]
    c.xmm[0] = M128(c.edi + 0x40u);  // 002D072E movaps xmm0, [edi+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D0732 cmpps xmm0, xmm2, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D0736 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002D0739 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    W32(c.esp + 0x58u, c.edi);  // 002D073E mov [esp+0x58], edi
    if (ua != ub) goto loc_002D0C34;  // 002D0742 jnz 0x002D0C34
    c.xmm[0] = M128(c.edi + 0x50u);  // 002D0748 movaps xmm0, [edi+0x50]
    c.xmm[1] = c.xmm[2];  // 002D074C movaps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002D074F cmpps xmm1, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002D0753 movmskps eax, xmm1
    c.eax = c.eax & 0x7u;  // 002D0756 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002D0C34;  // 002D075B jnz 0x002D0C34
    c.esi = R32(c.edi + 0x30u);  // 002D0761 mov esi, [edi+0x30]
    c.eax = R32(c.edi + 0x38u);  // 002D0764 mov eax, [edi+0x38]
    c.eax = c.eax + c.esi;  // 002D0767 add eax, esi
    c.esi = 0u;  // 002D0769 xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x48u, c.eax);  // 002D076D mov [esp+0x48], eax
    W32(c.esp + 0x10u, c.esi);  // 002D0771 mov [esp+0x10], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_002D0C34;  // 002D0775 jle 0x002D0C34
    W32(c.esp + 0xCu, c.esi);  // 002D077B mov [esp+0x0C], esi
loc_002D0780:
    c.eax = R32(c.edi + 0x30u);  // 002D0780 mov eax, [edi+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002D0785 jnl 0x002D0790
        c.ebx = R32(c.edi + 0x34u);  // 002D0787 mov ebx, [edi+0x34]
        c.eax = R32(c.esp + 0xCu);  // 002D078A mov eax, [esp+0x0C]
        goto loc_002D079A;  // 002D078E jmp 0x002D079A
    }
    c.ebx = c.esi;  // 002D0790 mov ebx, esi
    c.ebx = c.ebx - c.eax;  // 002D0792 sub ebx, eax
    c.eax = R32(c.edi + 0x3Cu);  // 002D0794 mov eax, [edi+0x3C]
    c.ebx = c.ebx << 6u;  // 002D0797 shl ebx, 0x06
loc_002D079A:
    LoadSS(c, 1, R32(0x83EF78u));  // 002D079A movss xmm1, dword ptr [0x0083EF78]
    c.ebx = c.ebx + c.eax;  // 002D07A2 add ebx, eax
    c.ecx = c.ebx;  // 002D07A4 mov ecx, ebx
    c.ecx = c.ecx & 0xFFu;  // 002D07A6 and ecx, 0xFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002D07AC cvtsi2ss xmm0, ecx
    c.ecx = R32(c.ebx + 0x20u);  // 002D07B0 mov ecx, [ebx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D07B3 mulss xmm0, xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002D07B7 movss [esp+0x5C], xmm0
    c.edx = c.ebx;  // 002D07BD mov edx, ebx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002D07BF sar edx, 0x04
    c.edx = c.edx & 0xFFu;  // 002D07C2 and edx, 0xFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002D07C8 cvtsi2ss xmm0, edx
    c.edx = R32(c.ebx + 0x24u);  // 002D07CC mov edx, [ebx+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D07CF mulss xmm0, xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002D07D3 movss [esp+0x50], xmm0
    c.eax = c.ebx;  // 002D07D9 mov eax, ebx
    c.eax = uint32_t(int32_t(c.eax) >> 8u);  // 002D07DB sar eax, 0x08
    c.eax = c.eax & 0xFFu;  // 002D07DE and eax, 0xFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D07E3 cvtsi2ss xmm0, eax
    c.eax = R32(c.ebx + 0x28u);  // 002D07E7 mov eax, [ebx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D07EA mulss xmm0, xmm1
    c.xmm[1] = M128(c.ebx + 0x20u);  // 002D07EE movaps xmm1, [ebx+0x20]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002D07F2 movss [esp+0x54], xmm0
    c.xmm[0] = M128(c.ebx + 0x10u);  // 002D07F8 movaps xmm0, [ebx+0x10]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D07FC subps xmm0, xmm1
    W32(c.esp + 0x90u, c.ecx);  // 002D07FF mov [esp+0x90], ecx
    c.ecx = R32(c.ebx + 0x2Cu);  // 002D0806 mov ecx, [ebx+0x2C]
    W32(c.esp + 0x94u, c.edx);  // 002D0809 mov [esp+0x94], edx
    c.edx = R32(c.ebx + 0x10u);  // 002D0810 mov edx, [ebx+0x10]
    W32(c.esp + 0x98u, c.eax);  // 002D0813 mov [esp+0x98], eax
    c.eax = R32(c.ebx + 0x14u);  // 002D081A mov eax, [ebx+0x14]
    W32(c.esp + 0x9Cu, c.ecx);  // 002D081D mov [esp+0x9C], ecx
    c.ecx = R32(c.ebx + 0x18u);  // 002D0824 mov ecx, [ebx+0x18]
    c.xmm[3] = M128(c.esp + 0x90u);  // 002D0827 movaps xmm3, [esp+0x90]
    W32(c.esp + 0xA0u, c.edx);  // 002D082F mov [esp+0xA0], edx
    c.edx = R32(c.ebx + 0x1Cu);  // 002D0836 mov edx, [ebx+0x1C]
    M128(c.esp + 0x100u) = c.xmm[0];  // 002D0839 movaps [esp+0x100], xmm0
    W32(c.esp + 0xA4u, c.eax);  // 002D0841 mov [esp+0xA4], eax
    W32(c.esp + 0xA8u, c.ecx);  // 002D0848 mov [esp+0xA8], ecx
    W32(c.esp + 0xACu, c.edx);  // 002D084F mov [esp+0xAC], edx
    c.xmm[1] = M128(c.esp + 0xA0u);  // 002D0856 movaps xmm1, [esp+0xA0]
    AddPs(c.xmm[1], c.xmm[3]);  // 002D085E addps xmm1, xmm3
    M128(c.esp + 0x110u) = c.xmm[1];  // 002D0861 movaps [esp+0x110], xmm1
    c.xmm[3] = c.xmm[2];  // 002D0869 movaps xmm3, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_min(a, b); } }  // 002D086C minps xmm3, xmm1
    c.xmm[1] = c.xmm[3];  // 002D086F movaps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D0872 maxps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002D0875 movaps xmm0, xmm1
    SubPs(c.xmm[0], c.xmm[2]);  // 002D0878 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 002D087B mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D087E movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D0881 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002D0885 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D0888 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D088C addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D0890 addss xmm0, xmm1
    M128(c.esp + 0xF0u) = c.xmm[0];  // 002D0894 movaps [esp+0xF0], xmm0
    LoadSS(c, 0, R32(0x8FEF10u));  // 002D089C movss xmm0, dword ptr [0x008FEF10]
    c.xmm[1] = c.xmm[0];  // 002D08A4 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D08A7 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 002D08AB movss xmm0, dword ptr [esp+0xF0]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x44u, c.ebx);  // 002D08B7 mov [esp+0x44], ebx
    if (fa > fb) goto loc_002D0C06;  // 002D08BB jnbe 0x002D0C06
    c.eax = R32(c.ebx);  // 002D08C1 mov eax, [ebx]
    c.ecx = c.ebx;  // 002D08C3 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x20u), 0x002D08C8);  // 002D08C5 call [eax+0x20]
    if (c.eax == 0x9u) {  // 002D08CB jnz 0x002D091A
        LoadSS(c, 0, R32(c.esp + 0xECu));  // 002D08CD movss xmm0, dword ptr [esp+0xEC]
        c.xmm[1] = M128(c.esp + 0x110u);  // 002D08D6 movaps xmm1, [esp+0x110]
        c.ecx = c.esp + 0xE0u;  // 002D08DE lea ecx, [esp+0xE0]
        M128(c.ecx) = c.xmm[1];  // 002D08E5 movups [ecx], xmm1
        c.xmm[1] = M128(c.esp + 0x100u);  // 002D08E8 movaps xmm1, [esp+0x100]
        W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 002D08F0 movss [esp+0xEC], xmm0
        LoadSS(c, 0, R32(c.esp + 0xDCu));  // 002D08F9 movss xmm0, dword ptr [esp+0xDC]
        c.edx = c.esp + 0xD0u;  // 002D0902 lea edx, [esp+0xD0]
        M128(c.edx) = c.xmm[1];  // 002D0909 movups [edx], xmm1
        W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 002D090C movss [esp+0xDC], xmm0
        goto loc_002D0C06;  // 002D0915 jmp 0x002D0C06
    }
    c.eax = R32(c.esp + 0x4Cu);  // 002D091A mov eax, [esp+0x4C]
    c.eax = R32(c.eax + 0x60u);  // 002D091E mov eax, [eax+0x60]
    if (R32(c.ebx + 0xCu) == c.eax) goto loc_002D0C06;  // 002D0924 jz 0x002D0C06
    c.esi = R32(c.ebx + 0x40u);  // 002D092A mov esi, [ebx+0x40]
    ua = c.esi;
    W32(c.ebx + 0xCu, c.eax);  // 002D092F mov [ebx+0x0C], eax
    W32(c.esp + 0x40u, c.esi);  // 002D0932 mov [esp+0x40], esi
    if (ua == 0) goto loc_002D0C02;  // 002D0936 jz 0x002D0C02
    Push(c, 0x0u);  // 002D093C push 0x00
    Push(c, 0x0u);  // 002D093E push 0x00
    Push(c, 0x1u);  // 002D0940 push 0x01
    Push(c, 0x40000u);  // 002D0942 push 0x40000
    CallAt(c, 0x00066DA0, 0x002D094C);  // 002D0947 call 0x00066DA0
    c.edx = R32(0x98877Cu);  // 002D094C mov edx, [0x0098877C]
    Push(c, 0x0u);  // 002D0952 push 0x00
    Push(c, 0x0u);  // 002D0954 push 0x00
    Push(c, c.esi);  // 002D0956 push esi
    c.ecx = c.esi + c.esi * 2;  // 002D0957 lea ecx, [esi+esi*2]
    Push(c, c.ecx);  // 002D095A push ecx
    Push(c, c.edx);  // 002D095B push edx
    CallAt(c, 0x0001F120, 0x002D0961);  // 002D095C call 0x0001F120
    c.esp = c.esp + 0x24u;  // 002D0961 add esp, 0x24
    c.esi = c.esp + 0x84u;  // 002D0964 lea esi, [esp+0x84]
    c.edi = c.eax;  // 002D096B mov edi, eax
    CallAt(c, 0x0001F0B0, 0x002D0972);  // 002D096D call 0x0001F0B0
    c.ecx = R32(c.esp + 0x40u);  // 002D0972 mov ecx, [esp+0x40]
    c.eax = 0u;  // 002D0976 xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 002D097A mov [esp+0x18], eax
    if (int32_t(ua) <= 0) goto loc_002D0AF6;  // 002D097E jle 0x002D0AF6
    c.edi = R32(c.esp + 0x8Cu);  // 002D0984 mov edi, [esp+0x8C]
    c.esi = R32(c.esp + 0x88u);  // 002D098B mov esi, [esp+0x88]
    goto loc_002D09A0;  // 002D0992 jmp 0x002D09A0
loc_002D0994:
    c.ebx = R32(c.esp + 0x44u);  // 002D0994 mov ebx, [esp+0x44]
    goto loc_002D09A0;  // 002D0998 jmp 0x002D09A0
loc_002D09A0:
    c.ecx = R32(c.ebx + 0x3Cu);  // 002D09A0 mov ecx, [ebx+0x3C]
    c.eax = R32(c.ecx + c.eax * 4);  // 002D09A3 mov eax, [ecx+eax*4]
    c.ecx = R32(c.ebx + 0x34u);  // 002D09A6 mov ecx, [ebx+0x34]
    c.edx = c.eax;  // 002D09A9 mov edx, eax
    c.edx = c.edx & 0x3Fu;  // 002D09AB and edx, 0x3F
    c.edx = c.edx << 4u;  // 002D09AE shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002D09B1 add edx, ecx
    c.ebx = R32(c.edx);  // 002D09B3 mov ebx, [edx]
    W32(c.esp + 0x60u, c.ebx);  // 002D09B5 mov [esp+0x60], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002D09B9 mov ebx, [edx+0x04]
    W32(c.esp + 0x64u, c.ebx);  // 002D09BC mov [esp+0x64], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002D09C0 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D09C3 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 002D09C6 mov [esp+0x6C], edx
    c.edx = c.eax;  // 002D09CA mov edx, eax
    c.edx = c.edx >> 6u;  // 002D09CC shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002D09CF and edx, 0x3F
    c.edx = c.edx << 4u;  // 002D09D2 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002D09D5 add edx, ecx
    c.eax = c.eax >> 12u;  // 002D09D7 shr eax, 0x0C
    W32(c.esp + 0x68u, c.ebx);  // 002D09DA mov [esp+0x68], ebx
    c.ebx = R32(c.edx);  // 002D09DE mov ebx, [edx]
    c.eax = c.eax & 0x3Fu;  // 002D09E0 and eax, 0x3F
    W32(c.esp + 0x70u, c.ebx);  // 002D09E3 mov [esp+0x70], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002D09E7 mov ebx, [edx+0x04]
    c.eax = c.eax << 4u;  // 002D09EA shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002D09ED add eax, ecx
    c.ecx = R32(c.eax);  // 002D09EF mov ecx, [eax]
    W32(c.esp + 0x74u, c.ebx);  // 002D09F1 mov [esp+0x74], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002D09F5 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D09F8 mov edx, [edx+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 002D09FB mov [esp+0x7C], edx
    c.edx = R32(c.eax + 0x4u);  // 002D09FF mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002D0A02 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D0A06 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002D0A09 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002D0A0D mov edx, [eax+0x0C]
    Push(c, 0xCu);  // 002D0A10 push 0x0C
    Push(c, 0x3u);  // 002D0A12 push 0x03
    W32(c.esp + 0x80u, c.ebx);  // 002D0A14 mov [esp+0x80], ebx
    W32(c.esp + 0x30u, c.ecx);  // 002D0A1B mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 002D0A1F mov [esp+0x34], edx
    CallAt(c, 0x0001D280, 0x002D0A28);  // 002D0A23 call 0x0001D280
    c.ecx = R32(c.edi + 0x4u);  // 002D0A28 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + 0x54u);  // 002D0A2B mov edx, [ecx+0x54]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 002D0A2E movss xmm0, dword ptr [esp+0x68]
    c.eax = c.esi + c.esi * 2;  // 002D0A34 lea eax, [esi+esi*2]
    c.eax = c.edx + c.eax * 4;  // 002D0A37 lea eax, [edx+eax*4]
    c.edx = R32(c.ecx + 0x44u);  // 002D0A3A mov edx, [ecx+0x44]
    W32(c.eax + c.edx * 1, c.xmm[0].u[0]);  // 002D0A3D movss [eax+edx*1], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002D0A42 movss xmm0, dword ptr [esp+0x6C]
    W32(c.eax + c.edx * 1 + 0x4u, c.xmm[0].u[0]);  // 002D0A48 movss [eax+edx*1+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002D0A4E movss xmm0, dword ptr [esp+0x70]
    c.eax = c.eax + c.edx;  // 002D0A54 add eax, edx
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002D0A56 movss [eax+0x08], xmm0
    c.eax = R32(c.edi + 0x4u);  // 002D0A5B mov eax, [edi+0x04]
    c.edx = R32(c.eax + 0x44u);  // 002D0A5E mov edx, [eax+0x44]
    c.ecx = R32(c.eax + 0x54u);  // 002D0A61 mov ecx, [eax+0x54]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 002D0A64 movss xmm0, dword ptr [esp+0x78]
    c.ecx = c.ecx + c.edx;  // 002D0A6A add ecx, edx
    c.esp = c.esp + 0x8u;  // 002D0A6C add esp, 0x08
    c.esi = c.esi + 1u;  // 002D0A6F inc esi
    c.edx = c.esi + c.esi * 2;  // 002D0A70 lea edx, [esi+esi*2]
    W32(c.ecx + c.edx * 4, c.xmm[0].u[0]);  // 002D0A73 movss [ecx+edx*4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 002D0A78 movss xmm0, dword ptr [esp+0x74]
    c.eax = c.ecx + c.edx * 4;  // 002D0A7E lea eax, [ecx+edx*4]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002D0A81 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 002D0A86 movss xmm0, dword ptr [esp+0x78]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002D0A8C movss [eax+0x08], xmm0
    c.eax = R32(c.edi + 0x4u);  // 002D0A91 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x54u);  // 002D0A94 mov ecx, [eax+0x54]
    c.ebx = R32(c.eax + 0x44u);  // 002D0A97 mov ebx, [eax+0x44]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002D0A9A movss xmm0, dword ptr [esp+0x20]
    c.esi = c.esi + 1u;  // 002D0AA0 inc esi
    c.ecx = c.ecx + c.ebx;  // 002D0AA1 add ecx, ebx
    c.edx = c.esi + c.esi * 2;  // 002D0AA3 lea edx, [esi+esi*2]
    c.eax = c.ecx + c.edx * 4;  // 002D0AA6 lea eax, [ecx+edx*4]
    W32(c.eax, c.xmm[0].u[0]);  // 002D0AA9 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002D0AAD movss xmm0, dword ptr [esp+0x24]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002D0AB3 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002D0AB8 movss xmm0, dword ptr [esp+0x28]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002D0ABE movss [eax+0x08], xmm0
    c.eax = R32(c.edi + 0x4u);  // 002D0AC3 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 002D0AC6 mov ecx, [eax+0x24]
    c.esi = c.esi + 1u;  // 002D0AC9 inc esi
    if ((c.ecx & 0x40000u) == 0) {  // 002D0AD0 jnz 0x002D0ADA
        c.ecx = c.eax + 0x44u;  // 002D0AD2 lea ecx, [eax+0x44]
        CallAt(c, 0x00066960, 0x002D0ADA);  // 002D0AD5 call 0x00066960
    }
    c.eax = R32(c.esp + 0x18u);  // 002D0ADA mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x40u);  // 002D0ADE mov ecx, [esp+0x40]
    c.eax = c.eax + 1u;  // 002D0AE2 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 002D0AE5 mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002D0994;  // 002D0AE9 jl 0x002D0994
    W32(c.esp + 0x88u, c.esi);  // 002D0AEF mov [esp+0x88], esi
loc_002D0AF6:
    c.eax = R32(0x9025A8u);  // 002D0AF6 mov eax, [0x009025A8]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 002D0AFB movss xmm0, dword ptr [esp+0x5C]
    c.ecx = R32(0x902904u);  // 002D0B01 mov ecx, [0x00902904]
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 002D0B07 movss [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002D0B10 movss xmm0, dword ptr [esp+0x50]
    c.eax = c.eax + 0x7u;  // 002D0B16 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 002D0B19 and eax, 0xFFFFFFF8
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 002D0B1C movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 002D0B25 movss xmm0, dword ptr [esp+0x54]
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 002D0B2B lea edx, [eax+ecx*4+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 002D0B2F mov [esp+0x1C], eax
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 002D0B33 movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002D0B3C movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, 0x0u);  // 002D0B44 mov dword ptr [eax], 0x00
    c.esi = c.esp + 0x1Cu;  // 002D0B4A lea esi, [esp+0x1C]
    c.ecx = c.esp + 0xB0u;  // 002D0B4E lea ecx, [esp+0xB0]
    W32(0x9025A8u, c.edx);  // 002D0B55 mov [0x009025A8], edx
    W32(c.eax + 0x4u, 0x0u);  // 002D0B5B mov dword ptr [eax+0x04], 0x00
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 002D0B62 movss [esp+0xBC], xmm0
    CallAt(c, 0x0023B2E0, 0x002D0B70);  // 002D0B6B call 0x0023B2E0
    c.ecx = R32(0x82E294u);  // 002D0B70 mov ecx, [0x0082E294]
    c.xmm[0] = M128(0x82E140u);  // 002D0B76 movaps xmm0, [0x0082E140]
    c.xmm[1] = M128(0x82E160u);  // 002D0B7D movaps xmm1, [0x0082E160]
    c.edx = R32(0x82E298u);  // 002D0B84 mov edx, [0x0082E298]
    c.eax = R32(0x82E290u);  // 002D0B8A mov eax, [0x0082E290]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D0B8F shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 002D0B93 mulps xmm1, xmm0
    M128(c.esp + 0x120u) = c.xmm[1];  // 002D0B96 movaps [esp+0x120], xmm1
    c.xmm[1] = M128(0x82E170u);  // 002D0B9E movaps xmm1, [0x0082E170]
    W32(c.esp + 0x154u, c.ecx);  // 002D0BA5 mov [esp+0x154], ecx
    c.ecx = c.esi;  // 002D0BAC mov ecx, esi
    MulPs(c.xmm[1], c.xmm[0]);  // 002D0BAE mulps xmm1, xmm0
    Push(c, c.ecx);  // 002D0BB1 push ecx
    M128(c.esp + 0x134u) = c.xmm[1];  // 002D0BB2 movaps [esp+0x134], xmm1
    c.xmm[1] = M128(0x82E180u);  // 002D0BBA movaps xmm1, [0x0082E180]
    W32(c.esp + 0x15Cu, c.edx);  // 002D0BC1 mov [esp+0x15C], edx
    W32(c.esp + 0x154u, c.eax);  // 002D0BC8 mov [esp+0x154], eax
    c.eax = R32(0x82E29Cu);  // 002D0BCF mov eax, [0x0082E29C]
    c.edx = c.esp + 0x124u;  // 002D0BD4 lea edx, [esp+0x124]
    Push(c, 0x0u);  // 002D0BDB push 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 002D0BDD mulps xmm1, xmm0
    Push(c, c.edx);  // 002D0BE0 push edx
    M128(c.esp + 0x14Cu) = c.xmm[1];  // 002D0BE1 movaps [esp+0x14C], xmm1
    W32(c.esp + 0x168u, c.eax);  // 002D0BE9 mov [esp+0x168], eax
    CallAt(c, 0x00067250, 0x002D0BF5);  // 002D0BF0 call 0x00067250
    Push(c, c.eax);  // 002D0BF5 push eax
    CallAt(c, 0x00068850, 0x002D0BFB);  // 002D0BF6 call 0x00068850
    c.edi = R32(c.esp + 0x68u);  // 002D0BFB mov edi, [esp+0x68]
    c.esp = c.esp + 0x10u;  // 002D0BFF add esp, 0x10
loc_002D0C02:
    c.esi = R32(c.esp + 0x10u);  // 002D0C02 mov esi, [esp+0x10]
loc_002D0C06:
    c.ecx = R32(c.esp + 0xCu);  // 002D0C06 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x48u);  // 002D0C0A mov eax, [esp+0x48]
    c.xmm[2] = M128(c.esp + 0xC0u);  // 002D0C0E movaps xmm2, [esp+0xC0]
    c.esi = c.esi + 1u;  // 002D0C16 inc esi
    c.ecx = c.ecx + 0x50u;  // 002D0C17 add ecx, 0x50
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.esi);  // 002D0C1C mov [esp+0x10], esi
    W32(c.esp + 0xCu, c.ecx);  // 002D0C20 mov [esp+0x0C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D0780;  // 002D0C24 jl 0x002D0780
    c.ecx = R32(c.esp + 0x3Cu);  // 002D0C2A mov ecx, [esp+0x3C]
    c.edx = R32(0x95F4FCu);  // 002D0C2E mov edx, [0x0095F4FC]
loc_002D0C34:
    c.esi = R32(c.esp + 0x14u);  // 002D0C34 mov esi, [esp+0x14]
    c.eax = R32(c.edx + 0xCu);  // 002D0C38 mov eax, [edx+0x0C]
    c.ecx = c.ecx + 1u;  // 002D0C3B inc ecx
    c.esi = c.esi + 0x4u;  // 002D0C3C add esi, 0x04
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 002D0C41 mov [esp+0x3C], ecx
    W32(c.esp + 0x14u, c.esi);  // 002D0C45 mov [esp+0x14], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002D0715;  // 002D0C49 jl 0x002D0715
loc_002D0C4F:
    c.edi = Pop(c);  // 002D0C4F pop edi
    c.esi = Pop(c);  // 002D0C50 pop esi
    c.ebx = Pop(c);  // 002D0C51 pop ebx
    c.esp = c.ebp;  // 002D0C52 mov esp, ebp
    c.ebp = Pop(c);  // 002D0C54 pop ebp
    return Ret(c);  // 002D0C55 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0001D0D0) { decomp::NavMesh_DrawDebugThunk(ctx); }
