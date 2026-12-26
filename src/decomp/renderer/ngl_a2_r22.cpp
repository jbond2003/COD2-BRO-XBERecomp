// agent 2, round 22: renderer gamma ramp, model relocation and loading, anim channel blending, drafted by
// tools/decomp/draft.py and reviewed against the game's listing, register for register (src/decomp/regs.h); checked
// with made-up cases (tools/decomp/tests/a2_r22.h) and autotest.py.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// x87 stack slot i
inline double& ST_a2r22(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// the flags lahf gives after ucomiss a, b: ZF (0x40), PF (0x4), CF (0x1), with bit 1 always set
inline uint32_t LahfOf_a2r22(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a2r22(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}

// nglGamma_BuildRamp (000726C0): (): when the gamma setting (+0x3b4 of [0x90259c]) differs from the cached
// [0x8a30f8]: cached, then the ramp texture [0x902e70] (width +0x10, height +0x14) locked (0x6a820), every texel set
// (0x6a900) to 0xff minus the rounded ramp value of its position from the black, mid and white points (+0x3c4,
// +0x3c8) at that gamma, and unlocked (0x6a860)
void nglGamma_BuildRamp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(0x90259Cu);  // 000726C0 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x8A30F8u));  // 000726C6 movss xmm0, dword ptr [0x008A30F8]
    c.esp = c.esp - 0x18u;  // 000726CE sub esp, 0x18
    SetHigh8(c.eax, LahfOf_a2r22(c.xmm[0].f[0], F(c.ecx + 0x3B4u)));  // 000726D8 lahf
    if (!EvenParity_a2r22(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000728C2;  // 000726DC jnp 0x000728C2
    c.edx = R32(0x902E70u);  // 000726E2 mov edx, [0x00902E70]
    LoadSS(c, 0, R32(c.ecx + 0x3B4u));  // 000726E8 movss xmm0, dword ptr [ecx+0x3B4]
    c.xmm[2] = X86Xmm{};  // 000726F0 xorps xmm2, xmm2
    LoadSS(c, 1, R32(0x83EB20u));  // 000726F3 movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 000726FB push ebx
    c.ebx = R32(c.edx + 0x14u);  // 000726FC mov ebx, [edx+0x14]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(R32(c.edx + 0x10u)));  // 000726FF imul ebx, [edx+0x10]
    c.xmm[3] = c.xmm[0];  // 00072703 movaps xmm3, xmm0
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.ebp);  // 00072709 push ebp
    SetHigh8(c.eax, LahfOf_a2r22(fa, fb));  // 0007270A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 0007270E push esi
    Push(c, c.edi);  // 0007270F push edi
    W32(0x8A30F8u, c.xmm[0].u[0]);  // 00072710 movss [0x008A30F8], xmm0
    if (!EvenParity_a2r22(ua & ub)) {  // 00072718 jp 0x00072722
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0007271A movss [esp+0x10], xmm2
        goto loc_0007275B;  // 00072720 jmp 0x0007275B
    }
    LoadSS(c, 4, R32(c.ecx + 0x3C8u));  // 00072722 movss xmm4, dword ptr [ecx+0x3C8]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.ecx + 0x3C4u);  // 0007272A subss xmm4, [ecx+0x3C4]
    LoadSS(c, 0, R32(c.ecx + 0x3C8u));  // 00072732 movss xmm0, dword ptr [ecx+0x3C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 0007273A divss xmm0, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x3C4u));  // 0007273E movss xmm4, dword ptr [ecx+0x3C4]
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 00072746 divss xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 0007274A movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0007274D subss xmm3, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00072751 mulss xmm0, xmm3
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00072755 movss [esp+0x10], xmm0
loc_0007275B:
    LoadSS(c, 3, R32(c.ecx + 0x3C8u));  // 0007275B movss xmm3, dword ptr [ecx+0x3C8]
    SetHigh8(c.eax, LahfOf_a2r22(c.xmm[3].f[0], c.xmm[2].f[0]));  // 00072766 lahf
    if (!EvenParity_a2r22(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0007276A jp 0x00072774
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0007276C movss [esp+0x14], xmm2
        goto loc_000727AD;  // 00072772 jmp 0x000727AD
    }
    LoadSS(c, 4, R32(c.ecx + 0x3C8u));  // 00072774 movss xmm4, dword ptr [ecx+0x3C8]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.ecx + 0x3C4u);  // 0007277C subss xmm4, [ecx+0x3C4]
    LoadSS(c, 0, R32(c.ecx + 0x3C8u));  // 00072784 movss xmm0, dword ptr [ecx+0x3C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 0007278C divss xmm0, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x3C4u));  // 00072790 movss xmm4, dword ptr [ecx+0x3C4]
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 00072798 divss xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 0007279C movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0007279F subss xmm3, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000727A3 mulss xmm0, xmm3
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000727A7 movss [esp+0x14], xmm0
loc_000727AD:
    LoadSS(c, 3, R32(c.ecx + 0x3C4u));  // 000727AD movss xmm3, dword ptr [ecx+0x3C4]
    SetHigh8(c.eax, LahfOf_a2r22(c.xmm[3].f[0], c.xmm[2].f[0]));  // 000727B8 lahf
    if (!EvenParity_a2r22(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000727BC jp 0x000727C6
        W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 000727BE movss [esp+0x18], xmm2
        goto loc_000727FC;  // 000727C4 jmp 0x000727FC
    }
    LoadSS(c, 2, R32(c.ecx + 0x3C8u));  // 000727C6 movss xmm2, dword ptr [ecx+0x3C8]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x3C4u);  // 000727CE subss xmm2, [ecx+0x3C4]
    LoadSS(c, 0, R32(c.ecx + 0x3C8u));  // 000727D6 movss xmm0, dword ptr [ecx+0x3C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000727DE divss xmm0, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x3C4u));  // 000727E2 movss xmm2, dword ptr [ecx+0x3C4]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 000727EA divss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000727EE subss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000727F2 mulss xmm0, xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000727F6 movss [esp+0x18], xmm0
loc_000727FC:
    c.esi = 0u;  // 000727FC xor esi, esi
    Push(c, c.esi);  // 000727FE push esi
    Push(c, c.edx);  // 000727FF push edx
    c.edi = 0u;  // 00072800 xor edi, edi
    CallAt(c, 0x0006A820, 0x00072807);  // 00072802 call 0x0006A820
    c.esp = c.esp + 0x8u;  // 00072807 add esp, 0x08
    c.ebp = 0u;  // 0007280A xor ebp, ebp
    if (int32_t(c.ebx) <= 0) goto loc_000728AF;  // 0007280E jle 0x000728AF
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00072814 cvtsi2ss xmm0, ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00072818 movss [esp+0x1C], xmm0
    c.edi = c.edi;  // 0007281E mov edi, edi
loc_00072820:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00072820 movss xmm2, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00072826 cvtsi2ss xmm0, ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x1Cu);  // 0007282A divss xmm0, [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00072833 jbe 0x0007284C
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 00072835 movss xmm1, dword ptr [esp+0x14]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0007283B subss xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0007283F subss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00072843 divss xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 00072847 movaps xmm1, xmm0
        goto loc_0007285D;  // 0007284A jmp 0x0007285D
    }
    c.xmm[1] = c.xmm[2];  // 0007284C movaps xmm1, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x18u);  // 0007284F subss xmm2, [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00072855 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 00072859 divss xmm1, xmm2
loc_0007285D:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB8Cu));  // 0007285D mulss xmm1, [0x0083EB8C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00072865 movss [esp+0x20], xmm1
    x87_push(c, double(F(c.esp + 0x20u)));  // 0007286B fld [esp+0x20]
    { ST_a2r22(c, 0) = x87_round(c, ST_a2r22(c, 0)); }  // 0007286F frndint
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST_a2r22(c, 0)); x87_pop(c); }  // 00072871 fistp [esp+0x24]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x24u)));  // 00072875 mov dl, byte ptr [esp+0x24]
    c.ecx = R32(0x902E70u);  // 00072879 mov ecx, [0x00902E70]
    c.eax = 0u;  // 0007287F xor eax, eax
    SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);  // 00072881 or al, 0xFF
    SetLow8(c.eax, (c.eax & 0xFF) - (c.edx & 0xFF));  // 00072883 sub al, dl
    Push(c, c.eax);  // 00072885 push eax
    Push(c, c.esi);  // 00072886 push esi
    Push(c, c.edi);  // 00072887 push edi
    Push(c, c.ecx);  // 00072888 push ecx
    CallAt(c, 0x0006A900, 0x0007288E);  // 00072889 call 0x0006A900
    c.ecx = R32(0x902E70u);  // 0007288E mov ecx, [0x00902E70]
    c.esp = c.esp + 0x10u;  // 00072894 add esp, 0x10
    c.esi = c.esi + 1u;  // 00072897 inc esi
    c.edx = 0u;  // 00072898 xor edx, edx
    c.eax = c.esi;  // 0007289A mov eax, esi
    { uint32_t ea = (uint32_t)(c.ecx + 0x14u); uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x7289C, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x7289C, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0007289C div [ecx+0x14]
    if (c.edx == 0) {  // 000728A1 jnz 0x000728A6
        c.edi = c.edi + 1u;  // 000728A3 inc edi
        c.esi = 0u;  // 000728A4 xor esi, esi
    }
    c.ebp = c.ebp + 1u;  // 000728A6 inc ebp
    if (int32_t(c.ebp) < int32_t(c.ebx)) goto loc_00072820;  // 000728A9 jl 0x00072820
loc_000728AF:
    c.edx = R32(0x902E70u);  // 000728AF mov edx, [0x00902E70]
    Push(c, c.edx);  // 000728B5 push edx
    CallAt(c, 0x0006A860, 0x000728BB);  // 000728B6 call 0x0006A860
    c.esp = c.esp + 0x4u;  // 000728BB add esp, 0x04
    c.edi = Pop(c);  // 000728BE pop edi
    c.esi = Pop(c);  // 000728BF pop esi
    c.ebp = Pop(c);  // 000728C0 pop ebp
    c.ebx = Pop(c);  // 000728C1 pop ebx
loc_000728C2:
    c.esp = c.esp + 0x18u;  // 000728C2 add esp, 0x18
    return Ret(c);  // 000728C5 ret
}

// nglModel_Relocate (0007A860): (owner, model, delta): the pointers of the model's header (+4: +0, +8, +0x10, then
// per mesh (+4 count, +8 meshes of 12 bytes) its part block and the 8x4 words of each 0x88-byte part) moved by delta
// where not null; the header registered ([0x902a88] vtable +0xc), its owner set (+0xc) and the owner's first model
// (+0x140) set when none; the first mesh word set to 2
void nglModel_Relocate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007A860 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0007A861 mov eax, [esp+0x0C]
    Push(c, c.ebx);  // 0007A865 push ebx
    c.ebx = R32(c.eax + 0x4u);  // 0007A866 mov ebx, [eax+0x04]
    c.eax = R32(c.ebx);  // 0007A869 mov eax, [ebx]
    ua = c.eax;
    Push(c, c.esi);  // 0007A86D push esi
    c.esi = R32(c.esp + 0x18u);  // 0007A86E mov esi, [esp+0x18]
    W32(c.esp + 0x8u, c.ebx);  // 0007A872 mov [esp+0x08], ebx
    if (ua != 0) {  // 0007A876 jz 0x0007A87C
        c.eax = c.eax + c.esi;  // 0007A878 add eax, esi
        W32(c.ebx, c.eax);  // 0007A87A mov [ebx], eax
    }
    c.eax = R32(c.ebx + 0x8u);  // 0007A87C mov eax, [ebx+0x08]
    if (c.eax != 0) {  // 0007A881 jz 0x0007A888
        c.eax = c.eax + c.esi;  // 0007A883 add eax, esi
        W32(c.ebx + 0x8u, c.eax);  // 0007A885 mov [ebx+0x08], eax
    }
    c.eax = R32(c.ebx + 0x10u);  // 0007A888 mov eax, [ebx+0x10]
    if (c.eax != 0) {  // 0007A88D jz 0x0007A894
        c.eax = c.eax + c.esi;  // 0007A88F add eax, esi
        W32(c.ebx + 0x10u, c.eax);  // 0007A891 mov [ebx+0x10], eax
    }
    c.ecx = R32(0x902A88u);  // 0007A894 mov ecx, [0x00902A88]
    c.edx = R32(c.ecx);  // 0007A89A mov edx, [ecx]
    Push(c, c.ebx);  // 0007A89C push ebx
    CallAt(c, R32(c.edx + 0xCu), 0x0007A8A0);  // 0007A89D call [edx+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 0007A8A0 mov eax, [esp+0x10]
    W32(c.ebx + 0xCu, c.eax);  // 0007A8A4 mov [ebx+0x0C], eax
    c.ecx = R32(c.eax + 0x140u);  // 0007A8A7 mov ecx, [eax+0x140]
    if (c.ecx == 0) {  // 0007A8AF jnz 0x0007A8B7
        W32(c.eax + 0x140u, c.ebx);  // 0007A8B1 mov [eax+0x140], ebx
    }
    c.ecx = R32(c.ebx + 0x4u);  // 0007A8B7 mov ecx, [ebx+0x04]
    ua = c.ecx;
    c.eax = R32(c.ebx + 0x8u);  // 0007A8BC mov eax, [ebx+0x08]
    W32(c.esp + 0x14u, 0x0u);  // 0007A8BF mov dword ptr [esp+0x14], 0x00
    if (int32_t(ua) == 0) goto loc_0007A95F;  // 0007A8C7 jbe 0x0007A95F
    Push(c, c.ebp);  // 0007A8CD push ebp
    Push(c, c.edi);  // 0007A8CE push edi
    c.edi = c.eax + 0x8u;  // 0007A8CF lea edi, [eax+0x08]
loc_0007A8D2:
    c.eax = R32(c.edi);  // 0007A8D2 mov eax, [edi]
    if (c.eax != 0) {  // 0007A8D6 jz 0x0007A8DC
        c.eax = c.eax + c.esi;  // 0007A8D8 add eax, esi
        W32(c.edi, c.eax);  // 0007A8DA mov [edi], eax
    }
    c.ecx = R32(c.edi - 0x4u);  // 0007A8DC mov ecx, [edi-0x04]
    c.eax = R32(c.edi);  // 0007A8DF mov eax, [edi]
    c.ebp = 0u;  // 0007A8E1 xor ebp, ebp
    if (int32_t(c.ecx) == 0) goto loc_0007A93D;  // 0007A8E5 jbe 0x0007A93D
    c.ebx = c.eax + 0xCu;  // 0007A8E7 lea ebx, [eax+0x0C]
    c.ebx = c.ebx;  // 0007A8EA lea ebx, [ebx]
loc_0007A8F0:
    c.eax = c.ebx;  // 0007A8F0 mov eax, ebx
    c.edx = 0x8u;  // 0007A8F2 mov edx, 0x08
loc_0007A8F7:
    c.ecx = R32(c.eax - 0x4u);  // 0007A8F7 mov ecx, [eax-0x04]
    if (c.ecx != 0) {  // 0007A8FC jz 0x0007A903
        c.ecx = c.ecx + c.esi;  // 0007A8FE add ecx, esi
        W32(c.eax - 0x4u, c.ecx);  // 0007A900 mov [eax-0x04], ecx
    }
    c.ecx = R32(c.eax);  // 0007A903 mov ecx, [eax]
    if (c.ecx != 0) {  // 0007A907 jz 0x0007A90D
        c.ecx = c.ecx + c.esi;  // 0007A909 add ecx, esi
        W32(c.eax, c.ecx);  // 0007A90B mov [eax], ecx
    }
    c.ecx = R32(c.eax + 0x4u);  // 0007A90D mov ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0007A912 jz 0x0007A919
        c.ecx = c.ecx + c.esi;  // 0007A914 add ecx, esi
        W32(c.eax + 0x4u, c.ecx);  // 0007A916 mov [eax+0x04], ecx
    }
    c.ecx = R32(c.eax + 0x8u);  // 0007A919 mov ecx, [eax+0x08]
    if (c.ecx != 0) {  // 0007A91E jz 0x0007A925
        c.ecx = c.ecx + c.esi;  // 0007A920 add ecx, esi
        W32(c.eax + 0x8u, c.ecx);  // 0007A922 mov [eax+0x08], ecx
    }
    c.eax = c.eax + 0x10u;  // 0007A925 add eax, 0x10
    c.edx = c.edx - 1u;  // 0007A928 dec edx
    if (c.edx != 0) goto loc_0007A8F7;  // 0007A929 jnz 0x0007A8F7
    c.eax = R32(c.edi - 0x4u);  // 0007A92B mov eax, [edi-0x04]
    c.ebx = c.ebx + 0x88u;  // 0007A92E add ebx, 0x88
    c.ebp = c.ebp + 1u;  // 0007A934 inc ebp
    if (c.ebp < c.eax) goto loc_0007A8F0;  // 0007A937 jb 0x0007A8F0
    c.ebx = R32(c.esp + 0x10u);  // 0007A939 mov ebx, [esp+0x10]
loc_0007A93D:
    c.eax = R32(c.esp + 0x1Cu);  // 0007A93D mov eax, [esp+0x1C]
    c.ecx = R32(c.ebx + 0x4u);  // 0007A941 mov ecx, [ebx+0x04]
    c.edi = c.edi + 0xCu;  // 0007A944 add edi, 0x0C
    c.eax = c.eax + 1u;  // 0007A947 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0007A94A mov [esp+0x1C], eax
    if (ua < ub) goto loc_0007A8D2;  // 0007A94E jb 0x0007A8D2
    c.eax = R32(c.ebx + 0x8u);  // 0007A950 mov eax, [ebx+0x08]
    c.edi = Pop(c);  // 0007A953 pop edi
    c.ebp = Pop(c);  // 0007A954 pop ebp
    c.esi = Pop(c);  // 0007A955 pop esi
    W32(c.eax, 0x2u);  // 0007A956 mov dword ptr [eax], 0x02
    c.ebx = Pop(c);  // 0007A95C pop ebx
    c.ecx = Pop(c);  // 0007A95D pop ecx
    return Ret(c);  // 0007A95E ret
loc_0007A95F:
    c.ecx = R32(c.ebx + 0x8u);  // 0007A95F mov ecx, [ebx+0x08]
    c.esi = Pop(c);  // 0007A962 pop esi
    W32(c.ecx, 0x2u);  // 0007A963 mov dword ptr [ecx], 0x02
    c.ebx = Pop(c);  // 0007A969 pop ebx
    c.ecx = Pop(c);  // 0007A96A pop ecx
    return Ret(c);  // 0007A96B ret
}

// nglAnim_BlendChannels (0007A9D0): (anim, n, channels): when n: channel 0 (8 bytes each: weight, source) asked
// (vtable +0) whether it can bind, and the anim bound (0x66cb0) when it differs; scratch from [0x9025a8] (16-aligned,
// tracks (+8) x n words) filled with each source's value per track (vtable +8), then each source applied per track
// (vtable +4: the track's entry +4 of anim +0xc, the track, the weight, the value); the scratch given back
void nglAnim_BlendChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0007A9D0 sub esp, 0x10
    Push(c, c.ebp);  // 0007A9D3 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0007A9D4 mov ebp, [esp+0x1C]
    if (c.ebp == 0) goto loc_0007AB0E;  // 0007A9DA jz 0x0007AB0E
    Push(c, c.ebx);  // 0007A9E0 push ebx
    Push(c, c.esi);  // 0007A9E1 push esi
    Push(c, c.edi);  // 0007A9E2 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0007A9E3 mov edi, [esp+0x2C]
    c.ecx = R32(c.edi + 0x4u);  // 0007A9E7 mov ecx, [edi+0x04]
    c.eax = R32(c.ecx);  // 0007A9EA mov eax, [ecx]
    c.edi = c.edi + 0x4u;  // 0007A9EC add edi, 0x04
    W32(c.esp + 0x14u, c.edi);  // 0007A9EF mov [esp+0x14], edi
    CallAt(c, R32(c.eax), 0x0007A9F5);  // 0007A9F3 call [eax]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x24u);  // 0007A9F7 mov esi, [esp+0x24]
    if (ua == 0) goto loc_0007AA10;  // 0007A9FB jz 0x0007AA10
    c.ecx = R32(c.edi);  // 0007A9FD mov ecx, [edi]
    c.eax = R32(c.ecx + 0x4u);  // 0007A9FF mov eax, [ecx+0x04]
    if (c.eax == c.esi) goto loc_0007AA10;  // 0007AA04 jz 0x0007AA10
    Push(c, c.eax);  // 0007AA06 push eax
    Push(c, c.esi);  // 0007AA07 push esi
    CallAt(c, 0x00066CB0, 0x0007AA0D);  // 0007AA08 call 0x00066CB0
    c.esp = c.esp + 0x8u;  // 0007AA0D add esp, 0x08
loc_0007AA10:
    c.eax = R32(c.esi + 0x8u);  // 0007AA10 mov eax, [esi+0x08]
    c.ecx = R32(0x9025A8u);  // 0007AA13 mov ecx, [0x009025A8]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ebp));  // 0007AA19 imul eax, ebp
    c.ecx = c.ecx + 0xFu;  // 0007AA1C add ecx, 0x0F
    c.eax = c.eax << 2u;  // 0007AA1F shl eax, 0x02
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 0007AA22 and ecx, 0xFFFFFFF0
    c.edx = c.ecx + c.eax * 1;  // 0007AA25 lea edx, [ecx+eax*1]
    W32(0x9025A8u, c.edx);  // 0007AA28 mov [0x009025A8], edx
    c.edx = R32(c.esi + 0x8u);  // 0007AA2E mov edx, [esi+0x08]
    c.ebx = 0u;  // 0007AA31 xor ebx, ebx
    ua = c.edx;
    W32(c.esp + 0x18u, c.eax);  // 0007AA35 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0007AA39 mov [esp+0x1C], ecx
    if (int32_t(ua) == 0) goto loc_0007AA90;  // 0007AA3D jbe 0x0007AA90
    W32(c.esp + 0x10u, c.ecx);  // 0007AA3F mov [esp+0x10], ecx
loc_0007AA43:
    if (int32_t(c.ebp) == 0) goto loc_0007AA73;  // 0007AA45 jbe 0x0007AA73
    c.esi = R32(c.esp + 0x10u);  // 0007AA47 mov esi, [esp+0x10]
    goto loc_0007AA50;  // 0007AA4B jmp 0x0007AA50
loc_0007AA50:
    c.ecx = R32(c.edi);  // 0007AA50 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 0007AA52 mov eax, [ecx]
    Push(c, c.ebx);  // 0007AA54 push ebx
    CallAt(c, R32(c.eax + 0x8u), 0x0007AA58);  // 0007AA55 call [eax+0x08]
    W32(c.esi, c.eax);  // 0007AA58 mov [esi], eax
    c.esi = c.esi + 0x4u;  // 0007AA5A add esi, 0x04
    c.edi = c.edi + 0x8u;  // 0007AA5D add edi, 0x08
    c.ebp = c.ebp - 1u;  // 0007AA60 dec ebp
    if (c.ebp != 0) goto loc_0007AA50;  // 0007AA61 jnz 0x0007AA50
    c.eax = R32(c.esp + 0x18u);  // 0007AA63 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0007AA67 mov ecx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x28u);  // 0007AA6B mov ebp, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 0007AA6F mov esi, [esp+0x24]
loc_0007AA73:
    c.edi = R32(c.esp + 0x10u);  // 0007AA73 mov edi, [esp+0x10]
    c.edx = c.ebp * 4;  // 0007AA77 lea edx, [ebp*4]
    c.edi = c.edi + c.edx;  // 0007AA7E add edi, edx
    c.edx = R32(c.esi + 0x8u);  // 0007AA80 mov edx, [esi+0x08]
    c.ebx = c.ebx + 1u;  // 0007AA83 inc ebx
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x10u, c.edi);  // 0007AA86 mov [esp+0x10], edi
    c.edi = R32(c.esp + 0x14u);  // 0007AA8A mov edi, [esp+0x14]
    if (ua < ub) goto loc_0007AA43;  // 0007AA8E jb 0x0007AA43
loc_0007AA90:
    c.edx = R32(c.esi + 0x8u);  // 0007AA90 mov edx, [esi+0x08]
    c.ebx = 0u;  // 0007AA93 xor ebx, ebx
    if (int32_t(c.edx) == 0) goto loc_0007AAFD;  // 0007AA97 jbe 0x0007AAFD
    W32(c.esp + 0x10u, c.ecx);  // 0007AA99 mov [esp+0x10], ecx
    c.ecx = c.ecx;  // 0007AA9D lea ecx, [ecx]
loc_0007AAA0:
    if (int32_t(c.ebp) == 0) goto loc_0007AAE4;  // 0007AAA2 jbe 0x0007AAE4
    c.esi = c.edi;  // 0007AAA4 mov esi, edi
    c.edi = R32(c.esp + 0x10u);  // 0007AAA6 mov edi, [esp+0x10]
    c.ebx = c.ebx;  // 0007AAAA lea ebx, [ebx]
loc_0007AAB0:
    c.eax = R32(c.edi);  // 0007AAB0 mov eax, [edi]
    c.ecx = R32(c.esi);  // 0007AAB2 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0007AAB4 mov edx, [ecx]
    Push(c, c.eax);  // 0007AAB6 push eax
    c.eax = R32(c.esi - 0x4u);  // 0007AAB7 mov eax, [esi-0x04]
    Push(c, c.eax);  // 0007AABA push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0007AABB mov eax, [esp+0x2C]
    c.eax = R32(c.eax + 0xCu);  // 0007AABF mov eax, [eax+0x0C]
    c.eax = R32(c.eax + c.ebx * 8 + 0x4u);  // 0007AAC2 mov eax, [eax+ebx*8+0x04]
    Push(c, c.ebx);  // 0007AAC6 push ebx
    Push(c, c.eax);  // 0007AAC7 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0007AACB);  // 0007AAC8 call [edx+0x04]
    c.edi = c.edi + 0x4u;  // 0007AACB add edi, 0x04
    c.esi = c.esi + 0x8u;  // 0007AACE add esi, 0x08
    c.ebp = c.ebp - 1u;  // 0007AAD1 dec ebp
    if (c.ebp != 0) goto loc_0007AAB0;  // 0007AAD2 jnz 0x0007AAB0
    c.eax = R32(c.esp + 0x18u);  // 0007AAD4 mov eax, [esp+0x18]
    c.ebp = R32(c.esp + 0x28u);  // 0007AAD8 mov ebp, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 0007AADC mov esi, [esp+0x24]
    c.edi = R32(c.esp + 0x14u);  // 0007AAE0 mov edi, [esp+0x14]
loc_0007AAE4:
    c.edx = R32(c.esp + 0x10u);  // 0007AAE4 mov edx, [esp+0x10]
    c.ecx = c.ebp * 4;  // 0007AAE8 lea ecx, [ebp*4]
    c.edx = c.edx + c.ecx;  // 0007AAEF add edx, ecx
    c.ecx = R32(c.esi + 0x8u);  // 0007AAF1 mov ecx, [esi+0x08]
    c.ebx = c.ebx + 1u;  // 0007AAF4 inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007AAF7 mov [esp+0x10], edx
    if (ua < ub) goto loc_0007AAA0;  // 0007AAFB jb 0x0007AAA0
loc_0007AAFD:
    c.ecx = R32(0x9025A8u);  // 0007AAFD mov ecx, [0x009025A8]
    c.edi = Pop(c);  // 0007AB03 pop edi
    c.ecx = c.ecx - c.eax;  // 0007AB04 sub ecx, eax
    c.esi = Pop(c);  // 0007AB06 pop esi
    W32(0x9025A8u, c.ecx);  // 0007AB07 mov [0x009025A8], ecx
    c.ebx = Pop(c);  // 0007AB0D pop ebx
loc_0007AB0E:
    c.ebp = Pop(c);  // 0007AB0E pop ebp
    c.esp = c.esp + 0x10u;  // 0007AB0F add esp, 0x10
    return Ret(c);  // 0007AB12 ret
}

// nglModel_LoadNamed (0007AD40): (desc), this in ecx (a loader): the path formatted (0x1eebff) from desc's name (+4)
// into 0x902980; a 0x148-byte model allocated (0x93950) with the path at +0x20 and desc's eight words; its file read
// (0x93a50, into +0x124) and parsed (0x67950); on failure the buffer and model freed (0x93b90, 0x939b0) and 0
// returned, else the model handed to the loader (vtable +0xc) and returned (ret 4)
void nglModel_LoadNamed(X86Context& c) {
    goto loc_0007AD40;
loc_0007A590:
    c.esp = c.esp - 0x100u;  // 0007A590 sub esp, 0x100
    Push(c, c.ebx);  // 0007A596 push ebx
    Push(c, c.ebp);  // 0007A597 push ebp
    Push(c, c.esi);  // 0007A598 push esi
    Push(c, c.edi);  // 0007A599 push edi
    c.edi = R32(c.esp + 0x114u);  // 0007A59A mov edi, [esp+0x114]
    Push(c, 0x838668u);  // 0007A5A1 push 0x838668
    c.ebx = c.edi + 0x4u;  // 0007A5A6 lea ebx, [edi+0x04]
    Push(c, c.ebx);  // 0007A5A9 push ebx
    Push(c, 0x902980u);  // 0007A5AA push 0x902980
    Push(c, 0x7BD0C0u);  // 0007A5AF push 0x7BD0C0
    c.eax = c.esp + 0x20u;  // 0007A5B4 lea eax, [esp+0x20]
    Push(c, 0x100u);  // 0007A5B8 push 0x100
    Push(c, c.eax);  // 0007A5BD push eax
    c.ebp = c.ecx;  // 0007A5BE mov ebp, ecx
    CallAt(c, 0x001EEBFF, 0x0007A5C5);  // 0007A5C0 call 0x001EEBFF
    Push(c, 0x0u);  // 0007A5C5 push 0x00
    Push(c, 0x4u);  // 0007A5C7 push 0x04
    Push(c, 0x148u);  // 0007A5C9 push 0x148
    CallAt(c, 0x00093950, 0x0007A5D3);  // 0007A5CE call 0x00093950
    c.esi = c.eax;  // 0007A5D3 mov esi, eax
    c.eax = 0x902980u;  // 0007A5D5 mov eax, 0x902980
    c.ecx = c.esi + 0x20u;  // 0007A5DA lea ecx, [esi+0x20]
    c.esp = c.esp + 0x24u;  // 0007A5DD add esp, 0x24
    c.ecx = c.ecx - c.eax;  // 0007A5E0 sub ecx, eax
loc_0007A5E2:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0007A5E2 mov dl, byte ptr [eax]
    W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 0007A5E4 mov byte ptr [ecx+eax*1], dl
    c.eax = c.eax + 1u;  // 0007A5E7 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_0007A5E2;  // 0007A5EA jnz 0x0007A5E2
    c.ecx = R32(c.edi);  // 0007A5EC mov ecx, [edi]
    W32(c.esi, c.ecx);  // 0007A5EE mov [esi], ecx
    c.edx = R32(c.ebx);  // 0007A5F0 mov edx, [ebx]
    W32(c.esi + 0x4u, c.edx);  // 0007A5F2 mov [esi+0x04], edx
    c.eax = R32(c.edi + 0x8u);  // 0007A5F5 mov eax, [edi+0x08]
    W32(c.esi + 0x8u, c.eax);  // 0007A5F8 mov [esi+0x08], eax
    c.ecx = R32(c.edi + 0xCu);  // 0007A5FB mov ecx, [edi+0x0C]
    W32(c.esi + 0xCu, c.ecx);  // 0007A5FE mov [esi+0x0C], ecx
    c.edx = R32(c.edi + 0x10u);  // 0007A601 mov edx, [edi+0x10]
    W32(c.esi + 0x10u, c.edx);  // 0007A604 mov [esi+0x10], edx
    c.eax = R32(c.edi + 0x14u);  // 0007A607 mov eax, [edi+0x14]
    W32(c.esi + 0x14u, c.eax);  // 0007A60A mov [esi+0x14], eax
    c.ecx = R32(c.edi + 0x18u);  // 0007A60D mov ecx, [edi+0x18]
    Push(c, 0x10000u);  // 0007A610 push 0x10000
    W32(c.esi + 0x18u, c.ecx);  // 0007A615 mov [esi+0x18], ecx
    c.edx = R32(c.edi + 0x1Cu);  // 0007A618 mov edx, [edi+0x1C]
    Push(c, 0x1u);  // 0007A61B push 0x01
    c.ebx = c.esi + 0x124u;  // 0007A61D lea ebx, [esi+0x124]
    c.eax = c.esp + 0x18u;  // 0007A623 lea eax, [esp+0x18]
    W32(c.esi + 0x1Cu, c.edx);  // 0007A627 mov [esi+0x1C], edx
    Push(c, c.ebx);  // 0007A62A push ebx
    Push(c, c.eax);  // 0007A62B push eax
    W32(c.esi + 0x120u, 0x1u);  // 0007A62C mov dword ptr [esi+0x120], 0x01
    W8(c.esi + 0x130u, uint8_t(0x0u));  // 0007A636 mov byte ptr [esi+0x130], 0x00
    CallAt(c, 0x00093A50, 0x0007A642);  // 0007A63D call 0x00093A50
    c.esp = c.esp + 0x10u;  // 0007A642 add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 0007A647 jnz 0x0007A661
        Push(c, c.esi);  // 0007A649 push esi
        CallAt(c, 0x000939B0, 0x0007A64F);  // 0007A64A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007A64F add esp, 0x04
        c.edi = Pop(c);  // 0007A652 pop edi
        c.esi = Pop(c);  // 0007A653 pop esi
        c.ebp = Pop(c);  // 0007A654 pop ebp
        c.eax = 0u;  // 0007A655 xor eax, eax
        c.ebx = Pop(c);  // 0007A657 pop ebx
        c.esp = c.esp + 0x100u;  // 0007A658 add esp, 0x100
        return Ret(c, 0x4);  // 0007A65E ret 0x04
    }
    Push(c, 0x838668u);  // 0007A661 push 0x838668
    Push(c, c.esi);  // 0007A666 push esi
    Push(c, c.edi);  // 0007A667 push edi
    CallAt(c, 0x00067950, 0x0007A66D);  // 0007A668 call 0x00067950
    c.esp = c.esp + 0xCu;  // 0007A66D add esp, 0x0C
    if ((c.eax & 0xFF) == 0) {  // 0007A672 jnz 0x0007A692
        Push(c, c.ebx);  // 0007A674 push ebx
        CallAt(c, 0x00093B90, 0x0007A67A);  // 0007A675 call 0x00093B90
        Push(c, c.esi);  // 0007A67A push esi
        CallAt(c, 0x000939B0, 0x0007A680);  // 0007A67B call 0x000939B0
        c.esp = c.esp + 0x8u;  // 0007A680 add esp, 0x08
        c.edi = Pop(c);  // 0007A683 pop edi
        c.esi = Pop(c);  // 0007A684 pop esi
        c.ebp = Pop(c);  // 0007A685 pop ebp
        c.eax = 0u;  // 0007A686 xor eax, eax
        c.ebx = Pop(c);  // 0007A688 pop ebx
        c.esp = c.esp + 0x100u;  // 0007A689 add esp, 0x100
        return Ret(c, 0x4);  // 0007A68F ret 0x04
    }
    c.edx = R32(c.ebp);  // 0007A692 mov edx, [ebp]
    Push(c, c.esi);  // 0007A695 push esi
    c.ecx = c.ebp;  // 0007A696 mov ecx, ebp
    CallAt(c, R32(c.edx + 0xCu), 0x0007A69B);  // 0007A698 call [edx+0x0C]
    c.edi = Pop(c);  // 0007A69B pop edi
    c.eax = c.esi;  // 0007A69C mov eax, esi
    c.esi = Pop(c);  // 0007A69E pop esi
    c.ebp = Pop(c);  // 0007A69F pop ebp
    c.ebx = Pop(c);  // 0007A6A0 pop ebx
    c.esp = c.esp + 0x100u;  // 0007A6A1 add esp, 0x100
    return Ret(c, 0x4);  // 0007A6A7 ret 0x04
loc_0007AD40:
    goto loc_0007A590;  // 0007AD40 jmp 0x0007A590
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000726C0) { decomp::nglGamma_BuildRamp(ctx); }
DECOMP_FUNC(0007A860) { decomp::nglModel_Relocate(ctx); }
DECOMP_FUNC(0007A9D0) { decomp::nglAnim_BlendChannels(ctx); }
DECOMP_FUNC(0007AD40) { decomp::nglModel_LoadNamed(ctx); }
