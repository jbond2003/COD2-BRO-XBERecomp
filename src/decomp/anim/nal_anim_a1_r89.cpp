// anim / nal_anim, agent 1 round 89: the streamed animation's reads and the whole pose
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

// NAL_GenericAnim_EvaluatePose (000886F0): (ecx the clip; stack the time, the weights, the pose; ret 0xC) a whole animation pose worked out: every channel type's rotations and places sampled at the time and blended, the limbs solved by inverse kinematics (NAL_IK_TwoBoneAngles, NAL_IK_BuildChainMatrices), and the bones put in the pose
void NAL_GenericAnim_EvaluatePose(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000886F0 push ebp
    c.ebp = c.esp;  // 000886F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000886F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x8B4u;  // 000886F6 sub esp, 0x8B4
    c.eax = R32(c.ebp + 0x10u);  // 000886FC mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 000886FF push ebx
    Push(c, c.esi);  // 00088700 push esi
    c.esi = c.eax + c.eax * 4;  // 00088701 lea esi, [eax+eax*4]
    c.eax = R32(c.ecx + 0x64u);  // 00088704 mov eax, [ecx+0x64]
    c.esi = c.esi << 2u;  // 00088707 shl esi, 0x02
    c.edx = R32(c.esi + c.eax * 1);  // 0008870A mov edx, [esi+eax*1]
    Push(c, c.edi);  // 0008870D push edi
    c.edi = 0u;  // 0008870E xor edi, edi
    ua = c.edx;
    c.edx = R32(c.ebp + 0xCu);  // 00088712 mov edx, [ebp+0x0C]
    if (int32_t(ua) == 0) goto loc_0008874A;  // 00088715 jbe 0x0008874A
    c.eax = c.edx + 0x1Cu;  // 00088717 lea eax, [edx+0x1C]
    // 0008871A lea ebx, [ebx] (filler)
loc_00088720:
    c.xmm[0] = X86Xmm{};  // 00088720 xorps xmm0, xmm0
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 00088723 movss [eax+0x10], xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 00088728 movss [eax], xmm0
    W32(c.eax - 0x10u, c.xmm[0].u[0]);  // 0008872C movss [eax-0x10], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00088731 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 00088739 movss [eax+0x20], xmm0
    c.ebx = R32(c.ecx + 0x64u);  // 0008873E mov ebx, [ecx+0x64]
    c.edi = c.edi + 1u;  // 00088741 inc edi
    c.eax = c.eax + 0x40u;  // 00088742 add eax, 0x40
    if (c.edi < R32(c.esi + c.ebx * 1)) goto loc_00088720;  // 00088748 jb 0x00088720
loc_0008874A:
    c.eax = R32(c.ecx + 0x64u);  // 0008874A mov eax, [ecx+0x64]
    c.ebx = R32(c.ecx + 0x68u);  // 0008874D mov ebx, [ecx+0x68]
    c.esi = R32(c.esi + c.eax * 1 + 0x4u);  // 00088750 mov esi, [esi+eax*1+0x04]
    c.ecx = R32(c.ecx + 0xB0u);  // 00088754 mov ecx, [ecx+0xB0]
    c.eax = R32(c.ebp + 0x8u);  // 0008875A mov eax, [ebp+0x08]
    c.esi = c.esi + c.ebx;  // 0008875D add esi, ebx
    ua = c.ebx; ub = c.esi;
    W32(c.esp + 0x1ACu, c.ecx);  // 00088761 mov [esp+0x1AC], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00088768 mov ecx, [eax+0x08]
    W32(c.esp + 0x1B0u, c.esi);  // 0008876B mov [esp+0x1B0], esi
    W32(c.esp + 0x44u, c.ecx);  // 00088772 mov [esp+0x44], ecx
    if (ua >= ub) goto loc_0008AF1A;  // 00088776 jnb 0x0008AF1A
    // 0008877C lea esp, [esp] (filler)
loc_00088780:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00088780 mov al, byte ptr [ebx]
    c.ebx = c.ebx + 1u;  // 00088782 inc ebx
    ua = (c.eax & 0xFF);
    c.esi = c.esp + 0x1ACu;  // 00088785 lea esi, [esp+0x1AC]
    if (int8_t(ua) >= 0) {  // 0008878C js 0x00088792
        c.esi = c.esp + 0x44u;  // 0008878E lea esi, [esp+0x44]
    }
    c.eax = (c.eax & 0xFF);  // 00088792 movzx eax, al
    c.eax = c.eax & 0xFFFFFF7Fu;  // 00088795 and eax, 0xFFFFFF7F
    if (c.eax > 0xEu) goto loc_0008AF0D;  // 0008879D jnbe 0x0008AF0D
    c.eax = uint32_t(R8(c.eax + 0x8AF44u));  // 000887A3 movzx eax, byte ptr [eax+0x8AF44]
    switch (R32(c.eax * 4 + 0x8AF24u)) {  // 000887AA jmp [eax*4+0x8AF24]
    case 0x88917u: goto loc_00088917;
    case 0x887B1u: goto loc_000887B1;
    case 0x8893Fu: goto loc_0008893F;
    case 0x88AB9u: goto loc_00088AB9;
    case 0x88B08u: goto loc_00088B08;
    case 0x8AED7u: goto loc_0008AED7;
    case 0x8AF01u: goto loc_0008AF01;
    case 0x8AF0Du: goto loc_0008AF0D;
    default: return Jump(c, R32(c.eax * 4 + 0x8AF24u));
    }
loc_000887B1:
    c.edi = R32(c.esi);  // 000887B1 mov edi, [esi]
    c.xmm[0] = M128(c.edi);  // 000887B3 movaps xmm0, [edi]
    c.xmm[5] = M128(0x7C3070u);  // 000887B6 movaps xmm5, [0x007C3070]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 000887BD mov al, byte ptr [ebx]
    c.xmm[1] = c.xmm[0];  // 000887BF movaps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 000887C2 addps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 000887C5 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 000887C8 shufps xmm2, xmm1, 0xFF
    c.xmm[3] = c.xmm[2];  // 000887CC movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000887CF movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 000887D2 mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 000887D5 movaps xmm3, [0x007C2FE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 000887DC xorps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 000887DF movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 000887E2 shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 000887E6 subps xmm4, xmm5
    c.xmm[6] = c.xmm[0];  // 000887E9 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 000887EC shufps xmm6, xmm0, 0x00
    c.xmm[7] = c.xmm[1];  // 000887F0 movaps xmm7, xmm1
    MulPs(c.xmm[7], c.xmm[6]);  // 000887F3 mulps xmm7, xmm6
    c.xmm[5] = c.xmm[4];  // 000887F6 movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 000887F9 shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 000887FD shufps xmm5, xmm2, 0x58
    AddPs(c.xmm[5], c.xmm[7]);  // 00088801 addps xmm5, xmm7
    M128(c.esp + 0x2A0u) = c.xmm[5];  // 00088804 movaps [esp+0x2A0], xmm5
    c.xmm[5] = c.xmm[2];  // 0008880C movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 0008880F shufps xmm5, xmm4, 0x02
    c.xmm[6] = c.xmm[5];  // 00088813 movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 00088816 shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 0008881A shufps xmm3, xmm2, 0x01
    c.xmm[2] = c.xmm[0];  // 0008881E movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00088821 shufps xmm2, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 00088825 movaps xmm5, xmm0
    c.eax = (c.eax & 0xFF);  // 00088828 movzx eax, al
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 0008882B shufps xmm5, xmm0, 0x55
    c.xmm[0] = M128(c.esp + 0x2A0u);  // 0008882F movaps xmm0, [esp+0x2A0]
    c.xmm[7] = c.xmm[1];  // 00088837 movaps xmm7, xmm1
    MulPs(c.xmm[1], c.xmm[2]);  // 0008883A mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0008883D movaps xmm2, xmm0
    c.eax = c.eax << 6u;  // 00088840 shl eax, 0x06
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 00088843 shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[1]);  // 00088847 addps xmm3, xmm1
    c.xmm[1] = M128(0x7C3060u);  // 0008884A movaps xmm1, [0x007C3060]
    c.eax = c.eax + c.edx;  // 00088851 add eax, edx
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00088853 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00088857 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x2A0u) = c.xmm[0];  // 0008885B movaps [esp+0x2A0], xmm0
    c.edi = R32(c.esp + 0x2A0u);  // 00088863 mov edi, [esp+0x2A0]
    c.ecx = c.eax;  // 0008886A mov ecx, eax
    W32(c.ecx, c.edi);  // 0008886C mov [ecx], edi
    c.edi = R32(c.esp + 0x2A4u);  // 0008886E mov edi, [esp+0x2A4]
    W32(c.ecx + 0x4u, c.edi);  // 00088875 mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x2A8u);  // 00088878 mov edi, [esp+0x2A8]
    W32(c.ecx + 0x8u, c.edi);  // 0008887F mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x2ACu);  // 00088882 mov edi, [esp+0x2AC]
    W32(c.ecx + 0xCu, c.edi);  // 00088889 mov [ecx+0x0C], edi
    MulPs(c.xmm[7], c.xmm[5]);  // 0008888C mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 0008888F addps xmm6, xmm7
    c.xmm[0] = c.xmm[6];  // 00088892 movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088895 shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 00088899 shufps xmm6, xmm0, 0x84
    M128(c.esp + 0x430u) = c.xmm[6];  // 0008889D movaps [esp+0x430], xmm6
    c.edi = R32(c.esp + 0x430u);  // 000888A5 mov edi, [esp+0x430]
    c.ecx = c.eax + 0x10u;  // 000888AC lea ecx, [eax+0x10]
    W32(c.ecx, c.edi);  // 000888AF mov [ecx], edi
    c.edi = R32(c.esp + 0x434u);  // 000888B1 mov edi, [esp+0x434]
    W32(c.ecx + 0x4u, c.edi);  // 000888B8 mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x438u);  // 000888BB mov edi, [esp+0x438]
    W32(c.ecx + 0x8u, c.edi);  // 000888C2 mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x43Cu);  // 000888C5 mov edi, [esp+0x43C]
    c.xmm[0] = c.xmm[3];  // 000888CC movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 000888CF shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 000888D3 shufps xmm3, xmm0, 0x84
    M128(c.esp + 0x420u) = c.xmm[3];  // 000888D7 movaps [esp+0x420], xmm3
    W32(c.ecx + 0xCu, c.edi);  // 000888DF mov [ecx+0x0C], edi
    c.ecx = R32(c.esp + 0x420u);  // 000888E2 mov ecx, [esp+0x420]
    c.ebx = c.ebx + 1u;  // 000888E9 inc ebx
    c.eax = c.eax + 0x20u;  // 000888EA add eax, 0x20
    W32(c.eax, c.ecx);  // 000888ED mov [eax], ecx
    c.ecx = R32(c.esp + 0x424u);  // 000888EF mov ecx, [esp+0x424]
    W32(c.eax + 0x4u, c.ecx);  // 000888F6 mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x428u);  // 000888F9 mov ecx, [esp+0x428]
    W32(c.eax + 0x8u, c.ecx);  // 00088900 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x42Cu);  // 00088903 mov ecx, [esp+0x42C]
    W32(c.eax + 0xCu, c.ecx);  // 0008890A mov [eax+0x0C], ecx
    c.eax = R32(c.esi);  // 0008890D mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 0008890F add eax, 0x10
    goto loc_0008AF0B;  // 00088912 jmp 0x0008AF0B
loc_00088917:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00088917 mov al, byte ptr [ebx]
    c.edi = R32(c.esi);  // 00088919 mov edi, [esi]
    c.ecx = R32(c.edi);  // 0008891B mov ecx, [edi]
    c.eax = (c.eax & 0xFF);  // 0008891D movzx eax, al
    c.eax = c.eax << 6u;  // 00088920 shl eax, 0x06
    c.eax = c.eax + c.edx;  // 00088923 add eax, edx
    W32(c.eax + 0x30u, c.ecx);  // 00088925 mov [eax+0x30], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00088928 mov ecx, [edi+0x04]
    W32(c.eax + 0x34u, c.ecx);  // 0008892B mov [eax+0x34], ecx
    c.ecx = R32(c.edi + 0x8u);  // 0008892E mov ecx, [edi+0x08]
    c.ebx = c.ebx + 1u;  // 00088931 inc ebx
    c.edi = c.edi + 0xCu;  // 00088932 add edi, 0x0C
    W32(c.eax + 0x38u, c.ecx);  // 00088935 mov [eax+0x38], ecx
    W32(c.esi, c.edi);  // 00088938 mov [esi], edi
    goto loc_0008AF0D;  // 0008893A jmp 0x0008AF0D
loc_0008893F:
    c.edi = R32(c.esi);  // 0008893F mov edi, [esi]
    c.xmm[0] = M128(c.edi);  // 00088941 movaps xmm0, [edi]
    c.xmm[5] = M128(0x7C3070u);  // 00088944 movaps xmm5, [0x007C3070]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008894B mov al, byte ptr [ebx]
    c.xmm[1] = c.xmm[0];  // 0008894D movaps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 00088950 addps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 00088953 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00088956 shufps xmm2, xmm1, 0xFF
    c.xmm[3] = c.xmm[2];  // 0008895A movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0008895D movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 00088960 mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 00088963 movaps xmm3, [0x007C2FE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 0008896A xorps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 0008896D movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 00088970 shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 00088974 subps xmm4, xmm5
    c.xmm[6] = c.xmm[0];  // 00088977 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 0008897A shufps xmm6, xmm0, 0x00
    c.xmm[7] = c.xmm[1];  // 0008897E movaps xmm7, xmm1
    MulPs(c.xmm[7], c.xmm[6]);  // 00088981 mulps xmm7, xmm6
    c.xmm[5] = c.xmm[4];  // 00088984 movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 00088987 shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 0008898B shufps xmm5, xmm2, 0x58
    AddPs(c.xmm[5], c.xmm[7]);  // 0008898F addps xmm5, xmm7
    M128(c.esp + 0x310u) = c.xmm[5];  // 00088992 movaps [esp+0x310], xmm5
    c.xmm[5] = c.xmm[2];  // 0008899A movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 0008899D shufps xmm5, xmm4, 0x02
    c.xmm[6] = c.xmm[5];  // 000889A1 movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 000889A4 shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 000889A8 shufps xmm3, xmm2, 0x01
    c.xmm[2] = c.xmm[0];  // 000889AC movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000889AF shufps xmm2, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 000889B3 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000889B6 shufps xmm5, xmm0, 0x55
    c.xmm[0] = M128(c.esp + 0x310u);  // 000889BA movaps xmm0, [esp+0x310]
    c.eax = (c.eax & 0xFF);  // 000889C2 movzx eax, al
    c.xmm[7] = c.xmm[1];  // 000889C5 movaps xmm7, xmm1
    MulPs(c.xmm[1], c.xmm[2]);  // 000889C8 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000889CB movaps xmm2, xmm0
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 000889CE shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[1]);  // 000889D2 addps xmm3, xmm1
    c.xmm[1] = M128(0x7C3060u);  // 000889D5 movaps xmm1, [0x007C3060]
    c.eax = c.eax << 6u;  // 000889DC shl eax, 0x06
    c.ebx = c.ebx + 1u;  // 000889DF inc ebx
    c.eax = c.eax + c.edx;  // 000889E0 add eax, edx
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 000889E2 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 000889E6 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x310u) = c.xmm[0];  // 000889EA movaps [esp+0x310], xmm0
    c.edi = R32(c.esp + 0x310u);  // 000889F2 mov edi, [esp+0x310]
    c.ecx = c.eax;  // 000889F9 mov ecx, eax
    W32(c.ecx, c.edi);  // 000889FB mov [ecx], edi
    c.edi = R32(c.esp + 0x314u);  // 000889FD mov edi, [esp+0x314]
    W32(c.ecx + 0x4u, c.edi);  // 00088A04 mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x318u);  // 00088A07 mov edi, [esp+0x318]
    W32(c.ecx + 0x8u, c.edi);  // 00088A0E mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x31Cu);  // 00088A11 mov edi, [esp+0x31C]
    W32(c.ecx + 0xCu, c.edi);  // 00088A18 mov [ecx+0x0C], edi
    MulPs(c.xmm[7], c.xmm[5]);  // 00088A1B mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 00088A1E addps xmm6, xmm7
    c.xmm[0] = c.xmm[6];  // 00088A21 movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088A24 shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 00088A28 shufps xmm6, xmm0, 0x84
    M128(c.esp + 0x520u) = c.xmm[6];  // 00088A2C movaps [esp+0x520], xmm6
    c.edi = R32(c.esp + 0x520u);  // 00088A34 mov edi, [esp+0x520]
    c.ecx = c.eax + 0x10u;  // 00088A3B lea ecx, [eax+0x10]
    W32(c.ecx, c.edi);  // 00088A3E mov [ecx], edi
    c.edi = R32(c.esp + 0x524u);  // 00088A40 mov edi, [esp+0x524]
    W32(c.ecx + 0x4u, c.edi);  // 00088A47 mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x528u);  // 00088A4A mov edi, [esp+0x528]
    W32(c.ecx + 0x8u, c.edi);  // 00088A51 mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x52Cu);  // 00088A54 mov edi, [esp+0x52C]
    c.xmm[0] = c.xmm[3];  // 00088A5B movaps xmm0, xmm3
    W32(c.ecx + 0xCu, c.edi);  // 00088A5E mov [ecx+0x0C], edi
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088A61 shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 00088A65 shufps xmm3, xmm0, 0x84
    M128(c.esp + 0x440u) = c.xmm[3];  // 00088A69 movaps [esp+0x440], xmm3
    c.edi = R32(c.esp + 0x440u);  // 00088A71 mov edi, [esp+0x440]
    c.ecx = c.eax + 0x20u;  // 00088A78 lea ecx, [eax+0x20]
    W32(c.ecx, c.edi);  // 00088A7B mov [ecx], edi
    c.edi = R32(c.esp + 0x444u);  // 00088A7D mov edi, [esp+0x444]
    W32(c.ecx + 0x4u, c.edi);  // 00088A84 mov [ecx+0x04], edi
    c.edi = R32(c.esp + 0x448u);  // 00088A87 mov edi, [esp+0x448]
    W32(c.ecx + 0x8u, c.edi);  // 00088A8E mov [ecx+0x08], edi
    c.edi = R32(c.esp + 0x44Cu);  // 00088A91 mov edi, [esp+0x44C]
    W32(c.ecx + 0xCu, c.edi);  // 00088A98 mov [ecx+0x0C], edi
    c.ecx = R32(c.esi);  // 00088A9B mov ecx, [esi]
    c.edi = R32(c.ecx + 0x10u);  // 00088A9D mov edi, [ecx+0x10]
    W32(c.eax + 0x30u, c.edi);  // 00088AA0 mov [eax+0x30], edi
    c.edi = R32(c.ecx + 0x14u);  // 00088AA3 mov edi, [ecx+0x14]
    W32(c.eax + 0x34u, c.edi);  // 00088AA6 mov [eax+0x34], edi
    c.edi = R32(c.ecx + 0x18u);  // 00088AA9 mov edi, [ecx+0x18]
    c.ecx = c.ecx + 0x20u;  // 00088AAC add ecx, 0x20
    W32(c.eax + 0x38u, c.edi);  // 00088AAF mov [eax+0x38], edi
    W32(c.esi, c.ecx);  // 00088AB2 mov [esi], ecx
    goto loc_0008AF0D;  // 00088AB4 jmp 0x0008AF0D
loc_00088AB9:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00088AB9 mov al, byte ptr [ebx]
    c.ecx = R32(c.esi);  // 00088ABB mov ecx, [esi]
    c.xmm[0] = M128(c.ecx);  // 00088ABD movups xmm0, [ecx]
    c.eax = (c.eax & 0xFF);  // 00088AC0 movzx eax, al
    c.eax = c.eax << 6u;  // 00088AC3 shl eax, 0x06
    c.xmm[2] = M128(c.eax + c.edx);  // 00088AC6 movaps xmm2, [eax+edx*1]
    c.eax = c.eax + c.edx;  // 00088ACA add eax, edx
    c.xmm[1] = c.xmm[0];  // 00088ACC movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00088ACF shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 00088AD3 mulps xmm2, xmm1
    M128(c.eax) = c.xmm[2];  // 00088AD6 movaps [eax], xmm2
    c.xmm[2] = M128(c.eax + 0x10u);  // 00088AD9 movaps xmm2, [eax+0x10]
    c.xmm[1] = c.xmm[0];  // 00088ADD movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00088AE0 shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[2], c.xmm[1]);  // 00088AE4 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00088AE7 movaps xmm1, xmm0
    M128(c.eax + 0x10u) = c.xmm[2];  // 00088AEA movaps [eax+0x10], xmm2
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00088AEE shufps xmm1, xmm0, 0xAA
    c.xmm[0] = M128(c.eax + 0x20u);  // 00088AF2 movaps xmm0, [eax+0x20]
    c.ebx = c.ebx + 1u;  // 00088AF6 inc ebx
    c.ecx = c.ecx + 0xCu;  // 00088AF7 add ecx, 0x0C
    MulPs(c.xmm[0], c.xmm[1]);  // 00088AFA mulps xmm0, xmm1
    M128(c.eax + 0x20u) = c.xmm[0];  // 00088AFD movaps [eax+0x20], xmm0
    W32(c.esi, c.ecx);  // 00088B01 mov [esi], ecx
    goto loc_0008AF0D;  // 00088B03 jmp 0x0008AF0D
loc_00088B08:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00088B08 mov al, byte ptr [ebx]
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x1u)));  // 00088B0A mov cl, byte ptr [ebx+0x01]
    c.ebx = c.ebx + 1u;  // 00088B0D inc ebx
    c.ebx = c.ebx + 1u;  // 00088B0E inc ebx
    c.ebx = c.ebx + 1u;  // 00088B0F inc ebx
    c.ebx = c.ebx + 1u;  // 00088B10 inc ebx
    c.esi = uint32_t(R8(c.ebx + 0x1u));  // 00088B11 movzx esi, byte ptr [ebx+0x01]
    W8(c.esp + 0x1Au, uint8_t((c.eax & 0xFF)));  // 00088B15 mov byte ptr [esp+0x1A], al
    SetLow8(c.eax, uint32_t(R8(c.ebx - 0x2u)));  // 00088B19 mov al, byte ptr [ebx-0x02]
    c.ebx = c.ebx + 1u;  // 00088B1C inc ebx
    W8(c.esp + 0x19u, uint8_t((c.ecx & 0xFF)));  // 00088B1D mov byte ptr [esp+0x19], cl
    SetLow8(c.ecx, uint32_t(R8(c.ebx - 0x2u)));  // 00088B21 mov cl, byte ptr [ebx-0x02]
    c.ebx = c.ebx + 1u;  // 00088B24 inc ebx
    W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 00088B25 mov byte ptr [esp+0x18], al
    SetLow8(c.eax, uint32_t(R8(c.ebx - 0x2u)));  // 00088B29 mov al, byte ptr [ebx-0x02]
    W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 00088B2C mov byte ptr [esp+0x17], cl
    c.ecx = 0u;  // 00088B30 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.ebx)));  // 00088B32 mov ch, byte ptr [ebx]
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 00088B34 mov byte ptr [esp+0x1B], al
    c.eax = uint32_t(R8(c.ebx + 0x1u));  // 00088B38 movzx eax, byte ptr [ebx+0x01]
    c.eax = c.eax << 16u;  // 00088B3C shl eax, 0x10
    c.esi = c.esi | c.ecx;  // 00088B3F or esi, ecx
    c.esi = c.esi | c.eax;  // 00088B41 or esi, eax
    c.ebx = c.ebx + 1u;  // 00088B43 inc ebx
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 00088B44 movzx ecx, byte ptr [ebx+0x01]
    c.ecx = c.ecx << 24u;  // 00088B48 shl ecx, 0x18
    c.esi = c.esi | c.ecx;  // 00088B4B or esi, ecx
    c.ebx = c.ebx + 1u;  // 00088B4D inc ebx
    c.eax = 0u;  // 00088B4E xor eax, eax
    c.ebx = c.ebx + 1u;  // 00088B50 inc ebx
    SetHigh8(c.eax, uint32_t(R8(c.ebx + 0x1u)));  // 00088B51 mov ah, byte ptr [ebx+0x01]
    W32(c.esp + 0x1Cu, c.esi);  // 00088B54 mov [esp+0x1C], esi
    c.esi = uint32_t(R8(c.ebx));  // 00088B58 movzx esi, byte ptr [ebx]
    c.ebx = c.ebx + 1u;  // 00088B5B inc ebx
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 00088B5C movzx ecx, byte ptr [ebx+0x01]
    c.esi = c.esi | c.eax;  // 00088B60 or esi, eax
    c.ecx = c.ecx << 16u;  // 00088B62 shl ecx, 0x10
    c.esi = c.esi | c.ecx;  // 00088B65 or esi, ecx
    c.ebx = c.ebx + 1u;  // 00088B67 inc ebx
    c.eax = uint32_t(R8(c.ebx + 0x1u));  // 00088B68 movzx eax, byte ptr [ebx+0x01]
    c.ebx = c.ebx + 1u;  // 00088B6C inc ebx
    c.eax = c.eax << 24u;  // 00088B6D shl eax, 0x18
    c.esi = c.esi | c.eax;  // 00088B70 or esi, eax
    c.ecx = 0u;  // 00088B72 xor ecx, ecx
    c.ebx = c.ebx + 1u;  // 00088B74 inc ebx
    SetHigh8(c.ecx, uint32_t(R8(c.ebx + 0x1u)));  // 00088B75 mov ch, byte ptr [ebx+0x01]
    W32(c.esp + 0x40u, c.esi);  // 00088B78 mov [esp+0x40], esi
    c.esi = uint32_t(R8(c.ebx));  // 00088B7C movzx esi, byte ptr [ebx]
    c.ebx = c.ebx + 1u;  // 00088B7F inc ebx
    c.eax = uint32_t(R8(c.ebx + 0x1u));  // 00088B80 movzx eax, byte ptr [ebx+0x01]
    c.esi = c.esi | c.ecx;  // 00088B84 or esi, ecx
    c.ebx = c.ebx + 1u;  // 00088B86 inc ebx
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 00088B87 movzx ecx, byte ptr [ebx+0x01]
    c.eax = c.eax << 16u;  // 00088B8B shl eax, 0x10
    c.esi = c.esi | c.eax;  // 00088B8E or esi, eax
    c.ebx = c.ebx + 1u;  // 00088B90 inc ebx
    c.ecx = c.ecx << 24u;  // 00088B91 shl ecx, 0x18
    c.esi = c.esi | c.ecx;  // 00088B94 or esi, ecx
    c.ebx = c.ebx + 1u;  // 00088B96 inc ebx
    c.eax = 0u;  // 00088B97 xor eax, eax
    SetHigh8(c.eax, uint32_t(R8(c.ebx + 0x1u)));  // 00088B99 mov ah, byte ptr [ebx+0x01]
    W32(c.esp + 0xB0u, c.esi);  // 00088B9C mov [esp+0xB0], esi
    c.esi = uint32_t(R8(c.ebx));  // 00088BA3 movzx esi, byte ptr [ebx]
    c.ebx = c.ebx + 1u;  // 00088BA6 inc ebx
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 00088BA7 movzx ecx, byte ptr [ebx+0x01]
    c.esi = c.esi | c.eax;  // 00088BAB or esi, eax
    c.ebx = c.ebx + 1u;  // 00088BAD inc ebx
    c.eax = uint32_t(R8(c.ebx + 0x1u));  // 00088BAE movzx eax, byte ptr [ebx+0x01]
    c.ecx = c.ecx << 16u;  // 00088BB2 shl ecx, 0x10
    c.esi = c.esi | c.ecx;  // 00088BB5 or esi, ecx
    c.ebx = c.ebx + 1u;  // 00088BB7 inc ebx
    c.eax = c.eax << 24u;  // 00088BB8 shl eax, 0x18
    c.esi = c.esi | c.eax;  // 00088BBB or esi, eax
    c.ebx = c.ebx + 1u;  // 00088BBD inc ebx
    W32(c.esp + 0xA4u, c.esi);  // 00088BBE mov [esp+0xA4], esi
    c.esi = uint32_t(R8(c.ebx));  // 00088BC5 movzx esi, byte ptr [ebx]
    c.ecx = 0u;  // 00088BC8 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.ebx + 0x1u)));  // 00088BCA mov ch, byte ptr [ebx+0x01]
    c.ebx = c.ebx + 1u;  // 00088BCD inc ebx
    c.esi = c.esi | c.ecx;  // 00088BCE or esi, ecx
    c.ebx = c.ebx + 1u;  // 00088BD0 inc ebx
    c.eax = uint32_t(R8(c.ebx));  // 00088BD1 movzx eax, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 00088BD4 movzx ecx, byte ptr [ebx+0x01]
    c.eax = c.eax << 16u;  // 00088BD8 shl eax, 0x10
    c.esi = c.esi | c.eax;  // 00088BDB or esi, eax
    c.ebx = c.ebx + 1u;  // 00088BDD inc ebx
    c.ecx = c.ecx << 24u;  // 00088BDE shl ecx, 0x18
    c.esi = c.esi | c.ecx;  // 00088BE1 or esi, ecx
    W32(c.esp + 0x4Cu, c.esi);  // 00088BE3 mov [esp+0x4C], esi
    c.esi = R32(c.esp + 0x44u);  // 00088BE7 mov esi, [esp+0x44]
    c.ecx = 0x14u;  // 00088BEB mov ecx, 0x14
    c.edi = c.esp + 0x540u;  // 00088BF0 lea edi, [esp+0x540]
    x86_rep_movs(c, kernel::g_base, 4);  // 00088BF7 rep movsd
    c.esi = R32(c.esp + 0x44u);  // 00088BF9 mov esi, [esp+0x44]
    LoadSS(c, 1, R32(c.esp + 0x57Cu));  // 00088BFD movss xmm1, dword ptr [esp+0x57C]
    c.esi = c.esi + 0x50u;  // 00088C06 add esi, 0x50
    c.ebx = c.ebx + 1u;  // 00088C09 inc ebx
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EAFCu)));  // 00088C11 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x44u, c.esi);  // 00088C15 mov [esp+0x44], esi
    if (!EvenParity(ua & ub)) {  // 00088C19 jp 0x00089192
        c.xmm[1] = M128(c.esp + 0x540u);  // 00088C1F movaps xmm1, [esp+0x540]
        c.xmm[6] = M128(0x7C3070u);  // 00088C27 movaps xmm6, [0x007C3070]
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x580u)))));  // 00088C2E movsx eax, word ptr [esp+0x580]
        c.ecx = uint32_t(R8(c.esp + 0x19u));  // 00088C36 movzx ecx, byte ptr [esp+0x19]
        c.xmm[0] = c.xmm[1];  // 00088C3B movaps xmm0, xmm1
        AddPs(c.xmm[0], c.xmm[1]);  // 00088C3E addps xmm0, xmm1
        c.xmm[2] = c.xmm[0];  // 00088C41 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00088C44 shufps xmm2, xmm0, 0xFF
        c.xmm[4] = c.xmm[2];  // 00088C48 movaps xmm4, xmm2
        c.xmm[2] = c.xmm[1];  // 00088C4B movaps xmm2, xmm1
        MulPs(c.xmm[2], c.xmm[4]);  // 00088C4E mulps xmm2, xmm4
        c.xmm[4] = M128(0x7C2FE0u);  // 00088C51 movaps xmm4, [0x007C2FE0]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = a ^ b; } }  // 00088C58 xorps xmm4, xmm2
        c.xmm[5] = c.xmm[2];  // 00088C5B movaps xmm5, xmm2
        ShufPs(c.xmm[5], c.xmm[2], 0xFFu);  // 00088C5E shufps xmm5, xmm2, 0xFF
        SubPs(c.xmm[5], c.xmm[6]);  // 00088C62 subps xmm5, xmm6
        c.xmm[7] = c.xmm[0];  // 00088C65 movaps xmm7, xmm0
        c.xmm[6] = c.xmm[5];  // 00088C68 movaps xmm6, xmm5
        ShufPs(c.xmm[6], c.xmm[4], 0x20u);  // 00088C6B shufps xmm6, xmm4, 0x20
        ShufPs(c.xmm[6], c.xmm[2], 0x58u);  // 00088C6F shufps xmm6, xmm2, 0x58
        M128(c.esp + 0x5D0u) = c.xmm[6];  // 00088C73 movaps [esp+0x5D0], xmm6
        c.xmm[6] = c.xmm[1];  // 00088C7B movaps xmm6, xmm1
        ShufPs(c.xmm[6], c.xmm[1], 0x00u);  // 00088C7E shufps xmm6, xmm1, 0x00
        MulPs(c.xmm[7], c.xmm[6]);  // 00088C82 mulps xmm7, xmm6
        c.xmm[6] = M128(c.esp + 0x5D0u);  // 00088C85 movaps xmm6, [esp+0x5D0]
        AddPs(c.xmm[6], c.xmm[7]);  // 00088C8D addps xmm6, xmm7
        M128(c.esp + 0x260u) = c.xmm[6];  // 00088C90 movaps [esp+0x260], xmm6
        c.xmm[6] = c.xmm[2];  // 00088C98 movaps xmm6, xmm2
        ShufPs(c.xmm[6], c.xmm[5], 0x02u);  // 00088C9B shufps xmm6, xmm5, 0x02
        ShufPs(c.xmm[6], c.xmm[4], 0x08u);  // 00088C9F shufps xmm6, xmm4, 0x08
        ShufPs(c.xmm[4], c.xmm[2], 0x01u);  // 00088CA3 shufps xmm4, xmm2, 0x01
        c.xmm[7] = c.xmm[0];  // 00088CA7 movaps xmm7, xmm0
        c.ecx = c.ecx << 6u;  // 00088CAA shl ecx, 0x06
        M128(c.esp + 0x600u) = c.xmm[6];  // 00088CAD movaps [esp+0x600], xmm6
        c.xmm[2] = c.xmm[1];  // 00088CB5 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 00088CB8 shufps xmm2, xmm1, 0xAA
        MulPs(c.xmm[0], c.xmm[2]);  // 00088CBC mulps xmm0, xmm2
        ShufPs(c.xmm[4], c.xmm[5], 0x08u);  // 00088CBF shufps xmm4, xmm5, 0x08
        AddPs(c.xmm[4], c.xmm[0]);  // 00088CC3 addps xmm4, xmm0
        c.xmm[0] = M128(c.esp + 0x260u);  // 00088CC6 movaps xmm0, [esp+0x260]
        c.xmm[2] = c.xmm[0];  // 00088CCE movaps xmm2, xmm0
        c.xmm[6] = c.xmm[1];  // 00088CD1 movaps xmm6, xmm1
        ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 00088CD4 shufps xmm6, xmm1, 0x55
        c.xmm[1] = M128(0x7C3060u);  // 00088CD8 movaps xmm1, [0x007C3060]
        c.xmm[3].f[0] = float(int32_t(c.eax));  // 00088CDF cvtsi2ss xmm3, eax
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(0x83EB24u);  // 00088CE3 subss xmm3, [0x0083EB24]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EDACu));  // 00088CEB mulss xmm3, [0x0083EDAC]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7C3264u));  // 00088CF3 mulss xmm3, [0x007C3264]
        c.eax = c.ecx + c.edx * 1;  // 00088CFB lea eax, [ecx+edx*1]
        ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00088CFE shufps xmm2, xmm1, 0x0A
        ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00088D02 shufps xmm0, xmm2, 0x84
        M128(c.esp + 0x260u) = c.xmm[0];  // 00088D06 movaps [esp+0x260], xmm0
        c.esi = R32(c.esp + 0x260u);  // 00088D0E mov esi, [esp+0x260]
        c.ecx = c.eax;  // 00088D15 mov ecx, eax
        W32(c.ecx, c.esi);  // 00088D17 mov [ecx], esi
        c.esi = R32(c.esp + 0x264u);  // 00088D19 mov esi, [esp+0x264]
        W32(c.ecx + 0x4u, c.esi);  // 00088D20 mov [ecx+0x04], esi
        c.esi = R32(c.esp + 0x268u);  // 00088D23 mov esi, [esp+0x268]
        W32(c.ecx + 0x8u, c.esi);  // 00088D2A mov [ecx+0x08], esi
        c.esi = R32(c.esp + 0x26Cu);  // 00088D2D mov esi, [esp+0x26C]
        MulPs(c.xmm[7], c.xmm[6]);  // 00088D34 mulps xmm7, xmm6
        c.xmm[6] = M128(c.esp + 0x600u);  // 00088D37 movaps xmm6, [esp+0x600]
        W32(c.ecx + 0xCu, c.esi);  // 00088D3F mov [ecx+0x0C], esi
        AddPs(c.xmm[6], c.xmm[7]);  // 00088D42 addps xmm6, xmm7
        c.xmm[0] = c.xmm[6];  // 00088D45 movaps xmm0, xmm6
        ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088D48 shufps xmm0, xmm1, 0x0A
        ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 00088D4C shufps xmm6, xmm0, 0x84
        M128(c.esp + 0x4C0u) = c.xmm[6];  // 00088D50 movaps [esp+0x4C0], xmm6
        c.esi = R32(c.esp + 0x4C0u);  // 00088D58 mov esi, [esp+0x4C0]
        c.ecx = c.eax + 0x10u;  // 00088D5F lea ecx, [eax+0x10]
        W32(c.ecx, c.esi);  // 00088D62 mov [ecx], esi
        c.esi = R32(c.esp + 0x4C4u);  // 00088D64 mov esi, [esp+0x4C4]
        W32(c.ecx + 0x4u, c.esi);  // 00088D6B mov [ecx+0x04], esi
        c.esi = R32(c.esp + 0x4C8u);  // 00088D6E mov esi, [esp+0x4C8]
        c.xmm[0] = c.xmm[4];  // 00088D75 movaps xmm0, xmm4
        ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088D78 shufps xmm0, xmm1, 0x0A
        ShufPs(c.xmm[4], c.xmm[0], 0x84u);  // 00088D7C shufps xmm4, xmm0, 0x84
        W32(c.ecx + 0x8u, c.esi);  // 00088D80 mov [ecx+0x08], esi
        c.esi = R32(c.esp + 0x4CCu);  // 00088D83 mov esi, [esp+0x4CC]
        W32(c.esp + 0x38u, c.eax);  // 00088D8A mov [esp+0x38], eax
        M128(c.esp + 0x460u) = c.xmm[4];  // 00088D8E movaps [esp+0x460], xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EB24u));  // 00088D96 mulss xmm3, [0x0083EB24]
        W32(c.esp + 0xACu, c.xmm[3].u[0]);  // 00088D9E movss [esp+0xAC], xmm3
        x87_push(c, double(F(c.esp + 0xACu)));  // 00088DA7 fld [esp+0xAC]
        W32(c.ecx + 0xCu, c.esi);  // 00088DAE mov [ecx+0x0C], esi
        { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 00088DB1 fcos
        c.ecx = R32(c.esp + 0x460u);  // 00088DB3 mov ecx, [esp+0x460]
        c.eax = c.eax + 0x20u;  // 00088DBA add eax, 0x20
        W32(c.eax, c.ecx);  // 00088DBD mov [eax], ecx
        c.ecx = R32(c.esp + 0x464u);  // 00088DBF mov ecx, [esp+0x464]
        W32(c.eax + 0x4u, c.ecx);  // 00088DC6 mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x468u);  // 00088DC9 mov ecx, [esp+0x468]
        W32(c.eax + 0x8u, c.ecx);  // 00088DD0 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x46Cu);  // 00088DD3 mov ecx, [esp+0x46C]
        W32(c.eax + 0xCu, c.ecx);  // 00088DDA mov [eax+0x0C], ecx
        c.xmm[5] = M128(0x7C3070u);  // 00088DDD movaps xmm5, [0x007C3070]
        c.eax = uint32_t(R8(c.esp + 0x18u));  // 00088DE4 movzx eax, byte ptr [esp+0x18]
        c.eax = c.eax << 6u;  // 00088DE9 shl eax, 0x06
        c.esi = c.eax + c.edx * 1;  // 00088DEC lea esi, [eax+edx*1]
        FstpF(c, c.esp + 0x1Cu);  // 00088DEF fstp [esp+0x1C]
        x87_push(c, double(F(c.esp + 0xACu)));  // 00088DF3 fld [esp+0xAC]
        { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00088DFA fsin
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00088DFC movss xmm0, dword ptr [esp+0x1C]
        W32(c.esp + 0x50Cu, c.xmm[0].u[0]);  // 00088E02 movss [esp+0x50C], xmm0
        LoadSS(c, 0, R32(0x83EAFCu));  // 00088E0B movss xmm0, dword ptr [0x0083EAFC]
        W32(c.esp + 0x508u, c.xmm[0].u[0]);  // 00088E13 movss [esp+0x508], xmm0
        { ST(c, 0) = -ST(c, 0); }  // 00088E1C fchs
        FstpF(c, c.esp + 0x1Cu);  // 00088E1E fstp [esp+0x1C]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00088E22 movss xmm0, dword ptr [esp+0x1C]
        W32(c.esp + 0x504u, c.xmm[0].u[0]);  // 00088E28 movss [esp+0x504], xmm0
        LoadSS(c, 0, R32(0x83EAFCu));  // 00088E31 movss xmm0, dword ptr [0x0083EAFC]
        W32(c.esp + 0x500u, c.xmm[0].u[0]);  // 00088E39 movss [esp+0x500], xmm0
        c.xmm[0] = M128(c.esp + 0x500u);  // 00088E42 movaps xmm0, [esp+0x500]
        c.xmm[1] = c.xmm[0];  // 00088E4A movaps xmm1, xmm0
        AddPs(c.xmm[1], c.xmm[0]);  // 00088E4D addps xmm1, xmm0
        c.xmm[2] = c.xmm[1];  // 00088E50 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 00088E53 shufps xmm2, xmm1, 0xFF
        c.xmm[3] = c.xmm[2];  // 00088E57 movaps xmm3, xmm2
        c.xmm[2] = c.xmm[0];  // 00088E5A movaps xmm2, xmm0
        MulPs(c.xmm[2], c.xmm[3]);  // 00088E5D mulps xmm2, xmm3
        c.xmm[3] = M128(0x7C2FE0u);  // 00088E60 movaps xmm3, [0x007C2FE0]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 00088E67 xorps xmm3, xmm2
        c.xmm[4] = c.xmm[2];  // 00088E6A movaps xmm4, xmm2
        ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 00088E6D shufps xmm4, xmm2, 0xFF
        SubPs(c.xmm[4], c.xmm[5]);  // 00088E71 subps xmm4, xmm5
        c.xmm[6] = c.xmm[0];  // 00088E74 movaps xmm6, xmm0
        ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 00088E77 shufps xmm6, xmm0, 0x00
        c.xmm[7] = c.xmm[1];  // 00088E7B movaps xmm7, xmm1
        MulPs(c.xmm[7], c.xmm[6]);  // 00088E7E mulps xmm7, xmm6
        c.xmm[5] = c.xmm[4];  // 00088E81 movaps xmm5, xmm4
        ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 00088E84 shufps xmm5, xmm3, 0x20
        ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 00088E88 shufps xmm5, xmm2, 0x58
        AddPs(c.xmm[5], c.xmm[7]);  // 00088E8C addps xmm5, xmm7
        M128(c.esp + 0x270u) = c.xmm[5];  // 00088E8F movaps [esp+0x270], xmm5
        c.xmm[5] = c.xmm[2];  // 00088E97 movaps xmm5, xmm2
        ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 00088E9A shufps xmm5, xmm4, 0x02
        c.xmm[6] = c.xmm[5];  // 00088E9E movaps xmm6, xmm5
        ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 00088EA1 shufps xmm6, xmm3, 0x08
        ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 00088EA5 shufps xmm3, xmm2, 0x01
        c.xmm[2] = c.xmm[0];  // 00088EA9 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00088EAC shufps xmm2, xmm0, 0xAA
        c.xmm[5] = c.xmm[0];  // 00088EB0 movaps xmm5, xmm0
        ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 00088EB3 shufps xmm5, xmm0, 0x55
        c.xmm[0] = M128(c.esp + 0x270u);  // 00088EB7 movaps xmm0, [esp+0x270]
        c.xmm[7] = c.xmm[1];  // 00088EBF movaps xmm7, xmm1
        MulPs(c.xmm[1], c.xmm[2]);  // 00088EC2 mulps xmm1, xmm2
        c.xmm[2] = c.xmm[0];  // 00088EC5 movaps xmm2, xmm0
        ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 00088EC8 shufps xmm3, xmm4, 0x08
        AddPs(c.xmm[3], c.xmm[1]);  // 00088ECC addps xmm3, xmm1
        c.xmm[1] = M128(0x7C3060u);  // 00088ECF movaps xmm1, [0x007C3060]
        ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00088ED6 shufps xmm2, xmm1, 0x0A
        ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00088EDA shufps xmm0, xmm2, 0x84
        M128(c.esp + 0x270u) = c.xmm[0];  // 00088EDE movaps [esp+0x270], xmm0
        MulPs(c.xmm[7], c.xmm[5]);  // 00088EE6 mulps xmm7, xmm5
        AddPs(c.xmm[6], c.xmm[7]);  // 00088EE9 addps xmm6, xmm7
        c.xmm[0] = c.xmm[6];  // 00088EEC movaps xmm0, xmm6
        ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088EEF shufps xmm0, xmm1, 0x0A
        ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 00088EF3 shufps xmm6, xmm0, 0x84
        c.xmm[0] = c.xmm[3];  // 00088EF7 movaps xmm0, xmm3
        M128(c.esp + 0x480u) = c.xmm[6];  // 00088EFA movaps [esp+0x480], xmm6
        ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00088F02 shufps xmm0, xmm1, 0x0A
        c.eax = R32(c.esp + 0x270u);  // 00088F06 mov eax, [esp+0x270]
        c.xmm[4] = X86Xmm{};  // 00088F0D xorps xmm4, xmm4
        c.ecx = c.esi;  // 00088F10 mov ecx, esi
        W32(c.ecx, c.eax);  // 00088F12 mov [ecx], eax
        c.eax = R32(c.esp + 0x274u);  // 00088F14 mov eax, [esp+0x274]
        W32(c.ecx + 0x4u, c.eax);  // 00088F1B mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x278u);  // 00088F1E mov eax, [esp+0x278]
        W32(c.ecx + 0x8u, c.eax);  // 00088F25 mov [ecx+0x08], eax
        c.eax = R32(c.esp + 0x27Cu);  // 00088F28 mov eax, [esp+0x27C]
        W32(c.ecx + 0xCu, c.eax);  // 00088F2F mov [ecx+0x0C], eax
        c.eax = R32(c.esp + 0x480u);  // 00088F32 mov eax, [esp+0x480]
        ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 00088F39 shufps xmm3, xmm0, 0x84
        c.ecx = c.esi + 0x10u;  // 00088F3D lea ecx, [esi+0x10]
        W32(c.ecx, c.eax);  // 00088F40 mov [ecx], eax
        c.eax = R32(c.esp + 0x484u);  // 00088F42 mov eax, [esp+0x484]
        W32(c.ecx + 0x4u, c.eax);  // 00088F49 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x488u);  // 00088F4C mov eax, [esp+0x488]
        W32(c.ecx + 0x8u, c.eax);  // 00088F53 mov [ecx+0x08], eax
        c.eax = R32(c.esp + 0x48Cu);  // 00088F56 mov eax, [esp+0x48C]
        W32(c.ecx + 0xCu, c.eax);  // 00088F5D mov [ecx+0x0C], eax
        M128(c.esp + 0x4E0u) = c.xmm[3];  // 00088F60 movaps [esp+0x4E0], xmm3
        c.eax = R32(c.esp + 0x4E0u);  // 00088F68 mov eax, [esp+0x4E0]
        c.ecx = c.esi + 0x20u;  // 00088F6F lea ecx, [esi+0x20]
        W32(c.ecx, c.eax);  // 00088F72 mov [ecx], eax
        c.eax = R32(c.esp + 0x4E4u);  // 00088F74 mov eax, [esp+0x4E4]
        W32(c.ecx + 0x4u, c.eax);  // 00088F7B mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x4E8u);  // 00088F7E mov eax, [esp+0x4E8]
        W32(c.ecx + 0x8u, c.eax);  // 00088F85 mov [ecx+0x08], eax
        c.eax = R32(c.esp + 0x4ECu);  // 00088F88 mov eax, [esp+0x4EC]
        W32(c.ecx + 0xCu, c.eax);  // 00088F8F mov [ecx+0x0C], eax
        c.ecx = uint32_t(R8(c.esp + 0x17u));  // 00088F92 movzx ecx, byte ptr [esp+0x17]
        c.xmm[0] = c.xmm[4];  // 00088F97 movaps xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 00088F9A subss xmm0, [esp+0x4C]
        W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 00088FA0 movss [esi+0x30], xmm0
        W32(c.esi + 0x34u, c.xmm[4].u[0]);  // 00088FA5 movss [esi+0x34], xmm4
        W32(c.esi + 0x38u, c.xmm[4].u[0]);  // 00088FAA movss [esi+0x38], xmm4
        c.xmm[1] = M128(c.esp + 0x550u);  // 00088FAF movaps xmm1, [esp+0x550]
        c.xmm[6] = M128(0x7C3070u);  // 00088FB7 movaps xmm6, [0x007C3070]
        c.xmm[0] = c.xmm[1];  // 00088FBE movaps xmm0, xmm1
        AddPs(c.xmm[0], c.xmm[1]);  // 00088FC1 addps xmm0, xmm1
        c.xmm[2] = c.xmm[0];  // 00088FC4 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00088FC7 shufps xmm2, xmm0, 0xFF
        c.xmm[3] = c.xmm[2];  // 00088FCB movaps xmm3, xmm2
        c.xmm[2] = c.xmm[1];  // 00088FCE movaps xmm2, xmm1
        MulPs(c.xmm[2], c.xmm[3]);  // 00088FD1 mulps xmm2, xmm3
        c.xmm[3] = M128(0x7C2FE0u);  // 00088FD4 movaps xmm3, [0x007C2FE0]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 00088FDB xorps xmm3, xmm2
        c.xmm[5] = c.xmm[2];  // 00088FDE movaps xmm5, xmm2
        ShufPs(c.xmm[5], c.xmm[2], 0xFFu);  // 00088FE1 shufps xmm5, xmm2, 0xFF
        SubPs(c.xmm[5], c.xmm[6]);  // 00088FE5 subps xmm5, xmm6
        c.xmm[6] = c.xmm[5];  // 00088FE8 movaps xmm6, xmm5
        ShufPs(c.xmm[6], c.xmm[3], 0x20u);  // 00088FEB shufps xmm6, xmm3, 0x20
        ShufPs(c.xmm[6], c.xmm[2], 0x58u);  // 00088FEF shufps xmm6, xmm2, 0x58
        M128(c.esp + 0x620u) = c.xmm[6];  // 00088FF3 movaps [esp+0x620], xmm6
        c.xmm[6] = c.xmm[1];  // 00088FFB movaps xmm6, xmm1
        ShufPs(c.xmm[6], c.xmm[1], 0x00u);  // 00088FFE shufps xmm6, xmm1, 0x00
        c.xmm[7] = c.xmm[0];  // 00089002 movaps xmm7, xmm0
        MulPs(c.xmm[7], c.xmm[6]);  // 00089005 mulps xmm7, xmm6
        c.xmm[6] = M128(c.esp + 0x620u);  // 00089008 movaps xmm6, [esp+0x620]
        AddPs(c.xmm[6], c.xmm[7]);  // 00089010 addps xmm6, xmm7
        M128(c.esp + 0x280u) = c.xmm[6];  // 00089013 movaps [esp+0x280], xmm6
        c.xmm[6] = c.xmm[2];  // 0008901B movaps xmm6, xmm2
        ShufPs(c.xmm[6], c.xmm[5], 0x02u);  // 0008901E shufps xmm6, xmm5, 0x02
        ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 00089022 shufps xmm6, xmm3, 0x08
        M128(c.esp + 0x640u) = c.xmm[6];  // 00089026 movaps [esp+0x640], xmm6
        ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 0008902E shufps xmm3, xmm2, 0x01
        c.xmm[6] = c.xmm[1];  // 00089032 movaps xmm6, xmm1
        ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 00089035 shufps xmm6, xmm1, 0x55
        c.xmm[7] = c.xmm[0];  // 00089039 movaps xmm7, xmm0
        c.xmm[2] = c.xmm[1];  // 0008903C movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 0008903F shufps xmm2, xmm1, 0xAA
        c.xmm[1] = M128(0x7C3060u);  // 00089043 movaps xmm1, [0x007C3060]
        MulPs(c.xmm[7], c.xmm[6]);  // 0008904A mulps xmm7, xmm6
        c.xmm[6] = M128(c.esp + 0x640u);  // 0008904D movaps xmm6, [esp+0x640]
        MulPs(c.xmm[0], c.xmm[2]);  // 00089055 mulps xmm0, xmm2
        c.ecx = c.ecx << 6u;  // 00089058 shl ecx, 0x06
        ShufPs(c.xmm[3], c.xmm[5], 0x08u);  // 0008905B shufps xmm3, xmm5, 0x08
        AddPs(c.xmm[3], c.xmm[0]);  // 0008905F addps xmm3, xmm0
        c.xmm[0] = M128(c.esp + 0x280u);  // 00089062 movaps xmm0, [esp+0x280]
        c.edi = c.ecx + c.edx * 1;  // 0008906A lea edi, [ecx+edx*1]
        AddPs(c.xmm[6], c.xmm[7]);  // 0008906D addps xmm6, xmm7
        c.xmm[2] = c.xmm[0];  // 00089070 movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00089073 shufps xmm2, xmm1, 0x0A
        ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00089077 shufps xmm0, xmm2, 0x84
        M128(c.esp + 0x280u) = c.xmm[0];  // 0008907B movaps [esp+0x280], xmm0
        c.ecx = R32(c.esp + 0x280u);  // 00089083 mov ecx, [esp+0x280]
        c.eax = c.edi;  // 0008908A mov eax, edi
        W32(c.eax, c.ecx);  // 0008908C mov [eax], ecx
        c.ecx = R32(c.esp + 0x284u);  // 0008908E mov ecx, [esp+0x284]
        W32(c.eax + 0x4u, c.ecx);  // 00089095 mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x288u);  // 00089098 mov ecx, [esp+0x288]
        W32(c.eax + 0x8u, c.ecx);  // 0008909F mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x28Cu);  // 000890A2 mov ecx, [esp+0x28C]
        W32(c.eax + 0xCu, c.ecx);  // 000890A9 mov [eax+0x0C], ecx
        c.xmm[0] = c.xmm[6];  // 000890AC movaps xmm0, xmm6
        ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 000890AF shufps xmm0, xmm1, 0x0A
        ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 000890B3 shufps xmm6, xmm0, 0x84
        M128(c.esp + 0x400u) = c.xmm[6];  // 000890B7 movaps [esp+0x400], xmm6
        c.ecx = R32(c.esp + 0x400u);  // 000890BF mov ecx, [esp+0x400]
        c.eax = c.edi + 0x10u;  // 000890C6 lea eax, [edi+0x10]
        W32(c.eax, c.ecx);  // 000890C9 mov [eax], ecx
        c.ecx = R32(c.esp + 0x404u);  // 000890CB mov ecx, [esp+0x404]
        W32(c.eax + 0x4u, c.ecx);  // 000890D2 mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x408u);  // 000890D5 mov ecx, [esp+0x408]
        W32(c.eax + 0x8u, c.ecx);  // 000890DC mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x40Cu);  // 000890DF mov ecx, [esp+0x40C]
        W32(c.eax + 0xCu, c.ecx);  // 000890E6 mov [eax+0x0C], ecx
        c.xmm[0] = c.xmm[3];  // 000890E9 movaps xmm0, xmm3
        ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 000890EC shufps xmm0, xmm1, 0x0A
        LoadSS(c, 1, R32(0x83EB24u));  // 000890F0 movss xmm1, dword ptr [0x0083EB24]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x40u);  // 000890F8 divss xmm1, [esp+0x40]
        ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 000890FE shufps xmm3, xmm0, 0x84
        M128(c.esp + 0x410u) = c.xmm[3];  // 00089102 movaps [esp+0x410], xmm3
        c.ecx = R32(c.esp + 0x410u);  // 0008910A mov ecx, [esp+0x410]
        c.eax = c.edi + 0x20u;  // 00089111 lea eax, [edi+0x20]
        W32(c.eax, c.ecx);  // 00089114 mov [eax], ecx
        c.ecx = R32(c.esp + 0x414u);  // 00089116 mov ecx, [esp+0x414]
        W32(c.eax + 0x4u, c.ecx);  // 0008911D mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x418u);  // 00089120 mov ecx, [esp+0x418]
        W32(c.eax + 0x8u, c.ecx);  // 00089127 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x41Cu);  // 0008912A mov ecx, [esp+0x41C]
        W32(c.eax + 0xCu, c.ecx);  // 00089131 mov [eax+0x0C], ecx
        c.eax = uint32_t(R8(c.esp + 0x1Au));  // 00089134 movzx eax, byte ptr [esp+0x1A]
        c.eax = c.eax << 6u;  // 00089139 shl eax, 0x06
        c.eax = c.eax + c.edx;  // 0008913C add eax, edx
        Push(c, c.eax);  // 0008913E push eax
        c.ecx = c.esp + 0x684u;  // 0008913F lea ecx, [esp+0x684]
        c.xmm[0] = c.xmm[4];  // 00089146 movaps xmm0, xmm4
        Push(c, c.ecx);  // 00089149 push ecx
        c.ecx = R32(c.esp + 0x40u);  // 0008914A mov ecx, [esp+0x40]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0008914E subss xmm0, xmm1
        W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 00089152 movss [edi+0x30], xmm0
        W32(c.edi + 0x34u, c.xmm[4].u[0]);  // 00089157 movss [edi+0x34], xmm4
        W32(c.edi + 0x38u, c.xmm[4].u[0]);  // 0008915C movss [edi+0x38], xmm4
        CallAt(c, 0x0001C5B0, 0x00089166);  // 00089161 call 0x0001C5B0
        c.edx = R32(c.esp + 0x38u);  // 00089166 mov edx, [esp+0x38]
        Push(c, c.edx);  // 0008916A push edx
        c.eax = c.esp + 0x704u;  // 0008916B lea eax, [esp+0x704]
        Push(c, c.eax);  // 00089172 push eax
        c.ecx = c.esi;  // 00089173 mov ecx, esi
        CallAt(c, 0x0001C5B0, 0x0008917A);  // 00089175 call 0x0001C5B0
        Push(c, c.esi);  // 0008917A push esi
        c.ecx = c.esp + 0x6C4u;  // 0008917B lea ecx, [esp+0x6C4]
        Push(c, c.ecx);  // 00089182 push ecx
        c.ecx = c.edi;  // 00089183 mov ecx, edi
        CallAt(c, 0x0001C5B0, 0x0008918A);  // 00089185 call 0x0001C5B0
        c.edx = R32(c.ebp + 0xCu);  // 0008918A mov edx, [ebp+0x0C]
        goto loc_0008AF0D;  // 0008918D jmp 0x0008AF0D
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00089192 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[5] = M128(0x7C3070u);  // 0008919A movaps xmm5, [0x007C3070]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = M128(c.esp + 0x560u);  // 000891A4 movaps xmm1, [esp+0x560]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 000891AC lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[6] = c.xmm[1];  // 000891B0 movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0x00u);  // 000891B3 shufps xmm6, xmm1, 0x00
    if (EvenParity(ua & ub)) goto loc_00089CA7;  // 000891B7 jp 0x00089CA7
    c.eax = uint32_t(R8(c.esp + 0x17u));  // 000891BD movzx eax, byte ptr [esp+0x17]
    c.xmm[0] = c.xmm[1];  // 000891C2 movaps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[1]);  // 000891C5 addps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000891C8 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 000891CB shufps xmm2, xmm0, 0xFF
    c.xmm[3] = c.xmm[2];  // 000891CF movaps xmm3, xmm2
    c.xmm[7] = c.xmm[0];  // 000891D2 movaps xmm7, xmm0
    c.xmm[2] = c.xmm[1];  // 000891D5 movaps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 000891D8 mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 000891DB movaps xmm3, [0x007C2FE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 000891E2 xorps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 000891E5 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 000891E8 shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 000891EC subps xmm4, xmm5
    MulPs(c.xmm[7], c.xmm[6]);  // 000891EF mulps xmm7, xmm6
    c.xmm[5] = c.xmm[4];  // 000891F2 movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 000891F5 shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 000891F9 shufps xmm5, xmm2, 0x58
    AddPs(c.xmm[5], c.xmm[7]);  // 000891FD addps xmm5, xmm7
    M128(c.esp + 0x290u) = c.xmm[5];  // 00089200 movaps [esp+0x290], xmm5
    c.xmm[5] = c.xmm[2];  // 00089208 movaps xmm5, xmm2
    c.xmm[7] = c.xmm[0];  // 0008920B movaps xmm7, xmm0
    c.eax = c.eax << 6u;  // 0008920E shl eax, 0x06
    c.edi = c.eax + c.edx * 1;  // 00089211 lea edi, [eax+edx*1]
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 00089214 shufps xmm5, xmm4, 0x02
    c.xmm[6] = c.xmm[5];  // 00089218 movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 0008921B shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 0008921F shufps xmm3, xmm2, 0x01
    c.xmm[2] = c.xmm[1];  // 00089223 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 00089226 shufps xmm2, xmm1, 0xAA
    MulPs(c.xmm[0], c.xmm[2]);  // 0008922A mulps xmm0, xmm2
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 0008922D shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[0]);  // 00089231 addps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x290u);  // 00089234 movaps xmm0, [esp+0x290]
    c.xmm[2] = c.xmm[0];  // 0008923C movaps xmm2, xmm0
    c.xmm[5] = c.xmm[1];  // 0008923F movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 00089242 shufps xmm5, xmm1, 0x55
    c.xmm[1] = M128(0x7C3060u);  // 00089246 movaps xmm1, [0x007C3060]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0008924D shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00089251 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x290u) = c.xmm[0];  // 00089255 movaps [esp+0x290], xmm0
    c.eax = R32(c.esp + 0x290u);  // 0008925D mov eax, [esp+0x290]
    c.ecx = c.edi;  // 00089264 mov ecx, edi
    W32(c.ecx, c.eax);  // 00089266 mov [ecx], eax
    c.eax = R32(c.esp + 0x294u);  // 00089268 mov eax, [esp+0x294]
    W32(c.ecx + 0x4u, c.eax);  // 0008926F mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x298u);  // 00089272 mov eax, [esp+0x298]
    W32(c.ecx + 0x8u, c.eax);  // 00089279 mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x29Cu);  // 0008927C mov eax, [esp+0x29C]
    W32(c.ecx + 0xCu, c.eax);  // 00089283 mov [ecx+0x0C], eax
    MulPs(c.xmm[7], c.xmm[5]);  // 00089286 mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 00089289 addps xmm6, xmm7
    c.xmm[0] = c.xmm[6];  // 0008928C movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008928F shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 00089293 shufps xmm6, xmm0, 0x84
    M128(c.esp + 0x3E0u) = c.xmm[6];  // 00089297 movaps [esp+0x3E0], xmm6
    c.eax = R32(c.esp + 0x3E0u);  // 0008929F mov eax, [esp+0x3E0]
    c.ecx = c.edi + 0x10u;  // 000892A6 lea ecx, [edi+0x10]
    W32(c.ecx, c.eax);  // 000892A9 mov [ecx], eax
    c.eax = R32(c.esp + 0x3E4u);  // 000892AB mov eax, [esp+0x3E4]
    W32(c.ecx + 0x4u, c.eax);  // 000892B2 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x3E8u);  // 000892B5 mov eax, [esp+0x3E8]
    W32(c.ecx + 0x8u, c.eax);  // 000892BC mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x3ECu);  // 000892BF mov eax, [esp+0x3EC]
    W32(c.ecx + 0xCu, c.eax);  // 000892C6 mov [ecx+0x0C], eax
    c.xmm[0] = c.xmm[3];  // 000892C9 movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 000892CC shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 000892D0 shufps xmm3, xmm0, 0x84
    M128(c.esp + 0x3F0u) = c.xmm[3];  // 000892D4 movaps [esp+0x3F0], xmm3
    c.eax = R32(c.esp + 0x3F0u);  // 000892DC mov eax, [esp+0x3F0]
    c.ecx = c.edi + 0x20u;  // 000892E3 lea ecx, [edi+0x20]
    W32(c.ecx, c.eax);  // 000892E6 mov [ecx], eax
    c.eax = R32(c.esp + 0x3F4u);  // 000892E8 mov eax, [esp+0x3F4]
    W32(c.ecx + 0x4u, c.eax);  // 000892EF mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x3F8u);  // 000892F2 mov eax, [esp+0x3F8]
    W32(c.ecx + 0x8u, c.eax);  // 000892F9 mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x3FCu);  // 000892FC mov eax, [esp+0x3FC]
    W32(c.ecx + 0xCu, c.eax);  // 00089303 mov [ecx+0x0C], eax
    LoadSS(c, 0, R32(c.esp + 0x570u));  // 00089306 movss xmm0, dword ptr [esp+0x570]
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0008930F movss [edi+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x574u));  // 00089314 movss xmm0, dword ptr [esp+0x574]
    c.eax = uint32_t(R8(c.esp + 0x19u));  // 0008931D movzx eax, byte ptr [esp+0x19]
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00089322 movss [edi+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x578u));  // 00089327 movss xmm0, dword ptr [esp+0x578]
    W32(c.edi + 0x38u, c.xmm[0].u[0]);  // 00089330 movss [edi+0x38], xmm0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x582u)))));  // 00089335 movsx ecx, word ptr [esp+0x582]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0008933D cvtsi2ss xmm0, ecx
    c.ecx = uint32_t(R8(c.esp + 0x1Au));  // 00089341 movzx ecx, byte ptr [esp+0x1A]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB24u);  // 00089346 subss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDACu));  // 0008934E mulss xmm0, [0x0083EDAC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C3264u));  // 00089356 mulss xmm0, [0x007C3264]
    c.eax = c.eax << 6u;  // 0008935E shl eax, 0x06
    c.esi = c.eax + c.edx * 1;  // 00089361 lea esi, [eax+edx*1]
    c.ecx = c.ecx << 6u;  // 00089364 shl ecx, 0x06
    c.edx = c.edx + c.ecx;  // 00089367 add edx, ecx
    c.eax = c.esp + 0x58u;  // 00089369 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0008936D push eax
    c.ecx = c.esp + 0x60u;  // 0008936E lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00089372 push ecx
    c.eax = c.esp + 0x5Cu;  // 00089373 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00089377 push eax
    c.ecx = c.esp + 0x5Cu;  // 00089378 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0008937C push ecx
    c.eax = c.esp + 0x3Cu;  // 0008937D lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00089381 push eax
    c.eax = R32(c.esp + 0xB8u);  // 00089382 mov eax, [esp+0xB8]
    c.ecx = c.esp + 0x36Cu;  // 00089389 lea ecx, [esp+0x36C]
    Push(c, c.ecx);  // 00089390 push ecx
    c.ecx = R32(c.esp + 0xC8u);  // 00089391 mov ecx, [esp+0xC8]
    Push(c, c.eax);  // 00089398 push eax
    c.eax = R32(c.esp + 0x5Cu);  // 00089399 mov eax, [esp+0x5C]
    Push(c, c.ecx);  // 0008939D push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0008939E mov ecx, [esp+0x3C]
    Push(c, c.eax);  // 000893A2 push eax
    Push(c, c.ecx);  // 000893A3 push ecx
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 000893A4 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 000893AA movss xmm0, dword ptr [esi+0x30]
    c.eax = c.esp + 0x598u;  // 000893AF lea eax, [esp+0x598]
    Push(c, c.eax);  // 000893B6 push eax
    W32(c.esp + 0x390u, c.xmm[0].u[0]);  // 000893B7 movss [esp+0x390], xmm0
    LoadSS(c, 0, R32(c.esi + 0x34u));  // 000893C0 movss xmm0, dword ptr [esi+0x34]
    c.ecx = c.esp + 0x390u;  // 000893C5 lea ecx, [esp+0x390]
    Push(c, c.ecx);  // 000893CC push ecx
    W32(c.esp + 0x398u, c.xmm[0].u[0]);  // 000893CD movss [esp+0x398], xmm0
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 000893D6 movss xmm0, dword ptr [esi+0x38]
    Push(c, c.edx);  // 000893DB push edx
    W32(c.esp + 0x3A0u, c.xmm[0].u[0]);  // 000893DC movss [esp+0x3A0], xmm0
    W32(c.esp + 0x7Cu, c.edx);  // 000893E5 mov [esp+0x7C], edx
    CallAt(c, 0x000930B0, 0x000893EE);  // 000893E9 call 0x000930B0
    c.eax = uint32_t(R8(c.esp + 0x4Fu));  // 000893EE movzx eax, byte ptr [esp+0x4F]
    c.esp = c.esp + 0x34u;  // 000893F3 add esp, 0x34
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 000893F6 sub eax, 0x00
    if (ua != ub) {  // 000893F9 jz 0x000898DD
        c.eax = c.eax - 1u;  // 000893FF dec eax
        if (c.eax != 0) {  // 00089400 jz 0x00089686
            c.eax = c.eax - 1u;  // 00089406 dec eax
            if (c.eax != 0) goto loc_0008996A;  // 00089407 jnz 0x0008996A
            c.eax = R32(c.esp + 0x48u);  // 0008940D mov eax, [esp+0x48]
            c.xmm[0] = X86Xmm{};  // 00089411 xorps xmm0, xmm0
            LoadSS(c, 2, R32(c.eax + 0x10u));  // 00089414 movss xmm2, dword ptr [eax+0x10]
            LoadSS(c, 3, R32(c.eax + 0x14u));  // 00089419 movss xmm3, dword ptr [eax+0x14]
            LoadSS(c, 4, R32(c.eax + 0x18u));  // 0008941E movss xmm4, dword ptr [eax+0x18]
            LoadSS(c, 5, R32(c.esp + 0x30u));  // 00089423 movss xmm5, dword ptr [esp+0x30]
            c.xmm[1] = c.xmm[0];  // 00089429 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0008942C subss xmm1, xmm2
            c.xmm[7] = c.xmm[5];  // 00089430 movaps xmm7, xmm5
            c.xmm[2] = c.xmm[0];  // 00089433 movaps xmm2, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00089436 subss xmm2, xmm3
            c.xmm[3] = c.xmm[0];  // 0008943A movaps xmm3, xmm0
            c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0008943D subss xmm3, xmm4
            LoadSS(c, 4, R32(c.esp + 0x34u));  // 00089441 movss xmm4, dword ptr [esp+0x34]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 00089447 mulss xmm7, xmm3
            c.xmm[6] = c.xmm[4];  // 0008944B movaps xmm6, xmm4
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 0008944E mulss xmm6, xmm2
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 00089452 subss xmm6, xmm7
            c.xmm[7] = c.xmm[1];  // 00089456 movaps xmm7, xmm1
            W32(c.esp + 0x80u, c.xmm[6].u[0]);  // 00089459 movss [esp+0x80], xmm6
            LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 00089462 movss xmm6, dword ptr [esp+0x2C]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00089468 mulss xmm6, xmm3
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 0008946C mulss xmm7, xmm4
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 00089470 subss xmm6, xmm7
            LoadSS(c, 7, R32(c.esp + 0x2Cu));  // 00089474 movss xmm7, dword ptr [esp+0x2C]
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0008947A mulss xmm4, xmm3
            LoadSS(c, 3, R32(c.eax));  // 0008947E movss xmm3, dword ptr [eax]
            W32(c.esp + 0x84u, c.xmm[6].u[0]);  // 00089482 movss [esp+0x84], xmm6
            c.xmm[6] = c.xmm[1];  // 0008948B movaps xmm6, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 0008948E mulss xmm1, [esp+0x2C]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00089494 addss xmm1, xmm4
            LoadSS(c, 4, R32(c.eax + 0x4u));  // 00089498 movss xmm4, dword ptr [eax+0x04]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0008949D mulss xmm6, xmm5
            c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 000894A1 mulss xmm5, xmm2
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000894A5 addss xmm1, xmm5
            LoadSS(c, 5, R32(c.eax + 0x24u));  // 000894A9 movss xmm5, dword ptr [eax+0x24]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000894AE mulss xmm7, xmm2
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 000894B2 subss xmm6, xmm7
            c.xmm[7] = c.xmm[1];  // 000894B6 movaps xmm7, xmm1
            fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
            LoadSS(c, 1, R32(c.eax + 0x20u));  // 000894BC movss xmm1, dword ptr [eax+0x20]
            W32(c.esp + 0x88u, c.xmm[6].u[0]);  // 000894C1 movss [esp+0x88], xmm6
            LoadSS(c, 6, R32(c.eax + 0x8u));  // 000894CA movss xmm6, dword ptr [eax+0x08]
            c.xmm[2] = c.xmm[0];  // 000894CF movaps xmm2, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 000894D2 subss xmm2, xmm3
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000894D6 addss xmm2, xmm1
            LoadSS(c, 1, R32(c.eax + 0x28u));  // 000894DA movss xmm1, dword ptr [eax+0x28]
            c.xmm[3] = c.xmm[0];  // 000894DF movaps xmm3, xmm0
            c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000894E2 subss xmm3, xmm4
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 000894E6 addss xmm3, xmm5
            c.xmm[4] = c.xmm[0];  // 000894EA movaps xmm4, xmm0
            c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[6].f[0];  // 000894ED subss xmm4, xmm6
            c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000894F1 addss xmm4, xmm1
            c.xmm[1] = c.xmm[5];  // 000894F5 movaps xmm1, xmm5
            W32(c.esp + 0x398u, c.xmm[1].u[0]);  // 000894F8 movss [esp+0x398], xmm1
            LoadSS(c, 1, R32(c.eax + 0x28u));  // 00089501 movss xmm1, dword ptr [eax+0x28]
            c.xmm[5] = c.xmm[6];  // 00089506 movaps xmm5, xmm6
            W32(c.esp + 0x39Cu, c.xmm[1].u[0]);  // 00089509 movss [esp+0x39C], xmm1
            LoadSS(c, 1, R32(c.eax));  // 00089512 movss xmm1, dword ptr [eax]
            W32(c.esp + 0x5A8u, c.xmm[5].u[0]);  // 00089516 movss [esp+0x5A8], xmm5
            c.xmm[5] = c.xmm[0];  // 0008951F movaps xmm5, xmm0
            c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 00089522 subss xmm5, xmm1
            W32(c.esp + 0x380u, c.xmm[3].u[0]);  // 00089526 movss [esp+0x380], xmm3
            LoadSS(c, 3, R32(c.eax + 0x4u));  // 0008952F movss xmm3, dword ptr [eax+0x04]
            c.xmm[1] = c.xmm[0];  // 00089534 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x5A8u);  // 00089537 subss xmm1, [esp+0x5A8]
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x39Cu);  // 00089540 subss xmm1, [esp+0x39C]
            W32(c.esp + 0x384u, c.xmm[4].u[0]);  // 00089549 movss [esp+0x384], xmm4
            LoadSS(c, 4, R32(c.eax + 0x20u));  // 00089552 movss xmm4, dword ptr [eax+0x20]
            c.xmm[6] = c.xmm[0];  // 00089557 movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0008955A subss xmm6, xmm3
            c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.esp + 0x398u);  // 0008955E subss xmm6, [esp+0x398]
            c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 00089567 subss xmm5, xmm4
            W32(c.esp + 0x59Cu, c.xmm[1].u[0]);  // 0008956B movss [esp+0x59C], xmm1
            if (fa >= fb) {  // 00089574 jb 0x00089601
                LoadSS(c, 0, R32(0x83EB20u));  // 0008957A movss xmm0, dword ptr [0x0083EB20]
                c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 00089582 subss xmm0, xmm7
                c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 00089586 mulss xmm2, xmm7
                c.xmm[1] = c.xmm[7];  // 0008958A movaps xmm1, xmm7
                c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x380u));  // 0008958D mulss xmm1, [esp+0x380]
                c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x384u));  // 00089596 mulss xmm7, [esp+0x384]
                c.xmm[3] = c.xmm[0];  // 0008959F movaps xmm3, xmm0
                c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x80u));  // 000895A2 mulss xmm3, [esp+0x80]
                c.xmm[4] = c.xmm[0];  // 000895AB movaps xmm4, xmm0
                c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x84u));  // 000895AE mulss xmm4, [esp+0x84]
                c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x88u));  // 000895B7 mulss xmm0, [esp+0x88]
                c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000895C0 addss xmm2, xmm3
                c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000895C4 addss xmm1, xmm4
                c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000895C8 addss xmm7, xmm0
                W32(c.esp + 0x1B4u, c.xmm[2].u[0]);  // 000895CC movss [esp+0x1B4], xmm2
                c.edx = R32(c.esp + 0x1B4u);  // 000895D5 mov edx, [esp+0x1B4]
                W32(c.esp + 0x1B8u, c.xmm[1].u[0]);  // 000895DC movss [esp+0x1B8], xmm1
                c.eax = R32(c.esp + 0x1B8u);  // 000895E5 mov eax, [esp+0x1B8]
                W32(c.esp + 0x1BCu, c.xmm[7].u[0]);  // 000895EC movss [esp+0x1BC], xmm7
                c.ecx = R32(c.esp + 0x1BCu);  // 000895F5 mov ecx, [esp+0x1BC]
                goto loc_0008995E;  // 000895FC jmp 0x0008995E
            }
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 00089601 subss xmm0, xmm7
            c.xmm[2] = c.xmm[7];  // 00089605 movaps xmm2, xmm7
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB20u));  // 00089608 addss xmm2, [0x0083EB20]
            c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 00089610 mulss xmm5, xmm0
            c.xmm[3] = c.xmm[0];  // 00089614 movaps xmm3, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x59Cu));  // 00089617 mulss xmm0, [esp+0x59C]
            c.xmm[4] = c.xmm[2];  // 00089620 movaps xmm4, xmm2
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x80u));  // 00089623 mulss xmm4, [esp+0x80]
            c.xmm[1] = c.xmm[2];  // 0008962C movaps xmm1, xmm2
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x84u));  // 0008962F mulss xmm1, [esp+0x84]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x88u));  // 00089638 mulss xmm2, [esp+0x88]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00089641 mulss xmm3, xmm6
            c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00089645 addss xmm5, xmm4
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00089649 addss xmm3, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0008964D addss xmm0, xmm2
            W32(c.esp + 0x244u, c.xmm[5].u[0]);  // 00089651 movss [esp+0x244], xmm5
            c.edx = R32(c.esp + 0x244u);  // 0008965A mov edx, [esp+0x244]
            W32(c.esp + 0x248u, c.xmm[3].u[0]);  // 00089661 movss [esp+0x248], xmm3
            c.eax = R32(c.esp + 0x248u);  // 0008966A mov eax, [esp+0x248]
            W32(c.esp + 0x24Cu, c.xmm[0].u[0]);  // 00089671 movss [esp+0x24C], xmm0
            c.ecx = R32(c.esp + 0x24Cu);  // 0008967A mov ecx, [esp+0x24C]
            goto loc_0008995E;  // 00089681 jmp 0x0008995E
        }
        c.eax = R32(c.esp + 0x48u);  // 00089686 mov eax, [esp+0x48]
        LoadSS(c, 1, R32(c.eax + 0x14u));  // 0008968A movss xmm1, dword ptr [eax+0x14]
        LoadSS(c, 2, R32(c.eax + 0x18u));  // 0008968F movss xmm2, dword ptr [eax+0x18]
        LoadSS(c, 5, R32(c.esp + 0x30u));  // 00089694 movss xmm5, dword ptr [esp+0x30]
        LoadSS(c, 6, R32(c.esp + 0x34u));  // 0008969A movss xmm6, dword ptr [esp+0x34]
        LoadSS(c, 3, R32(c.eax + 0x10u));  // 000896A0 movss xmm3, dword ptr [eax+0x10]
        c.xmm[0] = c.xmm[2];  // 000896A5 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000896A8 mulss xmm0, xmm5
        c.xmm[4] = c.xmm[1];  // 000896AC movaps xmm4, xmm1
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 000896AF mulss xmm4, xmm6
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 000896B3 subss xmm0, xmm4
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 000896B7 movss [esp+0xB4], xmm0
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 000896C0 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[4] = c.xmm[3];  // 000896C6 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 000896C9 mulss xmm4, xmm6
        c.xmm[7] = c.xmm[0];  // 000896CD movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000896D0 mulss xmm7, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 000896D4 subss xmm4, xmm7
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 000896D8 mulss xmm2, xmm6
        LoadSS(c, 6, R32(c.eax + 0x8u));  // 000896DC movss xmm6, dword ptr [eax+0x08]
        W32(c.esp + 0xB8u, c.xmm[4].u[0]);  // 000896E1 movss [esp+0xB8], xmm4
        c.xmm[4] = c.xmm[0];  // 000896EA movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000896ED mulss xmm4, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000896F1 mulss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000896F5 addss xmm0, xmm2
        LoadSS(c, 2, R32(c.eax));  // 000896F9 movss xmm2, dword ptr [eax]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000896FD mulss xmm1, xmm5
        c.xmm[7] = c.xmm[3];  // 00089701 movaps xmm7, xmm3
        LoadSS(c, 3, R32(c.eax + 0x4u));  // 00089704 movss xmm3, dword ptr [eax+0x04]
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00089709 mulss xmm7, xmm5
        LoadSS(c, 5, R32(c.eax + 0x24u));  // 0008970D movss xmm5, dword ptr [eax+0x24]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 00089712 subss xmm4, xmm7
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00089716 addss xmm0, xmm1
        c.xmm[7] = c.xmm[0];  // 0008971A movaps xmm7, xmm0
        c.xmm[0] = X86Xmm{};  // 0008971D xorps xmm0, xmm0
        fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0xBCu, c.xmm[4].u[0]);  // 00089723 movss [esp+0xBC], xmm4
        LoadSS(c, 4, R32(c.eax + 0x20u));  // 0008972C movss xmm4, dword ptr [eax+0x20]
        c.xmm[1] = c.xmm[0];  // 00089731 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00089734 subss xmm1, xmm2
        c.xmm[2] = c.xmm[0];  // 00089738 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0008973B subss xmm2, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008973F addss xmm2, xmm5
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00089743 addss xmm1, xmm4
        LoadSS(c, 4, R32(c.eax + 0x28u));  // 00089747 movss xmm4, dword ptr [eax+0x28]
        W32(c.esp + 0x374u, c.xmm[2].u[0]);  // 0008974C movss [esp+0x374], xmm2
        c.xmm[2] = c.xmm[5];  // 00089755 movaps xmm2, xmm5
        LoadSS(c, 5, R32(c.eax));  // 00089758 movss xmm5, dword ptr [eax]
        W32(c.esp + 0x338u, c.xmm[2].u[0]);  // 0008975C movss [esp+0x338], xmm2
        c.xmm[2] = c.xmm[4];  // 00089765 movaps xmm2, xmm4
        c.xmm[3] = c.xmm[0];  // 00089768 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 0008976B subss xmm3, xmm6
        LoadSS(c, 6, R32(c.eax + 0x4u));  // 0008976F movss xmm6, dword ptr [eax+0x04]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00089774 addss xmm3, xmm4
        c.xmm[4] = c.xmm[0];  // 00089778 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 0008977B subss xmm4, xmm5
        W32(c.esp + 0x33Cu, c.xmm[2].u[0]);  // 0008977F movss [esp+0x33C], xmm2
        LoadSS(c, 2, R32(c.eax + 0x8u));  // 00089788 movss xmm2, dword ptr [eax+0x08]
        c.xmm[5] = c.xmm[0];  // 0008978D movaps xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 00089790 subss xmm5, xmm6
        c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x338u);  // 00089794 subss xmm5, [esp+0x338]
        c.xmm[6] = c.xmm[0];  // 0008979D movaps xmm6, xmm0
        W32(c.esp + 0x378u, c.xmm[3].u[0]);  // 000897A0 movss [esp+0x378], xmm3
        LoadSS(c, 3, R32(c.eax + 0x20u));  // 000897A9 movss xmm3, dword ptr [eax+0x20]
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 000897AE subss xmm6, xmm2
        c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.esp + 0x33Cu);  // 000897B2 subss xmm6, [esp+0x33C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 000897BB subss xmm4, xmm3
        W32(c.esp + 0x5B4u, c.xmm[6].u[0]);  // 000897BF movss [esp+0x5B4], xmm6
        if (fa >= fb) {  // 000897C8 jb 0x00089858
            LoadSS(c, 0, R32(0x83EB20u));  // 000897CE movss xmm0, dword ptr [0x0083EB20]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 000897D6 mulss xmm1, xmm7
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 000897DA subss xmm0, xmm7
            c.xmm[4] = c.xmm[1];  // 000897DE movaps xmm4, xmm1
            c.xmm[1] = c.xmm[7];  // 000897E1 movaps xmm1, xmm7
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x374u));  // 000897E4 mulss xmm1, [esp+0x374]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x378u));  // 000897ED mulss xmm7, [esp+0x378]
            c.xmm[2] = c.xmm[0];  // 000897F6 movaps xmm2, xmm0
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0xB4u));  // 000897F9 mulss xmm2, [esp+0xB4]
            c.xmm[3] = c.xmm[0];  // 00089802 movaps xmm3, xmm0
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0xB8u));  // 00089805 mulss xmm3, [esp+0xB8]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xBCu));  // 0008980E mulss xmm0, [esp+0xBC]
            c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00089817 addss xmm4, xmm2
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0008981B addss xmm1, xmm3
            c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008981F addss xmm7, xmm0
            W32(c.esp + 0x13Cu, c.xmm[4].u[0]);  // 00089823 movss [esp+0x13C], xmm4
            c.edx = R32(c.esp + 0x13Cu);  // 0008982C mov edx, [esp+0x13C]
            W32(c.esp + 0x140u, c.xmm[1].u[0]);  // 00089833 movss [esp+0x140], xmm1
            c.eax = R32(c.esp + 0x140u);  // 0008983C mov eax, [esp+0x140]
            W32(c.esp + 0x144u, c.xmm[7].u[0]);  // 00089843 movss [esp+0x144], xmm7
            c.ecx = R32(c.esp + 0x144u);  // 0008984C mov ecx, [esp+0x144]
            goto loc_0008995E;  // 00089853 jmp 0x0008995E
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 00089858 subss xmm0, xmm7
        c.xmm[1] = c.xmm[7];  // 0008985C movaps xmm1, xmm7
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB20u));  // 0008985F addss xmm1, [0x0083EB20]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00089867 mulss xmm4, xmm0
        c.xmm[2] = c.xmm[0];  // 0008986B movaps xmm2, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x5B4u));  // 0008986E mulss xmm0, [esp+0x5B4]
        c.xmm[3] = c.xmm[1];  // 00089877 movaps xmm3, xmm1
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0xB4u));  // 0008987A mulss xmm3, [esp+0xB4]
        c.xmm[6] = c.xmm[1];  // 00089883 movaps xmm6, xmm1
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0xB8u));  // 00089886 mulss xmm6, [esp+0xB8]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xBCu));  // 0008988F mulss xmm1, [esp+0xBC]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00089898 mulss xmm2, xmm5
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0008989C addss xmm4, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 000898A0 addss xmm2, xmm6
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000898A4 addss xmm0, xmm1
        W32(c.esp + 0x208u, c.xmm[4].u[0]);  // 000898A8 movss [esp+0x208], xmm4
        c.edx = R32(c.esp + 0x208u);  // 000898B1 mov edx, [esp+0x208]
        W32(c.esp + 0x20Cu, c.xmm[2].u[0]);  // 000898B8 movss [esp+0x20C], xmm2
        c.eax = R32(c.esp + 0x20Cu);  // 000898C1 mov eax, [esp+0x20C]
        W32(c.esp + 0x210u, c.xmm[0].u[0]);  // 000898C8 movss [esp+0x210], xmm0
        c.ecx = R32(c.esp + 0x210u);  // 000898D1 mov ecx, [esp+0x210]
        goto loc_0008995E;  // 000898D8 jmp 0x0008995E
    }
    LoadSS(c, 2, R32(c.edi + 0x14u));  // 000898DD movss xmm2, dword ptr [edi+0x14]
    LoadSS(c, 3, R32(c.edi + 0x18u));  // 000898E2 movss xmm3, dword ptr [edi+0x18]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 000898E7 movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 000898ED movss xmm4, dword ptr [esp+0x30]
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 000898F3 movss xmm0, dword ptr [edi+0x10]
    c.xmm[5] = c.xmm[3];  // 000898F8 movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 000898FB mulss xmm5, xmm4
    c.xmm[6] = c.xmm[2];  // 000898FF movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 00089902 mulss xmm6, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 00089906 subss xmm5, xmm6
    W32(c.esp + 0x158u, c.xmm[5].u[0]);  // 0008990A movss [esp+0x158], xmm5
    c.edx = R32(c.esp + 0x158u);  // 00089913 mov edx, [esp+0x158]
    c.xmm[5] = c.xmm[0];  // 0008991A movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008991D mulss xmm5, xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00089921 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[6] = c.xmm[1];  // 00089927 movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0008992A mulss xmm6, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008992E mulss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00089932 mulss xmm0, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 00089936 subss xmm5, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0008993A subss xmm1, xmm0
    W32(c.esp + 0x15Cu, c.xmm[5].u[0]);  // 0008993E movss [esp+0x15C], xmm5
    c.eax = R32(c.esp + 0x15Cu);  // 00089947 mov eax, [esp+0x15C]
    W32(c.esp + 0x160u, c.xmm[1].u[0]);  // 0008994E movss [esp+0x160], xmm1
    c.ecx = R32(c.esp + 0x160u);  // 00089957 mov ecx, [esp+0x160]
loc_0008995E:
    W32(c.esp + 0x20u, c.edx);  // 0008995E mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 00089962 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 00089966 mov [esp+0x28], ecx
loc_0008996A:
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0008996A fld [esp+0x3C]
    c.edx = uint32_t(R8(c.esp + 0x18u));  // 0008996E movzx edx, byte ptr [esp+0x18]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 00089973 fcos
    c.eax = R32(c.ebp + 0xCu);  // 00089975 mov eax, [ebp+0x0C]
    c.edx = c.edx << 6u;  // 00089978 shl edx, 0x06
    c.edi = c.edx + c.eax * 1;  // 0008997B lea edi, [edx+eax*1]
    Push(c, c.edi);  // 0008997E push edi
    Push(c, c.esi);  // 0008997F push esi
    c.esp = c.esp - 0x8u;  // 00089980 sub esp, 0x08
    c.ecx = c.esp + 0x30u;  // 00089983 lea ecx, [esp+0x30]
    c.edx = c.esp + 0x3Cu;  // 00089987 lea edx, [esp+0x3C]
    c.eax = c.esp + 0x368u;  // 0008998B lea eax, [esp+0x368]
    FstpF(c, c.esp + 0x4u);  // 00089992 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00089996 fld [esp+0x4C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0008999A fsin
    FstpF(c, c.esp);  // 0008999C fstp [esp]
    Push(c, c.ecx);  // 0008999F push ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 000899A0 mov ecx, [esp+0x6C]
    Push(c, c.edx);  // 000899A4 push edx
    c.edx = R32(c.esp + 0x74u);  // 000899A5 mov edx, [esp+0x74]
    Push(c, c.eax);  // 000899A9 push eax
    c.eax = R32(c.esp + 0x70u);  // 000899AA mov eax, [esp+0x70]
    Push(c, c.ecx);  // 000899AE push ecx
    c.ecx = R32(c.esp + 0x70u);  // 000899AF mov ecx, [esp+0x70]
    Push(c, c.edx);  // 000899B3 push edx
    c.edx = R32(c.esp + 0x70u);  // 000899B4 mov edx, [esp+0x70]
    Push(c, c.eax);  // 000899B8 push eax
    Push(c, c.ecx);  // 000899B9 push ecx
    Push(c, c.edx);  // 000899BA push edx
    CallAt(c, 0x00093250, 0x000899C0);  // 000899BB call 0x00093250
    c.xmm[0] = X86Xmm{};  // 000899C0 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000899C3 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 000899C6 subss xmm1, [esi]
    W32(c.esp + 0x14Cu, c.xmm[1].u[0]);  // 000899CA movss [esp+0x14C], xmm1
    c.ecx = R32(c.esp + 0x14Cu);  // 000899D3 mov ecx, [esp+0x14C]
    c.xmm[1] = c.xmm[0];  // 000899DA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 000899DD subss xmm1, [esi+0x04]
    W32(c.esp + 0x150u, c.xmm[1].u[0]);  // 000899E2 movss [esp+0x150], xmm1
    c.edx = R32(c.esp + 0x150u);  // 000899EB mov edx, [esp+0x150]
    c.xmm[1] = c.xmm[0];  // 000899F2 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x8u);  // 000899F5 subss xmm1, [esi+0x08]
    W32(c.esp + 0x154u, c.xmm[1].u[0]);  // 000899FA movss [esp+0x154], xmm1
    c.xmm[1] = c.xmm[0];  // 00089A03 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0xCu);  // 00089A06 subss xmm1, [esi+0x0C]
    W32(c.esp + 0x158u, c.xmm[1].u[0]);  // 00089A0B movss [esp+0x158], xmm1
    c.eax = c.esi;  // 00089A14 mov eax, esi
    W32(c.eax, c.ecx);  // 00089A16 mov [eax], ecx
    c.ecx = R32(c.esp + 0x154u);  // 00089A18 mov ecx, [esp+0x154]
    W32(c.eax + 0x4u, c.edx);  // 00089A1F mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x158u);  // 00089A22 mov edx, [esp+0x158]
    W32(c.eax + 0x8u, c.ecx);  // 00089A29 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 00089A2C mov [eax+0x0C], edx
    c.ecx = c.esi + 0x10u;  // 00089A2F lea ecx, [esi+0x10]
    c.eax = c.ecx;  // 00089A32 mov eax, ecx
    c.edx = R32(c.eax);  // 00089A34 mov edx, [eax]
    W32(c.esp + 0xA0u, c.edx);  // 00089A36 mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0x4u);  // 00089A3D mov edx, [eax+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 00089A40 mov [esp+0xA4], edx
    c.edx = R32(c.eax + 0x8u);  // 00089A47 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00089A4A mov eax, [eax+0x0C]
    W32(c.esp + 0xACu, c.eax);  // 00089A4D mov [esp+0xAC], eax
    c.eax = c.esi + 0x20u;  // 00089A54 lea eax, [esi+0x20]
    c.xmm[1] = c.xmm[0];  // 00089A57 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);  // 00089A5A subss xmm1, [eax]
    W32(c.esp + 0x15Cu, c.xmm[1].u[0]);  // 00089A5E movss [esp+0x15C], xmm1
    c.xmm[1] = c.xmm[0];  // 00089A67 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 00089A6A subss xmm1, [eax+0x04]
    W32(c.esp + 0x160u, c.xmm[1].u[0]);  // 00089A6F movss [esp+0x160], xmm1
    W32(c.esp + 0xA8u, c.edx);  // 00089A78 mov [esp+0xA8], edx
    c.edx = R32(c.esp + 0x15Cu);  // 00089A7F mov edx, [esp+0x15C]
    c.xmm[1] = c.xmm[0];  // 00089A86 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);  // 00089A89 subss xmm1, [eax+0x08]
    W32(c.esp + 0x164u, c.xmm[1].u[0]);  // 00089A8E movss [esp+0x164], xmm1
    c.xmm[1] = c.xmm[0];  // 00089A97 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0xCu);  // 00089A9A subss xmm1, [eax+0x0C]
    W32(c.ecx, c.edx);  // 00089A9F mov [ecx], edx
    c.edx = R32(c.esp + 0x160u);  // 00089AA1 mov edx, [esp+0x160]
    W32(c.ecx + 0x4u, c.edx);  // 00089AA8 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x164u);  // 00089AAB mov edx, [esp+0x164]
    c.esp = c.esp + 0x30u;  // 00089AB2 add esp, 0x30
    W32(c.esp + 0x138u, c.xmm[1].u[0]);  // 00089AB5 movss [esp+0x138], xmm1
    W32(c.ecx + 0x8u, c.edx);  // 00089ABE mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x138u);  // 00089AC1 mov edx, [esp+0x138]
    W32(c.ecx + 0xCu, c.edx);  // 00089AC8 mov [ecx+0x0C], edx
    c.xmm[1] = c.xmm[0];  // 00089ACB movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x70u);  // 00089ACE subss xmm1, [esp+0x70]
    W32(c.esp + 0x148u, c.xmm[1].u[0]);  // 00089AD4 movss [esp+0x148], xmm1
    c.ecx = R32(c.esp + 0x148u);  // 00089ADD mov ecx, [esp+0x148]
    W32(c.eax, c.ecx);  // 00089AE4 mov [eax], ecx
    c.xmm[1] = c.xmm[0];  // 00089AE6 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x74u);  // 00089AE9 subss xmm1, [esp+0x74]
    W32(c.esp + 0x14Cu, c.xmm[1].u[0]);  // 00089AEF movss [esp+0x14C], xmm1
    c.edx = R32(c.esp + 0x14Cu);  // 00089AF8 mov edx, [esp+0x14C]
    W32(c.eax + 0x4u, c.edx);  // 00089AFF mov [eax+0x04], edx
    c.xmm[1] = c.xmm[0];  // 00089B02 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x78u);  // 00089B05 subss xmm1, [esp+0x78]
    W32(c.esp + 0x150u, c.xmm[1].u[0]);  // 00089B0B movss [esp+0x150], xmm1
    c.ecx = R32(c.esp + 0x150u);  // 00089B14 mov ecx, [esp+0x150]
    W32(c.eax + 0x8u, c.ecx);  // 00089B1B mov [eax+0x08], ecx
    c.xmm[1] = c.xmm[0];  // 00089B1E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x7Cu);  // 00089B21 subss xmm1, [esp+0x7C]
    W32(c.esp + 0x154u, c.xmm[1].u[0]);  // 00089B27 movss [esp+0x154], xmm1
    c.edx = R32(c.esp + 0x154u);  // 00089B30 mov edx, [esp+0x154]
    W32(c.eax + 0xCu, c.edx);  // 00089B37 mov [eax+0x0C], edx
    c.xmm[1] = c.xmm[0];  // 00089B3A movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 00089B3D subss xmm1, [edi]
    W32(c.esp + 0x164u, c.xmm[1].u[0]);  // 00089B41 movss [esp+0x164], xmm1
    c.ecx = R32(c.esp + 0x164u);  // 00089B4A mov ecx, [esp+0x164]
    c.xmm[1] = c.xmm[0];  // 00089B51 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 00089B54 subss xmm1, [edi+0x04]
    W32(c.esp + 0x168u, c.xmm[1].u[0]);  // 00089B59 movss [esp+0x168], xmm1
    c.edx = R32(c.esp + 0x168u);  // 00089B62 mov edx, [esp+0x168]
    c.xmm[1] = c.xmm[0];  // 00089B69 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x8u);  // 00089B6C subss xmm1, [edi+0x08]
    W32(c.esp + 0x16Cu, c.xmm[1].u[0]);  // 00089B71 movss [esp+0x16C], xmm1
    c.xmm[1] = c.xmm[0];  // 00089B7A movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0xCu);  // 00089B7D subss xmm1, [edi+0x0C]
    W32(c.esp + 0x170u, c.xmm[1].u[0]);  // 00089B82 movss [esp+0x170], xmm1
    c.eax = c.edi;  // 00089B8B mov eax, edi
    W32(c.eax, c.ecx);  // 00089B8D mov [eax], ecx
    c.ecx = R32(c.esp + 0x16Cu);  // 00089B8F mov ecx, [esp+0x16C]
    W32(c.eax + 0x4u, c.edx);  // 00089B96 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x170u);  // 00089B99 mov edx, [esp+0x170]
    W32(c.eax + 0x8u, c.ecx);  // 00089BA0 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 00089BA3 mov [eax+0x0C], edx
    c.ecx = c.edi + 0x10u;  // 00089BA6 lea ecx, [edi+0x10]
    c.eax = c.ecx;  // 00089BA9 mov eax, ecx
    c.edx = R32(c.eax);  // 00089BAB mov edx, [eax]
    W32(c.esp + 0x70u, c.edx);  // 00089BAD mov [esp+0x70], edx
    c.edx = R32(c.eax + 0x4u);  // 00089BB1 mov edx, [eax+0x04]
    W32(c.esp + 0x74u, c.edx);  // 00089BB4 mov [esp+0x74], edx
    c.edx = R32(c.eax + 0x8u);  // 00089BB8 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00089BBB mov eax, [eax+0x0C]
    W32(c.esp + 0x7Cu, c.eax);  // 00089BBE mov [esp+0x7C], eax
    c.eax = c.edi + 0x20u;  // 00089BC2 lea eax, [edi+0x20]
    c.xmm[1] = c.xmm[0];  // 00089BC5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);  // 00089BC8 subss xmm1, [eax]
    W32(c.esp + 0x180u, c.xmm[1].u[0]);  // 00089BCC movss [esp+0x180], xmm1
    c.xmm[1] = c.xmm[0];  // 00089BD5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 00089BD8 subss xmm1, [eax+0x04]
    W32(c.esp + 0x184u, c.xmm[1].u[0]);  // 00089BDD movss [esp+0x184], xmm1
    W32(c.esp + 0x78u, c.edx);  // 00089BE6 mov [esp+0x78], edx
    c.edx = R32(c.esp + 0x180u);  // 00089BEA mov edx, [esp+0x180]
    c.xmm[1] = c.xmm[0];  // 00089BF1 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);  // 00089BF4 subss xmm1, [eax+0x08]
    W32(c.esp + 0x188u, c.xmm[1].u[0]);  // 00089BF9 movss [esp+0x188], xmm1
    c.xmm[1] = c.xmm[0];  // 00089C02 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0xCu);  // 00089C05 subss xmm1, [eax+0x0C]
    W32(c.ecx, c.edx);  // 00089C0A mov [ecx], edx
    c.edx = R32(c.esp + 0x184u);  // 00089C0C mov edx, [esp+0x184]
    W32(c.esp + 0x18Cu, c.xmm[1].u[0]);  // 00089C13 movss [esp+0x18C], xmm1
    W32(c.ecx + 0x4u, c.edx);  // 00089C1C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x188u);  // 00089C1F mov edx, [esp+0x188]
    c.xmm[1] = c.xmm[0];  // 00089C26 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x70u);  // 00089C29 subss xmm1, [esp+0x70]
    W32(c.ecx + 0x8u, c.edx);  // 00089C2F mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x18Cu);  // 00089C32 mov edx, [esp+0x18C]
    W32(c.esp + 0x19Cu, c.xmm[1].u[0]);  // 00089C39 movss [esp+0x19C], xmm1
    c.xmm[1] = c.xmm[0];  // 00089C42 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x74u);  // 00089C45 subss xmm1, [esp+0x74]
    W32(c.ecx + 0xCu, c.edx);  // 00089C4B mov [ecx+0x0C], edx
    W32(c.esp + 0x1A0u, c.xmm[1].u[0]);  // 00089C4E movss [esp+0x1A0], xmm1
    c.ecx = R32(c.esp + 0x19Cu);  // 00089C57 mov ecx, [esp+0x19C]
    c.edx = R32(c.esp + 0x1A0u);  // 00089C5E mov edx, [esp+0x1A0]
    c.xmm[1] = c.xmm[0];  // 00089C65 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x78u);  // 00089C68 subss xmm1, [esp+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x7Cu);  // 00089C6E subss xmm0, [esp+0x7C]
    W32(c.eax, c.ecx);  // 00089C74 mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 00089C76 mov [eax+0x04], edx
    W32(c.esp + 0x1A4u, c.xmm[1].u[0]);  // 00089C79 movss [esp+0x1A4], xmm1
    c.ecx = R32(c.esp + 0x1A4u);  // 00089C82 mov ecx, [esp+0x1A4]
    W32(c.esp + 0x1A8u, c.xmm[0].u[0]);  // 00089C89 movss [esp+0x1A8], xmm0
    c.edx = R32(c.esp + 0x1A8u);  // 00089C92 mov edx, [esp+0x1A8]
    W32(c.eax + 0x8u, c.ecx);  // 00089C99 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 00089C9C mov [eax+0x0C], edx
    c.edx = R32(c.ebp + 0xCu);  // 00089C9F mov edx, [ebp+0x0C]
    goto loc_0008AF0D;  // 00089CA2 jmp 0x0008AF0D
loc_00089CA7:
    c.eax = uint32_t(R8(c.esp + 0x19u));  // 00089CA7 movzx eax, byte ptr [esp+0x19]
    W32(c.esp + 0x3DCu, c.xmm[0].u[0]);  // 00089CAC movss [esp+0x3DC], xmm0
    c.xmm[0] = c.xmm[1];  // 00089CB5 movaps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[1]);  // 00089CB8 addps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00089CBB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 00089CBE shufps xmm2, xmm0, 0xFF
    c.xmm[3] = c.xmm[2];  // 00089CC2 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00089CC5 movaps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 00089CC8 mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 00089CCB movaps xmm3, [0x007C2FE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 00089CD2 xorps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 00089CD5 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 00089CD8 shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 00089CDC subps xmm4, xmm5
    c.xmm[7] = c.xmm[0];  // 00089CDF movaps xmm7, xmm0
    c.eax = c.eax << 6u;  // 00089CE2 shl eax, 0x06
    MulPs(c.xmm[7], c.xmm[6]);  // 00089CE5 mulps xmm7, xmm6
    c.edi = c.eax + c.edx * 1;  // 00089CE8 lea edi, [eax+edx*1]
    c.xmm[5] = c.xmm[4];  // 00089CEB movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 00089CEE shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 00089CF2 shufps xmm5, xmm2, 0x58
    AddPs(c.xmm[5], c.xmm[7]);  // 00089CF6 addps xmm5, xmm7
    M128(c.esp + 0x2B0u) = c.xmm[5];  // 00089CF9 movaps [esp+0x2B0], xmm5
    c.xmm[5] = c.xmm[2];  // 00089D01 movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 00089D04 shufps xmm5, xmm4, 0x02
    c.xmm[7] = c.xmm[0];  // 00089D08 movaps xmm7, xmm0
    c.xmm[6] = c.xmm[5];  // 00089D0B movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 00089D0E shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 00089D12 shufps xmm3, xmm2, 0x01
    c.ecx = c.edi + 0x30u;  // 00089D16 lea ecx, [edi+0x30]
    c.eax = R32(c.ecx);  // 00089D19 mov eax, [ecx]
    W32(c.esp + 0xF0u, c.eax);  // 00089D1B mov [esp+0xF0], eax
    c.eax = R32(c.ecx + 0x4u);  // 00089D22 mov eax, [ecx+0x04]
    c.xmm[2] = c.xmm[1];  // 00089D25 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 00089D28 shufps xmm2, xmm1, 0xAA
    MulPs(c.xmm[0], c.xmm[2]);  // 00089D2C mulps xmm0, xmm2
    W32(c.esp + 0xF4u, c.eax);  // 00089D2F mov [esp+0xF4], eax
    c.eax = R32(c.ecx + 0x8u);  // 00089D36 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00089D39 mov ecx, [ecx+0x0C]
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 00089D3C shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[0]);  // 00089D40 addps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x2B0u);  // 00089D43 movaps xmm0, [esp+0x2B0]
    c.xmm[2] = c.xmm[0];  // 00089D4B movaps xmm2, xmm0
    c.xmm[5] = c.xmm[1];  // 00089D4E movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 00089D51 shufps xmm5, xmm1, 0x55
    c.xmm[1] = M128(0x7C3060u);  // 00089D55 movaps xmm1, [0x007C3060]
    W32(c.esp + 0xF8u, c.eax);  // 00089D5C mov [esp+0xF8], eax
    W32(c.esp + 0xFCu, c.ecx);  // 00089D63 mov [esp+0xFC], ecx
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 00089D6A shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 00089D6E shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x2B0u) = c.xmm[0];  // 00089D72 movaps [esp+0x2B0], xmm0
    c.eax = R32(c.esp + 0x2B0u);  // 00089D7A mov eax, [esp+0x2B0]
    c.ecx = R32(c.esp + 0x2B4u);  // 00089D81 mov ecx, [esp+0x2B4]
    W32(c.esp + 0x3A0u, c.eax);  // 00089D88 mov [esp+0x3A0], eax
    c.eax = R32(c.esp + 0x2B8u);  // 00089D8F mov eax, [esp+0x2B8]
    MulPs(c.xmm[7], c.xmm[5]);  // 00089D96 mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 00089D99 addps xmm6, xmm7
    c.xmm[0] = c.xmm[6];  // 00089D9C movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00089D9F shufps xmm0, xmm1, 0x0A
    W32(c.esp + 0x3A4u, c.ecx);  // 00089DA3 mov [esp+0x3A4], ecx
    c.ecx = R32(c.esp + 0x2BCu);  // 00089DAA mov ecx, [esp+0x2BC]
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 00089DB1 shufps xmm6, xmm0, 0x84
    M128(c.esp + 0x450u) = c.xmm[6];  // 00089DB5 movaps [esp+0x450], xmm6
    W32(c.esp + 0x3A8u, c.eax);  // 00089DBD mov [esp+0x3A8], eax
    c.eax = R32(c.esp + 0x450u);  // 00089DC4 mov eax, [esp+0x450]
    W32(c.esp + 0x3ACu, c.ecx);  // 00089DCB mov [esp+0x3AC], ecx
    c.ecx = R32(c.esp + 0x454u);  // 00089DD2 mov ecx, [esp+0x454]
    c.xmm[0] = c.xmm[3];  // 00089DD9 movaps xmm0, xmm3
    W32(c.esp + 0x3B0u, c.eax);  // 00089DDC mov [esp+0x3B0], eax
    c.eax = R32(c.esp + 0x458u);  // 00089DE3 mov eax, [esp+0x458]
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 00089DEA shufps xmm0, xmm1, 0x0A
    W32(c.esp + 0x3B4u, c.ecx);  // 00089DEE mov [esp+0x3B4], ecx
    c.ecx = R32(c.esp + 0x45Cu);  // 00089DF5 mov ecx, [esp+0x45C]
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 00089DFC shufps xmm3, xmm0, 0x84
    M128(c.esp + 0x470u) = c.xmm[3];  // 00089E00 movaps [esp+0x470], xmm3
    W32(c.esp + 0x3B8u, c.eax);  // 00089E08 mov [esp+0x3B8], eax
    c.eax = R32(c.esp + 0x470u);  // 00089E0F mov eax, [esp+0x470]
    W32(c.esp + 0x3BCu, c.ecx);  // 00089E16 mov [esp+0x3BC], ecx
    c.ecx = R32(c.esp + 0x474u);  // 00089E1D mov ecx, [esp+0x474]
    W32(c.esp + 0x38u, c.edi);  // 00089E24 mov [esp+0x38], edi
    W32(c.esp + 0x3C0u, c.eax);  // 00089E28 mov [esp+0x3C0], eax
    c.eax = R32(c.esp + 0x478u);  // 00089E2F mov eax, [esp+0x478]
    LoadSS(c, 0, R32(c.esp + 0x570u));  // 00089E36 movss xmm0, dword ptr [esp+0x570]
    W32(c.esp + 0x3C4u, c.ecx);  // 00089E3F mov [esp+0x3C4], ecx
    c.ecx = R32(c.esp + 0x47Cu);  // 00089E46 mov ecx, [esp+0x47C]
    W32(c.esp + 0x3CCu, c.ecx);  // 00089E4D mov [esp+0x3CC], ecx
    c.ecx = uint32_t(R8(c.esp + 0x1Au));  // 00089E54 movzx ecx, byte ptr [esp+0x1A]
    W32(c.esp + 0x3D0u, c.xmm[0].u[0]);  // 00089E59 movss [esp+0x3D0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x574u));  // 00089E62 movss xmm0, dword ptr [esp+0x574]
    W32(c.esp + 0x3D4u, c.xmm[0].u[0]);  // 00089E6B movss [esp+0x3D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x578u));  // 00089E74 movss xmm0, dword ptr [esp+0x578]
    W32(c.esp + 0x3C8u, c.eax);  // 00089E7D mov [esp+0x3C8], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x582u)))));  // 00089E84 movsx eax, word ptr [esp+0x582]
    c.ecx = c.ecx << 6u;  // 00089E8C shl ecx, 0x06
    c.esi = c.ecx + c.edx * 1;  // 00089E8F lea esi, [ecx+edx*1]
    W32(c.esp + 0x3D8u, c.xmm[0].u[0]);  // 00089E92 movss [esp+0x3D8], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00089E9B cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB24u);  // 00089E9F subss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDACu));  // 00089EA7 mulss xmm0, [0x0083EDAC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C3264u));  // 00089EAF mulss xmm0, [0x007C3264]
    c.edx = c.esp + 0x58u;  // 00089EB7 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00089EBB push edx
    c.eax = c.esp + 0x60u;  // 00089EBC lea eax, [esp+0x60]
    Push(c, c.eax);  // 00089EC0 push eax
    c.ecx = c.esp + 0x5Cu;  // 00089EC1 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00089EC5 push ecx
    c.edx = c.esp + 0x5Cu;  // 00089EC6 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00089ECA push edx
    c.edx = R32(c.esp + 0xB4u);  // 00089ECB mov edx, [esp+0xB4]
    c.eax = c.esp + 0x3Cu;  // 00089ED2 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00089ED6 push eax
    c.eax = R32(c.esp + 0xC4u);  // 00089ED7 mov eax, [esp+0xC4]
    c.ecx = c.esp + 0x36Cu;  // 00089EDE lea ecx, [esp+0x36C]
    Push(c, c.ecx);  // 00089EE5 push ecx
    c.ecx = R32(c.esp + 0x58u);  // 00089EE6 mov ecx, [esp+0x58]
    Push(c, c.edx);  // 00089EEA push edx
    c.edx = R32(c.esp + 0x38u);  // 00089EEB mov edx, [esp+0x38]
    Push(c, c.eax);  // 00089EEF push eax
    Push(c, c.ecx);  // 00089EF0 push ecx
    Push(c, c.edx);  // 00089EF1 push edx
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00089EF2 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 00089EF8 movss xmm0, dword ptr [esp+0x118]
    c.eax = c.esp + 0x598u;  // 00089F01 lea eax, [esp+0x598]
    Push(c, c.eax);  // 00089F08 push eax
    W32(c.esp + 0x3B4u, c.xmm[0].u[0]);  // 00089F09 movss [esp+0x3B4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 00089F12 movss xmm0, dword ptr [esp+0x120]
    c.ecx = c.esp + 0x3B4u;  // 00089F1B lea ecx, [esp+0x3B4]
    Push(c, c.ecx);  // 00089F22 push ecx
    W32(c.esp + 0x3BCu, c.xmm[0].u[0]);  // 00089F23 movss [esp+0x3BC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 00089F2C movss xmm0, dword ptr [esp+0x128]
    Push(c, c.esi);  // 00089F35 push esi
    W32(c.esp + 0x3C4u, c.xmm[0].u[0]);  // 00089F36 movss [esp+0x3C4], xmm0
    W32(c.esp + 0x7Cu, c.esi);  // 00089F3F mov [esp+0x7C], esi
    CallAt(c, 0x000930B0, 0x00089F48);  // 00089F43 call 0x000930B0
    c.eax = uint32_t(R8(c.esp + 0x4Fu));  // 00089F48 movzx eax, byte ptr [esp+0x4F]
    c.esp = c.esp + 0x34u;  // 00089F4D add esp, 0x34
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00089F50 sub eax, 0x00
    if (ua != ub) {  // 00089F53 jz 0x0008A3EE
        c.eax = c.eax - 1u;  // 00089F59 dec eax
        if (c.eax != 0) {  // 00089F5A jz 0x0008A1B6
            c.eax = c.eax - 1u;  // 00089F60 dec eax
            if (c.eax != 0) goto loc_0008A484;  // 00089F61 jnz 0x0008A484
            c.xmm[0] = X86Xmm{};  // 00089F67 xorps xmm0, xmm0
            LoadSS(c, 1, R32(c.esi + 0x10u));  // 00089F6A movss xmm1, dword ptr [esi+0x10]
            LoadSS(c, 4, R32(c.esi + 0x14u));  // 00089F6F movss xmm4, dword ptr [esi+0x14]
            LoadSS(c, 5, R32(c.esi + 0x18u));  // 00089F74 movss xmm5, dword ptr [esi+0x18]
            LoadSS(c, 6, R32(c.esp + 0x30u));  // 00089F79 movss xmm6, dword ptr [esp+0x30]
            c.xmm[2] = c.xmm[0];  // 00089F7F movaps xmm2, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00089F82 subss xmm2, xmm1
            c.xmm[3] = c.xmm[0];  // 00089F86 movaps xmm3, xmm0
            c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 00089F89 subss xmm3, xmm4
            c.xmm[4] = c.xmm[3];  // 00089F8D movaps xmm4, xmm3
            c.xmm[1] = c.xmm[0];  // 00089F90 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00089F93 subss xmm1, xmm5
            LoadSS(c, 5, R32(c.esp + 0x34u));  // 00089F97 movss xmm5, dword ptr [esp+0x34]
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00089F9D mulss xmm4, xmm5
            c.xmm[7] = c.xmm[1];  // 00089FA1 movaps xmm7, xmm1
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 00089FA4 mulss xmm7, xmm6
            c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 00089FA8 subss xmm4, xmm7
            W32(c.esp + 0x8Cu, c.xmm[4].u[0]);  // 00089FAC movss [esp+0x8C], xmm4
            LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 00089FB5 movss xmm4, dword ptr [esp+0x2C]
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00089FBB mulss xmm4, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00089FBF mulss xmm1, xmm5
            c.xmm[7] = c.xmm[2];  // 00089FC3 movaps xmm7, xmm2
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00089FC6 mulss xmm7, xmm5
            LoadSS(c, 5, R32(c.esi + 0x24u));  // 00089FCA movss xmm5, dword ptr [esi+0x24]
            c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 00089FCF subss xmm4, xmm7
            LoadSS(c, 7, R32(c.esp + 0x2Cu));  // 00089FD3 movss xmm7, dword ptr [esp+0x2C]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 00089FD9 mulss xmm7, xmm3
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00089FDD mulss xmm3, xmm6
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00089FE1 addss xmm1, xmm3
            LoadSS(c, 3, R32(c.esi));  // 00089FE5 movss xmm3, dword ptr [esi]
            W32(c.esp + 0x90u, c.xmm[4].u[0]);  // 00089FE9 movss [esp+0x90], xmm4
            c.xmm[4] = c.xmm[2];  // 00089FF2 movaps xmm4, xmm2
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x2Cu));  // 00089FF5 mulss xmm2, [esp+0x2C]
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 00089FFB mulss xmm4, xmm6
            LoadSS(c, 6, R32(c.esi + 0x8u));  // 00089FFF movss xmm6, dword ptr [esi+0x08]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008A004 addss xmm1, xmm2
            c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0008A008 subss xmm4, xmm7
            c.xmm[7] = c.xmm[1];  // 0008A00C movaps xmm7, xmm1
            fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
            LoadSS(c, 1, R32(c.esi + 0x20u));  // 0008A012 movss xmm1, dword ptr [esi+0x20]
            W32(c.esp + 0x94u, c.xmm[4].u[0]);  // 0008A017 movss [esp+0x94], xmm4
            LoadSS(c, 4, R32(c.esi + 0x4u));  // 0008A020 movss xmm4, dword ptr [esi+0x04]
            c.xmm[2] = c.xmm[0];  // 0008A025 movaps xmm2, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0008A028 subss xmm2, xmm3
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0008A02C addss xmm2, xmm1
            LoadSS(c, 1, R32(c.esi + 0x28u));  // 0008A030 movss xmm1, dword ptr [esi+0x28]
            c.xmm[3] = c.xmm[0];  // 0008A035 movaps xmm3, xmm0
            c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0008A038 subss xmm3, xmm4
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0008A03C addss xmm3, xmm5
            W32(c.esp + 0x344u, c.xmm[3].u[0]);  // 0008A040 movss [esp+0x344], xmm3
            LoadSS(c, 3, R32(c.esi + 0x4u));  // 0008A049 movss xmm3, dword ptr [esi+0x04]
            c.xmm[4] = c.xmm[0];  // 0008A04E movaps xmm4, xmm0
            c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[6].f[0];  // 0008A051 subss xmm4, xmm6
            c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0008A055 addss xmm4, xmm1
            LoadSS(c, 1, R32(c.esi));  // 0008A059 movss xmm1, dword ptr [esi]
            c.xmm[5] = c.xmm[0];  // 0008A05D movaps xmm5, xmm0
            c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 0008A060 subss xmm5, xmm1
            c.xmm[6] = c.xmm[0];  // 0008A064 movaps xmm6, xmm0
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0008A067 subss xmm6, xmm3
            LoadSS(c, 3, R32(c.esi + 0x8u));  // 0008A06B movss xmm3, dword ptr [esi+0x08]
            c.xmm[1] = c.xmm[0];  // 0008A070 movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0008A073 subss xmm1, xmm3
            LoadSS(c, 3, R32(c.esi + 0x24u));  // 0008A077 movss xmm3, dword ptr [esi+0x24]
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0008A07C subss xmm6, xmm3
            LoadSS(c, 3, R32(c.esi + 0x28u));  // 0008A080 movss xmm3, dword ptr [esi+0x28]
            W32(c.esp + 0x348u, c.xmm[4].u[0]);  // 0008A085 movss [esp+0x348], xmm4
            LoadSS(c, 4, R32(c.esi + 0x20u));  // 0008A08E movss xmm4, dword ptr [esi+0x20]
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0008A093 subss xmm1, xmm3
            c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 0008A097 subss xmm5, xmm4
            W32(c.esp + 0x5CCu, c.xmm[1].u[0]);  // 0008A09B movss [esp+0x5CC], xmm1
            if (fa >= fb) {  // 0008A0A4 jb 0x0008A131
                LoadSS(c, 0, R32(0x83EB20u));  // 0008A0AA movss xmm0, dword ptr [0x0083EB20]
                c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 0008A0B2 subss xmm0, xmm7
                c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008A0B6 mulss xmm2, xmm7
                c.xmm[1] = c.xmm[7];  // 0008A0BA movaps xmm1, xmm7
                c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x344u));  // 0008A0BD mulss xmm1, [esp+0x344]
                c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x348u));  // 0008A0C6 mulss xmm7, [esp+0x348]
                c.xmm[3] = c.xmm[0];  // 0008A0CF movaps xmm3, xmm0
                c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x8Cu));  // 0008A0D2 mulss xmm3, [esp+0x8C]
                c.xmm[4] = c.xmm[0];  // 0008A0DB movaps xmm4, xmm0
                c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x90u));  // 0008A0DE mulss xmm4, [esp+0x90]
                c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x94u));  // 0008A0E7 mulss xmm0, [esp+0x94]
                c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008A0F0 addss xmm2, xmm3
                c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008A0F4 addss xmm1, xmm4
                c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008A0F8 addss xmm7, xmm0
                W32(c.esp + 0x1D0u, c.xmm[2].u[0]);  // 0008A0FC movss [esp+0x1D0], xmm2
                c.edx = R32(c.esp + 0x1D0u);  // 0008A105 mov edx, [esp+0x1D0]
                W32(c.esp + 0x1D4u, c.xmm[1].u[0]);  // 0008A10C movss [esp+0x1D4], xmm1
                c.eax = R32(c.esp + 0x1D4u);  // 0008A115 mov eax, [esp+0x1D4]
                W32(c.esp + 0x1D8u, c.xmm[7].u[0]);  // 0008A11C movss [esp+0x1D8], xmm7
                c.ecx = R32(c.esp + 0x1D8u);  // 0008A125 mov ecx, [esp+0x1D8]
                goto loc_0008A478;  // 0008A12C jmp 0x0008A478
            }
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 0008A131 subss xmm0, xmm7
            c.xmm[2] = c.xmm[7];  // 0008A135 movaps xmm2, xmm7
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB20u));  // 0008A138 addss xmm2, [0x0083EB20]
            c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0008A140 mulss xmm5, xmm0
            c.xmm[3] = c.xmm[0];  // 0008A144 movaps xmm3, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x5CCu));  // 0008A147 mulss xmm0, [esp+0x5CC]
            c.xmm[4] = c.xmm[2];  // 0008A150 movaps xmm4, xmm2
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x8Cu));  // 0008A153 mulss xmm4, [esp+0x8C]
            c.xmm[1] = c.xmm[2];  // 0008A15C movaps xmm1, xmm2
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x90u));  // 0008A15F mulss xmm1, [esp+0x90]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 0008A168 mulss xmm2, [esp+0x94]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008A171 mulss xmm3, xmm6
            c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0008A175 addss xmm5, xmm4
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0008A179 addss xmm3, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0008A17D addss xmm0, xmm2
            W32(c.esp + 0x174u, c.xmm[5].u[0]);  // 0008A181 movss [esp+0x174], xmm5
            c.edx = R32(c.esp + 0x174u);  // 0008A18A mov edx, [esp+0x174]
            W32(c.esp + 0x178u, c.xmm[3].u[0]);  // 0008A191 movss [esp+0x178], xmm3
            c.eax = R32(c.esp + 0x178u);  // 0008A19A mov eax, [esp+0x178]
            W32(c.esp + 0x17Cu, c.xmm[0].u[0]);  // 0008A1A1 movss [esp+0x17C], xmm0
            c.ecx = R32(c.esp + 0x17Cu);  // 0008A1AA mov ecx, [esp+0x17C]
            goto loc_0008A478;  // 0008A1B1 jmp 0x0008A478
        }
        LoadSS(c, 2, R32(c.esi + 0x14u));  // 0008A1B6 movss xmm2, dword ptr [esi+0x14]
        LoadSS(c, 0, R32(c.esi + 0x18u));  // 0008A1BB movss xmm0, dword ptr [esi+0x18]
        LoadSS(c, 4, R32(c.esp + 0x30u));  // 0008A1C0 movss xmm4, dword ptr [esp+0x30]
        LoadSS(c, 5, R32(c.esp + 0x34u));  // 0008A1C6 movss xmm5, dword ptr [esp+0x34]
        LoadSS(c, 1, R32(c.esi + 0x10u));  // 0008A1CC movss xmm1, dword ptr [esi+0x10]
        c.xmm[3] = c.xmm[0];  // 0008A1D1 movaps xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0008A1D4 mulss xmm3, xmm4
        c.xmm[6] = c.xmm[2];  // 0008A1D8 movaps xmm6, xmm2
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0008A1DB mulss xmm6, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 0008A1DF subss xmm3, xmm6
        LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 0008A1E3 movss xmm6, dword ptr [esp+0x2C]
        W32(c.esp + 0x98u, c.xmm[3].u[0]);  // 0008A1E9 movss [esp+0x98], xmm3
        c.xmm[7] = c.xmm[6];  // 0008A1F2 movaps xmm7, xmm6
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008A1F5 mulss xmm7, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0008A1F9 mulss xmm0, xmm5
        c.xmm[3] = c.xmm[1];  // 0008A1FD movaps xmm3, xmm1
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0008A200 mulss xmm3, xmm5
        LoadSS(c, 5, R32(c.esi + 0x24u));  // 0008A204 movss xmm5, dword ptr [esi+0x24]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0008A209 subss xmm3, xmm7
        W32(c.esp + 0x9Cu, c.xmm[3].u[0]);  // 0008A20D movss [esp+0x9C], xmm3
        c.xmm[3] = c.xmm[6];  // 0008A216 movaps xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0008A219 mulss xmm3, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0008A21D mulss xmm2, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0008A221 addss xmm0, xmm2
        c.xmm[7] = c.xmm[1];  // 0008A225 movaps xmm7, xmm1
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 0008A228 mulss xmm7, xmm4
        LoadSS(c, 4, R32(c.esi + 0x4u));  // 0008A22C movss xmm4, dword ptr [esi+0x04]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0008A231 subss xmm3, xmm7
        W32(c.esp + 0xA0u, c.xmm[3].u[0]);  // 0008A235 movss [esp+0xA0], xmm3
        LoadSS(c, 3, R32(c.esi));  // 0008A23E movss xmm3, dword ptr [esi]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008A242 mulss xmm1, xmm6
        LoadSS(c, 6, R32(c.esi + 0x8u));  // 0008A246 movss xmm6, dword ptr [esi+0x08]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0008A24B addss xmm0, xmm1
        c.xmm[1] = X86Xmm{};  // 0008A24F xorps xmm1, xmm1
        c.xmm[7] = c.xmm[0];  // 0008A252 movaps xmm7, xmm0
        fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
        LoadSS(c, 0, R32(c.esi + 0x20u));  // 0008A258 movss xmm0, dword ptr [esi+0x20]
        c.xmm[2] = c.xmm[1];  // 0008A25D movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0008A260 subss xmm2, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0008A264 addss xmm2, xmm0
        LoadSS(c, 0, R32(c.esi + 0x28u));  // 0008A268 movss xmm0, dword ptr [esi+0x28]
        c.xmm[3] = c.xmm[1];  // 0008A26D movaps xmm3, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0008A270 subss xmm3, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0008A274 addss xmm3, xmm5
        W32(c.esp + 0x350u, c.xmm[3].u[0]);  // 0008A278 movss [esp+0x350], xmm3
        LoadSS(c, 3, R32(c.esi + 0x4u));  // 0008A281 movss xmm3, dword ptr [esi+0x04]
        c.xmm[4] = c.xmm[1];  // 0008A286 movaps xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[6].f[0];  // 0008A289 subss xmm4, xmm6
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0008A28D addss xmm4, xmm0
        LoadSS(c, 0, R32(c.esi));  // 0008A291 movss xmm0, dword ptr [esi]
        c.xmm[5] = c.xmm[1];  // 0008A295 movaps xmm5, xmm1
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 0008A298 subss xmm5, xmm0
        c.xmm[6] = c.xmm[1];  // 0008A29C movaps xmm6, xmm1
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0008A29F subss xmm6, xmm3
        LoadSS(c, 3, R32(c.esi + 0x8u));  // 0008A2A3 movss xmm3, dword ptr [esi+0x08]
        c.xmm[0] = c.xmm[1];  // 0008A2A8 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0008A2AB subss xmm0, xmm3
        LoadSS(c, 3, R32(c.esi + 0x24u));  // 0008A2AF movss xmm3, dword ptr [esi+0x24]
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0008A2B4 subss xmm6, xmm3
        LoadSS(c, 3, R32(c.esi + 0x28u));  // 0008A2B8 movss xmm3, dword ptr [esi+0x28]
        W32(c.esp + 0x354u, c.xmm[4].u[0]);  // 0008A2BD movss [esp+0x354], xmm4
        LoadSS(c, 4, R32(c.esi + 0x20u));  // 0008A2C6 movss xmm4, dword ptr [esi+0x20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0008A2CB subss xmm0, xmm3
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 0008A2CF subss xmm5, xmm4
        W32(c.esp + 0x5C0u, c.xmm[0].u[0]);  // 0008A2D3 movss [esp+0x5C0], xmm0
        if (fa >= fb) {  // 0008A2DC jb 0x0008A369
            LoadSS(c, 0, R32(0x83EB20u));  // 0008A2E2 movss xmm0, dword ptr [0x0083EB20]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 0008A2EA subss xmm0, xmm7
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0008A2EE mulss xmm2, xmm7
            c.xmm[1] = c.xmm[7];  // 0008A2F2 movaps xmm1, xmm7
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x350u));  // 0008A2F5 mulss xmm1, [esp+0x350]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x354u));  // 0008A2FE mulss xmm7, [esp+0x354]
            c.xmm[3] = c.xmm[0];  // 0008A307 movaps xmm3, xmm0
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x98u));  // 0008A30A mulss xmm3, [esp+0x98]
            c.xmm[4] = c.xmm[0];  // 0008A313 movaps xmm4, xmm0
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x9Cu));  // 0008A316 mulss xmm4, [esp+0x9C]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xA0u));  // 0008A31F mulss xmm0, [esp+0xA0]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008A328 addss xmm2, xmm3
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008A32C addss xmm1, xmm4
            c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0008A330 addss xmm7, xmm0
            W32(c.esp + 0x238u, c.xmm[2].u[0]);  // 0008A334 movss [esp+0x238], xmm2
            c.edx = R32(c.esp + 0x238u);  // 0008A33D mov edx, [esp+0x238]
            W32(c.esp + 0x23Cu, c.xmm[1].u[0]);  // 0008A344 movss [esp+0x23C], xmm1
            c.eax = R32(c.esp + 0x23Cu);  // 0008A34D mov eax, [esp+0x23C]
            W32(c.esp + 0x240u, c.xmm[7].u[0]);  // 0008A354 movss [esp+0x240], xmm7
            c.ecx = R32(c.esp + 0x240u);  // 0008A35D mov ecx, [esp+0x240]
            goto loc_0008A478;  // 0008A364 jmp 0x0008A478
        }
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0008A369 subss xmm1, xmm7
        c.xmm[2] = c.xmm[7];  // 0008A36D movaps xmm2, xmm7
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB20u));  // 0008A370 addss xmm2, [0x0083EB20]
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008A378 mulss xmm5, xmm1
        c.xmm[3] = c.xmm[1];  // 0008A37C movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x5C0u));  // 0008A37F mulss xmm1, [esp+0x5C0]
        c.xmm[4] = c.xmm[2];  // 0008A388 movaps xmm4, xmm2
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x98u));  // 0008A38B mulss xmm4, [esp+0x98]
        c.xmm[0] = c.xmm[2];  // 0008A394 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 0008A397 mulss xmm0, [esp+0x9C]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0xA0u));  // 0008A3A0 mulss xmm2, [esp+0xA0]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008A3A9 mulss xmm3, xmm6
        c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0008A3AD addss xmm5, xmm4
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0008A3B1 addss xmm3, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008A3B5 addss xmm1, xmm2
        W32(c.esp + 0x190u, c.xmm[5].u[0]);  // 0008A3B9 movss [esp+0x190], xmm5
        c.edx = R32(c.esp + 0x190u);  // 0008A3C2 mov edx, [esp+0x190]
        W32(c.esp + 0x194u, c.xmm[3].u[0]);  // 0008A3C9 movss [esp+0x194], xmm3
        c.eax = R32(c.esp + 0x194u);  // 0008A3D2 mov eax, [esp+0x194]
        W32(c.esp + 0x198u, c.xmm[1].u[0]);  // 0008A3D9 movss [esp+0x198], xmm1
        c.ecx = R32(c.esp + 0x198u);  // 0008A3E2 mov ecx, [esp+0x198]
        goto loc_0008A478;  // 0008A3E9 jmp 0x0008A478
    }
    LoadSS(c, 1, R32(c.esp + 0x3B8u));  // 0008A3EE movss xmm1, dword ptr [esp+0x3B8]
    LoadSS(c, 0, R32(c.esp + 0x3B4u));  // 0008A3F7 movss xmm0, dword ptr [esp+0x3B4]
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 0008A400 movss xmm4, dword ptr [esp+0x34]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 0008A406 movss xmm3, dword ptr [esp+0x30]
    c.xmm[5] = c.xmm[0];  // 0008A40C movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0008A40F mulss xmm5, xmm4
    c.xmm[2] = c.xmm[1];  // 0008A413 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008A416 mulss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0008A41A subss xmm2, xmm5
    W32(c.esp + 0x1ECu, c.xmm[2].u[0]);  // 0008A41E movss [esp+0x1EC], xmm2
    LoadSS(c, 2, R32(c.esp + 0x3B0u));  // 0008A427 movss xmm2, dword ptr [esp+0x3B0]
    c.edx = R32(c.esp + 0x1ECu);  // 0008A430 mov edx, [esp+0x1EC]
    c.xmm[5] = c.xmm[2];  // 0008A437 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0008A43A mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 0008A43E movss xmm4, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0008A444 mulss xmm1, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0008A448 mulss xmm0, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0008A44C mulss xmm2, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 0008A450 subss xmm5, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0008A454 subss xmm0, xmm2
    W32(c.esp + 0x1F0u, c.xmm[5].u[0]);  // 0008A458 movss [esp+0x1F0], xmm5
    c.eax = R32(c.esp + 0x1F0u);  // 0008A461 mov eax, [esp+0x1F0]
    W32(c.esp + 0x1F4u, c.xmm[0].u[0]);  // 0008A468 movss [esp+0x1F4], xmm0
    c.ecx = R32(c.esp + 0x1F4u);  // 0008A471 mov ecx, [esp+0x1F4]
loc_0008A478:
    W32(c.esp + 0x20u, c.edx);  // 0008A478 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 0008A47C mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 0008A480 mov [esp+0x28], ecx
loc_0008A484:
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0008A484 fld [esp+0x3C]
    c.edx = c.esp + 0x2C0u;  // 0008A488 lea edx, [esp+0x2C0]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 0008A48F fcos
    Push(c, c.edx);  // 0008A491 push edx
    c.eax = c.esp + 0xC4u;  // 0008A492 lea eax, [esp+0xC4]
    Push(c, c.eax);  // 0008A499 push eax
    c.esp = c.esp - 0x8u;  // 0008A49A sub esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0008A49D lea ecx, [esp+0x30]
    c.edx = c.esp + 0x3Cu;  // 0008A4A1 lea edx, [esp+0x3C]
    c.eax = c.esp + 0x368u;  // 0008A4A5 lea eax, [esp+0x368]
    FstpF(c, c.esp + 0x4u);  // 0008A4AC fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 0008A4B0 fld [esp+0x4C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0008A4B4 fsin
    FstpF(c, c.esp);  // 0008A4B6 fstp [esp]
    Push(c, c.ecx);  // 0008A4B9 push ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 0008A4BA mov ecx, [esp+0x6C]
    Push(c, c.edx);  // 0008A4BE push edx
    c.edx = R32(c.esp + 0x74u);  // 0008A4BF mov edx, [esp+0x74]
    Push(c, c.eax);  // 0008A4C3 push eax
    c.eax = R32(c.esp + 0x70u);  // 0008A4C4 mov eax, [esp+0x70]
    Push(c, c.ecx);  // 0008A4C8 push ecx
    c.ecx = R32(c.esp + 0x70u);  // 0008A4C9 mov ecx, [esp+0x70]
    Push(c, c.edx);  // 0008A4CD push edx
    c.edx = R32(c.esp + 0x70u);  // 0008A4CE mov edx, [esp+0x70]
    Push(c, c.eax);  // 0008A4D2 push eax
    Push(c, c.ecx);  // 0008A4D3 push ecx
    Push(c, c.edx);  // 0008A4D4 push edx
    CallAt(c, 0x00093250, 0x0008A4DA);  // 0008A4D5 call 0x00093250
    c.xmm[0] = X86Xmm{};  // 0008A4DA xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0008A4DD movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF0u);  // 0008A4E0 subss xmm1, [esp+0xF0]
    W32(c.esp + 0x13Cu, c.xmm[1].u[0]);  // 0008A4E9 movss [esp+0x13C], xmm1
    c.eax = R32(c.esp + 0x13Cu);  // 0008A4F2 mov eax, [esp+0x13C]
    c.xmm[1] = c.xmm[0];  // 0008A4F9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF4u);  // 0008A4FC subss xmm1, [esp+0xF4]
    W32(c.esp + 0x140u, c.xmm[1].u[0]);  // 0008A505 movss [esp+0x140], xmm1
    c.ecx = R32(c.esp + 0x140u);  // 0008A50E mov ecx, [esp+0x140]
    c.xmm[1] = c.xmm[0];  // 0008A515 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF8u);  // 0008A518 subss xmm1, [esp+0xF8]
    W32(c.esp + 0x144u, c.xmm[1].u[0]);  // 0008A521 movss [esp+0x144], xmm1
    c.edx = R32(c.esp + 0x144u);  // 0008A52A mov edx, [esp+0x144]
    c.xmm[1] = c.xmm[0];  // 0008A531 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xFCu);  // 0008A534 subss xmm1, [esp+0xFC]
    W32(c.esp + 0x148u, c.xmm[1].u[0]);  // 0008A53D movss [esp+0x148], xmm1
    c.xmm[1] = c.xmm[0];  // 0008A546 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x110u);  // 0008A549 subss xmm1, [esp+0x110]
    W32(c.esp + 0x1F0u, c.xmm[1].u[0]);  // 0008A552 movss [esp+0x1F0], xmm1
    W32(c.esp + 0xF0u, c.eax);  // 0008A55B mov [esp+0xF0], eax
    c.eax = R32(c.esp + 0x148u);  // 0008A562 mov eax, [esp+0x148]
    W32(c.esp + 0xF4u, c.ecx);  // 0008A569 mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x100u);  // 0008A570 mov ecx, [esp+0x100]
    W32(c.esp + 0xF8u, c.edx);  // 0008A577 mov [esp+0xF8], edx
    c.edx = R32(c.esp + 0x104u);  // 0008A57E mov edx, [esp+0x104]
    c.xmm[1] = c.xmm[0];  // 0008A585 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x114u);  // 0008A588 subss xmm1, [esp+0x114]
    W32(c.esp + 0x1F4u, c.xmm[1].u[0]);  // 0008A591 movss [esp+0x1F4], xmm1
    W32(c.esp + 0x90u, c.ecx);  // 0008A59A mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x10Cu);  // 0008A5A1 mov ecx, [esp+0x10C]
    c.xmm[1] = c.xmm[0];  // 0008A5A8 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x118u);  // 0008A5AB subss xmm1, [esp+0x118]
    W32(c.esp + 0x1F8u, c.xmm[1].u[0]);  // 0008A5B4 movss [esp+0x1F8], xmm1
    W32(c.esp + 0xFCu, c.eax);  // 0008A5BD mov [esp+0xFC], eax
    c.eax = R32(c.esp + 0x108u);  // 0008A5C4 mov eax, [esp+0x108]
    W32(c.esp + 0x94u, c.edx);  // 0008A5CB mov [esp+0x94], edx
    c.edx = R32(c.esp + 0x1F0u);  // 0008A5D2 mov edx, [esp+0x1F0]
    c.xmm[1] = c.xmm[0];  // 0008A5D9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x11Cu);  // 0008A5DC subss xmm1, [esp+0x11C]
    W32(c.esp + 0x1FCu, c.xmm[1].u[0]);  // 0008A5E5 movss [esp+0x1FC], xmm1
    W32(c.esp + 0x98u, c.eax);  // 0008A5EE mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x1F4u);  // 0008A5F5 mov eax, [esp+0x1F4]
    W32(c.esp + 0x9Cu, c.ecx);  // 0008A5FC mov [esp+0x9C], ecx
    c.ecx = R32(c.esp + 0x1F8u);  // 0008A603 mov ecx, [esp+0x1F8]
    W32(c.esp + 0x100u, c.edx);  // 0008A60A mov [esp+0x100], edx
    c.edx = R32(c.esp + 0x1FCu);  // 0008A611 mov edx, [esp+0x1FC]
    c.xmm[1] = c.xmm[0];  // 0008A618 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x90u);  // 0008A61B subss xmm1, [esp+0x90]
    c.esp = c.esp + 0x30u;  // 0008A624 add esp, 0x30
    W32(c.esp + 0xD4u, c.eax);  // 0008A627 mov [esp+0xD4], eax
    W32(c.esp + 0xD8u, c.ecx);  // 0008A62E mov [esp+0xD8], ecx
    W32(c.esp + 0xDCu, c.edx);  // 0008A635 mov [esp+0xDC], edx
    W32(c.esp + 0x1DCu, c.xmm[1].u[0]);  // 0008A63C movss [esp+0x1DC], xmm1
    c.eax = R32(c.esp + 0x1DCu);  // 0008A645 mov eax, [esp+0x1DC]
    c.xmm[1] = c.xmm[0];  // 0008A64C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 0008A64F subss xmm1, [esp+0x64]
    W32(c.esp + 0x1E0u, c.xmm[1].u[0]);  // 0008A655 movss [esp+0x1E0], xmm1
    c.ecx = R32(c.esp + 0x1E0u);  // 0008A65E mov ecx, [esp+0x1E0]
    c.xmm[1] = c.xmm[0];  // 0008A665 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x68u);  // 0008A668 subss xmm1, [esp+0x68]
    W32(c.esp + 0x1E4u, c.xmm[1].u[0]);  // 0008A66E movss [esp+0x1E4], xmm1
    c.edx = R32(c.esp + 0x1E4u);  // 0008A677 mov edx, [esp+0x1E4]
    c.xmm[1] = c.xmm[0];  // 0008A67E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x6Cu);  // 0008A681 subss xmm1, [esp+0x6C]
    W32(c.esp + 0x1E8u, c.xmm[1].u[0]);  // 0008A687 movss [esp+0x1E8], xmm1
    c.xmm[1] = c.xmm[0];  // 0008A690 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2C0u);  // 0008A693 subss xmm1, [esp+0x2C0]
    W32(c.esp + 0x1F8u, c.xmm[1].u[0]);  // 0008A69C movss [esp+0x1F8], xmm1
    c.xmm[1] = c.xmm[0];  // 0008A6A5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2C4u);  // 0008A6A8 subss xmm1, [esp+0x2C4]
    W32(c.esp + 0x1FCu, c.xmm[1].u[0]);  // 0008A6B1 movss [esp+0x1FC], xmm1
    c.xmm[1] = c.xmm[0];  // 0008A6BA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2C8u);  // 0008A6BD subss xmm1, [esp+0x2C8]
    W32(c.esp + 0x200u, c.xmm[1].u[0]);  // 0008A6C6 movss [esp+0x200], xmm1
    c.xmm[1] = c.xmm[0];  // 0008A6CF movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2CCu);  // 0008A6D2 subss xmm1, [esp+0x2CC]
    W32(c.esp + 0x204u, c.xmm[1].u[0]);  // 0008A6DB movss [esp+0x204], xmm1
    c.xmm[1] = c.xmm[0];  // 0008A6E4 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2E0u);  // 0008A6E7 subss xmm1, [esp+0x2E0]
    W32(c.esp + 0x214u, c.xmm[1].u[0]);  // 0008A6F0 movss [esp+0x214], xmm1
    W32(c.esp + 0xE0u, c.eax);  // 0008A6F9 mov [esp+0xE0], eax
    c.eax = R32(c.esp + 0x1E8u);  // 0008A700 mov eax, [esp+0x1E8]
    W32(c.esp + 0xE4u, c.ecx);  // 0008A707 mov [esp+0xE4], ecx
    c.ecx = R32(c.esp + 0x1F8u);  // 0008A70E mov ecx, [esp+0x1F8]
    W32(c.esp + 0xE8u, c.edx);  // 0008A715 mov [esp+0xE8], edx
    c.edx = R32(c.esp + 0x1FCu);  // 0008A71C mov edx, [esp+0x1FC]
    c.xmm[1] = c.xmm[0];  // 0008A723 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2E4u);  // 0008A726 subss xmm1, [esp+0x2E4]
    W32(c.esp + 0x218u, c.xmm[1].u[0]);  // 0008A72F movss [esp+0x218], xmm1
    W32(c.esp + 0xECu, c.eax);  // 0008A738 mov [esp+0xEC], eax
    c.eax = R32(c.esp + 0x200u);  // 0008A73F mov eax, [esp+0x200]
    c.xmm[1] = c.xmm[0];  // 0008A746 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2E8u);  // 0008A749 subss xmm1, [esp+0x2E8]
    W32(c.esp + 0x21Cu, c.xmm[1].u[0]);  // 0008A752 movss [esp+0x21C], xmm1
    W32(c.esp + 0x2C0u, c.ecx);  // 0008A75B mov [esp+0x2C0], ecx
    c.ecx = R32(c.esp + 0x204u);  // 0008A762 mov ecx, [esp+0x204]
    W32(c.esp + 0x2C4u, c.edx);  // 0008A769 mov [esp+0x2C4], edx
    c.edx = R32(c.esp + 0x2D0u);  // 0008A770 mov edx, [esp+0x2D0]
    W32(c.esp + 0x2C8u, c.eax);  // 0008A777 mov [esp+0x2C8], eax
    c.eax = R32(c.esp + 0x2D4u);  // 0008A77E mov eax, [esp+0x2D4]
    c.xmm[1] = c.xmm[0];  // 0008A785 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2ECu);  // 0008A788 subss xmm1, [esp+0x2EC]
    W32(c.esp + 0x220u, c.xmm[1].u[0]);  // 0008A791 movss [esp+0x220], xmm1
    W32(c.esp + 0x60u, c.edx);  // 0008A79A mov [esp+0x60], edx
    c.edx = R32(c.esp + 0x2DCu);  // 0008A79E mov edx, [esp+0x2DC]
    W32(c.esp + 0x2CCu, c.ecx);  // 0008A7A5 mov [esp+0x2CC], ecx
    c.ecx = R32(c.esp + 0x2D8u);  // 0008A7AC mov ecx, [esp+0x2D8]
    W32(c.esp + 0x64u, c.eax);  // 0008A7B3 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x214u);  // 0008A7B7 mov eax, [esp+0x214]
    c.xmm[1] = c.xmm[0];  // 0008A7BE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x60u);  // 0008A7C1 subss xmm1, [esp+0x60]
    W32(c.esp + 0x228u, c.xmm[1].u[0]);  // 0008A7C7 movss [esp+0x228], xmm1
    W32(c.esp + 0x68u, c.ecx);  // 0008A7D0 mov [esp+0x68], ecx
    c.ecx = R32(c.esp + 0x218u);  // 0008A7D4 mov ecx, [esp+0x218]
    W32(c.esp + 0x6Cu, c.edx);  // 0008A7DB mov [esp+0x6C], edx
    c.edx = R32(c.esp + 0x21Cu);  // 0008A7DF mov edx, [esp+0x21C]
    c.xmm[1] = c.xmm[0];  // 0008A7E6 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 0008A7E9 subss xmm1, [esp+0x64]
    W32(c.esp + 0x22Cu, c.xmm[1].u[0]);  // 0008A7EF movss [esp+0x22C], xmm1
    W32(c.esp + 0x2D0u, c.eax);  // 0008A7F8 mov [esp+0x2D0], eax
    c.eax = R32(c.esp + 0x220u);  // 0008A7FF mov eax, [esp+0x220]
    c.xmm[1] = c.xmm[0];  // 0008A806 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x68u);  // 0008A809 subss xmm1, [esp+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x6Cu);  // 0008A80F subss xmm0, [esp+0x6C]
    W32(c.esp + 0x2D4u, c.ecx);  // 0008A815 mov [esp+0x2D4], ecx
    c.ecx = R32(c.esp + 0x228u);  // 0008A81C mov ecx, [esp+0x228]
    W32(c.esp + 0x2D8u, c.edx);  // 0008A823 mov [esp+0x2D8], edx
    c.edx = R32(c.esp + 0x22Cu);  // 0008A82A mov edx, [esp+0x22C]
    W32(c.esp + 0x2DCu, c.eax);  // 0008A831 mov [esp+0x2DC], eax
    W32(c.esp + 0x230u, c.xmm[1].u[0]);  // 0008A838 movss [esp+0x230], xmm1
    c.eax = R32(c.esp + 0x230u);  // 0008A841 mov eax, [esp+0x230]
    W32(c.esp + 0x234u, c.xmm[0].u[0]);  // 0008A848 movss [esp+0x234], xmm0
    W32(c.esp + 0x2E0u, c.ecx);  // 0008A851 mov [esp+0x2E0], ecx
    W32(c.esp + 0x2E4u, c.edx);  // 0008A858 mov [esp+0x2E4], edx
    c.ecx = R32(c.esp + 0x234u);  // 0008A85F mov ecx, [esp+0x234]
    c.edx = c.esp + 0x880u;  // 0008A866 lea edx, [esp+0x880]
    W32(c.esp + 0x2ECu, c.ecx);  // 0008A86D mov [esp+0x2EC], ecx
    Push(c, c.edx);  // 0008A874 push edx
    c.ecx = c.esp + 0x2C4u;  // 0008A875 lea ecx, [esp+0x2C4]
    W32(c.esp + 0x2ECu, c.eax);  // 0008A87C mov [esp+0x2EC], eax
    CallAt(c, 0x00086AE0, 0x0008A888);  // 0008A883 call 0x00086AE0
    Push(c, c.eax);  // 0008A888 push eax
    c.eax = c.esp + 0x6C4u;  // 0008A889 lea eax, [esp+0x6C4]
    Push(c, c.eax);  // 0008A890 push eax
    c.ecx = c.esp + 0x3A8u;  // 0008A891 lea ecx, [esp+0x3A8]
    CallAt(c, 0x0001C5B0, 0x0008A89D);  // 0008A898 call 0x0001C5B0
    c.ecx = c.esp + 0x800u;  // 0008A89D lea ecx, [esp+0x800]
    Push(c, c.ecx);  // 0008A8A4 push ecx
    c.ecx = c.esp + 0xC4u;  // 0008A8A5 lea ecx, [esp+0xC4]
    CallAt(c, 0x00086AE0, 0x0008A8B1);  // 0008A8AC call 0x00086AE0
    Push(c, c.eax);  // 0008A8B1 push eax
    c.edx = c.esp + 0x704u;  // 0008A8B2 lea edx, [esp+0x704]
    Push(c, c.edx);  // 0008A8B9 push edx
    c.ecx = c.esp + 0x2C8u;  // 0008A8BA lea ecx, [esp+0x2C8]
    CallAt(c, 0x0001C5B0, 0x0008A8C6);  // 0008A8C1 call 0x0001C5B0
    c.eax = c.esp + 0x780u;  // 0008A8C6 lea eax, [esp+0x780]
    Push(c, c.eax);  // 0008A8CD push eax
    c.ecx = c.esi;  // 0008A8CE mov ecx, esi
    CallAt(c, 0x00086AE0, 0x0008A8D5);  // 0008A8D0 call 0x00086AE0
    Push(c, c.eax);  // 0008A8D5 push eax
    c.ecx = c.esp + 0x684u;  // 0008A8D6 lea ecx, [esp+0x684]
    Push(c, c.ecx);  // 0008A8DD push ecx
    c.ecx = c.esp + 0xC8u;  // 0008A8DE lea ecx, [esp+0xC8]
    CallAt(c, 0x0001C5B0, 0x0008A8EA);  // 0008A8E5 call 0x0001C5B0
    c.edx = c.esp + 0xC0u;  // 0008A8EA lea edx, [esp+0xC0]
    Push(c, c.edx);  // 0008A8F1 push edx
    c.eax = c.esp + 0x5E4u;  // 0008A8F2 lea eax, [esp+0x5E4]
    Push(c, c.eax);  // 0008A8F9 push eax
    CallAt(c, 0x000262A0, 0x0008A8FF);  // 0008A8FA call 0x000262A0
    c.ecx = c.esp + 0x2C8u;  // 0008A8FF lea ecx, [esp+0x2C8]
    Push(c, c.ecx);  // 0008A906 push ecx
    c.edx = c.esp + 0x5FCu;  // 0008A907 lea edx, [esp+0x5FC]
    Push(c, c.edx);  // 0008A90E push edx
    CallAt(c, 0x000262A0, 0x0008A914);  // 0008A90F call 0x000262A0
    c.eax = c.esp + 0x3B0u;  // 0008A914 lea eax, [esp+0x3B0]
    Push(c, c.eax);  // 0008A91B push eax
    c.ecx = c.esp + 0x624u;  // 0008A91C lea ecx, [esp+0x624]
    Push(c, c.ecx);  // 0008A923 push ecx
    CallAt(c, 0x000262A0, 0x0008A929);  // 0008A924 call 0x000262A0
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x598u)))));  // 0008A929 movsx edx, word ptr [esp+0x598]
    c.eax = R32(c.esp + 0x594u);  // 0008A931 mov eax, [esp+0x594]
    Push(c, c.eax);  // 0008A938 push eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0008A939 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB24u);  // 0008A93D subss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDACu));  // 0008A945 mulss xmm0, [0x0083EDAC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C3264u));  // 0008A94D mulss xmm0, [0x007C3264]
    c.ecx = c.esp + 0x5FCu;  // 0008A955 lea ecx, [esp+0x5FC]
    Push(c, c.ecx);  // 0008A95C push ecx
    c.edx = c.esp + 0x560u;  // 0008A95D lea edx, [esp+0x560]
    Push(c, c.edx);  // 0008A964 push edx
    c.eax = c.esp + 0x684u;  // 0008A965 lea eax, [esp+0x684]
    Push(c, c.eax);  // 0008A96C push eax
    W32(c.esp + 0x24Cu, c.xmm[0].u[0]);  // 0008A96D movss [esp+0x24C], xmm0
    CallAt(c, 0x0001C3B0, 0x0008A97B);  // 0008A976 call 0x0001C3B0
    c.xmm[0] = M128(c.eax);  // 0008A97B movaps xmm0, [eax]
    c.xmm[5] = M128(0x7C3070u);  // 0008A97E movaps xmm5, [0x007C3070]
    c.xmm[1] = c.xmm[0];  // 0008A985 movaps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 0008A988 addps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 0008A98B movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0008A98E shufps xmm2, xmm1, 0xFF
    c.xmm[3] = c.xmm[2];  // 0008A992 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0008A995 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 0008A998 mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 0008A99B movaps xmm3, [0x007C2FE0]
    c.xmm[4] = c.xmm[2];  // 0008A9A2 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 0008A9A5 shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 0008A9A9 subps xmm4, xmm5
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 0008A9AC xorps xmm3, xmm2
    c.xmm[5] = c.xmm[4];  // 0008A9AF movaps xmm5, xmm4
    c.xmm[6] = c.xmm[0];  // 0008A9B2 movaps xmm6, xmm0
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 0008A9B5 shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 0008A9B9 shufps xmm6, xmm0, 0x00
    c.xmm[7] = c.xmm[1];  // 0008A9BD movaps xmm7, xmm1
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 0008A9C0 shufps xmm5, xmm2, 0x58
    MulPs(c.xmm[7], c.xmm[6]);  // 0008A9C4 mulps xmm7, xmm6
    AddPs(c.xmm[5], c.xmm[7]);  // 0008A9C7 addps xmm5, xmm7
    M128(c.esp + 0x328u) = c.xmm[5];  // 0008A9CA movaps [esp+0x328], xmm5
    c.xmm[5] = c.xmm[2];  // 0008A9D2 movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 0008A9D5 shufps xmm5, xmm4, 0x02
    c.xmm[6] = c.xmm[5];  // 0008A9D9 movaps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 0008A9DC movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 0008A9DF shufps xmm5, xmm0, 0x55
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 0008A9E3 shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 0008A9E7 shufps xmm3, xmm2, 0x01
    c.xmm[2] = c.xmm[0];  // 0008A9EB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0008A9EE shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x328u);  // 0008A9F2 movaps xmm0, [esp+0x328]
    c.xmm[7] = c.xmm[1];  // 0008A9FA movaps xmm7, xmm1
    MulPs(c.xmm[1], c.xmm[2]);  // 0008A9FD mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0008AA00 movaps xmm2, xmm0
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 0008AA03 shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[1]);  // 0008AA07 addps xmm3, xmm1
    c.xmm[1] = M128(0x7C3060u);  // 0008AA0A movaps xmm1, [0x007C3060]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0008AA11 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0008AA15 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x328u) = c.xmm[0];  // 0008AA19 movaps [esp+0x328], xmm0
    MulPs(c.xmm[7], c.xmm[5]);  // 0008AA21 mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 0008AA24 addps xmm6, xmm7
    c.xmm[0] = c.xmm[6];  // 0008AA27 movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008AA2A shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 0008AA2E shufps xmm6, xmm0, 0x84
    c.xmm[0] = c.xmm[3];  // 0008AA32 movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008AA35 shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 0008AA39 shufps xmm3, xmm0, 0x84
    LoadSS(c, 0, R32(c.esp + 0x24Cu));  // 0008AA3D movss xmm0, dword ptr [esp+0x24C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0008AA46 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0008AA4E movss [esp+0xD0], xmm0
    x87_push(c, double(F(c.esp + 0xD0u)));  // 0008AA57 fld [esp+0xD0]
    c.edx = R32(c.esp + 0x328u);  // 0008AA5E mov edx, [esp+0x328]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 0008AA65 fcos
    c.eax = R32(c.esp + 0x32Cu);  // 0008AA67 mov eax, [esp+0x32C]
    c.ecx = c.edi;  // 0008AA6E mov ecx, edi
    W32(c.ecx, c.edx);  // 0008AA70 mov [ecx], edx
    c.edx = R32(c.esp + 0x330u);  // 0008AA72 mov edx, [esp+0x330]
    W32(c.ecx + 0x4u, c.eax);  // 0008AA79 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x334u);  // 0008AA7C mov eax, [esp+0x334]
    W32(c.ecx + 0x8u, c.edx);  // 0008AA83 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0008AA86 mov [ecx+0x0C], eax
    c.ecx = c.edi + 0x10u;  // 0008AA89 lea ecx, [edi+0x10]
    M128(c.esp + 0x4B8u) = c.xmm[6];  // 0008AA8C movaps [esp+0x4B8], xmm6
    c.edx = R32(c.esp + 0x4B8u);  // 0008AA94 mov edx, [esp+0x4B8]
    c.eax = R32(c.esp + 0x4BCu);  // 0008AA9B mov eax, [esp+0x4BC]
    W32(c.ecx, c.edx);  // 0008AAA2 mov [ecx], edx
    c.edx = R32(c.esp + 0x4C0u);  // 0008AAA4 mov edx, [esp+0x4C0]
    W32(c.ecx + 0x4u, c.eax);  // 0008AAAB mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x4C4u);  // 0008AAAE mov eax, [esp+0x4C4]
    W32(c.ecx + 0x8u, c.edx);  // 0008AAB5 mov [ecx+0x08], edx
    M128(c.esp + 0x4D8u) = c.xmm[3];  // 0008AAB8 movaps [esp+0x4D8], xmm3
    c.edx = R32(c.esp + 0x4DCu);  // 0008AAC0 mov edx, [esp+0x4DC]
    W32(c.ecx + 0xCu, c.eax);  // 0008AAC7 mov [ecx+0x0C], eax
    c.ecx = R32(c.esp + 0x4D8u);  // 0008AACA mov ecx, [esp+0x4D8]
    c.eax = R32(c.esp + 0x4E0u);  // 0008AAD1 mov eax, [esp+0x4E0]
    c.edi = c.edi + 0x20u;  // 0008AAD8 add edi, 0x20
    W32(c.edi, c.ecx);  // 0008AADB mov [edi], ecx
    c.ecx = R32(c.esp + 0x4E4u);  // 0008AADD mov ecx, [esp+0x4E4]
    W32(c.edi + 0x4u, c.edx);  // 0008AAE4 mov [edi+0x04], edx
    W32(c.edi + 0x8u, c.eax);  // 0008AAE7 mov [edi+0x08], eax
    W32(c.edi + 0xCu, c.ecx);  // 0008AAEA mov [edi+0x0C], ecx
    c.edx = R32(c.esp + 0x5A4u);  // 0008AAED mov edx, [esp+0x5A4]
    Push(c, c.edx);  // 0008AAF4 push edx
    FstpF(c, c.esp + 0x48u);  // 0008AAF5 fstp [esp+0x48]
    x87_push(c, double(F(c.esp + 0xD4u)));  // 0008AAF9 fld [esp+0xD4]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0008AB00 fsin
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0008AB02 movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x508u, c.xmm[0].u[0]);  // 0008AB08 movss [esp+0x508], xmm0
    LoadSS(c, 0, R32(0x83EAFCu));  // 0008AB11 movss xmm0, dword ptr [0x0083EAFC]
    W32(c.esp + 0x504u, c.xmm[0].u[0]);  // 0008AB19 movss [esp+0x504], xmm0
    { ST(c, 0) = -ST(c, 0); }  // 0008AB22 fchs
    FstpF(c, c.esp + 0x48u);  // 0008AB24 fstp [esp+0x48]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0008AB28 movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x500u, c.xmm[0].u[0]);  // 0008AB2E movss [esp+0x500], xmm0
    LoadSS(c, 0, R32(0x83EAFCu));  // 0008AB37 movss xmm0, dword ptr [0x0083EAFC]
    W32(c.esp + 0x4FCu, c.xmm[0].u[0]);  // 0008AB3F movss [esp+0x4FC], xmm0
    c.xmm[0] = M128(c.esp + 0x4FCu);  // 0008AB48 movaps xmm0, [esp+0x4FC]
    M128(c.esp + 0x65Cu) = c.xmm[0];  // 0008AB50 movaps [esp+0x65C], xmm0
    c.eax = c.esp + 0x61Cu;  // 0008AB58 lea eax, [esp+0x61C]
    Push(c, c.eax);  // 0008AB5F push eax
    c.ecx = c.esp + 0x660u;  // 0008AB60 lea ecx, [esp+0x660]
    Push(c, c.ecx);  // 0008AB67 push ecx
    c.edx = c.esp + 0x684u;  // 0008AB68 lea edx, [esp+0x684]
    Push(c, c.edx);  // 0008AB6F push edx
    CallAt(c, 0x0001C3B0, 0x0008AB75);  // 0008AB70 call 0x0001C3B0
    c.xmm[0] = M128(c.eax);  // 0008AB75 movaps xmm0, [eax]
    c.xmm[5] = M128(0x7C3070u);  // 0008AB78 movaps xmm5, [0x007C3070]
    c.ecx = uint32_t(R8(c.esp + 0x50u));  // 0008AB7F movzx ecx, byte ptr [esp+0x50]
    c.edi = R32(c.ebp + 0xCu);  // 0008AB84 mov edi, [ebp+0x0C]
    c.xmm[1] = c.xmm[0];  // 0008AB87 movaps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 0008AB8A addps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 0008AB8D movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0008AB90 shufps xmm2, xmm1, 0xFF
    c.xmm[3] = c.xmm[2];  // 0008AB94 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0008AB97 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 0008AB9A mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 0008AB9D movaps xmm3, [0x007C2FE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 0008ABA4 xorps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 0008ABA7 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 0008ABAA shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 0008ABAE subps xmm4, xmm5
    c.xmm[6] = c.xmm[0];  // 0008ABB1 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 0008ABB4 shufps xmm6, xmm0, 0x00
    c.xmm[7] = c.xmm[1];  // 0008ABB8 movaps xmm7, xmm1
    MulPs(c.xmm[7], c.xmm[6]);  // 0008ABBB mulps xmm7, xmm6
    c.xmm[5] = c.xmm[4];  // 0008ABBE movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 0008ABC1 shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 0008ABC5 shufps xmm5, xmm2, 0x58
    AddPs(c.xmm[5], c.xmm[7]);  // 0008ABC9 addps xmm5, xmm7
    M128(c.esp + 0x358u) = c.xmm[5];  // 0008ABCC movaps [esp+0x358], xmm5
    c.xmm[5] = c.xmm[2];  // 0008ABD4 movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 0008ABD7 shufps xmm5, xmm4, 0x02
    c.xmm[6] = c.xmm[5];  // 0008ABDB movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 0008ABDE shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 0008ABE2 shufps xmm3, xmm2, 0x01
    c.xmm[2] = c.xmm[0];  // 0008ABE6 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0008ABE9 shufps xmm2, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 0008ABED movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 0008ABF0 shufps xmm5, xmm0, 0x55
    c.xmm[0] = M128(c.esp + 0x358u);  // 0008ABF4 movaps xmm0, [esp+0x358]
    c.xmm[7] = c.xmm[1];  // 0008ABFC movaps xmm7, xmm1
    MulPs(c.xmm[1], c.xmm[2]);  // 0008ABFF mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0008AC02 movaps xmm2, xmm0
    c.ecx = c.ecx << 6u;  // 0008AC05 shl ecx, 0x06
    c.esi = c.ecx + c.edi * 1;  // 0008AC08 lea esi, [ecx+edi*1]
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 0008AC0B shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[1]);  // 0008AC0F addps xmm3, xmm1
    c.xmm[1] = M128(0x7C3060u);  // 0008AC12 movaps xmm1, [0x007C3060]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0008AC19 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0008AC1D shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x358u) = c.xmm[0];  // 0008AC21 movaps [esp+0x358], xmm0
    c.eax = R32(c.esp + 0x358u);  // 0008AC29 mov eax, [esp+0x358]
    c.ecx = R32(c.esp + 0x35Cu);  // 0008AC30 mov ecx, [esp+0x35C]
    c.edx = c.esi;  // 0008AC37 mov edx, esi
    W32(c.edx, c.eax);  // 0008AC39 mov [edx], eax
    c.eax = R32(c.esp + 0x360u);  // 0008AC3B mov eax, [esp+0x360]
    W32(c.edx + 0x4u, c.ecx);  // 0008AC42 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x364u);  // 0008AC45 mov ecx, [esp+0x364]
    W32(c.edx + 0x8u, c.eax);  // 0008AC4C mov [edx+0x08], eax
    MulPs(c.xmm[7], c.xmm[5]);  // 0008AC4F mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 0008AC52 addps xmm6, xmm7
    W32(c.edx + 0xCu, c.ecx);  // 0008AC55 mov [edx+0x0C], ecx
    c.xmm[0] = c.xmm[6];  // 0008AC58 movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008AC5B shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 0008AC5F shufps xmm6, xmm0, 0x84
    M128(c.esp + 0x528u) = c.xmm[6];  // 0008AC63 movaps [esp+0x528], xmm6
    c.eax = R32(c.esp + 0x528u);  // 0008AC6B mov eax, [esp+0x528]
    c.ecx = R32(c.esp + 0x52Cu);  // 0008AC72 mov ecx, [esp+0x52C]
    c.edx = c.esi + 0x10u;  // 0008AC79 lea edx, [esi+0x10]
    W32(c.edx, c.eax);  // 0008AC7C mov [edx], eax
    c.eax = R32(c.esp + 0x530u);  // 0008AC7E mov eax, [esp+0x530]
    W32(c.edx + 0x4u, c.ecx);  // 0008AC85 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x534u);  // 0008AC88 mov ecx, [esp+0x534]
    c.xmm[0] = c.xmm[3];  // 0008AC8F movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008AC92 shufps xmm0, xmm1, 0x0A
    W32(c.edx + 0x8u, c.eax);  // 0008AC96 mov [edx+0x08], eax
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 0008AC99 shufps xmm3, xmm0, 0x84
    M128(c.esp + 0x548u) = c.xmm[3];  // 0008AC9D movaps [esp+0x548], xmm3
    W32(c.edx + 0xCu, c.ecx);  // 0008ACA5 mov [edx+0x0C], ecx
    c.eax = R32(c.esp + 0x548u);  // 0008ACA8 mov eax, [esp+0x548]
    c.ecx = R32(c.esp + 0x54Cu);  // 0008ACAF mov ecx, [esp+0x54C]
    c.xmm[1] = X86Xmm{};  // 0008ACB6 xorps xmm1, xmm1
    c.edx = c.esi + 0x20u;  // 0008ACB9 lea edx, [esi+0x20]
    W32(c.edx, c.eax);  // 0008ACBC mov [edx], eax
    c.eax = R32(c.esp + 0x550u);  // 0008ACBE mov eax, [esp+0x550]
    W32(c.edx + 0x4u, c.ecx);  // 0008ACC5 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x554u);  // 0008ACC8 mov ecx, [esp+0x554]
    W32(c.edx + 0x8u, c.eax);  // 0008ACCF mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 0008ACD2 mov [edx+0x0C], ecx
    c.xmm[0] = c.xmm[1];  // 0008ACD5 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x84u);  // 0008ACD8 subss xmm0, [esp+0x84]
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0008ACE1 movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 0008ACE6 movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[1].u[0]);  // 0008ACEB movss [esi+0x38], xmm1
    c.edx = R32(c.esp + 0x5B4u);  // 0008ACF0 mov edx, [esp+0x5B4]
    Push(c, c.edx);  // 0008ACF7 push edx
    c.eax = c.esp + 0x64Cu;  // 0008ACF8 lea eax, [esp+0x64C]
    Push(c, c.eax);  // 0008ACFF push eax
    c.ecx = c.esp + 0x590u;  // 0008AD00 lea ecx, [esp+0x590]
    Push(c, c.ecx);  // 0008AD07 push ecx
    c.edx = c.esp + 0x6B4u;  // 0008AD08 lea edx, [esp+0x6B4]
    Push(c, c.edx);  // 0008AD0F push edx
    CallAt(c, 0x0001C3B0, 0x0008AD15);  // 0008AD10 call 0x0001C3B0
    c.xmm[0] = M128(c.eax);  // 0008AD15 movaps xmm0, [eax]
    c.xmm[5] = M128(0x7C3070u);  // 0008AD18 movaps xmm5, [0x007C3070]
    c.ecx = uint32_t(R8(c.esp + 0x5Fu));  // 0008AD1F movzx ecx, byte ptr [esp+0x5F]
    c.xmm[1] = c.xmm[0];  // 0008AD24 movaps xmm1, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 0008AD27 addps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 0008AD2A movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0008AD2D shufps xmm2, xmm1, 0xFF
    c.xmm[3] = c.xmm[2];  // 0008AD31 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0008AD34 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 0008AD37 mulps xmm2, xmm3
    c.xmm[3] = M128(0x7C2FE0u);  // 0008AD3A movaps xmm3, [0x007C2FE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 0008AD41 xorps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 0008AD44 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xFFu);  // 0008AD47 shufps xmm4, xmm2, 0xFF
    SubPs(c.xmm[4], c.xmm[5]);  // 0008AD4B subps xmm4, xmm5
    c.xmm[6] = c.xmm[0];  // 0008AD4E movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0x00u);  // 0008AD51 shufps xmm6, xmm0, 0x00
    c.xmm[7] = c.xmm[1];  // 0008AD55 movaps xmm7, xmm1
    MulPs(c.xmm[7], c.xmm[6]);  // 0008AD58 mulps xmm7, xmm6
    c.xmm[5] = c.xmm[4];  // 0008AD5B movaps xmm5, xmm4
    ShufPs(c.xmm[5], c.xmm[3], 0x20u);  // 0008AD5E shufps xmm5, xmm3, 0x20
    ShufPs(c.xmm[5], c.xmm[2], 0x58u);  // 0008AD62 shufps xmm5, xmm2, 0x58
    AddPs(c.xmm[5], c.xmm[7]);  // 0008AD66 addps xmm5, xmm7
    M128(c.esp + 0x298u) = c.xmm[5];  // 0008AD69 movaps [esp+0x298], xmm5
    c.xmm[5] = c.xmm[2];  // 0008AD71 movaps xmm5, xmm2
    ShufPs(c.xmm[5], c.xmm[4], 0x02u);  // 0008AD74 shufps xmm5, xmm4, 0x02
    c.xmm[6] = c.xmm[5];  // 0008AD78 movaps xmm6, xmm5
    ShufPs(c.xmm[6], c.xmm[3], 0x08u);  // 0008AD7B shufps xmm6, xmm3, 0x08
    ShufPs(c.xmm[3], c.xmm[2], 0x01u);  // 0008AD7F shufps xmm3, xmm2, 0x01
    c.xmm[2] = c.xmm[0];  // 0008AD83 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0008AD86 shufps xmm2, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 0008AD8A movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 0008AD8D shufps xmm5, xmm0, 0x55
    c.xmm[0] = M128(c.esp + 0x298u);  // 0008AD91 movaps xmm0, [esp+0x298]
    c.xmm[7] = c.xmm[1];  // 0008AD99 movaps xmm7, xmm1
    MulPs(c.xmm[1], c.xmm[2]);  // 0008AD9C mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0008AD9F movaps xmm2, xmm0
    ShufPs(c.xmm[3], c.xmm[4], 0x08u);  // 0008ADA2 shufps xmm3, xmm4, 0x08
    AddPs(c.xmm[3], c.xmm[1]);  // 0008ADA6 addps xmm3, xmm1
    c.xmm[1] = M128(0x7C3060u);  // 0008ADA9 movaps xmm1, [0x007C3060]
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0008ADB0 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0008ADB4 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x298u) = c.xmm[0];  // 0008ADB8 movaps [esp+0x298], xmm0
    MulPs(c.xmm[7], c.xmm[5]);  // 0008ADC0 mulps xmm7, xmm5
    AddPs(c.xmm[6], c.xmm[7]);  // 0008ADC3 addps xmm6, xmm7
    c.xmm[0] = c.xmm[6];  // 0008ADC6 movaps xmm0, xmm6
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008ADC9 shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[6], c.xmm[0], 0x84u);  // 0008ADCD shufps xmm6, xmm0, 0x84
    c.ecx = c.ecx << 6u;  // 0008ADD1 shl ecx, 0x06
    c.xmm[0] = c.xmm[3];  // 0008ADD4 movaps xmm0, xmm3
    c.esp = c.esp + 0x48u;  // 0008ADD7 add esp, 0x48
    c.edi = c.edi + c.ecx;  // 0008ADDA add edi, ecx
    ShufPs(c.xmm[0], c.xmm[1], 0x0Au);  // 0008ADDC shufps xmm0, xmm1, 0x0A
    ShufPs(c.xmm[3], c.xmm[0], 0x84u);  // 0008ADE0 shufps xmm3, xmm0, 0x84
    M128(c.esp + 0x530u) = c.xmm[6];  // 0008ADE4 movaps [esp+0x530], xmm6
    M128(c.esp + 0x4A0u) = c.xmm[3];  // 0008ADEC movaps [esp+0x4A0], xmm3
    c.edx = c.edi;  // 0008ADF4 mov edx, edi
    c.eax = R32(c.esp + 0x250u);  // 0008ADF6 mov eax, [esp+0x250]
    c.ecx = R32(c.esp + 0x254u);  // 0008ADFD mov ecx, [esp+0x254]
    W32(c.edx, c.eax);  // 0008AE04 mov [edx], eax
    c.eax = R32(c.esp + 0x258u);  // 0008AE06 mov eax, [esp+0x258]
    W32(c.edx + 0x4u, c.ecx);  // 0008AE0D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x25Cu);  // 0008AE10 mov ecx, [esp+0x25C]
    W32(c.edx + 0x8u, c.eax);  // 0008AE17 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x530u);  // 0008AE1A mov eax, [esp+0x530]
    W32(c.edx + 0xCu, c.ecx);  // 0008AE21 mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x534u);  // 0008AE24 mov ecx, [esp+0x534]
    c.xmm[1] = X86Xmm{};  // 0008AE2B xorps xmm1, xmm1
    LoadSS(c, 2, R32(0x83EB24u));  // 0008AE2E movss xmm2, dword ptr [0x0083EB24]
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.esp + 0x40u);  // 0008AE36 divss xmm2, [esp+0x40]
    c.edx = c.edi + 0x10u;  // 0008AE3C lea edx, [edi+0x10]
    W32(c.edx, c.eax);  // 0008AE3F mov [edx], eax
    c.eax = R32(c.esp + 0x538u);  // 0008AE41 mov eax, [esp+0x538]
    W32(c.edx + 0x4u, c.ecx);  // 0008AE48 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x53Cu);  // 0008AE4B mov ecx, [esp+0x53C]
    W32(c.edx + 0x8u, c.eax);  // 0008AE52 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x4A0u);  // 0008AE55 mov eax, [esp+0x4A0]
    W32(c.edx + 0xCu, c.ecx);  // 0008AE5C mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x4A4u);  // 0008AE5F mov ecx, [esp+0x4A4]
    c.edx = c.edi + 0x20u;  // 0008AE66 lea edx, [edi+0x20]
    W32(c.edx, c.eax);  // 0008AE69 mov [edx], eax
    c.eax = R32(c.esp + 0x4A8u);  // 0008AE6B mov eax, [esp+0x4A8]
    W32(c.edx + 0x4u, c.ecx);  // 0008AE72 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x4ACu);  // 0008AE75 mov ecx, [esp+0x4AC]
    W32(c.edx + 0x8u, c.eax);  // 0008AE7C mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 0008AE7F mov [edx+0x0C], ecx
    c.edx = R32(c.esp + 0x48u);  // 0008AE82 mov edx, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 0008AE86 mov ecx, [esp+0x38]
    Push(c, c.edx);  // 0008AE8A push edx
    c.eax = c.esp + 0x844u;  // 0008AE8B lea eax, [esp+0x844]
    c.xmm[0] = c.xmm[1];  // 0008AE92 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0008AE95 subss xmm0, xmm2
    Push(c, c.eax);  // 0008AE99 push eax
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0008AE9A movss [edi+0x30], xmm0
    W32(c.edi + 0x34u, c.xmm[1].u[0]);  // 0008AE9F movss [edi+0x34], xmm1
    W32(c.edi + 0x38u, c.xmm[1].u[0]);  // 0008AEA4 movss [edi+0x38], xmm1
    CallAt(c, 0x0001C5B0, 0x0008AEAE);  // 0008AEA9 call 0x0001C5B0
    c.ecx = R32(c.esp + 0x38u);  // 0008AEAE mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0008AEB2 push ecx
    c.edx = c.esp + 0x7C4u;  // 0008AEB3 lea edx, [esp+0x7C4]
    Push(c, c.edx);  // 0008AEBA push edx
    c.ecx = c.esi;  // 0008AEBB mov ecx, esi
    CallAt(c, 0x0001C5B0, 0x0008AEC2);  // 0008AEBD call 0x0001C5B0
    Push(c, c.esi);  // 0008AEC2 push esi
    c.eax = c.esp + 0x744u;  // 0008AEC3 lea eax, [esp+0x744]
    Push(c, c.eax);  // 0008AECA push eax
    c.ecx = c.edi;  // 0008AECB mov ecx, edi
    CallAt(c, 0x0001C5B0, 0x0008AED2);  // 0008AECD call 0x0001C5B0
    c.edx = R32(c.ebp + 0xCu);  // 0008AED2 mov edx, [ebp+0x0C]
    goto loc_0008AF0D;  // 0008AED5 jmp 0x0008AF0D
loc_0008AED7:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008AED7 mov al, byte ptr [ebx]
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x1u)));  // 0008AED9 mov cl, byte ptr [ebx+0x01]
    c.eax = (c.eax & 0xFF);  // 0008AEDC movzx eax, al
    c.ebx = c.ebx + 1u;  // 0008AEDF inc ebx
    c.eax = c.eax << 6u;  // 0008AEE0 shl eax, 0x06
    c.ecx = (c.ecx & 0xFF);  // 0008AEE3 movzx ecx, cl
    c.eax = c.eax + c.edx;  // 0008AEE6 add eax, edx
    Push(c, c.eax);  // 0008AEE8 push eax
    c.eax = c.esp + 0x744u;  // 0008AEE9 lea eax, [esp+0x744]
    c.ecx = c.ecx << 6u;  // 0008AEF0 shl ecx, 0x06
    Push(c, c.eax);  // 0008AEF3 push eax
    c.ecx = c.ecx + c.edx;  // 0008AEF4 add ecx, edx
    c.ebx = c.ebx + 1u;  // 0008AEF6 inc ebx
    CallAt(c, 0x0001C5B0, 0x0008AEFC);  // 0008AEF7 call 0x0001C5B0
    c.edx = R32(c.ebp + 0xCu);  // 0008AEFC mov edx, [ebp+0x0C]
    goto loc_0008AF0D;  // 0008AEFF jmp 0x0008AF0D
loc_0008AF01:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008AF01 mov al, byte ptr [ebx]
    c.ecx = (c.eax & 0xFF);  // 0008AF03 movzx ecx, al
    c.eax = R32(c.esi);  // 0008AF06 mov eax, [esi]
    c.ebx = c.ebx + 1u;  // 0008AF08 inc ebx
    c.eax = c.eax + c.ecx;  // 0008AF09 add eax, ecx
loc_0008AF0B:
    W32(c.esi, c.eax);  // 0008AF0B mov [esi], eax
loc_0008AF0D:
    if (c.ebx < R32(c.esp + 0x1B0u)) goto loc_00088780;  // 0008AF14 jb 0x00088780
loc_0008AF1A:
    c.edi = Pop(c);  // 0008AF1A pop edi
    c.esi = Pop(c);  // 0008AF1B pop esi
    c.ebx = Pop(c);  // 0008AF1C pop ebx
    c.esp = c.ebp;  // 0008AF1D mov esp, ebp
    c.ebp = Pop(c);  // 0008AF1F pop ebp
    return Ret(c, 0xC);  // 0008AF20 ret 0x0C
}

// NAL_StreamedAnim_Update (0008E630): (ecx the streamed animation, stack the time and flags; ret 4) a streamed animation's reads kept ahead of the sound clock: a finished read's block passed on, the next one asked for (NAL_StreamedAnim_RequestNext), an error or a stop dealt with (File_AbortRequest), and the clip put in the cache when its first block is there
void NAL_StreamedAnim_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 0008E630 sub esp, 0x18
    Push(c, c.ebp);  // 0008E633 push ebp
    c.ebp = c.ecx;  // 0008E634 mov ebp, ecx
    c.eax = R32(c.ebp + 0x1Cu);  // 0008E636 mov eax, [ebp+0x1C]
    if (c.eax > 0x6u) goto loc_0008ED02;  // 0008E63C jnbe 0x0008ED02
    Push(c, c.ebx);  // 0008E642 push ebx
    Push(c, c.esi);  // 0008E643 push esi
    Push(c, c.edi);  // 0008E644 push edi
    switch (R32(c.eax * 4 + 0x8ED0Cu)) {  // 0008E645 jmp [eax*4+0x8ED0C]
    case 0x8E64Cu: goto loc_0008E64C;
    case 0x8E6C1u: goto loc_0008E6C1;
    case 0x8E768u: goto loc_0008E768;
    case 0x8E79Cu: goto loc_0008E79C;
    case 0x8E899u: goto loc_0008E899;
    case 0x8ECFFu: goto loc_0008ECFF;
    case 0x8E8F9u: goto loc_0008E8F9;
    default: return Jump(c, R32(c.eax * 4 + 0x8ED0Cu));
    }
loc_0008E64C:
    c.ecx = R32(c.ebp + 0x28u);  // 0008E64C mov ecx, [ebp+0x28]
    c.eax = c.esp + 0x1Cu;  // 0008E64F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0008E653 push eax
    Push(c, c.ecx);  // 0008E654 push ecx
    CallAt(c, 0x000C9390, 0x0008E65A);  // 0008E655 call 0x000C9390
    c.esp = c.esp + 0x4u;  // 0008E65A add esp, 0x04
    Push(c, c.eax);  // 0008E65D push eax
    CallAt(c, 0x000C9940, 0x0008E663);  // 0008E65E call 0x000C9940
    c.ecx = R32(c.esp + 0x28u);  // 0008E663 mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x24u);  // 0008E667 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0008E66B add esp, 0x08
    if (c.eax <= c.ecx) c.eax = c.ecx;  // 0008E670 cmovbe eax, ecx
    c.ecx = R32(c.esp + 0x24u);  // 0008E673 mov ecx, [esp+0x24]
    if (c.eax > c.ecx) c.ecx = c.eax;  // 0008E679 cmovnbe ecx, eax
    c.eax = c.ecx - 0x1u;  // 0008E67C lea eax, [ecx-0x01]
    c.eax = ~c.eax;  // 0008E67F not eax
    c.edx = c.ecx + 0x4Fu;  // 0008E681 lea edx, [ecx+0x4F]
    Push(c, 0x0u);  // 0008E684 push 0x00
    c.eax = c.eax & c.edx;  // 0008E686 and eax, edx
    Push(c, c.ecx);  // 0008E688 push ecx
    Push(c, c.eax);  // 0008E689 push eax
    W32(c.ebp + 0x34u, c.ecx);  // 0008E68A mov [ebp+0x34], ecx
    W32(c.ebp + 0x30u, c.eax);  // 0008E68D mov [ebp+0x30], eax
    CallAt(c, 0x00093950, 0x0008E695);  // 0008E690 call 0x00093950
    c.ecx = R32(c.ebp + 0x30u);  // 0008E695 mov ecx, [ebp+0x30]
    c.edx = R32(c.ebp + 0x58u);  // 0008E698 mov edx, [ebp+0x58]
    Push(c, c.ecx);  // 0008E69B push ecx
    Push(c, c.eax);  // 0008E69C push eax
    W32(c.ebp + 0x2Cu, c.eax);  // 0008E69D mov [ebp+0x2C], eax
    c.eax = R32(c.ebp + 0x28u);  // 0008E6A0 mov eax, [ebp+0x28]
    Push(c, c.edx);  // 0008E6A3 push edx
    Push(c, c.eax);  // 0008E6A4 push eax
    CallAt(c, 0x000CAED0, 0x0008E6AA);  // 0008E6A5 call 0x000CAED0
    c.esp = c.esp + 0x1Cu;  // 0008E6AA add esp, 0x1C
    c.edi = Pop(c);  // 0008E6AD pop edi
    c.esi = Pop(c);  // 0008E6AE pop esi
    c.ebx = Pop(c);  // 0008E6AF pop ebx
    W32(c.ebp + 0x6Cu, c.eax);  // 0008E6B0 mov [ebp+0x6C], eax
    W32(c.ebp + 0x1Cu, 0x1u);  // 0008E6B3 mov dword ptr [ebp+0x1C], 0x01
    c.ebp = Pop(c);  // 0008E6BA pop ebp
    c.esp = c.esp + 0x18u;  // 0008E6BB add esp, 0x18
    return Ret(c, 0x4);  // 0008E6BE ret 0x04
loc_0008E6C1:
    c.edx = R32(c.ebp + 0x6Cu);  // 0008E6C1 mov edx, [ebp+0x6C]
    c.ecx = c.esp + 0x1Cu;  // 0008E6C4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0008E6C8 push ecx
    Push(c, c.edx);  // 0008E6C9 push edx
    CallAt(c, 0x000C9EA0, 0x0008E6CF);  // 0008E6CA call 0x000C9EA0
    c.eax = R32(c.ebp + 0x6Cu);  // 0008E6CF mov eax, [ebp+0x6C]
    Push(c, c.eax);  // 0008E6D2 push eax
    CallAt(c, 0x000C9DB0, 0x0008E6D8);  // 0008E6D3 call 0x000C9DB0
    c.esp = c.esp + 0xCu;  // 0008E6D8 add esp, 0x0C
    if (c.eax == 0x4u) goto loc_0008ECFF;  // 0008E6DE jz 0x0008ECFF
    c.ecx = R32(c.ebp + 0x2Cu);  // 0008E6E4 mov ecx, [ebp+0x2C]
    c.ebx = R32(c.ecx + 0x34u);  // 0008E6E7 mov ebx, [ecx+0x34]
    if (int32_t(c.ebx) <= int32_t(R32(c.ebp + 0x30u))) goto loc_0008E78B;  // 0008E6ED jle 0x0008E78B
    c.eax = R32(c.ebp + 0x34u);  // 0008E6F3 mov eax, [ebp+0x34]
    c.edx = c.eax - 0x1u;  // 0008E6F6 lea edx, [eax-0x01]
    c.ebx = c.ebx + c.eax * 1 + 0x3u;  // 0008E6F9 lea ebx, [ebx+eax*1+0x03]
    c.edx = ~c.edx;  // 0008E6FD not edx
    Push(c, 0x0u);  // 0008E6FF push 0x00
    c.ebx = c.ebx & c.edx;  // 0008E701 and ebx, edx
    Push(c, c.eax);  // 0008E703 push eax
    Push(c, c.ebx);  // 0008E704 push ebx
    CallAt(c, 0x00093950, 0x0008E70A);  // 0008E705 call 0x00093950
    c.ecx = R32(c.ebp + 0x30u);  // 0008E70A mov ecx, [ebp+0x30]
    c.esi = R32(c.ebp + 0x2Cu);  // 0008E70D mov esi, [ebp+0x2C]
    c.edi = c.eax;  // 0008E710 mov edi, eax
    W32(c.esp + 0x38u, c.eax);  // 0008E712 mov [esp+0x38], eax
    c.eax = c.ecx;  // 0008E716 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0008E718 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0008E71B rep movsd
    c.ecx = c.eax;  // 0008E71D mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0008E71F and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008E722 rep movsb
    c.ecx = R32(c.ebp + 0x2Cu);  // 0008E724 mov ecx, [ebp+0x2C]
    Push(c, c.ecx);  // 0008E727 push ecx
    CallAt(c, 0x000939B0, 0x0008E72D);  // 0008E728 call 0x000939B0
    c.eax = R32(c.ebp + 0x30u);  // 0008E72D mov eax, [ebp+0x30]
    c.ecx = R32(c.esp + 0x3Cu);  // 0008E730 mov ecx, [esp+0x3C]
    c.edx = c.ebx;  // 0008E734 mov edx, ebx
    c.edx = c.edx - c.eax;  // 0008E736 sub edx, eax
    Push(c, c.edx);  // 0008E738 push edx
    c.edx = R32(c.ebp + 0x58u);  // 0008E739 mov edx, [ebp+0x58]
    W32(c.ebp + 0x2Cu, c.ecx);  // 0008E73C mov [ebp+0x2C], ecx
    c.ecx = c.ecx + c.eax;  // 0008E73F add ecx, eax
    Push(c, c.ecx);  // 0008E741 push ecx
    c.edx = c.edx + c.eax;  // 0008E742 add edx, eax
    c.eax = R32(c.ebp + 0x28u);  // 0008E744 mov eax, [ebp+0x28]
    Push(c, c.edx);  // 0008E747 push edx
    Push(c, c.eax);  // 0008E748 push eax
    CallAt(c, 0x000CAED0, 0x0008E74E);  // 0008E749 call 0x000CAED0
    c.esp = c.esp + 0x20u;  // 0008E74E add esp, 0x20
    c.edi = Pop(c);  // 0008E751 pop edi
    c.esi = Pop(c);  // 0008E752 pop esi
    W32(c.ebp + 0x30u, c.ebx);  // 0008E753 mov [ebp+0x30], ebx
    c.ebx = Pop(c);  // 0008E756 pop ebx
    W32(c.ebp + 0x6Cu, c.eax);  // 0008E757 mov [ebp+0x6C], eax
    W32(c.ebp + 0x1Cu, 0x2u);  // 0008E75A mov dword ptr [ebp+0x1C], 0x02
    c.ebp = Pop(c);  // 0008E761 pop ebp
    c.esp = c.esp + 0x18u;  // 0008E762 add esp, 0x18
    return Ret(c, 0x4);  // 0008E765 ret 0x04
loc_0008E768:
    c.edx = R32(c.ebp + 0x6Cu);  // 0008E768 mov edx, [ebp+0x6C]
    c.ecx = c.esp + 0x1Cu;  // 0008E76B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0008E76F push ecx
    Push(c, c.edx);  // 0008E770 push edx
    CallAt(c, 0x000C9EA0, 0x0008E776);  // 0008E771 call 0x000C9EA0
    c.eax = R32(c.ebp + 0x6Cu);  // 0008E776 mov eax, [ebp+0x6C]
    Push(c, c.eax);  // 0008E779 push eax
    CallAt(c, 0x000C9DB0, 0x0008E77F);  // 0008E77A call 0x000C9DB0
    c.esp = c.esp + 0xCu;  // 0008E77F add esp, 0x0C
    if (c.eax == 0x4u) goto loc_0008ECFF;  // 0008E785 jz 0x0008ECFF
loc_0008E78B:
    c.edi = Pop(c);  // 0008E78B pop edi
    c.esi = Pop(c);  // 0008E78C pop esi
    c.ebx = Pop(c);  // 0008E78D pop ebx
    W32(c.ebp + 0x1Cu, 0x3u);  // 0008E78E mov dword ptr [ebp+0x1C], 0x03
    c.ebp = Pop(c);  // 0008E795 pop ebp
    c.esp = c.esp + 0x18u;  // 0008E796 add esp, 0x18
    return Ret(c, 0x4);  // 0008E799 ret 0x04
loc_0008E79C:
    c.ecx = R32(c.ebp + 0x2Cu);  // 0008E79C mov ecx, [ebp+0x2C]
    c.edx = R32(c.ecx + 0x34u);  // 0008E79F mov edx, [ecx+0x34]
    Push(c, 0x0u);  // 0008E7A2 push 0x00
    c.ebx = 0x4u;  // 0008E7A4 mov ebx, 0x04
    Push(c, c.ebx);  // 0008E7A9 push ebx
    Push(c, c.edx);  // 0008E7AA push edx
    CallAt(c, 0x00093950, 0x0008E7B0);  // 0008E7AB call 0x00093950
    c.esi = R32(c.ebp + 0x2Cu);  // 0008E7B0 mov esi, [ebp+0x2C]
    W32(c.ebp + 0x4u, c.eax);  // 0008E7B3 mov [ebp+0x04], eax
    c.ecx = R32(c.esi + 0x34u);  // 0008E7B6 mov ecx, [esi+0x34]
    c.edi = c.eax;  // 0008E7B9 mov edi, eax
    c.eax = c.ecx;  // 0008E7BB mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0008E7BD shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0008E7C0 rep movsd
    c.ecx = c.eax;  // 0008E7C2 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0008E7C4 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008E7C7 rep movsb
    c.edx = R32(c.ebp + 0x4u);  // 0008E7C9 mov edx, [ebp+0x04]
    c.eax = R32(c.edx + 0x38u);  // 0008E7CC mov eax, [edx+0x38]
    c.ecx = R32(c.ebp + 0x34u);  // 0008E7CF mov ecx, [ebp+0x34]
    c.esi = c.eax + c.ecx * 1 - 0x1u;  // 0008E7D2 lea esi, [eax+ecx*1-0x01]
    c.eax = R32(c.ebp + 0x44u);  // 0008E7D6 mov eax, [ebp+0x44]
    c.edx = c.ecx - 0x1u;  // 0008E7D9 lea edx, [ecx-0x01]
    c.edx = ~c.edx;  // 0008E7DC not edx
    c.esi = c.esi & c.edx;  // 0008E7DE and esi, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008E7E0 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x8E7E1, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x8E7E1, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x8E7E1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0008E7E1 idiv esi
    c.esp = c.esp + 0xCu;  // 0008E7E3 add esp, 0x0C
    W32(c.ebp + 0x3Cu, c.esi);  // 0008E7E6 mov [ebp+0x3C], esi
    c.eax = c.eax & 0xFFFFFFFEu;  // 0008E7E9 and eax, 0xFFFFFFFE
    ua = c.eax; ub = c.ebx;
    W32(c.ebp + 0x40u, c.eax);  // 0008E7EE mov [ebp+0x40], eax
    if (int32_t(ua) < int32_t(ub)) {  // 0008E7F1 jnl 0x0008E7F6
        W32(c.ebp + 0x40u, c.ebx);  // 0008E7F3 mov [ebp+0x40], ebx
    }
    c.eax = R32(c.ebp + 0x40u);  // 0008E7F6 mov eax, [ebp+0x40]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008E7F9 cdq
    c.eax = c.eax - c.edx;  // 0008E7FA sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0008E7FC sar eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x3Cu)));  // 0008E7FE imul eax, [ebp+0x3C]
    Push(c, 0x0u);  // 0008E802 push 0x00
    W32(c.ebp + 0x44u, c.eax);  // 0008E804 mov [ebp+0x44], eax
    Push(c, c.ecx);  // 0008E807 push ecx
    c.eax = c.eax + c.eax;  // 0008E808 add eax, eax
    Push(c, c.eax);  // 0008E80A push eax
    CallAt(c, 0x00093950, 0x0008E810);  // 0008E80B call 0x00093950
    c.ecx = R32(c.ebp + 0x44u);  // 0008E810 mov ecx, [ebp+0x44]
    c.edx = uint32_t(R8(c.ebp + 0x78u));  // 0008E813 movzx edx, byte ptr [ebp+0x78]
    c.esi = R32(c.ebp + 0x2Cu);  // 0008E817 mov esi, [ebp+0x2C]
    c.ecx = c.ecx + c.eax;  // 0008E81A add ecx, eax
    W32(c.ebp + 0x4Cu, c.ecx);  // 0008E81C mov [ebp+0x4C], ecx
    c.ecx = R32(c.ebp + 0x30u);  // 0008E81F mov ecx, [ebp+0x30]
    W32(c.ebp + 0x48u, c.eax);  // 0008E822 mov [ebp+0x48], eax
    c.eax = c.ecx;  // 0008E825 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0008E827 shr ecx, 0x02
    W32(c.ebp + 0x50u, 0x0u);  // 0008E82A mov dword ptr [ebp+0x50], 0x00
    c.edi = R32(c.ebp + c.edx * 4 + 0x48u);  // 0008E831 mov edi, [ebp+edx*4+0x48]
    x86_rep_movs(c, kernel::g_base, 4);  // 0008E835 rep movsd
    c.ecx = c.eax;  // 0008E837 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0008E839 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008E83C rep movsb
    c.ecx = R32(c.ebp + 0x2Cu);  // 0008E83E mov ecx, [ebp+0x2C]
    Push(c, c.ecx);  // 0008E841 push ecx
    CallAt(c, 0x000939B0, 0x0008E847);  // 0008E842 call 0x000939B0
    c.eax = R32(c.ebp + 0x30u);  // 0008E847 mov eax, [ebp+0x30]
    c.ecx = R32(c.ebp + 0x44u);  // 0008E84A mov ecx, [ebp+0x44]
    c.edx = uint32_t(R8(c.ebp + 0x79u));  // 0008E84D movzx edx, byte ptr [ebp+0x79]
    c.ecx = c.ecx - c.eax;  // 0008E851 sub ecx, eax
    Push(c, c.ecx);  // 0008E853 push ecx
    W32(c.ebp + 0x5Cu, c.eax);  // 0008E854 mov [ebp+0x5C], eax
    W32(c.ebp + 0x68u, c.ecx);  // 0008E857 mov [ebp+0x68], ecx
    c.ecx = R32(c.ebp + c.edx * 4 + 0x48u);  // 0008E85A mov ecx, [ebp+edx*4+0x48]
    c.edx = R32(c.ebp + 0x58u);  // 0008E85E mov edx, [ebp+0x58]
    c.ecx = c.ecx + c.eax;  // 0008E861 add ecx, eax
    Push(c, c.ecx);  // 0008E863 push ecx
    c.edx = c.edx + c.eax;  // 0008E864 add edx, eax
    c.eax = R32(c.ebp + 0x28u);  // 0008E866 mov eax, [ebp+0x28]
    Push(c, c.edx);  // 0008E869 push edx
    Push(c, c.eax);  // 0008E86A push eax
    CallAt(c, 0x000CAED0, 0x0008E870);  // 0008E86B call 0x000CAED0
    c.ecx = R32(c.ebp + 0x4u);  // 0008E870 mov ecx, [ebp+0x04]
    c.edx = uint32_t(R8(c.ebp + 0x78u));  // 0008E873 movzx edx, byte ptr [ebp+0x78]
    c.esp = c.esp + 0x20u;  // 0008E877 add esp, 0x20
    W32(c.ebp + 0x6Cu, c.eax);  // 0008E87A mov [ebp+0x6C], eax
    c.eax = R32(c.ecx + 0x34u);  // 0008E87D mov eax, [ecx+0x34]
    c.edi = Pop(c);  // 0008E880 pop edi
    W32(c.ebp + 0x60u, c.eax);  // 0008E881 mov [ebp+0x60], eax
    c.ecx = R32(c.ebp + c.edx * 4 + 0x48u);  // 0008E884 mov ecx, [ebp+edx*4+0x48]
    c.esi = Pop(c);  // 0008E888 pop esi
    W32(c.ebp + 0x1Cu, c.ebx);  // 0008E889 mov [ebp+0x1C], ebx
    c.ecx = c.ecx + c.eax;  // 0008E88C add ecx, eax
    c.ebx = Pop(c);  // 0008E88E pop ebx
    W32(c.ebp + 0x18u, c.ecx);  // 0008E88F mov [ebp+0x18], ecx
    c.ebp = Pop(c);  // 0008E892 pop ebp
    c.esp = c.esp + 0x18u;  // 0008E893 add esp, 0x18
    return Ret(c, 0x4);  // 0008E896 ret 0x04
loc_0008E899:
    c.eax = R32(c.ebp + 0x6Cu);  // 0008E899 mov eax, [ebp+0x6C]
    c.edx = c.esp + 0x1Cu;  // 0008E89C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0008E8A0 push edx
    Push(c, c.eax);  // 0008E8A1 push eax
    CallAt(c, 0x000C9EA0, 0x0008E8A7);  // 0008E8A2 call 0x000C9EA0
    c.ecx = uint32_t(R8(c.ebp + 0x78u));  // 0008E8A7 movzx ecx, byte ptr [ebp+0x78]
    c.eax = R32(c.ebp + c.ecx * 4 + 0x50u);  // 0008E8AB mov eax, [ebp+ecx*4+0x50]
    c.esi = R32(c.esp + 0x24u);  // 0008E8AF mov esi, [esp+0x24]
    c.edx = R32(c.ebp + 0x5Cu);  // 0008E8B3 mov edx, [ebp+0x5C]
    c.ecx = R32(c.ebp + 0x60u);  // 0008E8B6 mov ecx, [ebp+0x60]
    c.edx = c.edx + c.esi;  // 0008E8B9 add edx, esi
    c.esi = c.eax + c.ecx * 1 + 0xCu;  // 0008E8BB lea esi, [eax+ecx*1+0x0C]
    c.esp = c.esp + 0x8u;  // 0008E8BF add esp, 0x08
    if (int32_t(c.edx) >= int32_t(c.esi)) {  // 0008E8C4 jl 0x0008E8D3
        c.esi = R32(c.ebp + 0x18u);  // 0008E8C6 mov esi, [ebp+0x18]
        c.esi = R32(c.esi);  // 0008E8C9 mov esi, [esi]
        c.esi = c.esi + c.eax;  // 0008E8CB add esi, eax
        c.esi = c.esi + c.ecx;  // 0008E8CD add esi, ecx
        if (int32_t(c.edx) >= int32_t(c.esi)) goto loc_0008E8E8;  // 0008E8D1 jnl 0x0008E8E8
    }
    c.eax = R32(c.ebp + 0x6Cu);  // 0008E8D3 mov eax, [ebp+0x6C]
    Push(c, c.eax);  // 0008E8D6 push eax
    CallAt(c, 0x000C9DB0, 0x0008E8DC);  // 0008E8D7 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 0008E8DC add esp, 0x04
    if (c.eax == 0x4u) goto loc_0008ECFF;  // 0008E8E2 jz 0x0008ECFF
loc_0008E8E8:
    c.edi = Pop(c);  // 0008E8E8 pop edi
    c.esi = Pop(c);  // 0008E8E9 pop esi
    c.ebx = Pop(c);  // 0008E8EA pop ebx
    W32(c.ebp + 0x1Cu, 0x5u);  // 0008E8EB mov dword ptr [ebp+0x1C], 0x05
    c.ebp = Pop(c);  // 0008E8F2 pop ebp
    c.esp = c.esp + 0x18u;  // 0008E8F3 add esp, 0x18
    return Ret(c, 0x4);  // 0008E8F6 ret 0x04
loc_0008E8F9:
    c.eax = R32(c.ebp + 0x4u);  // 0008E8F9 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0008E8FC mov ecx, [eax+0x04]
    c.ecx = c.ecx >> 1u;  // 0008E8FF shr ecx, 0x01
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_0008E915;  // 0008E904 jnz 0x0008E915
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0008E906 movss xmm0, dword ptr [ebp+0x10]
    if (c.xmm[0].f[0] >= F(c.eax + 0x3Cu)) goto loc_0008ECFF;  // 0008E90F jnb 0x0008ECFF
loc_0008E915:
    c.ecx = c.ebp;  // 0008E915 mov ecx, ebp
    CallAt(c, 0x0008E560, 0x0008E91C);  // 0008E917 call 0x0008E560
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0008E91C movss xmm0, dword ptr [ebp+0x10]
    c.edx = R32(c.ebp + 0x18u);  // 0008E921 mov edx, [ebp+0x18]
    c.eax = R32(c.edx + 0x8u);  // 0008E924 mov eax, [edx+0x08]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0008E927 movss xmm1, dword ptr [esp+0x2C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0008E92D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 0008E933 movss xmm0, dword ptr [ebp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0008E938 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x38u));  // 0008E93E movss xmm0, dword ptr [eax+0x38]
    c.xmm[2] = c.xmm[1];  // 0008E943 movaps xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x14u));  // 0008E946 addss xmm2, [ebp+0x14]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0008E94E movss [esp+0x10], xmm0
    if (!(fa >= fb)) goto loc_0008EC70;  // 0008E954 jb 0x0008EC70
    // 0008E95A lea ebx, [ebx] (filler)
loc_0008E960:
    c.eax = R32(c.ebp + 0x6Cu);  // 0008E960 mov eax, [ebp+0x6C]
    if (c.eax == 0xFFFFFFFFu) goto loc_0008E9BA;  // 0008E966 jz 0x0008E9BA
    c.ecx = c.esp + 0x1Cu;  // 0008E968 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0008E96C push ecx
    Push(c, c.eax);  // 0008E96D push eax
    CallAt(c, 0x000C9EA0, 0x0008E973);  // 0008E96E call 0x000C9EA0
    c.edx = R32(c.ebp + 0x18u);  // 0008E973 mov edx, [ebp+0x18]
    c.ecx = R32(c.edx);  // 0008E976 mov ecx, [edx]
    c.esp = c.esp + 0x8u;  // 0008E978 add esp, 0x08
    if (c.ecx != 0) {  // 0008E97D jz 0x0008E98E
        c.eax = uint32_t(R8(c.ebp + 0x78u));  // 0008E97F movzx eax, byte ptr [ebp+0x78]
        c.eax = R32(c.ebp + c.eax * 4 + 0x50u);  // 0008E983 mov eax, [ebp+eax*4+0x50]
        c.eax = c.eax + R32(c.ebp + 0x60u);  // 0008E987 add eax, [ebp+0x60]
        c.eax = c.eax + c.ecx;  // 0008E98A add eax, ecx
        goto loc_0008E991;  // 0008E98C jmp 0x0008E991
    }
    c.eax = R32(c.ebp + 0x70u);  // 0008E98E mov eax, [ebp+0x70]
loc_0008E991:
    c.ecx = R32(c.ebp + 0x5Cu);  // 0008E991 mov ecx, [ebp+0x5C]
    c.ecx = c.ecx + R32(c.esp + 0x1Cu);  // 0008E994 add ecx, [esp+0x1C]
    if (int32_t(c.ecx) >= int32_t(c.eax)) {  // 0008E99A jl 0x0008E9AC
        c.edx = R32(c.ebp + 0x6Cu);  // 0008E99C mov edx, [ebp+0x6C]
        Push(c, c.edx);  // 0008E99F push edx
        CallAt(c, 0x000C9DB0, 0x0008E9A5);  // 0008E9A0 call 0x000C9DB0
        c.esp = c.esp + 0x4u;  // 0008E9A5 add esp, 0x04
        if (c.eax == 0) goto loc_0008E9BA;  // 0008E9AA jz 0x0008E9BA
    }
    c.ecx = c.ebp;  // 0008E9AC mov ecx, ebp
    CallAt(c, 0x0008E560, 0x0008E9B3);  // 0008E9AE call 0x0008E560
    CallAt(c, 0x000CA690, 0x0008E9B8);  // 0008E9B3 call 0x000CA690
    goto loc_0008E960;  // 0008E9B8 jmp 0x0008E960
loc_0008E9BA:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0008E9BA movss xmm1, dword ptr [esp+0x10]
    c.esi = R32(c.ebp + 0x8u);  // 0008E9C0 mov esi, [ebp+0x08]
    c.xmm[0] = c.xmm[1];  // 0008E9C3 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x14u);  // 0008E9C6 subss xmm0, [ebp+0x14]
    c.xmm[2] = c.xmm[0];  // 0008E9CB movaps xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x10u));  // 0008E9CE addss xmm2, [ebp+0x10]
    W32(c.ebp + 0x10u, c.xmm[2].u[0]);  // 0008E9D3 movss [ebp+0x10], xmm2
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0008E9D8 movss xmm2, dword ptr [esp+0x2C]
    c.ebx = 0u;  // 0008E9DE xor ebx, ebx
    ua = c.esi; ub = c.ebx;
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0008E9E2 subss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 0008E9E6 movaps xmm0, xmm2
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0008E9E9 movss [esp+0x2C], xmm0
    W32(c.ebp + 0x14u, c.xmm[1].u[0]);  // 0008E9EF movss [ebp+0x14], xmm1
    if (ua == ub) goto loc_0008EA4A;  // 0008E9F4 jz 0x0008EA4A
    c.edi = R32(c.esp + 0x14u);  // 0008E9F6 mov edi, [esp+0x14]
    // 0008E9FA lea ebx, [ebx] (filler)
loc_0008EA00:
    c.ecx = R32(c.esi);  // 0008EA00 mov ecx, [esi]
    if (c.ecx != c.ebx) {  // 0008EA04 jz 0x0008EA3D
        if (R32(c.esi + 0x8u) == c.ebx) {  // 0008EA09 jnz 0x0008EA16
            c.edx = R32(c.esi + 0x4u);  // 0008EA0B mov edx, [esi+0x04]
            c.eax = R32(c.ecx);  // 0008EA0E mov eax, [ecx]
            Push(c, c.edx);  // 0008EA10 push edx
            CallAt(c, R32(c.eax), 0x0008EA13);  // 0008EA11 call [eax]
            W32(c.esi + 0x8u, c.eax);  // 0008EA13 mov [esi+0x08], eax
        }
        c.edx = R32(c.ebp + 0x10u);  // 0008EA16 mov edx, [ebp+0x10]
        c.ecx = R32(c.esi);  // 0008EA19 mov ecx, [esi]
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0008EA1B movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 0008EA21 divss xmm0, [esp+0x10]
        c.eax = R32(c.ecx);  // 0008EA27 mov eax, [ecx]
        Push(c, c.edi);  // 0008EA29 push edi
        Push(c, c.edx);  // 0008EA2A push edx
        c.edx = R32(c.esi + 0x8u);  // 0008EA2B mov edx, [esi+0x08]
        Push(c, c.ecx);  // 0008EA2E push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0008EA2F movss [esp], xmm0
        Push(c, 0x3F800000u);  // 0008EA34 push 0x3F800000
        Push(c, c.edx);  // 0008EA39 push edx
        CallAt(c, R32(c.eax + 0x4u), 0x0008EA3D);  // 0008EA3A call [eax+0x04]
    }
    c.esi = R32(c.esi + 0xCu);  // 0008EA3D mov esi, [esi+0x0C]
    if (c.esi != c.ebx) goto loc_0008EA00;  // 0008EA42 jnz 0x0008EA00
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0008EA44 movss xmm0, dword ptr [esp+0x2C]
loc_0008EA4A:
    c.xmm[1] = X86Xmm{};  // 0008EA4A xorps xmm1, xmm1
    c.eax = R32(c.ebp + 0x18u);  // 0008EA4D mov eax, [ebp+0x18]
    W32(c.ebp + 0x14u, c.xmm[1].u[0]);  // 0008EA50 movss [ebp+0x14], xmm1
    c.eax = R32(c.eax);  // 0008EA55 mov eax, [eax]
    if (c.eax == c.ebx) goto loc_0008EAF2;  // 0008EA59 jz 0x0008EAF2
    c.edx = R32(c.ebp + 0x60u);  // 0008EA5F mov edx, [ebp+0x60]
    c.ecx = R32(c.ebp + 0x44u);  // 0008EA62 mov ecx, [ebp+0x44]
    c.edx = c.edx + c.eax;  // 0008EA65 add edx, eax
    c.eax = c.edx;  // 0008EA67 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.ebp + 0x60u, c.edx);  // 0008EA6B mov [ebp+0x60], edx
    if (int32_t(ua) >= int32_t(ub)) {  // 0008EA6E jl 0x0008EA81
        SetLow8(c.edx, uint32_t(R8(c.ebp + 0x78u)));  // 0008EA70 mov dl, byte ptr [ebp+0x78]
        c.eax = R32(c.ebp + 0x3Cu);  // 0008EA73 mov eax, [ebp+0x3C]
        SetLow8(c.edx, (c.edx & 0xFF) ^ 0x1u);  // 0008EA76 xor dl, 0x01
        W8(c.ebp + 0x78u, uint8_t((c.edx & 0xFF)));  // 0008EA79 mov byte ptr [ebp+0x78], dl
        goto loc_0008EBA6;  // 0008EA7C jmp 0x0008EBA6
    }
    c.edi = uint32_t(R8(c.ebp + 0x78u));  // 0008EA81 movzx edi, byte ptr [ebp+0x78]
    c.ecx = R32(c.ebp + c.edi * 4 + 0x48u);  // 0008EA85 mov ecx, [ebp+edi*4+0x48]
    c.eax = c.eax + c.ecx;  // 0008EA89 add eax, ecx
    W32(c.ebp + 0x18u, c.eax);  // 0008EA8B mov [ebp+0x18], eax
    c.ecx = R32(c.eax);  // 0008EA8E mov ecx, [eax]
    if (c.ecx != c.ebx) {  // 0008EA92 jz 0x0008EA9B
        c.eax = R32(c.ebp + 0x60u);  // 0008EA94 mov eax, [ebp+0x60]
        c.eax = c.eax + c.ecx;  // 0008EA97 add eax, ecx
        goto loc_0008EAA2;  // 0008EA99 jmp 0x0008EAA2
    }
    c.eax = R32(c.ebp + 0x70u);  // 0008EA9B mov eax, [ebp+0x70]
    c.eax = c.eax - R32(c.ebp + c.edi * 4 + 0x50u);  // 0008EA9E sub eax, [ebp+edi*4+0x50]
loc_0008EAA2:
    if (int32_t(c.eax) <= int32_t(R32(c.ebp + 0x44u))) goto loc_0008EBB8;  // 0008EAA5 jle 0x0008EBB8
    c.eax = R32(c.ebp + 0x60u);  // 0008EAAB mov eax, [ebp+0x60]
    c.ecx = R32(c.ebp + 0x3Cu);  // 0008EAAE mov ecx, [ebp+0x3C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008EAB1 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x8EAB2, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x8EAB2, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x8EAB2, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0008EAB2 idiv ecx
    c.eax = R32(c.ebp + c.edi * 4 + 0x48u);  // 0008EAB4 mov eax, [ebp+edi*4+0x48]
    c.esi = R32(c.ebp + 0x60u);  // 0008EAB8 mov esi, [ebp+0x60]
    c.esi = c.esi + c.eax;  // 0008EABB add esi, eax
    c.edi = c.edi ^ 0x1u;  // 0008EABD xor edi, 0x01
    c.edi = R32(c.ebp + c.edi * 4 + 0x48u);  // 0008EAC0 mov edi, [ebp+edi*4+0x48]
    c.ecx = c.ecx - c.edx;  // 0008EAC4 sub ecx, edx
    c.eax = c.ecx;  // 0008EAC6 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0008EAC8 shr ecx, 0x02
    c.edi = c.edi + c.edx;  // 0008EACB add edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0008EACD rep movsd
    c.ecx = c.eax;  // 0008EACF mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0008EAD1 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008EAD4 rep movsb
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x78u)));  // 0008EAD6 mov al, byte ptr [ebp+0x78]
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0x1u);  // 0008EAD9 xor al, 0x01
    c.ecx = (c.eax & 0xFF);  // 0008EADB movzx ecx, al
    W8(c.ebp + 0x78u, uint8_t((c.eax & 0xFF)));  // 0008EADE mov byte ptr [ebp+0x78], al
    W32(c.ebp + 0x60u, c.edx);  // 0008EAE1 mov [ebp+0x60], edx
    c.eax = R32(c.ebp + c.ecx * 4 + 0x48u);  // 0008EAE4 mov eax, [ebp+ecx*4+0x48]
    c.eax = c.eax + c.edx;  // 0008EAE8 add eax, edx
    W32(c.ebp + 0x18u, c.eax);  // 0008EAEA mov [ebp+0x18], eax
    goto loc_0008EBB8;  // 0008EAED jmp 0x0008EBB8
loc_0008EAF2:
    c.ecx = R32(c.ebp + 0x4u);  // 0008EAF2 mov ecx, [ebp+0x04]
    if ((uint32_t(R8(c.ecx + 0x4u)) & 0x2u) == 0) goto loc_0008ECF5;  // 0008EAF9 jz 0x0008ECF5
    if (R32(c.ebp + 0x5Cu) == c.ebx) goto loc_0008EB9C;  // 0008EB02 jz 0x0008EB9C
    c.eax = R32(c.ebp + 0x6Cu);  // 0008EB08 mov eax, [ebp+0x6C]
    if (c.eax == 0xFFFFFFFFu) goto loc_0008EB9C;  // 0008EB0E jz 0x0008EB9C
    Push(c, c.eax);  // 0008EB14 push eax
    CallAt(c, 0x000CA0E0, 0x0008EB1A);  // 0008EB15 call 0x000CA0E0
    c.edx = R32(c.ebp + 0x6Cu);  // 0008EB1A mov edx, [ebp+0x6C]
    Push(c, c.edx);  // 0008EB1D push edx
    CallAt(c, 0x000C9DB0, 0x0008EB23);  // 0008EB1E call 0x000C9DB0
    c.esp = c.esp + 0x8u;  // 0008EB23 add esp, 0x08
    if (c.eax != 0x4u) goto loc_0008EB46;  // 0008EB29 jnz 0x0008EB46
    goto loc_0008EB30;  // 0008EB2B jmp 0x0008EB30
loc_0008EB30:
    CallAt(c, 0x000CA690, 0x0008EB35);  // 0008EB30 call 0x000CA690
    c.eax = R32(c.ebp + 0x6Cu);  // 0008EB35 mov eax, [ebp+0x6C]
    Push(c, c.eax);  // 0008EB38 push eax
    CallAt(c, 0x000C9DB0, 0x0008EB3E);  // 0008EB39 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 0008EB3E add esp, 0x04
    if (c.eax == 0x4u) goto loc_0008EB30;  // 0008EB44 jz 0x0008EB30
loc_0008EB46:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x78u)));  // 0008EB46 mov al, byte ptr [ebp+0x78]
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0x1u);  // 0008EB49 xor al, 0x01
    c.ecx = (c.eax & 0xFF);  // 0008EB4B movzx ecx, al
    W8(c.ebp + 0x79u, uint8_t((c.eax & 0xFF)));  // 0008EB4E mov byte ptr [ebp+0x79], al
    W32(c.ebp + 0x5Cu, c.ebx);  // 0008EB51 mov [ebp+0x5C], ebx
    W32(c.ebp + c.ecx * 4 + 0x50u, c.ebx);  // 0008EB54 mov [ebp+ecx*4+0x50], ebx
    c.eax = R32(c.ebp + 0x44u);  // 0008EB58 mov eax, [ebp+0x44]
    c.edx = uint32_t(R8(c.ebp + 0x79u));  // 0008EB5B movzx edx, byte ptr [ebp+0x79]
    c.ecx = R32(c.ebp + 0x58u);  // 0008EB5F mov ecx, [ebp+0x58]
    Push(c, c.eax);  // 0008EB62 push eax
    W32(c.ebp + 0x68u, c.eax);  // 0008EB63 mov [ebp+0x68], eax
    c.eax = R32(c.ebp + c.edx * 4 + 0x48u);  // 0008EB66 mov eax, [ebp+edx*4+0x48]
    c.edx = R32(c.ebp + 0x28u);  // 0008EB6A mov edx, [ebp+0x28]
    Push(c, c.eax);  // 0008EB6D push eax
    Push(c, c.ecx);  // 0008EB6E push ecx
    Push(c, c.edx);  // 0008EB6F push edx
    CallAt(c, 0x000CAED0, 0x0008EB75);  // 0008EB70 call 0x000CAED0
    Push(c, c.eax);  // 0008EB75 push eax
    W32(c.ebp + 0x6Cu, c.eax);  // 0008EB76 mov [ebp+0x6C], eax
    CallAt(c, 0x000C9DB0, 0x0008EB7E);  // 0008EB79 call 0x000C9DB0
    c.esp = c.esp + 0x14u;  // 0008EB7E add esp, 0x14
    if (c.eax != 0x4u) goto loc_0008EB9C;  // 0008EB84 jnz 0x0008EB9C
loc_0008EB86:
    CallAt(c, 0x000CA690, 0x0008EB8B);  // 0008EB86 call 0x000CA690
    c.eax = R32(c.ebp + 0x6Cu);  // 0008EB8B mov eax, [ebp+0x6C]
    Push(c, c.eax);  // 0008EB8E push eax
    CallAt(c, 0x000C9DB0, 0x0008EB94);  // 0008EB8F call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 0008EB94 add esp, 0x04
    if (c.eax == 0x4u) goto loc_0008EB86;  // 0008EB9A jz 0x0008EB86
loc_0008EB9C:
    W8(c.ebp + 0x78u, uint8_t(uint32_t(R8(c.ebp + 0x78u)) ^ 0x1u));  // 0008EB9C xor byte ptr [ebp+0x78], 0x01
    c.edx = R32(c.ebp + 0x4u);  // 0008EBA0 mov edx, [ebp+0x04]
    c.eax = R32(c.edx + 0x34u);  // 0008EBA3 mov eax, [edx+0x34]
loc_0008EBA6:
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x78u)));  // 0008EBA6 mov cl, byte ptr [ebp+0x78]
    c.ecx = (c.ecx & 0xFF);  // 0008EBA9 movzx ecx, cl
    W32(c.ebp + 0x60u, c.eax);  // 0008EBAC mov [ebp+0x60], eax
    c.edx = R32(c.ebp + c.ecx * 4 + 0x48u);  // 0008EBAF mov edx, [ebp+ecx*4+0x48]
    c.edx = c.edx + c.eax;  // 0008EBB3 add edx, eax
    W32(c.ebp + 0x18u, c.edx);  // 0008EBB5 mov [ebp+0x18], edx
loc_0008EBB8:
    c.eax = R32(c.ebp + 0x18u);  // 0008EBB8 mov eax, [ebp+0x18]
    c.ecx = R32(c.eax + 0x8u);  // 0008EBBB mov ecx, [eax+0x08]
    if (c.ecx == c.ebx) goto loc_0008EC12;  // 0008EBC0 jz 0x0008EC12
    c.ecx = c.ecx + c.eax;  // 0008EBC2 add ecx, eax
    W32(c.eax + 0x8u, c.ecx);  // 0008EBC4 mov [eax+0x08], ecx
    c.eax = R32(c.ebp + 0x18u);  // 0008EBC7 mov eax, [ebp+0x18]
    c.esi = R32(c.eax + 0x8u);  // 0008EBCA mov esi, [eax+0x08]
    if (c.esi == c.ebx) goto loc_0008EC12;  // 0008EBCF jz 0x0008EC12
loc_0008EBD1:
    c.eax = R32(c.esi + 0x4u);  // 0008EBD1 mov eax, [esi+0x04]
    if (c.eax != c.ebx) {  // 0008EBD6 jz 0x0008EBDD
        c.eax = c.eax + c.esi;  // 0008EBD8 add eax, esi
        W32(c.esi + 0x4u, c.eax);  // 0008EBDA mov [esi+0x04], eax
    }
    c.ecx = R32(c.esi + 0x28u);  // 0008EBDD mov ecx, [esi+0x28]
    c.edx = R32(c.ebp + 0x38u);  // 0008EBE0 mov edx, [ebp+0x38]
    c.eax = R32(c.edx + c.ecx * 4);  // 0008EBE3 mov eax, [edx+ecx*4]
    W32(c.esi + 0x30u, c.eax);  // 0008EBE6 mov [esi+0x30], eax
    c.eax = c.eax + 0x28u;  // 0008EBE9 add eax, 0x28
    Push(c, c.eax);  // 0008EBEC push eax
    c.ecx = 0x903FE0u;  // 0008EBED mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008EBF7);  // 0008EBF2 call 0x00093F10
    c.eax = R32(c.eax + 0x20u);  // 0008EBF7 mov eax, [eax+0x20]
    c.eax = R32(c.eax + 0x28u);  // 0008EBFA mov eax, [eax+0x28]
    c.ecx = c.esi;  // 0008EBFD mov ecx, esi
    W32(c.esi, c.eax);  // 0008EBFF mov [esi], eax
    CallAt(c, R32(c.eax + 0xCu), 0x0008EC04);  // 0008EC01 call [eax+0x0C]
    c.edx = R32(c.esi);  // 0008EC04 mov edx, [esi]
    c.ecx = c.esi;  // 0008EC06 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0008EC0B);  // 0008EC08 call [edx+0x04]
    c.esi = R32(c.esi + 0x4u);  // 0008EC0B mov esi, [esi+0x04]
    if (c.esi != c.ebx) goto loc_0008EBD1;  // 0008EC10 jnz 0x0008EBD1
loc_0008EC12:
    c.esi = R32(c.ebp + 0x8u);  // 0008EC12 mov esi, [ebp+0x08]
    ua = c.esi;
    c.eax = R32(c.ebp + 0x18u);  // 0008EC17 mov eax, [ebp+0x18]
    c.ebx = R32(c.eax + 0x8u);  // 0008EC1A mov ebx, [eax+0x08]
    if (ua == 0) goto loc_0008EC53;  // 0008EC1D jz 0x0008EC53
loc_0008EC20:
    c.ecx = R32(c.esi + 0x8u);  // 0008EC20 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 0008EC25 jz 0x0008EC37
        c.edx = R32(c.ecx);  // 0008EC27 mov edx, [ecx]
        c.edi = R32(c.ecx + 0x10u);  // 0008EC29 mov edi, [ecx+0x10]
        Push(c, 0x1u);  // 0008EC2C push 0x01
        CallAt(c, R32(c.edx), 0x0008EC30);  // 0008EC2E call [edx]
        c.eax = R32(c.edi);  // 0008EC30 mov eax, [edi]
        c.ecx = c.edi;  // 0008EC32 mov ecx, edi
        CallAt(c, R32(c.eax + 0x8u), 0x0008EC37);  // 0008EC34 call [eax+0x08]
    }
    Push(c, c.ebx);  // 0008EC37 push ebx
    W32(c.esi + 0x4u, c.ebx);  // 0008EC38 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, 0x0u);  // 0008EC3B mov dword ptr [esi+0x08], 0x00
    CallAt(c, 0x0008D9A0, 0x0008EC47);  // 0008EC42 call 0x0008D9A0
    c.esi = R32(c.esi + 0xCu);  // 0008EC47 mov esi, [esi+0x0C]
    c.esp = c.esp + 0x4u;  // 0008EC4A add esp, 0x04
    ua = c.esi;
    c.ebx = c.eax;  // 0008EC4F mov ebx, eax
    if (ua != 0) goto loc_0008EC20;  // 0008EC51 jnz 0x0008EC20
loc_0008EC53:
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0008EC53 movss xmm0, dword ptr [esp+0x2C]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) goto loc_0008E915;  // 0008EC60 jnbe 0x0008E915
    c.edi = Pop(c);  // 0008EC66 pop edi
    c.esi = Pop(c);  // 0008EC67 pop esi
    c.ebx = Pop(c);  // 0008EC68 pop ebx
    c.ebp = Pop(c);  // 0008EC69 pop ebp
    c.esp = c.esp + 0x18u;  // 0008EC6A add esp, 0x18
    return Ret(c, 0x4);  // 0008EC6D ret 0x04
loc_0008EC70:
    c.esi = R32(c.ebp + 0x8u);  // 0008EC70 mov esi, [ebp+0x08]
    ua = c.esi;
    c.xmm[0] = c.xmm[1];  // 0008EC75 movaps xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x10u));  // 0008EC78 addss xmm0, [ebp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebp + 0x14u));  // 0008EC7D addss xmm1, [ebp+0x14]
    W32(c.ebp + 0x10u, c.xmm[0].u[0]);  // 0008EC82 movss [ebp+0x10], xmm0
    W32(c.ebp + 0x14u, c.xmm[1].u[0]);  // 0008EC87 movss [ebp+0x14], xmm1
    if (ua == 0) goto loc_0008ECFF;  // 0008EC8C jz 0x0008ECFF
    c.edi = R32(c.esp + 0x14u);  // 0008EC8E mov edi, [esp+0x14]
loc_0008EC92:
    c.ecx = R32(c.esi);  // 0008EC92 mov ecx, [esi]
    if (c.ecx != 0) {  // 0008EC96 jz 0x0008ECE4
        c.eax = R32(c.esi + 0x8u);  // 0008EC98 mov eax, [esi+0x08]
        if (c.eax == 0) {  // 0008EC9D jnz 0x0008ECAA
            c.eax = R32(c.esi + 0x4u);  // 0008EC9F mov eax, [esi+0x04]
            c.edx = R32(c.ecx);  // 0008ECA2 mov edx, [ecx]
            Push(c, c.eax);  // 0008ECA4 push eax
            CallAt(c, R32(c.edx), 0x0008ECA7);  // 0008ECA5 call [edx]
            W32(c.esi + 0x8u, c.eax);  // 0008ECA7 mov [esi+0x08], eax
        }
        c.eax = R32(c.ebp + 0x10u);  // 0008ECAA mov eax, [ebp+0x10]
        LoadSS(c, 0, R32(0x83EB20u));  // 0008ECAD movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 0008ECB5 divss xmm0, [esp+0x10]
        c.ecx = R32(c.esi);  // 0008ECBB mov ecx, [esi]
        c.edx = R32(c.ecx);  // 0008ECBD mov edx, [ecx]
        Push(c, c.edi);  // 0008ECBF push edi
        Push(c, c.eax);  // 0008ECC0 push eax
        c.eax = R32(c.esi + 0x8u);  // 0008ECC1 mov eax, [esi+0x08]
        c.esp = c.esp - 0x8u;  // 0008ECC4 sub esp, 0x08
        c.xmm[1] = c.xmm[0];  // 0008ECC7 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 0008ECCA mulss xmm1, [esp+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0x14u));  // 0008ECD0 mulss xmm0, [ebp+0x14]
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0008ECD5 movss [esp+0x04], xmm1
        W32(c.esp, c.xmm[0].u[0]);  // 0008ECDB movss [esp], xmm0
        Push(c, c.eax);  // 0008ECE0 push eax
        CallAt(c, R32(c.edx + 0x4u), 0x0008ECE4);  // 0008ECE1 call [edx+0x04]
    }
    c.esi = R32(c.esi + 0xCu);  // 0008ECE4 mov esi, [esi+0x0C]
    if (c.esi != 0) goto loc_0008EC92;  // 0008ECE9 jnz 0x0008EC92
    c.edi = Pop(c);  // 0008ECEB pop edi
    c.esi = Pop(c);  // 0008ECEC pop esi
    c.ebx = Pop(c);  // 0008ECED pop ebx
    c.ebp = Pop(c);  // 0008ECEE pop ebp
    c.esp = c.esp + 0x18u;  // 0008ECEF add esp, 0x18
    return Ret(c, 0x4);  // 0008ECF2 ret 0x04
loc_0008ECF5:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x10u));  // 0008ECF5 addss xmm0, [ebp+0x10]
    W32(c.ebp + 0x10u, c.xmm[0].u[0]);  // 0008ECFA movss [ebp+0x10], xmm0
loc_0008ECFF:
    c.edi = Pop(c);  // 0008ECFF pop edi
    c.esi = Pop(c);  // 0008ED00 pop esi
    c.ebx = Pop(c);  // 0008ED01 pop ebx
loc_0008ED02:
    c.ebp = Pop(c);  // 0008ED02 pop ebp
    c.esp = c.esp + 0x18u;  // 0008ED03 add esp, 0x18
    return Ret(c, 0x4);  // 0008ED06 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000886F0) { decomp::NAL_GenericAnim_EvaluatePose(ctx); }
DECOMP_FUNC(0008E630) { decomp::NAL_StreamedAnim_Update(ctx); }
