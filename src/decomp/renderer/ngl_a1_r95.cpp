// renderer / ngl, agent 1 round 95: the start, the scene's matrices, targets, a copy and the fog
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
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
// packed SSE: a op= b lane by lane, and shufps (the low two lanes picked from a, the high two from b)
inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }
inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglUpdateSceneMatrices (0005FC90): () the scene's matrices brought up to date when it is marked changed (+0x3B8): the view and the projection multiplied, the inverses and the view volume's planes made
void nglUpdateSceneMatrices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0005FC90 push ebp
    c.ebp = c.esp;  // 0005FC91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0005FC93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1E4u;  // 0005FC96 sub esp, 0x1E4
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x8u)));  // 0005FC9C mov al, byte ptr [ebp+0x08]
    Push(c, c.ebx);  // 0005FC9F push ebx
    Push(c, c.esi);  // 0005FCA0 push esi
    ua = (c.eax & 0xFF);
    c.eax = R32(0x90259Cu);  // 0005FCA3 mov eax, [0x0090259C]
    Push(c, c.edi);  // 0005FCA8 push edi
    if (ua != 0) {  // 0005FCA9 jz 0x0005FCB9
        W8(c.eax + 0x3B8u, uint8_t(0x1u));  // 0005FCAB mov byte ptr [eax+0x3B8], 0x01
        c.edi = Pop(c);  // 0005FCB2 pop edi
        c.esi = Pop(c);  // 0005FCB3 pop esi
        c.ebx = Pop(c);  // 0005FCB4 pop ebx
        c.esp = c.ebp;  // 0005FCB5 mov esp, ebp
        c.ebp = Pop(c);  // 0005FCB7 pop ebp
        return Ret(c);  // 0005FCB8 ret
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3B8u)));  // 0005FCB9 mov cl, byte ptr [eax+0x3B8]
    if ((c.ecx & 0xFF) == 0) goto loc_00061933;  // 0005FCC1 jz 0x00061933
    Push(c, 0x1B920u);  // 0005FCC7 push 0x1B920
    Push(c, 0x6u);  // 0005FCCC push 0x06
    Push(c, 0x10u);  // 0005FCCE push 0x10
    c.ecx = c.esp + 0x11Cu;  // 0005FCD0 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 0005FCD7 push ecx
    W8(c.eax + 0x3B8u, uint8_t(0x0u));  // 0005FCD8 mov byte ptr [eax+0x3B8], 0x00
    CallAt(c, 0x00011240, 0x0005FCE4);  // 0005FCDF call 0x00011240
    c.eax = R32(0x90259Cu);  // 0005FCE4 mov eax, [0x0090259C]
    LoadSS(c, 3, R32(c.eax + 0x330u));  // 0005FCE9 movss xmm3, dword ptr [eax+0x330]
    LoadSS(c, 1, R32(c.eax + 0x328u));  // 0005FCF1 movss xmm1, dword ptr [eax+0x328]
    LoadSS(c, 0, R32(c.eax + 0x334u));  // 0005FCF9 movss xmm0, dword ptr [eax+0x334]
    LoadSS(c, 7, R32(c.eax + 0x340u));  // 0005FD01 movss xmm7, dword ptr [eax+0x340]
    LoadSS(c, 2, R32(c.eax + 0x32Cu));  // 0005FD09 movss xmm2, dword ptr [eax+0x32C]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0005FD11 movss [esp+0x98], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0005FD1A movss xmm0, dword ptr [0x0083EB20]
    c.xmm[4] = c.xmm[3];  // 0005FD22 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0005FD25 subss xmm4, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 0005FD29 divss xmm0, xmm4
    c.xmm[4] = c.xmm[3];  // 0005FD2D movaps xmm4, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0005FD30 addss xmm4, xmm1
    c.xmm[6] = c.xmm[4];  // 0005FD34 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0005FD37 mulss xmm6, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 0005FD3B mulss xmm0, [0x0083EBA8]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0005FD43 mulss xmm7, xmm0
    W32(c.esp + 0xDCu, c.xmm[4].u[0]);  // 0005FD47 movss [esp+0xDC], xmm4
    c.xmm[4] = X86Xmm{};  // 0005FD50 xorps xmm4, xmm4
    c.xmm[5] = c.xmm[4];  // 0005FD53 movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 0005FD56 subss xmm5, xmm6
    LoadSS(c, 6, R32(c.eax + 0x338u));  // 0005FD5A movss xmm6, dword ptr [eax+0x338]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 0005FD62 addss xmm7, xmm5
    W32(c.esp + 0xBCu, c.xmm[7].u[0]);  // 0005FD66 movss [esp+0xBC], xmm7
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0005FD6F mulss xmm6, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0005FD73 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0005FD7B addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x98u));  // 0005FD7F movss xmm5, dword ptr [esp+0x98]
    c.xmm[7] = c.xmm[5];  // 0005FD88 movaps xmm7, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 0005FD8B subss xmm7, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[7].f[0];  // 0005FD8F divss xmm0, xmm7
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0005FD93 addss xmm5, xmm2
    c.xmm[7] = c.xmm[5];  // 0005FD97 movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0005FD9A mulss xmm7, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 0005FD9E mulss xmm0, [0x0083EBA8]
    W32(c.esp + 0xD4u, c.xmm[5].u[0]);  // 0005FDA6 movss [esp+0xD4], xmm5
    c.xmm[5] = c.xmm[4];  // 0005FDAF movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 0005FDB2 subss xmm5, xmm7
    LoadSS(c, 7, R32(c.eax + 0x33Cu));  // 0005FDB6 movss xmm7, dword ptr [eax+0x33C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0005FDBE mulss xmm7, xmm0
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 0005FDC2 addss xmm7, xmm5
    W32(c.esp + 0xB8u, c.xmm[7].u[0]);  // 0005FDC6 movss [esp+0xB8], xmm7
    LoadSS(c, 7, R32(c.eax + 0x344u));  // 0005FDCF movss xmm7, dword ptr [eax+0x344]
    W32(c.eax + 0x348u, c.xmm[6].u[0]);  // 0005FDD7 movss [eax+0x348], xmm6
    c.edx = R32(0x90259Cu);  // 0005FDDF mov edx, [0x0090259C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0005FDE5 mulss xmm7, xmm0
    LoadSS(c, 0, R32(c.esp + 0xBCu));  // 0005FDE9 movss xmm0, dword ptr [esp+0xBC]
    W32(c.edx + 0x350u, c.xmm[0].u[0]);  // 0005FDF2 movss [edx+0x350], xmm0
    c.eax = R32(0x90259Cu);  // 0005FDFA mov eax, [0x0090259C]
    LoadSS(c, 0, R32(c.esp + 0xB8u));  // 0005FDFF movss xmm0, dword ptr [esp+0xB8]
    W32(c.eax + 0x34Cu, c.xmm[0].u[0]);  // 0005FE08 movss [eax+0x34C], xmm0
    c.ecx = R32(0x90259Cu);  // 0005FE10 mov ecx, [0x0090259C]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 0005FE16 addss xmm7, xmm5
    W32(c.ecx + 0x354u, c.xmm[7].u[0]);  // 0005FE1A movss [ecx+0x354], xmm7
    c.edi = R32(0x90259Cu);  // 0005FE22 mov edi, [0x0090259C]
    ua = R32(c.edi + 0x300u); ub = 0x1u;
    W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 0005FE2F movss [esp+0xB4], xmm1
    W32(c.esp + 0xC8u, c.xmm[2].u[0]);  // 0005FE38 movss [esp+0xC8], xmm2
    W32(c.esp + 0xCCu, c.xmm[3].u[0]);  // 0005FE41 movss [esp+0xCC], xmm3
    W32(c.esp + 0xC4u, c.xmm[6].u[0]);  // 0005FE4A movss [esp+0xC4], xmm6
    W32(c.esp + 0xC0u, c.xmm[7].u[0]);  // 0005FE53 movss [esp+0xC0], xmm7
    if (ua != ub) goto loc_00060366;  // 0005FE5C jnz 0x00060366
    LoadSS(c, 0, R32(c.edi + 0x3C0u));  // 0005FE62 movss xmm0, dword ptr [edi+0x3C0]
    x87_push(c, double(F(c.edi + 0x350u)));  // 0005FE6A fld [edi+0x350]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECF0u));  // 0005FE70 mulss xmm0, [0x0083ECF0]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0005FE78 fabs
    LoadSS(c, 5, R32(0x83EFE0u));  // 0005FE7A movss xmm5, dword ptr [0x0083EFE0]
    c.xmm[7] = M128(0x8A1E30u);  // 0005FE82 movaps xmm7, [0x008A1E30]
    W32(c.esp + 0x48u, c.xmm[5].u[0]);  // 0005FE89 movss [esp+0x48], xmm5
    W32(c.esp + 0x40u, c.xmm[5].u[0]);  // 0005FE8F movss [esp+0x40], xmm5
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 0005FE95 movss [esp+0x4C], xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0005FE9B shufps xmm0, xmm0, 0x00
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0005FE9F shufps xmm0, xmm0, 0x00
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0005FEA3 movss [esp+0x44], xmm4
    c.xmm[5] = M128(c.esp + 0x40u);  // 0005FEA9 movaps xmm5, [esp+0x40]
    AddPs(c.xmm[0], c.xmm[5]);  // 0005FEAE addps xmm0, xmm5
    c.xmm[5] = c.xmm[0];  // 0005FEB1 movaps xmm5, xmm0
    c.xmm[0] = M128(0x7BC420u);  // 0005FEB4 movaps xmm0, [0x007BC420]
    c.xmm[6] = c.xmm[0];  // 0005FEBB movaps xmm6, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = ~a & b; } }  // 0005FEBE andnps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 0005FEC1 movaps xmm5, xmm0
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = a ^ b; } }  // 0005FEC4 xorps xmm5, xmm6
    c.xmm[6] = M128(0x7BC550u);  // 0005FEC7 movaps xmm6, [0x007BC550]
    MulPs(c.xmm[5], c.xmm[6]);  // 0005FECE mulps xmm5, xmm6
    c.xmm[6] = c.xmm[5];  // 0005FED1 movaps xmm6, xmm5
    SubPs(c.xmm[6], c.xmm[7]);  // 0005FED4 subps xmm6, xmm7
    AddPs(c.xmm[6], c.xmm[7]);  // 0005FED7 addps xmm6, xmm7
    c.xmm[7] = M128(0x7BC560u);  // 0005FEDA movaps xmm7, [0x007BC560]
    SubPs(c.xmm[6], c.xmm[5]);  // 0005FEE1 subps xmm6, xmm5
    c.xmm[5] = M128(0x7BC570u);  // 0005FEE4 movaps xmm5, [0x007BC570]
    SubPs(c.xmm[6], c.xmm[7]);  // 0005FEEB subps xmm6, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 0005FEEE andnps xmm0, xmm6
    SubPs(c.xmm[0], c.xmm[5]);  // 0005FEF1 subps xmm0, xmm5
    c.xmm[5] = c.xmm[0];  // 0005FEF4 movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[0]);  // 0005FEF7 mulps xmm5, xmm0
    c.xmm[6] = c.xmm[5];  // 0005FEFA movaps xmm6, xmm5
    MulPs(c.xmm[6], c.xmm[5]);  // 0005FEFD mulps xmm6, xmm5
    c.xmm[7] = c.xmm[0];  // 0005FF00 movaps xmm7, xmm0
    MulPs(c.xmm[7], c.xmm[5]);  // 0005FF03 mulps xmm7, xmm5
    M128(c.esp + 0x10u) = c.xmm[7];  // 0005FF06 movaps [esp+0x10], xmm7
    c.xmm[7] = M128(0x7BC5C0u);  // 0005FF0B movaps xmm7, [0x007BC5C0]
    c.xmm[5] = c.xmm[0];  // 0005FF12 movaps xmm5, xmm0
    MulPs(c.xmm[5], c.xmm[6]);  // 0005FF15 mulps xmm5, xmm6
    M128(c.esp + 0x20u) = c.xmm[5];  // 0005FF18 movaps [esp+0x20], xmm5
    MulPs(c.xmm[5], c.xmm[6]);  // 0005FF1D mulps xmm5, xmm6
    MulPs(c.xmm[5], c.xmm[7]);  // 0005FF20 mulps xmm5, xmm7
    c.xmm[7] = M128(c.esp + 0x10u);  // 0005FF23 movaps xmm7, [esp+0x10]
    M128(c.esp + 0x30u) = c.xmm[5];  // 0005FF28 movaps [esp+0x30], xmm5
    c.xmm[5] = M128(0x7BC5B0u);  // 0005FF2D movaps xmm5, [0x007BC5B0]
    MulPs(c.xmm[7], c.xmm[6]);  // 0005FF34 mulps xmm7, xmm6
    c.xmm[6] = M128(c.esp + 0x20u);  // 0005FF37 movaps xmm6, [esp+0x20]
    MulPs(c.xmm[7], c.xmm[5]);  // 0005FF3C mulps xmm7, xmm5
    c.xmm[5] = M128(c.esp + 0x30u);  // 0005FF3F movaps xmm5, [esp+0x30]
    AddPs(c.xmm[5], c.xmm[7]);  // 0005FF44 addps xmm5, xmm7
    c.xmm[7] = M128(0x7BC5A0u);  // 0005FF47 movaps xmm7, [0x007BC5A0]
    MulPs(c.xmm[6], c.xmm[7]);  // 0005FF4E mulps xmm6, xmm7
    c.xmm[7] = M128(0x7BC590u);  // 0005FF51 movaps xmm7, [0x007BC590]
    AddPs(c.xmm[5], c.xmm[6]);  // 0005FF58 addps xmm5, xmm6
    c.xmm[6] = M128(c.esp + 0x10u);  // 0005FF5B movaps xmm6, [esp+0x10]
    MulPs(c.xmm[6], c.xmm[7]);  // 0005FF60 mulps xmm6, xmm7
    AddPs(c.xmm[5], c.xmm[6]);  // 0005FF63 addps xmm5, xmm6
    c.xmm[6] = M128(0x7BC580u);  // 0005FF66 movaps xmm6, [0x007BC580]
    FstpF(c, c.esp + 0x94u);  // 0005FF6D fstp [esp+0x94]
    x87_push(c, double(F(c.edi + 0x348u)));  // 0005FF74 fld [edi+0x348]
    MulPs(c.xmm[0], c.xmm[6]);  // 0005FF7A mulps xmm0, xmm6
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0005FF7D fabs
    AddPs(c.xmm[5], c.xmm[0]);  // 0005FF7F addps xmm5, xmm0
    c.xmm[0] = c.xmm[5];  // 0005FF82 movaps xmm0, xmm5
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 0005FF85 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[5].f[0];  // 0005FF89 divss xmm0, xmm5
    LoadSS(c, 5, R32(c.edi + 0x3BCu));  // 0005FF8D movss xmm5, dword ptr [edi+0x3BC]
    FstpF(c, c.esp + 0x9Cu);  // 0005FF95 fstp [esp+0x9C]
    x87_push(c, double(F(c.esp + 0x94u)));  // 0005FF9C fld [esp+0x94]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0005FFA3 movaps [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0x9Cu)));  // 0005FFA8 fld [esp+0x9C]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0005FFAF movss xmm6, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 0005FFB5 movss xmm0, dword ptr [esp+0x9C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0005FFBE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0005FFC0 fstp st0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0005FFC2 mulss xmm5, xmm6
    if (!(da > db)) {  // 0005FFC6 jnbe 0x0005FFD1
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 0005FFC8 movss xmm0, dword ptr [esp+0x94]
    }
    x87_push(c, double(F(c.edi + 0x354u)));  // 0005FFD1 fld [edi+0x354]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0005FFD7 movss [esp+0xD0], xmm0
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0005FFE0 fabs
    FstpF(c, c.esp + 0x9Cu);  // 0005FFE2 fstp [esp+0x9C]
    x87_push(c, double(F(c.edi + 0x34Cu)));  // 0005FFE9 fld [edi+0x34C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0005FFEF fabs
    FstpF(c, c.esp + 0x94u);  // 0005FFF1 fstp [esp+0x94]
    x87_push(c, double(F(c.esp + 0x9Cu)));  // 0005FFF8 fld [esp+0x9C]
    LoadSS(c, 7, R32(c.esp + 0x94u));  // 0005FFFF movss xmm7, dword ptr [esp+0x94]
    x87_push(c, double(F(c.esp + 0x94u)));  // 00060008 fld [esp+0x94]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0006000F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00060011 fstp st0
    if (!(da > db)) {  // 00060013 jnbe 0x0006001E
        LoadSS(c, 7, R32(c.esp + 0x9Cu));  // 00060015 movss xmm7, dword ptr [esp+0x9C]
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0006001E mulss xmm0, xmm5
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00060022 movss [esp+0x9C], xmm0
    W32(c.esp + 0x94u, c.xmm[7].u[0]);  // 0006002B movss [esp+0x94], xmm7
    c.xmm[0] = c.xmm[6];  // 00060034 movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00060037 mulss xmm0, xmm7
    LoadSS(c, 7, R32(c.esp + 0x9Cu));  // 0006003B movss xmm7, dword ptr [esp+0x9C]
    W32(c.edi + 0x358u, c.xmm[7].u[0]);  // 00060044 movss [edi+0x358], xmm7
    c.edx = R32(0x90259Cu);  // 0006004C mov edx, [0x0090259C]
    LoadSS(c, 7, R32(c.esp + 0xD0u));  // 00060052 movss xmm7, dword ptr [esp+0xD0]
    W32(c.edx + 0x35Cu, c.xmm[0].u[0]);  // 0006005B movss [edx+0x35C], xmm0
    c.edi = R32(0x90259Cu);  // 00060063 mov edi, [0x0090259C]
    c.eax = R32(c.edi + 0x3C8u);  // 00060069 mov eax, [edi+0x3C8]
    c.ecx = R32(c.edi + 0x3C4u);  // 0006006F mov ecx, [edi+0x3C4]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00060075 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 0006007B movss xmm0, dword ptr [esp+0xDC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00060084 mulss xmm0, [0x0083EB24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0006008C subss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00060090 subss xmm3, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 00060094 mulss xmm1, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00060098 addss xmm1, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0006009C mulss xmm3, xmm7
    LoadSS(c, 7, R32(0x83EB20u));  // 000600A0 movss xmm7, dword ptr [0x0083EB20]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000600A8 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 000600AC movss xmm0, dword ptr [esp+0xD4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 000600B5 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 000600BD movss [esp+0xB4], xmm1
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 000600C6 movss xmm1, dword ptr [esp+0x98]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000600CF subss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000600D3 subss xmm1, xmm0
    Push(c, c.eax);  // 000600D7 push eax
    W32(c.esp + 0xD0u, c.xmm[3].u[0]);  // 000600D8 movss [esp+0xD0], xmm3
    LoadSS(c, 3, R32(c.esp + 0x98u));  // 000600E1 movss xmm3, dword ptr [esp+0x98]
    Push(c, c.ecx);  // 000600EA push ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000600EB mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000600EF addss xmm2, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000600F3 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000600F7 addss xmm1, xmm0
    c.esp = c.esp - 0x8u;  // 000600FB sub esp, 0x08
    c.xmm[0] = c.xmm[7];  // 000600FE movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x7Cu);  // 00060101 divss xmm0, [esp+0x7C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00060107 movss [esp+0x04], xmm0
    c.xmm[0] = c.xmm[7];  // 0006010D movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xACu);  // 00060110 divss xmm0, [esp+0xAC]
    c.edx = c.esp + 0x180u;  // 00060119 lea edx, [esp+0x180]
    W32(c.esp, c.xmm[0].u[0]);  // 00060120 movss [esp], xmm0
    Push(c, c.edx);  // 00060125 push edx
    W32(c.esp + 0xDCu, c.xmm[2].u[0]);  // 00060126 movss [esp+0xDC], xmm2
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 0006012F movss [esp+0xAC], xmm1
    CallAt(c, 0x0005EC20, 0x0006013D);  // 00060138 call 0x0005EC20
    c.esp = c.esp + 0x14u;  // 0006013D add esp, 0x14
    c.edi = c.edi + 0x10u;  // 00060140 add edi, 0x10
    c.ecx = 0x10u;  // 00060143 mov ecx, 0x10
    c.esi = c.eax;  // 00060148 mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0006014A rep movsd
    c.edi = R32(0x90259Cu);  // 0006014C mov edi, [0x0090259C]
    LoadSS(c, 0, R32(c.edi + 0x3C4u));  // 00060152 movss xmm0, dword ptr [edi+0x3C4]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006015A movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 00060160 movss [esp+0x48], xmm7
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 00060166 movss [esp+0x44], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 0006016C movss [esp+0x40], xmm4
    c.xmm[0] = M128(c.esp + 0x40u);  // 00060172 movaps xmm0, [esp+0x40]
    M128(c.esp + 0x150u) = c.xmm[0];  // 00060177 movaps [esp+0x150], xmm0
    c.xmm[0] = c.xmm[4];  // 0006017F movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x3C8u);  // 00060182 subss xmm0, [edi+0x3C8]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006018A movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 00060190 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00060198 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0006019E movss [esp+0x44], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 000601A4 movss [esp+0x40], xmm4
    c.xmm[0] = M128(c.esp + 0x40u);  // 000601AA movaps xmm0, [esp+0x40]
    M128(c.esp + 0x160u) = c.xmm[0];  // 000601AF movaps [esp+0x160], xmm0
    c.xmm[0] = c.xmm[5];  // 000601B7 movaps xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xC4u));  // 000601BA mulss xmm0, [esp+0xC4]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 000601C3 movss [esp+0xC4], xmm0
    x87_push(c, double(F(c.esp + 0xC4u)));  // 000601CC fld [esp+0xC4]
    { uint32_t ea = (uint32_t)(c.esp + 0xC4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000601D3 fmul [esp+0xC4]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000601DA fadd [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000601E0 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000601E2 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x6Cu);  // 000601E8 fstp [esp+0x6C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0xBCu));  // 000601EC mulss xmm5, [esp+0xBC]
    W32(c.esp + 0xBCu, c.xmm[5].u[0]);  // 000601F5 movss [esp+0xBC], xmm5
    x87_push(c, double(F(c.esp + 0xBCu)));  // 000601FE fld [esp+0xBC]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 00060205 movss xmm1, dword ptr [esp+0x6C]
    { uint32_t ea = (uint32_t)(c.esp + 0xBCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0006020B fmul [esp+0xBC]
    c.xmm[2] = c.xmm[1];  // 00060212 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00060215 mulss xmm2, xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00060219 movss [esp+0x40], xmm1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0006021F fadd [0x0083EB20]
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 00060225 movss [esp+0x4C], xmm4
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0006022B movss [esp+0x44], xmm4
    c.xmm[0] = c.xmm[4];  // 00060231 movaps xmm0, xmm4
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00060234 fsqrt
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00060236 subss xmm0, xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0006023A movss [esp+0x48], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 00060240 movaps xmm0, [esp+0x40]
    M128(c.esp + 0x110u) = c.xmm[0];  // 00060245 movaps [esp+0x110], xmm0
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 0006024D movss [esp+0x4C], xmm4
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 00060253 movss [esp+0x44], xmm4
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00060259 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x6Cu);  // 0006025F fstp [esp+0x6C]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00060263 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[1] = c.xmm[0];  // 00060269 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0006026C mulss xmm1, xmm5
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00060270 movss [esp+0x48], xmm1
    c.xmm[1] = c.xmm[4];  // 00060276 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00060279 subss xmm1, xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0006027D movss [esp+0x40], xmm1
    c.xmm[0] = M128(c.esp + 0x40u);  // 00060283 movaps xmm0, [esp+0x40]
    M128(c.esp + 0x120u) = c.xmm[0];  // 00060288 movaps [esp+0x120], xmm0
    c.xmm[0] = c.xmm[6];  // 00060290 movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xB8u));  // 00060293 mulss xmm0, [esp+0xB8]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0006029C movss [esp+0xB8], xmm0
    x87_push(c, double(F(c.esp + 0xB8u)));  // 000602A5 fld [esp+0xB8]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0xC0u));  // 000602AC mulss xmm6, [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.esp + 0xB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000602B5 fmul [esp+0xB8]
    W32(c.esp + 0xC0u, c.xmm[6].u[0]);  // 000602BC movss [esp+0xC0], xmm6
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 000602C5 movss [esp+0x4C], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 000602CB movss [esp+0x40], xmm4
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000602D1 fadd [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000602D7 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000602D9 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x6Cu);  // 000602DF fstp [esp+0x6C]
    x87_push(c, double(F(c.esp + 0xC0u)));  // 000602E3 fld [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000602EA fmul [esp+0xC0]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 000602F1 movss xmm1, dword ptr [esp+0x6C]
    c.xmm[2] = c.xmm[1];  // 000602F7 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000602FA mulss xmm2, xmm0
    c.xmm[0] = c.xmm[4];  // 000602FE movaps xmm0, xmm4
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00060301 fadd [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00060307 subss xmm0, xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0006030B movss [esp+0x48], xmm0
    c.xmm[0] = c.xmm[4];  // 00060311 movaps xmm0, xmm4
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00060314 fsqrt
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00060316 subss xmm0, xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0006031A movss [esp+0x44], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 00060320 movaps xmm0, [esp+0x40]
    M128(c.esp + 0x130u) = c.xmm[0];  // 00060325 movaps [esp+0x130], xmm0
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 0006032D movss [esp+0x4C], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 00060333 movss [esp+0x40], xmm4
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00060339 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x6Cu);  // 0006033F fstp [esp+0x6C]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00060343 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[1] = c.xmm[0];  // 00060349 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0006034C mulss xmm1, xmm6
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00060350 movss [esp+0x48], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00060356 movss [esp+0x44], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 0006035C movaps xmm0, [esp+0x40]
    goto loc_000604DF;  // 00060361 jmp 0x000604DF
loc_00060366:
    c.eax = R32(c.edi + 0x3C8u);  // 00060366 mov eax, [edi+0x3C8]
    c.ecx = R32(c.edi + 0x3C4u);  // 0006036C mov ecx, [edi+0x3C4]
    LoadSS(c, 5, R32(0x83EB20u));  // 00060372 movss xmm5, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 0006037A push eax
    Push(c, c.ecx);  // 0006037B push ecx
    Push(c, 0x3F800000u);  // 0006037C push 0x3F800000
    Push(c, c.ecx);  // 00060381 push ecx
    c.xmm[0] = c.xmm[5];  // 00060382 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edi + 0x3BCu);  // 00060385 divss xmm0, [edi+0x3BC]
    c.edx = c.esp + 0x180u;  // 0006038D lea edx, [esp+0x180]
    W32(c.esp, c.xmm[0].u[0]);  // 00060394 movss [esp], xmm0
    Push(c, c.edx);  // 00060399 push edx
    CallAt(c, 0x0005ED60, 0x0006039F);  // 0006039A call 0x0005ED60
    c.esp = c.esp + 0x14u;  // 0006039F add esp, 0x14
    c.edi = c.edi + 0x10u;  // 000603A2 add edi, 0x10
    c.ecx = 0x10u;  // 000603A5 mov ecx, 0x10
    c.esi = c.eax;  // 000603AA mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 000603AC rep movsd
    c.edi = R32(0x90259Cu);  // 000603AE mov edi, [0x0090259C]
    LoadSS(c, 0, R32(c.edi + 0x3C4u));  // 000603B4 movss xmm0, dword ptr [edi+0x3C4]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000603BC movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[5].u[0]);  // 000603C2 movss [esp+0x48], xmm5
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 000603C8 movss [esp+0x44], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 000603CE movss [esp+0x40], xmm4
    c.xmm[0] = M128(c.esp + 0x40u);  // 000603D4 movaps xmm0, [esp+0x40]
    M128(c.esp + 0x150u) = c.xmm[0];  // 000603D9 movaps [esp+0x150], xmm0
    c.xmm[0] = c.xmm[4];  // 000603E1 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x3C8u);  // 000603E4 subss xmm0, [edi+0x3C8]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000603EC movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 000603F2 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000603FA movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 00060400 movss [esp+0x44], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 00060406 movss [esp+0x40], xmm4
    c.xmm[1] = M128(c.esp + 0x40u);  // 0006040C movaps xmm1, [esp+0x40]
    M128(c.esp + 0x160u) = c.xmm[1];  // 00060411 movaps [esp+0x160], xmm1
    LoadSS(c, 1, R32(c.edi + 0x348u));  // 00060419 movss xmm1, dword ptr [edi+0x348]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x3BCu));  // 00060421 mulss xmm1, [edi+0x3BC]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00060429 movss [esp+0x4C], xmm1
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 0006042F movss [esp+0x48], xmm4
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 00060435 movss [esp+0x44], xmm4
    W32(c.esp + 0x40u, c.xmm[5].u[0]);  // 0006043B movss [esp+0x40], xmm5
    c.xmm[1] = M128(c.esp + 0x40u);  // 00060441 movaps xmm1, [esp+0x40]
    M128(c.esp + 0x110u) = c.xmm[1];  // 00060446 movaps [esp+0x110], xmm1
    LoadSS(c, 1, R32(c.edi + 0x350u));  // 0006044E movss xmm1, dword ptr [edi+0x350]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x3BCu));  // 00060456 mulss xmm1, [edi+0x3BC]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0006045E movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 00060464 movss [esp+0x48], xmm4
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0006046A movss [esp+0x44], xmm4
    c.xmm[2] = c.xmm[4];  // 00060470 movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00060473 subss xmm2, xmm1
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00060477 movss [esp+0x4C], xmm2
    c.xmm[1] = M128(c.esp + 0x40u);  // 0006047D movaps xmm1, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00060482 movss [esp+0x44], xmm0
    M128(c.esp + 0x120u) = c.xmm[1];  // 00060488 movaps [esp+0x120], xmm1
    LoadSS(c, 1, R32(c.edi + 0x34Cu));  // 00060490 movss xmm1, dword ptr [edi+0x34C]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00060498 movss [esp+0x4C], xmm1
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 0006049E movss [esp+0x48], xmm4
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 000604A4 movss [esp+0x40], xmm4
    c.xmm[0] = M128(c.esp + 0x40u);  // 000604AA movaps xmm0, [esp+0x40]
    M128(c.esp + 0x130u) = c.xmm[0];  // 000604AF movaps [esp+0x130], xmm0
    c.xmm[0] = c.xmm[4];  // 000604B7 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x354u);  // 000604BA subss xmm0, [edi+0x354]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000604C2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 000604C8 movss [esp+0x48], xmm4
    W32(c.esp + 0x44u, c.xmm[5].u[0]);  // 000604CE movss [esp+0x44], xmm5
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 000604D4 movss [esp+0x40], xmm4
    c.xmm[0] = M128(c.esp + 0x40u);  // 000604DA movaps xmm0, [esp+0x40]
loc_000604DF:
    c.eax = R32(c.esp + 0x98u);  // 000604DF mov eax, [esp+0x98]
    c.ecx = R32(c.esp + 0xCCu);  // 000604E6 mov ecx, [esp+0xCC]
    c.edx = R32(c.esp + 0xC8u);  // 000604ED mov edx, [esp+0xC8]
    Push(c, c.eax);  // 000604F4 push eax
    c.eax = R32(c.esp + 0xB8u);  // 000604F5 mov eax, [esp+0xB8]
    Push(c, c.ecx);  // 000604FC push ecx
    Push(c, c.edx);  // 000604FD push edx
    Push(c, c.eax);  // 000604FE push eax
    c.ecx = c.esp + 0x180u;  // 000604FF lea ecx, [esp+0x180]
    Push(c, c.ecx);  // 00060506 push ecx
    M128(c.esp + 0x154u) = c.xmm[0];  // 00060507 movaps [esp+0x154], xmm0
    CallAt(c, 0x0005F1B0, 0x00060514);  // 0006050F call 0x0005F1B0
    c.edx = c.esp + 0x184u;  // 00060514 lea edx, [esp+0x184]
    c.esi = c.eax;  // 0006051B mov esi, eax
    c.edi = c.edi + 0x50u;  // 0006051D add edi, 0x50
    c.ecx = 0x10u;  // 00060520 mov ecx, 0x10
    Push(c, c.edx);  // 00060525 push edx
    x86_rep_movs(c, kernel::g_base, 4);  // 00060526 rep movsd
    CallAt(c, 0x00073E90, 0x0006052D);  // 00060528 call 0x00073E90
    c.edi = R32(0x90259Cu);  // 0006052D mov edi, [0x0090259C]
    c.edi = c.edi + 0x90u;  // 00060533 add edi, 0x90
    c.esi = c.eax;  // 00060539 mov esi, eax
    c.ecx = 0x10u;  // 0006053B mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 00060540 rep movsd
    c.esi = R32(0x90259Cu);  // 00060542 mov esi, [0x0090259C]
    c.eax = c.esi + 0x50u;  // 00060548 lea eax, [esi+0x50]
    c.edx = c.esi + 0x10u;  // 0006054B lea edx, [esi+0x10]
    c.ecx = c.esi + 0x90u;  // 0006054E lea ecx, [esi+0x90]
    c.esi = c.esi + 0x110u;  // 00060554 add esi, 0x110
    W32(c.esp + 0x84u, c.esi);  // 0006055A mov [esp+0x84], esi
    W32(c.esp + 0xECu, c.edx);  // 00060561 mov [esp+0xEC], edx
    W32(c.esp + 0xF0u, c.eax);  // 00060568 mov [esp+0xF0], eax
    c.esi = c.edx;  // 0006056F mov esi, edx
    c.edi = R32(c.esi);  // 00060571 mov edi, [esi]
    W32(c.esp + 0x58u, c.edi);  // 00060573 mov [esp+0x58], edi
    c.edi = R32(c.esi + 0x4u);  // 00060577 mov edi, [esi+0x04]
    W32(c.esp + 0x5Cu, c.edi);  // 0006057A mov [esp+0x5C], edi
    c.edi = R32(c.esi + 0x8u);  // 0006057E mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00060581 mov esi, [esi+0x0C]
    W32(c.esp + 0x64u, c.esi);  // 00060584 mov [esp+0x64], esi
    c.esi = c.edx + 0x10u;  // 00060588 lea esi, [edx+0x10]
    W32(c.esp + 0x60u, c.edi);  // 0006058B mov [esp+0x60], edi
    c.edi = R32(c.esi);  // 0006058F mov edi, [esi]
    W32(c.esp + 0x38u, c.edi);  // 00060591 mov [esp+0x38], edi
    c.edi = R32(c.esi + 0x4u);  // 00060595 mov edi, [esi+0x04]
    W32(c.esp + 0x3Cu, c.edi);  // 00060598 mov [esp+0x3C], edi
    c.edi = R32(c.esi + 0x8u);  // 0006059C mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0006059F mov esi, [esi+0x0C]
    W32(c.esp + 0x44u, c.esi);  // 000605A2 mov [esp+0x44], esi
    c.esi = c.edx + 0x20u;  // 000605A6 lea esi, [edx+0x20]
    W32(c.esp + 0x40u, c.edi);  // 000605A9 mov [esp+0x40], edi
    c.edi = R32(c.esi);  // 000605AD mov edi, [esi]
    W32(c.esp + 0x48u, c.edi);  // 000605AF mov [esp+0x48], edi
    c.edi = R32(c.esi + 0x4u);  // 000605B3 mov edi, [esi+0x04]
    W32(c.esp + 0x4Cu, c.edi);  // 000605B6 mov [esp+0x4C], edi
    c.edi = R32(c.esi + 0x8u);  // 000605BA mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000605BD mov esi, [esi+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 000605C0 mov [esp+0x54], esi
    c.esp = c.esp + 0x18u;  // 000605C4 add esp, 0x18
    c.edx = c.edx + 0x30u;  // 000605C7 add edx, 0x30
    c.esi = R32(c.edx);  // 000605CA mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 000605CC mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 000605D0 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000605D3 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 000605D7 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000605DA mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 000605DD mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 000605E1 mov [esp+0x18], esi
    c.edx = c.eax;  // 000605E5 mov edx, eax
    c.esi = R32(c.edx);  // 000605E7 mov esi, [edx]
    W32(c.esp + 0xA0u, c.esi);  // 000605E9 mov [esp+0xA0], esi
    c.esi = R32(c.edx + 0x4u);  // 000605F0 mov esi, [edx+0x04]
    W32(c.esp + 0xA4u, c.esi);  // 000605F3 mov [esp+0xA4], esi
    c.esi = R32(c.edx + 0x8u);  // 000605FA mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000605FD mov edx, [edx+0x0C]
    W32(c.esp + 0xACu, c.edx);  // 00060600 mov [esp+0xAC], edx
    W32(c.esp + 0xA8u, c.esi);  // 00060607 mov [esp+0xA8], esi
    c.edx = c.eax + 0x10u;  // 0006060E lea edx, [eax+0x10]
    c.esi = c.edx;  // 00060611 mov esi, edx
    W32(c.esp + 0x38u, c.edi);  // 00060613 mov [esp+0x38], edi
    c.edi = R32(c.esi);  // 00060617 mov edi, [esi]
    W32(c.esp + 0x80u, c.edi);  // 00060619 mov [esp+0x80], edi
    c.edi = R32(c.esi + 0x4u);  // 00060620 mov edi, [esi+0x04]
    W32(c.esp + 0x84u, c.edi);  // 00060623 mov [esp+0x84], edi
    c.edi = R32(c.esi + 0x8u);  // 0006062A mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0006062D mov esi, [esi+0x0C]
    W32(c.esp + 0x88u, c.edi);  // 00060630 mov [esp+0x88], edi
    c.xmm[0] = M128(c.esp + 0x40u);  // 00060637 movaps xmm0, [esp+0x40]
    W32(c.esp + 0x8Cu, c.esi);  // 0006063C mov [esp+0x8C], esi
    c.xmm[3] = M128(c.esp + 0x80u);  // 00060643 movaps xmm3, [esp+0x80]
    c.esi = c.eax + 0x20u;  // 0006064B lea esi, [eax+0x20]
    c.edi = c.esi;  // 0006064E mov edi, esi
    c.ebx = R32(c.edi);  // 00060650 mov ebx, [edi]
    W32(c.esp + 0x70u, c.ebx);  // 00060652 mov [esp+0x70], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060656 mov ebx, [edi+0x04]
    W32(c.esp + 0x74u, c.ebx);  // 00060659 mov [esp+0x74], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006065D mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060660 mov edi, [edi+0x0C]
    W32(c.esp + 0x7Cu, c.edi);  // 00060663 mov [esp+0x7C], edi
    W32(c.esp + 0x78u, c.ebx);  // 00060667 mov [esp+0x78], ebx
    c.edi = c.eax + 0x30u;  // 0006066B lea edi, [eax+0x30]
    W32(c.esp + 0x98u, c.edi);  // 0006066E mov [esp+0x98], edi
    c.ebx = R32(c.edi);  // 00060675 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 00060677 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006067B mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 0006067E mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060682 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060685 mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 00060688 mov [esp+0x5C], edi
    W32(c.esp + 0x58u, c.ebx);  // 0006068C mov [esp+0x58], ebx
    c.xmm[1] = c.xmm[0];  // 00060690 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00060693 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00060697 movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0xA0u);  // 0006069A movaps xmm1, [esp+0xA0]
    MulPs(c.xmm[1], c.xmm[2]);  // 000606A2 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000606A5 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000606A8 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 000606AC mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 000606AF addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x70u);  // 000606B2 movaps xmm3, [esp+0x70]
    c.xmm[2] = c.xmm[0];  // 000606B7 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000606BA shufps xmm2, xmm0, 0xAA
    MulPs(c.xmm[3], c.xmm[2]);  // 000606BE mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 000606C1 addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x50u);  // 000606C4 movaps xmm3, [esp+0x50]
    c.edi = c.eax;  // 000606C9 mov edi, eax
    c.ebx = R32(c.edi);  // 000606CB mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 000606CD mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000606D1 mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 000606D4 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000606D8 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000606DB mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 000606DE mov [esp+0x5C], edi
    W32(c.esp + 0x58u, c.ebx);  // 000606E2 mov [esp+0x58], ebx
    c.edi = c.edx;  // 000606E6 mov edi, edx
    c.ebx = R32(c.edi);  // 000606E8 mov ebx, [edi]
    W32(c.esp + 0x70u, c.ebx);  // 000606EA mov [esp+0x70], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000606EE mov ebx, [edi+0x04]
    W32(c.esp + 0x74u, c.ebx);  // 000606F1 mov [esp+0x74], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000606F5 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000606F8 mov edi, [edi+0x0C]
    W32(c.esp + 0x7Cu, c.edi);  // 000606FB mov [esp+0x7C], edi
    W32(c.esp + 0x78u, c.ebx);  // 000606FF mov [esp+0x78], ebx
    c.edi = c.esi;  // 00060703 mov edi, esi
    c.ebx = R32(c.edi);  // 00060705 mov ebx, [edi]
    W32(c.esp + 0x80u, c.ebx);  // 00060707 mov [esp+0x80], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006070E mov ebx, [edi+0x04]
    W32(c.esp + 0x84u, c.ebx);  // 00060711 mov [esp+0x84], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060718 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0006071B mov edi, [edi+0x0C]
    c.xmm[2] = c.xmm[0];  // 0006071E movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00060721 shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[3], c.xmm[2]);  // 00060725 mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 00060728 addps xmm1, xmm3
    c.xmm[2] = c.xmm[1];  // 0006072B movaps xmm2, xmm1
    W32(c.esp + 0x8Cu, c.edi);  // 0006072E mov [esp+0x8C], edi
    c.edi = R32(c.esp + 0x98u);  // 00060735 mov edi, [esp+0x98]
    ShufPs(c.xmm[2], c.xmm[0], 0xFAu);  // 0006073C shufps xmm2, xmm0, 0xFA
    ShufPs(c.xmm[1], c.xmm[2], 0x84u);  // 00060740 shufps xmm1, xmm2, 0x84
    W32(c.esp + 0x88u, c.ebx);  // 00060744 mov [esp+0x88], ebx
    c.ebx = R32(c.edi);  // 0006074B mov ebx, [edi]
    c.xmm[0] = c.xmm[1];  // 0006074D movaps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 00060750 movaps xmm1, [esp+0x20]
    W32(c.esp + 0xA0u, c.ebx);  // 00060755 mov [esp+0xA0], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006075C mov ebx, [edi+0x04]
    W32(c.esp + 0xA4u, c.ebx);  // 0006075F mov [esp+0xA4], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060766 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060769 mov edi, [edi+0x0C]
    W32(c.esp + 0xACu, c.edi);  // 0006076C mov [esp+0xAC], edi
    W32(c.esp + 0xA8u, c.ebx);  // 00060773 mov [esp+0xA8], ebx
    c.xmm[4] = M128(c.esp + 0x70u);  // 0006077A movaps xmm4, [esp+0x70]
    c.edi = c.eax;  // 0006077F mov edi, eax
    c.ebx = R32(c.edi);  // 00060781 mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 00060783 mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060787 mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 0006078A mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006078E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060791 mov edi, [edi+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 00060794 mov [esp+0x2C], edi
    W32(c.esp + 0x28u, c.ebx);  // 00060798 mov [esp+0x28], ebx
    c.xmm[2] = c.xmm[1];  // 0006079C movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 0006079F shufps xmm2, xmm1, 0x00
    c.xmm[3] = c.xmm[2];  // 000607A3 movaps xmm3, xmm2
    c.xmm[2] = M128(c.esp + 0x50u);  // 000607A6 movaps xmm2, [esp+0x50]
    MulPs(c.xmm[2], c.xmm[3]);  // 000607AB mulps xmm2, xmm3
    c.edi = c.edx;  // 000607AE mov edi, edx
    c.ebx = R32(c.edi);  // 000607B0 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 000607B2 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000607B6 mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 000607B9 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000607BD mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000607C0 mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 000607C3 mov [esp+0x5C], edi
    W32(c.esp + 0x58u, c.ebx);  // 000607C7 mov [esp+0x58], ebx
    c.xmm[5] = M128(c.esp + 0x50u);  // 000607CB movaps xmm5, [esp+0x50]
    c.xmm[3] = c.xmm[1];  // 000607D0 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000607D3 shufps xmm3, xmm1, 0x55
    MulPs(c.xmm[4], c.xmm[3]);  // 000607D7 mulps xmm4, xmm3
    AddPs(c.xmm[2], c.xmm[4]);  // 000607DA addps xmm2, xmm4
    c.xmm[4] = M128(c.esp + 0x80u);  // 000607DD movaps xmm4, [esp+0x80]
    c.edi = c.esi;  // 000607E5 mov edi, esi
    c.ebx = R32(c.edi);  // 000607E7 mov ebx, [edi]
    W32(c.esp + 0x70u, c.ebx);  // 000607E9 mov [esp+0x70], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000607ED mov ebx, [edi+0x04]
    c.xmm[3] = c.xmm[1];  // 000607F0 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000607F3 shufps xmm3, xmm1, 0xAA
    MulPs(c.xmm[4], c.xmm[3]);  // 000607F7 mulps xmm4, xmm3
    AddPs(c.xmm[2], c.xmm[4]);  // 000607FA addps xmm2, xmm4
    c.xmm[4] = M128(c.esp + 0xA0u);  // 000607FD movaps xmm4, [esp+0xA0]
    W32(c.esp + 0x74u, c.ebx);  // 00060805 mov [esp+0x74], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060809 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0006080C mov edi, [edi+0x0C]
    c.xmm[3] = c.xmm[1];  // 0006080F movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xFFu);  // 00060812 shufps xmm3, xmm1, 0xFF
    MulPs(c.xmm[4], c.xmm[3]);  // 00060816 mulps xmm4, xmm3
    AddPs(c.xmm[2], c.xmm[4]);  // 00060819 addps xmm2, xmm4
    W32(c.esp + 0x7Cu, c.edi);  // 0006081C mov [esp+0x7C], edi
    c.edi = R32(c.esp + 0x98u);  // 00060820 mov edi, [esp+0x98]
    c.xmm[3] = c.xmm[2];  // 00060827 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[1], 0xFAu);  // 0006082A shufps xmm3, xmm1, 0xFA
    ShufPs(c.xmm[2], c.xmm[3], 0x84u);  // 0006082E shufps xmm2, xmm3, 0x84
    W32(c.esp + 0x78u, c.ebx);  // 00060832 mov [esp+0x78], ebx
    c.ebx = R32(c.edi);  // 00060836 mov ebx, [edi]
    c.xmm[1] = c.xmm[2];  // 00060838 movaps xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 0006083B movaps xmm2, [esp+0x30]
    W32(c.esp + 0x80u, c.ebx);  // 00060840 mov [esp+0x80], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060847 mov ebx, [edi+0x04]
    c.xmm[3] = c.xmm[2];  // 0006084A movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x00u);  // 0006084D shufps xmm3, xmm2, 0x00
    c.xmm[4] = c.xmm[3];  // 00060851 movaps xmm4, xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 00060854 movaps xmm3, [esp+0x20]
    MulPs(c.xmm[3], c.xmm[4]);  // 00060859 mulps xmm3, xmm4
    W32(c.esp + 0x84u, c.ebx);  // 0006085C mov [esp+0x84], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060863 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060866 mov edi, [edi+0x0C]
    c.xmm[4] = c.xmm[2];  // 00060869 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 0006086C shufps xmm4, xmm2, 0x55
    MulPs(c.xmm[5], c.xmm[4]);  // 00060870 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 00060873 movaps xmm4, xmm2
    W32(c.esp + 0x88u, c.ebx);  // 00060876 mov [esp+0x88], ebx
    W32(c.esp + 0x8Cu, c.edi);  // 0006087D mov [esp+0x8C], edi
    AddPs(c.xmm[3], c.xmm[5]);  // 00060884 addps xmm3, xmm5
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 00060887 shufps xmm4, xmm2, 0xAA
    c.edi = R32(c.eax);  // 0006088B mov edi, [eax]
    c.xmm[5] = M128(c.esp + 0x70u);  // 0006088D movaps xmm5, [esp+0x70]
    MulPs(c.xmm[5], c.xmm[4]);  // 00060892 mulps xmm5, xmm4
    W32(c.esp + 0x30u, c.edi);  // 00060895 mov [esp+0x30], edi
    c.edi = R32(c.eax + 0x4u);  // 00060899 mov edi, [eax+0x04]
    W32(c.esp + 0x34u, c.edi);  // 0006089C mov [esp+0x34], edi
    c.edi = R32(c.eax + 0x8u);  // 000608A0 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000608A3 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000608A6 mov [esp+0x3C], eax
    c.eax = R32(c.edx);  // 000608AA mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000608AC mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000608B0 mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000608B3 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000608B7 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000608BA mov edx, [edx+0x0C]
    AddPs(c.xmm[3], c.xmm[5]);  // 000608BD addps xmm3, xmm5
    c.xmm[5] = M128(c.esp + 0x80u);  // 000608C0 movaps xmm5, [esp+0x80]
    W32(c.esp + 0x2Cu, c.edx);  // 000608C8 mov [esp+0x2C], edx
    c.edx = R32(c.esi + 0x4u);  // 000608CC mov edx, [esi+0x04]
    W32(c.esp + 0x28u, c.eax);  // 000608CF mov [esp+0x28], eax
    c.eax = R32(c.esi);  // 000608D3 mov eax, [esi]
    c.xmm[6] = M128(c.esp + 0x20u);  // 000608D5 movaps xmm6, [esp+0x20]
    W32(c.esp + 0x54u, c.edx);  // 000608DA mov [esp+0x54], edx
    c.edx = R32(c.esi + 0xCu);  // 000608DE mov edx, [esi+0x0C]
    W32(c.esp + 0x50u, c.eax);  // 000608E1 mov [esp+0x50], eax
    c.eax = R32(c.esi + 0x8u);  // 000608E5 mov eax, [esi+0x08]
    W32(c.esp + 0x5Cu, c.edx);  // 000608E8 mov [esp+0x5C], edx
    W32(c.esp + 0x58u, c.eax);  // 000608EC mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x98u);  // 000608F0 mov eax, [esp+0x98]
    c.edx = R32(c.eax);  // 000608F7 mov edx, [eax]
    c.xmm[4] = c.xmm[2];  // 000608F9 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 000608FC shufps xmm4, xmm2, 0xFF
    MulPs(c.xmm[5], c.xmm[4]);  // 00060900 mulps xmm5, xmm4
    AddPs(c.xmm[3], c.xmm[5]);  // 00060903 addps xmm3, xmm5
    W32(c.esp + 0x70u, c.edx);  // 00060906 mov [esp+0x70], edx
    c.edx = R32(c.eax + 0x4u);  // 0006090A mov edx, [eax+0x04]
    c.xmm[4] = c.xmm[3];  // 0006090D movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[2], 0xFAu);  // 00060910 shufps xmm4, xmm2, 0xFA
    ShufPs(c.xmm[3], c.xmm[4], 0x84u);  // 00060914 shufps xmm3, xmm4, 0x84
    W32(c.esp + 0x74u, c.edx);  // 00060918 mov [esp+0x74], edx
    c.edx = R32(c.eax + 0x8u);  // 0006091C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006091F mov eax, [eax+0x0C]
    c.xmm[2] = c.xmm[3];  // 00060922 movaps xmm2, xmm3
    c.xmm[3] = M128(c.esp + 0x10u);  // 00060925 movaps xmm3, [esp+0x10]
    W32(c.esp + 0x78u, c.edx);  // 0006092A mov [esp+0x78], edx
    c.xmm[4] = c.xmm[3];  // 0006092E movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 00060931 shufps xmm4, xmm3, 0x00
    c.xmm[5] = c.xmm[4];  // 00060935 movaps xmm5, xmm4
    W32(c.esp + 0x38u, c.edi);  // 00060938 mov [esp+0x38], edi
    c.xmm[4] = M128(c.esp + 0x30u);  // 0006093C movaps xmm4, [esp+0x30]
    MulPs(c.xmm[4], c.xmm[5]);  // 00060941 mulps xmm4, xmm5
    W32(c.esp + 0x7Cu, c.eax);  // 00060944 mov [esp+0x7C], eax
    c.xmm[5] = c.xmm[3];  // 00060948 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x55u);  // 0006094B shufps xmm5, xmm3, 0x55
    MulPs(c.xmm[6], c.xmm[5]);  // 0006094F mulps xmm6, xmm5
    AddPs(c.xmm[4], c.xmm[6]);  // 00060952 addps xmm4, xmm6
    c.xmm[6] = M128(c.esp + 0x50u);  // 00060955 movaps xmm6, [esp+0x50]
    c.edx = c.ecx;  // 0006095A mov edx, ecx
    c.eax = R32(c.edx);  // 0006095C mov eax, [edx]
    c.xmm[5] = c.xmm[3];  // 0006095E movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0xAAu);  // 00060961 shufps xmm5, xmm3, 0xAA
    MulPs(c.xmm[6], c.xmm[5]);  // 00060965 mulps xmm6, xmm5
    W32(c.esp + 0x10u, c.eax);  // 00060968 mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x4u);  // 0006096C mov eax, [edx+0x04]
    AddPs(c.xmm[4], c.xmm[6]);  // 0006096F addps xmm4, xmm6
    c.xmm[6] = M128(c.esp + 0x70u);  // 00060972 movaps xmm6, [esp+0x70]
    c.xmm[5] = c.xmm[3];  // 00060977 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0xFFu);  // 0006097A shufps xmm5, xmm3, 0xFF
    MulPs(c.xmm[6], c.xmm[5]);  // 0006097E mulps xmm6, xmm5
    W32(c.esp + 0x14u, c.eax);  // 00060981 mov [esp+0x14], eax
    c.eax = R32(c.edx + 0x8u);  // 00060985 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00060988 mov edx, [edx+0x0C]
    AddPs(c.xmm[4], c.xmm[6]);  // 0006098B addps xmm4, xmm6
    c.xmm[5] = c.xmm[4];  // 0006098E movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0xFAu);  // 00060991 shufps xmm5, xmm3, 0xFA
    W32(c.esp + 0x18u, c.eax);  // 00060995 mov [esp+0x18], eax
    c.eax = c.ecx + 0x10u;  // 00060999 lea eax, [ecx+0x10]
    ShufPs(c.xmm[4], c.xmm[5], 0x84u);  // 0006099C shufps xmm4, xmm5, 0x84
    W32(c.esp + 0x1Cu, c.edx);  // 000609A0 mov [esp+0x1C], edx
    c.xmm[3] = c.xmm[4];  // 000609A4 movaps xmm3, xmm4
    c.edx = c.eax;  // 000609A7 mov edx, eax
    c.esi = R32(c.edx);  // 000609A9 mov esi, [edx]
    W32(c.esp + 0x30u, c.esi);  // 000609AB mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 000609AF mov esi, [edx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 000609B2 mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 000609B6 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000609B9 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 000609BC mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.edx);  // 000609C0 mov [esp+0x3C], edx
    c.edx = c.ecx + 0x20u;  // 000609C4 lea edx, [ecx+0x20]
    c.esi = c.edx;  // 000609C7 mov esi, edx
    c.edi = R32(c.esi);  // 000609C9 mov edi, [esi]
    W32(c.esp + 0x20u, c.edi);  // 000609CB mov [esp+0x20], edi
    c.edi = R32(c.esi + 0x4u);  // 000609CF mov edi, [esi+0x04]
    W32(c.esp + 0x24u, c.edi);  // 000609D2 mov [esp+0x24], edi
    c.edi = R32(c.esi + 0x8u);  // 000609D6 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000609D9 mov esi, [esi+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 000609DC mov [esp+0x28], edi
    c.xmm[6] = M128(c.esp + 0x30u);  // 000609E0 movaps xmm6, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esi);  // 000609E5 mov [esp+0x2C], esi
    c.esi = c.ecx + 0x30u;  // 000609E9 lea esi, [ecx+0x30]
    c.edi = c.esi;  // 000609EC mov edi, esi
    c.ebx = R32(c.edi);  // 000609EE mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 000609F0 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000609F4 mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 000609F7 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000609FB mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000609FE mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 00060A01 mov [esp+0x5C], edi
    W32(c.esp + 0x58u, c.ebx);  // 00060A05 mov [esp+0x58], ebx
    c.xmm[4] = c.xmm[0];  // 00060A09 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 00060A0C shufps xmm4, xmm0, 0x00
    c.xmm[5] = c.xmm[4];  // 00060A10 movaps xmm5, xmm4
    c.xmm[4] = M128(c.esp + 0x10u);  // 00060A13 movaps xmm4, [esp+0x10]
    c.edi = c.ecx;  // 00060A18 mov edi, ecx
    c.ebx = R32(c.edi);  // 00060A1A mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 00060A1C mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060A20 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 00060A23 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060A27 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060A2A mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00060A2D mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebx);  // 00060A31 mov [esp+0x18], ebx
    c.edi = c.eax;  // 00060A35 mov edi, eax
    c.ebx = R32(c.edi);  // 00060A37 mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 00060A39 mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060A3D mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00060A40 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060A44 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060A47 mov edi, [edi+0x0C]
    MulPs(c.xmm[4], c.xmm[5]);  // 00060A4A mulps xmm4, xmm5
    W32(c.esp + 0x3Cu, c.edi);  // 00060A4D mov [esp+0x3C], edi
    c.xmm[5] = c.xmm[0];  // 00060A51 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 00060A54 shufps xmm5, xmm0, 0x55
    MulPs(c.xmm[6], c.xmm[5]);  // 00060A58 mulps xmm6, xmm5
    W32(c.esp + 0x38u, c.ebx);  // 00060A5B mov [esp+0x38], ebx
    AddPs(c.xmm[4], c.xmm[6]);  // 00060A5F addps xmm4, xmm6
    c.xmm[6] = M128(c.esp + 0x20u);  // 00060A62 movaps xmm6, [esp+0x20]
    c.edi = c.edx;  // 00060A67 mov edi, edx
    c.ebx = R32(c.edi);  // 00060A69 mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 00060A6B mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060A6F mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 00060A72 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060A76 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060A79 mov edi, [edi+0x0C]
    c.xmm[5] = c.xmm[0];  // 00060A7C movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 00060A7F shufps xmm5, xmm0, 0xAA
    W32(c.esp + 0x2Cu, c.edi);  // 00060A83 mov [esp+0x2C], edi
    MulPs(c.xmm[6], c.xmm[5]);  // 00060A87 mulps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 00060A8A movaps xmm5, xmm0
    W32(c.esp + 0x28u, c.ebx);  // 00060A8D mov [esp+0x28], ebx
    c.edi = c.esi;  // 00060A91 mov edi, esi
    c.ebx = R32(c.edi);  // 00060A93 mov ebx, [edi]
    ShufPs(c.xmm[5], c.xmm[0], 0xFFu);  // 00060A95 shufps xmm5, xmm0, 0xFF
    c.xmm[0] = M128(c.esp + 0x50u);  // 00060A99 movaps xmm0, [esp+0x50]
    W32(c.esp + 0x50u, c.ebx);  // 00060A9E mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060AA2 mov ebx, [edi+0x04]
    AddPs(c.xmm[4], c.xmm[6]);  // 00060AA5 addps xmm4, xmm6
    MulPs(c.xmm[0], c.xmm[5]);  // 00060AA8 mulps xmm0, xmm5
    AddPs(c.xmm[4], c.xmm[0]);  // 00060AAB addps xmm4, xmm0
    M128(c.esp + 0x70u) = c.xmm[4];  // 00060AAE movaps [esp+0x70], xmm4
    W32(c.esp + 0x54u, c.ebx);  // 00060AB3 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060AB7 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060ABA mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 00060ABD mov [esp+0x5C], edi
    c.xmm[5] = M128(c.esp + 0x30u);  // 00060AC1 movaps xmm5, [esp+0x30]
    W32(c.esp + 0x58u, c.ebx);  // 00060AC6 mov [esp+0x58], ebx
    c.xmm[0] = c.xmm[1];  // 00060ACA movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0x00u);  // 00060ACD shufps xmm0, xmm1, 0x00
    c.xmm[4] = c.xmm[0];  // 00060AD1 movaps xmm4, xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00060AD4 movaps xmm0, [esp+0x10]
    c.edi = c.ecx;  // 00060AD9 mov edi, ecx
    c.ebx = R32(c.edi);  // 00060ADB mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 00060ADD mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060AE1 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 00060AE4 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060AE8 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060AEB mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00060AEE mov [esp+0x1C], edi
    MulPs(c.xmm[0], c.xmm[4]);  // 00060AF2 mulps xmm0, xmm4
    W32(c.esp + 0x18u, c.ebx);  // 00060AF5 mov [esp+0x18], ebx
    c.edi = c.eax;  // 00060AF9 mov edi, eax
    c.ebx = R32(c.edi);  // 00060AFB mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 00060AFD mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060B01 mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00060B04 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060B08 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060B0B mov edi, [edi+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 00060B0E mov [esp+0x3C], edi
    c.xmm[4] = c.xmm[1];  // 00060B12 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 00060B15 shufps xmm4, xmm1, 0x55
    MulPs(c.xmm[5], c.xmm[4]);  // 00060B19 mulps xmm5, xmm4
    AddPs(c.xmm[0], c.xmm[5]);  // 00060B1C addps xmm0, xmm5
    c.xmm[5] = M128(c.esp + 0x20u);  // 00060B1F movaps xmm5, [esp+0x20]
    c.xmm[4] = c.xmm[1];  // 00060B24 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0xAAu);  // 00060B27 shufps xmm4, xmm1, 0xAA
    W32(c.esp + 0x38u, c.ebx);  // 00060B2B mov [esp+0x38], ebx
    MulPs(c.xmm[5], c.xmm[4]);  // 00060B2F mulps xmm5, xmm4
    c.xmm[4] = c.xmm[1];  // 00060B32 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0xFFu);  // 00060B35 shufps xmm4, xmm1, 0xFF
    c.xmm[1] = M128(c.esp + 0x50u);  // 00060B39 movaps xmm1, [esp+0x50]
    MulPs(c.xmm[1], c.xmm[4]);  // 00060B3E mulps xmm1, xmm4
    c.xmm[4] = M128(c.esp + 0x30u);  // 00060B41 movaps xmm4, [esp+0x30]
    c.edi = c.edx;  // 00060B46 mov edi, edx
    c.ebx = R32(c.edi);  // 00060B48 mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 00060B4A mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060B4E mov ebx, [edi+0x04]
    AddPs(c.xmm[0], c.xmm[5]);  // 00060B51 addps xmm0, xmm5
    AddPs(c.xmm[0], c.xmm[1]);  // 00060B54 addps xmm0, xmm1
    W32(c.esp + 0x24u, c.ebx);  // 00060B57 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060B5B mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060B5E mov edi, [edi+0x0C]
    M128(c.esp + 0x80u) = c.xmm[0];  // 00060B61 movaps [esp+0x80], xmm0
    W32(c.esp + 0x2Cu, c.edi);  // 00060B69 mov [esp+0x2C], edi
    W32(c.esp + 0x28u, c.ebx);  // 00060B6D mov [esp+0x28], ebx
    c.xmm[0] = c.xmm[2];  // 00060B71 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 00060B74 shufps xmm0, xmm2, 0x00
    c.xmm[1] = c.xmm[0];  // 00060B78 movaps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00060B7B movaps xmm0, [esp+0x10]
    MulPs(c.xmm[0], c.xmm[1]);  // 00060B80 mulps xmm0, xmm1
    c.edi = c.esi;  // 00060B83 mov edi, esi
    c.ebx = R32(c.edi);  // 00060B85 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 00060B87 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060B8B mov ebx, [edi+0x04]
    c.xmm[1] = c.xmm[2];  // 00060B8E movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0x55u);  // 00060B91 shufps xmm1, xmm2, 0x55
    MulPs(c.xmm[4], c.xmm[1]);  // 00060B95 mulps xmm4, xmm1
    AddPs(c.xmm[0], c.xmm[4]);  // 00060B98 addps xmm0, xmm4
    c.xmm[4] = M128(c.esp + 0x20u);  // 00060B9B movaps xmm4, [esp+0x20]
    W32(c.esp + 0x54u, c.ebx);  // 00060BA0 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060BA4 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060BA7 mov edi, [edi+0x0C]
    c.xmm[1] = c.xmm[2];  // 00060BAA movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0xAAu);  // 00060BAD shufps xmm1, xmm2, 0xAA
    MulPs(c.xmm[4], c.xmm[1]);  // 00060BB1 mulps xmm4, xmm1
    c.xmm[1] = c.xmm[2];  // 00060BB4 movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0xFFu);  // 00060BB7 shufps xmm1, xmm2, 0xFF
    W32(c.esp + 0x58u, c.ebx);  // 00060BBB mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.edi);  // 00060BBF mov [esp+0x5C], edi
    c.xmm[2] = M128(c.esp + 0x50u);  // 00060BC3 movaps xmm2, [esp+0x50]
    AddPs(c.xmm[0], c.xmm[4]);  // 00060BC8 addps xmm0, xmm4
    MulPs(c.xmm[2], c.xmm[1]);  // 00060BCB mulps xmm2, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 00060BCE addps xmm0, xmm2
    c.edi = R32(c.ecx);  // 00060BD1 mov edi, [ecx]
    W32(c.esp + 0x10u, c.edi);  // 00060BD3 mov [esp+0x10], edi
    c.edi = R32(c.ecx + 0x4u);  // 00060BD7 mov edi, [ecx+0x04]
    W32(c.esp + 0x14u, c.edi);  // 00060BDA mov [esp+0x14], edi
    c.edi = R32(c.ecx + 0x8u);  // 00060BDE mov edi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00060BE1 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00060BE4 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax);  // 00060BE8 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00060BEA mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00060BEE mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00060BF1 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00060BF5 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00060BF8 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 00060BFB mov [esp+0x38], ecx
    c.ecx = R32(c.edx);  // 00060BFF mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00060C01 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00060C05 mov ecx, [edx+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00060C08 mov [esp+0x28], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00060C0C mov ecx, [esi+0x04]
    W32(c.esp + 0x3Cu, c.eax);  // 00060C0F mov [esp+0x3C], eax
    c.eax = R32(c.edx + 0x4u);  // 00060C13 mov eax, [edx+0x04]
    c.edx = R32(c.edx + 0xCu);  // 00060C16 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00060C19 mov [esp+0x2C], edx
    c.edx = R32(c.esi + 0x8u);  // 00060C1D mov edx, [esi+0x08]
    W32(c.esp + 0x54u, c.ecx);  // 00060C20 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 00060C24 mov [esp+0x58], edx
    c.edx = R32(c.esp + 0x70u);  // 00060C28 mov edx, [esp+0x70]
    W32(c.esp + 0x24u, c.eax);  // 00060C2C mov [esp+0x24], eax
    c.eax = R32(c.esi);  // 00060C30 mov eax, [esi]
    W32(c.esp + 0x50u, c.eax);  // 00060C32 mov [esp+0x50], eax
    c.eax = R32(c.esi + 0xCu);  // 00060C36 mov eax, [esi+0x0C]
    c.xmm[2] = M128(c.esp + 0x30u);  // 00060C39 movaps xmm2, [esp+0x30]
    W32(c.esp + 0x5Cu, c.eax);  // 00060C3E mov [esp+0x5C], eax
    c.eax = R32(c.esp + 0x6Cu);  // 00060C42 mov eax, [esp+0x6C]
    c.ecx = c.eax;  // 00060C46 mov ecx, eax
    W32(c.ecx, c.edx);  // 00060C48 mov [ecx], edx
    c.edx = R32(c.esp + 0x74u);  // 00060C4A mov edx, [esp+0x74]
    W32(c.ecx + 0x4u, c.edx);  // 00060C4E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x78u);  // 00060C51 mov edx, [esp+0x78]
    W32(c.ecx + 0x8u, c.edx);  // 00060C55 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x7Cu);  // 00060C58 mov edx, [esp+0x7C]
    W32(c.ecx + 0xCu, c.edx);  // 00060C5C mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x80u);  // 00060C5F mov edx, [esp+0x80]
    M128(c.esp + 0xA0u) = c.xmm[0];  // 00060C66 movaps [esp+0xA0], xmm0
    c.ecx = c.eax + 0x10u;  // 00060C6E lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00060C71 mov [ecx], edx
    c.edx = R32(c.esp + 0x84u);  // 00060C73 mov edx, [esp+0x84]
    W32(c.ecx + 0x4u, c.edx);  // 00060C7A mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x88u);  // 00060C7D mov edx, [esp+0x88]
    W32(c.ecx + 0x8u, c.edx);  // 00060C84 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x8Cu);  // 00060C87 mov edx, [esp+0x8C]
    W32(c.ecx + 0xCu, c.edx);  // 00060C8E mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0xA0u);  // 00060C91 mov edx, [esp+0xA0]
    c.xmm[0] = c.xmm[3];  // 00060C98 movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[3], 0x00u);  // 00060C9B shufps xmm0, xmm3, 0x00
    c.xmm[1] = c.xmm[0];  // 00060C9F movaps xmm1, xmm0
    W32(c.esp + 0x18u, c.edi);  // 00060CA2 mov [esp+0x18], edi
    c.xmm[0] = M128(c.esp + 0x10u);  // 00060CA6 movaps xmm0, [esp+0x10]
    MulPs(c.xmm[0], c.xmm[1]);  // 00060CAB mulps xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 00060CAE movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[3], 0x55u);  // 00060CB1 shufps xmm1, xmm3, 0x55
    MulPs(c.xmm[2], c.xmm[1]);  // 00060CB5 mulps xmm2, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 00060CB8 addps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 00060CBB movaps xmm2, [esp+0x20]
    c.ecx = c.eax + 0x20u;  // 00060CC0 lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 00060CC3 mov [ecx], edx
    c.edx = R32(c.esp + 0xA4u);  // 00060CC5 mov edx, [esp+0xA4]
    c.xmm[1] = c.xmm[3];  // 00060CCC movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[3], 0xAAu);  // 00060CCF shufps xmm1, xmm3, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 00060CD3 mulps xmm2, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 00060CD6 addps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x50u);  // 00060CD9 movaps xmm2, [esp+0x50]
    W32(c.ecx + 0x4u, c.edx);  // 00060CDE mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xA8u);  // 00060CE1 mov edx, [esp+0xA8]
    c.xmm[1] = c.xmm[3];  // 00060CE8 movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[3], 0xFFu);  // 00060CEB shufps xmm1, xmm3, 0xFF
    MulPs(c.xmm[2], c.xmm[1]);  // 00060CEF mulps xmm2, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 00060CF2 addps xmm0, xmm2
    W32(c.ecx + 0x8u, c.edx);  // 00060CF5 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xACu);  // 00060CF8 mov edx, [esp+0xAC]
    M128(c.esp + 0x10u) = c.xmm[0];  // 00060CFF movaps [esp+0x10], xmm0
    W32(c.ecx + 0xCu, c.edx);  // 00060D04 mov [ecx+0x0C], edx
    c.ecx = R32(c.esp + 0x10u);  // 00060D07 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00060D0B mov edx, [esp+0x14]
    c.eax = c.eax + 0x30u;  // 00060D0F add eax, 0x30
    W32(c.eax, c.ecx);  // 00060D12 mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00060D14 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 00060D18 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00060D1B mov edx, [esp+0x1C]
    Push(c, 0x1B920u);  // 00060D1F push 0x1B920
    W32(c.eax + 0x8u, c.ecx);  // 00060D24 mov [eax+0x08], ecx
    Push(c, 0x3u);  // 00060D27 push 0x03
    W32(c.eax + 0xCu, c.edx);  // 00060D29 mov [eax+0x0C], edx
    c.ebx = R32(0x90259Cu);  // 00060D2C mov ebx, [0x0090259C]
    Push(c, 0x10u);  // 00060D32 push 0x10
    c.eax = c.esp + 0x17Cu;  // 00060D34 lea eax, [esp+0x17C]
    Push(c, c.eax);  // 00060D3B push eax
    c.ebx = c.ebx + 0x150u;  // 00060D3C add ebx, 0x150
    CallAt(c, 0x00011240, 0x00060D47);  // 00060D42 call 0x00011240
    Push(c, 0x1B920u);  // 00060D47 push 0x1B920
    c.ecx = 0xCu;  // 00060D4C mov ecx, 0x0C
    c.esi = c.ebx;  // 00060D51 mov esi, ebx
    c.edi = c.esp + 0xE4u;  // 00060D53 lea edi, [esp+0xE4]
    x86_rep_movs(c, kernel::g_base, 4);  // 00060D5A rep movsd
    c.xmm[1] = M128(c.esp + 0xE4u);  // 00060D5C movaps xmm1, [esp+0xE4]
    c.xmm[3] = M128(c.esp + 0xF4u);  // 00060D64 movaps xmm3, [esp+0xF4]
    c.xmm[2] = M128(c.esp + 0x104u);  // 00060D6C movaps xmm2, [esp+0x104]
    c.xmm[0] = c.xmm[1];  // 00060D74 movaps xmm0, xmm1
    Push(c, 0x3u);  // 00060D77 push 0x03
    ShufPs(c.xmm[0], c.xmm[3], 0x44u);  // 00060D79 shufps xmm0, xmm3, 0x44
    c.xmm[4] = c.xmm[0];  // 00060D7D movaps xmm4, xmm0
    Push(c, 0x10u);  // 00060D80 push 0x10
    c.ecx = c.esp + 0xECu;  // 00060D82 lea ecx, [esp+0xEC]
    ShufPs(c.xmm[1], c.xmm[3], 0xEEu);  // 00060D89 shufps xmm1, xmm3, 0xEE
    ShufPs(c.xmm[4], c.xmm[2], 0x08u);  // 00060D8D shufps xmm4, xmm2, 0x08
    ShufPs(c.xmm[0], c.xmm[2], 0x5Du);  // 00060D91 shufps xmm0, xmm2, 0x5D
    ShufPs(c.xmm[1], c.xmm[2], 0xA8u);  // 00060D95 shufps xmm1, xmm2, 0xA8
    Push(c, c.ecx);  // 00060D99 push ecx
    M128(c.esp + 0x20u) = c.xmm[4];  // 00060D9A movaps [esp+0x20], xmm4
    M128(c.esp + 0x40u) = c.xmm[0];  // 00060D9F movaps [esp+0x40], xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 00060DA4 movaps [esp+0x30], xmm1
    CallAt(c, 0x00011240, 0x00060DAE);  // 00060DA9 call 0x00011240
    c.ecx = R32(c.esp + 0x18u);  // 00060DAE mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 00060DB2 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00060DB6 mov eax, [esp+0x14]
    c.xmm[1] = M128(c.ebx + 0x30u);  // 00060DBA movaps xmm1, [ebx+0x30]
    c.xmm[0] = M128(0x7BC420u);  // 00060DBE movaps xmm0, [0x007BC420]
    W32(c.esp + 0xE8u, c.ecx);  // 00060DC5 mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00060DCC mov ecx, [esp+0x34]
    W32(c.esp + 0xE0u, c.edx);  // 00060DD0 mov [esp+0xE0], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00060DD7 mov edx, [esp+0x1C]
    W32(c.esp + 0xE4u, c.eax);  // 00060DDB mov [esp+0xE4], eax
    c.eax = R32(c.esp + 0x30u);  // 00060DE2 mov eax, [esp+0x30]
    W32(c.esp + 0xF4u, c.ecx);  // 00060DE6 mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00060DED mov ecx, [esp+0x20]
    W32(c.esp + 0xECu, c.edx);  // 00060DF1 mov [esp+0xEC], edx
    c.edx = R32(c.esp + 0x38u);  // 00060DF8 mov edx, [esp+0x38]
    W32(c.esp + 0xF0u, c.eax);  // 00060DFC mov [esp+0xF0], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00060E03 mov eax, [esp+0x3C]
    W32(c.esp + 0x100u, c.ecx);  // 00060E07 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00060E0E mov ecx, [esp+0x2C]
    W32(c.esp + 0xF8u, c.edx);  // 00060E12 mov [esp+0xF8], edx
    c.edx = R32(c.esp + 0x24u);  // 00060E19 mov edx, [esp+0x24]
    W32(c.esp + 0xFCu, c.eax);  // 00060E1D mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x28u);  // 00060E24 mov eax, [esp+0x28]
    W32(c.esp + 0x10Cu, c.ecx);  // 00060E28 mov [esp+0x10C], ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 00060E2F xorps xmm0, xmm1
    W32(c.esp + 0x104u, c.edx);  // 00060E32 mov [esp+0x104], edx
    W32(c.esp + 0x108u, c.eax);  // 00060E39 mov [esp+0x108], eax
    c.ecx = 0xCu;  // 00060E40 mov ecx, 0x0C
    c.esi = c.esp + 0xE0u;  // 00060E45 lea esi, [esp+0xE0]
    c.edi = c.esp + 0x170u;  // 00060E4C lea edi, [esp+0x170]
    x86_rep_movs(c, kernel::g_base, 4);  // 00060E53 rep movsd
    c.ecx = 0xCu;  // 00060E55 mov ecx, 0x0C
    c.esi = c.esp + 0xE0u;  // 00060E5A lea esi, [esp+0xE0]
    c.edi = c.esp + 0x1B0u;  // 00060E61 lea edi, [esp+0x1B0]
    c.xmm[1] = c.xmm[0];  // 00060E68 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00060E6B shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00060E6F movaps xmm2, xmm1
    x86_rep_movs(c, kernel::g_base, 4);  // 00060E72 rep movsd
    c.xmm[1] = M128(c.esp + 0x1B0u);  // 00060E74 movaps xmm1, [esp+0x1B0]
    MulPs(c.xmm[1], c.xmm[2]);  // 00060E7C mulps xmm1, xmm2
    c.xmm[3] = M128(c.esp + 0x1C0u);  // 00060E7F movaps xmm3, [esp+0x1C0]
    c.edi = R32(0x90259Cu);  // 00060E87 mov edi, [0x0090259C]
    c.edi = c.edi + 0xD0u;  // 00060E8D add edi, 0xD0
    c.xmm[2] = c.xmm[0];  // 00060E93 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00060E96 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 00060E9A mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00060E9D movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00060EA0 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x1D0u);  // 00060EA4 movaps xmm0, [esp+0x1D0]
    AddPs(c.xmm[1], c.xmm[3]);  // 00060EAC addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 00060EAF mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 00060EB2 addps xmm1, xmm0
    c.ecx = 0x10u;  // 00060EB5 mov ecx, 0x10
    c.esi = c.esp + 0x170u;  // 00060EBA lea esi, [esp+0x170]
    M128(c.esp + 0x1A0u) = c.xmm[1];  // 00060EC1 movaps [esp+0x1A0], xmm1
    x86_rep_movs(c, kernel::g_base, 4);  // 00060EC9 rep movsd
    c.esi = R32(0x90259Cu);  // 00060ECB mov esi, [0x0090259C]
    c.ecx = c.esi + 0x150u;  // 00060ED1 lea ecx, [esi+0x150]
    c.edx = c.ecx;  // 00060ED7 mov edx, ecx
    c.edi = R32(c.edx);  // 00060ED9 mov edi, [edx]
    W32(c.esp + 0x10u, c.edi);  // 00060EDB mov [esp+0x10], edi
    c.edi = R32(c.edx + 0x4u);  // 00060EDF mov edi, [edx+0x04]
    W32(c.esp + 0x14u, c.edi);  // 00060EE2 mov [esp+0x14], edi
    c.edi = R32(c.edx + 0x8u);  // 00060EE6 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00060EE9 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00060EEC mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.edi);  // 00060EF0 mov [esp+0x18], edi
    c.edx = c.ecx + 0x10u;  // 00060EF4 lea edx, [ecx+0x10]
    c.edi = R32(c.edx);  // 00060EF7 mov edi, [edx]
    W32(c.esp + 0x70u, c.edi);  // 00060EF9 mov [esp+0x70], edi
    c.edi = R32(c.edx + 0x4u);  // 00060EFD mov edi, [edx+0x04]
    W32(c.esp + 0x74u, c.edi);  // 00060F00 mov [esp+0x74], edi
    c.edi = R32(c.edx + 0x8u);  // 00060F04 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00060F07 mov edx, [edx+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 00060F0A mov [esp+0x7C], edx
    c.edx = c.ecx + 0x20u;  // 00060F0E lea edx, [ecx+0x20]
    W32(c.esp + 0x78u, c.edi);  // 00060F11 mov [esp+0x78], edi
    c.edi = R32(c.edx);  // 00060F15 mov edi, [edx]
    W32(c.esp + 0x80u, c.edi);  // 00060F17 mov [esp+0x80], edi
    c.edi = R32(c.edx + 0x4u);  // 00060F1E mov edi, [edx+0x04]
    W32(c.esp + 0x84u, c.edi);  // 00060F21 mov [esp+0x84], edi
    c.edi = R32(c.edx + 0x8u);  // 00060F28 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00060F2B mov edx, [edx+0x0C]
    W32(c.esp + 0x8Cu, c.edx);  // 00060F2E mov [esp+0x8C], edx
    c.eax = c.esi + 0x110u;  // 00060F35 lea eax, [esi+0x110]
    c.esi = c.esi + 0x190u;  // 00060F3B add esi, 0x190
    c.ecx = c.ecx + 0x30u;  // 00060F41 add ecx, 0x30
    c.edx = R32(c.ecx);  // 00060F44 mov edx, [ecx]
    W32(c.esp + 0xA0u, c.edx);  // 00060F46 mov [esp+0xA0], edx
    c.edx = R32(c.ecx + 0x4u);  // 00060F4D mov edx, [ecx+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 00060F50 mov [esp+0xA4], edx
    c.edx = R32(c.ecx + 0x8u);  // 00060F57 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00060F5A mov ecx, [ecx+0x0C]
    W32(c.esp + 0xA8u, c.edx);  // 00060F5D mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.ecx);  // 00060F64 mov [esp+0xAC], ecx
    c.edx = c.eax;  // 00060F6B mov edx, eax
    c.ecx = R32(c.edx);  // 00060F6D mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 00060F6F mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00060F73 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00060F76 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00060F7A mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00060F7D mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 00060F80 mov [esp+0x3C], edx
    W32(c.esp + 0x88u, c.edi);  // 00060F84 mov [esp+0x88], edi
    W32(c.esp + 0x38u, c.ecx);  // 00060F8B mov [esp+0x38], ecx
    c.ecx = c.eax + 0x10u;  // 00060F8F lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 00060F92 mov edx, ecx
    c.edi = R32(c.edx);  // 00060F94 mov edi, [edx]
    W32(c.esp + 0x20u, c.edi);  // 00060F96 mov [esp+0x20], edi
    c.edi = R32(c.edx + 0x4u);  // 00060F9A mov edi, [edx+0x04]
    W32(c.esp + 0x24u, c.edi);  // 00060F9D mov [esp+0x24], edi
    c.edi = R32(c.edx + 0x8u);  // 00060FA1 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00060FA4 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 00060FA7 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edx);  // 00060FAB mov [esp+0x2C], edx
    c.edx = c.eax + 0x20u;  // 00060FAF lea edx, [eax+0x20]
    c.edi = c.edx;  // 00060FB2 mov edi, edx
    c.ebx = R32(c.edi);  // 00060FB4 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 00060FB6 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060FBA mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 00060FBD mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060FC1 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060FC4 mov edi, [edi+0x0C]
    c.xmm[0] = M128(c.esp + 0x10u);  // 00060FC7 movaps xmm0, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 00060FCC mov [esp+0x5C], edi
    W32(c.esp + 0x58u, c.ebx);  // 00060FD0 mov [esp+0x58], ebx
    c.xmm[3] = M128(c.esp + 0x20u);  // 00060FD4 movaps xmm3, [esp+0x20]
    c.edi = c.eax;  // 00060FD9 mov edi, eax
    c.ebx = R32(c.edi);  // 00060FDB mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 00060FDD mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00060FE1 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 00060FE4 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00060FE8 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00060FEB mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00060FEE mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebx);  // 00060FF2 mov [esp+0x18], ebx
    c.xmm[1] = c.xmm[0];  // 00060FF6 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00060FF9 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00060FFD movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 00061000 movaps xmm1, [esp+0x30]
    MulPs(c.xmm[1], c.xmm[2]);  // 00061005 mulps xmm1, xmm2
    c.edi = c.ecx;  // 00061008 mov edi, ecx
    c.ebx = R32(c.edi);  // 0006100A mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 0006100C mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00061010 mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00061013 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00061017 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0006101A mov edi, [edi+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0006101D mov [esp+0x3C], edi
    W32(c.esp + 0x38u, c.ebx);  // 00061021 mov [esp+0x38], ebx
    c.xmm[2] = c.xmm[0];  // 00061025 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00061028 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 0006102C mulps xmm3, xmm2
    c.edi = c.edx;  // 0006102F mov edi, edx
    c.ebx = R32(c.edi);  // 00061031 mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 00061033 mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00061037 mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 0006103A mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006103E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00061041 mov edi, [edi+0x0C]
    AddPs(c.xmm[1], c.xmm[3]);  // 00061044 addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x30u);  // 00061047 movaps xmm3, [esp+0x30]
    c.xmm[2] = c.xmm[0];  // 0006104C movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0006104F shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x50u);  // 00061053 movaps xmm0, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[2]);  // 00061058 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 0006105B addps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x70u);  // 0006105E movaps xmm0, [esp+0x70]
    W32(c.esp + 0x2Cu, c.edi);  // 00061063 mov [esp+0x2C], edi
    M128(c.esp + 0x40u) = c.xmm[1];  // 00061067 movaps [esp+0x40], xmm1
    W32(c.esp + 0x28u, c.ebx);  // 0006106C mov [esp+0x28], ebx
    c.xmm[1] = c.xmm[0];  // 00061070 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00061073 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00061077 movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 0006107A movaps xmm1, [esp+0x10]
    c.edi = c.eax;  // 0006107F mov edi, eax
    c.ebx = R32(c.edi);  // 00061081 mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 00061083 mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00061087 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0006108A mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006108E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00061091 mov edi, [edi+0x0C]
    MulPs(c.xmm[1], c.xmm[2]);  // 00061094 mulps xmm1, xmm2
    W32(c.esp + 0x1Cu, c.edi);  // 00061097 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebx);  // 0006109B mov [esp+0x18], ebx
    c.xmm[2] = c.xmm[0];  // 0006109F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000610A2 shufps xmm2, xmm0, 0x55
    c.edi = c.ecx;  // 000610A6 mov edi, ecx
    c.ebx = R32(c.edi);  // 000610A8 mov ebx, [edi]
    MulPs(c.xmm[3], c.xmm[2]);  // 000610AA mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000610AD movaps xmm2, xmm0
    W32(c.esp + 0x30u, c.ebx);  // 000610B0 mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000610B4 mov ebx, [edi+0x04]
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000610B7 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x20u);  // 000610BB movaps xmm0, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 000610C0 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000610C4 mov ebx, [edi+0x08]
    AddPs(c.xmm[1], c.xmm[3]);  // 000610C7 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000610CA mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 000610CD addps xmm1, xmm0
    M128(c.esp + 0x70u) = c.xmm[1];  // 000610D0 movaps [esp+0x70], xmm1
    W32(c.esp + 0x38u, c.ebx);  // 000610D5 mov [esp+0x38], ebx
    c.edi = R32(c.edi + 0xCu);  // 000610D9 mov edi, [edi+0x0C]
    c.xmm[0] = M128(c.esp + 0x80u);  // 000610DC movaps xmm0, [esp+0x80]
    W32(c.esp + 0x3Cu, c.edi);  // 000610E4 mov [esp+0x3C], edi
    c.xmm[3] = M128(c.esp + 0x30u);  // 000610E8 movaps xmm3, [esp+0x30]
    c.edi = c.edx;  // 000610ED mov edi, edx
    c.ebx = R32(c.edi);  // 000610EF mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 000610F1 mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000610F5 mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 000610F8 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000610FC mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000610FF mov edi, [edi+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 00061102 mov [esp+0x2C], edi
    c.xmm[1] = c.xmm[0];  // 00061106 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00061109 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 0006110D movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 00061110 movaps xmm1, [esp+0x10]
    MulPs(c.xmm[1], c.xmm[2]);  // 00061115 mulps xmm1, xmm2
    c.edi = c.eax;  // 00061118 mov edi, eax
    W32(c.esp + 0x28u, c.ebx);  // 0006111A mov [esp+0x28], ebx
    c.ebx = R32(c.edi);  // 0006111E mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 00061120 mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00061124 mov ebx, [edi+0x04]
    c.xmm[2] = c.xmm[0];  // 00061127 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0006112A shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 0006112E mulps xmm3, xmm2
    W32(c.esp + 0x14u, c.ebx);  // 00061131 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00061135 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00061138 mov edi, [edi+0x0C]
    c.xmm[2] = c.xmm[0];  // 0006113B movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0006113E shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x20u);  // 00061142 movaps xmm0, [esp+0x20]
    W32(c.esp + 0x1Cu, c.edi);  // 00061147 mov [esp+0x1C], edi
    c.edi = R32(c.ecx);  // 0006114B mov edi, [ecx]
    W32(c.esp + 0x20u, c.edi);  // 0006114D mov [esp+0x20], edi
    c.edi = R32(c.ecx + 0x4u);  // 00061151 mov edi, [ecx+0x04]
    W32(c.esp + 0x24u, c.edi);  // 00061154 mov [esp+0x24], edi
    c.edi = R32(c.ecx + 0x8u);  // 00061158 mov edi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006115B mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0006115E mov [esp+0x2C], ecx
    c.ecx = R32(c.edx);  // 00061162 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 00061164 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00061168 mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0006116B mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0006116F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00061172 mov edx, [edx+0x0C]
    MulPs(c.xmm[0], c.xmm[2]);  // 00061175 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 00061178 addps xmm1, xmm3
    AddPs(c.xmm[1], c.xmm[0]);  // 0006117B addps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0xA0u);  // 0006117E movaps xmm0, [esp+0xA0]
    c.eax = c.eax + 0x30u;  // 00061186 add eax, 0x30
    W32(c.esp + 0x58u, c.ecx);  // 00061189 mov [esp+0x58], ecx
    c.ecx = R32(c.eax);  // 0006118D mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 0006118F mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x4u);  // 00061193 mov edx, [eax+0x04]
    M128(c.esp + 0x80u) = c.xmm[1];  // 00061196 movaps [esp+0x80], xmm1
    W32(c.esp + 0x30u, c.ecx);  // 0006119E mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000611A2 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000611A5 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000611A9 mov edx, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000611AC movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000611AF shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x18u, c.ebx);  // 000611B3 mov [esp+0x18], ebx
    c.xmm[2] = M128(c.esp + 0x10u);  // 000611B7 movaps xmm2, [esp+0x10]
    MulPs(c.xmm[2], c.xmm[1]);  // 000611BC mulps xmm2, xmm1
    W32(c.esp + 0x38u, c.ecx);  // 000611BF mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000611C3 mov [esp+0x3C], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000611C7 movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[2]);  // 000611CC addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000611CF movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000611D2 shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x28u, c.edi);  // 000611D6 mov [esp+0x28], edi
    c.xmm[3] = M128(c.esp + 0x20u);  // 000611DA movaps xmm3, [esp+0x20]
    MulPs(c.xmm[3], c.xmm[2]);  // 000611DF mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000611E2 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000611E5 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x50u);  // 000611E9 movaps xmm0, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[3]);  // 000611EE addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000611F1 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 000611F4 addps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 000611F7 movaps [esp+0x10], xmm1
    c.eax = c.esi;  // 000611FC mov eax, esi
    c.ecx = R32(c.esp + 0x40u);  // 000611FE mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00061202 mov edx, [esp+0x44]
    W32(c.eax, c.ecx);  // 00061206 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00061208 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0006120C mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 0006120F mov edx, [esp+0x4C]
    W32(c.eax + 0x8u, c.ecx);  // 00061213 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x70u);  // 00061216 mov ecx, [esp+0x70]
    W32(c.eax + 0xCu, c.edx);  // 0006121A mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x74u);  // 0006121D mov edx, [esp+0x74]
    c.eax = c.esi + 0x10u;  // 00061221 lea eax, [esi+0x10]
    W32(c.eax, c.ecx);  // 00061224 mov [eax], ecx
    c.ecx = R32(c.esp + 0x78u);  // 00061226 mov ecx, [esp+0x78]
    W32(c.eax + 0x4u, c.edx);  // 0006122A mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 0006122D mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.ecx);  // 00061231 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x80u);  // 00061234 mov ecx, [esp+0x80]
    W32(c.eax + 0xCu, c.edx);  // 0006123B mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x84u);  // 0006123E mov edx, [esp+0x84]
    c.eax = c.esi + 0x20u;  // 00061245 lea eax, [esi+0x20]
    W32(c.eax, c.ecx);  // 00061248 mov [eax], ecx
    c.ecx = R32(c.esp + 0x88u);  // 0006124A mov ecx, [esp+0x88]
    W32(c.eax + 0x4u, c.edx);  // 00061251 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8Cu);  // 00061254 mov edx, [esp+0x8C]
    W32(c.eax + 0x8u, c.ecx);  // 0006125B mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0006125E mov ecx, [esp+0x14]
    W32(c.eax + 0xCu, c.edx);  // 00061262 mov [eax+0x0C], edx
    c.eax = R32(c.esp + 0x10u);  // 00061265 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 00061269 mov edx, [esp+0x18]
    c.esi = c.esi + 0x30u;  // 0006126D add esi, 0x30
    W32(c.esi, c.eax);  // 00061270 mov [esi], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00061272 mov eax, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 00061276 mov [esi+0x04], ecx
    c.ecx = c.esp + 0x170u;  // 00061279 lea ecx, [esp+0x170]
    W32(c.esi + 0x8u, c.edx);  // 00061280 mov [esi+0x08], edx
    Push(c, c.ecx);  // 00061283 push ecx
    W32(c.esi + 0xCu, c.eax);  // 00061284 mov [esi+0x0C], eax
    CallAt(c, 0x0005F310, 0x0006128C);  // 00061287 call 0x0005F310
    c.edi = R32(0x90259Cu);  // 0006128C mov edi, [0x0090259C]
    c.edi = c.edi + 0x1D0u;  // 00061292 add edi, 0x1D0
    c.ecx = 0x10u;  // 00061298 mov ecx, 0x10
    c.esi = c.eax;  // 0006129D mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0006129F rep movsd
    c.edi = c.esp + 0x114u;  // 000612A1 lea edi, [esp+0x114]
    c.ebx = 0x270u;  // 000612A8 mov ebx, 0x270
    c.edx = c.edi;  // 000612AD mov edx, edi
    c.esp = c.esp + 0x4u;  // 000612AF add esp, 0x04
    c.ebx = c.ebx - c.edx;  // 000612B2 sub ebx, edx
    W32(c.esp + 0xB4u, 0x6u);  // 000612B4 mov dword ptr [esp+0xB4], 0x06
loc_000612C0:
    c.esi = R32(0x90259Cu);  // 000612C0 mov esi, [0x0090259C]
    Push(c, 0x1B920u);  // 000612C6 push 0x1B920
    Push(c, 0x4u);  // 000612CB push 0x04
    Push(c, 0x10u);  // 000612CD push 0x10
    c.eax = c.esp + 0x1BCu;  // 000612CF lea eax, [esp+0x1BC]
    Push(c, c.eax);  // 000612D6 push eax
    c.esi = c.esi + 0xD0u;  // 000612D7 add esi, 0xD0
    CallAt(c, 0x00011240, 0x000612E2);  // 000612DD call 0x00011240
    c.ecx = c.esi + 0x10u;  // 000612E2 lea ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 000612E5 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000612E7 mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.edx);  // 000612EA mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 000612EE mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 000612F1 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 000612F5 mov eax, [ecx+0x0C]
    c.xmm[3] = M128(0x7BC4A0u);  // 000612F8 movaps xmm3, [0x007BC4A0]
    W32(c.esp + 0x38u, c.edx);  // 000612FF mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 00061303 mov [esp+0x3C], eax
    c.ecx = c.esi + 0x20u;  // 00061307 lea ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 0006130A mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0006130C mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0006130F mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 00061313 mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 00061316 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 0006131A mov eax, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0006131D mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00061321 mov [esp+0x2C], eax
    c.ecx = c.esi + 0x30u;  // 00061325 lea ecx, [esi+0x30]
    c.edx = R32(c.ecx);  // 00061328 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0006132A mov eax, [ecx+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0006132D mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x8u);  // 00061331 mov edx, [ecx+0x08]
    W32(c.esp + 0x54u, c.eax);  // 00061334 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xCu);  // 00061338 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esi);  // 0006133B mov ecx, [esi]
    W32(c.esp + 0x58u, c.edx);  // 0006133D mov [esp+0x58], edx
    c.edx = R32(c.esi + 0x4u);  // 00061341 mov edx, [esi+0x04]
    W32(c.esp + 0x5Cu, c.eax);  // 00061344 mov [esp+0x5C], eax
    c.eax = R32(c.esi + 0x8u);  // 00061348 mov eax, [esi+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 0006134B mov [esp+0x10], ecx
    c.ecx = R32(c.esi + 0xCu);  // 0006134F mov ecx, [esi+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00061352 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 00061356 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0006135A mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 0006135E movaps xmm0, [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 00061363 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[3], 0x0Au);  // 00061366 shufps xmm1, xmm3, 0x0A
    ShufPs(c.xmm[0], c.xmm[1], 0x84u);  // 0006136A shufps xmm0, xmm1, 0x84
    c.xmm[1] = c.xmm[0];  // 0006136E movaps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 00061371 movaps xmm0, [esp+0x30]
    c.xmm[2] = c.xmm[0];  // 00061376 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[3], 0x0Au);  // 00061379 shufps xmm2, xmm3, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0006137D shufps xmm0, xmm2, 0x84
    c.xmm[2] = c.xmm[0];  // 00061381 movaps xmm2, xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 00061384 movaps xmm0, [esp+0x20]
    c.xmm[4] = c.xmm[0];  // 00061389 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[3], 0x0Au);  // 0006138C shufps xmm4, xmm3, 0x0A
    ShufPs(c.xmm[0], c.xmm[4], 0x84u);  // 00061390 shufps xmm0, xmm4, 0x84
    c.xmm[4] = M128(0x7BC4B0u);  // 00061394 movaps xmm4, [0x007BC4B0]
    c.edx = c.edi;  // 0006139B mov edx, edi
    c.eax = R32(c.edx);  // 0006139D mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006139F mov ecx, [edx+0x04]
    c.xmm[3] = c.xmm[0];  // 000613A2 movaps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x50u);  // 000613A5 movaps xmm0, [esp+0x50]
    W32(c.esp + 0x70u, c.eax);  // 000613AA mov [esp+0x70], eax
    c.eax = R32(c.edx + 0x8u);  // 000613AE mov eax, [edx+0x08]
    c.xmm[5] = c.xmm[0];  // 000613B1 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[4], 0x0Au);  // 000613B4 shufps xmm5, xmm4, 0x0A
    ShufPs(c.xmm[0], c.xmm[5], 0x84u);  // 000613B8 shufps xmm0, xmm5, 0x84
    W32(c.esp + 0x74u, c.ecx);  // 000613BC mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000613C0 mov ecx, [edx+0x0C]
    c.xmm[4] = c.xmm[0];  // 000613C3 movaps xmm4, xmm0
    W32(c.esp + 0x78u, c.eax);  // 000613C6 mov [esp+0x78], eax
    W32(c.esp + 0x7Cu, c.ecx);  // 000613CA mov [esp+0x7C], ecx
    c.xmm[0] = M128(c.esp + 0x70u);  // 000613CE movaps xmm0, [esp+0x70]
    c.xmm[5] = c.xmm[0];  // 000613D3 movaps xmm5, xmm0
    M128(c.esp + 0x1B0u) = c.xmm[1];  // 000613D6 movaps [esp+0x1B0], xmm1
    M128(c.esp + 0x1C0u) = c.xmm[2];  // 000613DE movaps [esp+0x1C0], xmm2
    M128(c.esp + 0x1D0u) = c.xmm[3];  // 000613E6 movaps [esp+0x1D0], xmm3
    M128(c.esp + 0x1E0u) = c.xmm[4];  // 000613EE movaps [esp+0x1E0], xmm4
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000613F6 shufps xmm5, xmm0, 0x00
    c.eax = R32(0x90259Cu);  // 000613FA mov eax, [0x0090259C]
    MulPs(c.xmm[1], c.xmm[5]);  // 000613FF mulps xmm1, xmm5
    c.xmm[5] = c.xmm[0];  // 00061402 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 00061405 shufps xmm5, xmm0, 0x55
    MulPs(c.xmm[2], c.xmm[5]);  // 00061409 mulps xmm2, xmm5
    AddPs(c.xmm[1], c.xmm[2]);  // 0006140C addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0006140F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00061412 shufps xmm2, xmm0, 0xAA
    MulPs(c.xmm[3], c.xmm[2]);  // 00061416 mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 00061419 addps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 0006141C movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[4]);  // 0006141F mulps xmm0, xmm4
    c.xmm[2] = c.xmm[0];  // 00061422 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00061425 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 00061429 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 0006142C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00061430 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00061434 addss xmm0, xmm2
    c.xmm[2] = M128(c.edi);  // 00061438 movaps xmm2, [edi]
    c.xmm[3] = c.xmm[2];  // 0006143B movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xFFu);  // 0006143E shufps xmm3, xmm2, 0xFF
    c.xmm[2] = c.xmm[1];  // 00061442 movaps xmm2, xmm1
    AddPs(c.xmm[0], c.xmm[3]);  // 00061445 addps xmm0, xmm3
    c.edx = c.ebx + c.edi * 1;  // 00061448 lea edx, [ebx+edi*1]
    ShufPs(c.xmm[2], c.xmm[0], 0x0Au);  // 0006144B shufps xmm2, xmm0, 0x0A
    ShufPs(c.xmm[1], c.xmm[2], 0x84u);  // 0006144F shufps xmm1, xmm2, 0x84
    M128(c.edx + c.eax) = c.xmm[1];  // 00061453 movaps [edx+eax*1], xmm1
    c.eax = R32(c.esp + 0xB4u);  // 00061457 mov eax, [esp+0xB4]
    c.edi = c.edi + 0x10u;  // 0006145E add edi, 0x10
    c.eax = c.eax - 1u;  // 00061461 dec eax
    ua = c.eax;
    W32(c.esp + 0xB4u, c.eax);  // 00061462 mov [esp+0xB4], eax
    if (ua != 0) goto loc_000612C0;  // 00061469 jnz 0x000612C0
    c.eax = R32(0x90259Cu);  // 0006146F mov eax, [0x0090259C]
    c.ecx = c.eax + 0x100u;  // 00061474 lea ecx, [eax+0x100]
    c.edx = R32(c.ecx);  // 0006147A mov edx, [ecx]
    c.eax = c.eax + 0x250u;  // 0006147C add eax, 0x250
    W32(c.eax, c.edx);  // 00061481 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00061483 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00061486 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 00061489 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0006148C mov [eax+0x08], edx
    c.ecx = R32(c.ecx + 0xCu);  // 0006148F mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 00061492 mov [eax+0x0C], ecx
    c.ecx = R32(0x90259Cu);  // 00061495 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0xF0u);  // 0006149B mov edx, [ecx+0xF0]
    c.eax = c.ecx + 0xF0u;  // 000614A1 lea eax, [ecx+0xF0]
    c.ecx = c.ecx + 0x260u;  // 000614A7 add ecx, 0x260
    W32(c.ecx, c.edx);  // 000614AD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000614AF mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000614B2 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000614B5 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000614B8 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000614BB mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 000614BE mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x170u;  // 000614C1 lea ecx, [esp+0x170]
    Push(c, c.ecx);  // 000614C8 push ecx
    CallAt(c, 0x0005F010, 0x000614CE);  // 000614C9 call 0x0005F010
    c.edx = R32(0x90259Cu);  // 000614CE mov edx, [0x0090259C]
    c.ecx = c.edx + 0x90u;  // 000614D4 lea ecx, [edx+0x90]
    c.edx = c.edx + 0x210u;  // 000614DA add edx, 0x210
    W32(c.esp + 0x70u, c.edx);  // 000614E0 mov [esp+0x70], edx
    c.edx = c.eax;  // 000614E4 mov edx, eax
    c.esi = R32(c.edx);  // 000614E6 mov esi, [edx]
    W32(c.esp + 0x14u, c.esi);  // 000614E8 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x4u);  // 000614EC mov esi, [edx+0x04]
    W32(c.esp + 0x18u, c.esi);  // 000614EF mov [esp+0x18], esi
    c.esi = R32(c.edx + 0x8u);  // 000614F3 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000614F6 mov edx, [edx+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 000614F9 mov [esp+0x20], edx
    c.edx = c.eax + 0x10u;  // 000614FD lea edx, [eax+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 00061500 mov [esp+0x1C], esi
    c.esi = R32(c.edx);  // 00061504 mov esi, [edx]
    W32(c.esp + 0x84u, c.esi);  // 00061506 mov [esp+0x84], esi
    c.esi = R32(c.edx + 0x4u);  // 0006150D mov esi, [edx+0x04]
    W32(c.esp + 0x88u, c.esi);  // 00061510 mov [esp+0x88], esi
    c.esi = R32(c.edx + 0x8u);  // 00061517 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006151A mov edx, [edx+0x0C]
    W32(c.esp + 0x90u, c.edx);  // 0006151D mov [esp+0x90], edx
    c.edx = c.eax + 0x20u;  // 00061524 lea edx, [eax+0x20]
    W32(c.esp + 0x8Cu, c.esi);  // 00061527 mov [esp+0x8C], esi
    c.esi = R32(c.edx);  // 0006152E mov esi, [edx]
    W32(c.esp + 0xA4u, c.esi);  // 00061530 mov [esp+0xA4], esi
    c.esi = R32(c.edx + 0x4u);  // 00061537 mov esi, [edx+0x04]
    W32(c.esp + 0xA8u, c.esi);  // 0006153A mov [esp+0xA8], esi
    c.esi = R32(c.edx + 0x8u);  // 00061541 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00061544 mov edx, [edx+0x0C]
    W32(c.esp + 0xB0u, c.edx);  // 00061547 mov [esp+0xB0], edx
    c.esp = c.esp + 0x4u;  // 0006154E add esp, 0x04
    c.eax = c.eax + 0x30u;  // 00061551 add eax, 0x30
    c.edx = R32(c.eax);  // 00061554 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00061556 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 0006155A mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0006155D mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 00061561 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00061564 mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00061567 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0006156B mov [esp+0x4C], eax
    c.edx = c.ecx;  // 0006156F mov edx, ecx
    c.eax = R32(c.edx);  // 00061571 mov eax, [edx]
    W32(c.esp + 0x30u, c.eax);  // 00061573 mov [esp+0x30], eax
    c.eax = R32(c.edx + 0x4u);  // 00061577 mov eax, [edx+0x04]
    W32(c.esp + 0x34u, c.eax);  // 0006157A mov [esp+0x34], eax
    c.eax = R32(c.edx + 0x8u);  // 0006157E mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00061581 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.eax);  // 00061584 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.edx);  // 00061588 mov [esp+0x3C], edx
    c.eax = c.ecx + 0x10u;  // 0006158C lea eax, [ecx+0x10]
    W32(c.esp + 0xA8u, c.esi);  // 0006158F mov [esp+0xA8], esi
    c.edx = c.eax;  // 00061596 mov edx, eax
    c.esi = R32(c.edx);  // 00061598 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 0006159A mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 0006159E mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 000615A1 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 000615A5 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000615A8 mov edx, [edx+0x0C]
    c.xmm[0] = M128(c.esp + 0x10u);  // 000615AB movaps xmm0, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 000615B0 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.edx);  // 000615B4 mov [esp+0x2C], edx
    c.edx = c.ecx + 0x20u;  // 000615B8 lea edx, [ecx+0x20]
    c.esi = c.edx;  // 000615BB mov esi, edx
    c.edi = R32(c.esi);  // 000615BD mov edi, [esi]
    W32(c.esp + 0x50u, c.edi);  // 000615BF mov [esp+0x50], edi
    c.edi = R32(c.esi + 0x4u);  // 000615C3 mov edi, [esi+0x04]
    W32(c.esp + 0x54u, c.edi);  // 000615C6 mov [esp+0x54], edi
    c.edi = R32(c.esi + 0x8u);  // 000615CA mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000615CD mov esi, [esi+0x0C]
    W32(c.esp + 0x58u, c.edi);  // 000615D0 mov [esp+0x58], edi
    W32(c.esp + 0x5Cu, c.esi);  // 000615D4 mov [esp+0x5C], esi
    c.esi = c.ecx + 0x30u;  // 000615D8 lea esi, [ecx+0x30]
    c.edi = c.esi;  // 000615DB mov edi, esi
    c.ebx = R32(c.edi);  // 000615DD mov ebx, [edi]
    W32(c.esp + 0x70u, c.ebx);  // 000615DF mov [esp+0x70], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000615E3 mov ebx, [edi+0x04]
    W32(c.esp + 0x74u, c.ebx);  // 000615E6 mov [esp+0x74], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000615EA mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000615ED mov edi, [edi+0x0C]
    W32(c.esp + 0x7Cu, c.edi);  // 000615F0 mov [esp+0x7C], edi
    W32(c.esp + 0x78u, c.ebx);  // 000615F4 mov [esp+0x78], ebx
    c.xmm[3] = M128(c.esp + 0x20u);  // 000615F8 movaps xmm3, [esp+0x20]
    c.edi = c.ecx;  // 000615FD mov edi, ecx
    c.ebx = R32(c.edi);  // 000615FF mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 00061601 mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00061605 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 00061608 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006160C mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0006160F mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00061612 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebx);  // 00061616 mov [esp+0x18], ebx
    c.xmm[1] = c.xmm[0];  // 0006161A movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0006161D shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00061621 movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 00061624 movaps xmm1, [esp+0x30]
    c.edi = c.eax;  // 00061629 mov edi, eax
    c.ebx = R32(c.edi);  // 0006162B mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 0006162D mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 00061631 mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00061634 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00061638 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0006163B mov edi, [edi+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0006163E mov [esp+0x3C], edi
    W32(c.esp + 0x38u, c.ebx);  // 00061642 mov [esp+0x38], ebx
    c.edi = c.edx;  // 00061646 mov edi, edx
    c.ebx = R32(c.edi);  // 00061648 mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 0006164A mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006164E mov ebx, [edi+0x04]
    MulPs(c.xmm[1], c.xmm[2]);  // 00061651 mulps xmm1, xmm2
    W32(c.esp + 0x24u, c.ebx);  // 00061654 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00061658 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0006165B mov edi, [edi+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 0006165E mov [esp+0x2C], edi
    c.xmm[2] = c.xmm[0];  // 00061662 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00061665 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 00061669 mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 0006166C addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x50u);  // 0006166F movaps xmm3, [esp+0x50]
    W32(c.esp + 0x28u, c.ebx);  // 00061674 mov [esp+0x28], ebx
    c.xmm[2] = c.xmm[0];  // 00061678 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0006167B shufps xmm2, xmm0, 0xAA
    c.edi = c.esi;  // 0006167F mov edi, esi
    c.ebx = R32(c.edi);  // 00061681 mov ebx, [edi]
    MulPs(c.xmm[3], c.xmm[2]);  // 00061683 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00061686 movaps xmm2, xmm0
    W32(c.esp + 0x50u, c.ebx);  // 00061689 mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006168D mov ebx, [edi+0x04]
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00061690 shufps xmm2, xmm0, 0xFF
    c.xmm[0] = M128(c.esp + 0x70u);  // 00061694 movaps xmm0, [esp+0x70]
    W32(c.esp + 0x54u, c.ebx);  // 00061699 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006169D mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000616A0 mov edi, [edi+0x0C]
    AddPs(c.xmm[1], c.xmm[3]);  // 000616A3 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000616A6 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 000616A9 addps xmm1, xmm0
    M128(c.esp + 0x70u) = c.xmm[1];  // 000616AC movaps [esp+0x70], xmm1
    W32(c.esp + 0x58u, c.ebx);  // 000616B1 mov [esp+0x58], ebx
    c.xmm[0] = M128(c.esp + 0x80u);  // 000616B5 movaps xmm0, [esp+0x80]
    W32(c.esp + 0x5Cu, c.edi);  // 000616BD mov [esp+0x5C], edi
    c.xmm[3] = M128(c.esp + 0x30u);  // 000616C1 movaps xmm3, [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 000616C6 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000616C9 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 000616CD movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 000616D0 movaps xmm1, [esp+0x10]
    c.edi = c.ecx;  // 000616D5 mov edi, ecx
    c.ebx = R32(c.edi);  // 000616D7 mov ebx, [edi]
    W32(c.esp + 0x10u, c.ebx);  // 000616D9 mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000616DD mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 000616E0 mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000616E4 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000616E7 mov edi, [edi+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 000616EA mov [esp+0x1C], edi
    MulPs(c.xmm[1], c.xmm[2]);  // 000616EE mulps xmm1, xmm2
    W32(c.esp + 0x18u, c.ebx);  // 000616F1 mov [esp+0x18], ebx
    c.edi = c.eax;  // 000616F5 mov edi, eax
    c.ebx = R32(c.edi);  // 000616F7 mov ebx, [edi]
    W32(c.esp + 0x30u, c.ebx);  // 000616F9 mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000616FD mov ebx, [edi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 00061700 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 00061704 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00061707 mov edi, [edi+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0006170A mov [esp+0x3C], edi
    c.xmm[2] = c.xmm[0];  // 0006170E movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00061711 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 00061715 mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 00061718 addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 0006171B movaps xmm3, [esp+0x20]
    W32(c.esp + 0x38u, c.ebx);  // 00061720 mov [esp+0x38], ebx
    c.xmm[2] = c.xmm[0];  // 00061724 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00061727 shufps xmm2, xmm0, 0xAA
    MulPs(c.xmm[3], c.xmm[2]);  // 0006172B mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 0006172E addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x30u);  // 00061731 movaps xmm3, [esp+0x30]
    c.edi = c.edx;  // 00061736 mov edi, edx
    c.ebx = R32(c.edi);  // 00061738 mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 0006173A mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006173E mov ebx, [edi+0x04]
    c.xmm[2] = c.xmm[0];  // 00061741 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00061744 shufps xmm2, xmm0, 0xFF
    c.xmm[0] = M128(c.esp + 0x50u);  // 00061748 movaps xmm0, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[2]);  // 0006174D mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 00061750 addps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0xA0u);  // 00061753 movaps xmm0, [esp+0xA0]
    W32(c.esp + 0x24u, c.ebx);  // 0006175B mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 0006175F mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 00061762 mov edi, [edi+0x0C]
    M128(c.esp + 0x80u) = c.xmm[1];  // 00061765 movaps [esp+0x80], xmm1
    W32(c.esp + 0x2Cu, c.edi);  // 0006176D mov [esp+0x2C], edi
    W32(c.esp + 0x28u, c.ebx);  // 00061771 mov [esp+0x28], ebx
    c.xmm[1] = c.xmm[0];  // 00061775 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00061778 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 0006177C movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 0006177F movaps xmm1, [esp+0x10]
    MulPs(c.xmm[1], c.xmm[2]);  // 00061784 mulps xmm1, xmm2
    c.edi = c.esi;  // 00061787 mov edi, esi
    c.ebx = R32(c.edi);  // 00061789 mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 0006178B mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 0006178F mov ebx, [edi+0x04]
    c.xmm[2] = c.xmm[0];  // 00061792 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00061795 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 00061799 mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 0006179C addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 0006179F movaps xmm3, [esp+0x20]
    W32(c.esp + 0x54u, c.ebx);  // 000617A4 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000617A8 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000617AB mov edi, [edi+0x0C]
    c.xmm[2] = c.xmm[0];  // 000617AE movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000617B1 shufps xmm2, xmm0, 0xAA
    MulPs(c.xmm[3], c.xmm[2]);  // 000617B5 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000617B8 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 000617BB shufps xmm2, xmm0, 0xFF
    W32(c.esp + 0x58u, c.ebx);  // 000617BF mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.edi);  // 000617C3 mov [esp+0x5C], edi
    c.xmm[0] = M128(c.esp + 0x50u);  // 000617C7 movaps xmm0, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[3]);  // 000617CC addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000617CF mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 000617D2 addps xmm1, xmm0
    M128(c.esp + 0xA0u) = c.xmm[1];  // 000617D5 movaps [esp+0xA0], xmm1
    c.edi = R32(c.ecx);  // 000617DD mov edi, [ecx]
    W32(c.esp + 0x10u, c.edi);  // 000617DF mov [esp+0x10], edi
    c.edi = R32(c.ecx + 0x4u);  // 000617E3 mov edi, [ecx+0x04]
    W32(c.esp + 0x14u, c.edi);  // 000617E6 mov [esp+0x14], edi
    c.edi = R32(c.ecx + 0x8u);  // 000617EA mov edi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000617ED mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000617F0 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax);  // 000617F4 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 000617F6 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000617FA mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 000617FD mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00061801 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00061804 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 00061807 mov [esp+0x38], ecx
    c.ecx = R32(c.edx);  // 0006180B mov ecx, [edx]
    c.xmm[0] = M128(c.esp + 0x40u);  // 0006180D movaps xmm0, [esp+0x40]
    W32(c.esp + 0x20u, c.ecx);  // 00061812 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00061816 mov ecx, [edx+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00061819 mov [esp+0x28], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006181D mov ecx, [esi+0x04]
    W32(c.esp + 0x3Cu, c.eax);  // 00061820 mov [esp+0x3C], eax
    c.eax = R32(c.edx + 0x4u);  // 00061824 mov eax, [edx+0x04]
    c.edx = R32(c.edx + 0xCu);  // 00061827 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 0006182A mov [esp+0x2C], edx
    c.edx = R32(c.esi + 0x8u);  // 0006182E mov edx, [esi+0x08]
    W32(c.esp + 0x54u, c.ecx);  // 00061831 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 00061835 mov [esp+0x58], edx
    c.edx = R32(c.esp + 0x70u);  // 00061839 mov edx, [esp+0x70]
    W32(c.esp + 0x24u, c.eax);  // 0006183D mov [esp+0x24], eax
    c.eax = R32(c.esi);  // 00061841 mov eax, [esi]
    c.xmm[3] = M128(c.esp + 0x30u);  // 00061843 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x50u, c.eax);  // 00061848 mov [esp+0x50], eax
    c.eax = R32(c.esi + 0xCu);  // 0006184C mov eax, [esi+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 0006184F mov [esp+0x5C], eax
    c.eax = R32(c.esp + 0x6Cu);  // 00061853 mov eax, [esp+0x6C]
    c.ecx = c.eax;  // 00061857 mov ecx, eax
    W32(c.ecx, c.edx);  // 00061859 mov [ecx], edx
    c.edx = R32(c.esp + 0x74u);  // 0006185B mov edx, [esp+0x74]
    W32(c.ecx + 0x4u, c.edx);  // 0006185F mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x78u);  // 00061862 mov edx, [esp+0x78]
    W32(c.ecx + 0x8u, c.edx);  // 00061866 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x7Cu);  // 00061869 mov edx, [esp+0x7C]
    W32(c.ecx + 0xCu, c.edx);  // 0006186D mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x80u);  // 00061870 mov edx, [esp+0x80]
    c.ecx = c.eax + 0x10u;  // 00061877 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 0006187A mov [ecx], edx
    c.edx = R32(c.esp + 0x84u);  // 0006187C mov edx, [esp+0x84]
    W32(c.ecx + 0x4u, c.edx);  // 00061883 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x88u);  // 00061886 mov edx, [esp+0x88]
    W32(c.ecx + 0x8u, c.edx);  // 0006188D mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x8Cu);  // 00061890 mov edx, [esp+0x8C]
    c.xmm[1] = c.xmm[0];  // 00061897 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0006189A shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 0006189E movaps xmm2, xmm1
    W32(c.ecx + 0xCu, c.edx);  // 000618A1 mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0xA0u);  // 000618A4 mov edx, [esp+0xA0]
    W32(c.esp + 0x18u, c.edi);  // 000618AB mov [esp+0x18], edi
    c.xmm[1] = M128(c.esp + 0x10u);  // 000618AF movaps xmm1, [esp+0x10]
    MulPs(c.xmm[1], c.xmm[2]);  // 000618B4 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000618B7 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000618BA shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 000618BE mulps xmm3, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 000618C1 addps xmm1, xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 000618C4 movaps xmm3, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 000618C9 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000618CC shufps xmm2, xmm0, 0xAA
    c.ecx = c.eax + 0x20u;  // 000618D0 lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 000618D3 mov [ecx], edx
    c.edx = R32(c.esp + 0xA4u);  // 000618D5 mov edx, [esp+0xA4]
    MulPs(c.xmm[3], c.xmm[2]);  // 000618DC mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000618DF movaps xmm2, xmm0
    W32(c.ecx + 0x4u, c.edx);  // 000618E2 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xA8u);  // 000618E5 mov edx, [esp+0xA8]
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 000618EC shufps xmm2, xmm0, 0xFF
    c.xmm[0] = M128(c.esp + 0x50u);  // 000618F0 movaps xmm0, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[3]);  // 000618F5 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 000618F8 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 000618FB addps xmm1, xmm0
    W32(c.ecx + 0x8u, c.edx);  // 000618FE mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xACu);  // 00061901 mov edx, [esp+0xAC]
    M128(c.esp + 0x10u) = c.xmm[1];  // 00061908 movaps [esp+0x10], xmm1
    W32(c.ecx + 0xCu, c.edx);  // 0006190D mov [ecx+0x0C], edx
    c.ecx = R32(c.esp + 0x10u);  // 00061910 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00061914 mov edx, [esp+0x14]
    c.eax = c.eax + 0x30u;  // 00061918 add eax, 0x30
    W32(c.eax, c.ecx);  // 0006191B mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0006191D mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 00061921 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00061924 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 00061928 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0006192B mov [eax+0x0C], edx
    CallAt(c, 0x00073AD0, 0x00061933);  // 0006192E call 0x00073AD0
loc_00061933:
    c.edi = Pop(c);  // 00061933 pop edi
    c.esi = Pop(c);  // 00061934 pop esi
    c.ebx = Pop(c);  // 00061935 pop ebx
    c.esp = c.ebp;  // 00061936 mov esp, ebp
    c.ebp = Pop(c);  // 00061938 pop ebp
    return Ret(c);  // 00061939 ret
}

// nglInit (00064BC0): () the graphics library started: the device, the buffers, the default textures, the shaders and the states
void nglInit(X86Context& c) {
    bool f_64CB7 = false, f_64CD5 = false, f_64D0D = false;
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x24u;  // 00064BC0 sub esp, 0x24
    Push(c, c.ebx);  // 00064BC3 push ebx
    Push(c, c.ebp);  // 00064BC4 push ebp
    Push(c, c.esi);  // 00064BC5 push esi
    Push(c, 0x300u);  // 00064BC6 push 0x300
    Push(c, 0x300u);  // 00064BCB push 0x300
    CallAt(c, 0x001F0A40, 0x00064BD5);  // 00064BD0 call 0x001F0A40
    Push(c, 0x30000u);  // 00064BD5 push 0x30000
    Push(c, 0x20000u);  // 00064BDA push 0x20000
    CallAt(c, 0x001F0A40, 0x00064BE4);  // 00064BDF call 0x001F0A40
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<uint32_t>(ea) = c.mxcsr; }  // 00064BE4 stmxcsr [esp+0x1C]
    c.eax = R32(c.esp + 0x1Cu);  // 00064BE9 mov eax, [esp+0x1C]
    c.eax = c.eax | 0x6000u;  // 00064BED or eax, 0x6000
    c.esp = c.esp + 0x10u;  // 00064BF2 add esp, 0x10
    W32(c.esp + 0xCu, c.eax);  // 00064BF5 mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x86_set_mxcsr(c, kernel::G<uint32_t>(ea)); }  // 00064BF9 ldmxcsr [esp+0x0C]
    c.ebx = 0u;  // 00064BFE xor ebx, ebx
    Push(c, c.ebx);  // 00064C00 push ebx
    CallAt(c, 0x003EBB20, 0x00064C06);  // 00064C01 call 0x003EBB20
    c.ecx = R32(0x8A34D4u);  // 00064C06 mov ecx, [0x008A34D4]
    c.edx = R32(0x8A34D0u);  // 00064C0C mov edx, [0x008A34D0]
    Push(c, c.ecx);  // 00064C12 push ecx
    Push(c, c.edx);  // 00064C13 push edx
    W32(0x902870u, c.eax);  // 00064C14 mov [0x00902870], eax
    CallAt(c, 0x003E9D70, 0x00064C1E);  // 00064C19 call 0x003E9D70
    ua = uint32_t(R8(0x90289Bu)); ub = (c.ebx & 0xFF);
    c.esi = 0x2u;  // 00064C24 mov esi, 0x02
    c.ebp = 0x1u;  // 00064C29 mov ebp, 0x01
    if (ua == ub) {  // 00064C2E jnz 0x00064C73
        c.eax = c.esp + 0x10u;  // 00064C30 lea eax, [esp+0x10]
        Push(c, 0x8u);  // 00064C34 push 0x08
        Push(c, c.eax);  // 00064C36 push eax
        W32(c.esp + 0x18u, 0x4u);  // 00064C37 mov dword ptr [esp+0x18], 0x04
        W32(c.esp + 0x1Cu, 0x3u);  // 00064C3F mov dword ptr [esp+0x1C], 0x03
        W32(c.esp + 0x20u, c.esi);  // 00064C47 mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.ebp);  // 00064C4B mov [esp+0x24], ebp
        W32(c.esp + 0x28u, c.ebx);  // 00064C4F mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x10000u);  // 00064C53 mov dword ptr [esp+0x2C], 0x10000
        W32(c.esp + 0x30u, 0x10001u);  // 00064C5B mov dword ptr [esp+0x30], 0x10001
        W32(c.esp + 0x34u, 0x10002u);  // 00064C63 mov dword ptr [esp+0x34], 0x10002
        CallAt(c, 0x000649E0, 0x00064C70);  // 00064C6B call 0x000649E0
        c.esp = c.esp + 0x8u;  // 00064C70 add esp, 0x08
    }
    Push(c, c.edi);  // 00064C73 push edi
    c.eax = 0u;  // 00064C74 xor eax, eax
    c.edx = R32(0x902894u);  // 00064C76 mov edx, [0x00902894]
    c.ecx = 0x11u;  // 00064C7C mov ecx, 0x11
    c.edi = 0x902750u;  // 00064C81 mov edi, 0x902750
    x86_rep_stos(c, kernel::g_base, 4);  // 00064C86 rep stosd
    SetLow8(c.eax, uint32_t(R8(0x90289Au)));  // 00064C88 mov al, byte ptr [0x0090289A]
    c.ecx = R32(0x902890u);  // 00064C8D mov ecx, [0x00902890]
    f_64CB7 = (c.eax & 0xFF) != 0;  // 00064C93 neg al (the flags 00064CB7 uses)
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00064C93 neg al
    ua = (c.eax & 0xFF);
    W32(0x902750u, c.ecx);  // 00064C95 mov [0x00902750], ecx
    SetLow8(c.ecx, uint32_t(R8(0x902898u)));  // 00064C9B mov cl, byte ptr [0x00902898]
    W32(0x902754u, c.edx);  // 00064CA1 mov [0x00902754], edx
    SetLow8(c.edx, uint32_t(R8(0x902899u)));  // 00064CA7 mov dl, byte ptr [0x00902899]
    Push(c, 0x902874u);  // 00064CAD push 0x902874
    Push(c, 0x902750u);  // 00064CB2 push 0x902750
    c.eax = c.eax - c.eax - ((f_64CB7) ? 1u : 0u);  // 00064CB7 sbb eax, eax
    c.eax = c.eax & 0x100u;  // 00064CB9 and eax, 0x100
    f_64CD5 = (c.ecx & 0xFF) != 0;  // 00064CBE neg cl (the flags 00064CD5 uses)
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00064CBE neg cl
    ua = (c.ecx & 0xFF);
    Push(c, 0x40u);  // 00064CC0 push 0x40
    Push(c, c.ebx);  // 00064CC2 push ebx
    Push(c, c.ebp);  // 00064CC3 push ebp
    Push(c, c.ebx);  // 00064CC4 push ebx
    W32(0x902758u, 0x12u);  // 00064CC5 mov dword ptr [0x00902758], 0x12
    W32(0x90275Cu, c.ebp);  // 00064CCF mov [0x0090275C], ebp
    c.ecx = c.ecx - c.ecx - ((f_64CD5) ? 1u : 0u);  // 00064CD5 sbb ecx, ecx
    c.ecx = c.ecx & 0x20u;  // 00064CD7 and ecx, 0x20
    c.ecx = c.ecx + 0x20u;  // 00064CDA add ecx, 0x20
    c.eax = c.eax | c.ecx;  // 00064CDD or eax, ecx
    f_64D0D = (c.edx & 0xFF) != 0;  // 00064CDF neg dl (the flags 00064D0D uses)
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 00064CDF neg dl
    ua = (c.edx & 0xFF);
    W32(0x902760u, 0x11u);  // 00064CE1 mov dword ptr [0x00902760], 0x11
    W32(0x902764u, c.esi);  // 00064CEB mov [0x00902764], esi
    W32(0x902768u, c.ebx);  // 00064CF1 mov [0x00902768], ebx
    W32(0x90276Cu, c.ebx);  // 00064CF7 mov [0x0090276C], ebx
    W32(0x902774u, 0x2Au);  // 00064CFD mov dword ptr [0x00902774], 0x2A
    W32(0x902770u, c.ebp);  // 00064D07 mov [0x00902770], ebp
    c.edx = c.edx - c.edx - ((f_64D0D) ? 1u : 0u);  // 00064D0D sbb edx, edx
    c.edx = c.edx & 0x10u;  // 00064D0F and edx, 0x10
    c.eax = c.eax | c.edx;  // 00064D12 or eax, edx
    W32(0x902778u, c.eax);  // 00064D14 mov [0x00902778], eax
    W32(0x902780u, 0x80000002u);  // 00064D19 mov dword ptr [0x00902780], 0x80000002
    W32(0x90277Cu, c.ebx);  // 00064D23 mov [0x0090277C], ebx
    CallAt(c, 0x003E9CC0, 0x00064D2E);  // 00064D29 call 0x003E9CC0
    Push(c, 0x8A29B0u);  // 00064D2E push 0x8A29B0
    Push(c, c.ebx);  // 00064D33 push ebx
    CallAt(c, 0x003E5770, 0x00064D39);  // 00064D34 call 0x003E5770
    Push(c, 0x902798u);  // 00064D39 push 0x902798
    CallAt(c, 0x003E5090, 0x00064D43);  // 00064D3E call 0x003E5090
    CallAt(c, 0x00077B50, 0x00064D48);  // 00064D43 call 0x00077B50
    { uint32_t ea = (uint32_t)(0x902890u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00064D48 fild [0x00902890]
    c.eax = R32(0x902890u);  // 00064D4E mov eax, [0x00902890]
    if (int32_t(c.eax) < 0) {  // 00064D55 jnl 0x00064D5D
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00064D57 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x83EC14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00064D5D fmul [0x0083EC14]
    c.ecx = R32(0x902894u);  // 00064D63 mov ecx, [0x00902894]
    ua = c.ecx;
    FstpF(c, 0x9028C4u);  // 00064D6B fstp [0x009028C4]
    { uint32_t ea = (uint32_t)(0x902894u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00064D71 fild [0x00902894]
    if (int32_t(ua) < 0) {  // 00064D77 jnl 0x00064D7F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00064D79 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x83EC10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00064D7F fmul [0x0083EC10]
    FstpF(c, 0x9028C8u);  // 00064D85 fstp [0x009028C8]
    x87_push(c, double(F(0x83EB20u)));  // 00064D8B fld [0x0083EB20]
    x87_push(c, double(F(0x9028C4u)));  // 00064D91 fld [0x009028C4]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00064D97 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00064D99 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00064D9B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00064D9F jp 0x00064DB6
        LoadSS(c, 0, R32(0x9028C8u));  // 00064DA1 movss xmm0, dword ptr [0x009028C8]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 00064DB0 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00064DBD;  // 00064DB4 jnp 0x00064DBD
    }
    W8(0x9028C0u, uint8_t(0x1u));  // 00064DB6 mov byte ptr [0x009028C0], 0x01
loc_00064DBD:
    CallAt(c, 0x0006BAD0, 0x00064DC2);  // 00064DBD call 0x0006BAD0
    CallAt(c, 0x00067880, 0x00064DC7);  // 00064DC2 call 0x00067880
    c.ecx = 0x902F08u;  // 00064DC7 mov ecx, 0x902F08
    CallAt(c, 0x00075ED0, 0x00064DD1);  // 00064DCC call 0x00075ED0
    c.edx = R32(0x3F8320u);  // 00064DD1 mov edx, [0x003F8320]
    c.ecx = 0u;  // 00064DD7 xor ecx, ecx
    c.eax = 0x3F5CA8u;  // 00064DD9 mov eax, 0x3F5CA8
    // 00064DDE mov edi, edi (filler)
loc_00064DE0:
    W32(c.eax - 0x10u, c.ebp);  // 00064DE0 mov [eax-0x10], ebp
    c.edi = c.ebp;  // 00064DE3 mov edi, ebp
    c.edi = c.edi << (c.ecx & 31);  // 00064DE5 shl edi, cl
    W32(c.eax, c.ebp);  // 00064DE7 mov [eax], ebp
    W32(c.eax + 0x14u, c.ebx);  // 00064DE9 mov [eax+0x14], ebx
    W32(c.eax - 0x30u, c.esi);  // 00064DEC mov [eax-0x30], esi
    c.edi = c.edi | 0xC00u;  // 00064DEF or edi, 0xC00
    W32(c.eax - 0x34u, c.esi);  // 00064DF5 mov [eax-0x34], esi
    c.edx = c.edx | c.edi;  // 00064DF8 or edx, edi
    W32(c.eax - 0x2Cu, c.esi);  // 00064DFA mov [eax-0x2C], esi
    c.ecx = c.ecx + 1u;  // 00064DFD inc ecx
    c.eax = c.eax + 0x80u;  // 00064DFE add eax, 0x80
    if (c.ecx < 0x4u) goto loc_00064DE0;  // 00064E06 jb 0x00064DE0
    Push(c, c.ebp);  // 00064E08 push ebp
    W32(0x3F8320u, c.edx);  // 00064E09 mov [0x003F8320], edx
    CallAt(c, 0x00076470, 0x00064E14);  // 00064E0F call 0x00076470
    c.esp = c.esp + 0x4u;  // 00064E14 add esp, 0x04
    CallAt(c, 0x00063A70, 0x00064E1C);  // 00064E17 call 0x00063A70
    CallAt(c, 0x00093BE0, 0x00064E21);  // 00064E1C call 0x00093BE0
    CallAt(c, 0x0006E9C0, 0x00064E26);  // 00064E21 call 0x0006E9C0
    c.edx = R32(0x90275Cu);  // 00064E26 mov edx, [0x0090275C]
    c.esi = 0u;  // 00064E2C xor esi, esi
    c.edx = c.edx + 1u;  // 00064E2E inc edx
    ua = c.edx;
    c.edi = Pop(c);  // 00064E2F pop edi
    if (ua == 0) goto loc_00064E68;  // 00064E30 jz 0x00064E68
loc_00064E32:
    Push(c, 0x6u);  // 00064E32 push 0x06
    Push(c, c.ebx);  // 00064E34 push ebx
    Push(c, c.ebx);  // 00064E35 push ebx
    CallAt(c, 0x0006AAE0, 0x00064E3B);  // 00064E36 call 0x0006AAE0
    Push(c, c.eax);  // 00064E3B push eax
    CallAt(c, 0x00078810, 0x00064E41);  // 00064E3C call 0x00078810
    c.esp = c.esp + 0x10u;  // 00064E41 add esp, 0x10
    Push(c, c.ebx);  // 00064E44 push ebx
    Push(c, 0x3F800000u);  // 00064E45 push 0x3F800000
    Push(c, c.ebx);  // 00064E4A push ebx
    Push(c, 0xF3u);  // 00064E4B push 0xF3
    Push(c, c.ebx);  // 00064E50 push ebx
    Push(c, c.ebx);  // 00064E51 push ebx
    CallAt(c, 0x003EAD90, 0x00064E57);  // 00064E52 call 0x003EAD90
    Push(c, c.ebx);  // 00064E57 push ebx
    CallAt(c, 0x003EABE0, 0x00064E5D);  // 00064E58 call 0x003EABE0
    c.eax = R32(0x90275Cu);  // 00064E5D mov eax, [0x0090275C]
    c.esi = c.esi + 1u;  // 00064E62 inc esi
    c.eax = c.eax + 1u;  // 00064E63 inc eax
    if (c.esi < c.eax) goto loc_00064E32;  // 00064E66 jb 0x00064E32
loc_00064E68:
    Push(c, 0x643E0u);  // 00064E68 push 0x643E0
    CallAt(c, 0x003E6260, 0x00064E72);  // 00064E6D call 0x003E6260
    Push(c, 0x11u);  // 00064E72 push 0x11
    CallAt(c, 0x00078500, 0x00064E79);  // 00064E74 call 0x00078500
    c.esp = c.esp + 0x4u;  // 00064E79 add esp, 0x04
    CallAt(c, 0x003E68F0, 0x00064E81);  // 00064E7C call 0x003E68F0
    Push(c, 0x40u);  // 00064E81 push 0x40
    Push(c, 0x100u);  // 00064E83 push 0x100
    Push(c, 0x100u);  // 00064E88 push 0x100
    Push(c, 0x100u);  // 00064E8D push 0x100
    W32(0x90286Cu, c.eax);  // 00064E92 mov [0x0090286C], eax
    CallAt(c, 0x00072C00, 0x00064E9C);  // 00064E97 call 0x00072C00
    c.esp = c.esp + 0x10u;  // 00064E9C add esp, 0x10
    c.ecx = 0x902938u;  // 00064E9F mov ecx, 0x902938
    CallAt(c, 0x00066ED0, 0x00064EA9);  // 00064EA4 call 0x00066ED0
    CallAt(c, 0x0006DA20, 0x00064EAE);  // 00064EA9 call 0x0006DA20
    c.ecx = 0x902938u;  // 00064EAE mov ecx, 0x902938
    CallAt(c, 0x00066F20, 0x00064EB8);  // 00064EB3 call 0x00066F20
    c.esi = Pop(c);  // 00064EB8 pop esi
    c.ebp = Pop(c);  // 00064EB9 pop ebp
    c.ebx = Pop(c);  // 00064EBA pop ebx
    c.esp = c.esp + 0x24u;  // 00064EBB add esp, 0x24
    return Ret(c);  // 00064EBE ret
}

// nglStretchTexture (000712B0): (the target, the source texture) a texture drawn over a whole target as one quad, the states set for a plain copy
void nglStretchTexture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 000712B0 mov eax, [esp+0x08]
    c.esp = c.esp - 0x60u;  // 000712B4 sub esp, 0x60
    Push(c, c.ebp);  // 000712B7 push ebp
    c.ebp = R32(c.esp + 0x68u);  // 000712B8 mov ebp, [esp+0x68]
    if (c.ebp == c.eax) goto loc_00071563;  // 000712BE jz 0x00071563
    c.ecx = R32(c.eax + 0x10u);  // 000712C4 mov ecx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000712C7 fild [eax+0x10]
    if (int32_t(c.ecx) < 0) {  // 000712CC jnl 0x000712D4
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000712CE fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x14u);  // 000712D4 mov edx, [eax+0x14]
    FstpF(c, c.esp + 0xCu);  // 000712D7 fstp [esp+0x0C]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000712DD fild [eax+0x14]
    if (int32_t(ua) < 0) {  // 000712E0 jnl 0x000712E8
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000712E2 fadd [0x0083EB2C]
    }
    c.eax = R32(c.ebp + 0x4u);  // 000712E8 mov eax, [ebp+0x04]
    FstpF(c, c.esp + 0x10u);  // 000712EB fstp [esp+0x10]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x2u;
    LoadSS(c, 0, R32(0x83EB20u));  // 000712F2 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000712FA movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00071300 movss [esp+0x08], xmm0
    if ((ua & ub) == 0) goto loc_0007135F;  // 00071306 jz 0x0007135F
    c.eax = R32(c.ebp + 0x10u);  // 00071308 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.ebp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007130B fild [ebp+0x10]
    if (int32_t(c.eax) < 0) {  // 00071310 jnl 0x00071318
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071312 fadd [0x0083EB2C]
    }
    c.ecx = R32(c.ebp + 0x14u);  // 00071318 mov ecx, [ebp+0x14]
    FstpF(c, c.esp + 0x4u);  // 0007131B fstp [esp+0x04]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.ebp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071321 fild [ebp+0x14]
    if (int32_t(ua) < 0) {  // 00071324 jnl 0x0007132C
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071326 fadd [0x0083EB2C]
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x28u)));  // 0007132C mov al, byte ptr [ebp+0x28]
    FstpF(c, c.esp + 0x8u);  // 0007132F fstp [esp+0x08]
    if (((c.eax & 0xFF) & 0x4u) == 0) goto loc_0007135F;  // 00071335 jz 0x0007135F
    LoadSS(c, 0, R32(0x8A3510u));  // 00071337 movss xmm0, dword ptr [0x008A3510]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 0007133F mulss xmm0, [esp+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00071345 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x8A3514u));  // 0007134B movss xmm0, dword ptr [0x008A3514]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 00071353 mulss xmm0, [esp+0x08]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00071359 movss [esp+0x08], xmm0
loc_0007135F:
    c.eax = R32(0x902FACu);  // 0007135F mov eax, [0x00902FAC]
    SetLow8(c.edx, uint32_t(R8(0x902F7Cu)));  // 00071364 mov dl, byte ptr [0x00902F7C]
    Push(c, c.esi);  // 0007136A push esi
    c.esi = R32(0x902FA8u);  // 0007136B mov esi, [0x00902FA8]
    Push(c, c.edi);  // 00071371 push edi
    c.edi = 0u;  // 00071372 xor edi, edi
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x70u, uint8_t((c.edx & 0xFF)));  // 00071376 mov byte ptr [esp+0x70], dl
    if (ua != ub) {  // 0007137A jz 0x00071388
        Push(c, c.edi);  // 0007137C push edi
        CallAt(c, 0x003E80F0, 0x00071382);  // 0007137D call 0x003E80F0
        W32(0x902FACu, c.edi);  // 00071382 mov [0x00902FAC], edi
    }
    c.eax = R32(0x902FA8u);  // 00071388 mov eax, [0x00902FA8]
    Push(c, c.ebx);  // 0007138D push ebx
    c.ebx = 0x1010101u;  // 0007138E mov ebx, 0x1010101
    if (c.eax != c.ebx) {  // 00071395 jz 0x000713AF
        c.edx = c.ebx;  // 00071397 mov edx, ebx
        c.ecx = 0x40358u;  // 00071399 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000713A3);  // 0007139E call 0x003E89F0
        W32(0x3F8434u, c.ebx);  // 000713A3 mov [0x003F8434], ebx
        W32(0x902FA8u, c.ebx);  // 000713A9 mov [0x00902FA8], ebx
    }
    if (R32(0x902F80u) != c.edi) {  // 000713B5 jz 0x000713C3
        Push(c, c.edi);  // 000713B7 push edi
        CallAt(c, 0x003E8210, 0x000713BD);  // 000713B8 call 0x003E8210
        W32(0x902F80u, c.edi);  // 000713BD mov [0x00902F80], edi
    }
    if (uint32_t(R8(0x902F7Cu)) != 0x1u) {  // 000713CA jz 0x000713EC
        c.edx = 0x1u;  // 000713CC mov edx, 0x01
        c.ecx = 0x4035Cu;  // 000713D1 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000713DB);  // 000713D6 call 0x003E89F0
        W32(0x3F8428u, 0x1u);  // 000713DB mov dword ptr [0x003F8428], 0x01
        W8(0x902F7Cu, uint8_t(0x1u));  // 000713E5 mov byte ptr [0x00902F7C], 0x01
    }
    c.eax = R32(0x3F8320u);  // 000713EC mov eax, [0x003F8320]
    Push(c, 0x6u);  // 000713F1 push 0x06
    c.eax = c.eax | 0x1u;  // 000713F3 or eax, 0x01
    Push(c, c.edi);  // 000713F6 push edi
    W32(0x3F8320u, c.eax);  // 000713F7 mov [0x003F8320], eax
    c.eax = R32(c.esp + 0x80u);  // 000713FC mov eax, [esp+0x80]
    c.ebx = 0x3u;  // 00071403 mov ebx, 0x03
    Push(c, c.edi);  // 00071408 push edi
    Push(c, c.eax);  // 00071409 push eax
    W32(0x3F5C68u, c.ebx);  // 0007140A mov [0x003F5C68], ebx
    W32(0x3F5C6Cu, c.ebx);  // 00071410 mov [0x003F5C6C], ebx
    CallAt(c, 0x00078810, 0x0007141B);  // 00071416 call 0x00078810
    Push(c, 0x903D08u);  // 0007141B push 0x903D08
    CallAt(c, 0x000760A0, 0x00071425);  // 00071420 call 0x000760A0
    c.xmm[0] = X86Xmm{};  // 00071425 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00071428 movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 0007142E movss xmm3, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00071434 movss xmm2, dword ptr [esp+0x30]
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 0007143A movss xmm4, dword ptr [esp+0x28]
    Push(c, 0x903CA8u);  // 00071440 push 0x903CA8
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00071445 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0007144B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00071451 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00071457 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0007145D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00071463 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00071469 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0007146F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[3].u[0]);  // 00071475 movss [esp+0x58], xmm3
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0007147B movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00071481 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00071487 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0007148D movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00071493 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[4].u[0]);  // 00071499 movss [esp+0x70], xmm4
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0007149F movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 000714A5 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 000714AB movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[3].u[0]);  // 000714B1 movss [esp+0x80], xmm3
    W32(c.esp + 0x84u, c.xmm[4].u[0]);  // 000714BA movss [esp+0x84], xmm4
    CallAt(c, 0x000760C0, 0x000714C8);  // 000714C3 call 0x000760C0
    Push(c, c.ebx);  // 000714C8 push ebx
    Push(c, 0x1u);  // 000714C9 push 0x01
    Push(c, c.ebp);  // 000714CB push ebp
    Push(c, c.edi);  // 000714CC push edi
    CallAt(c, 0x0006A760, 0x000714D2);  // 000714CD call 0x0006A760
    c.esp = c.esp + 0x28u;  // 000714D2 add esp, 0x28
    Push(c, c.edi);  // 000714D5 push edi
    Push(c, c.edi);  // 000714D6 push edi
    Push(c, c.edi);  // 000714D7 push edi
    W32(0x903C88u, c.edi);  // 000714D8 mov [0x00903C88], edi
    W32(0x903C8Cu, c.edi);  // 000714DE mov [0x00903C8C], edi
    W32(0x903C90u, c.edi);  // 000714E4 mov [0x00903C90], edi
    CallAt(c, 0x003E75E0, 0x000714EF);  // 000714EA call 0x003E75E0
    Push(c, 0x14u);  // 000714EF push 0x14
    c.ecx = c.esp + 0x24u;  // 000714F1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 000714F5 push ecx
    Push(c, 0x4u);  // 000714F6 push 0x04
    Push(c, 0x6u);  // 000714F8 push 0x06
    CallAt(c, 0x003E9710, 0x000714FF);  // 000714FA call 0x003E9710
    if (R32(0x902FA8u) != c.esi) {  // 00071505 jz 0x0007151F
        c.edx = c.esi;  // 00071507 mov edx, esi
        c.ecx = 0x40358u;  // 00071509 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x00071513);  // 0007150E call 0x003E89F0
        W32(0x3F8434u, c.esi);  // 00071513 mov [0x003F8434], esi
        W32(0x902FA8u, c.esi);  // 00071519 mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x74u)));  // 0007151F mov bl, byte ptr [esp+0x74]
    if (uint32_t(R8(0x902F7Cu)) != (c.ebx & 0xFF)) {  // 00071529 jz 0x00071546
        c.esi = (c.ebx & 0xFF);  // 0007152B movzx esi, bl
        c.edx = c.esi;  // 0007152E mov edx, esi
        c.ecx = 0x4035Cu;  // 00071530 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x0007153A);  // 00071535 call 0x003E89F0
        W32(0x3F8428u, c.esi);  // 0007153A mov [0x003F8428], esi
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 00071540 mov byte ptr [0x00902F7C], bl
    }
    c.eax = R32(0x902F80u);  // 00071546 mov eax, [0x00902F80]
    c.esi = 0x1u;  // 0007154B mov esi, 0x01
    ua = c.eax; ub = c.esi;
    c.ebx = Pop(c);  // 00071552 pop ebx
    if (ua != ub) {  // 00071553 jz 0x00071561
        Push(c, c.esi);  // 00071555 push esi
        CallAt(c, 0x003E8210, 0x0007155B);  // 00071556 call 0x003E8210
        W32(0x902F80u, c.esi);  // 0007155B mov [0x00902F80], esi
    }
    c.edi = Pop(c);  // 00071561 pop edi
    c.esi = Pop(c);  // 00071562 pop esi
loc_00071563:
    c.ebp = Pop(c);  // 00071563 pop ebp
    c.esp = c.esp + 0x60u;  // 00071564 add esp, 0x60
    return Ret(c);  // 00071567 ret
}

// nglFogPostPass (00072E50): (installed as a scene callback at 0x5EBEC) the scene's fog after everything is drawn: the fog textures made, the copy and the fog passes run, the targets put back
void nglFogPostPass(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xBCu;  // 00072E50 sub esp, 0xBC
    Push(c, c.ebx);  // 00072E56 push ebx
    Push(c, c.esi);  // 00072E57 push esi
    Push(c, c.edi);  // 00072E58 push edi
    CallAt(c, 0x00072B10, 0x00072E5E);  // 00072E59 call 0x00072B10
    CallAt(c, 0x000726C0, 0x00072E63);  // 00072E5E call 0x000726C0
    c.eax = R32(0x902E64u);  // 00072E63 mov eax, [0x00902E64]
    c.ecx = R32(0x90259Cu);  // 00072E68 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x2F8u);  // 00072E6E mov edx, [ecx+0x2F8]
    Push(c, c.eax);  // 00072E74 push eax
    Push(c, c.edx);  // 00072E75 push edx
    CallAt(c, 0x00071D40, 0x00072E7B);  // 00072E76 call 0x00071D40
    c.eax = R32(0x902F80u);  // 00072E7B mov eax, [0x00902F80]
    c.ebx = 0u;  // 00072E80 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 00072E82 add esp, 0x08
    if (c.eax != c.ebx) {  // 00072E87 jz 0x00072E95
        Push(c, c.ebx);  // 00072E89 push ebx
        CallAt(c, 0x003E8210, 0x00072E8F);  // 00072E8A call 0x003E8210
        W32(0x902F80u, c.ebx);  // 00072E8F mov [0x00902F80], ebx
    }
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 00072E95 mov al, byte ptr [0x00902F7C]
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00072E9C mov byte ptr [esp+0x0F], al
    if (ua != ub) {  // 00072EA0 jz 0x00072EBA
        c.edx = 0u;  // 00072EA2 xor edx, edx
        c.ecx = 0x4035Cu;  // 00072EA4 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x00072EAE);  // 00072EA9 call 0x003E89F0
        W32(0x3F8428u, c.ebx);  // 00072EAE mov [0x003F8428], ebx
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 00072EB4 mov byte ptr [0x00902F7C], bl
    }
    ua = uint32_t(R8(0x902F58u)); ub = 0x1u;
    c.edi = 0x1u;  // 00072EC1 mov edi, 0x01
    if (ua != ub) {  // 00072EC6 jz 0x00072EE1
        c.edx = c.edi;  // 00072EC8 mov edx, edi
        c.ecx = 0x40300u;  // 00072ECA mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00072ED4);  // 00072ECF call 0x003E89F0
        W32(0x3F8418u, c.edi);  // 00072ED4 mov [0x003F8418], edi
        W8(0x902F58u, uint8_t(0x1u));  // 00072EDA mov byte ptr [0x00902F58], 0x01
    }
    if (R32(0x902F60u) != c.ebx) {  // 00072EE7 jz 0x00072F01
        c.edx = 0u;  // 00072EE9 xor edx, edx
        c.ecx = 0x40340u;  // 00072EEB mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x00072EF5);  // 00072EF0 call 0x003E89F0
        W32(0x3F841Cu, c.ebx);  // 00072EF5 mov [0x003F841C], ebx
        W32(0x902F60u, c.ebx);  // 00072EFB mov [0x00902F60], ebx
    }
    c.eax = R32(0x902F5Cu);  // 00072F01 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 00072F06 mov esi, 0x204
    if (c.eax != c.esi) {  // 00072F0D jz 0x00072F27
        c.edx = c.esi;  // 00072F0F mov edx, esi
        c.ecx = 0x4033Cu;  // 00072F11 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00072F1B);  // 00072F16 call 0x003E89F0
        W32(0x3F8410u, c.esi);  // 00072F1B mov [0x003F8410], esi
        W32(0x902F5Cu, c.esi);  // 00072F21 mov [0x00902F5C], esi
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00072F2E jz 0x00072F49
        c.edx = c.edi;  // 00072F30 mov edx, edi
        c.ecx = 0x40304u;  // 00072F32 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00072F3C);  // 00072F37 call 0x003E89F0
        W32(0x3F8414u, c.edi);  // 00072F3C mov [0x003F8414], edi
        W8(0x902F64u, uint8_t(0x1u));  // 00072F42 mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 00072F49 mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 00072F4E mov esi, 0x8006
    if (c.eax != c.esi) {  // 00072F55 jz 0x00072F6F
        c.edx = c.esi;  // 00072F57 mov edx, esi
        c.ecx = 0x40350u;  // 00072F59 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00072F63);  // 00072F5E call 0x003E89F0
        W32(0x3F8450u, c.esi);  // 00072F63 mov [0x003F8450], esi
        W32(0x902F78u, c.esi);  // 00072F69 mov [0x00902F78], esi
    }
    if (R32(0x902F68u) != c.edi) {  // 00072F75 jz 0x00072F8F
        c.edx = c.edi;  // 00072F77 mov edx, edi
        c.ecx = 0x40344u;  // 00072F79 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x00072F83);  // 00072F7E call 0x003E89F0
        W32(0x3F8420u, c.edi);  // 00072F83 mov [0x003F8420], edi
        W32(0x902F68u, c.edi);  // 00072F89 mov [0x00902F68], edi
    }
    c.eax = R32(0x902F6Cu);  // 00072F8F mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 00072F94 mov esi, 0x303
    if (c.eax != c.esi) {  // 00072F9B jz 0x00072FB5
        c.edx = c.esi;  // 00072F9D mov edx, esi
        c.ecx = 0x40348u;  // 00072F9F mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x00072FA9);  // 00072FA4 call 0x003E89F0
        W32(0x3F8424u, c.esi);  // 00072FA9 mov [0x003F8424], esi
        W32(0x902F6Cu, c.esi);  // 00072FAF mov [0x00902F6C], esi
    }
    c.eax = R32(0x902FB0u);  // 00072FB5 mov eax, [0x00902FB0]
    c.esi = 0x1B02u;  // 00072FBA mov esi, 0x1B02
    if (c.eax != c.esi) {  // 00072FC1 jz 0x00072FCF
        Push(c, c.esi);  // 00072FC3 push esi
        CallAt(c, 0x003E88A0, 0x00072FC9);  // 00072FC4 call 0x003E88A0
        W32(0x902FB0u, c.esi);  // 00072FC9 mov [0x00902FB0], esi
    }
    if (R32(0x902FACu) != c.ebx) {  // 00072FD5 jz 0x00072FE3
        Push(c, c.ebx);  // 00072FD7 push ebx
        CallAt(c, 0x003E80F0, 0x00072FDD);  // 00072FD8 call 0x003E80F0
        W32(0x902FACu, c.ebx);  // 00072FDD mov [0x00902FAC], ebx
    }
    c.esi = 0x3u;  // 00072FE3 mov esi, 0x03
    Push(c, c.esi);  // 00072FE8 push esi
    Push(c, c.edi);  // 00072FE9 push edi
    Push(c, 0x902E78u);  // 00072FEA push 0x902E78
    Push(c, c.ebx);  // 00072FEF push ebx
    CallAt(c, 0x0006A760, 0x00072FF5);  // 00072FF0 call 0x0006A760
    c.eax = R32(0x902E70u);  // 00072FF5 mov eax, [0x00902E70]
    Push(c, c.esi);  // 00072FFA push esi
    Push(c, c.edi);  // 00072FFB push edi
    Push(c, c.eax);  // 00072FFC push eax
    Push(c, c.edi);  // 00072FFD push edi
    CallAt(c, 0x0006A760, 0x00073003);  // 00072FFE call 0x0006A760
    c.ecx = R32(0x902E64u);  // 00073003 mov ecx, [0x00902E64]
    Push(c, c.esi);  // 00073009 push esi
    Push(c, 0x2u);  // 0007300A push 0x02
    Push(c, c.ecx);  // 0007300C push ecx
    Push(c, 0x2u);  // 0007300D push 0x02
    CallAt(c, 0x0006A760, 0x00073014);  // 0007300F call 0x0006A760
    c.edx = R32(0x902E64u);  // 00073014 mov edx, [0x00902E64]
    Push(c, c.esi);  // 0007301A push esi
    Push(c, 0x2u);  // 0007301B push 0x02
    Push(c, c.edx);  // 0007301D push edx
    Push(c, c.esi);  // 0007301E push esi
    CallAt(c, 0x0006A760, 0x00073024);  // 0007301F call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00073024 mov eax, [0x003F8320]
    c.esp = c.esp + 0x40u;  // 00073029 add esp, 0x40
    c.eax = c.eax | 0xFu;  // 0007302C or eax, 0x0F
    Push(c, 0x903CBCu);  // 0007302F push 0x903CBC
    W32(0x3F5C68u, c.esi);  // 00073034 mov [0x003F5C68], esi
    W32(0x3F5C6Cu, c.esi);  // 0007303A mov [0x003F5C6C], esi
    W32(0x3F5CE8u, c.esi);  // 00073040 mov [0x003F5CE8], esi
    W32(0x3F5CECu, c.esi);  // 00073046 mov [0x003F5CEC], esi
    W32(0x3F5D68u, c.esi);  // 0007304C mov [0x003F5D68], esi
    W32(0x3F5D6Cu, c.esi);  // 00073052 mov [0x003F5D6C], esi
    W32(0x3F5DE8u, c.esi);  // 00073058 mov [0x003F5DE8], esi
    W32(0x3F8320u, c.eax);  // 0007305E mov [0x003F8320], eax
    W32(0x3F5DECu, c.esi);  // 00073063 mov [0x003F5DEC], esi
    CallAt(c, 0x000760C0, 0x0007306E);  // 00073069 call 0x000760C0
    Push(c, 0x903CA4u);  // 0007306E push 0x903CA4
    CallAt(c, 0x000760A0, 0x00073078);  // 00073073 call 0x000760A0
    { uint32_t ea = (uint32_t)(0x902E88u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00073078 fild [0x00902E88]
    c.eax = R32(0x902E88u);  // 0007307E mov eax, [0x00902E88]
    c.esp = c.esp + 0x8u;  // 00073083 add esp, 0x08
    if (int32_t(c.eax) < 0) {  // 00073088 jnl 0x00073090
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0007308A fadd [0x0083EB2C]
    }
    c.ecx = R32(0x902E8Cu);  // 00073090 mov ecx, [0x00902E8C]
    FstpF(c, c.esp + 0x10u);  // 00073096 fstp [esp+0x10]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(0x902E8Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007309C fild [0x00902E8C]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000730A2 movss xmm1, dword ptr [esp+0x10]
    if (int32_t(ua) < 0) {  // 000730A8 jnl 0x000730B0
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000730AA fadd [0x0083EB2C]
    }
    c.edx = 0u;  // 000730B0 xor edx, edx
    FstpF(c, c.esp + 0x10u);  // 000730B2 fstp [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 000730B6 xorps xmm0, xmm0
    W32(c.esp + 0x24u, c.edx);  // 000730B9 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edx);  // 000730BD mov [esp+0x28], edx
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 000730C1 movss xmm2, dword ptr [esp+0x10]
    W32(c.esp + 0x2Cu, c.edx);  // 000730C7 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.edx);  // 000730CB mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.edx);  // 000730CF mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.edx);  // 000730D3 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.edx);  // 000730D7 mov [esp+0x3C], edx
    c.eax = 0u;  // 000730DB xor eax, eax
    W32(c.esp + 0x50u, c.eax);  // 000730DD mov [esp+0x50], eax
    c.ecx = 0u;  // 000730E1 xor ecx, ecx
    W32(c.esp + 0x40u, c.edx);  // 000730E3 mov [esp+0x40], edx
    W32(c.esp + 0x54u, c.eax);  // 000730E7 mov [esp+0x54], eax
    W32(c.esp + 0x7Cu, c.ecx);  // 000730EB mov [esp+0x7C], ecx
    W32(c.esp + 0xA8u, c.edx);  // 000730EF mov [esp+0xA8], edx
    W32(c.esp + 0x80u, c.ecx);  // 000730F6 mov [esp+0x80], ecx
    W32(c.esp + 0xACu, c.edx);  // 000730FD mov [esp+0xAC], edx
    W32(c.esp + 0x58u, c.eax);  // 00073104 mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.eax);  // 00073108 mov [esp+0x5C], eax
    W32(c.esp + 0x84u, c.ecx);  // 0007310C mov [esp+0x84], ecx
    W32(c.esp + 0xB0u, c.edx);  // 00073113 mov [esp+0xB0], edx
    W32(c.esp + 0x60u, c.eax);  // 0007311A mov [esp+0x60], eax
    W32(c.esp + 0x88u, c.ecx);  // 0007311E mov [esp+0x88], ecx
    W32(c.esp + 0xB4u, c.edx);  // 00073125 mov [esp+0xB4], edx
    W32(c.esp + 0x64u, c.eax);  // 0007312C mov [esp+0x64], eax
    W32(c.esp + 0x8Cu, c.ecx);  // 00073130 mov [esp+0x8C], ecx
    W32(c.esp + 0xB8u, c.edx);  // 00073137 mov [esp+0xB8], edx
    W32(c.esp + 0x68u, c.eax);  // 0007313E mov [esp+0x68], eax
    W32(c.esp + 0x90u, c.ecx);  // 00073142 mov [esp+0x90], ecx
    W32(c.esp + 0xBCu, c.edx);  // 00073149 mov [esp+0xBC], edx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00073150 movss [esp+0x44], xmm1
    W32(c.esp + 0x6Cu, c.eax);  // 00073156 mov [esp+0x6C], eax
    c.eax = R32(0x902E64u);  // 0007315A mov eax, [0x00902E64]
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 0007315F movss [esp+0x74], xmm2
    W32(c.esp + 0x94u, c.ecx);  // 00073165 mov [esp+0x94], ecx
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 0007316C movss [esp+0x9C], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x8A3510u));  // 00073175 mulss xmm1, [0x008A3510]
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0007317D movss [esp+0xA0], xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x8A3514u));  // 00073186 mulss xmm2, [0x008A3514]
    W32(c.esp + 0xC0u, c.edx);  // 0007318E mov [esp+0xC0], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00073195 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0007319B movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000731A1 movss [esp+0x20], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000731A7 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000731AD movss [esp+0x4C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000731B3 movss [esp+0x70], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 000731B9 movss [esp+0x78], xmm0
    W32(c.esp + 0x98u, c.ecx);  // 000731BF mov [esp+0x98], ecx
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 000731C6 movss [esp+0xA4], xmm0
    W32(c.esp + 0xC4u, c.edx);  // 000731CF mov [esp+0xC4], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000731D6 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000731DC movss [esp+0x28], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 000731E2 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 000731E8 movss [esp+0x54], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 000731EE movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 000731F4 movss [esp+0x80], xmm2
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 000731FD movss [esp+0xA8], xmm1
    W32(c.esp + 0xACu, c.xmm[2].u[0]);  // 00073206 movss [esp+0xAC], xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007320F fild [eax+0x10]
    c.ecx = R32(c.eax + 0x10u);  // 00073212 mov ecx, [eax+0x10]
    if (int32_t(c.ecx) < 0) {  // 00073217 jnl 0x0007321F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00073219 fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x14u);  // 0007321F mov edx, [eax+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00073222 fst [esp+0x10]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00073228 fild [eax+0x14]
    if (int32_t(ua) < 0) {  // 0007322B jnl 0x00073233
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0007322D fadd [0x0083EB2C]
    }
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00073233 movss xmm1, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00073239 fst [esp+0x14]
    { double v = ST(c, 1); x87_push(c, v); }  // 0007323D fld st1
    Push(c, c.ebx);  // 0007323F push ebx
    FstpF(c, c.esp + 0x64u);  // 00073240 fstp [esp+0x64]
    Push(c, c.ebx);  // 00073244 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00073245 movss [esp+0x3C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0007324B fst [esp+0x98]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00073252 movss [esp+0x40], xmm0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00073258 fxch st1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0007325A movss [esp+0x6C], xmm0
    FstpF(c, c.esp + 0xC0u);  // 00073260 fstp [esp+0xC0]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00073267 movss [esp+0x94], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00073270 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00073276 movss [esp+0x48], xmm0
    FstpF(c, c.esp + 0xC4u);  // 0007327C fstp [esp+0xC4]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00073283 movss [esp+0x74], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00073289 movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00073292 movss xmm0, dword ptr [esp+0x1C]
    Push(c, c.ebx);  // 00073298 push ebx
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00073299 movss [esp+0x74], xmm1
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0007329F movss [esp+0xA4], xmm0
    W32(c.esp + 0xCCu, c.xmm[1].u[0]);  // 000732A8 movss [esp+0xCC], xmm1
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 000732B1 movss [esp+0xD0], xmm0
    W32(0x903C88u, c.ebx);  // 000732BA mov [0x00903C88], ebx
    W32(0x903C8Cu, c.ebx);  // 000732C0 mov [0x00903C8C], ebx
    W32(0x903C90u, c.ebx);  // 000732C6 mov [0x00903C90], ebx
    CallAt(c, 0x003E75E0, 0x000732D1);  // 000732CC call 0x003E75E0
    Push(c, 0x2Cu);  // 000732D1 push 0x2C
    c.eax = c.esp + 0x1Cu;  // 000732D3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 000732D7 push eax
    Push(c, 0x4u);  // 000732D8 push 0x04
    Push(c, 0x6u);  // 000732DA push 0x06
    CallAt(c, 0x003E9710, 0x000732E1);  // 000732DC call 0x003E9710
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 000732E1 mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) != (c.ebx & 0xFF)) {  // 000732EB jz 0x00073308
        c.esi = (c.ebx & 0xFF);  // 000732ED movzx esi, bl
        c.edx = c.esi;  // 000732F0 mov edx, esi
        c.ecx = 0x4035Cu;  // 000732F2 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000732FC);  // 000732F7 call 0x003E89F0
        W32(0x3F8428u, c.esi);  // 000732FC mov [0x003F8428], esi
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 00073302 mov byte ptr [0x00902F7C], bl
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00073308 or eax, 0xFFFFFFFF
    W32(0x902FF4u, c.eax);  // 0007330B mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00073310 mov [0x00902FF8], eax
    ua = R32(0x902F80u); ub = c.edi;
    W32(0x902FF0u, 0x9u);  // 0007331B mov dword ptr [0x00902FF0], 0x09
    if (ua != ub) {  // 00073325 jz 0x00073333
        Push(c, c.edi);  // 00073327 push edi
        CallAt(c, 0x003E8210, 0x0007332D);  // 00073328 call 0x003E8210
        W32(0x902F80u, c.edi);  // 0007332D mov [0x00902F80], edi
    }
    c.edi = Pop(c);  // 00073333 pop edi
    c.esi = Pop(c);  // 00073334 pop esi
    c.ebx = Pop(c);  // 00073335 pop ebx
    c.esp = c.esp + 0xBCu;  // 00073336 add esp, 0xBC
    return Ret(c);  // 0007333C ret
}

// nglSetTargetSurface (00078810): (the texture, the level, the depth texture, the face) a texture's surface made the render target with a depth surface; when both are set already only cleared of its pending state (0x3E55B0)
void nglSetTargetSurface(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x10u);  // 00078810 mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x4u);  // 00078814 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00078818 push esi
    c.esi = 0u;  // 00078819 xor esi, esi
    ua = c.ecx; ub = 0x6u;
    Push(c, c.edi);  // 0007881E push edi
    if (ua == ub) {  // 0007881F jnz 0x00078826
        c.ecx = R32(c.eax + 0x34u);  // 00078821 mov ecx, [eax+0x34]
        goto loc_0007882C;  // 00078824 jmp 0x0007882C
    }
    c.edx = R32(c.eax + 0x34u);  // 00078826 mov edx, [eax+0x34]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00078829 mov ecx, [edx+ecx*4]
loc_0007882C:
    c.edx = R32(c.esp + 0x14u);  // 0007882C mov edx, [esp+0x14]
    c.edi = R32(c.ecx + c.edx * 4);  // 00078830 mov edi, [ecx+edx*4]
    c.ecx = R32(c.esp + 0x10u);  // 00078833 mov ecx, [esp+0x10]
    if (c.ecx != 0) {  // 00078839 jz 0x00078840
        c.esi = R32(c.ecx + 0x34u);  // 0007883B mov esi, [ecx+0x34]
        goto loc_0007884A;  // 0007883E jmp 0x0007884A
    }
    c.eax = R32(c.eax + 0x38u);  // 00078840 mov eax, [eax+0x38]
    if (c.eax == 0) goto loc_0007884A;  // 00078845 jz 0x0007884A
    c.esi = R32(c.eax + 0x34u);  // 00078847 mov esi, [eax+0x34]
loc_0007884A:
    c.ecx = R32(0x903C80u);  // 0007884A mov ecx, [0x00903C80]
    if (c.ecx != c.edi) goto loc_00078875;  // 00078852 jnz 0x00078875
    c.eax = R32(0x903C84u);  // 00078854 mov eax, [0x00903C84]
    if (c.eax != c.esi) goto loc_00078875;  // 0007885B jnz 0x00078875
    Push(c, 0x0u);  // 0007885D push 0x00
    Push(c, c.eax);  // 0007885F push eax
    Push(c, c.ecx);  // 00078860 push ecx
    CallAt(c, 0x003E55B0, 0x00078866);  // 00078861 call 0x003E55B0
    W32(0x903C80u, c.edi);  // 00078866 mov [0x00903C80], edi
    c.edi = Pop(c);  // 0007886C pop edi
    W32(0x903C84u, c.esi);  // 0007886D mov [0x00903C84], esi
    c.esi = Pop(c);  // 00078873 pop esi
    return Ret(c);  // 00078874 ret
loc_00078875:
    Push(c, c.esi);  // 00078875 push esi
    Push(c, c.edi);  // 00078876 push edi
    CallAt(c, 0x003E52B0, 0x0007887C);  // 00078877 call 0x003E52B0
    W32(0x903C80u, c.edi);  // 0007887C mov [0x00903C80], edi
    c.edi = Pop(c);  // 00078882 pop edi
    W32(0x903C84u, c.esi);  // 00078883 mov [0x00903C84], esi
    c.esi = Pop(c);  // 00078889 pop esi
    return Ret(c);  // 0007888A ret
}

// nglSetStageTexture (0007B1D0): (the stage, the texture) a texture put on a stage unless the stage has it already ([0x903D48])
void nglSetStageTexture(X86Context& c) {
    Push(c, c.esi);  // 0007B1D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007B1D1 mov esi, [esp+0x08]
    c.eax = R32(c.esi * 4 + 0x903D48u);  // 0007B1D5 mov eax, [esi*4+0x903D48]
    Push(c, c.edi);  // 0007B1DC push edi
    c.edi = R32(c.esp + 0x10u);  // 0007B1DD mov edi, [esp+0x10]
    if (c.edi != c.eax) {  // 0007B1E3 jz 0x0007B1F6
        c.eax = R32(c.edi + 0xCu);  // 0007B1E5 mov eax, [edi+0x0C]
        Push(c, c.eax);  // 0007B1E8 push eax
        Push(c, c.esi);  // 0007B1E9 push esi
        CallAt(c, 0x003E6160, 0x0007B1EF);  // 0007B1EA call 0x003E6160
        W32(c.esi * 4 + 0x903D48u, c.edi);  // 0007B1EF mov [esi*4+0x903D48], edi
    }
    c.edi = Pop(c);  // 0007B1F6 pop edi
    c.esi = Pop(c);  // 0007B1F7 pop esi
    return Ret(c);  // 0007B1F8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0005FC90) { decomp::nglUpdateSceneMatrices(ctx); }
DECOMP_FUNC(00064BC0) { decomp::nglInit(ctx); }
DECOMP_FUNC(000712B0) { decomp::nglStretchTexture(ctx); }
DECOMP_FUNC(00072E50) { decomp::nglFogPostPass(ctx); }
DECOMP_FUNC(00078810) { decomp::nglSetTargetSurface(ctx); }
DECOMP_FUNC(0007B1D0) { decomp::nglSetStageTexture(ctx); }
