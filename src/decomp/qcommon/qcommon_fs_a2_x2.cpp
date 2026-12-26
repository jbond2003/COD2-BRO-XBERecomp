// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// RandomPointInUnitCircle (002A32E0)
// RandomPointInUnitCircle: an angle (rand() / 0x0083ebc8 * 360) and a radius (rand() / 0x0083ebc8), the point
// (cos, sin) of the angle in radians scaled by the radius into *x and *y; eax and ecx the outputs, as the game leaves
// them
void RandomPointInUnitCircle(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002A32E0 sub esp, 0x0C
    CallAt(c, 0x001EFCC0, 0x002A32E8);  // 002A32E3 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002A32E8 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 002A32EC divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002A32F4 mulss xmm0, [0x0083EBCC]
    W32(c.esp, c.xmm[0].u[0]);  // 002A32FC movss [esp], xmm0
    CallAt(c, 0x001EFCC0, 0x002A3306);  // 002A3301 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002A3306 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 002A330A divss xmm0, [0x0083EBC8]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002A3312 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esp));  // 002A3318 movss xmm0, dword ptr [esp]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 002A331D mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 002A3325 divss xmm0, [0x0083EB60]
    Push(c, c.ecx);  // 002A332D push ecx
    c.ecx = c.esp + 0x4u;  // 002A332E lea ecx, [esp+0x04]
    c.eax = c.esp + 0xCu;  // 002A3332 lea eax, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 002A3336 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002A3340);  // 002A333B call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A3340 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 002A3346 movss xmm1, dword ptr [esp+0x04]
    c.eax = R32(c.esp + 0x14u);  // 002A334C mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 002A3350 mov ecx, [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A3354 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 002A3358 movss [eax], xmm1
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A335C movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A3362 mulss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 002A3366 movss [ecx], xmm1
    c.esp = c.esp + 0x10u;  // 002A336A add esp, 0x10
    return Ret(c);  // 002A336D ret
}

// Plane_PitchAlongYaw (002A4440)
// Plane_PitchAlongYaw: the pitch (Vec3_PitchDegrees, in xmm0) of the yaw's direction (FastSinCos of the yaw in
// radians, x87; the radians and the cosine kept in the yaw's stack slot) projected onto the plane of normal n (eax):
// the direction minus n times its dot with n over n's squared length
void Plane_PitchAlongYaw(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002A4440 sub esp, 0x10
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A4443 fld [esp+0x14]
    Push(c, c.esi);  // 002A4447 push esi
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A4448 fmul [0x0083EDD8]
    c.esi = c.eax;  // 002A444E mov esi, eax
    c.ecx = c.esp + 0x18u;  // 002A4450 lea ecx, [esp+0x18]
    FstpF(c, c.esp + 0x18u);  // 002A4454 fstp [esp+0x18]
    c.eax = R32(c.esp + 0x18u);  // 002A4458 mov eax, [esp+0x18]
    Push(c, c.eax);  // 002A445C push eax
    c.eax = c.esp + 0x8u;  // 002A445D lea eax, [esp+0x08]
    CallAt(c, 0x000110F0, 0x002A4466);  // 002A4461 call 0x000110F0
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 002A4466 movss xmm2, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002A446B movss xmm0, dword ptr [esi+0x08]
    LoadSS(c, 1, R32(c.esi));  // 002A4470 movss xmm1, dword ptr [esi]
    LoadSS(c, 5, R32(c.esp + 0x8u));  // 002A4474 movss xmm5, dword ptr [esp+0x08]
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 002A447A movss xmm4, dword ptr [esp+0x1C]
    c.xmm[6] = X86Xmm{};  // 002A4480 xorps xmm6, xmm6
    c.xmm[3] = c.xmm[2];  // 002A4483 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A4486 mulss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002A448A mulss xmm1, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A448E addss xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 002A4492 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A4495 mulss xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002A4499 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A44A1 addss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002A44A5 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi));  // 002A44A9 movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002A44AD mulss xmm1, xmm4
    c.xmm[2] = c.xmm[5];  // 002A44B1 movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 002A44B4 mulss xmm2, [esi+0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A44B9 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 002A44BD movss xmm2, dword ptr [esi+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002A44C2 mulss xmm2, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A44C6 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi));  // 002A44CA movss xmm2, dword ptr [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A44CE mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A44D2 mulss xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002A44D6 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esi + 0x4u));  // 002A44D9 mulss xmm3, [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 002A44DE mulss xmm0, [esi+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002A44E3 mulss xmm2, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002A44E7 mulss xmm3, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A44EB mulss xmm0, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A44EF subss xmm4, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 002A44F3 subss xmm5, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 002A44F7 subss xmm6, xmm0
    c.esp = c.esp + 0x4u;  // 002A44FB add esp, 0x04
    c.esi = c.esp + 0x8u;  // 002A44FE lea esi, [esp+0x08]
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A4502 movss [esp+0x08], xmm4
    W32(c.esp + 0xCu, c.xmm[5].u[0]);  // 002A4508 movss [esp+0x0C], xmm5
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 002A450E movss [esp+0x10], xmm6
    CallAt(c, 0x002A11F0, 0x002A4519);  // 002A4514 call 0x002A11F0
    c.esi = Pop(c);  // 002A4519 pop esi
    c.esp = c.esp + 0x10u;  // 002A451A add esp, 0x10
    return Ret(c);  // 002A451D ret
}

// YawToAxis (002A4520)
// YawToAxis: the axis of a yaw (degrees, times 0x0083edd8 on the x87 at the game's precision and stored back over
// its argument slot): its sine and cosine (0x000110f0: the angle on the stack, results through eax and ecx, a frame
// pointer, so at the game's esp; one result into the argument slot, the other into the game's local), then out =
// (c, s, 0, 0 - s, 0 - (0 - c), 0 - 0, 0, 0, 1) in the game's order (the first row only for a non-null out). ecx the
// local, eax and edx as the call leaves them, xmm0..xmm3 as the game leaves them
void YawToAxis(X86Context& c) {
    Push(c, c.ecx);  // 002A4520 push ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A4521 fld [esp+0x08]
    c.ecx = c.esp + 0x8u;  // 002A4525 lea ecx, [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A4529 fmul [0x0083EDD8]
    FstpF(c, c.esp + 0x8u);  // 002A452F fstp [esp+0x08]
    c.eax = R32(c.esp + 0x8u);  // 002A4533 mov eax, [esp+0x08]
    Push(c, c.eax);  // 002A4537 push eax
    c.eax = c.esp + 0x4u;  // 002A4538 lea eax, [esp+0x04]
    CallAt(c, 0x000110F0, 0x002A4541);  // 002A453C call 0x000110F0
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002A4541 movss xmm2, dword ptr [esp+0x0C]
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 002A4547 movss xmm3, dword ptr [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 002A454D xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 002A4550 add esp, 0x04
    if (c.esi != 0) {  // 002A4555 jz 0x002A4565
        W32(c.esi, c.xmm[2].u[0]);  // 002A4557 movss [esi], xmm2
        W32(c.esi + 0x4u, c.xmm[3].u[0]);  // 002A455B movss [esi+0x04], xmm3
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002A4560 movss [esi+0x08], xmm0
    }
    c.xmm[1] = c.xmm[0];  // 002A4565 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002A4568 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB20u));  // 002A456C movss xmm2, dword ptr [0x0083EB20]
    W32(c.esi + 0x20u, c.xmm[2].u[0]);  // 002A4574 movss [esi+0x20], xmm2
    c.xmm[2] = c.xmm[0];  // 002A4579 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002A457C subss xmm2, xmm3
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 002A4580 movss [esi+0x0C], xmm2
    c.xmm[2] = c.xmm[0];  // 002A4585 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002A4588 subss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002A458C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A458F subss xmm1, xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002A4593 movss [esi+0x18], xmm0
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002A4598 movss [esi+0x1C], xmm0
    W32(c.esi + 0x10u, c.xmm[2].u[0]);  // 002A459D movss [esi+0x10], xmm2
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 002A45A2 movss [esi+0x14], xmm1
    c.ecx = Pop(c);  // 002A45A7 pop ecx
    return Ret(c);  // 002A45A8 ret
}

// Noise_Init (002A7DA0)
// Noise_Init: the noise tables, made once (0x95f560): the permutation (0x93e758) 0..255 and the gradients (0x93eff0)
// each a C library rand() % 512 - 256 times 0x83ebe4; the permutation shuffled from the top (each entry swapped with
// rand() % 256), then both tables' first 258 entries copied after their 256 (0x93eb58, 0x93f3f0). eax 0x408, ecx and
// edx the last words copied, xmm0's low lane the last gradient made (cvtsi2ss leaves the rest)
void Noise_Init(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F560u);  // 002A7DA0 mov eax, [0x0095F560]
    if (c.eax != 0) goto loc_002A7EDE;  // 002A7DA7 jnz 0x002A7EDE
    Push(c, c.esi);  // 002A7DAD push esi
    W32(0x95F560u, 0x1u);  // 002A7DAE mov dword ptr [0x0095F560], 0x01
    c.esi = 0u;  // 002A7DB8 xor esi, esi
    // 002A7DBA lea ebx, [ebx] (filler)
loc_002A7DC0:
    W32(c.esi * 4 + 0x93E758u, c.esi);  // 002A7DC0 mov [esi*4+0x93E758], esi
    CallAt(c, 0x001EFCC0, 0x002A7DCC);  // 002A7DC7 call 0x001EFCC0
    c.eax = c.eax & 0x800001FFu;  // 002A7DCC and eax, 0x800001FF
    if (int32_t(c.eax) < 0) {  // 002A7DD1 jns 0x002A7DDA
        c.eax = c.eax - 1u;  // 002A7DD3 dec eax
        c.eax = c.eax | 0xFFFFFE00u;  // 002A7DD4 or eax, 0xFFFFFE00
        c.eax = c.eax + 1u;  // 002A7DD9 inc eax
    }
    c.eax = c.eax - 0x100u;  // 002A7DDA sub eax, 0x100
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002A7DDF cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBE4u));  // 002A7DE3 mulss xmm0, [0x0083EBE4]
    W32(c.esi * 4 + 0x93EFF0u, c.xmm[0].u[0]);  // 002A7DEB movss [esi*4+0x93EFF0], xmm0
    c.esi = c.esi + 1u;  // 002A7DF4 inc esi
    if (int32_t(c.esi) < int32_t(0x100u)) goto loc_002A7DC0;  // 002A7DFB jl 0x002A7DC0
    c.esi = c.esi - 1u;  // 002A7DFD dec esi
    if (c.esi == 0) goto loc_002A7E34;  // 002A7DFE jz 0x002A7E34
    Push(c, c.edi);  // 002A7E00 push edi
loc_002A7E01:
    c.edi = R32(c.esi * 4 + 0x93E758u);  // 002A7E01 mov edi, [esi*4+0x93E758]
    CallAt(c, 0x001EFCC0, 0x002A7E0D);  // 002A7E08 call 0x001EFCC0
    c.eax = c.eax & 0x800000FFu;  // 002A7E0D and eax, 0x800000FF
    if (int32_t(c.eax) < 0) {  // 002A7E12 jns 0x002A7E1B
        c.eax = c.eax - 1u;  // 002A7E14 dec eax
        c.eax = c.eax | 0xFFFFFF00u;  // 002A7E15 or eax, 0xFFFFFF00
        c.eax = c.eax + 1u;  // 002A7E1A inc eax
    }
    c.esi = c.esi - 1u;  // 002A7E1B dec esi
    ua = c.esi;
    c.ecx = R32(c.eax * 4 + 0x93E758u);  // 002A7E1C mov ecx, [eax*4+0x93E758]
    W32(c.esi * 4 + 0x93E75Cu, c.ecx);  // 002A7E23 mov [esi*4+0x93E75C], ecx
    W32(c.eax * 4 + 0x93E758u, c.edi);  // 002A7E2A mov [eax*4+0x93E758], edi
    if (ua != 0) goto loc_002A7E01;  // 002A7E31 jnz 0x002A7E01
    c.edi = Pop(c);  // 002A7E33 pop edi
loc_002A7E34:
    c.eax = 0u;  // 002A7E34 xor eax, eax
    c.esi = Pop(c);  // 002A7E36 pop esi
    goto loc_002A7E40;  // 002A7E37 jmp 0x002A7E40
loc_002A7E40:
    c.edx = R32(c.eax + 0x93E758u);  // 002A7E40 mov edx, [eax+0x93E758]
    c.ecx = R32(c.eax + 0x93EFF0u);  // 002A7E46 mov ecx, [eax+0x93EFF0]
    W32(c.eax + 0x93EB58u, c.edx);  // 002A7E4C mov [eax+0x93EB58], edx
    c.edx = R32(c.eax + 0x93E75Cu);  // 002A7E52 mov edx, [eax+0x93E75C]
    W32(c.eax + 0x93F3F0u, c.ecx);  // 002A7E58 mov [eax+0x93F3F0], ecx
    c.ecx = R32(c.eax + 0x93EFF4u);  // 002A7E5E mov ecx, [eax+0x93EFF4]
    W32(c.eax + 0x93EB5Cu, c.edx);  // 002A7E64 mov [eax+0x93EB5C], edx
    c.edx = R32(c.eax + 0x93E760u);  // 002A7E6A mov edx, [eax+0x93E760]
    W32(c.eax + 0x93F3F4u, c.ecx);  // 002A7E70 mov [eax+0x93F3F4], ecx
    c.ecx = R32(c.eax + 0x93EFF8u);  // 002A7E76 mov ecx, [eax+0x93EFF8]
    W32(c.eax + 0x93EB60u, c.edx);  // 002A7E7C mov [eax+0x93EB60], edx
    c.edx = R32(c.eax + 0x93E764u);  // 002A7E82 mov edx, [eax+0x93E764]
    W32(c.eax + 0x93F3F8u, c.ecx);  // 002A7E88 mov [eax+0x93F3F8], ecx
    c.ecx = R32(c.eax + 0x93EFFCu);  // 002A7E8E mov ecx, [eax+0x93EFFC]
    W32(c.eax + 0x93EB64u, c.edx);  // 002A7E94 mov [eax+0x93EB64], edx
    c.edx = R32(c.eax + 0x93E768u);  // 002A7E9A mov edx, [eax+0x93E768]
    W32(c.eax + 0x93F3FCu, c.ecx);  // 002A7EA0 mov [eax+0x93F3FC], ecx
    c.ecx = R32(c.eax + 0x93F000u);  // 002A7EA6 mov ecx, [eax+0x93F000]
    W32(c.eax + 0x93EB68u, c.edx);  // 002A7EAC mov [eax+0x93EB68], edx
    c.edx = R32(c.eax + 0x93E76Cu);  // 002A7EB2 mov edx, [eax+0x93E76C]
    W32(c.eax + 0x93F400u, c.ecx);  // 002A7EB8 mov [eax+0x93F400], ecx
    c.ecx = R32(c.eax + 0x93F004u);  // 002A7EBE mov ecx, [eax+0x93F004]
    W32(c.eax + 0x93EB6Cu, c.edx);  // 002A7EC4 mov [eax+0x93EB6C], edx
    W32(c.eax + 0x93F404u, c.ecx);  // 002A7ECA mov [eax+0x93F404], ecx
    c.eax = c.eax + 0x18u;  // 002A7ED0 add eax, 0x18
    if (int32_t(c.eax) < int32_t(0x408u)) goto loc_002A7E40;  // 002A7ED8 jl 0x002A7E40
loc_002A7EDE:
    return Ret(c);  // 002A7EDE ret
}

// Loc_StripLineComment (002A8960)
// Loc_StripLineComment: a line of the localization files cut at its first comment mark (0x008333ac) outside double
// quotes (the quotes counted from the line's start through every mark passed over), then its trailing white space (the
// C library's isspace) cleared from the end of the part after the last mark passed over, as the game does it. eax,
// ecx and edx as the game leaves them
void Loc_StripLineComment(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002A8960 push esi
    Push(c, c.edi);  // 002A8961 push edi
    c.esi = c.eax;  // 002A8962 mov esi, eax
    Push(c, 0x8333ACu);  // 002A8964 push 0x8333AC
    Push(c, c.esi);  // 002A8969 push esi
    c.edi = 0u;  // 002A896A xor edi, edi
    CallAt(c, 0x001EFB10, 0x002A8971);  // 002A896C call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002A8971 add esp, 0x08
    if (c.eax == 0) goto loc_002A89E9;  // 002A8976 jz 0x002A89E9
loc_002A8978:
    c.ecx = c.eax;  // 002A8978 mov ecx, eax
    c.edx = c.edi;  // 002A897A mov edx, edi
    c.ecx = c.ecx - c.esi;  // 002A897C sub ecx, esi
    c.edi = 0u;  // 002A897E xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_002A8990;  // 002A8982 jle 0x002A8990
loc_002A8984:
    if (uint32_t(R8(c.edi + c.esi * 1)) == 0x22u) {  // 002A8988 jnz 0x002A898B
        c.edx = c.edx + 1u;  // 002A898A inc edx
    }
    c.edi = c.edi + 1u;  // 002A898B inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_002A8984;  // 002A898E jl 0x002A8984
loc_002A8990:
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 002A8993 jz 0x002A89AF
        c.esi = c.eax + 0x1u;  // 002A8995 lea esi, [eax+0x01]
        Push(c, 0x8333ACu);  // 002A8998 push 0x8333AC
        Push(c, c.esi);  // 002A899D push esi
        c.edi = c.edx;  // 002A899E mov edi, edx
        CallAt(c, 0x001EFB10, 0x002A89A5);  // 002A89A0 call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 002A89A5 add esp, 0x08
        if (c.eax != 0) goto loc_002A8978;  // 002A89AA jnz 0x002A8978
        c.edi = Pop(c);  // 002A89AC pop edi
        c.esi = Pop(c);  // 002A89AD pop esi
        return Ret(c);  // 002A89AE ret
    }
    W8(c.eax, uint8_t(0x0u));  // 002A89AF mov byte ptr [eax], 0x00
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002A89E9;  // 002A89B5 jz 0x002A89E9
    c.eax = c.esi;  // 002A89B7 mov eax, esi
    c.edx = c.eax + 0x1u;  // 002A89B9 lea edx, [eax+0x01]
    // 002A89BC lea esp, [esp] (filler)
loc_002A89C0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A89C0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A89C2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A89C0;  // 002A89C5 jnz 0x002A89C0
    c.eax = c.eax - c.edx;  // 002A89C7 sub eax, edx
    c.edi = c.eax - 0x1u;  // 002A89C9 lea edi, [eax-0x01]
    if (int32_t(c.edi) < 0) goto loc_002A89E9;  // 002A89CE jl 0x002A89E9
loc_002A89D0:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + c.esi * 1)))));  // 002A89D0 movsx eax, byte ptr [edi+esi*1]
    Push(c, c.eax);  // 002A89D4 push eax
    CallAt(c, 0x001EEFA0, 0x002A89DA);  // 002A89D5 call 0x001EEFA0
    c.esp = c.esp + 0x4u;  // 002A89DA add esp, 0x04
    if (c.eax == 0) goto loc_002A89E9;  // 002A89DF jz 0x002A89E9
    c.edi = c.edi - 1u;  // 002A89E1 dec edi
    ua = c.edi;
    W8(c.edi + c.esi * 1 + 0x1u, uint8_t(0x0u));  // 002A89E2 mov byte ptr [edi+esi*1+0x01], 0x00
    if (int32_t(ua) >= 0) goto loc_002A89D0;  // 002A89E7 jns 0x002A89D0
loc_002A89E9:
    c.edi = Pop(c);  // 002A89E9 pop edi
    c.esi = Pop(c);  // 002A89EA pop esi
    return Ret(c);  // 002A89EB ret
}

// Loc_MatchKeyword (002A89F0)
// Loc_MatchKeyword: the text at *cursor starting with keyword (strncmp, 0x001f1486, over the keyword's length): the
// cursor moved past it and the tabs and spaces after it, 1; else 0, with ecx and edx as strncmp leaves them. On a
// match ecx is the new cursor, edx keyword + 1 and al the character there before eax becomes 1. strncmp gets ecx's
// low byte 0, edx keyword + 1 and eax the text, as the game's strlen leaves them
void Loc_MatchKeyword(X86Context& c) {
    c.eax = c.edi;  // 002A89F0 mov eax, edi
    c.edx = c.eax + 0x1u;  // 002A89F2 lea edx, [eax+0x01]
loc_002A89F5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A89F5 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A89F7 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A89F5;  // 002A89FA jnz 0x002A89F5
    c.eax = c.eax - c.edx;  // 002A89FC sub eax, edx
    Push(c, c.eax);  // 002A89FE push eax
    c.eax = R32(c.esi);  // 002A89FF mov eax, [esi]
    Push(c, c.eax);  // 002A8A01 push eax
    Push(c, c.edi);  // 002A8A02 push edi
    CallAt(c, 0x001F1486, 0x002A8A08);  // 002A8A03 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002A8A08 add esp, 0x0C
    if (c.eax != 0) goto loc_002A8A36;  // 002A8A0D jnz 0x002A8A36
    c.eax = c.edi;  // 002A8A0F mov eax, edi
    c.edx = c.eax + 0x1u;  // 002A8A11 lea edx, [eax+0x01]
loc_002A8A14:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A8A14 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A8A16 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A8A14;  // 002A8A19 jnz 0x002A8A14
    c.ecx = R32(c.esi);  // 002A8A1B mov ecx, [esi]
    c.eax = c.eax - c.edx;  // 002A8A1D sub eax, edx
    c.ecx = c.ecx + c.eax;  // 002A8A1F add ecx, eax
loc_002A8A21:
    W32(c.esi, c.ecx);  // 002A8A21 mov [esi], ecx
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002A8A23 mov al, byte ptr [ecx]
    if ((c.eax & 0xFF) != 0x9u) {  // 002A8A27 jz 0x002A8A2D
        if ((c.eax & 0xFF) != 0x20u) goto loc_002A8A30;  // 002A8A2B jnz 0x002A8A30
    }
    c.ecx = c.ecx + 1u;  // 002A8A2D inc ecx
    goto loc_002A8A21;  // 002A8A2E jmp 0x002A8A21
loc_002A8A30:
    c.eax = 0x1u;  // 002A8A30 mov eax, 0x01
    return Ret(c);  // 002A8A35 ret
loc_002A8A36:
    c.eax = 0u;  // 002A8A36 xor eax, eax
    return Ret(c);  // 002A8A38 ret
}

// Loc_StripFileExtension (002A8A80)
// Loc_StripFileExtension: name copied into the static buffer 0x0098b220, its last '.' cut off when it comes after the
// last backslash and the last '/' (strrchr, 0x001efd40, each at the game's esp as its pushes leave it); returns the
// buffer, ecx and edx as the last strrchr leaves them (the first gets the copy loop's eax, ecx and edx)
void Loc_StripFileExtension(X86Context& c) {
    c.edx = 0x98B220u;  // 002A8A80 mov edx, 0x98B220
    c.edx = c.edx - c.eax;  // 002A8A85 sub edx, eax
loc_002A8A87:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A8A87 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002A8A89 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002A8A8C inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A8A87;  // 002A8A8F jnz 0x002A8A87
    Push(c, c.esi);  // 002A8A91 push esi
    Push(c, c.edi);  // 002A8A92 push edi
    Push(c, 0x2Eu);  // 002A8A93 push 0x2E
    Push(c, 0x98B220u);  // 002A8A95 push 0x98B220
    CallAt(c, 0x001EFD40, 0x002A8A9F);  // 002A8A9A call 0x001EFD40
    Push(c, 0x5Cu);  // 002A8A9F push 0x5C
    Push(c, 0x98B220u);  // 002A8AA1 push 0x98B220
    c.esi = c.eax;  // 002A8AA6 mov esi, eax
    CallAt(c, 0x001EFD40, 0x002A8AAD);  // 002A8AA8 call 0x001EFD40
    Push(c, 0x2Fu);  // 002A8AAD push 0x2F
    Push(c, 0x98B220u);  // 002A8AAF push 0x98B220
    c.edi = c.eax;  // 002A8AB4 mov edi, eax
    CallAt(c, 0x001EFD40, 0x002A8ABB);  // 002A8AB6 call 0x001EFD40
    c.esp = c.esp + 0x18u;  // 002A8ABB add esp, 0x18
    if (c.esi == 0) goto loc_002A8AD5;  // 002A8AC0 jz 0x002A8AD5
    if (c.edi != 0) {  // 002A8AC4 jz 0x002A8ACA
        if (c.esi <= c.edi) goto loc_002A8AD5;  // 002A8AC8 jbe 0x002A8AD5
    }
    if (c.eax != 0) {  // 002A8ACC jz 0x002A8AD2
        if (c.esi <= c.eax) goto loc_002A8AD5;  // 002A8AD0 jbe 0x002A8AD5
    }
    W8(c.esi, uint8_t(0x0u));  // 002A8AD2 mov byte ptr [esi], 0x00
loc_002A8AD5:
    c.edi = Pop(c);  // 002A8AD5 pop edi
    c.eax = 0x98B220u;  // 002A8AD6 mov eax, 0x98B220
    c.esi = Pop(c);  // 002A8ADB pop esi
    return Ret(c);  // 002A8ADC ret
}

// Com_DirName (002A8AE0)
// Com_DirName: a path copied into a static buffer (0x0098b2a0) and cut at its last \ or / (the later of the two, by
// the C library's strrchr), and returned; ecx and edx as the second strrchr leaves them
void Com_DirName(X86Context& c) {
    uint32_t ua = 0;
    c.edx = 0x98B2A0u;  // 002A8AE0 mov edx, 0x98B2A0
    c.edx = c.edx - c.eax;  // 002A8AE5 sub edx, eax
loc_002A8AE7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A8AE7 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002A8AE9 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002A8AEC inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A8AE7;  // 002A8AEF jnz 0x002A8AE7
    Push(c, c.esi);  // 002A8AF1 push esi
    Push(c, 0x5Cu);  // 002A8AF2 push 0x5C
    Push(c, 0x98B2A0u);  // 002A8AF4 push 0x98B2A0
    CallAt(c, 0x001EFD40, 0x002A8AFE);  // 002A8AF9 call 0x001EFD40
    Push(c, 0x2Fu);  // 002A8AFE push 0x2F
    Push(c, 0x98B2A0u);  // 002A8B00 push 0x98B2A0
    c.esi = c.eax;  // 002A8B05 mov esi, eax
    CallAt(c, 0x001EFD40, 0x002A8B0C);  // 002A8B07 call 0x001EFD40
    c.esp = c.esp + 0x10u;  // 002A8B0C add esp, 0x10
    if (c.esi > c.eax) c.eax = c.esi;  // 002A8B11 cmovnbe eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 002A8B16 pop esi
    if (ua != 0) {  // 002A8B17 jz 0x002A8B1C
        W8(c.eax, uint8_t(0x0u));  // 002A8B19 mov byte ptr [eax], 0x00
    }
    c.eax = 0x98B2A0u;  // 002A8B1C mov eax, 0x98B2A0
    return Ret(c);  // 002A8B21 ret
}

// AnglesToAxisVec4 (002DB350)
// AnglesToAxisVec4: the angles' axis (AnglesToAxis, 0x002a2af0: the angles and the forward row on the stack, the right
// and up rows in edi and esi; into the game's frame, at its esp) stored as three rows of 4 floats (the fourth left
// alone): forward, 0 - right, up. eax, ecx and edx as the call leaves them, xmm0..xmm3 as the game leaves them
void AnglesToAxisVec4(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 002DB350 sub esp, 0x24
    Push(c, c.esi);  // 002DB353 push esi
    Push(c, c.edi);  // 002DB354 push edi
    c.eax = c.esp + 0x8u;  // 002DB355 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002DB359 push eax
    Push(c, c.ecx);  // 002DB35A push ecx
    c.esi = c.esp + 0x28u;  // 002DB35B lea esi, [esp+0x28]
    c.edi = c.esp + 0x1Cu;  // 002DB35F lea edi, [esp+0x1C]
    CallAt(c, 0x002A2AF0, 0x002DB368);  // 002DB363 call 0x002A2AF0
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 002DB368 movss xmm3, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 002DB36E xorps xmm0, xmm0
    W32(c.ebx, c.xmm[3].u[0]);  // 002DB371 movss [ebx], xmm3
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 002DB375 movss xmm3, dword ptr [esp+0x14]
    W32(c.ebx + 0x4u, c.xmm[3].u[0]);  // 002DB37B movss [ebx+0x04], xmm3
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002DB380 movss xmm3, dword ptr [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 002DB386 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002DB389 subss xmm1, [esp+0x1C]
    c.xmm[2] = c.xmm[0];  // 002DB38F movaps xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 002DB392 subss xmm0, [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x20u);  // 002DB398 subss xmm2, [esp+0x20]
    W32(c.ebx + 0x8u, c.xmm[3].u[0]);  // 002DB39E movss [ebx+0x08], xmm3
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 002DB3A3 movss [ebx+0x10], xmm1
    W32(c.ebx + 0x14u, c.xmm[2].u[0]);  // 002DB3A8 movss [ebx+0x14], xmm2
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 002DB3AD movss [ebx+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002DB3B2 movss xmm0, dword ptr [esp+0x28]
    W32(c.ebx + 0x20u, c.xmm[0].u[0]);  // 002DB3B8 movss [ebx+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002DB3BD movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 002DB3C3 add esp, 0x08
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);  // 002DB3C6 movss [ebx+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002DB3CB movss xmm0, dword ptr [esp+0x28]
    c.edi = Pop(c);  // 002DB3D1 pop edi
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);  // 002DB3D2 movss [ebx+0x28], xmm0
    c.esi = Pop(c);  // 002DB3D7 pop esi
    c.esp = c.esp + 0x24u;  // 002DB3D8 add esp, 0x24
    return Ret(c);  // 002DB3DB ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002A32E0) { decomp::exact::RandomPointInUnitCircle(ctx); }
DECOMP_FUNC(002A4440) { decomp::exact::Plane_PitchAlongYaw(ctx); }
DECOMP_FUNC(002A4520) { decomp::exact::YawToAxis(ctx); }
DECOMP_FUNC(002A7DA0) { decomp::exact::Noise_Init(ctx); }
DECOMP_FUNC(002A8960) { decomp::exact::Loc_StripLineComment(ctx); }
DECOMP_FUNC(002A89F0) { decomp::exact::Loc_MatchKeyword(ctx); }
DECOMP_FUNC(002A8A80) { decomp::exact::Loc_StripFileExtension(ctx); }
DECOMP_FUNC(002A8AE0) { decomp::exact::Com_DirName(ctx); }
DECOMP_FUNC(002DB350) { decomp::exact::AnglesToAxisVec4(ctx); }
