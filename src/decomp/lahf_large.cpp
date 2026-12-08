// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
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

// ScriptMover_SetupMove: a script mover's trajectory (esi) for a move of the given time with accel and decel times: the current position from the old trajectory (BG_EvaluateTrajectory 0x2D62C0) when it moves, then a linear move (type 3) when the accel and decel times are both 0, else the move with acceleration worked out on the x87 from the distance and times (type 9, or 3), its speeds and times written to the pointers passed; start time level.time (0x98540C), duration the time times 1000 (0x83EB9C)
void ScriptMover_SetupMove(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esi);  // 00300F20 mov eax, [esi]
    c.esp = c.esp - 0x24u;  // 00300F22 sub esp, 0x24
    ua = c.eax;
    Push(c, c.ebp);  // 00300F27 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 00300F28 mov ebp, [esp+0x38]
    Push(c, c.edi);  // 00300F2C push edi
    if (ua != 0) {  // 00300F2D jz 0x00300F3D
        c.eax = R32(0x98540Cu);  // 00300F2F mov eax, [0x0098540C]
        c.ecx = c.ebp;  // 00300F34 mov ecx, ebp
        c.edi = c.esi;  // 00300F36 mov edi, esi
        CallAt(c, 0x002D62C0, 0x00300F3D);  // 00300F38 call 0x002D62C0
    }
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00300F3D movss xmm0, dword ptr [esp+0x34]
    c.xmm[1] = X86Xmm{};  // 00300F43 xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00300F46 movss xmm2, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00300F4F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00300FE7;  // 00300F53 jp 0x00300FE7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00300F5C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00300FE7;  // 00300F60 jp 0x00300FE7
    c.eax = R32(0x98540Cu);  // 00300F66 mov eax, [0x0098540C]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00300F6B movss xmm0, dword ptr [esp+0x30]
    c.edx = R32(c.esp + 0x44u);  // 00300F71 mov edx, [esp+0x44]
    W32(c.esi + 0x4u, c.eax);  // 00300F75 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x48u);  // 00300F78 mov eax, [esp+0x48]
    c.xmm[2] = c.xmm[0];  // 00300F7C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EB9Cu);  // 00300F7F mulss xmm2, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 00300F87 cvttss2si ecx, xmm2
    W32(c.esi + 0x8u, c.ecx);  // 00300F8B mov [esi+0x08], ecx
    W32(c.edx, c.xmm[0].u[0]);  // 00300F8E movss [edx], xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 00300F92 movss [eax], xmm1
    c.ecx = R32(c.ebp);  // 00300F96 mov ecx, [ebp]
    W32(c.esi + 0xCu, c.ecx);  // 00300F99 mov [esi+0x0C], ecx
    c.edx = R32(c.ebp + 0x4u);  // 00300F9C mov edx, [ebp+0x04]
    W32(c.esi + 0x10u, c.edx);  // 00300F9F mov [esi+0x10], edx
    c.eax = R32(c.ebp + 0x8u);  // 00300FA2 mov eax, [ebp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 00300FA5 mov [esi+0x14], eax
    c.ecx = R32(c.ebx);  // 00300FA8 mov ecx, [ebx]
    W32(c.esi + 0x18u, c.ecx);  // 00300FAA mov [esi+0x18], ecx
    c.edx = R32(c.ebx + 0x4u);  // 00300FAD mov edx, [ebx+0x04]
    W32(c.esi + 0x1Cu, c.edx);  // 00300FB0 mov [esi+0x1C], edx
    c.eax = R32(c.ebx + 0x8u);  // 00300FB3 mov eax, [ebx+0x08]
    W32(c.esi + 0x20u, c.eax);  // 00300FB6 mov [esi+0x20], eax
    W32(c.esi, 0x3u);  // 00300FB9 mov dword ptr [esi], 0x03
    c.eax = R32(0x98540Cu);  // 00300FBF mov eax, [0x0098540C]
    c.ecx = c.ebp;  // 00300FC4 mov ecx, ebp
    c.edi = c.esi;  // 00300FC6 mov edi, esi
    CallAt(c, 0x002D62C0, 0x00300FCD);  // 00300FC8 call 0x002D62C0
    c.ecx = R32(0x98540Cu);  // 00300FCD mov ecx, [0x0098540C]
    c.eax = R32(c.esi + 0x8u);  // 00300FD3 mov eax, [esi+0x08]
    c.eax = c.eax + c.ecx;  // 00300FD6 add eax, ecx
    c.ecx = R32(c.esp + 0x54u);  // 00300FD8 mov ecx, [esp+0x54]
    CallAt(c, 0x002D62C0, 0x00300FE1);  // 00300FDC call 0x002D62C0
    c.edi = Pop(c);  // 00300FE1 pop edi
    c.ebp = Pop(c);  // 00300FE2 pop ebp
    c.esp = c.esp + 0x24u;  // 00300FE3 add esp, 0x24
    return Ret(c);  // 00300FE6 ret
loc_00300FE7:
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 00300FE7 movss xmm3, dword ptr [esp+0x30]
    c.edx = R32(c.esp + 0x44u);  // 00300FED mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00300FF1 mov ecx, [esp+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00300FF5 subss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00300FF9 subss xmm3, xmm2
    W32(c.edx, c.xmm[3].u[0]);  // 00300FFD movss [edx], xmm3
    W32(c.ecx, c.xmm[2].u[0]);  // 00301001 movss [ecx], xmm2
    x87_push(c, double(F(c.ebx + 0x8u)));  // 00301005 fld [ebx+0x08]
    x87_push(c, double(F(c.ebx + 0x4u)));  // 00301008 fld [ebx+0x04]
    c.eax = R32(c.esp + 0x40u);  // 0030100B mov eax, [esp+0x40]
    x87_push(c, double(F(c.ebx)));  // 0030100F fld [ebx]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { double v = ST(c, 0); x87_push(c, v); }  // 00301014 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00301016 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00301018 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0030101A fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0030101C faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0030101E fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00301020 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00301022 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00301024 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00301026 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00301028 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0030102A fstp st0
    FstpF(c, c.eax);  // 0030102C fstp [eax]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0030102E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00301032 jnp 0x00301098
        c.ecx = R32(0x98540Cu);  // 00301034 mov ecx, [0x0098540C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0030103A mulss xmm0, [0x0083EB9C]
        W32(c.esi + 0x4u, c.ecx);  // 00301042 mov [esi+0x04], ecx
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00301045 cvttss2si eax, xmm0
        W32(c.esi + 0x8u, c.eax);  // 00301049 mov [esi+0x08], eax
        c.edx = R32(c.ebp);  // 0030104C mov edx, [ebp]
        W32(c.esi + 0xCu, c.edx);  // 0030104F mov [esi+0x0C], edx
        c.ecx = R32(c.ebp + 0x4u);  // 00301052 mov ecx, [ebp+0x04]
        W32(c.esi + 0x10u, c.ecx);  // 00301055 mov [esi+0x10], ecx
        c.edx = R32(c.ebp + 0x8u);  // 00301058 mov edx, [ebp+0x08]
        W32(c.esi + 0x14u, c.edx);  // 0030105B mov [esi+0x14], edx
        c.ecx = R32(c.ebx);  // 0030105E mov ecx, [ebx]
        W32(c.esi + 0x18u, c.ecx);  // 00301060 mov [esi+0x18], ecx
        c.edx = R32(c.ebx + 0x4u);  // 00301063 mov edx, [ebx+0x04]
        W32(c.esi + 0x1Cu, c.edx);  // 00301066 mov [esi+0x1C], edx
        c.ecx = R32(c.ebx + 0x8u);  // 00301069 mov ecx, [ebx+0x08]
        W32(c.esi + 0x20u, c.ecx);  // 0030106C mov [esi+0x20], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 0030106F mov ecx, [esp+0x4C]
        W32(c.esi, 0x9u);  // 00301073 mov dword ptr [esi], 0x09
        c.edx = R32(0x98540Cu);  // 00301079 mov edx, [0x0098540C]
        c.eax = c.eax + c.edx;  // 0030107F add eax, edx
        c.edi = c.esi;  // 00301081 mov edi, esi
        CallAt(c, 0x002D62C0, 0x00301088);  // 00301083 call 0x002D62C0
        c.xmm[1] = X86Xmm{};  // 00301088 xorps xmm1, xmm1
        c.edi = R32(c.esp + 0x4Cu);  // 0030108B mov edi, [esp+0x4C]
        c.edx = R32(c.esp + 0x44u);  // 0030108F mov edx, [esp+0x44]
        goto loc_00301145;  // 00301093 jmp 0x00301145
    }
    c.eax = R32(c.ebp);  // 00301098 mov eax, [ebp]
    c.edi = R32(c.esp + 0x4Cu);  // 0030109B mov edi, [esp+0x4C]
    W32(c.edi, c.eax);  // 0030109F mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 003010A1 mov eax, [ebp+0x04]
    W32(c.edi + 0x4u, c.eax);  // 003010A4 mov [edi+0x04], eax
    c.eax = R32(c.ebp + 0x8u);  // 003010A7 mov eax, [ebp+0x08]
    W32(c.edi + 0x8u, c.eax);  // 003010AA mov [edi+0x08], eax
    LoadSS(c, 0, R32(c.edx));  // 003010AD movss xmm0, dword ptr [edx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 003010B4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003010B8 jnp 0x00301101
        c.ecx = R32(0x98540Cu);  // 003010BA mov ecx, [0x0098540C]
        W32(c.esi + 0x4u, c.ecx);  // 003010C0 mov [esi+0x04], ecx
        LoadSS(c, 0, R32(c.edx));  // 003010C3 movss xmm0, dword ptr [edx]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003010C7 mulss xmm0, [0x0083EB9C]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003010CF cvttss2si eax, xmm0
        W32(c.esi + 0x8u, c.eax);  // 003010D3 mov [esi+0x08], eax
        c.ecx = R32(c.ebp);  // 003010D6 mov ecx, [ebp]
        W32(c.esi + 0xCu, c.ecx);  // 003010D9 mov [esi+0x0C], ecx
        c.eax = R32(c.ebp + 0x4u);  // 003010DC mov eax, [ebp+0x04]
        W32(c.esi + 0x10u, c.eax);  // 003010DF mov [esi+0x10], eax
        c.ecx = R32(c.ebp + 0x8u);  // 003010E2 mov ecx, [ebp+0x08]
        W32(c.esi + 0x14u, c.ecx);  // 003010E5 mov [esi+0x14], ecx
        c.eax = R32(c.ebx);  // 003010E8 mov eax, [ebx]
        W32(c.esi + 0x18u, c.eax);  // 003010EA mov [esi+0x18], eax
        c.ecx = R32(c.ebx + 0x4u);  // 003010ED mov ecx, [ebx+0x04]
        W32(c.esi + 0x1Cu, c.ecx);  // 003010F0 mov [esi+0x1C], ecx
        c.eax = R32(c.ebx + 0x8u);  // 003010F3 mov eax, [ebx+0x08]
        W32(c.esi + 0x20u, c.eax);  // 003010F6 mov [esi+0x20], eax
        W32(c.esi, 0x3u);  // 003010F9 mov dword ptr [esi], 0x03
        goto loc_00301145;  // 003010FF jmp 0x00301145
    }
    c.eax = R32(0x98540Cu);  // 00301101 mov eax, [0x0098540C]
    W32(c.esi + 0x4u, c.eax);  // 00301106 mov [esi+0x04], eax
    LoadSS(c, 0, R32(c.ecx));  // 00301109 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0030110D mulss xmm0, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00301115 cvttss2si ecx, xmm0
    W32(c.esi + 0x8u, c.ecx);  // 00301119 mov [esi+0x08], ecx
    c.eax = R32(c.ebp);  // 0030111C mov eax, [ebp]
    W32(c.esi + 0xCu, c.eax);  // 0030111F mov [esi+0x0C], eax
    c.ecx = R32(c.ebp + 0x4u);  // 00301122 mov ecx, [ebp+0x04]
    W32(c.esi + 0x10u, c.ecx);  // 00301125 mov [esi+0x10], ecx
    c.eax = R32(c.ebp + 0x8u);  // 00301128 mov eax, [ebp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 0030112B mov [esi+0x14], eax
    c.ecx = R32(c.ebx);  // 0030112E mov ecx, [ebx]
    W32(c.esi + 0x18u, c.ecx);  // 00301130 mov [esi+0x18], ecx
    c.eax = R32(c.ebx + 0x4u);  // 00301133 mov eax, [ebx+0x04]
    W32(c.esi + 0x1Cu, c.eax);  // 00301136 mov [esi+0x1C], eax
    c.ecx = R32(c.ebx + 0x8u);  // 00301139 mov ecx, [ebx+0x08]
    W32(c.esi + 0x20u, c.ecx);  // 0030113C mov [esi+0x20], ecx
    W32(c.esi, 0xAu);  // 0030113F mov dword ptr [esi], 0x0A
loc_00301145:
    LoadSS(c, 0, R32(c.edx));  // 00301145 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx);  // 00301149 mulss xmm0, [ebx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi);  // 0030114D addss xmm0, [edi]
    c.ecx = R32(c.esp + 0x50u);  // 00301151 mov ecx, [esp+0x50]
    W32(c.ecx, c.xmm[0].u[0]);  // 00301155 movss [ecx], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 00301159 movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx);  // 0030115E mulss xmm0, [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x4u);  // 00301162 addss xmm0, [edi+0x04]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00301167 movss [ecx+0x04], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0030116C movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x8u);  // 00301170 mulss xmm0, [ebx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x8u);  // 00301175 addss xmm0, [edi+0x08]
    c.edx = R32(c.esp + 0x48u);  // 0030117A mov edx, [esp+0x48]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0030117E movss [ecx+0x08], xmm0
    LoadSS(c, 0, R32(c.edx));  // 00301183 movss xmm0, dword ptr [edx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0030118A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0030118E jnp 0x00301218
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00301194 mulss xmm0, [0x0083EB9C]
        c.eax = R32(0x98540Cu);  // 0030119C mov eax, [0x0098540C]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003011A1 cvttss2si edx, xmm0
        LoadSS(c, 0, R32(c.ecx));  // 003011A5 movss xmm0, dword ptr [ecx]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003011A9 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x4u));  // 003011AF movss xmm0, dword ptr [ecx+0x04]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 003011B4 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x8u));  // 003011BA movss xmm0, dword ptr [ecx+0x08]
        c.ecx = R32(c.esp + 0x54u);  // 003011BF mov ecx, [esp+0x54]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 003011C3 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.ebx));  // 003011C9 movss xmm0, dword ptr [ebx]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 003011CD movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x4u));  // 003011D3 movss xmm0, dword ptr [ebx+0x04]
        W32(c.esp + 0xCu, c.eax);  // 003011D8 mov [esp+0x0C], eax
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 003011DC movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x8u));  // 003011E2 movss xmm0, dword ptr [ebx+0x08]
        c.eax = c.eax + c.edx;  // 003011E7 add eax, edx
        c.edi = c.esp + 0x8u;  // 003011E9 lea edi, [esp+0x08]
        W32(c.esp + 0x8u, 0xAu);  // 003011ED mov dword ptr [esp+0x08], 0x0A
        W32(c.esp + 0x10u, c.edx);  // 003011F5 mov [esp+0x10], edx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 003011F9 movss [esp+0x28], xmm0
        CallAt(c, 0x002D62C0, 0x00301204);  // 003011FF call 0x002D62C0
        c.eax = R32(0x98540Cu);  // 00301204 mov eax, [0x0098540C]
        c.ecx = c.ebp;  // 00301209 mov ecx, ebp
        c.edi = c.esi;  // 0030120B mov edi, esi
        CallAt(c, 0x002D62C0, 0x00301212);  // 0030120D call 0x002D62C0
        c.edi = Pop(c);  // 00301212 pop edi
        c.ebp = Pop(c);  // 00301213 pop ebp
        c.esp = c.esp + 0x24u;  // 00301214 add esp, 0x24
        return Ret(c);  // 00301217 ret
    }
    c.edx = R32(c.ecx);  // 00301218 mov edx, [ecx]
    c.eax = R32(c.esp + 0x54u);  // 0030121A mov eax, [esp+0x54]
    W32(c.eax, c.edx);  // 0030121E mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00301220 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00301223 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00301226 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00301229 mov [eax+0x08], ecx
    c.eax = R32(0x98540Cu);  // 0030122C mov eax, [0x0098540C]
    c.ecx = c.ebp;  // 00301231 mov ecx, ebp
    c.edi = c.esi;  // 00301233 mov edi, esi
    CallAt(c, 0x002D62C0, 0x0030123A);  // 00301235 call 0x002D62C0
    c.edi = Pop(c);  // 0030123A pop edi
    c.ebp = Pop(c);  // 0030123B pop ebp
    c.esp = c.esp + 0x24u;  // 0030123C add esp, 0x24
    return Ret(c);  // 0030123F ret
}

// FxSystem_SetView: the effects system's view: the 4x4 view matrix (first argument) transposed with packed SSE and kept, with values worked out from it, in the effects globals (0x909950 on), the second argument at 0x909984; then FxBuffers_Flip (0x9D2F0)
void FxSystem_SetView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000941B0 push ebp
    c.ebp = c.esp;  // 000941B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000941B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC8u;  // 000941B6 sub esp, 0xC8
    Push(c, c.esi);  // 000941BC push esi
    Push(c, c.edi);  // 000941BD push edi
    c.eax = R32(c.ebp + 0x8u);  // 000941BE mov eax, [ebp+0x08]
    LoadSS(c, 4, R32(c.ebp + 0xCu));  // 000941C1 movss xmm4, dword ptr [ebp+0x0C]
    W32(0x909984u, c.xmm[4].u[0]);  // 000941C6 movss [0x00909984], xmm4
    c.ecx = c.eax;  // 000941CE mov ecx, eax
    c.edx = R32(c.ecx);  // 000941D0 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000941D2 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000941D6 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000941D9 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000941DD mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000941E0 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000941E3 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 000941E7 mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 000941EB lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000941EE mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 000941F0 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000941F4 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000941F7 movaps xmm2, [esp+0x20]
    W32(c.esp + 0x54u, c.ecx);  // 000941FC mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00094200 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00094203 mov edx, [edx+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 00094206 mov [esp+0x58], ecx
    c.ecx = c.eax + 0x20u;  // 0009420A lea ecx, [eax+0x20]
    W32(c.esp + 0x5Cu, c.edx);  // 0009420D mov [esp+0x5C], edx
    c.edx = R32(c.ecx);  // 00094211 mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00094213 movaps xmm5, [esp+0x50]
    W32(c.esp + 0x30u, c.edx);  // 00094218 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009421C mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0009421F mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00094223 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00094226 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 00094229 add eax, 0x30
    W32(c.esp + 0x38u, c.edx);  // 0009422C mov [esp+0x38], edx
    c.edx = R32(c.eax);  // 00094230 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00094232 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00094236 mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00094239 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 0009423E mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 00094242 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00094245 mov eax, [eax+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 00094248 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 0009424C mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 00094250 mov [esp+0x4C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 00094254 movaps xmm6, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 00094259 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 0009425C shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[3];  // 00094260 movaps xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[6]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 00094263 shufps xmm1, xmm6, 0x44
    c.xmm[7] = c.xmm[0];  // 00094267 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[1]; c.xmm[7].u[0] = a.u[0]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[2]; }  // 0009426A shufps xmm7, xmm1, 0x88
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 0009426E movaps [esp+0x30], xmm7
    c.ecx = R32(c.esp + 0x30u);  // 00094273 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00094277 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0009427B mov eax, [esp+0x38]
    W32(c.esp + 0x60u, c.ecx);  // 0009427F mov [esp+0x60], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00094283 mov ecx, [esp+0x3C]
    W32(c.esp + 0x64u, c.edx);  // 00094287 mov [esp+0x64], edx
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[3]; }  // 0009428B shufps xmm0, xmm1, 0xDD
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009428F movaps [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 00094294 mov edx, [esp+0x40]
    W32(c.esp + 0x68u, c.eax);  // 00094298 mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x44u);  // 0009429C mov eax, [esp+0x44]
    W32(c.esp + 0x6Cu, c.ecx);  // 000942A0 mov [esp+0x6C], ecx
    c.ecx = R32(c.esp + 0x48u);  // 000942A4 mov ecx, [esp+0x48]
    W32(c.esp + 0x70u, c.edx);  // 000942A8 mov [esp+0x70], edx
    c.edx = R32(c.esp + 0x4Cu);  // 000942AC mov edx, [esp+0x4C]
    { X86Xmm a = c.xmm[3], b = c.xmm[6]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000942B0 shufps xmm3, xmm6, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000942B4 shufps xmm2, xmm5, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 000942B8 shufps xmm2, xmm3, 0x88
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000942BC movaps [esp+0x20], xmm2
    W32(c.esp + 0x74u, c.eax);  // 000942C1 mov [esp+0x74], eax
    c.eax = R32(c.esp + 0x20u);  // 000942C5 mov eax, [esp+0x20]
    W32(c.esp + 0x78u, c.ecx);  // 000942C9 mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0x24u);  // 000942CD mov ecx, [esp+0x24]
    W32(c.esp + 0x7Cu, c.edx);  // 000942D1 mov [esp+0x7C], edx
    c.edx = R32(c.esp + 0x28u);  // 000942D5 mov edx, [esp+0x28]
    W32(c.esp + 0x80u, c.eax);  // 000942D9 mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x2Cu);  // 000942E0 mov eax, [esp+0x2C]
    W32(c.esp + 0x84u, c.ecx);  // 000942E4 mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 000942EB mov [esp+0x88], edx
    c.xmm[5] = X86Xmm{};  // 000942F2 xorps xmm5, xmm5
    W32(c.esp + 0x8Cu, c.eax);  // 000942F5 mov [esp+0x8C], eax
    c.ecx = 0xCu;  // 000942FC mov ecx, 0x0C
    c.esi = c.esp + 0x60u;  // 00094301 lea esi, [esp+0x60]
    c.edi = c.esp + 0x90u;  // 00094305 lea edi, [esp+0x90]
    x86_rep_movs(c, kernel::g_base, 4);  // 0009430C rep movsd
    c.eax = R32(c.esp + 0xA8u);  // 0009430E mov eax, [esp+0xA8]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00094315 movaps xmm1, [esp+0x90]
    c.ecx = R32(c.esp + 0xA0u);  // 0009431D mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 00094324 mov edx, [esp+0xA4]
    c.xmm[0].u[0] = c.xmm[4].u[0];  // 0009432B movss xmm0, xmm4
    W32(0x909968u, c.eax);  // 0009432F mov [0x00909968], eax
    c.eax = R32(c.esp + 0xB4u);  // 00094334 mov eax, [esp+0xB4]
    LoadSS(c, 7, R32(0x909968u));  // 0009433B movss xmm7, dword ptr [0x00909968]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00094343 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00094347 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x909970u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009434A movaps [0x00909970], xmm1
    LoadSS(c, 6, R32(0x909978u));  // 00094351 movss xmm6, dword ptr [0x00909978]
    W32(0x909960u, c.ecx);  // 00094359 mov [0x00909960], ecx
    c.ecx = R32(c.esp + 0xACu);  // 0009435F mov ecx, [esp+0xAC]
    W32(0x909964u, c.edx);  // 00094366 mov [0x00909964], edx
    c.edx = R32(c.esp + 0xB0u);  // 0009436C mov edx, [esp+0xB0]
    fa = c.xmm[6].f[0]; fb = c.xmm[5].f[0];
    W32(0x909954u, c.eax);  // 00094376 mov [0x00909954], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0009437B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x90996Cu, c.ecx);  // 0009437F mov [0x0090996C], ecx
    c.ecx = R32(c.esp + 0xB8u);  // 00094385 mov ecx, [esp+0xB8]
    W32(0x909950u, c.edx);  // 0009438C mov [0x00909950], edx
    c.edx = R32(c.esp + 0xBCu);  // 00094392 mov edx, [esp+0xBC]
    W32(0x909958u, c.ecx);  // 00094399 mov [0x00909958], ecx
    W32(0x90995Cu, c.edx);  // 0009439F mov [0x0090995C], edx
    if (!EvenParity(ua & ub)) {  // 000943A5 jp 0x000943B4
        SetHigh8(c.eax, LahfOf(c.xmm[7].f[0], c.xmm[5].f[0]));  // 000943AA lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00094600;  // 000943AE jnp 0x00094600
    }
    x87_push(c, double(F(0x909968u)));  // 000943B4 fld [0x00909968]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000943BA fabs
    FstpF(c, c.esp + 0x18u);  // 000943BC fstp [esp+0x18]
    x87_push(c, double(F(0x909978u)));  // 000943C0 fld [0x00909978]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000943C6 fabs
    FstpF(c, c.esp + 0x14u);  // 000943C8 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x18u)));  // 000943CC fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000943D0 fadd [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 000943D4 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000943DA fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000943DC fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 000943DE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000945F5;  // 000943E2 jnp 0x000945F5
    x87_push(c, double(F(0x909968u)));  // 000943E8 fld [0x00909968]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000943EE movss xmm0, dword ptr [esp+0x14]
    { uint32_t ea = (uint32_t)(0x909968u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000943F4 fmul [0x00909968]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 000943FA movss xmm4, dword ptr [esp+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    x87_push(c, double(F(0x909978u)));  // 00094403 fld [0x00909978]
    { uint32_t ea = (uint32_t)(0x909978u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00094409 fmul [0x00909978]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0009440F faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00094411 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00094413 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x1Cu);  // 00094419 fstp [esp+0x1C]
    if (fa > fb) {  // 0009441D jbe 0x0009450C
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x1Cu);  // 00094423 mulss xmm4, [esp+0x1C]
        LoadSS(c, 0, R32(0x83EB24u));  // 00094429 movss xmm0, dword ptr [0x0083EB24]
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 00094434 movss [esp+0x14], xmm4
        if (fa > fb) {  // 0009443A jbe 0x0009448D
            c.xmm[3] = c.xmm[4];  // 0009443C movaps xmm3, xmm4
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0009443F mulss xmm3, xmm4
            c.xmm[0] = c.xmm[3];  // 00094443 movaps xmm0, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00094446 mulss xmm0, xmm4
            c.xmm[2] = c.xmm[0];  // 0009444A movaps xmm2, xmm0
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 0009444D mulss xmm0, [0x0083EE9C]
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00094455 mulss xmm2, xmm3
            c.xmm[1] = c.xmm[2];  // 00094459 movaps xmm1, xmm2
            c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 0009445C mulss xmm2, [0x0083EE98]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00094464 mulss xmm1, xmm3
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE94u);  // 00094468 mulss xmm1, [0x0083EE94]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00094470 addss xmm1, xmm2
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00094474 addss xmm1, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 00094478 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 00094480 addss xmm1, xmm4
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00094484 subss xmm0, xmm1
            goto loc_000945D8;  // 00094488 jmp 0x000945D8
        }
        x87_push(c, double(F(0x83EB20u)));  // 0009448D fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00094493 fsub [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00094497 fmul [0x0083EB24]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0009449D fabs
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009449F fsqrt
        FstpF(c, c.esp + 0x14u);  // 000944A1 fstp [esp+0x14]
        LoadSS(c, 3, R32(c.esp + 0x14u));  // 000944A5 movss xmm3, dword ptr [esp+0x14]
        c.xmm[4] = c.xmm[3];  // 000944AB movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000944AE mulss xmm4, xmm3
        c.xmm[0] = c.xmm[4];  // 000944B2 movaps xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000944B5 mulss xmm0, xmm3
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 000944B9 mulss xmm3, [0x0083EBA8]
        c.xmm[2] = c.xmm[0];  // 000944C1 movaps xmm2, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 000944C4 mulss xmm0, [0x0083EE90]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000944CC mulss xmm2, xmm4
        c.xmm[1] = c.xmm[2];  // 000944D0 movaps xmm1, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000944D3 mulss xmm2, [0x0083ED2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000944DB mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE8Cu);  // 000944DF mulss xmm1, [0x0083EE8C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000944E7 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000944EB subss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 000944EF movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000944F7 subss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EE88u);  // 000944FB addss xmm1, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00094503 subss xmm0, xmm1
        goto loc_000945D8;  // 00094507 jmp 0x000945D8
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 0009450C mulss xmm0, [esp+0x1C]
    c.xmm[4] = c.xmm[0];  // 00094512 movaps xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00094515 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 00094520 movss [esp+0x14], xmm4
    if (fa > fb) {  // 00094526 jbe 0x0009456A
        c.xmm[3] = c.xmm[4];  // 00094528 movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0009452B mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 0009452F movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 00094532 mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 00094536 movaps xmm2, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE9Cu);  // 00094539 mulss xmm1, [0x0083EE9C]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00094541 mulss xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 00094545 movaps xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 00094548 mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00094550 mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE94u);  // 00094554 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0009455C addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00094560 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00094564 addss xmm0, xmm4
        goto loc_000945D8;  // 00094568 jmp 0x000945D8
    }
    x87_push(c, double(F(0x83EB20u)));  // 0009456A fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00094570 fsub [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00094574 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0009457A fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009457C fsqrt
    FstpF(c, c.esp + 0x14u);  // 0009457E fstp [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 00094582 movss xmm3, dword ptr [esp+0x14]
    c.xmm[4] = c.xmm[3];  // 00094588 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0009458B mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 0009458F movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00094592 mulss xmm1, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 00094596 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 0009459E movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE90u);  // 000945A1 mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000945A9 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000945AD movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 000945B0 mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000945B8 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE8Cu);  // 000945BC mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000945C4 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000945C8 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000945CC subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE88u);  // 000945D0 addss xmm0, [0x0083EE88]
loc_000945D8:
    if (c.xmm[5].f[0] > c.xmm[7].f[0]) {  // 000945DB jbe 0x000945EC
        LoadSS(c, 1, R32(0x7C4C60u));  // 000945DD movss xmm1, dword ptr [0x007C4C60]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000945E5 subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 000945E9 movaps xmm0, xmm1
    }
    if (!(c.xmm[5].f[0] > c.xmm[6].f[0])) goto loc_000945F8;  // 000945EF jbe 0x000945F8
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 000945F1 subss xmm5, xmm0
loc_000945F5:
    c.xmm[0] = c.xmm[5];  // 000945F5 movaps xmm0, xmm5
loc_000945F8:
    W32(0x909980u, c.xmm[0].u[0]);  // 000945F8 movss [0x00909980], xmm0
loc_00094600:
    CallAt(c, 0x0009D2F0, 0x00094605);  // 00094600 call 0x0009D2F0
    c.edi = Pop(c);  // 00094605 pop edi
    c.esi = Pop(c);  // 00094606 pop esi
    c.esp = c.ebp;  // 00094607 mov esp, ebp
    c.ebp = Pop(c);  // 00094609 pop ebp
    return Ret(c);  // 0009460A ret
}

// ScriptMover_SetupMoveTo: a script mover's trajectory (eax) toward the target in ebx from the position in esi over the given time with accel and decel times (as ScriptMover_SetupMove), for the origin or the angles
void ScriptMover_SetupMoveTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x18u;  // 00301240 sub esp, 0x18
    LoadSS(c, 2, R32(c.ebx));  // 00301243 movss xmm2, dword ptr [ebx]
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 00301247 movss xmm3, dword ptr [ebx+0x04]
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0030124C movss xmm0, dword ptr [ebx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 00301251 subss xmm2, [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x4u);  // 00301255 subss xmm3, [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0030125A subss xmm0, [esi+0x08]
    Push(c, c.ebp);  // 0030125F push ebp
    c.ebp = R32(c.esp + 0x30u);  // 00301260 mov ebp, [esp+0x30]
    Push(c, c.edi);  // 00301264 push edi
    c.edi = c.eax;  // 00301265 mov edi, eax
    ua = R32(c.edi); ub = 0x0u;
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030126A movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00301270 movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00301276 movss [esp+0x1C], xmm0
    if (ua != ub) {  // 0030127C jz 0x0030129C
        c.eax = R32(0x98540Cu);  // 0030127E mov eax, [0x0098540C]
        c.ecx = c.esi;  // 00301283 mov ecx, esi
        CallAt(c, 0x002D62C0, 0x0030128A);  // 00301285 call 0x002D62C0
        LoadSS(c, 3, R32(c.esp + 0x18u));  // 0030128A movss xmm3, dword ptr [esp+0x18]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00301290 movss xmm0, dword ptr [esp+0x1C]
        LoadSS(c, 2, R32(c.esp + 0x14u));  // 00301296 movss xmm2, dword ptr [esp+0x14]
    }
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 0030129C movss xmm4, dword ptr [esp+0x28]
    c.xmm[5] = X86Xmm{};  // 003012A2 xorps xmm5, xmm5
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 003012A5 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[5].f[0]));  // 003012AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0030135D;  // 003012B2 jp 0x0030135D
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[5].f[0]));  // 003012BB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0030135D;  // 003012BF jp 0x0030135D
    c.eax = R32(0x98540Cu);  // 003012C5 mov eax, [0x0098540C]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 003012CA movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 003012D0 movss xmm1, dword ptr [0x0083EB9C]
    c.edx = R32(c.esp + 0x38u);  // 003012D8 mov edx, [esp+0x38]
    W32(c.edi + 0x4u, c.eax);  // 003012DC mov [edi+0x04], eax
    c.eax = R32(c.esp + 0x44u);  // 003012DF mov eax, [esp+0x44]
    c.xmm[6] = c.xmm[4];  // 003012E3 movaps xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 003012E6 mulss xmm6, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[6].f[0]));  // 003012EA cvttss2si ecx, xmm6
    W32(c.edi + 0x8u, c.ecx);  // 003012EE mov [edi+0x08], ecx
    W32(c.ebp, c.xmm[4].u[0]);  // 003012F1 movss [ebp], xmm4
    W32(c.edx, c.xmm[5].u[0]);  // 003012F6 movss [edx], xmm5
    c.ecx = R32(c.ebx);  // 003012FA mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 003012FC mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 003012FE mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00301301 mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 00301304 mov ecx, [ebx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00301307 mov [eax+0x08], ecx
    c.edx = R32(c.esi);  // 0030130A mov edx, [esi]
    c.xmm[4].f[0] = float(int32_t(R32(c.edi + 0x8u)));  // 0030130C cvtsi2ss xmm4, [edi+0x08]
    W32(c.edi + 0xCu, c.edx);  // 00301311 mov [edi+0x0C], edx
    c.eax = R32(c.esi + 0x4u);  // 00301314 mov eax, [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[4].f[0];  // 00301317 divss xmm1, xmm4
    c.xmm[4] = c.xmm[1];  // 0030131B movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0030131E mulss xmm4, xmm2
    W32(c.edi + 0x10u, c.eax);  // 00301322 mov [edi+0x10], eax
    c.ecx = R32(c.esi + 0x8u);  // 00301325 mov ecx, [esi+0x08]
    c.xmm[2] = c.xmm[1];  // 00301328 movaps xmm2, xmm1
    W32(c.edi + 0x14u, c.ecx);  // 0030132B mov [edi+0x14], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0030132E mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00301332 mulss xmm1, xmm0
    W32(c.edi + 0x18u, c.xmm[4].u[0]);  // 00301336 movss [edi+0x18], xmm4
    W32(c.edi + 0x1Cu, c.xmm[2].u[0]);  // 0030133B movss [edi+0x1C], xmm2
    W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 00301340 movss [edi+0x20], xmm1
    W32(c.edi, 0x3u);  // 00301345 mov dword ptr [edi], 0x03
    c.eax = R32(0x98540Cu);  // 0030134B mov eax, [0x0098540C]
    c.ecx = c.esi;  // 00301350 mov ecx, esi
    CallAt(c, 0x002D62C0, 0x00301357);  // 00301352 call 0x002D62C0
    c.edi = Pop(c);  // 00301357 pop edi
    c.ebp = Pop(c);  // 00301358 pop ebp
    c.esp = c.esp + 0x18u;  // 00301359 add esp, 0x18
    return Ret(c);  // 0030135C ret
loc_0030135D:
    LoadSS(c, 5, R32(c.esp + 0x24u));  // 0030135D movss xmm5, dword ptr [esp+0x24]
    c.edx = R32(c.esp + 0x38u);  // 00301363 mov edx, [esp+0x38]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 00301367 subss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 0030136B subss xmm5, xmm1
    W32(c.ebp, c.xmm[5].u[0]);  // 0030136F movss [ebp], xmm5
    W32(c.edx, c.xmm[1].u[0]);  // 00301374 movss [edx], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 00301378 mulss xmm0, xmm0
    c.xmm[1] = c.xmm[3];  // 0030137C movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0030137F mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00301383 addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 00301387 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0030138A mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0030138E addss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00301392 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 00301398 fld [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0030139C movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x003013A7);  // 003013A2 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 003013A7 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 003013AB fld [esp+0x08]
    LoadSS(c, 2, R32(0x83EBA8u));  // 003013AF movss xmm2, dword ptr [0x0083EBA8]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 003013B7 movss xmm0, dword ptr [esp+0x24]
    c.eax = R32(c.esp + 0x30u);  // 003013BD mov eax, [esp+0x30]
    FstpF(c, c.esp + 0x8u);  // 003013C1 fstp [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 003013C5 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 003013CB mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 003013CF subss xmm0, [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 003013D5 subss xmm0, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 003013DB mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 003013DF divss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 003013E3 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003013E9 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 003013EF fld [esp+0x08]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 003013F3 movss [esp+0x10], xmm1
    W32(c.eax, c.xmm[1].u[0]);  // 003013F9 movss [eax], xmm1
    CallAt(c, 0x0033ACF4, 0x00301402);  // 003013FD call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00301402 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00301406 fld [esp+0x0C]
    c.xmm[5] = X86Xmm{};  // 0030140A xorps xmm5, xmm5
    FstpF(c, c.esp + 0x8u);  // 0030140D fstp [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 00301411 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00301417 fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0030141B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0030141D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0030141F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00301423 jnp 0x0030144D
        LoadSS(c, 0, R32(0x83EB20u));  // 00301425 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);  // 0030142D divss xmm0, [esp+0x08]
        c.xmm[3] = c.xmm[0];  // 00301433 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x14u);  // 00301436 mulss xmm3, [esp+0x14]
        c.xmm[4] = c.xmm[0];  // 0030143C movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x18u);  // 0030143F mulss xmm4, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00301445 mulss xmm0, [esp+0x1C]
        goto loc_00301456;  // 0030144B jmp 0x00301456
    }
    c.xmm[0] = c.xmm[5];  // 0030144D movaps xmm0, xmm5
    c.xmm[4] = c.xmm[5];  // 00301450 movaps xmm4, xmm5
    c.xmm[3] = c.xmm[5];  // 00301453 movaps xmm3, xmm5
loc_00301456:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00301456 movss xmm1, dword ptr [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 0030145C movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0030145F mulss xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 00301463 movaps xmm3, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00301466 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0030146A movss xmm0, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 00301473 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 00301477 mulss xmm3, xmm4
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030147B movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00301481 movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00301487 movss [esp+0x1C], xmm1
    if (EvenParity(ua & ub)) {  // 0030148D jnp 0x003014F9
        c.ecx = R32(0x98540Cu);  // 0030148F mov ecx, [0x0098540C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00301495 mulss xmm0, [0x0083EB9C]
        W32(c.edi + 0x4u, c.ecx);  // 0030149D mov [edi+0x04], ecx
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003014A0 cvttss2si eax, xmm0
        W32(c.edi + 0x8u, c.eax);  // 003014A4 mov [edi+0x08], eax
        c.edx = R32(c.esi);  // 003014A7 mov edx, [esi]
        W32(c.edi + 0xCu, c.edx);  // 003014A9 mov [edi+0x0C], edx
        c.ecx = R32(c.esi + 0x4u);  // 003014AC mov ecx, [esi+0x04]
        W32(c.edi + 0x10u, c.ecx);  // 003014AF mov [edi+0x10], ecx
        c.edx = R32(c.esi + 0x8u);  // 003014B2 mov edx, [esi+0x08]
        W32(c.edi + 0x14u, c.edx);  // 003014B5 mov [edi+0x14], edx
        W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 003014B8 movss [edi+0x18], xmm2
        W32(c.edi + 0x1Cu, c.xmm[3].u[0]);  // 003014BD movss [edi+0x1C], xmm3
        W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 003014C2 movss [edi+0x20], xmm1
        W32(c.edi, 0x9u);  // 003014C7 mov dword ptr [edi], 0x09
        c.ecx = R32(0x98540Cu);  // 003014CD mov ecx, [0x0098540C]
        c.eax = c.eax + c.ecx;  // 003014D3 add eax, ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 003014D5 mov ecx, [esp+0x3C]
        CallAt(c, 0x002D62C0, 0x003014DE);  // 003014D9 call 0x002D62C0
        LoadSS(c, 2, R32(c.esp + 0x14u));  // 003014DE movss xmm2, dword ptr [esp+0x14]
        LoadSS(c, 3, R32(c.esp + 0x18u));  // 003014E4 movss xmm3, dword ptr [esp+0x18]
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 003014EA movss xmm1, dword ptr [esp+0x1C]
        c.ecx = R32(c.esp + 0x3Cu);  // 003014F0 mov ecx, [esp+0x3C]
        goto loc_003015DF;  // 003014F4 jmp 0x003015DF
    }
    c.edx = R32(c.esi);  // 003014F9 mov edx, [esi]
    c.ecx = R32(c.esp + 0x3Cu);  // 003014FB mov ecx, [esp+0x3C]
    W32(c.ecx, c.edx);  // 003014FF mov [ecx], edx
    c.eax = R32(c.esi + 0x4u);  // 00301501 mov eax, [esi+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 00301504 mov [ecx+0x04], eax
    c.edx = R32(c.esi + 0x8u);  // 00301507 mov edx, [esi+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0030150A mov [ecx+0x08], edx
    LoadSS(c, 0, R32(c.ebp));  // 0030150D movss xmm0, dword ptr [ebp]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 00301515 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00301519 jnp 0x00301599
        c.eax = R32(0x98540Cu);  // 0030151B mov eax, [0x0098540C]
        LoadSS(c, 0, R32(0x83EB9Cu));  // 00301520 movss xmm0, dword ptr [0x0083EB9C]
        W32(c.edi + 0x4u, c.eax);  // 00301528 mov [edi+0x04], eax
        LoadSS(c, 4, R32(c.ebp));  // 0030152B movss xmm4, dword ptr [ebp]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 00301530 mulss xmm4, xmm0
        c.edx = uint32_t(sse_cvtt(c.xmm[4].f[0]));  // 00301534 cvttss2si edx, xmm4
        W32(c.edi + 0x8u, c.edx);  // 00301538 mov [edi+0x08], edx
        c.eax = R32(c.esi);  // 0030153B mov eax, [esi]
        c.xmm[7].f[0] = float(int32_t(R32(c.edi + 0x8u)));  // 0030153D cvtsi2ss xmm7, [edi+0x08]
        W32(c.edi + 0xCu, c.eax);  // 00301542 mov [edi+0x0C], eax
        c.edx = R32(c.esi + 0x4u);  // 00301545 mov edx, [esi+0x04]
        W32(c.edi + 0x10u, c.edx);  // 00301548 mov [edi+0x10], edx
        c.eax = R32(c.esi + 0x8u);  // 0030154B mov eax, [esi+0x08]
        W32(c.edi + 0x14u, c.eax);  // 0030154E mov [edi+0x14], eax
        LoadSS(c, 4, R32(c.ebp));  // 00301551 movss xmm4, dword ptr [ebp]
        LoadSS(c, 5, R32(c.ebp));  // 00301556 movss xmm5, dword ptr [ebp]
        LoadSS(c, 6, R32(c.ebp));  // 0030155B movss xmm6, dword ptr [ebp]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[7].f[0];  // 00301560 divss xmm0, xmm7
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00301564 mulss xmm4, xmm2
        c.xmm[7] = c.xmm[0];  // 00301568 movaps xmm7, xmm0
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 0030156B mulss xmm7, xmm4
        c.xmm[4] = c.xmm[0];  // 0030156F movaps xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 00301572 mulss xmm5, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[1].f[0];  // 00301576 mulss xmm6, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 0030157A mulss xmm4, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 0030157E mulss xmm0, xmm6
        W32(c.edi + 0x18u, c.xmm[7].u[0]);  // 00301582 movss [edi+0x18], xmm7
        W32(c.edi + 0x1Cu, c.xmm[4].u[0]);  // 00301587 movss [edi+0x1C], xmm4
        W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 0030158C movss [edi+0x20], xmm0
        W32(c.edi, 0x3u);  // 00301591 mov dword ptr [edi], 0x03
        goto loc_003015DF;  // 00301597 jmp 0x003015DF
    }
    c.edx = R32(0x98540Cu);  // 00301599 mov edx, [0x0098540C]
    c.eax = R32(c.esp + 0x38u);  // 0030159F mov eax, [esp+0x38]
    W32(c.edi + 0x4u, c.edx);  // 003015A3 mov [edi+0x04], edx
    LoadSS(c, 0, R32(c.eax));  // 003015A6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003015AA mulss xmm0, [0x0083EB9C]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003015B2 cvttss2si edx, xmm0
    W32(c.edi + 0x8u, c.edx);  // 003015B6 mov [edi+0x08], edx
    c.eax = R32(c.esi);  // 003015B9 mov eax, [esi]
    W32(c.edi + 0xCu, c.eax);  // 003015BB mov [edi+0x0C], eax
    c.edx = R32(c.esi + 0x4u);  // 003015BE mov edx, [esi+0x04]
    W32(c.edi + 0x10u, c.edx);  // 003015C1 mov [edi+0x10], edx
    c.eax = R32(c.esi + 0x8u);  // 003015C4 mov eax, [esi+0x08]
    W32(c.edi + 0x14u, c.eax);  // 003015C7 mov [edi+0x14], eax
    W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 003015CA movss [edi+0x18], xmm2
    W32(c.edi + 0x1Cu, c.xmm[3].u[0]);  // 003015CF movss [edi+0x1C], xmm3
    W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 003015D4 movss [edi+0x20], xmm1
    W32(c.edi, 0xAu);  // 003015D9 mov dword ptr [edi], 0x0A
loc_003015DF:
    LoadSS(c, 0, R32(c.ebp));  // 003015DF movss xmm0, dword ptr [ebp]
    c.eax = R32(c.esp + 0x40u);  // 003015E4 mov eax, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 003015E8 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);  // 003015EC addss xmm0, [ecx]
    W32(c.eax, c.xmm[0].u[0]);  // 003015F0 movss [eax], xmm0
    LoadSS(c, 0, R32(c.ebp));  // 003015F4 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 003015F9 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);  // 003015FD addss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00301602 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.ebp));  // 00301607 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0030160C mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);  // 00301610 addss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00301615 movss [eax+0x08], xmm0
    c.ecx = R32(c.ebx);  // 0030161A mov ecx, [ebx]
    c.eax = R32(c.esp + 0x44u);  // 0030161C mov eax, [esp+0x44]
    W32(c.eax, c.ecx);  // 00301620 mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 00301622 mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00301625 mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 00301628 mov ecx, [ebx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0030162B mov [eax+0x08], ecx
    c.eax = R32(0x98540Cu);  // 0030162E mov eax, [0x0098540C]
    c.ecx = c.esi;  // 00301633 mov ecx, esi
    CallAt(c, 0x002D62C0, 0x0030163A);  // 00301635 call 0x002D62C0
    c.edi = Pop(c);  // 0030163A pop edi
    c.ebp = Pop(c);  // 0030163B pop ebp
    c.esp = c.esp + 0x18u;  // 0030163C add esp, 0x18
    return Ret(c);  // 0030163F ret
}

// nglBeginSceneRender: the renderer's scene start: the depth, stencil and other render states set through the D3D device (ZEnable 0x3E8210, SetRenderState_Simple 0x3E89F0, RopZCmpAlwaysRead 0x3E8650, StencilEnable 0x3E82B0) where they differ from the cached ones (0x902F80, 0x902F84, 0x902F14), nglIsPAL50 (0x64560) checked first
void nglBeginSceneRender(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00073ED0 push ebp
    c.ebp = c.esp;  // 00073ED1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00073ED3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 00073ED6 sub esp, 0x44
    c.ecx = R32(0x90259Cu);  // 00073ED9 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(c.ecx + 0x3CCu));  // 00073EDF movss xmm0, dword ptr [ecx+0x3CC]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    Push(c, c.ebx);  // 00073EEE push ebx
    SetHigh8(c.eax, LahfOf(fa, fb));  // 00073EEF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 00073EF3 push esi
    Push(c, c.edi);  // 00073EF4 push edi
    if (!EvenParity(ua & ub)) {  // 00073EF5 jp 0x00073F43
        CallAt(c, 0x00064560, 0x00073EFC);  // 00073EF7 call 0x00064560
        ua = (c.eax & 0xFF);
        LoadSS(c, 0, R32(0x83EB5Cu));  // 00073EFE movss xmm0, dword ptr [0x0083EB5C]
        if (ua == 0) {  // 00073F06 jnz 0x00073F10
            LoadSS(c, 0, R32(0x7BC670u));  // 00073F08 movss xmm0, dword ptr [0x007BC670]
        }
        c.eax = R32(0x9028E8u);  // 00073F10 mov eax, [0x009028E8]
        { uint32_t ea = (uint32_t)(0x9028E8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00073F15 fild [0x009028E8]
        ua = c.eax;
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00073F1D movss [esp+0x14], xmm0
        if (int32_t(ua) < 0) {  // 00073F23 jnl 0x00073F2B
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00073F25 fadd [0x0083EB2C]
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00073F2B fmul [esp+0x14]
        c.ecx = R32(0x90259Cu);  // 00073F2F mov ecx, [0x0090259C]
        { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00073F35 fmul [0x0083EB4C]
        FstpF(c, c.ecx + 0x3D0u);  // 00073F3B fstp [ecx+0x3D0]
        goto loc_00073F4F;  // 00073F41 jmp 0x00073F4F
    }
    c.edx = R32(c.ecx + 0x3CCu);  // 00073F43 mov edx, [ecx+0x3CC]
    W32(c.ecx + 0x3D0u, c.edx);  // 00073F49 mov [ecx+0x3D0], edx
loc_00073F4F:
    c.esi = R32(c.ebp + 0x8u);  // 00073F4F mov esi, [ebp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x384u)));  // 00073F52 mov al, byte ptr [esi+0x384]
    if ((c.eax & 0xFF) != 0) goto loc_00073F89;  // 00073F5A jnz 0x00073F89
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x385u)));  // 00073F5C mov al, byte ptr [esi+0x385]
    if ((c.eax & 0xFF) != 0) goto loc_00073F89;  // 00073F64 jnz 0x00073F89
    c.eax = R32(0x902F80u);  // 00073F66 mov eax, [0x00902F80]
    if (c.eax == 0) goto loc_000740A5;  // 00073F6D jz 0x000740A5
    Push(c, 0x0u);  // 00073F73 push 0x00
    CallAt(c, 0x003E8210, 0x00073F7A);  // 00073F75 call 0x003E8210
    W32(0x902F80u, 0x0u);  // 00073F7A mov dword ptr [0x00902F80], 0x00
    goto loc_000740A5;  // 00073F84 jmp 0x000740A5
loc_00073F89:
    c.eax = R32(0x902F80u);  // 00073F89 mov eax, [0x00902F80]
    c.ebx = 0x1u;  // 00073F8E mov ebx, 0x01
    if (c.eax != c.ebx) {  // 00073F95 jz 0x00073FA3
        Push(c, c.ebx);  // 00073F97 push ebx
        CallAt(c, 0x003E8210, 0x00073F9D);  // 00073F98 call 0x003E8210
        W32(0x902F80u, c.ebx);  // 00073F9D mov [0x00902F80], ebx
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x385u)));  // 00073FA3 mov al, byte ptr [esi+0x385]
    if ((c.eax & 0xFF) != 0) {  // 00073FAB jz 0x00073FE6
        c.eax = R32(0x902F84u);  // 00073FAD mov eax, [0x00902F84]
        c.esi = 0x203u;  // 00073FB2 mov esi, 0x203
        if (c.eax != c.esi) {  // 00073FB9 jz 0x00073FD3
            c.edx = c.esi;  // 00073FBB mov edx, esi
            c.ecx = 0x40354u;  // 00073FBD mov ecx, 0x40354
            CallAt(c, 0x003E89F0, 0x00073FC7);  // 00073FC2 call 0x003E89F0
            W32(0x3F840Cu, c.esi);  // 00073FC7 mov [0x003F840C], esi
            W32(0x902F84u, c.esi);  // 00073FCD mov [0x00902F84], esi
        }
        Push(c, 0x0u);  // 00073FD3 push 0x00
        CallAt(c, 0x003E8650, 0x00073FDA);  // 00073FD5 call 0x003E8650
        W8(0x902FEBu, uint8_t(0x0u));  // 00073FDA mov byte ptr [0x00902FEB], 0x00
        goto loc_000740A5;  // 00073FE1 jmp 0x000740A5
    }
    SetLow8(c.eax, uint32_t(R8(0x902F08u)));  // 00073FE6 mov al, byte ptr [0x00902F08]
    ua = (c.eax & 0xFF);
    c.edi = 0x207u;  // 00073FED mov edi, 0x207
    if (ua == 0) {  // 00073FF2 jnz 0x0007406B
        Push(c, c.ebx);  // 00073FF4 push ebx
        CallAt(c, 0x003E82B0, 0x00073FFA);  // 00073FF5 call 0x003E82B0
        ua = R32(0x902F14u); ub = c.edi;
        W8(0x902F08u, uint8_t((c.ebx & 0xFF)));  // 00074000 mov byte ptr [0x00902F08], bl
        if (ua != ub) {  // 00074006 jz 0x00074020
            c.edx = c.edi;  // 00074008 mov edx, edi
            c.ecx = 0x40364u;  // 0007400A mov ecx, 0x40364
            CallAt(c, 0x003E89F0, 0x00074014);  // 0007400F call 0x003E89F0
            W32(0x3F8440u, c.edi);  // 00074014 mov [0x003F8440], edi
            W32(0x902F14u, c.edi);  // 0007401A mov [0x00902F14], edi
        }
        c.eax = R32(0x902F20u);  // 00074020 mov eax, [0x00902F20]
        c.esi = 0xFFu;  // 00074025 mov esi, 0xFF
        if (c.eax != c.esi) {  // 0007402C jz 0x00074046
            c.edx = c.esi;  // 0007402E mov edx, esi
            c.ecx = 0x4036Cu;  // 00074030 mov ecx, 0x4036C
            CallAt(c, 0x003E89F0, 0x0007403A);  // 00074035 call 0x003E89F0
            W32(0x3F8448u, c.esi);  // 0007403A mov [0x003F8448], esi
            W32(0x902F20u, c.esi);  // 00074040 mov [0x00902F20], esi
        }
        c.eax = R32(0x902F10u);  // 00074046 mov eax, [0x00902F10]
        c.esi = 0u;  // 0007404B xor esi, esi
        if (c.eax == c.esi) goto loc_00074079;  // 0007404F jz 0x00074079
        c.edx = 0u;  // 00074051 xor edx, edx
        c.ecx = 0x40378u;  // 00074053 mov ecx, 0x40378
        CallAt(c, 0x003E89F0, 0x0007405D);  // 00074058 call 0x003E89F0
        W32(0x3F843Cu, c.esi);  // 0007405D mov [0x003F843C], esi
        W32(0x902F10u, c.esi);  // 00074063 mov [0x00902F10], esi
        goto loc_00074079;  // 00074069 jmp 0x00074079
    }
    Push(c, 0x0u);  // 0007406B push 0x00
    CallAt(c, 0x003E82B0, 0x00074072);  // 0007406D call 0x003E82B0
    W8(0x902F08u, uint8_t(0x0u));  // 00074072 mov byte ptr [0x00902F08], 0x00
loc_00074079:
    if (R32(0x902F84u) != c.edi) {  // 0007407F jz 0x00074099
        c.edx = c.edi;  // 00074081 mov edx, edi
        c.ecx = 0x40354u;  // 00074083 mov ecx, 0x40354
        CallAt(c, 0x003E89F0, 0x0007408D);  // 00074088 call 0x003E89F0
        W32(0x3F840Cu, c.edi);  // 0007408D mov [0x003F840C], edi
        W32(0x902F84u, c.edi);  // 00074093 mov [0x00902F84], edi
    }
    Push(c, c.ebx);  // 00074099 push ebx
    CallAt(c, 0x003E8650, 0x0007409F);  // 0007409A call 0x003E8650
    W8(0x902FEBu, uint8_t((c.ebx & 0xFF)));  // 0007409F mov byte ptr [0x00902FEB], bl
loc_000740A5:
    c.eax = R32(0x90259Cu);  // 000740A5 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x8u);  // 000740AA mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x2FCu);  // 000740AD mov edx, [eax+0x2FC]
    c.ebx = R32(c.eax + 0x2F8u);  // 000740B3 mov ebx, [eax+0x2F8]
    Push(c, c.ecx);  // 000740B9 push ecx
    Push(c, 0x0u);  // 000740BA push 0x00
    Push(c, c.edx);  // 000740BC push edx
    Push(c, c.ebx);  // 000740BD push ebx
    CallAt(c, 0x00078810, 0x000740C3);  // 000740BE call 0x00078810
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x28u)));  // 000740C3 mov al, byte ptr [ebx+0x28]
    c.esp = c.esp + 0x10u;  // 000740C6 add esp, 0x10
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 000740CB jz 0x000740ED
        CallAt(c, 0x00064640, 0x000740D2);  // 000740CD call 0x00064640
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000740D2 cvtsi2ss xmm0, eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000740D6 movss [esp+0x10], xmm0
        CallAt(c, 0x00064650, 0x000740E1);  // 000740DC call 0x00064650
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000740E1 cvtsi2ss xmm0, eax
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000740E5 movss [esp+0x14], xmm0
        goto loc_00074115;  // 000740EB jmp 0x00074115
    }
    c.eax = R32(c.ebx + 0x10u);  // 000740ED mov eax, [ebx+0x10]
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000740F0 fild [ebx+0x10]
    if (int32_t(c.eax) < 0) {  // 000740F5 jnl 0x000740FD
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000740F7 fadd [0x0083EB2C]
    }
    c.ecx = R32(c.ebx + 0x14u);  // 000740FD mov ecx, [ebx+0x14]
    FstpF(c, c.esp + 0x10u);  // 00074100 fstp [esp+0x10]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.ebx + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00074106 fild [ebx+0x14]
    if (int32_t(ua) < 0) {  // 00074109 jnl 0x00074111
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007410B fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x14u);  // 00074111 fstp [esp+0x14]
loc_00074115:
    c.esi = R32(0x90259Cu);  // 00074115 mov esi, [0x0090259C]
    x87_push(c, double(F(c.esi + 0x338u)));  // 0007411B fld [esi+0x338]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074121 fadd [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074127 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0007412D fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074131 fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x0007413C);  // 00074137 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x33Cu)));  // 0007413C fld [esi+0x33C]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074142 fadd [0x0083EB20]
    W32(c.esp + 0x18u, c.eax);  // 00074148 mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0007414C fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074152 fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074156 fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x00074161);  // 0007415C call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x340u)));  // 00074161 fld [esi+0x340]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074167 fadd [0x0083EB20]
    W32(c.esp + 0x1Cu, c.eax);  // 0007416D mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074171 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074177 fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007417B fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x00074186);  // 00074181 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x344u)));  // 00074186 fld [esi+0x344]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007418C fadd [0x0083EB20]
    c.edi = c.eax;  // 00074192 mov edi, eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074194 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0007419A fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007419E fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x000741A9);  // 000741A4 call 0x001F0BF4
    c.ecx = R32(c.ebx + 0x4u);  // 000741A9 mov ecx, [ebx+0x04]
    if ((((c.ecx >> 8) & 0xFF) & 0x1u) != 0) {  // 000741AF jz 0x000741D3
        x87_push(c, double(F(c.esp + 0x10u)));  // 000741B1 fld [esp+0x10]
        c.eax = 0u;  // 000741B5 xor eax, eax
        W32(c.esp + 0x3Cu, c.eax);  // 000741B7 mov [esp+0x3C], eax
        W32(c.esp + 0x38u, c.eax);  // 000741BB mov [esp+0x38], eax
        CallAt(c, 0x001F0BF4, 0x000741C4);  // 000741BF call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x14u)));  // 000741C4 fld [esp+0x14]
        W32(c.esp + 0x40u, c.eax);  // 000741C8 mov [esp+0x40], eax
        CallAt(c, 0x001F0BF4, 0x000741D1);  // 000741CC call 0x001F0BF4
        goto loc_000741EB;  // 000741D1 jmp 0x000741EB
    }
    c.ecx = R32(c.esp + 0x18u);  // 000741D3 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 000741D7 mov edx, [esp+0x1C]
    c.edi = c.edi - c.ecx;  // 000741DB sub edi, ecx
    W32(c.esp + 0x38u, c.ecx);  // 000741DD mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000741E1 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.edi);  // 000741E5 mov [esp+0x40], edi
    c.eax = c.eax - c.edx;  // 000741E9 sub eax, edx
loc_000741EB:
    c.xmm[0] = X86Xmm{};  // 000741EB xorps xmm0, xmm0
    c.edx = c.esp + 0x38u;  // 000741EE lea edx, [esp+0x38]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000741F2 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000741F8 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.edx);  // 00074200 push edx
    W32(c.esp + 0x48u, c.eax);  // 00074201 mov [esp+0x48], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00074205 movss [esp+0x50], xmm0
    CallAt(c, 0x003E5CC0, 0x00074210);  // 0007420B call 0x003E5CC0
    c.esi = R32(0x90259Cu);  // 00074210 mov esi, [0x0090259C]
    c.eax = R32(c.esi + 0x360u);  // 00074216 mov eax, [esi+0x360]
    if (c.eax != 0) {  // 0007421E jz 0x000742C2
        c.eax = R32(0x902FA8u);  // 00074224 mov eax, [0x00902FA8]
        c.edi = 0x1010101u;  // 00074229 mov edi, 0x1010101
        if (c.eax != c.edi) {  // 00074230 jz 0x00074250
            c.edx = c.edi;  // 00074232 mov edx, edi
            c.ecx = 0x40358u;  // 00074234 mov ecx, 0x40358
            CallAt(c, 0x003E89F0, 0x0007423E);  // 00074239 call 0x003E89F0
            c.esi = R32(0x90259Cu);  // 0007423E mov esi, [0x0090259C]
            W32(0x3F8434u, c.edi);  // 00074244 mov [0x003F8434], edi
            W32(0x902FA8u, c.edi);  // 0007424A mov [0x00902FA8], edi
        }
        LoadSS(c, 0, R32(0x83EB8Cu));  // 00074250 movss xmm0, dword ptr [0x0083EB8C]
        c.eax = R32(c.esi + 0x4u);  // 00074258 mov eax, [esi+0x04]
        { uint32_t ea = (uint32_t)(c.esi + 0x370u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0007425B movaps xmm1, [esi+0x370]
        c.ecx = R32(c.esi + 0x364u);  // 00074262 mov ecx, [esi+0x364]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00074268 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0007426C mulps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0007426F movaps [esp+0x20], xmm1
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 00074274 fld [esp+0x2C]
        Push(c, c.eax);  // 00074278 push eax
        Push(c, c.ecx);  // 00074279 push ecx
        CallAt(c, 0x001F0BF4, 0x0007427F);  // 0007427A call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x28u)));  // 0007427F fld [esp+0x28]
        c.edi = c.eax;  // 00074283 mov edi, eax
        c.edi = c.edi << 8u;  // 00074285 shl edi, 0x08
        CallAt(c, 0x001F0BF4, 0x0007428D);  // 00074288 call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 0007428D fld [esp+0x2C]
        c.edi = c.edi | c.eax;  // 00074291 or edi, eax
        c.edi = c.edi << 8u;  // 00074293 shl edi, 0x08
        CallAt(c, 0x001F0BF4, 0x0007429B);  // 00074296 call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x30u)));  // 0007429B fld [esp+0x30]
        c.edi = c.edi | c.eax;  // 0007429F or edi, eax
        c.edi = c.edi << 8u;  // 000742A1 shl edi, 0x08
        CallAt(c, 0x001F0BF4, 0x000742A9);  // 000742A4 call 0x001F0BF4
        c.edx = R32(c.esi + 0x360u);  // 000742A9 mov edx, [esi+0x360]
        c.edi = c.edi | c.eax;  // 000742AF or edi, eax
        Push(c, c.edi);  // 000742B1 push edi
        Push(c, c.edx);  // 000742B2 push edx
        Push(c, 0x0u);  // 000742B3 push 0x00
        Push(c, 0x0u);  // 000742B5 push 0x00
        CallAt(c, 0x003EAD90, 0x000742BC);  // 000742B7 call 0x003EAD90
        c.esi = R32(0x90259Cu);  // 000742BC mov esi, [0x0090259C]
    }
    c.edi = R32(c.esi + 0x380u);  // 000742C2 mov edi, [esi+0x380]
    if (R32(0x902FA8u) != c.edi) {  // 000742CE jz 0x000742EE
        c.edx = c.edi;  // 000742D0 mov edx, edi
        c.ecx = 0x40358u;  // 000742D2 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000742DC);  // 000742D7 call 0x003E89F0
        c.esi = R32(0x90259Cu);  // 000742DC mov esi, [0x0090259C]
        W32(0x3F8434u, c.edi);  // 000742E2 mov [0x003F8434], edi
        W32(0x902FA8u, c.edi);  // 000742E8 mov [0x00902FA8], edi
    }
    LoadSS(c, 0, R32(c.esi + 0x3D0u));  // 000742EE movss xmm0, dword ptr [esi+0x3D0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8A2978u);  // 000742F6 mulss xmm0, [0x008A2978]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000742FE movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00074304 fld [esp+0x1C]
    { ST(c, 0) = x87_round(c, ST(c, 0)); }  // 00074308 frndint
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST(c, 0)); x87_pop(c); }  // 0007430A fistp [esp+0x18]
    c.eax = R32(0x90259Cu);  // 0007430E mov eax, [0x0090259C]
    c.ecx = R32(c.esp + 0x18u);  // 00074313 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00074317 pop edi
    c.esi = Pop(c);  // 00074318 pop esi
    W32(c.eax + 0x3D4u, c.ecx);  // 00074319 mov [eax+0x3D4], ecx
    c.ebx = Pop(c);  // 0007431F pop ebx
    c.esp = c.ebp;  // 00074320 mov esp, ebp
    c.ebp = Pop(c);  // 00074322 pop ebp
    return Ret(c);  // 00074323 ret
}

// FxOp1d5_Draw: an effects draw op: the quad batch's material (nglQuadBatch_SetMaterial 0x9D5B0), vertex shader constants (0x3E7490) and shaders (0x760C0, 0x760A0) set, then quads reserved (nglQuadBatch_Reserve 0x9D200) and written from the element and the effects view (0x909984), with FastAcos (0xA7570)
void FxOp1d5_Draw(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A6E40 push ebp
    c.ebp = c.esp;  // 000A6E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A6E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 000A6E46 sub esp, 0x124
    Push(c, c.ebx);  // 000A6E4C push ebx
    Push(c, c.esi);  // 000A6E4D push esi
    Push(c, c.edi);  // 000A6E4E push edi
    c.edi = c.ecx;  // 000A6E4F mov edi, ecx
    c.eax = R32(c.edi + 0x80u);  // 000A6E51 mov eax, [edi+0x80]
    c.ecx = R32(c.eax + 0x24u);  // 000A6E57 mov ecx, [eax+0x24]
    c.edx = R32(c.eax + 0x20u);  // 000A6E5A mov edx, [eax+0x20]
    Push(c, 0x7Fu);  // 000A6E5D push 0x7F
    Push(c, 0x0u);  // 000A6E5F push 0x00
    Push(c, c.ecx);  // 000A6E61 push ecx
    Push(c, c.edx);  // 000A6E62 push edx
    CallAt(c, 0x0009D5B0, 0x000A6E68);  // 000A6E63 call 0x0009D5B0
    c.eax = R32(0x90259Cu);  // 000A6E68 mov eax, [0x0090259C]
    c.eax = c.eax + 0x190u;  // 000A6E6D add eax, 0x190
    c.ecx = c.eax;  // 000A6E72 mov ecx, eax
    c.edx = R32(c.ecx);  // 000A6E74 mov edx, [ecx]
    W32(c.esp + 0x50u, c.edx);  // 000A6E76 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A6E7A mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 000A6E7D mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A6E81 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A6E84 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 000A6E87 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.ecx);  // 000A6E8B mov [esp+0x5C], ecx
    c.edx = c.eax + 0x10u;  // 000A6E8F lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000A6E92 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000A6E94 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000A6E98 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A6E9B movaps xmm2, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 000A6EA0 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000A6EA4 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000A6EA7 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000A6EAA mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000A6EAE mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000A6EB2 movaps xmm4, [esp+0x30]
    c.ecx = c.eax + 0x20u;  // 000A6EB7 lea ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 000A6EBA mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000A6EBC mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000A6EC0 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000A6EC3 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A6EC7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A6ECA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A6ECD mov [esp+0x28], edx
    c.esp = c.esp + 0x10u;  // 000A6ED1 add esp, 0x10
    c.eax = c.eax + 0x30u;  // 000A6ED4 add eax, 0x30
    c.edx = R32(c.eax);  // 000A6ED7 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 000A6ED9 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000A6EDD mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A6EE0 movaps xmm3, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 000A6EE5 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 000A6EE9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000A6EEC mov eax, [eax+0x0C]
    W32(c.esp + 0x54u, c.ecx);  // 000A6EEF mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 000A6EF3 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 000A6EF7 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A6EFB movaps xmm5, [esp+0x50]
    c.xmm[0] = c.xmm[2];  // 000A6F00 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000A6F03 shufps xmm0, xmm4, 0x44
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000A6F07 shufps xmm2, xmm4, 0xEE
    c.xmm[4] = c.xmm[0];  // 000A6F0B movaps xmm4, xmm0
    c.xmm[1] = c.xmm[3];  // 000A6F0E movaps xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[5]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 000A6F11 shufps xmm1, xmm5, 0x44
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[2]; }  // 000A6F15 shufps xmm4, xmm1, 0x88
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000A6F19 movaps [esp+0x10], xmm4
    c.ecx = R32(c.esp + 0x10u);  // 000A6F1E mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 000A6F22 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 000A6F26 mov eax, [esp+0x18]
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[3]; }  // 000A6F2A shufps xmm0, xmm1, 0xDD
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A6F2E movaps [esp+0x50], xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 000A6F33 shufps xmm3, xmm5, 0xEE
    c.xmm[0] = c.xmm[2];  // 000A6F37 movaps xmm0, xmm2
    W32(c.esp + 0xA0u, c.ecx);  // 000A6F3A mov [esp+0xA0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000A6F41 mov ecx, [esp+0x1C]
    W32(c.esp + 0xA4u, c.edx);  // 000A6F45 mov [esp+0xA4], edx
    c.edx = R32(c.esp + 0x50u);  // 000A6F4C mov edx, [esp+0x50]
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000A6F50 shufps xmm0, xmm3, 0x88
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[3]; }  // 000A6F54 shufps xmm2, xmm3, 0xDD
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A6F58 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A6F5D movaps [esp+0x20], xmm2
    W32(c.esp + 0xA8u, c.eax);  // 000A6F62 mov [esp+0xA8], eax
    W32(c.esp + 0xACu, c.ecx);  // 000A6F69 mov [esp+0xAC], ecx
    W32(c.esp + 0xB0u, c.edx);  // 000A6F70 mov [esp+0xB0], edx
    c.ecx = R32(c.esp + 0x58u);  // 000A6F77 mov ecx, [esp+0x58]
    c.eax = R32(c.esp + 0x54u);  // 000A6F7B mov eax, [esp+0x54]
    c.edx = R32(c.esp + 0x5Cu);  // 000A6F7F mov edx, [esp+0x5C]
    W32(c.esp + 0xB8u, c.ecx);  // 000A6F83 mov [esp+0xB8], ecx
    c.ecx = R32(c.esp + 0x44u);  // 000A6F8A mov ecx, [esp+0x44]
    W32(c.esp + 0xB4u, c.eax);  // 000A6F8E mov [esp+0xB4], eax
    c.eax = R32(c.esp + 0x40u);  // 000A6F95 mov eax, [esp+0x40]
    W32(c.esp + 0xBCu, c.edx);  // 000A6F99 mov [esp+0xBC], edx
    c.edx = R32(c.esp + 0x48u);  // 000A6FA0 mov edx, [esp+0x48]
    W32(c.esp + 0xC4u, c.ecx);  // 000A6FA4 mov [esp+0xC4], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000A6FAB mov ecx, [esp+0x20]
    W32(c.esp + 0xC0u, c.eax);  // 000A6FAF mov [esp+0xC0], eax
    c.eax = R32(c.esp + 0x4Cu);  // 000A6FB6 mov eax, [esp+0x4C]
    W32(c.esp + 0xC8u, c.edx);  // 000A6FBA mov [esp+0xC8], edx
    c.edx = R32(c.esp + 0x24u);  // 000A6FC1 mov edx, [esp+0x24]
    W32(c.esp + 0xD0u, c.ecx);  // 000A6FC5 mov [esp+0xD0], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 000A6FCC mov ecx, [esp+0x2C]
    W32(c.esp + 0xCCu, c.eax);  // 000A6FD0 mov [esp+0xCC], eax
    c.eax = R32(c.esp + 0x28u);  // 000A6FD7 mov eax, [esp+0x28]
    W32(c.esp + 0xD4u, c.edx);  // 000A6FDB mov [esp+0xD4], edx
    W32(c.esp + 0xDCu, c.ecx);  // 000A6FE2 mov [esp+0xDC], ecx
    Push(c, 0x10u);  // 000A6FE9 push 0x10
    c.edx = c.esp + 0xA4u;  // 000A6FEB lea edx, [esp+0xA4]
    c.ecx = 0x6u;  // 000A6FF2 mov ecx, 0x06
    W32(c.esp + 0xDCu, c.eax);  // 000A6FF7 mov [esp+0xDC], eax
    CallAt(c, 0x003E7490, 0x000A7003);  // 000A6FFE call 0x003E7490
    Push(c, 0x909F8Cu);  // 000A7003 push 0x909F8C
    CallAt(c, 0x000760C0, 0x000A700D);  // 000A7008 call 0x000760C0
    Push(c, 0x909F94u);  // 000A700D push 0x909F94
    CallAt(c, 0x000760A0, 0x000A7017);  // 000A7012 call 0x000760A0
    c.ebx = R32(c.edi + 0x74u);  // 000A7017 mov ebx, [edi+0x74]
    c.edx = R32(c.edi + 0x78u);  // 000A701A mov edx, [edi+0x78]
    c.esp = c.esp + 0x8u;  // 000A701D add esp, 0x08
    ua = c.ebx;
    W32(c.esp + 0x88u, c.edx);  // 000A7022 mov [esp+0x88], edx
    if (ua == 0) goto loc_000A755C;  // 000A7029 jz 0x000A755C
    Push(c, c.ebx);  // 000A702F push ebx
    CallAt(c, 0x0009D200, 0x000A7035);  // 000A7030 call 0x0009D200
    c.esi = c.eax;  // 000A7035 mov esi, eax
    c.esp = c.esp + 0x4u;  // 000A7037 add esp, 0x04
    ua = c.esi;
    W32(c.esp + 0x70u, c.esi);  // 000A703C mov [esp+0x70], esi
    if (ua == 0) goto loc_000A755C;  // 000A7040 jz 0x000A755C
    c.eax = R32(c.edi + 0x80u);  // 000A7046 mov eax, [edi+0x80]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Cu)))));  // 000A704C movsx ecx, word ptr [eax+0x2C]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x28u)))));  // 000A7050 movsx edx, word ptr [eax+0x28]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 000A7054 cvtsi2ss xmm0, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Au)))));  // 000A7058 movsx ecx, word ptr [eax+0x2A]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000A705C movss [esp+0x6C], xmm0
    { uint32_t ea = (uint32_t)(0x7C9DB0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A7062 movaps xmm2, [0x007C9DB0]
    c.xmm[4] = X86Xmm{};  // 000A7069 xorps xmm4, xmm4
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000A706C cvtsi2ss xmm1, ecx
    W32(c.esp + 0x78u, c.ecx);  // 000A7070 mov [esp+0x78], ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000A7074 cvtsi2ss xmm0, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Eu)))));  // 000A7078 movsx edx, word ptr [eax+0x2E]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000A707C divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000A7080 movss xmm1, dword ptr [0x0083EB20]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000A7088 cvttss2si ecx, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000A708C divss xmm1, xmm0
    W32(c.esp + 0x80u, c.ecx);  // 000A7090 mov [esp+0x80], ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x32u)))));  // 000A7097 movsx ecx, word ptr [eax+0x32]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000A709B cvtsi2ss xmm0, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x30u)))));  // 000A709F movsx edx, word ptr [eax+0x30]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x34u)))));  // 000A70A3 movsx eax, word ptr [eax+0x34]
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 000A70A7 movss [esp+0x84], xmm1
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000A70B0 cvtsi2ss xmm1, ecx
    c.ecx = R32(0x90259Cu);  // 000A70B4 mov ecx, [0x0090259C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000A70BA divss xmm0, xmm1
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 000A70BE movss [esp+0x90], xmm0
    c.ecx = c.ecx + 0x260u;  // 000A70C7 add ecx, 0x260
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 000A70CD cvtsi2ss xmm0, edx
    c.edx = R32(c.ecx);  // 000A70D1 mov edx, [ecx]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000A70D3 cvtsi2ss xmm1, eax
    c.eax = R32(c.ecx + 0x4u);  // 000A70D7 mov eax, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000A70DA divss xmm0, xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 000A70DE movss [esp+0x98], xmm0
    { uint32_t ea = (uint32_t)(0x7C9DF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A70E7 movaps xmm0, [0x007C9DF0]
    W32(c.esp + 0x20u, c.edx);  // 000A70EE mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A70F2 mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000A70F5 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 000A70F9 mov eax, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000A70FC mov [esp+0x28], edx
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000A7100 shufps xmm2, xmm2, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A7104 mulps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A7107 movaps [esp+0x110], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 000A710F mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 000A7113 movss [esp+0x28], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A7119 movaps xmm1, [esp+0x20]
    c.xmm[0] = c.xmm[1];  // 000A711E movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A7121 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000A7124 movaps xmm3, xmm0
    c.xmm[5] = c.xmm[0];  // 000A7127 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000A712A shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000A712E shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000A7132 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A7136 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A713A movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F02Cu));  // 000A713F movss xmm0, dword ptr [0x0083F02C]
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 000A714C jbe 0x000A7158
        { uint32_t ea = (uint32_t)(0x7C9DD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A714E movaps xmm1, [0x007C9DD0]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A7155 mulps xmm1, xmm2
    }
    c.xmm[0] = c.xmm[1];  // 000A7158 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A715B mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A715E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A7161 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A7165 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A7168 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A716C addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A7170 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A7174 movaps [esp+0x30], xmm0
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 000A7179 movss xmm2, dword ptr [esp+0x30]
    fa = c.xmm[2].f[0]; fb = c.xmm[4].f[0];
    { uint32_t ea = (uint32_t)(0x7C9D20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000A7182 movaps xmm2, [0x007C9D20]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 000A7189 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A718D jnp 0x000A71D9
        { uint32_t ea = (uint32_t)(0x7C9D70u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000A718F movaps xmm5, [0x007C9D70]
        c.xmm[3] = c.xmm[2];  // 000A7196 movaps xmm3, xmm2
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 000A7199 andnps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A719C movaps [esp+0x30], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 000A71A1 rsqrtss xmm0, xmm3
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000A71A5 movss [esp+0x30], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A71AB movaps xmm0, [esp+0x30]
        c.xmm[6] = c.xmm[0];  // 000A71B0 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 000A71B3 mulss xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 000A71B7 mulss xmm6, xmm3
        { uint32_t ea = (uint32_t)(0x7C9D60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000A71BB movaps xmm3, [0x007C9D60]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 000A71C2 subss xmm3, xmm6
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 000A71C6 mulss xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 000A71CA mulss xmm3, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000A71CE movaps [esp+0x30], xmm3
        c.eax = c.esp + 0x30u;  // 000A71D3 lea eax, [esp+0x30]
        goto loc_000A71DE;  // 000A71D7 jmp 0x000A71DE
    }
    c.eax = 0x7C9DA0u;  // 000A71D9 mov eax, 0x7C9DA0
loc_000A71DE:
    c.ecx = R32(c.eax);  // 000A71DE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A71E0 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 000A71E3 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A71E7 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000A71EA mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000A71EE mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000A71F1 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000A71F5 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A71F9 movaps xmm0, [esp+0x10]
    c.xmm[3] = c.xmm[0];  // 000A71FE movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000A7201 shufps xmm3, xmm0, 0x00
    LoadSS(c, 0, R32(0x909984u));  // 000A7205 movss xmm0, dword ptr [0x00909984]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A720D mulps xmm1, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 000A7210 xorps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A7213 movaps [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 000A7218 movss xmm1, dword ptr [esp+0x24]
    c.eax = R32(c.esp + 0x20u);  // 000A721E mov eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000A7222 movaps [esp+0x30], xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 000A7227 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000A722D movss [esp+0x1C], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000A7233 movss [esp+0x10], xmm1
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 000A7239 movss [esp+0x18], xmm4
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000A723F movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A7245 movaps xmm1, [esp+0x10]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000A724A shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A724E mulps xmm1, xmm0
    Push(c, c.eax);  // 000A7251 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0xF4u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A7252 movaps [esp+0xF4], xmm1
    CallAt(c, 0x000A7570, 0x000A725F);  // 000A725A call 0x000A7570
    FstpF(c, c.esp + 0x10u);  // 000A725F fstp [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 000A7263 xorps xmm1, xmm1
    c.esp = c.esp + 0x4u;  // 000A7266 add esp, 0x04
    if (c.xmm[1].f[0] > F(c.esp + 0x24u)) {  // 000A726E jbe 0x000A7280
        LoadSS(c, 0, R32(0x83EDACu));  // 000A7270 movss xmm0, dword ptr [0x0083EDAC]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 000A7278 subss xmm0, [esp+0x0C]
        goto loc_000A7286;  // 000A727E jmp 0x000A7286
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A7280 movss xmm0, dword ptr [esp+0x0C]
loc_000A7286:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F118u);  // 000A7286 mulss xmm0, [0x0083F118]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x909984u);  // 000A728E mulss xmm0, [0x00909984]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 1, R32(0x83EB20u));  // 000A7299 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A72A1 movss [esp+0x0C], xmm0
    if (fa > fb) {  // 000A72A7 jbe 0x000A72B3
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A72A9 addss xmm0, xmm1
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A72AD movss [esp+0x0C], xmm0
    }
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 000A72B6 jb 0x000A72C2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A72B8 subss xmm0, xmm1
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000A72BC movss [esp+0x0C], xmm0
    }
    c.eax = R32(c.edi + 0x70u);  // 000A72C2 mov eax, [edi+0x70]
    LoadSS(c, 0, R32(0x83EB24u));  // 000A72C5 movss xmm0, dword ptr [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x6Cu);  // 000A72CD divss xmm0, [esp+0x6C]
    c.ecx = c.edi + 0x10u;  // 000A72D3 lea ecx, [edi+0x10]
    c.edi = c.edi + 0x60u;  // 000A72D6 add edi, 0x60
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 000A72D9 movss [esp+0x7C], xmm0
    W32(c.esp + 0x94u, c.ecx);  // 000A72DF mov [esp+0x94], ecx
    W32(c.esp + 0x8Cu, c.edi);  // 000A72E6 mov [esp+0x8C], edi
    c.esi = c.esi + 0x20u;  // 000A72ED add esi, 0x20
    W32(c.esp + 0x74u, c.ebx);  // 000A72F0 mov [esp+0x74], ebx
    goto loc_000A7300;  // 000A72F4 jmp 0x000A7300
loc_000A7300:
    c.ecx = R32(c.esp + 0x88u);  // 000A7300 mov ecx, [esp+0x88]
    c.edi = c.eax;  // 000A7307 mov edi, eax
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A7309 movups xmm0, [edi]
    c.eax = c.eax + c.ecx;  // 000A730C add eax, ecx
    c.edx = c.esp + 0xE0u;  // 000A730E lea edx, [esp+0xE0]
    W32(c.esp + 0x9Cu, c.eax);  // 000A7315 mov [esp+0x9C], eax
    c.eax = R32(c.esp + 0x94u);  // 000A731C mov eax, [esp+0x94]
    Push(c, c.edx);  // 000A7323 push edx
    Push(c, c.eax);  // 000A7324 push eax
    return Jump(c, 0x000A7325);  // 000A7324 runs on into 000A7325
loc_000A755C:
    c.edi = Pop(c);  // 000A755C pop edi
    c.esi = Pop(c);  // 000A755D pop esi
    c.ebx = Pop(c);  // 000A755E pop ebx
    c.esp = c.ebp;  // 000A755F mov esp, ebp
    c.ebp = Pop(c);  // 000A7561 pop ebp
    return Ret(c);  // 000A7562 ret
}

// Anim_FillUnsetFloats: the anim parameters passed: each float equal to the unset value [0x922EAC] replaced by its default from the table at [0x922EE0] + 0x65C on (0x4B2AC0 lookups), then passed on
void Anim_FillUnsetFloats(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 0016FA40 sub esp, 0x1C
    Push(c, c.ebx);  // 0016FA43 push ebx
    Push(c, c.ebp);  // 0016FA44 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 0016FA45 mov ebp, [esp+0x2C]
    W32(c.esp + 0x8u, c.ebp);  // 0016FA49 mov [esp+0x08], ebp
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0016FA4D movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FA5A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 0016FA5E push esi
    Push(c, c.edi);  // 0016FA5F push edi
    if (EvenParity(ua & ub)) goto loc_0016FABD;  // 0016FA60 jp 0x0016FABD
    c.ecx = R32(0x922EE0u);  // 0016FA62 mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x4Cu;  // 0016FA68 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016FA6C push eax
    c.ecx = c.ecx + 0x65Cu;  // 0016FA6D add ecx, 0x65C
    CallAt(c, 0x004B2AC0, 0x0016FA78);  // 0016FA73 call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016FA78 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 0016FA7A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0016FA7E movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FA8B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016FA8F jnp 0x0016FAAB
        c.ecx = R32(0x922EE0u);  // 0016FA91 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0016FA97 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0016FA9B push edx
        c.ecx = c.ecx + 0x65Cu;  // 0016FA9C add ecx, 0x65C
        CallAt(c, 0x004B2AC0, 0x0016FAA7);  // 0016FAA2 call 0x004B2AC0
        c.ebp = R32(c.eax);  // 0016FAA7 mov ebp, [eax]
        goto loc_0016FABD;  // 0016FAA9 jmp 0x0016FABD
    }
    LoadSS(c, 0, R32(0x83ED04u));  // 0016FAAB movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0016FAB3 movss [esp+0x34], xmm0
    c.ebp = R32(c.esp + 0x34u);  // 0016FAB9 mov ebp, [esp+0x34]
loc_0016FABD:
    c.ebx = R32(c.esp + 0x38u);  // 0016FABD mov ebx, [esp+0x38]
    W32(c.esp + 0x34u, c.ebx);  // 0016FAC1 mov [esp+0x34], ebx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FAC5 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FAD2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016FB33;  // 0016FAD6 jp 0x0016FB33
    c.ecx = R32(0x922EE0u);  // 0016FAD8 mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x4Cu;  // 0016FADE lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016FAE2 push eax
    c.ecx = c.ecx + 0x690u;  // 0016FAE3 add ecx, 0x690
    CallAt(c, 0x004B2AC0, 0x0016FAEE);  // 0016FAE9 call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016FAEE mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0016FAF0 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FAF4 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FB01 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016FB05 jnp 0x0016FB21
        c.ecx = R32(0x922EE0u);  // 0016FB07 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0016FB0D lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0016FB11 push edx
        c.ecx = c.ecx + 0x690u;  // 0016FB12 add ecx, 0x690
        CallAt(c, 0x004B2AC0, 0x0016FB1D);  // 0016FB18 call 0x004B2AC0
        c.ebx = R32(c.eax);  // 0016FB1D mov ebx, [eax]
        goto loc_0016FB33;  // 0016FB1F jmp 0x0016FB33
    }
    LoadSS(c, 0, R32(0x83F11Cu));  // 0016FB21 movss xmm0, dword ptr [0x0083F11C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0016FB29 movss [esp+0x38], xmm0
    c.ebx = R32(c.esp + 0x38u);  // 0016FB2F mov ebx, [esp+0x38]
loc_0016FB33:
    c.edi = R32(c.esp + 0x3Cu);  // 0016FB33 mov edi, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 0016FB37 mov [esp+0x34], edi
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FB3B movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FB48 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016FBA9;  // 0016FB4C jp 0x0016FBA9
    c.ecx = R32(0x922EE0u);  // 0016FB4E mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x4Cu;  // 0016FB54 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016FB58 push eax
    c.ecx = c.ecx + 0x7A0u;  // 0016FB59 add ecx, 0x7A0
    CallAt(c, 0x004B2AC0, 0x0016FB64);  // 0016FB5F call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016FB64 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0016FB66 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FB6A movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FB77 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016FB7B jnp 0x0016FB97
        c.ecx = R32(0x922EE0u);  // 0016FB7D mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0016FB83 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0016FB87 push edx
        c.ecx = c.ecx + 0x7A0u;  // 0016FB88 add ecx, 0x7A0
        CallAt(c, 0x004B2AC0, 0x0016FB93);  // 0016FB8E call 0x004B2AC0
        c.edi = R32(c.eax);  // 0016FB93 mov edi, [eax]
        goto loc_0016FBA9;  // 0016FB95 jmp 0x0016FBA9
    }
    LoadSS(c, 0, R32(0x83EBC4u));  // 0016FB97 movss xmm0, dword ptr [0x0083EBC4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0016FB9F movss [esp+0x3C], xmm0
    c.edi = R32(c.esp + 0x3Cu);  // 0016FBA5 mov edi, [esp+0x3C]
loc_0016FBA9:
    c.esi = R32(c.esp + 0x30u);  // 0016FBA9 mov esi, [esp+0x30]
    c.eax = c.esp + 0x20u;  // 0016FBAD lea eax, [esp+0x20]
    Push(c, c.esi);  // 0016FBB1 push esi
    Push(c, c.eax);  // 0016FBB2 push eax
    CallAt(c, R32(0x922B20u), 0x0016FBB9);  // 0016FBB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016FBB9 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0016FBBB mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0016FBBF mov edx, [eax+0x04]
    Push(c, c.edi);  // 0016FBC2 push edi
    Push(c, c.ebx);  // 0016FBC3 push ebx
    W32(c.esp + 0x28u, c.edx);  // 0016FBC4 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0016FBC8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 0016FBCB lea ecx, [esp+0x24]
    Push(c, c.ebp);  // 0016FBCF push ebp
    Push(c, c.ecx);  // 0016FBD0 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0016FBD1 mov [esp+0x34], eax
    CallAt(c, R32(0x922428u), 0x0016FBDB);  // 0016FBD5 call [0x00922428]
    c.edx = c.esp + 0x38u;  // 0016FBDB lea edx, [esp+0x38]
    Push(c, c.esi);  // 0016FBDF push esi
    Push(c, c.edx);  // 0016FBE0 push edx
    CallAt(c, R32(0x922B20u), 0x0016FBE7);  // 0016FBE1 call [0x00922B20]
    c.ecx = R32(c.esp + 0x6Cu);  // 0016FBE7 mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x68u);  // 0016FBEB mov edx, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 0016FBEF add esp, 0x20
    Push(c, c.ecx);  // 0016FBF2 push ecx
    c.ecx = R32(c.esp + 0x48u);  // 0016FBF3 mov ecx, [esp+0x48]
    Push(c, c.edx);  // 0016FBF7 push edx
    c.edx = R32(c.esp + 0x48u);  // 0016FBF8 mov edx, [esp+0x48]
    Push(c, c.ecx);  // 0016FBFC push ecx
    Push(c, c.edx);  // 0016FBFD push edx
    c.edx = R32(c.eax);  // 0016FBFE mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0016FC00 sub esp, 0x0C
    c.ecx = c.esp;  // 0016FC03 mov ecx, esp
    W32(c.ecx, c.edx);  // 0016FC05 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0016FC07 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0016FC0A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0016FC0D mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0016FC10 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0016FC11 mov [ecx+0x08], eax
    c.eax = c.esp;  // 0016FC14 mov eax, esp
    W32(c.eax, c.esi);  // 0016FC16 mov [eax], esi
    CallAt(c, 0x0016E760, 0x0016FC1D);  // 0016FC18 call 0x0016E760
    c.esp = c.esp + 0x20u;  // 0016FC1D add esp, 0x20
    c.edi = Pop(c);  // 0016FC20 pop edi
    c.esi = Pop(c);  // 0016FC21 pop esi
    c.ebp = Pop(c);  // 0016FC22 pop ebp
    c.ebx = Pop(c);  // 0016FC23 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0016FC24 add esp, 0x1C
    return Ret(c);  // 0016FC27 ret
}

// Subtitle_Start: starts a subtitle unless one is shown ([0x95F5DC], al 0 then): a new speaker name (eax) copied to 0x926E44 resets the line count (0x926E7C) and time (0x92708C); the line's key is made with sprintf from the sound name (stack argument, else the default) and the count, its text found (Zone_FindByHash 0x2984F0, Loc_GetString 0x29D5F0) is copied to 0x926D80, and its times read from it (strtok 0x1EEEA4, atof 0x1EF056) into 0x926E74 on
void Subtitle_Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x38u;  // 0032F650 sub esp, 0x38
    c.ecx = R32(0x95F5DCu);  // 0032F653 mov ecx, [0x0095F5DC]
    Push(c, c.ebx);  // 0032F659 push ebx
    c.ebx = 0u;  // 0032F65A xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    Push(c, c.ebp);  // 0032F65E push ebp
    c.ebp = R32(c.esp + 0x44u);  // 0032F65F mov ebp, [esp+0x44]
    W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 0032F663 mov byte ptr [esp+0x0B], bl
    if (ua != ub) {  // 0032F667 jz 0x0032F671
        c.ebp = Pop(c);  // 0032F669 pop ebp
        SetLow8(c.eax, 0u);  // 0032F66A xor al, al
        c.ebx = Pop(c);  // 0032F66C pop ebx
        c.esp = c.esp + 0x38u;  // 0032F66D add esp, 0x38
        return Ret(c);  // 0032F670 ret
    }
    if (c.eax != c.ebx) {  // 0032F673 jz 0x0032F6B7
        Push(c, 0x2Du);  // 0032F675 push 0x2D
        Push(c, c.eax);  // 0032F677 push eax
        Push(c, 0x926E44u);  // 0032F678 push 0x926E44
        CallAt(c, 0x001EED80, 0x0032F682);  // 0032F67D call 0x001EED80
        Push(c, 0x926E44u);  // 0032F682 push 0x926E44
        W8(0x926E70u, uint8_t((c.ebx & 0xFF)));  // 0032F687 mov byte ptr [0x00926E70], bl
        CallAt(c, 0x001FA3D5, 0x0032F692);  // 0032F68D call 0x001FA3D5
        Push(c, 0x2Du);  // 0032F692 push 0x2D
        Push(c, c.eax);  // 0032F694 push eax
        Push(c, 0x926E44u);  // 0032F695 push 0x926E44
        CallAt(c, 0x001EED80, 0x0032F69F);  // 0032F69A call 0x001EED80
        c.xmm[0] = X86Xmm{};  // 0032F69F xorps xmm0, xmm0
        c.esp = c.esp + 0x1Cu;  // 0032F6A2 add esp, 0x1C
        W32(0x926E7Cu, 0x1u);  // 0032F6A5 mov dword ptr [0x00926E7C], 0x01
        W32(0x92708Cu, c.xmm[0].u[0]);  // 0032F6AF movss [0x0092708C], xmm0
    }
    if (c.ebp != c.ebx) goto loc_0032F6D9;  // 0032F6B9 jnz 0x0032F6D9
    if (uint32_t(R8(0x988C58u)) != (c.ebx & 0xFF)) {  // 0032F6C1 jz 0x0032F6D4
        Push(c, 0x988C58u);  // 0032F6C3 push 0x988C58
        CallAt(c, 0x001FA3D5, 0x0032F6CD);  // 0032F6C8 call 0x001FA3D5
        c.esp = c.esp + 0x4u;  // 0032F6CD add esp, 0x04
        c.ebp = c.eax;  // 0032F6D0 mov ebp, eax
        goto loc_0032F6D9;  // 0032F6D2 jmp 0x0032F6D9
    }
    c.ebp = 0x82D7F8u;  // 0032F6D4 mov ebp, 0x82D7F8
loc_0032F6D9:
    Push(c, c.esi);  // 0032F6D9 push esi
    Push(c, c.edi);  // 0032F6DA push edi
    Push(c, 0x10u);  // 0032F6DB push 0x10
    Push(c, c.ebp);  // 0032F6DD push ebp
    Push(c, 0x926E30u);  // 0032F6DE push 0x926E30
    CallAt(c, 0x001EED80, 0x0032F6E8);  // 0032F6E3 call 0x001EED80
    c.eax = R32(0x926E7Cu);  // 0032F6E8 mov eax, [0x00926E7C]
    c.ecx = c.eax;  // 0032F6ED mov ecx, eax
    Push(c, c.ecx);  // 0032F6EF push ecx
    Push(c, 0x926E44u);  // 0032F6F0 push 0x926E44
    c.eax = c.eax + 1u;  // 0032F6F5 inc eax
    Push(c, c.ebp);  // 0032F6F6 push ebp
    W32(0x926E7Cu, c.eax);  // 0032F6F7 mov [0x00926E7C], eax
    c.eax = c.esp + 0x2Cu;  // 0032F6FC lea eax, [esp+0x2C]
    Push(c, 0x82D7D8u);  // 0032F700 push 0x82D7D8
    Push(c, c.eax);  // 0032F705 push eax
    CallAt(c, 0x001EE901, 0x0032F70B);  // 0032F706 call 0x001EE901
    c.edi = R32(0x95F5D8u);  // 0032F70B mov edi, [0x0095F5D8]
    c.esi = c.esp + 0x34u;  // 0032F711 lea esi, [esp+0x34]
    c.esp = c.esp + 0x20u;  // 0032F715 add esp, 0x20
    c.eax = c.esi;  // 0032F718 mov eax, esi
    CallAt(c, 0x00024440, 0x0032F71F);  // 0032F71A call 0x00024440
    Push(c, c.eax);  // 0032F71F push eax
    c.eax = c.edi;  // 0032F720 mov eax, edi
    CallAt(c, 0x002984F0, 0x0032F727);  // 0032F722 call 0x002984F0
    if (c.eax == c.ebx) goto loc_0032F737;  // 0032F729 jz 0x0032F737
    c.esi = R32(c.eax + 0x8u);  // 0032F72B mov esi, [eax+0x08]
    if (c.esi != c.ebx) goto loc_0032F737;  // 0032F730 jnz 0x0032F737
    c.esi = 0x8379B4u;  // 0032F732 mov esi, 0x8379B4
loc_0032F737:
    c.ecx = c.esp + 0x14u;  // 0032F737 lea ecx, [esp+0x14]
    ua = c.esi; ub = c.ecx;
    c.eax = c.esi;  // 0032F73D mov eax, esi
    if (ua != ub) {  // 0032F73F jz 0x0032F745
        if (c.esi != c.ebx) goto loc_0032F78A;  // 0032F743 jnz 0x0032F78A
    }
    if (R32(0x926E7Cu) != 0x2u) goto loc_0032F81D;  // 0032F74C jnz 0x0032F81D
    Push(c, 0x926E44u);  // 0032F752 push 0x926E44
    Push(c, c.ebp);  // 0032F757 push ebp
    c.edx = c.esp + 0x1Cu;  // 0032F758 lea edx, [esp+0x1C]
    Push(c, 0x82D7D0u);  // 0032F75C push 0x82D7D0
    Push(c, c.edx);  // 0032F761 push edx
    CallAt(c, 0x001EE901, 0x0032F767);  // 0032F762 call 0x001EE901
    c.esp = c.esp + 0x10u;  // 0032F767 add esp, 0x10
    c.esi = c.esp + 0x14u;  // 0032F76A lea esi, [esp+0x14]
    CallAt(c, 0x0029D5F0, 0x0032F773);  // 0032F76E call 0x0029D5F0
    c.ecx = c.esi;  // 0032F773 mov ecx, esi
    if (c.eax == c.ecx) goto loc_0032F81D;  // 0032F777 jz 0x0032F81D
    if (c.eax == c.ebx) goto loc_0032F81D;  // 0032F77F jz 0x0032F81D
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0032F785 mov byte ptr [esp+0x13], 0x01
loc_0032F78A:
    Push(c, 0xA3u);  // 0032F78A push 0xA3
    Push(c, c.eax);  // 0032F78F push eax
    Push(c, 0x926D80u);  // 0032F790 push 0x926D80
    CallAt(c, 0x001EED80, 0x0032F79A);  // 0032F795 call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Fu)));  // 0032F79A mov al, byte ptr [esp+0x1F]
    c.esp = c.esp + 0xCu;  // 0032F79E add esp, 0x0C
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0032F833;  // 0032F7A3 jnz 0x0032F833
    c.edx = R32(0x8D20A4u);  // 0032F7A9 mov edx, [0x008D20A4]
    Push(c, c.edx);  // 0032F7AF push edx
    Push(c, 0x926D80u);  // 0032F7B0 push 0x926D80
    CallAt(c, 0x001EEEA4, 0x0032F7BA);  // 0032F7B5 call 0x001EEEA4
    c.esp = c.esp + 0x8u;  // 0032F7BA add esp, 0x08
    if (c.eax == c.ebx) goto loc_0032F9E5;  // 0032F7BF jz 0x0032F9E5
    Push(c, c.eax);  // 0032F7C5 push eax
    CallAt(c, 0x001EF056, 0x0032F7CB);  // 0032F7C6 call 0x001EF056
    FstpF(c, 0x926E74u);  // 0032F7CB fstp [0x00926E74]
    c.eax = R32(0x8D20A4u);  // 0032F7D1 mov eax, [0x008D20A4]
    Push(c, c.eax);  // 0032F7D6 push eax
    Push(c, c.ebx);  // 0032F7D7 push ebx
    CallAt(c, 0x001EEEA4, 0x0032F7DD);  // 0032F7D8 call 0x001EEEA4
    c.esp = c.esp + 0xCu;  // 0032F7DD add esp, 0x0C
    if (c.eax == c.ebx) goto loc_0032F9E5;  // 0032F7E2 jz 0x0032F9E5
    Push(c, c.eax);  // 0032F7E8 push eax
    CallAt(c, 0x001EF056, 0x0032F7EE);  // 0032F7E9 call 0x001EF056
    FstpF(c, 0x926E24u);  // 0032F7EE fstp [0x00926E24]
    c.ecx = R32(0x8D20A4u);  // 0032F7F4 mov ecx, [0x008D20A4]
    Push(c, c.ecx);  // 0032F7FA push ecx
    Push(c, c.ebx);  // 0032F7FB push ebx
    CallAt(c, 0x001EEEA4, 0x0032F801);  // 0032F7FC call 0x001EEEA4
    c.esp = c.esp + 0xCu;  // 0032F801 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(0x95F470u, c.eax);  // 0032F806 mov [0x0095F470], eax
    if (ua == ub) goto loc_0032F9E5;  // 0032F80B jz 0x0032F9E5
    c.edx = R32(0x8D20A4u);  // 0032F811 mov edx, [0x008D20A4]
    Push(c, c.edx);  // 0032F817 push edx
    goto loc_0032F8D2;  // 0032F818 jmp 0x0032F8D2
loc_0032F81D:
    c.edi = Pop(c);  // 0032F81D pop edi
    c.esi = Pop(c);  // 0032F81E pop esi
    c.ebp = Pop(c);  // 0032F81F pop ebp
    W32(0x95F474u, c.ebx);  // 0032F820 mov [0x0095F474], ebx
    W32(0x95F470u, c.ebx);  // 0032F826 mov [0x0095F470], ebx
    SetLow8(c.eax, 0u);  // 0032F82C xor al, al
    c.ebx = Pop(c);  // 0032F82E pop ebx
    c.esp = c.esp + 0x38u;  // 0032F82F add esp, 0x38
    return Ret(c);  // 0032F832 ret
loc_0032F833:
    c.eax = R32(0x8D20A4u);  // 0032F833 mov eax, [0x008D20A4]
    Push(c, c.eax);  // 0032F838 push eax
    Push(c, 0x926D80u);  // 0032F839 push 0x926D80
    CallAt(c, 0x001EEEA4, 0x0032F843);  // 0032F83E call 0x001EEEA4
    c.esi = c.eax;  // 0032F843 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0032F845 add esp, 0x08
    if (c.esi == c.ebx) goto loc_0032F9E5;  // 0032F84A jz 0x0032F9E5
    Push(c, c.esi);  // 0032F850 push esi
    CallAt(c, 0x001EF056, 0x0032F856);  // 0032F851 call 0x001EF056
    FstpF(c, 0x926E74u);  // 0032F856 fstp [0x00926E74]
    x87_push(c, double(F(0x83EAFCu)));  // 0032F85C fld [0x0083EAFC]
    c.esp = c.esp + 0x4u;  // 0032F862 add esp, 0x04
    x87_push(c, double(F(0x926E74u)));  // 0032F865 fld [0x00926E74]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0032F86B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0032F86D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0032F86F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0032F873 jnp 0x0032F8B6
        LoadSS(c, 0, R32(0x926E74u));  // 0032F875 movss xmm0, dword ptr [0x00926E74]
        c.ecx = R32(0x8D20A4u);  // 0032F87D mov ecx, [0x008D20A4]
        Push(c, c.ecx);  // 0032F883 push ecx
        W32(0x926E24u, c.xmm[0].u[0]);  // 0032F884 movss [0x00926E24], xmm0
        c.xmm[0] = X86Xmm{};  // 0032F88C xorps xmm0, xmm0
        Push(c, c.ebx);  // 0032F88F push ebx
        W32(0x926E74u, c.xmm[0].u[0]);  // 0032F890 movss [0x00926E74], xmm0
        CallAt(c, 0x001EEEA4, 0x0032F89D);  // 0032F898 call 0x001EEEA4
        c.esp = c.esp + 0x8u;  // 0032F89D add esp, 0x08
        ua = c.eax; ub = c.ebx;
        W32(0x95F470u, c.eax);  // 0032F8A2 mov [0x0095F470], eax
        if (ua == ub) goto loc_0032F9E5;  // 0032F8A7 jz 0x0032F9E5
        c.edx = R32(0x8D20A4u);  // 0032F8AD mov edx, [0x008D20A4]
        Push(c, c.edx);  // 0032F8B3 push edx
        goto loc_0032F8D2;  // 0032F8B4 jmp 0x0032F8D2
    }
    c.eax = R32(0x8D20A4u);  // 0032F8B6 mov eax, [0x008D20A4]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0032F8BB movss xmm0, dword ptr [0x0083EC9C]
    W32(0x926E24u, c.xmm[0].u[0]);  // 0032F8C3 movss [0x00926E24], xmm0
    W32(0x95F470u, c.esi);  // 0032F8CB mov [0x0095F470], esi
    Push(c, c.eax);  // 0032F8D1 push eax
loc_0032F8D2:
    Push(c, c.ebx);  // 0032F8D2 push ebx
    CallAt(c, 0x001EEEA4, 0x0032F8D8);  // 0032F8D3 call 0x001EEEA4
    c.esp = c.esp + 0x8u;  // 0032F8D8 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(0x95F474u, c.eax);  // 0032F8DD mov [0x0095F474], eax
    if (ua == ub) {  // 0032F8E2 jnz 0x0032F8F4
        c.eax = R32(0x95F470u);  // 0032F8E4 mov eax, [0x0095F470]
        W32(0x95F474u, c.eax);  // 0032F8E9 mov [0x0095F474], eax
        W32(0x95F470u, c.ebx);  // 0032F8EE mov [0x0095F470], ebx
    }
    c.ecx = R32(0x95F8E0u);  // 0032F8F4 mov ecx, [0x0095F8E0]
    Push(c, c.eax);  // 0032F8FA push eax
    Push(c, 0x926E2Cu);  // 0032F8FB push 0x926E2C
    Push(c, 0x926E80u);  // 0032F900 push 0x926E80
    Push(c, c.ecx);  // 0032F905 push ecx
    W16(0x926E40u, uint16_t((c.ebx & 0xFFFF)));  // 0032F906 mov word ptr [0x00926E40], bx
    W16(0x926E78u, uint16_t((c.ebx & 0xFFFF)));  // 0032F90D mov word ptr [0x00926E78], bx
    CallAt(c, 0x000662C0, 0x0032F919);  // 0032F914 call 0x000662C0
    c.eax = R32(0x926E80u);  // 0032F919 mov eax, [0x00926E80]
    c.eax = c.eax >> 1u;  // 0032F91E shr eax, 0x01
    c.esp = c.esp + 0x10u;  // 0032F920 add esp, 0x10
    ua = c.eax; ub = 0x134u;
    W32(0x926E2Cu, 0x1A4u);  // 0032F928 mov dword ptr [0x00926E2C], 0x1A4
    if (int32_t(ua) > int32_t(ub)) {  // 0032F932 jle 0x0032F94E
        if (int32_t(c.eax) > int32_t(0x140u)) {  // 0032F939 jle 0x0032F940
            c.eax = 0x140u;  // 0032F93B mov eax, 0x140
        }
        c.esi = 0x1u;  // 0032F940 mov esi, 0x01
        W16(0x926E78u, uint16_t((c.esi & 0xFFFF)));  // 0032F945 mov word ptr [0x00926E78], si
        goto loc_0032F953;  // 0032F94C jmp 0x0032F953
    }
    c.esi = 0x1u;  // 0032F94E mov esi, 0x01
loc_0032F953:
    c.ecx = 0x140u;  // 0032F953 mov ecx, 0x140
    c.ecx = c.ecx - c.eax;  // 0032F958 sub ecx, eax
    W32(0x926E80u, c.ecx);  // 0032F95A mov [0x00926E80], ecx
    c.ecx = R32(0x95F470u);  // 0032F960 mov ecx, [0x0095F470]
    if (c.ecx != c.ebx) {  // 0032F968 jz 0x0032F9BB
        c.eax = R32(0x95F8E0u);  // 0032F96A mov eax, [0x0095F8E0]
        Push(c, c.ecx);  // 0032F96F push ecx
        Push(c, 0x927088u);  // 0032F970 push 0x927088
        Push(c, 0x926E28u);  // 0032F975 push 0x926E28
        Push(c, c.eax);  // 0032F97A push eax
        CallAt(c, 0x000662C0, 0x0032F980);  // 0032F97B call 0x000662C0
        c.eax = R32(0x926E28u);  // 0032F980 mov eax, [0x00926E28]
        c.eax = c.eax >> 1u;  // 0032F985 shr eax, 0x01
        c.esp = c.esp + 0x10u;  // 0032F987 add esp, 0x10
        if (int32_t(c.eax) > int32_t(0x134u)) {  // 0032F98F jle 0x0032F9A4
            if (int32_t(c.eax) > int32_t(0x140u)) {  // 0032F996 jle 0x0032F99D
                c.eax = 0x140u;  // 0032F998 mov eax, 0x140
            }
            W16(0x926E40u, uint16_t((c.esi & 0xFFFF)));  // 0032F99D mov word ptr [0x00926E40], si
        }
        c.edx = 0x140u;  // 0032F9A4 mov edx, 0x140
        c.edx = c.edx - c.eax;  // 0032F9A9 sub edx, eax
        W32(0x927088u, 0x190u);  // 0032F9AB mov dword ptr [0x00927088], 0x190
        W32(0x926E28u, c.edx);  // 0032F9B5 mov [0x00926E28], edx
    }
    if (uint32_t(R16(0x926E40u)) != (c.ebx & 0xFFFF)) goto loc_0032F9D7;  // 0032F9C2 jnz 0x0032F9D7
    if (uint32_t(R16(0x926E78u)) != (c.ebx & 0xFFFF)) goto loc_0032F9D7;  // 0032F9CB jnz 0x0032F9D7
    c.edi = Pop(c);  // 0032F9CD pop edi
    c.esi = Pop(c);  // 0032F9CE pop esi
    c.ebp = Pop(c);  // 0032F9CF pop ebp
    SetLow8(c.eax, 0x1u);  // 0032F9D0 mov al, 0x01
    c.ebx = Pop(c);  // 0032F9D2 pop ebx
    c.esp = c.esp + 0x38u;  // 0032F9D3 add esp, 0x38
    return Ret(c);  // 0032F9D6 ret
loc_0032F9D7:
    W16(0x926E78u, uint16_t((c.esi & 0xFFFF)));  // 0032F9D7 mov word ptr [0x00926E78], si
    W16(0x926E40u, uint16_t((c.esi & 0xFFFF)));  // 0032F9DE mov word ptr [0x00926E40], si
loc_0032F9E5:
    c.edi = Pop(c);  // 0032F9E5 pop edi
    c.esi = Pop(c);  // 0032F9E6 pop esi
    c.ebp = Pop(c);  // 0032F9E7 pop ebp
    SetLow8(c.eax, 0u);  // 0032F9E8 xor al, al
    c.ebx = Pop(c);  // 0032F9EA pop ebx
    c.esp = c.esp + 0x38u;  // 0032F9EB add esp, 0x38
    return Ret(c);  // 0032F9EE ret
}

// ScrNative_BoxTest_131180: script code: the byte at the first argument: 1 when the three values worked out from the object's vector fields (0x6ff72745 through 0x12A500, 0xe2e8d8a5 through 0x12BCF0) and the vectors read through [0x922B20] (a difference projected on axes) each lie between their bounds, as a box test, else 0
void ScrNative_BoxTest_131180(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00131180 sub esp, 0x30
    c.eax = R32(0x922EECu);  // 00131183 mov eax, [0x00922EEC]
    Push(c, c.ebx);  // 00131188 push ebx
    Push(c, c.ebp);  // 00131189 push ebp
    Push(c, c.esi);  // 0013118A push esi
    Push(c, c.edi);  // 0013118B push edi
    Push(c, c.eax);  // 0013118C push eax
    c.ecx = c.esp + 0x38u;  // 0013118D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00131191 push ecx
    CallAt(c, R32(0x922B20u), 0x00131198);  // 00131192 call [0x00922B20]
    c.esi = R32(c.esp + 0x50u);  // 00131198 mov esi, [esp+0x50]
    c.edi = R32(c.eax);  // 0013119C mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0013119E mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 001311A1 mov ebp, [eax+0x08]
    c.edx = c.esp + 0x30u;  // 001311A4 lea edx, [esp+0x30]
    Push(c, c.esi);  // 001311A8 push esi
    Push(c, c.edx);  // 001311A9 push edx
    CallAt(c, R32(0x922B20u), 0x001311B0);  // 001311AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 001311B0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001311B2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001311B5 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 001311B8 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001311BC movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 001311C2 mov [esp+0x24], edx
    W32(c.esp + 0x2Cu, c.edi);  // 001311C6 mov [esp+0x2C], edi
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 001311CA subss xmm0, [esp+0x2C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001311D0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001311D6 movss xmm0, dword ptr [esp+0x24]
    c.ecx = R32(c.esp + 0x38u);  // 001311DC mov ecx, [esp+0x38]
    W32(c.esp + 0x28u, c.eax);  // 001311E0 mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.ebx);  // 001311E4 mov [esp+0x30], ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001311E8 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001311EE movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001311F4 movss xmm0, dword ptr [esp+0x28]
    c.edx = R32(c.esp + 0x3Cu);  // 001311FA mov edx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 001311FE mov [esp+0x34], ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00131202 subss xmm0, [esp+0x34]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00131208 movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 0013120E mov eax, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 00131212 add esp, 0x0C
    W32(c.esp + 0x1Cu, c.eax);  // 00131215 mov [esp+0x1C], eax
    c.eax = c.esp;  // 00131219 mov eax, esp
    W32(c.esp + 0x14u, c.ecx);  // 0013121B mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0013121F mov [esp+0x18], edx
    W32(c.eax, c.esi);  // 00131223 mov [eax], esi
    CallAt(c, 0x0012A500, 0x0013122A);  // 00131225 call 0x0012A500
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0013122A movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0013122F movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 00131234 mulss xmm1, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 0013123A mulss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00131240 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00131244 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);  // 0013124A mulss xmm1, [eax]
    c.eax = c.esp;  // 0013124E mov eax, esp
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00131250 addss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00131254 movss [esp+0x4C], xmm0
    W32(c.eax, c.esi);  // 0013125A mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x00131261);  // 0013125C call 0x0012BCF0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00131261 movss xmm0, dword ptr [esp+0x50]
    LoadSS(c, 1, R32(c.eax));  // 00131267 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0013126B mulss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0013126F movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00131275 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0013127A mulss xmm1, xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0013127E movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00131284 movss xmm1, dword ptr [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00131289 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0013128D push esi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0013128E mulss xmm1, xmm0
    Push(c, c.ecx);  // 00131292 push ecx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00131293 movss [esp+0x30], xmm1
    CallAt(c, R32(0x922B20u), 0x0013129F);  // 00131299 call [0x00922B20]
    c.edx = R32(c.eax);  // 0013129F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001312A1 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 001312A4 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 001312A8 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001312AB movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x28u);  // 001312B1 addss xmm0, [esp+0x28]
    W32(c.esp + 0x38u, c.ecx);  // 001312B7 mov [esp+0x38], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001312BB movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 001312C1 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 001312C7 mov [esp+0x3C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x2Cu);  // 001312CB addss xmm0, [esp+0x2C]
    c.eax = R32(0x922EECu);  // 001312D1 mov eax, [0x00922EEC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001312D6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 001312DC movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x30u);  // 001312E2 addss xmm0, [esp+0x30]
    Push(c, c.eax);  // 001312E8 push eax
    c.ecx = c.esp + 0x38u;  // 001312E9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001312ED push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001312EE movss [esp+0x50], xmm0
    CallAt(c, R32(0x922B20u), 0x001312FA);  // 001312F4 call [0x00922B20]
    c.edx = R32(c.eax);  // 001312FA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001312FC mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 001312FF mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 00131303 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x48u);  // 00131306 mov eax, [esp+0x48]
    W32(c.esp + 0x34u, c.ecx);  // 0013130A mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0013130E mov ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.eax);  // 00131312 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00131316 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 0013131C subss xmm0, [esp+0x30]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00131322 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 00131328 mov eax, [esp+0x48]
    W32(c.esp + 0x38u, c.edx);  // 0013132C mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x50u);  // 00131330 mov edx, [esp+0x50]
    W32(c.esp + 0x40u, c.ecx);  // 00131334 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00131338 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 0013133E subss xmm0, [esp+0x34]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00131344 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0013134A mov ecx, [esp+0x4C]
    W32(c.esp + 0x44u, c.edx);  // 0013134E mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00131352 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00131358 subss xmm0, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0013135E add esp, 0x10
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00131361 movss [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 00131367 mov edx, [esp+0x40]
    W32(c.esp + 0x14u, c.eax);  // 0013136B mov [esp+0x14], eax
    c.eax = c.esp;  // 0013136F mov eax, esp
    W32(c.esp + 0x18u, c.ecx);  // 00131371 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00131375 mov [esp+0x1C], edx
    W32(c.eax, c.esi);  // 00131379 mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x00131380);  // 0013137B call 0x0012BCF0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00131380 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00131385 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 0013138A mulss xmm1, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00131390 mulss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00131396 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0013139A movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 0013139E mulss xmm1, [esp+0x14]
    c.eax = c.esp;  // 001313A4 mov eax, esp
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001313A6 addss xmm0, xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001313AA movss [esp+0x50], xmm0
    W32(c.eax, c.esi);  // 001313B0 mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x001313B7);  // 001313B2 call 0x0012BCF0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 001313B7 movss xmm0, dword ptr [esp+0x54]
    LoadSS(c, 1, R32(c.eax));  // 001313BD movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001313C1 mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 001313C5 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001313CB movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001313D0 mulss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 001313D4 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 001313DA movss xmm1, dword ptr [eax+0x08]
    c.eax = c.esp + 0x20u;  // 001313DF lea eax, [esp+0x20]
    Push(c, c.esi);  // 001313E3 push esi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001313E4 mulss xmm1, xmm0
    Push(c, c.eax);  // 001313E8 push eax
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 001313E9 movss [esp+0x3C], xmm1
    CallAt(c, R32(0x922B20u), 0x001313F5);  // 001313EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 001313F5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001313F7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001313FA mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 001313FD mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00131401 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x34u);  // 00131407 addss xmm0, [esp+0x34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0013140D movss [esp+0x28], xmm0
    W32(c.esp + 0x44u, c.edx);  // 00131413 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00131417 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x38u);  // 0013141D addss xmm0, [esp+0x38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00131423 movss [esp+0x2C], xmm0
    W32(c.esp + 0x48u, c.eax);  // 00131429 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0013142D movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x3Cu);  // 00131433 addss xmm0, [esp+0x3C]
    c.ecx = R32(0x922EECu);  // 00131439 mov ecx, [0x00922EEC]
    Push(c, c.ecx);  // 0013143F push ecx
    c.edx = c.esp + 0x44u;  // 00131440 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00131444 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00131445 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922B20u), 0x00131451);  // 0013144B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00131451 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00131453 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00131456 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00131459 mov [esp+0x3C], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0013145D mov ecx, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 00131461 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x34u);  // 00131465 mov edx, [esp+0x34]
    W32(c.esp + 0x48u, c.ecx);  // 00131469 mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0013146D movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 00131473 subss xmm0, [esp+0x3C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00131479 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0013147F mov ecx, [esp+0x30]
    W32(c.esp + 0x44u, c.eax);  // 00131483 mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x38u);  // 00131487 mov eax, [esp+0x38]
    W32(c.esp + 0x4Cu, c.edx);  // 0013148B mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0013148F movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00131495 subss xmm0, [esp+0x40]
    W32(c.esp + 0x50u, c.eax);  // 0013149B mov [esp+0x50], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0013149F movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 001314A5 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 001314AB subss xmm0, [esp+0x44]
    c.edx = R32(c.esp + 0x34u);  // 001314B1 mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001314B5 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 001314BB mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 001314BF add esp, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 001314C2 mov [esp+0x1C], eax
    c.eax = c.esp;  // 001314C6 mov eax, esp
    W32(c.esp + 0x14u, c.ecx);  // 001314C8 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 001314CC mov [esp+0x18], edx
    W32(c.eax, c.esi);  // 001314D0 mov [eax], esi
    CallAt(c, 0x0012BCF0, 0x001314D7);  // 001314D2 call 0x0012BCF0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001314D7 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 001314DC mulss xmm0, [esp+0x1C]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001314E2 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 001314E7 mulss xmm1, [esp+0x18]
    c.ecx = R32(c.esp + 0x4Cu);  // 001314ED mov ecx, [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001314F1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 001314F5 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 001314F9 mulss xmm1, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001314FF addss xmm0, xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00131503 movss [esp+0x54], xmm0
    c.xmm[0] = X86Xmm{};  // 00131509 xorps xmm0, xmm0
    W32(c.esp + 0x4Cu, c.ecx);  // 0013150C mov [esp+0x4C], ecx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00131510 movss xmm1, dword ptr [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 00131516 add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0013151C jbe 0x00131525
        c.eax = 0x1u;  // 0013151E mov eax, 0x01
        goto loc_00131527;  // 00131523 jmp 0x00131527
    }
    c.eax = 0u;  // 00131525 xor eax, eax
loc_00131527:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00131527 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013152E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00131591;  // 00131532 jnp 0x00131591
    c.edx = R32(c.esp + 0x4Cu);  // 00131534 mov edx, [esp+0x4C]
    W32(c.esp + 0x48u, c.edx);  // 00131538 mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0013153C movss xmm1, dword ptr [esp+0x48]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00131545 jbe 0x0013154E
        c.eax = 0x1u;  // 00131547 mov eax, 0x01
        goto loc_00131550;  // 0013154C jmp 0x00131550
    }
    c.eax = 0u;  // 0013154E xor eax, eax
loc_00131550:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00131550 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00131557 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00131591;  // 0013155B jnp 0x00131591
    c.eax = R32(c.esp + 0x50u);  // 0013155D mov eax, [esp+0x50]
    W32(c.esp + 0x48u, c.eax);  // 00131561 mov [esp+0x48], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x48u)) {  // 0013156A jbe 0x00131573
        c.eax = 0x1u;  // 0013156C mov eax, 0x01
        goto loc_00131575;  // 00131571 jmp 0x00131575
    }
    c.eax = 0u;  // 00131573 xor eax, eax
loc_00131575:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00131575 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013157C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00131591;  // 00131580 jnp 0x00131591
    c.eax = R32(c.esp + 0x44u);  // 00131582 mov eax, [esp+0x44]
    W8(c.eax, uint8_t(0x1u));  // 00131586 mov byte ptr [eax], 0x01
    c.edi = Pop(c);  // 00131589 pop edi
    c.esi = Pop(c);  // 0013158A pop esi
    c.ebp = Pop(c);  // 0013158B pop ebp
    c.ebx = Pop(c);  // 0013158C pop ebx
    c.esp = c.esp + 0x30u;  // 0013158D add esp, 0x30
    return Ret(c);  // 00131590 ret
loc_00131591:
    c.eax = R32(c.esp + 0x44u);  // 00131591 mov eax, [esp+0x44]
    c.edi = Pop(c);  // 00131595 pop edi
    c.esi = Pop(c);  // 00131596 pop esi
    c.ebp = Pop(c);  // 00131597 pop ebp
    W8(c.eax, uint8_t(0x0u));  // 00131598 mov byte ptr [eax], 0x00
    c.ebx = Pop(c);  // 0013159B pop ebx
    c.esp = c.esp + 0x30u;  // 0013159C add esp, 0x30
    return Ret(c);  // 0013159F ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00073ED0) { nglBeginSceneRender(ctx); }
DECOMP_FUNC(000941B0) { FxSystem_SetView(ctx); }
DECOMP_FUNC(000A6E40) { FxOp1d5_Draw(ctx); }
DECOMP_FUNC(00131180) { ScrNative_BoxTest_131180(ctx); }
DECOMP_FUNC(0016FA40) { Anim_FillUnsetFloats(ctx); }
DECOMP_FUNC(00300F20) { ScriptMover_SetupMove(ctx); }
DECOMP_FUNC(00301240) { ScriptMover_SetupMoveTo(ctx); }
DECOMP_FUNC(0032F650) { Subtitle_Start(ctx); }
