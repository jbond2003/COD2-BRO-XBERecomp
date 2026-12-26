// cgame/cg_view: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CG_Tracer (0027D850)
// a bullet tracer from start to end: a quad width wide (four times with 0x00947df4) turned to face the view, drawn
// with the tracer shader (0x00975c4c); nothing when the line points at the view
void CG_Tracer(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0027D850 push ebp
    c.ebp = c.esp;  // 0027D851 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027D853 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xBCu;  // 0027D856 sub esp, 0xBC
    Push(c, c.esi);  // 0027D85C push esi
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0027D85D movss xmm1, dword ptr [edx+0x08]
    LoadSS(c, 0, R32(c.edx));  // 0027D862 movss xmm0, dword ptr [edx]
    c.xmm[6] = M128(0x82E660u);  // 0027D866 movaps xmm6, [0x0082E660]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0027D86D movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 0027D873 movss xmm1, dword ptr [edx+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027D878 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0027D87E movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0027D884 movss xmm1, dword ptr [ecx+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027D889 movss [esp+0x10], xmm0
    c.xmm[3] = M128(c.esp + 0x10u);  // 0027D88F movaps xmm3, [esp+0x10]
    LoadSS(c, 0, R32(c.ecx));  // 0027D894 movss xmm0, dword ptr [ecx]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0027D898 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0027D89E movss xmm1, dword ptr [ecx+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027D8A3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027D8A9 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0027D8AF movss [esp+0x14], xmm1
    c.xmm[4] = M128(c.esp + 0x10u);  // 0027D8B5 movaps xmm4, [esp+0x10]
    c.xmm[2] = c.xmm[4];  // 0027D8BA movaps xmm2, xmm4
    SubPs(c.xmm[2], c.xmm[3]);  // 0027D8BD subps xmm2, xmm3
    c.xmm[0] = c.xmm[2];  // 0027D8C0 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 0027D8C3 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0027D8C6 movaps xmm1, xmm0
    c.xmm[5] = c.xmm[0];  // 0027D8C9 movaps xmm5, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0027D8CC shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 0027D8D0 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0027D8D4 addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027D8D8 addss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 0027D8DC xorps xmm1, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 0027D8DF movaps [esp+0x20], xmm0
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 0027D8E4 movss xmm5, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[1].f[0]));  // 0027D8ED lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027D8F1 jnp 0x0027D93A
        c.xmm[5] = M128(0x82E620u);  // 0027D8F3 movaps xmm5, [0x0082E620]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 0027D8FA andnps xmm5, xmm0
        M128(c.esp + 0x20u) = c.xmm[5];  // 0027D8FD movaps [esp+0x20], xmm5
        { float a = c.xmm[0].f[0], b = c.xmm[5].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0027D902 rsqrtss xmm0, xmm5
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0027D906 movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 0027D90C movaps xmm0, [esp+0x20]
        c.xmm[7] = c.xmm[0];  // 0027D911 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0027D914 mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 0027D918 mulss xmm7, xmm5
        c.xmm[5] = c.xmm[6];  // 0027D91C movaps xmm5, xmm6
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 0027D91F subss xmm5, xmm7
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0027D923 mulss xmm5, xmm0
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x82E670u));  // 0027D927 mulss xmm5, [0x0082E670]
        M128(c.esp + 0x20u) = c.xmm[5];  // 0027D92F movaps [esp+0x20], xmm5
        c.eax = c.esp + 0x20u;  // 0027D934 lea eax, [esp+0x20]
        goto loc_0027D93F;  // 0027D938 jmp 0x0027D93F
    }
    c.eax = 0x82E6A0u;  // 0027D93A mov eax, 0x82E6A0
loc_0027D93F:
    c.esi = R32(c.eax);  // 0027D93F mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 0027D941 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 0027D945 mov esi, [eax+0x04]
    AddPs(c.xmm[3], c.xmm[4]);  // 0027D948 addps xmm3, xmm4
    LoadSS(c, 4, R32(0x972BB8u));  // 0027D94B movss xmm4, dword ptr [0x00972BB8]
    W32(c.esp + 0x14u, c.esi);  // 0027D953 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 0027D957 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0027D95A mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 0027D95D mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 0027D961 mov [esp+0x1C], eax
    c.xmm[0] = M128(c.esp + 0x10u);  // 0027D965 movaps xmm0, [esp+0x10]
    c.xmm[5] = c.xmm[0];  // 0027D96A movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 0027D96D shufps xmm5, xmm0, 0x00
    LoadSS(c, 0, R32(0x83EB24u));  // 0027D971 movss xmm0, dword ptr [0x0083EB24]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0027D979 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[3], c.xmm[0]);  // 0027D97D mulps xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 0027D980 movaps xmm0, xmm3
    LoadSS(c, 3, R32(0x972BB0u));  // 0027D983 movss xmm3, dword ptr [0x00972BB0]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0027D98B movss [esp+0x18], xmm4
    LoadSS(c, 4, R32(0x972BB4u));  // 0027D991 movss xmm4, dword ptr [0x00972BB4]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0027D999 movss [esp+0x1C], xmm3
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 0027D99F movss [esp+0x10], xmm3
    MulPs(c.xmm[2], c.xmm[5]);  // 0027D9A5 mulps xmm2, xmm5
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0027D9A8 movss [esp+0x14], xmm4
    c.xmm[3] = M128(c.esp + 0x10u);  // 0027D9AE movaps xmm3, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[3]);  // 0027D9B3 subps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 0027D9B6 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xC9u);  // 0027D9B9 shufps xmm3, xmm0, 0xC9
    MulPs(c.xmm[3], c.xmm[2]);  // 0027D9BD mulps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 0027D9C0 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xC9u);  // 0027D9C3 shufps xmm4, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[4]);  // 0027D9C7 mulps xmm0, xmm4
    SubPs(c.xmm[0], c.xmm[3]);  // 0027D9CA subps xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 0027D9CD movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 0027D9D0 shufps xmm2, xmm0, 0xC9
    c.xmm[0] = c.xmm[2];  // 0027D9D4 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 0027D9D7 mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 0027D9DA movaps xmm4, xmm0
    c.xmm[3] = c.xmm[0];  // 0027D9DD movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0027D9E0 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0027D9E4 shufps xmm4, xmm0, 0x55
    c.xmm[5] = c.xmm[0];  // 0027D9E8 movaps xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0027D9EB addss xmm5, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0027D9EF addss xmm5, xmm3
    LoadSS(c, 3, R32(0x83F050u));  // 0027D9F3 movss xmm3, dword ptr [0x0083F050]
    M128(c.esp + 0x20u) = c.xmm[5];  // 0027D9FB movaps [esp+0x20], xmm5
    if (c.xmm[3].f[0] > F(c.esp + 0x20u)) goto loc_0027DCA4;  // 0027DA05 jnbe 0x0027DCA4
    c.xmm[3] = c.xmm[0];  // 0027DA0B movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 0027DA0E movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0027DA11 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0027DA15 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0027DA19 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0027DA1D addss xmm0, xmm3
    c.xmm[3] = M128(0x82E680u);  // 0027DA21 movaps xmm3, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 0027DA2B movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 0027DA30 jnz 0x0027DA59
        c.eax = R32(c.esp + 0x10u);  // 0027DA32 mov eax, [esp+0x10]
        W32(c.esp + 0x20u, c.eax);  // 0027DA36 mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x14u);  // 0027DA3A mov eax, [esp+0x14]
        W32(c.esp + 0x24u, c.eax);  // 0027DA3E mov [esp+0x24], eax
        c.eax = R32(c.esp + 0x18u);  // 0027DA42 mov eax, [esp+0x18]
        W32(c.esp + 0x28u, c.eax);  // 0027DA46 mov [esp+0x28], eax
        c.eax = R32(c.esp + 0x1Cu);  // 0027DA4A mov eax, [esp+0x1C]
        W32(c.esp + 0x2Cu, c.eax);  // 0027DA4E mov [esp+0x2C], eax
        c.xmm[4] = M128(c.esp + 0x20u);  // 0027DA52 movaps xmm4, [esp+0x20]
        goto loc_0027DA8B;  // 0027DA57 jmp 0x0027DA8B
    }
    M128(c.esp + 0x20u) = c.xmm[0];  // 0027DA59 movaps [esp+0x20], xmm0
    { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0027DA5E rsqrtss xmm3, xmm0
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0027DA62 movss [esp+0x20], xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 0027DA68 movaps xmm3, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0027DA6D mulss xmm0, xmm3
    c.xmm[4] = c.xmm[0];  // 0027DA71 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0027DA74 mulss xmm4, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 0027DA78 subss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0027DA7C mulss xmm6, xmm0
    c.xmm[4] = c.xmm[6];  // 0027DA80 movaps xmm4, xmm6
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x82E670u));  // 0027DA83 mulss xmm4, [0x0082E670]
loc_0027DA8B:
    LoadSS(c, 0, R32(0x83EB20u));  // 0027DA8B movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(0x947DF4u);  // 0027DA93 mov eax, [0x00947DF4]
    ua = c.eax;
    LoadSS(c, 6, R32(c.ebp + 0x8u));  // 0027DA9A movss xmm6, dword ptr [ebp+0x08]
    c.xmm[3].u[0] = c.xmm[0].u[0];  // 0027DA9F movss xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0027DAA3 shufps xmm3, xmm3, 0x00
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 0027DAA7 divss xmm3, xmm4
    c.xmm[4] = c.xmm[3];  // 0027DAAB movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 0027DAAE shufps xmm4, xmm3, 0x00
    MulPs(c.xmm[2], c.xmm[4]);  // 0027DAB2 mulps xmm2, xmm4
    M128(c.esp + 0x10u) = c.xmm[2];  // 0027DAB5 movaps [esp+0x10], xmm2
    if (ua != 0) {  // 0027DABA jz 0x0027DAC4
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x83100Cu));  // 0027DABC mulss xmm6, [0x0083100C]
    }
    LoadSS(c, 7, R32(c.esp + 0x10u));  // 0027DAC4 movss xmm7, dword ptr [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 0027DACA movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 0027DAD0 movss xmm5, dword ptr [esp+0x18]
    c.xmm[3] = c.xmm[7];  // 0027DAD6 movaps xmm3, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0027DAD9 mulss xmm3, xmm6
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 0027DADD mulss xmm4, xmm6
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0027DAE1 mulss xmm5, xmm6
    c.xmm[2] = c.xmm[3];  // 0027DAE5 movaps xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ecx));  // 0027DAE8 addss xmm2, [ecx]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edx));  // 0027DAEC addss xmm3, [edx]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0027DAF0 movss [esp+0x40], xmm2
    c.xmm[2] = c.xmm[4];  // 0027DAF6 movaps xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ecx + 0x4u));  // 0027DAF9 addss xmm2, [ecx+0x04]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.edx + 0x4u));  // 0027DAFE addss xmm4, [edx+0x04]
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0027DB03 movss [esp+0x44], xmm2
    c.xmm[2] = c.xmm[5];  // 0027DB09 movaps xmm2, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ecx + 0x8u));  // 0027DB0C addss xmm2, [ecx+0x08]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.edx + 0x8u));  // 0027DB11 addss xmm5, [edx+0x08]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0027DB16 movss [esp+0x48], xmm2
    c.xmm[2] = c.xmm[1];  // 0027DB1C movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0027DB1F subss xmm2, xmm6
    c.xmm[6] = c.xmm[2];  // 0027DB23 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0027DB26 mulss xmm6, xmm7
    W32(c.esp + 0x3Cu, c.xmm[6].u[0]);  // 0027DB2A movss [esp+0x3C], xmm6
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], F(c.ecx));  // 0027DB30 addss xmm6, [ecx]
    SetLow8(c.eax, 0xFFu);  // 0027DB34 mov al, 0xFF
    W32(c.esp + 0x60u, c.xmm[6].u[0]);  // 0027DB36 movss [esp+0x60], xmm6
    c.xmm[6] = c.xmm[2];  // 0027DB3C movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x14u));  // 0027DB3F mulss xmm6, [esp+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x18u));  // 0027DB45 mulss xmm2, [esp+0x18]
    c.xmm[7] = c.xmm[6];  // 0027DB4B movaps xmm7, xmm6
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], F(c.ecx + 0x4u));  // 0027DB4E addss xmm7, [ecx+0x04]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], F(c.edx + 0x4u));  // 0027DB53 addss xmm6, [edx+0x04]
    W32(c.esp + 0x64u, c.xmm[7].u[0]);  // 0027DB58 movss [esp+0x64], xmm7
    c.xmm[7] = c.xmm[2];  // 0027DB5E movaps xmm7, xmm2
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], F(c.ecx + 0x8u));  // 0027DB61 addss xmm7, [ecx+0x08]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.edx + 0x8u));  // 0027DB66 addss xmm2, [edx+0x08]
    W32(c.esp + 0x68u, c.xmm[7].u[0]);  // 0027DB6B movss [esp+0x68], xmm7
    LoadSS(c, 7, R32(c.esp + 0x3Cu));  // 0027DB71 movss xmm7, dword ptr [esp+0x3C]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], F(c.edx));  // 0027DB77 addss xmm7, [edx]
    c.ecx = c.esp + 0x40u;  // 0027DB7B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0027DB7F push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0027DB80 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0027DB86 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0027DB8C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0027DB92 movss [esp+0x5C], xmm0
    W8(c.esp + 0x60u, uint8_t((c.eax & 0xFF)));  // 0027DB98 mov byte ptr [esp+0x60], al
    W8(c.esp + 0x61u, uint8_t((c.eax & 0xFF)));  // 0027DB9C mov byte ptr [esp+0x61], al
    W8(c.esp + 0x62u, uint8_t((c.eax & 0xFF)));  // 0027DBA0 mov byte ptr [esp+0x62], al
    W8(c.esp + 0x63u, uint8_t((c.eax & 0xFF)));  // 0027DBA4 mov byte ptr [esp+0x63], al
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0027DBA8 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0027DBAE movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0027DBB4 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0027DBBA movss [esp+0x7C], xmm1
    W8(c.esp + 0x80u, uint8_t((c.eax & 0xFF)));  // 0027DBC0 mov byte ptr [esp+0x80], al
    W8(c.esp + 0x81u, uint8_t((c.eax & 0xFF)));  // 0027DBC7 mov byte ptr [esp+0x81], al
    W8(c.esp + 0x82u, uint8_t((c.eax & 0xFF)));  // 0027DBCE mov byte ptr [esp+0x82], al
    W8(c.esp + 0x83u, uint8_t((c.eax & 0xFF)));  // 0027DBD5 mov byte ptr [esp+0x83], al
    W32(c.esp + 0x84u, c.xmm[7].u[0]);  // 0027DBDC movss [esp+0x84], xmm7
    W32(c.esp + 0x88u, c.xmm[6].u[0]);  // 0027DBE5 movss [esp+0x88], xmm6
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 0027DBEE movss [esp+0x8C], xmm2
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0027DBF7 movss [esp+0x90], xmm1
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 0027DC00 movss [esp+0x94], xmm1
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 0027DC09 movss [esp+0x98], xmm1
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 0027DC12 movss [esp+0x9C], xmm1
    W8(c.esp + 0xA0u, uint8_t((c.eax & 0xFF)));  // 0027DC1B mov byte ptr [esp+0xA0], al
    W8(c.esp + 0xA1u, uint8_t((c.eax & 0xFF)));  // 0027DC22 mov byte ptr [esp+0xA1], al
    W8(c.esp + 0xA2u, uint8_t((c.eax & 0xFF)));  // 0027DC29 mov byte ptr [esp+0xA2], al
    W8(c.esp + 0xA3u, uint8_t((c.eax & 0xFF)));  // 0027DC30 mov byte ptr [esp+0xA3], al
    W32(c.esp + 0xA4u, c.xmm[3].u[0]);  // 0027DC37 movss [esp+0xA4], xmm3
    W32(c.esp + 0xA8u, c.xmm[4].u[0]);  // 0027DC40 movss [esp+0xA8], xmm4
    W32(c.esp + 0xACu, c.xmm[5].u[0]);  // 0027DC49 movss [esp+0xAC], xmm5
    W32(c.esp + 0xB0u, c.xmm[1].u[0]);  // 0027DC52 movss [esp+0xB0], xmm1
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0027DC5B movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 0027DC64 movss [esp+0xB8], xmm1
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0027DC6D movss [esp+0xBC], xmm0
    W8(c.esp + 0xC0u, uint8_t((c.eax & 0xFF)));  // 0027DC76 mov byte ptr [esp+0xC0], al
    W8(c.esp + 0xC1u, uint8_t((c.eax & 0xFF)));  // 0027DC7D mov byte ptr [esp+0xC1], al
    W8(c.esp + 0xC2u, uint8_t((c.eax & 0xFF)));  // 0027DC84 mov byte ptr [esp+0xC2], al
    W8(c.esp + 0xC3u, uint8_t((c.eax & 0xFF)));  // 0027DC8B mov byte ptr [esp+0xC3], al
    Push(c, 0x4u);  // 0027DC92 push 0x04
    c.edx = R32(0x975C4Cu);  // 0027DC94 mov edx, [0x00975C4C]
    Push(c, c.edx);  // 0027DC9A push edx
    CallAt(c, R32(0x928518u), 0x0027DCA1);  // 0027DC9B call [0x00928518]
    c.esp = c.esp + 0xCu;  // 0027DCA1 add esp, 0x0C
loc_0027DCA4:
    c.esi = Pop(c);  // 0027DCA4 pop esi
    c.esp = c.ebp;  // 0027DCA5 mov esp, ebp
    c.ebp = Pop(c);  // 0027DCA7 pop ebp
    return Ret(c);  // 0027DCA8 ret
}

// CG_UpdateShellShock (0027E540)
// shell shock this frame, for a shock that started at start (0: none) and lasts duration ms: its sound, the screen's
// blur and blend, the view kick, and whether it is still on (0x00961770); outside it, all of them reset
void CG_UpdateShellShock(X86Context& c) {
    Push(c, c.ebx);  // 0027E540 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0027E541 mov ebx, [esp+0x08]
    Push(c, c.edi);  // 0027E545 push edi
    c.edi = R32(0x97253Cu);  // 0027E546 mov edi, [0x0097253C]
    c.edi = c.edi - c.eax;  // 0027E54C sub edi, eax
    if (c.eax == 0) goto loc_0027E586;  // 0027E550 jz 0x0027E586
    if (int32_t(c.edi) < 0) goto loc_0027E586;  // 0027E554 jl 0x0027E586
    if (int32_t(c.edi) > int32_t(c.esi)) goto loc_0027E586;  // 0027E558 jnle 0x0027E586
    Push(c, c.esi);  // 0027E55A push esi
    Push(c, c.edi);  // 0027E55B push edi
    CallAt(c, 0x0027C5C0, 0x0027E561);  // 0027E55C call 0x0027C5C0
    Push(c, c.esi);  // 0027E561 push esi
    c.edx = c.edi;  // 0027E562 mov edx, edi
    c.ecx = c.ebx;  // 0027E564 mov ecx, ebx
    CallAt(c, 0x00278ED0, 0x0027E56B);  // 0027E566 call 0x00278ED0
    c.esp = c.esp + 0xCu;  // 0027E56B add esp, 0x0C
    c.eax = c.esi;  // 0027E56E mov eax, esi
    c.edx = c.ebx;  // 0027E570 mov edx, ebx
    CallAt(c, 0x00276F70, 0x0027E577);  // 0027E572 call 0x00276F70
    c.eax = 0u;  // 0027E577 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 0027E57B setl al
    c.edi = Pop(c);  // 0027E57E pop edi
    c.ebx = Pop(c);  // 0027E57F pop ebx
    W32(0x961770u, c.eax);  // 0027E580 mov [0x00961770], eax
    return Ret(c);  // 0027E585 ret
loc_0027E586:
    CallAt(c, 0x0027B860, 0x0027E58B);  // 0027E586 call 0x0027B860
    LoadSS(c, 0, R32(0x83EB20u));  // 0027E58B movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0027E593 push 0x00
    W32(0x973A58u, c.xmm[0].u[0]);  // 0027E595 movss [0x00973A58], xmm0
    c.xmm[0] = X86Xmm{};  // 0027E59D xorps xmm0, xmm0
    Push(c, 0x0u);  // 0027E5A0 push 0x00
    Push(c, 0x2u);  // 0027E5A2 push 0x02
    W32(0x961778u, c.xmm[0].u[0]);  // 0027E5A4 movss [0x00961778], xmm0
    W32(0x96177Cu, c.xmm[0].u[0]);  // 0027E5AC movss [0x0096177C], xmm0
    CallAt(c, 0x0005E5C0, 0x0027E5B9);  // 0027E5B4 call 0x0005E5C0
    c.xmm[0] = X86Xmm{};  // 0027E5B9 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 0027E5BC add esp, 0x0C
    c.edi = Pop(c);  // 0027E5BF pop edi
    W32(0x973A5Cu, c.xmm[0].u[0]);  // 0027E5C0 movss [0x00973A5C], xmm0
    W32(0x973A60u, c.xmm[0].u[0]);  // 0027E5C8 movss [0x00973A60], xmm0
    W32(0x961770u, 0x0u);  // 0027E5D0 mov dword ptr [0x00961770], 0x00
    c.ebx = Pop(c);  // 0027E5DA pop ebx
    return Ret(c);  // 0027E5DB ret
}

// CG_ShakeCamera (0027FC40)
// this frame's camera shake: the strongest shake now (or the scripts' earthquake at 0x009730a0), at most 1, moves
// the view's origin (0x00972bb0) at random and swings its angles (0x00972bf0) on three sine waves; with no shake a
// new random phase (0x0097309c) is picked
void CG_ShakeCamera(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x94C7A4u);  // 0027FC40 mov eax, [0x0094C7A4]
    c.esp = c.esp - 0x18u;  // 0027FC45 sub esp, 0x18
    if (c.eax != 0) goto loc_0027FE0C;  // 0027FC4A jnz 0x0027FE0C
    c.eax = R32(0x9496B4u);  // 0027FC50 mov eax, [0x009496B4]
    if (c.eax == 0) goto loc_0027FE0C;  // 0027FC57 jz 0x0027FE0C
    c.xmm[6] = X86Xmm{};  // 0027FC5D xorps xmm6, xmm6
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));  // 0027FC60 cvtsi2ss xmm0, [0x0097253C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F07Cu));  // 0027FC68 mulss xmm0, [0x0083F07C]
    Push(c, c.esi);  // 0027FC70 push esi
    c.xmm[5] = c.xmm[6];  // 0027FC71 movaps xmm5, xmm6
    W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 0027FC74 movss [esp+0x04], xmm5
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027FC7A movss [esp+0x08], xmm0
    c.esi = 0x973010u;  // 0027FC80 mov esi, 0x973010
loc_0027FC85:
    c.eax = c.esi - 0x4u;  // 0027FC85 lea eax, [esi-0x04]
    CallAt(c, 0x0027D2F0, 0x0027FC8D);  // 0027FC88 call 0x0027D2F0
    if (c.eax == 0) goto loc_0027FC9F;  // 0027FC8F jz 0x0027FC9F
    LoadSS(c, 0, R32(c.esi));  // 0027FC91 movss xmm0, dword ptr [esi]
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_0027FC9F;  // 0027FC98 jbe 0x0027FC9F
    LoadSS(c, 5, R32(c.esi + 0x18u));  // 0027FC9A movss xmm5, dword ptr [esi+0x18]
loc_0027FC9F:
    c.esi = c.esi + 0x24u;  // 0027FC9F add esi, 0x24
    if (int32_t(c.esi) < int32_t(0x9730A0u)) goto loc_0027FC85;  // 0027FCA8 jl 0x0027FC85
    LoadSS(c, 0, R32(0x9730A0u));  // 0027FCAA movss xmm0, dword ptr [0x009730A0]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 0027FCB5 movss [esp+0x04], xmm5
    if (fa > fb) {  // 0027FCBB jbe 0x0027FCC6
        c.xmm[5] = c.xmm[0];  // 0027FCBD movaps xmm5, xmm0
        W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 0027FCC0 movss [esp+0x04], xmm5
    }
    if (c.xmm[6].f[0] >= c.xmm[5].f[0]) {  // 0027FCC9 jb 0x0027FCF9
        CallAt(c, 0x001EFCC0, 0x0027FCD0);  // 0027FCCB call 0x001EFCC0
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027FCD0 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECF8u));  // 0027FCD4 mulss xmm0, [0x0083ECF8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0027FCDC subss xmm0, [0x0083EB20]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 0027FCE4 mulss xmm0, [0x0083ED00]
        W32(0x97309Cu, c.xmm[0].u[0]);  // 0027FCEC movss [0x0097309C], xmm0
        c.esi = Pop(c);  // 0027FCF4 pop esi
        c.esp = c.esp + 0x18u;  // 0027FCF5 add esp, 0x18
        return Ret(c);  // 0027FCF8 ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0027FCF9 movss xmm0, dword ptr [0x0083EB20]
    if (c.xmm[5].f[0] > c.xmm[0].f[0]) {  // 0027FD04 jbe 0x0027FD0F
        c.xmm[5] = c.xmm[0];  // 0027FD06 movaps xmm5, xmm0
        W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 0027FD09 movss [esp+0x04], xmm5
    }
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x83ECA0u));  // 0027FD0F mulss xmm5, [0x0083ECA0]
    W32(c.esp + 0xCu, c.xmm[5].u[0]);  // 0027FD17 movss [esp+0x0C], xmm5
    c.esi = 0u;  // 0027FD1D xor esi, esi
loc_0027FD20:
    CallAt(c, 0x001EFCC0, 0x0027FD25);  // 0027FD20 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027FD25 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECF8u));  // 0027FD29 mulss xmm0, [0x0083ECF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0027FD31 subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0027FD39 mulss xmm0, [esp+0x0C]
    W32(c.esp + c.esi * 4 + 0x10u, c.xmm[0].u[0]);  // 0027FD3F movss [esp+esi*4+0x10], xmm0
    c.esi = c.esi + 1u;  // 0027FD45 inc esi
    if (int32_t(c.esi) < int32_t(0x3u)) goto loc_0027FD20;  // 0027FD49 jl 0x0027FD20
    x87_push(c, double(F(c.esp + 0x8u)));  // 0027FD4B fld [esp+0x08]
    LoadSS(c, 0, R32(0x972BB0u));  // 0027FD4F movss xmm0, dword ptr [0x00972BB0]
    { uint32_t ea = (uint32_t)(0x83F078u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FD57 fmul [0x0083F078]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0027FD5D addss xmm0, [esp+0x10]
    W32(0x972BB0u, c.xmm[0].u[0]);  // 0027FD63 movss [0x00972BB0], xmm0
    LoadSS(c, 0, R32(0x972BB4u));  // 0027FD6B movss xmm0, dword ptr [0x00972BB4]
    { uint32_t ea = (uint32_t)(0x97309Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FD73 fadd [0x0097309C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0027FD79 addss xmm0, [esp+0x14]
    W32(0x972BB4u, c.xmm[0].u[0]);  // 0027FD7F movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 0027FD87 movss xmm0, dword ptr [0x00972BB8]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0027FD8F fsin
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 0027FD91 addss xmm0, [esp+0x18]
    W32(0x972BB8u, c.xmm[0].u[0]);  // 0027FD97 movss [0x00972BB8], xmm0
    c.esi = Pop(c);  // 0027FD9F pop esi
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDA0 fmul [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDA3 fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EB00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDA6 fmul [0x0083EB00]
    { uint32_t ea = (uint32_t)(0x972BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDAC fadd [0x00972BF0]
    FstpF(c, 0x972BF0u);  // 0027FDB2 fstp [0x00972BF0]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0027FDB8 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83F074u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDBC fmul [0x0083F074]
    { uint32_t ea = (uint32_t)(0x97309Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDC2 fadd [0x0097309C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0027FDC8 fsin
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDCA fmul [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDCD fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EBB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDD0 fmul [0x0083EBB8]
    { uint32_t ea = (uint32_t)(0x972BF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDD6 fadd [0x00972BF4]
    FstpF(c, 0x972BF4u);  // 0027FDDC fstp [0x00972BF4]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0027FDE2 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83F070u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDE6 fmul [0x0083F070]
    { uint32_t ea = (uint32_t)(0x97309Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDEC fadd [0x0097309C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0027FDF2 fsin
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDF4 fmul [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDF7 fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FDFA fmul [0x0083EB98]
    { uint32_t ea = (uint32_t)(0x972BF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027FE00 fadd [0x00972BF8]
    FstpF(c, 0x972BF8u);  // 0027FE06 fstp [0x00972BF8]
loc_0027FE0C:
    c.esp = c.esp + 0x18u;  // 0027FE0C add esp, 0x18
    return Ret(c);  // 0027FE0F ret
}

// CG_StartShakeCamera (0027FE10)
// a new camera shake at origin: {start, scale, duration, radius, origin, strength, ...}; it takes a free slot (not
// started yet or finished), else the weakest one if that is weaker than this shake
void CG_StartShakeCamera(X86Context& c) {
    c.xmm[1] = X86Xmm{};  // 0027FE10 xorps xmm1, xmm1
    c.esp = c.esp - 0x24u;  // 0027FE13 sub esp, 0x24
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_0027FF18;  // 0027FE19 jnb 0x0027FF18
    c.ecx = R32(0x9496B4u);  // 0027FE1F mov ecx, [0x009496B4]
    if (c.ecx == 0) goto loc_0027FF18;  // 0027FE27 jz 0x0027FF18
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027FE2D movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x28u)));  // 0027FE33 cvtsi2ss xmm0, [esp+0x28]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027FE39 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0027FE3F movss xmm0, dword ptr [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027FE43 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0027FE49 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027FE4E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0027FE54 movss xmm0, dword ptr [eax+0x08]
    Push(c, c.esi);  // 0027FE59 push esi
    c.esi = R32(0x97253Cu);  // 0027FE5A mov esi, [0x0097253C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027FE60 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0027FE66 movss xmm0, dword ptr [esp+0x30]
    c.eax = c.esp + 0x4u;  // 0027FE6C lea eax, [esp+0x04]
    W32(c.esp + 0x4u, c.esi);  // 0027FE70 mov [esp+0x04], esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027FE74 movss [esp+0x10], xmm0
    CallAt(c, 0x0027D2F0, 0x0027FE7F);  // 0027FE7A call 0x0027D2F0
    c.edx = 0u;  // 0027FE7F xor edx, edx
    c.eax = 0x97300Cu;  // 0027FE81 mov eax, 0x97300C
    Push(c, c.edi);  // 0027FE86 push edi
loc_0027FE87:
    c.ecx = R32(c.eax);  // 0027FE87 mov ecx, [eax]
    if (int32_t(c.ecx) > int32_t(c.esi)) goto loc_0027FF01;  // 0027FE8B jnle 0x0027FF01
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027FE8D cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 0027FE91 addss xmm0, [eax+0x08]
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 0027FE96 cvtsi2ss xmm1, esi
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_0027FF01;  // 0027FE9D jnb 0x0027FF01
    c.eax = c.eax + 0x24u;  // 0027FE9F add eax, 0x24
    c.edx = c.edx + 1u;  // 0027FEA2 inc edx
    if (int32_t(c.eax) < int32_t(0x97309Cu)) goto loc_0027FE87;  // 0027FEA8 jl 0x0027FE87
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0027FEAA movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(0x973028u));  // 0027FEB0 movss xmm1, dword ptr [0x00973028]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027FEBB jbe 0x0027FEC2
        c.xmm[0] = c.xmm[1];  // 0027FEBD movaps xmm0, xmm1
        c.edx = 0u;  // 0027FEC0 xor edx, edx
    }
    LoadSS(c, 1, R32(0x97304Cu));  // 0027FEC2 movss xmm1, dword ptr [0x0097304C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027FECD jbe 0x0027FED7
        c.xmm[0] = c.xmm[1];  // 0027FECF movaps xmm0, xmm1
        c.edx = 0x1u;  // 0027FED2 mov edx, 0x01
    }
    LoadSS(c, 1, R32(0x973070u));  // 0027FED7 movss xmm1, dword ptr [0x00973070]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027FEE2 jbe 0x0027FEEC
        c.xmm[0] = c.xmm[1];  // 0027FEE4 movaps xmm0, xmm1
        c.edx = 0x2u;  // 0027FEE7 mov edx, 0x02
    }
    if (c.xmm[0].f[0] > F(0x973094u)) {  // 0027FEF3 jbe 0x0027FEFC
        c.edx = 0x3u;  // 0027FEF5 mov edx, 0x03
        goto loc_0027FF01;  // 0027FEFA jmp 0x0027FF01
    }
    if (c.edx == 0x4u) goto loc_0027FF16;  // 0027FEFF jz 0x0027FF16
loc_0027FF01:
    c.edi = c.edx + c.edx * 8;  // 0027FF01 lea edi, [edx+edx*8]
    c.esi = c.esp + 0x8u;  // 0027FF04 lea esi, [esp+0x08]
    c.edi = c.edi * 4 + 0x97300Cu;  // 0027FF08 lea edi, [edi*4+0x97300C]
    c.ecx = 0x9u;  // 0027FF0F mov ecx, 0x09
    x86_rep_movs(c, kernel::g_base, 4);  // 0027FF14 rep movsd
loc_0027FF16:
    c.edi = Pop(c);  // 0027FF16 pop edi
    c.esi = Pop(c);  // 0027FF17 pop esi
loc_0027FF18:
    c.esp = c.esp + 0x24u;  // 0027FF18 add esp, 0x24
    return Ret(c);  // 0027FF1B ret
}

// CG_ProjectViewDirToScreen (0027FF20)
// where the direction of the angles at 0x00972fa0 (pitch, yaw) falls on the 640x480 screen, from its middle (x to
// out_x, y to out_y); 0, 0 when it points behind the view
void CG_ProjectViewDirToScreen(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 0027FF20 sub esp, 0x1C
    LoadSS(c, 0, R32(0x972FA0u));  // 0027FF23 movss xmm0, dword ptr [0x00972FA0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027FF2B movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x972FA4u));  // 0027FF31 movss xmm0, dword ptr [0x00972FA4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0027FF39 mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 0027FF41 push ecx
    c.ecx = c.esp + 0x8u;  // 0027FF42 lea ecx, [esp+0x08]
    c.eax = c.esp + 0xCu;  // 0027FF46 lea eax, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 0027FF4A movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0027FF54);  // 0027FF4F call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0027FF54 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0027FF5A mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x4u;  // 0027FF62 lea ecx, [esp+0x04]
    c.eax = c.esp + 0x10u;  // 0027FF66 lea eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0027FF6A movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0027FF74);  // 0027FF6F call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0027FF74 movss xmm0, dword ptr [esp+0x04]
    c.xmm[3] = X86Xmm{};  // 0027FF7A xorps xmm3, xmm3
    c.xmm[1] = c.xmm[0];  // 0027FF7D movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0027FF80 mulss xmm0, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 0027FF86 mulss xmm1, [esp+0x08]
    c.xmm[4] = c.xmm[0];  // 0027FF8C movaps xmm4, xmm0
    LoadSS(c, 0, R32(0x972BC8u));  // 0027FF8F movss xmm0, dword ptr [0x00972BC8]
    c.xmm[2] = c.xmm[3];  // 0027FF97 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x10u);  // 0027FF9A subss xmm2, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027FFA0 mulss xmm0, xmm2
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0027FFA4 movss [esp+0x1C], xmm2
    LoadSS(c, 2, R32(0x972BC4u));  // 0027FFAA movss xmm2, dword ptr [0x00972BC4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0027FFB2 mulss xmm2, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027FFB6 addss xmm0, xmm2
    LoadSS(c, 2, R32(0x972BC0u));  // 0027FFBA movss xmm2, dword ptr [0x00972BC0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0027FFC2 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027FFC6 addss xmm0, xmm2
    c.esp = c.esp + 0x4u;  // 0027FFCA add esp, 0x04
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027FFD0 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0027FFD6 movss [esp+0x14], xmm4
    W32(c.esp, c.xmm[0].u[0]);  // 0027FFDC movss [esp], xmm0
    if (fa >= fb) goto loc_0028008B;  // 0027FFE1 jnb 0x0028008B
    if (c.xmm[3].f[0] >= F(0x972BA0u)) goto loc_0028008B;  // 0027FFEE jnb 0x0028008B
    if (c.xmm[3].f[0] >= F(0x972BA4u)) goto loc_0028008B;  // 0027FFFB jnb 0x0028008B
    x87_push(c, double(F(0x972BD4u)));  // 00280001 fld [0x00972BD4]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00280007 fmul [esp+0x18]
    x87_push(c, double(F(0x972BD0u)));  // 0028000B fld [0x00972BD0]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00280011 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00280015 faddp st1, st0
    x87_push(c, double(F(0x972BCCu)));  // 00280017 fld [0x00972BCC]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028001D fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00280021 faddp st1, st0
    x87_push(c, double(F(0x972BA0u)));  // 00280023 fld [0x00972BA0]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00280029 fmul [0x0083ECF0]
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 0028002F fptan
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00280031 fstp st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00280033 fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00280035 fxch st1
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00280037 fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 0028003A fdivp st1, st0
    { uint32_t ea = (uint32_t)(0x83F084u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028003C fmul [0x0083F084]
    FstpF(c, c.edi);  // 00280042 fstp [edi]
    x87_push(c, double(F(0x972BE0u)));  // 00280044 fld [0x00972BE0]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028004A fmul [esp+0x18]
    x87_push(c, double(F(0x972BDCu)));  // 0028004E fld [0x00972BDC]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00280054 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00280058 faddp st1, st0
    x87_push(c, double(F(0x972BD8u)));  // 0028005A fld [0x00972BD8]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00280060 fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00280064 faddp st1, st0
    x87_push(c, double(F(0x972BA4u)));  // 00280066 fld [0x00972BA4]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028006C fmul [0x0083ECF0]
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 00280072 fptan
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00280074 fstp st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00280076 fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00280078 fxch st1
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028007A fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 0028007D fdivp st1, st0
    { uint32_t ea = (uint32_t)(0x83F080u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028007F fmul [0x0083F080]
    FstpF(c, c.esi);  // 00280085 fstp [esi]
    c.esp = c.esp + 0x1Cu;  // 00280087 add esp, 0x1C
    return Ret(c);  // 0028008A ret
loc_0028008B:
    W32(c.edi, c.xmm[3].u[0]);  // 0028008B movss [edi], xmm3
    W32(c.esi, c.xmm[3].u[0]);  // 0028008F movss [esi], xmm3
    c.esp = c.esp + 0x1Cu;  // 00280093 add esp, 0x1C
    return Ret(c);  // 00280096 ret
}

// CG_ViewToWorld (002807A0)
// a point given in view space (forward, left, up) to the world: turned by the view's angles and moved to the view's
// origin (0x00972bb0)
void CG_ViewToWorld(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 002807A0 sub esp, 0x30
    LoadSS(c, 0, R32(c.ebx));  // 002807A3 movss xmm0, dword ptr [ebx]
    Push(c, c.esi);  // 002807A7 push esi
    Push(c, c.edi);  // 002807A8 push edi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002807A9 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 002807AF movss xmm0, dword ptr [ebx+0x04]
    c.eax = c.esp + 0x14u;  // 002807B4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002807B8 push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002807B9 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002807BF movss xmm0, dword ptr [ebx+0x08]
    Push(c, 0x972BF0u);  // 002807C4 push 0x972BF0
    c.esi = c.esp + 0x34u;  // 002807C9 lea esi, [esp+0x34]
    c.edi = c.esp + 0x28u;  // 002807CD lea edi, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002807D1 movss [esp+0x18], xmm0
    CallAt(c, 0x002A2AF0, 0x002807DC);  // 002807D7 call 0x002A2AF0
    LoadSS(c, 0, R32(0x972BB0u));  // 002807DC movss xmm0, dword ptr [0x00972BB0]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002807E4 movss xmm2, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 002807EA movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 002807F0 movss xmm4, dword ptr [esp+0x1C]
    W32(c.ebx, c.xmm[0].u[0]);  // 002807F6 movss [ebx], xmm0
    LoadSS(c, 0, R32(0x972BB4u));  // 002807FA movss xmm0, dword ptr [0x00972BB4]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00280802 movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 00280807 movss xmm0, dword ptr [0x00972BB8]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0028080F movss [ebx+0x08], xmm0
    c.xmm[0] = X86Xmm{};  // 00280814 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00280817 subss xmm0, [esp+0x14]
    c.xmm[3] = c.xmm[0];  // 0028081D movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x28u));  // 00280820 mulss xmm3, [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00280826 mulss xmm1, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0028082A addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0028082E movss xmm1, dword ptr [esp+0x10]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00280834 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00280838 addss xmm3, xmm4
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ebx));  // 0028083C addss xmm3, [ebx]
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 00280840 movss xmm4, dword ptr [esp+0x38]
    W32(c.ebx, c.xmm[3].u[0]);  // 00280846 movss [ebx], xmm3
    c.xmm[3] = c.xmm[0];  // 0028084A movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 0028084D mulss xmm3, [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00280853 mulss xmm0, [esp+0x30]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00280859 mulss xmm4, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0028085D addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 00280861 movss xmm4, dword ptr [esp+0x20]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00280867 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0028086B addss xmm3, xmm4
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ebx + 0x4u));  // 0028086F addss xmm3, [ebx+0x04]
    W32(c.ebx + 0x4u, c.xmm[3].u[0]);  // 00280874 movss [ebx+0x04], xmm3
    LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 00280879 movss xmm3, dword ptr [esp+0x3C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0028087F mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00280883 movss xmm2, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00280889 add esp, 0x08
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0028088C addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00280890 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00280894 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 00280898 addss xmm0, [ebx+0x08]
    c.edi = Pop(c);  // 0028089D pop edi
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0028089E movss [ebx+0x08], xmm0
    c.esi = Pop(c);  // 002808A3 pop esi
    c.esp = c.esp + 0x30u;  // 002808A4 add esp, 0x30
    return Ret(c);  // 002808A7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0027D850) { decomp::exact::CG_Tracer(ctx); }
DECOMP_FUNC(0027E540) { decomp::exact::CG_UpdateShellShock(ctx); }
DECOMP_FUNC(0027FC40) { decomp::exact::CG_ShakeCamera(ctx); }
DECOMP_FUNC(0027FE10) { decomp::exact::CG_StartShakeCamera(ctx); }
DECOMP_FUNC(0027FF20) { decomp::exact::CG_ProjectViewDirToScreen(ctx); }
DECOMP_FUNC(002807A0) { decomp::exact::CG_ViewToWorld(ctx); }
