// anim/nal_anim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// NAL_AnimTrackBase_DeletingDtor (00086CB0)
// NAL_AnimTrackBase_DeletingDtor: the base vtable set, its clip's (+0x10) user count (+0x3c) dropped, freed when
// flags bit 0 is set
void NAL_AnimTrackBase_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00086CB0 push esi
    c.esi = c.ecx;  // 00086CB1 mov esi, ecx
    c.eax = R32(c.esi + 0x10u);  // 00086CB3 mov eax, [esi+0x10]
    W32(c.esi, 0x7C3250u);  // 00086CB6 mov dword ptr [esi], 0x7C3250
    W32(c.eax + 0x3Cu, R32(c.eax + 0x3Cu) - 1u);  // 00086CBC dec [eax+0x3C]
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00086CC4 jz 0x00086CCF
        Push(c, c.esi);  // 00086CC6 push esi
        CallAt(c, 0x000939B0, 0x00086CCC);  // 00086CC7 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00086CCC add esp, 0x04
    }
    c.eax = c.esi;  // 00086CCF mov eax, esi
    c.esi = Pop(c);  // 00086CD1 pop esi
    return Ret(c, 0x4);  // 00086CD2 ret 0x04
}

// NAL_Skeleton_BoneTransform (00087CB0)
// NAL_Skeleton_BoneTransform: a bone's (third argument) transform for the pose (ecx) into out: its translation
// (+0x24) and rotation (+0x28) from the skeleton's (the pose's +0) static data (+0xb0) when its flags (+0x20) bits 0
// and 1 say so, from the pose's data (+8) otherwise, times its parent's (+0x2c, none when negative) the same way
void NAL_Skeleton_BoneTransform(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00087CB0 push ebp
    c.ebp = c.esp;  // 00087CB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00087CB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 00087CB6 sub esp, 0x64
    c.eax = R32(c.ebp + 0xCu);  // 00087CB9 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00087CBC push ebx
    Push(c, c.esi);  // 00087CBD push esi
    c.esi = R32(c.ecx);  // 00087CBE mov esi, [ecx]
    c.edx = c.eax + c.eax * 2;  // 00087CC0 lea edx, [eax+eax*2]
    Push(c, c.edi);  // 00087CC3 push edi
    c.edi = R32(c.esi + 0x74u);  // 00087CC4 mov edi, [esi+0x74]
    c.edx = c.edx << 4u;  // 00087CC7 shl edx, 0x04
    c.ebx = R32(c.edx + c.edi * 1 + 0x20u);  // 00087CCA mov ebx, [edx+edi*1+0x20]
    c.edx = c.edx + c.edi;  // 00087CCE add edx, edi
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 00087CD3 jz 0x00087CE0
        c.eax = R32(c.esi + 0xB0u);  // 00087CD5 mov eax, [esi+0xB0]
        c.edi = R32(c.edx + 0x24u);  // 00087CDB mov edi, [edx+0x24]
        goto loc_00087CE6;  // 00087CDE jmp 0x00087CE6
    }
    c.eax = R32(c.edx + 0x24u);  // 00087CE0 mov eax, [edx+0x24]
    c.edi = R32(c.ecx + 0x8u);  // 00087CE3 mov edi, [ecx+0x08]
loc_00087CE6:
    c.eax = c.eax + c.edi;  // 00087CE6 add eax, edi
    ua = (c.ebx & 0xFF); ub = 0x2u;
    c.edi = R32(c.eax);  // 00087CEB mov edi, [eax]
    W32(c.esp + 0x20u, c.edi);  // 00087CED mov [esp+0x20], edi
    c.edi = R32(c.eax + 0x4u);  // 00087CF1 mov edi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00087CF4 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00087CF7 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.eax);  // 00087CFB mov [esp+0x28], eax
    if ((ua & ub) != 0) {  // 00087CFF jz 0x00087D0C
        c.eax = R32(c.esi + 0xB0u);  // 00087D01 mov eax, [esi+0xB0]
        c.esi = R32(c.edx + 0x28u);  // 00087D07 mov esi, [edx+0x28]
        goto loc_00087D12;  // 00087D0A jmp 0x00087D12
    }
    c.eax = R32(c.edx + 0x28u);  // 00087D0C mov eax, [edx+0x28]
    c.esi = R32(c.ecx + 0x8u);  // 00087D0F mov esi, [ecx+0x08]
loc_00087D12:
    c.edx = R32(c.edx + 0x2Cu);  // 00087D12 mov edx, [edx+0x2C]
    c.eax = c.eax + c.esi;  // 00087D15 add eax, esi
    ua = c.edx;
    c.esi = R32(c.eax);  // 00087D19 mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 00087D1B mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 00087D1F mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00087D22 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 00087D26 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00087D29 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 00087D2C mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 00087D30 mov [esp+0x1C], eax
    if (int32_t(ua) >= 0) {  // 00087D34 jl 0x00087D61
        Push(c, c.edx);  // 00087D36 push edx
        c.edx = c.esp + 0x34u;  // 00087D37 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00087D3B push edx
        CallAt(c, 0x00087CB0, 0x00087D41);  // 00087D3C call 0x00087CB0
        Push(c, c.eax);  // 00087D41 push eax
        c.eax = c.esp + 0x14u;  // 00087D42 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00087D46 push eax
        c.ecx = c.esp + 0x58u;  // 00087D47 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00087D4B push ecx
        CallAt(c, 0x0001CAE0, 0x00087D51);  // 00087D4C call 0x0001CAE0
        c.ecx = 0x8u;  // 00087D51 mov ecx, 0x08
        c.esi = c.eax;  // 00087D56 mov esi, eax
        c.edi = c.esp + 0x1Cu;  // 00087D58 lea edi, [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 00087D5C add esp, 0x0C
        x86_rep_movs(c, kernel::g_base, 4);  // 00087D5F rep movsd
    }
    c.eax = R32(c.ebp + 0x8u);  // 00087D61 mov eax, [ebp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 00087D64 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00087D68 movss xmm0, dword ptr [esp+0x20]
    c.edx = c.eax;  // 00087D6E mov edx, eax
    W32(c.edx, c.ecx);  // 00087D70 mov [edx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00087D72 mov ecx, [esp+0x14]
    W32(c.edx + 0x4u, c.ecx);  // 00087D76 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00087D79 mov ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.ecx);  // 00087D7D mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00087D80 mov ecx, [esp+0x1C]
    W32(c.edx + 0xCu, c.ecx);  // 00087D84 mov [edx+0x0C], ecx
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 00087D87 movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00087D8C movss xmm0, dword ptr [esp+0x24]
    c.edi = Pop(c);  // 00087D92 pop edi
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 00087D93 movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00087D98 movss xmm0, dword ptr [esp+0x24]
    c.esi = Pop(c);  // 00087D9E pop esi
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 00087D9F movss [eax+0x18], xmm0
    c.ebx = Pop(c);  // 00087DA4 pop ebx
    c.esp = c.ebp;  // 00087DA5 mov esp, ebp
    c.ebp = Pop(c);  // 00087DA7 pop ebp
    return Ret(c, 0x8);  // 00087DA8 ret 0x08
}

// NAL_ChannelClass_Register (0008B4D0)
// NAL_ChannelClass_Register: the class (ecx) registered with the channel registry (0x00903ff4) under its name
// (+8, made a name object on the stack) with its id (+0xc)
void NAL_ChannelClass_Register(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0008B4D0 sub esp, 0x20
    Push(c, c.esi);  // 0008B4D3 push esi
    c.esi = c.ecx;  // 0008B4D4 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0008B4D6 mov eax, [esi+0x08]
    Push(c, c.eax);  // 0008B4D9 push eax
    c.ecx = c.esp + 0x8u;  // 0008B4DA lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x0008B4E3);  // 0008B4DE call 0x00011060
    c.ecx = R32(c.esi + 0xCu);  // 0008B4E3 mov ecx, [esi+0x0C]
    Push(c, c.ecx);  // 0008B4E6 push ecx
    c.edx = c.esp + 0x8u;  // 0008B4E7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0008B4EB push edx
    c.ecx = 0x903FF4u;  // 0008B4EC mov ecx, 0x903FF4
    CallAt(c, 0x00093C70, 0x0008B4F6);  // 0008B4F1 call 0x00093C70
    c.esi = Pop(c);  // 0008B4F6 pop esi
    c.esp = c.esp + 0x20u;  // 0008B4F7 add esp, 0x20
    return Ret(c);  // 0008B4FA ret
}

// NAL_Byte_Blend (0008B500)
// the byte channel blends (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count bytes a * (1 - t)
// + b * t (x87, the byte loaded through the count's or dst's argument slot), plus 0.5 when rounded, to int by _ftol
// (at the game's esp, `pushes` below the entry) into dst. The weighted ones take t from the weights' cursor (on by 4
// per byte) and count down in the count's slot. The plain ones keep 1 - t (SSE) in xmm0 and a local. eax as the game
// leaves it
void NAL_Byte_Blend(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0008B500 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 0008B501 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0008B509 subss xmm0, [esp+0x18]
    Push(c, c.ebp);  // 0008B50F push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0008B510 mov ebp, [esp+0x0C]
    ua = c.ebp;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0008B516 movss [esp+0x04], xmm0
    if (int32_t(ua) <= 0) goto loc_0008B561;  // 0008B51C jle 0x0008B561
    Push(c, c.ebx);  // 0008B51E push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0008B51F mov ebx, [esp+0x18]
    Push(c, c.esi);  // 0008B523 push esi
    c.esi = R32(c.esp + 0x18u);  // 0008B524 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0008B528 push edi
    c.edi = R32(c.esp + 0x24u);  // 0008B529 mov edi, [esp+0x24]
    c.edi = c.edi - c.esi;  // 0008B52D sub edi, esi
    c.ebx = c.ebx - c.esi;  // 0008B52F sub ebx, esi
loc_0008B531:
    c.eax = uint32_t(R8(c.ebx + c.esi * 1));  // 0008B531 movzx eax, byte ptr [ebx+esi*1]
    c.ecx = uint32_t(R8(c.edi + c.esi * 1));  // 0008B535 movzx ecx, byte ptr [edi+esi*1]
    W32(c.esp + 0x18u, c.eax);  // 0008B539 mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B53D fild [esp+0x18]
    W32(c.esp + 0x18u, c.ecx);  // 0008B541 mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B545 fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B549 fild [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B54D fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0008B551 faddp st1, st0
    CallAt(c, 0x001F0BF4, 0x0008B558);  // 0008B553 call 0x001F0BF4
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0008B558 mov byte ptr [esi], al
    c.esi = c.esi + 1u;  // 0008B55A inc esi
    c.ebp = c.ebp - 1u;  // 0008B55B dec ebp
    if (c.ebp != 0) goto loc_0008B531;  // 0008B55C jnz 0x0008B531
    c.edi = Pop(c);  // 0008B55E pop edi
    c.esi = Pop(c);  // 0008B55F pop esi
    c.ebx = Pop(c);  // 0008B560 pop ebx
loc_0008B561:
    c.ebp = Pop(c);  // 0008B561 pop ebp
    c.ecx = Pop(c);  // 0008B562 pop ecx
    return Ret(c, 0x14);  // 0008B563 ret 0x14
}

// NAL_Byte_Blend_0008B570 (0008B570)
// the byte channel blends (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count bytes a * (1 - t)
// + b * t (x87, the byte loaded through the count's or dst's argument slot), plus 0.5 when rounded, to int by _ftol
// (at the game's esp, `pushes` below the entry) into dst. The weighted ones take t from the weights' cursor (on by 4
// per byte) and count down in the count's slot. The plain ones keep 1 - t (SSE) in xmm0 and a local. eax as the game
// leaves it
void NAL_Byte_Blend_0008B570(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0008B570 mov eax, [esp+0x04]
    if (int32_t(c.eax) <= 0) goto loc_0008B5DA;  // 0008B576 jle 0x0008B5DA
    Push(c, c.ebx);  // 0008B578 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0008B579 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0008B57D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008B57E mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0008B582 push esi
    c.esi = R32(c.esp + 0x14u);  // 0008B583 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0008B587 push edi
    c.edi = R32(c.esp + 0x24u);  // 0008B588 mov edi, [esp+0x24]
    c.ebx = c.ebx - c.esi;  // 0008B58C sub ebx, esi
    c.ebp = c.ebp - c.esi;  // 0008B58E sub ebp, esi
    W32(c.esp + 0x14u, c.eax);  // 0008B590 mov [esp+0x14], eax
loc_0008B594:
    c.ecx = uint32_t(R8(c.esi + c.ebp * 1));  // 0008B594 movzx ecx, byte ptr [esi+ebp*1]
    c.eax = R32(c.edi);  // 0008B598 mov eax, [edi]
    c.edx = uint32_t(R8(c.ebx + c.esi * 1));  // 0008B59A movzx edx, byte ptr [ebx+esi*1]
    W32(c.esp + 0x18u, c.ecx);  // 0008B59E mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B5A2 fild [esp+0x18]
    W32(c.esp + 0x18u, c.edx);  // 0008B5A6 mov [esp+0x18], edx
    x87_push(c, double(F(0x83EB20u)));  // 0008B5AA fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B5B0 fsub [eax]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 0008B5B2 fmulp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B5B4 fild [esp+0x18]
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B5B8 fmul [eax]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0008B5BA faddp st1, st0
    CallAt(c, 0x001F0BF4, 0x0008B5C1);  // 0008B5BC call 0x001F0BF4
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0008B5C1 mov byte ptr [esi], al
    c.ecx = R32(c.edi);  // 0008B5C3 mov ecx, [edi]
    c.eax = R32(c.esp + 0x14u);  // 0008B5C5 mov eax, [esp+0x14]
    c.ecx = c.ecx + 0x4u;  // 0008B5C9 add ecx, 0x04
    c.esi = c.esi + 1u;  // 0008B5CC inc esi
    c.eax = c.eax - 1u;  // 0008B5CD dec eax
    ua = c.eax;
    W32(c.edi, c.ecx);  // 0008B5CE mov [edi], ecx
    W32(c.esp + 0x14u, c.eax);  // 0008B5D0 mov [esp+0x14], eax
    if (ua != 0) goto loc_0008B594;  // 0008B5D4 jnz 0x0008B594
    c.edi = Pop(c);  // 0008B5D6 pop edi
    c.esi = Pop(c);  // 0008B5D7 pop esi
    c.ebp = Pop(c);  // 0008B5D8 pop ebp
    c.ebx = Pop(c);  // 0008B5D9 pop ebx
loc_0008B5DA:
    return Ret(c, 0x14);  // 0008B5DA ret 0x14
}

// NAL_Byte_BlendNearest (0008B5E0)
// the byte channel's nearest blend (stdcall: count, dst, a, b, t): a for t < 0.5, else b (imul by 0 and 1, the sum
// truncated to a byte); t's slot counts down. xmm0 0.5; eax as the game leaves it
void NAL_Byte_BlendNearest(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(0x83EB24u));  // 0008B5E0 movss xmm0, dword ptr [0x0083EB24]
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0008B5ED jbe 0x0008B5F3
        c.edx = 0u;  // 0008B5EF xor edx, edx
        goto loc_0008B5F8;  // 0008B5F1 jmp 0x0008B5F8
    }
    c.edx = 0x1u;  // 0008B5F3 mov edx, 0x01
loc_0008B5F8:
    c.eax = R32(c.esp + 0x4u);  // 0008B5F8 mov eax, [esp+0x04]
    c.ecx = 0x1u;  // 0008B5FC mov ecx, 0x01
    c.ecx = c.ecx - c.edx;  // 0008B601 sub ecx, edx
    if (int32_t(c.eax) <= 0) goto loc_0008B640;  // 0008B605 jle 0x0008B640
    Push(c, c.ebx);  // 0008B607 push ebx
    Push(c, c.ebp);  // 0008B608 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008B609 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0008B60D push esi
    c.esi = R32(c.esp + 0x14u);  // 0008B60E mov esi, [esp+0x14]
    Push(c, c.edi);  // 0008B612 push edi
    c.edi = R32(c.esp + 0x20u);  // 0008B613 mov edi, [esp+0x20]
    c.edi = c.edi - c.esi;  // 0008B617 sub edi, esi
    c.ebp = c.ebp - c.esi;  // 0008B619 sub ebp, esi
    W32(c.esp + 0x24u, c.eax);  // 0008B61B mov [esp+0x24], eax
loc_0008B620:
    SetLow8(c.eax, uint32_t(R8(c.esi + c.ebp * 1)));  // 0008B620 mov al, byte ptr [esi+ebp*1]
    SetLow16(c.eax, uint32_t(int32_t(int8_t(c.eax)) * int32_t(int8_t(c.ecx & 0xFF))));  // 0008B623 imul cl
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0008B625 mov bl, al
    SetLow8(c.eax, uint32_t(R8(c.edi + c.esi * 1)));  // 0008B627 mov al, byte ptr [edi+esi*1]
    SetLow16(c.eax, uint32_t(int32_t(int8_t(c.eax)) * int32_t(int8_t(c.edx & 0xFF))));  // 0008B62A imul dl
    SetLow8(c.ebx, (c.ebx & 0xFF) + (c.eax & 0xFF));  // 0008B62C add bl, al
    c.eax = R32(c.esp + 0x24u);  // 0008B62E mov eax, [esp+0x24]
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 0008B632 mov byte ptr [esi], bl
    c.esi = c.esi + 1u;  // 0008B634 inc esi
    c.eax = c.eax - 1u;  // 0008B635 dec eax
    ua = c.eax;
    W32(c.esp + 0x24u, c.eax);  // 0008B636 mov [esp+0x24], eax
    if (ua != 0) goto loc_0008B620;  // 0008B63A jnz 0x0008B620
    c.edi = Pop(c);  // 0008B63C pop edi
    c.esi = Pop(c);  // 0008B63D pop esi
    c.ebp = Pop(c);  // 0008B63E pop ebp
    c.ebx = Pop(c);  // 0008B63F pop ebx
loc_0008B640:
    return Ret(c, 0x14);  // 0008B640 ret 0x14
}

// NAL_Byte_BlendNearestWeighted (0008B650)
// the byte channel's weighted nearest blend (stdcall: count, dst, a, b, &weights): per byte a for a weight < 0.5,
// else b, the weights' cursor on by 4. xmm0 0.5, xmm1 the last weight; eax dst's end
void NAL_Byte_BlendNearestWeighted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x8u);  // 0008B650 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 0008B654 mov ecx, [esp+0x0C]
    LoadSS(c, 0, R32(0x83EB24u));  // 0008B658 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ebx);  // 0008B660 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0008B661 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0008B665 push ebp
    Push(c, c.esi);  // 0008B666 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0008B667 mov esi, [esp+0x1C]
    c.edx = 0u;  // 0008B66B xor edx, edx
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 0008B670 push edi
    c.edi = R32(c.esp + 0x24u);  // 0008B671 mov edi, [esp+0x24]
    if (int32_t(ua) < int32_t(ub)) goto loc_0008B704;  // 0008B675 jl 0x0008B704
    c.ebp = c.ebx - 0x4u;  // 0008B67B lea ebp, [ebx-0x04]
    c.ebp = c.ebp >> 2u;  // 0008B67E shr ebp, 0x02
    c.ebp = c.ebp + 1u;  // 0008B681 inc ebp
    c.edx = c.ebp * 4;  // 0008B682 lea edx, [ebp*4]
    W32(c.esp + 0x18u, c.edx);  // 0008B689 mov [esp+0x18], edx
    // 0008B68D lea ecx, [ecx] (filler)
loc_0008B690:
    c.edx = R32(c.edi);  // 0008B690 mov edx, [edi]
    LoadSS(c, 1, R32(c.edx));  // 0008B692 movss xmm1, dword ptr [edx]
    c.edx = c.edx + 0x4u;  // 0008B696 add edx, 0x04
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.edi, c.edx);  // 0008B69C mov [edi], edx
    if (fa > fb) {  // 0008B69E jbe 0x0008B6A4
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0008B6A0 mov dl, byte ptr [ecx]
        goto loc_0008B6A6;  // 0008B6A2 jmp 0x0008B6A6
    }
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 0008B6A4 mov dl, byte ptr [esi]
loc_0008B6A6:
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0008B6A6 mov byte ptr [eax], dl
    c.edx = R32(c.edi);  // 0008B6A8 mov edx, [edi]
    LoadSS(c, 1, R32(c.edx));  // 0008B6AA movss xmm1, dword ptr [edx]
    c.eax = c.eax + 1u;  // 0008B6AE inc eax
    c.ecx = c.ecx + 1u;  // 0008B6AF inc ecx
    c.edx = c.edx + 0x4u;  // 0008B6B0 add edx, 0x04
    c.esi = c.esi + 1u;  // 0008B6B3 inc esi
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.edi, c.edx);  // 0008B6B7 mov [edi], edx
    if (fa > fb) {  // 0008B6B9 jbe 0x0008B6BF
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0008B6BB mov dl, byte ptr [ecx]
        goto loc_0008B6C1;  // 0008B6BD jmp 0x0008B6C1
    }
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 0008B6BF mov dl, byte ptr [esi]
loc_0008B6C1:
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0008B6C1 mov byte ptr [eax], dl
    c.edx = R32(c.edi);  // 0008B6C3 mov edx, [edi]
    LoadSS(c, 1, R32(c.edx));  // 0008B6C5 movss xmm1, dword ptr [edx]
    c.eax = c.eax + 1u;  // 0008B6C9 inc eax
    c.ecx = c.ecx + 1u;  // 0008B6CA inc ecx
    c.edx = c.edx + 0x4u;  // 0008B6CB add edx, 0x04
    c.esi = c.esi + 1u;  // 0008B6CE inc esi
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.edi, c.edx);  // 0008B6D2 mov [edi], edx
    if (fa > fb) {  // 0008B6D4 jbe 0x0008B6DA
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0008B6D6 mov dl, byte ptr [ecx]
        goto loc_0008B6DC;  // 0008B6D8 jmp 0x0008B6DC
    }
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 0008B6DA mov dl, byte ptr [esi]
loc_0008B6DC:
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0008B6DC mov byte ptr [eax], dl
    c.edx = R32(c.edi);  // 0008B6DE mov edx, [edi]
    LoadSS(c, 1, R32(c.edx));  // 0008B6E0 movss xmm1, dword ptr [edx]
    c.eax = c.eax + 1u;  // 0008B6E4 inc eax
    c.ecx = c.ecx + 1u;  // 0008B6E5 inc ecx
    c.edx = c.edx + 0x4u;  // 0008B6E6 add edx, 0x04
    c.esi = c.esi + 1u;  // 0008B6E9 inc esi
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.edi, c.edx);  // 0008B6ED mov [edi], edx
    if (fa > fb) {  // 0008B6EF jbe 0x0008B6F5
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0008B6F1 mov dl, byte ptr [ecx]
        goto loc_0008B6F7;  // 0008B6F3 jmp 0x0008B6F7
    }
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 0008B6F5 mov dl, byte ptr [esi]
loc_0008B6F7:
    c.eax = c.eax + 1u;  // 0008B6F7 inc eax
    W8(c.eax - 0x1u, uint8_t((c.edx & 0xFF)));  // 0008B6F8 mov byte ptr [eax-0x01], dl
    c.ecx = c.ecx + 1u;  // 0008B6FB inc ecx
    c.esi = c.esi + 1u;  // 0008B6FC inc esi
    c.ebp = c.ebp - 1u;  // 0008B6FD dec ebp
    if (c.ebp != 0) goto loc_0008B690;  // 0008B6FE jnz 0x0008B690
    c.edx = R32(c.esp + 0x18u);  // 0008B700 mov edx, [esp+0x18]
loc_0008B704:
    if (int32_t(c.edx) >= int32_t(c.ebx)) goto loc_0008B72F;  // 0008B706 jnl 0x0008B72F
    c.ebx = c.ebx - c.edx;  // 0008B708 sub ebx, edx
    c.ebp = c.ebx;  // 0008B70A mov ebp, ebx
    // 0008B70C lea esp, [esp] (filler)
loc_0008B710:
    c.edx = R32(c.edi);  // 0008B710 mov edx, [edi]
    LoadSS(c, 1, R32(c.edx));  // 0008B712 movss xmm1, dword ptr [edx]
    c.edx = c.edx + 0x4u;  // 0008B716 add edx, 0x04
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.edi, c.edx);  // 0008B71C mov [edi], edx
    if (fa > fb) {  // 0008B71E jbe 0x0008B724
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0008B720 mov dl, byte ptr [ecx]
        goto loc_0008B726;  // 0008B722 jmp 0x0008B726
    }
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 0008B724 mov dl, byte ptr [esi]
loc_0008B726:
    c.eax = c.eax + 1u;  // 0008B726 inc eax
    W8(c.eax - 0x1u, uint8_t((c.edx & 0xFF)));  // 0008B727 mov byte ptr [eax-0x01], dl
    c.ecx = c.ecx + 1u;  // 0008B72A inc ecx
    c.esi = c.esi + 1u;  // 0008B72B inc esi
    c.ebp = c.ebp - 1u;  // 0008B72C dec ebp
    if (c.ebp != 0) goto loc_0008B710;  // 0008B72D jnz 0x0008B710
loc_0008B72F:
    c.edi = Pop(c);  // 0008B72F pop edi
    c.esi = Pop(c);  // 0008B730 pop esi
    c.ebp = Pop(c);  // 0008B731 pop ebp
    c.ebx = Pop(c);  // 0008B732 pop ebx
    return Ret(c, 0x14);  // 0008B733 ret 0x14
}

// NAL_Byte_Blend_0008B740 (0008B740)
// the byte channel blends (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count bytes a * (1 - t)
// + b * t (x87, the byte loaded through the count's or dst's argument slot), plus 0.5 when rounded, to int by _ftol
// (at the game's esp, `pushes` below the entry) into dst. The weighted ones take t from the weights' cursor (on by 4
// per byte) and count down in the count's slot. The plain ones keep 1 - t (SSE) in xmm0 and a local. eax as the game
// leaves it
void NAL_Byte_Blend_0008B740(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0008B740 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 0008B741 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0008B749 subss xmm0, [esp+0x18]
    Push(c, c.ebp);  // 0008B74F push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0008B750 mov ebp, [esp+0x0C]
    ua = c.ebp;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0008B756 movss [esp+0x04], xmm0
    if (int32_t(ua) <= 0) goto loc_0008B7A7;  // 0008B75C jle 0x0008B7A7
    Push(c, c.ebx);  // 0008B75E push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0008B75F mov ebx, [esp+0x18]
    Push(c, c.esi);  // 0008B763 push esi
    c.esi = R32(c.esp + 0x18u);  // 0008B764 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0008B768 push edi
    c.edi = R32(c.esp + 0x24u);  // 0008B769 mov edi, [esp+0x24]
    c.edi = c.edi - c.esi;  // 0008B76D sub edi, esi
    c.ebx = c.ebx - c.esi;  // 0008B76F sub ebx, esi
loc_0008B771:
    c.eax = uint32_t(R8(c.ebx + c.esi * 1));  // 0008B771 movzx eax, byte ptr [ebx+esi*1]
    c.ecx = uint32_t(R8(c.edi + c.esi * 1));  // 0008B775 movzx ecx, byte ptr [edi+esi*1]
    W32(c.esp + 0x18u, c.eax);  // 0008B779 mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B77D fild [esp+0x18]
    W32(c.esp + 0x18u, c.ecx);  // 0008B781 mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B785 fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B789 fild [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B78D fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0008B791 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B793 fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x0008B79E);  // 0008B799 call 0x001F0BF4
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0008B79E mov byte ptr [esi], al
    c.esi = c.esi + 1u;  // 0008B7A0 inc esi
    c.ebp = c.ebp - 1u;  // 0008B7A1 dec ebp
    if (c.ebp != 0) goto loc_0008B771;  // 0008B7A2 jnz 0x0008B771
    c.edi = Pop(c);  // 0008B7A4 pop edi
    c.esi = Pop(c);  // 0008B7A5 pop esi
    c.ebx = Pop(c);  // 0008B7A6 pop ebx
loc_0008B7A7:
    c.ebp = Pop(c);  // 0008B7A7 pop ebp
    c.ecx = Pop(c);  // 0008B7A8 pop ecx
    return Ret(c, 0x14);  // 0008B7A9 ret 0x14
}

// NAL_Byte_Blend_0008B7B0 (0008B7B0)
// the byte channel blends (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count bytes a * (1 - t)
// + b * t (x87, the byte loaded through the count's or dst's argument slot), plus 0.5 when rounded, to int by _ftol
// (at the game's esp, `pushes` below the entry) into dst. The weighted ones take t from the weights' cursor (on by 4
// per byte) and count down in the count's slot. The plain ones keep 1 - t (SSE) in xmm0 and a local. eax as the game
// leaves it
void NAL_Byte_Blend_0008B7B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0008B7B0 mov eax, [esp+0x04]
    if (int32_t(c.eax) <= 0) goto loc_0008B822;  // 0008B7B6 jle 0x0008B822
    Push(c, c.ebx);  // 0008B7B8 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0008B7B9 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0008B7BD push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008B7BE mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0008B7C2 push esi
    c.esi = R32(c.esp + 0x14u);  // 0008B7C3 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0008B7C7 push edi
    c.edi = R32(c.esp + 0x24u);  // 0008B7C8 mov edi, [esp+0x24]
    c.ebx = c.ebx - c.esi;  // 0008B7CC sub ebx, esi
    c.ebp = c.ebp - c.esi;  // 0008B7CE sub ebp, esi
    W32(c.esp + 0x14u, c.eax);  // 0008B7D0 mov [esp+0x14], eax
loc_0008B7D4:
    c.eax = R32(c.edi);  // 0008B7D4 mov eax, [edi]
    x87_push(c, double(F(c.eax)));  // 0008B7D6 fld [eax]
    c.eax = c.eax + 0x4u;  // 0008B7D8 add eax, 0x04
    W32(c.edi, c.eax);  // 0008B7DB mov [edi], eax
    c.eax = uint32_t(R8(c.esi + c.ebp * 1));  // 0008B7DD movzx eax, byte ptr [esi+ebp*1]
    c.ecx = uint32_t(R8(c.ebx + c.esi * 1));  // 0008B7E1 movzx ecx, byte ptr [ebx+esi*1]
    W32(c.esp + 0x18u, c.eax);  // 0008B7E5 mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B7E9 fild [esp+0x18]
    W32(c.esp + 0x18u, c.ecx);  // 0008B7ED mov [esp+0x18], ecx
    x87_push(c, double(F(0x83EB20u)));  // 0008B7F1 fld [0x0083EB20]
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s)); }  // 0008B7F7 fsub st0, st2
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 0008B7F9 fmulp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0008B7FB fild [esp+0x18]
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0008B7FF fmul st0, st2
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0008B801 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0008B803 fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x0008B80E);  // 0008B809 call 0x001F0BF4
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0008B80E fstp st0
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0008B810 mov byte ptr [esi], al
    c.eax = R32(c.esp + 0x14u);  // 0008B812 mov eax, [esp+0x14]
    c.esi = c.esi + 1u;  // 0008B816 inc esi
    c.eax = c.eax - 1u;  // 0008B817 dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0008B818 mov [esp+0x14], eax
    if (ua != 0) goto loc_0008B7D4;  // 0008B81C jnz 0x0008B7D4
    c.edi = Pop(c);  // 0008B81E pop edi
    c.esi = Pop(c);  // 0008B81F pop esi
    c.ebp = Pop(c);  // 0008B820 pop ebp
    c.ebx = Pop(c);  // 0008B821 pop ebx
loc_0008B822:
    return Ret(c, 0x14);  // 0008B822 ret 0x14
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00086CB0) { decomp::exact::NAL_AnimTrackBase_DeletingDtor(ctx); }
DECOMP_FUNC(00087CB0) { decomp::exact::NAL_Skeleton_BoneTransform(ctx); }
DECOMP_FUNC(0008B4D0) { decomp::exact::NAL_ChannelClass_Register(ctx); }
DECOMP_FUNC(0008B500) { decomp::exact::NAL_Byte_Blend(ctx); }
DECOMP_FUNC(0008B570) { decomp::exact::NAL_Byte_Blend_0008B570(ctx); }
DECOMP_FUNC(0008B5E0) { decomp::exact::NAL_Byte_BlendNearest(ctx); }
DECOMP_FUNC(0008B650) { decomp::exact::NAL_Byte_BlendNearestWeighted(ctx); }
DECOMP_FUNC(0008B740) { decomp::exact::NAL_Byte_Blend_0008B740(ctx); }
DECOMP_FUNC(0008B7B0) { decomp::exact::NAL_Byte_Blend_0008B7B0(ctx); }
