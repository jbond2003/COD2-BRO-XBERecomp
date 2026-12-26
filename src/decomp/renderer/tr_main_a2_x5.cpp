// renderer/tr_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// R_SetupFog (002369C0)
// the fog of the frame's view (when on, 0x008db100) handed to the current scene: its start (0x0095f698), end
// (0x008db104), 0x0095f69c and half its density (0x008db108), then its color (0x008db10c..0x008db114). Returns the
// eax the game's code leaves: the fog switch when off, else the last call's
void R_SetupFog(X86Context& c) {
    c.eax = R32(0x8DB100u);  // 002369C0 mov eax, [0x008DB100]
    if (c.eax != 0) {  // 002369C7 jz 0x00236A14
        LoadSS(c, 0, R32(0x8DB108u));  // 002369C9 movss xmm0, dword ptr [0x008DB108]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002369D1 mulss xmm0, [0x0083EB24]
        c.eax = R32(0x95F69Cu);  // 002369D9 mov eax, [0x0095F69C]
        c.edx = R32(0x95F698u);  // 002369DE mov edx, [0x0095F698]
        Push(c, c.ecx);  // 002369E4 push ecx
        c.ecx = R32(0x8DB104u);  // 002369E5 mov ecx, [0x008DB104]
        W32(c.esp, c.xmm[0].u[0]);  // 002369EB movss [esp], xmm0
        Push(c, c.eax);  // 002369F0 push eax
        Push(c, c.ecx);  // 002369F1 push ecx
        Push(c, c.edx);  // 002369F2 push edx
        CallAt(c, 0x0005E4D0, 0x002369F8);  // 002369F3 call 0x0005E4D0
        c.eax = R32(0x8DB114u);  // 002369F8 mov eax, [0x008DB114]
        c.ecx = R32(0x8DB110u);  // 002369FD mov ecx, [0x008DB110]
        c.edx = R32(0x8DB10Cu);  // 00236A03 mov edx, [0x008DB10C]
        Push(c, c.eax);  // 00236A09 push eax
        Push(c, c.ecx);  // 00236A0A push ecx
        Push(c, c.edx);  // 00236A0B push edx
        CallAt(c, 0x0005EB60, 0x00236A11);  // 00236A0C call 0x0005EB60
        c.esp = c.esp + 0x1Cu;  // 00236A11 add esp, 0x1C
    }
    return Ret(c);  // 00236A14 ret
}

// R_SetupProjection (00236FB0)
// R_SetupProjection: the projection matrix (0x0095e4d4..0x0095e510) from the fields of view (0x0095e5f8 x,
// 0x0095e5f4 y); the far plane at 0x0095e514 (0x0083eb7c with bit 0 of 0x0095e600 set, else the far-plane cvar
// 0x0095e378's value, 0x0083eb78 for 0), the near value the cvar 0x0095e7e0 times 0x0083ec5c. Returns the near cvar
void R_SetupProjection(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95E600u)));  // 00236FB0 mov al, byte ptr [0x0095E600]
    c.xmm[0] = X86Xmm{};  // 00236FB5 xorps xmm0, xmm0
    c.esp = c.esp - 0x8u;  // 00236FB8 sub esp, 0x08
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00236FBD jz 0x00236FC9
        LoadSS(c, 1, R32(0x83EB7Cu));  // 00236FBF movss xmm1, dword ptr [0x0083EB7C]
        goto loc_00236FE7;  // 00236FC7 jmp 0x00236FE7
    }
    c.ecx = R32(0x95E378u);  // 00236FC9 mov ecx, [0x0095E378]
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 00236FCF movss xmm1, dword ptr [ecx+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00236FD7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00236FDB jnp 0x00236FDF
        goto loc_00236FE7;  // 00236FDD jmp 0x00236FE7
    }
    LoadSS(c, 1, R32(0x83EB78u));  // 00236FDF movss xmm1, dword ptr [0x0083EB78]
loc_00236FE7:
    x87_push(c, double(F(0x95E5F8u)));  // 00236FE7 fld [0x0095E5F8]
    c.eax = R32(0x95E7E0u);  // 00236FED mov eax, [0x0095E7E0]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00236FF2 fmul [0x0083ECF0]
    LoadSS(c, 3, R32(0x83EB20u));  // 00236FF8 movss xmm3, dword ptr [0x0083EB20]
    W32(0x95E514u, c.xmm[1].u[0]);  // 00237000 movss [0x0095E514], xmm1
    LoadSS(c, 4, R32(c.eax + 0x1Cu));  // 00237008 movss xmm4, dword ptr [eax+0x1C]
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 0023700D fptan
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EC5Cu));  // 0023700F mulss xmm4, [0x0083EC5C]
    c.xmm[2] = c.xmm[0];  // 00237017 movaps xmm2, xmm0
    c.xmm[1] = c.xmm[0];  // 0023701A movaps xmm1, xmm0
    W32(0x95E4E4u, c.xmm[0].u[0]);  // 0023701D movss [0x0095E4E4], xmm0
    W32(0x95E504u, c.xmm[0].u[0]);  // 00237025 movss [0x0095E504], xmm0
    W32(0x95E4D8u, c.xmm[0].u[0]);  // 0023702D movss [0x0095E4D8], xmm0
    W32(0x95E508u, c.xmm[0].u[0]);  // 00237035 movss [0x0095E508], xmm0
    W32(0x95E4DCu, c.xmm[0].u[0]);  // 0023703D movss [0x0095E4DC], xmm0
    W32(0x95E4ECu, c.xmm[0].u[0]);  // 00237045 movss [0x0095E4EC], xmm0
    W32(0x95E50Cu, c.xmm[4].u[0]);  // 0023704D movss [0x0095E50C], xmm4
    W32(0x95E4E0u, c.xmm[0].u[0]);  // 00237055 movss [0x0095E4E0], xmm0
    W32(0x95E4F0u, c.xmm[0].u[0]);  // 0023705D movss [0x0095E4F0], xmm0
    W32(0x95E510u, c.xmm[0].u[0]);  // 00237065 movss [0x0095E510], xmm0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0023706D fstp st0
    FstpF(c, c.esp + 0x4u);  // 0023706F fstp [esp+0x04]
    x87_push(c, double(F(0x95E5F4u)));  // 00237073 fld [0x0095E5F4]
    LoadSS(c, 6, R32(c.esp + 0x4u));  // 00237079 movss xmm6, dword ptr [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023707F fmul [0x0083ECF0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 00237085 subss xmm1, xmm6
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 00237089 subss xmm6, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 0023708D addss xmm1, [esp+0x04]
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 00237093 fptan
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00237095 fstp st0
    FstpF(c, c.esp);  // 00237097 fstp [esp]
    LoadSS(c, 5, R32(c.esp));  // 0023709A movss xmm5, dword ptr [esp]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0023709F subss xmm2, xmm5
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[2].f[0];  // 002370A3 subss xmm5, xmm2
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp));  // 002370A7 addss xmm2, [esp]
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[5].f[0];  // 002370AC divss xmm3, xmm5
    LoadSS(c, 5, R32(0x83EBA8u));  // 002370B0 movss xmm5, dword ptr [0x0083EBA8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002370B8 mulss xmm2, xmm3
    W32(0x95E4F4u, c.xmm[2].u[0]);  // 002370BC movss [0x0095E4F4], xmm2
    LoadSS(c, 2, R32(0x83EB20u));  // 002370C4 movss xmm2, dword ptr [0x0083EB20]
    c.xmm[7] = c.xmm[3];  // 002370CC movaps xmm7, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[6].f[0];  // 002370CF divss xmm2, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002370D3 mulss xmm1, xmm2
    c.xmm[3] = c.xmm[2];  // 002370D7 movaps xmm3, xmm2
    W32(0x95E4F8u, c.xmm[1].u[0]);  // 002370DA movss [0x0095E4F8], xmm1
    LoadSS(c, 1, R32(0x83EB34u));  // 002370E2 movss xmm1, dword ptr [0x0083EB34]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002370EA mulss xmm7, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002370EE mulss xmm3, xmm5
    W32(0x95E4D4u, c.xmm[7].u[0]);  // 002370F2 movss [0x0095E4D4], xmm7
    W32(0x95E4E8u, c.xmm[3].u[0]);  // 002370FA movss [0x0095E4E8], xmm3
    W32(0x95E4FCu, c.xmm[1].u[0]);  // 00237102 movss [0x0095E4FC], xmm1
    W32(0x95E500u, c.xmm[1].u[0]);  // 0023710A movss [0x0095E500], xmm1
    c.esp = c.esp + 0x8u;  // 00237112 add esp, 0x08
    return Ret(c);  // 00237115 ret
}

// RE_TextHeight (00237770)
// a font's text height at a scale: the font (by the call at 0x0095e6b4, given the font and the scale times the
// screen scale 0x008db12c) measured on "M"-like text 0x0083c4d4 by nglGetTextSizef (0x66310). The game's code keeps
// the scaled size in the scale's own argument slot (`scale_slot`). Returns the height's bits
void RE_TextHeight(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00237770 sub esp, 0x08
    LoadSS(c, 0, R32(0x8DB12Cu));  // 00237773 movss xmm0, dword ptr [0x008DB12C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0023777B mulss xmm0, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 00237781 mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00237785 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00237786 movss [esp], xmm0
    Push(c, c.eax);  // 0023778B push eax
    CallAt(c, R32(0x95E6B4u), 0x00237792);  // 0023778C call [0x0095E6B4]
    x87_push(c, double(F(0x8DB12Cu)));  // 00237792 fld [0x008DB12C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00237798 fmul [esp+0x18]
    Push(c, 0x83C4D4u);  // 0023779C push 0x83C4D4
    c.edx = c.esp + 0x10u;  // 002377A1 lea edx, [esp+0x10]
    FstpF(c, c.esp + 0x1Cu);  // 002377A5 fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 002377A9 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002377AD push ecx
    Push(c, c.ecx);  // 002377AE push ecx
    c.ecx = c.esp + 0x14u;  // 002377AF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002377B3 push ecx
    Push(c, c.edx);  // 002377B4 push edx
    Push(c, c.eax);  // 002377B5 push eax
    CallAt(c, 0x00066310, 0x002377BB);  // 002377B6 call 0x00066310
    c.eax = R32(c.esp + 0x20u);  // 002377BB mov eax, [esp+0x20]
    c.esp = c.esp + 0x28u;  // 002377BF add esp, 0x28
    return Ret(c);  // 002377C2 ret
}

// R_AddRefEntityToScene (00238820)
// an entity put last on the frame's scene list in a cell, while the renderer is up; its type (+0) must be below 16
// (ri.Error at 0x0095e634 otherwise). Returns the node, 0 when the renderer is down; `last` the old last node
void R_AddRefEntityToScene(X86Context& c) {
    c.eax = R32(0x95E390u);  // 00238820 mov eax, [0x0095E390]
    if (c.eax == 0) goto loc_00238871;  // 00238827 jz 0x00238871
    c.eax = R32(c.esi);  // 00238829 mov eax, [esi]
    if (int32_t(c.eax) >= 0) {  // 0023882D jl 0x00238834
        if (int32_t(c.eax) < int32_t(0x10u)) goto loc_00238845;  // 00238832 jl 0x00238845
    }
    Push(c, c.eax);  // 00238834 push eax
    Push(c, 0x83BEF8u);  // 00238835 push 0x83BEF8
    Push(c, 0x1u);  // 0023883A push 0x01
    CallAt(c, R32(0x95E634u), 0x00238842);  // 0023883C call [0x0095E634]
    c.esp = c.esp + 0xCu;  // 00238842 add esp, 0x0C
loc_00238845:
    c.ecx = R32(c.esp + 0x4u);  // 00238845 mov ecx, [esp+0x04]
    c.eax = c.esi - 0x80u;  // 00238849 lea eax, [esi-0x80]
    W32(c.eax + 0xF0u, c.ecx);  // 0023884C mov [eax+0xF0], ecx
    c.ecx = R32(0x8DB128u);  // 00238852 mov ecx, [0x008DB128]
    W8(c.eax + 0xECu, uint8_t(0x0u));  // 00238858 mov byte ptr [eax+0xEC], 0x00
    c.edx = c.ecx + 0x8u;  // 0023885F lea edx, [ecx+0x08]
    W32(c.eax, c.edx);  // 00238862 mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 00238864 mov edx, [ecx+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00238867 mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 0023886A mov [edx], eax
    W32(c.ecx + 0xCu, c.eax);  // 0023886C mov [ecx+0x0C], eax
    W32(c.ecx, R32(c.ecx) + 1u);  // 0023886F inc [ecx]
loc_00238871:
    return Ret(c);  // 00238871 ret
}

// R_SetupCullPlanes (002388C0)
// R_SetupCullPlanes: the cull planes when the cull cvar (0x0095e6cc, +0x20) is off or a reset is pending
// (0x008ff018): the view's planes set up again (0x237940), the near plane at 0x0095e29c (the forward axis, its
// distance the axis dot the origin less 0x0083ebf8 and 0x0083eb88; the origin kept at 0x0095e240), the far plane at
// 0x0095e2b0 (the negated axis, at the larger of the far cvar and 0x0095e2cc; none at or below 0x0083eafc), the
// near plane's pointer 0x0095e2c4 (0x0095e4b0 with 0x0095e4a8 set). With the portal cvar (0x0095e6e0) above
// 0x0083eafc, the portal bevels
void R_SetupCullPlanes(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8FF018u);  // 002388C0 mov eax, [0x008FF018]
    if (c.eax == 0) {  // 002388C7 jnz 0x002388D9
        c.eax = R32(0x95E6CCu);  // 002388C9 mov eax, [0x0095E6CC]
        c.ecx = R32(c.eax + 0x20u);  // 002388CE mov ecx, [eax+0x20]
        if (c.ecx != 0) goto loc_00238ADD;  // 002388D3 jnz 0x00238ADD
    }
    W32(0x8FF018u, 0x0u);  // 002388D9 mov dword ptr [0x008FF018], 0x00
    CallAt(c, 0x00237940, 0x002388E8);  // 002388E3 call 0x00237940
    LoadSS(c, 3, R32(0x95E3ACu));  // 002388E8 movss xmm3, dword ptr [0x0095E3AC]
    LoadSS(c, 2, R32(0x95E3B0u));  // 002388F0 movss xmm2, dword ptr [0x0095E3B0]
    LoadSS(c, 0, R32(0x95E3A4u));  // 002388F8 movss xmm0, dword ptr [0x0095E3A4]
    c.xmm[4] = c.xmm[3];  // 00238900 movaps xmm4, xmm3
    W32(0x95E29Cu, c.xmm[4].u[0]);  // 00238903 movss [0x0095E29C], xmm4
    c.ecx = R32(0x95E29Cu);  // 0023890B mov ecx, [0x0095E29C]
    SetLow8(c.ecx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 00238913 setle cl
    SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);  // 00238916 dec cl
    LoadSS(c, 7, R32(0x95E3A8u));  // 00238918 movss xmm7, dword ptr [0x0095E3A8]
    LoadSS(c, 6, R32(0x95E3A0u));  // 00238920 movss xmm6, dword ptr [0x0095E3A0]
    c.xmm[5] = c.xmm[2];  // 00238928 movaps xmm5, xmm2
    W32(0x95E2A0u, c.xmm[5].u[0]);  // 0023892B movss [0x0095E2A0], xmm5
    W32(0x95E244u, c.xmm[0].u[0]);  // 00238933 movss [0x0095E244], xmm0
    LoadSS(c, 0, R32(0x95E3B4u));  // 0023893B movss xmm0, dword ptr [0x0095E3B4]
    c.ecx = c.ecx & 0xCu;  // 00238943 and ecx, 0x0C
    W8(0x95E2ACu, uint8_t((c.ecx & 0xFF)));  // 00238946 mov byte ptr [0x0095E2AC], cl
    c.ecx = R32(0x95E2A0u);  // 0023894C mov ecx, [0x0095E2A0]
    SetLow8(c.edx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 00238954 setle dl
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);  // 00238957 dec dl
    SetLow8(c.edx, (c.edx & 0xFF) & 0xCu);  // 00238959 and dl, 0x0C
    SetLow8(c.edx, (c.edx & 0xFF) + 0x4u);  // 0023895C add dl, 0x04
    c.xmm[1] = c.xmm[0];  // 0023895F movaps xmm1, xmm0
    W32(0x95E2A4u, c.xmm[1].u[0]);  // 00238962 movss [0x0095E2A4], xmm1
    W8(0x95E2ADu, uint8_t((c.edx & 0xFF)));  // 0023896A mov byte ptr [0x0095E2AD], dl
    c.edx = R32(0x95E2A4u);  // 00238970 mov edx, [0x0095E2A4]
    SetLow8(c.eax, (int32_t(c.edx) <= 0) ? 1u : 0u);  // 00238978 setle al
    SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 0023897B dec al
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 0023897D mulss xmm1, xmm7
    SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00238981 and al, 0x0C
    SetLow8(c.eax, (c.eax & 0xFF) + 0x8u);  // 00238983 add al, 0x08
    W32(0x95E248u, c.xmm[7].u[0]);  // 00238985 movss [0x0095E248], xmm7
    LoadSS(c, 7, R32(0x95E3A4u));  // 0023898D movss xmm7, dword ptr [0x0095E3A4]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 00238995 mulss xmm5, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00238999 addss xmm1, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 0023899D mulss xmm4, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002389A1 addss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBF8u);  // 002389A5 subss xmm1, [0x0083EBF8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB88u);  // 002389AD subss xmm1, [0x0083EB88]
    W8(0x95E2AEu, uint8_t((c.eax & 0xFF)));  // 002389B5 mov byte ptr [0x0095E2AE], al
    c.eax = R32(0x95E4A8u);  // 002389BA mov eax, [0x0095E4A8]
    ua = c.eax;
    W32(0x95E240u, c.xmm[6].u[0]);  // 002389C1 movss [0x0095E240], xmm6
    W32(0x95E2A8u, c.xmm[1].u[0]);  // 002389C9 movss [0x0095E2A8], xmm1
    W32(0x95E2C4u, 0x95E4B0u);  // 002389D1 mov dword ptr [0x0095E2C4], 0x95E4B0
    if (ua == 0) {  // 002389DB jnz 0x002389E7
        W32(0x95E2C4u, 0x95E29Cu);  // 002389DD mov dword ptr [0x0095E2C4], 0x95E29C
    }
    c.ecx = R32(0x95E378u);  // 002389E7 mov ecx, [0x0095E378]
    LoadSS(c, 5, R32(c.ecx + 0x1Cu));  // 002389ED movss xmm5, dword ptr [ecx+0x1C]
    LoadSS(c, 1, R32(0x95E2CCu));  // 002389F2 movss xmm1, dword ptr [0x0095E2CC]
    if (c.xmm[1].f[0] > c.xmm[5].f[0]) {  // 002389FD jbe 0x00238A02
        c.xmm[5] = c.xmm[1];  // 002389FF movaps xmm5, xmm1
    }
    if (c.xmm[5].f[0] > F(0x83EAFCu)) {  // 00238A09 jbe 0x00238ABA
        LoadSS(c, 4, R32(0x83EB34u));  // 00238A0F movss xmm4, dword ptr [0x0083EB34]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00238A17 mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 00238A1B movaps xmm1, xmm3
        W32(0x95E2B0u, c.xmm[1].u[0]);  // 00238A1E movss [0x0095E2B0], xmm1
        c.ecx = R32(0x95E2B0u);  // 00238A26 mov ecx, [0x0095E2B0]
        SetLow8(c.edx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 00238A2E setle dl
        SetLow8(c.edx, (c.edx & 0xFF) - 1u);  // 00238A31 dec dl
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00238A33 mulss xmm2, xmm4
        W32(0x95E2B4u, c.xmm[2].u[0]);  // 00238A37 movss [0x0095E2B4], xmm2
        c.eax = R32(0x95E2B4u);  // 00238A3F mov eax, [0x0095E2B4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00238A44 mulss xmm0, xmm4
        W32(0x95E2B8u, c.xmm[0].u[0]);  // 00238A48 movss [0x0095E2B8], xmm0
        c.ecx = R32(0x95E2B8u);  // 00238A50 mov ecx, [0x0095E2B8]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95E3A8u));  // 00238A56 mulss xmm0, [0x0095E3A8]
        c.edx = c.edx & 0xCu;  // 00238A5E and edx, 0x0C
        SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00238A63 setle al
        SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00238A66 dec al
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCu);  // 00238A68 and al, 0x0C
        SetLow8(c.eax, (c.eax & 0xFF) + 0x4u);  // 00238A6A add al, 0x04
        SetLow8(c.ecx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 00238A6E setle cl
        SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);  // 00238A71 dec cl
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 00238A73 mulss xmm2, xmm7
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00238A77 addss xmm0, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00238A7B mulss xmm1, xmm6
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238A7F addss xmm0, xmm1
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xCu);  // 00238A83 and cl, 0x0C
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00238A86 subss xmm0, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB88u);  // 00238A8A subss xmm0, [0x0083EB88]
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x8u);  // 00238A92 add cl, 0x08
        W8(0x95E2C0u, uint8_t((c.edx & 0xFF)));  // 00238A95 mov byte ptr [0x0095E2C0], dl
        W8(0x95E2C1u, uint8_t((c.eax & 0xFF)));  // 00238A9B mov byte ptr [0x0095E2C1], al
        W8(0x95E2C2u, uint8_t((c.ecx & 0xFF)));  // 00238AA0 mov byte ptr [0x0095E2C2], cl
        W32(0x95E2BCu, c.xmm[0].u[0]);  // 00238AA6 movss [0x0095E2BC], xmm0
        W32(0x95E2C8u, 0x95E2B0u);  // 00238AAE mov dword ptr [0x0095E2C8], 0x95E2B0
        goto loc_00238AC4;  // 00238AB8 jmp 0x00238AC4
    }
    W32(0x95E2C8u, 0x0u);  // 00238ABA mov dword ptr [0x0095E2C8], 0x00
loc_00238AC4:
    c.edx = R32(0x95E6E0u);  // 00238AC4 mov edx, [0x0095E6E0]
    LoadSS(c, 0, R32(c.edx + 0x1Cu));  // 00238ACA movss xmm0, dword ptr [edx+0x1C]
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_00238ADD;  // 00238AD6 jbe 0x00238ADD
    return Jump(c, 0x002377D0);  // 00238AD8 jmp 0x002377D0
loc_00238ADD:
    return Ret(c);  // 00238ADD ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002369C0) { decomp::exact::R_SetupFog(ctx); }
DECOMP_FUNC(00236FB0) { decomp::exact::R_SetupProjection(ctx); }
DECOMP_FUNC(00237770) { decomp::exact::RE_TextHeight(ctx); }
DECOMP_FUNC(00238820) { decomp::exact::R_AddRefEntityToScene(ctx); }
DECOMP_FUNC(002388C0) { decomp::exact::R_SetupCullPlanes(ctx); }
