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

// AnglesToRightNoPitch (00013CE0)
// the right vector of angles without their pitch: the yaw's and the roll's sine and cosine (0x000110f0, the radians
// from degrees by 0x0083edd8, its two answers into eax's and ecx's slots), right = (r1 y1, 0 - r1 y2, 0 - r2) from the
// roll's (r1, r2) and the yaw's (y1, y2) as the game computes it (0 minus each, not a negation). The game's frame below the return address (esp, at entry) takes the four values; xmm0..xmm2
// are left as the game's code leaves them
void AnglesToRightNoPitch(X86Context& c) {
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00013CE0 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00013CE5 mulss xmm0, [0x0083EDD8]
    c.esp = c.esp - 0x10u;  // 00013CED sub esp, 0x10
    Push(c, c.ecx);  // 00013CF0 push ecx
    c.ecx = c.esp + 0xCu;  // 00013CF1 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x8u;  // 00013CF5 lea eax, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 00013CF9 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00013D03);  // 00013CFE call 0x000110F0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00013D03 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00013D08 mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x4u;  // 00013D10 lea ecx, [esp+0x04]
    c.eax = c.esp + 0x10u;  // 00013D14 lea eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00013D18 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00013D22);  // 00013D1D call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00013D22 movss xmm0, dword ptr [esp+0x04]
    c.xmm[1] = c.xmm[0];  // 00013D28 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 00013D2B mulss xmm1, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00013D31 mulss xmm0, [esp+0x0C]
    W32(c.esi, c.xmm[1].u[0]);  // 00013D37 movss [esi], xmm1
    c.xmm[1] = X86Xmm{};  // 00013D3B xorps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 00013D3E movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10u);  // 00013D41 subss xmm1, [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00013D47 subss xmm2, xmm0
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 00013D4B movss [esi+0x04], xmm2
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 00013D50 movss [esi+0x08], xmm1
    c.esp = c.esp + 0x14u;  // 00013D55 add esp, 0x14
    return Ret(c);  // 00013D58 ret
}

// CameraShake_NoiseSample (002B7060)
// CameraShake_NoiseSample (edi the channel: +0 its phase, +4 its octaves, +8 its speed, +0xc its amplitude): a phase
// outside 0..0x83ee50 is drawn again (rand, kept in 0..0x3fff as the game's signed remainder does); t is the time
// (0x97253c, ms) times 0x83eb4c times the speed plus the phase. Each octave i (1..octaves) samples the noise at i t
// (an x87 product at the game's precision, the table made first when 0x95f560 is 0): the lattice cell's two
// gradients blended by the smooth curve (c1 - c2 f) f f, scaled by the octave's weight (1, then times 0x83eb24 each
// octave) and summed. Answers the sum times the amplitude
void CameraShake_NoiseSample(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};  // 002B7060 xorps xmm0, xmm0
    c.esp = c.esp - 0x14u;  // 002B7063 sub esp, 0x14
    if (!(c.xmm[0].f[0] > F(c.edi))) {  // 002B7069 jnbe 0x002B7078
        LoadSS(c, 0, R32(c.edi));  // 002B706B movss xmm0, dword ptr [edi]
        if (!(c.xmm[0].f[0] > F(0x83EE50u))) goto loc_002B7093;  // 002B7076 jbe 0x002B7093
    }
    CallAt(c, 0x001EFCC0, 0x002B707D);  // 002B7078 call 0x001EFCC0
    c.eax = c.eax & 0x80003FFFu;  // 002B707D and eax, 0x80003FFF
    if (int32_t(c.eax) < 0) {  // 002B7082 jns 0x002B708B
        c.eax = c.eax - 1u;  // 002B7084 dec eax
        c.eax = c.eax | 0xFFFFC000u;  // 002B7085 or eax, 0xFFFFC000
        c.eax = c.eax + 1u;  // 002B708A inc eax
    }
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002B708B cvtsi2ss xmm0, eax
    W32(c.edi, c.xmm[0].u[0]);  // 002B708F movss [edi], xmm0
loc_002B7093:
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));  // 002B7093 cvtsi2ss xmm0, [0x0097253C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002B709B mulss xmm0, [0x0083EB4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 002B70A3 mulss xmm0, [edi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi));  // 002B70A8 addss xmm0, [edi]
    c.eax = R32(c.edi + 0x4u);  // 002B70AC mov eax, [edi+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B70AF movss [esp+0x08], xmm0
    c.xmm[0] = X86Xmm{};  // 002B70B5 xorps xmm0, xmm0
    Push(c, c.esi);  // 002B70B8 push esi
    c.esi = 0x1u;  // 002B70B9 mov esi, 0x01
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002B70C0 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002B70C6 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B70CE movss [esp+0x08], xmm0
    if (ua < ub) goto loc_002B71B9;  // 002B70D4 jb 0x002B71B9
    // 002B70DA lea ebx, [ebx] (filler)
loc_002B70E0:
    ua = c.esi;
    W32(c.esp + 0x14u, c.esi);  // 002B70E2 mov [esp+0x14], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B70E6 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 002B70EA jnl 0x002B70F2
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B70EC fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B70F2 fmul [esp+0x0C]
    c.eax = R32(0x95F560u);  // 002B70F6 mov eax, [0x0095F560]
    ua = c.eax;
    FstpF(c, c.esp + 0x10u);  // 002B70FD fstp [esp+0x10]
    if (ua == 0) {  // 002B7101 jnz 0x002B7108
        CallAt(c, 0x002A7DA0, 0x002B7108);  // 002B7103 call 0x002A7DA0
    }
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002B7108 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED4Cu));  // 002B710E addss xmm0, [0x0083ED4C]
    LoadSS(c, 4, R32(0x83EC9Cu));  // 002B7116 movss xmm4, dword ptr [0x0083EC9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B711E cvttss2si ecx, xmm0
    c.eax = c.ecx;  // 002B7122 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002B7124 and eax, 0xFF
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002B7129 cvtsi2ss xmm1, ecx
    c.ecx = R32(c.eax * 4 + 0x93E758u);  // 002B712D mov ecx, [eax*4+0x93E758]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002B7134 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx * 4 + 0x93EFF0u));  // 002B7138 movss xmm1, dword ptr [ecx*4+0x93EFF0]
    c.eax = c.eax + 1u;  // 002B7141 inc eax
    c.eax = c.eax & 0xFFu;  // 002B7142 and eax, 0xFF
    c.edx = R32(c.eax * 4 + 0x93E758u);  // 002B7147 mov edx, [eax*4+0x93E758]
    c.eax = R32(c.edi + 0x4u);  // 002B714E mov eax, [edi+0x04]
    c.xmm[3] = c.xmm[0];  // 002B7151 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 002B7154 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[0];  // 002B715C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EB20u);  // 002B715F subss xmm2, [0x0083EB20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edx * 4 + 0x93EFF0u));  // 002B7167 mulss xmm2, [edx*4+0x93EFF0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B7170 mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002B7174 subss xmm2, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 002B7178 subss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002B717C mulss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002B7180 mulss xmm4, xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B7184 movss xmm0, dword ptr [esp+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002B718A mulss xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B718E addss xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002B7192 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x4u));  // 002B7196 addss xmm2, [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002B719C mulss xmm0, [0x0083EB24]
    c.esi = c.esi + 1u;  // 002B71A4 inc esi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002B71A7 movss [esp+0x04], xmm2
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B71AD movss [esp+0x08], xmm0
    if (ua <= ub) goto loc_002B70E0;  // 002B71B3 jbe 0x002B70E0
loc_002B71B9:
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 002B71B9 movss xmm0, dword ptr [edi+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 002B71BE mulss xmm0, [esp+0x04]
    c.esi = Pop(c);  // 002B71C4 pop esi
    c.esp = c.esp + 0x14u;  // 002B71C5 add esp, 0x14
    return Ret(c);  // 002B71C8 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013CE0) { decomp::exact::AnglesToRightNoPitch(ctx); }
DECOMP_FUNC(002B7060) { decomp::exact::CameraShake_NoiseSample(ctx); }
