// qcommon/q_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Vec3_ClearTwo (00234D50): the vectors at ecx and eax set to zero (in: ECX, EAX)
void Vec3_ClearTwo(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00234D50 xorps xmm0, xmm0
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00234D53 movss [ecx+0x08], xmm0
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00234D58 movss [ecx+0x04], xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 00234D5D movss [ecx], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00234D61 movss [eax+0x08], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00234D66 movss [eax+0x04], xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 00234D6B movss [eax], xmm0
    return Ret(c);  // 00234D6F ret
}

// MoveTowards (002359E0): xmm0 moved from xmm1 toward it by eax over edx (rising) or ecx (falling), never past it
// (in: XMM0, XMM1, EDX, EAX, ECX)
void MoveTowards(X86Context& c) {
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002359E3 jbe 0x00235A02
        if (int32_t(c.edx) <= 0) goto loc_00235A23;  // 002359E7 jle 0x00235A23
        c.xmm[2].f[0] = float(int32_t(c.eax));  // 002359E9 cvtsi2ss xmm2, eax
        c.xmm[3].f[0] = float(int32_t(c.edx));  // 002359ED cvtsi2ss xmm3, edx
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002359F1 divss xmm2, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002359F5 addss xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 002359F9 movaps xmm1, xmm2
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00235A20;  // 002359FF jbe 0x00235A20
        return Ret(c);  // 00235A01 ret
    }
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00235A20;  // 00235A05 jbe 0x00235A20
    if (int32_t(c.ecx) <= 0) goto loc_00235A23;  // 00235A09 jle 0x00235A23
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00235A0B cvtsi2ss xmm2, eax
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 00235A0F cvtsi2ss xmm3, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 00235A13 divss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00235A17 subss xmm1, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00235A23;  // 00235A1E jnbe 0x00235A23
loc_00235A20:
    c.xmm[0] = c.xmm[1];  // 00235A20 movaps xmm0, xmm1
loc_00235A23:
    return Ret(c);  // 00235A23 ret
}

// AnglesToAxisNegRight (002549D0): AnglesToAxis of the argument into eax, then the second (right) vector negated
// (in: EAX)
void AnglesToAxisNegRight(X86Context& c) {
    Push(c, c.esi);  // 002549D0 push esi
    Push(c, c.edi);  // 002549D1 push edi
    Push(c, c.eax);  // 002549D2 push eax
    c.edi = c.eax + 0xCu;  // 002549D3 lea edi, [eax+0x0C]
    c.esi = c.eax + 0x18u;  // 002549D6 lea esi, [eax+0x18]
    c.eax = R32(c.esp + 0x10u);  // 002549D9 mov eax, [esp+0x10]
    Push(c, c.eax);  // 002549DD push eax
    CallAt(c, 0x002A2AF0, 0x002549E3);  // 002549DE call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002549E3 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002549E6 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 002549E9 subss xmm1, [edi]
    W32(c.edi, c.xmm[1].u[0]);  // 002549ED movss [edi], xmm1
    c.xmm[1] = c.xmm[0];  // 002549F1 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 002549F4 subss xmm1, [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 002549F9 subss xmm0, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 002549FE add esp, 0x08
    W32(c.edi + 0x4u, c.xmm[1].u[0]);  // 00254A01 movss [edi+0x04], xmm1
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00254A06 movss [edi+0x08], xmm0
    c.edi = Pop(c);  // 00254A0B pop edi
    c.esi = Pop(c);  // 00254A0C pop esi
    return Ret(c);  // 00254A0D ret
}

// LerpAngle (00294270): from xmm1 to xmm0 by the argument fraction, the shorter way round (in: XMM0, XMM1)
void LerpAngle(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[2] = c.xmm[0];  // 00294270 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00294273 subss xmm2, xmm1
    fa = c.xmm[2].f[0]; fb = F(0x83EB60u);
    LoadSS(c, 2, R32(0x83EBCCu));  // 0029427E movss xmm2, dword ptr [0x0083EBCC]
    if (fa > fb) {  // 00294286 jbe 0x0029428C
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00294288 subss xmm0, xmm2
    }
    LoadSS(c, 4, R32(0x83EBD0u));  // 0029428C movss xmm4, dword ptr [0x0083EBD0]
    c.xmm[3] = c.xmm[0];  // 00294294 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00294297 subss xmm3, xmm1
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) {  // 0029429E jbe 0x002942A4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002942A0 addss xmm0, xmm2
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002942A4 subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 002942A8 mulss xmm0, [esp+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002942AE addss xmm0, xmm1
    return Ret(c);  // 002942B2 ret
}

// MatrixMultiplyVec (00294500): the vector at ecx through the 3x3 matrix at eax (rows), into edx (in: EAX, ECX, EDX)
void MatrixMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00294500 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00294505 mulss xmm0, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0029450A movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029450F mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294514 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 00294518 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0029451C mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294520 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 00294524 movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00294528 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 0029452D mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 00294531 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00294536 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029453B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 0029453F movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00294544 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294549 addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 0029454D movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 00294552 movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00294557 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 0029455B movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00294560 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294565 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 00294569 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029456E mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294573 addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 00294577 movss [edx+0x08], xmm0
    return Ret(c);  // 0029457C ret
}

// MatrixTransposeMultiplyVec (00294580): the vector (argument) through the transposed 3x3 matrix at eax, into edx
// (in: EAX, EDX)
void MatrixTransposeMultiplyVec(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00294580 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00294584 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00294589 mulss xmm0, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0029458E movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00294593 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294598 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 0029459C movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002945A0 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002945A4 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 002945A8 movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002945AC movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 002945B1 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002945B5 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002945BA mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002945BF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 002945C3 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002945C8 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002945CD addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002945D1 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002945D6 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 002945DB mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002945DF movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002945E4 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002945E9 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002945ED movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002945F2 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002945F7 addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002945FB movss [edx+0x08], xmm0
    return Ret(c);  // 00294600 ret
}

// Matrix33_Inverse (00294E80): the inverse of a 3x3 matrix (eax) into ecx: the cofactors divided by the determinant
// (in: EAX, ECX)
void Matrix33_Inverse(X86Context& c) {
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 00294E80 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x20u));  // 00294E85 mulss xmm1, [eax+0x20]
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00294E8A movss xmm0, dword ptr [eax+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 00294E8F mulss xmm0, [eax+0x14]
    LoadSS(c, 3, R32(c.eax + 0x1Cu));  // 00294E94 movss xmm3, dword ptr [eax+0x1C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x8u));  // 00294E99 mulss xmm3, [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00294E9E subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00294EA2 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 00294EA7 mulss xmm0, [eax+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00294EAC subss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 00294EB0 mulss xmm0, [eax+0x0C]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 00294EB5 movss xmm3, dword ptr [eax+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x10u));  // 00294EBA mulss xmm3, [eax+0x10]
    c.xmm[2] = c.xmm[1];  // 00294EBF movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax));  // 00294EC2 mulss xmm2, [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00294EC6 subss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00294ECA movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 00294ECF mulss xmm0, [eax+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00294ED4 subss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x18u));  // 00294ED8 mulss xmm0, [eax+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294EDD addss xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00294EE1 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00294EE9 divss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00294EED mulss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 00294EF1 movss [ecx], xmm1
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00294EF5 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x20u));  // 00294EFA mulss xmm2, [eax+0x20]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 00294EFF movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00294F04 mulss xmm1, [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00294F09 subss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 00294F0D xorps xmm1, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294F10 mulss xmm2, xmm0
    c.xmm[3] = c.xmm[1];  // 00294F14 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00294F17 subss xmm3, xmm2
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);  // 00294F1B movss [ecx+0x04], xmm3
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00294F20 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 00294F25 mulss xmm2, [eax+0x14]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 00294F2A movss xmm3, dword ptr [eax+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x10u));  // 00294F2F mulss xmm3, [eax+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00294F34 subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294F38 mulss xmm2, xmm0
    W32(c.ecx + 0x8u, c.xmm[2].u[0]);  // 00294F3C movss [ecx+0x08], xmm2
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 00294F41 movss xmm2, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x20u));  // 00294F46 mulss xmm2, [eax+0x20]
    LoadSS(c, 3, R32(c.eax + 0x18u));  // 00294F4B movss xmm3, dword ptr [eax+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x14u));  // 00294F50 mulss xmm3, [eax+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00294F55 subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294F59 mulss xmm2, xmm0
    c.xmm[3] = c.xmm[1];  // 00294F5D movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00294F60 subss xmm3, xmm2
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);  // 00294F64 movss [ecx+0x0C], xmm3
    LoadSS(c, 2, R32(c.eax));  // 00294F69 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x20u));  // 00294F6D mulss xmm2, [eax+0x20]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 00294F72 movss xmm3, dword ptr [eax+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x18u));  // 00294F77 mulss xmm3, [eax+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00294F7C subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294F80 mulss xmm2, xmm0
    W32(c.ecx + 0x10u, c.xmm[2].u[0]);  // 00294F84 movss [ecx+0x10], xmm2
    LoadSS(c, 2, R32(c.eax));  // 00294F89 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 00294F8D mulss xmm2, [eax+0x14]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 00294F92 movss xmm3, dword ptr [eax+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0xCu));  // 00294F97 mulss xmm3, [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00294F9C subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294FA0 mulss xmm2, xmm0
    c.xmm[3] = c.xmm[1];  // 00294FA4 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00294FA7 subss xmm3, xmm2
    W32(c.ecx + 0x14u, c.xmm[3].u[0]);  // 00294FAB movss [ecx+0x14], xmm3
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 00294FB0 movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0xCu));  // 00294FB5 mulss xmm2, [eax+0x0C]
    LoadSS(c, 3, R32(c.eax + 0x18u));  // 00294FBA movss xmm3, dword ptr [eax+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x10u));  // 00294FBF mulss xmm3, [eax+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00294FC4 subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294FC8 mulss xmm2, xmm0
    W32(c.ecx + 0x18u, c.xmm[2].u[0]);  // 00294FCC movss [ecx+0x18], xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 00294FD1 movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax));  // 00294FD6 mulss xmm2, [eax]
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 00294FDA movss xmm3, dword ptr [eax+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x18u));  // 00294FDF mulss xmm3, [eax+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00294FE4 subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294FE8 mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00294FEC subss xmm1, xmm2
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 00294FF0 movss [ecx+0x1C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 00294FF5 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00294FFA mulss xmm1, [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00294FFE movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0xCu));  // 00295003 mulss xmm2, [eax+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00295008 subss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029500C mulss xmm1, xmm0
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00295010 movss [ecx+0x20], xmm1
    return Ret(c);  // 00295015 ret
}

// MatrixMultiply (002956B0): two 3x3 matrices multiplied (in: EAX, EDX)
void MatrixMultiply(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002956B0 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.ecx));  // 002956B4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 002956B8 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002956BC movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 002956C1 mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002956C6 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002956CA movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002956CF mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002956D4 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 002956D8 movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002956DC movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002956E1 mulss xmm0, [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 002956E6 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002956EB mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002956F0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002956F4 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 002956F9 mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002956FD addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00295701 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00295706 movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 0029570B mulss xmm0, [eax+0x14]
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 00295710 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00295715 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029571A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0029571E movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 00295723 mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295727 addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 0029572B movss [edx+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 00295730 movss xmm0, dword ptr [ecx+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 00295735 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 0029573A movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0029573F mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295743 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 00295747 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 0029574C mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295751 addss xmm0, xmm1
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 00295755 movss [edx+0x0C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 0029575A movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 0029575F mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 00295764 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295769 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029576E addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00295772 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295777 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029577C addss xmm0, xmm1
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 00295780 movss [edx+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00295785 movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 0029578A mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 0029578F movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 00295794 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295799 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 0029579D movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002957A2 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002957A7 addss xmm0, xmm1
    W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002957AB movss [edx+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002957B0 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 002957B5 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002957B9 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x20u));  // 002957BE mulss xmm1, [ecx+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002957C3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 002957C7 movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 002957CC mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002957D1 addss xmm0, xmm1
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002957D5 movss [edx+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002957DA movss xmm0, dword ptr [eax+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x20u));  // 002957DF mulss xmm0, [ecx+0x20]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002957E4 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x1Cu));  // 002957E9 mulss xmm1, [ecx+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002957EE addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002957F2 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x18u));  // 002957F7 mulss xmm1, [ecx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002957FC addss xmm0, xmm1
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);  // 00295800 movss [edx+0x1C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 00295805 movss xmm0, dword ptr [eax+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x20u));  // 0029580A mulss xmm0, [ecx+0x20]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 0029580F movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x1Cu));  // 00295814 mulss xmm1, [ecx+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295819 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0029581D movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x18u));  // 00295822 mulss xmm1, [ecx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295827 addss xmm0, xmm1
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 0029582B movss [edx+0x20], xmm0
    return Ret(c);  // 00295830 ret
}

// MatrixMultiplyVec2 (00295840): the vector at ecx through the 3x3 matrix at eax (rows), into edx (a second copy)
// (in: EAX, ECX, EDX)
void MatrixMultiplyVec2(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00295840 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00295845 mulss xmm0, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0029584A movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029584F mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295854 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 00295858 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0029585C mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295860 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 00295864 movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00295868 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 0029586D mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 00295871 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00295876 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029587B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 0029587F movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00295884 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295889 addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 0029588D movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 00295892 movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00295897 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 0029589B movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002958A0 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002958A5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002958A9 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002958AE mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002958B3 addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002958B7 movss [edx+0x08], xmm0
    return Ret(c);  // 002958BC ret
}

// VectorInverse (002958C0): the vector at eax negated (in: EAX)
void VectorInverse(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002958C0 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002958C3 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);  // 002958C6 subss xmm1, [eax]
    W32(c.eax, c.xmm[1].u[0]);  // 002958CA movss [eax], xmm1
    c.xmm[1] = c.xmm[0];  // 002958CE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 002958D1 subss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);  // 002958D6 subss xmm0, [eax+0x08]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002958DB movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002958E0 movss [eax+0x08], xmm0
    return Ret(c);  // 002958E5 ret
}

// Vec2_Perpendicular (002958F0): (y, -x, 0) of the vector at ecx into eax (in: ECX, EAX)
void Vec2_Perpendicular(X86Context& c) {
    c.edx = R32(c.ecx + 0x4u);  // 002958F0 mov edx, [ecx+0x04]
    c.xmm[0] = X86Xmm{};  // 002958F3 xorps xmm0, xmm0
    W32(c.eax, c.edx);  // 002958F6 mov [eax], edx
    c.xmm[1] = c.xmm[0];  // 002958F8 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 002958FB subss xmm1, [ecx]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002958FF movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00295904 movss [eax+0x08], xmm0
    return Ret(c);  // 00295909 ret
}

// CrossProduct (00295910): the cross product of eax and the argument into edx (in: EAX, EDX)
void CrossProduct(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00295910 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00295914 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00295919 mulss xmm0, [ecx+0x04]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0029591E movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295923 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00295928 subss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 0029592C movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00295930 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 00295935 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.ecx));  // 00295939 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 0029593D mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00295942 subss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00295946 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0029594B movss xmm0, dword ptr [ecx]
    LoadSS(c, 1, R32(c.eax));  // 0029594F movss xmm1, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00295953 mulss xmm0, [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00295958 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029595D subss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 00295961 movss [edx+0x08], xmm0
    return Ret(c);  // 00295966 ret
}

// VectorMA (00295A20): edx plus ecx times xmm0 into eax (in: ECX, XMM0, EDX, EAX)
void VectorMA(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));  // 00295A20 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00295A24 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx));  // 00295A28 addss xmm1, [edx]
    W32(c.eax, c.xmm[1].u[0]);  // 00295A2C movss [eax], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295A30 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00295A35 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 00295A39 addss xmm1, [edx+0x04]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 00295A3E movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00295A43 movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00295A48 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x8u));  // 00295A4C addss xmm1, [edx+0x08]
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 00295A51 movss [eax+0x08], xmm1
    return Ret(c);  // 00295A56 ret
}

// VectorScale (00295A60): ecx times xmm0 into eax (in: ECX, XMM0, EAX)
void VectorScale(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));  // 00295A60 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00295A64 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 00295A68 movss [eax], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295A6C movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00295A71 mulss xmm1, xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 00295A75 movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00295A7A movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00295A7F mulss xmm1, xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 00295A83 movss [eax+0x08], xmm1
    return Ret(c);  // 00295A88 ret
}

// VectorCopy (00295A90): the vector at ecx copied to eax (in: ECX, EAX)
void VectorCopy(X86Context& c) {
    c.edx = R32(c.ecx);  // 00295A90 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00295A92 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00295A94 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00295A97 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00295A9A mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00295A9D mov [eax+0x08], ecx
    return Ret(c);  // 00295AA0 ret
}

// VectorAdd (00295AB0): edx plus ecx into eax (in: EDX, ECX, EAX)
void VectorAdd(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));  // 00295AB0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx));  // 00295AB4 addss xmm0, [ecx]
    W32(c.eax, c.xmm[0].u[0]);  // 00295AB8 movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 00295ABC movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00295AC1 addss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00295AC6 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 00295ACB movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x8u));  // 00295AD0 addss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00295AD5 movss [eax+0x08], xmm0
    return Ret(c);  // 00295ADA ret
}

// VectorSubtract (00295AE0): edx less ecx into eax (in: EDX, ECX, EAX)
void VectorSubtract(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));  // 00295AE0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 00295AE4 subss xmm0, [ecx]
    W32(c.eax, c.xmm[0].u[0]);  // 00295AE8 movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 00295AEC movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 00295AF1 subss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00295AF6 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 00295AFB movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 00295B00 subss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00295B05 movss [eax+0x08], xmm0
    return Ret(c);  // 00295B0A ret
}

// DotProduct (00295B10): the dot product of eax and ecx in xmm0 (in: ECX, EAX)
void DotProduct(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00295B10 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00295B15 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295B1A movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295B1F mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295B24 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 00295B28 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00295B2C mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295B30 addss xmm0, xmm1
    return Ret(c);  // 00295B34 ret
}

// ClampChar (00295BD0): eax clamped to -128..127 in al (in: EAX)
void ClampChar(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {  // 00295BD3 jnl 0x00295BD8
        SetLow8(c.eax, 0x80u);  // 00295BD5 mov al, 0x80
        return Ret(c);  // 00295BD7 ret
    }
    if (int32_t(c.eax) > int32_t(0x7Fu)) {  // 00295BDB jle 0x00295BDF
        SetLow8(c.eax, 0x7Fu);  // 00295BDD mov al, 0x7F
    }
    return Ret(c);  // 00295BDF ret
}

// AngleVectors2D (002A2940): the sine and cosine of the angle argument (scaled by 0x83EDD8, FastSinCos) stored as
// forward (esi) and right (edi) vectors in the plane when each is set (in: ESI, EDI)
void AngleVectors2D(X86Context& c) {
    Push(c, c.ecx);  // 002A2940 push ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A2941 fld [esp+0x08]
    c.ecx = c.esp + 0x8u;  // 002A2945 lea ecx, [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2949 fmul [0x0083EDD8]
    FstpF(c, c.esp + 0x8u);  // 002A294F fstp [esp+0x08]
    c.eax = R32(c.esp + 0x8u);  // 002A2953 mov eax, [esp+0x08]
    Push(c, c.eax);  // 002A2957 push eax
    c.eax = c.esp + 0x4u;  // 002A2958 lea eax, [esp+0x04]
    CallAt(c, 0x000110F0, 0x002A2961);  // 002A295C call 0x000110F0
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A2961 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 002A2967 movss xmm2, dword ptr [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 002A296D xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 002A2970 add esp, 0x04
    if (c.esi != 0) {  // 002A2975 jz 0x002A2985
        W32(c.esi, c.xmm[1].u[0]);  // 002A2977 movss [esi], xmm1
        W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 002A297B movss [esi+0x04], xmm2
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002A2980 movss [esi+0x08], xmm0
    }
    if (c.edi != 0) {  // 002A2987 jz 0x002A299E
        W32(c.edi, c.xmm[2].u[0]);  // 002A2989 movss [edi], xmm2
        c.xmm[2] = c.xmm[0];  // 002A298D movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002A2990 subss xmm2, xmm1
        W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 002A2994 movss [edi+0x04], xmm2
        W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002A2999 movss [edi+0x08], xmm0
    }
    c.ecx = Pop(c);  // 002A299E pop ecx
    return Ret(c);  // 002A299F ret
}

// AngleVectors (002A29A0): Q3's AngleVectors: the forward (ebx), right and up vectors of the angles (degrees)
// through FastSinCos, each out pointer optional (in: EBX, EDI, ESI)
void AngleVectors(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 002A29A0 sub esp, 0x14
    Push(c, c.ebp);  // 002A29A3 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 002A29A4 mov ebp, [esp+0x1C]
    x87_push(c, double(F(c.ebp + 0x4u)));  // 002A29A8 fld [ebp+0x04]
    c.ecx = c.esp + 0xCu;  // 002A29AB lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A29AF fmul [0x0083EDD8]
    FstpF(c, c.esp + 0x1Cu);  // 002A29B5 fstp [esp+0x1C]
    c.eax = R32(c.esp + 0x1Cu);  // 002A29B9 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 002A29BD push eax
    c.eax = c.esp + 0xCu;  // 002A29BE lea eax, [esp+0x0C]
    CallAt(c, 0x000110F0, 0x002A29C7);  // 002A29C2 call 0x000110F0
    x87_push(c, double(F(c.ebp)));  // 002A29C7 fld [ebp]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A29CA fmul [0x0083EDD8]
    c.eax = c.esp + 0x8u;  // 002A29D0 lea eax, [esp+0x08]
    FstpF(c, c.esp + 0x20u);  // 002A29D4 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 002A29D8 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 002A29DC push ecx
    c.ecx = c.esp + 0x18u;  // 002A29DD lea ecx, [esp+0x18]
    CallAt(c, 0x000110F0, 0x002A29E6);  // 002A29E1 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002A29E6 movss xmm0, dword ptr [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 002A29EC movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 002A29EF mulss xmm0, [esp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 002A29F5 mulss xmm1, [esp+0x14]
    W32(c.ebx, c.xmm[1].u[0]);  // 002A29FB movss [ebx], xmm1
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 002A29FF movss [ebx+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 002A2A04 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 002A2A07 subss xmm0, [esp+0x0C]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 002A2A0D movss [ebx+0x08], xmm0
    x87_push(c, double(F(c.ebp + 0x8u)));  // 002A2A12 fld [ebp+0x08]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2A15 fmul [0x0083EDD8]
    c.ecx = c.esp + 0x1Cu;  // 002A2A1B lea ecx, [esp+0x1C]
    c.eax = c.esp + 0x24u;  // 002A2A1F lea eax, [esp+0x24]
    FstpF(c, c.esp + 0x24u);  // 002A2A23 fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 002A2A27 mov edx, [esp+0x24]
    Push(c, c.edx);  // 002A2A2B push edx
    CallAt(c, 0x000110F0, 0x002A2A31);  // 002A2A2C call 0x000110F0
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002A2A31 movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002A2A37 movss xmm6, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 002A2A3D movss xmm2, dword ptr [esp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002A2A43 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002A2A49 movss xmm3, dword ptr [esp+0x18]
    c.xmm[0] = c.xmm[1];  // 002A2A4F movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2A52 mulss xmm0, xmm6
    c.xmm[7] = c.xmm[0];  // 002A2A56 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002A2A59 mulss xmm7, xmm3
    c.xmm[5] = c.xmm[2];  // 002A2A5D movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002A2A60 mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 002A2A64 subss xmm5, xmm7
    LoadSS(c, 7, R32(0x83EB34u));  // 002A2A68 movss xmm7, dword ptr [0x0083EB34]
    W32(c.edi, c.xmm[5].u[0]);  // 002A2A70 movss [edi], xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A2A74 mulss xmm0, xmm4
    c.xmm[5] = c.xmm[2];  // 002A2A78 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002A2A7B mulss xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 002A2A7F mulss xmm5, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 002A2A83 subss xmm5, xmm0
    W32(c.edi + 0x4u, c.xmm[5].u[0]);  // 002A2A87 movss [edi+0x04], xmm5
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 002A2A8C movss xmm5, dword ptr [esp+0x1C]
    c.xmm[0] = c.xmm[1];  // 002A2A92 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002A2A95 mulss xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002A2A99 mulss xmm0, xmm7
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002A2A9D movss [edi+0x08], xmm0
    c.xmm[0] = c.xmm[2];  // 002A2AA2 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2AA5 mulss xmm0, xmm6
    c.xmm[6] = c.xmm[0];  // 002A2AA9 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[1];  // 002A2AAC movaps xmm7, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 002A2AAF mulss xmm6, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 002A2AB3 mulss xmm7, xmm4
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002A2AB7 addss xmm6, xmm7
    W32(c.esi, c.xmm[6].u[0]);  // 002A2ABB movss [esi], xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A2ABF mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2AC3 mulss xmm1, xmm3
    c.esp = c.esp + 0xCu;  // 002A2AC7 add esp, 0x0C
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A2ACA subss xmm0, xmm1
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002A2ACE movss [esi+0x04], xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002A2AD3 mulss xmm2, xmm5
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 002A2AD7 movss [esi+0x08], xmm2
    c.ebp = Pop(c);  // 002A2ADC pop ebp
    c.esp = c.esp + 0x14u;  // 002A2ADD add esp, 0x14
    return Ret(c);  // 002A2AE0 ret
}

// AnglesToAxisArgs (002A4600): AnglesToAxis of ecx into eax
void AnglesToAxisArgs(X86Context& c) {
    Push(c, c.eax);  // 002A4600 push eax
    Push(c, c.ecx);  // 002A4601 push ecx
    CallAt(c, 0x002A2AF0, 0x002A4607);  // 002A4602 call 0x002A2AF0
    c.esp = c.esp + 0x8u;  // 002A4607 add esp, 0x08
    return Ret(c);  // 002A460A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00234D50) { decomp::exact::Vec3_ClearTwo(ctx); }
DECOMP_FUNC(002359E0) { decomp::exact::MoveTowards(ctx); }
DECOMP_FUNC(002549D0) { decomp::exact::AnglesToAxisNegRight(ctx); }
DECOMP_FUNC(00294270) { decomp::exact::LerpAngle(ctx); }
DECOMP_FUNC(00294500) { decomp::exact::MatrixMultiplyVec(ctx); }
DECOMP_FUNC(00294580) { decomp::exact::MatrixTransposeMultiplyVec(ctx); }
DECOMP_FUNC(00294E80) { decomp::exact::Matrix33_Inverse(ctx); }
DECOMP_FUNC(002956B0) { decomp::exact::MatrixMultiply(ctx); }
DECOMP_FUNC(00295840) { decomp::exact::MatrixMultiplyVec2(ctx); }
DECOMP_FUNC(002958C0) { decomp::exact::VectorInverse(ctx); }
DECOMP_FUNC(002958F0) { decomp::exact::Vec2_Perpendicular(ctx); }
DECOMP_FUNC(00295910) { decomp::exact::CrossProduct(ctx); }
DECOMP_FUNC(00295A20) { decomp::exact::VectorMA(ctx); }
DECOMP_FUNC(00295A60) { decomp::exact::VectorScale(ctx); }
DECOMP_FUNC(00295A90) { decomp::exact::VectorCopy(ctx); }
DECOMP_FUNC(00295AB0) { decomp::exact::VectorAdd(ctx); }
DECOMP_FUNC(00295AE0) { decomp::exact::VectorSubtract(ctx); }
DECOMP_FUNC(00295B10) { decomp::exact::DotProduct(ctx); }
DECOMP_FUNC(00295BD0) { decomp::exact::ClampChar(ctx); }
DECOMP_FUNC(002A2940) { decomp::exact::AngleVectors2D(ctx); }
DECOMP_FUNC(002A29A0) { decomp::exact::AngleVectors(ctx); }
DECOMP_FUNC(002A4600) { decomp::exact::AnglesToAxisArgs(ctx); }
