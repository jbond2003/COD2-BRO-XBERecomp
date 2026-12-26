// effects / fx, agent 1 round 94: the effects' frame, the sound and the shake parts of an effect
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FX_UpdateAndDraw (00246810): () the frame's effects: finished ones freed, the time step capped and added to the effects' clock, each effect stopped when its entity is gone, else moved to its entity, tag or own matrix, updated and drawn, then the global systems, the dead handles let go and the list sorted
void FX_UpdateAndDraw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00246810 push ebp
    c.ebp = c.esp;  // 00246811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00246813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x134u;  // 00246816 sub esp, 0x134
    Push(c, c.ebx);  // 0024681C push ebx
    Push(c, c.esi);  // 0024681D push esi
    Push(c, c.edi);  // 0024681E push edi
    CallAt(c, 0x0023B420, 0x00246824);  // 0024681F call 0x0023B420
    c.eax = R32(0x95F6C0u);  // 00246824 mov eax, [0x0095F6C0]
    ua = c.eax;
    LoadSS(c, 0, R32(0x8DDAA0u));  // 0024682B movss xmm0, dword ptr [0x008DDAA0]
    W8(c.esp + 0x12u, uint8_t(0x1u));  // 00246833 mov byte ptr [esp+0x12], 0x01
    if (ua != 0) {  // 00246838 jz 0x0024683F
        c.xmm[0] = X86Xmm{};  // 0024683A xorps xmm0, xmm0
        goto loc_00246859;  // 0024683D jmp 0x00246859
    }
    LoadSS(c, 1, R32(0x83EDC8u));  // 0024683F movss xmm1, dword ptr [0x0083EDC8]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0024684A jbe 0x00246851
        c.xmm[0] = c.xmm[1];  // 0024684C movaps xmm0, xmm1
        goto loc_0024685E;  // 0024684F jmp 0x0024685E
    }
    c.xmm[1] = X86Xmm{};  // 00246851 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_0024685E;  // 00246857 jb 0x0024685E
loc_00246859:
    W8(c.esp + 0x12u, uint8_t(0x0u));  // 00246859 mov byte ptr [esp+0x12], 0x00
loc_0024685E:
    LoadSS(c, 1, R32(0x95F6E0u));  // 0024685E movss xmm1, dword ptr [0x0095F6E0]
    Push(c, 0xBF800000u);  // 00246866 push 0xBF800000
    c.eax = c.esp + 0x104u;  // 0024686B lea eax, [esp+0x104]
    Push(c, 0x2u);  // 00246872 push 0x02
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00246874 addss xmm1, xmm0
    Push(c, c.eax);  // 00246878 push eax
    W32(0x95F6E0u, c.xmm[1].u[0]);  // 00246879 movss [0x0095F6E0], xmm1
    CallAt(c, 0x00061F30, 0x00246886);  // 00246881 call 0x00061F30
    c.esp = c.esp + 0x8u;  // 00246886 add esp, 0x08
    Push(c, c.eax);  // 00246889 push eax
    CallAt(c, 0x000941B0, 0x0024688F);  // 0024688A call 0x000941B0
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 0024688F mov byte ptr [esp+0x1B], 0x00
    CallAt(c, 0x0006F7C0, 0x00246899);  // 00246894 call 0x0006F7C0
    Push(c, 0x3ECCCCCDu);  // 00246899 push 0x3ECCCCCD
    Push(c, 0x3ECCCCCDu);  // 0024689E push 0x3ECCCCCD
    Push(c, 0x3ECCCCCDu);  // 002468A3 push 0x3ECCCCCD
    W32(c.esp + 0x2Cu, c.eax);  // 002468A8 mov [esp+0x2C], eax
    CallAt(c, 0x0006F8D0, 0x002468B1);  // 002468AC call 0x0006F8D0
    c.eax = R32(0x988CE8u);  // 002468B1 mov eax, [0x00988CE8]
    c.ecx = R32(0x988CF0u);  // 002468B6 mov ecx, [0x00988CF0]
    c.edi = c.eax;  // 002468BC mov edi, eax
    c.eax = c.eax + c.ecx * 4;  // 002468BE lea eax, [eax+ecx*4]
    c.esp = c.esp + 0x14u;  // 002468C1 add esp, 0x14
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 002468C6 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.eax);  // 002468CA mov [esp+0x1C], eax
    if (ua == ub) goto loc_00246C7B;  // 002468CE jz 0x00246C7B
loc_002468D4:
    c.esi = R32(c.edi);  // 002468D4 mov esi, [edi]
    if (c.esi == 0) goto loc_00246C68;  // 002468D8 jz 0x00246C68
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x16u)));  // 002468DE mov dl, byte ptr [esi+0x16]
    SetLow8(c.edx, (c.edx & 0xFF) >> 1u);  // 002468E1 shr dl, 0x01
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_00246C68;  // 002468E6 jnz 0x00246C68
    c.ebx = R32(c.esi + 0x4u);  // 002468EC mov ebx, [esi+0x04]
    if (c.ebx == 0) goto loc_00246CAF;  // 002468F1 jz 0x00246CAF
    c.ecx = c.ebx;  // 002468F7 mov ecx, ebx
    CallAt(c, 0x00094EF0, 0x002468FE);  // 002468F9 call 0x00094EF0
    if (c.eax != 0) goto loc_00246CAF;  // 00246900 jnz 0x00246CAF
    c.ecx = R32(c.esi + 0xCu);  // 00246906 mov ecx, [esi+0x0C]
    c.eax = c.ecx;  // 00246909 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024690B and eax, 0xFFF
    c.edx = 0u;  // 00246910 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024692E;  // 00246917 jnl 0x0024692E
    c.edi = R32(c.eax * 8 + 0x98141Cu);  // 00246919 mov edi, [eax*8+0x98141C]
    c.ecx = c.ecx >> 12u;  // 00246920 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0024692E;  // 00246925 jnz 0x0024692E
    c.edx = R32(c.eax * 8 + 0x981418u);  // 00246927 mov edx, [eax*8+0x981418]
loc_0024692E:
    c.ecx = R32(c.esi + 0x10u);  // 0024692E mov ecx, [esi+0x10]
    c.eax = c.ecx;  // 00246931 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00246933 and eax, 0xFFF
    c.edi = 0u;  // 00246938 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00246954;  // 0024693F jnl 0x00246954
    c.ecx = c.ecx >> 12u;  // 00246941 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_00246954;  // 0024694B jnz 0x00246954
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0024694D mov edi, [eax*8+0x97A968]
loc_00246954:
    if ((uint32_t(R8(c.esi + 0x16u)) & 0x1u) != 0) {  // 00246958 jz 0x0024696B
        if (c.edx != 0) goto loc_0024697E;  // 0024695C jnz 0x0024697E
        if (c.edi != 0) goto loc_0024697E;  // 00246960 jnz 0x0024697E
        c.ecx = c.ebx;  // 00246962 mov ecx, ebx
        CallAt(c, 0x00094800, 0x00246969);  // 00246964 call 0x00094800
        goto loc_00246973;  // 00246969 jmp 0x00246973
    }
    if (c.edx != 0) goto loc_0024697E;  // 0024696D jnz 0x0024697E
    if (c.edi != 0) goto loc_0024697E;  // 00246971 jnz 0x0024697E
loc_00246973:
    c.eax = R32(c.esi + 0x8u);  // 00246973 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_00246BED;  // 00246978 jz 0x00246BED
loc_0024697E:
    c.eax = R32(c.esi + 0x8u);  // 0024697E mov eax, [esi+0x08]
    if (c.eax != 0) {  // 00246983 jz 0x0024698B
        Push(c, c.eax);  // 00246985 push eax
        goto loc_00246BE6;  // 00246986 jmp 0x00246BE6
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x14u)));  // 0024698B mov ax, word ptr [esi+0x14]
    if (int16_t((c.eax & 0xFFFF)) >= 0) {  // 00246992 jl 0x00246AC3
        c.ecx = R32(c.esi + 0xCu);  // 00246998 mov ecx, [esi+0x0C]
        c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0024699B movsx eax, ax
        Push(c, c.eax);  // 0024699E push eax
        Push(c, c.ecx);  // 0024699F push ecx
        c.edi = c.esp + 0x88u;  // 002469A0 lea edi, [esp+0x88]
        CallAt(c, 0x002463C0, 0x002469AC);  // 002469A7 call 0x002463C0
        c.esp = c.esp + 0x8u;  // 002469AC add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00246BED;  // 002469B1 jz 0x00246BED
        LoadSS(c, 1, R32(c.esp + 0x94u));  // 002469B7 movss xmm1, dword ptr [esp+0x94]
        LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 002469C0 movss xmm0, dword ptr [esp+0x8C]
        W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 002469C9 movss [esp+0x68], xmm1
        LoadSS(c, 1, R32(c.esp + 0x90u));  // 002469CF movss xmm1, dword ptr [esp+0x90]
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002469D8 movss [esp+0x6C], xmm0
        W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 002469DE movss [esp+0x64], xmm1
        LoadSS(c, 1, R32(c.esp + 0xA0u));  // 002469E4 movss xmm1, dword ptr [esp+0xA0]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002469ED movss [esp+0x60], xmm0
        c.xmm[0] = M128(c.esp + 0x60u);  // 002469F3 movaps xmm0, [esp+0x60]
        M128(c.esp + 0x100u) = c.xmm[0];  // 002469F8 movaps [esp+0x100], xmm0
        LoadSS(c, 0, R32(c.esp + 0x98u));  // 00246A00 movss xmm0, dword ptr [esp+0x98]
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00246A09 movss [esp+0x48], xmm1
        LoadSS(c, 1, R32(c.esp + 0x9Cu));  // 00246A0F movss xmm1, dword ptr [esp+0x9C]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00246A18 movss [esp+0x4C], xmm0
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00246A1E movss [esp+0x44], xmm1
        LoadSS(c, 1, R32(c.esp + 0xACu));  // 00246A24 movss xmm1, dword ptr [esp+0xAC]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00246A2D movss [esp+0x40], xmm0
        c.xmm[0] = M128(c.esp + 0x40u);  // 00246A33 movaps xmm0, [esp+0x40]
        M128(c.esp + 0x110u) = c.xmm[0];  // 00246A38 movaps [esp+0x110], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA4u));  // 00246A40 movss xmm0, dword ptr [esp+0xA4]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00246A49 movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(c.esp + 0xA8u));  // 00246A4F movss xmm1, dword ptr [esp+0xA8]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00246A58 movss [esp+0x2C], xmm0
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00246A5E movss [esp+0x24], xmm1
        LoadSS(c, 1, R32(c.esp + 0x88u));  // 00246A64 movss xmm1, dword ptr [esp+0x88]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00246A6D movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 00246A73 movaps xmm0, [esp+0x20]
        M128(c.esp + 0x120u) = c.xmm[0];  // 00246A78 movaps [esp+0x120], xmm0
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 00246A80 movss xmm0, dword ptr [esp+0x80]
        W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00246A89 movss [esp+0x78], xmm1
        LoadSS(c, 1, R32(c.esp + 0x84u));  // 00246A8F movss xmm1, dword ptr [esp+0x84]
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00246A98 movss [esp+0x7C], xmm0
        W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00246A9E movss [esp+0x74], xmm1
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00246AA4 movss [esp+0x70], xmm0
        c.xmm[0] = M128(c.esp + 0x70u);  // 00246AAA movaps xmm0, [esp+0x70]
        M128(c.esp + 0x130u) = c.xmm[0];  // 00246AAF movaps [esp+0x130], xmm0
        c.edx = c.esp + 0x100u;  // 00246AB7 lea edx, [esp+0x100]
        goto loc_00246BE5;  // 00246ABE jmp 0x00246BE5
    }
    if (c.edi == 0) goto loc_00246BED;  // 00246AC5 jz 0x00246BED
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x16u)));  // 00246ACB mov al, byte ptr [esi+0x16]
    SetLow8(c.eax, (c.eax & 0xFF) >> 2u);  // 00246ACE shr al, 0x02
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00246AD3 jz 0x00246B5C
        c.xmm[0] = M128(0x82E140u);  // 00246AD9 movaps xmm0, [0x0082E140]
        c.xmm[1] = M128(0x82E160u);  // 00246AE0 movaps xmm1, [0x0082E160]
        LoadSS(c, 2, R32(c.edi + 0x144u));  // 00246AE7 movss xmm2, dword ptr [edi+0x144]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00246AEF shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 00246AF3 mulps xmm1, xmm0
        M128(c.esp + 0xC0u) = c.xmm[1];  // 00246AF6 movaps [esp+0xC0], xmm1
        c.xmm[1] = M128(0x82E170u);  // 00246AFE movaps xmm1, [0x0082E170]
        MulPs(c.xmm[1], c.xmm[0]);  // 00246B05 mulps xmm1, xmm0
        M128(c.esp + 0xD0u) = c.xmm[1];  // 00246B08 movaps [esp+0xD0], xmm1
        c.xmm[1] = M128(0x82E180u);  // 00246B10 movaps xmm1, [0x0082E180]
        MulPs(c.xmm[1], c.xmm[0]);  // 00246B17 mulps xmm1, xmm0
        LoadSS(c, 0, R32(c.edi + 0x140u));  // 00246B1A movss xmm0, dword ptr [edi+0x140]
        M128(c.esp + 0xE0u) = c.xmm[1];  // 00246B22 movaps [esp+0xE0], xmm1
        LoadSS(c, 1, R32(c.edi + 0x148u));  // 00246B2A movss xmm1, dword ptr [edi+0x148]
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00246B32 movss [esp+0x5C], xmm0
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00246B38 movss [esp+0x58], xmm1
        W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 00246B3E movss [esp+0x54], xmm2
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00246B44 movss [esp+0x50], xmm0
        c.xmm[0] = M128(c.esp + 0x50u);  // 00246B4A movaps xmm0, [esp+0x50]
        M128(c.esp + 0xF0u) = c.xmm[0];  // 00246B4F movaps [esp+0xF0], xmm0
        goto loc_00246BDE;  // 00246B57 jmp 0x00246BDE
    }
    LoadSS(c, 3, R32(0x83ED00u));  // 00246B5C movss xmm3, dword ptr [0x0083ED00]
    LoadSS(c, 4, R32(0x83EB60u));  // 00246B64 movss xmm4, dword ptr [0x0083EB60]
    LoadSS(c, 0, R32(c.edi + 0x158u));  // 00246B6C movss xmm0, dword ptr [edi+0x158]
    LoadSS(c, 1, R32(c.edi + 0x154u));  // 00246B74 movss xmm1, dword ptr [edi+0x154]
    LoadSS(c, 2, R32(c.edi + 0x150u));  // 00246B7C movss xmm2, dword ptr [edi+0x150]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00246B84 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 00246B88 divss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00246B8C mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00246B90 mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[4].f[0];  // 00246B94 divss xmm1, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[4].f[0];  // 00246B98 divss xmm2, xmm4
    c.ecx = c.esp + 0xC0u;  // 00246B9C lea ecx, [esp+0xC0]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00246BA3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00246BA9 movss [esp+0x38], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00246BAF movss [esp+0x34], xmm2
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00246BB5 movss [esp+0x30], xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 00246BBB movaps xmm0, [esp+0x30]
    Push(c, c.ecx);  // 00246BC0 push ecx
    c.eax = c.edi + 0x140u;  // 00246BC1 lea eax, [edi+0x140]
    c.ecx = c.esp + 0xB4u;  // 00246BC7 lea ecx, [esp+0xB4]
    M128(c.esp + 0xB4u) = c.xmm[0];  // 00246BCE movaps [esp+0xB4], xmm0
    CallAt(c, 0x0029FF50, 0x00246BDB);  // 00246BD6 call 0x0029FF50
    c.esp = c.esp + 0x4u;  // 00246BDB add esp, 0x04
loc_00246BDE:
    c.edx = c.esp + 0xC0u;  // 00246BDE lea edx, [esp+0xC0]
loc_00246BE5:
    Push(c, c.edx);  // 00246BE5 push edx
loc_00246BE6:
    c.ecx = c.ebx;  // 00246BE6 mov ecx, ebx
    CallAt(c, 0x00095600, 0x00246BED);  // 00246BE8 call 0x00095600
loc_00246BED:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12u)));  // 00246BED mov al, byte ptr [esp+0x12]
    if ((c.eax & 0xFF) == 0) goto loc_00246C48;  // 00246BF3 jz 0x00246C48
    c.esi = R32(c.esi + 0x18u);  // 00246BF5 mov esi, [esi+0x18]
    if (c.esi != 0xFFFFFFFFu) {  // 00246BFB jz 0x00246C3A
        W32(0x8BB764u, c.esi);  // 00246BFD mov [0x008BB764], esi
        W32(0x909948u, 0x1u);  // 00246C03 mov dword ptr [0x00909948], 0x01
        CallAt(c, 0x0009B9C0, 0x00246C12);  // 00246C0D call 0x0009B9C0
        c.eax = R32(0x95F6E0u);  // 00246C12 mov eax, [0x0095F6E0]
        Push(c, c.eax);  // 00246C17 push eax
        c.ecx = c.ebx;  // 00246C18 mov ecx, ebx
        CallAt(c, 0x00094C60, 0x00246C1F);  // 00246C1A call 0x00094C60
        CallAt(c, 0x0009BEC0, 0x00246C24);  // 00246C1F call 0x0009BEC0
        W32(0x8BB764u, 0xFFFFFFFFu);  // 00246C24 mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x0u);  // 00246C2E mov dword ptr [0x00909948], 0x00
        goto loc_00246C48;  // 00246C38 jmp 0x00246C48
    }
    c.ecx = R32(0x95F6E0u);  // 00246C3A mov ecx, [0x0095F6E0]
    Push(c, c.ecx);  // 00246C40 push ecx
    c.ecx = c.ebx;  // 00246C41 mov ecx, ebx
    CallAt(c, 0x00094C60, 0x00246C48);  // 00246C43 call 0x00094C60
loc_00246C48:
    c.ecx = c.ebx;  // 00246C48 mov ecx, ebx
    CallAt(c, 0x00094FC0, 0x00246C4F);  // 00246C4A call 0x00094FC0
    if ((uint32_t(R8(0x901E8Du)) & 0x8u) == 0) {  // 00246C56 jnz 0x00246C64
        c.edx = R32(c.esp + 0x18u);  // 00246C58 mov edx, [esp+0x18]
        Push(c, c.edx);  // 00246C5C push edx
        c.ecx = c.ebx;  // 00246C5D mov ecx, ebx
        CallAt(c, 0x00094F60, 0x00246C64);  // 00246C5F call 0x00094F60
    }
    c.edi = R32(c.esp + 0x14u);  // 00246C64 mov edi, [esp+0x14]
loc_00246C68:
    c.eax = R32(c.esp + 0x1Cu);  // 00246C68 mov eax, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 00246C6C add edi, 0x04
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 00246C71 mov [esp+0x14], edi
    if (ua != ub) goto loc_002468D4;  // 00246C75 jnz 0x002468D4
loc_00246C7B:
    CallAt(c, 0x00236AE0, 0x00246C80);  // 00246C7B call 0x00236AE0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00246C80 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00246D51;  // 00246C86 jz 0x00246D51
    c.edi = R32(0x988CE8u);  // 00246C8C mov edi, [0x00988CE8]
    c.edx = R32(0x988CF0u);  // 00246C92 mov edx, [0x00988CF0]
    c.esi = c.edi + c.edx * 4;  // 00246C98 lea esi, [edi+edx*4]
    ua = c.edi; ub = c.esi;
    c.eax = c.edi;  // 00246C9D mov eax, edi
    if (ua == ub) goto loc_00246D0E;  // 00246C9F jz 0x00246D0E
loc_00246CA1:
    if (R32(c.eax) == 0x0u) goto loc_00246CE7;  // 00246CA4 jz 0x00246CE7
    c.eax = c.eax + 0x4u;  // 00246CA6 add eax, 0x04
    if (c.eax != c.esi) goto loc_00246CA1;  // 00246CAB jnz 0x00246CA1
    goto loc_00246D0E;  // 00246CAD jmp 0x00246D0E
loc_00246CAF:
    c.ecx = c.esi;  // 00246CAF mov ecx, esi
    W32(c.edi, 0x0u);  // 00246CB1 mov dword ptr [edi], 0x00
    CallAt(c, 0x00029560, 0x00246CBC);  // 00246CB7 call 0x00029560
    SetLow16(c.eax, uint32_t(R16(0x988810u)));  // 00246CBC mov ax, word ptr [0x00988810]
    W16(c.esi, uint16_t((c.eax & 0xFFFF)));  // 00246CC2 mov word ptr [esi], ax
    c.eax = R32(0x988810u);  // 00246CC5 mov eax, [0x00988810]
    if (int32_t(c.eax) < int32_t(0xF0u)) {  // 00246CCF jnl 0x00246CE0
        c.ecx = R32(c.esi);  // 00246CD1 mov ecx, [esi]
        W32(c.eax * 4 + 0x988814u, c.ecx);  // 00246CD3 mov [eax*4+0x988814], ecx
        W32(0x988810u, R32(0x988810u) + 1u);  // 00246CDA inc [0x00988810]
    }
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00246CE0 mov byte ptr [esp+0x13], 0x01
    goto loc_00246C68;  // 00246CE5 jmp 0x00246C68
loc_00246CE7:
    if (c.eax == c.esi) goto loc_00246D0E;  // 00246CE9 jz 0x00246D0E
    c.ecx = c.eax + 0x4u;  // 00246CEB lea ecx, [eax+0x04]
    ua = c.ecx; ub = c.esi;
    c.edx = c.eax;  // 00246CF0 mov edx, eax
    if (ua == ub) goto loc_00246D0C;  // 00246CF2 jz 0x00246D0C
loc_00246CF4:
    c.eax = R32(c.ecx);  // 00246CF4 mov eax, [ecx]
    if (c.eax != 0) {  // 00246CF8 jz 0x00246D05
        W32(c.edx, c.eax);  // 00246CFA mov [edx], eax
        c.edi = R32(0x988CE8u);  // 00246CFC mov edi, [0x00988CE8]
        c.edx = c.edx + 0x4u;  // 00246D02 add edx, 0x04
    }
    c.ecx = c.ecx + 0x4u;  // 00246D05 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_00246CF4;  // 00246D0A jnz 0x00246CF4
loc_00246D0C:
    c.eax = c.edx;  // 00246D0C mov eax, edx
loc_00246D0E:
    c.ecx = R32(0x988CF0u);  // 00246D0E mov ecx, [0x00988CF0]
    c.esi = c.edi + c.ecx * 4;  // 00246D14 lea esi, [edi+ecx*4]
    if (c.eax == c.esi) goto loc_00246D51;  // 00246D19 jz 0x00246D51
    c.ecx = c.esi - 0x4u;  // 00246D1B lea ecx, [esi-0x04]
    c.edx = c.ecx + 0x4u;  // 00246D1E lea edx, [ecx+0x04]
    if (c.esi == c.edx) goto loc_00246D36;  // 00246D23 jz 0x00246D36
loc_00246D25:
    c.edi = R32(c.edx);  // 00246D25 mov edi, [edx]
    W32(c.eax, c.edi);  // 00246D27 mov [eax], edi
    c.edx = c.edx + 0x4u;  // 00246D29 add edx, 0x04
    c.eax = c.eax + 0x4u;  // 00246D2C add eax, 0x04
    c.ecx = c.ecx + 0x4u;  // 00246D2F add ecx, 0x04
    if (c.edx != c.esi) goto loc_00246D25;  // 00246D34 jnz 0x00246D25
loc_00246D36:
    c.ecx = c.ecx + 0x4u;  // 00246D36 add ecx, 0x04
    if (c.eax == c.ecx) goto loc_00246D51;  // 00246D3B jz 0x00246D51
    c.edx = R32(0x988CF0u);  // 00246D3D mov edx, [0x00988CF0]
loc_00246D43:
    c.eax = c.eax + 0x4u;  // 00246D43 add eax, 0x04
    c.edx = c.edx - 1u;  // 00246D46 dec edx
    if (c.eax != c.ecx) goto loc_00246D43;  // 00246D49 jnz 0x00246D43
    W32(0x988CF0u, c.edx);  // 00246D4B mov [0x00988CF0], edx
loc_00246D51:
    CallAt(c, 0x0023C300, 0x00246D56);  // 00246D51 call 0x0023C300
    c.edi = Pop(c);  // 00246D56 pop edi
    c.esi = Pop(c);  // 00246D57 pop esi
    c.ebx = Pop(c);  // 00246D58 pop ebx
    c.esp = c.ebp;  // 00246D59 mov esp, ebp
    c.ebp = Pop(c);  // 00246D5B pop ebp
    return Ret(c);  // 00246D5C ret
}

// FX_SpawnSoundEffect (0029EEA0): (the queued effect and its entry) the sound part of an effect: the trigger's parameters gathered (SOUND.FX), a choice from each group, the alias's next variant, and a sound component made for it (FxSoundComponent_Create)
void FX_SpawnSoundEffect(X86Context& c) {
    bool f_29FAEF = false;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0029EEA0 push ebp
    c.ebp = c.esp;  // 0029EEA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0029EEA3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x934u;  // 0029EEA6 sub esp, 0x934
    c.ecx = R32(c.ebp + 0x10u);  // 0029EEAC mov ecx, [ebp+0x10]
    Push(c, c.ebx);  // 0029EEAF push ebx
    Push(c, c.esi);  // 0029EEB0 push esi
    c.esi = R32(c.ebp + 0xCu);  // 0029EEB1 mov esi, [ebp+0x0C]
    c.eax = R32(c.esi + 0x208u);  // 0029EEB4 mov eax, [esi+0x208]
    c.ebx = 0u;  // 0029EEBA xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 0029EEBE push edi
    if (ua == ub) goto loc_0029EED0;  // 0029EEBF jz 0x0029EED0
    if (c.eax == 0x1u) goto loc_0029EED0;  // 0029EEC4 jz 0x0029EED0
    if (c.eax == 0x2u) goto loc_0029EED0;  // 0029EEC9 jz 0x0029EED0
    if (c.eax != 0x3u) goto loc_0029EEF8;  // 0029EECE jnz 0x0029EEF8
loc_0029EED0:
    LoadSS(c, 0, R32(0x8FEF68u));  // 0029EED0 movss xmm0, dword ptr [0x008FEF68]
    c.xmm[1] = c.xmm[0];  // 0029EED8 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029EEDB mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 0029EEDF movss xmm0, dword ptr [ebp+0x14]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0029EEF8;  // 0029EEE7 jbe 0x0029EEF8
    W32(c.ecx + 0x50u, R32(c.ecx + 0x50u) & 0xFFFFFFFDu);  // 0029EEE9 and dword ptr [ecx+0x50], 0xFFFFFFFD
    c.eax = 0u;  // 0029EEED xor eax, eax
    c.edi = Pop(c);  // 0029EEEF pop edi
    c.esi = Pop(c);  // 0029EEF0 pop esi
    c.ebx = Pop(c);  // 0029EEF1 pop ebx
    c.esp = c.ebp;  // 0029EEF2 mov esp, ebp
    c.ebp = Pop(c);  // 0029EEF4 pop ebp
    return Ret(c, 0x10);  // 0029EEF5 ret 0x10
loc_0029EEF8:
    c.edi = 0u;  // 0029EEF8 xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 0029EEFA mov [esp+0x20], edi
    CallAt(c, 0x00293310, 0x0029EF03);  // 0029EEFE call 0x00293310
    c.ecx = R32(c.esi + 0x208u);  // 0029EF03 mov ecx, [esi+0x208]
    if (c.ecx == 0x1u) goto loc_0029EF18;  // 0029EF0C jz 0x0029EF18
    if (c.ecx == 0x2u) goto loc_0029EF18;  // 0029EF11 jz 0x0029EF18
    if (c.ecx != 0x3u) goto loc_0029EF2F;  // 0029EF16 jnz 0x0029EF2F
loc_0029EF18:
    if (int32_t(c.eax) <= int32_t(0xFu)) goto loc_0029EF2F;  // 0029EF1B jle 0x0029EF2F
    c.eax = R32(c.ebp + 0x10u);  // 0029EF1D mov eax, [ebp+0x10]
    W32(c.eax + 0x50u, R32(c.eax + 0x50u) & 0xFFFFFFFDu);  // 0029EF20 and dword ptr [eax+0x50], 0xFFFFFFFD
    c.eax = 0u;  // 0029EF24 xor eax, eax
    c.edi = Pop(c);  // 0029EF26 pop edi
    c.esi = Pop(c);  // 0029EF27 pop esi
    c.ebx = Pop(c);  // 0029EF28 pop ebx
    c.esp = c.ebp;  // 0029EF29 mov esp, ebp
    c.ebp = Pop(c);  // 0029EF2B pop ebp
    return Ret(c, 0x10);  // 0029EF2C ret 0x10
loc_0029EF2F:
    c.eax = R32(c.esi);  // 0029EF2F mov eax, [esi]
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0029F097;  // 0029EF33 jz 0x0029F097
    if (R32(c.esi + 0x1B4u) != 0x3u) goto loc_0029F097;  // 0029EF40 jnz 0x0029F097
    c.eax = c.eax >> 6u;  // 0029EF46 shr eax, 0x06
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0029F097;  // 0029EF4B jz 0x0029F097
    SetLow8(c.eax, uint32_t(R8(0x95F5B0u)));  // 0029EF51 mov al, byte ptr [0x0095F5B0]
    if ((c.eax & 0xFF) != 0) goto loc_0029F097;  // 0029EF58 jnz 0x0029F097
    c.eax = c.esi + 0x134u;  // 0029EF5E lea eax, [esi+0x134]
    CallAt(c, 0x0001D830, 0x0029EF69);  // 0029EF64 call 0x0001D830
    Push(c, c.eax);  // 0029EF69 push eax
    c.eax = R32(0x95F5ACu);  // 0029EF6A mov eax, [0x0095F5AC]
    CallAt(c, 0x00299280, 0x0029EF74);  // 0029EF6F call 0x00299280
    if (c.eax == c.ebx) goto loc_0029F097;  // 0029EF76 jz 0x0029F097
    LoadSS(c, 0, R32(0x83EB34u));  // 0029EF7C movss xmm0, dword ptr [0x0083EB34]
    W32(0x96D904u, c.xmm[0].u[0]);  // 0029EF84 movss [0x0096D904], xmm0
    c.ecx = R32(c.esi + 0x1F4u);  // 0029EF8C mov ecx, [esi+0x1F4]
    W32(0x96D8E8u, c.ecx);  // 0029EF92 mov [0x0096D8E8], ecx
    c.edx = R32(c.esi + 0x1F0u);  // 0029EF98 mov edx, [esi+0x1F0]
    c.ecx = 0u;  // 0029EF9E xor ecx, ecx
    W32(0x96D8ECu, c.edx);  // 0029EFA0 mov [0x0096D8EC], edx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x20Cu)));  // 0029EFA6 mov cl, byte ptr [esi+0x20C]
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 1u);  // 0029EFAC shr cl, 0x01
    c.edx = c.eax;  // 0029EFAE mov edx, eax
    W32(0x96D8F8u, c.eax);  // 0029EFB0 mov [0x0096D8F8], eax
    c.ecx = c.ecx & 0x1u;  // 0029EFB5 and ecx, 0x01
    W32(0x96D91Cu, c.ecx);  // 0029EFB8 mov [0x0096D91C], ecx
    CallAt(c, 0x00292FE0, 0x0029EFC3);  // 0029EFBE call 0x00292FE0
    W32(0x96D924u, c.eax);  // 0029EFC3 mov [0x0096D924], eax
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x20Cu)));  // 0029EFC8 mov dl, byte ptr [esi+0x20C]
    SetLow8(c.edx, (c.edx & 0xFF) >> 2u);  // 0029EFCE shr dl, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 0029EFD4 jz 0x0029EFE3
        c.eax = c.esi + 0x1C0u;  // 0029EFD6 lea eax, [esi+0x1C0]
        W32(0x96D8FCu, c.eax);  // 0029EFDC mov [0x0096D8FC], eax
        goto loc_0029EFE9;  // 0029EFE1 jmp 0x0029EFE9
    }
    W32(0x96D8FCu, c.ebx);  // 0029EFE3 mov [0x0096D8FC], ebx
loc_0029EFE9:
    c.xmm[1] = X86Xmm{};  // 0029EFE9 xorps xmm1, xmm1
    W32(0x96D918u, 0x2u);  // 0029EFEC mov dword ptr [0x0096D918], 0x02
    W32(0x96D908u, c.xmm[0].u[0]);  // 0029EFF6 movss [0x0096D908], xmm0
    W32(0x96D90Cu, c.xmm[1].u[0]);  // 0029EFFE movss [0x0096D90C], xmm1
    W32(0x96D910u, c.xmm[0].u[0]);  // 0029F006 movss [0x0096D910], xmm0
    W32(0x96D914u, c.xmm[0].u[0]);  // 0029F00E movss [0x0096D914], xmm0
    W32(0x96D8F4u, c.xmm[1].u[0]);  // 0029F016 movss [0x0096D8F4], xmm1
    W32(0x96D900u, c.xmm[0].u[0]);  // 0029F01E movss [0x0096D900], xmm0
    W32(0x96D8F0u, c.ebx);  // 0029F026 mov [0x0096D8F0], ebx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x20Cu)));  // 0029F02C mov cl, byte ptr [esi+0x20C]
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 3u);  // 0029F032 shr cl, 0x03
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 0029F035 and cl, 0x01
    W8(0x96D920u, uint8_t((c.ecx & 0xFF)));  // 0029F038 mov byte ptr [0x0096D920], cl
    c.edx = R32(c.esi + 0x200u);  // 0029F03E mov edx, [esi+0x200]
    W32(0x96D928u, c.edx);  // 0029F044 mov [0x0096D928], edx
    if (R32(c.esi + 0x208u) == 0x7u) {  // 0029F051 jnz 0x0029F05A
        W8(0x96D920u, uint8_t(0x1u));  // 0029F053 mov byte ptr [0x0096D920], 0x01
    }
    c.ecx = R32(0x95F5CCu);  // 0029F05A mov ecx, [0x0095F5CC]
    Push(c, c.ebx);  // 0029F060 push ebx
    Push(c, 0x70u);  // 0029F061 push 0x70
    CallAt(c, 0x00044850, 0x0029F068);  // 0029F063 call 0x00044850
    if (c.eax == c.ebx) goto loc_0029F08C;  // 0029F06A jz 0x0029F08C
    c.esi = c.eax;  // 0029F06C mov esi, eax
    CallAt(c, 0x0029DF60, 0x0029F073);  // 0029F06E call 0x0029DF60
    if (c.eax == c.ebx) goto loc_0029F08C;  // 0029F075 jz 0x0029F08C
    c.edx = R32(c.ebp + 0x10u);  // 0029F077 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx);  // 0029F07A mov ecx, [edx]
    if (int32_t(c.ecx) < int32_t(0x10u)) {  // 0029F07F jnl 0x0029F087
        W32(c.edx + c.ecx * 4 + 0x4u, c.eax);  // 0029F081 mov [edx+ecx*4+0x04], eax
        W32(c.edx, R32(c.edx) + 1u);  // 0029F085 inc [edx]
    }
    c.edi = 0x1u;  // 0029F087 mov edi, 0x01
loc_0029F08C:
    c.eax = c.edi;  // 0029F08C mov eax, edi
    c.edi = Pop(c);  // 0029F08E pop edi
    c.esi = Pop(c);  // 0029F08F pop esi
    c.ebx = Pop(c);  // 0029F090 pop ebx
    c.esp = c.ebp;  // 0029F091 mov esp, ebp
    c.ebp = Pop(c);  // 0029F093 pop ebp
    return Ret(c, 0x10);  // 0029F094 ret 0x10
loc_0029F097:
    c.eax = R32(c.esi + 0x1F4u);  // 0029F097 mov eax, [esi+0x1F4]
    Push(c, 0x837A20u);  // 0029F09D push 0x837A20
    Push(c, c.ebx);  // 0029F0A2 push ebx
    Push(c, c.eax);  // 0029F0A3 push eax
    c.edi = c.esp + 0x194u;  // 0029F0A4 lea edi, [esp+0x194]
    W32(c.esp + 0x194u, c.ebx);  // 0029F0AB mov [esp+0x194], ebx
    CallAt(c, 0x0029E1C0, 0x0029F0B7);  // 0029F0B2 call 0x0029E1C0
    c.eax = R32(c.esp + 0x188u);  // 0029F0B7 mov eax, [esp+0x188]
    c.ecx = c.esp + 0x18Cu;  // 0029F0BE lea ecx, [esp+0x18C]
    c.eax = c.esp + c.eax * 4 + 0x18Cu;  // 0029F0C5 lea eax, [esp+eax*4+0x18C]
    c.edx = c.ecx;  // 0029F0CC mov edx, ecx
    ua = c.edx; ub = c.eax;
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 0029F0D0 mov byte ptr [esp+0x17], 0x00
    W32(c.esp + 0x1Cu, c.ebx);  // 0029F0D5 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.ecx);  // 0029F0D9 mov [esp+0x18], ecx
    W32(c.esp + 0x24u, c.eax);  // 0029F0DD mov [esp+0x24], eax
    if (ua == ub) goto loc_0029FBB3;  // 0029F0E1 jz 0x0029FBB3
loc_0029F0E7:
    c.eax = R32(c.esp + 0x1Cu);  // 0029F0E7 mov eax, [esp+0x1C]
    c.ebx = c.eax;  // 0029F0EB mov ebx, eax
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0xF9Cu));  // 0029F0ED imul ebx, ebx, 0xF9C
    c.esi = c.eax + c.eax * 2;  // 0029F0F3 lea esi, [eax+eax*2]
    c.esi = c.esi << 5u;  // 0029F0F6 shl esi, 0x05
    c.ebx = c.ebx + 0x96F8A8u;  // 0029F0F9 add ebx, 0x96F8A8
    c.esi = c.esi + 0x971840u;  // 0029F0FF add esi, 0x971840
    c.eax = c.eax + 1u;  // 0029F105 inc eax
    W32(c.esp + 0x1Cu, c.eax);  // 0029F106 mov [esp+0x1C], eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 0029F10A mov al, byte ptr [esp+0x17]
    if ((c.eax & 0xFF) != 0) goto loc_0029FB9C;  // 0029F110 jnz 0x0029FB9C
    c.eax = R32(c.esp + 0x18u);  // 0029F116 mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 0029F11A mov ecx, [eax]
    c.eax = c.esp + 0x2D8u;  // 0029F11C lea eax, [esp+0x2D8]
    W32(c.esp + 0x2D0u, 0x8376B8u);  // 0029F123 mov dword ptr [esp+0x2D0], 0x8376B8
    W32(c.esp + 0x2D4u, c.ecx);  // 0029F12E mov [esp+0x2D4], ecx
    CallAt(c, 0x00023690, 0x0029F13A);  // 0029F135 call 0x00023690
    c.eax = R32(c.ebp + 0xCu);  // 0029F13A mov eax, [ebp+0x0C]
    c.edi = c.esp + 0x2D0u;  // 0029F13D lea edi, [esp+0x2D0]
    W8(c.esp + 0x528u, uint8_t(0x0u));  // 0029F144 mov byte ptr [esp+0x528], 0x00
    W32(c.esp + 0x72Cu, 0x0u);  // 0029F14C mov dword ptr [esp+0x72C], 0x00
    CallAt(c, 0x00023B20, 0x0029F15C);  // 0029F157 call 0x00023B20
    c.ecx = R32(0x8D5110u);  // 0029F15C mov ecx, [0x008D5110]
    c.eax = 0u;  // 0029F162 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x730u, c.eax);  // 0029F166 mov [esp+0x730], eax
    W32(c.esp + 0x834u, c.eax);  // 0029F16D mov [esp+0x834], eax
    W32(c.esp + 0x938u, c.eax);  // 0029F174 mov [esp+0x938], eax
    if (ua == ub) goto loc_0029F338;  // 0029F17B jz 0x0029F338
    c.edx = R32(c.ebp + 0xCu);  // 0029F181 mov edx, [ebp+0x0C]
    c.eax = 0u;  // 0029F184 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x20Eu)));  // 0029F186 mov ax, word ptr [edx+0x20E]
    ua = (c.eax & 0xFFFF); ub = 0xFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0029F191 mov [esp+0x10], eax
    if (ua == ub) goto loc_0029F285;  // 0029F195 jz 0x0029F285
    c.eax = c.edx;  // 0029F19B mov eax, edx
    c.edx = R32(c.eax + 0x1F0u);  // 0029F19D mov edx, [eax+0x1F0]
    c.eax = c.eax + 0x1F0u;  // 0029F1A3 add eax, 0x1F0
    c.ecx = c.edx;  // 0029F1A8 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 0029F1AA and ecx, 0xFFF
    c.edi = 0u;  // 0029F1B0 xor edi, edi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0029F1CD;  // 0029F1B8 jnl 0x0029F1CD
    c.edx = c.edx >> 12u;  // 0029F1BA shr edx, 0x0C
    if (c.edx != R32(c.ecx * 8 + 0x97A96Cu)) goto loc_0029F1CD;  // 0029F1C4 jnz 0x0029F1CD
    c.edi = R32(c.ecx * 8 + 0x97A968u);  // 0029F1C6 mov edi, [ecx*8+0x97A968]
loc_0029F1CD:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x3u)));  // 0029F1CD mov cl, byte ptr [edi+0x03]
    if ((c.ecx & 0xFF) == 0) goto loc_0029F285;  // 0029F1D2 jz 0x0029F285
    CallAt(c, 0x00013860, 0x0029F1DD);  // 0029F1D8 call 0x00013860
    c.eax = uint32_t(R8(c.eax + 0x3u));  // 0029F1DD movzx eax, byte ptr [eax+0x03]
    c.ecx = R32(0x95F4D8u);  // 0029F1E1 mov ecx, [0x0095F4D8]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0029F1E7 mov ebx, [ecx+eax*4]
    if (c.ebx == 0) goto loc_0029F263;  // 0029F1EC jz 0x0029F263
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x10u)))));  // 0029F1EE movsx edx, word ptr [esp+0x10]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x104u));  // 0029F1F3 imul edx, edx, 0x104
    c.eax = R32(c.edx + c.ebx * 1 + 0xACu);  // 0029F1F9 mov eax, [edx+ebx*1+0xAC]
    if (c.eax != 0) goto loc_0029F263;  // 0029F202 jnz 0x0029F263
    c.edx = R32(c.esp + 0x2D0u);  // 0029F204 mov edx, [esp+0x2D0]
    c.eax = c.esp + 0x730u;  // 0029F20B lea eax, [esp+0x730]
    Push(c, c.eax);  // 0029F212 push eax
    c.ecx = c.esp + 0x2D4u;  // 0029F213 lea ecx, [esp+0x2D4]
    CallAt(c, R32(c.edx + 0x4u), 0x0029F21D);  // 0029F21A call [edx+0x04]
    c.eax = c.esp + 0x40u;  // 0029F21D lea eax, [esp+0x40]
    c.ecx = 0x41u;  // 0029F221 mov ecx, 0x41
    c.esi = c.esp + 0x730u;  // 0029F226 lea esi, [esp+0x730]
    c.edi = c.esp + 0x40u;  // 0029F22D lea edi, [esp+0x40]
    Push(c, c.eax);  // 0029F231 push eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0029F232 rep movsd
    CallAt(c, 0x0029B320, 0x0029F239);  // 0029F234 call 0x0029B320
    c.ecx = R32(c.ebp + 0xCu);  // 0029F239 mov ecx, [ebp+0x0C]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x20Eu)))));  // 0029F23C movsx edx, word ptr [ecx+0x20E]
    c.esp = c.esp + 0x4u;  // 0029F243 add esp, 0x04
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x104u));  // 0029F246 imul edx, edx, 0x104
    c.edi = c.edx + c.ebx * 1 + 0xACu;  // 0029F24C lea edi, [edx+ebx*1+0xAC]
    c.ecx = 0x41u;  // 0029F253 mov ecx, 0x41
    c.esi = c.esp + 0x40u;  // 0029F258 lea esi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 0029F25C rep movsd
    goto loc_0029F4DC;  // 0029F25E jmp 0x0029F4DC
loc_0029F263:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x10u)))));  // 0029F263 movsx eax, word ptr [esp+0x10]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x104u));  // 0029F268 imul eax, eax, 0x104
    c.esi = c.eax + c.ebx * 1 + 0xACu;  // 0029F26E lea esi, [eax+ebx*1+0xAC]
    c.ecx = 0x41u;  // 0029F275 mov ecx, 0x41
    c.edi = c.esp + 0x40u;  // 0029F27A lea edi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 0029F27E rep movsd
    goto loc_0029F4DC;  // 0029F280 jmp 0x0029F4DC
loc_0029F285:
    c.eax = R32(c.ebp + 0xCu);  // 0029F285 mov eax, [ebp+0x0C]
    c.eax = c.eax + 0x1FCu;  // 0029F288 add eax, 0x1FC
    c.eax = R32(c.eax);  // 0029F28D mov eax, [eax]
    if (c.eax == 0) goto loc_0029F338;  // 0029F291 jz 0x0029F338
    c.eax = c.eax + 0x6u;  // 0029F297 add eax, 0x06
    if (c.eax == 0) goto loc_0029F338;  // 0029F29A jz 0x0029F338
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0029F338;  // 0029F2A3 jz 0x0029F338
    c.eax = R32(0x8D5A78u);  // 0029F2A9 mov eax, [0x008D5A78]
    c.edi = 0u;  // 0029F2AE xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0029F2F3;  // 0029F2B2 jle 0x0029F2F3
    W32(c.esp + 0x10u, c.esi);  // 0029F2B4 mov [esp+0x10], esi
    goto loc_0029F2C0;  // 0029F2B8 jmp 0x0029F2C0
loc_0029F2C0:
    c.eax = R32(c.ebp + 0xCu);  // 0029F2C0 mov eax, [ebp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 0029F2C3 mov ecx, [esp+0x10]
    c.eax = c.eax + 0x1FCu;  // 0029F2C7 add eax, 0x1FC
    Push(c, c.eax);  // 0029F2CC push eax
    Push(c, c.ecx);  // 0029F2CD push ecx
    CallAt(c, 0x0011D820, 0x0029F2D3);  // 0029F2CE call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0029F2D3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0029F3C8;  // 0029F2D8 jnz 0x0029F3C8
    c.edx = R32(c.esp + 0x10u);  // 0029F2DE mov edx, [esp+0x10]
    c.eax = R32(0x8D5A78u);  // 0029F2E2 mov eax, [0x008D5A78]
    c.edi = c.edi + 1u;  // 0029F2E7 inc edi
    c.edx = c.edx + 0x4u;  // 0029F2E8 add edx, 0x04
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 0029F2ED mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0029F2C0;  // 0029F2F1 jl 0x0029F2C0
loc_0029F2F3:
    c.edi = 0u;  // 0029F2F3 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 0029F2F7 mov [esp+0x10], edi
    if (int32_t(ua) <= 0) goto loc_0029F338;  // 0029F2FB jle 0x0029F338
    W32(c.esp + 0x10u, c.ebx);  // 0029F2FD mov [esp+0x10], ebx
loc_0029F301:
    c.eax = R32(c.ebp + 0xCu);  // 0029F301 mov eax, [ebp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 0029F304 mov edx, [esp+0x10]
    c.eax = c.eax + 0x1FCu;  // 0029F308 add eax, 0x1FC
    Push(c, c.eax);  // 0029F30D push eax
    Push(c, c.edx);  // 0029F30E push edx
    CallAt(c, 0x0011D820, 0x0029F314);  // 0029F30F call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0029F314 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0029F3D2;  // 0029F319 jnz 0x0029F3D2
    c.ecx = R32(c.esp + 0x10u);  // 0029F31F mov ecx, [esp+0x10]
    c.eax = R32(0x8D5A78u);  // 0029F323 mov eax, [0x008D5A78]
    c.edi = c.edi + 1u;  // 0029F328 inc edi
    c.ecx = c.ecx + 0x4u;  // 0029F329 add ecx, 0x04
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0029F32E mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0029F301;  // 0029F332 jl 0x0029F301
    W32(c.esp + 0x10u, c.edi);  // 0029F334 mov [esp+0x10], edi
loc_0029F338:
    c.eax = R32(c.esp + 0x2D0u);  // 0029F338 mov eax, [esp+0x2D0]
    c.edx = c.esp + 0x730u;  // 0029F33F lea edx, [esp+0x730]
    Push(c, c.edx);  // 0029F346 push edx
    c.ecx = c.esp + 0x2D4u;  // 0029F347 lea ecx, [esp+0x2D4]
    CallAt(c, R32(c.eax + 0x4u), 0x0029F351);  // 0029F34E call [eax+0x04]
    c.eax = R32(c.esp + 0x730u);  // 0029F351 mov eax, [esp+0x730]
    c.edi = 0u;  // 0029F358 xor edi, edi
    if (c.eax != c.edi) goto loc_0029F432;  // 0029F35C jnz 0x0029F432
    if (R32(0x8D5110u) == c.edi) goto loc_0029F426;  // 0029F368 jz 0x0029F426
    c.ebx = R32(c.ebp + 0xCu);  // 0029F36E mov ebx, [ebp+0x0C]
    c.eax = R32(c.ebx + 0x1FCu);  // 0029F371 mov eax, [ebx+0x1FC]
    c.ebx = c.ebx + 0x1FCu;  // 0029F377 add ebx, 0x1FC
    if (c.eax == c.edi) goto loc_0029F426;  // 0029F37F jz 0x0029F426
    c.eax = c.eax + 0x6u;  // 0029F385 add eax, 0x06
    if (c.eax == c.edi) goto loc_0029F426;  // 0029F38A jz 0x0029F426
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0029F426;  // 0029F393 jz 0x0029F426
    c.eax = R32(c.esi + 0x5Cu);  // 0029F399 mov eax, [esi+0x5C]
    if (c.eax == c.edi) {  // 0029F39E jnz 0x0029F3A6
        c.eax = R32(0x8D5A78u);  // 0029F3A0 mov eax, [0x008D5A78]
        c.eax = c.eax - 1u;  // 0029F3A5 dec eax
    }
    c.ecx = c.esi + c.eax * 4;  // 0029F3A6 lea ecx, [esi+eax*4]
    Push(c, c.ebx);  // 0029F3A9 push ebx
    Push(c, c.ecx);  // 0029F3AA push ecx
    CallAt(c, 0x0011D820, 0x0029F3B0);  // 0029F3AB call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0029F3B0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0029F3FC;  // 0029F3B5 jz 0x0029F3FC
    c.ecx = c.esp + 0x2D0u;  // 0029F3B7 lea ecx, [esp+0x2D0]
    CallAt(c, 0x00023870, 0x0029F3C3);  // 0029F3BE call 0x00023870
    goto loc_0029FB9C;  // 0029F3C3 jmp 0x0029FB9C
loc_0029F3C8:
    W16(c.esi + c.edi * 2 + 0x3Cu, uint16_t(uint32_t(R16(c.esi + c.edi * 2 + 0x3Cu)) + 1u));  // 0029F3C8 inc word ptr [esi+edi*2+0x3C]
    goto loc_0029FB5B;  // 0029F3CD jmp 0x0029FB5B
loc_0029F3D2:
    c.eax = c.edi;  // 0029F3D2 mov eax, edi
    c.ecx = c.eax;  // 0029F3D4 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x104u));  // 0029F3D6 imul ecx, ecx, 0x104
    W16(c.ebx + c.eax * 2 + 0xF78u, uint16_t(uint32_t(R16(c.ebx + c.eax * 2 + 0xF78u)) + 1u));  // 0029F3DC inc word ptr [ebx+eax*2+0xF78]
    W32(c.esp + 0x10u, c.edi);  // 0029F3E4 mov [esp+0x10], edi
    c.esi = c.ecx + c.ebx * 1 + 0x3Cu;  // 0029F3E8 lea esi, [ecx+ebx*1+0x3C]
    c.ecx = 0x41u;  // 0029F3EC mov ecx, 0x41
    c.edi = c.esp + 0x40u;  // 0029F3F1 lea edi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 0029F3F5 rep movsd
    goto loc_0029F4DC;  // 0029F3F7 jmp 0x0029F4DC
loc_0029F3FC:
    c.edx = R32(c.esi + 0x5Cu);  // 0029F3FC mov edx, [esi+0x5C]
    Push(c, c.ebx);  // 0029F3FF push ebx
    c.ecx = c.esi + c.edx * 4;  // 0029F400 lea ecx, [esi+edx*4]
    CallAt(c, 0x0011D600, 0x0029F408);  // 0029F403 call 0x0011D600
    c.eax = R32(c.esi + 0x5Cu);  // 0029F408 mov eax, [esi+0x5C]
    c.ecx = R32(0x8D5A78u);  // 0029F40B mov ecx, [0x008D5A78]
    W16(c.esi + c.eax * 2 + 0x3Cu, uint16_t((c.edi & 0xFFFF)));  // 0029F411 mov word ptr [esi+eax*2+0x3C], di
    c.edx = R32(c.esi + 0x5Cu);  // 0029F416 mov edx, [esi+0x5C]
    c.edx = c.edx + 1u;  // 0029F419 inc edx
    c.eax = c.edx;  // 0029F41A mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x5Cu, c.edx);  // 0029F41E mov [esi+0x5C], edx
    if (ua != ub) goto loc_0029F426;  // 0029F421 jnz 0x0029F426
    W32(c.esi + 0x5Cu, c.edi);  // 0029F423 mov [esi+0x5C], edi
loc_0029F426:
    W32(c.esp + 0x72Cu, c.edi);  // 0029F426 mov [esp+0x72C], edi
    goto loc_0029FB66;  // 0029F42D jmp 0x0029FB66
loc_0029F432:
    c.ecx = 0x41u;  // 0029F432 mov ecx, 0x41
    c.esi = c.esp + 0x730u;  // 0029F437 lea esi, [esp+0x730]
    c.edi = c.esp + 0x40u;  // 0029F43E lea edi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 0029F442 rep movsd
    c.esi = R32(c.esp + 0x40u);  // 0029F444 mov esi, [esp+0x40]
    c.ecx = c.esp + 0x40u;  // 0029F448 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0029F44C push ecx
    CallAt(c, 0x0029B320, 0x0029F452);  // 0029F44D call 0x0029B320
    c.eax = R32(0x8D5110u);  // 0029F452 mov eax, [0x008D5110]
    c.esp = c.esp + 0x4u;  // 0029F457 add esp, 0x04
    if (c.eax == 0) goto loc_0029F4DC;  // 0029F45C jz 0x0029F4DC
    if (c.esi != 0x1u) goto loc_0029F4DC;  // 0029F461 jnz 0x0029F4DC
    c.eax = R32(c.ebp + 0xCu);  // 0029F463 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax + 0x1FCu);  // 0029F466 mov ecx, [eax+0x1FC]
    c.eax = c.eax + 0x1FCu;  // 0029F46C add eax, 0x1FC
    if (c.ecx == 0) goto loc_0029F4DC;  // 0029F473 jz 0x0029F4DC
    c.ecx = c.ecx + 0x6u;  // 0029F475 add ecx, 0x06
    if (c.ecx == 0) goto loc_0029F4DC;  // 0029F478 jz 0x0029F4DC
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0029F4DC;  // 0029F47D jz 0x0029F4DC
    c.edx = R32(c.ebx + 0xF98u);  // 0029F47F mov edx, [ebx+0xF98]
    Push(c, c.eax);  // 0029F485 push eax
    c.ecx = c.ebx + c.edx * 4;  // 0029F486 lea ecx, [ebx+edx*4]
    CallAt(c, 0x0011D600, 0x0029F48E);  // 0029F489 call 0x0011D600
    c.eax = R32(c.ebx + 0xF98u);  // 0029F48E mov eax, [ebx+0xF98]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x104u));  // 0029F494 imul eax, eax, 0x104
    c.edi = c.eax + c.ebx * 1 + 0x3Cu;  // 0029F49A lea edi, [eax+ebx*1+0x3C]
    c.ecx = 0x41u;  // 0029F49E mov ecx, 0x41
    c.esi = c.esp + 0x40u;  // 0029F4A3 lea esi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 0029F4A7 rep movsd
    c.ecx = R32(c.ebx + 0xF98u);  // 0029F4A9 mov ecx, [ebx+0xF98]
    W16(c.ebx + c.ecx * 2 + 0xF78u, uint16_t(0x0u));  // 0029F4AF mov word ptr [ebx+ecx*2+0xF78], 0x00
    c.edx = R32(c.ebx + 0xF98u);  // 0029F4B9 mov edx, [ebx+0xF98]
    c.ecx = R32(0x8D5A78u);  // 0029F4BF mov ecx, [0x008D5A78]
    c.edx = c.edx + 1u;  // 0029F4C5 inc edx
    c.eax = c.edx;  // 0029F4C6 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.ebx + 0xF98u, c.edx);  // 0029F4CA mov [ebx+0xF98], edx
    if (ua != ub) goto loc_0029F4DC;  // 0029F4D0 jnz 0x0029F4DC
    W32(c.ebx + 0xF98u, 0x0u);  // 0029F4D2 mov dword ptr [ebx+0xF98], 0x00
loc_0029F4DC:
    c.eax = R32(c.esp + 0x40u);  // 0029F4DC mov eax, [esp+0x40]
    c.edi = 0u;  // 0029F4E0 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 0029F4E4 mov [esp+0x10], edi
    if (int32_t(ua) == 0) goto loc_0029FB5B;  // 0029F4E8 jbe 0x0029FB5B
    W8(c.esp + 0x17u, uint8_t(0x1u));  // 0029F4EE mov byte ptr [esp+0x17], 0x01
loc_0029F4F3:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F4F3 mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F4F7 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F4FA movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F4FE xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F517;  // 0029F502 jbe 0x0029F517
    c.edx = R32(c.esi + 0x20u);  // 0029F504 mov edx, [esi+0x20]
loc_0029F507:
    c.ebx = R32(c.edx);  // 0029F507 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x19u) goto loc_0029F51A;  // 0029F50D jz 0x0029F51A
    c.eax = c.eax + 1u;  // 0029F50F inc eax
    c.edx = c.edx + 0x4u;  // 0029F510 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F507;  // 0029F515 jb 0x0029F507
loc_0029F517:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F517 or eax, 0xFFFFFFFF
loc_0029F51A:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F51A movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F54B;  // 0029F520 jz 0x0029F54B
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F522 mov ecx, [esp+edi*4+0x44]
    c.edx = R32(c.ecx);  // 0029F526 mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 0029F528 movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F54B;  // 0029F52F jz 0x0029F54B
    c.edx = R32(c.esi + 0x20u);  // 0029F531 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029F534 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 0029F537 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029F53A mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029F53D movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 0029F540 lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_0029F54B;  // 0029F545 jz 0x0029F54B
    c.eax = R32(c.eax);  // 0029F547 mov eax, [eax]
    goto loc_0029F54D;  // 0029F549 jmp 0x0029F54D
loc_0029F54B:
    c.eax = 0u;  // 0029F54B xor eax, eax
loc_0029F54D:
    Push(c, c.eax);  // 0029F54D push eax
    Push(c, 0x3Fu);  // 0029F54E push 0x3F
    c.eax = c.esp + 0x30u;  // 0029F550 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0029F554 push eax
    c.ecx = c.esp + 0x154u;  // 0029F555 lea ecx, [esp+0x154]
    Push(c, c.ecx);  // 0029F55C push ecx
    CallAt(c, 0x000442E0, 0x0029F562);  // 0029F55D call 0x000442E0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x38u)));  // 0029F562 mov bl, byte ptr [esp+0x38]
    c.eax = c.esp + 0x158u;  // 0029F566 lea eax, [esp+0x158]
    c.esp = c.esp + 0x10u;  // 0029F56D add esp, 0x10
    W8(c.esp + 0x187u, uint8_t((c.ebx & 0xFF)));  // 0029F570 mov byte ptr [esp+0x187], bl
    c.edx = c.eax + 0x1u;  // 0029F577 lea edx, [eax+0x01]
    // 0029F57A lea ebx, [ebx] (filler)
loc_0029F580:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029F580 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029F582 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029F580;  // 0029F585 jnz 0x0029F580
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 0029F587 sub eax, edx
    W32(c.esp + 0x3Cu, c.eax);  // 0029F589 mov [esp+0x3C], eax
    if (ua == ub) goto loc_0029FB4A;  // 0029F58D jz 0x0029FB4A
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F593 mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F597 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F59A movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F59E xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F5BB;  // 0029F5A2 jbe 0x0029F5BB
    c.edx = R32(c.esi + 0x20u);  // 0029F5A4 mov edx, [esi+0x20]
loc_0029F5A7:
    c.edi = R32(c.edx);  // 0029F5A7 mov edi, [edx]
    if (uint32_t(R16(c.edi)) == 0x1Cu) goto loc_0029F5F1;  // 0029F5AD jz 0x0029F5F1
    c.eax = c.eax + 1u;  // 0029F5AF inc eax
    c.edx = c.edx + 0x4u;  // 0029F5B0 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F5A7;  // 0029F5B5 jb 0x0029F5A7
    c.edi = R32(c.esp + 0x10u);  // 0029F5B7 mov edi, [esp+0x10]
loc_0029F5BB:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F5BB or eax, 0xFFFFFFFF
loc_0029F5BE:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F5BE movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F5F7;  // 0029F5C4 jz 0x0029F5F7
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F5C6 mov ecx, [esp+edi*4+0x44]
    c.edx = R32(c.ecx);  // 0029F5CA mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 0029F5CC movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F5F7;  // 0029F5D3 jz 0x0029F5F7
    c.edx = R32(c.esi + 0x20u);  // 0029F5D5 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029F5D8 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 0029F5DB mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029F5DE mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029F5E1 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 0029F5E4 lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_0029F5F7;  // 0029F5E9 jz 0x0029F5F7
    LoadSS(c, 0, R32(c.eax));  // 0029F5EB movss xmm0, dword ptr [eax]
    goto loc_0029F5FF;  // 0029F5EF jmp 0x0029F5FF
loc_0029F5F1:
    c.edi = R32(c.esp + 0x10u);  // 0029F5F1 mov edi, [esp+0x10]
    goto loc_0029F5BE;  // 0029F5F5 jmp 0x0029F5BE
loc_0029F5F7:
    LoadSS(c, 0, R32(0x83EB34u));  // 0029F5F7 movss xmm0, dword ptr [0x0083EB34]
loc_0029F5FF:
    c.esi = R32(c.ebp + 0xCu);  // 0029F5FF mov esi, [ebp+0x0C]
    W32(0x96D904u, c.xmm[0].u[0]);  // 0029F602 movss [0x0096D904], xmm0
    c.eax = R32(c.esi + 0x1F4u);  // 0029F60A mov eax, [esi+0x1F4]
    W32(0x96D8E8u, c.eax);  // 0029F610 mov [0x0096D8E8], eax
    c.ecx = R32(c.esi + 0x1F0u);  // 0029F615 mov ecx, [esi+0x1F0]
    c.edx = 0u;  // 0029F61B xor edx, edx
    W32(0x96D8ECu, c.ecx);  // 0029F61D mov [0x0096D8EC], ecx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x20Cu)));  // 0029F623 mov dl, byte ptr [esi+0x20C]
    SetLow8(c.edx, (c.edx & 0xFF) >> 1u);  // 0029F629 shr dl, 0x01
    Push(c, 0x1u);  // 0029F62B push 0x01
    c.eax = (c.ebx & 0xFF);  // 0029F62D movzx eax, bl
    Push(c, c.eax);  // 0029F630 push eax
    c.ecx = c.esp + 0x150u;  // 0029F631 lea ecx, [esp+0x150]
    c.edx = c.edx & 0x1u;  // 0029F638 and edx, 0x01
    W32(0x96D91Cu, c.edx);  // 0029F63B mov [0x0096D91C], edx
    Push(c, c.ecx);  // 0029F641 push ecx
    c.edx = c.esp + 0x3Cu;  // 0029F642 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0029F646 push edx
    c.eax = c.esp + 0x1E0u;  // 0029F647 lea eax, [esp+0x1E0]
    Push(c, c.eax);  // 0029F64E push eax
    W8(c.esp + 0x223u, uint8_t(0x0u));  // 0029F64F mov byte ptr [esp+0x223], 0x00
    W8(c.esp + 0x1E4u, uint8_t(0x0u));  // 0029F657 mov byte ptr [esp+0x1E4], 0x00
    CallAt(c, 0x00044500, 0x0029F664);  // 0029F65F call 0x00044500
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0029F664 mov al, byte ptr [esp+0x44]
    c.ecx = (c.eax & 0xFF);  // 0029F668 movzx ecx, al
    Push(c, c.ecx);  // 0029F66B push ecx
    c.edx = c.esp + 0x1E8u;  // 0029F66C lea edx, [esp+0x1E8]
    Push(c, c.edx);  // 0029F673 push edx
    W8(c.esp + 0x22Bu, uint8_t((c.eax & 0xFF)));  // 0029F674 mov byte ptr [esp+0x22B], al
    Push(c, 0x3Fu);  // 0029F67B push 0x3F
    c.eax = c.esp + 0x54u;  // 0029F67D lea eax, [esp+0x54]
    Push(c, c.eax);  // 0029F681 push eax
    c.ecx = c.esp + 0x2B4u;  // 0029F682 lea ecx, [esp+0x2B4]
    Push(c, c.ecx);  // 0029F689 push ecx
    CallAt(c, 0x00044370, 0x0029F68F);  // 0029F68A call 0x00044370
    c.ecx = uint32_t(R8(c.esp + 0x1AFu));  // 0029F68F movzx ecx, byte ptr [esp+0x1AF]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x5Cu)));  // 0029F697 mov dl, byte ptr [esp+0x5C]
    Push(c, 0x1u);  // 0029F69B push 0x01
    Push(c, c.ecx);  // 0029F69D push ecx
    W8(c.esp + 0x2FFu, uint8_t((c.edx & 0xFF)));  // 0029F69E mov byte ptr [esp+0x2FF], dl
    c.eax = c.esp + 0x2C0u;  // 0029F6A5 lea eax, [esp+0x2C0]
    c.edx = c.esp + 0x178u;  // 0029F6AC lea edx, [esp+0x178]
    W32(0x96D8F8u, c.eax);  // 0029F6B3 mov [0x0096D8F8], eax
    Push(c, c.edx);  // 0029F6B8 push edx
    c.eax = c.esp + 0x6Cu;  // 0029F6B9 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0029F6BD push eax
    c.ecx = c.esp + 0x248u;  // 0029F6BE lea ecx, [esp+0x248]
    Push(c, c.ecx);  // 0029F6C5 push ecx
    W8(c.esp + 0x28Bu, uint8_t(0x0u));  // 0029F6C6 mov byte ptr [esp+0x28B], 0x00
    W8(c.esp + 0x24Cu, uint8_t(0x0u));  // 0029F6CE mov byte ptr [esp+0x24C], 0x00
    CallAt(c, 0x00044500, 0x0029F6DB);  // 0029F6D6 call 0x00044500
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x74u)));  // 0029F6DB mov al, byte ptr [esp+0x74]
    c.edx = (c.eax & 0xFF);  // 0029F6DF movzx edx, al
    Push(c, c.edx);  // 0029F6E2 push edx
    W8(c.esp + 0x28Fu, uint8_t((c.eax & 0xFF)));  // 0029F6E3 mov byte ptr [esp+0x28F], al
    c.eax = c.esp + 0x250u;  // 0029F6EA lea eax, [esp+0x250]
    Push(c, c.eax);  // 0029F6F1 push eax
    Push(c, 0x3Fu);  // 0029F6F2 push 0x3F
    c.ecx = c.esp + 0x74u;  // 0029F6F4 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0029F6F8 push ecx
    c.edx = c.esp + 0x29Cu;  // 0029F6F9 lea edx, [esp+0x29C]
    Push(c, c.edx);  // 0029F700 push edx
    CallAt(c, 0x00044370, 0x0029F706);  // 0029F701 call 0x00044370
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 0029F706 mov al, byte ptr [esp+0x7C]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x2A0u)));  // 0029F70A mov cl, byte ptr [esp+0x2A0]
    W8(c.esp + 0x2DFu, uint8_t((c.eax & 0xFF)));  // 0029F711 mov byte ptr [esp+0x2DF], al
    c.esp = c.esp + 0x50u;  // 0029F718 add esp, 0x50
    c.eax = 0u;  // 0029F71B xor eax, eax
    ua = (c.ecx & 0xFF);
    c.edx = c.esp + 0x250u;  // 0029F71F lea edx, [esp+0x250]
    if (ua == 0) goto loc_0029F74E;  // 0029F726 jz 0x0029F74E
loc_0029F728:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_0029F735;  // 0029F72B jl 0x0029F735
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_0029F735;  // 0029F730 jnle 0x0029F735
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 0029F732 add cl, 0x20
loc_0029F735:
    c.ebx = c.eax;  // 0029F735 mov ebx, eax
    c.ebx = c.ebx >> 27u;  // 0029F737 shr ebx, 0x1B
    c.eax = c.eax << 5u;  // 0029F73A shl eax, 0x05
    c.ebx = c.ebx | c.eax;  // 0029F73D or ebx, eax
    c.ecx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 0029F73F movsx ecx, cl
    c.ebx = c.ebx ^ c.ecx;  // 0029F742 xor ebx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 0029F744 mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 0029F747 inc edx
    ua = (c.ecx & 0xFF);
    c.eax = c.ebx;  // 0029F74A mov eax, ebx
    if (ua != 0) goto loc_0029F728;  // 0029F74C jnz 0x0029F728
loc_0029F74E:
    W32(0x96D924u, c.eax);  // 0029F74E mov [0x0096D924], eax
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x20Cu)));  // 0029F753 mov dl, byte ptr [esi+0x20C]
    SetLow8(c.edx, (c.edx & 0xFF) >> 2u);  // 0029F759 shr dl, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 0029F75F jz 0x0029F76F
        c.esi = c.esi + 0x1C0u;  // 0029F761 add esi, 0x1C0
        W32(0x96D8FCu, c.esi);  // 0029F767 mov [0x0096D8FC], esi
        goto loc_0029F779;  // 0029F76D jmp 0x0029F779
    }
    W32(0x96D8FCu, 0x0u);  // 0029F76F mov dword ptr [0x0096D8FC], 0x00
loc_0029F779:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F779 mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F77D mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F780 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F784 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F7A0;  // 0029F788 jbe 0x0029F7A0
    c.edx = R32(c.esi + 0x20u);  // 0029F78A mov edx, [esi+0x20]
    // 0029F78D lea ecx, [ecx] (filler)
loc_0029F790:
    c.ebx = R32(c.edx);  // 0029F790 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x26u) goto loc_0029F7A3;  // 0029F796 jz 0x0029F7A3
    c.eax = c.eax + 1u;  // 0029F798 inc eax
    c.edx = c.edx + 0x4u;  // 0029F799 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F790;  // 0029F79E jb 0x0029F790
loc_0029F7A0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F7A0 or eax, 0xFFFFFFFF
loc_0029F7A3:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F7A3 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F7DA;  // 0029F7A9 jz 0x0029F7DA
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F7AB mov ecx, [esp+edi*4+0x44]
    c.ecx = R32(c.ecx);  // 0029F7AF mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029F7B1 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F7DA;  // 0029F7B8 jz 0x0029F7DA
    c.edx = (c.eax & 0xFFFF);  // 0029F7BA movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0029F7BD mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0029F7C0 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 0029F7C3 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 0029F7C6 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 0029F7C9 lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_0029F7DA;  // 0029F7CE jz 0x0029F7DA
    c.edx = R32(c.eax);  // 0029F7D0 mov edx, [eax]
    W32(0x96D918u, c.edx);  // 0029F7D2 mov [0x0096D918], edx
    goto loc_0029F7E4;  // 0029F7D8 jmp 0x0029F7E4
loc_0029F7DA:
    W32(0x96D918u, 0x2u);  // 0029F7DA mov dword ptr [0x0096D918], 0x02
loc_0029F7E4:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F7E4 mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F7E8 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F7EB movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F7EF xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F808;  // 0029F7F3 jbe 0x0029F808
    c.edx = R32(c.esi + 0x20u);  // 0029F7F5 mov edx, [esi+0x20]
loc_0029F7F8:
    c.ebx = R32(c.edx);  // 0029F7F8 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x1Au) goto loc_0029F80B;  // 0029F7FE jz 0x0029F80B
    c.eax = c.eax + 1u;  // 0029F800 inc eax
    c.edx = c.edx + 0x4u;  // 0029F801 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F7F8;  // 0029F806 jb 0x0029F7F8
loc_0029F808:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F808 or eax, 0xFFFFFFFF
loc_0029F80B:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F80B movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F84E;  // 0029F811 jz 0x0029F84E
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F813 mov ecx, [esp+edi*4+0x44]
    c.ecx = R32(c.ecx);  // 0029F817 mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029F819 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F84E;  // 0029F820 jz 0x0029F84E
    c.edx = (c.eax & 0xFFFF);  // 0029F822 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0029F825 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0029F828 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 0029F82B movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 0029F82E mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 0029F831 lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_0029F84E;  // 0029F836 jz 0x0029F84E
    LoadSS(c, 0, R32(c.eax));  // 0029F838 movss xmm0, dword ptr [eax]
    W32(0x96D908u, c.xmm[0].u[0]);  // 0029F83C movss [0x0096D908], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 0029F844 movss xmm0, dword ptr [0x0083EB34]
    goto loc_0029F85E;  // 0029F84C jmp 0x0029F85E
loc_0029F84E:
    LoadSS(c, 0, R32(0x83EB34u));  // 0029F84E movss xmm0, dword ptr [0x0083EB34]
    W32(0x96D908u, c.xmm[0].u[0]);  // 0029F856 movss [0x0096D908], xmm0
loc_0029F85E:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F85E mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F862 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F865 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F869 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F882;  // 0029F86D jbe 0x0029F882
    c.edx = R32(c.esi + 0x20u);  // 0029F86F mov edx, [esi+0x20]
loc_0029F872:
    c.ebx = R32(c.edx);  // 0029F872 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x1Bu) goto loc_0029F885;  // 0029F878 jz 0x0029F885
    c.eax = c.eax + 1u;  // 0029F87A inc eax
    c.edx = c.edx + 0x4u;  // 0029F87B add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F872;  // 0029F880 jb 0x0029F872
loc_0029F882:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F882 or eax, 0xFFFFFFFF
loc_0029F885:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F885 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F8B8;  // 0029F88B jz 0x0029F8B8
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F88D mov ecx, [esp+edi*4+0x44]
    c.edx = R32(c.ecx);  // 0029F891 mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 0029F893 movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F8B8;  // 0029F89A jz 0x0029F8B8
    c.edx = R32(c.esi + 0x20u);  // 0029F89C mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029F89F movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 0029F8A2 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029F8A5 mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029F8A8 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 0029F8AB lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_0029F8B8;  // 0029F8B0 jz 0x0029F8B8
    LoadSS(c, 1, R32(c.eax));  // 0029F8B2 movss xmm1, dword ptr [eax]
    goto loc_0029F8BB;  // 0029F8B6 jmp 0x0029F8BB
loc_0029F8B8:
    c.xmm[1] = X86Xmm{};  // 0029F8B8 xorps xmm1, xmm1
loc_0029F8BB:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F8BB mov eax, [esp+edi*4+0x44]
    W32(0x96D90Cu, c.xmm[1].u[0]);  // 0029F8BF movss [0x0096D90C], xmm1
    c.esi = R32(c.eax + 0x4u);  // 0029F8C7 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F8CA movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F8CE xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F8E7;  // 0029F8D2 jbe 0x0029F8E7
    c.edx = R32(c.esi + 0x20u);  // 0029F8D4 mov edx, [esi+0x20]
loc_0029F8D7:
    c.ebx = R32(c.edx);  // 0029F8D7 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x1Du) goto loc_0029F8EA;  // 0029F8DD jz 0x0029F8EA
    c.eax = c.eax + 1u;  // 0029F8DF inc eax
    c.edx = c.edx + 0x4u;  // 0029F8E0 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F8D7;  // 0029F8E5 jb 0x0029F8D7
loc_0029F8E7:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F8E7 or eax, 0xFFFFFFFF
loc_0029F8EA:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F8EA movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F925;  // 0029F8F0 jz 0x0029F925
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F8F2 mov ecx, [esp+edi*4+0x44]
    c.ecx = R32(c.ecx);  // 0029F8F6 mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029F8F8 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F925;  // 0029F8FF jz 0x0029F925
    c.edx = (c.eax & 0xFFFF);  // 0029F901 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0029F904 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0029F907 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 0029F90A movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 0029F90D mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 0029F910 lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_0029F925;  // 0029F915 jz 0x0029F925
    LoadSS(c, 1, R32(c.eax));  // 0029F917 movss xmm1, dword ptr [eax]
    W32(0x96D910u, c.xmm[1].u[0]);  // 0029F91B movss [0x0096D910], xmm1
    goto loc_0029F92D;  // 0029F923 jmp 0x0029F92D
loc_0029F925:
    W32(0x96D910u, c.xmm[0].u[0]);  // 0029F925 movss [0x0096D910], xmm0
loc_0029F92D:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F92D mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F931 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F934 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F938 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F951;  // 0029F93C jbe 0x0029F951
    c.edx = R32(c.esi + 0x20u);  // 0029F93E mov edx, [esi+0x20]
loc_0029F941:
    c.ebx = R32(c.edx);  // 0029F941 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x1Eu) goto loc_0029F954;  // 0029F947 jz 0x0029F954
    c.eax = c.eax + 1u;  // 0029F949 inc eax
    c.edx = c.edx + 0x4u;  // 0029F94A add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F941;  // 0029F94F jb 0x0029F941
loc_0029F951:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F951 or eax, 0xFFFFFFFF
loc_0029F954:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F954 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F98F;  // 0029F95A jz 0x0029F98F
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F95C mov ecx, [esp+edi*4+0x44]
    c.edx = R32(c.ecx);  // 0029F960 mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 0029F962 movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F98F;  // 0029F969 jz 0x0029F98F
    c.edx = R32(c.esi + 0x20u);  // 0029F96B mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029F96E movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 0029F971 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029F974 mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029F977 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 0029F97A lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_0029F98F;  // 0029F97F jz 0x0029F98F
    LoadSS(c, 1, R32(c.eax));  // 0029F981 movss xmm1, dword ptr [eax]
    W32(0x96D914u, c.xmm[1].u[0]);  // 0029F985 movss [0x0096D914], xmm1
    goto loc_0029F997;  // 0029F98D jmp 0x0029F997
loc_0029F98F:
    W32(0x96D914u, c.xmm[0].u[0]);  // 0029F98F movss [0x0096D914], xmm0
loc_0029F997:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F997 mov eax, [esp+edi*4+0x44]
    c.esi = R32(c.eax + 0x4u);  // 0029F99B mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029F99E movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029F9A2 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029F9C0;  // 0029F9A6 jbe 0x0029F9C0
    c.edx = R32(c.esi + 0x20u);  // 0029F9A8 mov edx, [esi+0x20]
    goto loc_0029F9B0;  // 0029F9AB jmp 0x0029F9B0
loc_0029F9B0:
    c.ebx = R32(c.edx);  // 0029F9B0 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x10u) goto loc_0029F9C3;  // 0029F9B6 jz 0x0029F9C3
    c.eax = c.eax + 1u;  // 0029F9B8 inc eax
    c.edx = c.edx + 0x4u;  // 0029F9B9 add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029F9B0;  // 0029F9BE jb 0x0029F9B0
loc_0029F9C0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029F9C0 or eax, 0xFFFFFFFF
loc_0029F9C3:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029F9C3 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029F9F6;  // 0029F9C9 jz 0x0029F9F6
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F9CB mov ecx, [esp+edi*4+0x44]
    c.ecx = R32(c.ecx);  // 0029F9CF mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029F9D1 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029F9F6;  // 0029F9D8 jz 0x0029F9F6
    c.edx = (c.eax & 0xFFFF);  // 0029F9DA movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0029F9DD mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0029F9E0 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 0029F9E3 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 0029F9E6 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 0029F9E9 lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_0029F9F6;  // 0029F9EE jz 0x0029F9F6
    LoadSS(c, 1, R32(c.eax));  // 0029F9F0 movss xmm1, dword ptr [eax]
    goto loc_0029F9F9;  // 0029F9F4 jmp 0x0029F9F9
loc_0029F9F6:
    c.xmm[1] = X86Xmm{};  // 0029F9F6 xorps xmm1, xmm1
loc_0029F9F9:
    c.eax = R32(c.esp + c.edi * 4 + 0x44u);  // 0029F9F9 mov eax, [esp+edi*4+0x44]
    W32(0x96D8F4u, c.xmm[1].u[0]);  // 0029F9FD movss [0x0096D8F4], xmm1
    c.esi = R32(c.eax + 0x4u);  // 0029FA05 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029FA08 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029FA0C xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029FA25;  // 0029FA10 jbe 0x0029FA25
    c.edx = R32(c.esi + 0x20u);  // 0029FA12 mov edx, [esi+0x20]
loc_0029FA15:
    c.ebx = R32(c.edx);  // 0029FA15 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x23u) goto loc_0029FA28;  // 0029FA1B jz 0x0029FA28
    c.eax = c.eax + 1u;  // 0029FA1D inc eax
    c.edx = c.edx + 0x4u;  // 0029FA1E add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029FA15;  // 0029FA23 jb 0x0029FA15
loc_0029FA25:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029FA25 or eax, 0xFFFFFFFF
loc_0029FA28:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029FA28 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029FA59;  // 0029FA2E jz 0x0029FA59
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029FA30 mov ecx, [esp+edi*4+0x44]
    c.edx = R32(c.ecx);  // 0029FA34 mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 0029FA36 movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029FA59;  // 0029FA3D jz 0x0029FA59
    c.edx = R32(c.esi + 0x20u);  // 0029FA3F mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 0029FA42 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 0029FA45 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029FA48 mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 0029FA4B movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 0029FA4E lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_0029FA59;  // 0029FA53 jz 0x0029FA59
    LoadSS(c, 0, R32(c.eax));  // 0029FA55 movss xmm0, dword ptr [eax]
loc_0029FA59:
    c.esi = R32(c.esp + c.edi * 4 + 0x44u);  // 0029FA59 mov esi, [esp+edi*4+0x44]
    c.eax = c.esi;  // 0029FA5D mov eax, esi
    W32(0x96D900u, c.xmm[0].u[0]);  // 0029FA5F movss [0x0096D900], xmm0
    CallAt(c, 0x002990D0, 0x0029FA6C);  // 0029FA67 call 0x002990D0
    W32(0x96D8F0u, c.eax);  // 0029FA6C mov [0x0096D8F0], eax
    c.eax = R32(c.ebp + 0xCu);  // 0029FA71 mov eax, [ebp+0x0C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x20Cu)));  // 0029FA74 mov cl, byte ptr [eax+0x20C]
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 3u);  // 0029FA7A shr cl, 0x03
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 0029FA7D and cl, 0x01
    W8(0x96D920u, uint8_t((c.ecx & 0xFF)));  // 0029FA80 mov byte ptr [0x0096D920], cl
    c.edx = R32(c.eax + 0x200u);  // 0029FA86 mov edx, [eax+0x200]
    W32(0x96D928u, c.edx);  // 0029FA8C mov [0x0096D928], edx
    c.esi = R32(c.esi + 0x4u);  // 0029FA92 mov esi, [esi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 0029FA95 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029FA99 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029FAB2;  // 0029FA9D jbe 0x0029FAB2
    c.edx = R32(c.esi + 0x20u);  // 0029FA9F mov edx, [esi+0x20]
loc_0029FAA2:
    c.ebx = R32(c.edx);  // 0029FAA2 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x27u) goto loc_0029FAB5;  // 0029FAA8 jz 0x0029FAB5
    c.eax = c.eax + 1u;  // 0029FAAA inc eax
    c.edx = c.edx + 0x4u;  // 0029FAAB add edx, 0x04
    if (c.eax < c.ecx) goto loc_0029FAA2;  // 0029FAB0 jb 0x0029FAA2
loc_0029FAB2:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029FAB2 or eax, 0xFFFFFFFF
loc_0029FAB5:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029FAB5 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_0029FAE6;  // 0029FABB jz 0x0029FAE6
    c.ecx = R32(c.esp + c.edi * 4 + 0x44u);  // 0029FABD mov ecx, [esp+edi*4+0x44]
    c.ecx = R32(c.ecx);  // 0029FAC1 mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029FAC3 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0029FAE6;  // 0029FACA jz 0x0029FAE6
    c.edx = (c.eax & 0xFFFF);  // 0029FACC movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 0029FACF mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 0029FAD2 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 0029FAD5 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 0029FAD8 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 0029FADB lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_0029FAE6;  // 0029FAE0 jz 0x0029FAE6
    c.eax = R32(c.eax);  // 0029FAE2 mov eax, [eax]
    goto loc_0029FAEB;  // 0029FAE4 jmp 0x0029FAEB
loc_0029FAE6:
    c.eax = R32(0x8D5A74u);  // 0029FAE6 mov eax, [0x008D5A74]
loc_0029FAEB:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0029FAEB mov dl, byte ptr [eax]
    f_29FAEF = (c.edx & 0xFF) != 0;  // 0029FAED neg dl (the flags 0029FAEF uses)
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 0029FAED neg dl
    c.edx = c.edx - c.edx - ((f_29FAEF) ? 1u : 0u);  // 0029FAEF sbb edx, edx
    c.edx = c.edx & c.eax;  // 0029FAF1 and edx, eax
    c.eax = R32(c.ebp + 0xCu);  // 0029FAF3 mov eax, [ebp+0x0C]
    W32(0x96D92Cu, c.edx);  // 0029FAF6 mov [0x0096D92C], edx
    c.eax = R32(c.eax + 0x208u);  // 0029FAFC mov eax, [eax+0x208]
    if (c.eax == 0x4u) goto loc_0029FB11;  // 0029FB05 jz 0x0029FB11
    if (c.eax == 0x6u) goto loc_0029FB11;  // 0029FB0A jz 0x0029FB11
    if (c.eax != 0x7u) goto loc_0029FB18;  // 0029FB0F jnz 0x0029FB18
loc_0029FB11:
    W8(0x96D920u, uint8_t(0x1u));  // 0029FB11 mov byte ptr [0x0096D920], 0x01
loc_0029FB18:
    c.ecx = R32(0x95F5CCu);  // 0029FB18 mov ecx, [0x0095F5CC]
    Push(c, 0x0u);  // 0029FB1E push 0x00
    Push(c, 0x70u);  // 0029FB20 push 0x70
    CallAt(c, 0x00044850, 0x0029FB27);  // 0029FB22 call 0x00044850
    if (c.eax == 0) goto loc_0029FB4A;  // 0029FB29 jz 0x0029FB4A
    c.esi = c.eax;  // 0029FB2B mov esi, eax
    CallAt(c, 0x0029DF60, 0x0029FB32);  // 0029FB2D call 0x0029DF60
    if (c.eax == 0) goto loc_0029FB4A;  // 0029FB34 jz 0x0029FB4A
    c.edx = R32(c.ebp + 0x10u);  // 0029FB36 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx);  // 0029FB39 mov ecx, [edx]
    if (int32_t(c.ecx) < int32_t(0x10u)) {  // 0029FB3E jnl 0x0029FB46
        W32(c.edx + c.ecx * 4 + 0x4u, c.eax);  // 0029FB40 mov [edx+ecx*4+0x04], eax
        W32(c.edx, R32(c.edx) + 1u);  // 0029FB44 inc [edx]
    }
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) + 1u);  // 0029FB46 inc [esp+0x20]
loc_0029FB4A:
    c.eax = R32(c.esp + 0x40u);  // 0029FB4A mov eax, [esp+0x40]
    c.edi = c.edi + 1u;  // 0029FB4E inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 0029FB51 mov [esp+0x10], edi
    if (ua < ub) goto loc_0029F4F3;  // 0029FB55 jb 0x0029F4F3
loc_0029FB5B:
    W32(c.esp + 0x72Cu, 0x0u);  // 0029FB5B mov dword ptr [esp+0x72C], 0x00
loc_0029FB66:
    c.eax = c.esp + 0x2D8u;  // 0029FB66 lea eax, [esp+0x2D8]
    W32(c.esp + 0x2D0u, 0x8376B8u);  // 0029FB6D mov dword ptr [esp+0x2D0], 0x8376B8
    CallAt(c, 0x000237B0, 0x0029FB7D);  // 0029FB78 call 0x000237B0
    c.eax = c.esp + 0x2D8u;  // 0029FB7D lea eax, [esp+0x2D8]
    W8(c.esp + 0x528u, uint8_t(0x0u));  // 0029FB84 mov byte ptr [esp+0x528], 0x00
    W32(c.esp + 0x2D8u, 0x8376C0u);  // 0029FB8C mov dword ptr [esp+0x2D8], 0x8376C0
    CallAt(c, 0x000237B0, 0x0029FB9C);  // 0029FB97 call 0x000237B0
loc_0029FB9C:
    c.eax = R32(c.esp + 0x18u);  // 0029FB9C mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x24u);  // 0029FBA0 mov ecx, [esp+0x24]
    c.eax = c.eax + 0x4u;  // 0029FBA4 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 0029FBA9 mov [esp+0x18], eax
    if (ua != ub) goto loc_0029F0E7;  // 0029FBAD jnz 0x0029F0E7
loc_0029FBB3:
    c.eax = R32(c.ebp + 0xCu);  // 0029FBB3 mov eax, [ebp+0x0C]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) & 0xFDu));  // 0029FBB6 and byte ptr [eax+0x20C], 0xFD
    c.eax = R32(c.esp + 0x20u);  // 0029FBBD mov eax, [esp+0x20]
    c.edi = Pop(c);  // 0029FBC1 pop edi
    c.esi = Pop(c);  // 0029FBC2 pop esi
    c.ebx = Pop(c);  // 0029FBC3 pop ebx
    c.esp = c.ebp;  // 0029FBC4 mov esp, ebp
    c.ebp = Pop(c);  // 0029FBC6 pop ebp
    return Ret(c, 0x10);  // 0029FBC7 ret 0x10
}

// FX_SpawnShakeRumbleEffect (002A3820): (the queued effect and its entry) the shake and rumble part of an effect: the trigger's parameters gathered (SHAKEANDRUMBLE.FX), a choice from each group, and a component made from them and updated once (FxShakeRumbleComponent_Update)
void FX_SpawnShakeRumbleEffect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x718u;  // 002A3820 sub esp, 0x718
    c.eax = R32(c.esp + 0x720u);  // 002A3826 mov eax, [esp+0x720]
    c.ecx = R32(c.eax + 0x1F4u);  // 002A382D mov ecx, [eax+0x1F4]
    Push(c, c.ebp);  // 002A3833 push ebp
    Push(c, c.esi);  // 002A3834 push esi
    Push(c, c.edi);  // 002A3835 push edi
    Push(c, 0x8379F4u);  // 002A3836 push 0x8379F4
    c.ebp = 0u;  // 002A383B xor ebp, ebp
    Push(c, c.ebp);  // 002A383D push ebp
    c.esi = 0u;  // 002A383E xor esi, esi
    Push(c, c.ecx);  // 002A3840 push ecx
    c.edi = c.esp + 0x60u;  // 002A3841 lea edi, [esp+0x60]
    W32(c.esp + 0x34u, c.esi);  // 002A3845 mov [esp+0x34], esi
    W32(c.esp + 0x60u, c.ebp);  // 002A3849 mov [esp+0x60], ebp
    CallAt(c, 0x0029E1C0, 0x002A3852);  // 002A384D call 0x0029E1C0
    c.eax = R32(c.esp + 0x54u);  // 002A3852 mov eax, [esp+0x54]
    c.edx = c.esp + 0x58u;  // 002A3856 lea edx, [esp+0x58]
    c.eax = c.esp + c.eax * 4 + 0x58u;  // 002A385A lea eax, [esp+eax*4+0x58]
    c.ecx = c.edx;  // 002A385E mov ecx, edx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x20u, c.edx);  // 002A3862 mov [esp+0x20], edx
    W32(c.esp + 0x50u, c.eax);  // 002A3866 mov [esp+0x50], eax
    if (ua == ub) goto loc_002A40DF;  // 002A386A jz 0x002A40DF
    Push(c, c.ebx);  // 002A3870 push ebx
loc_002A3871:
    c.edx = R32(c.esp + 0x24u);  // 002A3871 mov edx, [esp+0x24]
    c.eax = R32(c.edx);  // 002A3875 mov eax, [edx]
    W32(c.esp + 0x2CCu, c.eax);  // 002A3877 mov [esp+0x2CC], eax
    c.eax = c.esp + 0x2D0u;  // 002A387E lea eax, [esp+0x2D0]
    W32(c.esp + 0x2C8u, 0x8376B8u);  // 002A3885 mov dword ptr [esp+0x2C8], 0x8376B8
    CallAt(c, 0x00023690, 0x002A3895);  // 002A3890 call 0x00023690
    c.eax = R32(c.esp + 0x730u);  // 002A3895 mov eax, [esp+0x730]
    c.edi = c.esp + 0x2C8u;  // 002A389C lea edi, [esp+0x2C8]
    W8(c.esp + 0x520u, uint8_t(0x0u));  // 002A38A3 mov byte ptr [esp+0x520], 0x00
    W32(c.esp + 0x724u, c.ebp);  // 002A38AB mov [esp+0x724], ebp
    CallAt(c, 0x00023B20, 0x002A38B7);  // 002A38B2 call 0x00023B20
    c.edx = R32(c.esp + 0x2C8u);  // 002A38B7 mov edx, [esp+0x2C8]
    c.ecx = c.esp + 0xBCu;  // 002A38BE lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 002A38C5 push ecx
    c.ecx = c.esp + 0x2CCu;  // 002A38C6 lea ecx, [esp+0x2CC]
    W32(c.esp + 0xC0u, c.ebp);  // 002A38CD mov [esp+0xC0], ebp
    W32(c.esp + 0x1C4u, c.ebp);  // 002A38D4 mov [esp+0x1C4], ebp
    W32(c.esp + 0x2C8u, c.ebp);  // 002A38DB mov [esp+0x2C8], ebp
    CallAt(c, R32(c.edx + 0x4u), 0x002A38E5);  // 002A38E2 call [edx+0x04]
    c.eax = c.esp + 0x1C0u;  // 002A38E5 lea eax, [esp+0x1C0]
    Push(c, c.eax);  // 002A38EC push eax
    CallAt(c, 0x0029B320, 0x002A38F2);  // 002A38ED call 0x0029B320
    c.eax = R32(c.esp + 0x1C4u);  // 002A38F2 mov eax, [esp+0x1C4]
    c.esp = c.esp + 0x4u;  // 002A38F9 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.ebp);  // 002A38FE mov [esp+0x1C], ebp
    if (ua <= ub) goto loc_002A407A;  // 002A3902 jbe 0x002A407A
    goto loc_002A3910;  // 002A3908 jmp 0x002A3910
loc_002A3910:
    c.ecx = R32(c.esp + 0x1Cu);  // 002A3910 mov ecx, [esp+0x1C]
    c.edi = R32(c.esp + c.ecx * 4 + 0x1C4u);  // 002A3914 mov edi, [esp+ecx*4+0x1C4]
    c.esi = R32(c.edi + 0x4u);  // 002A391B mov esi, [edi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A391E movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3922 xor eax, eax
    if (c.ecx <= c.ebp) goto loc_002A3940;  // 002A3926 jbe 0x002A3940
    c.edx = R32(c.esi + 0x20u);  // 002A3928 mov edx, [esi+0x20]
    goto loc_002A3930;  // 002A392B jmp 0x002A3930
loc_002A3930:
    c.ebx = R32(c.edx);  // 002A3930 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0xFu) goto loc_002A3943;  // 002A3936 jz 0x002A3943
    c.eax = c.eax + 1u;  // 002A3938 inc eax
    c.edx = c.edx + 0x4u;  // 002A3939 add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A3930;  // 002A393E jb 0x002A3930
loc_002A3940:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3940 or eax, 0xFFFFFFFF
loc_002A3943:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3943 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3970;  // 002A3949 jz 0x002A3970
    c.edx = R32(c.edi);  // 002A394B mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A394D movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3970;  // 002A3954 jz 0x002A3970
    c.edx = R32(c.esi + 0x20u);  // 002A3956 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3959 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A395C mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A395F mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3962 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3965 lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3970;  // 002A396A jz 0x002A3970
    c.eax = R32(c.eax);  // 002A396C mov eax, [eax]
    goto loc_002A3975;  // 002A396E jmp 0x002A3975
loc_002A3970:
    c.eax = R32(0x8D5A74u);  // 002A3970 mov eax, [0x008D5A74]
loc_002A3975:
    Push(c, c.eax);  // 002A3975 push eax
    c.ecx = c.esp + 0xA0u;  // 002A3976 lea ecx, [esp+0xA0]
    CallAt(c, 0x00011060, 0x002A3982);  // 002A397D call 0x00011060
    c.esi = R32(c.edi + 0x4u);  // 002A3982 mov esi, [edi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3985 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3989 xor eax, eax
    if (c.ecx <= c.ebp) goto loc_002A39A2;  // 002A398D jbe 0x002A39A2
    c.edx = R32(c.esi + 0x20u);  // 002A398F mov edx, [esi+0x20]
loc_002A3992:
    c.ebx = R32(c.edx);  // 002A3992 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x10u) goto loc_002A39A5;  // 002A3998 jz 0x002A39A5
    c.eax = c.eax + 1u;  // 002A399A inc eax
    c.edx = c.edx + 0x4u;  // 002A399B add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A3992;  // 002A39A0 jb 0x002A3992
loc_002A39A2:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A39A2 or eax, 0xFFFFFFFF
loc_002A39A5:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A39A5 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A39D4;  // 002A39AB jz 0x002A39D4
    c.ecx = R32(c.edi);  // 002A39AD mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A39AF movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A39D4;  // 002A39B6 jz 0x002A39D4
    c.edx = (c.eax & 0xFFFF);  // 002A39B8 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A39BB mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A39BE mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A39C1 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A39C4 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A39C7 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A39D4;  // 002A39CC jz 0x002A39D4
    LoadSS(c, 0, R32(c.eax));  // 002A39CE movss xmm0, dword ptr [eax]
    goto loc_002A39D7;  // 002A39D2 jmp 0x002A39D7
loc_002A39D4:
    c.xmm[0] = X86Xmm{};  // 002A39D4 xorps xmm0, xmm0
loc_002A39D7:
    c.eax = c.edi;  // 002A39D7 mov eax, edi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002A39D9 movss [esp+0x4C], xmm0
    CallAt(c, 0x002990D0, 0x002A39E4);  // 002A39DF call 0x002990D0
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A39E4 movzx ecx, word ptr [esi+0x1E]
    W32(c.esp + 0x50u, c.eax);  // 002A39E8 mov [esp+0x50], eax
    c.eax = 0u;  // 002A39EC xor eax, eax
    if (c.ecx <= c.ebp) goto loc_002A3A05;  // 002A39F0 jbe 0x002A3A05
    c.edx = R32(c.esi + 0x20u);  // 002A39F2 mov edx, [esi+0x20]
loc_002A39F5:
    c.ebx = R32(c.edx);  // 002A39F5 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x32u) goto loc_002A3A08;  // 002A39FB jz 0x002A3A08
    c.eax = c.eax + 1u;  // 002A39FD inc eax
    c.edx = c.edx + 0x4u;  // 002A39FE add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A39F5;  // 002A3A03 jb 0x002A39F5
loc_002A3A05:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3A05 or eax, 0xFFFFFFFF
loc_002A3A08:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3A08 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3A3D;  // 002A3A0E jz 0x002A3A3D
    c.edx = R32(c.edi);  // 002A3A10 mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A3A12 movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3A3D;  // 002A3A19 jz 0x002A3A3D
    c.edx = R32(c.esi + 0x20u);  // 002A3A1B mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3A1E movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A3A21 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A3A24 mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3A27 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3A2A lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3A3D;  // 002A3A2F jz 0x002A3A3D
    LoadSS(c, 2, R32(c.eax));  // 002A3A31 movss xmm2, dword ptr [eax]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002A3A35 movss [esp+0x20], xmm2
    goto loc_002A3A4E;  // 002A3A3B jmp 0x002A3A4E
loc_002A3A3D:
    LoadSS(c, 0, R32(0x83EB20u));  // 002A3A3D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A3A45 movss [esp+0x20], xmm0
    c.xmm[2] = c.xmm[0];  // 002A3A4B movaps xmm2, xmm0
loc_002A3A4E:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3A4E movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3A52 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3A70;  // 002A3A56 jbe 0x002A3A70
    c.ecx = R32(c.esi + 0x20u);  // 002A3A58 mov ecx, [esi+0x20]
    goto loc_002A3A60;  // 002A3A5B jmp 0x002A3A60
loc_002A3A60:
    c.ebx = R32(c.ecx);  // 002A3A60 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x33u) goto loc_002A3A73;  // 002A3A66 jz 0x002A3A73
    c.eax = c.eax + 1u;  // 002A3A68 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3A69 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3A60;  // 002A3A6E jb 0x002A3A60
loc_002A3A70:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3A70 or eax, 0xFFFFFFFF
loc_002A3A73:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3A73 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3AA2;  // 002A3A79 jz 0x002A3AA2
    c.ecx = R32(c.edi);  // 002A3A7B mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3A7D movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3AA2;  // 002A3A84 jz 0x002A3AA2
    c.edx = (c.eax & 0xFFFF);  // 002A3A86 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3A89 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3A8C mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A3A8F movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A3A92 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A3A95 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A3AA2;  // 002A3A9A jz 0x002A3AA2
    LoadSS(c, 0, R32(c.eax));  // 002A3A9C movss xmm0, dword ptr [eax]
    goto loc_002A3AAA;  // 002A3AA0 jmp 0x002A3AAA
loc_002A3AA2:
    LoadSS(c, 0, R32(0x83EC84u));  // 002A3AA2 movss xmm0, dword ptr [0x0083EC84]
loc_002A3AAA:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3AAA movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3AAE xor eax, eax
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002A3AB2 movss [esp+0x38], xmm0
    if (ua <= ub) goto loc_002A3AD0;  // 002A3AB8 jbe 0x002A3AD0
    c.ecx = R32(c.esi + 0x20u);  // 002A3ABA mov ecx, [esi+0x20]
    // 002A3ABD lea ecx, [ecx] (filler)
loc_002A3AC0:
    c.ebx = R32(c.ecx);  // 002A3AC0 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x34u) goto loc_002A3AD3;  // 002A3AC6 jz 0x002A3AD3
    c.eax = c.eax + 1u;  // 002A3AC8 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3AC9 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3AC0;  // 002A3ACE jb 0x002A3AC0
loc_002A3AD0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3AD0 or eax, 0xFFFFFFFF
loc_002A3AD3:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3AD3 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3B02;  // 002A3AD9 jz 0x002A3B02
    c.edx = R32(c.edi);  // 002A3ADB mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A3ADD movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3B02;  // 002A3AE4 jz 0x002A3B02
    c.edx = R32(c.esi + 0x20u);  // 002A3AE6 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3AE9 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A3AEC mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A3AEF mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3AF2 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3AF5 lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3B02;  // 002A3AFA jz 0x002A3B02
    LoadSS(c, 0, R32(c.eax));  // 002A3AFC movss xmm0, dword ptr [eax]
    goto loc_002A3B0A;  // 002A3B00 jmp 0x002A3B0A
loc_002A3B02:
    LoadSS(c, 0, R32(0x83EBF8u));  // 002A3B02 movss xmm0, dword ptr [0x0083EBF8]
loc_002A3B0A:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3B0A movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3B0E xor eax, eax
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002A3B12 movss [esp+0x30], xmm0
    if (ua <= ub) goto loc_002A3B30;  // 002A3B18 jbe 0x002A3B30
    c.ecx = R32(c.esi + 0x20u);  // 002A3B1A mov ecx, [esi+0x20]
    // 002A3B1D lea ecx, [ecx] (filler)
loc_002A3B20:
    c.ebx = R32(c.ecx);  // 002A3B20 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x35u) goto loc_002A3B33;  // 002A3B26 jz 0x002A3B33
    c.eax = c.eax + 1u;  // 002A3B28 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3B29 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3B20;  // 002A3B2E jb 0x002A3B20
loc_002A3B30:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3B30 or eax, 0xFFFFFFFF
loc_002A3B33:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3B33 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3B62;  // 002A3B39 jz 0x002A3B62
    c.ecx = R32(c.edi);  // 002A3B3B mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3B3D movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3B62;  // 002A3B44 jz 0x002A3B62
    c.edx = (c.eax & 0xFFFF);  // 002A3B46 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3B49 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3B4C mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A3B4F movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A3B52 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A3B55 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A3B62;  // 002A3B5A jz 0x002A3B62
    LoadSS(c, 0, R32(c.eax));  // 002A3B5C movss xmm0, dword ptr [eax]
    goto loc_002A3B6A;  // 002A3B60 jmp 0x002A3B6A
loc_002A3B62:
    LoadSS(c, 0, R32(0x83EB20u));  // 002A3B62 movss xmm0, dword ptr [0x0083EB20]
loc_002A3B6A:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3B6A movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3B6E xor eax, eax
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002A3B72 movss [esp+0x40], xmm0
    if (ua <= ub) goto loc_002A3B90;  // 002A3B78 jbe 0x002A3B90
    c.ecx = R32(c.esi + 0x20u);  // 002A3B7A mov ecx, [esi+0x20]
    // 002A3B7D lea ecx, [ecx] (filler)
loc_002A3B80:
    c.ebx = R32(c.ecx);  // 002A3B80 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x36u) goto loc_002A3B93;  // 002A3B86 jz 0x002A3B93
    c.eax = c.eax + 1u;  // 002A3B88 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3B89 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3B80;  // 002A3B8E jb 0x002A3B80
loc_002A3B90:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3B90 or eax, 0xFFFFFFFF
loc_002A3B93:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3B93 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3BCB;  // 002A3B99 jz 0x002A3BCB
    c.edx = R32(c.edi);  // 002A3B9B mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A3B9D movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3BCB;  // 002A3BA4 jz 0x002A3BCB
    c.edx = R32(c.esi + 0x20u);  // 002A3BA6 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3BA9 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A3BAC mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A3BAF mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3BB2 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3BB5 lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3BCB;  // 002A3BBA jz 0x002A3BCB
    LoadSS(c, 0, R32(c.eax));  // 002A3BBC movss xmm0, dword ptr [eax]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002A3BC0 movss [esp+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 002A3BC6 xorps xmm0, xmm0
    goto loc_002A3BD4;  // 002A3BC9 jmp 0x002A3BD4
loc_002A3BCB:
    c.xmm[0] = X86Xmm{};  // 002A3BCB xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002A3BCE movss [esp+0x48], xmm0
loc_002A3BD4:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3BD4 movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3BD8 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3BF1;  // 002A3BDC jbe 0x002A3BF1
    c.ecx = R32(c.esi + 0x20u);  // 002A3BDE mov ecx, [esi+0x20]
loc_002A3BE1:
    c.ebx = R32(c.ecx);  // 002A3BE1 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x37u) goto loc_002A3BF4;  // 002A3BE7 jz 0x002A3BF4
    c.eax = c.eax + 1u;  // 002A3BE9 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3BEA add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3BE1;  // 002A3BEF jb 0x002A3BE1
loc_002A3BF1:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3BF1 or eax, 0xFFFFFFFF
loc_002A3BF4:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3BF4 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3C29;  // 002A3BFA jz 0x002A3C29
    c.ecx = R32(c.edi);  // 002A3BFC mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3BFE movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3C29;  // 002A3C05 jz 0x002A3C29
    c.edx = (c.eax & 0xFFFF);  // 002A3C07 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3C0A mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3C0D mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A3C10 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A3C13 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A3C16 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A3C29;  // 002A3C1B jz 0x002A3C29
    LoadSS(c, 1, R32(c.eax));  // 002A3C1D movss xmm1, dword ptr [eax]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 002A3C21 movss [esp+0x3C], xmm1
    goto loc_002A3C2F;  // 002A3C27 jmp 0x002A3C2F
loc_002A3C29:
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002A3C29 movss [esp+0x3C], xmm0
loc_002A3C2F:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3C2F movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3C33 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3C50;  // 002A3C37 jbe 0x002A3C50
    c.ecx = R32(c.esi + 0x20u);  // 002A3C39 mov ecx, [esi+0x20]
    // 002A3C3C lea esp, [esp] (filler)
loc_002A3C40:
    c.ebx = R32(c.ecx);  // 002A3C40 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x4u) goto loc_002A3C53;  // 002A3C46 jz 0x002A3C53
    c.eax = c.eax + 1u;  // 002A3C48 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3C49 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3C40;  // 002A3C4E jb 0x002A3C40
loc_002A3C50:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3C50 or eax, 0xFFFFFFFF
loc_002A3C53:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3C53 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3C88;  // 002A3C59 jz 0x002A3C88
    c.edx = R32(c.edi);  // 002A3C5B mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A3C5D movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3C88;  // 002A3C64 jz 0x002A3C88
    c.edx = R32(c.esi + 0x20u);  // 002A3C66 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3C69 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A3C6C mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A3C6F mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3C72 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3C75 lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3C88;  // 002A3C7A jz 0x002A3C88
    LoadSS(c, 1, R32(c.eax));  // 002A3C7C movss xmm1, dword ptr [eax]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002A3C80 movss [esp+0x44], xmm1
    goto loc_002A3C8E;  // 002A3C86 jmp 0x002A3C8E
loc_002A3C88:
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002A3C88 movss [esp+0x44], xmm0
loc_002A3C8E:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3C8E movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3C92 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3CB0;  // 002A3C96 jbe 0x002A3CB0
    c.ecx = R32(c.esi + 0x20u);  // 002A3C98 mov ecx, [esi+0x20]
    goto loc_002A3CA0;  // 002A3C9B jmp 0x002A3CA0
loc_002A3CA0:
    c.ebx = R32(c.ecx);  // 002A3CA0 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x5u) goto loc_002A3CB3;  // 002A3CA6 jz 0x002A3CB3
    c.eax = c.eax + 1u;  // 002A3CA8 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3CA9 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3CA0;  // 002A3CAE jb 0x002A3CA0
loc_002A3CB0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3CB0 or eax, 0xFFFFFFFF
loc_002A3CB3:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3CB3 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3CE8;  // 002A3CB9 jz 0x002A3CE8
    c.ecx = R32(c.edi);  // 002A3CBB mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3CBD movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3CE8;  // 002A3CC4 jz 0x002A3CE8
    c.edx = (c.eax & 0xFFFF);  // 002A3CC6 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3CC9 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3CCC mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A3CCF movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A3CD2 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A3CD5 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A3CE8;  // 002A3CDA jz 0x002A3CE8
    LoadSS(c, 1, R32(c.eax));  // 002A3CDC movss xmm1, dword ptr [eax]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002A3CE0 movss [esp+0x34], xmm1
    goto loc_002A3CEE;  // 002A3CE6 jmp 0x002A3CEE
loc_002A3CE8:
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002A3CE8 movss [esp+0x34], xmm0
loc_002A3CEE:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3CEE movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3CF2 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3D10;  // 002A3CF6 jbe 0x002A3D10
    c.ecx = R32(c.esi + 0x20u);  // 002A3CF8 mov ecx, [esi+0x20]
    goto loc_002A3D00;  // 002A3CFB jmp 0x002A3D00
loc_002A3D00:
    c.ebx = R32(c.ecx);  // 002A3D00 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x38u) goto loc_002A3D13;  // 002A3D06 jz 0x002A3D13
    c.eax = c.eax + 1u;  // 002A3D08 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3D09 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3D00;  // 002A3D0E jb 0x002A3D00
loc_002A3D10:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3D10 or eax, 0xFFFFFFFF
loc_002A3D13:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3D13 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3D48;  // 002A3D19 jz 0x002A3D48
    c.edx = R32(c.edi);  // 002A3D1B mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A3D1D movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3D48;  // 002A3D24 jz 0x002A3D48
    c.edx = R32(c.esi + 0x20u);  // 002A3D26 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3D29 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A3D2C mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A3D2F mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3D32 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3D35 lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3D48;  // 002A3D3A jz 0x002A3D48
    LoadSS(c, 1, R32(c.eax));  // 002A3D3C movss xmm1, dword ptr [eax]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002A3D40 movss [esp+0x18], xmm1
    goto loc_002A3D4E;  // 002A3D46 jmp 0x002A3D4E
loc_002A3D48:
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A3D48 movss [esp+0x18], xmm0
loc_002A3D4E:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3D4E movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3D52 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3D70;  // 002A3D56 jbe 0x002A3D70
    c.ecx = R32(c.esi + 0x20u);  // 002A3D58 mov ecx, [esi+0x20]
    goto loc_002A3D60;  // 002A3D5B jmp 0x002A3D60
loc_002A3D60:
    c.ebx = R32(c.ecx);  // 002A3D60 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x39u) goto loc_002A3D73;  // 002A3D66 jz 0x002A3D73
    c.eax = c.eax + 1u;  // 002A3D68 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3D69 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3D60;  // 002A3D6E jb 0x002A3D60
loc_002A3D70:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3D70 or eax, 0xFFFFFFFF
loc_002A3D73:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3D73 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3DA8;  // 002A3D79 jz 0x002A3DA8
    c.ecx = R32(c.edi);  // 002A3D7B mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3D7D movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3DA8;  // 002A3D84 jz 0x002A3DA8
    c.edx = (c.eax & 0xFFFF);  // 002A3D86 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3D89 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3D8C mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A3D8F movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A3D92 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A3D95 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A3DA8;  // 002A3D9A jz 0x002A3DA8
    LoadSS(c, 1, R32(c.eax));  // 002A3D9C movss xmm1, dword ptr [eax]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002A3DA0 movss [esp+0x28], xmm1
    goto loc_002A3DAE;  // 002A3DA6 jmp 0x002A3DAE
loc_002A3DA8:
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002A3DA8 movss [esp+0x28], xmm0
loc_002A3DAE:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3DAE movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3DB2 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3DD0;  // 002A3DB6 jbe 0x002A3DD0
    c.ecx = R32(c.esi + 0x20u);  // 002A3DB8 mov ecx, [esi+0x20]
    goto loc_002A3DC0;  // 002A3DBB jmp 0x002A3DC0
loc_002A3DC0:
    c.ebx = R32(c.ecx);  // 002A3DC0 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x3Cu) goto loc_002A3DD3;  // 002A3DC6 jz 0x002A3DD3
    c.eax = c.eax + 1u;  // 002A3DC8 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3DC9 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3DC0;  // 002A3DCE jb 0x002A3DC0
loc_002A3DD0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3DD0 or eax, 0xFFFFFFFF
loc_002A3DD3:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3DD3 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3E08;  // 002A3DD9 jz 0x002A3E08
    c.edx = R32(c.edi);  // 002A3DDB mov edx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A3DDD movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3E08;  // 002A3DE4 jz 0x002A3E08
    c.edx = R32(c.esi + 0x20u);  // 002A3DE6 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A3DE9 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A3DEC mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A3DEF mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A3DF2 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A3DF5 lea eax, [edx+ecx*4]
    if (c.eax == c.ebp) goto loc_002A3E08;  // 002A3DFA jz 0x002A3E08
    LoadSS(c, 1, R32(c.eax));  // 002A3DFC movss xmm1, dword ptr [eax]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002A3E00 movss [esp+0x14], xmm1
    goto loc_002A3E11;  // 002A3E06 jmp 0x002A3E11
loc_002A3E08:
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002A3E08 movss [esp+0x14], xmm2
    c.xmm[1] = c.xmm[2];  // 002A3E0E movaps xmm1, xmm2
loc_002A3E11:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3E11 movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3E15 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3E30;  // 002A3E19 jbe 0x002A3E30
    c.ecx = R32(c.esi + 0x20u);  // 002A3E1B mov ecx, [esi+0x20]
    // 002A3E1E mov edi, edi (filler)
loc_002A3E20:
    c.ebx = R32(c.ecx);  // 002A3E20 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x3Au) goto loc_002A3E33;  // 002A3E26 jz 0x002A3E33
    c.eax = c.eax + 1u;  // 002A3E28 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3E29 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3E20;  // 002A3E2E jb 0x002A3E20
loc_002A3E30:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3E30 or eax, 0xFFFFFFFF
loc_002A3E33:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3E33 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3E63;  // 002A3E39 jz 0x002A3E63
    c.ecx = R32(c.edi);  // 002A3E3B mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3E3D movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3E63;  // 002A3E44 jz 0x002A3E63
    c.edx = (c.eax & 0xFFFF);  // 002A3E46 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3E49 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3E4C mov edx, [eax+edx*4]
    c.ebx = R32(c.edx + 0x8u);  // 002A3E4F mov ebx, [edx+0x08]
    c.eax = (c.ecx & 0xFFFF);  // 002A3E52 movzx eax, cx
    c.eax = c.eax + c.ebx;  // 002A3E55 add eax, ebx
    if (c.eax == c.ebp) goto loc_002A3E63;  // 002A3E59 jz 0x002A3E63
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 002A3E5B mov al, byte ptr [eax]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 002A3E5D mov byte ptr [esp+0x13], al
    goto loc_002A3E68;  // 002A3E61 jmp 0x002A3E68
loc_002A3E63:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 002A3E63 mov byte ptr [esp+0x13], 0x00
loc_002A3E68:
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3E68 movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3E6C xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3E85;  // 002A3E70 jbe 0x002A3E85
    c.ecx = R32(c.esi + 0x20u);  // 002A3E72 mov ecx, [esi+0x20]
loc_002A3E75:
    c.ebx = R32(c.ecx);  // 002A3E75 mov ebx, [ecx]
    if (uint32_t(R16(c.ebx)) == 0x3Bu) goto loc_002A3E88;  // 002A3E7B jz 0x002A3E88
    c.eax = c.eax + 1u;  // 002A3E7D inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3E7E add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3E75;  // 002A3E83 jb 0x002A3E75
loc_002A3E85:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3E85 or eax, 0xFFFFFFFF
loc_002A3E88:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3E88 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3EB4;  // 002A3E8E jz 0x002A3EB4
    c.ecx = R32(c.edi);  // 002A3E90 mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3E92 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3EB4;  // 002A3E99 jz 0x002A3EB4
    c.edx = (c.eax & 0xFFFF);  // 002A3E9B movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3E9E mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3EA1 mov edx, [eax+edx*4]
    c.ebx = R32(c.edx + 0x8u);  // 002A3EA4 mov ebx, [edx+0x08]
    c.eax = (c.ecx & 0xFFFF);  // 002A3EA7 movzx eax, cx
    c.eax = c.eax + c.ebx;  // 002A3EAA add eax, ebx
    if (c.eax == c.ebp) goto loc_002A3EB4;  // 002A3EAE jz 0x002A3EB4
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 002A3EB0 mov bl, byte ptr [eax]
    goto loc_002A3EB6;  // 002A3EB2 jmp 0x002A3EB6
loc_002A3EB4:
    SetLow8(c.ebx, 0x1u);  // 002A3EB4 mov bl, 0x01
loc_002A3EB6:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002A3EB9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A3EBD jp 0x002A3ECB
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002A3EBF movss [esp+0x28], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A3EC5 movss [esp+0x18], xmm0
    }
    LoadSS(c, 0, R32(0x83EB94u));  // 002A3ECB movss xmm0, dword ptr [0x0083EB94]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002A3ED6 jbe 0x002A3EDE
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002A3ED8 movss [esp+0x14], xmm0
    }
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 002A3EDE movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A3EE2 xor eax, eax
    if (c.edx <= c.ebp) goto loc_002A3F03;  // 002A3EE6 jbe 0x002A3F03
    c.ecx = R32(c.esi + 0x20u);  // 002A3EE8 mov ecx, [esi+0x20]
    goto loc_002A3EF0;  // 002A3EEB jmp 0x002A3EF0
loc_002A3EF0:
    c.ebp = R32(c.ecx);  // 002A3EF0 mov ebp, [ecx]
    if (uint32_t(R16(c.ebp)) == 0x17u) goto loc_002A3F33;  // 002A3EF7 jz 0x002A3F33
    c.eax = c.eax + 1u;  // 002A3EF9 inc eax
    c.ecx = c.ecx + 0x4u;  // 002A3EFA add ecx, 0x04
    if (c.eax < c.edx) goto loc_002A3EF0;  // 002A3EFF jb 0x002A3EF0
    c.ebp = 0u;  // 002A3F01 xor ebp, ebp
loc_002A3F03:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A3F03 or eax, 0xFFFFFFFF
loc_002A3F06:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A3F06 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A3F37;  // 002A3F0C jz 0x002A3F37
    c.ecx = R32(c.edi);  // 002A3F0E mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A3F10 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A3F37;  // 002A3F17 jz 0x002A3F37
    c.edx = (c.eax & 0xFFFF);  // 002A3F19 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A3F1C mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A3F1F mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A3F22 movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A3F25 mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A3F28 lea eax, [ecx+eax*4]
    if (c.eax == c.ebp) goto loc_002A3F37;  // 002A3F2D jz 0x002A3F37
    c.edi = R32(c.eax);  // 002A3F2F mov edi, [eax]
    goto loc_002A3F39;  // 002A3F31 jmp 0x002A3F39
loc_002A3F33:
    c.ebp = 0u;  // 002A3F33 xor ebp, ebp
    goto loc_002A3F06;  // 002A3F35 jmp 0x002A3F06
loc_002A3F37:
    c.edi = 0u;  // 002A3F37 xor edi, edi
loc_002A3F39:
    c.ecx = R32(0x95F5CCu);  // 002A3F39 mov ecx, [0x0095F5CC]
    Push(c, c.ebp);  // 002A3F3F push ebp
    Push(c, 0x68u);  // 002A3F40 push 0x68
    CallAt(c, 0x00044850, 0x002A3F47);  // 002A3F42 call 0x00044850
    c.esi = c.eax;  // 002A3F47 mov esi, eax
    if (c.esi != c.ebp) {  // 002A3F4B jz 0x002A4043
        c.ecx = R32(c.esp + 0x730u);  // 002A3F51 mov ecx, [esp+0x730]
        c.eax = R32(c.ecx + 0x1F0u);  // 002A3F58 mov eax, [ecx+0x1F0]
        c.ecx = R32(c.ecx + 0x1F4u);  // 002A3F5E mov ecx, [ecx+0x1F4]
        LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002A3F64 movss xmm0, dword ptr [esp+0x4C]
        W32(c.esi + 0xCu, c.ebp);  // 002A3F6A mov [esi+0x0C], ebp
        W16(c.esi + 0x2Au, uint16_t((c.ebp & 0xFFFF)));  // 002A3F6D mov word ptr [esi+0x2A], bp
        W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002A3F71 movss [esi+0x20], xmm0
        c.xmm[0] = X86Xmm{};  // 002A3F76 xorps xmm0, xmm0
        W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002A3F79 movss [esi+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 002A3F7E movss xmm0, dword ptr [esp+0x20]
        c.edx = R32(c.esp + 0x50u);  // 002A3F84 mov edx, [esp+0x50]
        W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 002A3F88 movss [esi+0x2C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 002A3F8D movss xmm0, dword ptr [esp+0x38]
        W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 002A3F93 movss [esi+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 002A3F98 movss xmm0, dword ptr [esp+0x30]
        W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 002A3F9E movss [esi+0x34], xmm0
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 002A3FA3 movss xmm0, dword ptr [esp+0x40]
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 002A3FA9 movss [esi+0x38], xmm0
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 002A3FAE movss xmm0, dword ptr [esp+0x48]
        W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 002A3FB4 movss [esi+0x3C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002A3FB9 movss xmm0, dword ptr [esp+0x3C]
        W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 002A3FBF movss [esi+0x40], xmm0
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 002A3FC4 movss xmm0, dword ptr [esp+0x44]
        c.xmm[1] = c.xmm[0];  // 002A3FCA movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A3FCD mulss xmm1, xmm0
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 002A3FD1 movss xmm0, dword ptr [esp+0x34]
        W32(c.esi + 0x44u, c.xmm[1].u[0]);  // 002A3FD7 movss [esi+0x44], xmm1
        c.xmm[1] = c.xmm[0];  // 002A3FDC movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A3FDF mulss xmm1, xmm0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 002A3FE3 movss xmm0, dword ptr [esp+0x14]
        W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 002A3FE9 movss [esi+0x4C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 002A3FEE movss xmm0, dword ptr [esp+0x18]
        W32(c.esi + 0xCu, c.eax);  // 002A3FF4 mov [esi+0x0C], eax
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002A3FF7 mov al, byte ptr [esp+0x13]
        W32(c.esi + 0x50u, c.xmm[0].u[0]);  // 002A3FFB movss [esi+0x50], xmm0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 002A4000 movss xmm0, dword ptr [esp+0x28]
        W32(c.esi + 0x8u, c.ecx);  // 002A4006 mov [esi+0x08], ecx
        W32(c.esi + 0x10u, c.edx);  // 002A4009 mov [esi+0x10], edx
        W32(c.esi + 0x14u, c.ebp);  // 002A400C mov [esi+0x14], ebp
        W16(c.esi + 0x28u, uint16_t((c.ebp & 0xFFFF)));  // 002A400F mov word ptr [esi+0x28], bp
        W32(c.esi + 0x4u, c.ebp);  // 002A4013 mov [esi+0x04], ebp
        W16(c.esi + 0x2Au, uint16_t((c.ebp & 0xFFFF)));  // 002A4016 mov word ptr [esi+0x2A], bp
        W32(c.esi, 0x8376D0u);  // 002A401A mov dword ptr [esi], 0x8376D0
        W32(c.esi + 0x48u, c.xmm[1].u[0]);  // 002A4020 movss [esi+0x48], xmm1
        W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 002A4025 movss [esi+0x54], xmm0
        W8(c.esi + 0x58u, uint8_t((c.eax & 0xFF)));  // 002A402A mov byte ptr [esi+0x58], al
        W8(c.esi + 0x59u, uint8_t((c.ebx & 0xFF)));  // 002A402D mov byte ptr [esi+0x59], bl
        W32(c.esi + 0x5Cu, c.edi);  // 002A4030 mov [esi+0x5C], edi
        W32(c.esi + 0x60u, c.ebp);  // 002A4033 mov [esi+0x60], ebp
        Push(c, c.ebp);  // 002A4036 push ebp
        c.ecx = c.esi;  // 002A4037 mov ecx, esi
        W32(c.esi + 0x64u, c.ebp);  // 002A4039 mov [esi+0x64], ebp
        CallAt(c, 0x002A3570, 0x002A4041);  // 002A403C call 0x002A3570
        goto loc_002A4045;  // 002A4041 jmp 0x002A4045
    }
    c.esi = 0u;  // 002A4043 xor esi, esi
loc_002A4045:
    c.ecx = R32(c.esp + 0x734u);  // 002A4045 mov ecx, [esp+0x734]
    c.eax = R32(c.ecx);  // 002A404C mov eax, [ecx]
    if (int32_t(c.eax) < int32_t(0x10u)) {  // 002A4051 jnl 0x002A4059
        W32(c.ecx + c.eax * 4 + 0x4u, c.esi);  // 002A4053 mov [ecx+eax*4+0x04], esi
        W32(c.ecx, R32(c.ecx) + 1u);  // 002A4057 inc [ecx]
    }
    c.esi = R32(c.esp + 0x2Cu);  // 002A4059 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x1Cu);  // 002A405D mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1C0u);  // 002A4061 mov ecx, [esp+0x1C0]
    c.esi = c.esi + 1u;  // 002A4068 inc esi
    c.eax = c.eax + 1u;  // 002A4069 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.esi);  // 002A406C mov [esp+0x2C], esi
    W32(c.esp + 0x1Cu, c.eax);  // 002A4070 mov [esp+0x1C], eax
    if (ua < ub) goto loc_002A3910;  // 002A4074 jb 0x002A3910
loc_002A407A:
    c.eax = c.esp + 0x2D0u;  // 002A407A lea eax, [esp+0x2D0]
    W32(c.esp + 0x2C8u, 0x8376B8u);  // 002A4081 mov dword ptr [esp+0x2C8], 0x8376B8
    W32(c.esp + 0x724u, c.ebp);  // 002A408C mov [esp+0x724], ebp
    CallAt(c, 0x000237B0, 0x002A4098);  // 002A4093 call 0x000237B0
    c.eax = c.esp + 0x2D0u;  // 002A4098 lea eax, [esp+0x2D0]
    W8(c.esp + 0x520u, uint8_t(0x0u));  // 002A409F mov byte ptr [esp+0x520], 0x00
    W32(c.esp + 0x2D0u, 0x8376C0u);  // 002A40A7 mov dword ptr [esp+0x2D0], 0x8376C0
    CallAt(c, 0x000237B0, 0x002A40B7);  // 002A40B2 call 0x000237B0
    c.eax = R32(c.esp + 0x24u);  // 002A40B7 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x54u);  // 002A40BB mov ecx, [esp+0x54]
    c.eax = c.eax + 0x4u;  // 002A40BF add eax, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, c.eax);  // 002A40C4 mov [esp+0x24], eax
    if (ua != ub) goto loc_002A3871;  // 002A40C8 jnz 0x002A3871
    c.eax = R32(c.esp + 0x2Cu);  // 002A40CE mov eax, [esp+0x2C]
    c.ebx = Pop(c);  // 002A40D2 pop ebx
    c.edi = Pop(c);  // 002A40D3 pop edi
    c.esi = Pop(c);  // 002A40D4 pop esi
    c.ebp = Pop(c);  // 002A40D5 pop ebp
    c.esp = c.esp + 0x718u;  // 002A40D6 add esp, 0x718
    return Ret(c, 0xC);  // 002A40DC ret 0x0C
loc_002A40DF:
    c.edi = Pop(c);  // 002A40DF pop edi
    c.eax = c.esi;  // 002A40E0 mov eax, esi
    c.esi = Pop(c);  // 002A40E2 pop esi
    c.ebp = Pop(c);  // 002A40E3 pop ebp
    c.esp = c.esp + 0x718u;  // 002A40E4 add esp, 0x718
    return Ret(c, 0xC);  // 002A40EA ret 0x0C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00246810) { decomp::FX_UpdateAndDraw(ctx); }
DECOMP_FUNC(0029EEA0) { decomp::FX_SpawnSoundEffect(ctx); }
DECOMP_FUNC(002A3820) { decomp::FX_SpawnShakeRumbleEffect(ctx); }
