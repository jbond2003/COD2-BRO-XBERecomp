// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] * b.f[i]; }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] + b.f[i]; }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// apsActionTrajectory_Apply (000A2AA0)
// a trajectory action (ecx: its params +4 → +8, +0xc): each particle from `begin` to `end` (the stride the data's
// +0x88) moves along its trajectory. Its handle (byte +0xa3) is made by the callback 0x909940 when it has none
// (with the param +8; its speed, byte +0xa4, then +0xc), its distance (byte +0xa5) advanced by speed times the time,
// and 0xa2900 gives the distance it reached, the segment's length and the segment's two ends; the particle is
// killed (0x971d0) when that fails. Otherwise its position becomes the point that far along the segment and its
// angle (byte +0x92) the direction of the segment in the x/y plane: an arcsine from a polynomial (the square root
// one on the x87 for the larger half), folded into the quadrant and scaled by 0x909984.
void apsActionTrajectory_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000A2AA0 push ebp
    c.ebp = c.esp;  // 000A2AA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A2AA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000A2AA6 sub esp, 0xA4
    c.eax = R32(0x909940u);  // 000A2AAC mov eax, [0x00909940]
    LoadSS(c, 0, R32(0x909984u));  // 000A2AB1 movss xmm0, dword ptr [0x00909984]
    Push(c, c.ebx);  // 000A2AB9 push ebx
    Push(c, c.esi);  // 000A2ABA push esi
    c.esi = R32(c.ebp + 0xCu);  // 000A2ABB mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 000A2ABE push edi
    c.edi = R32(c.ebp + 0x10u);  // 000A2ABF mov edi, [ebp+0x10]
    c.edx = uint32_t(R8(c.edi + 0x92u));  // 000A2AC2 movzx edx, byte ptr [edi+0x92]
    c.ebx = uint32_t(R8(c.edi + 0xA4u));  // 000A2AC9 movzx ebx, byte ptr [edi+0xA4]
    W32(c.esp + 0x28u, c.eax);  // 000A2AD0 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x4u);  // 000A2AD4 mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000A2AD7 mov [esp+0x30], ecx
    c.ecx = R32(c.edi + 0x88u);  // 000A2ADB mov ecx, [edi+0x88]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000A2AE1 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000A2AE7 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 000A2AEC mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000A2AF0 mov ecx, [ebp+0x08]
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A2AF5 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A2AFB movss xmm0, dword ptr [eax+0x0C]
    c.eax = uint32_t(R8(c.edi + 0xA3u));  // 000A2B00 movzx eax, byte ptr [edi+0xA3]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 000A2B07 movss [esp+0x38], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 000A2B0D mov [esp+0x10], ecx
    if (ua == ub) goto loc_000A2E35;  // 000A2B11 jz 0x000A2E35
    c.esi = c.eax + c.ecx * 1;  // 000A2B17 lea esi, [eax+ecx*1]
    c.ecx = uint32_t(R8(c.edi + 0xA5u));  // 000A2B1A movzx ecx, byte ptr [edi+0xA5]
    c.ecx = c.ecx - c.eax;  // 000A2B21 sub ecx, eax
    W32(c.esp + 0x14u, c.ecx);  // 000A2B23 mov [esp+0x14], ecx
    c.edx = c.edx - c.eax;  // 000A2B27 sub edx, eax
    c.ecx = 0xCu;  // 000A2B29 mov ecx, 0x0C
    c.ebx = c.ebx - c.eax;  // 000A2B2E sub ebx, eax
    c.ecx = c.ecx - c.eax;  // 000A2B30 sub ecx, eax
    W32(c.esp + 0x2Cu, c.edx);  // 000A2B32 mov [esp+0x2C], edx
    W32(c.esp + 0x34u, c.ecx);  // 000A2B36 mov [esp+0x34], ecx
    // 000A2B3A lea ebx, [ebx] (filler)
loc_000A2B40:
    c.eax = R32(c.esi);  // 000A2B40 mov eax, [esi]
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 000A2B44 mov [esp+0x0C], eax
    if (ua == 0) {  // 000A2B48 jnz 0x000A2B79
        c.eax = R32(c.esp + 0x28u);  // 000A2B4A mov eax, [esp+0x28]
        if (c.eax == 0) goto loc_000A2E1C;  // 000A2B50 jz 0x000A2E1C
        c.edx = R32(c.esp + 0x3Cu);  // 000A2B56 mov edx, [esp+0x3C]
        Push(c, c.edx);  // 000A2B5A push edx
        CallAt(c, c.eax, 0x000A2B5D);  // 000A2B5B call eax
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000A2B5D movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0x4u;  // 000A2B63 add esp, 0x04
        ua = c.eax;
        W32(c.esi, c.eax);  // 000A2B68 mov [esi], eax
        W32(c.esp + 0xCu, c.eax);  // 000A2B6A mov [esp+0x0C], eax
        W32(c.ebx + c.esi * 1, c.xmm[0].u[0]);  // 000A2B6E movss [ebx+esi*1], xmm0
        if (ua == 0) goto loc_000A2E1C;  // 000A2B73 jz 0x000A2E1C
    }
    LoadSS(c, 0, R32(c.ebx + c.esi * 1));  // 000A2B79 movss xmm0, dword ptr [ebx+esi*1]
    c.eax = R32(c.esp + 0x14u);  // 000A2B7E mov eax, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x1Cu);  // 000A2B82 mulss xmm0, [ebp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + c.esi * 1);  // 000A2B87 addss xmm0, [eax+esi*1]
    c.xmm[7] = X86Xmm{};  // 000A2B8C xorps xmm7, xmm7
    c.ecx = c.esp + 0x90u;  // 000A2B8F lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 000A2B96 push ecx
    c.edx = c.esp + 0x74u;  // 000A2B97 lea edx, [esp+0x74]
    Push(c, c.edx);  // 000A2B9B push edx
    c.eax = c.esp + 0x24u;  // 000A2B9C lea eax, [esp+0x24]
    Push(c, c.eax);  // 000A2BA0 push eax
    c.ecx = c.esp + 0x24u;  // 000A2BA1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 000A2BA5 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 000A2BA6 mov ecx, [esp+0x40]
    c.edx = c.esp + 0x1Cu;  // 000A2BAA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 000A2BAE push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000A2BAF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[7].u[0]);  // 000A2BB5 movss [esp+0x30], xmm7
    CallAt(c, 0x000A2900, 0x000A2BC0);  // 000A2BBB call 0x000A2900
    ua = c.eax;
    c.eax = R32(c.esp + 0x14u);  // 000A2BC2 mov eax, [esp+0x14]
    if (ua == 0) {  // 000A2BC6 jnz 0x000A2BE4
        c.ecx = R32(c.esp + 0x10u);  // 000A2BC8 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 000A2BCC push ecx
        W32(c.esi, 0x0u);  // 000A2BCD mov dword ptr [esi], 0x00
        c.ecx = c.edi;  // 000A2BD3 mov ecx, edi
        W32(c.eax + c.esi * 1, c.xmm[7].u[0]);  // 000A2BD5 movss [eax+esi*1], xmm7
        CallAt(c, 0x000971D0, 0x000A2BDF);  // 000A2BDA call 0x000971D0
        goto loc_000A2E1C;  // 000A2BDF jmp 0x000A2E1C
    }
    c.edx = R32(c.esp + 0xCu);  // 000A2BE4 mov edx, [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 000A2BE8 movss xmm1, dword ptr [esp+0x18]
    c.xmm[2] = M128(c.esp + 0x70u);  // 000A2BEE movaps xmm2, [esp+0x70]
    c.xmm[0] = M128(c.esp + 0x90u);  // 000A2BF3 movaps xmm0, [esp+0x90]
    SubPs(c.xmm[0], c.xmm[2]);  // 000A2BFB subps xmm0, xmm2
    M128(c.esp + 0x40u) = c.xmm[0];  // 000A2BFE movaps [esp+0x40], xmm0
    W32(c.esi, c.edx);  // 000A2C03 mov [esi], edx
    W32(c.eax + c.esi * 1, c.xmm[1].u[0]);  // 000A2C05 movss [eax+esi*1], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x1Cu);  // 000A2C0A divss xmm1, [esp+0x1C]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000A2C10 movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A2C14 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000A2C18 mulps xmm0, xmm1
    AddPs(c.xmm[2], c.xmm[0]);  // 000A2C1B addps xmm2, xmm0
    W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 000A2C1E movss [esp+0x48], xmm7
    c.xmm[1] = M128(c.esp + 0x40u);  // 000A2C24 movaps xmm1, [esp+0x40]
    c.xmm[5] = c.xmm[2];  // 000A2C29 movaps xmm5, xmm2
    c.xmm[0] = c.xmm[1];  // 000A2C2C movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A2C2F mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A2C32 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000A2C35 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000A2C38 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000A2C3C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A2C40 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2C44 addss xmm0, xmm2
    M128(c.esp + 0x80u) = c.xmm[0];  // 000A2C48 movaps [esp+0x80], xmm0
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 000A2C50 movss xmm2, dword ptr [esp+0x80]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[7].f[0]));  // 000A2C5C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A2C60 jnp 0x000A2CB6
        c.xmm[2] = M128(0x7C8BA0u);  // 000A2C62 movaps xmm2, [0x007C8BA0]
        c.xmm[3] = M128(0x7C8BF0u);  // 000A2C69 movaps xmm3, [0x007C8BF0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000A2C70 andnps xmm2, xmm0
        M128(c.esp + 0x60u) = c.xmm[2];  // 000A2C73 movaps [esp+0x60], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A2C78 rsqrtss xmm0, xmm2
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 000A2C7C movss [esp+0x60], xmm0
        c.xmm[0] = M128(c.esp + 0x60u);  // 000A2C82 movaps xmm0, [esp+0x60]
        c.xmm[4] = c.xmm[0];  // 000A2C87 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 000A2C8A mulss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 000A2C8E mulss xmm4, xmm2
        c.xmm[2] = M128(0x7C8BE0u);  // 000A2C92 movaps xmm2, [0x007C8BE0]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000A2C99 subss xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 000A2C9D mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A2CA1 mulss xmm2, xmm3
        M128(c.esp + 0xA0u) = c.xmm[2];  // 000A2CA5 movaps [esp+0xA0], xmm2
        c.eax = c.esp + 0xA0u;  // 000A2CAD lea eax, [esp+0xA0]
        goto loc_000A2CBB;  // 000A2CB4 jmp 0x000A2CBB
    }
    c.eax = 0x7C8C20u;  // 000A2CB6 mov eax, 0x7C8C20
loc_000A2CBB:
    c.ecx = R32(c.eax);  // 000A2CBB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A2CBD mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 000A2CC0 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A2CC4 mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 000A2CC7 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 000A2CCB mov edx, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 000A2CCE mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 000A2CD2 mov [esp+0x5C], edx
    c.xmm[0] = M128(c.esp + 0x50u);  // 000A2CD6 movaps xmm0, [esp+0x50]
    c.xmm[2] = c.xmm[0];  // 000A2CDB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000A2CDE shufps xmm2, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[2]);  // 000A2CE2 mulps xmm1, xmm2
    M128(c.esp + 0x40u) = c.xmm[1];  // 000A2CE5 movaps [esp+0x40], xmm1
    x87_push(c, double(F(c.esp + 0x40u)));  // 000A2CEA fld [esp+0x40]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A2CEE fabs
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000A2CF0 fst [esp+0x0C]
    x87_push(c, double(F(0x83EB24u)));  // 000A2CF4 fld [0x0083EB24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000A2CFA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A2CFC fstp st0
    if (da > db) {  // 000A2CFE jbe 0x000A2D48
        LoadSS(c, 4, R32(c.esp + 0xCu));  // 000A2D00 movss xmm4, dword ptr [esp+0x0C]
        c.xmm[3] = c.xmm[4];  // 000A2D06 movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A2D09 mulss xmm3, xmm4
        c.xmm[1] = c.xmm[4];  // 000A2D0D movaps xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A2D10 mulss xmm1, xmm3
        c.xmm[2] = c.xmm[3];  // 000A2D14 movaps xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000A2D17 mulss xmm2, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE9Cu);  // 000A2D1B mulss xmm1, [0x0083EE9C]
        c.xmm[0] = c.xmm[2];  // 000A2D23 movaps xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 000A2D26 mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000A2D2E mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE94u);  // 000A2D32 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A2D3A addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A2D3E addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000A2D42 addss xmm0, xmm4
        goto loc_000A2DB6;  // 000A2D46 jmp 0x000A2DB6
    }
    x87_push(c, double(F(0x83EB20u)));  // 000A2D48 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 000A2D4E fsub [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A2D52 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A2D58 fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A2D5A fsqrt
    FstpF(c, c.esp + 0xCu);  // 000A2D5C fstp [esp+0x0C]
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 000A2D60 movss xmm3, dword ptr [esp+0x0C]
    c.xmm[4] = c.xmm[3];  // 000A2D66 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000A2D69 mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 000A2D6D movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A2D70 mulss xmm1, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 000A2D74 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 000A2D7C movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE90u);  // 000A2D7F mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A2D87 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000A2D8B movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000A2D8E mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A2D96 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE8Cu);  // 000A2D9A mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A2DA2 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A2DA6 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000A2DAA subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE88u);  // 000A2DAE addss xmm0, [0x0083EE88]
loc_000A2DB6:
    if (c.xmm[7].f[0] > F(c.esp + 0x40u)) {  // 000A2DBB jbe 0x000A2DC6
        c.xmm[1] = c.xmm[7];  // 000A2DBD movaps xmm1, xmm7
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A2DC0 subss xmm1, xmm0
        goto loc_000A2DC9;  // 000A2DC4 jmp 0x000A2DC9
    }
    c.xmm[1] = c.xmm[0];  // 000A2DC6 movaps xmm1, xmm0
loc_000A2DC9:
    fa = c.xmm[7].f[0]; fb = F(c.esp + 0x44u);
    LoadSS(c, 0, R32(0x83ED0Cu));  // 000A2DCE movss xmm0, dword ptr [0x0083ED0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A2DD6 subss xmm0, xmm1
    if (fa > fb) {  // 000A2DDA jbe 0x000A2DEB
        LoadSS(c, 1, R32(0x83EDACu));  // 000A2DDC movss xmm1, dword ptr [0x0083EDAC]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A2DE4 subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 000A2DE8 movaps xmm0, xmm1
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x20u);  // 000A2DEB mulss xmm0, [esp+0x20]
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 000A2DF4 jbe 0x000A2DFE
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EDACu);  // 000A2DF6 addss xmm0, [0x0083EDAC]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 000A2DFE mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x10u);  // 000A2E02 mov ecx, [esp+0x10]
    W32(c.eax + c.esi * 1, c.xmm[0].u[0]);  // 000A2E06 movss [eax+esi*1], xmm0
    c.eax = R32(c.esp + 0x34u);  // 000A2E0B mov eax, [esp+0x34]
    LoadSS(c, 0, R32(c.eax + c.esi * 1));  // 000A2E0F movss xmm0, dword ptr [eax+esi*1]
    M128(c.ecx) = c.xmm[5];  // 000A2E14 movups [ecx], xmm5
    W32(c.eax + c.esi * 1, c.xmm[0].u[0]);  // 000A2E17 movss [eax+esi*1], xmm0
loc_000A2E1C:
    c.ecx = R32(c.esp + 0x24u);  // 000A2E1C mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x10u);  // 000A2E20 mov eax, [esp+0x10]
    c.eax = c.eax + c.ecx;  // 000A2E24 add eax, ecx
    c.esi = c.esi + c.ecx;  // 000A2E26 add esi, ecx
    ua = c.eax; ub = R32(c.ebp + 0xCu);
    W32(c.esp + 0x10u, c.eax);  // 000A2E2B mov [esp+0x10], eax
    if (ua != ub) goto loc_000A2B40;  // 000A2E2F jnz 0x000A2B40
loc_000A2E35:
    c.edi = Pop(c);  // 000A2E35 pop edi
    c.esi = Pop(c);  // 000A2E36 pop esi
    c.ebx = Pop(c);  // 000A2E37 pop ebx
    c.esp = c.ebp;  // 000A2E38 mov esp, ebp
    c.ebp = Pop(c);  // 000A2E3A pop ebp
    return Ret(c, 0x18);  // 000A2E3B ret 0x18
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000A2AA0) { decomp::exact::apsActionTrajectory_Apply(ctx); }
