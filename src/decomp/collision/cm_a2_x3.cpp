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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CM_SightTraceRay (002DA080)
// CM_SightTraceRay: whether the ray from start (edi) to end (esi, 4-vectors) is blocked by the world: the checkcount
// (+0x60) bumped, a sight trace's work (0x170 bytes, zeroed) built in the game's own aligned frame: start, end, their
// min and max, the two extents 0x0082e290, the delta (+0xe0) and its squared length (+0xf0), the mask 0x0280d003
// (+0xf8) and the fraction 1 (+0x120); the trees walk (0x2d2f90) answers; 1 or 0 in eax
void CM_SightTraceRay(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002DA080 push ebp
    c.ebp = c.esp;  // 002DA081 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DA083 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18Cu;  // 002DA086 sub esp, 0x18C
    c.eax = R32(0x95F6B8u);  // 002DA08C mov eax, [0x0095F6B8]
    c.ecx = 0u;  // 002DA091 xor ecx, ecx
    Push(c, c.ebx);  // 002DA093 push ebx
    W32(c.esp + 0x150u, c.ecx);  // 002DA094 mov [esp+0x150], ecx
    W32(c.esp + 0x154u, c.ecx);  // 002DA09B mov [esp+0x154], ecx
    c.ebx = R32(c.eax + 0x60u);  // 002DA0A2 mov ebx, [eax+0x60]
    c.ebx = c.ebx + 1u;  // 002DA0A5 inc ebx
    Push(c, 0x170u);  // 002DA0A6 push 0x170
    W32(c.eax + 0x60u, c.ebx);  // 002DA0AB mov [eax+0x60], ebx
    Push(c, c.ecx);  // 002DA0AE push ecx
    c.eax = c.esp + 0x28u;  // 002DA0AF lea eax, [esp+0x28]
    Push(c, c.eax);  // 002DA0B3 push eax
    CallAt(c, 0x002971A0, 0x002DA0B9);  // 002DA0B4 call 0x002971A0
    c.ecx = R32(0x82E294u);  // 002DA0B9 mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 002DA0BF mov edx, [0x0082E298]
    c.eax = R32(0x82E290u);  // 002DA0C5 mov eax, [0x0082E290]
    LoadSS(c, 0, R32(0x83EB20u));  // 002DA0CA movss xmm0, dword ptr [0x0083EB20]
    c.ebx = R32(0x82E29Cu);  // 002DA0D2 mov ebx, [0x0082E29C]
    W32(c.esp + 0x70u, c.ecx);  // 002DA0D8 mov [esp+0x70], ecx
    W32(c.esp + 0x74u, c.edx);  // 002DA0DC mov [esp+0x74], edx
    W32(c.esp + 0x80u, c.ecx);  // 002DA0E0 mov [esp+0x80], ecx
    c.ecx = R32(c.edi);  // 002DA0E7 mov ecx, [edi]
    W32(c.esp + 0x84u, c.edx);  // 002DA0E9 mov [esp+0x84], edx
    c.edx = R32(c.edi + 0x4u);  // 002DA0F0 mov edx, [edi+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 002DA0F3 mov [esp+0x2C], ecx
    c.ecx = R32(c.edi + 0xCu);  // 002DA0F7 mov ecx, [edi+0x0C]
    W32(c.esp + 0x30u, c.edx);  // 002DA0FA mov [esp+0x30], edx
    c.edx = R32(c.esi);  // 002DA0FE mov edx, [esi]
    W32(c.esp + 0x6Cu, c.eax);  // 002DA100 mov [esp+0x6C], eax
    W32(c.esp + 0x7Cu, c.eax);  // 002DA104 mov [esp+0x7C], eax
    c.eax = R32(c.edi + 0x8u);  // 002DA108 mov eax, [edi+0x08]
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 002DA10B movss [esp+0x14C], xmm0
    W32(c.esp + 0x34u, c.eax);  // 002DA114 mov [esp+0x34], eax
    c.eax = R32(c.esi + 0x4u);  // 002DA118 mov eax, [esi+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 002DA11B mov [esp+0x38], ecx
    c.ecx = R32(c.esi + 0x8u);  // 002DA11F mov ecx, [esi+0x08]
    c.xmm[1] = M128(c.esp + 0x2Cu);  // 002DA122 movaps xmm1, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.edx);  // 002DA127 mov [esp+0x3C], edx
    c.edx = R32(c.esi + 0xCu);  // 002DA12B mov edx, [esi+0x0C]
    W32(c.esp + 0x40u, c.eax);  // 002DA12E mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.ecx);  // 002DA132 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 002DA136 mov [esp+0x48], edx
    c.xmm[2] = M128(c.esp + 0x3Cu);  // 002DA13A movaps xmm2, [esp+0x3C]
    c.xmm[0] = c.xmm[2];  // 002DA13F movaps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 002DA142 subps xmm0, xmm1
    M128(c.esp + 0x10Cu) = c.xmm[0];  // 002DA145 movaps [esp+0x10C], xmm0
    MulPs(c.xmm[0], c.xmm[0]);  // 002DA14D mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 002DA150 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002DA153 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002DA156 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002DA15A shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002DA15E addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002DA162 addss xmm0, xmm3
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 002DA166 movaps [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002DA16B movss xmm0, dword ptr [esp+0x1C]
    c.eax = c.esp + 0x3Cu;  // 002DA171 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 002DA175 push eax
    c.ecx = c.esp + 0x30u;  // 002DA176 lea ecx, [esp+0x30]
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 002DA17A movss [esp+0x120], xmm0
    c.xmm[0] = c.xmm[1];  // 002DA183 movaps xmm0, xmm1
    Push(c, c.ecx);  // 002DA186 push ecx
    c.edx = c.ecx;  // 002DA187 mov edx, ecx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002DA189 minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002DA18C maxps xmm1, xmm2
    Push(c, c.edx);  // 002DA18F push edx
    W32(c.esp + 0x130u, 0x280D003u);  // 002DA190 mov dword ptr [esp+0x130], 0x280D003
    W32(c.esp + 0x84u, c.ebx);  // 002DA19B mov [esp+0x84], ebx
    W32(c.esp + 0x94u, c.ebx);  // 002DA1A2 mov [esp+0x94], ebx
    M128(c.esp + 0x58u) = c.xmm[0];  // 002DA1A9 movaps [esp+0x58], xmm0
    M128(c.esp + 0x68u) = c.xmm[1];  // 002DA1AE movaps [esp+0x68], xmm1
    CallAt(c, 0x002D2F90, 0x002DA1B8);  // 002DA1B3 call 0x002D2F90
    c.esp = c.esp + 0x18u;  // 002DA1B8 add esp, 0x18
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 002DA1BB neg al
    ua = (c.eax & 0xFF);
    c.ebx = Pop(c);  // 002DA1BD pop ebx
    c.eax = ((c.eax & 0xFF) != 0) ? 0xFFFFFFFFu : 0u;  // 002DA1BE sbb eax, eax
    c.eax = 0u - c.eax;  // 002DA1C0 neg eax
    c.esp = c.ebp;  // 002DA1C2 mov esp, ebp
    c.ebp = Pop(c);  // 002DA1C4 pop ebp
    return Ret(c);  // 002DA1C5 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002DA080) { decomp::exact::CM_SightTraceRay(ctx); }
