// anim/nal_codec: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_Trajectory_AccumulateRoot (0008D2D0)
// NAL_Trajectory_AccumulateRoot (and its copy NAL_Trajectory_AccumulateRoot2): unless skipped (the eighth argument's
// byte), the root transform dst (first argument) becomes dst, times the loop transform (seventh) raised to wraps
// (third; its inverse for negative ones), times the inverse of current (second). Done in the game's 16-aligned frame
// (0x1c8 bytes, two saved registers; esp at the return address) with its temporaries where the game has them, and
// the words it leaves on the stack for a later call put there. eax as the game leaves it
void NAL_Trajectory_AccumulateRoot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0008D2D0 push ebp
    c.ebp = c.esp;  // 0008D2D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008D2D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1C8u;  // 0008D2D6 sub esp, 0x1C8
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x24u)));  // 0008D2DC mov al, byte ptr [ebp+0x24]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0008D2E1 push esi
    Push(c, c.edi);  // 0008D2E2 push edi
    if (ua != 0) goto loc_0008D3EA;  // 0008D2E3 jnz 0x0008D3EA
    c.esi = R32(c.ebp + 0x10u);  // 0008D2E9 mov esi, [ebp+0x10]
    c.ecx = R32(c.ebp + 0xCu);  // 0008D2EC mov ecx, [ebp+0x0C]
    c.eax = c.esi;  // 0008D2EF mov eax, esi
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0008D2F1 sub eax, 0x00
    if (ua != ub) {  // 0008D2F4 jz 0x0008D3BF
        c.eax = c.eax - 1u;  // 0008D2FA dec eax
        if (c.eax != 0) {  // 0008D2FB jz 0x0008D38E
            if (int32_t(c.esi) > 0) {  // 0008D303 jle 0x0008D344
                c.eax = c.esp + 0x150u;  // 0008D305 lea eax, [esp+0x150]
                Push(c, c.eax);  // 0008D30C push eax
                CallAt(c, 0x0008D730, 0x0008D312);  // 0008D30D call 0x0008D730
                c.ecx = R32(c.ebp + 0x20u);  // 0008D312 mov ecx, [ebp+0x20]
                Push(c, c.eax);  // 0008D315 push eax
                Push(c, c.esi);  // 0008D316 push esi
                Push(c, c.ecx);  // 0008D317 push ecx
                c.edx = c.esp + 0x5Cu;  // 0008D318 lea edx, [esp+0x5C]
                Push(c, c.edx);  // 0008D31C push edx
                CallAt(c, 0x0008D7E0, 0x0008D322);  // 0008D31D call 0x0008D7E0
                c.edi = R32(c.ebp + 0x8u);  // 0008D322 mov edi, [ebp+0x08]
                Push(c, c.eax);  // 0008D325 push eax
                c.eax = c.esp + 0x124u;  // 0008D326 lea eax, [esp+0x124]
                Push(c, c.edi);  // 0008D32D push edi
                Push(c, c.eax);  // 0008D32E push eax
                CallAt(c, 0x0001CAE0, 0x0008D334);  // 0008D32F call 0x0001CAE0
                c.esp = c.esp + 0x18u;  // 0008D334 add esp, 0x18
                Push(c, c.eax);  // 0008D337 push eax
                c.ecx = c.esp + 0x98u;  // 0008D338 lea ecx, [esp+0x98]
                goto loc_0008D3D8;  // 0008D33F jmp 0x0008D3D8
            }
            c.edx = c.esp + 0x190u;  // 0008D344 lea edx, [esp+0x190]
            Push(c, c.edx);  // 0008D34B push edx
            CallAt(c, 0x0008D730, 0x0008D351);  // 0008D34C call 0x0008D730
            c.ecx = R32(c.ebp + 0x20u);  // 0008D351 mov ecx, [ebp+0x20]
            Push(c, c.eax);  // 0008D354 push eax
            c.eax = c.esp + 0xD4u;  // 0008D355 lea eax, [esp+0xD4]
            Push(c, c.eax);  // 0008D35C push eax
            c.esi = 0u - c.esi;  // 0008D35D neg esi
            Push(c, c.esi);  // 0008D35F push esi
            Push(c, c.ecx);  // 0008D360 push ecx
            c.edx = c.esp + 0x20u;  // 0008D361 lea edx, [esp+0x20]
            Push(c, c.edx);  // 0008D365 push edx
            CallAt(c, 0x0008D7E0, 0x0008D36B);  // 0008D366 call 0x0008D7E0
            c.esp = c.esp + 0xCu;  // 0008D36B add esp, 0x0C
            c.ecx = c.eax;  // 0008D36E mov ecx, eax
            CallAt(c, 0x0008D730, 0x0008D375);  // 0008D370 call 0x0008D730
            c.edi = R32(c.ebp + 0x8u);  // 0008D375 mov edi, [ebp+0x08]
            Push(c, c.eax);  // 0008D378 push eax
            c.eax = c.esp + 0x38u;  // 0008D379 lea eax, [esp+0x38]
            Push(c, c.edi);  // 0008D37D push edi
            Push(c, c.eax);  // 0008D37E push eax
            CallAt(c, 0x0001CAE0, 0x0008D384);  // 0008D37F call 0x0001CAE0
            c.esp = c.esp + 0xCu;  // 0008D384 add esp, 0x0C
            Push(c, c.eax);  // 0008D387 push eax
            c.ecx = c.esp + 0x78u;  // 0008D388 lea ecx, [esp+0x78]
            goto loc_0008D3D8;  // 0008D38C jmp 0x0008D3D8
        }
        c.edx = c.esp + 0xB0u;  // 0008D38E lea edx, [esp+0xB0]
        Push(c, c.edx);  // 0008D395 push edx
        CallAt(c, 0x0008D730, 0x0008D39B);  // 0008D396 call 0x0008D730
        c.edi = R32(c.ebp + 0x8u);  // 0008D39B mov edi, [ebp+0x08]
        Push(c, c.eax);  // 0008D39E push eax
        c.eax = R32(c.ebp + 0x20u);  // 0008D39F mov eax, [ebp+0x20]
        Push(c, c.eax);  // 0008D3A2 push eax
        c.ecx = c.esp + 0xF8u;  // 0008D3A3 lea ecx, [esp+0xF8]
        Push(c, c.edi);  // 0008D3AA push edi
        Push(c, c.ecx);  // 0008D3AB push ecx
        CallAt(c, 0x0001CAE0, 0x0008D3B1);  // 0008D3AC call 0x0001CAE0
        c.esp = c.esp + 0xCu;  // 0008D3B1 add esp, 0x0C
        Push(c, c.eax);  // 0008D3B4 push eax
        c.edx = c.esp + 0x138u;  // 0008D3B5 lea edx, [esp+0x138]
        Push(c, c.edx);  // 0008D3BC push edx
        goto loc_0008D3D9;  // 0008D3BD jmp 0x0008D3D9
    }
    c.eax = c.esp + 0x170u;  // 0008D3BF lea eax, [esp+0x170]
    Push(c, c.eax);  // 0008D3C6 push eax
    CallAt(c, 0x0008D730, 0x0008D3CC);  // 0008D3C7 call 0x0008D730
    c.edi = R32(c.ebp + 0x8u);  // 0008D3CC mov edi, [ebp+0x08]
    Push(c, c.eax);  // 0008D3CF push eax
    Push(c, c.edi);  // 0008D3D0 push edi
    c.ecx = c.esp + 0x1B8u;  // 0008D3D1 lea ecx, [esp+0x1B8]
loc_0008D3D8:
    Push(c, c.ecx);  // 0008D3D8 push ecx
loc_0008D3D9:
    CallAt(c, 0x0001CAE0, 0x0008D3DE);  // 0008D3D9 call 0x0001CAE0
    c.esi = c.eax;  // 0008D3DE mov esi, eax
    c.ecx = 0x8u;  // 0008D3E0 mov ecx, 0x08
    c.esp = c.esp + 0xCu;  // 0008D3E5 add esp, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 0008D3E8 rep movsd
loc_0008D3EA:
    c.edi = Pop(c);  // 0008D3EA pop edi
    c.esi = Pop(c);  // 0008D3EB pop esi
    c.esp = c.ebp;  // 0008D3EC mov esp, ebp
    c.ebp = Pop(c);  // 0008D3EE pop ebp
    return Ret(c);  // 0008D3EF ret
}

// NAL_Packed16EntropyIKSpin_DecodeChannel (0008D510)
// NAL_Packed16EntropyIKSpin_DecodeChannel (cdecl: readers, out, deltas, -, count, stride, -, &block scale, ranges,
// &flag): flag set: the quaternion (out + 8: NAL_QuatReader_DecodeFrames at the readers, scale ranges[4] * block)
// and three position words (out + 0x10/0x12/0x14: NAL_EntropyReader_DecodeShorts at readers + 0x80/0x90/0xa0, scale
// block * ranges[0], ranges[2] and ranges[1]); flag clear: two quaternions (out, out + 8: readers + 0/0x40). Both:
// the word at out + 0x16 from the next reader (+0xb0 / +0x80), scale ranges[3] * block, 5215.1 and 9.6e-5. eax as
// the game leaves it (the last decoder's)
void NAL_Packed16EntropyIKSpin_DecodeChannel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x28u);  // 0008D510 mov eax, [esp+0x28]
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    Push(c, c.ebx);  // 0008D517 push ebx
    c.ebx = R32(c.esp + 0x24u);  // 0008D518 mov ebx, [esp+0x24]
    Push(c, c.ebp);  // 0008D51C push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0008D51D mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0008D521 push esi
    c.esi = R32(c.esp + 0x30u);  // 0008D522 mov esi, [esp+0x30]
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 0008D526 movss xmm0, dword ptr [esi+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 0008D52B mulss xmm0, [ebx]
    Push(c, c.edi);  // 0008D52F push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0008D530 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 0008D534 push edi
    Push(c, c.ecx);  // 0008D535 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0008D536 movss [esp], xmm0
    Push(c, c.ebp);  // 0008D53B push ebp
    if (ua != ub) {  // 0008D53C jz 0x0008D630
        c.ecx = R32(c.esp + 0x34u);  // 0008D542 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x24u);  // 0008D546 mov edx, [esp+0x24]
        Push(c, c.ecx);  // 0008D54A push ecx
        c.ecx = R32(c.esp + 0x24u);  // 0008D54B mov ecx, [esp+0x24]
        c.edx = c.edx + 0x8u;  // 0008D54F add edx, 0x08
        Push(c, c.edx);  // 0008D552 push edx
        CallAt(c, 0x00086280, 0x0008D558);  // 0008D553 call 0x00086280
        c.eax = R32(c.esi + 0x4u);  // 0008D558 mov eax, [esi+0x04]
        c.ecx = R32(c.esi + 0x8u);  // 0008D55B mov ecx, [esi+0x08]
        LoadSS(c, 0, R32(c.ebx));  // 0008D55E movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008D562 mulss xmm0, [esi]
        c.edx = R32(c.esp + 0x28u);  // 0008D566 mov edx, [esp+0x28]
        Push(c, c.edi);  // 0008D56A push edi
        Push(c, c.eax);  // 0008D56B push eax
        c.eax = R32(c.esp + 0x20u);  // 0008D56C mov eax, [esp+0x20]
        Push(c, c.ecx);  // 0008D570 push ecx
        Push(c, c.ecx);  // 0008D571 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 0008D572 mov ecx, [esp+0x24]
        W32(c.esp, c.xmm[0].u[0]);  // 0008D576 movss [esp], xmm0
        Push(c, c.ebp);  // 0008D57B push ebp
        Push(c, c.edx);  // 0008D57C push edx
        c.eax = c.eax + 0x10u;  // 0008D57D add eax, 0x10
        Push(c, c.eax);  // 0008D580 push eax
        c.ecx = c.ecx + 0x80u;  // 0008D581 add ecx, 0x80
        CallAt(c, 0x0008D6B0, 0x0008D58C);  // 0008D587 call 0x0008D6B0
        c.ecx = R32(c.esi + 0x4u);  // 0008D58C mov ecx, [esi+0x04]
        c.edx = R32(c.esi + 0x8u);  // 0008D58F mov edx, [esi+0x08]
        LoadSS(c, 0, R32(c.ebx));  // 0008D592 movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008D596 mulss xmm0, [esi]
        c.eax = R32(c.esp + 0x28u);  // 0008D59A mov eax, [esp+0x28]
        Push(c, c.edi);  // 0008D59E push edi
        Push(c, c.ecx);  // 0008D59F push ecx
        Push(c, c.edx);  // 0008D5A0 push edx
        Push(c, c.ecx);  // 0008D5A1 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0008D5A2 mov ecx, [esp+0x28]
        W32(c.esp, c.xmm[0].u[0]);  // 0008D5A6 movss [esp], xmm0
        Push(c, c.ebp);  // 0008D5AB push ebp
        c.ecx = c.ecx + 0x12u;  // 0008D5AC add ecx, 0x12
        Push(c, c.eax);  // 0008D5AF push eax
        Push(c, c.ecx);  // 0008D5B0 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0008D5B1 mov ecx, [esp+0x30]
        c.ecx = c.ecx + 0x90u;  // 0008D5B5 add ecx, 0x90
        CallAt(c, 0x0008D6B0, 0x0008D5C0);  // 0008D5BB call 0x0008D6B0
        c.edx = R32(c.esi + 0x4u);  // 0008D5C0 mov edx, [esi+0x04]
        c.eax = R32(c.esi + 0x8u);  // 0008D5C3 mov eax, [esi+0x08]
        LoadSS(c, 0, R32(c.ebx));  // 0008D5C6 movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0008D5CA mulss xmm0, [esi]
        Push(c, c.edi);  // 0008D5CE push edi
        Push(c, c.edx);  // 0008D5CF push edx
        c.edx = R32(c.esp + 0x20u);  // 0008D5D0 mov edx, [esp+0x20]
        Push(c, c.eax);  // 0008D5D4 push eax
        Push(c, c.ecx);  // 0008D5D5 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0008D5D6 mov ecx, [esp+0x38]
        W32(c.esp, c.xmm[0].u[0]);  // 0008D5DA movss [esp], xmm0
        Push(c, c.ebp);  // 0008D5DF push ebp
        Push(c, c.ecx);  // 0008D5E0 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0008D5E1 mov ecx, [esp+0x2C]
        c.edx = c.edx + 0x14u;  // 0008D5E5 add edx, 0x14
        Push(c, c.edx);  // 0008D5E8 push edx
        c.ecx = c.ecx + 0xA0u;  // 0008D5E9 add ecx, 0xA0
        CallAt(c, 0x0008D6B0, 0x0008D5F4);  // 0008D5EF call 0x0008D6B0
        LoadSS(c, 0, R32(c.esi + 0xCu));  // 0008D5F4 movss xmm0, dword ptr [esi+0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 0008D5F9 mulss xmm0, [ebx]
        c.eax = R32(c.esp + 0x28u);  // 0008D5FD mov eax, [esp+0x28]
        Push(c, c.edi);  // 0008D601 push edi
        Push(c, 0x38C910A4u);  // 0008D602 push 0x38C910A4
        Push(c, 0x45A2F8E0u);  // 0008D607 push 0x45A2F8E0
        Push(c, c.ecx);  // 0008D60C push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0008D60D mov ecx, [esp+0x28]
        W32(c.esp, c.xmm[0].u[0]);  // 0008D611 movss [esp], xmm0
        Push(c, c.ebp);  // 0008D616 push ebp
        c.ecx = c.ecx + 0x16u;  // 0008D617 add ecx, 0x16
        Push(c, c.eax);  // 0008D61A push eax
        Push(c, c.ecx);  // 0008D61B push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0008D61C mov ecx, [esp+0x30]
        c.ecx = c.ecx + 0xB0u;  // 0008D620 add ecx, 0xB0
        CallAt(c, 0x0008D6B0, 0x0008D62B);  // 0008D626 call 0x0008D6B0
        c.edi = Pop(c);  // 0008D62B pop edi
        c.esi = Pop(c);  // 0008D62C pop esi
        c.ebp = Pop(c);  // 0008D62D pop ebp
        c.ebx = Pop(c);  // 0008D62E pop ebx
        return Ret(c);  // 0008D62F ret
    }
    c.edx = R32(c.esp + 0x34u);  // 0008D630 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x24u);  // 0008D634 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0008D638 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0008D63C push edx
    Push(c, c.eax);  // 0008D63D push eax
    CallAt(c, 0x00086280, 0x0008D643);  // 0008D63E call 0x00086280
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 0008D643 movss xmm0, dword ptr [esi+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 0008D648 mulss xmm0, [ebx]
    c.edx = R32(c.esp + 0x18u);  // 0008D64C mov edx, [esp+0x18]
    Push(c, c.edi);  // 0008D650 push edi
    Push(c, c.ecx);  // 0008D651 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0008D652 mov ecx, [esp+0x30]
    W32(c.esp, c.xmm[0].u[0]);  // 0008D656 movss [esp], xmm0
    Push(c, c.ebp);  // 0008D65B push ebp
    Push(c, c.ecx);  // 0008D65C push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0008D65D mov ecx, [esp+0x24]
    c.edx = c.edx + 0x8u;  // 0008D661 add edx, 0x08
    Push(c, c.edx);  // 0008D664 push edx
    c.ecx = c.ecx + 0x40u;  // 0008D665 add ecx, 0x40
    CallAt(c, 0x00086280, 0x0008D66D);  // 0008D668 call 0x00086280
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 0008D66D movss xmm0, dword ptr [esi+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 0008D672 mulss xmm0, [ebx]
    c.eax = R32(c.esp + 0x28u);  // 0008D676 mov eax, [esp+0x28]
    Push(c, c.edi);  // 0008D67A push edi
    Push(c, 0x38C910A4u);  // 0008D67B push 0x38C910A4
    Push(c, 0x45A2F8E0u);  // 0008D680 push 0x45A2F8E0
    Push(c, c.ecx);  // 0008D685 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0008D686 mov ecx, [esp+0x28]
    W32(c.esp, c.xmm[0].u[0]);  // 0008D68A movss [esp], xmm0
    Push(c, c.ebp);  // 0008D68F push ebp
    c.ecx = c.ecx + 0x16u;  // 0008D690 add ecx, 0x16
    Push(c, c.eax);  // 0008D693 push eax
    Push(c, c.ecx);  // 0008D694 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0008D695 mov ecx, [esp+0x30]
    c.ecx = c.ecx + 0x80u;  // 0008D699 add ecx, 0x80
    CallAt(c, 0x0008D6B0, 0x0008D6A4);  // 0008D69F call 0x0008D6B0
    c.edi = Pop(c);  // 0008D6A4 pop edi
    c.esi = Pop(c);  // 0008D6A5 pop esi
    c.ebp = Pop(c);  // 0008D6A6 pop ebp
    c.ebx = Pop(c);  // 0008D6A7 pop ebx
    return Ret(c);  // 0008D6A8 ret
}

// NAL_EntropyReader_DecodeShorts (0008D6B0)
// NAL_EntropyReader_DecodeShorts: count (third argument) values decoded by the reader (ecx,
// NAL_EntropyReader_DecodeFloats into the floats at the seventh argument, with the fourth), each (value + bias) *
// scale (sixth, fifth) saturated to a short ([0x007c240c] and [0x0083f258]) at dst (first), stride (second) apart
void NAL_EntropyReader_DecodeShorts(X86Context& c) {
    c.edx = R32(c.esp + 0x10u);  // 0008D6B0 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x1Cu);  // 0008D6B4 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0008D6B8 push esi
    c.esi = R32(c.esp + 0x10u);  // 0008D6B9 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0008D6BD push edi
    Push(c, c.edx);  // 0008D6BE push edx
    Push(c, c.esi);  // 0008D6BF push esi
    Push(c, 0x4u);  // 0008D6C0 push 0x04
    Push(c, c.eax);  // 0008D6C2 push eax
    c.edi = c.eax;  // 0008D6C3 mov edi, eax
    CallAt(c, 0x0007CB10, 0x0008D6CA);  // 0008D6C5 call 0x0007CB10
    if (c.esi == 0) goto loc_0008D725;  // 0008D6CC jz 0x0008D725
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0008D6CE movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0008D6D4 movss xmm2, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x10u);  // 0008D6DA mov ecx, [esp+0x10]
    LoadSS(c, 3, R32(0x7C240Cu));  // 0008D6DE movss xmm3, dword ptr [0x007C240C]
    LoadSS(c, 4, R32(0x83F258u));  // 0008D6E6 movss xmm4, dword ptr [0x0083F258]
    c.eax = R32(c.esp + 0xCu);  // 0008D6EE mov eax, [esp+0x0C]
loc_0008D6F2:
    LoadSS(c, 0, R32(c.edi));  // 0008D6F2 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0008D6F6 addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0008D6FA mulss xmm0, xmm2
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 0008D701 jbe 0x0008D70A
        W16(c.eax, uint16_t(0x8001u));  // 0008D703 mov word ptr [eax], 0x8001
        goto loc_0008D71D;  // 0008D708 jmp 0x0008D71D
    }
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 0008D70D jbe 0x0008D716
        W16(c.eax, uint16_t(0x7FFFu));  // 0008D70F mov word ptr [eax], 0x7FFF
        goto loc_0008D71D;  // 0008D714 jmp 0x0008D71D
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008D716 cvttss2si edx, xmm0
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0008D71A mov word ptr [eax], dx
loc_0008D71D:
    c.edi = c.edi + 0x4u;  // 0008D71D add edi, 0x04
    c.eax = c.eax + c.ecx;  // 0008D720 add eax, ecx
    c.esi = c.esi - 1u;  // 0008D722 dec esi
    if (c.esi != 0) goto loc_0008D6F2;  // 0008D723 jnz 0x0008D6F2
loc_0008D725:
    c.edi = Pop(c);  // 0008D725 pop edi
    c.esi = Pop(c);  // 0008D726 pop esi
    return Ret(c, 0x1C);  // 0008D727 ret 0x1C
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008D2D0) { decomp::exact::NAL_Trajectory_AccumulateRoot(ctx); }
DECOMP_FUNC(0008D510) { decomp::exact::NAL_Packed16EntropyIKSpin_DecodeChannel(ctx); }
DECOMP_FUNC(0008D6B0) { decomp::exact::NAL_EntropyReader_DecodeShorts(ctx); }
