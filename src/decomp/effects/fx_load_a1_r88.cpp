// effects / fx_load, agent 1 round 88: the effect ops' draws
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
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
inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }
inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }
inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }
inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[(k >> 2) & 3], r.u[2] = b.u[(k >> 4) & 3], r.u[3] = b.u[(k >> 6) & 3];
}
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FxOp31_Draw (000A66B0): (ecx the op's instance) an effect op's particles drawn as meshes: for each one its matrix from its rotation and place (Mat44_FromQuatTranslation), its size, the lights at its place (FxNode_ComputeObjectLights), the constants, and the mesh's sections (nglDrawMeshSection)
void FxOp31_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A66B0 push ebp
    c.ebp = c.esp;  // 000A66B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A66B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x314u;  // 000A66B6 sub esp, 0x314
    Push(c, c.ebx);  // 000A66BC push ebx
    Push(c, c.esi);  // 000A66BD push esi
    Push(c, c.edi);  // 000A66BE push edi
    c.esi = c.ecx;  // 000A66BF mov esi, ecx
    c.eax = R32(c.esi + 0x80u);  // 000A66C1 mov eax, [esi+0x80]
    c.ecx = R32(c.eax + 0x10u);  // 000A66C7 mov ecx, [eax+0x10]
    Push(c, 0x3u);  // 000A66CA push 0x03
    Push(c, 0x2u);  // 000A66CC push 0x02
    Push(c, c.ecx);  // 000A66CE push ecx
    c.ebx = 0u;  // 000A66CF xor ebx, ebx
    Push(c, c.ebx);  // 000A66D1 push ebx
    W32(c.esp + 0x24u, c.esi);  // 000A66D2 mov [esp+0x24], esi
    CallAt(c, 0x0006A760, 0x000A66DB);  // 000A66D6 call 0x0006A760
    c.ecx = R32(0x3F8320u);  // 000A66DB mov ecx, [0x003F8320]
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 000A66E1 mov al, byte ptr [0x00902F64]
    c.edi = 0x1u;  // 000A66E6 mov edi, 0x01
    c.ecx = c.ecx | c.edi;  // 000A66EB or ecx, edi
    c.esp = c.esp + 0x10u;  // 000A66ED add esp, 0x10
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(0x3F5C68u, c.edi);  // 000A66F2 mov [0x003F5C68], edi
    W32(0x3F8320u, c.ecx);  // 000A66F8 mov [0x003F8320], ecx
    W32(0x3F5C6Cu, c.edi);  // 000A66FE mov [0x003F5C6C], edi
    if (ua != ub) {  // 000A6704 jz 0x000A6719
        c.edx = c.edi;  // 000A6706 mov edx, edi
        c.ecx = 0x40304u;  // 000A6708 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x000A6712);  // 000A670D call 0x003E89F0
        W8(0x902F64u, uint8_t(0x1u));  // 000A6712 mov byte ptr [0x00902F64], 0x01
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 000A6720 jz 0x000A6735
        c.edx = c.edi;  // 000A6722 mov edx, edi
        c.ecx = 0x40300u;  // 000A6724 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x000A672E);  // 000A6729 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 000A672E mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 000A6735 mov eax, [0x00902F5C]
    c.edi = 0x204u;  // 000A673A mov edi, 0x204
    if (c.eax != c.edi) {  // 000A6741 jz 0x000A6755
        c.edx = c.edi;  // 000A6743 mov edx, edi
        c.ecx = 0x4033Cu;  // 000A6745 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x000A674F);  // 000A674A call 0x003E89F0
        W32(0x902F5Cu, c.edi);  // 000A674F mov [0x00902F5C], edi
    }
    if (R32(0x902F60u) != c.ebx) {  // 000A675B jz 0x000A676F
        c.edx = 0u;  // 000A675D xor edx, edx
        c.ecx = 0x40340u;  // 000A675F mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x000A6769);  // 000A6764 call 0x003E89F0
        W32(0x902F60u, c.ebx);  // 000A6769 mov [0x00902F60], ebx
    }
    if (R32(0x902FACu) != c.ebx) {  // 000A6775 jz 0x000A6783
        Push(c, c.ebx);  // 000A6777 push ebx
        CallAt(c, 0x003E80F0, 0x000A677D);  // 000A6778 call 0x003E80F0
        W32(0x902FACu, c.ebx);  // 000A677D mov [0x00902FAC], ebx
    }
    c.eax = R32(0x902F78u);  // 000A6783 mov eax, [0x00902F78]
    c.edi = 0x8006u;  // 000A6788 mov edi, 0x8006
    if (c.eax != c.edi) {  // 000A678F jz 0x000A67A3
        c.edx = c.edi;  // 000A6791 mov edx, edi
        c.ecx = 0x40350u;  // 000A6793 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x000A679D);  // 000A6798 call 0x003E89F0
        W32(0x902F78u, c.edi);  // 000A679D mov [0x00902F78], edi
    }
    c.eax = R32(0x902F68u);  // 000A67A3 mov eax, [0x00902F68]
    c.edi = 0x302u;  // 000A67A8 mov edi, 0x302
    if (c.eax != c.edi) {  // 000A67AF jz 0x000A67C3
        c.edx = c.edi;  // 000A67B1 mov edx, edi
        c.ecx = 0x40344u;  // 000A67B3 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x000A67BD);  // 000A67B8 call 0x003E89F0
        W32(0x902F68u, c.edi);  // 000A67BD mov [0x00902F68], edi
    }
    c.eax = R32(0x902F6Cu);  // 000A67C3 mov eax, [0x00902F6C]
    c.edi = 0x303u;  // 000A67C8 mov edi, 0x303
    if (c.eax != c.edi) {  // 000A67CF jz 0x000A67E3
        c.edx = c.edi;  // 000A67D1 mov edx, edi
        c.ecx = 0x40348u;  // 000A67D3 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x000A67DD);  // 000A67D8 call 0x003E89F0
        W32(0x902F6Cu, c.edi);  // 000A67DD mov [0x00902F6C], edi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000A67E3 or eax, 0xFFFFFFFF
    Push(c, 0x909F7Cu);  // 000A67E6 push 0x909F7C
    W32(0x902FF0u, 0x9u);  // 000A67EB mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 000A67F5 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 000A67FA mov [0x00902FF8], eax
    CallAt(c, 0x000760C0, 0x000A6804);  // 000A67FF call 0x000760C0
    Push(c, 0x909F84u);  // 000A6804 push 0x909F84
    CallAt(c, 0x000760A0, 0x000A680E);  // 000A6809 call 0x000760A0
    SetLow8(c.eax, uint32_t(R8(0x902F93u)));  // 000A680E mov al, byte ptr [0x00902F93]
    c.esp = c.esp + 0x8u;  // 000A6813 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 000A6818 jz 0x000A6831
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 000A681A or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.ebx);  // 000A6824 mov [0x003F8498], ebx
        W8(0x902F93u, uint8_t(0x0u));  // 000A682A mov byte ptr [0x00902F93], 0x00
    }
    c.eax = R32(c.esi + 0x80u);  // 000A6831 mov eax, [esi+0x80]
    c.ecx = R32(c.eax + 0xCu);  // 000A6837 mov ecx, [eax+0x0C]
    SetLow8(c.edx, uint32_t(R8(0x902F7Cu)));  // 000A683A mov dl, byte ptr [0x00902F7C]
    c.eax = R32(c.esi + 0x70u);  // 000A6840 mov eax, [esi+0x70]
    W32(c.esp + 0x1Cu, c.ecx);  // 000A6843 mov [esp+0x1C], ecx
    c.ecx = R32(c.esi + 0x74u);  // 000A6847 mov ecx, [esi+0x74]
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 000A684C mov byte ptr [esp+0x0F], dl
    if (ua == ub) goto loc_000A6E0B;  // 000A6850 jz 0x000A6E0B
    W32(c.esp + 0x10u, c.ecx);  // 000A6856 mov [esp+0x10], ecx
    goto loc_000A6864;  // 000A685A jmp 0x000A6864
loc_000A685C:
    c.esi = R32(c.esp + 0x14u);  // 000A685C mov esi, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 000A6860 mov eax, [esp+0x18]
loc_000A6864:
    c.ecx = R32(c.esi + 0x78u);  // 000A6864 mov ecx, [esi+0x78]
    c.ebx = c.eax;  // 000A6867 mov ebx, eax
    c.xmm[0] = M128(c.ebx);  // 000A6869 movups xmm0, [ebx]
    c.eax = c.eax + c.ecx;  // 000A686C add eax, ecx
    c.edx = c.esp + 0x180u;  // 000A686E lea edx, [esp+0x180]
    W32(c.esp + 0x18u, c.eax);  // 000A6875 mov [esp+0x18], eax
    Push(c, c.edx);  // 000A6879 push edx
    c.eax = c.ebx + 0x10u;  // 000A687A lea eax, [ebx+0x10]
    Push(c, c.eax);  // 000A687D push eax
    c.ecx = c.esp + 0x198u;  // 000A687E lea ecx, [esp+0x198]
    Push(c, c.ecx);  // 000A6885 push ecx
    M128(c.esp + 0x18Cu) = c.xmm[0];  // 000A6886 movaps [esp+0x18C], xmm0
    CallAt(c, 0x0009FA80, 0x000A6893);  // 000A688E call 0x0009FA80
    c.eax = c.esi + 0x10u;  // 000A6893 lea eax, [esi+0x10]
    Push(c, c.eax);  // 000A6896 push eax
    c.edx = c.esp + 0x1A0u;  // 000A6897 lea edx, [esp+0x1A0]
    Push(c, c.edx);  // 000A689E push edx
    c.eax = c.edx;  // 000A689F mov eax, edx
    Push(c, c.eax);  // 000A68A1 push eax
    CallAt(c, 0x00095FD0, 0x000A68A7);  // 000A68A2 call 0x00095FD0
    c.eax = R32(0x90259Cu);  // 000A68A7 mov eax, [0x0090259C]
    c.esp = c.esp + 0x18u;  // 000A68AC add esp, 0x18
    c.eax = c.eax + 0x190u;  // 000A68AF add eax, 0x190
    c.ecx = 0x10u;  // 000A68B4 mov ecx, 0x10
    c.esi = c.esp + 0x190u;  // 000A68B9 lea esi, [esp+0x190]
    c.edi = c.esp + 0x1D0u;  // 000A68C0 lea edi, [esp+0x1D0]
    x86_rep_movs(c, kernel::g_base, 4);  // 000A68C7 rep movsd
    c.ecx = c.eax;  // 000A68C9 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A68CB mov edx, [ecx]
    W32(c.esp + 0x120u, c.edx);  // 000A68CD mov [esp+0x120], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A68D4 mov edx, [ecx+0x04]
    W32(c.esp + 0x124u, c.edx);  // 000A68D7 mov [esp+0x124], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A68DE mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A68E1 mov ecx, [ecx+0x0C]
    c.xmm[0] = M128(c.esp + 0x1D0u);  // 000A68E4 movaps xmm0, [esp+0x1D0]
    W32(c.esp + 0x128u, c.edx);  // 000A68EC mov [esp+0x128], edx
    W32(c.esp + 0x12Cu, c.ecx);  // 000A68F3 mov [esp+0x12C], ecx
    c.ecx = c.eax + 0x10u;  // 000A68FA lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 000A68FD mov edx, ecx
    c.esi = R32(c.edx);  // 000A68FF mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 000A6901 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 000A6905 mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 000A6908 mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 000A690C mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A690F mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.esi);  // 000A6912 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.edx);  // 000A6916 mov [esp+0x4C], edx
    c.xmm[3] = M128(c.esp + 0x40u);  // 000A691A movaps xmm3, [esp+0x40]
    c.edx = c.eax + 0x20u;  // 000A691F lea edx, [eax+0x20]
    c.esi = c.edx;  // 000A6922 mov esi, edx
    c.edi = R32(c.esi);  // 000A6924 mov edi, [esi]
    W32(c.esp + 0xC0u, c.edi);  // 000A6926 mov [esp+0xC0], edi
    c.edi = R32(c.esi + 0x4u);  // 000A692D mov edi, [esi+0x04]
    W32(c.esp + 0xC4u, c.edi);  // 000A6930 mov [esp+0xC4], edi
    c.edi = R32(c.esi + 0x8u);  // 000A6937 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A693A mov esi, [esi+0x0C]
    W32(c.esp + 0xCCu, c.esi);  // 000A693D mov [esp+0xCC], esi
    W32(c.esp + 0xC8u, c.edi);  // 000A6944 mov [esp+0xC8], edi
    c.xmm[2] = M128(c.esp + 0xC0u);  // 000A694B movaps xmm2, [esp+0xC0]
    c.xmm[1] = c.xmm[0];  // 000A6953 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000A6956 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 000A695A mulps xmm2, xmm1
    c.esi = c.eax;  // 000A695D mov esi, eax
    c.edi = R32(c.esi);  // 000A695F mov edi, [esi]
    c.xmm[1] = c.xmm[0];  // 000A6961 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 000A6964 shufps xmm1, xmm0, 0x55
    W32(c.esp + 0x80u, c.edi);  // 000A6968 mov [esp+0x80], edi
    c.edi = R32(c.esi + 0x4u);  // 000A696F mov edi, [esi+0x04]
    MulPs(c.xmm[3], c.xmm[1]);  // 000A6972 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000A6975 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000A6978 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x120u);  // 000A697C movaps xmm0, [esp+0x120]
    W32(c.esp + 0x84u, c.edi);  // 000A6984 mov [esp+0x84], edi
    c.edi = R32(c.esi + 0x8u);  // 000A698B mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A698E mov esi, [esi+0x0C]
    MulPs(c.xmm[0], c.xmm[1]);  // 000A6991 mulps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[3]);  // 000A6994 addps xmm0, xmm3
    W32(c.esp + 0x8Cu, c.esi);  // 000A6997 mov [esp+0x8C], esi
    AddPs(c.xmm[0], c.xmm[2]);  // 000A699E addps xmm0, xmm2
    W32(c.esp + 0x88u, c.edi);  // 000A69A1 mov [esp+0x88], edi
    c.esi = c.ecx;  // 000A69A8 mov esi, ecx
    c.edi = R32(c.esi);  // 000A69AA mov edi, [esi]
    W32(c.esp + 0x130u, c.edi);  // 000A69AC mov [esp+0x130], edi
    c.edi = R32(c.esi + 0x4u);  // 000A69B3 mov edi, [esi+0x04]
    W32(c.esp + 0x134u, c.edi);  // 000A69B6 mov [esp+0x134], edi
    c.edi = R32(c.esi + 0x8u);  // 000A69BD mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A69C0 mov esi, [esi+0x0C]
    W32(c.esp + 0x13Cu, c.esi);  // 000A69C3 mov [esp+0x13C], esi
    W32(c.esp + 0x138u, c.edi);  // 000A69CA mov [esp+0x138], edi
    c.xmm[1] = M128(c.esp + 0x1E0u);  // 000A69D1 movaps xmm1, [esp+0x1E0]
    c.esi = c.edx;  // 000A69D9 mov esi, edx
    c.edi = R32(c.esi);  // 000A69DB mov edi, [esi]
    W32(c.esp + 0x60u, c.edi);  // 000A69DD mov [esp+0x60], edi
    c.edi = R32(c.esi + 0x4u);  // 000A69E1 mov edi, [esi+0x04]
    W32(c.esp + 0x64u, c.edi);  // 000A69E4 mov [esp+0x64], edi
    c.edi = R32(c.esi + 0x8u);  // 000A69E8 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A69EB mov esi, [esi+0x0C]
    W32(c.esp + 0x6Cu, c.esi);  // 000A69EE mov [esp+0x6C], esi
    W32(c.esp + 0x68u, c.edi);  // 000A69F2 mov [esp+0x68], edi
    c.xmm[3] = M128(c.esp + 0x60u);  // 000A69F6 movaps xmm3, [esp+0x60]
    c.xmm[4] = M128(c.esp + 0x130u);  // 000A69FB movaps xmm4, [esp+0x130]
    c.esi = c.eax;  // 000A6A03 mov esi, eax
    c.edi = R32(c.esi);  // 000A6A05 mov edi, [esi]
    W32(c.esp + 0xF0u, c.edi);  // 000A6A07 mov [esp+0xF0], edi
    c.edi = R32(c.esi + 0x4u);  // 000A6A0E mov edi, [esi+0x04]
    W32(c.esp + 0xF4u, c.edi);  // 000A6A11 mov [esp+0xF4], edi
    c.edi = R32(c.esi + 0x8u);  // 000A6A18 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A6A1B mov esi, [esi+0x0C]
    W32(c.esp + 0xFCu, c.esi);  // 000A6A1E mov [esp+0xFC], esi
    W32(c.esp + 0xF8u, c.edi);  // 000A6A25 mov [esp+0xF8], edi
    c.esi = c.ecx;  // 000A6A2C mov esi, ecx
    c.edi = R32(c.esi);  // 000A6A2E mov edi, [esi]
    W32(c.esp + 0xA0u, c.edi);  // 000A6A30 mov [esp+0xA0], edi
    c.edi = R32(c.esi + 0x4u);  // 000A6A37 mov edi, [esi+0x04]
    W32(c.esp + 0xA4u, c.edi);  // 000A6A3A mov [esp+0xA4], edi
    c.edi = R32(c.esi + 0x8u);  // 000A6A41 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A6A44 mov esi, [esi+0x0C]
    c.xmm[2] = c.xmm[1];  // 000A6A47 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000A6A4A shufps xmm2, xmm1, 0xAA
    MulPs(c.xmm[3], c.xmm[2]);  // 000A6A4E mulps xmm3, xmm2
    W32(c.esp + 0xACu, c.esi);  // 000A6A51 mov [esp+0xAC], esi
    c.xmm[2] = c.xmm[3];  // 000A6A58 movaps xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 000A6A5B movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000A6A5E shufps xmm3, xmm1, 0x55
    W32(c.esp + 0xA8u, c.edi);  // 000A6A62 mov [esp+0xA8], edi
    c.xmm[5] = M128(c.esp + 0xA0u);  // 000A6A69 movaps xmm5, [esp+0xA0]
    MulPs(c.xmm[4], c.xmm[3]);  // 000A6A71 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 000A6A74 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 000A6A77 shufps xmm3, xmm1, 0x00
    c.xmm[1] = M128(c.esp + 0x80u);  // 000A6A7B movaps xmm1, [esp+0x80]
    c.esi = c.edx;  // 000A6A83 mov esi, edx
    c.edi = R32(c.esi);  // 000A6A85 mov edi, [esi]
    W32(c.esp + 0x110u, c.edi);  // 000A6A87 mov [esp+0x110], edi
    c.edi = R32(c.esi + 0x4u);  // 000A6A8E mov edi, [esi+0x04]
    MulPs(c.xmm[1], c.xmm[3]);  // 000A6A91 mulps xmm1, xmm3
    c.xmm[3] = c.xmm[1];  // 000A6A94 movaps xmm3, xmm1
    c.xmm[1] = M128(c.esp + 0x1F0u);  // 000A6A97 movaps xmm1, [esp+0x1F0]
    W32(c.esp + 0x114u, c.edi);  // 000A6A9F mov [esp+0x114], edi
    c.edi = R32(c.esi + 0x8u);  // 000A6AA6 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A6AA9 mov esi, [esi+0x0C]
    AddPs(c.xmm[3], c.xmm[4]);  // 000A6AAC addps xmm3, xmm4
    AddPs(c.xmm[3], c.xmm[2]);  // 000A6AAF addps xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 000A6AB2 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000A6AB5 shufps xmm2, xmm1, 0xAA
    W32(c.esp + 0x11Cu, c.esi);  // 000A6AB9 mov [esp+0x11C], esi
    W32(c.esp + 0x118u, c.edi);  // 000A6AC0 mov [esp+0x118], edi
    c.xmm[4] = M128(c.esp + 0x110u);  // 000A6AC7 movaps xmm4, [esp+0x110]
    MulPs(c.xmm[4], c.xmm[2]);  // 000A6ACF mulps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 000A6AD2 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x55u);  // 000A6AD5 shufps xmm2, xmm1, 0x55
    MulPs(c.xmm[5], c.xmm[2]);  // 000A6AD9 mulps xmm5, xmm2
    c.xmm[2] = c.xmm[1];  // 000A6ADC movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 000A6ADF shufps xmm2, xmm1, 0x00
    c.xmm[1] = M128(c.esp + 0xF0u);  // 000A6AE3 movaps xmm1, [esp+0xF0]
    c.esi = c.eax;  // 000A6AEB mov esi, eax
    c.edi = R32(c.esi);  // 000A6AED mov edi, [esi]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A6AEF mulps xmm1, xmm2
    W32(c.esp + 0xE0u, c.edi);  // 000A6AF2 mov [esp+0xE0], edi
    c.edi = R32(c.esi + 0x4u);  // 000A6AF9 mov edi, [esi+0x04]
    AddPs(c.xmm[1], c.xmm[5]);  // 000A6AFC addps xmm1, xmm5
    AddPs(c.xmm[1], c.xmm[4]);  // 000A6AFF addps xmm1, xmm4
    W32(c.esp + 0xE4u, c.edi);  // 000A6B02 mov [esp+0xE4], edi
    c.edi = R32(c.esi + 0x8u);  // 000A6B09 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000A6B0C mov esi, [esi+0x0C]
    c.xmm[2] = M128(c.esp + 0x200u);  // 000A6B0F movaps xmm2, [esp+0x200]
    W32(c.esp + 0xECu, c.esi);  // 000A6B17 mov [esp+0xEC], esi
    c.esi = R32(c.ecx);  // 000A6B1E mov esi, [ecx]
    W32(c.esp + 0x100u, c.esi);  // 000A6B20 mov [esp+0x100], esi
    c.esi = R32(c.ecx + 0x4u);  // 000A6B27 mov esi, [ecx+0x04]
    W32(c.esp + 0x104u, c.esi);  // 000A6B2A mov [esp+0x104], esi
    c.esi = R32(c.ecx + 0x8u);  // 000A6B31 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A6B34 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10Cu, c.ecx);  // 000A6B37 mov [esp+0x10C], ecx
    c.ecx = R32(c.edx);  // 000A6B3E mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 000A6B40 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A6B44 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 000A6B47 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A6B4B mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A6B4E mov edx, [edx+0x0C]
    c.eax = c.eax + 0x30u;  // 000A6B51 add eax, 0x30
    c.xmm[4] = c.xmm[2];  // 000A6B54 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 000A6B57 shufps xmm4, xmm2, 0xAA
    W32(c.esp + 0x28u, c.ecx);  // 000A6B5B mov [esp+0x28], ecx
    c.ecx = R32(c.eax);  // 000A6B5F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 000A6B61 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 000A6B65 mov edx, [eax+0x04]
    c.xmm[5] = M128(c.esp + 0x20u);  // 000A6B68 movaps xmm5, [esp+0x20]
    MulPs(c.xmm[5], c.xmm[4]);  // 000A6B6D mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 000A6B70 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 000A6B73 shufps xmm4, xmm2, 0x55
    W32(c.esp + 0x30u, c.ecx);  // 000A6B77 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A6B7B mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000A6B7E mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000A6B82 mov edx, [eax+0x0C]
    W32(c.esp + 0x108u, c.esi);  // 000A6B85 mov [esp+0x108], esi
    c.xmm[6] = M128(c.esp + 0x100u);  // 000A6B8C movaps xmm6, [esp+0x100]
    MulPs(c.xmm[6], c.xmm[4]);  // 000A6B94 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[2];  // 000A6B97 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0x00u);  // 000A6B9A shufps xmm4, xmm2, 0x00
    W32(c.esp + 0x38u, c.ecx);  // 000A6B9E mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000A6BA2 mov [esp+0x3C], edx
    W32(c.esp + 0xE8u, c.edi);  // 000A6BA6 mov [esp+0xE8], edi
    c.xmm[2] = M128(c.esp + 0xE0u);  // 000A6BAD movaps xmm2, [esp+0xE0]
    MulPs(c.xmm[2], c.xmm[4]);  // 000A6BB5 mulps xmm2, xmm4
    c.xmm[4] = M128(c.esp + 0x30u);  // 000A6BB8 movaps xmm4, [esp+0x30]
    AddPs(c.xmm[4], c.xmm[2]);  // 000A6BBD addps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 000A6BC0 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[3], 0x44u);  // 000A6BC3 shufps xmm2, xmm3, 0x44
    ShufPs(c.xmm[0], c.xmm[3], 0xEEu);  // 000A6BC7 shufps xmm0, xmm3, 0xEE
    AddPs(c.xmm[4], c.xmm[6]);  // 000A6BCB addps xmm4, xmm6
    AddPs(c.xmm[4], c.xmm[5]);  // 000A6BCE addps xmm4, xmm5
    c.xmm[3] = c.xmm[2];  // 000A6BD1 movaps xmm3, xmm2
    c.xmm[5] = c.xmm[1];  // 000A6BD4 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[4], 0x44u);  // 000A6BD7 shufps xmm5, xmm4, 0x44
    ShufPs(c.xmm[3], c.xmm[5], 0x88u);  // 000A6BDB shufps xmm3, xmm5, 0x88
    M128(c.esp + 0x50u) = c.xmm[3];  // 000A6BDF movaps [esp+0x50], xmm3
    c.eax = R32(c.esp + 0x50u);  // 000A6BE4 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 000A6BE8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 000A6BEC mov edx, [esp+0x58]
    ShufPs(c.xmm[2], c.xmm[5], 0xDDu);  // 000A6BF0 shufps xmm2, xmm5, 0xDD
    M128(c.esp + 0x70u) = c.xmm[2];  // 000A6BF4 movaps [esp+0x70], xmm2
    W32(c.esp + 0x140u, c.eax);  // 000A6BF9 mov [esp+0x140], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000A6C00 mov eax, [esp+0x5C]
    W32(c.esp + 0x144u, c.ecx);  // 000A6C04 mov [esp+0x144], ecx
    c.ecx = R32(c.esp + 0x70u);  // 000A6C0B mov ecx, [esp+0x70]
    W32(c.esp + 0x148u, c.edx);  // 000A6C0F mov [esp+0x148], edx
    c.edx = R32(c.esp + 0x74u);  // 000A6C16 mov edx, [esp+0x74]
    ShufPs(c.xmm[1], c.xmm[4], 0xEEu);  // 000A6C1A shufps xmm1, xmm4, 0xEE
    c.xmm[2] = c.xmm[0];  // 000A6C1E movaps xmm2, xmm0
    W32(c.esp + 0x14Cu, c.eax);  // 000A6C21 mov [esp+0x14C], eax
    c.eax = R32(c.esp + 0x78u);  // 000A6C28 mov eax, [esp+0x78]
    ShufPs(c.xmm[2], c.xmm[1], 0x88u);  // 000A6C2C shufps xmm2, xmm1, 0x88
    M128(c.esp + 0x90u) = c.xmm[2];  // 000A6C30 movaps [esp+0x90], xmm2
    W32(c.esp + 0x150u, c.ecx);  // 000A6C38 mov [esp+0x150], ecx
    c.ecx = R32(c.esp + 0x7Cu);  // 000A6C3F mov ecx, [esp+0x7C]
    W32(c.esp + 0x154u, c.edx);  // 000A6C43 mov [esp+0x154], edx
    c.edx = R32(c.esp + 0x90u);  // 000A6C4A mov edx, [esp+0x90]
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000A6C51 shufps xmm0, xmm1, 0xDD
    W32(c.esp + 0x158u, c.eax);  // 000A6C55 mov [esp+0x158], eax
    c.eax = R32(c.esp + 0x94u);  // 000A6C5C mov eax, [esp+0x94]
    M128(c.esp + 0xB0u) = c.xmm[0];  // 000A6C63 movaps [esp+0xB0], xmm0
    W32(c.esp + 0x15Cu, c.ecx);  // 000A6C6B mov [esp+0x15C], ecx
    W32(c.esp + 0x160u, c.edx);  // 000A6C72 mov [esp+0x160], edx
    c.ecx = R32(c.esp + 0x98u);  // 000A6C79 mov ecx, [esp+0x98]
    c.edx = R32(c.esp + 0x9Cu);  // 000A6C80 mov edx, [esp+0x9C]
    LoadSS(c, 1, R32(0x83EC44u));  // 000A6C87 movss xmm1, dword ptr [0x0083EC44]
    W32(c.esp + 0x164u, c.eax);  // 000A6C8F mov [esp+0x164], eax
    c.eax = R32(c.esp + 0xB0u);  // 000A6C96 mov eax, [esp+0xB0]
    W32(c.esp + 0x168u, c.ecx);  // 000A6C9D mov [esp+0x168], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 000A6CA4 mov ecx, [esp+0xB4]
    W32(c.esp + 0x170u, c.eax);  // 000A6CAB mov [esp+0x170], eax
    c.eax = R32(c.esp + 0xBCu);  // 000A6CB2 mov eax, [esp+0xBC]
    W32(c.esp + 0x16Cu, c.edx);  // 000A6CB9 mov [esp+0x16C], edx
    c.edx = R32(c.esp + 0xB8u);  // 000A6CC0 mov edx, [esp+0xB8]
    W32(c.esp + 0x174u, c.ecx);  // 000A6CC7 mov [esp+0x174], ecx
    W32(c.esp + 0x17Cu, c.eax);  // 000A6CCE mov [esp+0x17C], eax
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 000A6CD5 mov al, byte ptr [0x00902F7C]
    c.ecx = 0x10u;  // 000A6CDA mov ecx, 0x10
    c.esi = c.esp + 0x140u;  // 000A6CDF lea esi, [esp+0x140]
    c.edi = c.esp + 0x210u;  // 000A6CE6 lea edi, [esp+0x210]
    W32(c.esp + 0x178u, c.edx);  // 000A6CED mov [esp+0x178], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 000A6CF4 rep movsd
    LoadSS(c, 0, R32(c.ebx + 0xCu));  // 000A6CF6 movss xmm0, dword ptr [ebx+0x0C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x2DCu, c.xmm[0].u[0]);  // 000A6CFE movss [esp+0x2DC], xmm0
    if (fa > fb) {  // 000A6D07 jbe 0x000A6D22
        if ((c.eax & 0xFF) == 0) goto loc_000A6D3C;  // 000A6D0B jz 0x000A6D3C
        c.edx = 0u;  // 000A6D0D xor edx, edx
        c.ecx = 0x4035Cu;  // 000A6D0F mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000A6D19);  // 000A6D14 call 0x003E89F0
        W8(0x902F7Cu, uint8_t(0x0u));  // 000A6D19 mov byte ptr [0x00902F7C], 0x00
        goto loc_000A6D3C;  // 000A6D20 jmp 0x000A6D3C
    }
    if ((c.eax & 0xFF) == 0x1u) goto loc_000A6D3C;  // 000A6D24 jz 0x000A6D3C
    c.edx = 0x1u;  // 000A6D26 mov edx, 0x01
    c.ecx = 0x4035Cu;  // 000A6D2B mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000A6D35);  // 000A6D30 call 0x003E89F0
    W8(0x902F7Cu, uint8_t(0x1u));  // 000A6D35 mov byte ptr [0x00902F7C], 0x01
loc_000A6D3C:
    LoadSS(c, 0, R32(c.ebx));  // 000A6D3C movss xmm0, dword ptr [ebx]
    c.edx = R32(c.esp + 0x14u);  // 000A6D40 mov edx, [esp+0x14]
    c.eax = R32(c.edx + 0x84u);  // 000A6D44 mov eax, [edx+0x84]
    c.esi = R32(c.esp + 0x1Cu);  // 000A6D4A mov esi, [esp+0x1C]
    c.ecx = c.esp + 0xD0u;  // 000A6D4E lea ecx, [esp+0xD0]
    Push(c, c.ecx);  // 000A6D55 push ecx
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 000A6D56 movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 000A6D5F movss xmm0, dword ptr [ebx+0x04]
    Push(c, c.eax);  // 000A6D64 push eax
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 000A6D65 movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 000A6D6E movss xmm0, dword ptr [ebx+0x08]
    c.ecx = c.esp + 0x198u;  // 000A6D73 lea ecx, [esp+0x198]
    Push(c, c.ecx);  // 000A6D7A push ecx
    c.edx = c.esp + 0x2ECu;  // 000A6D7B lea edx, [esp+0x2EC]
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 000A6D82 movss [esp+0xE4], xmm0
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 000A6D8B movss xmm0, dword ptr [esi+0x30]
    Push(c, c.edx);  // 000A6D90 push edx
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 000A6D91 movss [esp+0xEC], xmm0
    CallAt(c, 0x0009FF50, 0x000A6D9F);  // 000A6D9A call 0x0009FF50
    c.esp = c.esp + 0x8u;  // 000A6D9F add esp, 0x08
    Push(c, c.eax);  // 000A6DA2 push eax
    c.eax = c.esp + 0x29Cu;  // 000A6DA3 lea eax, [esp+0x29C]
    Push(c, c.eax);  // 000A6DAA push eax
    c.ecx = c.esp + 0x260u;  // 000A6DAB lea ecx, [esp+0x260]
    Push(c, c.ecx);  // 000A6DB2 push ecx
    CallAt(c, 0x0009DC30, 0x000A6DB8);  // 000A6DB3 call 0x0009DC30
    c.esp = c.esp + 0x14u;  // 000A6DB8 add esp, 0x14
    Push(c, 0x34u);  // 000A6DBB push 0x34
    c.edx = c.esp + 0x214u;  // 000A6DBD lea edx, [esp+0x214]
    c.ecx = 0x6u;  // 000A6DC4 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x000A6DCE);  // 000A6DC9 call 0x003E7490
    c.edx = R32(c.esi + 0xCu);  // 000A6DCE mov edx, [esi+0x0C]
    c.eax = R32(c.edx + 0x4u);  // 000A6DD1 mov eax, [edx+0x04]
    Push(c, c.eax);  // 000A6DD4 push eax
    CallAt(c, 0x00078890, 0x000A6DDA);  // 000A6DD5 call 0x00078890
    c.eax = R32(c.esp + 0x14u);  // 000A6DDA mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 000A6DDE add esp, 0x04
    c.eax = c.eax - 1u;  // 000A6DE1 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 000A6DE2 mov [esp+0x10], eax
    if (ua != 0) goto loc_000A685C;  // 000A6DE6 jnz 0x000A685C
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 000A6DEC mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000A6E0B;  // 000A6DF6 jz 0x000A6E0B
    c.edx = (c.ebx & 0xFF);  // 000A6DF8 movzx edx, bl
    c.ecx = 0x4035Cu;  // 000A6DFB mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000A6E05);  // 000A6E00 call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000A6E05 mov byte ptr [0x00902F7C], bl
loc_000A6E0B:
    c.edi = Pop(c);  // 000A6E0B pop edi
    c.esi = Pop(c);  // 000A6E0C pop esi
    c.ebx = Pop(c);  // 000A6E0D pop ebx
    c.esp = c.ebp;  // 000A6E0E mov esp, ebp
    c.ebp = Pop(c);  // 000A6E10 pop ebp
    return Ret(c);  // 000A6E11 ret
}

// FxOp53_DrawQuads (000A7930): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written
void FxOp53_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A7930 push ebp
    c.ebp = c.esp;  // 000A7931 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A7933 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1C4u;  // 000A7936 sub esp, 0x1C4
    Push(c, c.ebx);  // 000A793C push ebx
    Push(c, c.esi);  // 000A793D push esi
    Push(c, c.edi);  // 000A793E push edi
    c.edi = c.ecx;  // 000A793F mov edi, ecx
    c.eax = R32(c.edi);  // 000A7941 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000A7943 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000A7949 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000A794C mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000A794F shr eax, 0x03
    Push(c, 0x0u);  // 000A7952 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000A7954 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000A7959 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000A795A mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000A795D push edx
    Push(c, c.eax);  // 000A795E push eax
    W32(c.esp + 0x70u, c.edi);  // 000A795F mov [esp+0x70], edi
    CallAt(c, 0x0009D5B0, 0x000A7968);  // 000A7963 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000A7968 mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000A796D add eax, 0x190
    c.ecx = c.eax;  // 000A7972 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A7974 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000A7976 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A797A mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000A797D mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A7981 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A7984 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A7987 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000A798B mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 000A798F lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000A7992 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000A7994 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A7998 mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x20u);  // 000A799B movaps xmm2, [esp+0x20]
    W32(c.esp + 0x34u, c.ecx);  // 000A79A0 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A79A4 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A79A7 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000A79AA mov [esp+0x38], ecx
    c.ecx = c.eax + 0x20u;  // 000A79AE lea ecx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.edx);  // 000A79B1 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 000A79B5 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x30u);  // 000A79B7 movaps xmm4, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000A79BC mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A79C0 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000A79C3 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A79C7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A79CA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000A79CD mov [esp+0x48], edx
    c.esp = c.esp + 0x10u;  // 000A79D1 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000A79D4 add eax, 0x30
    c.edx = R32(c.eax);  // 000A79D7 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 000A79D9 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A79DD mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x30u);  // 000A79E0 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000A79E5 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000A79E9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A79EC mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 000A79EF mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000A79F3 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000A79F7 mov [esp+0x4C], eax
    c.xmm[5] = M128(c.esp + 0x40u);  // 000A79FB movaps xmm5, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000A7A00 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000A7A03 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000A7A07 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000A7A0B movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000A7A0E movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000A7A11 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000A7A15 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000A7A19 shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x30u) = c.xmm[4];  // 000A7A1D movaps [esp+0x30], xmm4
    c.ecx = R32(c.esp + 0x30u);  // 000A7A22 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 000A7A26 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 000A7A2A mov eax, [esp+0x38]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000A7A2E movaps [esp+0x40], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000A7A33 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000A7A37 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000A7A3A shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000A7A3E shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A7A42 movaps [esp+0x20], xmm0
    M128(c.esp + 0x10u) = c.xmm[2];  // 000A7A47 movaps [esp+0x10], xmm2
    W32(c.esp + 0xD0u, c.ecx);  // 000A7A4C mov [esp+0xD0], ecx
    W32(c.esp + 0xD4u, c.edx);  // 000A7A53 mov [esp+0xD4], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 000A7A5A mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 000A7A5E mov edx, [esp+0x40]
    W32(c.esp + 0xDCu, c.ecx);  // 000A7A62 mov [esp+0xDC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000A7A69 mov ecx, [esp+0x48]
    W32(c.esp + 0xD8u, c.eax);  // 000A7A6D mov [esp+0xD8], eax
    c.eax = R32(c.esp + 0x44u);  // 000A7A74 mov eax, [esp+0x44]
    W32(c.esp + 0xE0u, c.edx);  // 000A7A78 mov [esp+0xE0], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000A7A7F mov edx, [esp+0x4C]
    W32(c.esp + 0xE8u, c.ecx);  // 000A7A83 mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000A7A8A mov ecx, [esp+0x24]
    W32(c.esp + 0xE4u, c.eax);  // 000A7A8E mov [esp+0xE4], eax
    c.eax = R32(c.esp + 0x20u);  // 000A7A95 mov eax, [esp+0x20]
    W32(c.esp + 0xECu, c.edx);  // 000A7A99 mov [esp+0xEC], edx
    c.edx = R32(c.esp + 0x28u);  // 000A7AA0 mov edx, [esp+0x28]
    W32(c.esp + 0xF4u, c.ecx);  // 000A7AA4 mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 000A7AAB mov ecx, [esp+0x10]
    W32(c.esp + 0xF0u, c.eax);  // 000A7AAF mov [esp+0xF0], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000A7AB6 mov eax, [esp+0x2C]
    W32(c.esp + 0xF8u, c.edx);  // 000A7ABA mov [esp+0xF8], edx
    c.edx = R32(c.esp + 0x14u);  // 000A7AC1 mov edx, [esp+0x14]
    W32(c.esp + 0x100u, c.ecx);  // 000A7AC5 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000A7ACC mov ecx, [esp+0x1C]
    W32(c.esp + 0xFCu, c.eax);  // 000A7AD0 mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x18u);  // 000A7AD7 mov eax, [esp+0x18]
    W32(c.esp + 0x104u, c.edx);  // 000A7ADB mov [esp+0x104], edx
    W32(c.esp + 0x10Cu, c.ecx);  // 000A7AE2 mov [esp+0x10C], ecx
    Push(c, 0x10u);  // 000A7AE9 push 0x10
    c.edx = c.esp + 0xD4u;  // 000A7AEB lea edx, [esp+0xD4]
    c.ecx = 0x6u;  // 000A7AF2 mov ecx, 0x06
    W32(c.esp + 0x10Cu, c.eax);  // 000A7AF7 mov [esp+0x10C], eax
    CallAt(c, 0x003E7490, 0x000A7B03);  // 000A7AFE call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000A7B03 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000A7B08 mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000A7B0E mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000A7B14 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000A7B1C jz 0x000A7B35
        c.edx = c.esi;  // 000A7B1E mov edx, esi
        c.ecx = 0x40358u;  // 000A7B20 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A7B2A);  // 000A7B25 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A7B2A mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000A7B2F mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000A7B35 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 000A7B3D mov byte ptr [esp+0x0F], cl
    if (ua != 0) {  // 000A7B41 jz 0x000A7B5B
        c.edx = 0u;  // 000A7B43 xor edx, edx
        c.ecx = 0x4035Cu;  // 000A7B45 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000A7B4F);  // 000A7B4A call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A7B4F mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000A7B54 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000A7B5B mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000A7B61 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000A7B67 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000A7B68 mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000A7B6E mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000A7B74 push ecx
    Push(c, c.edx);  // 000A7B75 push edx
    Push(c, c.eax);  // 000A7B76 push eax
    Push(c, 0xFFFFFFAAu);  // 000A7B77 push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000A7B7E);  // 000A7B79 call 0x0009DB30
    c.ecx = R32(c.edi);  // 000A7B7E mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000A7B80 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000A7B86 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000A7B89 mov eax, [eax+0x38]
    Push(c, c.edx);  // 000A7B8C push edx
    Push(c, c.eax);  // 000A7B8D push eax
    Push(c, 0xFFFFFFABu);  // 000A7B8E push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000A7B95);  // 000A7B90 call 0x0009DBB0
    Push(c, 0x90A00Cu);  // 000A7B95 push 0x90A00C
    CallAt(c, 0x000760C0, 0x000A7B9F);  // 000A7B9A call 0x000760C0
    Push(c, 0x90A014u);  // 000A7B9F push 0x90A014
    CallAt(c, 0x000760A0, 0x000A7BA9);  // 000A7BA4 call 0x000760A0
    c.eax = R32(c.edi);  // 000A7BA9 mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000A7BAB mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000A7BAE add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x68u, 0x0u);  // 000A7BB4 mov dword ptr [esp+0x68], 0x00
    if ((ua & ub) != 0) {  // 000A7BBC jz 0x000A7BE0
        c.ecx = c.esp + 0x150u;  // 000A7BBE lea ecx, [esp+0x150]
        Push(c, c.ecx);  // 000A7BC5 push ecx
        c.edx = c.esp + 0x164u;  // 000A7BC6 lea edx, [esp+0x164]
        Push(c, c.edx);  // 000A7BCD push edx
        c.eax = c.esp + 0x88u;  // 000A7BCE lea eax, [esp+0x88]
        Push(c, c.eax);  // 000A7BD5 push eax
        CallAt(c, 0x0009D900, 0x000A7BDB);  // 000A7BD6 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000A7BDB add esp, 0x0C
        goto loc_000A7C4C;  // 000A7BDE jmp 0x000A7C4C
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000A7BE3 jz 0x000A7C22
        c.ecx = R32(0x90259Cu);  // 000A7BE5 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000A7BEB add ecx, 0x250
        c.edx = R32(c.ecx);  // 000A7BF1 mov edx, [ecx]
        W32(c.esp + 0x80u, c.edx);  // 000A7BF3 mov [esp+0x80], edx
        c.eax = R32(c.ecx + 0x4u);  // 000A7BFA mov eax, [ecx+0x04]
        W32(c.esp + 0x84u, c.eax);  // 000A7BFD mov [esp+0x84], eax
        c.edx = R32(c.ecx + 0x8u);  // 000A7C04 mov edx, [ecx+0x08]
        W32(c.esp + 0x88u, c.edx);  // 000A7C07 mov [esp+0x88], edx
        c.eax = R32(c.ecx + 0xCu);  // 000A7C0E mov eax, [ecx+0x0C]
        W32(c.esp + 0x68u, 0x1u);  // 000A7C11 mov dword ptr [esp+0x68], 0x01
        W32(c.esp + 0x8Cu, c.eax);  // 000A7C19 mov [esp+0x8C], eax
        goto loc_000A7C4C;  // 000A7C20 jmp 0x000A7C4C
    }
    c.ecx = c.esp + 0x150u;  // 000A7C22 lea ecx, [esp+0x150]
    Push(c, c.ecx);  // 000A7C29 push ecx
    c.edx = c.esp + 0x164u;  // 000A7C2A lea edx, [esp+0x164]
    Push(c, c.edx);  // 000A7C31 push edx
    c.edx = R32(c.eax + 0x80u);  // 000A7C32 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x88u;  // 000A7C38 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 000A7C3F push ecx
    c.edx = c.edx + 0x10u;  // 000A7C40 add edx, 0x10
    Push(c, c.edx);  // 000A7C43 push edx
    CallAt(c, 0x0009DDB0, 0x000A7C49);  // 000A7C44 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000A7C49 add esp, 0x10
loc_000A7C4C:
    c.eax = R32(c.edi);  // 000A7C4C mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000A7C4E mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000A817F;  // 000A7C53 jz 0x000A817F
    Push(c, c.ebx);  // 000A7C59 push ebx
    CallAt(c, 0x0009D200, 0x000A7C5F);  // 000A7C5A call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000A7C5F add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000A7C64 mov [esp+0x64], eax
    if (ua == 0) goto loc_000A817F;  // 000A7C68 jz 0x000A817F
    c.ecx = R32(c.edi);  // 000A7C6E mov ecx, [edi]
    c.edx = R32(c.ecx + 0x78u);  // 000A7C70 mov edx, [ecx+0x78]
    c.ecx = R32(c.ecx + 0x70u);  // 000A7C73 mov ecx, [ecx+0x70]
    W32(c.esp + 0x7Cu, c.edx);  // 000A7C76 mov [esp+0x7C], edx
    c.esi = c.eax + 0x20u;  // 000A7C7A lea esi, [eax+0x20]
    W32(c.esp + 0x5Cu, c.ebx);  // 000A7C7D mov [esp+0x5C], ebx
    goto loc_000A7C90;  // 000A7C81 jmp 0x000A7C90
loc_000A7C83:
    c.ecx = R32(c.esp + 0x70u);  // 000A7C83 mov ecx, [esp+0x70]
    c.edi = R32(c.esp + 0x60u);  // 000A7C87 mov edi, [esp+0x60]
    goto loc_000A7C90;  // 000A7C8B jmp 0x000A7C90
loc_000A7C90:
    c.edx = R32(c.esp + 0x7Cu);  // 000A7C90 mov edx, [esp+0x7C]
    c.edi = R32(c.edi);  // 000A7C94 mov edi, [edi]
    c.ebx = c.ecx;  // 000A7C96 mov ebx, ecx
    c.xmm[0] = M128(c.ebx);  // 000A7C98 movups xmm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000A7C9B add ecx, edx
    c.eax = c.esp + 0x10u;  // 000A7C9D lea eax, [esp+0x10]
    Push(c, c.eax);  // 000A7CA1 push eax
    W32(c.esp + 0x74u, c.ecx);  // 000A7CA2 mov [esp+0x74], ecx
    c.edi = c.edi + 0x10u;  // 000A7CA6 add edi, 0x10
    c.ecx = c.esp + 0x1C4u;  // 000A7CA9 lea ecx, [esp+0x1C4]
    Push(c, c.edi);  // 000A7CB0 push edi
    Push(c, c.ecx);  // 000A7CB1 push ecx
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 000A7CB2 movaps [esp+0x1C], xmm0
    CallAt(c, 0x00097BA0, 0x000A7CBC);  // 000A7CB7 call 0x00097BA0
    LoadSS(c, 0, R32(c.ebx + 0x10u));  // 000A7CBC movss xmm0, dword ptr [ebx+0x10]
    c.edi = c.eax;  // 000A7CC1 mov edi, eax
    c.edx = c.eax;  // 000A7CC3 mov edx, eax
    c.eax = R32(c.edx);  // 000A7CC5 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000A7CC7 mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 000A7CCA mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x8u);  // 000A7CCE mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000A7CD1 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000A7CD5 mov eax, [esp+0x6C]
    c.eax = R32(c.eax);  // 000A7CD9 mov eax, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 000A7CDB mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000A7CDF mov ecx, [edx+0x0C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000A7CE2 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000A7CE8 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x1BCu;  // 000A7CF0 lea edx, [esp+0x1BC]
    Push(c, c.edx);  // 000A7CF7 push edx
    c.eax = c.eax + 0x60u;  // 000A7CF8 add eax, 0x60
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000A7CFB movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 000A7D01 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 000A7D07 movss [esp+0x40], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 000A7D0D movaps xmm0, [esp+0x40]
    Push(c, c.eax);  // 000A7D12 push eax
    W32(c.esp + 0x30u, c.ecx);  // 000A7D13 mov [esp+0x30], ecx
    M128(c.esp + 0x1C4u) = c.xmm[0];  // 000A7D17 movaps [esp+0x1C4], xmm0
    CallAt(c, 0x000A7670, 0x000A7D24);  // 000A7D1F call 0x000A7670
    c.ecx = c.eax;  // 000A7D24 mov ecx, eax
    c.eax = R32(c.esp + 0x7Cu);  // 000A7D26 mov eax, [esp+0x7C]
    c.esp = c.esp + 0x14u;  // 000A7D2A add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 000A7D2F mov [esp+0x74], ecx
    if (ua == 0) goto loc_000A7F29;  // 000A7D33 jz 0x000A7F29
    c.xmm[0] = M128(c.esp + 0x80u);  // 000A7D39 movaps xmm0, [esp+0x80]
    c.xmm[1] = M128(c.ebx + 0x20u);  // 000A7D41 movups xmm1, [ebx+0x20]
    c.xmm[5] = M128(0x7CA1C0u);  // 000A7D45 movaps xmm5, [0x007CA1C0]
    c.xmm[6] = M128(0x7CA200u);  // 000A7D4C movaps xmm6, [0x007CA200]
    c.edx = c.edi;  // 000A7D53 mov edx, edi
    c.eax = R32(c.edx);  // 000A7D55 mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000A7D57 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000A7D5B mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000A7D5E mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000A7D62 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A7D65 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 000A7D68 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 000A7D6C mov [esp+0x2C], edx
    c.xmm[2] = M128(c.esp + 0x20u);  // 000A7D70 movaps xmm2, [esp+0x20]
    SubPs(c.xmm[2], c.xmm[0]);  // 000A7D75 subps xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 000A7D78 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A7D7B mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000A7D7E movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000A7D81 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000A7D84 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000A7D88 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A7D8C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A7D90 addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000A7D94 xorps xmm3, xmm3
    M128(c.esp + 0x1A0u) = c.xmm[0];  // 000A7D97 movaps [esp+0x1A0], xmm0
    LoadSS(c, 4, R32(c.esp + 0x1A0u));  // 000A7D9F movss xmm4, dword ptr [esp+0x1A0]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000A7DAB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x20u) = c.xmm[2];  // 000A7DAF movaps [esp+0x20], xmm2
    if (EvenParity(ua & ub)) {  // 000A7DB4 jnp 0x000A7E08
        c.xmm[4] = c.xmm[5];  // 000A7DB6 movaps xmm4, xmm5
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000A7DB9 andnps xmm4, xmm0
        M128(c.esp + 0x90u) = c.xmm[4];  // 000A7DBC movaps [esp+0x90], xmm4
        { float a = c.xmm[0].f[0], b = c.xmm[4].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A7DC4 rsqrtss xmm0, xmm4
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 000A7DC8 movss [esp+0x90], xmm0
        c.xmm[0] = M128(c.esp + 0x90u);  // 000A7DD1 movaps xmm0, [esp+0x90]
        c.xmm[7] = c.xmm[0];  // 000A7DD9 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000A7DDC mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 000A7DE0 mulss xmm7, xmm4
        c.xmm[4] = c.xmm[6];  // 000A7DE4 movaps xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 000A7DE7 subss xmm4, xmm7
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000A7DEB mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x7CA210u));  // 000A7DEF mulss xmm4, [0x007CA210]
        M128(c.esp + 0x190u) = c.xmm[4];  // 000A7DF7 movaps [esp+0x190], xmm4
        c.eax = c.esp + 0x190u;  // 000A7DFF lea eax, [esp+0x190]
        goto loc_000A7E0D;  // 000A7E06 jmp 0x000A7E0D
    }
    c.eax = 0x7CA240u;  // 000A7E08 mov eax, 0x7CA240
loc_000A7E0D:
    c.edx = R32(c.eax);  // 000A7E0D mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000A7E0F mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000A7E13 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000A7E16 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000A7E1A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A7E1D mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000A7E20 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edx);  // 000A7E24 mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000A7E28 movaps xmm0, [esp+0x40]
    c.xmm[4] = c.xmm[0];  // 000A7E2D movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000A7E30 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000A7E34 mulps xmm1, xmm4
    c.xmm[0] = c.xmm[2];  // 000A7E37 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xC9u);  // 000A7E3A shufps xmm0, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[1]);  // 000A7E3E mulps xmm0, xmm1
    c.xmm[4] = c.xmm[1];  // 000A7E41 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0xC9u);  // 000A7E44 shufps xmm4, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[4]);  // 000A7E48 mulps xmm2, xmm4
    SubPs(c.xmm[2], c.xmm[0]);  // 000A7E4B subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 000A7E4E shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 000A7E52 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000A7E55 mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000A7E58 movaps xmm4, xmm0
    c.xmm[7] = c.xmm[0];  // 000A7E5B movaps xmm7, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000A7E5E shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000A7E62 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A7E66 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A7E6A addss xmm0, xmm4
    M128(c.esp + 0x170u) = c.xmm[0];  // 000A7E6E movaps [esp+0x170], xmm0
    LoadSS(c, 4, R32(c.esp + 0x170u));  // 000A7E76 movss xmm4, dword ptr [esp+0x170]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000A7E82 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A7E86 jnp 0x000A7ED7
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 000A7E88 andnps xmm5, xmm0
        c.xmm[0] = c.xmm[5];  // 000A7E8B movaps xmm0, xmm5
        M128(c.esp + 0x90u) = c.xmm[0];  // 000A7E8E movaps [esp+0x90], xmm0
        { float a = c.xmm[4].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[4].f[0] = 1.0f / std::sqrt(b); }  // 000A7E96 rsqrtss xmm4, xmm0
        W32(c.esp + 0x90u, c.xmm[4].u[0]);  // 000A7E9A movss [esp+0x90], xmm4
        c.xmm[4] = M128(c.esp + 0x90u);  // 000A7EA3 movaps xmm4, [esp+0x90]
        c.xmm[5] = c.xmm[4];  // 000A7EAB movaps xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000A7EAE mulss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 000A7EB2 mulss xmm5, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 000A7EB6 subss xmm6, xmm5
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 000A7EBA mulss xmm6, xmm4
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x7CA210u));  // 000A7EBE mulss xmm6, [0x007CA210]
        M128(c.esp + 0x180u) = c.xmm[6];  // 000A7EC6 movaps [esp+0x180], xmm6
        c.eax = c.esp + 0x180u;  // 000A7ECE lea eax, [esp+0x180]
        goto loc_000A7EDC;  // 000A7ED5 jmp 0x000A7EDC
    }
    c.eax = 0x7CA240u;  // 000A7ED7 mov eax, 0x7CA240
loc_000A7EDC:
    c.edx = R32(c.eax);  // 000A7EDC mov edx, [eax]
    LoadSS(c, 4, R32(0x909984u));  // 000A7EDE movss xmm4, dword ptr [0x00909984]
    W32(c.esp + 0xA0u, c.edx);  // 000A7EE6 mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0x4u);  // 000A7EED mov edx, [eax+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 000A7EF0 mov [esp+0xA4], edx
    c.edx = R32(c.eax + 0x8u);  // 000A7EF7 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A7EFA mov eax, [eax+0x0C]
    W32(c.esp + 0xA8u, c.edx);  // 000A7EFD mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.eax);  // 000A7F04 mov [esp+0xAC], eax
    c.xmm[0] = M128(c.esp + 0xA0u);  // 000A7F0B movaps xmm0, [esp+0xA0]
    c.xmm[5] = c.xmm[0];  // 000A7F13 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000A7F16 shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[5]);  // 000A7F1A mulps xmm2, xmm5
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000A7F1D shufps xmm4, xmm4, 0x00
    c.xmm[0] = c.xmm[2];  // 000A7F21 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[4]);  // 000A7F24 mulps xmm0, xmm4
    goto loc_000A7F88;  // 000A7F27 jmp 0x000A7F88
loc_000A7F29:
    c.eax = R32(c.ebx + 0x14u);  // 000A7F29 mov eax, [ebx+0x14]
    c.ecx = c.esp + 0x78u;  // 000A7F2C lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 000A7F30 push ecx
    c.edx = c.esp + 0x70u;  // 000A7F31 lea edx, [esp+0x70]
    Push(c, c.edx);  // 000A7F35 push edx
    Push(c, c.eax);  // 000A7F36 push eax
    CallAt(c, 0x000A06E0, 0x000A7F3C);  // 000A7F37 call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x16Cu);  // 000A7F3C movaps xmm0, [esp+0x16C]
    c.xmm[5] = M128(c.esp + 0x15Cu);  // 000A7F44 movaps xmm5, [esp+0x15C]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 000A7F4C movss xmm2, dword ptr [esp+0x78]
    LoadSS(c, 3, R32(c.esp + 0x84u));  // 000A7F52 movss xmm3, dword ptr [esp+0x84]
    c.ecx = R32(c.esp + 0x80u);  // 000A7F5B mov ecx, [esp+0x80]
    c.xmm[4] = c.xmm[0];  // 000A7F62 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000A7F65 shufps xmm3, xmm3, 0x00
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A7F69 shufps xmm2, xmm2, 0x00
    c.xmm[1] = c.xmm[5];  // 000A7F6D movaps xmm1, xmm5
    MulPs(c.xmm[1], c.xmm[3]);  // 000A7F70 mulps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 000A7F73 mulps xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000A7F76 xorps xmm3, xmm3
    MulPs(c.xmm[4], c.xmm[2]);  // 000A7F79 mulps xmm4, xmm2
    MulPs(c.xmm[5], c.xmm[2]);  // 000A7F7C mulps xmm5, xmm2
    c.esp = c.esp + 0xCu;  // 000A7F7F add esp, 0x0C
    AddPs(c.xmm[1], c.xmm[4]);  // 000A7F82 addps xmm1, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000A7F85 subps xmm0, xmm5
loc_000A7F88:
    LoadSS(c, 2, R32(c.ebx + 0xCu));  // 000A7F88 movss xmm2, dword ptr [ebx+0x0C]
    c.edx = c.edi;  // 000A7F8D mov edx, edi
    c.eax = R32(c.edx);  // 000A7F8F mov eax, [edx]
    W32(c.esp + 0xB0u, c.eax);  // 000A7F91 mov [esp+0xB0], eax
    c.eax = R32(c.edx + 0x4u);  // 000A7F98 mov eax, [edx+0x04]
    W32(c.esp + 0xB4u, c.eax);  // 000A7F9B mov [esp+0xB4], eax
    c.eax = R32(c.edx + 0x8u);  // 000A7FA2 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A7FA5 mov edx, [edx+0x0C]
    W32(c.esp + 0xB8u, c.eax);  // 000A7FA8 mov [esp+0xB8], eax
    c.eax = R32(c.edi);  // 000A7FAF mov eax, [edi]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A7FB1 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000A7FB5 mulps xmm0, xmm2
    MulPs(c.xmm[1], c.xmm[2]);  // 000A7FB8 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000A7FBB movaps xmm2, xmm0
    W32(c.esp + 0xBCu, c.edx);  // 000A7FBE mov [esp+0xBC], edx
    c.edx = R32(c.edi + 0x4u);  // 000A7FC5 mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000A7FC8 movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[1]);  // 000A7FD0 addps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 000A7FD3 addps xmm0, xmm2
    M128(c.esp + 0x140u) = c.xmm[0];  // 000A7FD6 movaps [esp+0x140], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 000A7FDE movaps xmm0, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[1]);  // 000A7FE3 subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000A7FE6 movaps xmm4, xmm0
    W32(c.esp + 0xC0u, c.eax);  // 000A7FE9 mov [esp+0xC0], eax
    c.eax = R32(c.edi + 0x8u);  // 000A7FF0 mov eax, [edi+0x08]
    SubPs(c.xmm[0], c.xmm[2]);  // 000A7FF3 subps xmm0, xmm2
    M128(c.esp + 0x130u) = c.xmm[0];  // 000A7FF6 movaps [esp+0x130], xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 000A7FFE movss xmm0, dword ptr [esp+0x140]
    W32(c.esp + 0xC8u, c.eax);  // 000A8007 mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x64u);  // 000A800E mov eax, [esp+0x64]
    W32(c.esp + 0xC4u, c.edx);  // 000A8012 mov [esp+0xC4], edx
    c.edx = R32(c.edi + 0xCu);  // 000A8019 mov edx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000A801C movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x144u));  // 000A8020 movss xmm0, dword ptr [esp+0x144]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000A8029 movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 000A802E movss xmm0, dword ptr [esp+0x148]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000A8037 movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ecx);  // 000A803C mov [esi-0x14], ecx
    W32(c.esi - 0x10u, c.xmm[3].u[0]);  // 000A803F movss [esi-0x10], xmm3
    W32(c.esi - 0xCu, c.xmm[3].u[0]);  // 000A8044 movss [esi-0x0C], xmm3
    AddPs(c.xmm[4], c.xmm[2]);  // 000A8049 addps xmm4, xmm2
    M128(c.esp + 0x120u) = c.xmm[4];  // 000A804C movaps [esp+0x120], xmm4
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 000A8054 movss xmm0, dword ptr [esp+0x120]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000A805D movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 000A8062 movss xmm0, dword ptr [esp+0x124]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000A806B movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 000A8070 movss xmm0, dword ptr [esp+0x128]
    W32(c.esi, c.xmm[0].u[0]);  // 000A8079 movss [esi], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000A807D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.ecx);  // 000A8085 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 000A8088 movss [esi+0x08], xmm3
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000A808D movss [esi+0x0C], xmm0
    W32(c.esp + 0xCCu, c.edx);  // 000A8092 mov [esp+0xCC], edx
    c.xmm[4] = M128(c.esp + 0xC0u);  // 000A8099 movaps xmm4, [esp+0xC0]
    AddPs(c.xmm[4], c.xmm[1]);  // 000A80A1 addps xmm4, xmm1
    SubPs(c.xmm[4], c.xmm[2]);  // 000A80A4 subps xmm4, xmm2
    M128(c.esp + 0x110u) = c.xmm[4];  // 000A80A7 movaps [esp+0x110], xmm4
    LoadSS(c, 1, R32(c.esp + 0x110u));  // 000A80AF movss xmm1, dword ptr [esp+0x110]
    W32(c.esi + 0x10u, c.xmm[1].u[0]);  // 000A80B8 movss [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x114u));  // 000A80BD movss xmm1, dword ptr [esp+0x114]
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 000A80C6 movss [esi+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x118u));  // 000A80CB movss xmm1, dword ptr [esp+0x118]
    W32(c.esi + 0x18u, c.xmm[1].u[0]);  // 000A80D4 movss [esi+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x130u));  // 000A80D9 movss xmm1, dword ptr [esp+0x130]
    W32(c.esi + 0x1Cu, c.ecx);  // 000A80E2 mov [esi+0x1C], ecx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 000A80E5 movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[3].u[0]);  // 000A80EA movss [esi+0x24], xmm3
    W32(c.esi + 0x28u, c.xmm[1].u[0]);  // 000A80EF movss [esi+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x134u));  // 000A80F4 movss xmm1, dword ptr [esp+0x134]
    c.eax = c.eax + 0x60u;  // 000A80FD add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 000A8100 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x138u));  // 000A8105 movss xmm1, dword ptr [esp+0x138]
    W32(c.esp + 0x64u, c.eax);  // 000A810E mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000A8112 mov eax, [esp+0x5C]
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 000A8116 movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.ecx);  // 000A811B mov [esi+0x34], ecx
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 000A811E movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 000A8123 movss [esi+0x3C], xmm0
    c.esi = c.esi + 0x60u;  // 000A8128 add esi, 0x60
    c.eax = c.eax - 1u;  // 000A812B dec eax
    ua = c.eax;
    W32(c.esp + 0x5Cu, c.eax);  // 000A812C mov [esp+0x5C], eax
    if (ua != 0) goto loc_000A7C83;  // 000A8130 jnz 0x000A7C83
    CallAt(c, 0x0009D240, 0x000A813B);  // 000A8136 call 0x0009D240
    c.eax = R32(0x90259Cu);  // 000A813B mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000A8140 mov esi, [eax+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000A814C jz 0x000A8160
        c.edx = c.esi;  // 000A814E mov edx, esi
        c.ecx = 0x40358u;  // 000A8150 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A815A);  // 000A8155 call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000A815A mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 000A8160 mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000A817F;  // 000A816A jz 0x000A817F
    c.edx = (c.ebx & 0xFF);  // 000A816C movzx edx, bl
    c.ecx = 0x4035Cu;  // 000A816F mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000A8179);  // 000A8174 call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000A8179 mov byte ptr [0x00902F7C], bl
loc_000A817F:
    c.edi = Pop(c);  // 000A817F pop edi
    c.esi = Pop(c);  // 000A8180 pop esi
    c.ebx = Pop(c);  // 000A8181 pop ebx
    c.esp = c.ebp;  // 000A8182 mov esp, ebp
    c.ebp = Pop(c);  // 000A8184 pop ebp
    return Ret(c);  // 000A8185 ret
}

// FxOpdd_DrawQuads (000A8390): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written
void FxOpdd_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A8390 push ebp
    c.ebp = c.esp;  // 000A8391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A8393 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1A4u;  // 000A8396 sub esp, 0x1A4
    Push(c, c.ebx);  // 000A839C push ebx
    Push(c, c.esi);  // 000A839D push esi
    Push(c, c.edi);  // 000A839E push edi
    c.edi = c.ecx;  // 000A839F mov edi, ecx
    c.eax = R32(c.edi);  // 000A83A1 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000A83A3 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000A83A9 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000A83AC mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000A83AF shr eax, 0x03
    Push(c, 0x0u);  // 000A83B2 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000A83B4 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000A83B9 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000A83BA mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000A83BD push edx
    Push(c, c.eax);  // 000A83BE push eax
    W32(c.esp + 0x70u, c.edi);  // 000A83BF mov [esp+0x70], edi
    CallAt(c, 0x0009D5B0, 0x000A83C8);  // 000A83C3 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000A83C8 mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000A83CD add eax, 0x190
    c.ecx = c.eax;  // 000A83D2 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A83D4 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000A83D6 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A83DA mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000A83DD mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A83E1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A83E4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A83E7 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000A83EB mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 000A83EF lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000A83F2 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000A83F4 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A83F8 mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x20u);  // 000A83FB movaps xmm2, [esp+0x20]
    W32(c.esp + 0x34u, c.ecx);  // 000A8400 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A8404 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A8407 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000A840A mov [esp+0x38], ecx
    c.ecx = c.eax + 0x20u;  // 000A840E lea ecx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.edx);  // 000A8411 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 000A8415 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x30u);  // 000A8417 movaps xmm4, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000A841C mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A8420 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000A8423 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A8427 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A842A mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000A842D mov [esp+0x48], edx
    c.esp = c.esp + 0x10u;  // 000A8431 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000A8434 add eax, 0x30
    c.edx = R32(c.eax);  // 000A8437 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 000A8439 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A843D mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x30u);  // 000A8440 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000A8445 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000A8449 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A844C mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 000A844F mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000A8453 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000A8457 mov [esp+0x4C], eax
    c.xmm[5] = M128(c.esp + 0x40u);  // 000A845B movaps xmm5, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000A8460 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000A8463 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000A8467 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000A846B movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000A846E movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000A8471 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000A8475 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000A8479 shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x30u) = c.xmm[4];  // 000A847D movaps [esp+0x30], xmm4
    c.ecx = R32(c.esp + 0x30u);  // 000A8482 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 000A8486 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 000A848A mov eax, [esp+0x38]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000A848E movaps [esp+0x40], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000A8493 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000A8497 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000A849A shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000A849E shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x20u) = c.xmm[0];  // 000A84A2 movaps [esp+0x20], xmm0
    M128(c.esp + 0x10u) = c.xmm[2];  // 000A84A7 movaps [esp+0x10], xmm2
    W32(c.esp + 0xC0u, c.ecx);  // 000A84AC mov [esp+0xC0], ecx
    W32(c.esp + 0xC4u, c.edx);  // 000A84B3 mov [esp+0xC4], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 000A84BA mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 000A84BE mov edx, [esp+0x40]
    W32(c.esp + 0xCCu, c.ecx);  // 000A84C2 mov [esp+0xCC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000A84C9 mov ecx, [esp+0x48]
    W32(c.esp + 0xC8u, c.eax);  // 000A84CD mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x44u);  // 000A84D4 mov eax, [esp+0x44]
    W32(c.esp + 0xD0u, c.edx);  // 000A84D8 mov [esp+0xD0], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000A84DF mov edx, [esp+0x4C]
    W32(c.esp + 0xD8u, c.ecx);  // 000A84E3 mov [esp+0xD8], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000A84EA mov ecx, [esp+0x24]
    W32(c.esp + 0xD4u, c.eax);  // 000A84EE mov [esp+0xD4], eax
    c.eax = R32(c.esp + 0x20u);  // 000A84F5 mov eax, [esp+0x20]
    W32(c.esp + 0xDCu, c.edx);  // 000A84F9 mov [esp+0xDC], edx
    c.edx = R32(c.esp + 0x28u);  // 000A8500 mov edx, [esp+0x28]
    W32(c.esp + 0xE4u, c.ecx);  // 000A8504 mov [esp+0xE4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 000A850B mov ecx, [esp+0x10]
    W32(c.esp + 0xE0u, c.eax);  // 000A850F mov [esp+0xE0], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000A8516 mov eax, [esp+0x2C]
    W32(c.esp + 0xE8u, c.edx);  // 000A851A mov [esp+0xE8], edx
    c.edx = R32(c.esp + 0x14u);  // 000A8521 mov edx, [esp+0x14]
    W32(c.esp + 0xF0u, c.ecx);  // 000A8525 mov [esp+0xF0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000A852C mov ecx, [esp+0x1C]
    W32(c.esp + 0xECu, c.eax);  // 000A8530 mov [esp+0xEC], eax
    c.eax = R32(c.esp + 0x18u);  // 000A8537 mov eax, [esp+0x18]
    W32(c.esp + 0xF4u, c.edx);  // 000A853B mov [esp+0xF4], edx
    W32(c.esp + 0xFCu, c.ecx);  // 000A8542 mov [esp+0xFC], ecx
    Push(c, 0x10u);  // 000A8549 push 0x10
    c.edx = c.esp + 0xC4u;  // 000A854B lea edx, [esp+0xC4]
    c.ecx = 0x6u;  // 000A8552 mov ecx, 0x06
    W32(c.esp + 0xFCu, c.eax);  // 000A8557 mov [esp+0xFC], eax
    CallAt(c, 0x003E7490, 0x000A8563);  // 000A855E call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000A8563 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000A8568 mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000A856E mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000A8574 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000A857C jz 0x000A8595
        c.edx = c.esi;  // 000A857E mov edx, esi
        c.ecx = 0x40358u;  // 000A8580 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A858A);  // 000A8585 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A858A mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000A858F mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000A8595 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 000A859D mov byte ptr [esp+0x0F], cl
    if (ua != 0) {  // 000A85A1 jz 0x000A85BB
        c.edx = 0u;  // 000A85A3 xor edx, edx
        c.ecx = 0x4035Cu;  // 000A85A5 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000A85AF);  // 000A85AA call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A85AF mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000A85B4 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000A85BB mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000A85C1 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000A85C7 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000A85C8 mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000A85CE mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000A85D4 push ecx
    Push(c, c.edx);  // 000A85D5 push edx
    Push(c, c.eax);  // 000A85D6 push eax
    Push(c, 0xFFFFFFAAu);  // 000A85D7 push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000A85DE);  // 000A85D9 call 0x0009DB30
    c.ecx = R32(c.edi);  // 000A85DE mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000A85E0 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000A85E6 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000A85E9 mov eax, [eax+0x38]
    Push(c, c.edx);  // 000A85EC push edx
    Push(c, c.eax);  // 000A85ED push eax
    Push(c, 0xFFFFFFABu);  // 000A85EE push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000A85F5);  // 000A85F0 call 0x0009DBB0
    Push(c, 0x909FA0u);  // 000A85F5 push 0x909FA0
    CallAt(c, 0x000760C0, 0x000A85FF);  // 000A85FA call 0x000760C0
    Push(c, 0x909F9Cu);  // 000A85FF push 0x909F9C
    CallAt(c, 0x000760A0, 0x000A8609);  // 000A8604 call 0x000760A0
    c.eax = R32(c.edi);  // 000A8609 mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000A860B mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000A860E add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x5Cu, 0x0u);  // 000A8614 mov dword ptr [esp+0x5C], 0x00
    if ((ua & ub) != 0) {  // 000A861C jz 0x000A8640
        c.ecx = c.esp + 0x140u;  // 000A861E lea ecx, [esp+0x140]
        Push(c, c.ecx);  // 000A8625 push ecx
        c.edx = c.esp + 0x154u;  // 000A8626 lea edx, [esp+0x154]
        Push(c, c.edx);  // 000A862D push edx
        c.eax = c.esp + 0x88u;  // 000A862E lea eax, [esp+0x88]
        Push(c, c.eax);  // 000A8635 push eax
        CallAt(c, 0x0009D900, 0x000A863B);  // 000A8636 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000A863B add esp, 0x0C
        goto loc_000A86AC;  // 000A863E jmp 0x000A86AC
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000A8643 jz 0x000A8682
        c.ecx = R32(0x90259Cu);  // 000A8645 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000A864B add ecx, 0x250
        c.edx = R32(c.ecx);  // 000A8651 mov edx, [ecx]
        W32(c.esp + 0x80u, c.edx);  // 000A8653 mov [esp+0x80], edx
        c.eax = R32(c.ecx + 0x4u);  // 000A865A mov eax, [ecx+0x04]
        W32(c.esp + 0x84u, c.eax);  // 000A865D mov [esp+0x84], eax
        c.edx = R32(c.ecx + 0x8u);  // 000A8664 mov edx, [ecx+0x08]
        W32(c.esp + 0x88u, c.edx);  // 000A8667 mov [esp+0x88], edx
        c.eax = R32(c.ecx + 0xCu);  // 000A866E mov eax, [ecx+0x0C]
        W32(c.esp + 0x5Cu, 0x1u);  // 000A8671 mov dword ptr [esp+0x5C], 0x01
        W32(c.esp + 0x8Cu, c.eax);  // 000A8679 mov [esp+0x8C], eax
        goto loc_000A86AC;  // 000A8680 jmp 0x000A86AC
    }
    c.ecx = c.esp + 0x140u;  // 000A8682 lea ecx, [esp+0x140]
    Push(c, c.ecx);  // 000A8689 push ecx
    c.edx = c.esp + 0x154u;  // 000A868A lea edx, [esp+0x154]
    Push(c, c.edx);  // 000A8691 push edx
    c.edx = R32(c.eax + 0x80u);  // 000A8692 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x88u;  // 000A8698 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 000A869F push ecx
    c.edx = c.edx + 0x10u;  // 000A86A0 add edx, 0x10
    Push(c, c.edx);  // 000A86A3 push edx
    CallAt(c, 0x0009DDB0, 0x000A86A9);  // 000A86A4 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000A86A9 add esp, 0x10
loc_000A86AC:
    c.eax = R32(c.edi);  // 000A86AC mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000A86AE mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000A8BA3;  // 000A86B3 jz 0x000A8BA3
    Push(c, c.ebx);  // 000A86B9 push ebx
    CallAt(c, 0x0009D200, 0x000A86BF);  // 000A86BA call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000A86BF add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 000A86C4 mov [esp+0x68], eax
    if (ua == 0) goto loc_000A8BA3;  // 000A86C8 jz 0x000A8BA3
    c.ecx = R32(c.edi);  // 000A86CE mov ecx, [edi]
    c.edx = R32(c.ecx + 0x78u);  // 000A86D0 mov edx, [ecx+0x78]
    c.ecx = R32(c.ecx + 0x70u);  // 000A86D3 mov ecx, [ecx+0x70]
    W32(c.esp + 0x78u, c.edx);  // 000A86D6 mov [esp+0x78], edx
    c.esi = c.eax + 0x20u;  // 000A86DA lea esi, [eax+0x20]
    W32(c.esp + 0x64u, c.ebx);  // 000A86DD mov [esp+0x64], ebx
    goto loc_000A86F0;  // 000A86E1 jmp 0x000A86F0
loc_000A86E3:
    c.ecx = R32(c.esp + 0x70u);  // 000A86E3 mov ecx, [esp+0x70]
    c.edi = R32(c.esp + 0x60u);  // 000A86E7 mov edi, [esp+0x60]
    goto loc_000A86F0;  // 000A86EB jmp 0x000A86F0
loc_000A86F0:
    c.edx = R32(c.esp + 0x78u);  // 000A86F0 mov edx, [esp+0x78]
    c.edi = R32(c.edi);  // 000A86F4 mov edi, [edi]
    c.ebx = c.ecx;  // 000A86F6 mov ebx, ecx
    c.xmm[0] = M128(c.ebx);  // 000A86F8 movups xmm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000A86FB add ecx, edx
    c.eax = c.esp + 0x10u;  // 000A86FD lea eax, [esp+0x10]
    Push(c, c.eax);  // 000A8701 push eax
    W32(c.esp + 0x74u, c.ecx);  // 000A8702 mov [esp+0x74], ecx
    c.edi = c.edi + 0x10u;  // 000A8706 add edi, 0x10
    c.ecx = c.esp + 0x1A4u;  // 000A8709 lea ecx, [esp+0x1A4]
    Push(c, c.edi);  // 000A8710 push edi
    Push(c, c.ecx);  // 000A8711 push ecx
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 000A8712 movaps [esp+0x1C], xmm0
    CallAt(c, 0x00097BA0, 0x000A871C);  // 000A8717 call 0x00097BA0
    c.edi = c.eax;  // 000A871C mov edi, eax
    c.edx = c.eax;  // 000A871E mov edx, eax
    c.eax = R32(c.edx);  // 000A8720 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000A8722 mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 000A8725 mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x8u);  // 000A8729 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000A872C mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000A8730 mov eax, [esp+0x6C]
    c.eax = R32(c.eax);  // 000A8734 mov eax, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 000A8736 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000A873A mov ecx, [edx+0x0C]
    c.edx = c.ebx + 0x10u;  // 000A873D lea edx, [ebx+0x10]
    Push(c, c.edx);  // 000A8740 push edx
    c.eax = c.eax + 0x60u;  // 000A8741 add eax, 0x60
    Push(c, c.eax);  // 000A8744 push eax
    W32(c.esp + 0x30u, c.ecx);  // 000A8745 mov [esp+0x30], ecx
    CallAt(c, 0x000A7670, 0x000A874E);  // 000A8749 call 0x000A7670
    c.ecx = c.eax;  // 000A874E mov ecx, eax
    c.eax = R32(c.esp + 0x70u);  // 000A8750 mov eax, [esp+0x70]
    c.esp = c.esp + 0x14u;  // 000A8754 add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0x6Cu, c.ecx);  // 000A8759 mov [esp+0x6C], ecx
    if (ua == 0) goto loc_000A8944;  // 000A875D jz 0x000A8944
    c.xmm[0] = M128(c.esp + 0x80u);  // 000A8763 movaps xmm0, [esp+0x80]
    c.xmm[1] = M128(c.ebx + 0x30u);  // 000A876B movups xmm1, [ebx+0x30]
    c.xmm[5] = M128(0x7CA410u);  // 000A876F movaps xmm5, [0x007CA410]
    c.xmm[6] = M128(0x7CA450u);  // 000A8776 movaps xmm6, [0x007CA450]
    c.edx = c.edi;  // 000A877D mov edx, edi
    c.eax = R32(c.edx);  // 000A877F mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000A8781 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000A8785 mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000A8788 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000A878C mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A878F mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 000A8792 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 000A8796 mov [esp+0x2C], edx
    c.xmm[2] = M128(c.esp + 0x20u);  // 000A879A movaps xmm2, [esp+0x20]
    SubPs(c.xmm[2], c.xmm[0]);  // 000A879F subps xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 000A87A2 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A87A5 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000A87A8 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000A87AB movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000A87AE shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000A87B2 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A87B6 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A87BA addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000A87BE xorps xmm3, xmm3
    M128(c.esp + 0x190u) = c.xmm[0];  // 000A87C1 movaps [esp+0x190], xmm0
    LoadSS(c, 4, R32(c.esp + 0x190u));  // 000A87C9 movss xmm4, dword ptr [esp+0x190]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000A87D5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x20u) = c.xmm[2];  // 000A87D9 movaps [esp+0x20], xmm2
    if (EvenParity(ua & ub)) {  // 000A87DE jnp 0x000A8832
        c.xmm[4] = c.xmm[5];  // 000A87E0 movaps xmm4, xmm5
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000A87E3 andnps xmm4, xmm0
        M128(c.esp + 0x90u) = c.xmm[4];  // 000A87E6 movaps [esp+0x90], xmm4
        { float a = c.xmm[0].f[0], b = c.xmm[4].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A87EE rsqrtss xmm0, xmm4
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 000A87F2 movss [esp+0x90], xmm0
        c.xmm[0] = M128(c.esp + 0x90u);  // 000A87FB movaps xmm0, [esp+0x90]
        c.xmm[7] = c.xmm[0];  // 000A8803 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000A8806 mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 000A880A mulss xmm7, xmm4
        c.xmm[4] = c.xmm[6];  // 000A880E movaps xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 000A8811 subss xmm4, xmm7
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000A8815 mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x7CA460u));  // 000A8819 mulss xmm4, [0x007CA460]
        M128(c.esp + 0x180u) = c.xmm[4];  // 000A8821 movaps [esp+0x180], xmm4
        c.eax = c.esp + 0x180u;  // 000A8829 lea eax, [esp+0x180]
        goto loc_000A8837;  // 000A8830 jmp 0x000A8837
    }
    c.eax = 0x7CA490u;  // 000A8832 mov eax, 0x7CA490
loc_000A8837:
    c.edx = R32(c.eax);  // 000A8837 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 000A8839 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 000A883D mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000A8840 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 000A8844 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A8847 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000A884A mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.edx);  // 000A884E mov [esp+0x38], edx
    c.xmm[0] = M128(c.esp + 0x30u);  // 000A8852 movaps xmm0, [esp+0x30]
    c.xmm[4] = c.xmm[0];  // 000A8857 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000A885A shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000A885E mulps xmm1, xmm4
    c.xmm[0] = c.xmm[2];  // 000A8861 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xC9u);  // 000A8864 shufps xmm0, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[1]);  // 000A8868 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[1];  // 000A886B movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0xC9u);  // 000A886E shufps xmm4, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[4]);  // 000A8872 mulps xmm2, xmm4
    SubPs(c.xmm[2], c.xmm[0]);  // 000A8875 subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 000A8878 shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 000A887C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000A887F mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000A8882 movaps xmm4, xmm0
    c.xmm[7] = c.xmm[0];  // 000A8885 movaps xmm7, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000A8888 shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000A888C shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A8890 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A8894 addss xmm0, xmm4
    M128(c.esp + 0x160u) = c.xmm[0];  // 000A8898 movaps [esp+0x160], xmm0
    LoadSS(c, 4, R32(c.esp + 0x160u));  // 000A88A0 movss xmm4, dword ptr [esp+0x160]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000A88AC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A88B0 jnp 0x000A8901
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 000A88B2 andnps xmm5, xmm0
        c.xmm[0] = c.xmm[5];  // 000A88B5 movaps xmm0, xmm5
        M128(c.esp + 0x90u) = c.xmm[0];  // 000A88B8 movaps [esp+0x90], xmm0
        { float a = c.xmm[4].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[4].f[0] = 1.0f / std::sqrt(b); }  // 000A88C0 rsqrtss xmm4, xmm0
        W32(c.esp + 0x90u, c.xmm[4].u[0]);  // 000A88C4 movss [esp+0x90], xmm4
        c.xmm[4] = M128(c.esp + 0x90u);  // 000A88CD movaps xmm4, [esp+0x90]
        c.xmm[5] = c.xmm[4];  // 000A88D5 movaps xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000A88D8 mulss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 000A88DC mulss xmm5, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 000A88E0 subss xmm6, xmm5
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 000A88E4 mulss xmm6, xmm4
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x7CA460u));  // 000A88E8 mulss xmm6, [0x007CA460]
        M128(c.esp + 0x170u) = c.xmm[6];  // 000A88F0 movaps [esp+0x170], xmm6
        c.eax = c.esp + 0x170u;  // 000A88F8 lea eax, [esp+0x170]
        goto loc_000A8906;  // 000A88FF jmp 0x000A8906
    }
    c.eax = 0x7CA490u;  // 000A8901 mov eax, 0x7CA490
loc_000A8906:
    c.edx = R32(c.eax);  // 000A8906 mov edx, [eax]
    LoadSS(c, 4, R32(0x909984u));  // 000A8908 movss xmm4, dword ptr [0x00909984]
    W32(c.esp + 0x40u, c.edx);  // 000A8910 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000A8914 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000A8917 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000A891B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A891E mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000A8921 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000A8925 mov [esp+0x4C], eax
    c.xmm[0] = M128(c.esp + 0x40u);  // 000A8929 movaps xmm0, [esp+0x40]
    c.xmm[5] = c.xmm[0];  // 000A892E movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000A8931 shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[5]);  // 000A8935 mulps xmm2, xmm5
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000A8938 shufps xmm4, xmm4, 0x00
    c.xmm[0] = c.xmm[2];  // 000A893C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[4]);  // 000A893F mulps xmm0, xmm4
    goto loc_000A89A3;  // 000A8942 jmp 0x000A89A3
loc_000A8944:
    c.eax = R32(c.ebx + 0x20u);  // 000A8944 mov eax, [ebx+0x20]
    c.ecx = c.esp + 0x7Cu;  // 000A8947 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 000A894B push ecx
    c.edx = c.esp + 0x78u;  // 000A894C lea edx, [esp+0x78]
    Push(c, c.edx);  // 000A8950 push edx
    Push(c, c.eax);  // 000A8951 push eax
    CallAt(c, 0x000A06E0, 0x000A8957);  // 000A8952 call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x15Cu);  // 000A8957 movaps xmm0, [esp+0x15C]
    c.xmm[5] = M128(c.esp + 0x14Cu);  // 000A895F movaps xmm5, [esp+0x14C]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 000A8967 movss xmm2, dword ptr [esp+0x80]
    LoadSS(c, 3, R32(c.esp + 0x88u));  // 000A8970 movss xmm3, dword ptr [esp+0x88]
    c.ecx = R32(c.esp + 0x78u);  // 000A8979 mov ecx, [esp+0x78]
    c.xmm[4] = c.xmm[0];  // 000A897D movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000A8980 shufps xmm3, xmm3, 0x00
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A8984 shufps xmm2, xmm2, 0x00
    c.xmm[1] = c.xmm[5];  // 000A8988 movaps xmm1, xmm5
    MulPs(c.xmm[1], c.xmm[3]);  // 000A898B mulps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 000A898E mulps xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000A8991 xorps xmm3, xmm3
    MulPs(c.xmm[4], c.xmm[2]);  // 000A8994 mulps xmm4, xmm2
    MulPs(c.xmm[5], c.xmm[2]);  // 000A8997 mulps xmm5, xmm2
    c.esp = c.esp + 0xCu;  // 000A899A add esp, 0x0C
    AddPs(c.xmm[1], c.xmm[4]);  // 000A899D addps xmm1, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000A89A0 subps xmm0, xmm5
loc_000A89A3:
    LoadSS(c, 2, R32(c.ebx + 0x24u));  // 000A89A3 movss xmm2, dword ptr [ebx+0x24]
    c.edx = c.edi;  // 000A89A8 mov edx, edi
    c.eax = R32(c.edx);  // 000A89AA mov eax, [edx]
    W32(c.esp + 0xB0u, c.eax);  // 000A89AC mov [esp+0xB0], eax
    c.eax = R32(c.edx + 0x4u);  // 000A89B3 mov eax, [edx+0x04]
    W32(c.esp + 0xB4u, c.eax);  // 000A89B6 mov [esp+0xB4], eax
    c.eax = R32(c.edx + 0x8u);  // 000A89BD mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A89C0 mov edx, [edx+0x0C]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A89C3 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[1], c.xmm[2]);  // 000A89C7 mulps xmm1, xmm2
    LoadSS(c, 2, R32(c.ebx + 0xCu));  // 000A89CA movss xmm2, dword ptr [ebx+0x0C]
    W32(c.esp + 0xB8u, c.eax);  // 000A89CF mov [esp+0xB8], eax
    c.eax = R32(c.edi);  // 000A89D6 mov eax, [edi]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A89D8 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000A89DC mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000A89DF movaps xmm2, xmm0
    W32(c.esp + 0xBCu, c.edx);  // 000A89E2 mov [esp+0xBC], edx
    c.edx = R32(c.edi + 0x4u);  // 000A89E9 mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000A89EC movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[1]);  // 000A89F4 addps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 000A89F7 addps xmm0, xmm2
    M128(c.esp + 0x130u) = c.xmm[0];  // 000A89FA movaps [esp+0x130], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 000A8A02 movaps xmm0, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[1]);  // 000A8A07 subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000A8A0A movaps xmm4, xmm0
    W32(c.esp + 0xA0u, c.eax);  // 000A8A0D mov [esp+0xA0], eax
    c.eax = R32(c.edi + 0x8u);  // 000A8A14 mov eax, [edi+0x08]
    SubPs(c.xmm[0], c.xmm[2]);  // 000A8A17 subps xmm0, xmm2
    M128(c.esp + 0x120u) = c.xmm[0];  // 000A8A1A movaps [esp+0x120], xmm0
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 000A8A22 movss xmm0, dword ptr [esp+0x130]
    W32(c.esp + 0xA8u, c.eax);  // 000A8A2B mov [esp+0xA8], eax
    c.eax = R32(c.esp + 0x68u);  // 000A8A32 mov eax, [esp+0x68]
    W32(c.esp + 0xA4u, c.edx);  // 000A8A36 mov [esp+0xA4], edx
    c.edx = R32(c.edi + 0xCu);  // 000A8A3D mov edx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000A8A40 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 000A8A44 movss xmm0, dword ptr [esp+0x134]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000A8A4D movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 000A8A52 movss xmm0, dword ptr [esp+0x138]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000A8A5B movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ecx);  // 000A8A60 mov [esi-0x14], ecx
    W32(c.esi - 0x10u, c.xmm[3].u[0]);  // 000A8A63 movss [esi-0x10], xmm3
    W32(c.esi - 0xCu, c.xmm[3].u[0]);  // 000A8A68 movss [esi-0x0C], xmm3
    AddPs(c.xmm[4], c.xmm[2]);  // 000A8A6D addps xmm4, xmm2
    M128(c.esp + 0x110u) = c.xmm[4];  // 000A8A70 movaps [esp+0x110], xmm4
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 000A8A78 movss xmm0, dword ptr [esp+0x110]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000A8A81 movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 000A8A86 movss xmm0, dword ptr [esp+0x114]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000A8A8F movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 000A8A94 movss xmm0, dword ptr [esp+0x118]
    W32(c.esi, c.xmm[0].u[0]);  // 000A8A9D movss [esi], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000A8AA1 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.ecx);  // 000A8AA9 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 000A8AAC movss [esi+0x08], xmm3
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000A8AB1 movss [esi+0x0C], xmm0
    W32(c.esp + 0xACu, c.edx);  // 000A8AB6 mov [esp+0xAC], edx
    c.xmm[4] = M128(c.esp + 0xA0u);  // 000A8ABD movaps xmm4, [esp+0xA0]
    AddPs(c.xmm[4], c.xmm[1]);  // 000A8AC5 addps xmm4, xmm1
    SubPs(c.xmm[4], c.xmm[2]);  // 000A8AC8 subps xmm4, xmm2
    M128(c.esp + 0x100u) = c.xmm[4];  // 000A8ACB movaps [esp+0x100], xmm4
    LoadSS(c, 1, R32(c.esp + 0x100u));  // 000A8AD3 movss xmm1, dword ptr [esp+0x100]
    W32(c.esi + 0x10u, c.xmm[1].u[0]);  // 000A8ADC movss [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x104u));  // 000A8AE1 movss xmm1, dword ptr [esp+0x104]
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 000A8AEA movss [esi+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x108u));  // 000A8AEF movss xmm1, dword ptr [esp+0x108]
    W32(c.esi + 0x18u, c.xmm[1].u[0]);  // 000A8AF8 movss [esi+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x120u));  // 000A8AFD movss xmm1, dword ptr [esp+0x120]
    W32(c.esi + 0x1Cu, c.ecx);  // 000A8B06 mov [esi+0x1C], ecx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 000A8B09 movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[3].u[0]);  // 000A8B0E movss [esi+0x24], xmm3
    W32(c.esi + 0x28u, c.xmm[1].u[0]);  // 000A8B13 movss [esi+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x124u));  // 000A8B18 movss xmm1, dword ptr [esp+0x124]
    c.eax = c.eax + 0x60u;  // 000A8B21 add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 000A8B24 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x128u));  // 000A8B29 movss xmm1, dword ptr [esp+0x128]
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 000A8B32 movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.ecx);  // 000A8B37 mov [esi+0x34], ecx
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 000A8B3A movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 000A8B3F movss [esi+0x3C], xmm0
    W32(c.esp + 0x68u, c.eax);  // 000A8B44 mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x64u);  // 000A8B48 mov eax, [esp+0x64]
    c.esi = c.esi + 0x60u;  // 000A8B4C add esi, 0x60
    c.eax = c.eax - 1u;  // 000A8B4F dec eax
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000A8B50 mov [esp+0x64], eax
    if (ua != 0) goto loc_000A86E3;  // 000A8B54 jnz 0x000A86E3
    CallAt(c, 0x0009D240, 0x000A8B5F);  // 000A8B5A call 0x0009D240
    c.eax = R32(0x90259Cu);  // 000A8B5F mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000A8B64 mov esi, [eax+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000A8B70 jz 0x000A8B84
        c.edx = c.esi;  // 000A8B72 mov edx, esi
        c.ecx = 0x40358u;  // 000A8B74 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A8B7E);  // 000A8B79 call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000A8B7E mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 000A8B84 mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000A8BA3;  // 000A8B8E jz 0x000A8BA3
    c.edx = (c.ebx & 0xFF);  // 000A8B90 movzx edx, bl
    c.ecx = 0x4035Cu;  // 000A8B93 mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000A8B9D);  // 000A8B98 call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000A8B9D mov byte ptr [0x00902F7C], bl
loc_000A8BA3:
    c.edi = Pop(c);  // 000A8BA3 pop edi
    c.esi = Pop(c);  // 000A8BA4 pop esi
    c.ebx = Pop(c);  // 000A8BA5 pop ebx
    c.esp = c.ebp;  // 000A8BA6 mov esp, ebp
    c.ebp = Pop(c);  // 000A8BA8 pop ebp
    return Ret(c);  // 000A8BA9 ret
}

// FxOpGrid_DrawQuads (000A8DB0): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written; the texture coordinates those of the cell of the texture's grid that the particle's frame number gives, held to the count of cells
void FxOpGrid_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A8DB0 push ebp
    c.ebp = c.esp;  // 000A8DB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A8DB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1D4u;  // 000A8DB6 sub esp, 0x1D4
    Push(c, c.ebx);  // 000A8DBC push ebx
    Push(c, c.esi);  // 000A8DBD push esi
    Push(c, c.edi);  // 000A8DBE push edi
    c.edi = c.ecx;  // 000A8DBF mov edi, ecx
    c.eax = R32(c.edi);  // 000A8DC1 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000A8DC3 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000A8DC9 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000A8DCC mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000A8DCF shr eax, 0x03
    Push(c, 0x0u);  // 000A8DD2 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000A8DD4 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000A8DD9 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000A8DDA mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000A8DDD push edx
    Push(c, c.eax);  // 000A8DDE push eax
    W32(c.esp + 0x90u, c.edi);  // 000A8DDF mov [esp+0x90], edi
    CallAt(c, 0x0009D5B0, 0x000A8DEB);  // 000A8DE6 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000A8DEB mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000A8DF0 add eax, 0x190
    c.ecx = c.eax;  // 000A8DF5 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A8DF7 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000A8DF9 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A8DFD mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000A8E00 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A8E04 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A8E07 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 000A8E0A mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000A8E0E mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 000A8E12 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000A8E15 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 000A8E17 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A8E1B mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x30u);  // 000A8E1E movaps xmm2, [esp+0x30]
    W32(c.esp + 0x44u, c.ecx);  // 000A8E23 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A8E27 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A8E2A mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000A8E2D mov [esp+0x48], ecx
    c.ecx = c.eax + 0x20u;  // 000A8E31 lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 000A8E34 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 000A8E38 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x40u);  // 000A8E3A movaps xmm4, [esp+0x40]
    W32(c.esp + 0x60u, c.edx);  // 000A8E3F mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A8E43 mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 000A8E46 mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A8E4A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A8E4D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x68u, c.edx);  // 000A8E50 mov [esp+0x68], edx
    c.esp = c.esp + 0x10u;  // 000A8E54 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000A8E57 add eax, 0x30
    c.edx = R32(c.eax);  // 000A8E5A mov edx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 000A8E5C mov [esp+0x5C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A8E60 mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x50u);  // 000A8E63 movaps xmm3, [esp+0x50]
    W32(c.esp + 0x40u, c.edx);  // 000A8E68 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000A8E6C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A8E6F mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 000A8E72 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000A8E76 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000A8E7A mov [esp+0x4C], eax
    c.xmm[5] = M128(c.esp + 0x40u);  // 000A8E7E movaps xmm5, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000A8E83 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000A8E86 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000A8E8A shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000A8E8E movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000A8E91 movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000A8E94 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000A8E98 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000A8E9C shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x50u) = c.xmm[4];  // 000A8EA0 movaps [esp+0x50], xmm4
    c.ecx = R32(c.esp + 0x50u);  // 000A8EA5 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 000A8EA9 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 000A8EAD mov eax, [esp+0x58]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000A8EB1 movaps [esp+0x40], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000A8EB6 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000A8EBA movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000A8EBD shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000A8EC1 shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x30u) = c.xmm[0];  // 000A8EC5 movaps [esp+0x30], xmm0
    M128(c.esp + 0x20u) = c.xmm[2];  // 000A8ECA movaps [esp+0x20], xmm2
    W32(c.esp + 0xE0u, c.ecx);  // 000A8ECF mov [esp+0xE0], ecx
    W32(c.esp + 0xE4u, c.edx);  // 000A8ED6 mov [esp+0xE4], edx
    c.ecx = R32(c.esp + 0x5Cu);  // 000A8EDD mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x40u);  // 000A8EE1 mov edx, [esp+0x40]
    W32(c.esp + 0xECu, c.ecx);  // 000A8EE5 mov [esp+0xEC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000A8EEC mov ecx, [esp+0x48]
    W32(c.esp + 0xE8u, c.eax);  // 000A8EF0 mov [esp+0xE8], eax
    c.eax = R32(c.esp + 0x44u);  // 000A8EF7 mov eax, [esp+0x44]
    W32(c.esp + 0xF0u, c.edx);  // 000A8EFB mov [esp+0xF0], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000A8F02 mov edx, [esp+0x4C]
    W32(c.esp + 0xF8u, c.ecx);  // 000A8F06 mov [esp+0xF8], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000A8F0D mov ecx, [esp+0x34]
    W32(c.esp + 0xF4u, c.eax);  // 000A8F11 mov [esp+0xF4], eax
    c.eax = R32(c.esp + 0x30u);  // 000A8F18 mov eax, [esp+0x30]
    W32(c.esp + 0xFCu, c.edx);  // 000A8F1C mov [esp+0xFC], edx
    c.edx = R32(c.esp + 0x38u);  // 000A8F23 mov edx, [esp+0x38]
    W32(c.esp + 0x104u, c.ecx);  // 000A8F27 mov [esp+0x104], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000A8F2E mov ecx, [esp+0x20]
    W32(c.esp + 0x100u, c.eax);  // 000A8F32 mov [esp+0x100], eax
    c.eax = R32(c.esp + 0x3Cu);  // 000A8F39 mov eax, [esp+0x3C]
    W32(c.esp + 0x108u, c.edx);  // 000A8F3D mov [esp+0x108], edx
    c.edx = R32(c.esp + 0x24u);  // 000A8F44 mov edx, [esp+0x24]
    W32(c.esp + 0x110u, c.ecx);  // 000A8F48 mov [esp+0x110], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000A8F4F mov ecx, [esp+0x2C]
    W32(c.esp + 0x10Cu, c.eax);  // 000A8F53 mov [esp+0x10C], eax
    c.eax = R32(c.esp + 0x28u);  // 000A8F5A mov eax, [esp+0x28]
    W32(c.esp + 0x114u, c.edx);  // 000A8F5E mov [esp+0x114], edx
    W32(c.esp + 0x11Cu, c.ecx);  // 000A8F65 mov [esp+0x11C], ecx
    Push(c, 0x10u);  // 000A8F6C push 0x10
    c.edx = c.esp + 0xE4u;  // 000A8F6E lea edx, [esp+0xE4]
    c.ecx = 0x6u;  // 000A8F75 mov ecx, 0x06
    W32(c.esp + 0x11Cu, c.eax);  // 000A8F7A mov [esp+0x11C], eax
    CallAt(c, 0x003E7490, 0x000A8F86);  // 000A8F81 call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000A8F86 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000A8F8B mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000A8F91 mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000A8F97 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000A8F9F jz 0x000A8FB8
        c.edx = c.esi;  // 000A8FA1 mov edx, esi
        c.ecx = 0x40358u;  // 000A8FA3 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A8FAD);  // 000A8FA8 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A8FAD mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000A8FB2 mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000A8FB8 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.ecx & 0xFF)));  // 000A8FC0 mov byte ptr [esp+0x1B], cl
    if (ua != 0) {  // 000A8FC4 jz 0x000A8FDE
        c.edx = 0u;  // 000A8FC6 xor edx, edx
        c.ecx = 0x4035Cu;  // 000A8FC8 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000A8FD2);  // 000A8FCD call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A8FD2 mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000A8FD7 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000A8FDE mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000A8FE4 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000A8FEA push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000A8FEB mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000A8FF1 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000A8FF7 push ecx
    Push(c, c.edx);  // 000A8FF8 push edx
    Push(c, c.eax);  // 000A8FF9 push eax
    Push(c, 0xFFFFFFAAu);  // 000A8FFA push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000A9001);  // 000A8FFC call 0x0009DB30
    c.ecx = R32(c.edi);  // 000A9001 mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000A9003 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000A9009 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000A900C mov eax, [eax+0x38]
    Push(c, c.edx);  // 000A900F push edx
    Push(c, c.eax);  // 000A9010 push eax
    Push(c, 0xFFFFFFABu);  // 000A9011 push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000A9018);  // 000A9013 call 0x0009DBB0
    Push(c, 0x90A000u);  // 000A9018 push 0x90A000
    CallAt(c, 0x000760C0, 0x000A9022);  // 000A901D call 0x000760C0
    Push(c, 0x909FFCu);  // 000A9022 push 0x909FFC
    CallAt(c, 0x000760A0, 0x000A902C);  // 000A9027 call 0x000760A0
    c.eax = R32(c.edi);  // 000A902C mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000A902E mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000A9031 add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x60u, 0x0u);  // 000A9037 mov dword ptr [esp+0x60], 0x00
    if ((ua & ub) != 0) {  // 000A903F jz 0x000A9063
        c.ecx = c.esp + 0x160u;  // 000A9041 lea ecx, [esp+0x160]
        Push(c, c.ecx);  // 000A9048 push ecx
        c.edx = c.esp + 0x174u;  // 000A9049 lea edx, [esp+0x174]
        Push(c, c.edx);  // 000A9050 push edx
        c.eax = c.esp + 0x98u;  // 000A9051 lea eax, [esp+0x98]
        Push(c, c.eax);  // 000A9058 push eax
        CallAt(c, 0x0009D900, 0x000A905E);  // 000A9059 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000A905E add esp, 0x0C
        goto loc_000A90CF;  // 000A9061 jmp 0x000A90CF
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000A9066 jz 0x000A90A5
        c.ecx = R32(0x90259Cu);  // 000A9068 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000A906E add ecx, 0x250
        c.edx = R32(c.ecx);  // 000A9074 mov edx, [ecx]
        W32(c.esp + 0x90u, c.edx);  // 000A9076 mov [esp+0x90], edx
        c.eax = R32(c.ecx + 0x4u);  // 000A907D mov eax, [ecx+0x04]
        W32(c.esp + 0x94u, c.eax);  // 000A9080 mov [esp+0x94], eax
        c.edx = R32(c.ecx + 0x8u);  // 000A9087 mov edx, [ecx+0x08]
        W32(c.esp + 0x98u, c.edx);  // 000A908A mov [esp+0x98], edx
        c.eax = R32(c.ecx + 0xCu);  // 000A9091 mov eax, [ecx+0x0C]
        W32(c.esp + 0x60u, 0x1u);  // 000A9094 mov dword ptr [esp+0x60], 0x01
        W32(c.esp + 0x9Cu, c.eax);  // 000A909C mov [esp+0x9C], eax
        goto loc_000A90CF;  // 000A90A3 jmp 0x000A90CF
    }
    c.ecx = c.esp + 0x160u;  // 000A90A5 lea ecx, [esp+0x160]
    Push(c, c.ecx);  // 000A90AC push ecx
    c.edx = c.esp + 0x174u;  // 000A90AD lea edx, [esp+0x174]
    Push(c, c.edx);  // 000A90B4 push edx
    c.edx = R32(c.eax + 0x80u);  // 000A90B5 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x98u;  // 000A90BB lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 000A90C2 push ecx
    c.edx = c.edx + 0x10u;  // 000A90C3 add edx, 0x10
    Push(c, c.edx);  // 000A90C6 push edx
    CallAt(c, 0x0009DDB0, 0x000A90CC);  // 000A90C7 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000A90CC add esp, 0x10
loc_000A90CF:
    c.eax = R32(c.edi);  // 000A90CF mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000A90D1 mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000A96A9;  // 000A90D6 jz 0x000A96A9
    Push(c, c.ebx);  // 000A90DC push ebx
    CallAt(c, 0x0009D200, 0x000A90E2);  // 000A90DD call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000A90E2 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000A90E7 mov [esp+0x64], eax
    if (ua == 0) goto loc_000A96A9;  // 000A90EB jz 0x000A96A9
    c.edx = R32(c.edi);  // 000A90F1 mov edx, [edi]
    c.ecx = R32(c.edx + 0x78u);  // 000A90F3 mov ecx, [edx+0x78]
    W32(c.esp + 0x74u, c.ecx);  // 000A90F6 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x80u);  // 000A90FA mov ecx, [edx+0x80]
    LoadSS(c, 0, R32(c.ecx + 0x44u));  // 000A9100 movss xmm0, dword ptr [ecx+0x44]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000A9105 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x40u));  // 000A910B movss xmm0, dword ptr [ecx+0x40]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000A9110 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 000A9116 movss xmm0, dword ptr [ecx+0x48]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 000A911B movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 000A9121 movss xmm0, dword ptr [ecx+0x4C]
    c.ecx = R32(c.edx + 0x70u);  // 000A9126 mov ecx, [edx+0x70]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 000A9129 movss [esp+0x88], xmm0
    c.esi = c.eax + 0x20u;  // 000A9132 lea esi, [eax+0x20]
    W32(c.esp + 0x68u, c.ebx);  // 000A9135 mov [esp+0x68], ebx
    goto loc_000A9146;  // 000A9139 jmp 0x000A9146
loc_000A913B:
    c.edi = R32(c.esp + 0x80u);  // 000A913B mov edi, [esp+0x80]
    c.ecx = R32(c.esp + 0x7Cu);  // 000A9142 mov ecx, [esp+0x7C]
loc_000A9146:
    c.ebx = R32(c.esp + 0x74u);  // 000A9146 mov ebx, [esp+0x74]
    c.eax = c.ecx;  // 000A914A mov eax, ecx
    c.xmm[0] = M128(c.eax);  // 000A914C movups xmm0, [eax]
    c.ecx = c.ecx + c.ebx;  // 000A914F add ecx, ebx
    c.ebx = R32(c.edi);  // 000A9151 mov ebx, [edi]
    c.edx = c.esp + 0x20u;  // 000A9153 lea edx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 000A9157 mov [esp+0x1C], eax
    Push(c, c.edx);  // 000A915B push edx
    c.eax = c.ebx + 0x10u;  // 000A915C lea eax, [ebx+0x10]
    W32(c.esp + 0x80u, c.ecx);  // 000A915F mov [esp+0x80], ecx
    Push(c, c.eax);  // 000A9166 push eax
    c.ecx = c.esp + 0x1D8u;  // 000A9167 lea ecx, [esp+0x1D8]
    Push(c, c.ecx);  // 000A916E push ecx
    M128(c.esp + 0x2Cu) = c.xmm[0];  // 000A916F movaps [esp+0x2C], xmm0
    CallAt(c, 0x00097BA0, 0x000A9179);  // 000A9174 call 0x00097BA0
    c.edi = c.eax;  // 000A9179 mov edi, eax
    c.edx = c.eax;  // 000A917B mov edx, eax
    c.eax = R32(c.edx);  // 000A917D mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000A917F mov ecx, [edx+0x04]
    W32(c.esp + 0x2Cu, c.eax);  // 000A9182 mov [esp+0x2C], eax
    c.eax = R32(c.edx + 0x8u);  // 000A9186 mov eax, [edx+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 000A9189 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000A918D mov ecx, [edx+0x0C]
    c.edx = R32(c.esp + 0x28u);  // 000A9190 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(c.edx + 0x10u));  // 000A9194 movss xmm0, dword ptr [edx+0x10]
    W32(c.esp + 0x34u, c.eax);  // 000A9199 mov [esp+0x34], eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 000A919D movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000A91A3 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp + 0x1CCu;  // 000A91AB lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 000A91B2 push eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 000A91B3 movss [esp+0x68], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 000A91B9 movss [esp+0x64], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 000A91BF movss [esp+0x60], xmm0
    c.xmm[0] = M128(c.esp + 0x60u);  // 000A91C5 movaps xmm0, [esp+0x60]
    c.ebx = c.ebx + 0x60u;  // 000A91CA add ebx, 0x60
    Push(c, c.ebx);  // 000A91CD push ebx
    W32(c.esp + 0x40u, c.ecx);  // 000A91CE mov [esp+0x40], ecx
    M128(c.esp + 0x1D4u) = c.xmm[0];  // 000A91D2 movaps [esp+0x1D4], xmm0
    CallAt(c, 0x000A7670, 0x000A91DF);  // 000A91DA call 0x000A7670
    c.ebx = c.eax;  // 000A91DF mov ebx, eax
    c.eax = R32(c.esp + 0x74u);  // 000A91E1 mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 000A91E5 add esp, 0x14
    if (c.eax == 0) goto loc_000A93E4;  // 000A91EA jz 0x000A93E4
    c.xmm[0] = M128(c.esp + 0x90u);  // 000A91F0 movaps xmm0, [esp+0x90]
    c.xmm[7] = X86Xmm{};  // 000A91F8 xorps xmm7, xmm7
    c.xmm[5] = M128(0x7CA8F0u);  // 000A91FB movaps xmm5, [0x007CA8F0]
    c.ecx = c.edi;  // 000A9202 mov ecx, edi
    c.edx = R32(c.ecx);  // 000A9204 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000A9206 mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.edx);  // 000A9209 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A920D mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 000A9210 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 000A9214 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x1Cu);  // 000A9217 mov ecx, [esp+0x1C]
    c.xmm[2] = M128(c.ecx + 0x24u);  // 000A921B movups xmm2, [ecx+0x24]
    W32(c.esp + 0x3Cu, c.eax);  // 000A921F mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.edx);  // 000A9223 mov [esp+0x38], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000A9227 movaps xmm1, [esp+0x30]
    SubPs(c.xmm[1], c.xmm[0]);  // 000A922C subps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 000A922F movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000A9232 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000A9235 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000A9238 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000A923B shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000A923F shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A9243 addss xmm0, xmm4
    c.xmm[4] = M128(0x7CA8B0u);  // 000A9247 movaps xmm4, [0x007CA8B0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A924E addss xmm0, xmm3
    M128(c.esp + 0x1B0u) = c.xmm[0];  // 000A9252 movaps [esp+0x1B0], xmm0
    LoadSS(c, 3, R32(c.esp + 0x1B0u));  // 000A925A movss xmm3, dword ptr [esp+0x1B0]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000A9266 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x30u) = c.xmm[1];  // 000A926A movaps [esp+0x30], xmm1
    if (EvenParity(ua & ub)) {  // 000A926F jnp 0x000A92C3
        c.xmm[3] = c.xmm[4];  // 000A9271 movaps xmm3, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A9274 andnps xmm3, xmm0
        M128(c.esp + 0xA0u) = c.xmm[3];  // 000A9277 movaps [esp+0xA0], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A927F rsqrtss xmm0, xmm3
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 000A9283 movss [esp+0xA0], xmm0
        c.xmm[0] = M128(c.esp + 0xA0u);  // 000A928C movaps xmm0, [esp+0xA0]
        c.xmm[6] = c.xmm[0];  // 000A9294 movaps xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A9297 mulss xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000A929B mulss xmm6, xmm3
        c.xmm[3] = c.xmm[5];  // 000A929F movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000A92A2 subss xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000A92A6 mulss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7CA900u));  // 000A92AA mulss xmm3, [0x007CA900]
        M128(c.esp + 0x1A0u) = c.xmm[3];  // 000A92B2 movaps [esp+0x1A0], xmm3
        c.eax = c.esp + 0x1A0u;  // 000A92BA lea eax, [esp+0x1A0]
        goto loc_000A92C8;  // 000A92C1 jmp 0x000A92C8
    }
    c.eax = 0x7CA930u;  // 000A92C3 mov eax, 0x7CA930
loc_000A92C8:
    c.edx = R32(c.eax);  // 000A92C8 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000A92CA mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000A92CE mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000A92D1 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000A92D5 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A92D8 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000A92DB mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edx);  // 000A92DF mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000A92E3 movaps xmm0, [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 000A92E8 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000A92EB shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000A92EF mulps xmm2, xmm3
    c.xmm[0] = c.xmm[1];  // 000A92F2 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 000A92F5 shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 000A92F9 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[2];  // 000A92FC movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 000A92FF shufps xmm3, xmm2, 0xC9
    MulPs(c.xmm[1], c.xmm[3]);  // 000A9303 mulps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[0]);  // 000A9306 subps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 000A9309 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 000A930D movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A9310 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000A9313 movaps xmm3, xmm0
    c.xmm[6] = c.xmm[0];  // 000A9316 movaps xmm6, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000A9319 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000A931D shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000A9321 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A9325 addss xmm0, xmm3
    M128(c.esp + 0x180u) = c.xmm[0];  // 000A9329 movaps [esp+0x180], xmm0
    LoadSS(c, 3, R32(c.esp + 0x180u));  // 000A9331 movss xmm3, dword ptr [esp+0x180]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000A933D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A9341 jnp 0x000A9392
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000A9343 andnps xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 000A9346 movaps xmm0, xmm4
        M128(c.esp + 0xA0u) = c.xmm[0];  // 000A9349 movaps [esp+0xA0], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000A9351 rsqrtss xmm3, xmm0
        W32(c.esp + 0xA0u, c.xmm[3].u[0]);  // 000A9355 movss [esp+0xA0], xmm3
        c.xmm[3] = M128(c.esp + 0xA0u);  // 000A935E movaps xmm3, [esp+0xA0]
        c.xmm[4] = c.xmm[3];  // 000A9366 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000A9369 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000A936D mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 000A9371 subss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000A9375 mulss xmm5, xmm3
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x7CA900u));  // 000A9379 mulss xmm5, [0x007CA900]
        M128(c.esp + 0x190u) = c.xmm[5];  // 000A9381 movaps [esp+0x190], xmm5
        c.eax = c.esp + 0x190u;  // 000A9389 lea eax, [esp+0x190]
        goto loc_000A9397;  // 000A9390 jmp 0x000A9397
    }
    c.eax = 0x7CA930u;  // 000A9392 mov eax, 0x7CA930
loc_000A9397:
    c.edx = R32(c.eax);  // 000A9397 mov edx, [eax]
    LoadSS(c, 3, R32(0x909984u));  // 000A9399 movss xmm3, dword ptr [0x00909984]
    W32(c.esp + 0xC0u, c.edx);  // 000A93A1 mov [esp+0xC0], edx
    c.edx = R32(c.eax + 0x4u);  // 000A93A8 mov edx, [eax+0x04]
    W32(c.esp + 0xC4u, c.edx);  // 000A93AB mov [esp+0xC4], edx
    c.edx = R32(c.eax + 0x8u);  // 000A93B2 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A93B5 mov eax, [eax+0x0C]
    W32(c.esp + 0xC8u, c.edx);  // 000A93B8 mov [esp+0xC8], edx
    W32(c.esp + 0xCCu, c.eax);  // 000A93BF mov [esp+0xCC], eax
    c.xmm[0] = M128(c.esp + 0xC0u);  // 000A93C6 movaps xmm0, [esp+0xC0]
    c.xmm[4] = c.xmm[0];  // 000A93CE movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000A93D1 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000A93D5 mulps xmm1, xmm4
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000A93D8 shufps xmm3, xmm3, 0x00
    c.xmm[0] = c.xmm[1];  // 000A93DC movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000A93DF mulps xmm0, xmm3
    goto loc_000A944D;  // 000A93E2 jmp 0x000A944D
loc_000A93E4:
    c.eax = R32(c.esp + 0x1Cu);  // 000A93E4 mov eax, [esp+0x1C]
    c.ecx = c.esp + 0x8Cu;  // 000A93E8 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 000A93EF push ecx
    c.ecx = R32(c.eax + 0x14u);  // 000A93F0 mov ecx, [eax+0x14]
    c.edx = c.esp + 0x88u;  // 000A93F3 lea edx, [esp+0x88]
    Push(c, c.edx);  // 000A93FA push edx
    Push(c, c.ecx);  // 000A93FB push ecx
    CallAt(c, 0x000A06E0, 0x000A9401);  // 000A93FC call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x17Cu);  // 000A9401 movaps xmm0, [esp+0x17C]
    c.xmm[5] = M128(c.esp + 0x16Cu);  // 000A9409 movaps xmm5, [esp+0x16C]
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 000A9411 movss xmm1, dword ptr [esp+0x90]
    LoadSS(c, 3, R32(c.esp + 0x98u));  // 000A941A movss xmm3, dword ptr [esp+0x98]
    c.xmm[7] = X86Xmm{};  // 000A9423 xorps xmm7, xmm7
    c.ecx = R32(c.esp + 0x28u);  // 000A9426 mov ecx, [esp+0x28]
    c.xmm[4] = c.xmm[0];  // 000A942A movaps xmm4, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A942D shufps xmm1, xmm1, 0x00
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000A9431 shufps xmm3, xmm3, 0x00
    c.xmm[2] = c.xmm[5];  // 000A9435 movaps xmm2, xmm5
    MulPs(c.xmm[4], c.xmm[1]);  // 000A9438 mulps xmm4, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 000A943B mulps xmm2, xmm3
    MulPs(c.xmm[5], c.xmm[1]);  // 000A943E mulps xmm5, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000A9441 mulps xmm0, xmm3
    c.esp = c.esp + 0xCu;  // 000A9444 add esp, 0x0C
    AddPs(c.xmm[2], c.xmm[4]);  // 000A9447 addps xmm2, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000A944A subps xmm0, xmm5
loc_000A944D:
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 000A944D movss xmm1, dword ptr [ecx+0x0C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A9452 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 000A9456 mulps xmm2, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A9459 mulps xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 000A945C movss xmm1, dword ptr [ecx+0x18]
    fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
    c.xmm[6] = c.xmm[2];  // 000A9464 movaps xmm6, xmm2
    c.xmm[4] = c.xmm[0];  // 000A9467 movaps xmm4, xmm0
    if (fa > fb) {  // 000A946A jbe 0x000A946F
        c.xmm[1] = c.xmm[7];  // 000A946C movaps xmm1, xmm7
    }
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 000A946F movss xmm0, dword ptr [esp+0x70]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000A9478 jbe 0x000A947D
        c.xmm[1] = c.xmm[0];  // 000A947A movaps xmm1, xmm0
    }
    LoadSS(c, 3, R32(c.esp + 0x78u));  // 000A947D movss xmm3, dword ptr [esp+0x78]
    LoadSS(c, 7, R32(c.esp + 0x88u));  // 000A9483 movss xmm7, dword ptr [esp+0x88]
    c.xmm[0] = c.xmm[1];  // 000A948C movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A948F mulss xmm0, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000A9493 cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000A9497 cvtsi2ss xmm0, eax
    c.xmm[2] = c.xmm[0];  // 000A949B movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 000A949E mulss xmm2, [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A94A4 mulss xmm0, xmm7
    c.xmm[5] = c.xmm[0];  // 000A94A8 movaps xmm5, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 000A94AB cvttss2si edx, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000A94AF cvttss2si eax, xmm1
    c.eax = c.eax - c.edx;  // 000A94B3 sub eax, edx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000A94B5 cvtsi2ss xmm1, eax
    c.ecx = c.edi;  // 000A94B9 mov ecx, edi
    c.edx = R32(c.ecx);  // 000A94BB mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000A94BD mov eax, [ecx+0x04]
    W32(c.esp + 0xB0u, c.edx);  // 000A94C0 mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A94C7 mov edx, [ecx+0x08]
    W32(c.esp + 0xB4u, c.eax);  // 000A94CA mov [esp+0xB4], eax
    c.eax = R32(c.ecx + 0xCu);  // 000A94D1 mov eax, [ecx+0x0C]
    c.ecx = R32(c.edi);  // 000A94D4 mov ecx, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A94D6 mulss xmm1, xmm3
    W32(c.esp + 0xBCu, c.eax);  // 000A94DA mov [esp+0xBC], eax
    c.eax = R32(c.edi + 0x8u);  // 000A94E1 mov eax, [edi+0x08]
    W32(c.esp + 0xB8u, c.edx);  // 000A94E4 mov [esp+0xB8], edx
    c.edx = R32(c.edi + 0x4u);  // 000A94EB mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000A94EE movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[6]);  // 000A94F6 addps xmm0, xmm6
    AddPs(c.xmm[0], c.xmm[4]);  // 000A94F9 addps xmm0, xmm4
    M128(c.esp + 0x150u) = c.xmm[0];  // 000A94FC movaps [esp+0x150], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000A9504 movaps xmm0, [esp+0x20]
    SubPs(c.xmm[0], c.xmm[6]);  // 000A9509 subps xmm0, xmm6
    c.xmm[2] = c.xmm[1];  // 000A950C movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A950F addss xmm2, xmm3
    c.xmm[3] = c.xmm[5];  // 000A9513 movaps xmm3, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 000A9516 addss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 000A951A movaps xmm7, xmm0
    SubPs(c.xmm[0], c.xmm[4]);  // 000A951D subps xmm0, xmm4
    M128(c.esp + 0x140u) = c.xmm[0];  // 000A9520 movaps [esp+0x140], xmm0
    LoadSS(c, 0, R32(c.esp + 0x150u));  // 000A9528 movss xmm0, dword ptr [esp+0x150]
    W32(c.esp + 0xD8u, c.eax);  // 000A9531 mov [esp+0xD8], eax
    c.eax = R32(c.esp + 0x64u);  // 000A9538 mov eax, [esp+0x64]
    W32(c.esp + 0xD0u, c.ecx);  // 000A953C mov [esp+0xD0], ecx
    c.ecx = R32(c.edi + 0xCu);  // 000A9543 mov ecx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000A9546 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x154u));  // 000A954A movss xmm0, dword ptr [esp+0x154]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000A9553 movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x158u));  // 000A9558 movss xmm0, dword ptr [esp+0x158]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000A9561 movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ebx);  // 000A9566 mov [esi-0x14], ebx
    W32(c.esi - 0x10u, c.xmm[1].u[0]);  // 000A9569 movss [esi-0x10], xmm1
    W32(c.esi - 0xCu, c.xmm[5].u[0]);  // 000A956E movss [esi-0x0C], xmm5
    AddPs(c.xmm[7], c.xmm[4]);  // 000A9573 addps xmm7, xmm4
    M128(c.esp + 0x130u) = c.xmm[7];  // 000A9576 movaps [esp+0x130], xmm7
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 000A957E movss xmm0, dword ptr [esp+0x130]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000A9587 movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 000A958C movss xmm0, dword ptr [esp+0x134]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000A9595 movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 000A959A movss xmm0, dword ptr [esp+0x138]
    W32(c.esi, c.xmm[0].u[0]);  // 000A95A3 movss [esi], xmm0
    W32(c.esi + 0x4u, c.ebx);  // 000A95A7 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000A95AA movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[3].u[0]);  // 000A95AF movss [esi+0x0C], xmm3
    W32(c.esp + 0xD4u, c.edx);  // 000A95B4 mov [esp+0xD4], edx
    W32(c.esp + 0xDCu, c.ecx);  // 000A95BB mov [esp+0xDC], ecx
    c.xmm[7] = M128(c.esp + 0xD0u);  // 000A95C2 movaps xmm7, [esp+0xD0]
    AddPs(c.xmm[7], c.xmm[6]);  // 000A95CA addps xmm7, xmm6
    SubPs(c.xmm[7], c.xmm[4]);  // 000A95CD subps xmm7, xmm4
    M128(c.esp + 0x120u) = c.xmm[7];  // 000A95D0 movaps [esp+0x120], xmm7
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 000A95D8 movss xmm0, dword ptr [esp+0x120]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000A95E1 movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 000A95E6 movss xmm0, dword ptr [esp+0x124]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 000A95EF movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 000A95F4 movss xmm0, dword ptr [esp+0x128]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 000A95FD movss [esi+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 000A9602 movss xmm0, dword ptr [esp+0x140]
    W32(c.esi + 0x1Cu, c.ebx);  // 000A960B mov [esi+0x1C], ebx
    W32(c.esi + 0x20u, c.xmm[2].u[0]);  // 000A960E movss [esi+0x20], xmm2
    W32(c.esi + 0x24u, c.xmm[5].u[0]);  // 000A9613 movss [esi+0x24], xmm5
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 000A9618 movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x144u));  // 000A961D movss xmm0, dword ptr [esp+0x144]
    c.eax = c.eax + 0x60u;  // 000A9626 add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000A9629 movss [esi+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 000A962E movss xmm0, dword ptr [esp+0x148]
    W32(c.esp + 0x64u, c.eax);  // 000A9637 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x68u);  // 000A963B mov eax, [esp+0x68]
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 000A963F movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.ebx);  // 000A9644 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.xmm[2].u[0]);  // 000A9647 movss [esi+0x38], xmm2
    W32(c.esi + 0x3Cu, c.xmm[3].u[0]);  // 000A964C movss [esi+0x3C], xmm3
    c.esi = c.esi + 0x60u;  // 000A9651 add esi, 0x60
    c.eax = c.eax - 1u;  // 000A9654 dec eax
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 000A9655 mov [esp+0x68], eax
    if (ua != 0) goto loc_000A913B;  // 000A9659 jnz 0x000A913B
    CallAt(c, 0x0009D240, 0x000A9664);  // 000A965F call 0x0009D240
    c.edx = R32(0x90259Cu);  // 000A9664 mov edx, [0x0090259C]
    c.esi = R32(c.edx + 0x380u);  // 000A966A mov esi, [edx+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000A9676 jz 0x000A968A
        c.edx = c.esi;  // 000A9678 mov edx, esi
        c.ecx = 0x40358u;  // 000A967A mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A9684);  // 000A967F call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000A9684 mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Bu)));  // 000A968A mov bl, byte ptr [esp+0x1B]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000A96A9;  // 000A9694 jz 0x000A96A9
    c.edx = (c.ebx & 0xFF);  // 000A9696 movzx edx, bl
    c.ecx = 0x4035Cu;  // 000A9699 mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000A96A3);  // 000A969E call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000A96A3 mov byte ptr [0x00902F7C], bl
loc_000A96A9:
    c.edi = Pop(c);  // 000A96A9 pop edi
    c.esi = Pop(c);  // 000A96AA pop esi
    c.ebx = Pop(c);  // 000A96AB pop ebx
    c.esp = c.ebp;  // 000A96AC mov esp, ebp
    c.ebp = Pop(c);  // 000A96AE pop ebp
    return Ret(c);  // 000A96AF ret
}

// FxOp1dd_DrawQuads (000A98B0): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written; the texture coordinates those of the cell of the texture's grid that the particle's frame number gives, held to the count of cells
void FxOp1dd_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A98B0 push ebp
    c.ebp = c.esp;  // 000A98B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A98B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1B4u;  // 000A98B6 sub esp, 0x1B4
    Push(c, c.ebx);  // 000A98BC push ebx
    Push(c, c.esi);  // 000A98BD push esi
    Push(c, c.edi);  // 000A98BE push edi
    c.edi = c.ecx;  // 000A98BF mov edi, ecx
    c.eax = R32(c.edi);  // 000A98C1 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000A98C3 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000A98C9 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000A98CC mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000A98CF shr eax, 0x03
    Push(c, 0x0u);  // 000A98D2 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000A98D4 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000A98D9 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000A98DA mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000A98DD push edx
    Push(c, c.eax);  // 000A98DE push eax
    W32(c.esp + 0x90u, c.edi);  // 000A98DF mov [esp+0x90], edi
    CallAt(c, 0x0009D5B0, 0x000A98EB);  // 000A98E6 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000A98EB mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000A98F0 add eax, 0x190
    c.ecx = c.eax;  // 000A98F5 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A98F7 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000A98F9 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A98FD mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000A9900 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A9904 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A9907 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 000A990A mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000A990E mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 000A9912 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000A9915 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 000A9917 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A991B mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x30u);  // 000A991E movaps xmm2, [esp+0x30]
    W32(c.esp + 0x44u, c.ecx);  // 000A9923 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A9927 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A992A mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000A992D mov [esp+0x48], ecx
    c.ecx = c.eax + 0x20u;  // 000A9931 lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 000A9934 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 000A9938 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x40u);  // 000A993A movaps xmm4, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 000A993F mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A9943 mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000A9946 mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A994A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A994D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 000A9950 mov [esp+0x58], edx
    c.esp = c.esp + 0x10u;  // 000A9954 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000A9957 add eax, 0x30
    c.edx = R32(c.eax);  // 000A995A mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 000A995C mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A9960 mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x40u);  // 000A9963 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 000A9968 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 000A996C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A996F mov eax, [eax+0x0C]
    W32(c.esp + 0x54u, c.ecx);  // 000A9972 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 000A9976 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 000A997A mov [esp+0x5C], eax
    c.xmm[5] = M128(c.esp + 0x50u);  // 000A997E movaps xmm5, [esp+0x50]
    c.xmm[0] = c.xmm[2];  // 000A9983 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000A9986 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000A998A shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000A998E movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000A9991 movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000A9994 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000A9998 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000A999C shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x40u) = c.xmm[4];  // 000A99A0 movaps [esp+0x40], xmm4
    c.ecx = R32(c.esp + 0x40u);  // 000A99A5 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 000A99A9 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 000A99AD mov eax, [esp+0x48]
    M128(c.esp + 0x50u) = c.xmm[0];  // 000A99B1 movaps [esp+0x50], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000A99B6 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000A99BA movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000A99BD shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000A99C1 shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x30u) = c.xmm[0];  // 000A99C5 movaps [esp+0x30], xmm0
    M128(c.esp + 0x20u) = c.xmm[2];  // 000A99CA movaps [esp+0x20], xmm2
    W32(c.esp + 0xD0u, c.ecx);  // 000A99CF mov [esp+0xD0], ecx
    W32(c.esp + 0xD4u, c.edx);  // 000A99D6 mov [esp+0xD4], edx
    c.ecx = R32(c.esp + 0x4Cu);  // 000A99DD mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 000A99E1 mov edx, [esp+0x50]
    W32(c.esp + 0xDCu, c.ecx);  // 000A99E5 mov [esp+0xDC], ecx
    c.ecx = R32(c.esp + 0x58u);  // 000A99EC mov ecx, [esp+0x58]
    W32(c.esp + 0xD8u, c.eax);  // 000A99F0 mov [esp+0xD8], eax
    c.eax = R32(c.esp + 0x54u);  // 000A99F7 mov eax, [esp+0x54]
    W32(c.esp + 0xE0u, c.edx);  // 000A99FB mov [esp+0xE0], edx
    c.edx = R32(c.esp + 0x5Cu);  // 000A9A02 mov edx, [esp+0x5C]
    W32(c.esp + 0xE8u, c.ecx);  // 000A9A06 mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000A9A0D mov ecx, [esp+0x34]
    W32(c.esp + 0xE4u, c.eax);  // 000A9A11 mov [esp+0xE4], eax
    c.eax = R32(c.esp + 0x30u);  // 000A9A18 mov eax, [esp+0x30]
    W32(c.esp + 0xECu, c.edx);  // 000A9A1C mov [esp+0xEC], edx
    c.edx = R32(c.esp + 0x38u);  // 000A9A23 mov edx, [esp+0x38]
    W32(c.esp + 0xF4u, c.ecx);  // 000A9A27 mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000A9A2E mov ecx, [esp+0x20]
    W32(c.esp + 0xF0u, c.eax);  // 000A9A32 mov [esp+0xF0], eax
    c.eax = R32(c.esp + 0x3Cu);  // 000A9A39 mov eax, [esp+0x3C]
    W32(c.esp + 0xF8u, c.edx);  // 000A9A3D mov [esp+0xF8], edx
    c.edx = R32(c.esp + 0x24u);  // 000A9A44 mov edx, [esp+0x24]
    W32(c.esp + 0x100u, c.ecx);  // 000A9A48 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000A9A4F mov ecx, [esp+0x2C]
    W32(c.esp + 0xFCu, c.eax);  // 000A9A53 mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x28u);  // 000A9A5A mov eax, [esp+0x28]
    W32(c.esp + 0x104u, c.edx);  // 000A9A5E mov [esp+0x104], edx
    W32(c.esp + 0x10Cu, c.ecx);  // 000A9A65 mov [esp+0x10C], ecx
    Push(c, 0x10u);  // 000A9A6C push 0x10
    c.edx = c.esp + 0xD4u;  // 000A9A6E lea edx, [esp+0xD4]
    c.ecx = 0x6u;  // 000A9A75 mov ecx, 0x06
    W32(c.esp + 0x10Cu, c.eax);  // 000A9A7A mov [esp+0x10C], eax
    CallAt(c, 0x003E7490, 0x000A9A86);  // 000A9A81 call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000A9A86 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000A9A8B mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000A9A91 mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000A9A97 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000A9A9F jz 0x000A9AB8
        c.edx = c.esi;  // 000A9AA1 mov edx, esi
        c.ecx = 0x40358u;  // 000A9AA3 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000A9AAD);  // 000A9AA8 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A9AAD mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000A9AB2 mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000A9AB8 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.ecx & 0xFF)));  // 000A9AC0 mov byte ptr [esp+0x1B], cl
    if (ua != 0) {  // 000A9AC4 jz 0x000A9ADE
        c.edx = 0u;  // 000A9AC6 xor edx, edx
        c.ecx = 0x4035Cu;  // 000A9AC8 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000A9AD2);  // 000A9ACD call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000A9AD2 mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000A9AD7 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000A9ADE mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000A9AE4 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000A9AEA push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000A9AEB mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000A9AF1 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000A9AF7 push ecx
    Push(c, c.edx);  // 000A9AF8 push edx
    Push(c, c.eax);  // 000A9AF9 push eax
    Push(c, 0xFFFFFFAAu);  // 000A9AFA push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000A9B01);  // 000A9AFC call 0x0009DB30
    c.ecx = R32(c.edi);  // 000A9B01 mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000A9B03 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000A9B09 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000A9B0C mov eax, [eax+0x38]
    Push(c, c.edx);  // 000A9B0F push edx
    Push(c, c.eax);  // 000A9B10 push eax
    Push(c, 0xFFFFFFABu);  // 000A9B11 push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000A9B18);  // 000A9B13 call 0x0009DBB0
    Push(c, 0x909FB0u);  // 000A9B18 push 0x909FB0
    CallAt(c, 0x000760C0, 0x000A9B22);  // 000A9B1D call 0x000760C0
    Push(c, 0x909FACu);  // 000A9B22 push 0x909FAC
    CallAt(c, 0x000760A0, 0x000A9B2C);  // 000A9B27 call 0x000760A0
    c.eax = R32(c.edi);  // 000A9B2C mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000A9B2E mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000A9B31 add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x60u, 0x0u);  // 000A9B37 mov dword ptr [esp+0x60], 0x00
    if ((ua & ub) != 0) {  // 000A9B3F jz 0x000A9B63
        c.ecx = c.esp + 0x150u;  // 000A9B41 lea ecx, [esp+0x150]
        Push(c, c.ecx);  // 000A9B48 push ecx
        c.edx = c.esp + 0x164u;  // 000A9B49 lea edx, [esp+0x164]
        Push(c, c.edx);  // 000A9B50 push edx
        c.eax = c.esp + 0x98u;  // 000A9B51 lea eax, [esp+0x98]
        Push(c, c.eax);  // 000A9B58 push eax
        CallAt(c, 0x0009D900, 0x000A9B5E);  // 000A9B59 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000A9B5E add esp, 0x0C
        goto loc_000A9BCF;  // 000A9B61 jmp 0x000A9BCF
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000A9B66 jz 0x000A9BA5
        c.ecx = R32(0x90259Cu);  // 000A9B68 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000A9B6E add ecx, 0x250
        c.edx = R32(c.ecx);  // 000A9B74 mov edx, [ecx]
        W32(c.esp + 0x90u, c.edx);  // 000A9B76 mov [esp+0x90], edx
        c.eax = R32(c.ecx + 0x4u);  // 000A9B7D mov eax, [ecx+0x04]
        W32(c.esp + 0x94u, c.eax);  // 000A9B80 mov [esp+0x94], eax
        c.edx = R32(c.ecx + 0x8u);  // 000A9B87 mov edx, [ecx+0x08]
        W32(c.esp + 0x98u, c.edx);  // 000A9B8A mov [esp+0x98], edx
        c.eax = R32(c.ecx + 0xCu);  // 000A9B91 mov eax, [ecx+0x0C]
        W32(c.esp + 0x60u, 0x1u);  // 000A9B94 mov dword ptr [esp+0x60], 0x01
        W32(c.esp + 0x9Cu, c.eax);  // 000A9B9C mov [esp+0x9C], eax
        goto loc_000A9BCF;  // 000A9BA3 jmp 0x000A9BCF
    }
    c.ecx = c.esp + 0x150u;  // 000A9BA5 lea ecx, [esp+0x150]
    Push(c, c.ecx);  // 000A9BAC push ecx
    c.edx = c.esp + 0x164u;  // 000A9BAD lea edx, [esp+0x164]
    Push(c, c.edx);  // 000A9BB4 push edx
    c.edx = R32(c.eax + 0x80u);  // 000A9BB5 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x98u;  // 000A9BBB lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 000A9BC2 push ecx
    c.edx = c.edx + 0x10u;  // 000A9BC3 add edx, 0x10
    Push(c, c.edx);  // 000A9BC6 push edx
    CallAt(c, 0x0009DDB0, 0x000A9BCC);  // 000A9BC7 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000A9BCC add esp, 0x10
loc_000A9BCF:
    c.eax = R32(c.edi);  // 000A9BCF mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000A9BD1 mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000AA16D;  // 000A9BD6 jz 0x000AA16D
    Push(c, c.ebx);  // 000A9BDC push ebx
    CallAt(c, 0x0009D200, 0x000A9BE2);  // 000A9BDD call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000A9BE2 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000A9BE7 mov [esp+0x64], eax
    if (ua == 0) goto loc_000AA16D;  // 000A9BEB jz 0x000AA16D
    c.edx = R32(c.edi);  // 000A9BF1 mov edx, [edi]
    c.ecx = R32(c.edx + 0x78u);  // 000A9BF3 mov ecx, [edx+0x78]
    W32(c.esp + 0x74u, c.ecx);  // 000A9BF6 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x80u);  // 000A9BFA mov ecx, [edx+0x80]
    LoadSS(c, 0, R32(c.ecx + 0x44u));  // 000A9C00 movss xmm0, dword ptr [ecx+0x44]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000A9C05 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x40u));  // 000A9C0B movss xmm0, dword ptr [ecx+0x40]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000A9C10 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 000A9C16 movss xmm0, dword ptr [ecx+0x48]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 000A9C1B movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 000A9C21 movss xmm0, dword ptr [ecx+0x4C]
    c.ecx = R32(c.edx + 0x70u);  // 000A9C26 mov ecx, [edx+0x70]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 000A9C29 movss [esp+0x88], xmm0
    c.esi = c.eax + 0x20u;  // 000A9C32 lea esi, [eax+0x20]
    W32(c.esp + 0x68u, c.ebx);  // 000A9C35 mov [esp+0x68], ebx
    goto loc_000A9C46;  // 000A9C39 jmp 0x000A9C46
loc_000A9C3B:
    c.edi = R32(c.esp + 0x80u);  // 000A9C3B mov edi, [esp+0x80]
    c.ecx = R32(c.esp + 0x7Cu);  // 000A9C42 mov ecx, [esp+0x7C]
loc_000A9C46:
    c.edx = R32(c.esp + 0x74u);  // 000A9C46 mov edx, [esp+0x74]
    c.ebx = R32(c.edi);  // 000A9C4A mov ebx, [edi]
    c.eax = c.ecx;  // 000A9C4C mov eax, ecx
    c.xmm[0] = M128(c.eax);  // 000A9C4E movups xmm0, [eax]
    c.ecx = c.ecx + c.edx;  // 000A9C51 add ecx, edx
    c.edx = c.esp + 0x20u;  // 000A9C53 lea edx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 000A9C57 mov [esp+0x1C], eax
    Push(c, c.edx);  // 000A9C5B push edx
    c.eax = c.ebx + 0x10u;  // 000A9C5C lea eax, [ebx+0x10]
    W32(c.esp + 0x80u, c.ecx);  // 000A9C5F mov [esp+0x80], ecx
    Push(c, c.eax);  // 000A9C66 push eax
    c.ecx = c.esp + 0x1B8u;  // 000A9C67 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 000A9C6E push ecx
    M128(c.esp + 0x2Cu) = c.xmm[0];  // 000A9C6F movaps [esp+0x2C], xmm0
    CallAt(c, 0x00097BA0, 0x000A9C79);  // 000A9C74 call 0x00097BA0
    c.edi = c.eax;  // 000A9C79 mov edi, eax
    c.edx = c.eax;  // 000A9C7B mov edx, eax
    c.eax = R32(c.edx);  // 000A9C7D mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000A9C7F mov ecx, [edx+0x04]
    W32(c.esp + 0x2Cu, c.eax);  // 000A9C82 mov [esp+0x2C], eax
    c.eax = R32(c.edx + 0x8u);  // 000A9C86 mov eax, [edx+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 000A9C89 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000A9C8D mov ecx, [edx+0x0C]
    c.edx = R32(c.esp + 0x28u);  // 000A9C90 mov edx, [esp+0x28]
    c.edx = c.edx + 0x10u;  // 000A9C94 add edx, 0x10
    Push(c, c.edx);  // 000A9C97 push edx
    c.ebx = c.ebx + 0x60u;  // 000A9C98 add ebx, 0x60
    Push(c, c.ebx);  // 000A9C9B push ebx
    W32(c.esp + 0x3Cu, c.eax);  // 000A9C9C mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 000A9CA0 mov [esp+0x40], ecx
    CallAt(c, 0x000A7670, 0x000A9CA9);  // 000A9CA4 call 0x000A7670
    c.ebx = c.eax;  // 000A9CA9 mov ebx, eax
    c.eax = R32(c.esp + 0x74u);  // 000A9CAB mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 000A9CAF add esp, 0x14
    if (c.eax == 0) goto loc_000A9E9F;  // 000A9CB4 jz 0x000A9E9F
    c.xmm[0] = M128(c.esp + 0x90u);  // 000A9CBA movaps xmm0, [esp+0x90]
    c.xmm[7] = X86Xmm{};  // 000A9CC2 xorps xmm7, xmm7
    c.xmm[5] = M128(0x7CAB40u);  // 000A9CC5 movaps xmm5, [0x007CAB40]
    c.eax = c.edi;  // 000A9CCC mov eax, edi
    c.ecx = R32(c.eax);  // 000A9CCE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A9CD0 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000A9CD3 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A9CD7 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000A9CDA mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000A9CDE mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000A9CE1 mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000A9CE5 mov ecx, [esp+0x1C]
    c.xmm[2] = M128(c.ecx + 0x34u);  // 000A9CE9 movups xmm2, [ecx+0x34]
    W32(c.esp + 0x3Cu, c.edx);  // 000A9CED mov [esp+0x3C], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000A9CF1 movaps xmm1, [esp+0x30]
    SubPs(c.xmm[1], c.xmm[0]);  // 000A9CF6 subps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 000A9CF9 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000A9CFC mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000A9CFF movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000A9D02 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000A9D05 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000A9D09 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A9D0D addss xmm0, xmm4
    c.xmm[4] = M128(0x7CAB00u);  // 000A9D11 movaps xmm4, [0x007CAB00]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A9D18 addss xmm0, xmm3
    M128(c.esp + 0x1A0u) = c.xmm[0];  // 000A9D1C movaps [esp+0x1A0], xmm0
    LoadSS(c, 3, R32(c.esp + 0x1A0u));  // 000A9D24 movss xmm3, dword ptr [esp+0x1A0]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000A9D30 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x30u) = c.xmm[1];  // 000A9D34 movaps [esp+0x30], xmm1
    if (EvenParity(ua & ub)) {  // 000A9D39 jnp 0x000A9D8D
        c.xmm[3] = c.xmm[4];  // 000A9D3B movaps xmm3, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A9D3E andnps xmm3, xmm0
        M128(c.esp + 0xA0u) = c.xmm[3];  // 000A9D41 movaps [esp+0xA0], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A9D49 rsqrtss xmm0, xmm3
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 000A9D4D movss [esp+0xA0], xmm0
        c.xmm[0] = M128(c.esp + 0xA0u);  // 000A9D56 movaps xmm0, [esp+0xA0]
        c.xmm[6] = c.xmm[0];  // 000A9D5E movaps xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000A9D61 mulss xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000A9D65 mulss xmm6, xmm3
        c.xmm[3] = c.xmm[5];  // 000A9D69 movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000A9D6C subss xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000A9D70 mulss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7CAB50u));  // 000A9D74 mulss xmm3, [0x007CAB50]
        M128(c.esp + 0x190u) = c.xmm[3];  // 000A9D7C movaps [esp+0x190], xmm3
        c.eax = c.esp + 0x190u;  // 000A9D84 lea eax, [esp+0x190]
        goto loc_000A9D92;  // 000A9D8B jmp 0x000A9D92
    }
    c.eax = 0x7CAB80u;  // 000A9D8D mov eax, 0x7CAB80
loc_000A9D92:
    c.edx = R32(c.eax);  // 000A9D92 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000A9D94 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000A9D98 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000A9D9B mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000A9D9F mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A9DA2 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000A9DA5 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edx);  // 000A9DA9 mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000A9DAD movaps xmm0, [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 000A9DB2 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000A9DB5 shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000A9DB9 mulps xmm2, xmm3
    c.xmm[0] = c.xmm[1];  // 000A9DBC movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 000A9DBF shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 000A9DC3 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[2];  // 000A9DC6 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 000A9DC9 shufps xmm3, xmm2, 0xC9
    MulPs(c.xmm[1], c.xmm[3]);  // 000A9DCD mulps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[0]);  // 000A9DD0 subps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 000A9DD3 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 000A9DD7 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000A9DDA mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000A9DDD movaps xmm3, xmm0
    c.xmm[6] = c.xmm[0];  // 000A9DE0 movaps xmm6, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000A9DE3 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000A9DE7 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000A9DEB addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A9DEF addss xmm0, xmm3
    M128(c.esp + 0x170u) = c.xmm[0];  // 000A9DF3 movaps [esp+0x170], xmm0
    LoadSS(c, 3, R32(c.esp + 0x170u));  // 000A9DFB movss xmm3, dword ptr [esp+0x170]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000A9E07 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A9E0B jnp 0x000A9E5C
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000A9E0D andnps xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 000A9E10 movaps xmm0, xmm4
        M128(c.esp + 0xA0u) = c.xmm[0];  // 000A9E13 movaps [esp+0xA0], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000A9E1B rsqrtss xmm3, xmm0
        W32(c.esp + 0xA0u, c.xmm[3].u[0]);  // 000A9E1F movss [esp+0xA0], xmm3
        c.xmm[3] = M128(c.esp + 0xA0u);  // 000A9E28 movaps xmm3, [esp+0xA0]
        c.xmm[4] = c.xmm[3];  // 000A9E30 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000A9E33 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000A9E37 mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 000A9E3B subss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000A9E3F mulss xmm5, xmm3
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x7CAB50u));  // 000A9E43 mulss xmm5, [0x007CAB50]
        M128(c.esp + 0x180u) = c.xmm[5];  // 000A9E4B movaps [esp+0x180], xmm5
        c.eax = c.esp + 0x180u;  // 000A9E53 lea eax, [esp+0x180]
        goto loc_000A9E61;  // 000A9E5A jmp 0x000A9E61
    }
    c.eax = 0x7CAB80u;  // 000A9E5C mov eax, 0x7CAB80
loc_000A9E61:
    c.edx = R32(c.eax);  // 000A9E61 mov edx, [eax]
    LoadSS(c, 3, R32(0x909984u));  // 000A9E63 movss xmm3, dword ptr [0x00909984]
    W32(c.esp + 0x50u, c.edx);  // 000A9E6B mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 000A9E6F mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000A9E72 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 000A9E76 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A9E79 mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 000A9E7C mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 000A9E80 mov [esp+0x5C], eax
    c.xmm[0] = M128(c.esp + 0x50u);  // 000A9E84 movaps xmm0, [esp+0x50]
    c.xmm[4] = c.xmm[0];  // 000A9E89 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000A9E8C shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000A9E90 mulps xmm1, xmm4
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000A9E93 shufps xmm3, xmm3, 0x00
    c.xmm[0] = c.xmm[1];  // 000A9E97 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000A9E9A mulps xmm0, xmm3
    goto loc_000A9F08;  // 000A9E9D jmp 0x000A9F08
loc_000A9E9F:
    c.eax = R32(c.esp + 0x1Cu);  // 000A9E9F mov eax, [esp+0x1C]
    c.ecx = c.esp + 0x8Cu;  // 000A9EA3 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 000A9EAA push ecx
    c.ecx = R32(c.eax + 0x20u);  // 000A9EAB mov ecx, [eax+0x20]
    c.edx = c.esp + 0x88u;  // 000A9EAE lea edx, [esp+0x88]
    Push(c, c.edx);  // 000A9EB5 push edx
    Push(c, c.ecx);  // 000A9EB6 push ecx
    CallAt(c, 0x000A06E0, 0x000A9EBC);  // 000A9EB7 call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x16Cu);  // 000A9EBC movaps xmm0, [esp+0x16C]
    c.xmm[5] = M128(c.esp + 0x15Cu);  // 000A9EC4 movaps xmm5, [esp+0x15C]
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 000A9ECC movss xmm1, dword ptr [esp+0x90]
    LoadSS(c, 3, R32(c.esp + 0x98u));  // 000A9ED5 movss xmm3, dword ptr [esp+0x98]
    c.xmm[7] = X86Xmm{};  // 000A9EDE xorps xmm7, xmm7
    c.ecx = R32(c.esp + 0x28u);  // 000A9EE1 mov ecx, [esp+0x28]
    c.xmm[4] = c.xmm[0];  // 000A9EE5 movaps xmm4, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A9EE8 shufps xmm1, xmm1, 0x00
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000A9EEC shufps xmm3, xmm3, 0x00
    c.xmm[2] = c.xmm[5];  // 000A9EF0 movaps xmm2, xmm5
    MulPs(c.xmm[4], c.xmm[1]);  // 000A9EF3 mulps xmm4, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 000A9EF6 mulps xmm2, xmm3
    MulPs(c.xmm[5], c.xmm[1]);  // 000A9EF9 mulps xmm5, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000A9EFC mulps xmm0, xmm3
    c.esp = c.esp + 0xCu;  // 000A9EFF add esp, 0x0C
    AddPs(c.xmm[2], c.xmm[4]);  // 000A9F02 addps xmm2, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000A9F05 subps xmm0, xmm5
loc_000A9F08:
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 000A9F08 movss xmm1, dword ptr [ecx+0x24]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A9F0D shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 000A9F11 mulps xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 000A9F14 movss xmm1, dword ptr [ecx+0x0C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000A9F19 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000A9F1D mulps xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 000A9F20 movss xmm1, dword ptr [ecx+0x28]
    fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
    c.xmm[6] = c.xmm[2];  // 000A9F28 movaps xmm6, xmm2
    c.xmm[4] = c.xmm[0];  // 000A9F2B movaps xmm4, xmm0
    if (fa > fb) {  // 000A9F2E jbe 0x000A9F33
        c.xmm[1] = c.xmm[7];  // 000A9F30 movaps xmm1, xmm7
    }
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 000A9F33 movss xmm0, dword ptr [esp+0x70]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000A9F3C jbe 0x000A9F41
        c.xmm[1] = c.xmm[0];  // 000A9F3E movaps xmm1, xmm0
    }
    LoadSS(c, 3, R32(c.esp + 0x78u));  // 000A9F41 movss xmm3, dword ptr [esp+0x78]
    LoadSS(c, 7, R32(c.esp + 0x88u));  // 000A9F47 movss xmm7, dword ptr [esp+0x88]
    c.xmm[0] = c.xmm[1];  // 000A9F50 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A9F53 mulss xmm0, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000A9F57 cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000A9F5B cvtsi2ss xmm0, eax
    c.xmm[2] = c.xmm[0];  // 000A9F5F movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 000A9F62 mulss xmm2, [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000A9F68 mulss xmm0, xmm7
    c.xmm[5] = c.xmm[0];  // 000A9F6C movaps xmm5, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 000A9F6F cvttss2si edx, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000A9F73 cvttss2si eax, xmm1
    c.eax = c.eax - c.edx;  // 000A9F77 sub eax, edx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000A9F79 cvtsi2ss xmm1, eax
    c.ecx = c.edi;  // 000A9F7D mov ecx, edi
    c.edx = R32(c.ecx);  // 000A9F7F mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000A9F81 mov eax, [ecx+0x04]
    W32(c.esp + 0xB0u, c.edx);  // 000A9F84 mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A9F8B mov edx, [ecx+0x08]
    W32(c.esp + 0xB4u, c.eax);  // 000A9F8E mov [esp+0xB4], eax
    c.eax = R32(c.ecx + 0xCu);  // 000A9F95 mov eax, [ecx+0x0C]
    c.ecx = R32(c.edi);  // 000A9F98 mov ecx, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A9F9A mulss xmm1, xmm3
    W32(c.esp + 0xBCu, c.eax);  // 000A9F9E mov [esp+0xBC], eax
    c.eax = R32(c.edi + 0x8u);  // 000A9FA5 mov eax, [edi+0x08]
    W32(c.esp + 0xB8u, c.edx);  // 000A9FA8 mov [esp+0xB8], edx
    c.edx = R32(c.edi + 0x4u);  // 000A9FAF mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000A9FB2 movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[6]);  // 000A9FBA addps xmm0, xmm6
    AddPs(c.xmm[0], c.xmm[4]);  // 000A9FBD addps xmm0, xmm4
    M128(c.esp + 0x140u) = c.xmm[0];  // 000A9FC0 movaps [esp+0x140], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000A9FC8 movaps xmm0, [esp+0x20]
    SubPs(c.xmm[0], c.xmm[6]);  // 000A9FCD subps xmm0, xmm6
    c.xmm[2] = c.xmm[1];  // 000A9FD0 movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A9FD3 addss xmm2, xmm3
    c.xmm[3] = c.xmm[5];  // 000A9FD7 movaps xmm3, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 000A9FDA addss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 000A9FDE movaps xmm7, xmm0
    SubPs(c.xmm[0], c.xmm[4]);  // 000A9FE1 subps xmm0, xmm4
    M128(c.esp + 0x130u) = c.xmm[0];  // 000A9FE4 movaps [esp+0x130], xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 000A9FEC movss xmm0, dword ptr [esp+0x140]
    W32(c.esp + 0xC8u, c.eax);  // 000A9FF5 mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x64u);  // 000A9FFC mov eax, [esp+0x64]
    W32(c.esp + 0xC0u, c.ecx);  // 000AA000 mov [esp+0xC0], ecx
    c.ecx = R32(c.edi + 0xCu);  // 000AA007 mov ecx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000AA00A movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x144u));  // 000AA00E movss xmm0, dword ptr [esp+0x144]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000AA017 movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 000AA01C movss xmm0, dword ptr [esp+0x148]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000AA025 movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ebx);  // 000AA02A mov [esi-0x14], ebx
    W32(c.esi - 0x10u, c.xmm[1].u[0]);  // 000AA02D movss [esi-0x10], xmm1
    W32(c.esi - 0xCu, c.xmm[5].u[0]);  // 000AA032 movss [esi-0x0C], xmm5
    AddPs(c.xmm[7], c.xmm[4]);  // 000AA037 addps xmm7, xmm4
    M128(c.esp + 0x120u) = c.xmm[7];  // 000AA03A movaps [esp+0x120], xmm7
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 000AA042 movss xmm0, dword ptr [esp+0x120]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000AA04B movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 000AA050 movss xmm0, dword ptr [esp+0x124]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000AA059 movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 000AA05E movss xmm0, dword ptr [esp+0x128]
    W32(c.esi, c.xmm[0].u[0]);  // 000AA067 movss [esi], xmm0
    W32(c.esi + 0x4u, c.ebx);  // 000AA06B mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000AA06E movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[3].u[0]);  // 000AA073 movss [esi+0x0C], xmm3
    W32(c.esp + 0xC4u, c.edx);  // 000AA078 mov [esp+0xC4], edx
    W32(c.esp + 0xCCu, c.ecx);  // 000AA07F mov [esp+0xCC], ecx
    c.xmm[7] = M128(c.esp + 0xC0u);  // 000AA086 movaps xmm7, [esp+0xC0]
    AddPs(c.xmm[7], c.xmm[6]);  // 000AA08E addps xmm7, xmm6
    SubPs(c.xmm[7], c.xmm[4]);  // 000AA091 subps xmm7, xmm4
    M128(c.esp + 0x110u) = c.xmm[7];  // 000AA094 movaps [esp+0x110], xmm7
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 000AA09C movss xmm0, dword ptr [esp+0x110]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000AA0A5 movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 000AA0AA movss xmm0, dword ptr [esp+0x114]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 000AA0B3 movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 000AA0B8 movss xmm0, dword ptr [esp+0x118]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 000AA0C1 movss [esi+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 000AA0C6 movss xmm0, dword ptr [esp+0x130]
    W32(c.esi + 0x1Cu, c.ebx);  // 000AA0CF mov [esi+0x1C], ebx
    W32(c.esi + 0x20u, c.xmm[2].u[0]);  // 000AA0D2 movss [esi+0x20], xmm2
    W32(c.esi + 0x24u, c.xmm[5].u[0]);  // 000AA0D7 movss [esi+0x24], xmm5
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 000AA0DC movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 000AA0E1 movss xmm0, dword ptr [esp+0x134]
    c.eax = c.eax + 0x60u;  // 000AA0EA add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000AA0ED movss [esi+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 000AA0F2 movss xmm0, dword ptr [esp+0x138]
    W32(c.esp + 0x64u, c.eax);  // 000AA0FB mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x68u);  // 000AA0FF mov eax, [esp+0x68]
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 000AA103 movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.ebx);  // 000AA108 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.xmm[2].u[0]);  // 000AA10B movss [esi+0x38], xmm2
    W32(c.esi + 0x3Cu, c.xmm[3].u[0]);  // 000AA110 movss [esi+0x3C], xmm3
    c.esi = c.esi + 0x60u;  // 000AA115 add esi, 0x60
    c.eax = c.eax - 1u;  // 000AA118 dec eax
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 000AA119 mov [esp+0x68], eax
    if (ua != 0) goto loc_000A9C3B;  // 000AA11D jnz 0x000A9C3B
    CallAt(c, 0x0009D240, 0x000AA128);  // 000AA123 call 0x0009D240
    c.edx = R32(0x90259Cu);  // 000AA128 mov edx, [0x0090259C]
    c.esi = R32(c.edx + 0x380u);  // 000AA12E mov esi, [edx+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000AA13A jz 0x000AA14E
        c.edx = c.esi;  // 000AA13C mov edx, esi
        c.ecx = 0x40358u;  // 000AA13E mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AA148);  // 000AA143 call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000AA148 mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Bu)));  // 000AA14E mov bl, byte ptr [esp+0x1B]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000AA16D;  // 000AA158 jz 0x000AA16D
    c.edx = (c.ebx & 0xFF);  // 000AA15A movzx edx, bl
    c.ecx = 0x4035Cu;  // 000AA15D mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000AA167);  // 000AA162 call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000AA167 mov byte ptr [0x00902F7C], bl
loc_000AA16D:
    c.edi = Pop(c);  // 000AA16D pop edi
    c.esi = Pop(c);  // 000AA16E pop esi
    c.ebx = Pop(c);  // 000AA16F pop ebx
    c.esp = c.ebp;  // 000AA170 mov esp, ebp
    c.ebp = Pop(c);  // 000AA172 pop ebp
    return Ret(c);  // 000AA173 ret
}

// FxOp9d5_DrawQuads (000AA380): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written; the texture coordinates those of the cell of the texture's grid that the particle's frame number gives, held to the count of cells
void FxOp9d5_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000AA380 push ebp
    c.ebp = c.esp;  // 000AA381 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AA383 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1D4u;  // 000AA386 sub esp, 0x1D4
    Push(c, c.ebx);  // 000AA38C push ebx
    Push(c, c.esi);  // 000AA38D push esi
    Push(c, c.edi);  // 000AA38E push edi
    c.edi = c.ecx;  // 000AA38F mov edi, ecx
    c.eax = R32(c.edi);  // 000AA391 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000AA393 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000AA399 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000AA39C mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000AA39F shr eax, 0x03
    Push(c, 0x0u);  // 000AA3A2 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000AA3A4 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000AA3A9 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000AA3AA mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000AA3AD push edx
    Push(c, c.eax);  // 000AA3AE push eax
    W32(c.esp + 0x90u, c.edi);  // 000AA3AF mov [esp+0x90], edi
    CallAt(c, 0x0009D5B0, 0x000AA3BB);  // 000AA3B6 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000AA3BB mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000AA3C0 add eax, 0x190
    c.ecx = c.eax;  // 000AA3C5 mov ecx, eax
    c.edx = R32(c.ecx);  // 000AA3C7 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000AA3C9 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AA3CD mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000AA3D0 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AA3D4 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AA3D7 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 000AA3DA mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000AA3DE mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 000AA3E2 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000AA3E5 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 000AA3E7 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AA3EB mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x30u);  // 000AA3EE movaps xmm2, [esp+0x30]
    W32(c.esp + 0x44u, c.ecx);  // 000AA3F3 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AA3F7 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AA3FA mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000AA3FD mov [esp+0x48], ecx
    c.ecx = c.eax + 0x20u;  // 000AA401 lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 000AA404 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 000AA408 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x40u);  // 000AA40A movaps xmm4, [esp+0x40]
    W32(c.esp + 0x60u, c.edx);  // 000AA40F mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AA413 mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 000AA416 mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AA41A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AA41D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x68u, c.edx);  // 000AA420 mov [esp+0x68], edx
    c.esp = c.esp + 0x10u;  // 000AA424 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000AA427 add eax, 0x30
    c.edx = R32(c.eax);  // 000AA42A mov edx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 000AA42C mov [esp+0x5C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AA430 mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x50u);  // 000AA433 movaps xmm3, [esp+0x50]
    W32(c.esp + 0x40u, c.edx);  // 000AA438 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000AA43C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AA43F mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 000AA442 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000AA446 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000AA44A mov [esp+0x4C], eax
    c.xmm[5] = M128(c.esp + 0x40u);  // 000AA44E movaps xmm5, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000AA453 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000AA456 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000AA45A shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000AA45E movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000AA461 movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000AA464 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000AA468 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000AA46C shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x50u) = c.xmm[4];  // 000AA470 movaps [esp+0x50], xmm4
    c.ecx = R32(c.esp + 0x50u);  // 000AA475 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 000AA479 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 000AA47D mov eax, [esp+0x58]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000AA481 movaps [esp+0x40], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000AA486 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000AA48A movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000AA48D shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000AA491 shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x30u) = c.xmm[0];  // 000AA495 movaps [esp+0x30], xmm0
    M128(c.esp + 0x20u) = c.xmm[2];  // 000AA49A movaps [esp+0x20], xmm2
    W32(c.esp + 0xE0u, c.ecx);  // 000AA49F mov [esp+0xE0], ecx
    W32(c.esp + 0xE4u, c.edx);  // 000AA4A6 mov [esp+0xE4], edx
    c.ecx = R32(c.esp + 0x5Cu);  // 000AA4AD mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x40u);  // 000AA4B1 mov edx, [esp+0x40]
    W32(c.esp + 0xECu, c.ecx);  // 000AA4B5 mov [esp+0xEC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000AA4BC mov ecx, [esp+0x48]
    W32(c.esp + 0xE8u, c.eax);  // 000AA4C0 mov [esp+0xE8], eax
    c.eax = R32(c.esp + 0x44u);  // 000AA4C7 mov eax, [esp+0x44]
    W32(c.esp + 0xF0u, c.edx);  // 000AA4CB mov [esp+0xF0], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000AA4D2 mov edx, [esp+0x4C]
    W32(c.esp + 0xF8u, c.ecx);  // 000AA4D6 mov [esp+0xF8], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000AA4DD mov ecx, [esp+0x34]
    W32(c.esp + 0xF4u, c.eax);  // 000AA4E1 mov [esp+0xF4], eax
    c.eax = R32(c.esp + 0x30u);  // 000AA4E8 mov eax, [esp+0x30]
    W32(c.esp + 0xFCu, c.edx);  // 000AA4EC mov [esp+0xFC], edx
    c.edx = R32(c.esp + 0x38u);  // 000AA4F3 mov edx, [esp+0x38]
    W32(c.esp + 0x104u, c.ecx);  // 000AA4F7 mov [esp+0x104], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000AA4FE mov ecx, [esp+0x20]
    W32(c.esp + 0x100u, c.eax);  // 000AA502 mov [esp+0x100], eax
    c.eax = R32(c.esp + 0x3Cu);  // 000AA509 mov eax, [esp+0x3C]
    W32(c.esp + 0x108u, c.edx);  // 000AA50D mov [esp+0x108], edx
    c.edx = R32(c.esp + 0x24u);  // 000AA514 mov edx, [esp+0x24]
    W32(c.esp + 0x110u, c.ecx);  // 000AA518 mov [esp+0x110], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000AA51F mov ecx, [esp+0x2C]
    W32(c.esp + 0x10Cu, c.eax);  // 000AA523 mov [esp+0x10C], eax
    c.eax = R32(c.esp + 0x28u);  // 000AA52A mov eax, [esp+0x28]
    W32(c.esp + 0x114u, c.edx);  // 000AA52E mov [esp+0x114], edx
    W32(c.esp + 0x11Cu, c.ecx);  // 000AA535 mov [esp+0x11C], ecx
    Push(c, 0x10u);  // 000AA53C push 0x10
    c.edx = c.esp + 0xE4u;  // 000AA53E lea edx, [esp+0xE4]
    c.ecx = 0x6u;  // 000AA545 mov ecx, 0x06
    W32(c.esp + 0x11Cu, c.eax);  // 000AA54A mov [esp+0x11C], eax
    CallAt(c, 0x003E7490, 0x000AA556);  // 000AA551 call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000AA556 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000AA55B mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000AA561 mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000AA567 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000AA56F jz 0x000AA588
        c.edx = c.esi;  // 000AA571 mov edx, esi
        c.ecx = 0x40358u;  // 000AA573 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AA57D);  // 000AA578 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000AA57D mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000AA582 mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000AA588 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.ecx & 0xFF)));  // 000AA590 mov byte ptr [esp+0x1B], cl
    if (ua != 0) {  // 000AA594 jz 0x000AA5AE
        c.edx = 0u;  // 000AA596 xor edx, edx
        c.ecx = 0x4035Cu;  // 000AA598 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000AA5A2);  // 000AA59D call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000AA5A2 mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000AA5A7 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000AA5AE mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000AA5B4 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000AA5BA push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000AA5BB mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000AA5C1 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000AA5C7 push ecx
    Push(c, c.edx);  // 000AA5C8 push edx
    Push(c, c.eax);  // 000AA5C9 push eax
    Push(c, 0xFFFFFFAAu);  // 000AA5CA push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000AA5D1);  // 000AA5CC call 0x0009DB30
    c.ecx = R32(c.edi);  // 000AA5D1 mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000AA5D3 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000AA5D9 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000AA5DC mov eax, [eax+0x38]
    Push(c, c.edx);  // 000AA5DF push edx
    Push(c, c.eax);  // 000AA5E0 push eax
    Push(c, 0xFFFFFFABu);  // 000AA5E1 push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000AA5E8);  // 000AA5E3 call 0x0009DBB0
    Push(c, 0x909FBCu);  // 000AA5E8 push 0x909FBC
    CallAt(c, 0x000760C0, 0x000AA5F2);  // 000AA5ED call 0x000760C0
    Push(c, 0x909FC4u);  // 000AA5F2 push 0x909FC4
    CallAt(c, 0x000760A0, 0x000AA5FC);  // 000AA5F7 call 0x000760A0
    c.eax = R32(c.edi);  // 000AA5FC mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000AA5FE mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000AA601 add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x60u, 0x0u);  // 000AA607 mov dword ptr [esp+0x60], 0x00
    if ((ua & ub) != 0) {  // 000AA60F jz 0x000AA633
        c.ecx = c.esp + 0x160u;  // 000AA611 lea ecx, [esp+0x160]
        Push(c, c.ecx);  // 000AA618 push ecx
        c.edx = c.esp + 0x174u;  // 000AA619 lea edx, [esp+0x174]
        Push(c, c.edx);  // 000AA620 push edx
        c.eax = c.esp + 0x98u;  // 000AA621 lea eax, [esp+0x98]
        Push(c, c.eax);  // 000AA628 push eax
        CallAt(c, 0x0009D900, 0x000AA62E);  // 000AA629 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000AA62E add esp, 0x0C
        goto loc_000AA69F;  // 000AA631 jmp 0x000AA69F
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000AA636 jz 0x000AA675
        c.ecx = R32(0x90259Cu);  // 000AA638 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000AA63E add ecx, 0x250
        c.edx = R32(c.ecx);  // 000AA644 mov edx, [ecx]
        W32(c.esp + 0x90u, c.edx);  // 000AA646 mov [esp+0x90], edx
        c.eax = R32(c.ecx + 0x4u);  // 000AA64D mov eax, [ecx+0x04]
        W32(c.esp + 0x94u, c.eax);  // 000AA650 mov [esp+0x94], eax
        c.edx = R32(c.ecx + 0x8u);  // 000AA657 mov edx, [ecx+0x08]
        W32(c.esp + 0x98u, c.edx);  // 000AA65A mov [esp+0x98], edx
        c.eax = R32(c.ecx + 0xCu);  // 000AA661 mov eax, [ecx+0x0C]
        W32(c.esp + 0x60u, 0x1u);  // 000AA664 mov dword ptr [esp+0x60], 0x01
        W32(c.esp + 0x9Cu, c.eax);  // 000AA66C mov [esp+0x9C], eax
        goto loc_000AA69F;  // 000AA673 jmp 0x000AA69F
    }
    c.ecx = c.esp + 0x160u;  // 000AA675 lea ecx, [esp+0x160]
    Push(c, c.ecx);  // 000AA67C push ecx
    c.edx = c.esp + 0x174u;  // 000AA67D lea edx, [esp+0x174]
    Push(c, c.edx);  // 000AA684 push edx
    c.edx = R32(c.eax + 0x80u);  // 000AA685 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x98u;  // 000AA68B lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 000AA692 push ecx
    c.edx = c.edx + 0x10u;  // 000AA693 add edx, 0x10
    Push(c, c.edx);  // 000AA696 push edx
    CallAt(c, 0x0009DDB0, 0x000AA69C);  // 000AA697 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000AA69C add esp, 0x10
loc_000AA69F:
    c.eax = R32(c.edi);  // 000AA69F mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000AA6A1 mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000AAC82;  // 000AA6A6 jz 0x000AAC82
    Push(c, c.ebx);  // 000AA6AC push ebx
    CallAt(c, 0x0009D200, 0x000AA6B2);  // 000AA6AD call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000AA6B2 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000AA6B7 mov [esp+0x64], eax
    if (ua == 0) goto loc_000AAC82;  // 000AA6BB jz 0x000AAC82
    c.edx = R32(c.edi);  // 000AA6C1 mov edx, [edi]
    c.ecx = R32(c.edx + 0x78u);  // 000AA6C3 mov ecx, [edx+0x78]
    W32(c.esp + 0x74u, c.ecx);  // 000AA6C6 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x80u);  // 000AA6CA mov ecx, [edx+0x80]
    LoadSS(c, 0, R32(c.ecx + 0x44u));  // 000AA6D0 movss xmm0, dword ptr [ecx+0x44]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000AA6D5 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x40u));  // 000AA6DB movss xmm0, dword ptr [ecx+0x40]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000AA6E0 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 000AA6E6 movss xmm0, dword ptr [ecx+0x48]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 000AA6EB movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 000AA6F1 movss xmm0, dword ptr [ecx+0x4C]
    c.ecx = R32(c.edx + 0x70u);  // 000AA6F6 mov ecx, [edx+0x70]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 000AA6F9 movss [esp+0x88], xmm0
    c.esi = c.eax + 0x20u;  // 000AA702 lea esi, [eax+0x20]
    W32(c.esp + 0x68u, c.ebx);  // 000AA705 mov [esp+0x68], ebx
    goto loc_000AA716;  // 000AA709 jmp 0x000AA716
loc_000AA70B:
    c.edi = R32(c.esp + 0x80u);  // 000AA70B mov edi, [esp+0x80]
    c.ecx = R32(c.esp + 0x7Cu);  // 000AA712 mov ecx, [esp+0x7C]
loc_000AA716:
    c.ebx = R32(c.esp + 0x74u);  // 000AA716 mov ebx, [esp+0x74]
    c.eax = c.ecx;  // 000AA71A mov eax, ecx
    c.xmm[0] = M128(c.eax);  // 000AA71C movups xmm0, [eax]
    c.ecx = c.ecx + c.ebx;  // 000AA71F add ecx, ebx
    c.ebx = R32(c.edi);  // 000AA721 mov ebx, [edi]
    c.edx = c.esp + 0x20u;  // 000AA723 lea edx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 000AA727 mov [esp+0x1C], eax
    Push(c, c.edx);  // 000AA72B push edx
    c.eax = c.ebx + 0x10u;  // 000AA72C lea eax, [ebx+0x10]
    W32(c.esp + 0x80u, c.ecx);  // 000AA72F mov [esp+0x80], ecx
    Push(c, c.eax);  // 000AA736 push eax
    c.ecx = c.esp + 0x1D8u;  // 000AA737 lea ecx, [esp+0x1D8]
    Push(c, c.ecx);  // 000AA73E push ecx
    M128(c.esp + 0x2Cu) = c.xmm[0];  // 000AA73F movaps [esp+0x2C], xmm0
    CallAt(c, 0x00097BA0, 0x000AA749);  // 000AA744 call 0x00097BA0
    c.edi = c.eax;  // 000AA749 mov edi, eax
    c.edx = c.eax;  // 000AA74B mov edx, eax
    c.eax = R32(c.edx);  // 000AA74D mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000AA74F mov ecx, [edx+0x04]
    W32(c.esp + 0x2Cu, c.eax);  // 000AA752 mov [esp+0x2C], eax
    c.eax = R32(c.edx + 0x8u);  // 000AA756 mov eax, [edx+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 000AA759 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000AA75D mov ecx, [edx+0x0C]
    c.edx = R32(c.esp + 0x28u);  // 000AA760 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(c.edx + 0x10u));  // 000AA764 movss xmm0, dword ptr [edx+0x10]
    W32(c.esp + 0x34u, c.eax);  // 000AA769 mov [esp+0x34], eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 000AA76D movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000AA773 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp + 0x1CCu;  // 000AA77B lea eax, [esp+0x1CC]
    Push(c, c.eax);  // 000AA782 push eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 000AA783 movss [esp+0x68], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 000AA789 movss [esp+0x64], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 000AA78F movss [esp+0x60], xmm0
    c.xmm[0] = M128(c.esp + 0x60u);  // 000AA795 movaps xmm0, [esp+0x60]
    c.ebx = c.ebx + 0x60u;  // 000AA79A add ebx, 0x60
    Push(c, c.ebx);  // 000AA79D push ebx
    W32(c.esp + 0x40u, c.ecx);  // 000AA79E mov [esp+0x40], ecx
    M128(c.esp + 0x1D4u) = c.xmm[0];  // 000AA7A2 movaps [esp+0x1D4], xmm0
    CallAt(c, 0x000A7670, 0x000AA7AF);  // 000AA7AA call 0x000A7670
    c.ebx = c.eax;  // 000AA7AF mov ebx, eax
    c.eax = R32(c.esp + 0x74u);  // 000AA7B1 mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 000AA7B5 add esp, 0x14
    if (c.eax == 0) goto loc_000AA9B4;  // 000AA7BA jz 0x000AA9B4
    c.xmm[0] = M128(c.esp + 0x90u);  // 000AA7C0 movaps xmm0, [esp+0x90]
    c.xmm[7] = X86Xmm{};  // 000AA7C8 xorps xmm7, xmm7
    c.xmm[5] = M128(0x7CAFE0u);  // 000AA7CB movaps xmm5, [0x007CAFE0]
    c.ecx = c.edi;  // 000AA7D2 mov ecx, edi
    c.edx = R32(c.ecx);  // 000AA7D4 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000AA7D6 mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.edx);  // 000AA7D9 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AA7DD mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 000AA7E0 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 000AA7E4 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x1Cu);  // 000AA7E7 mov ecx, [esp+0x1C]
    c.xmm[2] = M128(c.ecx + 0x28u);  // 000AA7EB movups xmm2, [ecx+0x28]
    W32(c.esp + 0x3Cu, c.eax);  // 000AA7EF mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.edx);  // 000AA7F3 mov [esp+0x38], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000AA7F7 movaps xmm1, [esp+0x30]
    SubPs(c.xmm[1], c.xmm[0]);  // 000AA7FC subps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 000AA7FF movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000AA802 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000AA805 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000AA808 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000AA80B shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000AA80F shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AA813 addss xmm0, xmm4
    c.xmm[4] = M128(0x7CAFA0u);  // 000AA817 movaps xmm4, [0x007CAFA0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AA81E addss xmm0, xmm3
    M128(c.esp + 0x1B0u) = c.xmm[0];  // 000AA822 movaps [esp+0x1B0], xmm0
    LoadSS(c, 3, R32(c.esp + 0x1B0u));  // 000AA82A movss xmm3, dword ptr [esp+0x1B0]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000AA836 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x30u) = c.xmm[1];  // 000AA83A movaps [esp+0x30], xmm1
    if (EvenParity(ua & ub)) {  // 000AA83F jnp 0x000AA893
        c.xmm[3] = c.xmm[4];  // 000AA841 movaps xmm3, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000AA844 andnps xmm3, xmm0
        M128(c.esp + 0xA0u) = c.xmm[3];  // 000AA847 movaps [esp+0xA0], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000AA84F rsqrtss xmm0, xmm3
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 000AA853 movss [esp+0xA0], xmm0
        c.xmm[0] = M128(c.esp + 0xA0u);  // 000AA85C movaps xmm0, [esp+0xA0]
        c.xmm[6] = c.xmm[0];  // 000AA864 movaps xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000AA867 mulss xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000AA86B mulss xmm6, xmm3
        c.xmm[3] = c.xmm[5];  // 000AA86F movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000AA872 subss xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000AA876 mulss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7CAFF0u));  // 000AA87A mulss xmm3, [0x007CAFF0]
        M128(c.esp + 0x1A0u) = c.xmm[3];  // 000AA882 movaps [esp+0x1A0], xmm3
        c.eax = c.esp + 0x1A0u;  // 000AA88A lea eax, [esp+0x1A0]
        goto loc_000AA898;  // 000AA891 jmp 0x000AA898
    }
    c.eax = 0x7CB020u;  // 000AA893 mov eax, 0x7CB020
loc_000AA898:
    c.edx = R32(c.eax);  // 000AA898 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000AA89A mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000AA89E mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000AA8A1 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000AA8A5 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AA8A8 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000AA8AB mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edx);  // 000AA8AF mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AA8B3 movaps xmm0, [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 000AA8B8 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000AA8BB shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000AA8BF mulps xmm2, xmm3
    c.xmm[0] = c.xmm[1];  // 000AA8C2 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 000AA8C5 shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 000AA8C9 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[2];  // 000AA8CC movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 000AA8CF shufps xmm3, xmm2, 0xC9
    MulPs(c.xmm[1], c.xmm[3]);  // 000AA8D3 mulps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[0]);  // 000AA8D6 subps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 000AA8D9 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 000AA8DD movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000AA8E0 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000AA8E3 movaps xmm3, xmm0
    c.xmm[6] = c.xmm[0];  // 000AA8E6 movaps xmm6, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000AA8E9 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000AA8ED shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000AA8F1 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AA8F5 addss xmm0, xmm3
    M128(c.esp + 0x180u) = c.xmm[0];  // 000AA8F9 movaps [esp+0x180], xmm0
    LoadSS(c, 3, R32(c.esp + 0x180u));  // 000AA901 movss xmm3, dword ptr [esp+0x180]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000AA90D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000AA911 jnp 0x000AA962
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000AA913 andnps xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 000AA916 movaps xmm0, xmm4
        M128(c.esp + 0xA0u) = c.xmm[0];  // 000AA919 movaps [esp+0xA0], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000AA921 rsqrtss xmm3, xmm0
        W32(c.esp + 0xA0u, c.xmm[3].u[0]);  // 000AA925 movss [esp+0xA0], xmm3
        c.xmm[3] = M128(c.esp + 0xA0u);  // 000AA92E movaps xmm3, [esp+0xA0]
        c.xmm[4] = c.xmm[3];  // 000AA936 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000AA939 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000AA93D mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 000AA941 subss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000AA945 mulss xmm5, xmm3
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x7CAFF0u));  // 000AA949 mulss xmm5, [0x007CAFF0]
        M128(c.esp + 0x190u) = c.xmm[5];  // 000AA951 movaps [esp+0x190], xmm5
        c.eax = c.esp + 0x190u;  // 000AA959 lea eax, [esp+0x190]
        goto loc_000AA967;  // 000AA960 jmp 0x000AA967
    }
    c.eax = 0x7CB020u;  // 000AA962 mov eax, 0x7CB020
loc_000AA967:
    c.edx = R32(c.eax);  // 000AA967 mov edx, [eax]
    LoadSS(c, 3, R32(0x909984u));  // 000AA969 movss xmm3, dword ptr [0x00909984]
    W32(c.esp + 0xC0u, c.edx);  // 000AA971 mov [esp+0xC0], edx
    c.edx = R32(c.eax + 0x4u);  // 000AA978 mov edx, [eax+0x04]
    W32(c.esp + 0xC4u, c.edx);  // 000AA97B mov [esp+0xC4], edx
    c.edx = R32(c.eax + 0x8u);  // 000AA982 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AA985 mov eax, [eax+0x0C]
    W32(c.esp + 0xC8u, c.edx);  // 000AA988 mov [esp+0xC8], edx
    W32(c.esp + 0xCCu, c.eax);  // 000AA98F mov [esp+0xCC], eax
    c.xmm[0] = M128(c.esp + 0xC0u);  // 000AA996 movaps xmm0, [esp+0xC0]
    c.xmm[4] = c.xmm[0];  // 000AA99E movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000AA9A1 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000AA9A5 mulps xmm1, xmm4
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000AA9A8 shufps xmm3, xmm3, 0x00
    c.xmm[0] = c.xmm[1];  // 000AA9AC movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000AA9AF mulps xmm0, xmm3
    goto loc_000AAA1D;  // 000AA9B2 jmp 0x000AAA1D
loc_000AA9B4:
    c.eax = R32(c.esp + 0x1Cu);  // 000AA9B4 mov eax, [esp+0x1C]
    c.ecx = c.esp + 0x8Cu;  // 000AA9B8 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 000AA9BF push ecx
    c.ecx = R32(c.eax + 0x14u);  // 000AA9C0 mov ecx, [eax+0x14]
    c.edx = c.esp + 0x88u;  // 000AA9C3 lea edx, [esp+0x88]
    Push(c, c.edx);  // 000AA9CA push edx
    Push(c, c.ecx);  // 000AA9CB push ecx
    CallAt(c, 0x000A06E0, 0x000AA9D1);  // 000AA9CC call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x17Cu);  // 000AA9D1 movaps xmm0, [esp+0x17C]
    c.xmm[5] = M128(c.esp + 0x16Cu);  // 000AA9D9 movaps xmm5, [esp+0x16C]
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 000AA9E1 movss xmm1, dword ptr [esp+0x90]
    LoadSS(c, 3, R32(c.esp + 0x98u));  // 000AA9EA movss xmm3, dword ptr [esp+0x98]
    c.xmm[7] = X86Xmm{};  // 000AA9F3 xorps xmm7, xmm7
    c.ecx = R32(c.esp + 0x28u);  // 000AA9F6 mov ecx, [esp+0x28]
    c.xmm[4] = c.xmm[0];  // 000AA9FA movaps xmm4, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000AA9FD shufps xmm1, xmm1, 0x00
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000AAA01 shufps xmm3, xmm3, 0x00
    c.xmm[2] = c.xmm[5];  // 000AAA05 movaps xmm2, xmm5
    MulPs(c.xmm[4], c.xmm[1]);  // 000AAA08 mulps xmm4, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 000AAA0B mulps xmm2, xmm3
    MulPs(c.xmm[5], c.xmm[1]);  // 000AAA0E mulps xmm5, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000AAA11 mulps xmm0, xmm3
    c.esp = c.esp + 0xCu;  // 000AAA14 add esp, 0x0C
    AddPs(c.xmm[2], c.xmm[4]);  // 000AAA17 addps xmm2, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000AAA1A subps xmm0, xmm5
loc_000AAA1D:
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 000AAA1D movss xmm1, dword ptr [ecx+0x18]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000AAA22 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 000AAA26 mulps xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 000AAA29 movss xmm1, dword ptr [ecx+0x0C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000AAA2E shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000AAA32 mulps xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 000AAA35 movss xmm1, dword ptr [ecx+0x1C]
    fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
    c.xmm[6] = c.xmm[2];  // 000AAA3D movaps xmm6, xmm2
    c.xmm[4] = c.xmm[0];  // 000AAA40 movaps xmm4, xmm0
    if (fa > fb) {  // 000AAA43 jbe 0x000AAA48
        c.xmm[1] = c.xmm[7];  // 000AAA45 movaps xmm1, xmm7
    }
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 000AAA48 movss xmm0, dword ptr [esp+0x70]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000AAA51 jbe 0x000AAA56
        c.xmm[1] = c.xmm[0];  // 000AAA53 movaps xmm1, xmm0
    }
    LoadSS(c, 3, R32(c.esp + 0x78u));  // 000AAA56 movss xmm3, dword ptr [esp+0x78]
    LoadSS(c, 7, R32(c.esp + 0x88u));  // 000AAA5C movss xmm7, dword ptr [esp+0x88]
    c.xmm[0] = c.xmm[1];  // 000AAA65 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AAA68 mulss xmm0, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000AAA6C cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000AAA70 cvtsi2ss xmm0, eax
    c.xmm[2] = c.xmm[0];  // 000AAA74 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 000AAA77 mulss xmm2, [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000AAA7D mulss xmm0, xmm7
    c.xmm[5] = c.xmm[0];  // 000AAA81 movaps xmm5, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 000AAA84 cvttss2si edx, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000AAA88 cvttss2si eax, xmm1
    c.eax = c.eax - c.edx;  // 000AAA8C sub eax, edx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000AAA8E cvtsi2ss xmm1, eax
    c.ecx = c.edi;  // 000AAA92 mov ecx, edi
    c.edx = R32(c.ecx);  // 000AAA94 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000AAA96 mov eax, [ecx+0x04]
    W32(c.esp + 0xB0u, c.edx);  // 000AAA99 mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AAAA0 mov edx, [ecx+0x08]
    W32(c.esp + 0xB4u, c.eax);  // 000AAAA3 mov [esp+0xB4], eax
    c.eax = R32(c.ecx + 0xCu);  // 000AAAAA mov eax, [ecx+0x0C]
    c.ecx = R32(c.edi);  // 000AAAAD mov ecx, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000AAAAF mulss xmm1, xmm3
    W32(c.esp + 0xBCu, c.eax);  // 000AAAB3 mov [esp+0xBC], eax
    c.eax = R32(c.edi + 0x8u);  // 000AAABA mov eax, [edi+0x08]
    W32(c.esp + 0xB8u, c.edx);  // 000AAABD mov [esp+0xB8], edx
    c.edx = R32(c.edi + 0x4u);  // 000AAAC4 mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000AAAC7 movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[6]);  // 000AAACF addps xmm0, xmm6
    AddPs(c.xmm[0], c.xmm[4]);  // 000AAAD2 addps xmm0, xmm4
    M128(c.esp + 0x150u) = c.xmm[0];  // 000AAAD5 movaps [esp+0x150], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000AAADD movaps xmm0, [esp+0x20]
    SubPs(c.xmm[0], c.xmm[6]);  // 000AAAE2 subps xmm0, xmm6
    c.xmm[2] = c.xmm[1];  // 000AAAE5 movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000AAAE8 addss xmm2, xmm3
    c.xmm[3] = c.xmm[5];  // 000AAAEC movaps xmm3, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 000AAAEF addss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 000AAAF3 movaps xmm7, xmm0
    SubPs(c.xmm[0], c.xmm[4]);  // 000AAAF6 subps xmm0, xmm4
    M128(c.esp + 0x140u) = c.xmm[0];  // 000AAAF9 movaps [esp+0x140], xmm0
    LoadSS(c, 0, R32(c.esp + 0x150u));  // 000AAB01 movss xmm0, dword ptr [esp+0x150]
    W32(c.esp + 0xD8u, c.eax);  // 000AAB0A mov [esp+0xD8], eax
    c.eax = R32(c.esp + 0x64u);  // 000AAB11 mov eax, [esp+0x64]
    W32(c.esp + 0xD0u, c.ecx);  // 000AAB15 mov [esp+0xD0], ecx
    c.ecx = R32(c.edi + 0xCu);  // 000AAB1C mov ecx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000AAB1F movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x154u));  // 000AAB23 movss xmm0, dword ptr [esp+0x154]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000AAB2C movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x158u));  // 000AAB31 movss xmm0, dword ptr [esp+0x158]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000AAB3A movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ebx);  // 000AAB3F mov [esi-0x14], ebx
    W32(c.esi - 0x10u, c.xmm[1].u[0]);  // 000AAB42 movss [esi-0x10], xmm1
    W32(c.esi - 0xCu, c.xmm[5].u[0]);  // 000AAB47 movss [esi-0x0C], xmm5
    AddPs(c.xmm[7], c.xmm[4]);  // 000AAB4C addps xmm7, xmm4
    M128(c.esp + 0x130u) = c.xmm[7];  // 000AAB4F movaps [esp+0x130], xmm7
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 000AAB57 movss xmm0, dword ptr [esp+0x130]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000AAB60 movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 000AAB65 movss xmm0, dword ptr [esp+0x134]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000AAB6E movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 000AAB73 movss xmm0, dword ptr [esp+0x138]
    W32(c.esi, c.xmm[0].u[0]);  // 000AAB7C movss [esi], xmm0
    W32(c.esi + 0x4u, c.ebx);  // 000AAB80 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000AAB83 movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[3].u[0]);  // 000AAB88 movss [esi+0x0C], xmm3
    W32(c.esp + 0xD4u, c.edx);  // 000AAB8D mov [esp+0xD4], edx
    W32(c.esp + 0xDCu, c.ecx);  // 000AAB94 mov [esp+0xDC], ecx
    c.xmm[7] = M128(c.esp + 0xD0u);  // 000AAB9B movaps xmm7, [esp+0xD0]
    AddPs(c.xmm[7], c.xmm[6]);  // 000AABA3 addps xmm7, xmm6
    SubPs(c.xmm[7], c.xmm[4]);  // 000AABA6 subps xmm7, xmm4
    M128(c.esp + 0x120u) = c.xmm[7];  // 000AABA9 movaps [esp+0x120], xmm7
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 000AABB1 movss xmm0, dword ptr [esp+0x120]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000AABBA movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 000AABBF movss xmm0, dword ptr [esp+0x124]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 000AABC8 movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 000AABCD movss xmm0, dword ptr [esp+0x128]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 000AABD6 movss [esi+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 000AABDB movss xmm0, dword ptr [esp+0x140]
    W32(c.esi + 0x1Cu, c.ebx);  // 000AABE4 mov [esi+0x1C], ebx
    W32(c.esi + 0x20u, c.xmm[2].u[0]);  // 000AABE7 movss [esi+0x20], xmm2
    W32(c.esi + 0x24u, c.xmm[5].u[0]);  // 000AABEC movss [esi+0x24], xmm5
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 000AABF1 movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x144u));  // 000AABF6 movss xmm0, dword ptr [esp+0x144]
    c.eax = c.eax + 0x60u;  // 000AABFF add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000AAC02 movss [esi+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 000AAC07 movss xmm0, dword ptr [esp+0x148]
    W32(c.esp + 0x64u, c.eax);  // 000AAC10 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x68u);  // 000AAC14 mov eax, [esp+0x68]
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 000AAC18 movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.ebx);  // 000AAC1D mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.xmm[2].u[0]);  // 000AAC20 movss [esi+0x38], xmm2
    W32(c.esi + 0x3Cu, c.xmm[3].u[0]);  // 000AAC25 movss [esi+0x3C], xmm3
    c.esi = c.esi + 0x60u;  // 000AAC2A add esi, 0x60
    c.eax = c.eax - 1u;  // 000AAC2D dec eax
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 000AAC2E mov [esp+0x68], eax
    if (ua != 0) goto loc_000AA70B;  // 000AAC32 jnz 0x000AA70B
    CallAt(c, 0x0009D240, 0x000AAC3D);  // 000AAC38 call 0x0009D240
    c.edx = R32(0x90259Cu);  // 000AAC3D mov edx, [0x0090259C]
    c.esi = R32(c.edx + 0x380u);  // 000AAC43 mov esi, [edx+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000AAC4F jz 0x000AAC63
        c.edx = c.esi;  // 000AAC51 mov edx, esi
        c.ecx = 0x40358u;  // 000AAC53 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AAC5D);  // 000AAC58 call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000AAC5D mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Bu)));  // 000AAC63 mov bl, byte ptr [esp+0x1B]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000AAC82;  // 000AAC6D jz 0x000AAC82
    c.edx = (c.ebx & 0xFF);  // 000AAC6F movzx edx, bl
    c.ecx = 0x4035Cu;  // 000AAC72 mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000AAC7C);  // 000AAC77 call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000AAC7C mov byte ptr [0x00902F7C], bl
loc_000AAC82:
    c.edi = Pop(c);  // 000AAC82 pop edi
    c.esi = Pop(c);  // 000AAC83 pop esi
    c.ebx = Pop(c);  // 000AAC84 pop ebx
    c.esp = c.ebp;  // 000AAC85 mov esp, ebp
    c.ebp = Pop(c);  // 000AAC87 pop ebp
    return Ret(c);  // 000AAC88 ret
}

// FxOpd5_DrawQuads (000AAE90): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written
void FxOpd5_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000AAE90 push ebp
    c.ebp = c.esp;  // 000AAE91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AAE93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1C4u;  // 000AAE96 sub esp, 0x1C4
    Push(c, c.ebx);  // 000AAE9C push ebx
    Push(c, c.esi);  // 000AAE9D push esi
    Push(c, c.edi);  // 000AAE9E push edi
    c.edi = c.ecx;  // 000AAE9F mov edi, ecx
    c.eax = R32(c.edi);  // 000AAEA1 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000AAEA3 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000AAEA9 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000AAEAC mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000AAEAF shr eax, 0x03
    Push(c, 0x0u);  // 000AAEB2 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000AAEB4 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000AAEB9 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000AAEBA mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000AAEBD push edx
    Push(c, c.eax);  // 000AAEBE push eax
    W32(c.esp + 0x70u, c.edi);  // 000AAEBF mov [esp+0x70], edi
    CallAt(c, 0x0009D5B0, 0x000AAEC8);  // 000AAEC3 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000AAEC8 mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000AAECD add eax, 0x190
    c.ecx = c.eax;  // 000AAED2 mov ecx, eax
    c.edx = R32(c.ecx);  // 000AAED4 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000AAED6 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AAEDA mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000AAEDD mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AAEE1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AAEE4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000AAEE7 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000AAEEB mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 000AAEEF lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000AAEF2 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000AAEF4 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AAEF8 mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x20u);  // 000AAEFB movaps xmm2, [esp+0x20]
    W32(c.esp + 0x34u, c.ecx);  // 000AAF00 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AAF04 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AAF07 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000AAF0A mov [esp+0x38], ecx
    c.ecx = c.eax + 0x20u;  // 000AAF0E lea ecx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.edx);  // 000AAF11 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 000AAF15 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x30u);  // 000AAF17 movaps xmm4, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000AAF1C mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AAF20 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000AAF23 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AAF27 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AAF2A mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000AAF2D mov [esp+0x48], edx
    c.esp = c.esp + 0x10u;  // 000AAF31 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000AAF34 add eax, 0x30
    c.edx = R32(c.eax);  // 000AAF37 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 000AAF39 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AAF3D mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x30u);  // 000AAF40 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000AAF45 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000AAF49 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AAF4C mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 000AAF4F mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000AAF53 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000AAF57 mov [esp+0x4C], eax
    c.xmm[5] = M128(c.esp + 0x40u);  // 000AAF5B movaps xmm5, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000AAF60 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000AAF63 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000AAF67 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000AAF6B movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000AAF6E movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000AAF71 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000AAF75 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000AAF79 shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x30u) = c.xmm[4];  // 000AAF7D movaps [esp+0x30], xmm4
    c.ecx = R32(c.esp + 0x30u);  // 000AAF82 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 000AAF86 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 000AAF8A mov eax, [esp+0x38]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000AAF8E movaps [esp+0x40], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000AAF93 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000AAF97 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000AAF9A shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000AAF9E shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AAFA2 movaps [esp+0x20], xmm0
    M128(c.esp + 0x10u) = c.xmm[2];  // 000AAFA7 movaps [esp+0x10], xmm2
    W32(c.esp + 0xD0u, c.ecx);  // 000AAFAC mov [esp+0xD0], ecx
    W32(c.esp + 0xD4u, c.edx);  // 000AAFB3 mov [esp+0xD4], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 000AAFBA mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 000AAFBE mov edx, [esp+0x40]
    W32(c.esp + 0xDCu, c.ecx);  // 000AAFC2 mov [esp+0xDC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000AAFC9 mov ecx, [esp+0x48]
    W32(c.esp + 0xD8u, c.eax);  // 000AAFCD mov [esp+0xD8], eax
    c.eax = R32(c.esp + 0x44u);  // 000AAFD4 mov eax, [esp+0x44]
    W32(c.esp + 0xE0u, c.edx);  // 000AAFD8 mov [esp+0xE0], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000AAFDF mov edx, [esp+0x4C]
    W32(c.esp + 0xE8u, c.ecx);  // 000AAFE3 mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000AAFEA mov ecx, [esp+0x24]
    W32(c.esp + 0xE4u, c.eax);  // 000AAFEE mov [esp+0xE4], eax
    c.eax = R32(c.esp + 0x20u);  // 000AAFF5 mov eax, [esp+0x20]
    W32(c.esp + 0xECu, c.edx);  // 000AAFF9 mov [esp+0xEC], edx
    c.edx = R32(c.esp + 0x28u);  // 000AB000 mov edx, [esp+0x28]
    W32(c.esp + 0xF4u, c.ecx);  // 000AB004 mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 000AB00B mov ecx, [esp+0x10]
    W32(c.esp + 0xF0u, c.eax);  // 000AB00F mov [esp+0xF0], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000AB016 mov eax, [esp+0x2C]
    W32(c.esp + 0xF8u, c.edx);  // 000AB01A mov [esp+0xF8], edx
    c.edx = R32(c.esp + 0x14u);  // 000AB021 mov edx, [esp+0x14]
    W32(c.esp + 0x100u, c.ecx);  // 000AB025 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000AB02C mov ecx, [esp+0x1C]
    W32(c.esp + 0xFCu, c.eax);  // 000AB030 mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x18u);  // 000AB037 mov eax, [esp+0x18]
    W32(c.esp + 0x104u, c.edx);  // 000AB03B mov [esp+0x104], edx
    W32(c.esp + 0x10Cu, c.ecx);  // 000AB042 mov [esp+0x10C], ecx
    Push(c, 0x10u);  // 000AB049 push 0x10
    c.edx = c.esp + 0xD4u;  // 000AB04B lea edx, [esp+0xD4]
    c.ecx = 0x6u;  // 000AB052 mov ecx, 0x06
    W32(c.esp + 0x10Cu, c.eax);  // 000AB057 mov [esp+0x10C], eax
    CallAt(c, 0x003E7490, 0x000AB063);  // 000AB05E call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000AB063 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000AB068 mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000AB06E mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000AB074 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000AB07C jz 0x000AB095
        c.edx = c.esi;  // 000AB07E mov edx, esi
        c.ecx = 0x40358u;  // 000AB080 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AB08A);  // 000AB085 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000AB08A mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000AB08F mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000AB095 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 000AB09D mov byte ptr [esp+0x0F], cl
    if (ua != 0) {  // 000AB0A1 jz 0x000AB0BB
        c.edx = 0u;  // 000AB0A3 xor edx, edx
        c.ecx = 0x4035Cu;  // 000AB0A5 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000AB0AF);  // 000AB0AA call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000AB0AF mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000AB0B4 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000AB0BB mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000AB0C1 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000AB0C7 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000AB0C8 mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000AB0CE mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000AB0D4 push ecx
    Push(c, c.edx);  // 000AB0D5 push edx
    Push(c, c.eax);  // 000AB0D6 push eax
    Push(c, 0xFFFFFFAAu);  // 000AB0D7 push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000AB0DE);  // 000AB0D9 call 0x0009DB30
    c.ecx = R32(c.edi);  // 000AB0DE mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000AB0E0 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000AB0E6 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000AB0E9 mov eax, [eax+0x38]
    Push(c, c.edx);  // 000AB0EC push edx
    Push(c, c.eax);  // 000AB0ED push eax
    Push(c, 0xFFFFFFABu);  // 000AB0EE push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000AB0F5);  // 000AB0F0 call 0x0009DBB0
    Push(c, 0x909FD0u);  // 000AB0F5 push 0x909FD0
    CallAt(c, 0x000760C0, 0x000AB0FF);  // 000AB0FA call 0x000760C0
    Push(c, 0x909FCCu);  // 000AB0FF push 0x909FCC
    CallAt(c, 0x000760A0, 0x000AB109);  // 000AB104 call 0x000760A0
    c.eax = R32(c.edi);  // 000AB109 mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000AB10B mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000AB10E add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x68u, 0x0u);  // 000AB114 mov dword ptr [esp+0x68], 0x00
    if ((ua & ub) != 0) {  // 000AB11C jz 0x000AB140
        c.ecx = c.esp + 0x150u;  // 000AB11E lea ecx, [esp+0x150]
        Push(c, c.ecx);  // 000AB125 push ecx
        c.edx = c.esp + 0x164u;  // 000AB126 lea edx, [esp+0x164]
        Push(c, c.edx);  // 000AB12D push edx
        c.eax = c.esp + 0x88u;  // 000AB12E lea eax, [esp+0x88]
        Push(c, c.eax);  // 000AB135 push eax
        CallAt(c, 0x0009D900, 0x000AB13B);  // 000AB136 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000AB13B add esp, 0x0C
        goto loc_000AB1AC;  // 000AB13E jmp 0x000AB1AC
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000AB143 jz 0x000AB182
        c.ecx = R32(0x90259Cu);  // 000AB145 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000AB14B add ecx, 0x250
        c.edx = R32(c.ecx);  // 000AB151 mov edx, [ecx]
        W32(c.esp + 0x80u, c.edx);  // 000AB153 mov [esp+0x80], edx
        c.eax = R32(c.ecx + 0x4u);  // 000AB15A mov eax, [ecx+0x04]
        W32(c.esp + 0x84u, c.eax);  // 000AB15D mov [esp+0x84], eax
        c.edx = R32(c.ecx + 0x8u);  // 000AB164 mov edx, [ecx+0x08]
        W32(c.esp + 0x88u, c.edx);  // 000AB167 mov [esp+0x88], edx
        c.eax = R32(c.ecx + 0xCu);  // 000AB16E mov eax, [ecx+0x0C]
        W32(c.esp + 0x68u, 0x1u);  // 000AB171 mov dword ptr [esp+0x68], 0x01
        W32(c.esp + 0x8Cu, c.eax);  // 000AB179 mov [esp+0x8C], eax
        goto loc_000AB1AC;  // 000AB180 jmp 0x000AB1AC
    }
    c.ecx = c.esp + 0x150u;  // 000AB182 lea ecx, [esp+0x150]
    Push(c, c.ecx);  // 000AB189 push ecx
    c.edx = c.esp + 0x164u;  // 000AB18A lea edx, [esp+0x164]
    Push(c, c.edx);  // 000AB191 push edx
    c.edx = R32(c.eax + 0x80u);  // 000AB192 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x88u;  // 000AB198 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 000AB19F push ecx
    c.edx = c.edx + 0x10u;  // 000AB1A0 add edx, 0x10
    Push(c, c.edx);  // 000AB1A3 push edx
    CallAt(c, 0x0009DDB0, 0x000AB1A9);  // 000AB1A4 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000AB1A9 add esp, 0x10
loc_000AB1AC:
    c.eax = R32(c.edi);  // 000AB1AC mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000AB1AE mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000AB6E8;  // 000AB1B3 jz 0x000AB6E8
    Push(c, c.ebx);  // 000AB1B9 push ebx
    CallAt(c, 0x0009D200, 0x000AB1BF);  // 000AB1BA call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000AB1BF add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000AB1C4 mov [esp+0x64], eax
    if (ua == 0) goto loc_000AB6E8;  // 000AB1C8 jz 0x000AB6E8
    c.ecx = R32(c.edi);  // 000AB1CE mov ecx, [edi]
    c.edx = R32(c.ecx + 0x78u);  // 000AB1D0 mov edx, [ecx+0x78]
    c.ecx = R32(c.ecx + 0x70u);  // 000AB1D3 mov ecx, [ecx+0x70]
    W32(c.esp + 0x7Cu, c.edx);  // 000AB1D6 mov [esp+0x7C], edx
    c.esi = c.eax + 0x20u;  // 000AB1DA lea esi, [eax+0x20]
    W32(c.esp + 0x5Cu, c.ebx);  // 000AB1DD mov [esp+0x5C], ebx
    goto loc_000AB1F0;  // 000AB1E1 jmp 0x000AB1F0
loc_000AB1E3:
    c.ecx = R32(c.esp + 0x70u);  // 000AB1E3 mov ecx, [esp+0x70]
    c.edi = R32(c.esp + 0x60u);  // 000AB1E7 mov edi, [esp+0x60]
    goto loc_000AB1F0;  // 000AB1EB jmp 0x000AB1F0
loc_000AB1F0:
    c.edx = R32(c.esp + 0x7Cu);  // 000AB1F0 mov edx, [esp+0x7C]
    c.edi = R32(c.edi);  // 000AB1F4 mov edi, [edi]
    c.ebx = c.ecx;  // 000AB1F6 mov ebx, ecx
    c.xmm[0] = M128(c.ebx);  // 000AB1F8 movups xmm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000AB1FB add ecx, edx
    c.eax = c.esp + 0x10u;  // 000AB1FD lea eax, [esp+0x10]
    Push(c, c.eax);  // 000AB201 push eax
    W32(c.esp + 0x74u, c.ecx);  // 000AB202 mov [esp+0x74], ecx
    c.edi = c.edi + 0x10u;  // 000AB206 add edi, 0x10
    c.ecx = c.esp + 0x1C4u;  // 000AB209 lea ecx, [esp+0x1C4]
    Push(c, c.edi);  // 000AB210 push edi
    Push(c, c.ecx);  // 000AB211 push ecx
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 000AB212 movaps [esp+0x1C], xmm0
    CallAt(c, 0x00097BA0, 0x000AB21C);  // 000AB217 call 0x00097BA0
    LoadSS(c, 0, R32(c.ebx + 0x10u));  // 000AB21C movss xmm0, dword ptr [ebx+0x10]
    c.edi = c.eax;  // 000AB221 mov edi, eax
    c.edx = c.eax;  // 000AB223 mov edx, eax
    c.eax = R32(c.edx);  // 000AB225 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000AB227 mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 000AB22A mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x8u);  // 000AB22E mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000AB231 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000AB235 mov eax, [esp+0x6C]
    c.eax = R32(c.eax);  // 000AB239 mov eax, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 000AB23B mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000AB23F mov ecx, [edx+0x0C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000AB242 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000AB248 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x1BCu;  // 000AB250 lea edx, [esp+0x1BC]
    Push(c, c.edx);  // 000AB257 push edx
    c.eax = c.eax + 0x60u;  // 000AB258 add eax, 0x60
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000AB25B movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 000AB261 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 000AB267 movss [esp+0x40], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AB26D movaps xmm0, [esp+0x40]
    Push(c, c.eax);  // 000AB272 push eax
    W32(c.esp + 0x30u, c.ecx);  // 000AB273 mov [esp+0x30], ecx
    M128(c.esp + 0x1C4u) = c.xmm[0];  // 000AB277 movaps [esp+0x1C4], xmm0
    CallAt(c, 0x000A7670, 0x000AB284);  // 000AB27F call 0x000A7670
    c.ecx = c.eax;  // 000AB284 mov ecx, eax
    c.eax = R32(c.esp + 0x7Cu);  // 000AB286 mov eax, [esp+0x7C]
    c.esp = c.esp + 0x14u;  // 000AB28A add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0x74u, c.ecx);  // 000AB28F mov [esp+0x74], ecx
    if (ua == 0) goto loc_000AB489;  // 000AB293 jz 0x000AB489
    c.xmm[0] = M128(c.esp + 0x80u);  // 000AB299 movaps xmm0, [esp+0x80]
    c.xmm[1] = M128(c.ebx + 0x24u);  // 000AB2A1 movups xmm1, [ebx+0x24]
    c.xmm[5] = M128(0x7CB440u);  // 000AB2A5 movaps xmm5, [0x007CB440]
    c.xmm[6] = M128(0x7CB480u);  // 000AB2AC movaps xmm6, [0x007CB480]
    c.edx = c.edi;  // 000AB2B3 mov edx, edi
    c.eax = R32(c.edx);  // 000AB2B5 mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000AB2B7 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000AB2BB mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000AB2BE mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000AB2C2 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AB2C5 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 000AB2C8 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 000AB2CC mov [esp+0x2C], edx
    c.xmm[2] = M128(c.esp + 0x20u);  // 000AB2D0 movaps xmm2, [esp+0x20]
    SubPs(c.xmm[2], c.xmm[0]);  // 000AB2D5 subps xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 000AB2D8 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000AB2DB mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000AB2DE movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000AB2E1 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000AB2E4 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000AB2E8 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AB2EC addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AB2F0 addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000AB2F4 xorps xmm3, xmm3
    M128(c.esp + 0x1A0u) = c.xmm[0];  // 000AB2F7 movaps [esp+0x1A0], xmm0
    LoadSS(c, 4, R32(c.esp + 0x1A0u));  // 000AB2FF movss xmm4, dword ptr [esp+0x1A0]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000AB30B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x20u) = c.xmm[2];  // 000AB30F movaps [esp+0x20], xmm2
    if (EvenParity(ua & ub)) {  // 000AB314 jnp 0x000AB368
        c.xmm[4] = c.xmm[5];  // 000AB316 movaps xmm4, xmm5
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000AB319 andnps xmm4, xmm0
        M128(c.esp + 0x90u) = c.xmm[4];  // 000AB31C movaps [esp+0x90], xmm4
        { float a = c.xmm[0].f[0], b = c.xmm[4].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000AB324 rsqrtss xmm0, xmm4
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 000AB328 movss [esp+0x90], xmm0
        c.xmm[0] = M128(c.esp + 0x90u);  // 000AB331 movaps xmm0, [esp+0x90]
        c.xmm[7] = c.xmm[0];  // 000AB339 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000AB33C mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 000AB340 mulss xmm7, xmm4
        c.xmm[4] = c.xmm[6];  // 000AB344 movaps xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 000AB347 subss xmm4, xmm7
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000AB34B mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x7CB490u));  // 000AB34F mulss xmm4, [0x007CB490]
        M128(c.esp + 0x190u) = c.xmm[4];  // 000AB357 movaps [esp+0x190], xmm4
        c.eax = c.esp + 0x190u;  // 000AB35F lea eax, [esp+0x190]
        goto loc_000AB36D;  // 000AB366 jmp 0x000AB36D
    }
    c.eax = 0x7CB4C0u;  // 000AB368 mov eax, 0x7CB4C0
loc_000AB36D:
    c.edx = R32(c.eax);  // 000AB36D mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000AB36F mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000AB373 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000AB376 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000AB37A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AB37D mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000AB380 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edx);  // 000AB384 mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AB388 movaps xmm0, [esp+0x40]
    c.xmm[4] = c.xmm[0];  // 000AB38D movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000AB390 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000AB394 mulps xmm1, xmm4
    c.xmm[0] = c.xmm[2];  // 000AB397 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xC9u);  // 000AB39A shufps xmm0, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[1]);  // 000AB39E mulps xmm0, xmm1
    c.xmm[4] = c.xmm[1];  // 000AB3A1 movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0xC9u);  // 000AB3A4 shufps xmm4, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[4]);  // 000AB3A8 mulps xmm2, xmm4
    SubPs(c.xmm[2], c.xmm[0]);  // 000AB3AB subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 000AB3AE shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 000AB3B2 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000AB3B5 mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000AB3B8 movaps xmm4, xmm0
    c.xmm[7] = c.xmm[0];  // 000AB3BB movaps xmm7, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000AB3BE shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000AB3C2 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000AB3C6 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AB3CA addss xmm0, xmm4
    M128(c.esp + 0x170u) = c.xmm[0];  // 000AB3CE movaps [esp+0x170], xmm0
    LoadSS(c, 4, R32(c.esp + 0x170u));  // 000AB3D6 movss xmm4, dword ptr [esp+0x170]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000AB3E2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000AB3E6 jnp 0x000AB437
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 000AB3E8 andnps xmm5, xmm0
        c.xmm[0] = c.xmm[5];  // 000AB3EB movaps xmm0, xmm5
        M128(c.esp + 0x90u) = c.xmm[0];  // 000AB3EE movaps [esp+0x90], xmm0
        { float a = c.xmm[4].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[4].f[0] = 1.0f / std::sqrt(b); }  // 000AB3F6 rsqrtss xmm4, xmm0
        W32(c.esp + 0x90u, c.xmm[4].u[0]);  // 000AB3FA movss [esp+0x90], xmm4
        c.xmm[4] = M128(c.esp + 0x90u);  // 000AB403 movaps xmm4, [esp+0x90]
        c.xmm[5] = c.xmm[4];  // 000AB40B movaps xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000AB40E mulss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 000AB412 mulss xmm5, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 000AB416 subss xmm6, xmm5
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 000AB41A mulss xmm6, xmm4
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x7CB490u));  // 000AB41E mulss xmm6, [0x007CB490]
        M128(c.esp + 0x180u) = c.xmm[6];  // 000AB426 movaps [esp+0x180], xmm6
        c.eax = c.esp + 0x180u;  // 000AB42E lea eax, [esp+0x180]
        goto loc_000AB43C;  // 000AB435 jmp 0x000AB43C
    }
    c.eax = 0x7CB4C0u;  // 000AB437 mov eax, 0x7CB4C0
loc_000AB43C:
    c.edx = R32(c.eax);  // 000AB43C mov edx, [eax]
    LoadSS(c, 4, R32(0x909984u));  // 000AB43E movss xmm4, dword ptr [0x00909984]
    W32(c.esp + 0xA0u, c.edx);  // 000AB446 mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0x4u);  // 000AB44D mov edx, [eax+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 000AB450 mov [esp+0xA4], edx
    c.edx = R32(c.eax + 0x8u);  // 000AB457 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AB45A mov eax, [eax+0x0C]
    W32(c.esp + 0xA8u, c.edx);  // 000AB45D mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.eax);  // 000AB464 mov [esp+0xAC], eax
    c.xmm[0] = M128(c.esp + 0xA0u);  // 000AB46B movaps xmm0, [esp+0xA0]
    c.xmm[5] = c.xmm[0];  // 000AB473 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000AB476 shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[5]);  // 000AB47A mulps xmm2, xmm5
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000AB47D shufps xmm4, xmm4, 0x00
    c.xmm[0] = c.xmm[2];  // 000AB481 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[4]);  // 000AB484 mulps xmm0, xmm4
    goto loc_000AB4E8;  // 000AB487 jmp 0x000AB4E8
loc_000AB489:
    c.eax = R32(c.ebx + 0x14u);  // 000AB489 mov eax, [ebx+0x14]
    c.ecx = c.esp + 0x78u;  // 000AB48C lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 000AB490 push ecx
    c.edx = c.esp + 0x70u;  // 000AB491 lea edx, [esp+0x70]
    Push(c, c.edx);  // 000AB495 push edx
    Push(c, c.eax);  // 000AB496 push eax
    CallAt(c, 0x000A06E0, 0x000AB49C);  // 000AB497 call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x16Cu);  // 000AB49C movaps xmm0, [esp+0x16C]
    c.xmm[5] = M128(c.esp + 0x15Cu);  // 000AB4A4 movaps xmm5, [esp+0x15C]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 000AB4AC movss xmm2, dword ptr [esp+0x78]
    LoadSS(c, 3, R32(c.esp + 0x84u));  // 000AB4B2 movss xmm3, dword ptr [esp+0x84]
    c.ecx = R32(c.esp + 0x80u);  // 000AB4BB mov ecx, [esp+0x80]
    c.xmm[4] = c.xmm[0];  // 000AB4C2 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000AB4C5 shufps xmm3, xmm3, 0x00
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000AB4C9 shufps xmm2, xmm2, 0x00
    c.xmm[1] = c.xmm[5];  // 000AB4CD movaps xmm1, xmm5
    MulPs(c.xmm[1], c.xmm[3]);  // 000AB4D0 mulps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 000AB4D3 mulps xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000AB4D6 xorps xmm3, xmm3
    MulPs(c.xmm[4], c.xmm[2]);  // 000AB4D9 mulps xmm4, xmm2
    MulPs(c.xmm[5], c.xmm[2]);  // 000AB4DC mulps xmm5, xmm2
    c.esp = c.esp + 0xCu;  // 000AB4DF add esp, 0x0C
    AddPs(c.xmm[1], c.xmm[4]);  // 000AB4E2 addps xmm1, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000AB4E5 subps xmm0, xmm5
loc_000AB4E8:
    LoadSS(c, 2, R32(c.ebx + 0x18u));  // 000AB4E8 movss xmm2, dword ptr [ebx+0x18]
    c.edx = c.edi;  // 000AB4ED mov edx, edi
    c.eax = R32(c.edx);  // 000AB4EF mov eax, [edx]
    W32(c.esp + 0xB0u, c.eax);  // 000AB4F1 mov [esp+0xB0], eax
    c.eax = R32(c.edx + 0x4u);  // 000AB4F8 mov eax, [edx+0x04]
    W32(c.esp + 0xB4u, c.eax);  // 000AB4FB mov [esp+0xB4], eax
    c.eax = R32(c.edx + 0x8u);  // 000AB502 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AB505 mov edx, [edx+0x0C]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000AB508 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[1], c.xmm[2]);  // 000AB50C mulps xmm1, xmm2
    LoadSS(c, 2, R32(c.ebx + 0xCu));  // 000AB50F movss xmm2, dword ptr [ebx+0x0C]
    W32(c.esp + 0xB8u, c.eax);  // 000AB514 mov [esp+0xB8], eax
    c.eax = R32(c.edi);  // 000AB51B mov eax, [edi]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000AB51D shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000AB521 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000AB524 movaps xmm2, xmm0
    W32(c.esp + 0xBCu, c.edx);  // 000AB527 mov [esp+0xBC], edx
    c.edx = R32(c.edi + 0x4u);  // 000AB52E mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000AB531 movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[1]);  // 000AB539 addps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 000AB53C addps xmm0, xmm2
    M128(c.esp + 0x140u) = c.xmm[0];  // 000AB53F movaps [esp+0x140], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 000AB547 movaps xmm0, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[1]);  // 000AB54C subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000AB54F movaps xmm4, xmm0
    W32(c.esp + 0xC0u, c.eax);  // 000AB552 mov [esp+0xC0], eax
    c.eax = R32(c.edi + 0x8u);  // 000AB559 mov eax, [edi+0x08]
    SubPs(c.xmm[0], c.xmm[2]);  // 000AB55C subps xmm0, xmm2
    M128(c.esp + 0x130u) = c.xmm[0];  // 000AB55F movaps [esp+0x130], xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 000AB567 movss xmm0, dword ptr [esp+0x140]
    W32(c.esp + 0xC8u, c.eax);  // 000AB570 mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x64u);  // 000AB577 mov eax, [esp+0x64]
    W32(c.esp + 0xC4u, c.edx);  // 000AB57B mov [esp+0xC4], edx
    c.edx = R32(c.edi + 0xCu);  // 000AB582 mov edx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000AB585 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x144u));  // 000AB589 movss xmm0, dword ptr [esp+0x144]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000AB592 movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 000AB597 movss xmm0, dword ptr [esp+0x148]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000AB5A0 movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ecx);  // 000AB5A5 mov [esi-0x14], ecx
    W32(c.esi - 0x10u, c.xmm[3].u[0]);  // 000AB5A8 movss [esi-0x10], xmm3
    W32(c.esi - 0xCu, c.xmm[3].u[0]);  // 000AB5AD movss [esi-0x0C], xmm3
    AddPs(c.xmm[4], c.xmm[2]);  // 000AB5B2 addps xmm4, xmm2
    M128(c.esp + 0x120u) = c.xmm[4];  // 000AB5B5 movaps [esp+0x120], xmm4
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 000AB5BD movss xmm0, dword ptr [esp+0x120]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000AB5C6 movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 000AB5CB movss xmm0, dword ptr [esp+0x124]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000AB5D4 movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 000AB5D9 movss xmm0, dword ptr [esp+0x128]
    W32(c.esi, c.xmm[0].u[0]);  // 000AB5E2 movss [esi], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000AB5E6 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.ecx);  // 000AB5EE mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 000AB5F1 movss [esi+0x08], xmm3
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000AB5F6 movss [esi+0x0C], xmm0
    W32(c.esp + 0xCCu, c.edx);  // 000AB5FB mov [esp+0xCC], edx
    c.xmm[4] = M128(c.esp + 0xC0u);  // 000AB602 movaps xmm4, [esp+0xC0]
    AddPs(c.xmm[4], c.xmm[1]);  // 000AB60A addps xmm4, xmm1
    SubPs(c.xmm[4], c.xmm[2]);  // 000AB60D subps xmm4, xmm2
    M128(c.esp + 0x110u) = c.xmm[4];  // 000AB610 movaps [esp+0x110], xmm4
    LoadSS(c, 1, R32(c.esp + 0x110u));  // 000AB618 movss xmm1, dword ptr [esp+0x110]
    W32(c.esi + 0x10u, c.xmm[1].u[0]);  // 000AB621 movss [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x114u));  // 000AB626 movss xmm1, dword ptr [esp+0x114]
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 000AB62F movss [esi+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x118u));  // 000AB634 movss xmm1, dword ptr [esp+0x118]
    W32(c.esi + 0x18u, c.xmm[1].u[0]);  // 000AB63D movss [esi+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x130u));  // 000AB642 movss xmm1, dword ptr [esp+0x130]
    W32(c.esi + 0x1Cu, c.ecx);  // 000AB64B mov [esi+0x1C], ecx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 000AB64E movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[3].u[0]);  // 000AB653 movss [esi+0x24], xmm3
    W32(c.esi + 0x28u, c.xmm[1].u[0]);  // 000AB658 movss [esi+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x134u));  // 000AB65D movss xmm1, dword ptr [esp+0x134]
    c.eax = c.eax + 0x60u;  // 000AB666 add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 000AB669 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x138u));  // 000AB66E movss xmm1, dword ptr [esp+0x138]
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 000AB677 movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.ecx);  // 000AB67C mov [esi+0x34], ecx
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 000AB67F movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 000AB684 movss [esi+0x3C], xmm0
    W32(c.esp + 0x64u, c.eax);  // 000AB689 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x5Cu);  // 000AB68D mov eax, [esp+0x5C]
    c.esi = c.esi + 0x60u;  // 000AB691 add esi, 0x60
    c.eax = c.eax - 1u;  // 000AB694 dec eax
    ua = c.eax;
    W32(c.esp + 0x5Cu, c.eax);  // 000AB695 mov [esp+0x5C], eax
    if (ua != 0) goto loc_000AB1E3;  // 000AB699 jnz 0x000AB1E3
    CallAt(c, 0x0009D240, 0x000AB6A4);  // 000AB69F call 0x0009D240
    c.eax = R32(0x90259Cu);  // 000AB6A4 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000AB6A9 mov esi, [eax+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000AB6B5 jz 0x000AB6C9
        c.edx = c.esi;  // 000AB6B7 mov edx, esi
        c.ecx = 0x40358u;  // 000AB6B9 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AB6C3);  // 000AB6BE call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000AB6C3 mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 000AB6C9 mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000AB6E8;  // 000AB6D3 jz 0x000AB6E8
    c.edx = (c.ebx & 0xFF);  // 000AB6D5 movzx edx, bl
    c.ecx = 0x4035Cu;  // 000AB6D8 mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000AB6E2);  // 000AB6DD call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000AB6E2 mov byte ptr [0x00902F7C], bl
loc_000AB6E8:
    c.edi = Pop(c);  // 000AB6E8 pop edi
    c.esi = Pop(c);  // 000AB6E9 pop esi
    c.ebx = Pop(c);  // 000AB6EA pop ebx
    c.esp = c.ebp;  // 000AB6EB mov esp, ebp
    c.ebp = Pop(c);  // 000AB6ED pop ebp
    return Ret(c);  // 000AB6EE ret
}

// FxOp15b_DrawQuads (000AB8F0): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written; the texture coordinates those of the cell of the texture's grid that the particle's frame number gives, held to the count of cells
void FxOp15b_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000AB8F0 push ebp
    c.ebp = c.esp;  // 000AB8F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AB8F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1B4u;  // 000AB8F6 sub esp, 0x1B4
    Push(c, c.ebx);  // 000AB8FC push ebx
    Push(c, c.esi);  // 000AB8FD push esi
    Push(c, c.edi);  // 000AB8FE push edi
    c.edi = c.ecx;  // 000AB8FF mov edi, ecx
    c.eax = R32(c.edi);  // 000AB901 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000AB903 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000AB909 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000AB90C mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000AB90F shr eax, 0x03
    Push(c, 0x0u);  // 000AB912 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000AB914 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000AB919 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000AB91A mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000AB91D push edx
    Push(c, c.eax);  // 000AB91E push eax
    W32(c.esp + 0x90u, c.edi);  // 000AB91F mov [esp+0x90], edi
    CallAt(c, 0x0009D5B0, 0x000AB92B);  // 000AB926 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000AB92B mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000AB930 add eax, 0x190
    c.ecx = c.eax;  // 000AB935 mov ecx, eax
    c.edx = R32(c.ecx);  // 000AB937 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000AB939 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AB93D mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000AB940 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AB944 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AB947 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 000AB94A mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000AB94E mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 000AB952 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000AB955 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 000AB957 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AB95B mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x30u);  // 000AB95E movaps xmm2, [esp+0x30]
    W32(c.esp + 0x44u, c.ecx);  // 000AB963 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AB967 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AB96A mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000AB96D mov [esp+0x48], ecx
    c.ecx = c.eax + 0x20u;  // 000AB971 lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 000AB974 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 000AB978 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x40u);  // 000AB97A movaps xmm4, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 000AB97F mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AB983 mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000AB986 mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AB98A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AB98D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 000AB990 mov [esp+0x58], edx
    c.esp = c.esp + 0x10u;  // 000AB994 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000AB997 add eax, 0x30
    c.edx = R32(c.eax);  // 000AB99A mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 000AB99C mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AB9A0 mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x40u);  // 000AB9A3 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 000AB9A8 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 000AB9AC mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AB9AF mov eax, [eax+0x0C]
    W32(c.esp + 0x54u, c.ecx);  // 000AB9B2 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 000AB9B6 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 000AB9BA mov [esp+0x5C], eax
    c.xmm[5] = M128(c.esp + 0x50u);  // 000AB9BE movaps xmm5, [esp+0x50]
    c.xmm[0] = c.xmm[2];  // 000AB9C3 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000AB9C6 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000AB9CA shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000AB9CE movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000AB9D1 movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000AB9D4 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000AB9D8 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000AB9DC shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x40u) = c.xmm[4];  // 000AB9E0 movaps [esp+0x40], xmm4
    c.ecx = R32(c.esp + 0x40u);  // 000AB9E5 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 000AB9E9 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 000AB9ED mov eax, [esp+0x48]
    M128(c.esp + 0x50u) = c.xmm[0];  // 000AB9F1 movaps [esp+0x50], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000AB9F6 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000AB9FA movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000AB9FD shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000ABA01 shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x30u) = c.xmm[0];  // 000ABA05 movaps [esp+0x30], xmm0
    M128(c.esp + 0x20u) = c.xmm[2];  // 000ABA0A movaps [esp+0x20], xmm2
    W32(c.esp + 0xD0u, c.ecx);  // 000ABA0F mov [esp+0xD0], ecx
    W32(c.esp + 0xD4u, c.edx);  // 000ABA16 mov [esp+0xD4], edx
    c.ecx = R32(c.esp + 0x4Cu);  // 000ABA1D mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 000ABA21 mov edx, [esp+0x50]
    W32(c.esp + 0xDCu, c.ecx);  // 000ABA25 mov [esp+0xDC], ecx
    c.ecx = R32(c.esp + 0x58u);  // 000ABA2C mov ecx, [esp+0x58]
    W32(c.esp + 0xD8u, c.eax);  // 000ABA30 mov [esp+0xD8], eax
    c.eax = R32(c.esp + 0x54u);  // 000ABA37 mov eax, [esp+0x54]
    W32(c.esp + 0xE0u, c.edx);  // 000ABA3B mov [esp+0xE0], edx
    c.edx = R32(c.esp + 0x5Cu);  // 000ABA42 mov edx, [esp+0x5C]
    W32(c.esp + 0xE8u, c.ecx);  // 000ABA46 mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000ABA4D mov ecx, [esp+0x34]
    W32(c.esp + 0xE4u, c.eax);  // 000ABA51 mov [esp+0xE4], eax
    c.eax = R32(c.esp + 0x30u);  // 000ABA58 mov eax, [esp+0x30]
    W32(c.esp + 0xECu, c.edx);  // 000ABA5C mov [esp+0xEC], edx
    c.edx = R32(c.esp + 0x38u);  // 000ABA63 mov edx, [esp+0x38]
    W32(c.esp + 0xF4u, c.ecx);  // 000ABA67 mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000ABA6E mov ecx, [esp+0x20]
    W32(c.esp + 0xF0u, c.eax);  // 000ABA72 mov [esp+0xF0], eax
    c.eax = R32(c.esp + 0x3Cu);  // 000ABA79 mov eax, [esp+0x3C]
    W32(c.esp + 0xF8u, c.edx);  // 000ABA7D mov [esp+0xF8], edx
    c.edx = R32(c.esp + 0x24u);  // 000ABA84 mov edx, [esp+0x24]
    W32(c.esp + 0x100u, c.ecx);  // 000ABA88 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000ABA8F mov ecx, [esp+0x2C]
    W32(c.esp + 0xFCu, c.eax);  // 000ABA93 mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x28u);  // 000ABA9A mov eax, [esp+0x28]
    W32(c.esp + 0x104u, c.edx);  // 000ABA9E mov [esp+0x104], edx
    W32(c.esp + 0x10Cu, c.ecx);  // 000ABAA5 mov [esp+0x10C], ecx
    Push(c, 0x10u);  // 000ABAAC push 0x10
    c.edx = c.esp + 0xD4u;  // 000ABAAE lea edx, [esp+0xD4]
    c.ecx = 0x6u;  // 000ABAB5 mov ecx, 0x06
    W32(c.esp + 0x10Cu, c.eax);  // 000ABABA mov [esp+0x10C], eax
    CallAt(c, 0x003E7490, 0x000ABAC6);  // 000ABAC1 call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000ABAC6 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000ABACB mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000ABAD1 mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000ABAD7 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000ABADF jz 0x000ABAF8
        c.edx = c.esi;  // 000ABAE1 mov edx, esi
        c.ecx = 0x40358u;  // 000ABAE3 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000ABAED);  // 000ABAE8 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000ABAED mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000ABAF2 mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000ABAF8 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.ecx & 0xFF)));  // 000ABB00 mov byte ptr [esp+0x1B], cl
    if (ua != 0) {  // 000ABB04 jz 0x000ABB1E
        c.edx = 0u;  // 000ABB06 xor edx, edx
        c.ecx = 0x4035Cu;  // 000ABB08 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000ABB12);  // 000ABB0D call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000ABB12 mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000ABB17 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000ABB1E mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000ABB24 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000ABB2A push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000ABB2B mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000ABB31 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000ABB37 push ecx
    Push(c, c.edx);  // 000ABB38 push edx
    Push(c, c.eax);  // 000ABB39 push eax
    Push(c, 0xFFFFFFAAu);  // 000ABB3A push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000ABB41);  // 000ABB3C call 0x0009DB30
    c.ecx = R32(c.edi);  // 000ABB41 mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000ABB43 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000ABB49 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000ABB4C mov eax, [eax+0x38]
    Push(c, c.edx);  // 000ABB4F push edx
    Push(c, c.eax);  // 000ABB50 push eax
    Push(c, 0xFFFFFFABu);  // 000ABB51 push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000ABB58);  // 000ABB53 call 0x0009DBB0
    Push(c, 0x909FE0u);  // 000ABB58 push 0x909FE0
    CallAt(c, 0x000760C0, 0x000ABB62);  // 000ABB5D call 0x000760C0
    Push(c, 0x909FDCu);  // 000ABB62 push 0x909FDC
    CallAt(c, 0x000760A0, 0x000ABB6C);  // 000ABB67 call 0x000760A0
    c.eax = R32(c.edi);  // 000ABB6C mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000ABB6E mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000ABB71 add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x60u, 0x0u);  // 000ABB77 mov dword ptr [esp+0x60], 0x00
    if ((ua & ub) != 0) {  // 000ABB7F jz 0x000ABBA3
        c.ecx = c.esp + 0x150u;  // 000ABB81 lea ecx, [esp+0x150]
        Push(c, c.ecx);  // 000ABB88 push ecx
        c.edx = c.esp + 0x164u;  // 000ABB89 lea edx, [esp+0x164]
        Push(c, c.edx);  // 000ABB90 push edx
        c.eax = c.esp + 0x98u;  // 000ABB91 lea eax, [esp+0x98]
        Push(c, c.eax);  // 000ABB98 push eax
        CallAt(c, 0x0009D900, 0x000ABB9E);  // 000ABB99 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000ABB9E add esp, 0x0C
        goto loc_000ABC0F;  // 000ABBA1 jmp 0x000ABC0F
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000ABBA6 jz 0x000ABBE5
        c.ecx = R32(0x90259Cu);  // 000ABBA8 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000ABBAE add ecx, 0x250
        c.edx = R32(c.ecx);  // 000ABBB4 mov edx, [ecx]
        W32(c.esp + 0x90u, c.edx);  // 000ABBB6 mov [esp+0x90], edx
        c.eax = R32(c.ecx + 0x4u);  // 000ABBBD mov eax, [ecx+0x04]
        W32(c.esp + 0x94u, c.eax);  // 000ABBC0 mov [esp+0x94], eax
        c.edx = R32(c.ecx + 0x8u);  // 000ABBC7 mov edx, [ecx+0x08]
        W32(c.esp + 0x98u, c.edx);  // 000ABBCA mov [esp+0x98], edx
        c.eax = R32(c.ecx + 0xCu);  // 000ABBD1 mov eax, [ecx+0x0C]
        W32(c.esp + 0x60u, 0x1u);  // 000ABBD4 mov dword ptr [esp+0x60], 0x01
        W32(c.esp + 0x9Cu, c.eax);  // 000ABBDC mov [esp+0x9C], eax
        goto loc_000ABC0F;  // 000ABBE3 jmp 0x000ABC0F
    }
    c.ecx = c.esp + 0x150u;  // 000ABBE5 lea ecx, [esp+0x150]
    Push(c, c.ecx);  // 000ABBEC push ecx
    c.edx = c.esp + 0x164u;  // 000ABBED lea edx, [esp+0x164]
    Push(c, c.edx);  // 000ABBF4 push edx
    c.edx = R32(c.eax + 0x80u);  // 000ABBF5 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x98u;  // 000ABBFB lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 000ABC02 push ecx
    c.edx = c.edx + 0x10u;  // 000ABC03 add edx, 0x10
    Push(c, c.edx);  // 000ABC06 push edx
    CallAt(c, 0x0009DDB0, 0x000ABC0C);  // 000ABC07 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000ABC0C add esp, 0x10
loc_000ABC0F:
    c.eax = R32(c.edi);  // 000ABC0F mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000ABC11 mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000AC1A4;  // 000ABC16 jz 0x000AC1A4
    Push(c, c.ebx);  // 000ABC1C push ebx
    CallAt(c, 0x0009D200, 0x000ABC22);  // 000ABC1D call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000ABC22 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000ABC27 mov [esp+0x64], eax
    if (ua == 0) goto loc_000AC1A4;  // 000ABC2B jz 0x000AC1A4
    c.edx = R32(c.edi);  // 000ABC31 mov edx, [edi]
    c.ecx = R32(c.edx + 0x78u);  // 000ABC33 mov ecx, [edx+0x78]
    W32(c.esp + 0x74u, c.ecx);  // 000ABC36 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x80u);  // 000ABC3A mov ecx, [edx+0x80]
    LoadSS(c, 0, R32(c.ecx + 0x44u));  // 000ABC40 movss xmm0, dword ptr [ecx+0x44]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000ABC45 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x40u));  // 000ABC4B movss xmm0, dword ptr [ecx+0x40]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000ABC50 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 000ABC56 movss xmm0, dword ptr [ecx+0x48]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 000ABC5B movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 000ABC61 movss xmm0, dword ptr [ecx+0x4C]
    c.ecx = R32(c.edx + 0x70u);  // 000ABC66 mov ecx, [edx+0x70]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 000ABC69 movss [esp+0x88], xmm0
    c.esi = c.eax + 0x20u;  // 000ABC72 lea esi, [eax+0x20]
    W32(c.esp + 0x68u, c.ebx);  // 000ABC75 mov [esp+0x68], ebx
    goto loc_000ABC86;  // 000ABC79 jmp 0x000ABC86
loc_000ABC7B:
    c.edi = R32(c.esp + 0x80u);  // 000ABC7B mov edi, [esp+0x80]
    c.ecx = R32(c.esp + 0x7Cu);  // 000ABC82 mov ecx, [esp+0x7C]
loc_000ABC86:
    c.edx = R32(c.esp + 0x74u);  // 000ABC86 mov edx, [esp+0x74]
    c.ebx = R32(c.edi);  // 000ABC8A mov ebx, [edi]
    c.eax = c.ecx;  // 000ABC8C mov eax, ecx
    c.xmm[0] = M128(c.eax);  // 000ABC8E movups xmm0, [eax]
    c.ecx = c.ecx + c.edx;  // 000ABC91 add ecx, edx
    c.edx = c.esp + 0x20u;  // 000ABC93 lea edx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 000ABC97 mov [esp+0x1C], eax
    Push(c, c.edx);  // 000ABC9B push edx
    c.eax = c.ebx + 0x10u;  // 000ABC9C lea eax, [ebx+0x10]
    W32(c.esp + 0x80u, c.ecx);  // 000ABC9F mov [esp+0x80], ecx
    Push(c, c.eax);  // 000ABCA6 push eax
    c.ecx = c.esp + 0x1B8u;  // 000ABCA7 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 000ABCAE push ecx
    M128(c.esp + 0x2Cu) = c.xmm[0];  // 000ABCAF movaps [esp+0x2C], xmm0
    CallAt(c, 0x00097BA0, 0x000ABCB9);  // 000ABCB4 call 0x00097BA0
    c.edi = c.eax;  // 000ABCB9 mov edi, eax
    c.edx = c.eax;  // 000ABCBB mov edx, eax
    c.eax = R32(c.edx);  // 000ABCBD mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000ABCBF mov ecx, [edx+0x04]
    W32(c.esp + 0x2Cu, c.eax);  // 000ABCC2 mov [esp+0x2C], eax
    c.eax = R32(c.edx + 0x8u);  // 000ABCC6 mov eax, [edx+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 000ABCC9 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000ABCCD mov ecx, [edx+0x0C]
    c.edx = R32(c.esp + 0x28u);  // 000ABCD0 mov edx, [esp+0x28]
    c.edx = c.edx + 0x10u;  // 000ABCD4 add edx, 0x10
    Push(c, c.edx);  // 000ABCD7 push edx
    c.ebx = c.ebx + 0x60u;  // 000ABCD8 add ebx, 0x60
    Push(c, c.ebx);  // 000ABCDB push ebx
    W32(c.esp + 0x3Cu, c.eax);  // 000ABCDC mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 000ABCE0 mov [esp+0x40], ecx
    CallAt(c, 0x000A7670, 0x000ABCE9);  // 000ABCE4 call 0x000A7670
    c.ebx = c.eax;  // 000ABCE9 mov ebx, eax
    c.eax = R32(c.esp + 0x74u);  // 000ABCEB mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 000ABCEF add esp, 0x14
    if (c.eax == 0) goto loc_000ABEDF;  // 000ABCF4 jz 0x000ABEDF
    c.xmm[0] = M128(c.esp + 0x90u);  // 000ABCFA movaps xmm0, [esp+0x90]
    c.xmm[7] = X86Xmm{};  // 000ABD02 xorps xmm7, xmm7
    c.xmm[5] = M128(0x7CB920u);  // 000ABD05 movaps xmm5, [0x007CB920]
    c.eax = c.edi;  // 000ABD0C mov eax, edi
    c.ecx = R32(c.eax);  // 000ABD0E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000ABD10 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000ABD13 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000ABD17 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000ABD1A mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000ABD1E mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000ABD21 mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000ABD25 mov ecx, [esp+0x1C]
    c.xmm[2] = M128(c.ecx + 0x30u);  // 000ABD29 movups xmm2, [ecx+0x30]
    W32(c.esp + 0x3Cu, c.edx);  // 000ABD2D mov [esp+0x3C], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 000ABD31 movaps xmm1, [esp+0x30]
    SubPs(c.xmm[1], c.xmm[0]);  // 000ABD36 subps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 000ABD39 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000ABD3C mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000ABD3F movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000ABD42 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000ABD45 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000ABD49 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000ABD4D addss xmm0, xmm4
    c.xmm[4] = M128(0x7CB8E0u);  // 000ABD51 movaps xmm4, [0x007CB8E0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000ABD58 addss xmm0, xmm3
    M128(c.esp + 0x1A0u) = c.xmm[0];  // 000ABD5C movaps [esp+0x1A0], xmm0
    LoadSS(c, 3, R32(c.esp + 0x1A0u));  // 000ABD64 movss xmm3, dword ptr [esp+0x1A0]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000ABD70 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x30u) = c.xmm[1];  // 000ABD74 movaps [esp+0x30], xmm1
    if (EvenParity(ua & ub)) {  // 000ABD79 jnp 0x000ABDCD
        c.xmm[3] = c.xmm[4];  // 000ABD7B movaps xmm3, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000ABD7E andnps xmm3, xmm0
        M128(c.esp + 0xA0u) = c.xmm[3];  // 000ABD81 movaps [esp+0xA0], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000ABD89 rsqrtss xmm0, xmm3
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 000ABD8D movss [esp+0xA0], xmm0
        c.xmm[0] = M128(c.esp + 0xA0u);  // 000ABD96 movaps xmm0, [esp+0xA0]
        c.xmm[6] = c.xmm[0];  // 000ABD9E movaps xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 000ABDA1 mulss xmm6, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 000ABDA5 mulss xmm6, xmm3
        c.xmm[3] = c.xmm[5];  // 000ABDA9 movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000ABDAC subss xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000ABDB0 mulss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7CB930u));  // 000ABDB4 mulss xmm3, [0x007CB930]
        M128(c.esp + 0x190u) = c.xmm[3];  // 000ABDBC movaps [esp+0x190], xmm3
        c.eax = c.esp + 0x190u;  // 000ABDC4 lea eax, [esp+0x190]
        goto loc_000ABDD2;  // 000ABDCB jmp 0x000ABDD2
    }
    c.eax = 0x7CB960u;  // 000ABDCD mov eax, 0x7CB960
loc_000ABDD2:
    c.edx = R32(c.eax);  // 000ABDD2 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 000ABDD4 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000ABDD8 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000ABDDB mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000ABDDF mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000ABDE2 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000ABDE5 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.edx);  // 000ABDE9 mov [esp+0x48], edx
    c.xmm[0] = M128(c.esp + 0x40u);  // 000ABDED movaps xmm0, [esp+0x40]
    c.xmm[3] = c.xmm[0];  // 000ABDF2 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 000ABDF5 shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 000ABDF9 mulps xmm2, xmm3
    c.xmm[0] = c.xmm[1];  // 000ABDFC movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 000ABDFF shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 000ABE03 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[2];  // 000ABE06 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 000ABE09 shufps xmm3, xmm2, 0xC9
    MulPs(c.xmm[1], c.xmm[3]);  // 000ABE0D mulps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[0]);  // 000ABE10 subps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 000ABE13 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 000ABE17 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000ABE1A mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000ABE1D movaps xmm3, xmm0
    c.xmm[6] = c.xmm[0];  // 000ABE20 movaps xmm6, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000ABE23 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000ABE27 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000ABE2B addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000ABE2F addss xmm0, xmm3
    M128(c.esp + 0x170u) = c.xmm[0];  // 000ABE33 movaps [esp+0x170], xmm0
    LoadSS(c, 3, R32(c.esp + 0x170u));  // 000ABE3B movss xmm3, dword ptr [esp+0x170]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[7].f[0]));  // 000ABE47 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000ABE4B jnp 0x000ABE9C
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000ABE4D andnps xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 000ABE50 movaps xmm0, xmm4
        M128(c.esp + 0xA0u) = c.xmm[0];  // 000ABE53 movaps [esp+0xA0], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 000ABE5B rsqrtss xmm3, xmm0
        W32(c.esp + 0xA0u, c.xmm[3].u[0]);  // 000ABE5F movss [esp+0xA0], xmm3
        c.xmm[3] = M128(c.esp + 0xA0u);  // 000ABE68 movaps xmm3, [esp+0xA0]
        c.xmm[4] = c.xmm[3];  // 000ABE70 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000ABE73 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000ABE77 mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 000ABE7B subss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000ABE7F mulss xmm5, xmm3
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x7CB930u));  // 000ABE83 mulss xmm5, [0x007CB930]
        M128(c.esp + 0x180u) = c.xmm[5];  // 000ABE8B movaps [esp+0x180], xmm5
        c.eax = c.esp + 0x180u;  // 000ABE93 lea eax, [esp+0x180]
        goto loc_000ABEA1;  // 000ABE9A jmp 0x000ABEA1
    }
    c.eax = 0x7CB960u;  // 000ABE9C mov eax, 0x7CB960
loc_000ABEA1:
    c.edx = R32(c.eax);  // 000ABEA1 mov edx, [eax]
    LoadSS(c, 3, R32(0x909984u));  // 000ABEA3 movss xmm3, dword ptr [0x00909984]
    W32(c.esp + 0x50u, c.edx);  // 000ABEAB mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 000ABEAF mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000ABEB2 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 000ABEB6 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000ABEB9 mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 000ABEBC mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 000ABEC0 mov [esp+0x5C], eax
    c.xmm[0] = M128(c.esp + 0x50u);  // 000ABEC4 movaps xmm0, [esp+0x50]
    c.xmm[4] = c.xmm[0];  // 000ABEC9 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000ABECC shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000ABED0 mulps xmm1, xmm4
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000ABED3 shufps xmm3, xmm3, 0x00
    c.xmm[0] = c.xmm[1];  // 000ABED7 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000ABEDA mulps xmm0, xmm3
    goto loc_000ABF48;  // 000ABEDD jmp 0x000ABF48
loc_000ABEDF:
    c.eax = R32(c.esp + 0x1Cu);  // 000ABEDF mov eax, [esp+0x1C]
    c.ecx = c.esp + 0x8Cu;  // 000ABEE3 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 000ABEEA push ecx
    c.ecx = R32(c.eax + 0x20u);  // 000ABEEB mov ecx, [eax+0x20]
    c.edx = c.esp + 0x88u;  // 000ABEEE lea edx, [esp+0x88]
    Push(c, c.edx);  // 000ABEF5 push edx
    Push(c, c.ecx);  // 000ABEF6 push ecx
    CallAt(c, 0x000A06E0, 0x000ABEFC);  // 000ABEF7 call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x16Cu);  // 000ABEFC movaps xmm0, [esp+0x16C]
    c.xmm[5] = M128(c.esp + 0x15Cu);  // 000ABF04 movaps xmm5, [esp+0x15C]
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 000ABF0C movss xmm1, dword ptr [esp+0x90]
    LoadSS(c, 3, R32(c.esp + 0x98u));  // 000ABF15 movss xmm3, dword ptr [esp+0x98]
    c.xmm[7] = X86Xmm{};  // 000ABF1E xorps xmm7, xmm7
    c.ecx = R32(c.esp + 0x28u);  // 000ABF21 mov ecx, [esp+0x28]
    c.xmm[4] = c.xmm[0];  // 000ABF25 movaps xmm4, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000ABF28 shufps xmm1, xmm1, 0x00
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000ABF2C shufps xmm3, xmm3, 0x00
    c.xmm[2] = c.xmm[5];  // 000ABF30 movaps xmm2, xmm5
    MulPs(c.xmm[4], c.xmm[1]);  // 000ABF33 mulps xmm4, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 000ABF36 mulps xmm2, xmm3
    MulPs(c.xmm[5], c.xmm[1]);  // 000ABF39 mulps xmm5, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 000ABF3C mulps xmm0, xmm3
    c.esp = c.esp + 0xCu;  // 000ABF3F add esp, 0x0C
    AddPs(c.xmm[2], c.xmm[4]);  // 000ABF42 addps xmm2, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000ABF45 subps xmm0, xmm5
loc_000ABF48:
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 000ABF48 movss xmm1, dword ptr [ecx+0x0C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000ABF4D shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 000ABF51 mulps xmm2, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000ABF54 mulps xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 000ABF57 movss xmm1, dword ptr [ecx+0x24]
    fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
    c.xmm[6] = c.xmm[2];  // 000ABF5F movaps xmm6, xmm2
    c.xmm[4] = c.xmm[0];  // 000ABF62 movaps xmm4, xmm0
    if (fa > fb) {  // 000ABF65 jbe 0x000ABF6A
        c.xmm[1] = c.xmm[7];  // 000ABF67 movaps xmm1, xmm7
    }
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 000ABF6A movss xmm0, dword ptr [esp+0x70]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000ABF73 jbe 0x000ABF78
        c.xmm[1] = c.xmm[0];  // 000ABF75 movaps xmm1, xmm0
    }
    LoadSS(c, 3, R32(c.esp + 0x78u));  // 000ABF78 movss xmm3, dword ptr [esp+0x78]
    LoadSS(c, 7, R32(c.esp + 0x88u));  // 000ABF7E movss xmm7, dword ptr [esp+0x88]
    c.xmm[0] = c.xmm[1];  // 000ABF87 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000ABF8A mulss xmm0, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000ABF8E cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 000ABF92 cvtsi2ss xmm0, eax
    c.xmm[2] = c.xmm[0];  // 000ABF96 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 000ABF99 mulss xmm2, [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000ABF9F mulss xmm0, xmm7
    c.xmm[5] = c.xmm[0];  // 000ABFA3 movaps xmm5, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 000ABFA6 cvttss2si edx, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000ABFAA cvttss2si eax, xmm1
    c.eax = c.eax - c.edx;  // 000ABFAE sub eax, edx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000ABFB0 cvtsi2ss xmm1, eax
    c.ecx = c.edi;  // 000ABFB4 mov ecx, edi
    c.edx = R32(c.ecx);  // 000ABFB6 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000ABFB8 mov eax, [ecx+0x04]
    W32(c.esp + 0xB0u, c.edx);  // 000ABFBB mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x8u);  // 000ABFC2 mov edx, [ecx+0x08]
    W32(c.esp + 0xB4u, c.eax);  // 000ABFC5 mov [esp+0xB4], eax
    c.eax = R32(c.ecx + 0xCu);  // 000ABFCC mov eax, [ecx+0x0C]
    c.ecx = R32(c.edi);  // 000ABFCF mov ecx, [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000ABFD1 mulss xmm1, xmm3
    W32(c.esp + 0xBCu, c.eax);  // 000ABFD5 mov [esp+0xBC], eax
    c.eax = R32(c.edi + 0x8u);  // 000ABFDC mov eax, [edi+0x08]
    W32(c.esp + 0xB8u, c.edx);  // 000ABFDF mov [esp+0xB8], edx
    c.edx = R32(c.edi + 0x4u);  // 000ABFE6 mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000ABFE9 movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[6]);  // 000ABFF1 addps xmm0, xmm6
    AddPs(c.xmm[0], c.xmm[4]);  // 000ABFF4 addps xmm0, xmm4
    M128(c.esp + 0x140u) = c.xmm[0];  // 000ABFF7 movaps [esp+0x140], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000ABFFF movaps xmm0, [esp+0x20]
    SubPs(c.xmm[0], c.xmm[6]);  // 000AC004 subps xmm0, xmm6
    c.xmm[2] = c.xmm[1];  // 000AC007 movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000AC00A addss xmm2, xmm3
    c.xmm[3] = c.xmm[5];  // 000AC00E movaps xmm3, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 000AC011 addss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 000AC015 movaps xmm7, xmm0
    SubPs(c.xmm[0], c.xmm[4]);  // 000AC018 subps xmm0, xmm4
    M128(c.esp + 0x130u) = c.xmm[0];  // 000AC01B movaps [esp+0x130], xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 000AC023 movss xmm0, dword ptr [esp+0x140]
    W32(c.esp + 0xC8u, c.eax);  // 000AC02C mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x64u);  // 000AC033 mov eax, [esp+0x64]
    W32(c.esp + 0xC0u, c.ecx);  // 000AC037 mov [esp+0xC0], ecx
    c.ecx = R32(c.edi + 0xCu);  // 000AC03E mov ecx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000AC041 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x144u));  // 000AC045 movss xmm0, dword ptr [esp+0x144]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000AC04E movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x148u));  // 000AC053 movss xmm0, dword ptr [esp+0x148]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000AC05C movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ebx);  // 000AC061 mov [esi-0x14], ebx
    W32(c.esi - 0x10u, c.xmm[1].u[0]);  // 000AC064 movss [esi-0x10], xmm1
    W32(c.esi - 0xCu, c.xmm[5].u[0]);  // 000AC069 movss [esi-0x0C], xmm5
    AddPs(c.xmm[7], c.xmm[4]);  // 000AC06E addps xmm7, xmm4
    M128(c.esp + 0x120u) = c.xmm[7];  // 000AC071 movaps [esp+0x120], xmm7
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 000AC079 movss xmm0, dword ptr [esp+0x120]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000AC082 movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 000AC087 movss xmm0, dword ptr [esp+0x124]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000AC090 movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 000AC095 movss xmm0, dword ptr [esp+0x128]
    W32(c.esi, c.xmm[0].u[0]);  // 000AC09E movss [esi], xmm0
    W32(c.esi + 0x4u, c.ebx);  // 000AC0A2 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000AC0A5 movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[3].u[0]);  // 000AC0AA movss [esi+0x0C], xmm3
    W32(c.esp + 0xC4u, c.edx);  // 000AC0AF mov [esp+0xC4], edx
    W32(c.esp + 0xCCu, c.ecx);  // 000AC0B6 mov [esp+0xCC], ecx
    c.xmm[7] = M128(c.esp + 0xC0u);  // 000AC0BD movaps xmm7, [esp+0xC0]
    AddPs(c.xmm[7], c.xmm[6]);  // 000AC0C5 addps xmm7, xmm6
    SubPs(c.xmm[7], c.xmm[4]);  // 000AC0C8 subps xmm7, xmm4
    M128(c.esp + 0x110u) = c.xmm[7];  // 000AC0CB movaps [esp+0x110], xmm7
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 000AC0D3 movss xmm0, dword ptr [esp+0x110]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000AC0DC movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 000AC0E1 movss xmm0, dword ptr [esp+0x114]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 000AC0EA movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 000AC0EF movss xmm0, dword ptr [esp+0x118]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 000AC0F8 movss [esi+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 000AC0FD movss xmm0, dword ptr [esp+0x130]
    W32(c.esi + 0x1Cu, c.ebx);  // 000AC106 mov [esi+0x1C], ebx
    W32(c.esi + 0x20u, c.xmm[2].u[0]);  // 000AC109 movss [esi+0x20], xmm2
    W32(c.esi + 0x24u, c.xmm[5].u[0]);  // 000AC10E movss [esi+0x24], xmm5
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 000AC113 movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 000AC118 movss xmm0, dword ptr [esp+0x134]
    c.eax = c.eax + 0x60u;  // 000AC121 add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000AC124 movss [esi+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 000AC129 movss xmm0, dword ptr [esp+0x138]
    W32(c.esp + 0x64u, c.eax);  // 000AC132 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x68u);  // 000AC136 mov eax, [esp+0x68]
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 000AC13A movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.ebx);  // 000AC13F mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.xmm[2].u[0]);  // 000AC142 movss [esi+0x38], xmm2
    W32(c.esi + 0x3Cu, c.xmm[3].u[0]);  // 000AC147 movss [esi+0x3C], xmm3
    c.esi = c.esi + 0x60u;  // 000AC14C add esi, 0x60
    c.eax = c.eax - 1u;  // 000AC14F dec eax
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 000AC150 mov [esp+0x68], eax
    if (ua != 0) goto loc_000ABC7B;  // 000AC154 jnz 0x000ABC7B
    CallAt(c, 0x0009D240, 0x000AC15F);  // 000AC15A call 0x0009D240
    c.edx = R32(0x90259Cu);  // 000AC15F mov edx, [0x0090259C]
    c.esi = R32(c.edx + 0x380u);  // 000AC165 mov esi, [edx+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000AC171 jz 0x000AC185
        c.edx = c.esi;  // 000AC173 mov edx, esi
        c.ecx = 0x40358u;  // 000AC175 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AC17F);  // 000AC17A call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000AC17F mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Bu)));  // 000AC185 mov bl, byte ptr [esp+0x1B]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000AC1A4;  // 000AC18F jz 0x000AC1A4
    c.edx = (c.ebx & 0xFF);  // 000AC191 movzx edx, bl
    c.ecx = 0x4035Cu;  // 000AC194 mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000AC19E);  // 000AC199 call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000AC19E mov byte ptr [0x00902F7C], bl
loc_000AC1A4:
    c.edi = Pop(c);  // 000AC1A4 pop edi
    c.esi = Pop(c);  // 000AC1A5 pop esi
    c.ebx = Pop(c);  // 000AC1A6 pop ebx
    c.esp = c.ebp;  // 000AC1A7 mov esp, ebp
    c.ebp = Pop(c);  // 000AC1A9 pop ebp
    return Ret(c);  // 000AC1AA ret
}

// FxOp5b_DrawQuads (000AC3B0): (ecx the op's instance) an effect op's particles drawn as quads: the quad batch's material, the camera's matrix to the vertex shader, the fog off or on, the fade and depth range constants and the op's own shader pair set; the axes from the camera (FxCamera_BillboardAxes), the camera's place alone or a fixed frame (FxAxis_Frame) by the op's flags, then for each particle its place taken to the world, its colour packed (apsColor_PackScaled), its axes turned by its angle (apsSinCos) or, facing the camera's place, laid along its velocity, and four corners written
void FxOp5b_DrawQuads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000AC3B0 push ebp
    c.ebp = c.esp;  // 000AC3B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AC3B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1A4u;  // 000AC3B6 sub esp, 0x1A4
    Push(c, c.ebx);  // 000AC3BC push ebx
    Push(c, c.esi);  // 000AC3BD push esi
    Push(c, c.edi);  // 000AC3BE push edi
    c.edi = c.ecx;  // 000AC3BF mov edi, ecx
    c.eax = R32(c.edi);  // 000AC3C1 mov eax, [edi]
    c.ecx = R32(c.eax + 0x80u);  // 000AC3C3 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 000AC3C9 mov eax, [eax+0x7C]
    c.edx = R32(c.ecx + 0x34u);  // 000AC3CC mov edx, [ecx+0x34]
    c.eax = c.eax >> 3u;  // 000AC3CF shr eax, 0x03
    Push(c, 0x0u);  // 000AC3D2 push 0x00
    c.eax = c.eax & 0xFFFFFF01u;  // 000AC3D4 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 000AC3D9 push eax
    c.eax = R32(c.ecx + 0x30u);  // 000AC3DA mov eax, [ecx+0x30]
    Push(c, c.edx);  // 000AC3DD push edx
    Push(c, c.eax);  // 000AC3DE push eax
    W32(c.esp + 0x70u, c.edi);  // 000AC3DF mov [esp+0x70], edi
    CallAt(c, 0x0009D5B0, 0x000AC3E8);  // 000AC3E3 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000AC3E8 mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000AC3ED add eax, 0x190
    c.ecx = c.eax;  // 000AC3F2 mov ecx, eax
    c.edx = R32(c.ecx);  // 000AC3F4 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000AC3F6 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AC3FA mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000AC3FD mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AC401 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AC404 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000AC407 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000AC40B mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 000AC40F lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000AC412 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000AC414 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AC418 mov ecx, [edx+0x04]
    c.xmm[2] = M128(c.esp + 0x20u);  // 000AC41B movaps xmm2, [esp+0x20]
    W32(c.esp + 0x34u, c.ecx);  // 000AC420 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AC424 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AC427 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000AC42A mov [esp+0x38], ecx
    c.ecx = c.eax + 0x20u;  // 000AC42E lea ecx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.edx);  // 000AC431 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 000AC435 mov edx, [ecx]
    c.xmm[4] = M128(c.esp + 0x30u);  // 000AC437 movaps xmm4, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000AC43C mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AC440 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000AC443 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AC447 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AC44A mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000AC44D mov [esp+0x48], edx
    c.esp = c.esp + 0x10u;  // 000AC451 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000AC454 add eax, 0x30
    c.edx = R32(c.eax);  // 000AC457 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 000AC459 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AC45D mov ecx, [eax+0x04]
    c.xmm[3] = M128(c.esp + 0x30u);  // 000AC460 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 000AC465 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000AC469 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AC46C mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 000AC46F mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 000AC473 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000AC477 mov [esp+0x4C], eax
    c.xmm[5] = M128(c.esp + 0x40u);  // 000AC47B movaps xmm5, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000AC480 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 000AC483 shufps xmm0, xmm4, 0x44
    ShufPs(c.xmm[2], c.xmm[4], 0xEEu);  // 000AC487 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000AC48B movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000AC48E movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[5], 0x44u);  // 000AC491 shufps xmm1, xmm5, 0x44
    ShufPs(c.xmm[0], c.xmm[1], 0xDDu);  // 000AC495 shufps xmm0, xmm1, 0xDD
    ShufPs(c.xmm[4], c.xmm[1], 0x88u);  // 000AC499 shufps xmm4, xmm1, 0x88
    M128(c.esp + 0x30u) = c.xmm[4];  // 000AC49D movaps [esp+0x30], xmm4
    c.ecx = R32(c.esp + 0x30u);  // 000AC4A2 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 000AC4A6 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 000AC4AA mov eax, [esp+0x38]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000AC4AE movaps [esp+0x40], xmm0
    ShufPs(c.xmm[3], c.xmm[5], 0xEEu);  // 000AC4B3 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000AC4B7 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[3], 0x88u);  // 000AC4BA shufps xmm0, xmm3, 0x88
    ShufPs(c.xmm[2], c.xmm[3], 0xDDu);  // 000AC4BE shufps xmm2, xmm3, 0xDD
    M128(c.esp + 0x20u) = c.xmm[0];  // 000AC4C2 movaps [esp+0x20], xmm0
    M128(c.esp + 0x10u) = c.xmm[2];  // 000AC4C7 movaps [esp+0x10], xmm2
    W32(c.esp + 0xC0u, c.ecx);  // 000AC4CC mov [esp+0xC0], ecx
    W32(c.esp + 0xC4u, c.edx);  // 000AC4D3 mov [esp+0xC4], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 000AC4DA mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 000AC4DE mov edx, [esp+0x40]
    W32(c.esp + 0xCCu, c.ecx);  // 000AC4E2 mov [esp+0xCC], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000AC4E9 mov ecx, [esp+0x48]
    W32(c.esp + 0xC8u, c.eax);  // 000AC4ED mov [esp+0xC8], eax
    c.eax = R32(c.esp + 0x44u);  // 000AC4F4 mov eax, [esp+0x44]
    W32(c.esp + 0xD0u, c.edx);  // 000AC4F8 mov [esp+0xD0], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000AC4FF mov edx, [esp+0x4C]
    W32(c.esp + 0xD8u, c.ecx);  // 000AC503 mov [esp+0xD8], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000AC50A mov ecx, [esp+0x24]
    W32(c.esp + 0xD4u, c.eax);  // 000AC50E mov [esp+0xD4], eax
    c.eax = R32(c.esp + 0x20u);  // 000AC515 mov eax, [esp+0x20]
    W32(c.esp + 0xDCu, c.edx);  // 000AC519 mov [esp+0xDC], edx
    c.edx = R32(c.esp + 0x28u);  // 000AC520 mov edx, [esp+0x28]
    W32(c.esp + 0xE4u, c.ecx);  // 000AC524 mov [esp+0xE4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 000AC52B mov ecx, [esp+0x10]
    W32(c.esp + 0xE0u, c.eax);  // 000AC52F mov [esp+0xE0], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000AC536 mov eax, [esp+0x2C]
    W32(c.esp + 0xE8u, c.edx);  // 000AC53A mov [esp+0xE8], edx
    c.edx = R32(c.esp + 0x14u);  // 000AC541 mov edx, [esp+0x14]
    W32(c.esp + 0xF0u, c.ecx);  // 000AC545 mov [esp+0xF0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000AC54C mov ecx, [esp+0x1C]
    W32(c.esp + 0xECu, c.eax);  // 000AC550 mov [esp+0xEC], eax
    c.eax = R32(c.esp + 0x18u);  // 000AC557 mov eax, [esp+0x18]
    W32(c.esp + 0xF4u, c.edx);  // 000AC55B mov [esp+0xF4], edx
    W32(c.esp + 0xFCu, c.ecx);  // 000AC562 mov [esp+0xFC], ecx
    Push(c, 0x10u);  // 000AC569 push 0x10
    c.edx = c.esp + 0xC4u;  // 000AC56B lea edx, [esp+0xC4]
    c.ecx = 0x6u;  // 000AC572 mov ecx, 0x06
    W32(c.esp + 0xFCu, c.eax);  // 000AC577 mov [esp+0xFC], eax
    CallAt(c, 0x003E7490, 0x000AC583);  // 000AC57E call 0x003E7490
    c.eax = R32(0x90259Cu);  // 000AC583 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000AC588 mov esi, [eax+0x380]
    c.ecx = R32(0x902FA8u);  // 000AC58E mov ecx, [0x00902FA8]
    c.esi = c.esi & 0xFEFFFFFFu;  // 000AC594 and esi, 0xFEFFFFFF
    if (c.ecx != c.esi) {  // 000AC59C jz 0x000AC5B5
        c.edx = c.esi;  // 000AC59E mov edx, esi
        c.ecx = 0x40358u;  // 000AC5A0 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000AC5AA);  // 000AC5A5 call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000AC5AA mov eax, [0x0090259C]
        W32(0x902FA8u, c.esi);  // 000AC5AF mov [0x00902FA8], esi
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F7Cu)));  // 000AC5B5 mov cl, byte ptr [0x00902F7C]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 000AC5BD mov byte ptr [esp+0x0F], cl
    if (ua != 0) {  // 000AC5C1 jz 0x000AC5DB
        c.edx = 0u;  // 000AC5C3 xor edx, edx
        c.ecx = 0x4035Cu;  // 000AC5C5 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000AC5CF);  // 000AC5CA call 0x003E89F0
        c.eax = R32(0x90259Cu);  // 000AC5CF mov eax, [0x0090259C]
        W8(0x902F7Cu, uint8_t(0x0u));  // 000AC5D4 mov byte ptr [0x00902F7C], 0x00
    }
    c.edx = R32(c.eax + 0x394u);  // 000AC5DB mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000AC5E1 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 000AC5E7 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000AC5E8 mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000AC5EE mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000AC5F4 push ecx
    Push(c, c.edx);  // 000AC5F5 push edx
    Push(c, c.eax);  // 000AC5F6 push eax
    Push(c, 0xFFFFFFAAu);  // 000AC5F7 push 0xFFFFFFAA
    CallAt(c, 0x0009DB30, 0x000AC5FE);  // 000AC5F9 call 0x0009DB30
    c.ecx = R32(c.edi);  // 000AC5FE mov ecx, [edi]
    c.eax = R32(c.ecx + 0x80u);  // 000AC600 mov eax, [ecx+0x80]
    c.edx = R32(c.eax + 0x3Cu);  // 000AC606 mov edx, [eax+0x3C]
    c.eax = R32(c.eax + 0x38u);  // 000AC609 mov eax, [eax+0x38]
    Push(c, c.edx);  // 000AC60C push edx
    Push(c, c.eax);  // 000AC60D push eax
    Push(c, 0xFFFFFFABu);  // 000AC60E push 0xFFFFFFAB
    CallAt(c, 0x0009DBB0, 0x000AC615);  // 000AC610 call 0x0009DBB0
    Push(c, 0x909FF0u);  // 000AC615 push 0x909FF0
    CallAt(c, 0x000760C0, 0x000AC61F);  // 000AC61A call 0x000760C0
    Push(c, 0x909FECu);  // 000AC61F push 0x909FEC
    CallAt(c, 0x000760A0, 0x000AC629);  // 000AC624 call 0x000760A0
    c.eax = R32(c.edi);  // 000AC629 mov eax, [edi]
    c.ecx = R32(c.eax + 0x7Cu);  // 000AC62B mov ecx, [eax+0x7C]
    c.esp = c.esp + 0x28u;  // 000AC62E add esp, 0x28
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x5Cu, 0x0u);  // 000AC634 mov dword ptr [esp+0x5C], 0x00
    if ((ua & ub) != 0) {  // 000AC63C jz 0x000AC660
        c.ecx = c.esp + 0x140u;  // 000AC63E lea ecx, [esp+0x140]
        Push(c, c.ecx);  // 000AC645 push ecx
        c.edx = c.esp + 0x154u;  // 000AC646 lea edx, [esp+0x154]
        Push(c, c.edx);  // 000AC64D push edx
        c.eax = c.esp + 0x88u;  // 000AC64E lea eax, [esp+0x88]
        Push(c, c.eax);  // 000AC655 push eax
        CallAt(c, 0x0009D900, 0x000AC65B);  // 000AC656 call 0x0009D900
        c.esp = c.esp + 0xCu;  // 000AC65B add esp, 0x0C
        goto loc_000AC6CC;  // 000AC65E jmp 0x000AC6CC
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 000AC663 jz 0x000AC6A2
        c.ecx = R32(0x90259Cu);  // 000AC665 mov ecx, [0x0090259C]
        c.ecx = c.ecx + 0x250u;  // 000AC66B add ecx, 0x250
        c.edx = R32(c.ecx);  // 000AC671 mov edx, [ecx]
        W32(c.esp + 0x80u, c.edx);  // 000AC673 mov [esp+0x80], edx
        c.eax = R32(c.ecx + 0x4u);  // 000AC67A mov eax, [ecx+0x04]
        W32(c.esp + 0x84u, c.eax);  // 000AC67D mov [esp+0x84], eax
        c.edx = R32(c.ecx + 0x8u);  // 000AC684 mov edx, [ecx+0x08]
        W32(c.esp + 0x88u, c.edx);  // 000AC687 mov [esp+0x88], edx
        c.eax = R32(c.ecx + 0xCu);  // 000AC68E mov eax, [ecx+0x0C]
        W32(c.esp + 0x5Cu, 0x1u);  // 000AC691 mov dword ptr [esp+0x5C], 0x01
        W32(c.esp + 0x8Cu, c.eax);  // 000AC699 mov [esp+0x8C], eax
        goto loc_000AC6CC;  // 000AC6A0 jmp 0x000AC6CC
    }
    c.ecx = c.esp + 0x140u;  // 000AC6A2 lea ecx, [esp+0x140]
    Push(c, c.ecx);  // 000AC6A9 push ecx
    c.edx = c.esp + 0x154u;  // 000AC6AA lea edx, [esp+0x154]
    Push(c, c.edx);  // 000AC6B1 push edx
    c.edx = R32(c.eax + 0x80u);  // 000AC6B2 mov edx, [eax+0x80]
    c.ecx = c.esp + 0x88u;  // 000AC6B8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 000AC6BF push ecx
    c.edx = c.edx + 0x10u;  // 000AC6C0 add edx, 0x10
    Push(c, c.edx);  // 000AC6C3 push edx
    CallAt(c, 0x0009DDB0, 0x000AC6C9);  // 000AC6C4 call 0x0009DDB0
    c.esp = c.esp + 0x10u;  // 000AC6C9 add esp, 0x10
loc_000AC6CC:
    c.eax = R32(c.edi);  // 000AC6CC mov eax, [edi]
    c.ebx = R32(c.eax + 0x74u);  // 000AC6CE mov ebx, [eax+0x74]
    if (c.ebx == 0) goto loc_000ACBBA;  // 000AC6D3 jz 0x000ACBBA
    Push(c, c.ebx);  // 000AC6D9 push ebx
    CallAt(c, 0x0009D200, 0x000AC6DF);  // 000AC6DA call 0x0009D200
    c.esp = c.esp + 0x4u;  // 000AC6DF add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 000AC6E4 mov [esp+0x68], eax
    if (ua == 0) goto loc_000ACBBA;  // 000AC6E8 jz 0x000ACBBA
    c.ecx = R32(c.edi);  // 000AC6EE mov ecx, [edi]
    c.edx = R32(c.ecx + 0x78u);  // 000AC6F0 mov edx, [ecx+0x78]
    c.ecx = R32(c.ecx + 0x70u);  // 000AC6F3 mov ecx, [ecx+0x70]
    W32(c.esp + 0x78u, c.edx);  // 000AC6F6 mov [esp+0x78], edx
    c.esi = c.eax + 0x20u;  // 000AC6FA lea esi, [eax+0x20]
    W32(c.esp + 0x64u, c.ebx);  // 000AC6FD mov [esp+0x64], ebx
    goto loc_000AC710;  // 000AC701 jmp 0x000AC710
loc_000AC703:
    c.ecx = R32(c.esp + 0x70u);  // 000AC703 mov ecx, [esp+0x70]
    c.edi = R32(c.esp + 0x60u);  // 000AC707 mov edi, [esp+0x60]
    goto loc_000AC710;  // 000AC70B jmp 0x000AC710
loc_000AC710:
    c.edx = R32(c.esp + 0x78u);  // 000AC710 mov edx, [esp+0x78]
    c.edi = R32(c.edi);  // 000AC714 mov edi, [edi]
    c.ebx = c.ecx;  // 000AC716 mov ebx, ecx
    c.xmm[0] = M128(c.ebx);  // 000AC718 movups xmm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000AC71B add ecx, edx
    c.eax = c.esp + 0x10u;  // 000AC71D lea eax, [esp+0x10]
    Push(c, c.eax);  // 000AC721 push eax
    W32(c.esp + 0x74u, c.ecx);  // 000AC722 mov [esp+0x74], ecx
    c.edi = c.edi + 0x10u;  // 000AC726 add edi, 0x10
    c.ecx = c.esp + 0x1A4u;  // 000AC729 lea ecx, [esp+0x1A4]
    Push(c, c.edi);  // 000AC730 push edi
    Push(c, c.ecx);  // 000AC731 push ecx
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 000AC732 movaps [esp+0x1C], xmm0
    CallAt(c, 0x00097BA0, 0x000AC73C);  // 000AC737 call 0x00097BA0
    c.edi = c.eax;  // 000AC73C mov edi, eax
    c.edx = c.eax;  // 000AC73E mov edx, eax
    c.eax = R32(c.edx);  // 000AC740 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 000AC742 mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 000AC745 mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x8u);  // 000AC749 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000AC74C mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000AC750 mov eax, [esp+0x6C]
    c.eax = R32(c.eax);  // 000AC754 mov eax, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 000AC756 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0xCu);  // 000AC75A mov ecx, [edx+0x0C]
    c.edx = c.ebx + 0x10u;  // 000AC75D lea edx, [ebx+0x10]
    Push(c, c.edx);  // 000AC760 push edx
    c.eax = c.eax + 0x60u;  // 000AC761 add eax, 0x60
    Push(c, c.eax);  // 000AC764 push eax
    W32(c.esp + 0x30u, c.ecx);  // 000AC765 mov [esp+0x30], ecx
    CallAt(c, 0x000A7670, 0x000AC76E);  // 000AC769 call 0x000A7670
    c.ecx = c.eax;  // 000AC76E mov ecx, eax
    c.eax = R32(c.esp + 0x70u);  // 000AC770 mov eax, [esp+0x70]
    c.esp = c.esp + 0x14u;  // 000AC774 add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0x6Cu, c.ecx);  // 000AC779 mov [esp+0x6C], ecx
    if (ua == 0) goto loc_000AC964;  // 000AC77D jz 0x000AC964
    c.xmm[0] = M128(c.esp + 0x80u);  // 000AC783 movaps xmm0, [esp+0x80]
    c.xmm[1] = M128(c.ebx + 0x2Cu);  // 000AC78B movups xmm1, [ebx+0x2C]
    c.xmm[5] = M128(0x7CBD80u);  // 000AC78F movaps xmm5, [0x007CBD80]
    c.xmm[6] = M128(0x7CBDC0u);  // 000AC796 movaps xmm6, [0x007CBDC0]
    c.edx = c.edi;  // 000AC79D mov edx, edi
    c.eax = R32(c.edx);  // 000AC79F mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 000AC7A1 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 000AC7A5 mov eax, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 000AC7A8 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 000AC7AC mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AC7AF mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 000AC7B2 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 000AC7B6 mov [esp+0x2C], edx
    c.xmm[2] = M128(c.esp + 0x20u);  // 000AC7BA movaps xmm2, [esp+0x20]
    SubPs(c.xmm[2], c.xmm[0]);  // 000AC7BF subps xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 000AC7C2 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000AC7C5 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000AC7C8 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000AC7CB movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000AC7CE shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000AC7D2 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AC7D6 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AC7DA addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000AC7DE xorps xmm3, xmm3
    M128(c.esp + 0x190u) = c.xmm[0];  // 000AC7E1 movaps [esp+0x190], xmm0
    LoadSS(c, 4, R32(c.esp + 0x190u));  // 000AC7E9 movss xmm4, dword ptr [esp+0x190]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000AC7F5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x20u) = c.xmm[2];  // 000AC7F9 movaps [esp+0x20], xmm2
    if (EvenParity(ua & ub)) {  // 000AC7FE jnp 0x000AC852
        c.xmm[4] = c.xmm[5];  // 000AC800 movaps xmm4, xmm5
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 000AC803 andnps xmm4, xmm0
        M128(c.esp + 0x90u) = c.xmm[4];  // 000AC806 movaps [esp+0x90], xmm4
        { float a = c.xmm[0].f[0], b = c.xmm[4].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000AC80E rsqrtss xmm0, xmm4
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 000AC812 movss [esp+0x90], xmm0
        c.xmm[0] = M128(c.esp + 0x90u);  // 000AC81B movaps xmm0, [esp+0x90]
        c.xmm[7] = c.xmm[0];  // 000AC823 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000AC826 mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 000AC82A mulss xmm7, xmm4
        c.xmm[4] = c.xmm[6];  // 000AC82E movaps xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 000AC831 subss xmm4, xmm7
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000AC835 mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x7CBDD0u));  // 000AC839 mulss xmm4, [0x007CBDD0]
        M128(c.esp + 0x180u) = c.xmm[4];  // 000AC841 movaps [esp+0x180], xmm4
        c.eax = c.esp + 0x180u;  // 000AC849 lea eax, [esp+0x180]
        goto loc_000AC857;  // 000AC850 jmp 0x000AC857
    }
    c.eax = 0x7CBE00u;  // 000AC852 mov eax, 0x7CBE00
loc_000AC857:
    c.edx = R32(c.eax);  // 000AC857 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 000AC859 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 000AC85D mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000AC860 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 000AC864 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AC867 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000AC86A mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.edx);  // 000AC86E mov [esp+0x38], edx
    c.xmm[0] = M128(c.esp + 0x30u);  // 000AC872 movaps xmm0, [esp+0x30]
    c.xmm[4] = c.xmm[0];  // 000AC877 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 000AC87A shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 000AC87E mulps xmm1, xmm4
    c.xmm[0] = c.xmm[2];  // 000AC881 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xC9u);  // 000AC884 shufps xmm0, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[1]);  // 000AC888 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[1];  // 000AC88B movaps xmm4, xmm1
    ShufPs(c.xmm[4], c.xmm[1], 0xC9u);  // 000AC88E shufps xmm4, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[4]);  // 000AC892 mulps xmm2, xmm4
    SubPs(c.xmm[2], c.xmm[0]);  // 000AC895 subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 000AC898 shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 000AC89C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 000AC89F mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000AC8A2 movaps xmm4, xmm0
    c.xmm[7] = c.xmm[0];  // 000AC8A5 movaps xmm7, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000AC8A8 shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000AC8AC shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000AC8B0 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AC8B4 addss xmm0, xmm4
    M128(c.esp + 0x160u) = c.xmm[0];  // 000AC8B8 movaps [esp+0x160], xmm0
    LoadSS(c, 4, R32(c.esp + 0x160u));  // 000AC8C0 movss xmm4, dword ptr [esp+0x160]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 000AC8CC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000AC8D0 jnp 0x000AC921
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 000AC8D2 andnps xmm5, xmm0
        c.xmm[0] = c.xmm[5];  // 000AC8D5 movaps xmm0, xmm5
        M128(c.esp + 0x90u) = c.xmm[0];  // 000AC8D8 movaps [esp+0x90], xmm0
        { float a = c.xmm[4].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[4].f[0] = 1.0f / std::sqrt(b); }  // 000AC8E0 rsqrtss xmm4, xmm0
        W32(c.esp + 0x90u, c.xmm[4].u[0]);  // 000AC8E4 movss [esp+0x90], xmm4
        c.xmm[4] = M128(c.esp + 0x90u);  // 000AC8ED movaps xmm4, [esp+0x90]
        c.xmm[5] = c.xmm[4];  // 000AC8F5 movaps xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000AC8F8 mulss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 000AC8FC mulss xmm5, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[5].f[0];  // 000AC900 subss xmm6, xmm5
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 000AC904 mulss xmm6, xmm4
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x7CBDD0u));  // 000AC908 mulss xmm6, [0x007CBDD0]
        M128(c.esp + 0x170u) = c.xmm[6];  // 000AC910 movaps [esp+0x170], xmm6
        c.eax = c.esp + 0x170u;  // 000AC918 lea eax, [esp+0x170]
        goto loc_000AC926;  // 000AC91F jmp 0x000AC926
    }
    c.eax = 0x7CBE00u;  // 000AC921 mov eax, 0x7CBE00
loc_000AC926:
    c.edx = R32(c.eax);  // 000AC926 mov edx, [eax]
    LoadSS(c, 4, R32(0x909984u));  // 000AC928 movss xmm4, dword ptr [0x00909984]
    W32(c.esp + 0x40u, c.edx);  // 000AC930 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 000AC934 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 000AC937 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 000AC93B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AC93E mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000AC941 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 000AC945 mov [esp+0x4C], eax
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AC949 movaps xmm0, [esp+0x40]
    c.xmm[5] = c.xmm[0];  // 000AC94E movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 000AC951 shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[5]);  // 000AC955 mulps xmm2, xmm5
    ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 000AC958 shufps xmm4, xmm4, 0x00
    c.xmm[0] = c.xmm[2];  // 000AC95C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[4]);  // 000AC95F mulps xmm0, xmm4
    goto loc_000AC9C3;  // 000AC962 jmp 0x000AC9C3
loc_000AC964:
    c.eax = R32(c.ebx + 0x20u);  // 000AC964 mov eax, [ebx+0x20]
    c.ecx = c.esp + 0x7Cu;  // 000AC967 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 000AC96B push ecx
    c.edx = c.esp + 0x78u;  // 000AC96C lea edx, [esp+0x78]
    Push(c, c.edx);  // 000AC970 push edx
    Push(c, c.eax);  // 000AC971 push eax
    CallAt(c, 0x000A06E0, 0x000AC977);  // 000AC972 call 0x000A06E0
    c.xmm[0] = M128(c.esp + 0x15Cu);  // 000AC977 movaps xmm0, [esp+0x15C]
    c.xmm[5] = M128(c.esp + 0x14Cu);  // 000AC97F movaps xmm5, [esp+0x14C]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 000AC987 movss xmm2, dword ptr [esp+0x80]
    LoadSS(c, 3, R32(c.esp + 0x88u));  // 000AC990 movss xmm3, dword ptr [esp+0x88]
    c.ecx = R32(c.esp + 0x78u);  // 000AC999 mov ecx, [esp+0x78]
    c.xmm[4] = c.xmm[0];  // 000AC99D movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 000AC9A0 shufps xmm3, xmm3, 0x00
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000AC9A4 shufps xmm2, xmm2, 0x00
    c.xmm[1] = c.xmm[5];  // 000AC9A8 movaps xmm1, xmm5
    MulPs(c.xmm[1], c.xmm[3]);  // 000AC9AB mulps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[3]);  // 000AC9AE mulps xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 000AC9B1 xorps xmm3, xmm3
    MulPs(c.xmm[4], c.xmm[2]);  // 000AC9B4 mulps xmm4, xmm2
    MulPs(c.xmm[5], c.xmm[2]);  // 000AC9B7 mulps xmm5, xmm2
    c.esp = c.esp + 0xCu;  // 000AC9BA add esp, 0x0C
    AddPs(c.xmm[1], c.xmm[4]);  // 000AC9BD addps xmm1, xmm4
    SubPs(c.xmm[0], c.xmm[5]);  // 000AC9C0 subps xmm0, xmm5
loc_000AC9C3:
    LoadSS(c, 2, R32(c.ebx + 0xCu));  // 000AC9C3 movss xmm2, dword ptr [ebx+0x0C]
    c.edx = c.edi;  // 000AC9C8 mov edx, edi
    c.eax = R32(c.edx);  // 000AC9CA mov eax, [edx]
    W32(c.esp + 0xB0u, c.eax);  // 000AC9CC mov [esp+0xB0], eax
    c.eax = R32(c.edx + 0x4u);  // 000AC9D3 mov eax, [edx+0x04]
    W32(c.esp + 0xB4u, c.eax);  // 000AC9D6 mov [esp+0xB4], eax
    c.eax = R32(c.edx + 0x8u);  // 000AC9DD mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AC9E0 mov edx, [edx+0x0C]
    W32(c.esp + 0xB8u, c.eax);  // 000AC9E3 mov [esp+0xB8], eax
    c.eax = R32(c.edi);  // 000AC9EA mov eax, [edi]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000AC9EC shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 000AC9F0 mulps xmm0, xmm2
    MulPs(c.xmm[1], c.xmm[2]);  // 000AC9F3 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000AC9F6 movaps xmm2, xmm0
    W32(c.esp + 0xBCu, c.edx);  // 000AC9F9 mov [esp+0xBC], edx
    c.edx = R32(c.edi + 0x4u);  // 000ACA00 mov edx, [edi+0x04]
    c.xmm[0] = M128(c.esp + 0xB0u);  // 000ACA03 movaps xmm0, [esp+0xB0]
    AddPs(c.xmm[0], c.xmm[1]);  // 000ACA0B addps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 000ACA0E addps xmm0, xmm2
    M128(c.esp + 0x130u) = c.xmm[0];  // 000ACA11 movaps [esp+0x130], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 000ACA19 movaps xmm0, [esp+0x10]
    SubPs(c.xmm[0], c.xmm[1]);  // 000ACA1E subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000ACA21 movaps xmm4, xmm0
    W32(c.esp + 0xA0u, c.eax);  // 000ACA24 mov [esp+0xA0], eax
    c.eax = R32(c.edi + 0x8u);  // 000ACA2B mov eax, [edi+0x08]
    SubPs(c.xmm[0], c.xmm[2]);  // 000ACA2E subps xmm0, xmm2
    M128(c.esp + 0x120u) = c.xmm[0];  // 000ACA31 movaps [esp+0x120], xmm0
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 000ACA39 movss xmm0, dword ptr [esp+0x130]
    W32(c.esp + 0xA8u, c.eax);  // 000ACA42 mov [esp+0xA8], eax
    c.eax = R32(c.esp + 0x68u);  // 000ACA49 mov eax, [esp+0x68]
    W32(c.esp + 0xA4u, c.edx);  // 000ACA4D mov [esp+0xA4], edx
    c.edx = R32(c.edi + 0xCu);  // 000ACA54 mov edx, [edi+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 000ACA57 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 000ACA5B movss xmm0, dword ptr [esp+0x134]
    W32(c.esi - 0x1Cu, c.xmm[0].u[0]);  // 000ACA64 movss [esi-0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 000ACA69 movss xmm0, dword ptr [esp+0x138]
    W32(c.esi - 0x18u, c.xmm[0].u[0]);  // 000ACA72 movss [esi-0x18], xmm0
    W32(c.esi - 0x14u, c.ecx);  // 000ACA77 mov [esi-0x14], ecx
    W32(c.esi - 0x10u, c.xmm[3].u[0]);  // 000ACA7A movss [esi-0x10], xmm3
    W32(c.esi - 0xCu, c.xmm[3].u[0]);  // 000ACA7F movss [esi-0x0C], xmm3
    AddPs(c.xmm[4], c.xmm[2]);  // 000ACA84 addps xmm4, xmm2
    M128(c.esp + 0x110u) = c.xmm[4];  // 000ACA87 movaps [esp+0x110], xmm4
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 000ACA8F movss xmm0, dword ptr [esp+0x110]
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 000ACA98 movss [esi-0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 000ACA9D movss xmm0, dword ptr [esp+0x114]
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 000ACAA6 movss [esi-0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 000ACAAB movss xmm0, dword ptr [esp+0x118]
    W32(c.esi, c.xmm[0].u[0]);  // 000ACAB4 movss [esi], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000ACAB8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.ecx);  // 000ACAC0 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 000ACAC3 movss [esi+0x08], xmm3
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000ACAC8 movss [esi+0x0C], xmm0
    W32(c.esp + 0xACu, c.edx);  // 000ACACD mov [esp+0xAC], edx
    c.xmm[4] = M128(c.esp + 0xA0u);  // 000ACAD4 movaps xmm4, [esp+0xA0]
    AddPs(c.xmm[4], c.xmm[1]);  // 000ACADC addps xmm4, xmm1
    SubPs(c.xmm[4], c.xmm[2]);  // 000ACADF subps xmm4, xmm2
    M128(c.esp + 0x100u) = c.xmm[4];  // 000ACAE2 movaps [esp+0x100], xmm4
    LoadSS(c, 1, R32(c.esp + 0x100u));  // 000ACAEA movss xmm1, dword ptr [esp+0x100]
    W32(c.esi + 0x10u, c.xmm[1].u[0]);  // 000ACAF3 movss [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x104u));  // 000ACAF8 movss xmm1, dword ptr [esp+0x104]
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 000ACB01 movss [esi+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x108u));  // 000ACB06 movss xmm1, dword ptr [esp+0x108]
    W32(c.esi + 0x18u, c.xmm[1].u[0]);  // 000ACB0F movss [esi+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x120u));  // 000ACB14 movss xmm1, dword ptr [esp+0x120]
    W32(c.esi + 0x1Cu, c.ecx);  // 000ACB1D mov [esi+0x1C], ecx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 000ACB20 movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[3].u[0]);  // 000ACB25 movss [esi+0x24], xmm3
    W32(c.esi + 0x28u, c.xmm[1].u[0]);  // 000ACB2A movss [esi+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x124u));  // 000ACB2F movss xmm1, dword ptr [esp+0x124]
    c.eax = c.eax + 0x60u;  // 000ACB38 add eax, 0x60
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 000ACB3B movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x128u));  // 000ACB40 movss xmm1, dword ptr [esp+0x128]
    W32(c.esp + 0x68u, c.eax);  // 000ACB49 mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x64u);  // 000ACB4D mov eax, [esp+0x64]
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 000ACB51 movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.ecx);  // 000ACB56 mov [esi+0x34], ecx
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 000ACB59 movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 000ACB5E movss [esi+0x3C], xmm0
    c.esi = c.esi + 0x60u;  // 000ACB63 add esi, 0x60
    c.eax = c.eax - 1u;  // 000ACB66 dec eax
    ua = c.eax;
    W32(c.esp + 0x64u, c.eax);  // 000ACB67 mov [esp+0x64], eax
    if (ua != 0) goto loc_000AC703;  // 000ACB6B jnz 0x000AC703
    CallAt(c, 0x0009D240, 0x000ACB76);  // 000ACB71 call 0x0009D240
    c.eax = R32(0x90259Cu);  // 000ACB76 mov eax, [0x0090259C]
    c.esi = R32(c.eax + 0x380u);  // 000ACB7B mov esi, [eax+0x380]
    if (R32(0x902FA8u) != c.esi) {  // 000ACB87 jz 0x000ACB9B
        c.edx = c.esi;  // 000ACB89 mov edx, esi
        c.ecx = 0x40358u;  // 000ACB8B mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000ACB95);  // 000ACB90 call 0x003E89F0
        W32(0x902FA8u, c.esi);  // 000ACB95 mov [0x00902FA8], esi
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 000ACB9B mov bl, byte ptr [esp+0x0F]
    if (uint32_t(R8(0x902F7Cu)) == (c.ebx & 0xFF)) goto loc_000ACBBA;  // 000ACBA5 jz 0x000ACBBA
    c.edx = (c.ebx & 0xFF);  // 000ACBA7 movzx edx, bl
    c.ecx = 0x4035Cu;  // 000ACBAA mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x000ACBB4);  // 000ACBAF call 0x003E89F0
    W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 000ACBB4 mov byte ptr [0x00902F7C], bl
loc_000ACBBA:
    c.edi = Pop(c);  // 000ACBBA pop edi
    c.esi = Pop(c);  // 000ACBBB pop esi
    c.ebx = Pop(c);  // 000ACBBC pop ebx
    c.esp = c.ebp;  // 000ACBBD mov esp, ebp
    c.ebp = Pop(c);  // 000ACBBF pop ebp
    return Ret(c);  // 000ACBC0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000A66B0) { decomp::FxOp31_Draw(ctx); }
DECOMP_FUNC(000A7930) { decomp::FxOp53_DrawQuads(ctx); }
DECOMP_FUNC(000A8390) { decomp::FxOpdd_DrawQuads(ctx); }
DECOMP_FUNC(000A8DB0) { decomp::FxOpGrid_DrawQuads(ctx); }
DECOMP_FUNC(000A98B0) { decomp::FxOp1dd_DrawQuads(ctx); }
DECOMP_FUNC(000AA380) { decomp::FxOp9d5_DrawQuads(ctx); }
DECOMP_FUNC(000AAE90) { decomp::FxOpd5_DrawQuads(ctx); }
DECOMP_FUNC(000AB8F0) { decomp::FxOp15b_DrawQuads(ctx); }
DECOMP_FUNC(000AC3B0) { decomp::FxOp5b_DrawQuads(ctx); }
