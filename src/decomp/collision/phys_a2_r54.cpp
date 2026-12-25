// collision / phys, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// Phys_CapsuleCapsuleClosest (00227290): (two line pieces) the points of both nearest to each other, by their two parameters held within the pieces; and whether they are nearer than the two radii together
void Phys_CapsuleCapsuleClosest(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00227290 push ebp
    c.ebp = c.esp;  // 00227291 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00227293 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB8u;  // 00227296 sub esp, 0xB8
    c.eax = R32(c.ebp + 0x8u);  // 0022729C mov eax, [ebp+0x08]
    c.edx = R32(c.ebp + 0xCu);  // 0022729F mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002272A2 movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002272A5 movaps xmm1, [edx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002272A8 subps xmm1, xmm0
    Push(c, c.ebx);  // 002272AB push ebx
    Push(c, c.edi);  // 002272AC push edi
    c.edi = c.ecx;  // 002272AD mov edi, ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002272AF mov ecx, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002272B2 movaps xmm3, [ecx]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002272B5 movaps xmm4, [edi]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002272B8 subps xmm0, xmm3
    c.xmm[2] = c.xmm[3];  // 002272BB movaps xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 002272BE movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002272C1 subps xmm2, xmm4
    c.xmm[0] = c.xmm[1];  // 002272C4 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002272C7 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002272CA movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002272CD shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 002272D1 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 002272D4 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002272D8 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002272DC addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002272E0 movaps [esp+0x70], xmm0
    c.xmm[0] = c.xmm[1];  // 002272E5 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002272E8 mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002272EB movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002272EE shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 002272F2 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 002272F5 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002272F9 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002272FD addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227301 movaps [esp+0x60], xmm0
    c.ebx = R32(c.ebp + 0x1Cu);  // 00227306 mov ebx, [ebp+0x1C]
    c.xmm[0] = c.xmm[2];  // 00227309 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022730C mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 0022730F movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227312 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 00227316 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00227319 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 0022731D addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00227321 addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227325 movaps [esp+0x40], xmm0
    x87_push(c, double(F(c.esp + 0x40u)));  // 0022732A fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0022732E fmul [esp+0x70]
    c.xmm[0] = c.xmm[1];  // 00227332 movaps xmm0, xmm1
    x87_push(c, double(F(c.esp + 0x60u)));  // 00227335 fld [esp+0x60]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227339 mulps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0022733C fmul [esp+0x60]
    c.xmm[4] = c.xmm[0];  // 00227340 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227343 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 00227347 movaps xmm5, xmm0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d - s)); x87_pop(c); }  // 0022734A fsubp st1, st0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0022734C shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 00227350 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00227354 addss xmm0, xmm4
    FstpF(c, c.esp + 0xCu);  // 00227358 fstp [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022735C movaps [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 00227361 fld [esp+0x0C]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 00227365 movss xmm6, dword ptr [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0022736B fabs
    c.xmm[0] = c.xmm[2];  // 0022736D movaps xmm0, xmm2
    x87_push(c, double(F(0x83EFFCu)));  // 00227370 fld [0x0083EFFC]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227376 mulps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 00227379 movaps xmm3, xmm0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0022737C fxch st1
    c.xmm[4] = c.xmm[0];  // 0022737E movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00227381 shufps xmm4, xmm0, 0x55
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00227385 shufps xmm3, xmm0, 0xAA
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00227389 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0022738D addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227391 movaps [esp+0x30], xmm0
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 00227396 movss xmm4, dword ptr [esp+0x30]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0022739C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0022739E fstp st0
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002273A0 movaps [esp+0x90], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002273A8 movaps [esp+0xA0], xmm2
    if (da > db) {  // 002273B0 jbe 0x002274CF
        LoadSS(c, 5, R32(c.esp + 0x60u));  // 002273B6 movss xmm5, dword ptr [esp+0x60]
        LoadSS(c, 7, R32(c.esp + 0x40u));  // 002273BC movss xmm7, dword ptr [esp+0x40]
        LoadSS(c, 0, R32(0x83EB20u));  // 002273C2 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002273CA divss xmm0, [esp+0x0C]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 002273D0 mulss xmm7, xmm6
        c.xmm[3] = c.xmm[5];  // 002273D4 movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 002273D7 mulss xmm3, xmm4
        c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[3].f[0];  // 002273DB subss xmm7, xmm3
        c.xmm[3] = X86Xmm{};  // 002273DF xorps xmm3, xmm3
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 002273E2 mulss xmm7, xmm0
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002273E6 movss [esp+0x0C], xmm0
        c.xmm[0] = c.xmm[3];  // 002273EC movaps xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002273EF subss xmm0, xmm7
        fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
        LoadSS(c, 7, R32(0x83EB20u));  // 002273F6 movss xmm7, dword ptr [0x0083EB20]
        if (!(fa >= fb)) goto loc_002274DA;  // 002273FE jb 0x002274DA
        if (!(c.xmm[7].f[0] >= c.xmm[0].f[0])) goto loc_002274DA;  // 00227407 jb 0x002274DA
        LoadSS(c, 7, R32(c.esp + 0x70u));  // 0022740D movss xmm7, dword ptr [esp+0x70]
        c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 00227413 mulss xmm7, xmm4
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[6].f[0];  // 00227417 mulss xmm5, xmm6
        c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[5].f[0];  // 0022741B subss xmm7, xmm5
        c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esp + 0xCu);  // 0022741F mulss xmm7, [esp+0x0C]
        c.xmm[5] = c.xmm[3];  // 00227425 movaps xmm5, xmm3
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 00227428 subss xmm5, xmm7
        fa = c.xmm[5].f[0]; fb = c.xmm[3].f[0];
        LoadSS(c, 7, R32(0x83EB20u));  // 0022742F movss xmm7, dword ptr [0x0083EB20]
        if (!(fa >= fb)) goto loc_002274DA;  // 00227437 jb 0x002274DA
        if (!(c.xmm[7].f[0] >= c.xmm[5].f[0])) goto loc_002274DA;  // 00227440 jb 0x002274DA
        c.edx = R32(c.eax);  // 00227446 mov edx, [eax]
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 00227448 movss xmm0, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022744C shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227450 mulps xmm0, xmm1
        W32(c.esp + 0x10u, c.edx);  // 00227453 mov [esp+0x10], edx
        c.edx = R32(c.eax + 0x4u);  // 00227457 mov edx, [eax+0x04]
        W32(c.esp + 0x14u, c.edx);  // 0022745A mov [esp+0x14], edx
        c.edx = R32(c.eax + 0x8u);  // 0022745E mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 00227461 mov eax, [eax+0x0C]
        W32(c.esp + 0x1Cu, c.eax);  // 00227464 mov [esp+0x1C], eax
        c.eax = R32(c.ebp + 0x20u);  // 00227468 mov eax, [ebp+0x20]
        W32(c.esp + 0x18u, c.edx);  // 0022746B mov [esp+0x18], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022746F movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227474 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227477 movaps [esi], xmm1
        c.xmm[0].u[0] = c.xmm[5].u[0];  // 0022747A movss xmm0, xmm5
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022747E shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227482 mulps xmm0, xmm2
        c.xmm[1] = c.xmm[0];  // 00227485 movaps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227488 movaps xmm0, [ecx]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0022748B subps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022748E movaps [ebx], xmm0
        { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227491 movaps xmm1, [esi]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00227494 subps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227497 movaps [eax], xmm0
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022749A mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 0022749D movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 002274A0 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002274A3 shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002274A7 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002274AB addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002274AF addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002274B3 movaps [esp+0x90], xmm0
        LoadSS(c, 0, R32(c.esp + 0x90u));  // 002274BB movss xmm0, dword ptr [esp+0x90]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002274C4 movss [esp+0x0C], xmm0
        goto loc_0022790C;  // 002274CA jmp 0x0022790C
    }
    c.xmm[3] = X86Xmm{};  // 002274CF xorps xmm3, xmm3
    LoadSS(c, 7, R32(0x83EB20u));  // 002274D2 movss xmm7, dword ptr [0x0083EB20]
loc_002274DA:
    c.xmm[6].f[0] = c.xmm[6].f[0] / F(c.esp + 0x70u);  // 002274DA divss xmm6, [esp+0x70]
    c.xmm[0] = c.xmm[3];  // 002274E0 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 002274E3 subss xmm0, xmm6
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 002274EA jbe 0x002274F1
        c.xmm[0] = c.xmm[3];  // 002274EC movaps xmm0, xmm3
        goto loc_002274F9;  // 002274EF jmp 0x002274F9
    }
    if (!(c.xmm[0].f[0] > c.xmm[7].f[0])) goto loc_002274F9;  // 002274F4 jbe 0x002274F9
    c.xmm[0] = c.xmm[7];  // 002274F6 movaps xmm0, xmm7
loc_002274F9:
    c.ecx = c.eax;  // 002274F9 mov ecx, eax
    c.edx = R32(c.ecx);  // 002274FB mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002274FD mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00227501 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00227504 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 00227508 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022750B mov ecx, [ecx+0x0C]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 0022750E movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00227512 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227516 mulps xmm0, xmm1
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 00227519 movss xmm6, dword ptr [esp+0x40]
    W32(c.esp + 0x18u, c.edx);  // 0022751F mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x14u);  // 00227523 mov edx, [ebp+0x14]
    W32(c.esp + 0x1Cu, c.ecx);  // 00227526 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022752A movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022752F addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227532 movaps [esi], xmm1
    c.ecx = R32(c.edx);  // 00227535 mov ecx, [edx]
    W32(c.ebx, c.ecx);  // 00227537 mov [ebx], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00227539 mov ecx, [edx+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0022753C mov [ebx+0x04], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022753F mov ecx, [edx+0x08]
    W32(c.ebx + 0x8u, c.ecx);  // 00227542 mov [ebx+0x08], ecx
    c.edx = R32(c.edx + 0xCu);  // 00227545 mov edx, [edx+0x0C]
    c.ecx = R32(c.ebp + 0x20u);  // 00227548 mov ecx, [ebp+0x20]
    W32(c.ebx + 0xCu, c.edx);  // 0022754B mov [ebx+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022754E movaps xmm1, [esi]
    c.ebx = R32(c.ebp + 0x1Cu);  // 00227551 mov ebx, [ebp+0x1C]
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227554 movaps xmm0, [ebx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00227557 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022755A movaps [ecx], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022755D mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00227560 movaps xmm1, xmm0
    c.xmm[5] = c.xmm[0];  // 00227563 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00227566 shufps xmm5, xmm0, 0x55
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022756A shufps xmm1, xmm0, 0xAA
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 0022756E addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00227572 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227576 movaps [esp+0x60], xmm0
    LoadSS(c, 5, R32(c.esp + 0x60u));  // 0022757B movss xmm5, dword ptr [esp+0x60]
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[6].f[0];  // 00227581 divss xmm4, xmm6
    c.xmm[0] = c.xmm[3];  // 00227585 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00227588 subss xmm0, xmm4
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[5].u[0]);  // 0022758F movss [esp+0x0C], xmm5
    if (fa > fb) {  // 00227595 jbe 0x0022759C
        c.xmm[0] = c.xmm[3];  // 00227597 movaps xmm0, xmm3
        goto loc_002275A4;  // 0022759A jmp 0x002275A4
    }
    if (!(c.xmm[0].f[0] > c.xmm[7].f[0])) goto loc_002275A4;  // 0022759F jbe 0x002275A4
    c.xmm[0] = c.xmm[7];  // 002275A1 movaps xmm0, xmm7
loc_002275A4:
    c.edx = R32(c.eax + 0x4u);  // 002275A4 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 002275A7 mov ecx, [eax]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002275A9 movss xmm0, xmm0
    W32(c.esp + 0x34u, c.edx);  // 002275AD mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 002275B1 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002275B4 mov eax, [eax+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002275B7 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002275BB mulps xmm0, xmm2
    W32(c.esp + 0x3Cu, c.eax);  // 002275BE mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x14u);  // 002275C2 mov eax, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002275C5 movaps xmm1, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002275C8 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002275CB movaps [esp+0x40], xmm1
    W32(c.esp + 0x30u, c.ecx);  // 002275D0 mov [esp+0x30], ecx
    W32(c.esp + 0x38u, c.edx);  // 002275D4 mov [esp+0x38], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002275D8 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002275DD subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002275E0 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002275E3 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002275E6 movaps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002275E9 movaps [esp+0x10], xmm1
    c.xmm[1] = c.xmm[0];  // 002275EE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002275F1 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002275F5 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002275F9 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002275FD addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227601 movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00227606 movss xmm0, dword ptr [esp+0x60]
    if (c.xmm[5].f[0] > c.xmm[0].f[0]) {  // 0022760F jbe 0x00227667
        c.eax = c.esi;  // 00227611 mov eax, esi
        W32(c.eax, c.ecx);  // 00227613 mov [eax], ecx
        c.ecx = R32(c.esp + 0x34u);  // 00227615 mov ecx, [esp+0x34]
        W32(c.eax + 0x4u, c.ecx);  // 00227619 mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x40u);  // 0022761C mov ecx, [esp+0x40]
        W32(c.eax + 0x8u, c.edx);  // 00227620 mov [eax+0x08], edx
        c.edx = R32(c.esp + 0x3Cu);  // 00227623 mov edx, [esp+0x3C]
        W32(c.eax + 0xCu, c.edx);  // 00227627 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x44u);  // 0022762A mov edx, [esp+0x44]
        c.eax = c.ebx;  // 0022762E mov eax, ebx
        W32(c.eax, c.ecx);  // 00227630 mov [eax], ecx
        c.ecx = R32(c.esp + 0x48u);  // 00227632 mov ecx, [esp+0x48]
        W32(c.eax + 0x4u, c.edx);  // 00227636 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x4Cu);  // 00227639 mov edx, [esp+0x4C]
        W32(c.eax + 0x8u, c.ecx);  // 0022763D mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x10u);  // 00227640 mov ecx, [esp+0x10]
        W32(c.eax + 0xCu, c.edx);  // 00227644 mov [eax+0x0C], edx
        c.eax = R32(c.ebp + 0x20u);  // 00227647 mov eax, [ebp+0x20]
        c.edx = R32(c.esp + 0x14u);  // 0022764A mov edx, [esp+0x14]
        W32(c.eax, c.ecx);  // 0022764E mov [eax], ecx
        c.ecx = R32(c.esp + 0x18u);  // 00227650 mov ecx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 00227654 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00227657 mov edx, [esp+0x1C]
        W32(c.eax + 0x8u, c.ecx);  // 0022765B mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 0022765E mov [eax+0x0C], edx
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00227661 movss [esp+0x0C], xmm0
    }
    c.eax = R32(c.ebp + 0xCu);  // 00227667 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022766A movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022766D movaps xmm1, [edi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00227670 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227673 movaps [esp+0x80], xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022767B mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0022767E movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00227681 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 00227685 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00227688 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0022768C addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00227690 addss xmm0, xmm1
    c.ecx = c.esp + 0x5Cu;  // 00227694 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00227698 push ecx
    c.xmm[1].u[0] = c.xmm[6].u[0];  // 00227699 movss xmm1, xmm6
    c.edx = c.esp + 0x30u;  // 0022769D lea edx, [esp+0x30]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002276A1 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002276A5 divss xmm0, xmm1
    Push(c, c.edx);  // 002276A9 push edx
    c.ecx = c.esp + 0x68u;  // 002276AA lea ecx, [esp+0x68]
    c.eax = c.esp + 0xB8u;  // 002276AE lea eax, [esp+0xB8]
    W32(c.esp + 0x64u, c.xmm[7].u[0]);  // 002276B5 movss [esp+0x64], xmm7
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 002276BB movss [esp+0x34], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002276C1 movaps [esp+0x68], xmm0
    CallAt(c, 0x0002B990, 0x002276CB);  // 002276C6 call 0x0002B990
    c.edx = R32(c.ebp + 0xCu);  // 002276CB mov edx, [ebp+0x0C]
    c.ecx = R32(c.edx);  // 002276CE mov ecx, [edx]
    LoadSS(c, 0, R32(c.eax));  // 002276D0 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x38u, c.ecx);  // 002276D4 mov [esp+0x38], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002276D8 mov ecx, [edx+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 002276DB mov [esp+0x3C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002276DF mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002276E2 mov edx, [edx+0x0C]
    W32(c.esp + 0x44u, c.edx);  // 002276E5 mov [esp+0x44], edx
    c.eax = c.edi;  // 002276E9 mov eax, edi
    c.edx = R32(c.eax);  // 002276EB mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 002276ED mov [esp+0x68], edx
    c.edx = R32(c.eax + 0x4u);  // 002276F1 mov edx, [eax+0x04]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002276F4 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xA8u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002276F8 mulps xmm0, [esp+0xA8]
    W32(c.esp + 0x6Cu, c.edx);  // 00227700 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 00227704 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00227707 mov eax, [eax+0x0C]
    W32(c.esp + 0x70u, c.edx);  // 0022770A mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 0022770E mov [esp+0x74], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227712 movaps xmm1, [esp+0x68]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00227717 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022771A movaps [esp+0x48], xmm1
    W32(c.esp + 0x40u, c.ecx);  // 0022771F mov [esp+0x40], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227723 movaps xmm0, [esp+0x38]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 00227728 subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0022772B movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022772E movaps [esp+0x18], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227733 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00227736 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00227739 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022773C shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00227740 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00227744 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00227748 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0022774C movss xmm1, dword ptr [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0xA8u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227752 movaps [esp+0xA8], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0022775A movss xmm0, dword ptr [esp+0xA8]
    c.esp = c.esp + 0x8u;  // 00227763 add esp, 0x08
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00227769 jbe 0x002277C5
        c.eax = R32(c.esp + 0x30u);  // 0022776B mov eax, [esp+0x30]
        c.edx = c.esi;  // 0022776F mov edx, esi
        W32(c.edx, c.eax);  // 00227771 mov [edx], eax
        c.eax = R32(c.esp + 0x34u);  // 00227773 mov eax, [esp+0x34]
        W32(c.edx + 0x4u, c.eax);  // 00227777 mov [edx+0x04], eax
        c.eax = R32(c.esp + 0x40u);  // 0022777A mov eax, [esp+0x40]
        W32(c.edx + 0x8u, c.ecx);  // 0022777E mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00227781 mov ecx, [esp+0x3C]
        W32(c.edx + 0xCu, c.ecx);  // 00227785 mov [edx+0x0C], ecx
        c.ecx = R32(c.esp + 0x44u);  // 00227788 mov ecx, [esp+0x44]
        c.edx = c.ebx;  // 0022778C mov edx, ebx
        W32(c.edx, c.eax);  // 0022778E mov [edx], eax
        c.eax = R32(c.esp + 0x48u);  // 00227790 mov eax, [esp+0x48]
        W32(c.edx + 0x4u, c.ecx);  // 00227794 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 00227797 mov ecx, [esp+0x4C]
        W32(c.edx + 0x8u, c.eax);  // 0022779B mov [edx+0x08], eax
        c.eax = R32(c.esp + 0x10u);  // 0022779E mov eax, [esp+0x10]
        W32(c.edx + 0xCu, c.ecx);  // 002277A2 mov [edx+0x0C], ecx
        c.edx = R32(c.ebp + 0x20u);  // 002277A5 mov edx, [ebp+0x20]
        c.ecx = R32(c.esp + 0x14u);  // 002277A8 mov ecx, [esp+0x14]
        W32(c.edx, c.eax);  // 002277AC mov [edx], eax
        c.eax = R32(c.esp + 0x18u);  // 002277AE mov eax, [esp+0x18]
        W32(c.edx + 0x4u, c.ecx);  // 002277B2 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002277B5 mov ecx, [esp+0x1C]
        W32(c.edx + 0x8u, c.eax);  // 002277B9 mov [edx+0x08], eax
        W32(c.edx + 0xCu, c.ecx);  // 002277BC mov [edx+0x0C], ecx
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002277BF movss [esp+0x0C], xmm0
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002277C5 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002277CD movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 002277D3 xorps xmm0, xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002277D6 movss [esp+0x5C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002277DC movaps xmm0, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002277E4 mulps xmm0, [esp+0x90]
    c.xmm[1] = c.xmm[0];  // 002277EC movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002277EF shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002277F3 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002277F6 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002277FA addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002277FE addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 00227802 movss xmm1, dword ptr [esp+0x70]
    c.edx = c.esp + 0x2Cu;  // 00227808 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0022780C push edx
    c.eax = c.esp + 0x60u;  // 0022780D lea eax, [esp+0x60]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00227811 shufps xmm1, xmm1, 0x00
    Push(c, c.eax);  // 00227815 push eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00227816 divss xmm0, xmm1
    c.ecx = c.esp + 0x88u;  // 0022781A lea ecx, [esp+0x88]
    c.eax = c.esp + 0xB8u;  // 00227821 lea eax, [esp+0xB8]
    { uint32_t ea = (uint32_t)(c.esp + 0x88u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227828 movaps [esp+0x88], xmm0
    CallAt(c, 0x0002B990, 0x00227835);  // 00227830 call 0x0002B990
    c.ecx = R32(c.ebp + 0xCu);  // 00227835 mov ecx, [ebp+0x0C]
    c.edx = R32(c.edi + 0x8u);  // 00227838 mov edx, [edi+0x08]
    LoadSS(c, 0, R32(c.eax));  // 0022783B movss xmm0, dword ptr [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022783F movaps xmm1, [ecx]
    c.eax = R32(c.edi);  // 00227842 mov eax, [edi]
    c.ecx = R32(c.edi + 0x4u);  // 00227844 mov ecx, [edi+0x04]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00227847 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022784B mulps xmm0, [esp+0x98]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 00227853 subps xmm1, xmm0
    W32(c.esp + 0x50u, c.edx);  // 00227856 mov [esp+0x50], edx
    c.edx = R32(c.edi + 0xCu);  // 0022785A mov edx, [edi+0x0C]
    W32(c.esp + 0x48u, c.eax);  // 0022785D mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 00227861 mov [esp+0x4C], ecx
    W32(c.esp + 0x54u, c.edx);  // 00227865 mov [esp+0x54], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227869 movaps xmm0, [esp+0x48]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0022786E subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227871 movaps [esp+0x18], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227876 mulps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227879 movaps [esp+0x38], xmm1
    c.xmm[1] = c.xmm[0];  // 0022787E movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00227881 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00227884 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00227888 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0022788C addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00227890 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00227894 movss xmm1, dword ptr [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x88u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022789A movaps [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 002278A2 movss xmm0, dword ptr [esp+0x88]
    c.esp = c.esp + 0x8u;  // 002278AB add esp, 0x08
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002278B1 jbe 0x00227909
        c.edi = R32(c.esp + 0x30u);  // 002278B3 mov edi, [esp+0x30]
        c.edx = c.esi;  // 002278B7 mov edx, esi
        W32(c.edx, c.edi);  // 002278B9 mov [edx], edi
        c.edi = R32(c.esp + 0x34u);  // 002278BB mov edi, [esp+0x34]
        W32(c.edx + 0x4u, c.edi);  // 002278BF mov [edx+0x04], edi
        c.edi = R32(c.esp + 0x38u);  // 002278C2 mov edi, [esp+0x38]
        W32(c.edx + 0x8u, c.edi);  // 002278C6 mov [edx+0x08], edi
        c.edi = R32(c.esp + 0x3Cu);  // 002278C9 mov edi, [esp+0x3C]
        W32(c.edx + 0xCu, c.edi);  // 002278CD mov [edx+0x0C], edi
        c.edx = c.ebx;  // 002278D0 mov edx, ebx
        W32(c.edx, c.eax);  // 002278D2 mov [edx], eax
        c.eax = R32(c.esp + 0x48u);  // 002278D4 mov eax, [esp+0x48]
        W32(c.edx + 0x4u, c.ecx);  // 002278D8 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 002278DB mov ecx, [esp+0x4C]
        W32(c.edx + 0x8u, c.eax);  // 002278DF mov [edx+0x08], eax
        c.eax = R32(c.esp + 0x10u);  // 002278E2 mov eax, [esp+0x10]
        W32(c.edx + 0xCu, c.ecx);  // 002278E6 mov [edx+0x0C], ecx
        c.edx = R32(c.ebp + 0x20u);  // 002278E9 mov edx, [ebp+0x20]
        c.ecx = R32(c.esp + 0x14u);  // 002278EC mov ecx, [esp+0x14]
        W32(c.edx, c.eax);  // 002278F0 mov [edx], eax
        c.eax = R32(c.esp + 0x18u);  // 002278F2 mov eax, [esp+0x18]
        W32(c.edx + 0x4u, c.ecx);  // 002278F6 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002278F9 mov ecx, [esp+0x1C]
        W32(c.edx + 0x8u, c.eax);  // 002278FD mov [edx+0x08], eax
        W32(c.edx + 0xCu, c.ecx);  // 00227900 mov [edx+0x0C], ecx
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00227903 movss [esp+0x0C], xmm0
    }
    c.eax = R32(c.ebp + 0x20u);  // 00227909 mov eax, [ebp+0x20]
loc_0022790C:
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 0022790C movss xmm3, dword ptr [esp+0x0C]
    if (!(c.xmm[3].f[0] > F(0x83EFFCu))) goto loc_002279B2;  // 00227919 jbe 0x002279B2
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0022791F movss xmm0, dword ptr [ebp+0x10]
    LoadSS(c, 2, R32(c.ebp + 0x18u));  // 00227924 movss xmm2, dword ptr [ebp+0x18]
    c.xmm[1] = c.xmm[0];  // 00227929 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0022792C addss xmm1, xmm2
    c.xmm[4] = c.xmm[1];  // 00227930 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00227933 mulss xmm4, xmm1
    if (!(c.xmm[4].f[0] >= c.xmm[3].f[0])) goto loc_002279B2;  // 0022793A jb 0x002279B2
    x87_push(c, double(F(c.esp + 0xCu)));  // 0022793C fld [esp+0x0C]
    c.edx = c.esi;  // 00227940 mov edx, esi
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00227942 fsqrt
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00227944 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00227948 shufps xmm0, xmm0, 0x00
    FstpF(c, c.esp + 0x2Cu);  // 0022794C fstp [esp+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00227950 movss xmm1, dword ptr [esp+0x2C]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00227956 shufps xmm1, xmm1, 0x00
    c.xmm[3] = c.xmm[1];  // 0022795A movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022795D shufps xmm3, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227961 movaps xmm1, [eax]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 00227964 divps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227967 movaps [eax], xmm1
    c.ecx = R32(c.edx);  // 0022796A mov ecx, [edx]
    W32(c.esp + 0x70u, c.ecx);  // 0022796C mov [esp+0x70], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00227970 mov ecx, [edx+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227973 mulps xmm0, xmm1
    W32(c.esp + 0x74u, c.ecx);  // 00227976 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022797A mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022797D mov edx, [edx+0x0C]
    W32(c.esp + 0x78u, c.ecx);  // 00227980 mov [esp+0x78], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 00227984 mov [esp+0x7C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227988 movaps xmm1, [esp+0x70]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022798D addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00227990 movaps [esi], xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227993 movaps xmm1, [eax]
    c.xmm[0].u[0] = c.xmm[2].u[0];  // 00227996 movss xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022799A shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022799E mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002279A1 movaps xmm1, [ebx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002279A4 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002279A7 movaps [ebx], xmm1
    SetLow8(c.eax, 0x1u);  // 002279AA mov al, 0x01
    c.edi = Pop(c);  // 002279AC pop edi
    c.ebx = Pop(c);  // 002279AD pop ebx
    c.esp = c.ebp;  // 002279AE mov esp, ebp
    c.ebp = Pop(c);  // 002279B0 pop ebp
    return Ret(c);  // 002279B1 ret
loc_002279B2:
    c.edi = Pop(c);  // 002279B2 pop edi
    SetLow8(c.eax, 0u);  // 002279B3 xor al, al
    c.ebx = Pop(c);  // 002279B5 pop ebx
    c.esp = c.ebp;  // 002279B6 mov esp, ebp
    c.ebp = Pop(c);  // 002279B8 pop ebp
    return Ret(c);  // 002279B9 ret
}

// Ragdoll_ReadBonePoses (00227BD0): (a model, a ragdoll) for each bone of the ragdoll its place and turn in the model's own pose: against its parent where it has one, else from the base pose; the turn made a quaternion
void Ragdoll_ReadBonePoses(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00227BD0 push ebp
    c.ebp = c.esp;  // 00227BD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00227BD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1D4u;  // 00227BD6 sub esp, 0x1D4
    Push(c, c.ebx);  // 00227BDC push ebx
    Push(c, c.esi);  // 00227BDD push esi
    Push(c, c.edi);  // 00227BDE push edi
    c.edi = R32(c.ebp + 0xCu);  // 00227BDF mov edi, [ebp+0x0C]
    c.eax = R32(c.edi + 0x22Cu);  // 00227BE2 mov eax, [edi+0x22C]
    c.eax = uint32_t(R8(c.eax + 0x2Fu));  // 00227BE8 movzx eax, byte ptr [eax+0x2F]
    c.esi = 0u;  // 00227BEC xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x5Cu, c.eax);  // 00227BF0 mov [esp+0x5C], eax
    W32(c.esp + 0x24u, c.esi);  // 00227BF4 mov [esp+0x24], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_00228452;  // 00227BF8 jle 0x00228452
    LoadSS(c, 6, R32(0x83EB20u));  // 00227BFE movss xmm6, dword ptr [0x0083EB20]
    W32(c.esp + 0x28u, c.esi);  // 00227C06 mov [esp+0x28], esi
    goto loc_00227C11;  // 00227C0A jmp 0x00227C11
loc_00227C0C:
    c.edi = R32(c.ebp + 0xCu);  // 00227C0C mov edi, [ebp+0x0C]
    c.esi = 0u;  // 00227C0F xor esi, esi
loc_00227C11:
    c.ecx = R32(c.ebp + 0x8u);  // 00227C11 mov ecx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x5A4u);  // 00227C14 mov eax, [ecx+0x5A4]
    if (int32_t(c.eax) >= int32_t(0x5Au)) {  // 00227C1D jl 0x00227C23
        c.ebx = 0u;  // 00227C1F xor ebx, ebx
        goto loc_00227C37;  // 00227C21 jmp 0x00227C37
    }
    c.edx = R32(c.ecx + 0x5A0u);  // 00227C23 mov edx, [ecx+0x5A0]
    c.ebx = c.eax;  // 00227C29 mov ebx, eax
    c.ebx = c.ebx << 4u;  // 00227C2B shl ebx, 0x04
    c.ebx = c.ebx + c.edx;  // 00227C2E add ebx, edx
    c.eax = c.eax + 1u;  // 00227C30 inc eax
    W32(c.ecx + 0x5A4u, c.eax);  // 00227C31 mov [ecx+0x5A4], eax
loc_00227C37:
    c.edx = R32(c.ecx + 0xB54u);  // 00227C37 mov edx, [ecx+0xB54]
    if (int32_t(c.edx) >= int32_t(0x5Au)) {  // 00227C40 jl 0x00227C48
        W32(c.esp + 0x2Cu, c.esi);  // 00227C42 mov [esp+0x2C], esi
        goto loc_00227C60;  // 00227C46 jmp 0x00227C60
    }
    c.esi = R32(c.ecx + 0xB50u);  // 00227C48 mov esi, [ecx+0xB50]
    c.eax = c.edx;  // 00227C4E mov eax, edx
    c.eax = c.eax << 4u;  // 00227C50 shl eax, 0x04
    c.eax = c.eax + c.esi;  // 00227C53 add eax, esi
    c.edx = c.edx + 1u;  // 00227C55 inc edx
    W32(c.ecx + 0xB54u, c.edx);  // 00227C56 mov [ecx+0xB54], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00227C5C mov [esp+0x2C], eax
loc_00227C60:
    c.ecx = R32(c.esp + 0x24u);  // 00227C60 mov ecx, [esp+0x24]
    c.esi = R32(c.edi + 0x22Cu);  // 00227C64 mov esi, [edi+0x22C]
    Push(c, c.ecx);  // 00227C6A push ecx
    Push(c, c.esi);  // 00227C6B push esi
    CallAt(c, 0x0023A2A0, 0x00227C71);  // 00227C6C call 0x0023A2A0
    if (int32_t(c.eax) < 0) goto loc_002281AE;  // 00227C73 jl 0x002281AE
    c.edx = c.esi;  // 00227C79 mov edx, esi
    c.ecx = R32(c.edx + 0x20u);  // 00227C7B mov ecx, [edx+0x20]
    c.eax = c.eax << 6u;  // 00227C7E shl eax, 0x06
    c.edx = c.eax + c.ecx * 1 + 0x30u;  // 00227C81 lea edx, [eax+ecx*1+0x30]
    c.eax = R32(c.esp + 0x28u);  // 00227C85 mov eax, [esp+0x28]
    c.eax = c.ecx + c.eax * 1 + 0x30u;  // 00227C89 lea eax, [ecx+eax*1+0x30]
    c.ecx = c.eax;  // 00227C8D mov ecx, eax
    c.esi = R32(c.ecx);  // 00227C8F mov esi, [ecx]
    W32(c.esp + 0xE0u, c.esi);  // 00227C91 mov [esp+0xE0], esi
    c.esi = R32(c.ecx + 0x4u);  // 00227C98 mov esi, [ecx+0x04]
    W32(c.esp + 0xE4u, c.esi);  // 00227C9B mov [esp+0xE4], esi
    c.esi = R32(c.ecx + 0x8u);  // 00227CA2 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00227CA5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xECu, c.ecx);  // 00227CA8 mov [esp+0xEC], ecx
    W32(c.esp + 0xE8u, c.esi);  // 00227CAF mov [esp+0xE8], esi
    c.ecx = c.eax + 0x10u;  // 00227CB6 lea ecx, [eax+0x10]
    c.esi = R32(c.ecx);  // 00227CB9 mov esi, [ecx]
    W32(c.esp + 0xC0u, c.esi);  // 00227CBB mov [esp+0xC0], esi
    c.esi = R32(c.ecx + 0x4u);  // 00227CC2 mov esi, [ecx+0x04]
    W32(c.esp + 0xC4u, c.esi);  // 00227CC5 mov [esp+0xC4], esi
    c.esi = R32(c.ecx + 0x8u);  // 00227CCC mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00227CCF mov ecx, [ecx+0x0C]
    W32(c.esp + 0xCCu, c.ecx);  // 00227CD2 mov [esp+0xCC], ecx
    c.ecx = c.eax + 0x20u;  // 00227CD9 lea ecx, [eax+0x20]
    W32(c.esp + 0xC8u, c.esi);  // 00227CDC mov [esp+0xC8], esi
    c.esi = R32(c.ecx);  // 00227CE3 mov esi, [ecx]
    W32(c.esp + 0x90u, c.esi);  // 00227CE5 mov [esp+0x90], esi
    c.esi = R32(c.ecx + 0x4u);  // 00227CEC mov esi, [ecx+0x04]
    W32(c.esp + 0x94u, c.esi);  // 00227CEF mov [esp+0x94], esi
    c.esi = R32(c.ecx + 0x8u);  // 00227CF6 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00227CF9 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x9Cu, c.ecx);  // 00227CFC mov [esp+0x9C], ecx
    c.eax = c.eax + 0x30u;  // 00227D03 add eax, 0x30
    c.ecx = R32(c.eax);  // 00227D06 mov ecx, [eax]
    W32(c.esp + 0xF0u, c.ecx);  // 00227D08 mov [esp+0xF0], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00227D0F mov ecx, [eax+0x04]
    W32(c.esp + 0xF4u, c.ecx);  // 00227D12 mov [esp+0xF4], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00227D19 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00227D1C mov eax, [eax+0x0C]
    W32(c.esp + 0x98u, c.esi);  // 00227D1F mov [esp+0x98], esi
    W32(c.esp + 0xF8u, c.ecx);  // 00227D26 mov [esp+0xF8], ecx
    c.ecx = 0xCu;  // 00227D2D mov ecx, 0x0C
    c.esi = c.edx;  // 00227D32 mov esi, edx
    c.edi = c.esp + 0x1B0u;  // 00227D34 lea edi, [esp+0x1B0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00227D3B rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00227D3D movaps xmm5, [esp+0x1C0]
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00227D45 movaps xmm1, [esp+0x1B0]
    { uint32_t ea = (uint32_t)(c.esp + 0x1D0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00227D4D movaps xmm4, [esp+0x1D0]
    c.xmm[2] = c.xmm[1];  // 00227D55 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[1]; }  // 00227D58 shufps xmm2, xmm5, 0x44
    c.xmm[0] = c.xmm[2];  // 00227D5C movaps xmm0, xmm2
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00227D5F shufps xmm2, xmm4, 0x5D
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00227D63 shufps xmm0, xmm4, 0x08
    c.xmm[3] = c.xmm[2];  // 00227D67 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[5]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[3]; }  // 00227D6A shufps xmm1, xmm5, 0xEE
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00227D6E shufps xmm1, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.edx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00227D72 movaps xmm4, [edx+0x30]
    W32(c.esp + 0xFCu, c.eax);  // 00227D76 mov [esp+0xFC], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227D7D movaps xmm2, [esp+0xF0]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 00227D85 subps xmm2, xmm4
    c.xmm[4] = c.xmm[2];  // 00227D88 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227D8B shufps xmm4, xmm2, 0xAA
    c.xmm[5] = c.xmm[1];  // 00227D8F movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00227D92 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 00227D95 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00227D98 shufps xmm4, xmm2, 0x55
    c.xmm[7] = c.xmm[3];  // 00227D9C movaps xmm7, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00227D9F mulps xmm7, xmm4
    c.xmm[4] = c.xmm[2];  // 00227DA2 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00227DA5 shufps xmm4, xmm2, 0x00
    c.xmm[2] = c.xmm[0];  // 00227DA9 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00227DAC mulps xmm2, xmm4
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00227DAF addps xmm2, xmm7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00227DB2 addps xmm2, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00227DB5 movaps [esp+0xA0], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227DBD movaps xmm2, [esp+0x90]
    c.xmm[4] = c.xmm[2];  // 00227DC5 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227DC8 shufps xmm4, xmm2, 0xAA
    c.xmm[5] = c.xmm[1];  // 00227DCC movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00227DCF mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 00227DD2 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00227DD5 shufps xmm4, xmm2, 0x55
    c.xmm[7] = c.xmm[3];  // 00227DD9 movaps xmm7, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00227DDC mulps xmm7, xmm4
    c.xmm[4] = c.xmm[2];  // 00227DDF movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00227DE2 shufps xmm4, xmm2, 0x00
    c.xmm[2] = c.xmm[0];  // 00227DE6 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00227DE9 mulps xmm2, xmm4
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00227DEC addps xmm2, xmm7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00227DEF addps xmm2, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00227DF2 movaps [esp+0xB0], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227DFA movaps xmm2, [esp+0xC0]
    c.xmm[4] = c.xmm[2];  // 00227E02 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227E05 shufps xmm4, xmm2, 0xAA
    c.xmm[5] = c.xmm[1];  // 00227E09 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00227E0C mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 00227E0F movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00227E12 shufps xmm4, xmm2, 0x55
    c.xmm[7] = c.xmm[3];  // 00227E16 movaps xmm7, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00227E19 mulps xmm7, xmm4
    c.xmm[4] = c.xmm[2];  // 00227E1C movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00227E1F shufps xmm4, xmm2, 0x00
    c.xmm[2] = c.xmm[0];  // 00227E23 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00227E26 mulps xmm2, xmm4
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00227E29 addps xmm2, xmm7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00227E2C addps xmm2, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00227E2F movaps [esp+0xD0], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227E37 movaps xmm2, [esp+0xE0]
    c.ecx = R32(c.esp + 0xD0u);  // 00227E3F mov ecx, [esp+0xD0]
    c.edx = R32(c.esp + 0xD4u);  // 00227E46 mov edx, [esp+0xD4]
    c.eax = R32(c.esp + 0xD8u);  // 00227E4D mov eax, [esp+0xD8]
    W32(c.esp + 0x110u, c.ecx);  // 00227E54 mov [esp+0x110], ecx
    c.ecx = R32(c.esp + 0xDCu);  // 00227E5B mov ecx, [esp+0xDC]
    W32(c.esp + 0x11Cu, c.ecx);  // 00227E62 mov [esp+0x11C], ecx
    c.ecx = R32(c.esp + 0xB8u);  // 00227E69 mov ecx, [esp+0xB8]
    c.xmm[4] = c.xmm[2];  // 00227E70 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227E73 shufps xmm4, xmm2, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00227E77 mulps xmm1, xmm4
    W32(c.esp + 0x114u, c.edx);  // 00227E7A mov [esp+0x114], edx
    c.edx = R32(c.esp + 0xB0u);  // 00227E81 mov edx, [esp+0xB0]
    W32(c.esp + 0x118u, c.eax);  // 00227E88 mov [esp+0x118], eax
    c.eax = R32(c.esp + 0xB4u);  // 00227E8F mov eax, [esp+0xB4]
    c.xmm[4] = c.xmm[2];  // 00227E96 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00227E99 shufps xmm4, xmm2, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00227E9D mulps xmm3, xmm4
    W32(c.esp + 0x128u, c.ecx);  // 00227EA0 mov [esp+0x128], ecx
    c.ecx = R32(c.esp + 0xA4u);  // 00227EA7 mov ecx, [esp+0xA4]
    W32(c.esp + 0x120u, c.edx);  // 00227EAE mov [esp+0x120], edx
    c.edx = R32(c.esp + 0xBCu);  // 00227EB5 mov edx, [esp+0xBC]
    W32(c.esp + 0x124u, c.eax);  // 00227EBC mov [esp+0x124], eax
    c.eax = R32(c.esp + 0xA0u);  // 00227EC3 mov eax, [esp+0xA0]
    c.xmm[4] = c.xmm[2];  // 00227ECA movaps xmm4, xmm2
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00227ECD shufps xmm4, xmm2, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227ED1 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00227ED4 addps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00227ED7 addps xmm0, xmm1
    W32(c.esp + 0x134u, c.ecx);  // 00227EDA mov [esp+0x134], ecx
    W32(c.esp + 0x12Cu, c.edx);  // 00227EE1 mov [esp+0x12C], edx
    c.edx = R32(c.esp + 0xA8u);  // 00227EE8 mov edx, [esp+0xA8]
    W32(c.esp + 0x130u, c.eax);  // 00227EEF mov [esp+0x130], eax
    c.eax = R32(c.esp + 0xACu);  // 00227EF6 mov eax, [esp+0xAC]
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00227EFD movaps [esp+0x100], xmm0
    c.ecx = 0x10u;  // 00227F05 mov ecx, 0x10
    c.esi = c.esp + 0x100u;  // 00227F0A lea esi, [esp+0x100]
    c.edi = c.esp + 0x170u;  // 00227F11 lea edi, [esp+0x170]
    W32(c.esp + 0x138u, c.edx);  // 00227F18 mov [esp+0x138], edx
    W32(c.esp + 0x13Cu, c.eax);  // 00227F1F mov [esp+0x13C], eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00227F26 rep movsd
    c.ecx = 0xCu;  // 00227F28 mov ecx, 0x0C
    c.esi = c.esp + 0x170u;  // 00227F2D lea esi, [esp+0x170]
    c.edi = c.esp + 0x60u;  // 00227F34 lea edi, [esp+0x60]
    x86_rep_movs(c, kernel::g_base, 4);  // 00227F38 rep movsd
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 00227F3A movss xmm1, dword ptr [esp+0x88]
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 00227F43 movss xmm2, dword ptr [esp+0x74]
    LoadSS(c, 3, R32(c.esp + 0x60u));  // 00227F49 movss xmm3, dword ptr [esp+0x60]
    c.xmm[0] = c.xmm[1];  // 00227F4F movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00227F52 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00227F56 addss xmm0, xmm3
    if (c.xmm[0].f[0] >= F(0x83EFB8u)) {  // 00227F61 jb 0x00227FD9
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 00227F63 addss xmm0, xmm6
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00227F67 movss [esp+0x20], xmm0
        x87_push(c, double(F(c.esp + 0x20u)));  // 00227F6D fld [esp+0x20]
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00227F71 movaps xmm2, [esp+0x60]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00227F76 fsqrt
        c.xmm[3] = c.xmm[2];  // 00227F78 movaps xmm3, xmm2
        { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 00227F7B shufps xmm3, xmm2, 0x55
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 00227F7F movss xmm0, xmm0
        c.xmm[4] = c.xmm[3];  // 00227F83 movaps xmm4, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00227F86 movaps xmm3, [esp+0x70]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00227F8B shufps xmm0, xmm0, 0x00
        c.xmm[5] = c.xmm[3];  // 00227F8F movaps xmm5, xmm3
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 00227F92 subps xmm5, xmm4
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 00227F95 shufps xmm5, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00227F99 movaps xmm0, [esp+0x80]
        c.xmm[4] = c.xmm[2];  // 00227FA1 movaps xmm4, xmm2
        { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00227FA4 shufps xmm4, xmm2, 0xAA
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 00227FA8 subps xmm4, xmm0
        c.xmm[2] = c.xmm[3];  // 00227FAB movaps xmm2, xmm3
        { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00227FAE shufps xmm2, xmm3, 0xAA
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00227FB2 subps xmm0, xmm2
        { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00227FB5 shufps xmm0, xmm4, 0x01
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00227FB9 shufps xmm0, xmm5, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00227FBD fdivr [0x0083EB24]
        FstpF(c, c.esp + 0x18u);  // 00227FC3 fstp [esp+0x18]
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 00227FC7 movss xmm1, dword ptr [esp+0x18]
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00227FCD shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00227FD1 mulps xmm0, xmm1
        goto loc_0022815E;  // 00227FD4 jmp 0x0022815E
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 00227FDC jbe 0x00228066
        if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_002280DF;  // 00227FE5 jbe 0x002280DF
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00227FEB subss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00227FEF subss xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 00227FF3 addss xmm2, xmm6
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00227FF7 movss [esp+0x20], xmm2
        x87_push(c, double(F(c.esp + 0x20u)));  // 00227FFD fld [esp+0x20]
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00228001 movaps xmm4, [esp+0x60]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00228006 fsqrt
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00228008 movaps xmm3, [esp+0x80]
        c.xmm[0] = c.xmm[4];  // 00228010 movaps xmm0, xmm4
        { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 00228013 shufps xmm0, xmm4, 0xAA
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00228017 subps xmm0, xmm3
        c.xmm[5] = c.xmm[0];  // 0022801A movaps xmm5, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022801D movaps xmm0, [esp+0x70]
        c.xmm[7] = c.xmm[0];  // 00228022 movaps xmm7, xmm0
        { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[2]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[2]; c.xmm[7].u[3] = b.u[2]; }  // 00228025 shufps xmm7, xmm0, 0xAA
        { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00228029 addps xmm3, xmm7
        { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022802C shufps xmm3, xmm5, 0x01
        c.xmm[5] = c.xmm[4];  // 00228030 movaps xmm5, xmm4
        c.xmm[2].u[0] = c.xmm[2].u[0];  // 00228033 movss xmm2, xmm2
        { X86Xmm a = c.xmm[5], b = c.xmm[4]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00228037 shufps xmm5, xmm4, 0x55
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022803B addps xmm0, xmm5
        { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022803E shufps xmm2, xmm2, 0x00
        { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00228042 shufps xmm0, xmm2, 0x00
        { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00228046 shufps xmm0, xmm3, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 0022804A fdivr [0x0083EB24]
        FstpF(c, c.esp + 0x18u);  // 00228050 fstp [esp+0x18]
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 00228054 movss xmm1, dword ptr [esp+0x18]
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022805A shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022805E mulps xmm0, xmm1
        goto loc_0022815E;  // 00228061 jmp 0x0022815E
    }
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_002280DF;  // 00228069 jbe 0x002280DF
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 0022806B subss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0022806F subss xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[6].f[0];  // 00228073 addss xmm3, xmm6
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 00228077 movss [esp+0x20], xmm3
    x87_push(c, double(F(c.esp + 0x20u)));  // 0022807D fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00228081 movaps xmm1, [esp+0x70]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00228086 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00228088 movaps xmm4, [esp+0x80]
    c.xmm[0] = c.xmm[1];  // 00228090 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 00228093 shufps xmm0, xmm1, 0xAA
    c.xmm[5] = c.xmm[4];  // 00228097 movaps xmm5, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 0022809A subps xmm5, xmm0
    c.xmm[0] = c.xmm[5];  // 0022809D movaps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002280A0 movaps xmm5, [esp+0x60]
    c.xmm[7] = c.xmm[5];  // 002280A5 movaps xmm7, xmm5
    { X86Xmm a = c.xmm[7], b = c.xmm[5]; c.xmm[7].u[0] = a.u[2]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[2]; c.xmm[7].u[3] = b.u[2]; }  // 002280A8 shufps xmm7, xmm5, 0xAA
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002280AC addps xmm4, xmm7
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[0]; }  // 002280AF shufps xmm4, xmm0, 0x10
    c.xmm[0] = c.xmm[5];  // 002280B3 movaps xmm0, xmm5
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 002280B6 shufps xmm0, xmm5, 0x55
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002280BA addps xmm1, xmm0
    c.xmm[0].u[0] = c.xmm[3].u[0];  // 002280BD movss xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002280C1 shufps xmm0, xmm0, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002280C5 shufps xmm0, xmm1, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 002280C9 shufps xmm0, xmm4, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 002280CD fdivr [0x0083EB24]
    FstpF(c, c.esp + 0x18u);  // 002280D3 fstp [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002280D7 movss xmm2, dword ptr [esp+0x18]
    goto loc_00228157;  // 002280DD jmp 0x00228157
loc_002280DF:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002280DF subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002280E3 subss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[6].f[0];  // 002280E7 addss xmm1, xmm6
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002280EB movss [esp+0x20], xmm1
    x87_push(c, double(F(c.esp + 0x20u)));  // 002280F1 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002280F5 movaps xmm3, [esp+0x60]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002280FA fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002280FC movaps xmm4, [esp+0x70]
    c.xmm[5] = c.xmm[4];  // 00228101 movaps xmm5, xmm4
    c.xmm[0] = c.xmm[3];  // 00228104 movaps xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00228107 shufps xmm0, xmm3, 0x55
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 0022810B subps xmm5, xmm0
    c.xmm[0].u[0] = c.xmm[1].u[0];  // 0022810E movss xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00228112 shufps xmm0, xmm0, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00228116 shufps xmm0, xmm5, 0x00
    c.xmm[1] = c.xmm[0];  // 0022811A movaps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 0022811D movaps xmm0, xmm4
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 00228120 shufps xmm0, xmm4, 0xAA
    c.xmm[4] = c.xmm[0];  // 00228124 movaps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00228127 movaps xmm0, [esp+0x80]
    c.xmm[5] = c.xmm[0];  // 0022812F movaps xmm5, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 00228132 addps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 00228135 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00228138 shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022813C addps xmm0, xmm4
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[0]; }  // 0022813F shufps xmm0, xmm5, 0x10
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00228143 shufps xmm0, xmm1, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00228147 fdivr [0x0083EB24]
    FstpF(c, c.esp + 0x18u);  // 0022814D fstp [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00228151 movss xmm2, dword ptr [esp+0x18]
loc_00228157:
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00228157 shufps xmm2, xmm2, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022815B mulps xmm0, xmm2
loc_0022815E:
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022815E movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 00228163 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00228167 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0022816B mov eax, [esp+0x38]
    W32(c.ebx, c.ecx);  // 0022816F mov [ebx], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00228171 mov ecx, [esp+0x3C]
    W32(c.ebx + 0x4u, c.edx);  // 00228175 mov [ebx+0x04], edx
    c.edx = R32(c.esp + 0x1A0u);  // 00228178 mov edx, [esp+0x1A0]
    W32(c.ebx + 0x8u, c.eax);  // 0022817F mov [ebx+0x08], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00228182 mov eax, [esp+0x2C]
    W32(c.ebx + 0xCu, c.ecx);  // 00228186 mov [ebx+0x0C], ecx
    c.ecx = R32(c.esp + 0x1A4u);  // 00228189 mov ecx, [esp+0x1A4]
    W32(c.eax, c.edx);  // 00228190 mov [eax], edx
    c.edx = R32(c.esp + 0x1A8u);  // 00228192 mov edx, [esp+0x1A8]
    W32(c.eax + 0x4u, c.ecx);  // 00228199 mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x1ACu);  // 0022819C mov ecx, [esp+0x1AC]
    W32(c.eax + 0x8u, c.edx);  // 002281A3 mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.ecx);  // 002281A6 mov [eax+0x0C], ecx
    goto loc_00228432;  // 002281A9 jmp 0x00228432
loc_002281AE:
    c.edx = R32(c.esp + 0x24u);  // 002281AE mov edx, [esp+0x24]
    Push(c, c.edx);  // 002281B2 push edx
    Push(c, c.esi);  // 002281B3 push esi
    CallAt(c, 0x00237CD0, 0x002281B9);  // 002281B4 call 0x00237CD0
    c.esi = c.eax;  // 002281B9 mov esi, eax
    c.ecx = 0x9u;  // 002281BB mov ecx, 0x09
    c.edi = c.esp + 0x14Cu;  // 002281C0 lea edi, [esp+0x14C]
    x86_rep_movs(c, kernel::g_base, 4);  // 002281C7 rep movsd
    LoadSS(c, 3, R32(c.esp + 0x16Cu));  // 002281C9 movss xmm3, dword ptr [esp+0x16C]
    LoadSS(c, 4, R32(c.esp + 0x15Cu));  // 002281D2 movss xmm4, dword ptr [esp+0x15C]
    LoadSS(c, 5, R32(c.esp + 0x14Cu));  // 002281DB movss xmm5, dword ptr [esp+0x14C]
    c.xmm[7] = c.xmm[3];  // 002281E4 movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[4].f[0];  // 002281E7 addss xmm7, xmm4
    c.eax = c.esp + 0x14Cu;  // 002281EB lea eax, [esp+0x14C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002281F2 movups xmm1, [eax]
    c.ecx = c.esp + 0x158u;  // 002281F5 lea ecx, [esp+0x158]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002281FC movups xmm0, [ecx]
    c.edx = c.esp + 0x164u;  // 002281FF lea edx, [esp+0x164]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00228206 movups xmm2, [edx]
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[5].f[0];  // 00228209 addss xmm7, xmm5
    if (c.xmm[7].f[0] >= F(0x83EFB8u)) {  // 00228214 jb 0x00228282
        LoadSS(c, 6, R32(0x83EB20u));  // 00228216 movss xmm6, dword ptr [0x0083EB20]
        c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[6].f[0];  // 0022821E addss xmm7, xmm6
        c.xmm[4] = c.xmm[7];  // 00228222 movaps xmm4, xmm7
        W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 00228225 movss [esp+0x1C], xmm4
        x87_push(c, double(F(c.esp + 0x1Cu)));  // 0022822B fld [esp+0x1C]
        c.xmm[4].u[0] = c.xmm[4].u[0];  // 0022822F movss xmm4, xmm4
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00228233 fsqrt
        c.xmm[5] = c.xmm[1];  // 00228235 movaps xmm5, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[4]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00228238 shufps xmm4, xmm4, 0x00
        { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0022823C shufps xmm5, xmm1, 0x55
        c.xmm[7] = c.xmm[0];  // 00228240 movaps xmm7, xmm0
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a - b; } }  // 00228243 subps xmm7, xmm5
        { X86Xmm a = c.xmm[7], b = c.xmm[4]; c.xmm[7].u[0] = a.u[0]; c.xmm[7].u[1] = a.u[0]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[0]; }  // 00228246 shufps xmm7, xmm4, 0x00
        c.xmm[4] = c.xmm[1];  // 0022824A movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0022824D shufps xmm4, xmm1, 0xAA
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 00228251 subps xmm4, xmm2
        c.xmm[1] = c.xmm[0];  // 00228254 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00228257 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0022825B subps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022825E shufps xmm2, xmm4, 0x01
        { X86Xmm a = c.xmm[2], b = c.xmm[7]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 00228262 shufps xmm2, xmm7, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00228266 fdivr [0x0083EB24]
        FstpF(c, c.esp + 0x18u);  // 0022826C fstp [esp+0x18]
        LoadSS(c, 3, R32(c.esp + 0x18u));  // 00228270 movss xmm3, dword ptr [esp+0x18]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00228276 shufps xmm3, xmm3, 0x00
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022827A mulps xmm2, xmm3
        goto loc_002283F0;  // 0022827D jmp 0x002283F0
    }
    if (c.xmm[4].f[0] > c.xmm[5].f[0]) {  // 00228285 jbe 0x00228306
        if (!(c.xmm[4].f[0] > c.xmm[3].f[0])) goto loc_00228381;  // 0022828A jbe 0x00228381
        LoadSS(c, 6, R32(0x83EB20u));  // 00228290 movss xmm6, dword ptr [0x0083EB20]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 00228298 subss xmm4, xmm5
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0022829C subss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 002282A0 addss xmm4, xmm6
        W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 002282A4 movss [esp+0x1C], xmm4
        x87_push(c, double(F(c.esp + 0x1Cu)));  // 002282AA fld [esp+0x1C]
        c.xmm[7] = c.xmm[0];  // 002282AE movaps xmm7, xmm0
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002282B1 fsqrt
        { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[2]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[2]; c.xmm[7].u[3] = b.u[2]; }  // 002282B3 shufps xmm7, xmm0, 0xAA
        c.xmm[5] = c.xmm[1];  // 002282B7 movaps xmm5, xmm1
        { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 002282BA shufps xmm5, xmm1, 0xAA
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002282BE subps xmm5, xmm2
        { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002282C1 addps xmm2, xmm7
        { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002282C4 shufps xmm2, xmm5, 0x01
        c.xmm[5] = c.xmm[2];  // 002282C8 movaps xmm5, xmm2
        c.xmm[2].u[0] = c.xmm[4].u[0];  // 002282CB movss xmm2, xmm4
        c.xmm[4] = c.xmm[1];  // 002282CF movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002282D2 shufps xmm4, xmm1, 0x55
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002282D6 addps xmm0, xmm4
        { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002282D9 shufps xmm2, xmm2, 0x00
        { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002282DD shufps xmm0, xmm2, 0x00
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 002282E1 shufps xmm0, xmm5, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 002282E5 fdivr [0x0083EB24]
        FstpF(c, c.esp + 0x18u);  // 002282EB fstp [esp+0x18]
        LoadSS(c, 3, R32(c.esp + 0x18u));  // 002282EF movss xmm3, dword ptr [esp+0x18]
        { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002282F5 shufps xmm3, xmm3, 0x00
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002282F9 mulps xmm0, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002282FC movaps [esp+0x40], xmm0
        goto loc_002283F5;  // 00228301 jmp 0x002283F5
    }
    if (!(c.xmm[5].f[0] > c.xmm[3].f[0])) goto loc_00228381;  // 00228309 jbe 0x00228381
    LoadSS(c, 6, R32(0x83EB20u));  // 0022830B movss xmm6, dword ptr [0x0083EB20]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 00228313 subss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 00228317 subss xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0022831B addss xmm5, xmm6
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0022831F movss [esp+0x1C], xmm5
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00228325 fld [esp+0x1C]
    c.xmm[4] = c.xmm[0];  // 00228329 movaps xmm4, xmm0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0022832C fsqrt
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0022832E shufps xmm4, xmm0, 0xAA
    c.xmm[7] = c.xmm[2];  // 00228332 movaps xmm7, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a - b; } }  // 00228335 subps xmm7, xmm4
    c.xmm[4] = c.xmm[1];  // 00228338 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0022833B shufps xmm4, xmm1, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022833F addps xmm2, xmm4
    c.xmm[4] = c.xmm[1];  // 00228342 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00228345 shufps xmm4, xmm1, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00228349 addps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 0022834C movaps xmm1, xmm0
    c.xmm[0].u[0] = c.xmm[5].u[0];  // 0022834F movss xmm0, xmm5
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00228353 shufps xmm0, xmm0, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00228357 shufps xmm0, xmm1, 0x00
    { X86Xmm a = c.xmm[2], b = c.xmm[7]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[0]; }  // 0022835B shufps xmm2, xmm7, 0x10
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 0022835F shufps xmm0, xmm2, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00228363 fdivr [0x0083EB24]
    FstpF(c, c.esp + 0x18u);  // 00228369 fstp [esp+0x18]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0022836D movss xmm3, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00228373 shufps xmm3, xmm3, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00228377 mulps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022837A movaps [esp+0x40], xmm0
    goto loc_002283F5;  // 0022837F jmp 0x002283F5
loc_00228381:
    LoadSS(c, 6, R32(0x83EB20u));  // 00228381 movss xmm6, dword ptr [0x0083EB20]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 00228389 subss xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0022838D subss xmm3, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[6].f[0];  // 00228391 addss xmm3, xmm6
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 00228395 movss [esp+0x1C], xmm3
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0022839B fld [esp+0x1C]
    c.xmm[7] = c.xmm[0];  // 0022839F movaps xmm7, xmm0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002283A2 fsqrt
    c.xmm[5] = c.xmm[1];  // 002283A4 movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 002283A7 shufps xmm5, xmm1, 0x55
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a - b; } }  // 002283AB subps xmm7, xmm5
    c.xmm[5] = c.xmm[0];  // 002283AE movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 002283B1 shufps xmm5, xmm0, 0xAA
    c.xmm[0] = c.xmm[2];  // 002283B5 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002283B8 addps xmm0, xmm5
    c.xmm[3].u[0] = c.xmm[3].u[0];  // 002283BB movss xmm3, xmm3
    c.xmm[5] = c.xmm[1];  // 002283BF movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 002283C2 shufps xmm5, xmm1, 0xAA
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002283C6 addps xmm2, xmm5
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002283C9 shufps xmm3, xmm3, 0x00
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[0]; }  // 002283CD shufps xmm2, xmm0, 0x10
    { X86Xmm a = c.xmm[3], b = c.xmm[7]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002283D1 shufps xmm3, xmm7, 0x00
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 002283D5 shufps xmm2, xmm3, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 002283D9 fdivr [0x0083EB24]
    FstpF(c, c.esp + 0x18u);  // 002283DF fstp [esp+0x18]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 002283E3 movss xmm4, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[4], b = c.xmm[4]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002283E9 shufps xmm4, xmm4, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002283ED mulps xmm2, xmm4
loc_002283F0:
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002283F0 movaps [esp+0x40], xmm2
loc_002283F5:
    c.eax = R32(c.esp + 0x40u);  // 002283F5 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 002283F9 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 002283FD mov edx, [esp+0x48]
    W32(c.ebx, c.eax);  // 00228401 mov [ebx], eax
    c.eax = R32(c.esp + 0x4Cu);  // 00228403 mov eax, [esp+0x4C]
    W32(c.ebx + 0x4u, c.ecx);  // 00228407 mov [ebx+0x04], ecx
    c.ecx = R32(c.esp + 0x24u);  // 0022840A mov ecx, [esp+0x24]
    W32(c.ebx + 0x8u, c.edx);  // 0022840E mov [ebx+0x08], edx
    c.edx = R32(c.ebp + 0xCu);  // 00228411 mov edx, [ebp+0x0C]
    W32(c.ebx + 0xCu, c.eax);  // 00228414 mov [ebx+0x0C], eax
    c.eax = R32(c.edx + 0x22Cu);  // 00228417 mov eax, [edx+0x22C]
    Push(c, c.ecx);  // 0022841D push ecx
    Push(c, c.eax);  // 0022841E push eax
    CallAt(c, 0x00237CD0, 0x00228424);  // 0022841F call 0x00237CD0
    c.ecx = R32(c.esp + 0x2Cu);  // 00228424 mov ecx, [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.eax + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00228428 movups xmm0, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 0022842C add eax, 0x24
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022842F movups [ecx], xmm0
loc_00228432:
    c.eax = R32(c.esp + 0x24u);  // 00228432 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00228436 mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x5Cu);  // 0022843A mov ecx, [esp+0x5C]
    c.eax = c.eax + 1u;  // 0022843E inc eax
    c.edx = c.edx + 0x40u;  // 0022843F add edx, 0x40
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, c.eax);  // 00228444 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.edx);  // 00228448 mov [esp+0x28], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00227C0C;  // 0022844C jl 0x00227C0C
loc_00228452:
    c.edi = Pop(c);  // 00228452 pop edi
    c.esi = Pop(c);  // 00228453 pop esi
    c.ebx = Pop(c);  // 00228454 pop ebx
    c.esp = c.ebp;  // 00228455 mov esp, ebp
    c.ebp = Pop(c);  // 00228457 pop ebp
    return Ret(c, 0x8);  // 00228458 ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00227290) { decomp::Phys_CapsuleCapsuleClosest(ctx); }
DECOMP_FUNC(00227BD0) { decomp::Ragdoll_ReadBonePoses(ctx); }
