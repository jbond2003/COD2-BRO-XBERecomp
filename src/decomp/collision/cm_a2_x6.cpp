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

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CM_LoadWorldTree (002D0C60)
// CM_LoadWorldTree: the tree's data relocated from offset 0x80 with the tree as base (0x0001cff0, the cursor a local
// of the game's frame), the tree added to the manager (+0xc count, +0x10 trees, +0x19c ids), then each mesh (+0x3c,
// count +0x38, 0x40 bytes) and brush (+0x34, count +0x30, 0x50 bytes) gets its vtable and its flag 0x4000 (+8)
// moved to 0x1000000 (an old 0x1000000 cleared first); the brush count left in eax
void CM_LoadWorldTree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D0C60 push ebp
    c.ebp = c.esp;  // 002D0C61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D0C63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xCu;  // 002D0C66 sub esp, 0x0C
    Push(c, c.esi);  // 002D0C69 push esi
    Push(c, c.edi);  // 002D0C6A push edi
    Push(c, c.edi);  // 002D0C6B push edi
    c.esi = c.esp + 0x14u;  // 002D0C6C lea esi, [esp+0x14]
    W32(c.esp + 0x14u, 0x80u);  // 002D0C70 mov dword ptr [esp+0x14], 0x80
    CallAt(c, 0x0001CFF0, 0x002D0C7D);  // 002D0C78 call 0x0001CFF0
    c.eax = R32(c.ebx + 0xCu);  // 002D0C7D mov eax, [ebx+0x0C]
    c.edx = R32(c.ebp + 0x8u);  // 002D0C80 mov edx, [ebp+0x08]
    W32(c.ebx + c.eax * 4 + 0x10u, c.edi);  // 002D0C83 mov [ebx+eax*4+0x10], edi
    c.ecx = R32(c.ebx + 0xCu);  // 002D0C87 mov ecx, [ebx+0x0C]
    W32(c.ebx + c.ecx * 4 + 0x19Cu, c.edx);  // 002D0C8A mov [ebx+ecx*4+0x19C], edx
    W32(c.ebx + 0xCu, R32(c.ebx + 0xCu) + 1u);  // 002D0C91 inc [ebx+0x0C]
    c.eax = R32(c.edi + 0x38u);  // 002D0C94 mov eax, [edi+0x38]
    c.esi = 0u;  // 002D0C97 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_002D0CE2;  // 002D0C9B jbe 0x002D0CE2
    c.edx = 0u;  // 002D0C9D xor edx, edx
loc_002D0CA0:
    c.eax = R32(c.edi + 0x3Cu);  // 002D0CA0 mov eax, [edi+0x3C]
    c.ecx = R32(c.eax + c.edx * 1 + 0x8u);  // 002D0CA3 mov ecx, [eax+edx*1+0x08]
    c.eax = c.eax + c.edx;  // 002D0CA7 add eax, edx
    ua = c.ecx; ub = 0x1000000u;
    W32(c.eax, 0x8325ECu);  // 002D0CAF mov dword ptr [eax], 0x8325EC
    if ((ua & ub) != 0) {  // 002D0CB5 jz 0x002D0CC0
        c.ecx = c.ecx & 0xFEFFFFFFu;  // 002D0CB7 and ecx, 0xFEFFFFFF
        W32(c.eax + 0x8u, c.ecx);  // 002D0CBD mov [eax+0x08], ecx
    }
    c.ecx = R32(c.eax + 0x8u);  // 002D0CC0 mov ecx, [eax+0x08]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) != 0) {  // 002D0CC6 jz 0x002D0CD7
        c.ecx = c.ecx & 0xFFFFBFFFu;  // 002D0CC8 and ecx, 0xFFFFBFFF
        c.ecx = c.ecx | 0x1000000u;  // 002D0CCE or ecx, 0x1000000
        W32(c.eax + 0x8u, c.ecx);  // 002D0CD4 mov [eax+0x08], ecx
    }
    c.eax = R32(c.edi + 0x38u);  // 002D0CD7 mov eax, [edi+0x38]
    c.esi = c.esi + 1u;  // 002D0CDA inc esi
    c.edx = c.edx + 0x40u;  // 002D0CDB add edx, 0x40
    if (c.esi < c.eax) goto loc_002D0CA0;  // 002D0CE0 jb 0x002D0CA0
loc_002D0CE2:
    c.eax = R32(c.edi + 0x30u);  // 002D0CE2 mov eax, [edi+0x30]
    c.esi = 0u;  // 002D0CE5 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_002D0D32;  // 002D0CE9 jbe 0x002D0D32
    c.edx = 0u;  // 002D0CEB xor edx, edx
    // 002D0CED lea ecx, [ecx] (filler)
loc_002D0CF0:
    c.eax = R32(c.edi + 0x34u);  // 002D0CF0 mov eax, [edi+0x34]
    c.ecx = R32(c.eax + c.edx * 1 + 0x8u);  // 002D0CF3 mov ecx, [eax+edx*1+0x08]
    c.eax = c.eax + c.edx;  // 002D0CF7 add eax, edx
    ua = c.ecx; ub = 0x1000000u;
    W32(c.eax, 0x832680u);  // 002D0CFF mov dword ptr [eax], 0x832680
    if ((ua & ub) != 0) {  // 002D0D05 jz 0x002D0D10
        c.ecx = c.ecx & 0xFEFFFFFFu;  // 002D0D07 and ecx, 0xFEFFFFFF
        W32(c.eax + 0x8u, c.ecx);  // 002D0D0D mov [eax+0x08], ecx
    }
    c.ecx = R32(c.eax + 0x8u);  // 002D0D10 mov ecx, [eax+0x08]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) != 0) {  // 002D0D16 jz 0x002D0D27
        c.ecx = c.ecx & 0xFFFFBFFFu;  // 002D0D18 and ecx, 0xFFFFBFFF
        c.ecx = c.ecx | 0x1000000u;  // 002D0D1E or ecx, 0x1000000
        W32(c.eax + 0x8u, c.ecx);  // 002D0D24 mov [eax+0x08], ecx
    }
    c.eax = R32(c.edi + 0x30u);  // 002D0D27 mov eax, [edi+0x30]
    c.esi = c.esi + 1u;  // 002D0D2A inc esi
    c.edx = c.edx + 0x50u;  // 002D0D2B add edx, 0x50
    if (c.esi < c.eax) goto loc_002D0CF0;  // 002D0D30 jb 0x002D0CF0
loc_002D0D32:
    c.esi = Pop(c);  // 002D0D32 pop esi
    c.esp = c.ebp;  // 002D0D33 mov esp, ebp
    c.ebp = Pop(c);  // 002D0D35 pop ebp
    return Ret(c, 0x4);  // 002D0D36 ret 0x04
}

// CM_WorldTreeManager_Construct (002D0D60)
// CM_WorldTreeManager_Construct: the world tree manager (vtable 0x00832734, first its base's 0x00838220) registered in
// the list of up to 20 (0x009719f8 count, 0x009719fc the list), its box hull (+0x190) made and made the current one
// (0x0095f504), the rest (+4 .. +0x190) zeroed
void CM_WorldTreeManager_Construct(X86Context& c) {
    W32(c.ebx, 0x838220u);  // 002D0D60 mov dword ptr [ebx], 0x838220
    c.eax = R32(0x9719F8u);  // 002D0D66 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 002D0D6E jnl 0x002D0D7D
        W32(c.eax * 4 + 0x9719FCu, c.ebx);  // 002D0D70 mov [eax*4+0x9719FC], ebx
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 002D0D77 inc [0x009719F8]
    }
    Push(c, c.esi);  // 002D0D7D push esi
    Push(c, c.edi);  // 002D0D7E push edi
    c.esi = c.ebx + 0x190u;  // 002D0D7F lea esi, [ebx+0x190]
    W32(c.ebx, 0x832734u);  // 002D0D85 mov dword ptr [ebx], 0x832734
    CallAt(c, 0x002CAB00, 0x002D0D90);  // 002D0D8B call 0x002CAB00
    c.eax = 0u;  // 002D0D90 xor eax, eax
    c.edi = c.ebx + 0x4u;  // 002D0D92 lea edi, [ebx+0x04]
    c.ecx = 0x63u;  // 002D0D95 mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 002D0D9A rep stosd
    c.edi = Pop(c);  // 002D0D9C pop edi
    W32(0x95F504u, c.esi);  // 002D0D9D mov [0x0095F504], esi
    c.eax = c.ebx;  // 002D0DA3 mov eax, ebx
    c.esi = Pop(c);  // 002D0DA5 pop esi
    return Ret(c);  // 002D0DA6 ret
}

// CM_SegmentHitsMeshTriangle (002D1980)
// CM_SegmentHitsMeshTriangle: a segment (start, end, its direction) against a mesh's triangles that the box (edi
// mins, the last argument maxs) overlaps: the triangle walk (0x0001bf40, its stack of words at 0x0090a020 seeded
// with the root +0x40) over the mesh esi; for each triangle facing the direction (plane +0x44) whose plane the
// segment crosses and whose bounds (corner indices +0x3c, six bits each, into the corners +0x34) are within the
// box by the margins 0x0082e3c0, the crossing point inside all three edges (cross products along the plane,
// none below 0x0082e680) answers 1. Else 0 with the walk's leftover eax (the walk keeps the upper half of the eax
// the game leaves before each call)
void CM_SegmentHitsMeshTriangle(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D1980 push ebp
    c.ebp = c.esp;  // 002D1981 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D1983 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x9Cu;  // 002D1986 sub esp, 0x9C
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 002D198C mov ax, word ptr [esi+0x40]
    Push(c, c.ebx);  // 002D1990 push ebx
    c.ecx = 0u;  // 002D1991 xor ecx, ecx
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002D1993 mov word ptr [0x0090A022], ax
    c.eax = R32(c.ebp + 0x14u);  // 002D1999 mov eax, [ebp+0x14]
    Push(c, c.edi);  // 002D199C push edi
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002D199D mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002D19A4 mov word ptr [0x0090A024], cx
    Push(c, c.eax);  // 002D19AB push eax
    c.ecx = c.esi;  // 002D19AC mov ecx, esi
    W16(0x90A620u, uint16_t(0x3u));  // 002D19AE mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002D19BC);  // 002D19B7 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002D1CC4;  // 002D19C0 jz 0x002D1CC4
loc_002D19C6:
    c.ecx = (c.eax & 0xFFFF);  // 002D19C6 movzx ecx, ax
    c.eax = R32(c.esi + 0x44u);  // 002D19C9 mov eax, [esi+0x44]
    c.edx = c.ecx;  // 002D19CC mov edx, ecx
    c.edx = c.edx << 4u;  // 002D19CE shl edx, 0x04
    c.eax = c.eax + c.edx;  // 002D19D1 add eax, edx
    c.edx = c.eax;  // 002D19D3 mov edx, eax
    c.ebx = R32(c.edx);  // 002D19D5 mov ebx, [edx]
    W32(c.esp + 0x40u, c.ebx);  // 002D19D7 mov [esp+0x40], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002D19DB mov ebx, [edx+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 002D19DE mov [esp+0x44], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002D19E2 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D19E5 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 002D19E8 mov [esp+0x4C], edx
    c.edx = R32(c.eax);  // 002D19EC mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 002D19EE mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 002D19F2 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 002D19F5 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 002D19F9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D19FC mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 002D19FF mov [esp+0x58], edx
    c.edx = R32(c.ebp + 0x10u);  // 002D1A03 mov edx, [ebp+0x10]
    c.xmm[0] = M128(c.edx);  // 002D1A06 movaps xmm0, [edx]
    W32(c.esp + 0x5Cu, c.eax);  // 002D1A09 mov [esp+0x5C], eax
    c.xmm[5] = M128(c.esp + 0x50u);  // 002D1A0D movaps xmm5, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[5]);  // 002D1A12 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 002D1A15 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D1A18 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D1A1B shufps xmm2, xmm0, 0x55
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D1A1F shufps xmm1, xmm0, 0xAA
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D1A23 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002D1A27 xorps xmm2, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1A2A addss xmm0, xmm1
    M128(c.esp + 0x80u) = c.xmm[0];  // 002D1A2E movaps [esp+0x80], xmm0
    fa = c.xmm[2].f[0]; fb = F(c.esp + 0x80u);
    W32(c.esp + 0x48u, c.ebx);  // 002D1A3E mov [esp+0x48], ebx
    if (!(fa > fb)) goto loc_002D1CAE;  // 002D1A42 jbe 0x002D1CAE
    c.eax = R32(c.ebp + 0x8u);  // 002D1A48 mov eax, [ebp+0x08]
    c.xmm[1] = M128(c.eax);  // 002D1A4B movaps xmm1, [eax]
    c.edx = R32(c.ebp + 0xCu);  // 002D1A4E mov edx, [ebp+0x0C]
    c.xmm[0] = c.xmm[5];  // 002D1A51 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 002D1A54 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1A57 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D1A5A shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002D1A5E movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D1A61 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1A65 addss xmm0, xmm3
    c.xmm[3] = M128(c.edx);  // 002D1A69 movaps xmm3, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1A6C addss xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 002D1A70 movaps xmm1, [esp+0x40]
    ShufPs(c.xmm[1], c.xmm[1], 0xFFu);  // 002D1A75 shufps xmm1, xmm1, 0xFF
    AddPs(c.xmm[0], c.xmm[1]);  // 002D1A79 addps xmm0, xmm1
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D1A7C movaps [esp+0x90], xmm0
    c.xmm[0] = c.xmm[5];  // 002D1A84 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[3]);  // 002D1A87 mulps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002D1A8A movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D1A8D movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D1A90 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D1A94 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D1A98 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1A9C addss xmm0, xmm3
    AddPs(c.xmm[0], c.xmm[1]);  // 002D1AA0 addps xmm0, xmm1
    M128(c.esp + 0x70u) = c.xmm[0];  // 002D1AA3 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 002D1AA8 movss xmm0, dword ptr [esp+0x90]
    c.xmm[1] = c.xmm[0];  // 002D1AB1 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x70u));  // 002D1AB4 mulss xmm1, [esp+0x70]
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_002D1CAE;  // 002D1ABD jbe 0x002D1CAE
    c.eax = R32(c.esi + 0x3Cu);  // 002D1AC3 mov eax, [esi+0x3C]
    c.eax = R32(c.eax + c.ecx * 4);  // 002D1AC6 mov eax, [eax+ecx*4]
    c.ecx = R32(c.esi + 0x34u);  // 002D1AC9 mov ecx, [esi+0x34]
    c.edx = c.eax;  // 002D1ACC mov edx, eax
    c.edx = c.edx & 0x3Fu;  // 002D1ACE and edx, 0x3F
    c.edx = c.edx << 4u;  // 002D1AD1 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002D1AD4 add edx, ecx
    c.ebx = R32(c.edx);  // 002D1AD6 mov ebx, [edx]
    W32(c.esp + 0x10u, c.ebx);  // 002D1AD8 mov [esp+0x10], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002D1ADC mov ebx, [edx+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 002D1ADF mov [esp+0x14], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002D1AE3 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D1AE6 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 002D1AE9 mov [esp+0x1C], edx
    c.edx = c.eax;  // 002D1AED mov edx, eax
    c.edx = c.edx >> 6u;  // 002D1AEF shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002D1AF2 and edx, 0x3F
    c.edx = c.edx << 4u;  // 002D1AF5 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002D1AF8 add edx, ecx
    c.xmm[6] = M128(0x82E3C0u);  // 002D1AFA movaps xmm6, [0x0082E3C0]
    c.eax = c.eax >> 12u;  // 002D1B01 shr eax, 0x0C
    W32(c.esp + 0x18u, c.ebx);  // 002D1B04 mov [esp+0x18], ebx
    c.ebx = R32(c.edx);  // 002D1B08 mov ebx, [edx]
    c.xmm[2] = M128(c.esp + 0x10u);  // 002D1B0A movaps xmm2, [esp+0x10]
    c.eax = c.eax & 0x3Fu;  // 002D1B0F and eax, 0x3F
    W32(c.esp + 0x60u, c.ebx);  // 002D1B12 mov [esp+0x60], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002D1B16 mov ebx, [edx+0x04]
    c.eax = c.eax << 4u;  // 002D1B19 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002D1B1C add eax, ecx
    c.ecx = R32(c.eax);  // 002D1B1E mov ecx, [eax]
    W32(c.esp + 0x64u, c.ebx);  // 002D1B20 mov [esp+0x64], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002D1B24 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D1B27 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 002D1B2A mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x4u);  // 002D1B2E mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002D1B31 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D1B35 mov ecx, [eax+0x08]
    c.xmm[1] = c.xmm[2];  // 002D1B38 movaps xmm1, xmm2
    W32(c.esp + 0x24u, c.edx);  // 002D1B3B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002D1B3F mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x14u);  // 002D1B42 mov eax, [ebp+0x14]
    c.xmm[7] = M128(c.eax);  // 002D1B45 movaps xmm7, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 002D1B48 mov [esp+0x28], ecx
    W32(c.esp + 0x68u, c.ebx);  // 002D1B4C mov [esp+0x68], ebx
    c.xmm[3] = M128(c.esp + 0x60u);  // 002D1B50 movaps xmm3, [esp+0x60]
    W32(c.esp + 0x2Cu, c.edx);  // 002D1B55 mov [esp+0x2C], edx
    c.xmm[4] = M128(c.esp + 0x20u);  // 002D1B59 movaps xmm4, [esp+0x20]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D1B5E maxps xmm1, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D1B61 minps xmm2, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D1B64 maxps xmm1, xmm4
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D1B67 minps xmm2, xmm4
    SubPs(c.xmm[7], c.xmm[1]);  // 002D1B6A subps xmm7, xmm1
    c.xmm[1] = M128(c.edi);  // 002D1B6D movaps xmm1, [edi]
    SubPs(c.xmm[2], c.xmm[1]);  // 002D1B70 subps xmm2, xmm1
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002D1B73 maxps xmm2, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002D1B76 cmpps xmm2, xmm6, 0x01
    { c.ecx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D1B7A movmskps ecx, xmm2
    c.ecx = c.ecx & 0x7u;  // 002D1B7D and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) goto loc_002D1CAE;  // 002D1B83 jnz 0x002D1CAE
    c.edx = R32(c.ebp + 0x10u);  // 002D1B89 mov edx, [ebp+0x10]
    c.eax = R32(c.ebp + 0x8u);  // 002D1B8C mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 002D1B8F mov ecx, [eax]
    c.xmm[1] = c.xmm[0];  // 002D1B91 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x70u);  // 002D1B94 subss xmm1, [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002D1B9A divss xmm0, xmm1
    c.xmm[1] = M128(c.edx);  // 002D1B9E movaps xmm1, [edx]
    c.edx = R32(c.eax + 0x4u);  // 002D1BA1 mov edx, [eax+0x04]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002D1BA4 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D1BA8 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002D1BAC mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1BAF movaps xmm1, xmm0
    W32(c.esp + 0x30u, c.ecx);  // 002D1BB2 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D1BB6 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 002D1BB9 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 002D1BBD mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 002D1BC0 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 002D1BC4 mov [esp+0x3C], edx
    c.xmm[0] = M128(c.esp + 0x30u);  // 002D1BC8 movaps xmm0, [esp+0x30]
    AddPs(c.xmm[0], c.xmm[1]);  // 002D1BCD addps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002D1BD0 movaps xmm1, [esp+0x10]
    SubPs(c.xmm[1], c.xmm[3]);  // 002D1BD5 subps xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 002D1BD8 movaps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[3]);  // 002D1BDB subps xmm2, xmm3
    c.xmm[7] = c.xmm[2];  // 002D1BDE movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0xC9u);  // 002D1BE1 shufps xmm7, xmm2, 0xC9
    c.xmm[6] = c.xmm[1];  // 002D1BE5 movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0xC9u);  // 002D1BE8 shufps xmm6, xmm1, 0xC9
    MulPs(c.xmm[6], c.xmm[2]);  // 002D1BEC mulps xmm6, xmm2
    MulPs(c.xmm[1], c.xmm[7]);  // 002D1BEF mulps xmm1, xmm7
    SubPs(c.xmm[1], c.xmm[6]);  // 002D1BF2 subps xmm1, xmm6
    SubPs(c.xmm[3], c.xmm[4]);  // 002D1BF5 subps xmm3, xmm4
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 002D1BF8 shufps xmm1, xmm1, 0xC9
    MulPs(c.xmm[1], c.xmm[5]);  // 002D1BFC mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 002D1BFF movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 002D1C02 shufps xmm2, xmm1, 0xAA
    c.xmm[6] = c.xmm[1];  // 002D1C06 movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 002D1C09 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002D1C0D addss xmm1, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D1C11 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 002D1C15 movaps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[4]);  // 002D1C18 subps xmm2, xmm4
    c.xmm[6] = c.xmm[3];  // 002D1C1B movaps xmm6, xmm3
    ShufPs(c.xmm[6], c.xmm[3], 0xC9u);  // 002D1C1E shufps xmm6, xmm3, 0xC9
    MulPs(c.xmm[6], c.xmm[2]);  // 002D1C22 mulps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 002D1C25 movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0xC9u);  // 002D1C28 shufps xmm7, xmm2, 0xC9
    MulPs(c.xmm[3], c.xmm[7]);  // 002D1C2C mulps xmm3, xmm7
    c.xmm[2] = c.xmm[3];  // 002D1C2F movaps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[6]);  // 002D1C32 subps xmm2, xmm6
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 002D1C35 shufps xmm2, xmm2, 0xC9
    MulPs(c.xmm[2], c.xmm[5]);  // 002D1C39 mulps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 002D1C3C movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xAAu);  // 002D1C3F shufps xmm3, xmm2, 0xAA
    c.xmm[6] = c.xmm[2];  // 002D1C43 movaps xmm6, xmm2
    ShufPs(c.xmm[6], c.xmm[2], 0x55u);  // 002D1C46 shufps xmm6, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002D1C4A addss xmm2, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D1C4E addss xmm2, xmm3
    c.xmm[3] = M128(c.esp + 0x10u);  // 002D1C52 movaps xmm3, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[3]);  // 002D1C57 subps xmm0, xmm3
    SubPs(c.xmm[4], c.xmm[3]);  // 002D1C5A subps xmm4, xmm3
    c.xmm[6] = c.xmm[0];  // 002D1C5D movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xC9u);  // 002D1C60 shufps xmm6, xmm0, 0xC9
    c.xmm[3] = c.xmm[4];  // 002D1C64 movaps xmm3, xmm4
    ShufPs(c.xmm[4], c.xmm[3], 0xC9u);  // 002D1C67 shufps xmm4, xmm3, 0xC9
    MulPs(c.xmm[4], c.xmm[0]);  // 002D1C6B mulps xmm4, xmm0
    MulPs(c.xmm[3], c.xmm[6]);  // 002D1C6E mulps xmm3, xmm6
    c.xmm[0] = c.xmm[3];  // 002D1C71 movaps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[4]);  // 002D1C74 subps xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 002D1C77 shufps xmm0, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[5]);  // 002D1C7B mulps xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 002D1C7E movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D1C81 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D1C84 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D1C88 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D1C8C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1C90 addss xmm0, xmm3
    c.xmm[3] = M128(0x82E680u);  // 002D1C94 movaps xmm3, [0x0082E680]
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 002D1C9B shufps xmm0, xmm2, 0x00
    ShufPs(c.xmm[0], c.xmm[1], 0x08u);  // 002D1C9F shufps xmm0, xmm1, 0x08
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D1CA3 cmpps xmm0, xmm3, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D1CA7 movmskps eax, xmm0
    if (((c.eax & 0xFF) & 0x7u) == 0) goto loc_002D1CCB;  // 002D1CAC jz 0x002D1CCB
loc_002D1CAE:
    c.ecx = R32(c.ebp + 0x14u);  // 002D1CAE mov ecx, [ebp+0x14]
    Push(c, c.edi);  // 002D1CB1 push edi
    Push(c, c.ecx);  // 002D1CB2 push ecx
    c.ecx = c.esi;  // 002D1CB3 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x002D1CBA);  // 002D1CB5 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002D19C6;  // 002D1CBE jnz 0x002D19C6
loc_002D1CC4:
    SetLow8(c.eax, 0u);  // 002D1CC4 xor al, al
    c.ebx = Pop(c);  // 002D1CC6 pop ebx
    c.esp = c.ebp;  // 002D1CC7 mov esp, ebp
    c.ebp = Pop(c);  // 002D1CC9 pop ebp
    return Ret(c);  // 002D1CCA ret
loc_002D1CCB:
    SetLow8(c.eax, 0x1u);  // 002D1CCB mov al, 0x01
    c.ebx = Pop(c);  // 002D1CCD pop ebx
    c.esp = c.ebp;  // 002D1CCE mov esp, ebp
    c.ebp = Pop(c);  // 002D1CD0 pop ebp
    return Ret(c);  // 002D1CD1 ret
}

// CM_RetestCachedMeshTriangle (002D1CE0)
// CM_RetestCachedMeshTriangle: the mesh's cached triangle *triangle again: the start at least 0x0083ed50 in front of
// its plane (+0x44 rows {normal, dist}), the end not in front of 0x0083eafc, the crossing point (start * de - end *
// ds, times 1 / (de - ds)) inside all three edges (limits at 0x0082e680) -> out gets the point (+0) and the plane
// (+0x10), al 1; else *triangle = -1, al 0. The rest of eax is what the game left there on each path
void CM_RetestCachedMeshTriangle(X86Context& c) {
    Push(c, c.ebp);  // 002D1CE0 push ebp
    c.ebp = c.esp;  // 002D1CE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D1CE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 002D1CE6 sub esp, 0x28
    c.ecx = R32(c.eax);  // 002D1CE9 mov ecx, [eax]
    c.edx = R32(c.ebp + 0x10u);  // 002D1CEB mov edx, [ebp+0x10]
    c.eax = R32(c.edx);  // 002D1CEE mov eax, [edx]
    Push(c, c.esi);  // 002D1CF0 push esi
    Push(c, c.edi);  // 002D1CF1 push edi
    c.edi = R32(c.ecx + 0x44u);  // 002D1CF2 mov edi, [ecx+0x44]
    c.esi = c.eax;  // 002D1CF5 mov esi, eax
    c.esi = c.esi << 4u;  // 002D1CF7 shl esi, 0x04
    c.xmm[6] = M128(c.esi + c.edi);  // 002D1CFA movaps xmm6, [esi+edi*1]
    LoadSS(c, 1, R32(c.esi + c.edi * 1 + 0xCu));  // 002D1CFE movss xmm1, dword ptr [esi+edi*1+0x0C]
    c.esi = c.esi + c.edi;  // 002D1D04 add esi, edi
    c.edi = R32(c.ebp + 0x8u);  // 002D1D06 mov edi, [ebp+0x08]
    c.xmm[2] = M128(c.edi);  // 002D1D09 movaps xmm2, [edi]
    c.edi = R32(c.ebp + 0xCu);  // 002D1D0C mov edi, [ebp+0x0C]
    c.xmm[0] = c.xmm[6];  // 002D1D0F movaps xmm0, xmm6
    MulPs(c.xmm[0], c.xmm[2]);  // 002D1D12 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002D1D15 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D1D18 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D1D1B shufps xmm4, xmm0, 0x55
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D1D1F shufps xmm3, xmm0, 0xAA
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D1D23 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1D27 addss xmm0, xmm3
    c.xmm[3] = M128(c.edi);  // 002D1D2B movaps xmm3, [edi]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D1D2E movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D1D32 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1D36 addss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D1D3A movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[6];  // 002D1D3F movaps xmm0, xmm6
    MulPs(c.xmm[0], c.xmm[3]);  // 002D1D42 mulps xmm0, xmm3
    c.xmm[4] = c.xmm[0];  // 002D1D45 movaps xmm4, xmm0
    c.xmm[5] = c.xmm[0];  // 002D1D48 movaps xmm5, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 002D1D4B shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 002D1D4F shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D1D53 addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D1D57 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002D1D5B movss xmm4, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1D61 addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 002D1D65 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83ED50u));  // 002D1D6A movss xmm0, dword ptr [0x0083ED50]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) goto loc_002D1F16;  // 002D1D75 jnbe 0x002D1F16
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002D1D7B movss xmm1, dword ptr [esp+0x20]
    if (c.xmm[1].f[0] > F(0x83EAFCu)) goto loc_002D1F16;  // 002D1D88 jnbe 0x002D1F16
    c.edx = R32(c.ecx + 0x3Cu);  // 002D1D8E mov edx, [ecx+0x3C]
    c.eax = R32(c.edx + c.eax * 4);  // 002D1D91 mov eax, [edx+eax*4]
    c.edi = R32(c.ecx + 0x34u);  // 002D1D94 mov edi, [ecx+0x34]
    c.xmm[0].u[0] = c.xmm[4].u[0];  // 002D1D97 movss xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D1D9B shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[3], c.xmm[0]);  // 002D1D9F mulps xmm3, xmm0
    c.xmm[0].u[0] = c.xmm[1].u[0];  // 002D1DA2 movss xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D1DA6 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[0]);  // 002D1DAA mulps xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002D1DAD subss xmm1, xmm4
    c.xmm[0] = c.xmm[2];  // 002D1DB1 movaps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[3]);  // 002D1DB4 subps xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 002D1DB7 movaps xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002D1DBA movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002D1DC2 divss xmm0, xmm1
    c.ecx = c.eax;  // 002D1DC6 mov ecx, eax
    c.edx = c.eax;  // 002D1DC8 mov edx, eax
    c.ecx = c.ecx >> 6u;  // 002D1DCA shr ecx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002D1DCD and edx, 0x3F
    c.ecx = c.ecx & 0x3Fu;  // 002D1DD0 and ecx, 0x3F
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D1DD3 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[0]);  // 002D1DD7 mulps xmm2, xmm0
    c.edx = c.edx << 4u;  // 002D1DDA shl edx, 0x04
    c.xmm[5] = M128(c.edx + c.edi);  // 002D1DDD movaps xmm5, [edx+edi*1]
    c.ecx = c.ecx << 4u;  // 002D1DE1 shl ecx, 0x04
    c.xmm[1] = M128(c.ecx + c.edi);  // 002D1DE4 movaps xmm1, [ecx+edi*1]
    c.edx = c.edx + c.edi;  // 002D1DE8 add edx, edi
    c.ecx = c.ecx + c.edi;  // 002D1DEA add ecx, edi
    c.xmm[0] = c.xmm[5];  // 002D1DEC movaps xmm0, xmm5
    SubPs(c.xmm[0], c.xmm[1]);  // 002D1DEF subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002D1DF2 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xC9u);  // 002D1DF5 shufps xmm4, xmm0, 0xC9
    c.xmm[3] = c.xmm[2];  // 002D1DF9 movaps xmm3, xmm2
    SubPs(c.xmm[3], c.xmm[1]);  // 002D1DFC subps xmm3, xmm1
    MulPs(c.xmm[4], c.xmm[3]);  // 002D1DFF mulps xmm4, xmm3
    c.xmm[7] = c.xmm[3];  // 002D1E02 movaps xmm7, xmm3
    ShufPs(c.xmm[7], c.xmm[3], 0xC9u);  // 002D1E05 shufps xmm7, xmm3, 0xC9
    MulPs(c.xmm[0], c.xmm[7]);  // 002D1E09 mulps xmm0, xmm7
    SubPs(c.xmm[0], c.xmm[4]);  // 002D1E0C subps xmm0, xmm4
    c.eax = c.eax >> 12u;  // 002D1E0F shr eax, 0x0C
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 002D1E12 shufps xmm0, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[6]);  // 002D1E16 mulps xmm0, xmm6
    c.eax = c.eax & 0x3Fu;  // 002D1E19 and eax, 0x3F
    c.xmm[3] = c.xmm[0];  // 002D1E1C movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D1E1F shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D1E23 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D1E26 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D1E2A addss xmm0, xmm4
    c.eax = c.eax << 4u;  // 002D1E2E shl eax, 0x04
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1E31 addss xmm0, xmm3
    c.xmm[3] = M128(c.eax + c.edi);  // 002D1E35 movaps xmm3, [eax+edi*1]
    SubPs(c.xmm[1], c.xmm[3]);  // 002D1E39 subps xmm1, xmm3
    c.xmm[6] = c.xmm[1];  // 002D1E3C movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0xC9u);  // 002D1E3F shufps xmm6, xmm1, 0xC9
    c.eax = c.eax + c.edi;  // 002D1E43 add eax, edi
    c.xmm[4] = c.xmm[2];  // 002D1E45 movaps xmm4, xmm2
    SubPs(c.xmm[4], c.xmm[3]);  // 002D1E48 subps xmm4, xmm3
    MulPs(c.xmm[6], c.xmm[4]);  // 002D1E4B mulps xmm6, xmm4
    c.xmm[7] = c.xmm[4];  // 002D1E4E movaps xmm7, xmm4
    ShufPs(c.xmm[7], c.xmm[4], 0xC9u);  // 002D1E51 shufps xmm7, xmm4, 0xC9
    c.xmm[4] = M128(c.esi);  // 002D1E55 movaps xmm4, [esi]
    MulPs(c.xmm[1], c.xmm[7]);  // 002D1E58 mulps xmm1, xmm7
    SubPs(c.xmm[1], c.xmm[6]);  // 002D1E5B subps xmm1, xmm6
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 002D1E5E shufps xmm1, xmm1, 0xC9
    MulPs(c.xmm[1], c.xmm[4]);  // 002D1E62 mulps xmm1, xmm4
    c.xmm[6] = c.xmm[1];  // 002D1E65 movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0xAAu);  // 002D1E68 shufps xmm6, xmm1, 0xAA
    c.xmm[7] = c.xmm[1];  // 002D1E6C movaps xmm7, xmm1
    ShufPs(c.xmm[7], c.xmm[1], 0x55u);  // 002D1E6F shufps xmm7, xmm1, 0x55
    SubPs(c.xmm[3], c.xmm[5]);  // 002D1E73 subps xmm3, xmm5
    M128(c.esp + 0x10u) = c.xmm[2];  // 002D1E76 movaps [esp+0x10], xmm2
    SubPs(c.xmm[2], c.xmm[5]);  // 002D1E7B subps xmm2, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 002D1E7E addss xmm1, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002D1E82 addss xmm1, xmm6
    c.xmm[5] = c.xmm[3];  // 002D1E86 movaps xmm5, xmm3
    c.xmm[6] = c.xmm[2];  // 002D1E89 movaps xmm6, xmm2
    ShufPs(c.xmm[5], c.xmm[3], 0xC9u);  // 002D1E8C shufps xmm5, xmm3, 0xC9
    ShufPs(c.xmm[6], c.xmm[2], 0xC9u);  // 002D1E90 shufps xmm6, xmm2, 0xC9
    MulPs(c.xmm[5], c.xmm[2]);  // 002D1E94 mulps xmm5, xmm2
    MulPs(c.xmm[3], c.xmm[6]);  // 002D1E97 mulps xmm3, xmm6
    c.xmm[2] = c.xmm[3];  // 002D1E9A movaps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[5]);  // 002D1E9D subps xmm2, xmm5
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 002D1EA0 shufps xmm2, xmm2, 0xC9
    MulPs(c.xmm[2], c.xmm[4]);  // 002D1EA4 mulps xmm2, xmm4
    c.xmm[3] = c.xmm[2];  // 002D1EA7 movaps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 002D1EAA movaps xmm4, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xAAu);  // 002D1EAD shufps xmm3, xmm2, 0xAA
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 002D1EB1 shufps xmm4, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002D1EB5 addss xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D1EB9 addss xmm2, xmm3
    c.xmm[3] = M128(0x82E680u);  // 002D1EBD movaps xmm3, [0x0082E680]
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 002D1EC4 shufps xmm2, xmm1, 0x00
    ShufPs(c.xmm[2], c.xmm[0], 0x08u);  // 002D1EC8 shufps xmm2, xmm0, 0x08
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002D1ECC cmpps xmm2, xmm3, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D1ED0 movmskps eax, xmm2
    if (((c.eax & 0xFF) & 0x7u) == 0) {  // 002D1ED5 jnz 0x002D1F13
        c.edx = R32(c.esi);  // 002D1ED7 mov edx, [esi]
        c.ecx = c.ebx + 0x10u;  // 002D1ED9 lea ecx, [ebx+0x10]
        W32(c.ecx, c.edx);  // 002D1EDC mov [ecx], edx
        c.eax = R32(c.esi + 0x4u);  // 002D1EDE mov eax, [esi+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 002D1EE1 mov [ecx+0x04], eax
        c.edx = R32(c.esi + 0x8u);  // 002D1EE4 mov edx, [esi+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 002D1EE7 mov [ecx+0x08], edx
        c.eax = R32(c.esi + 0xCu);  // 002D1EEA mov eax, [esi+0x0C]
        c.edx = R32(c.esp + 0x14u);  // 002D1EED mov edx, [esp+0x14]
        W32(c.ecx + 0xCu, c.eax);  // 002D1EF1 mov [ecx+0x0C], eax
        c.ecx = R32(c.esp + 0x10u);  // 002D1EF4 mov ecx, [esp+0x10]
        c.eax = R32(c.esp + 0x18u);  // 002D1EF8 mov eax, [esp+0x18]
        W32(c.ebx, c.ecx);  // 002D1EFC mov [ebx], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002D1EFE mov ecx, [esp+0x1C]
        W32(c.ebx + 0x4u, c.edx);  // 002D1F02 mov [ebx+0x04], edx
        W32(c.ebx + 0x8u, c.eax);  // 002D1F05 mov [ebx+0x08], eax
        W32(c.ebx + 0xCu, c.ecx);  // 002D1F08 mov [ebx+0x0C], ecx
        SetLow8(c.eax, 0x1u);  // 002D1F0B mov al, 0x01
        c.edi = Pop(c);  // 002D1F0D pop edi
        c.esi = Pop(c);  // 002D1F0E pop esi
        c.esp = c.ebp;  // 002D1F0F mov esp, ebp
        c.ebp = Pop(c);  // 002D1F11 pop ebp
        return Ret(c);  // 002D1F12 ret
    }
    c.edx = R32(c.ebp + 0x10u);  // 002D1F13 mov edx, [ebp+0x10]
loc_002D1F16:
    c.edi = Pop(c);  // 002D1F16 pop edi
    W32(c.edx, 0xFFFFFFFFu);  // 002D1F17 mov dword ptr [edx], 0xFFFFFFFF
    SetLow8(c.eax, 0u);  // 002D1F1D xor al, al
    c.esi = Pop(c);  // 002D1F1F pop esi
    c.esp = c.ebp;  // 002D1F20 mov esp, ebp
    c.ebp = Pop(c);  // 002D1F22 pop ebp
    return Ret(c);  // 002D1F23 ret
}

// CM_PushSphereOutOfTriangle (002D1F30)
// CM_PushSphereOutOfTriangle: a sphere (center eax, radius a0) against a triangle (corners a1..a3, plane normal
// a4), the result in ecx: the center's distance to the plane outside +-radius is a miss; else the closest point
// of the triangle (vertex, edge or face regions, all relative to the center, as in Ericson's test). A face point
// puts the center on the plane's front at the radius (center + (distance + radius) * normal); a vertex or edge
// point nearer than the radius (squared distance above 0x0083ed50) with the center behind the plane pushes the
// center away from it to the radius (the x87 square root). al 1 when pushed; the rest of eax the game's
void CM_PushSphereOutOfTriangle(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D1F30 push ebp
    c.ebp = c.esp;  // 002D1F31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D1F33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB0u;  // 002D1F36 sub esp, 0xB0
    c.edx = R32(c.ebp + 0xCu);  // 002D1F3C mov edx, [ebp+0x0C]
    c.xmm[2] = M128(c.edx);  // 002D1F3F movaps xmm2, [edx]
    c.xmm[6] = M128(c.eax);  // 002D1F42 movaps xmm6, [eax]
    c.edx = R32(c.ebp + 0x18u);  // 002D1F45 mov edx, [ebp+0x18]
    c.xmm[1] = M128(c.edx);  // 002D1F48 movaps xmm1, [edx]
    SubPs(c.xmm[2], c.xmm[6]);  // 002D1F4B subps xmm2, xmm6
    M128(c.esp + 0xA0u) = c.xmm[1];  // 002D1F4E movaps [esp+0xA0], xmm1
    c.xmm[0] = c.xmm[2];  // 002D1F56 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002D1F59 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1F5C movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 002D1F5F movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D1F62 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D1F66 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1F6A addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1F6E addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 002D1F72 movss xmm1, dword ptr [ebp+0x08]
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D1F77 movaps [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 002D1F7F movss xmm0, dword ptr [esp+0x90]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x80u) = c.xmm[6];  // 002D1F8B movaps [esp+0x80], xmm6
    M128(c.esp + 0x40u) = c.xmm[2];  // 002D1F93 movaps [esp+0x40], xmm2
    if (fa > fb) goto loc_002D2405;  // 002D1F98 jnbe 0x002D2405
    c.xmm[3] = X86Xmm{};  // 002D1F9E xorps xmm3, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002D1FA1 subss xmm3, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002D2405;  // 002D1FA8 jnbe 0x002D2405
    c.edx = R32(c.ebp + 0x10u);  // 002D1FAE mov edx, [ebp+0x10]
    c.xmm[4] = M128(c.edx);  // 002D1FB1 movaps xmm4, [edx]
    c.edx = R32(c.ebp + 0x14u);  // 002D1FB4 mov edx, [ebp+0x14]
    c.xmm[5] = M128(c.edx);  // 002D1FB7 movaps xmm5, [edx]
    c.xmm[0] = c.xmm[2];  // 002D1FBA movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 002D1FBD mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002D1FC0 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D1FC3 shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002D1FC7 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D1FCA shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1FCE addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1FD2 addss xmm0, xmm1
    M128(c.esp + 0x60u) = c.xmm[0];  // 002D1FD6 movaps [esp+0x60], xmm0
    SubPs(c.xmm[4], c.xmm[6]);  // 002D1FDB subps xmm4, xmm6
    c.xmm[0] = c.xmm[2];  // 002D1FDE movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[4]);  // 002D1FE1 mulps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 002D1FE4 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D1FE7 shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002D1FEB movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D1FEE shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D1FF2 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1FF6 addss xmm0, xmm1
    M128(c.esp + 0x50u) = c.xmm[0];  // 002D1FFA movaps [esp+0x50], xmm0
    SubPs(c.xmm[5], c.xmm[6]);  // 002D1FFF subps xmm5, xmm6
    c.xmm[0] = c.xmm[2];  // 002D2002 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[5]);  // 002D2005 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 002D2008 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 002D200B movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D200E shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D2012 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D2016 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D201A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 002D201E movss xmm1, dword ptr [esp+0x50]
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D2024 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002D2029 movss xmm0, dword ptr [esp+0x60]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 002D2032 movss xmm3, dword ptr [esp+0x10]
    M128(c.esp + 0x70u) = c.xmm[4];  // 002D2038 movaps [esp+0x70], xmm4
    M128(c.esp + 0x30u) = c.xmm[5];  // 002D203D movaps [esp+0x30], xmm5
    if (!(fa >= fb)) goto loc_002D2073;  // 002D2042 jb 0x002D2073
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002D2073;  // 002D2047 jb 0x002D2073
    c.eax = R32(c.esp + 0x40u);  // 002D2049 mov eax, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 002D204D mov edx, [esp+0x44]
    W32(c.esp + 0x10u, c.eax);  // 002D2051 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x48u);  // 002D2055 mov eax, [esp+0x48]
    W32(c.esp + 0x14u, c.edx);  // 002D2059 mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x4Cu);  // 002D205D mov edx, [esp+0x4C]
    W32(c.esp + 0x18u, c.eax);  // 002D2061 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.edx);  // 002D2065 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002D2069 movaps xmm1, [esp+0x10]
    goto loc_002D235A;  // 002D206E jmp 0x002D235A
loc_002D2073:
    c.xmm[0] = c.xmm[4];  // 002D2073 movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[4]);  // 002D2076 mulps xmm0, xmm4
    c.xmm[6] = c.xmm[0];  // 002D2079 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002D207C shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 002D2080 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002D2083 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002D2087 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D208B addss xmm0, xmm6
    M128(c.esp + 0x50u) = c.xmm[0];  // 002D208F movaps [esp+0x50], xmm0
    c.xmm[0] = c.xmm[4];  // 002D2094 movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[5]);  // 002D2097 mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 002D209A movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D209D movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002D20A0 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002D20A4 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002D20A8 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D20AC addss xmm0, xmm6
    M128(c.esp + 0x40u) = c.xmm[0];  // 002D20B0 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002D20B5 movss xmm0, dword ptr [esp+0x50]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002D20F5;  // 002D20BE jb 0x002D20F5
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 002D20C0 movss xmm6, dword ptr [esp+0x40]
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_002D20F5;  // 002D20C9 jb 0x002D20F5
    c.eax = R32(c.esp + 0x70u);  // 002D20CB mov eax, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 002D20CF mov edx, [esp+0x74]
    W32(c.esp + 0x10u, c.eax);  // 002D20D3 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x78u);  // 002D20D7 mov eax, [esp+0x78]
    W32(c.esp + 0x14u, c.edx);  // 002D20DB mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x7Cu);  // 002D20DF mov edx, [esp+0x7C]
    W32(c.esp + 0x18u, c.eax);  // 002D20E3 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.edx);  // 002D20E7 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002D20EB movaps xmm1, [esp+0x10]
    goto loc_002D2352;  // 002D20F0 jmp 0x002D2352
loc_002D20F5:
    c.xmm[0] = c.xmm[5];  // 002D20F5 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[5]);  // 002D20F8 mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 002D20FB movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D20FE movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002D2101 shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002D2105 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002D2109 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D210D addss xmm0, xmm6
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D2111 movaps [esp+0x10], xmm0
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D2116 movss xmm6, dword ptr [esp+0x10]
    fa = c.xmm[3].f[0]; fb = c.xmm[6].f[0];
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D211F movss xmm0, dword ptr [esp+0x40]
    if (!(fa >= fb)) goto loc_002D2159;  // 002D2125 jb 0x002D2159
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_002D2159;  // 002D212A jb 0x002D2159
    c.eax = R32(c.esp + 0x30u);  // 002D212C mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 002D2130 mov edx, [esp+0x34]
    W32(c.esp + 0x10u, c.eax);  // 002D2134 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x38u);  // 002D2138 mov eax, [esp+0x38]
    W32(c.esp + 0x14u, c.edx);  // 002D213C mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x3Cu);  // 002D2140 mov edx, [esp+0x3C]
    W32(c.esp + 0x18u, c.eax);  // 002D2144 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.edx);  // 002D2148 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002D214C movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[6];  // 002D2151 movaps xmm0, xmm6
    goto loc_002D2352;  // 002D2154 jmp 0x002D2352
loc_002D2159:
    LoadSS(c, 7, R32(c.esp + 0x50u));  // 002D2159 movss xmm7, dword ptr [esp+0x50]
    if (c.xmm[7].f[0] >= c.xmm[1].f[0]) {  // 002D2162 jb 0x002D2209
        LoadSS(c, 6, R32(c.esp + 0x60u));  // 002D2168 movss xmm6, dword ptr [esp+0x60]
        if (c.xmm[6].f[0] >= c.xmm[1].f[0]) {  // 002D2171 jb 0x002D2203
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002D2177 subss xmm6, xmm1
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D217B mulss xmm0, xmm6
            W32(c.esp + 0x2Cu, c.xmm[6].u[0]);  // 002D217F movss [esp+0x2C], xmm6
            c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 002D2185 subss xmm7, xmm1
            c.xmm[6] = c.xmm[3];  // 002D2189 movaps xmm6, xmm3
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002D218C mulss xmm6, xmm7
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D2190 addss xmm0, xmm6
            LoadSS(c, 6, R32(c.esp + 0x50u));  // 002D2194 movss xmm6, dword ptr [esp+0x50]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x60u));  // 002D219A mulss xmm6, [esp+0x60]
            W32(c.esp + 0xCu, c.xmm[7].u[0]);  // 002D21A0 movss [esp+0x0C], xmm7
            c.xmm[7] = c.xmm[1];  // 002D21A6 movaps xmm7, xmm1
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002D21A9 mulss xmm7, xmm1
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002D21AD subss xmm6, xmm7
            if (c.xmm[0].f[0] >= c.xmm[6].f[0]) {  // 002D21B4 jb 0x002D21F7
                LoadSS(c, 5, R32(c.esp + 0x2Cu));  // 002D21B6 movss xmm5, dword ptr [esp+0x2C]
                LoadSS(c, 3, R32(c.esp + 0xCu));  // 002D21BC movss xmm3, dword ptr [esp+0x0C]
                LoadSS(c, 1, R32(0x83EB20u));  // 002D21C2 movss xmm1, dword ptr [0x0083EB20]
                c.xmm[0] = c.xmm[5];  // 002D21CA movaps xmm0, xmm5
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D21CD addss xmm0, xmm3
                c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D21D1 divss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 002D21D5 movaps xmm0, xmm1
                c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D21D8 mulss xmm0, xmm5
                c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D21DC mulss xmm1, xmm3
                c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D21E0 movss xmm1, xmm1
                ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D21E4 shufps xmm1, xmm1, 0x00
                MulPs(c.xmm[1], c.xmm[2]);  // 002D21E8 mulps xmm1, xmm2
                ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D21EB shufps xmm0, xmm0, 0x00
                MulPs(c.xmm[0], c.xmm[4]);  // 002D21EF mulps xmm0, xmm4
                goto loc_002D2328;  // 002D21F2 jmp 0x002D2328
            }
            LoadSS(c, 7, R32(c.esp + 0x50u));  // 002D21F7 movss xmm7, dword ptr [esp+0x50]
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D21FD movss xmm0, dword ptr [esp+0x40]
        }
        LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D2203 movss xmm6, dword ptr [esp+0x10]
    }
    if (c.xmm[6].f[0] >= c.xmm[3].f[0]) {  // 002D220C jb 0x002D22B2
        LoadSS(c, 6, R32(c.esp + 0x60u));  // 002D2212 movss xmm6, dword ptr [esp+0x60]
        if (c.xmm[6].f[0] >= c.xmm[3].f[0]) {  // 002D221B jb 0x002D22AC
            LoadSS(c, 7, R32(c.esp + 0x10u));  // 002D2221 movss xmm7, dword ptr [esp+0x10]
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 002D2227 subss xmm6, xmm3
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D222B mulss xmm0, xmm6
            W32(c.esp + 0x2Cu, c.xmm[6].u[0]);  // 002D222F movss [esp+0x2C], xmm6
            c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[3].f[0];  // 002D2235 subss xmm7, xmm3
            c.xmm[6] = c.xmm[1];  // 002D2239 movaps xmm6, xmm1
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002D223C mulss xmm6, xmm7
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D2240 addss xmm0, xmm6
            LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D2244 movss xmm6, dword ptr [esp+0x10]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x60u));  // 002D224A mulss xmm6, [esp+0x60]
            W32(c.esp + 0xCu, c.xmm[7].u[0]);  // 002D2250 movss [esp+0x0C], xmm7
            c.xmm[7] = c.xmm[3];  // 002D2256 movaps xmm7, xmm3
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002D2259 mulss xmm7, xmm3
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002D225D subss xmm6, xmm7
            if (c.xmm[0].f[0] >= c.xmm[6].f[0]) {  // 002D2264 jb 0x002D22A0
                LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 002D2266 movss xmm4, dword ptr [esp+0x2C]
                LoadSS(c, 3, R32(c.esp + 0xCu));  // 002D226C movss xmm3, dword ptr [esp+0x0C]
                LoadSS(c, 1, R32(0x83EB20u));  // 002D2272 movss xmm1, dword ptr [0x0083EB20]
                c.xmm[0] = c.xmm[4];  // 002D227A movaps xmm0, xmm4
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D227D addss xmm0, xmm3
                c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D2281 divss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 002D2285 movaps xmm0, xmm1
                c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D2288 mulss xmm1, xmm3
                c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D228C movss xmm1, xmm1
                ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D2290 shufps xmm1, xmm1, 0x00
                c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D2294 mulss xmm0, xmm4
                MulPs(c.xmm[1], c.xmm[2]);  // 002D2298 mulps xmm1, xmm2
                goto loc_002D2321;  // 002D229B jmp 0x002D2321
            }
            LoadSS(c, 7, R32(c.esp + 0x50u));  // 002D22A0 movss xmm7, dword ptr [esp+0x50]
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D22A6 movss xmm0, dword ptr [esp+0x40]
        }
        LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D22AC movss xmm6, dword ptr [esp+0x10]
    }
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_002D23BB;  // 002D22B5 jb 0x002D23BB
    if (!(c.xmm[7].f[0] >= c.xmm[0].f[0])) goto loc_002D23BB;  // 002D22BE jb 0x002D23BB
    c.xmm[2] = c.xmm[6];  // 002D22C4 movaps xmm2, xmm6
    c.xmm[6] = c.xmm[7];  // 002D22C7 movaps xmm6, xmm7
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x10u));  // 002D22CA mulss xmm7, [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002D22D0 subss xmm2, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D22D4 mulss xmm1, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 002D22D8 subss xmm6, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002D22DC mulss xmm3, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002D22E0 addss xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002D22E4 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D22E7 mulss xmm1, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 002D22EB subss xmm7, xmm1
    if (!(c.xmm[3].f[0] >= c.xmm[7].f[0])) goto loc_002D23BB;  // 002D22F2 jb 0x002D23BB
    LoadSS(c, 1, R32(0x83EB20u));  // 002D22F8 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[6];  // 002D2300 movaps xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2303 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D2307 divss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002D230B movaps xmm0, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D230E mulss xmm1, xmm2
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D2312 movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D2316 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D231A mulss xmm0, xmm6
    MulPs(c.xmm[1], c.xmm[4]);  // 002D231E mulps xmm1, xmm4
loc_002D2321:
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D2321 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[5]);  // 002D2325 mulps xmm0, xmm5
loc_002D2328:
    AddPs(c.xmm[1], c.xmm[0]);  // 002D2328 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002D232B movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 002D232E mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002D2331 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002D2334 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D2337 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D233B shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D233F addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2343 addss xmm0, xmm2
    M128(c.esp + 0x30u) = c.xmm[0];  // 002D2347 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002D234C movss xmm0, dword ptr [esp+0x30]
loc_002D2352:
    c.xmm[6] = M128(c.esp + 0x80u);  // 002D2352 movaps xmm6, [esp+0x80]
loc_002D235A:
    fa = c.xmm[0].f[0]; fb = F(0x83ED50u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D2361 movss [esp+0x0C], xmm0
    if (!(fa > fb)) goto loc_002D2405;  // 002D2367 jbe 0x002D2405
    LoadSS(c, 2, R32(c.ebp + 0x8u));  // 002D236D movss xmm2, dword ptr [ebp+0x08]
    c.xmm[3] = c.xmm[2];  // 002D2372 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002D2375 mulss xmm3, xmm2
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002D2405;  // 002D237C jb 0x002D2405
    c.xmm[0] = X86Xmm{};  // 002D2382 xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_002D2405;  // 002D238D jbe 0x002D2405
    x87_push(c, double(F(c.esp + 0xCu)));  // 002D238F fld [esp+0x0C]
    SetLow8(c.eax, 0x1u);  // 002D2393 mov al, 0x01
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D2395 fsqrt
    x87_push(c, double(F(c.ebp + 0x8u)));  // 002D2397 fld [ebp+0x08]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s)); }  // 002D239A fsub st0, st1
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 002D239C fdiv st0, st1
    FstpF(c, c.esp + 0x2Cu);  // 002D239E fstp [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002D23A2 movss xmm0, dword ptr [esp+0x2C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D23A8 shufps xmm0, xmm0, 0x00
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D23AC fstp st0
    MulPs(c.xmm[0], c.xmm[1]);  // 002D23AE mulps xmm0, xmm1
    SubPs(c.xmm[6], c.xmm[0]);  // 002D23B1 subps xmm6, xmm0
    M128(c.ecx) = c.xmm[6];  // 002D23B4 movaps [ecx], xmm6
    c.esp = c.ebp;  // 002D23B7 mov esp, ebp
    c.ebp = Pop(c);  // 002D23B9 pop ebp
    return Ret(c);  // 002D23BA ret
loc_002D23BB:
    c.edx = R32(c.eax);  // 002D23BB mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 002D23BD movss xmm0, dword ptr [esp+0x90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x8u));  // 002D23C6 addss xmm0, [ebp+0x08]
    W32(c.esp + 0x30u, c.edx);  // 002D23CB mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 002D23CF mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002D23D2 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 002D23D6 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D23D9 mov eax, [eax+0x0C]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002D23DC movss xmm0, xmm0
    W32(c.esp + 0x3Cu, c.eax);  // 002D23E0 mov [esp+0x3C], eax
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D23E4 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 002D23E8 mulps xmm0, [esp+0xA0]
    W32(c.esp + 0x38u, c.edx);  // 002D23F0 mov [esp+0x38], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 002D23F4 movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[0]);  // 002D23F9 addps xmm1, xmm0
    M128(c.ecx) = c.xmm[1];  // 002D23FC movaps [ecx], xmm1
    SetLow8(c.eax, 0x1u);  // 002D23FF mov al, 0x01
    c.esp = c.ebp;  // 002D2401 mov esp, ebp
    c.ebp = Pop(c);  // 002D2403 pop ebp
    return Ret(c);  // 002D2404 ret
loc_002D2405:
    SetLow8(c.eax, 0u);  // 002D2405 xor al, al
    c.esp = c.ebp;  // 002D2407 mov esp, ebp
    c.ebp = Pop(c);  // 002D2409 pop ebp
    return Ret(c);  // 002D240A ret
}

// CM_TraceSegmentThroughCandidates (002D2B50)
// CM_TraceSegmentThroughCandidates (cdecl): nothing for a segment shorter than the bound (its squared length below
// 0x0082e6a0). Each candidate brush the segment clips (CM_ClipSegmentToBrush, which lowers *fraction) sets the surface
// flags and contents from the brush and the hit triangle to -1; a fraction then exactly 0x0083eafc (0) ends the trace.
// Then each candidate triangle whose plane has the start in front (above 0x0083ed50) and the end behind (at most
// 0x0082e6a0), whose crossing point is nearer the start than the segment is long and inside the three edges, and whose
// fraction ((start - crossing) . plane - 0x0083ec68) / (da - db) is below *fraction sets *fraction, the surface flags
// and contents from the mesh, the hit mesh and triangle. Returns eax, ecx and edx as the game's code leaves them.
void CM_TraceSegmentThroughCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D2B50 push ebp
    c.ebp = c.esp;  // 002D2B51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D2B53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 002D2B56 sub esp, 0xA4
    c.eax = R32(c.ebp + 0x10u);  // 002D2B5C mov eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0x14u);  // 002D2B5F mov ecx, [ebp+0x14]
    c.xmm[1] = M128(c.eax);  // 002D2B62 movaps xmm1, [eax]
    c.xmm[0] = M128(c.ecx);  // 002D2B65 movaps xmm0, [ecx]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D2B68 subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D2B6B mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D2B6E movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D2B71 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002D2B75 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D2B78 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2B7C addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D2B80 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E6A0u);  // 002D2B84 movaps xmm1, [0x0082E6A0]
    M128(c.esp + 0x4u) = c.xmm[0];  // 002D2B8B movaps [esp+0x04], xmm0
    { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002D2B90 cmpss xmm1, xmm0, 0x02
    Push(c, c.ebx);  // 002D2B95 push ebx
    c.ebx = R32(c.ebp + 0x18u);  // 002D2B96 mov ebx, [ebp+0x18]
    M128(c.esp + 0x68u) = c.xmm[0];  // 002D2B99 movaps [esp+0x68], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002D2B9E movss [esp+0x08], xmm1
    c.xmm[0] = M128(c.esp + 0x8u);  // 002D2BA4 movaps xmm0, [esp+0x08]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D2BA9 movmskps edx, xmm0
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 002D2BAC xor dl, 0xFF
    ua = (c.edx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 002D2BB2 push esi
    Push(c, c.edi);  // 002D2BB3 push edi
    if ((ua & ub) != 0) goto loc_002D2F83;  // 002D2BB4 jnz 0x002D2F83
    c.eax = R32(c.ebp + 0xCu);  // 002D2BBA mov eax, [ebp+0x0C]
    c.eax = R32(c.eax + 0x804u);  // 002D2BBD mov eax, [eax+0x804]
    c.edi = 0u;  // 002D2BC3 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 002D2BC7 mov [esp+0x0C], eax
    if (int32_t(ua) <= 0) goto loc_002D2C2A;  // 002D2BCB jle 0x002D2C2A
    // 002D2BCD lea ecx, [ecx] (filler)
loc_002D2BD0:
    c.ecx = R32(c.ebp + 0xCu);  // 002D2BD0 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx + 0x800u);  // 002D2BD3 mov edx, [ecx+0x800]
    c.esi = R32(c.edx + c.edi * 4);  // 002D2BD9 mov esi, [edx+edi*4]
    c.eax = R32(c.ebp + 0x14u);  // 002D2BDC mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x10u);  // 002D2BDF mov ecx, [ebp+0x10]
    Push(c, c.ebx);  // 002D2BE2 push ebx
    Push(c, c.esi);  // 002D2BE3 push esi
    Push(c, c.eax);  // 002D2BE4 push eax
    Push(c, c.ecx);  // 002D2BE5 push ecx
    CallAt(c, 0x002CC0E0, 0x002D2BEB);  // 002D2BE6 call 0x002CC0E0
    c.esp = c.esp + 0x10u;  // 002D2BEB add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 002D2BF0 jz 0x002D2C21
        c.edx = R32(c.esi + 0x4u);  // 002D2BF2 mov edx, [esi+0x04]
        c.eax = R32(c.ebp + 0x1Cu);  // 002D2BF5 mov eax, [ebp+0x1C]
        W32(c.eax, c.edx);  // 002D2BF8 mov [eax], edx
        c.ecx = R32(c.esi + 0x8u);  // 002D2BFA mov ecx, [esi+0x08]
        c.edx = R32(c.ebp + 0x20u);  // 002D2BFD mov edx, [ebp+0x20]
        W32(c.edx, c.ecx);  // 002D2C00 mov [edx], ecx
        LoadSS(c, 0, R32(c.ebx));  // 002D2C02 movss xmm0, dword ptr [ebx]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002D2C0D lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(0x9507E0u, 0xFFFFFFFFu);  // 002D2C11 mov dword ptr [0x009507E0], 0xFFFFFFFF
        if (!EvenParity(ua & ub)) goto loc_002D2F83;  // 002D2C1B jnp 0x002D2F83
    }
    c.eax = R32(c.esp + 0xCu);  // 002D2C21 mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002D2C25 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002D2BD0;  // 002D2C28 jl 0x002D2BD0
loc_002D2C2A:
    c.eax = R32(c.ebp + 0x8u);  // 002D2C2A mov eax, [ebp+0x08]
    c.eax = R32(c.eax + 0x1004u);  // 002D2C2D mov eax, [eax+0x1004]
    c.edi = 0u;  // 002D2C33 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 002D2C37 mov [esp+0x0C], eax
    if (int32_t(ua) <= 0) goto loc_002D2F83;  // 002D2C3B jle 0x002D2F83
loc_002D2C41:
    c.ecx = R32(c.ebp + 0x8u);  // 002D2C41 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx + 0x1000u);  // 002D2C44 mov edx, [ecx+0x1000]
    c.esi = R32(c.edx + c.edi * 8 + 0x4u);  // 002D2C4A mov esi, [edx+edi*8+0x04]
    c.ecx = c.edx + c.edi * 8;  // 002D2C4E lea ecx, [edx+edi*8]
    c.edx = R32(c.ecx);  // 002D2C51 mov edx, [ecx]
    c.ebx = R32(c.edx + 0x44u);  // 002D2C53 mov ebx, [edx+0x44]
    c.eax = c.esi;  // 002D2C56 mov eax, esi
    c.eax = c.eax << 4u;  // 002D2C58 shl eax, 0x04
    c.ebx = c.ebx + c.eax;  // 002D2C5B add ebx, eax
    c.eax = R32(c.ebx);  // 002D2C5D mov eax, [ebx]
    W32(c.esp + 0x50u, c.eax);  // 002D2C5F mov [esp+0x50], eax
    c.eax = R32(c.ebx + 0x4u);  // 002D2C63 mov eax, [ebx+0x04]
    W32(c.esp + 0x54u, c.eax);  // 002D2C66 mov [esp+0x54], eax
    c.eax = R32(c.ebx + 0x8u);  // 002D2C6A mov eax, [ebx+0x08]
    W32(c.esp + 0x58u, c.eax);  // 002D2C6D mov [esp+0x58], eax
    c.eax = R32(c.ebx + 0xCu);  // 002D2C71 mov eax, [ebx+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 002D2C74 mov [esp+0x5C], eax
    c.xmm[5] = M128(c.esp + 0x50u);  // 002D2C78 movaps xmm5, [esp+0x50]
    c.eax = R32(c.ebp + 0x10u);  // 002D2C7D mov eax, [ebp+0x10]
    c.xmm[1] = M128(c.eax);  // 002D2C80 movaps xmm1, [eax]
    c.eax = R32(c.ebp + 0x14u);  // 002D2C83 mov eax, [ebp+0x14]
    c.xmm[0] = c.xmm[5];  // 002D2C86 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 002D2C89 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002D2C8C movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D2C8F movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D2C92 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D2C96 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D2C9A addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D2C9E addss xmm0, xmm3
    c.xmm[3] = M128(c.eax);  // 002D2CA2 movaps xmm3, [eax]
    c.xmm[2] = c.xmm[5];  // 002D2CA5 movaps xmm2, xmm5
    ShufPs(c.xmm[2], c.xmm[5], 0xFFu);  // 002D2CA8 shufps xmm2, xmm5, 0xFF
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2CAC addss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002D2CB0 movaps xmm4, xmm0
    c.xmm[0] = c.xmm[5];  // 002D2CB3 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[3]);  // 002D2CB6 mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 002D2CB9 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D2CBC movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002D2CBF shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002D2CC3 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002D2CC7 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D2CCB addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2CCF addss xmm0, xmm2
    M128(c.esp + 0x60u) = c.xmm[4];  // 002D2CD3 movaps [esp+0x60], xmm4
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 002D2CD8 movss xmm2, dword ptr [esp+0x60]
    fa = c.xmm[2].f[0]; fb = F(0x83ED50u);
    M128(c.esp + 0x80u) = c.xmm[0];  // 002D2CE5 movaps [esp+0x80], xmm0
    if (!(fa > fb)) goto loc_002D2F76;  // 002D2CED jbe 0x002D2F76
    c.xmm[2] = M128(0x82E6A0u);  // 002D2CF3 movaps xmm2, [0x0082E6A0]
    c.xmm[6] = c.xmm[0];  // 002D2CFA movaps xmm6, xmm0
    M128(c.esp + 0x30u) = c.xmm[2];  // 002D2CFD movaps [esp+0x30], xmm2
    { c.xmm[6].u[0] = sse_cmp(c.xmm[6].f[0], c.xmm[2].f[0], 2); }  // 002D2D02 cmpss xmm6, xmm2, 0x02
    W32(c.esp + 0x30u, c.xmm[6].u[0]);  // 002D2D07 movss [esp+0x30], xmm6
    c.xmm[2] = M128(c.esp + 0x30u);  // 002D2D0D movaps xmm2, [esp+0x30]
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D2D12 movmskps eax, xmm2
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_002D2F76;  // 002D2D17 jz 0x002D2F76
    c.xmm[2] = c.xmm[0];  // 002D2D1D movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002D2D20 subss xmm2, xmm4
    c.xmm[6] = c.xmm[4];  // 002D2D24 movaps xmm6, xmm4
    ShufPs(c.xmm[6], c.xmm[4], 0x00u);  // 002D2D27 shufps xmm6, xmm4, 0x00
    c.xmm[4] = c.xmm[0];  // 002D2D2B movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 002D2D2E shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[1];  // 002D2D32 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[4]);  // 002D2D35 mulps xmm0, xmm4
    MulPs(c.xmm[3], c.xmm[6]);  // 002D2D38 mulps xmm3, xmm6
    SubPs(c.xmm[0], c.xmm[3]);  // 002D2D3B subps xmm0, xmm3
    c.xmm[3] = c.xmm[2];  // 002D2D3E movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x00u);  // 002D2D41 shufps xmm3, xmm2, 0x00
    DivPs(c.xmm[0], c.xmm[3]);  // 002D2D45 divps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002D2D48 movaps xmm3, xmm0
    SubPs(c.xmm[1], c.xmm[3]);  // 002D2D4B subps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002D2D4E movaps xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 002D2D51 movaps [esp+0x30], xmm0
    MulPs(c.xmm[0], c.xmm[0]);  // 002D2D56 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D2D59 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D2D5C movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D2D5F shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D2D63 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2D67 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D2D6B addss xmm0, xmm1
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D2D6F movaps [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002D2D77 movss xmm0, dword ptr [esp+0x70]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_002D2F76;  // 002D2D85 jbe 0x002D2F76
    c.eax = R32(c.edx + 0x3Cu);  // 002D2D8B mov eax, [edx+0x3C]
    c.eax = R32(c.eax + c.esi * 4);  // 002D2D8E mov eax, [eax+esi*4]
    c.edx = R32(c.edx + 0x34u);  // 002D2D91 mov edx, [edx+0x34]
    c.esi = c.eax;  // 002D2D94 mov esi, eax
    c.esi = c.esi & 0x3Fu;  // 002D2D96 and esi, 0x3F
    c.esi = c.esi << 4u;  // 002D2D99 shl esi, 0x04
    c.esi = c.esi + c.edx;  // 002D2D9C add esi, edx
    c.ebx = R32(c.esi);  // 002D2D9E mov ebx, [esi]
    W32(c.esp + 0x20u, c.ebx);  // 002D2DA0 mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002D2DA4 mov ebx, [esi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002D2DA7 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002D2DAB mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002D2DAE mov esi, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 002D2DB1 mov [esp+0x2C], esi
    c.esi = c.eax;  // 002D2DB5 mov esi, eax
    c.esi = c.esi >> 6u;  // 002D2DB7 shr esi, 0x06
    c.esi = c.esi & 0x3Fu;  // 002D2DBA and esi, 0x3F
    c.esi = c.esi << 4u;  // 002D2DBD shl esi, 0x04
    c.esi = c.esi + c.edx;  // 002D2DC0 add esi, edx
    W32(c.esp + 0x28u, c.ebx);  // 002D2DC2 mov [esp+0x28], ebx
    c.ebx = R32(c.esi);  // 002D2DC6 mov ebx, [esi]
    c.xmm[0] = M128(c.esp + 0x20u);  // 002D2DC8 movaps xmm0, [esp+0x20]
    c.eax = c.eax >> 12u;  // 002D2DCD shr eax, 0x0C
    W32(c.esp + 0x40u, c.ebx);  // 002D2DD0 mov [esp+0x40], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002D2DD4 mov ebx, [esi+0x04]
    c.eax = c.eax & 0x3Fu;  // 002D2DD7 and eax, 0x3F
    W32(c.esp + 0x44u, c.ebx);  // 002D2DDA mov [esp+0x44], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002D2DDE mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002D2DE1 mov esi, [esi+0x0C]
    c.eax = c.eax << 4u;  // 002D2DE4 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002D2DE7 add eax, edx
    c.edx = R32(c.eax);  // 002D2DE9 mov edx, [eax]
    W32(c.esp + 0x48u, c.ebx);  // 002D2DEB mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.esi);  // 002D2DEF mov [esp+0x4C], esi
    c.xmm[2] = M128(c.esp + 0x40u);  // 002D2DF3 movaps xmm2, [esp+0x40]
    SubPs(c.xmm[0], c.xmm[2]);  // 002D2DF8 subps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002D2DFB movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xC9u);  // 002D2DFE shufps xmm4, xmm0, 0xC9
    c.xmm[1] = c.xmm[3];  // 002D2E02 movaps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[2]);  // 002D2E05 subps xmm1, xmm2
    MulPs(c.xmm[4], c.xmm[1]);  // 002D2E08 mulps xmm4, xmm1
    c.xmm[6] = c.xmm[1];  // 002D2E0B movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0xC9u);  // 002D2E0E shufps xmm6, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[6]);  // 002D2E12 mulps xmm0, xmm6
    SubPs(c.xmm[0], c.xmm[4]);  // 002D2E15 subps xmm0, xmm4
    W32(c.esp + 0x10u, c.edx);  // 002D2E18 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002D2E1C mov edx, [eax+0x04]
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 002D2E1F shufps xmm0, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[5]);  // 002D2E23 mulps xmm0, xmm5
    W32(c.esp + 0x14u, c.edx);  // 002D2E26 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 002D2E2A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D2E2D mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 002D2E30 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D2E33 shufps xmm1, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D2E37 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D2E3A shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D2E3E addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D2E42 addss xmm0, xmm1
    W32(c.esp + 0x18u, c.edx);  // 002D2E46 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002D2E4A mov [esp+0x1C], eax
    c.xmm[4] = M128(c.esp + 0x10u);  // 002D2E4E movaps xmm4, [esp+0x10]
    SubPs(c.xmm[2], c.xmm[4]);  // 002D2E53 subps xmm2, xmm4
    c.xmm[6] = c.xmm[2];  // 002D2E56 movaps xmm6, xmm2
    ShufPs(c.xmm[6], c.xmm[2], 0xC9u);  // 002D2E59 shufps xmm6, xmm2, 0xC9
    c.xmm[1] = c.xmm[3];  // 002D2E5D movaps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[4]);  // 002D2E60 subps xmm1, xmm4
    c.xmm[7] = c.xmm[1];  // 002D2E63 movaps xmm7, xmm1
    MulPs(c.xmm[6], c.xmm[1]);  // 002D2E66 mulps xmm6, xmm1
    ShufPs(c.xmm[7], c.xmm[1], 0xC9u);  // 002D2E69 shufps xmm7, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[7]);  // 002D2E6D mulps xmm2, xmm7
    c.xmm[1] = c.xmm[2];  // 002D2E70 movaps xmm1, xmm2
    SubPs(c.xmm[1], c.xmm[6]);  // 002D2E73 subps xmm1, xmm6
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 002D2E76 shufps xmm1, xmm1, 0xC9
    MulPs(c.xmm[1], c.xmm[5]);  // 002D2E7A mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 002D2E7D movaps xmm2, xmm1
    c.xmm[6] = c.xmm[1];  // 002D2E80 movaps xmm6, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 002D2E83 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 002D2E87 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002D2E8B addss xmm1, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D2E8F addss xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D2E93 movaps xmm2, [esp+0x20]
    SubPs(c.xmm[3], c.xmm[2]);  // 002D2E98 subps xmm3, xmm2
    SubPs(c.xmm[4], c.xmm[2]);  // 002D2E9B subps xmm4, xmm2
    c.xmm[2] = c.xmm[4];  // 002D2E9E movaps xmm2, xmm4
    ShufPs(c.xmm[4], c.xmm[2], 0xC9u);  // 002D2EA1 shufps xmm4, xmm2, 0xC9
    MulPs(c.xmm[4], c.xmm[3]);  // 002D2EA5 mulps xmm4, xmm3
    c.xmm[6] = c.xmm[3];  // 002D2EA8 movaps xmm6, xmm3
    ShufPs(c.xmm[6], c.xmm[3], 0xC9u);  // 002D2EAB shufps xmm6, xmm3, 0xC9
    MulPs(c.xmm[2], c.xmm[6]);  // 002D2EAF mulps xmm2, xmm6
    SubPs(c.xmm[2], c.xmm[4]);  // 002D2EB2 subps xmm2, xmm4
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 002D2EB5 shufps xmm2, xmm2, 0xC9
    MulPs(c.xmm[2], c.xmm[5]);  // 002D2EB9 mulps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 002D2EBC movaps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 002D2EBF movaps xmm4, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xAAu);  // 002D2EC2 shufps xmm3, xmm2, 0xAA
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 002D2EC6 shufps xmm4, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002D2ECA addss xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D2ECE addss xmm2, xmm3
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 002D2ED2 shufps xmm2, xmm1, 0x00
    ShufPs(c.xmm[2], c.xmm[0], 0x08u);  // 002D2ED6 shufps xmm2, xmm0, 0x08
    { uint32_t ea = (uint32_t)(0x82E680u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002D2EDA cmpps xmm2, [0x0082E680], 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D2EE2 movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x7u) != 0) goto loc_002D2F76;  // 002D2EE8 jnz 0x002D2F76
    c.xmm[0] = M128(c.esp + 0x30u);  // 002D2EEE movaps xmm0, [esp+0x30]
    c.eax = R32(c.ebp + 0x18u);  // 002D2EF3 mov eax, [ebp+0x18]
    MulPs(c.xmm[0], c.xmm[5]);  // 002D2EF6 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 002D2EF9 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D2EFC shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002D2F00 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D2F03 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2F07 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D2F0B addss xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x60u);  // 002D2F0F movaps xmm1, [esp+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x80u);  // 002D2F14 subss xmm1, [esp+0x80]
    c.xmm[2] = c.xmm[1];  // 002D2F1D movaps xmm2, xmm1
    LoadSS(c, 1, R32(0x83EC68u));  // 002D2F20 movss xmm1, dword ptr [0x0083EC68]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D2F28 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002D2F2C subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 002D2F30 movss xmm1, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002D2F34 divss xmm0, xmm2
    M128(c.esp + 0xA0u) = c.xmm[0];  // 002D2F38 movaps [esp+0xA0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002D2F40 movss xmm0, dword ptr [esp+0xA0]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002D2F76;  // 002D2F4C jbe 0x002D2F76
    W32(c.eax, c.xmm[0].u[0]);  // 002D2F4E movss [eax], xmm0
    c.eax = R32(c.ecx);  // 002D2F52 mov eax, [ecx]
    c.edx = R32(c.eax + 0x4u);  // 002D2F54 mov edx, [eax+0x04]
    c.eax = R32(c.ebp + 0x1Cu);  // 002D2F57 mov eax, [ebp+0x1C]
    W32(c.eax, c.edx);  // 002D2F5A mov [eax], edx
    c.edx = R32(c.ecx);  // 002D2F5C mov edx, [ecx]
    c.eax = R32(c.edx + 0x8u);  // 002D2F5E mov eax, [edx+0x08]
    c.edx = R32(c.ebp + 0x20u);  // 002D2F61 mov edx, [ebp+0x20]
    W32(c.edx, c.eax);  // 002D2F64 mov [edx], eax
    c.eax = R32(c.ecx);  // 002D2F66 mov eax, [ecx]
    c.ecx = R32(c.ecx + 0x4u);  // 002D2F68 mov ecx, [ecx+0x04]
    W32(0x94CB9Cu, c.eax);  // 002D2F6B mov [0x0094CB9C], eax
    W32(0x9507E0u, c.ecx);  // 002D2F70 mov [0x009507E0], ecx
loc_002D2F76:
    c.eax = R32(c.esp + 0xCu);  // 002D2F76 mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002D2F7A inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002D2C41;  // 002D2F7D jl 0x002D2C41
loc_002D2F83:
    c.edi = Pop(c);  // 002D2F83 pop edi
    c.esi = Pop(c);  // 002D2F84 pop esi
    c.ebx = Pop(c);  // 002D2F85 pop ebx
    c.esp = c.ebp;  // 002D2F86 mov esp, ebp
    c.ebp = Pop(c);  // 002D2F88 pop ebp
    return Ret(c);  // 002D2F89 ret
}

// CM_SightTraceRayThroughWorldTrees (002D2F90)
// CM_SightTraceRayThroughWorldTrees: the sight (any hit) version of the world trees' ray walk. A segment shorter
// than sqrt(0x0083eb94) hits nothing. Each world tree (0x0095f4fc: +0xc count, +0x10 the trees) whose bounds (+0x40
// mins, +0x50 maxs) meet the segment's bounds and that the segment crosses (CM_SegmentOverlapsBox) has its quad tree
// cells along the segment gathered (0x002c6bf0 into the 0x30-byte list at 0x009638c0, count 0x00960030). Each cell's
// objects (+4 word indexes: brushes of 0x50 bytes at tree +0x34 below +0x30, meshes of 0x40 at +0x3c above) not yet
// marked with the checkcount (clip map +0x60) and in the content mask (+0xf8) are marked; one whose box (center +0x10,
// half size +0x20) misses the clipped bounds ends the cell when the segment's maxs x less its mins x is not at least
// 0x0082e6a0; else one the segment crosses is a brush (type 9) the box trace takes below the fraction 1, or a mesh
// CM_SegmentCrossesMesh (0x002d1980) finds crossed: it goes to 0x0094cba0 and the answer is 1. The game's al over what
// eax last held; the vectors in the game's own aligned frame
void CM_SightTraceRayThroughWorldTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D2F90 push ebp
    c.ebp = c.esp;  // 002D2F91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D2F93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xF4u;  // 002D2F96 sub esp, 0xF4
    c.ecx = R32(c.ebp + 0x10u);  // 002D2F9C mov ecx, [ebp+0x10]
    c.eax = R32(c.ebp + 0xCu);  // 002D2F9F mov eax, [ebp+0x0C]
    c.xmm[2] = M128(c.ecx);  // 002D2FA2 movaps xmm2, [ecx]
    c.xmm[1] = M128(c.eax);  // 002D2FA5 movaps xmm1, [eax]
    c.xmm[0] = c.xmm[2];  // 002D2FA8 movaps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 002D2FAB subps xmm0, xmm1
    M128(c.esp + 0xC4u) = c.xmm[0];  // 002D2FAE movaps [esp+0xC4], xmm0
    MulPs(c.xmm[0], c.xmm[0]);  // 002D2FB6 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 002D2FB9 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D2FBC movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D2FBF shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D2FC3 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D2FC7 addss xmm0, xmm4
    Push(c, c.ebx);  // 002D2FCB push ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D2FCC addss xmm0, xmm3
    M128(c.esp + 0x38u) = c.xmm[0];  // 002D2FD0 movaps [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB94u));  // 002D2FD5 movss xmm0, dword ptr [0x0083EB94]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x38u);
    Push(c, c.esi);  // 002D2FE2 push esi
    Push(c, c.edi);  // 002D2FE3 push edi
    if (fa > fb) goto loc_002D3349;  // 002D2FE4 jnbe 0x002D3349
    c.edi = R32(0x95F4FCu);  // 002D2FEA mov edi, [0x0095F4FC]
    c.eax = R32(c.edi + 0xCu);  // 002D2FF0 mov eax, [edi+0x0C]
    ua = c.eax;
    c.edx = R32(0x95F6B8u);  // 002D2FF5 mov edx, [0x0095F6B8]
    c.xmm[3] = c.xmm[1];  // 002D2FFB movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_min(a, b); } }  // 002D2FFE minps xmm3, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D3001 maxps xmm1, xmm2
    M128(c.esp + 0x80u) = c.xmm[3];  // 002D3004 movaps [esp+0x80], xmm3
    M128(c.esp + 0x70u) = c.xmm[1];  // 002D300C movaps [esp+0x70], xmm1
    W32(c.esp + 0x28u, c.edx);  // 002D3011 mov [esp+0x28], edx
    W32(c.esp + 0x20u, 0x0u);  // 002D3015 mov dword ptr [esp+0x20], 0x00
    if (int32_t(ua) <= 0) goto loc_002D3349;  // 002D301D jle 0x002D3349
    W32(c.esp + 0x14u, 0x10u);  // 002D3023 mov dword ptr [esp+0x14], 0x10
    goto loc_002D3035;  // 002D302B jmp 0x002D3035
loc_002D302D:
    c.xmm[3] = M128(c.esp + 0x80u);  // 002D302D movaps xmm3, [esp+0x80]
loc_002D3035:
    c.eax = R32(c.esp + 0x14u);  // 002D3035 mov eax, [esp+0x14]
    c.ebx = R32(c.eax + c.edi * 1);  // 002D3039 mov ebx, [eax+edi*1]
    c.xmm[1] = M128(c.ebx + 0x40u);  // 002D303C movaps xmm1, [ebx+0x40]
    c.xmm[0] = M128(c.ebx + 0x50u);  // 002D3040 movaps xmm0, [ebx+0x50]
    c.ecx = c.ebx + 0x40u;  // 002D3044 lea ecx, [ebx+0x40]
    c.eax = c.ebx + 0x50u;  // 002D3047 lea eax, [ebx+0x50]
    M128(c.esp + 0x60u) = c.xmm[1];  // 002D304A movaps [esp+0x60], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002D304F subps xmm1, [esp+0x70]
    SubPs(c.xmm[3], c.xmm[0]);  // 002D3054 subps xmm3, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D3057 maxps xmm1, xmm3
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002D305A cmpps xmm1, [0x0082E3C0], 0x01
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002D3062 movmskps edx, xmm1
    c.edx = c.edx & 0x7u;  // 002D3065 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    M128(c.esp + 0xC0u) = c.xmm[0];  // 002D306B movaps [esp+0xC0], xmm0
    if (ua != ub) goto loc_002D332A;  // 002D3073 jnz 0x002D332A
    c.esi = R32(c.ebp + 0xCu);  // 002D3079 mov esi, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 002D307C mov edx, [ebp+0x10]
    Push(c, c.eax);  // 002D307F push eax
    c.eax = c.esi;  // 002D3080 mov eax, esi
    CallAt(c, 0x002C0D80, 0x002D3087);  // 002D3082 call 0x002C0D80
    c.esp = c.esp + 0x4u;  // 002D3087 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_002D332A;  // 002D308C jz 0x002D332A
    c.xmm[0] = M128(c.esp + 0x80u);  // 002D3092 movaps xmm0, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D309A maxps xmm0, [esp+0x60]
    W32(0x960030u, 0x0u);  // 002D309F mov dword ptr [0x00960030], 0x00
    W32(0x960034u, 0x9638C0u);  // 002D30A9 mov dword ptr [0x00960034], 0x9638C0
    c.eax = R32(c.ebx + 0x20u);  // 002D30B3 mov eax, [ebx+0x20]
    Push(c, c.eax);  // 002D30B6 push eax
    c.ecx = c.ebx + 0x10u;  // 002D30B7 lea ecx, [ebx+0x10]
    Push(c, c.ecx);  // 002D30BA push ecx
    Push(c, c.edx);  // 002D30BB push edx
    Push(c, c.esi);  // 002D30BC push esi
    M128(c.esp + 0xA0u) = c.xmm[0];  // 002D30BD movaps [esp+0xA0], xmm0
    c.xmm[0] = M128(c.esp + 0x80u);  // 002D30C5 movaps xmm0, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002D30CD minps xmm0, [esp+0xD0]
    Push(c, 0x0u);  // 002D30D5 push 0x00
    Push(c, c.ebx);  // 002D30D7 push ebx
    M128(c.esp + 0xC8u) = c.xmm[0];  // 002D30D8 movaps [esp+0xC8], xmm0
    CallAt(c, 0x002C6BF0, 0x002D30E5);  // 002D30E0 call 0x002C6BF0
    c.ecx = R32(0x960030u);  // 002D30E5 mov ecx, [0x00960030]
    c.eax = 0u;  // 002D30EB xor eax, eax
    c.esp = c.esp + 0x18u;  // 002D30ED add esp, 0x18
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002D30F2 mov [esp+0x1C], eax
    if (ua <= ub) goto loc_002D332A;  // 002D30F6 jbe 0x002D332A
    W32(c.esp + 0x10u, c.eax);  // 002D30FC mov [esp+0x10], eax
loc_002D3100:
    c.edx = R32(0x960034u);  // 002D3100 mov edx, [0x00960034]
    c.eax = R32(c.esp + 0x10u);  // 002D3106 mov eax, [esp+0x10]
    c.eax = R32(c.eax + c.edx * 1);  // 002D310A mov eax, [eax+edx*1]
    c.edx = R32(c.eax);  // 002D310D mov edx, [eax]
    c.ecx = 0u;  // 002D310F xor ecx, ecx
    ua = c.edx;
    W32(c.esp + 0x24u, c.eax);  // 002D3113 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 002D3117 mov [esp+0x2C], edx
    W32(c.esp + 0x18u, c.ecx);  // 002D311B mov [esp+0x18], ecx
    if (int32_t(ua) <= 0) goto loc_002D3302;  // 002D311F jle 0x002D3302
    goto loc_002D3130;  // 002D3125 jmp 0x002D3130
loc_002D3127:
    c.eax = R32(c.esp + 0x24u);  // 002D3127 mov eax, [esp+0x24]
    goto loc_002D3130;  // 002D312B jmp 0x002D3130
loc_002D3130:
    c.edx = R32(c.eax + 0x4u);  // 002D3130 mov edx, [eax+0x04]
    c.esi = uint32_t(R16(c.edx + c.ecx * 2));  // 002D3133 movzx esi, word ptr [edx+ecx*2]
    c.eax = R32(c.ebx + 0x30u);  // 002D3137 mov eax, [ebx+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002D313C jnl 0x002D3149
        c.eax = R32(c.ebx + 0x34u);  // 002D313E mov eax, [ebx+0x34]
        c.esi = c.esi + c.esi * 4;  // 002D3141 lea esi, [esi+esi*4]
        c.esi = c.esi << 4u;  // 002D3144 shl esi, 0x04
        goto loc_002D3151;  // 002D3147 jmp 0x002D3151
    }
    c.esi = c.esi - c.eax;  // 002D3149 sub esi, eax
    c.eax = R32(c.ebx + 0x3Cu);  // 002D314B mov eax, [ebx+0x3C]
    c.esi = c.esi << 6u;  // 002D314E shl esi, 0x06
loc_002D3151:
    c.ecx = R32(c.esi + c.eax * 1 + 0xCu);  // 002D3151 mov ecx, [esi+eax*1+0x0C]
    c.esi = c.esi + c.eax;  // 002D3155 add esi, eax
    c.eax = R32(c.esp + 0x28u);  // 002D3157 mov eax, [esp+0x28]
    c.eax = R32(c.eax + 0x60u);  // 002D315B mov eax, [eax+0x60]
    if (c.ecx == c.eax) goto loc_002D32ED;  // 002D3160 jz 0x002D32ED
    c.edi = R32(c.ebp + 0x8u);  // 002D3166 mov edi, [ebp+0x08]
    c.ecx = R32(c.esi + 0x8u);  // 002D3169 mov ecx, [esi+0x08]
    if ((R32(c.edi + 0xF8u) & c.ecx) == 0) goto loc_002D32ED;  // 002D3172 jz 0x002D32ED
    c.edx = R32(c.esi + 0x20u);  // 002D3178 mov edx, [esi+0x20]
    c.ecx = R32(c.esi + 0x28u);  // 002D317B mov ecx, [esi+0x28]
    c.xmm[1] = M128(c.esi + 0x20u);  // 002D317E movaps xmm1, [esi+0x20]
    c.xmm[0] = M128(c.esi + 0x10u);  // 002D3182 movaps xmm0, [esi+0x10]
    W32(c.esi + 0xCu, c.eax);  // 002D3186 mov [esi+0x0C], eax
    c.eax = R32(c.esi + 0x24u);  // 002D3189 mov eax, [esi+0x24]
    W32(c.esp + 0x30u, c.edx);  // 002D318C mov [esp+0x30], edx
    c.edx = R32(c.esi + 0x2Cu);  // 002D3190 mov edx, [esi+0x2C]
    W32(c.esp + 0x34u, c.eax);  // 002D3193 mov [esp+0x34], eax
    c.eax = R32(c.esi + 0x10u);  // 002D3197 mov eax, [esi+0x10]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D319A subps xmm0, xmm1
    W32(c.esp + 0x38u, c.ecx);  // 002D319D mov [esp+0x38], ecx
    c.ecx = R32(c.esi + 0x14u);  // 002D31A1 mov ecx, [esi+0x14]
    W32(c.esp + 0x3Cu, c.edx);  // 002D31A4 mov [esp+0x3C], edx
    c.edx = R32(c.esi + 0x18u);  // 002D31A8 mov edx, [esi+0x18]
    c.xmm[2] = M128(c.esp + 0x30u);  // 002D31AB movaps xmm2, [esp+0x30]
    W32(c.esp + 0x50u, c.eax);  // 002D31B0 mov [esp+0x50], eax
    c.eax = R32(c.esi + 0x1Cu);  // 002D31B4 mov eax, [esi+0x1C]
    W32(c.esp + 0x54u, c.ecx);  // 002D31B7 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 002D31BB mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 002D31BF mov [esp+0x5C], eax
    c.xmm[1] = M128(c.esp + 0x50u);  // 002D31C3 movaps xmm1, [esp+0x50]
    AddPs(c.xmm[1], c.xmm[2]);  // 002D31C8 addps xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x90u);  // 002D31CB movaps xmm2, [esp+0x90]
    M128(c.esp + 0xA0u) = c.xmm[1];  // 002D31D3 movaps [esp+0xA0], xmm1
    SubPs(c.xmm[2], c.xmm[1]);  // 002D31DB subps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002D31DE movaps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002D31E1 subps xmm1, [esp+0xB0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D31E9 maxps xmm1, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002D31EC cmpps xmm1, [0x0082E3C0], 0x01
    { c.ecx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002D31F4 movmskps ecx, xmm1
    c.ecx = c.ecx & 0x7u;  // 002D31F7 and ecx, 0x07
    ua = (c.ecx & 0xFF); ub = 0x7u;
    M128(c.esp + 0x40u) = c.xmm[0];  // 002D31FD movaps [esp+0x40], xmm0
    if (ua != ub) {  // 002D3202 jz 0x002D323C
        c.xmm[1] = M128(c.esp + 0x70u);  // 002D3204 movaps xmm1, [esp+0x70]
        SubPs(c.xmm[1], c.xmm[0]);  // 002D3209 subps xmm1, xmm0
        c.xmm[0] = M128(0x82E6A0u);  // 002D320C movaps xmm0, [0x0082E6A0]
        M128(c.esp + 0x60u) = c.xmm[1];  // 002D3213 movaps [esp+0x60], xmm1
        { c.xmm[0].u[0] = sse_cmp(c.xmm[0].f[0], c.xmm[1].f[0], 2); }  // 002D3218 cmpss xmm0, xmm1, 0x02
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002D321D movss [esp+0x60], xmm0
        c.xmm[0] = M128(c.esp + 0x60u);  // 002D3223 movaps xmm0, [esp+0x60]
        { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D3228 movmskps edx, xmm0
        SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 002D322B xor dl, 0xFF
        if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_002D3302;  // 002D3231 jnz 0x002D3302
        goto loc_002D32ED;  // 002D3237 jmp 0x002D32ED
    }
    c.edx = R32(c.ebp + 0x10u);  // 002D323C mov edx, [ebp+0x10]
    c.eax = c.esp + 0xA0u;  // 002D323F lea eax, [esp+0xA0]
    Push(c, c.eax);  // 002D3246 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002D3247 mov eax, [ebp+0x0C]
    c.ecx = c.esp + 0x44u;  // 002D324A lea ecx, [esp+0x44]
    CallAt(c, 0x002C0D80, 0x002D3253);  // 002D324E call 0x002C0D80
    c.esp = c.esp + 0x4u;  // 002D3253 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_002D32ED;  // 002D3258 jz 0x002D32ED
    c.edx = R32(c.esi);  // 002D325E mov edx, [esi]
    c.ecx = c.esi;  // 002D3260 mov ecx, esi
    CallAt(c, R32(c.edx + 0x20u), 0x002D3265);  // 002D3262 call [edx+0x20]
    if (c.eax != 0x9u) goto loc_002D3295;  // 002D3268 jnz 0x002D3295
    Push(c, c.esi);  // 002D326A push esi
    c.eax = c.edi;  // 002D326B mov eax, edi
    CallAt(c, 0x002CBCA0, 0x002D3272);  // 002D326D call 0x002CBCA0
    LoadSS(c, 0, R32(0x83EB20u));  // 002D3272 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 002D327A add esp, 0x04
    if (!(c.xmm[0].f[0] > F(c.edi + 0x120u))) goto loc_002D32ED;  // 002D3284 jbe 0x002D32ED
loc_002D3286:
    W32(0x94CBA0u, c.esi);  // 002D3286 mov [0x0094CBA0], esi
    SetLow8(c.eax, 0x1u);  // 002D328C mov al, 0x01
    c.edi = Pop(c);  // 002D328E pop edi
    c.esi = Pop(c);  // 002D328F pop esi
    c.ebx = Pop(c);  // 002D3290 pop ebx
    c.esp = c.ebp;  // 002D3291 mov esp, ebp
    c.ebp = Pop(c);  // 002D3293 pop ebp
    return Ret(c);  // 002D3294 ret
loc_002D3295:
    c.edx = R32(c.ebp + 0x10u);  // 002D3295 mov edx, [ebp+0x10]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 002D3298 movaps xmm0, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002D32A0 minps xmm0, [esp+0xA0]
    c.eax = c.esp + 0xE0u;  // 002D32A8 lea eax, [esp+0xE0]
    Push(c, c.eax);  // 002D32AF push eax
    c.eax = R32(c.ebp + 0xCu);  // 002D32B0 mov eax, [ebp+0x0C]
    c.ecx = c.esp + 0xD4u;  // 002D32B3 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 002D32BA push ecx
    M128(c.esp + 0xF8u) = c.xmm[0];  // 002D32BB movaps [esp+0xF8], xmm0
    c.xmm[0] = M128(c.esp + 0x98u);  // 002D32C3 movaps xmm0, [esp+0x98]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D32CB maxps xmm0, [esp+0x48]
    Push(c, c.edx);  // 002D32D0 push edx
    Push(c, c.eax);  // 002D32D1 push eax
    c.edi = c.esp + 0x100u;  // 002D32D2 lea edi, [esp+0x100]
    M128(c.esp + 0xF0u) = c.xmm[0];  // 002D32D9 movaps [esp+0xF0], xmm0
    CallAt(c, 0x002D1980, 0x002D32E6);  // 002D32E1 call 0x002D1980
    c.esp = c.esp + 0x10u;  // 002D32E6 add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_002D3286;  // 002D32EB jnz 0x002D3286
loc_002D32ED:
    c.ecx = R32(c.esp + 0x18u);  // 002D32ED mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x2Cu);  // 002D32F1 mov eax, [esp+0x2C]
    c.ecx = c.ecx + 1u;  // 002D32F5 inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.ecx);  // 002D32F8 mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D3127;  // 002D32FC jl 0x002D3127
loc_002D3302:
    c.eax = R32(c.esp + 0x1Cu);  // 002D3302 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 002D3306 mov edx, [esp+0x10]
    c.ecx = R32(0x960030u);  // 002D330A mov ecx, [0x00960030]
    c.eax = c.eax + 1u;  // 002D3310 inc eax
    c.edx = c.edx + 0x30u;  // 002D3311 add edx, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 002D3316 mov [esp+0x1C], eax
    W32(c.esp + 0x10u, c.edx);  // 002D331A mov [esp+0x10], edx
    if (ua < ub) goto loc_002D3100;  // 002D331E jb 0x002D3100
    c.edi = R32(0x95F4FCu);  // 002D3324 mov edi, [0x0095F4FC]
loc_002D332A:
    c.eax = R32(c.esp + 0x20u);  // 002D332A mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x14u);  // 002D332E mov edx, [esp+0x14]
    c.ecx = R32(c.edi + 0xCu);  // 002D3332 mov ecx, [edi+0x0C]
    c.eax = c.eax + 1u;  // 002D3335 inc eax
    c.edx = c.edx + 0x4u;  // 002D3336 add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 002D333B mov [esp+0x20], eax
    W32(c.esp + 0x14u, c.edx);  // 002D333F mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D302D;  // 002D3343 jl 0x002D302D
loc_002D3349:
    c.edi = Pop(c);  // 002D3349 pop edi
    c.esi = Pop(c);  // 002D334A pop esi
    SetLow8(c.eax, 0u);  // 002D334B xor al, al
    c.ebx = Pop(c);  // 002D334D pop ebx
    c.esp = c.ebp;  // 002D334E mov esp, ebp
    c.ebp = Pop(c);  // 002D3350 pop ebp
    return Ret(c);  // 002D3351 ret
}

// CM_TraceRayThroughWorldTrees (002D37F0)
// CM_TraceRayThroughWorldTrees (cdecl): a ray through the world's quad trees for the nearest hit. Returns 0 (al) for
// a ray shorter than 0x0083eb4c (squared). *out (32 bytes: point, normal) starts as the end, and the search box as
// the ray's bounds. Each tree whose bounds meet the box and the segment (CM_SegmentOverlapsBox) lists its cells
// (CM_QuadTreeTraceLeafs_r into 0x009638c0); in each cell, each object not yet marked with the clip map's check count
// and in the trace's content mask (+0xf8) is marked; an object box outside the search box ends the cell unless
// 0x0082e6a0 <= (search max - object min).x, one the segment misses is passed. Objects from the tree's split (+0x30)
// on are brushes (+0x3c, 0x40 bytes): CM_TraceBoxThroughBrush, its point start + (end - start) * fraction (+0x120)
// nearer than the best so far taking *out (point, the trace's plane +0x110), the flags and the search box, a hit
// counted unless the normal equals 0x0082e110 in x, y and z; a fraction then exactly 0 returns 1. Those below the
// split are meshes (+0x34, 0x50 bytes) traced by their vtable's slot 5 (thiscall), a nearer hit taking *out whole.
// After a cell, with a hit, a hit inside the cell's x and y ends the tree. Returns the hit flag in al; eax, ecx and
// edx as the game's code leaves them.
void CM_TraceRayThroughWorldTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D37F0 push ebp
    c.ebp = c.esp;  // 002D37F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D37F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 002D37F6 sub esp, 0x124
    Push(c, c.ebx);  // 002D37FC push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002D37FD mov ebx, [ebp+0x0C]
    c.xmm[1] = M128(c.ebx);  // 002D3800 movaps xmm1, [ebx]
    Push(c, c.esi);  // 002D3803 push esi
    c.esi = R32(c.ebp + 0x10u);  // 002D3804 mov esi, [ebp+0x10]
    c.xmm[0] = M128(c.esi);  // 002D3807 movaps xmm0, [esi]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D380A subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D380D mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D3810 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D3813 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D3816 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D381A shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D381E addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D3822 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 002D3826 movss xmm1, dword ptr [0x0083EB4C]
    M128(c.esp + 0x6Cu) = c.xmm[0];  // 002D382E movaps [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002D3833 movss xmm0, dword ptr [esp+0x6C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.edi);  // 002D383C push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D383D movss [esp+0x1C], xmm0
    if (fa > fb) {  // 002D3843 jbe 0x002D384E
        SetLow8(c.eax, 0u);  // 002D3845 xor al, al
        c.edi = Pop(c);  // 002D3847 pop edi
        c.esi = Pop(c);  // 002D3848 pop esi
        c.ebx = Pop(c);  // 002D3849 pop ebx
        c.esp = c.ebp;  // 002D384A mov esp, ebp
        c.ebp = Pop(c);  // 002D384C pop ebp
        return Ret(c);  // 002D384D ret
    }
    c.ecx = R32(c.ebp + 0x14u);  // 002D384E mov ecx, [ebp+0x14]
    c.eax = c.esi;  // 002D3851 mov eax, esi
    c.edx = R32(c.eax);  // 002D3853 mov edx, [eax]
    W32(c.ecx, c.edx);  // 002D3855 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 002D3857 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002D385A mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 002D385D mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 002D3860 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 002D3863 mov eax, [eax+0x0C]
    c.edx = R32(0x95F4FCu);  // 002D3866 mov edx, [0x0095F4FC]
    W32(c.ecx + 0xCu, c.eax);  // 002D386C mov [ecx+0x0C], eax
    c.xmm[0] = M128(c.ebx);  // 002D386F movaps xmm0, [ebx]
    c.xmm[1] = M128(c.esi);  // 002D3872 movaps xmm1, [esi]
    c.eax = R32(c.edx + 0xCu);  // 002D3875 mov eax, [edx+0x0C]
    ua = c.eax;
    c.ecx = R32(0x95F6B8u);  // 002D387A mov ecx, [0x0095F6B8]
    c.xmm[2] = c.xmm[0];  // 002D3880 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D3883 minps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D3886 maxps xmm0, xmm1
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 002D3889 mov byte ptr [esp+0x1B], 0x00
    M128(c.esp + 0xB0u) = c.xmm[2];  // 002D388E movaps [esp+0xB0], xmm2
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D3896 movaps [esp+0x90], xmm0
    W32(c.esp + 0x48u, c.ecx);  // 002D389E mov [esp+0x48], ecx
    W32(c.esp + 0x30u, 0x0u);  // 002D38A2 mov dword ptr [esp+0x30], 0x00
    if (int32_t(ua) <= 0) goto loc_002D3DFF;  // 002D38AA jle 0x002D3DFF
    W32(c.esp + 0x20u, 0x10u);  // 002D38B0 mov dword ptr [esp+0x20], 0x10
    goto loc_002D38C2;  // 002D38B8 jmp 0x002D38C2
loc_002D38BA:
    c.xmm[2] = M128(c.esp + 0xB0u);  // 002D38BA movaps xmm2, [esp+0xB0]
loc_002D38C2:
    c.eax = R32(c.esp + 0x20u);  // 002D38C2 mov eax, [esp+0x20]
    c.ecx = R32(0x95F4FCu);  // 002D38C6 mov ecx, [0x0095F4FC]
    c.edi = R32(c.eax + c.ecx * 1);  // 002D38CC mov edi, [eax+ecx*1]
    c.xmm[0] = M128(c.edi + 0x50u);  // 002D38CF movaps xmm0, [edi+0x50]
    c.eax = c.edi + 0x50u;  // 002D38D3 lea eax, [edi+0x50]
    SubPs(c.xmm[2], c.xmm[0]);  // 002D38D6 subps xmm2, xmm0
    c.xmm[0] = M128(c.edi + 0x40u);  // 002D38D9 movaps xmm0, [edi+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D38DD subps xmm0, [esp+0x90]
    c.ecx = c.edi + 0x40u;  // 002D38E5 lea ecx, [edi+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D38E8 maxps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D38EB cmpps xmm0, [0x0082E3C0], 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D38F3 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002D38F6 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    W32(c.esp + 0x38u, c.edi);  // 002D38FC mov [esp+0x38], edi
    if (ua != ub) goto loc_002D3DDA;  // 002D3900 jnz 0x002D3DDA
    Push(c, c.eax);  // 002D3906 push eax
    c.edx = c.esi;  // 002D3907 mov edx, esi
    c.eax = c.ebx;  // 002D3909 mov eax, ebx
    CallAt(c, 0x002C0D80, 0x002D3910);  // 002D390B call 0x002C0D80
    c.esp = c.esp + 0x4u;  // 002D3910 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_002D3DDA;  // 002D3915 jz 0x002D3DDA
    W32(0x960030u, 0x0u);  // 002D391B mov dword ptr [0x00960030], 0x00
    W32(0x960034u, 0x9638C0u);  // 002D3925 mov dword ptr [0x00960034], 0x9638C0
    c.eax = R32(c.edi + 0x20u);  // 002D392F mov eax, [edi+0x20]
    Push(c, c.eax);  // 002D3932 push eax
    c.ecx = c.edi + 0x10u;  // 002D3933 lea ecx, [edi+0x10]
    Push(c, c.ecx);  // 002D3936 push ecx
    Push(c, c.esi);  // 002D3937 push esi
    Push(c, c.ebx);  // 002D3938 push ebx
    Push(c, 0x0u);  // 002D3939 push 0x00
    Push(c, c.edi);  // 002D393B push edi
    CallAt(c, 0x002C6BF0, 0x002D3941);  // 002D393C call 0x002C6BF0
    c.eax = R32(0x960030u);  // 002D3941 mov eax, [0x00960030]
    c.esp = c.esp + 0x18u;  // 002D3946 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0x0u);  // 002D394B mov dword ptr [esp+0x2C], 0x00
    if (int32_t(ua) == 0) goto loc_002D3DDA;  // 002D3953 jbe 0x002D3DDA
    c.esi = 0u;  // 002D3959 xor esi, esi
    W32(c.esp + 0x24u, c.esi);  // 002D395B mov [esp+0x24], esi
loc_002D3960:
    c.eax = R32(0x960034u);  // 002D3960 mov eax, [0x00960034]
    LoadSS(c, 0, R32(c.esi + c.eax * 1 + 0x20u));  // 002D3965 movss xmm0, dword ptr [esi+eax*1+0x20]
    c.edx = c.esi + c.eax * 1 + 0x10u;  // 002D396B lea edx, [esi+eax*1+0x10]
    c.eax = R32(c.esi + c.eax * 1);  // 002D396F mov eax, [esi+eax*1]
    W32(c.esp + 0x34u, c.edx);  // 002D3972 mov [esp+0x34], edx
    c.edx = R32(c.eax);  // 002D3976 mov edx, [eax]
    c.ecx = 0u;  // 002D3978 xor ecx, ecx
    ua = c.edx;
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002D397C movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.eax);  // 002D3982 mov [esp+0x4C], eax
    W32(c.esp + 0x3Cu, c.edx);  // 002D3986 mov [esp+0x3C], edx
    W32(c.esp + 0x28u, c.ecx);  // 002D398A mov [esp+0x28], ecx
    if (int32_t(ua) <= 0) goto loc_002D3D51;  // 002D398E jle 0x002D3D51
    goto loc_002D39A0;  // 002D3994 jmp 0x002D39A0
loc_002D3996:
    c.eax = R32(c.esp + 0x4Cu);  // 002D3996 mov eax, [esp+0x4C]
    // 002D399A lea ebx, [ebx] (filler)
loc_002D39A0:
    c.eax = R32(c.eax + 0x4u);  // 002D39A0 mov eax, [eax+0x04]
    c.esi = uint32_t(R16(c.eax + c.ecx * 2));  // 002D39A3 movzx esi, word ptr [eax+ecx*2]
    c.eax = R32(c.edi + 0x30u);  // 002D39A7 mov eax, [edi+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002D39AC jnl 0x002D39B9
        c.eax = R32(c.edi + 0x34u);  // 002D39AE mov eax, [edi+0x34]
        c.ebx = c.esi + c.esi * 4;  // 002D39B1 lea ebx, [esi+esi*4]
        c.ebx = c.ebx << 4u;  // 002D39B4 shl ebx, 0x04
        goto loc_002D39C3;  // 002D39B7 jmp 0x002D39C3
    }
    c.ebx = c.esi;  // 002D39B9 mov ebx, esi
    c.ebx = c.ebx - c.eax;  // 002D39BB sub ebx, eax
    c.eax = R32(c.edi + 0x3Cu);  // 002D39BD mov eax, [edi+0x3C]
    c.ebx = c.ebx << 6u;  // 002D39C0 shl ebx, 0x06
loc_002D39C3:
    c.ecx = R32(c.esp + 0x48u);  // 002D39C3 mov ecx, [esp+0x48]
    c.ebx = c.ebx + c.eax;  // 002D39C7 add ebx, eax
    c.eax = R32(c.ecx + 0x60u);  // 002D39C9 mov eax, [ecx+0x60]
    if (R32(c.ebx + 0xCu) == c.eax) goto loc_002D3D38;  // 002D39CF jz 0x002D3D38
    c.edx = R32(c.ebp + 0x8u);  // 002D39D5 mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + 0xF8u);  // 002D39D8 mov ecx, [edx+0xF8]
    if ((R32(c.ebx + 0x8u) & c.ecx) == 0) goto loc_002D3D38;  // 002D39E1 jz 0x002D3D38
    c.edx = R32(c.ebx + 0x20u);  // 002D39E7 mov edx, [ebx+0x20]
    c.ecx = R32(c.ebx + 0x28u);  // 002D39EA mov ecx, [ebx+0x28]
    c.xmm[1] = M128(c.ebx + 0x20u);  // 002D39ED movaps xmm1, [ebx+0x20]
    c.xmm[0] = M128(c.ebx + 0x10u);  // 002D39F1 movaps xmm0, [ebx+0x10]
    W32(c.ebx + 0xCu, c.eax);  // 002D39F5 mov [ebx+0x0C], eax
    c.eax = R32(c.ebx + 0x24u);  // 002D39F8 mov eax, [ebx+0x24]
    W32(c.esp + 0xC0u, c.edx);  // 002D39FB mov [esp+0xC0], edx
    c.edx = R32(c.ebx + 0x2Cu);  // 002D3A02 mov edx, [ebx+0x2C]
    W32(c.esp + 0xC4u, c.eax);  // 002D3A05 mov [esp+0xC4], eax
    c.eax = R32(c.ebx + 0x10u);  // 002D3A0C mov eax, [ebx+0x10]
    W32(c.esp + 0xC8u, c.ecx);  // 002D3A0F mov [esp+0xC8], ecx
    c.ecx = R32(c.ebx + 0x14u);  // 002D3A16 mov ecx, [ebx+0x14]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D3A19 subps xmm0, xmm1
    W32(c.esp + 0xCCu, c.edx);  // 002D3A1C mov [esp+0xCC], edx
    c.edx = R32(c.ebx + 0x18u);  // 002D3A23 mov edx, [ebx+0x18]
    c.xmm[2] = M128(c.esp + 0xC0u);  // 002D3A26 movaps xmm2, [esp+0xC0]
    W32(c.esp + 0xA0u, c.eax);  // 002D3A2E mov [esp+0xA0], eax
    c.eax = R32(c.ebx + 0x1Cu);  // 002D3A35 mov eax, [ebx+0x1C]
    W32(c.esp + 0xA4u, c.ecx);  // 002D3A38 mov [esp+0xA4], ecx
    W32(c.esp + 0xA8u, c.edx);  // 002D3A3F mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.eax);  // 002D3A46 mov [esp+0xAC], eax
    c.xmm[1] = M128(c.esp + 0xA0u);  // 002D3A4D movaps xmm1, [esp+0xA0]
    AddPs(c.xmm[1], c.xmm[2]);  // 002D3A55 addps xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0xB0u);  // 002D3A58 movaps xmm2, [esp+0xB0]
    SubPs(c.xmm[2], c.xmm[1]);  // 002D3A60 subps xmm2, xmm1
    M128(c.esp + 0xD0u) = c.xmm[1];  // 002D3A63 movaps [esp+0xD0], xmm1
    c.xmm[1] = M128(c.esp + 0x90u);  // 002D3A6B movaps xmm1, [esp+0x90]
    c.xmm[3] = c.xmm[0];  // 002D3A73 movaps xmm3, xmm0
    SubPs(c.xmm[3], c.xmm[1]);  // 002D3A76 subps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002D3A79 maxps xmm3, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 002D3A7C cmpps xmm3, [0x0082E3C0], 0x01
    { c.ecx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 002D3A84 movmskps ecx, xmm3
    c.ecx = c.ecx & 0x7u;  // 002D3A87 and ecx, 0x07
    ua = (c.ecx & 0xFF); ub = 0x7u;
    M128(c.esp + 0x100u) = c.xmm[0];  // 002D3A8D movaps [esp+0x100], xmm0
    if (ua != ub) {  // 002D3A95 jz 0x002D3ACA
        SubPs(c.xmm[1], c.xmm[0]);  // 002D3A97 subps xmm1, xmm0
        c.xmm[0] = M128(0x82E6A0u);  // 002D3A9A movaps xmm0, [0x0082E6A0]
        M128(c.esp + 0x70u) = c.xmm[1];  // 002D3AA1 movaps [esp+0x70], xmm1
        { c.xmm[0].u[0] = sse_cmp(c.xmm[0].f[0], c.xmm[1].f[0], 2); }  // 002D3AA6 cmpss xmm0, xmm1, 0x02
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002D3AAB movss [esp+0x70], xmm0
        c.xmm[0] = M128(c.esp + 0x70u);  // 002D3AB1 movaps xmm0, [esp+0x70]
        { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D3AB6 movmskps edx, xmm0
        SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 002D3AB9 xor dl, 0xFF
        if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_002D3D4D;  // 002D3ABF jnz 0x002D3D4D
        goto loc_002D3D38;  // 002D3AC5 jmp 0x002D3D38
    }
    c.edx = R32(c.ebp + 0x10u);  // 002D3ACA mov edx, [ebp+0x10]
    c.eax = c.esp + 0xD0u;  // 002D3ACD lea eax, [esp+0xD0]
    Push(c, c.eax);  // 002D3AD4 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002D3AD5 mov eax, [ebp+0x0C]
    c.ecx = c.esp + 0x104u;  // 002D3AD8 lea ecx, [esp+0x104]
    CallAt(c, 0x002C0D80, 0x002D3AE4);  // 002D3ADF call 0x002C0D80
    c.esp = c.esp + 0x4u;  // 002D3AE4 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_002D3D38;  // 002D3AE9 jz 0x002D3D38
    c.eax = R32(c.edi + 0x30u);  // 002D3AEF mov eax, [edi+0x30]
    if (c.esi < c.eax) goto loc_002D3C69;  // 002D3AF4 jb 0x002D3C69
    c.ecx = R32(c.edi + 0x3Cu);  // 002D3AFA mov ecx, [edi+0x3C]
    c.esi = c.esi - c.eax;  // 002D3AFD sub esi, eax
    c.esi = c.esi << 6u;  // 002D3AFF shl esi, 0x06
    c.esi = c.esi + c.ecx;  // 002D3B02 add esi, ecx
    Push(c, c.esi);  // 002D3B04 push esi
    c.esi = R32(c.ebp + 0x8u);  // 002D3B05 mov esi, [ebp+0x08]
    c.eax = c.esi;  // 002D3B08 mov eax, esi
    CallAt(c, 0x002CBCA0, 0x002D3B0F);  // 002D3B0A call 0x002CBCA0
    c.esp = c.esp + 0x4u;  // 002D3B0F add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_002D3C47;  // 002D3B14 jz 0x002D3C47
    c.xmm[1] = M128(c.esi);  // 002D3B1A movaps xmm1, [esi]
    c.xmm[0] = M128(c.esi + 0x10u);  // 002D3B1D movaps xmm0, [esi+0x10]
    LoadSS(c, 2, R32(c.esi + 0x120u));  // 002D3B21 movss xmm2, dword ptr [esi+0x120]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D3B29 subps xmm0, xmm1
    c.ecx = c.esi;  // 002D3B2C mov ecx, esi
    c.edx = R32(c.ecx);  // 002D3B2E mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002D3B30 mov eax, [ecx+0x04]
    W32(c.esp + 0x80u, c.edx);  // 002D3B33 mov [esp+0x80], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D3B3A mov edx, [ecx+0x08]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002D3B3D shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 002D3B41 mulps xmm0, xmm2
    W32(c.esp + 0x84u, c.eax);  // 002D3B44 mov [esp+0x84], eax
    c.eax = R32(c.ecx + 0xCu);  // 002D3B4B mov eax, [ecx+0x0C]
    W32(c.esp + 0x88u, c.edx);  // 002D3B4E mov [esp+0x88], edx
    W32(c.esp + 0x8Cu, c.eax);  // 002D3B55 mov [esp+0x8C], eax
    c.xmm[2] = M128(c.esp + 0x80u);  // 002D3B5C movaps xmm2, [esp+0x80]
    AddPs(c.xmm[2], c.xmm[0]);  // 002D3B64 addps xmm2, xmm0
    SubPs(c.xmm[1], c.xmm[2]);  // 002D3B67 subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 002D3B6A movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D3B6D mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D3B70 movaps xmm1, xmm0
    M128(c.esp + 0x50u) = c.xmm[2];  // 002D3B73 movaps [esp+0x50], xmm2
    c.xmm[2] = c.xmm[0];  // 002D3B78 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D3B7B shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D3B7F shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D3B83 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D3B87 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002D3B8B movss xmm1, dword ptr [esp+0x1C]
    M128(c.esp + 0xE0u) = c.xmm[0];  // 002D3B91 movaps [esp+0xE0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xE0u));  // 002D3B99 movss xmm0, dword ptr [esp+0xE0]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002D3C47;  // 002D3BA5 jbe 0x002D3C47
    c.eax = R32(c.ebp + 0x14u);  // 002D3BAB mov eax, [ebp+0x14]
    c.edx = R32(c.esp + 0x50u);  // 002D3BAE mov edx, [esp+0x50]
    c.ecx = c.eax;  // 002D3BB2 mov ecx, eax
    W32(c.ecx, c.edx);  // 002D3BB4 mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 002D3BB6 mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.edx);  // 002D3BBA mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x58u);  // 002D3BBD mov edx, [esp+0x58]
    W32(c.ecx + 0x8u, c.edx);  // 002D3BC1 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x5Cu);  // 002D3BC4 mov edx, [esp+0x5C]
    W32(c.ecx + 0xCu, c.edx);  // 002D3BC8 mov [ecx+0x0C], edx
    c.eax = c.eax + 0x10u;  // 002D3BCB add eax, 0x10
    c.esi = c.esi + 0x110u;  // 002D3BCE add esi, 0x110
    c.edx = R32(c.esi);  // 002D3BD4 mov edx, [esi]
    c.ecx = c.eax;  // 002D3BD6 mov ecx, eax
    W32(c.ecx, c.edx);  // 002D3BD8 mov [ecx], edx
    c.edx = R32(c.esi + 0x4u);  // 002D3BDA mov edx, [esi+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002D3BDD mov [ecx+0x04], edx
    c.edx = R32(c.esi + 0x8u);  // 002D3BE0 mov edx, [esi+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 002D3BE3 mov [ecx+0x08], edx
    c.edx = R32(c.esi + 0xCu);  // 002D3BE6 mov edx, [esi+0x0C]
    c.esi = R32(c.ebp + 0x8u);  // 002D3BE9 mov esi, [ebp+0x08]
    W32(c.ecx + 0xCu, c.edx);  // 002D3BEC mov [ecx+0x0C], edx
    c.ecx = R32(c.ebp + 0x14u);  // 002D3BEF mov ecx, [ebp+0x14]
    c.xmm[1] = M128(c.ecx);  // 002D3BF2 movaps xmm1, [ecx]
    c.edx = R32(c.ebp + 0xCu);  // 002D3BF5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.ebx + 0x4u);  // 002D3BF8 mov ecx, [ebx+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D3BFB movss [esp+0x1C], xmm0
    c.xmm[0] = M128(c.edx);  // 002D3C01 movaps xmm0, [edx]
    c.edx = R32(c.ebp + 0x18u);  // 002D3C04 mov edx, [ebp+0x18]
    W32(c.edx, c.ecx);  // 002D3C07 mov [edx], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 002D3C09 mov ecx, [ebx+0x08]
    c.edx = R32(c.ebp + 0x1Cu);  // 002D3C0C mov edx, [ebp+0x1C]
    c.xmm[2] = c.xmm[0];  // 002D3C0F movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D3C12 maxps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D3C15 minps xmm2, xmm1
    W32(c.edx, c.ecx);  // 002D3C18 mov [edx], ecx
    c.xmm[1] = M128(c.eax);  // 002D3C1A movaps xmm1, [eax]
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D3C1D movaps [esp+0x90], xmm0
    c.xmm[0] = M128(0x82E110u);  // 002D3C25 movaps xmm0, [0x0082E110]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 0); }  // 002D3C2C cmpps xmm1, xmm0, 0x00
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002D3C30 movmskps eax, xmm1
    c.eax = c.eax & 0x7u;  // 002D3C33 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    M128(c.esp + 0xB0u) = c.xmm[2];  // 002D3C38 movaps [esp+0xB0], xmm2
    if (ua == ub) goto loc_002D3C47;  // 002D3C40 jz 0x002D3C47
    W8(c.esp + 0x1Bu, uint8_t(0x1u));  // 002D3C42 mov byte ptr [esp+0x1B], 0x01
loc_002D3C47:
    LoadSS(c, 0, R32(c.esi + 0x120u));  // 002D3C47 movss xmm0, dword ptr [esi+0x120]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002D3C56 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D3D38;  // 002D3C5A jp 0x002D3D38
    SetLow8(c.eax, 0x1u);  // 002D3C60 mov al, 0x01
    c.edi = Pop(c);  // 002D3C62 pop edi
    c.esi = Pop(c);  // 002D3C63 pop esi
    c.ebx = Pop(c);  // 002D3C64 pop ebx
    c.esp = c.ebp;  // 002D3C65 mov esp, ebp
    c.ebp = Pop(c);  // 002D3C67 pop ebp
    return Ret(c);  // 002D3C68 ret
loc_002D3C69:
    c.edx = R32(c.edi + 0x34u);  // 002D3C69 mov edx, [edi+0x34]
    Push(c, 0x0u);  // 002D3C6C push 0x00
    c.eax = c.esp + 0x44u;  // 002D3C6E lea eax, [esp+0x44]
    Push(c, c.eax);  // 002D3C72 push eax
    c.eax = c.esp + 0x118u;  // 002D3C73 lea eax, [esp+0x118]
    Push(c, c.eax);  // 002D3C7A push eax
    c.eax = R32(c.ebp + 0x10u);  // 002D3C7B mov eax, [ebp+0x10]
    c.ecx = c.esi + c.esi * 4;  // 002D3C7E lea ecx, [esi+esi*4]
    c.esi = R32(c.ebp + 0xCu);  // 002D3C81 mov esi, [ebp+0x0C]
    c.ecx = c.ecx << 4u;  // 002D3C84 shl ecx, 0x04
    c.ecx = c.ecx + c.edx;  // 002D3C87 add ecx, edx
    Push(c, c.eax);  // 002D3C89 push eax
    W32(c.esp + 0x50u, 0x0u);  // 002D3C8A mov dword ptr [esp+0x50], 0x00
    c.edx = R32(c.ecx);  // 002D3C92 mov edx, [ecx]
    Push(c, c.esi);  // 002D3C94 push esi
    CallAt(c, R32(c.edx + 0x14u), 0x002D3C98);  // 002D3C95 call [edx+0x14]
    if ((c.eax & 0xFF) == 0) goto loc_002D3D38;  // 002D3C9A jz 0x002D3D38
    c.xmm[1] = M128(c.esp + 0x110u);  // 002D3CA0 movaps xmm1, [esp+0x110]
    c.xmm[0] = M128(c.esi);  // 002D3CA8 movaps xmm0, [esi]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D3CAB subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D3CAE mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D3CB1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D3CB4 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D3CB7 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D3CBB shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D3CBF addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D3CC3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002D3CC7 movss xmm1, dword ptr [esp+0x1C]
    M128(c.esp + 0xF0u) = c.xmm[0];  // 002D3CCD movaps [esp+0xF0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 002D3CD5 movss xmm0, dword ptr [esp+0xF0]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002D3D38;  // 002D3CE1 jbe 0x002D3D38
    c.edi = R32(c.ebp + 0x14u);  // 002D3CE3 mov edi, [ebp+0x14]
    c.edx = R32(c.ebp + 0xCu);  // 002D3CE6 mov edx, [ebp+0x0C]
    c.ecx = 0x8u;  // 002D3CE9 mov ecx, 0x08
    c.esi = c.esp + 0x110u;  // 002D3CEE lea esi, [esp+0x110]
    x86_rep_movs(c, kernel::g_base, 4);  // 002D3CF5 rep movsd
    c.ecx = R32(c.ebp + 0x14u);  // 002D3CF7 mov ecx, [ebp+0x14]
    c.xmm[1] = M128(c.ecx);  // 002D3CFA movaps xmm1, [ecx]
    c.eax = R32(c.ebx + 0x4u);  // 002D3CFD mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x18u);  // 002D3D00 mov ecx, [ebp+0x18]
    c.edi = R32(c.esp + 0x38u);  // 002D3D03 mov edi, [esp+0x38]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D3D07 movss [esp+0x1C], xmm0
    c.xmm[0] = M128(c.edx);  // 002D3D0D movaps xmm0, [edx]
    W32(c.ecx, c.eax);  // 002D3D10 mov [ecx], eax
    c.edx = R32(c.ebx + 0x8u);  // 002D3D12 mov edx, [ebx+0x08]
    c.eax = R32(c.ebp + 0x1Cu);  // 002D3D15 mov eax, [ebp+0x1C]
    c.xmm[2] = c.xmm[0];  // 002D3D18 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D3D1B minps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D3D1E maxps xmm0, xmm1
    M128(c.esp + 0xB0u) = c.xmm[2];  // 002D3D21 movaps [esp+0xB0], xmm2
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D3D29 movaps [esp+0x90], xmm0
    W32(c.eax, c.edx);  // 002D3D31 mov [eax], edx
    W8(c.esp + 0x1Bu, uint8_t(0x1u));  // 002D3D33 mov byte ptr [esp+0x1B], 0x01
loc_002D3D38:
    c.ecx = R32(c.esp + 0x28u);  // 002D3D38 mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x3Cu);  // 002D3D3C mov eax, [esp+0x3C]
    c.ecx = c.ecx + 1u;  // 002D3D40 inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x28u, c.ecx);  // 002D3D43 mov [esp+0x28], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D3996;  // 002D3D47 jl 0x002D3996
loc_002D3D4D:
    c.esi = R32(c.esp + 0x24u);  // 002D3D4D mov esi, [esp+0x24]
loc_002D3D51:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 002D3D51 mov al, byte ptr [esp+0x1B]
    if ((c.eax & 0xFF) != 0) {  // 002D3D57 jz 0x002D3DB6
        c.eax = R32(c.esp + 0x34u);  // 002D3D59 mov eax, [esp+0x34]
        c.xmm[0] = M128(c.eax);  // 002D3D5D movaps xmm0, [eax]
        LoadSS(c, 1, R32(c.esp + 0x44u));  // 002D3D60 movss xmm1, dword ptr [esp+0x44]
        c.ecx = c.eax;  // 002D3D66 mov ecx, eax
        c.edx = R32(c.ecx);  // 002D3D68 mov edx, [ecx]
        W32(c.esp + 0x60u, c.edx);  // 002D3D6A mov [esp+0x60], edx
        c.edx = R32(c.ecx + 0x4u);  // 002D3D6E mov edx, [ecx+0x04]
        W32(c.esp + 0x64u, c.edx);  // 002D3D71 mov [esp+0x64], edx
        c.edx = R32(c.ecx + 0x8u);  // 002D3D75 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002D3D78 mov ecx, [ecx+0x0C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D3D7B shufps xmm1, xmm1, 0x00
        W32(c.esp + 0x68u, c.edx);  // 002D3D7F mov [esp+0x68], edx
        c.edx = R32(c.ebp + 0x14u);  // 002D3D83 mov edx, [ebp+0x14]
        SubPs(c.xmm[0], c.xmm[1]);  // 002D3D86 subps xmm0, xmm1
        W32(c.esp + 0x6Cu, c.ecx);  // 002D3D89 mov [esp+0x6C], ecx
        c.xmm[2] = M128(c.esp + 0x60u);  // 002D3D8D movaps xmm2, [esp+0x60]
        AddPs(c.xmm[2], c.xmm[1]);  // 002D3D92 addps xmm2, xmm1
        c.xmm[1] = M128(c.edx);  // 002D3D95 movaps xmm1, [edx]
        c.xmm[3] = c.xmm[1];  // 002D3D98 movaps xmm3, xmm1
        SubPs(c.xmm[0], c.xmm[1]);  // 002D3D9B subps xmm0, xmm1
        SubPs(c.xmm[3], c.xmm[2]);  // 002D3D9E subps xmm3, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D3DA1 maxps xmm0, xmm3
        { uint32_t ea = (uint32_t)(0x82E680u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D3DA4 cmpps xmm0, [0x0082E680], 0x01
        { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D3DAC movmskps eax, xmm0
        c.eax = c.eax & 0x3u;  // 002D3DAF and eax, 0x03
        if ((c.eax & 0xFF) == 0x3u) goto loc_002D3DD4;  // 002D3DB4 jz 0x002D3DD4
    }
    c.eax = R32(c.esp + 0x2Cu);  // 002D3DB6 mov eax, [esp+0x2C]
    c.ecx = R32(0x960030u);  // 002D3DBA mov ecx, [0x00960030]
    c.eax = c.eax + 1u;  // 002D3DC0 inc eax
    c.esi = c.esi + 0x30u;  // 002D3DC1 add esi, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.eax);  // 002D3DC6 mov [esp+0x2C], eax
    W32(c.esp + 0x24u, c.esi);  // 002D3DCA mov [esp+0x24], esi
    if (ua < ub) goto loc_002D3960;  // 002D3DCE jb 0x002D3960
loc_002D3DD4:
    c.ebx = R32(c.ebp + 0xCu);  // 002D3DD4 mov ebx, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x10u);  // 002D3DD7 mov esi, [ebp+0x10]
loc_002D3DDA:
    c.eax = R32(c.esp + 0x30u);  // 002D3DDA mov eax, [esp+0x30]
    c.edi = R32(c.esp + 0x20u);  // 002D3DDE mov edi, [esp+0x20]
    c.ecx = R32(0x95F4FCu);  // 002D3DE2 mov ecx, [0x0095F4FC]
    c.edx = R32(c.ecx + 0xCu);  // 002D3DE8 mov edx, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002D3DEB inc eax
    c.edi = c.edi + 0x4u;  // 002D3DEC add edi, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x30u, c.eax);  // 002D3DF1 mov [esp+0x30], eax
    W32(c.esp + 0x20u, c.edi);  // 002D3DF5 mov [esp+0x20], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002D38BA;  // 002D3DF9 jl 0x002D38BA
loc_002D3DFF:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 002D3DFF mov al, byte ptr [esp+0x1B]
    c.edi = Pop(c);  // 002D3E03 pop edi
    c.esi = Pop(c);  // 002D3E04 pop esi
    c.ebx = Pop(c);  // 002D3E05 pop ebx
    c.esp = c.ebp;  // 002D3E06 mov esp, ebp
    c.ebp = Pop(c);  // 002D3E08 pop ebp
    return Ret(c);  // 002D3E09 ret
}

// CM_TempBoxBlocksSight (002D3E10)
// the sight version: the setup with sizes, then always the box trace through the box model's brush (with the box
// model's arguments still on the stack); whether it hit (al)
void CM_TempBoxBlocksSight(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D3E10 push ebp
    c.ebp = c.esp;  // 002D3E11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D3E13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 002D3E16 sub esp, 0x3C
    LoadSS(c, 1, R32(0x83EB24u));  // 002D3E19 movss xmm1, dword ptr [0x0083EB24]
    Push(c, c.edi);  // 002D3E21 push edi
    c.edi = R32(0x95F504u);  // 002D3E22 mov edi, [0x0095F504]
    c.eax = c.edi + 0x20u;  // 002D3E28 lea eax, [edi+0x20]
    c.ecx = c.eax;  // 002D3E2B mov ecx, eax
    c.edx = R32(c.ecx);  // 002D3E2D mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002D3E2F mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002D3E33 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002D3E36 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D3E3A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D3E3D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002D3E40 mov [esp+0x18], edx
    c.edx = R32(c.edi + 0x10u);  // 002D3E44 mov edx, [edi+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 002D3E47 mov [esp+0x1C], ecx
    c.ecx = R32(c.edi + 0x14u);  // 002D3E4B mov ecx, [edi+0x14]
    c.xmm[0] = M128(c.esp + 0x10u);  // 002D3E4E movaps xmm0, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 002D3E53 mov [esp+0x20], edx
    c.edx = R32(c.edi + 0x18u);  // 002D3E57 mov edx, [edi+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 002D3E5A mov [esp+0x24], ecx
    c.ecx = R32(c.edi + 0x1Cu);  // 002D3E5E mov ecx, [edi+0x1C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D3E61 shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x28u, c.edx);  // 002D3E65 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 002D3E69 mov [esp+0x2C], ecx
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D3E6D movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002D3E72 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002D3E75 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002D3E78 mulps xmm0, xmm1
    c.xmm[1] = M128(c.eax);  // 002D3E7B movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D3E7E subps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 002D3E81 movaps [esp+0x30], xmm1
    c.xmm[1] = M128(c.esi);  // 002D3E86 movaps xmm1, [esi]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D3E89 subps xmm1, xmm0
    M128(c.esi) = c.xmm[1];  // 002D3E8C movaps [esi], xmm1
    c.xmm[1] = M128(c.esi + 0x10u);  // 002D3E8F movaps xmm1, [esi+0x10]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D3E93 subps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002D3E96 movss xmm0, dword ptr [esp+0x38]
    M128(c.esi + 0x10u) = c.xmm[1];  // 002D3E9C movaps [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002D3EA0 movss xmm1, dword ptr [esp+0x30]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x160u, 0x1u);  // 002D3EA9 mov dword ptr [esi+0x160], 0x01
    if (fa > fb) {  // 002D3EB3 jbe 0x002D3EB8
        c.xmm[1] = c.xmm[0];  // 002D3EB5 movaps xmm1, xmm0
    }
    W32(c.esi + 0x164u, c.xmm[1].u[0]);  // 002D3EB8 movss [esi+0x164], xmm1
    c.xmm[1] = X86Xmm{};  // 002D3EC0 xorps xmm1, xmm1
    W32(c.esi + 0x168u, c.xmm[0].u[0]);  // 002D3EC3 movss [esi+0x168], xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 002D3ECB movss [esi+0x140], xmm1
    W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 002D3ED3 movss [esi+0x144], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x164u);  // 002D3EDB subss xmm0, [esi+0x164]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 002D3EE3 movss [esi+0x148], xmm0
    c.edx = R32(c.esi + 0x164u);  // 002D3EEB mov edx, [esi+0x164]
    W32(c.esi + 0x150u, c.edx);  // 002D3EF1 mov [esi+0x150], edx
    c.eax = R32(c.esi + 0x164u);  // 002D3EF7 mov eax, [esi+0x164]
    W32(c.esi + 0x154u, c.eax);  // 002D3EFD mov [esi+0x154], eax
    c.ecx = R32(c.esi + 0x168u);  // 002D3F03 mov ecx, [esi+0x168]
    W32(c.esi + 0x158u, c.ecx);  // 002D3F09 mov [esi+0x158], ecx
    c.edx = R32(c.edi + 0x4u);  // 002D3F0F mov edx, [edi+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002D3F12 mov eax, [edx+0x08]
    Push(c, c.eax);  // 002D3F15 push eax
    c.ecx = c.esi + 0x40u;  // 002D3F16 lea ecx, [esi+0x40]
    c.eax = c.esi + 0x50u;  // 002D3F19 lea eax, [esi+0x50]
    Push(c, c.ecx);  // 002D3F1C push ecx
    c.edx = 0u;  // 002D3F1D xor edx, edx
    CallAt(c, 0x002CCC50, 0x002D3F24);  // 002D3F1F call 0x002CCC50
    c.edx = R32(c.edi + 0x4u);  // 002D3F24 mov edx, [edi+0x04]
    Push(c, c.edx);  // 002D3F27 push edx
    c.eax = c.esi;  // 002D3F28 mov eax, esi
    CallAt(c, 0x002CBCA0, 0x002D3F2F);  // 002D3F2A call 0x002CBCA0
    c.esp = c.esp + 0xCu;  // 002D3F2F add esp, 0x0C
    c.eax = (c.eax & 0xFF);  // 002D3F32 movzx eax, al
    c.edi = Pop(c);  // 002D3F35 pop edi
    c.esp = c.ebp;  // 002D3F36 mov esp, ebp
    c.ebp = Pop(c);  // 002D3F38 pop ebp
    return Ret(c);  // 002D3F39 ret
}

// CM_SphereBlocksSight (002D3F40)
// the sight test of a trace against a sphere (CM_TraceThroughSphere's quadratic): radius the trace's (+0x164) plus the
// extra; a start inside (c = |start - origin|^2 - r^2 at or below 0) blocks (0); moving away (b = dir (+0xe0) . (start
// - origin) at or above 0) or missing (b^2 - c a below 0, a at +0xf0) does not (1); else the entry fraction ((-b -
// sqrt) / a, plus b * 0x0083ec68 / |start - origin|, on the x87) blocks when it lands below the trace's fraction
// (+0x120). The difference is normalized in the game's frame (Vec4Normalize), at its depth
void CM_SphereBlocksSight(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002D3F40 push ebp
    c.ebp = c.esp;  // 002D3F41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D3F43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 002D3F46 sub esp, 0x3C
    c.xmm[0] = M128(c.eax);  // 002D3F49 movaps xmm0, [eax]
    c.xmm[2] = M128(c.ecx);  // 002D3F4C movaps xmm2, [ecx]
    SubPs(c.xmm[2], c.xmm[0]);  // 002D3F4F subps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002D3F52 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 002D3F55 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002D3F58 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D3F5B shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002D3F5F movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D3F62 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D3F66 addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 002D3F6A xorps xmm3, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D3F6D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edi + 0x164u));  // 002D3F71 movss xmm1, dword ptr [edi+0x164]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp + 0x8u));  // 002D3F79 addss xmm1, [ebp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002D3F7E mulss xmm1, xmm1
    Push(c, c.esi);  // 002D3F82 push esi
    M128(c.esp + 0x20u) = c.xmm[2];  // 002D3F83 movaps [esp+0x20], xmm2
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D3F88 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002D3F8C subss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D3F90 movaps [esp+0x10], xmm0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002D3F95 movss xmm1, dword ptr [esp+0x10]
    if (!(c.xmm[3].f[0] >= c.xmm[1].f[0])) {  // 002D3F9E jnb 0x002D403C
        c.xmm[0] = M128(c.edi + 0xE0u);  // 002D3FA4 movaps xmm0, [edi+0xE0]
        MulPs(c.xmm[0], c.xmm[2]);  // 002D3FAB mulps xmm0, xmm2
        c.xmm[2] = c.xmm[0];  // 002D3FAE movaps xmm2, xmm0
        c.xmm[4] = c.xmm[0];  // 002D3FB1 movaps xmm4, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D3FB4 shufps xmm2, xmm0, 0xAA
        ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D3FB8 shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D3FBC addss xmm0, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D3FC0 addss xmm0, xmm2
        M128(c.esp + 0x10u) = c.xmm[0];  // 002D3FC4 movaps [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002D3FC9 movss xmm0, dword ptr [esp+0x10]
        if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_002D4043;  // 002D3FD2 jnb 0x002D4043
        LoadSS(c, 2, R32(c.edi + 0xF0u));  // 002D3FD4 movss xmm2, dword ptr [edi+0xF0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002D3FDC mulss xmm0, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D3FE0 mulss xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002D3FE4 subss xmm0, xmm1
        fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 002D3FEB movss [esp+0x0C], xmm2
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002D3FF1 movss [esp+0x08], xmm0
        if (fa > fb) goto loc_002D4043;  // 002D3FF7 jnbe 0x002D4043
        x87_push(c, double(F(c.esp + 0x10u)));  // 002D3FF9 fld [esp+0x10]
        c.esi = c.esp + 0x30u;  // 002D3FFD lea esi, [esp+0x30]
        { uint32_t ea = (uint32_t)(0x83EC68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D4001 fmul [0x0083EC68]
        c.eax = c.esp + 0x20u;  // 002D4007 lea eax, [esp+0x20]
        FstpF(c, c.esp + 0x4u);  // 002D400B fstp [esp+0x04]
        CallAt(c, 0x002A3240, 0x002D4014);  // 002D400F call 0x002A3240
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D4014 fdivr [esp+0x04]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002D4018 fld [esp+0x10]
        { ST(c, 0) = -ST(c, 0); }  // 002D401C fchs
        x87_push(c, double(F(c.esp + 0x8u)));  // 002D401E fld [esp+0x08]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D4022 fsqrt
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002D4024 fst [esp+0x08]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 002D4028 fsubp st1, st0
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D402A fdiv [esp+0x0C]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002D402E faddp st1, st0
        x87_push(c, double(F(c.edi + 0x120u)));  // 002D4030 fld [edi+0x120]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002D4036 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D4038 fstp st0
        if (!(da > db)) goto loc_002D4043;  // 002D403A jbe 0x002D4043
    }
    c.eax = 0u;  // 002D403C xor eax, eax
    c.esi = Pop(c);  // 002D403E pop esi
    c.esp = c.ebp;  // 002D403F mov esp, ebp
    c.ebp = Pop(c);  // 002D4041 pop ebp
    return Ret(c);  // 002D4042 ret
loc_002D4043:
    c.eax = 0x1u;  // 002D4043 mov eax, 0x01
    c.esi = Pop(c);  // 002D4048 pop esi
    c.esp = c.ebp;  // 002D4049 mov esp, ebp
    c.ebp = Pop(c);  // 002D404B pop ebp
    return Ret(c);  // 002D404C ret
}

// CM_VerticalCylinderBlocksSight (002D4050)
// the vertical cylinder version: radius the trace's (+0x164) plus the extra, half height +0x168 - radius + height; a
// start inside the circle blocks (0) when also within the half height of the origin, else not (1); outside, the 2D
// quadratic as CM_SphereBlocksSight (the difference normalized with its z cleared, in the game's frame), and a hit
// below the trace's fraction blocks (0) when the hit height (start z + (t - nudge) * dir z, less the origin's) is
// within the half height
void CM_VerticalCylinderBlocksSight(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002D4050 push ebp
    c.ebp = c.esp;  // 002D4051 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D4053 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 002D4056 sub esp, 0x38
    c.xmm[1] = M128(c.edi);  // 002D4059 movaps xmm1, [edi]
    Push(c, c.ebx);  // 002D405C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002D405D mov ebx, [ebp+0x08]
    c.xmm[0] = M128(c.ebx);  // 002D4060 movaps xmm0, [ebx]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D4063 subps xmm1, xmm0
    M128(c.esp + 0x1Cu) = c.xmm[1];  // 002D4066 movaps [esp+0x1C], xmm1
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 002D406B movss xmm3, dword ptr [esp+0x1C]
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 002D4071 movss xmm4, dword ptr [esp+0x20]
    LoadSS(c, 1, R32(c.edi + 0x164u));  // 002D4077 movss xmm1, dword ptr [edi+0x164]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp + 0x10u));  // 002D407F addss xmm1, [ebp+0x10]
    c.xmm[0] = c.xmm[3];  // 002D4084 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D4087 mulss xmm0, xmm3
    c.xmm[2] = c.xmm[4];  // 002D408B movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002D408E mulss xmm2, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D4092 addss xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 002D4096 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D4099 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002D409D subss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002D40A1 xorps xmm2, xmm2
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.esi);  // 002D40A7 push esi
    if (fa >= fb) {  // 002D40A8 jb 0x002D40E3
        LoadSS(c, 0, R32(c.edi + 0x168u));  // 002D40AA movss xmm0, dword ptr [edi+0x168]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x164u);  // 002D40B2 subss xmm0, [edi+0x164]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 002D40BA addss xmm0, [ebp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 002D40BF movss xmm1, dword ptr [esp+0x28]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D41D6;  // 002D40C8 jnbe 0x002D41D6
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002D40CE subss xmm2, xmm0
        if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_002D41D6;  // 002D40D5 jnbe 0x002D41D6
        c.eax = 0u;  // 002D40DB xor eax, eax
        c.esi = Pop(c);  // 002D40DD pop esi
        c.ebx = Pop(c);  // 002D40DE pop ebx
        c.esp = c.ebp;  // 002D40DF mov esp, ebp
        c.ebp = Pop(c);  // 002D40E1 pop ebp
        return Ret(c);  // 002D40E2 ret
    }
    LoadSS(c, 1, R32(c.edi + 0xE0u));  // 002D40E3 movss xmm1, dword ptr [edi+0xE0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D40EB mulss xmm1, xmm3
    LoadSS(c, 3, R32(c.edi + 0xE4u));  // 002D40EF movss xmm3, dword ptr [edi+0xE4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002D40F7 mulss xmm3, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D40FB addss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002D4102 movss [esp+0x10], xmm1
    if (fa >= fb) goto loc_002D41D6;  // 002D4108 jnb 0x002D41D6
    LoadSS(c, 3, R32(c.edi + 0xF0u));  // 002D410E movss xmm3, dword ptr [edi+0xF0]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002D4116 movss [esp+0x1C], xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002D411C mulss xmm1, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002D4120 mulss xmm3, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002D4124 subss xmm1, xmm3
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D412B movss [esp+0x18], xmm1
    if (fa > fb) goto loc_002D41D6;  // 002D4131 jnbe 0x002D41D6
    x87_push(c, double(F(c.esp + 0x10u)));  // 002D4137 fld [esp+0x10]
    c.esi = c.esp + 0x30u;  // 002D413B lea esi, [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EC68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D413F fmul [0x0083EC68]
    c.eax = c.esp + 0x20u;  // 002D4145 lea eax, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002D4149 movss [esp+0x28], xmm2
    FstpF(c, c.esp + 0x14u);  // 002D414F fstp [esp+0x14]
    CallAt(c, 0x002A3240, 0x002D4158);  // 002D4153 call 0x002A3240
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D4158 fdivr [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 002D415C fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002D4160 fld [esp+0x10]
    { ST(c, 0) = -ST(c, 0); }  // 002D4164 fchs
    x87_push(c, double(F(c.esp + 0x18u)));  // 002D4166 fld [esp+0x18]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D416A fsqrt
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002D416C fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002D416E fxch st1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 002D4170 fsubp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D4172 fdiv [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D4176 fadd [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002D417A fst [esp+0x10]
    x87_push(c, double(F(c.edi + 0x120u)));  // 002D417E fld [edi+0x120]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002D4184 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D4186 fstp st0
    if (!(da > db)) goto loc_002D41D6;  // 002D4188 jbe 0x002D41D6
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002D418A movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 002D4190 subss xmm0, [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0xE8u));  // 002D4196 mulss xmm0, [edi+0xE8]
    LoadSS(c, 1, R32(c.edi + 0x168u));  // 002D419E movss xmm1, dword ptr [edi+0x168]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x164u);  // 002D41A6 subss xmm1, [edi+0x164]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 002D41AE addss xmm0, [edi+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp + 0xCu));  // 002D41B3 addss xmm1, [ebp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 002D41B8 subss xmm0, [ebx+0x08]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002D41D6;  // 002D41C0 jnbe 0x002D41D6
    c.xmm[2] = X86Xmm{};  // 002D41C2 xorps xmm2, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002D41C5 subss xmm2, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_002D41D6;  // 002D41CC jnbe 0x002D41D6
    c.eax = 0u;  // 002D41CE xor eax, eax
    c.esi = Pop(c);  // 002D41D0 pop esi
    c.ebx = Pop(c);  // 002D41D1 pop ebx
    c.esp = c.ebp;  // 002D41D2 mov esp, ebp
    c.ebp = Pop(c);  // 002D41D4 pop ebp
    return Ret(c);  // 002D41D5 ret
loc_002D41D6:
    c.esi = Pop(c);  // 002D41D6 pop esi
    c.eax = 0x1u;  // 002D41D7 mov eax, 0x01
    c.ebx = Pop(c);  // 002D41DC pop ebx
    c.esp = c.ebp;  // 002D41DD mov esp, ebp
    c.ebp = Pop(c);  // 002D41DF pop ebp
    return Ret(c);  // 002D41E0 ret
}

// CM_ModelBrushesBlockSight (002D41F0)
// the sight version: the first brush of the model in the trace's content mask (+0xf8) the box trace hits; its result
void CM_ModelBrushesBlockSight(X86Context& c) {
    uint32_t ua = 0;
    ua = c.esi;
    Push(c, c.ebp);  // 002D41F2 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002D41F3 mov ebp, [esp+0x08]
    if (ua == 0) {  // 002D41F7 jnz 0x002D41FD
        c.eax = 0u;  // 002D41F9 xor eax, eax
        c.ebp = Pop(c);  // 002D41FB pop ebp
        return Ret(c);  // 002D41FC ret
    }
    c.eax = R32(c.esi);  // 002D41FD mov eax, [esi]
    Push(c, c.ebx);  // 002D41FF push ebx
    c.ebx = 0u;  // 002D4200 xor ebx, ebx
    ua = c.eax;
    Push(c, c.edi);  // 002D4204 push edi
    if (int32_t(ua) <= 0) goto loc_002D423F;  // 002D4205 jle 0x002D423F
    c.edi = 0u;  // 002D4207 xor edi, edi
    // 002D4209 lea esp, [esp] (filler)
loc_002D4210:
    c.eax = R32(c.esi + 0x4u);  // 002D4210 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 1 + 0x8u);  // 002D4213 mov ecx, [eax+edi*1+0x08]
    c.edx = R32(c.ebp + 0xF8u);  // 002D4217 mov edx, [ebp+0xF8]
    c.eax = c.eax + c.edi;  // 002D421D add eax, edi
    if ((c.edx & c.ecx) != 0) {  // 002D4221 jz 0x002D4235
        Push(c, c.eax);  // 002D4223 push eax
        c.eax = c.ebp;  // 002D4224 mov eax, ebp
        CallAt(c, 0x002CBCA0, 0x002D422B);  // 002D4226 call 0x002CBCA0
        c.eax = (c.eax & 0xFF);  // 002D422B movzx eax, al
        c.esp = c.esp + 0x4u;  // 002D422E add esp, 0x04
        if (c.eax != 0) goto loc_002D4241;  // 002D4233 jnz 0x002D4241
    }
    c.eax = R32(c.esi);  // 002D4235 mov eax, [esi]
    c.ebx = c.ebx + 1u;  // 002D4237 inc ebx
    c.edi = c.edi + 0x40u;  // 002D4238 add edi, 0x40
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002D4210;  // 002D423D jl 0x002D4210
loc_002D423F:
    c.eax = 0u;  // 002D423F xor eax, eax
loc_002D4241:
    c.edi = Pop(c);  // 002D4241 pop edi
    c.ebx = Pop(c);  // 002D4242 pop ebx
    c.ebp = Pop(c);  // 002D4243 pop ebp
    return Ret(c);  // 002D4244 ret
}

// CM_TraceCapsuleThroughTempBox (002D4360)
// Q3's CM_TraceCapsuleThroughTempBox: the setup with sizes, then the capsule trace (with +0x160, always set here) or
// the box trace through the box model's brush
void CM_TraceCapsuleThroughTempBox(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D4360 push ebp
    c.ebp = c.esp;  // 002D4361 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D4363 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 002D4366 sub esp, 0x3C
    LoadSS(c, 1, R32(0x83EB24u));  // 002D4369 movss xmm1, dword ptr [0x0083EB24]
    Push(c, c.edi);  // 002D4371 push edi
    c.edi = R32(0x95F504u);  // 002D4372 mov edi, [0x0095F504]
    c.eax = c.edi + 0x20u;  // 002D4378 lea eax, [edi+0x20]
    c.ecx = c.eax;  // 002D437B mov ecx, eax
    c.edx = R32(c.ecx);  // 002D437D mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002D437F mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002D4383 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002D4386 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D438A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D438D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002D4390 mov [esp+0x18], edx
    c.edx = R32(c.edi + 0x10u);  // 002D4394 mov edx, [edi+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 002D4397 mov [esp+0x1C], ecx
    c.ecx = R32(c.edi + 0x14u);  // 002D439B mov ecx, [edi+0x14]
    c.xmm[0] = M128(c.esp + 0x10u);  // 002D439E movaps xmm0, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 002D43A3 mov [esp+0x20], edx
    c.edx = R32(c.edi + 0x18u);  // 002D43A7 mov edx, [edi+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 002D43AA mov [esp+0x24], ecx
    c.ecx = R32(c.edi + 0x1Cu);  // 002D43AE mov ecx, [edi+0x1C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D43B1 shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x28u, c.edx);  // 002D43B5 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 002D43B9 mov [esp+0x2C], ecx
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D43BD movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002D43C2 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002D43C5 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002D43C8 mulps xmm0, xmm1
    c.xmm[1] = M128(c.eax);  // 002D43CB movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D43CE subps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 002D43D1 movaps [esp+0x30], xmm1
    c.xmm[1] = M128(c.esi);  // 002D43D6 movaps xmm1, [esi]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D43D9 subps xmm1, xmm0
    M128(c.esi) = c.xmm[1];  // 002D43DC movaps [esi], xmm1
    c.xmm[1] = M128(c.esi + 0x10u);  // 002D43DF movaps xmm1, [esi+0x10]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D43E3 subps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002D43E6 movss xmm0, dword ptr [esp+0x38]
    M128(c.esi + 0x10u) = c.xmm[1];  // 002D43EC movaps [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002D43F0 movss xmm1, dword ptr [esp+0x30]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x160u, 0x1u);  // 002D43F9 mov dword ptr [esi+0x160], 0x01
    if (fa > fb) {  // 002D4403 jbe 0x002D4408
        c.xmm[1] = c.xmm[0];  // 002D4405 movaps xmm1, xmm0
    }
    W32(c.esi + 0x164u, c.xmm[1].u[0]);  // 002D4408 movss [esi+0x164], xmm1
    c.xmm[1] = X86Xmm{};  // 002D4410 xorps xmm1, xmm1
    W32(c.esi + 0x168u, c.xmm[0].u[0]);  // 002D4413 movss [esi+0x168], xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 002D441B movss [esi+0x140], xmm1
    W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 002D4423 movss [esi+0x144], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x164u);  // 002D442B subss xmm0, [esi+0x164]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 002D4433 movss [esi+0x148], xmm0
    c.edx = R32(c.esi + 0x164u);  // 002D443B mov edx, [esi+0x164]
    W32(c.esi + 0x150u, c.edx);  // 002D4441 mov [esi+0x150], edx
    c.eax = R32(c.esi + 0x164u);  // 002D4447 mov eax, [esi+0x164]
    W32(c.esi + 0x154u, c.eax);  // 002D444D mov [esi+0x154], eax
    c.ecx = R32(c.esi + 0x168u);  // 002D4453 mov ecx, [esi+0x168]
    W32(c.esi + 0x158u, c.ecx);  // 002D4459 mov [esi+0x158], ecx
    c.edx = R32(c.edi + 0x4u);  // 002D445F mov edx, [edi+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002D4462 mov eax, [edx+0x08]
    Push(c, c.eax);  // 002D4465 push eax
    c.ecx = c.esi + 0x40u;  // 002D4466 lea ecx, [esi+0x40]
    c.eax = c.esi + 0x50u;  // 002D4469 lea eax, [esi+0x50]
    Push(c, c.ecx);  // 002D446C push ecx
    c.edx = 0u;  // 002D446D xor edx, edx
    CallAt(c, 0x002CCC50, 0x002D4474);  // 002D446F call 0x002CCC50
    c.eax = R32(c.esi + 0x160u);  // 002D4474 mov eax, [esi+0x160]
    c.esp = c.esp + 0x8u;  // 002D447A add esp, 0x08
    if (c.eax != 0) {  // 002D447F jz 0x002D4494
        c.edx = R32(c.edi + 0x4u);  // 002D4481 mov edx, [edi+0x04]
        Push(c, c.edx);  // 002D4484 push edx
        c.ecx = c.esi;  // 002D4485 mov ecx, esi
        CallAt(c, 0x002CB890, 0x002D448C);  // 002D4487 call 0x002CB890
        c.esp = c.esp + 0x4u;  // 002D448C add esp, 0x04
        c.edi = Pop(c);  // 002D448F pop edi
        c.esp = c.ebp;  // 002D4490 mov esp, ebp
        c.ebp = Pop(c);  // 002D4492 pop ebp
        return Ret(c);  // 002D4493 ret
    }
    c.eax = R32(c.edi + 0x4u);  // 002D4494 mov eax, [edi+0x04]
    Push(c, c.eax);  // 002D4497 push eax
    c.eax = c.esi;  // 002D4498 mov eax, esi
    CallAt(c, 0x002CBCA0, 0x002D449F);  // 002D449A call 0x002CBCA0
    c.esp = c.esp + 0x4u;  // 002D449F add esp, 0x04
    c.edi = Pop(c);  // 002D44A2 pop edi
    c.esp = c.ebp;  // 002D44A3 mov esp, ebp
    c.ebp = Pop(c);  // 002D44A5 pop ebp
    return Ret(c);  // 002D44A6 ret
}

// CM_TraceThroughVerticalCylinder (002D44B0)
// Q3's CM_TraceThroughVerticalCylinder: CM_TraceThroughSphere in x and y with the radius +0x164 plus extra, the half
// height (+0x168 - +0x164 + height) checked at the start (inside: fraction 0, allsolid, the flat normal over its
// length, the box model's contents, startsolid when the end is inside too; 0) or at the hit (fraction at least 0, the
// unit normal from Vec4Normalize, the contents; 0). No hit is 1. The vector and its unit are in the game's frame
void CM_TraceThroughVerticalCylinder(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002D44B0 push ebp
    c.ebp = c.esp;  // 002D44B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D44B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 002D44B6 sub esp, 0x48
    c.xmm[1] = M128(c.edi);  // 002D44B9 movaps xmm1, [edi]
    c.xmm[3] = X86Xmm{};  // 002D44BC xorps xmm3, xmm3
    Push(c, c.ebx);  // 002D44BF push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002D44C0 mov ebx, [ebp+0x08]
    c.xmm[0] = M128(c.ebx);  // 002D44C3 movaps xmm0, [ebx]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D44C6 subps xmm1, xmm0
    LoadSS(c, 0, R32(c.edi + 0x164u));  // 002D44C9 movss xmm0, dword ptr [edi+0x164]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x10u));  // 002D44D1 addss xmm0, [ebp+0x10]
    M128(c.esp + 0x1Cu) = c.xmm[1];  // 002D44D6 movaps [esp+0x1C], xmm1
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 002D44DB movss xmm4, dword ptr [esp+0x20]
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 002D44E1 movss xmm5, dword ptr [esp+0x1C]
    c.xmm[2] = c.xmm[4];  // 002D44E7 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002D44EA mulss xmm2, xmm4
    c.xmm[1] = c.xmm[5];  // 002D44EE movaps xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002D44F1 mulss xmm1, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D44F5 addss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002D44F9 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D44FC mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002D4500 subss xmm2, xmm1
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.esi);  // 002D4507 push esi
    if (!(fa >= fb)) goto loc_002D466F;  // 002D4508 jb 0x002D466F
    LoadSS(c, 2, R32(c.edi + 0x168u));  // 002D450E movss xmm2, dword ptr [edi+0x168]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x164u);  // 002D4516 subss xmm2, [edi+0x164]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0xCu));  // 002D451E addss xmm2, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002D4523 movss xmm0, dword ptr [esp+0x28]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002D47BE;  // 002D452C jnbe 0x002D47BE
    c.xmm[4] = c.xmm[3];  // 002D4532 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002D4535 subss xmm4, xmm2
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) goto loc_002D47BE;  // 002D453C jnbe 0x002D47BE
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002D4542 movss [esp+0x28], xmm3
    c.xmm[1] = M128(c.esp + 0x20u);  // 002D4548 movaps xmm1, [esp+0x20]
    c.xmm[0] = c.xmm[1];  // 002D454D movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 002D4550 mulps xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 002D4553 movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 002D4556 movaps xmm6, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 002D4559 shufps xmm5, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 002D455D shufps xmm6, xmm0, 0x55
    SetLow8(c.ecx, 0x1u);  // 002D4561 mov cl, 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D4563 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D4567 addss xmm0, xmm5
    W32(c.edi + 0x120u, c.xmm[3].u[0]);  // 002D456B movss [edi+0x120], xmm3
    W8(c.edi + 0x13Du, uint8_t((c.ecx & 0xFF)));  // 002D4573 mov byte ptr [edi+0x13D], cl
    c.xmm[5] = M128(0x82E680u);  // 002D4579 movaps xmm5, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    M128(c.esp + 0x40u) = c.xmm[0];  // 002D4583 movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 002D4588 jnz 0x002D45AC
        c.eax = R32(c.esp + 0x40u);  // 002D458A mov eax, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 002D458E mov edx, [esp+0x44]
        W32(c.esp + 0x30u, c.eax);  // 002D4592 mov [esp+0x30], eax
        c.eax = R32(c.esp + 0x48u);  // 002D4596 mov eax, [esp+0x48]
        W32(c.esp + 0x34u, c.edx);  // 002D459A mov [esp+0x34], edx
        c.edx = R32(c.esp + 0x4Cu);  // 002D459E mov edx, [esp+0x4C]
        W32(c.esp + 0x38u, c.eax);  // 002D45A2 mov [esp+0x38], eax
        W32(c.esp + 0x3Cu, c.edx);  // 002D45A6 mov [esp+0x3C], edx
        goto loc_002D45EA;  // 002D45AA jmp 0x002D45EA
    }
    c.xmm[6] = M128(0x82E670u);  // 002D45AC movaps xmm6, [0x0082E670]
    M128(c.esp + 0x40u) = c.xmm[0];  // 002D45B3 movaps [esp+0x40], xmm0
    { float a = c.xmm[5].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[5].f[0] = 1.0f / std::sqrt(b); }  // 002D45B8 rsqrtss xmm5, xmm0
    W32(c.esp + 0x40u, c.xmm[5].u[0]);  // 002D45BC movss [esp+0x40], xmm5
    c.xmm[5] = M128(c.esp + 0x40u);  // 002D45C2 movaps xmm5, [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D45C7 mulss xmm0, xmm5
    c.xmm[7] = c.xmm[0];  // 002D45CB movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002D45CE mulss xmm7, xmm5
    c.xmm[5] = M128(0x82E660u);  // 002D45D2 movaps xmm5, [0x0082E660]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 002D45D9 subss xmm5, xmm7
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002D45DD mulss xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002D45E1 mulss xmm5, xmm6
    M128(c.esp + 0x30u) = c.xmm[5];  // 002D45E5 movaps [esp+0x30], xmm5
loc_002D45EA:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002D45EA movss xmm0, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002D45F3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002D45F7 jnp 0x002D4610
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002D45F9 movss xmm0, xmm0
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D45FD shufps xmm0, xmm0, 0x00
        c.xmm[3] = c.xmm[0];  // 002D4601 movaps xmm3, xmm0
        ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 002D4604 shufps xmm3, xmm0, 0x00
        DivPs(c.xmm[1], c.xmm[3]);  // 002D4608 divps xmm1, xmm3
        M128(c.esp + 0x20u) = c.xmm[1];  // 002D460B movaps [esp+0x20], xmm1
    }
    c.edx = R32(c.esp + 0x20u);  // 002D4610 mov edx, [esp+0x20]
    c.xmm[1] = M128(c.edi + 0x10u);  // 002D4614 movaps xmm1, [edi+0x10]
    c.eax = c.edi + 0x110u;  // 002D4618 lea eax, [edi+0x110]
    W32(c.eax, c.edx);  // 002D461E mov [eax], edx
    c.edx = R32(c.esp + 0x24u);  // 002D4620 mov edx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 002D4624 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 002D4627 mov edx, [esp+0x28]
    W32(c.eax + 0x8u, c.edx);  // 002D462B mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 002D462E mov edx, [esp+0x2C]
    W32(c.eax + 0xCu, c.edx);  // 002D4632 mov [eax+0x0C], edx
    c.eax = R32(0x95F504u);  // 002D4635 mov eax, [0x0095F504]
    c.edx = R32(c.eax + 0x4u);  // 002D463A mov edx, [eax+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002D463D mov eax, [edx+0x08]
    W32(c.edi + 0x128u, c.eax);  // 002D4640 mov [edi+0x128], eax
    c.xmm[0] = M128(c.ebx);  // 002D4646 movaps xmm0, [ebx]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D4649 subps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 002D464C movaps [esp+0x20], xmm1
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002D4651 movss xmm0, dword ptr [esp+0x28]
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_002D4667;  // 002D465A jb 0x002D4667
    if (!(c.xmm[0].f[0] >= c.xmm[4].f[0])) goto loc_002D4667;  // 002D465F jb 0x002D4667
    W8(c.edi + 0x13Cu, uint8_t((c.ecx & 0xFF)));  // 002D4661 mov byte ptr [edi+0x13C], cl
loc_002D4667:
    c.eax = 0u;  // 002D4667 xor eax, eax
    c.esi = Pop(c);  // 002D4669 pop esi
    c.ebx = Pop(c);  // 002D466A pop ebx
    c.esp = c.ebp;  // 002D466B mov esp, ebp
    c.ebp = Pop(c);  // 002D466D pop ebp
    return Ret(c);  // 002D466E ret
loc_002D466F:
    LoadSS(c, 1, R32(c.edi + 0xE4u));  // 002D466F movss xmm1, dword ptr [edi+0xE4]
    LoadSS(c, 0, R32(c.edi + 0xE0u));  // 002D4677 movss xmm0, dword ptr [edi+0xE0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002D467F mulss xmm1, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D4683 mulss xmm0, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D4687 addss xmm1, xmm0
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002D468E movss [esp+0x10], xmm1
    if (fa >= fb) goto loc_002D47BE;  // 002D4694 jnb 0x002D47BE
    LoadSS(c, 4, R32(c.edi + 0xE4u));  // 002D469A movss xmm4, dword ptr [edi+0xE4]
    LoadSS(c, 0, R32(c.edi + 0xE0u));  // 002D46A2 movss xmm0, dword ptr [edi+0xE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002D46AA mulss xmm0, xmm0
    c.xmm[5] = c.xmm[4];  // 002D46AE movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002D46B1 mulss xmm5, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D46B5 addss xmm0, xmm5
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D46B9 movss [esp+0x1C], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002D46BF mulss xmm1, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D46C3 mulss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002D46C7 subss xmm1, xmm0
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D46CE movss [esp+0x18], xmm1
    if (fa > fb) goto loc_002D47BE;  // 002D46D4 jnbe 0x002D47BE
    c.esi = c.esp + 0x40u;  // 002D46DA lea esi, [esp+0x40]
    c.eax = c.esp + 0x20u;  // 002D46DE lea eax, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002D46E2 movss [esp+0x28], xmm3
    CallAt(c, 0x002A3240, 0x002D46ED);  // 002D46E8 call 0x002A3240
    { uint32_t ea = (uint32_t)(0x83EC68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D46ED fmul [0x0083EC68]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D46F3 fdiv [esp+0x10]
    FstpF(c, c.esp + 0x14u);  // 002D46F7 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002D46FB fld [esp+0x10]
    { ST(c, 0) = -ST(c, 0); }  // 002D46FF fchs
    x87_push(c, double(F(c.esp + 0x18u)));  // 002D4701 fld [esp+0x18]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D4705 fsqrt
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002D4707 fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002D4709 fxch st1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 002D470B fsubp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D470D fdiv [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D4711 fadd [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002D4715 fst [esp+0x10]
    x87_push(c, double(F(c.edi + 0x120u)));  // 002D4719 fld [edi+0x120]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002D471F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D4721 fstp st0
    if (!(da > db)) goto loc_002D47BE;  // 002D4723 jbe 0x002D47BE
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 002D4729 movss xmm3, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.edi + 0x168u));  // 002D472F movss xmm1, dword ptr [edi+0x168]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x164u);  // 002D4737 subss xmm1, [edi+0x164]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp + 0xCu));  // 002D473F addss xmm1, [ebp+0x0C]
    c.xmm[0] = c.xmm[3];  // 002D4744 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 002D4747 subss xmm0, [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0xE8u));  // 002D474D mulss xmm0, [edi+0xE8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 002D4755 addss xmm0, [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 002D475A subss xmm0, [ebx+0x08]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002D47BE;  // 002D4762 jnbe 0x002D47BE
    c.xmm[2] = X86Xmm{};  // 002D4764 xorps xmm2, xmm2
    c.xmm[4] = c.xmm[2];  // 002D4767 movaps xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002D476A subss xmm4, xmm1
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) goto loc_002D47BE;  // 002D4771 jnbe 0x002D47BE
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 002D4776 jbe 0x002D477B
        c.xmm[2] = c.xmm[3];  // 002D4778 movaps xmm2, xmm3
    }
    c.edx = R32(c.esp + 0x40u);  // 002D477B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 002D477F mov eax, [esp+0x44]
    c.ecx = c.edi + 0x110u;  // 002D4783 lea ecx, [edi+0x110]
    W32(c.ecx, c.edx);  // 002D4789 mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 002D478B mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 002D478F mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x4Cu);  // 002D4792 mov eax, [esp+0x4C]
    W32(c.ecx + 0x8u, c.edx);  // 002D4796 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 002D4799 mov [ecx+0x0C], eax
    c.ecx = R32(0x95F504u);  // 002D479C mov ecx, [0x0095F504]
    W32(c.edi + 0x120u, c.xmm[2].u[0]);  // 002D47A2 movss [edi+0x120], xmm2
    c.edx = R32(c.ecx + 0x4u);  // 002D47AA mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002D47AD mov eax, [edx+0x08]
    W32(c.edi + 0x128u, c.eax);  // 002D47B0 mov [edi+0x128], eax
    c.eax = 0u;  // 002D47B6 xor eax, eax
    c.esi = Pop(c);  // 002D47B8 pop esi
    c.ebx = Pop(c);  // 002D47B9 pop ebx
    c.esp = c.ebp;  // 002D47BA mov esp, ebp
    c.ebp = Pop(c);  // 002D47BC pop ebp
    return Ret(c);  // 002D47BD ret
loc_002D47BE:
    c.esi = Pop(c);  // 002D47BE pop esi
    c.eax = 0x1u;  // 002D47BF mov eax, 0x01
    c.ebx = Pop(c);  // 002D47C4 pop ebx
    c.esp = c.ebp;  // 002D47C5 mov esp, ebp
    c.ebp = Pop(c);  // 002D47C7 pop ebp
    return Ret(c);  // 002D47C8 ret
}

// CM_TraceThroughSphere (002D47D0)
// Q3's CM_TraceThroughSphere with the radius trace work +0x164 plus extra: a start inside gives fraction 0, allsolid,
// the plane normal start - origin over its length (rsqrtss and one Newton step, not divided when 0), startsolid when
// the end is inside too, and 0. Else with the trace delta (+0xe0, its squared length +0xf0): no hit is 1; a hit
// (x87 quadratic at the game's precision, the length from Vec4Normalize on the x87 times the nudge) nearer than the
// fraction stores the unit normal, the fraction (at least 0) and the temporary box model's contents, and 0
void CM_TraceThroughSphere(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002D47D0 push ebp
    c.ebp = c.esp;  // 002D47D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D47D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 002D47D6 sub esp, 0x3C
    Push(c, c.esi);  // 002D47D9 push esi
    c.xmm[0] = M128(c.ecx);  // 002D47DA movaps xmm0, [ecx]
    c.xmm[1] = M128(c.eax);  // 002D47DD movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D47E0 subps xmm1, xmm0
    LoadSS(c, 0, R32(c.edi + 0x164u));  // 002D47E3 movss xmm0, dword ptr [edi+0x164]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 002D47EB addss xmm0, [ebp+0x0C]
    c.xmm[4] = c.xmm[0];  // 002D47F0 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002D47F3 mulss xmm4, xmm0
    c.xmm[0] = c.xmm[1];  // 002D47F7 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 002D47FA mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002D47FD movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D4800 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[2];  // 002D4804 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 002D4807 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D480A shufps xmm2, xmm0, 0x55
    c.xmm[5] = c.xmm[0];  // 002D480E movaps xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 002D4811 addss xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 002D4815 movaps xmm2, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D4818 addss xmm2, xmm3
    c.xmm[3].u[0] = c.xmm[4].u[0];  // 002D481C movss xmm3, xmm4
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 002D4820 shufps xmm3, xmm3, 0x00
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002D4824 subss xmm2, xmm3
    c.xmm[3] = X86Xmm{};  // 002D4828 xorps xmm3, xmm3
    M128(c.esp + 0x30u) = c.xmm[2];  // 002D482B movaps [esp+0x30], xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 002D4830 movss xmm2, dword ptr [esp+0x30]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x10u) = c.xmm[1];  // 002D4839 movaps [esp+0x10], xmm1
    if (!(fa >= fb)) goto loc_002D4960;  // 002D483E jb 0x002D4960
    c.xmm[2] = c.xmm[0];  // 002D4844 movaps xmm2, xmm0
    c.xmm[5] = c.xmm[0];  // 002D4847 movaps xmm5, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D484A shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 002D484E shufps xmm5, xmm0, 0x55
    SetLow8(c.edx, 0x1u);  // 002D4852 mov dl, 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D4854 addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D4858 addss xmm0, xmm2
    W32(c.edi + 0x120u, c.xmm[3].u[0]);  // 002D485C movss [edi+0x120], xmm3
    W8(c.edi + 0x13Du, uint8_t((c.edx & 0xFF)));  // 002D4864 mov byte ptr [edi+0x13D], dl
    c.xmm[2] = M128(0x82E680u);  // 002D486A movaps xmm2, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x30u) = c.xmm[0];  // 002D4874 movaps [esp+0x30], xmm0
    if (!((fa < fb || fa > fb))) {  // 002D4879 jnz 0x002D489D
        c.eax = R32(c.esp + 0x30u);  // 002D487B mov eax, [esp+0x30]
        W32(c.esp + 0x20u, c.eax);  // 002D487F mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x34u);  // 002D4883 mov eax, [esp+0x34]
        W32(c.esp + 0x24u, c.eax);  // 002D4887 mov [esp+0x24], eax
        c.eax = R32(c.esp + 0x38u);  // 002D488B mov eax, [esp+0x38]
        W32(c.esp + 0x28u, c.eax);  // 002D488F mov [esp+0x28], eax
        c.eax = R32(c.esp + 0x3Cu);  // 002D4893 mov eax, [esp+0x3C]
        W32(c.esp + 0x2Cu, c.eax);  // 002D4897 mov [esp+0x2C], eax
        goto loc_002D48DB;  // 002D489B jmp 0x002D48DB
    }
    c.xmm[5] = M128(0x82E670u);  // 002D489D movaps xmm5, [0x0082E670]
    M128(c.esp + 0x30u) = c.xmm[0];  // 002D48A4 movaps [esp+0x30], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 002D48A9 rsqrtss xmm2, xmm0
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002D48AD movss [esp+0x30], xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 002D48B3 movaps xmm2, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D48B8 mulss xmm0, xmm2
    c.xmm[6] = c.xmm[0];  // 002D48BC movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002D48BF mulss xmm6, xmm2
    c.xmm[2] = M128(0x82E660u);  // 002D48C3 movaps xmm2, [0x0082E660]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 002D48CA subss xmm2, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002D48CE mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002D48D2 mulss xmm2, xmm5
    M128(c.esp + 0x20u) = c.xmm[2];  // 002D48D6 movaps [esp+0x20], xmm2
loc_002D48DB:
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002D48DB movss xmm0, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002D48E4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002D48E8 jnp 0x002D4901
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002D48EA movss xmm0, xmm0
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D48EE shufps xmm0, xmm0, 0x00
        c.xmm[2] = c.xmm[0];  // 002D48F2 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 002D48F5 shufps xmm2, xmm0, 0x00
        DivPs(c.xmm[1], c.xmm[2]);  // 002D48F9 divps xmm1, xmm2
        M128(c.esp + 0x10u) = c.xmm[1];  // 002D48FC movaps [esp+0x10], xmm1
    }
    c.esi = R32(c.esp + 0x10u);  // 002D4901 mov esi, [esp+0x10]
    c.eax = c.edi + 0x110u;  // 002D4905 lea eax, [edi+0x110]
    W32(c.eax, c.esi);  // 002D490B mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 002D490D mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 002D4911 mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 002D4914 mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 002D4918 mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 002D491B mov esi, [esp+0x1C]
    W32(c.eax + 0xCu, c.esi);  // 002D491F mov [eax+0x0C], esi
    c.xmm[1] = M128(c.ecx);  // 002D4922 movaps xmm1, [ecx]
    c.ecx = R32(c.ebp + 0x8u);  // 002D4925 mov ecx, [ebp+0x08]
    c.xmm[0] = M128(c.ecx);  // 002D4928 movaps xmm0, [ecx]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D492B subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D492E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D4931 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D4934 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D4937 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D493B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D493F addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4943 addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 002D4947 movaps [esp+0x30], xmm0
    if (c.xmm[4].f[0] >= F(c.esp + 0x30u)) {  // 002D4951 jb 0x002D4959
        W8(c.edi + 0x13Cu, uint8_t((c.edx & 0xFF)));  // 002D4953 mov byte ptr [edi+0x13C], dl
    }
    c.eax = 0u;  // 002D4959 xor eax, eax
    c.esi = Pop(c);  // 002D495B pop esi
    c.esp = c.ebp;  // 002D495C mov esp, ebp
    c.ebp = Pop(c);  // 002D495E pop ebp
    return Ret(c);  // 002D495F ret
loc_002D4960:
    c.xmm[0] = M128(c.edi + 0xE0u);  // 002D4960 movaps xmm0, [edi+0xE0]
    MulPs(c.xmm[0], c.xmm[1]);  // 002D4967 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D496A movaps xmm1, xmm0
    c.xmm[4] = c.xmm[0];  // 002D496D movaps xmm4, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D4970 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D4974 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D4978 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D497C addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 002D4980 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002D4985 movss xmm0, dword ptr [esp+0x20]
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_002D4A4F;  // 002D498E jnb 0x002D4A4F
    LoadSS(c, 1, R32(c.edi + 0xF0u));  // 002D4994 movss xmm1, dword ptr [edi+0xF0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002D499C mulss xmm0, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D49A0 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002D49A4 subss xmm0, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002D49AB movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002D49B1 movss [esp+0x08], xmm0
    if (fa > fb) goto loc_002D4A4F;  // 002D49B7 jnbe 0x002D4A4F
    c.esi = c.esp + 0x30u;  // 002D49BD lea esi, [esp+0x30]
    c.eax = c.esp + 0x10u;  // 002D49C1 lea eax, [esp+0x10]
    CallAt(c, 0x002A3240, 0x002D49CA);  // 002D49C5 call 0x002A3240
    { uint32_t ea = (uint32_t)(0x83EC68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D49CA fmul [0x0083EC68]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D49D0 fdiv [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002D49D4 fld [esp+0x20]
    { ST(c, 0) = -ST(c, 0); }  // 002D49D8 fchs
    x87_push(c, double(F(c.esp + 0x8u)));  // 002D49DA fld [esp+0x08]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D49DE fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002D49E0 fst [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 002D49E4 fsubp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D49E6 fdiv [esp+0x0C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002D49EA faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002D49EC fst [esp+0x08]
    x87_push(c, double(F(c.edi + 0x120u)));  // 002D49F0 fld [edi+0x120]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002D49F6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D49F8 fstp st0
    if (!(da > db)) goto loc_002D4A4F;  // 002D49FA jbe 0x002D4A4F
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002D49FC movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = X86Xmm{};  // 002D4A02 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002D4A08 jnbe 0x002D4A0D
        c.xmm[0] = c.xmm[1];  // 002D4A0A movaps xmm0, xmm1
    }
    c.eax = R32(c.esp + 0x30u);  // 002D4A0D mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 002D4A11 mov ecx, [esp+0x34]
    c.edx = c.edi + 0x110u;  // 002D4A15 lea edx, [edi+0x110]
    W32(c.edx, c.eax);  // 002D4A1B mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 002D4A1D mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 002D4A21 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002D4A24 mov ecx, [esp+0x3C]
    W32(c.edx + 0x8u, c.eax);  // 002D4A28 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 002D4A2B mov [edx+0x0C], ecx
    c.edx = R32(0x95F504u);  // 002D4A2E mov edx, [0x0095F504]
    W32(c.edi + 0x120u, c.xmm[0].u[0]);  // 002D4A34 movss [edi+0x120], xmm0
    c.eax = R32(c.edx + 0x4u);  // 002D4A3C mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 002D4A3F mov ecx, [eax+0x08]
    W32(c.edi + 0x128u, c.ecx);  // 002D4A42 mov [edi+0x128], ecx
    c.eax = 0u;  // 002D4A48 xor eax, eax
    c.esi = Pop(c);  // 002D4A4A pop esi
    c.esp = c.ebp;  // 002D4A4B mov esp, ebp
    c.ebp = Pop(c);  // 002D4A4D pop ebp
    return Ret(c);  // 002D4A4E ret
loc_002D4A4F:
    c.eax = 0x1u;  // 002D4A4F mov eax, 0x01
    c.esi = Pop(c);  // 002D4A54 pop esi
    c.esp = c.ebp;  // 002D4A55 mov esp, ebp
    c.ebp = Pop(c);  // 002D4A57 pop ebp
    return Ret(c);  // 002D4A58 ret
}

// CM_TraceThroughBrushes (002D4F10)
// each brush of the model in the trace's content mask (+0xf8) through the box trace, or the capsule trace with +0x160
// set, until the fraction (+0x120) is 0
void CM_TraceThroughBrushes(X86Context& c) {
    uint32_t ua = 0;
    if (c.edi == 0) goto loc_002D4F72;  // 002D4F12 jz 0x002D4F72
    c.eax = R32(c.edi);  // 002D4F14 mov eax, [edi]
    Push(c, c.ebp);  // 002D4F16 push ebp
    c.ebp = 0u;  // 002D4F17 xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_002D4F71;  // 002D4F1B jle 0x002D4F71
    Push(c, c.ebx);  // 002D4F1D push ebx
    c.ebx = 0u;  // 002D4F1E xor ebx, ebx
loc_002D4F20:
    c.eax = R32(c.edi + 0x4u);  // 002D4F20 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x8u);  // 002D4F23 mov ecx, [eax+ebx*1+0x08]
    c.edx = R32(c.esi + 0xF8u);  // 002D4F27 mov edx, [esi+0xF8]
    c.eax = c.eax + c.ebx;  // 002D4F2D add eax, ebx
    if ((c.edx & c.ecx) == 0) goto loc_002D4F66;  // 002D4F31 jz 0x002D4F66
    c.ecx = R32(c.esi + 0x160u);  // 002D4F33 mov ecx, [esi+0x160]
    ua = c.ecx;
    Push(c, c.eax);  // 002D4F3B push eax
    if (ua == 0) {  // 002D4F3C jnz 0x002D4F47
        c.eax = c.esi;  // 002D4F3E mov eax, esi
        CallAt(c, 0x002CBCA0, 0x002D4F45);  // 002D4F40 call 0x002CBCA0
        goto loc_002D4F4E;  // 002D4F45 jmp 0x002D4F4E
    }
    c.ecx = c.esi;  // 002D4F47 mov ecx, esi
    CallAt(c, 0x002CB890, 0x002D4F4E);  // 002D4F49 call 0x002CB890
loc_002D4F4E:
    LoadSS(c, 0, R32(c.esi + 0x120u));  // 002D4F4E movss xmm0, dword ptr [esi+0x120]
    c.esp = c.esp + 0x4u;  // 002D4F56 add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002D4F60 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D4F70;  // 002D4F64 jnp 0x002D4F70
loc_002D4F66:
    c.eax = R32(c.edi);  // 002D4F66 mov eax, [edi]
    c.ebp = c.ebp + 1u;  // 002D4F68 inc ebp
    c.ebx = c.ebx + 0x40u;  // 002D4F69 add ebx, 0x40
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002D4F20;  // 002D4F6E jl 0x002D4F20
loc_002D4F70:
    c.ebx = Pop(c);  // 002D4F70 pop ebx
loc_002D4F71:
    c.ebp = Pop(c);  // 002D4F71 pop ebp
loc_002D4F72:
    return Ret(c);  // 002D4F72 ret
}

// CM_SphereTouchesTriangle (002D4F80)
// CM_SphereTouchesTriangle: 0 when the plane distance of the sphere's center is further than the radius (an x87
// compare); else the center projected onto the plane, and its side of the three edges (packed cross products on yzx
// shuffles, dotted with the normal) against the limits at 0x0082e680: inside all three is 1, else the closest point
// on the triangle (0x000b0190, out and the projected point in the game's frame) within the radius. The answer is in
// al, the rest of eax is v2 or the closest point's out (the frame address)
void CM_SphereTouchesTriangle(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002D4F80 push ebp
    c.ebp = c.esp;  // 002D4F81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D4F83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 002D4F86 sub esp, 0x20
    c.edx = R32(c.ebp + 0xCu);  // 002D4F89 mov edx, [ebp+0x0C]
    c.xmm[5] = M128(c.edx);  // 002D4F8C movaps xmm5, [edx]
    c.xmm[2] = M128(c.esi);  // 002D4F8F movaps xmm2, [esi]
    c.xmm[0] = c.xmm[5];  // 002D4F92 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[2]);  // 002D4F95 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002D4F98 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D4F9B shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002D4F9F movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D4FA2 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D4FA6 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4FAA addss xmm0, xmm1
    c.xmm[1] = c.xmm[5];  // 002D4FAE movaps xmm1, xmm5
    ShufPs(c.xmm[1], c.xmm[5], 0xFFu);  // 002D4FB1 shufps xmm1, xmm5, 0xFF
    AddPs(c.xmm[0], c.xmm[1]);  // 002D4FB5 addps xmm0, xmm1
    M128(c.esp) = c.xmm[0];  // 002D4FB8 movaps [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 002D4FBC fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002D4FBF fabs
    x87_push(c, double(F(c.ebp + 0x8u)));  // 002D4FC1 fld [ebp+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002D4FC4 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002D4FC6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D4FC8 fstp st0
    if (da > db) goto loc_002D5121;  // 002D4FCA jnbe 0x002D5121
    LoadSS(c, 0, R32(c.esp));  // 002D4FD0 movss xmm0, dword ptr [esp]
    c.xmm[6] = M128(c.edi);  // 002D4FD5 movaps xmm6, [edi]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D4FD8 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[5];  // 002D4FDC movaps xmm1, xmm5
    MulPs(c.xmm[1], c.xmm[0]);  // 002D4FDF mulps xmm1, xmm0
    SubPs(c.xmm[2], c.xmm[1]);  // 002D4FE2 subps xmm2, xmm1
    c.xmm[1] = M128(c.ecx);  // 002D4FE5 movaps xmm1, [ecx]
    c.xmm[3] = c.xmm[2];  // 002D4FE8 movaps xmm3, xmm2
    SubPs(c.xmm[3], c.xmm[1]);  // 002D4FEB subps xmm3, xmm1
    c.xmm[7] = c.xmm[3];  // 002D4FEE movaps xmm7, xmm3
    ShufPs(c.xmm[7], c.xmm[3], 0xC9u);  // 002D4FF1 shufps xmm7, xmm3, 0xC9
    c.xmm[0] = c.xmm[6];  // 002D4FF5 movaps xmm0, xmm6
    SubPs(c.xmm[0], c.xmm[1]);  // 002D4FF8 subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002D4FFB movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xC9u);  // 002D4FFE shufps xmm4, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[7]);  // 002D5002 mulps xmm0, xmm7
    MulPs(c.xmm[4], c.xmm[3]);  // 002D5005 mulps xmm4, xmm3
    SubPs(c.xmm[0], c.xmm[4]);  // 002D5008 subps xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 002D500B shufps xmm0, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[5]);  // 002D500F mulps xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 002D5012 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D5015 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D5019 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D501C shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D5020 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D5024 addss xmm0, xmm3
    c.xmm[3] = M128(c.eax);  // 002D5028 movaps xmm3, [eax]
    M128(c.esp) = c.xmm[0];  // 002D502B movaps [esp], xmm0
    c.xmm[4] = c.xmm[2];  // 002D502F movaps xmm4, xmm2
    SubPs(c.xmm[1], c.xmm[3]);  // 002D5032 subps xmm1, xmm3
    SubPs(c.xmm[4], c.xmm[3]);  // 002D5035 subps xmm4, xmm3
    c.xmm[0] = c.xmm[1];  // 002D5038 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 002D503B shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[4]);  // 002D503F mulps xmm0, xmm4
    c.xmm[7] = c.xmm[4];  // 002D5042 movaps xmm7, xmm4
    ShufPs(c.xmm[7], c.xmm[4], 0xC9u);  // 002D5045 shufps xmm7, xmm4, 0xC9
    MulPs(c.xmm[1], c.xmm[7]);  // 002D5049 mulps xmm1, xmm7
    SubPs(c.xmm[1], c.xmm[0]);  // 002D504C subps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[2];  // 002D504F movaps [esp+0x10], xmm2
    SubPs(c.xmm[2], c.xmm[6]);  // 002D5054 subps xmm2, xmm6
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 002D5057 shufps xmm1, xmm1, 0xC9
    MulPs(c.xmm[1], c.xmm[5]);  // 002D505B mulps xmm1, xmm5
    c.xmm[0] = c.xmm[1];  // 002D505E movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xAAu);  // 002D5061 shufps xmm0, xmm1, 0xAA
    c.xmm[4] = c.xmm[1];  // 002D5065 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 002D5068 shufps xmm4, xmm1, 0x55
    SubPs(c.xmm[3], c.xmm[6]);  // 002D506C subps xmm3, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002D506F addss xmm1, xmm4
    c.xmm[4] = c.xmm[2];  // 002D5073 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xC9u);  // 002D5076 shufps xmm4, xmm2, 0xC9
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D507A addss xmm1, xmm0
    c.xmm[0] = c.xmm[3];  // 002D507E movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[3], 0xC9u);  // 002D5081 shufps xmm0, xmm3, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 002D5085 mulps xmm0, xmm2
    MulPs(c.xmm[3], c.xmm[4]);  // 002D5088 mulps xmm3, xmm4
    c.xmm[2] = c.xmm[3];  // 002D508B movaps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[0]);  // 002D508E subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 002D5091 shufps xmm2, xmm2, 0xC9
    MulPs(c.xmm[2], c.xmm[5]);  // 002D5095 mulps xmm2, xmm5
    c.xmm[0] = c.xmm[2];  // 002D5098 movaps xmm0, xmm2
    c.xmm[3] = c.xmm[2];  // 002D509B movaps xmm3, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xAAu);  // 002D509E shufps xmm0, xmm2, 0xAA
    ShufPs(c.xmm[3], c.xmm[2], 0x55u);  // 002D50A2 shufps xmm3, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D50A6 addss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002D50AA addss xmm2, xmm0
    c.xmm[0] = M128(0x82E680u);  // 002D50AE movaps xmm0, [0x0082E680]
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 002D50B5 shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp); X86Xmm a = c.xmm[2], b = kernel::G<X86Xmm>(ea); c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002D50B9 shufps xmm2, [esp], 0x08
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002D50BE cmpps xmm2, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D50C2 movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x7u) != 0) {  // 002D50C8 jz 0x002D511B
        c.edx = c.esp + 0x10u;  // 002D50CA lea edx, [esp+0x10]
        Push(c, c.edx);  // 002D50CE push edx
        Push(c, c.eax);  // 002D50CF push eax
        Push(c, c.ecx);  // 002D50D0 push ecx
        c.eax = c.esp + 0xCu;  // 002D50D1 lea eax, [esp+0x0C]
        Push(c, c.edi);  // 002D50D5 push edi
        Push(c, c.eax);  // 002D50D6 push eax
        CallAt(c, 0x000B0190, 0x002D50DC);  // 002D50D7 call 0x000B0190
        c.xmm[1] = M128(c.esi);  // 002D50DC movaps xmm1, [esi]
        c.xmm[0] = M128(c.esp + 0x14u);  // 002D50DF movaps xmm0, [esp+0x14]
        SubPs(c.xmm[0], c.xmm[1]);  // 002D50E4 subps xmm0, xmm1
        MulPs(c.xmm[0], c.xmm[0]);  // 002D50E7 mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 002D50EA movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D50ED shufps xmm1, xmm0, 0xAA
        c.xmm[2] = c.xmm[0];  // 002D50F1 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D50F4 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D50F8 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D50FC addss xmm0, xmm1
        M128(c.esp + 0x24u) = c.xmm[0];  // 002D5100 movaps [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002D5105 movss xmm0, dword ptr [ebp+0x08]
        c.xmm[1] = c.xmm[0];  // 002D510A movaps xmm1, xmm0
        c.esp = c.esp + 0x14u;  // 002D510D add esp, 0x14
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D5110 mulss xmm1, xmm0
        if (!(c.xmm[1].f[0] > F(c.esp + 0x10u))) goto loc_002D5121;  // 002D5119 jbe 0x002D5121
    }
    SetLow8(c.eax, 0x1u);  // 002D511B mov al, 0x01
    c.esp = c.ebp;  // 002D511D mov esp, ebp
    c.ebp = Pop(c);  // 002D511F pop ebp
    return Ret(c);  // 002D5120 ret
loc_002D5121:
    SetLow8(c.eax, 0u);  // 002D5121 xor al, al
    c.esp = c.ebp;  // 002D5123 mov esp, ebp
    c.ebp = Pop(c);  // 002D5125 pop ebp
    return Ret(c);  // 002D5126 ret
}

// CM_BoxLeafnums (002D5320)
// Q3's CM_BoxLeafnums with a one-leaf cache (cache +0x120 center, its w +0x12c the radius, +0x130 the leaf, +0x140 the
// box center to test): the checkcount (+0x60) bumped; within the radius less 0x0083ece8 of the cached center the
// cached leaf is stored; else the tree walk (CM_BoxLeafnums_r, 0x002c73a0) from 0x0082eed0, and a box in one leaf caches
// it with its distance to the nearest plane. The leafList_t lives in the game's frame (the walk gets its address).
// Returns the count; the last leaf out
void CM_BoxLeafnums(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D5320 push ebp
    c.ebp = c.esp;  // 002D5321 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D5323 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 002D5326 sub esp, 0x58
    c.edx = R32(0x95F6B8u);  // 002D5329 mov edx, [0x0095F6B8]
    W32(c.edx + 0x60u, R32(c.edx + 0x60u) + 1u);  // 002D532F inc [edx+0x60]
    c.edx = R32(c.ecx);  // 002D5332 mov edx, [ecx]
    LoadSS(c, 1, R32(c.esi + 0x12Cu));  // 002D5334 movss xmm1, dword ptr [esi+0x12C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83ECE8u);  // 002D533C subss xmm1, [0x0083ECE8]
    W32(c.esp + 0x28u, c.edx);  // 002D5344 mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x4u);  // 002D5348 mov edx, [ecx+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 002D534B mov [esp+0x2C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D534F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D5352 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x30u, c.edx);  // 002D5355 mov [esp+0x30], edx
    c.edx = R32(c.eax);  // 002D5359 mov edx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 002D535B mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002D535F mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 002D5362 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 002D5366 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D5369 mov eax, [eax+0x0C]
    Push(c, c.ebx);  // 002D536C push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 002D536D mov ebx, [ebp+0x10]
    Push(c, c.edi);  // 002D5370 push edi
    c.edi = R32(c.ebp + 0x8u);  // 002D5371 mov edi, [ebp+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 002D5374 mov [esp+0x44], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002D5378 mov ecx, [ebp+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 002D537B mov [esp+0x4C], eax
    c.eax = 0u;  // 002D537F xor eax, eax
    fa = c.xmm[1].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x48u, c.edx);  // 002D5388 mov [esp+0x48], edx
    W32(c.esp + 0x20u, c.eax);  // 002D538C mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 002D5390 mov [esp+0x24], ecx
    W32(c.esp + 0x2Cu, c.edi);  // 002D5394 mov [esp+0x2C], edi
    W32(c.esp + 0x54u, 0x2AAFC0u);  // 002D5398 mov dword ptr [esp+0x54], 0x2AAFC0
    W32(c.esp + 0x50u, c.eax);  // 002D53A0 mov [esp+0x50], eax
    W32(c.esp + 0x28u, c.eax);  // 002D53A4 mov [esp+0x28], eax
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002D53A8 movss [esp+0x0C], xmm1
    if (!(fa > fb)) goto loc_002D5434;  // 002D53AE jbe 0x002D5434
    c.xmm[2] = M128(c.esi + 0x140u);  // 002D53B4 movaps xmm2, [esi+0x140]
    c.edx = c.esi + 0x120u;  // 002D53BB lea edx, [esi+0x120]
    c.ecx = R32(c.edx);  // 002D53C1 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 002D53C3 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002D53C7 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002D53CA mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002D53CE mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D53D1 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002D53D4 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002D53D8 mov [esp+0x1C], edx
    c.xmm[0] = M128(c.esp + 0x10u);  // 002D53DC movaps xmm0, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[2]);  // 002D53E1 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 002D53E4 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002D53E7 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002D53EA movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D53ED shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D53F1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D53F5 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D53F9 addss xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D53FD movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[1];  // 002D5402 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D5405 mulss xmm0, xmm1
    if (!(c.xmm[0].f[0] > F(c.esp + 0x10u))) goto loc_002D5434;  // 002D540E jbe 0x002D5434
    c.eax = R32(c.esi + 0x130u);  // 002D5410 mov eax, [esi+0x130]
    Push(c, c.eax);  // 002D5416 push eax
    c.ecx = c.esp + 0x24u;  // 002D5417 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002D541B push ecx
    CallAt(c, 0x002AAFC0, 0x002D5421);  // 002D541C call 0x002AAFC0
    c.eax = R32(c.esp + 0x28u);  // 002D5421 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 002D5425 add esp, 0x08
loc_002D5428:
    c.edx = R32(c.esp + 0x50u);  // 002D5428 mov edx, [esp+0x50]
    W32(c.ebx, c.edx);  // 002D542C mov [ebx], edx
    c.edi = Pop(c);  // 002D542E pop edi
    c.ebx = Pop(c);  // 002D542F pop ebx
    c.esp = c.ebp;  // 002D5430 mov esp, ebp
    c.ebp = Pop(c);  // 002D5432 pop ebp
    return Ret(c);  // 002D5433 ret
loc_002D5434:
    LoadSS(c, 0, R32(0x82EED0u));  // 002D5434 movss xmm0, dword ptr [0x0082EED0]
    c.ecx = c.esp + 0xCu;  // 002D543C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002D5440 push ecx
    Push(c, c.eax);  // 002D5441 push eax
    c.edx = c.esp + 0x28u;  // 002D5442 lea edx, [esp+0x28]
    Push(c, c.edx);  // 002D5446 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002D5447 movss [esp+0x18], xmm0
    CallAt(c, 0x002C73A0, 0x002D5452);  // 002D544D call 0x002C73A0
    c.eax = R32(c.esp + 0x2Cu);  // 002D5452 mov eax, [esp+0x2C]
    c.xmm[0] = X86Xmm{};  // 002D5456 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 002D5459 add esp, 0x0C
    if (c.eax == 0x1u) {  // 002D545F jnz 0x002D5467
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002D5461 movss xmm0, dword ptr [esp+0x0C]
    }
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esi + 0x12Cu, c.xmm[0].u[0]);  // 002D546E movss [esi+0x12C], xmm0
    if (!(fa > fb)) goto loc_002D5428;  // 002D5476 jbe 0x002D5428
    c.ecx = R32(c.edi);  // 002D5478 mov ecx, [edi]
    W32(c.esi + 0x130u, c.ecx);  // 002D547A mov [esi+0x130], ecx
    c.edx = c.esi + 0x140u;  // 002D5480 lea edx, [esi+0x140]
    c.edi = R32(c.edx);  // 002D5486 mov edi, [edx]
    c.ecx = c.esi + 0x120u;  // 002D5488 lea ecx, [esi+0x120]
    W32(c.ecx, c.edi);  // 002D548E mov [ecx], edi
    c.edi = R32(c.edx + 0x4u);  // 002D5490 mov edi, [edx+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 002D5493 mov [ecx+0x04], edi
    c.edi = R32(c.edx + 0x8u);  // 002D5496 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D5499 mov edx, [edx+0x0C]
    W32(c.ecx + 0x8u, c.edi);  // 002D549C mov [ecx+0x08], edi
    W32(c.ecx + 0xCu, c.edx);  // 002D549F mov [ecx+0x0C], edx
    c.ecx = R32(c.esp + 0x50u);  // 002D54A2 mov ecx, [esp+0x50]
    W32(c.esi + 0x12Cu, c.xmm[0].u[0]);  // 002D54A6 movss [esi+0x12C], xmm0
    c.edi = Pop(c);  // 002D54AE pop edi
    W32(c.ebx, c.ecx);  // 002D54AF mov [ebx], ecx
    c.ebx = Pop(c);  // 002D54B1 pop ebx
    c.esp = c.ebp;  // 002D54B2 mov esp, ebp
    c.ebp = Pop(c);  // 002D54B4 pop ebp
    return Ret(c);  // 002D54B5 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002D0C60) { decomp::exact::CM_LoadWorldTree(ctx); }
DECOMP_FUNC(002D0D60) { decomp::exact::CM_WorldTreeManager_Construct(ctx); }
DECOMP_FUNC(002D1980) { decomp::exact::CM_SegmentHitsMeshTriangle(ctx); }
DECOMP_FUNC(002D1CE0) { decomp::exact::CM_RetestCachedMeshTriangle(ctx); }
DECOMP_FUNC(002D1F30) { decomp::exact::CM_PushSphereOutOfTriangle(ctx); }
DECOMP_FUNC(002D2B50) { decomp::exact::CM_TraceSegmentThroughCandidates(ctx); }
DECOMP_FUNC(002D2F90) { decomp::exact::CM_SightTraceRayThroughWorldTrees(ctx); }
DECOMP_FUNC(002D37F0) { decomp::exact::CM_TraceRayThroughWorldTrees(ctx); }
DECOMP_FUNC(002D3E10) { decomp::exact::CM_TempBoxBlocksSight(ctx); }
DECOMP_FUNC(002D3F40) { decomp::exact::CM_SphereBlocksSight(ctx); }
DECOMP_FUNC(002D4050) { decomp::exact::CM_VerticalCylinderBlocksSight(ctx); }
DECOMP_FUNC(002D41F0) { decomp::exact::CM_ModelBrushesBlockSight(ctx); }
DECOMP_FUNC(002D4360) { decomp::exact::CM_TraceCapsuleThroughTempBox(ctx); }
DECOMP_FUNC(002D44B0) { decomp::exact::CM_TraceThroughVerticalCylinder(ctx); }
DECOMP_FUNC(002D47D0) { decomp::exact::CM_TraceThroughSphere(ctx); }
DECOMP_FUNC(002D4F10) { decomp::exact::CM_TraceThroughBrushes(ctx); }
DECOMP_FUNC(002D4F80) { decomp::exact::CM_SphereTouchesTriangle(ctx); }
DECOMP_FUNC(002D5320) { decomp::exact::CM_BoxLeafnums(ctx); }
