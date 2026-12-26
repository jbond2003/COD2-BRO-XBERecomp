// anim/nal_anim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Anim_InitManagers (0007BAC0)
// Anim_InitManagers: the animation system set up: the first call's pool (0x4000 bytes at 0x009098d0), the four
// managers (file 0x0090982c, clip 0x00909830, 0x00909828, skeleton 0x00909838: 0x14 bytes each, a list from
// 0x001efcc0, 7 and 0), the two registries (0x00903fe0, 0x00903ff4) and the registered types; the block cache
// (0x00903f9c, also 0x00903d78) on the given allocator, or the default one (0x008bb124, 1 MB). eax the allocator
void Anim_InitManagers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007BAC0 push ebx
    CallAt(c, 0x00093A10, 0x0007BAC6);  // 0007BAC1 call 0x00093A10
    c.eax = R32(0x9098C8u);  // 0007BAC6 mov eax, [0x009098C8]
    c.ecx = c.eax;  // 0007BACB mov ecx, eax
    c.eax = c.eax + 1u;  // 0007BACD inc eax
    c.ebx = 0u;  // 0007BACE xor ebx, ebx
    ua = c.ecx;
    W32(0x9098C8u, c.eax);  // 0007BAD2 mov [0x009098C8], eax
    if (ua == 0) {  // 0007BAD7 jnz 0x0007BAEE
        Push(c, c.ebx);  // 0007BAD9 push ebx
        Push(c, 0x10u);  // 0007BADA push 0x10
        Push(c, 0x4000u);  // 0007BADC push 0x4000
        CallAt(c, 0x00093950, 0x0007BAE6);  // 0007BAE1 call 0x00093950
        c.esp = c.esp + 0xCu;  // 0007BAE6 add esp, 0x0C
        W32(0x9098D0u, c.eax);  // 0007BAE9 mov [0x009098D0], eax
    }
    Push(c, c.esi);  // 0007BAEE push esi
    Push(c, c.edi);  // 0007BAEF push edi
    Push(c, c.ebx);  // 0007BAF0 push ebx
    Push(c, 0x4u);  // 0007BAF1 push 0x04
    Push(c, 0x14u);  // 0007BAF3 push 0x14
    W8(0x903E80u, uint8_t((c.ebx & 0xFF)));  // 0007BAF5 mov byte ptr [0x00903E80], bl
    W8(0x903D80u, uint8_t((c.ebx & 0xFF)));  // 0007BAFB mov byte ptr [0x00903D80], bl
    CallAt(c, 0x00093950, 0x0007BB06);  // 0007BB01 call 0x00093950
    c.esi = c.eax;  // 0007BB06 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007BB08 add esp, 0x0C
    ua = c.esi; ub = c.ebx;
    c.edi = 0x7u;  // 0007BB0D mov edi, 0x07
    if (ua != ub) {  // 0007BB12 jz 0x0007BB30
        W32(c.esi, 0x7C2C9Cu);  // 0007BB14 mov dword ptr [esi], 0x7C2C9C
        CallAt(c, 0x001EFCC0, 0x0007BB1F);  // 0007BB1A call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0007BB1F mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.edi);  // 0007BB22 mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.ebx);  // 0007BB25 mov [esi+0x0C], ebx
        W32(0x90982Cu, c.esi);  // 0007BB28 mov [0x0090982C], esi
        goto loc_0007BB36;  // 0007BB2E jmp 0x0007BB36
    }
    W32(0x90982Cu, c.ebx);  // 0007BB30 mov [0x0090982C], ebx
loc_0007BB36:
    Push(c, c.ebx);  // 0007BB36 push ebx
    Push(c, 0x4u);  // 0007BB37 push 0x04
    Push(c, 0x14u);  // 0007BB39 push 0x14
    CallAt(c, 0x00093950, 0x0007BB40);  // 0007BB3B call 0x00093950
    c.esi = c.eax;  // 0007BB40 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007BB42 add esp, 0x0C
    if (c.esi != c.ebx) {  // 0007BB47 jz 0x0007BB65
        W32(c.esi, 0x7C2CE8u);  // 0007BB49 mov dword ptr [esi], 0x7C2CE8
        CallAt(c, 0x001EFCC0, 0x0007BB54);  // 0007BB4F call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0007BB54 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.edi);  // 0007BB57 mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.ebx);  // 0007BB5A mov [esi+0x0C], ebx
        W32(0x909830u, c.esi);  // 0007BB5D mov [0x00909830], esi
        goto loc_0007BB6B;  // 0007BB63 jmp 0x0007BB6B
    }
    W32(0x909830u, c.ebx);  // 0007BB65 mov [0x00909830], ebx
loc_0007BB6B:
    Push(c, c.ebx);  // 0007BB6B push ebx
    Push(c, 0x4u);  // 0007BB6C push 0x04
    Push(c, 0x14u);  // 0007BB6E push 0x14
    CallAt(c, 0x00093950, 0x0007BB75);  // 0007BB70 call 0x00093950
    c.esi = c.eax;  // 0007BB75 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007BB77 add esp, 0x0C
    if (c.esi != c.ebx) {  // 0007BB7C jz 0x0007BB9A
        W32(c.esi, 0x7C2D34u);  // 0007BB7E mov dword ptr [esi], 0x7C2D34
        CallAt(c, 0x001EFCC0, 0x0007BB89);  // 0007BB84 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0007BB89 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.edi);  // 0007BB8C mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.ebx);  // 0007BB8F mov [esi+0x0C], ebx
        W32(0x909828u, c.esi);  // 0007BB92 mov [0x00909828], esi
        goto loc_0007BBA0;  // 0007BB98 jmp 0x0007BBA0
    }
    W32(0x909828u, c.ebx);  // 0007BB9A mov [0x00909828], ebx
loc_0007BBA0:
    Push(c, c.ebx);  // 0007BBA0 push ebx
    Push(c, 0x4u);  // 0007BBA1 push 0x04
    Push(c, 0x14u);  // 0007BBA3 push 0x14
    CallAt(c, 0x00093950, 0x0007BBAA);  // 0007BBA5 call 0x00093950
    c.esi = c.eax;  // 0007BBAA mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007BBAC add esp, 0x0C
    if (c.esi != c.ebx) {  // 0007BBB1 jz 0x0007BBCF
        W32(c.esi, 0x7C2D80u);  // 0007BBB3 mov dword ptr [esi], 0x7C2D80
        CallAt(c, 0x001EFCC0, 0x0007BBBE);  // 0007BBB9 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0007BBBE mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.edi);  // 0007BBC1 mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.ebx);  // 0007BBC4 mov [esi+0x0C], ebx
        W32(0x909838u, c.esi);  // 0007BBC7 mov [0x00909838], esi
        goto loc_0007BBD5;  // 0007BBCD jmp 0x0007BBD5
    }
    W32(0x909838u, c.ebx);  // 0007BBCF mov [0x00909838], ebx
loc_0007BBD5:
    c.ecx = 0x903FE0u;  // 0007BBD5 mov ecx, 0x903FE0
    CallAt(c, 0x00094070, 0x0007BBDF);  // 0007BBDA call 0x00094070
    c.ecx = 0x903FF4u;  // 0007BBDF mov ecx, 0x903FF4
    CallAt(c, 0x00094070, 0x0007BBE9);  // 0007BBE4 call 0x00094070
    CallAt(c, 0x0008ED30, 0x0007BBEE);  // 0007BBE9 call 0x0008ED30
    c.eax = R32(c.esp + 0x10u);  // 0007BBEE mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    c.edi = Pop(c);  // 0007BBF4 pop edi
    c.esi = Pop(c);  // 0007BBF5 pop esi
    if (ua == ub) {  // 0007BBF6 jnz 0x0007BC0D
        W32(0x8BB128u, 0x100000u);  // 0007BBF8 mov dword ptr [0x008BB128], 0x100000
        W32(0x8BB12Cu, c.ebx);  // 0007BC02 mov [0x008BB12C], ebx
        c.eax = 0x8BB124u;  // 0007BC08 mov eax, 0x8BB124
    }
    W32(0x903FA4u, c.ebx);  // 0007BC0D mov [0x00903FA4], ebx
    W32(0x903FA0u, c.ebx);  // 0007BC13 mov [0x00903FA0], ebx
    W32(0x903D78u, c.eax);  // 0007BC19 mov [0x00903D78], eax
    W32(0x903F9Cu, c.eax);  // 0007BC1E mov [0x00903F9C], eax
    c.ebx = Pop(c);  // 0007BC23 pop ebx
    return Ret(c);  // 0007BC24 ret
}

// NAL_Skeleton_Register (0008E130)
// NAL_Skeleton_Register: the skeleton by its name (+8) from the skeleton manager (0x00909838) with its user count
// (+0x48) raised; otherwise this one given the vtable of its type (0x00093f10 of the type registry 0x00903fe0 by
// the type name at +0x28: its +0x20's +0x2c), set up (its +0x10 and +8 virtuals), +0x50 cleared and added to the
// manager. The skeleton
void NAL_Skeleton_Register(X86Context& c) {
    c.ecx = R32(0x909838u);  // 0008E130 mov ecx, [0x00909838]
    c.eax = R32(c.ecx);  // 0008E136 mov eax, [ecx]
    Push(c, c.esi);  // 0008E138 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E139 mov esi, [esp+0x08]
    c.edx = c.esi + 0x8u;  // 0008E13D lea edx, [esi+0x08]
    Push(c, c.edx);  // 0008E140 push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008E144);  // 0008E141 call [eax+0x08]
    if (c.eax != 0) {  // 0008E146 jz 0x0008E14D
        W32(c.eax + 0x48u, R32(c.eax + 0x48u) + 1u);  // 0008E148 inc [eax+0x48]
        c.esi = Pop(c);  // 0008E14B pop esi
        return Ret(c);  // 0008E14C ret
    }
    c.eax = c.esi + 0x28u;  // 0008E14D lea eax, [esi+0x28]
    Push(c, c.eax);  // 0008E150 push eax
    c.ecx = 0x903FE0u;  // 0008E151 mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008E15B);  // 0008E156 call 0x00093F10
    c.ecx = R32(c.eax + 0x20u);  // 0008E15B mov ecx, [eax+0x20]
    c.eax = R32(c.ecx + 0x2Cu);  // 0008E15E mov eax, [ecx+0x2C]
    c.ecx = c.esi;  // 0008E161 mov ecx, esi
    W32(c.esi, c.eax);  // 0008E163 mov [esi], eax
    CallAt(c, R32(c.eax + 0x10u), 0x0008E168);  // 0008E165 call [eax+0x10]
    c.edx = R32(c.esi);  // 0008E168 mov edx, [esi]
    c.ecx = c.esi;  // 0008E16A mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0008E16F);  // 0008E16C call [edx+0x08]
    W32(c.esi + 0x50u, 0x0u);  // 0008E16F mov dword ptr [esi+0x50], 0x00
    c.ecx = R32(0x909838u);  // 0008E176 mov ecx, [0x00909838]
    c.eax = R32(c.ecx);  // 0008E17C mov eax, [ecx]
    Push(c, c.esi);  // 0008E17E push esi
    CallAt(c, R32(c.eax + 0xCu), 0x0008E182);  // 0008E17F call [eax+0x0C]
    c.eax = c.esi;  // 0008E182 mov eax, esi
    c.esi = Pop(c);  // 0008E184 pop esi
    return Ret(c);  // 0008E185 ret
}

// NAL_DeletingDtor (0008E350)
// the deleting destructors of NAL_AnimTrack (0x87420), NAL_AnimPlayer (0x8ED50) and NAL_StreamedAnim (0x8E370):
// the destructor, then the free when flags bit 0 is set; self
void NAL_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0008E350 push esi
    c.esi = c.ecx;  // 0008E351 mov esi, ecx
    CallAt(c, 0x0008E370, 0x0008E358);  // 0008E353 call 0x0008E370
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0008E35D jz 0x0008E368
        Push(c, c.esi);  // 0008E35F push esi
        CallAt(c, 0x000939B0, 0x0008E365);  // 0008E360 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0008E365 add esp, 0x04
    }
    c.eax = c.esi;  // 0008E368 mov eax, esi
    c.esi = Pop(c);  // 0008E36A pop esi
    return Ret(c, 0x4);  // 0008E36B ret 0x04
}

// NAL_StreamedAnim_Dtor (0008E370)
// NAL_StreamedAnim_Dtor: the anim's (ecx) vtable set; each request (+8, linked at +0xc) unlinked, its state (+8,
// if any) deleted and its owner (the state's +0x10) given its third virtual, its anim (+0) its fourth, then freed;
// its buffers (+0x38, +0x48, +4) freed, then the player's destructor
void NAL_StreamedAnim_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0008E370 push edi
    c.edi = c.ecx;  // 0008E371 mov edi, ecx
    c.eax = R32(c.edi + 0x8u);  // 0008E373 mov eax, [edi+0x08]
    ua = c.eax;
    W32(c.edi, 0x7C3C70u);  // 0008E378 mov dword ptr [edi], 0x7C3C70
    if (ua == 0) goto loc_0008E3BF;  // 0008E37E jz 0x0008E3BF
    Push(c, c.ebx);  // 0008E380 push ebx
    Push(c, c.esi);  // 0008E381 push esi
loc_0008E382:
    c.esi = R32(c.edi + 0x8u);  // 0008E382 mov esi, [edi+0x08]
    c.eax = R32(c.esi + 0xCu);  // 0008E385 mov eax, [esi+0x0C]
    W32(c.edi + 0x8u, c.eax);  // 0008E388 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x8u);  // 0008E38B mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 0008E390 jz 0x0008E3A2
        c.edx = R32(c.ecx);  // 0008E392 mov edx, [ecx]
        c.ebx = R32(c.ecx + 0x10u);  // 0008E394 mov ebx, [ecx+0x10]
        Push(c, 0x1u);  // 0008E397 push 0x01
        CallAt(c, R32(c.edx), 0x0008E39B);  // 0008E399 call [edx]
        c.eax = R32(c.ebx);  // 0008E39B mov eax, [ebx]
        c.ecx = c.ebx;  // 0008E39D mov ecx, ebx
        CallAt(c, R32(c.eax + 0x8u), 0x0008E3A2);  // 0008E39F call [eax+0x08]
    }
    c.ecx = R32(c.esi);  // 0008E3A2 mov ecx, [esi]
    if (c.ecx != 0) {  // 0008E3A6 jz 0x0008E3AD
        c.edx = R32(c.ecx);  // 0008E3A8 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x0008E3AD);  // 0008E3AA call [edx+0x0C]
    }
    Push(c, c.esi);  // 0008E3AD push esi
    CallAt(c, 0x000939B0, 0x0008E3B3);  // 0008E3AE call 0x000939B0
    c.eax = R32(c.edi + 0x8u);  // 0008E3B3 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0008E3B6 add esp, 0x04
    if (c.eax != 0) goto loc_0008E382;  // 0008E3BB jnz 0x0008E382
    c.esi = Pop(c);  // 0008E3BD pop esi
    c.ebx = Pop(c);  // 0008E3BE pop ebx
loc_0008E3BF:
    c.eax = R32(c.edi + 0x38u);  // 0008E3BF mov eax, [edi+0x38]
    Push(c, c.eax);  // 0008E3C2 push eax
    CallAt(c, 0x000939B0, 0x0008E3C8);  // 0008E3C3 call 0x000939B0
    c.ecx = R32(c.edi + 0x48u);  // 0008E3C8 mov ecx, [edi+0x48]
    Push(c, c.ecx);  // 0008E3CB push ecx
    CallAt(c, 0x000939B0, 0x0008E3D1);  // 0008E3CC call 0x000939B0
    c.edx = R32(c.edi + 0x4u);  // 0008E3D1 mov edx, [edi+0x04]
    Push(c, c.edx);  // 0008E3D4 push edx
    CallAt(c, 0x000939B0, 0x0008E3DA);  // 0008E3D5 call 0x000939B0
    c.esp = c.esp + 0xCu;  // 0008E3DA add esp, 0x0C
    c.ecx = c.edi;  // 0008E3DD mov ecx, edi
    c.edi = Pop(c);  // 0008E3DF pop edi
    return Jump(c, 0x0008ED50);  // 0008E3E0 jmp 0x0008ED50
}

// NAL_StreamedAnim_Create (0008E3F0)
// NAL_StreamedAnim_Create: a streamed anim (0x7c bytes) for the six arguments, its fields cleared; the anim, or 0
void NAL_StreamedAnim_Create(X86Context& c) {
    Push(c, c.ebx);  // 0008E3F0 push ebx
    c.ebx = 0u;  // 0008E3F1 xor ebx, ebx
    Push(c, c.ebx);  // 0008E3F3 push ebx
    Push(c, 0x4u);  // 0008E3F4 push 0x04
    Push(c, 0x7Cu);  // 0008E3F6 push 0x7C
    CallAt(c, 0x00093950, 0x0008E3FD);  // 0008E3F8 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0008E3FD add esp, 0x0C
    if (c.eax != c.ebx) {  // 0008E402 jz 0x0008E45E
        c.ecx = R32(c.esp + 0x18u);  // 0008E404 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 0008E408 mov edx, [esp+0x1C]
        c.xmm[0] = X86Xmm{};  // 0008E40C xorps xmm0, xmm0
        W32(c.eax + 0x20u, c.ecx);  // 0008E40F mov [eax+0x20], ecx
        c.ecx = R32(c.esp + 0x8u);  // 0008E412 mov ecx, [esp+0x08]
        W32(c.eax + 0x24u, c.edx);  // 0008E416 mov [eax+0x24], edx
        c.edx = R32(c.esp + 0x14u);  // 0008E419 mov edx, [esp+0x14]
        W32(c.eax + 0x28u, c.ecx);  // 0008E41D mov [eax+0x28], ecx
        c.ecx = R32(c.esp + 0xCu);  // 0008E420 mov ecx, [esp+0x0C]
        W32(c.eax + 0x44u, c.edx);  // 0008E424 mov [eax+0x44], edx
        c.edx = R32(c.esp + 0x10u);  // 0008E427 mov edx, [esp+0x10]
        W32(c.eax + 0x4u, c.ebx);  // 0008E42B mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 0008E42E mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebx);  // 0008E431 mov [eax+0x0C], ebx
        W32(c.eax + 0x18u, c.ebx);  // 0008E434 mov [eax+0x18], ebx
        W32(c.eax + 0x1Cu, c.ebx);  // 0008E437 mov [eax+0x1C], ebx
        W32(c.eax + 0x38u, c.ebx);  // 0008E43A mov [eax+0x38], ebx
        W8(c.eax + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0008E43D mov byte ptr [eax+0x78], bl
        W8(c.eax + 0x79u, uint8_t((c.ebx & 0xFF)));  // 0008E440 mov byte ptr [eax+0x79], bl
        W32(c.eax + 0x48u, c.ebx);  // 0008E443 mov [eax+0x48], ebx
        W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0008E446 movss [eax+0x10], xmm0
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0008E44B movss [eax+0x14], xmm0
        W32(c.eax, 0x7C3C70u);  // 0008E450 mov dword ptr [eax], 0x7C3C70
        W32(c.eax + 0x58u, c.ecx);  // 0008E456 mov [eax+0x58], ecx
        W32(c.eax + 0x70u, c.edx);  // 0008E459 mov [eax+0x70], edx
        c.ebx = Pop(c);  // 0008E45C pop ebx
        return Ret(c);  // 0008E45D ret
    }
    c.eax = 0u;  // 0008E45E xor eax, eax
    c.ebx = Pop(c);  // 0008E460 pop ebx
    return Ret(c);  // 0008E461 ret
}

// NAL_StreamedAnim_Setup (0008E480)
// NAL_StreamedAnim_Setup: the anim's (ecx) skeletons (its header +4: +0xc names of 0x20 bytes from +0x50) looked
// up into its table (+0x38); its clip group (+0x18; its +0 into +0x74) made pointers, each clip typed and set up as
// NAL_AnimFile_Fixup does and bound (NAL_AnimPlayer_AddBinding) to the anim its factory (+0x20, cdecl: header,
// name, context +0x24) makes; state 6 (+0x1c). eax as the game leaves it
void NAL_StreamedAnim_Setup(X86Context& c) {
    Push(c, c.ebx);  // 0008E480 push ebx
    Push(c, c.esi);  // 0008E481 push esi
    Push(c, c.edi);  // 0008E482 push edi
    c.edi = c.ecx;  // 0008E483 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0008E485 mov eax, [edi+0x04]
    c.ebx = c.eax + 0x50u;  // 0008E488 lea ebx, [eax+0x50]
    c.eax = R32(c.eax + 0xCu);  // 0008E48B mov eax, [eax+0x0C]
    Push(c, 0x0u);  // 0008E48E push 0x00
    c.eax = c.eax << 2u;  // 0008E490 shl eax, 0x02
    Push(c, 0x4u);  // 0008E493 push 0x04
    Push(c, c.eax);  // 0008E495 push eax
    CallAt(c, 0x00093950, 0x0008E49B);  // 0008E496 call 0x00093950
    c.ecx = R32(c.edi + 0x4u);  // 0008E49B mov ecx, [edi+0x04]
    W32(c.edi + 0x38u, c.eax);  // 0008E49E mov [edi+0x38], eax
    c.eax = R32(c.ecx + 0xCu);  // 0008E4A1 mov eax, [ecx+0x0C]
    c.esp = c.esp + 0xCu;  // 0008E4A4 add esp, 0x0C
    c.esi = 0u;  // 0008E4A7 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0008E4D0;  // 0008E4AB jle 0x0008E4D0
    // 0008E4AD lea ecx, [ecx] (filler)
loc_0008E4B0:
    c.ecx = R32(0x909838u);  // 0008E4B0 mov ecx, [0x00909838]
    c.edx = R32(c.ecx);  // 0008E4B6 mov edx, [ecx]
    Push(c, c.ebx);  // 0008E4B8 push ebx
    CallAt(c, R32(c.edx + 0x8u), 0x0008E4BC);  // 0008E4B9 call [edx+0x08]
    c.ecx = R32(c.edi + 0x38u);  // 0008E4BC mov ecx, [edi+0x38]
    W32(c.ecx + c.esi * 4, c.eax);  // 0008E4BF mov [ecx+esi*4], eax
    c.edx = R32(c.edi + 0x4u);  // 0008E4C2 mov edx, [edi+0x04]
    c.eax = R32(c.edx + 0xCu);  // 0008E4C5 mov eax, [edx+0x0C]
    c.esi = c.esi + 1u;  // 0008E4C8 inc esi
    c.ebx = c.ebx + 0x20u;  // 0008E4C9 add ebx, 0x20
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0008E4B0;  // 0008E4CE jl 0x0008E4B0
loc_0008E4D0:
    c.eax = R32(c.edi + 0x18u);  // 0008E4D0 mov eax, [edi+0x18]
    c.ecx = R32(c.eax);  // 0008E4D3 mov ecx, [eax]
    W32(c.edi + 0x74u, c.ecx);  // 0008E4D5 mov [edi+0x74], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008E4D8 mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_0008E54C;  // 0008E4DD jz 0x0008E54C
    c.ecx = c.ecx + c.eax;  // 0008E4DF add ecx, eax
    W32(c.eax + 0x8u, c.ecx);  // 0008E4E1 mov [eax+0x08], ecx
    c.edx = R32(c.edi + 0x18u);  // 0008E4E4 mov edx, [edi+0x18]
    c.esi = R32(c.edx + 0x8u);  // 0008E4E7 mov esi, [edx+0x08]
    if (c.esi == 0) goto loc_0008E54C;  // 0008E4EC jz 0x0008E54C
    // 0008E4EE mov edi, edi (filler)
loc_0008E4F0:
    c.eax = R32(c.esi + 0x4u);  // 0008E4F0 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0008E4F5 jz 0x0008E4FC
        c.eax = c.eax + c.esi;  // 0008E4F7 add eax, esi
        W32(c.esi + 0x4u, c.eax);  // 0008E4F9 mov [esi+0x04], eax
    }
    c.ecx = R32(c.edi + 0x38u);  // 0008E4FC mov ecx, [edi+0x38]
    c.eax = R32(c.esi + 0x28u);  // 0008E4FF mov eax, [esi+0x28]
    c.eax = R32(c.ecx + c.eax * 4);  // 0008E502 mov eax, [ecx+eax*4]
    W32(c.esi + 0x30u, c.eax);  // 0008E505 mov [esi+0x30], eax
    c.eax = c.eax + 0x28u;  // 0008E508 add eax, 0x28
    Push(c, c.eax);  // 0008E50B push eax
    c.ecx = 0x903FE0u;  // 0008E50C mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008E516);  // 0008E511 call 0x00093F10
    c.edx = R32(c.eax + 0x20u);  // 0008E516 mov edx, [eax+0x20]
    c.eax = R32(c.edx + 0x28u);  // 0008E519 mov eax, [edx+0x28]
    c.ecx = c.esi;  // 0008E51C mov ecx, esi
    W32(c.esi, c.eax);  // 0008E51E mov [esi], eax
    CallAt(c, R32(c.eax + 0xCu), 0x0008E523);  // 0008E520 call [eax+0x0C]
    c.eax = R32(c.esi);  // 0008E523 mov eax, [esi]
    c.ecx = c.esi;  // 0008E525 mov ecx, esi
    CallAt(c, R32(c.eax + 0x4u), 0x0008E52A);  // 0008E527 call [eax+0x04]
    c.ecx = R32(c.edi + 0x24u);  // 0008E52A mov ecx, [edi+0x24]
    c.eax = R32(c.edi + 0x4u);  // 0008E52D mov eax, [edi+0x04]
    Push(c, c.ecx);  // 0008E530 push ecx
    c.edx = c.esi + 0x8u;  // 0008E531 lea edx, [esi+0x08]
    Push(c, c.edx);  // 0008E534 push edx
    Push(c, c.eax);  // 0008E535 push eax
    CallAt(c, R32(c.edi + 0x20u), 0x0008E539);  // 0008E536 call [edi+0x20]
    c.esp = c.esp + 0xCu;  // 0008E539 add esp, 0x0C
    Push(c, c.esi);  // 0008E53C push esi
    Push(c, c.eax);  // 0008E53D push eax
    c.ecx = c.edi;  // 0008E53E mov ecx, edi
    CallAt(c, 0x0008EDA0, 0x0008E545);  // 0008E540 call 0x0008EDA0
    c.esi = R32(c.esi + 0x4u);  // 0008E545 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008E4F0;  // 0008E54A jnz 0x0008E4F0
loc_0008E54C:
    W32(c.edi + 0x1Cu, 0x6u);  // 0008E54C mov dword ptr [edi+0x1C], 0x06
    c.edi = Pop(c);  // 0008E553 pop edi
    c.esi = Pop(c);  // 0008E554 pop esi
    c.ebx = Pop(c);  // 0008E555 pop ebx
    return Ret(c);  // 0008E556 ret
}

// NAL_BlockCache_Free (0008F1A0)
// NAL_BlockCache_Free: the block unlinked from the cache's (ecx) list (prev +4, next +8; the cache's +8 front,
// +4 back), its owner's pointer (+0) cleared, then it and its chained extra pieces (+0x14, linked at +0, sizes at
// +4) handed to the allocator's (+0) free virtual with their sizes (the block's +0xc)
void NAL_BlockCache_Free(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0008F1A0 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.edi);  // 0008F1A6 push edi
    c.edi = c.ecx;  // 0008F1A7 mov edi, ecx
    if (ua == 0) goto loc_0008F20E;  // 0008F1A9 jz 0x0008F20E
    c.ecx = R32(c.eax);  // 0008F1AB mov ecx, [eax]
    if (c.ecx != 0) {  // 0008F1AF jz 0x0008F1B7
        W32(c.ecx, 0x0u);  // 0008F1B1 mov dword ptr [ecx], 0x00
    }
    c.ecx = R32(c.eax + 0x4u);  // 0008F1B7 mov ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0008F1BC jz 0x0008F1C6
        c.edx = R32(c.eax + 0x8u);  // 0008F1BE mov edx, [eax+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 0008F1C1 mov [ecx+0x08], edx
        goto loc_0008F1CC;  // 0008F1C4 jmp 0x0008F1CC
    }
    c.ecx = R32(c.eax + 0x8u);  // 0008F1C6 mov ecx, [eax+0x08]
    W32(c.edi + 0x8u, c.ecx);  // 0008F1C9 mov [edi+0x08], ecx
loc_0008F1CC:
    c.ecx = R32(c.eax + 0x8u);  // 0008F1CC mov ecx, [eax+0x08]
    if (c.ecx != 0) {  // 0008F1D1 jz 0x0008F1DB
        c.edx = R32(c.eax + 0x4u);  // 0008F1D3 mov edx, [eax+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 0008F1D6 mov [ecx+0x04], edx
        goto loc_0008F1E1;  // 0008F1D9 jmp 0x0008F1E1
    }
    c.ecx = R32(c.eax + 0x4u);  // 0008F1DB mov ecx, [eax+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0008F1DE mov [edi+0x04], ecx
loc_0008F1E1:
    c.ecx = R32(c.edi);  // 0008F1E1 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 0008F1E3 mov edx, [ecx]
    Push(c, c.ebx);  // 0008F1E5 push ebx
    c.ebx = R32(c.eax + 0xCu);  // 0008F1E6 mov ebx, [eax+0x0C]
    Push(c, c.esi);  // 0008F1E9 push esi
    c.esi = R32(c.eax + 0x14u);  // 0008F1EA mov esi, [eax+0x14]
    Push(c, c.ebx);  // 0008F1ED push ebx
    Push(c, c.eax);  // 0008F1EE push eax
    CallAt(c, R32(c.edx + 0x8u), 0x0008F1F2);  // 0008F1EF call [edx+0x08]
    ua = c.esi;
    c.eax = c.esi;  // 0008F1F4 mov eax, esi
    if (ua == 0) goto loc_0008F20C;  // 0008F1F6 jz 0x0008F20C
loc_0008F1F8:
    c.ebx = R32(c.eax + 0x4u);  // 0008F1F8 mov ebx, [eax+0x04]
    c.ecx = R32(c.edi);  // 0008F1FB mov ecx, [edi]
    c.edx = R32(c.ecx);  // 0008F1FD mov edx, [ecx]
    c.esi = R32(c.esi);  // 0008F1FF mov esi, [esi]
    Push(c, c.ebx);  // 0008F201 push ebx
    Push(c, c.eax);  // 0008F202 push eax
    CallAt(c, R32(c.edx + 0x8u), 0x0008F206);  // 0008F203 call [edx+0x08]
    ua = c.esi;
    c.eax = c.esi;  // 0008F208 mov eax, esi
    if (ua != 0) goto loc_0008F1F8;  // 0008F20A jnz 0x0008F1F8
loc_0008F20C:
    c.esi = Pop(c);  // 0008F20C pop esi
    c.ebx = Pop(c);  // 0008F20D pop ebx
loc_0008F20E:
    c.edi = Pop(c);  // 0008F20E pop edi
    return Ret(c, 0x4);  // 0008F20F ret 0x04
}

// NAL_BlockCache_Touch (0008F220)
// NAL_BlockCache_Touch: the block moved to the front (+8) of the cache's (ecx) list (prev +4, next +8; +4 the
// back); the block
void NAL_BlockCache_Touch(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0008F220 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_0008F27C;  // 0008F226 jz 0x0008F27C
    if (R32(c.ecx + 0x8u) == c.eax) goto loc_0008F27C;  // 0008F22B jz 0x0008F27C
    c.edx = R32(c.eax + 0x4u);  // 0008F22D mov edx, [eax+0x04]
    ua = c.edx;
    Push(c, c.esi);  // 0008F232 push esi
    if (ua != 0) {  // 0008F233 jz 0x0008F23D
        c.esi = R32(c.eax + 0x8u);  // 0008F235 mov esi, [eax+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0008F238 mov [edx+0x08], esi
        goto loc_0008F243;  // 0008F23B jmp 0x0008F243
    }
    c.edx = R32(c.eax + 0x8u);  // 0008F23D mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0008F240 mov [ecx+0x08], edx
loc_0008F243:
    c.edx = R32(c.eax + 0x8u);  // 0008F243 mov edx, [eax+0x08]
    if (c.edx != 0) {  // 0008F248 jz 0x0008F252
        c.esi = R32(c.eax + 0x4u);  // 0008F24A mov esi, [eax+0x04]
        W32(c.edx + 0x4u, c.esi);  // 0008F24D mov [edx+0x04], esi
        goto loc_0008F258;  // 0008F250 jmp 0x0008F258
    }
    c.edx = R32(c.eax + 0x4u);  // 0008F252 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0008F255 mov [ecx+0x04], edx
loc_0008F258:
    W32(c.eax + 0x4u, 0x0u);  // 0008F258 mov dword ptr [eax+0x04], 0x00
    c.edx = R32(c.ecx + 0x8u);  // 0008F25F mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0008F262 mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 0008F265 mov edx, [ecx+0x08]
    ua = c.edx;
    c.esi = Pop(c);  // 0008F26A pop esi
    if (ua != 0) {  // 0008F26B jz 0x0008F276
        W32(c.edx + 0x4u, c.eax);  // 0008F26D mov [edx+0x04], eax
        W32(c.ecx + 0x8u, c.eax);  // 0008F270 mov [ecx+0x08], eax
        return Ret(c, 0x4);  // 0008F273 ret 0x04
    }
    W32(c.ecx + 0x4u, c.eax);  // 0008F276 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0008F279 mov [ecx+0x08], eax
loc_0008F27C:
    return Ret(c, 0x4);  // 0008F27C ret 0x04
}

// NAL_BlockCache_Alloc (0008F280)
// NAL_BlockCache_Alloc: a block for the clip's frames (first argument: count, frame size table at +4) from the
// last frame down to the first wanted (second argument) at a stride (third): the last frame's block (its size
// +0x20, +0xc) from the allocator's (+0) second virtual for the owner (fourth argument, which gets a pointer back),
// put at the front of the cache (ecx), then the lower frames as pieces chained from its +0x14 (as
// NAL_BlockCache_Extend); the cache's back block is freed while an allocation fails. The first argument's slot keeps
// the chain's last piece. The block
void NAL_BlockCache_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0008F280 push ebx
    Push(c, c.ebp);  // 0008F281 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0008F282 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0008F286 push esi
    c.esi = R32(c.ebp);  // 0008F287 mov esi, [ebp]
    Push(c, c.edi);  // 0008F28A push edi
    c.ebx = c.ecx;  // 0008F28B mov ebx, ecx
    c.esi = c.esi - 1u;  // 0008F28D dec esi
    // 0008F28E mov edi, edi (filler)
loc_0008F290:
    c.edx = R32(c.ebp + 0x4u);  // 0008F290 mov edx, [ebp+0x04]
    c.edx = R32(c.edx + c.esi * 4);  // 0008F293 mov edx, [edx+esi*4]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esp + 0x1Cu)));  // 0008F296 imul edx, [esp+0x1C]
    c.ecx = R32(c.ebx);  // 0008F29B mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 0008F29D mov eax, [ecx]
    c.edx = c.edx + 0x20u;  // 0008F29F add edx, 0x20
    Push(c, c.edx);  // 0008F2A2 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0008F2A6);  // 0008F2A3 call [eax+0x04]
    c.edi = c.eax;  // 0008F2A6 mov edi, eax
    c.ecx = 0u;  // 0008F2A8 xor ecx, ecx
    if (c.edi == c.ecx) {  // 0008F2AC jnz 0x0008F2BB
        c.eax = R32(c.ebx + 0x4u);  // 0008F2AE mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0008F2B1 push eax
        c.ecx = c.ebx;  // 0008F2B2 mov ecx, ebx
        CallAt(c, 0x0008F1A0, 0x0008F2B9);  // 0008F2B4 call 0x0008F1A0
        goto loc_0008F290;  // 0008F2B9 jmp 0x0008F290
    }
    c.edx = R32(c.ebp + 0x4u);  // 0008F2BB mov edx, [ebp+0x04]
    c.eax = R32(c.edx + c.esi * 4);  // 0008F2BE mov eax, [edx+esi*4]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x1Cu)));  // 0008F2C1 imul eax, [esp+0x1C]
    c.eax = c.eax + 0x20u;  // 0008F2C6 add eax, 0x20
    W32(c.edi + 0xCu, c.eax);  // 0008F2C9 mov [edi+0x0C], eax
    c.eax = R32(c.esp + 0x20u);  // 0008F2CC mov eax, [esp+0x20]
    ua = c.eax; ub = c.ecx;
    W32(c.edi, c.eax);  // 0008F2D2 mov [edi], eax
    if (ua != ub) {  // 0008F2D4 jz 0x0008F2D8
        W32(c.eax, c.edi);  // 0008F2D6 mov [eax], edi
    }
    W32(c.edi + 0x4u, c.ecx);  // 0008F2D8 mov [edi+0x04], ecx
    c.edx = R32(c.ebx + 0x8u);  // 0008F2DB mov edx, [ebx+0x08]
    W32(c.edi + 0x8u, c.edx);  // 0008F2DE mov [edi+0x08], edx
    W32(c.edi + 0x10u, 0xFFFFFFFFu);  // 0008F2E1 mov dword ptr [edi+0x10], 0xFFFFFFFF
    W32(c.edi + 0x14u, c.ecx);  // 0008F2E8 mov [edi+0x14], ecx
    c.eax = R32(c.ebx + 0x8u);  // 0008F2EB mov eax, [ebx+0x08]
    if (c.eax != c.ecx) {  // 0008F2F0 jz 0x0008F2F7
        W32(c.eax + 0x4u, c.edi);  // 0008F2F2 mov [eax+0x04], edi
        goto loc_0008F2FA;  // 0008F2F5 jmp 0x0008F2FA
    }
    W32(c.ebx + 0x4u, c.edi);  // 0008F2F7 mov [ebx+0x04], edi
loc_0008F2FA:
    c.eax = R32(c.esp + 0x18u);  // 0008F2FA mov eax, [esp+0x18]
    c.esi = c.esi - 1u;  // 0008F2FE dec esi
    ua = c.esi; ub = c.eax;
    W32(c.ebx + 0x8u, c.edi);  // 0008F301 mov [ebx+0x08], edi
    W32(c.esp + 0x14u, c.ecx);  // 0008F304 mov [esp+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0008F36D;  // 0008F308 jl 0x0008F36D
    // 0008F30A lea ebx, [ebx] (filler)
loc_0008F310:
    c.edx = R32(c.ebp + 0x4u);  // 0008F310 mov edx, [ebp+0x04]
    c.edx = R32(c.edx + c.esi * 4);  // 0008F313 mov edx, [edx+esi*4]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esp + 0x1Cu)));  // 0008F316 imul edx, [esp+0x1C]
    c.ecx = R32(c.ebx);  // 0008F31B mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 0008F31D mov eax, [ecx]
    c.edx = c.edx + 0x10u;  // 0008F31F add edx, 0x10
    Push(c, c.edx);  // 0008F322 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0008F326);  // 0008F323 call [eax+0x04]
    if (c.eax == 0) {  // 0008F328 jnz 0x0008F337
        c.eax = R32(c.ebx + 0x4u);  // 0008F32A mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0008F32D push eax
        c.ecx = c.ebx;  // 0008F32E mov ecx, ebx
        CallAt(c, 0x0008F1A0, 0x0008F335);  // 0008F330 call 0x0008F1A0
        goto loc_0008F310;  // 0008F335 jmp 0x0008F310
    }
    c.ecx = R32(c.ebp + 0x4u);  // 0008F337 mov ecx, [ebp+0x04]
    c.edx = R32(c.ecx + c.esi * 4);  // 0008F33A mov edx, [ecx+esi*4]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esp + 0x1Cu)));  // 0008F33D imul edx, [esp+0x1C]
    c.edx = c.edx + 0x10u;  // 0008F342 add edx, 0x10
    W32(c.eax + 0x4u, c.edx);  // 0008F345 mov [eax+0x04], edx
    c.ecx = R32(c.edi + 0x14u);  // 0008F348 mov ecx, [edi+0x14]
    if (c.ecx == 0) {  // 0008F34D jnz 0x0008F354
        W32(c.edi + 0x14u, c.eax);  // 0008F34F mov [edi+0x14], eax
        goto loc_0008F35A;  // 0008F352 jmp 0x0008F35A
    }
    c.ecx = R32(c.esp + 0x14u);  // 0008F354 mov ecx, [esp+0x14]
    W32(c.ecx, c.eax);  // 0008F358 mov [ecx], eax
loc_0008F35A:
    W32(c.eax, 0x0u);  // 0008F35A mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.eax);  // 0008F360 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x18u);  // 0008F364 mov eax, [esp+0x18]
    c.esi = c.esi - 1u;  // 0008F368 dec esi
    if (int32_t(c.esi) >= int32_t(c.eax)) goto loc_0008F310;  // 0008F36B jnl 0x0008F310
loc_0008F36D:
    c.eax = c.edi;  // 0008F36D mov eax, edi
    c.edi = Pop(c);  // 0008F36F pop edi
    c.esi = Pop(c);  // 0008F370 pop esi
    c.ebp = Pop(c);  // 0008F371 pop ebp
    c.ebx = Pop(c);  // 0008F372 pop ebx
    return Ret(c, 0x10);  // 0008F373 ret 0x10
}

// NAL_BlockCache_Extend (0008F380)
// NAL_BlockCache_Extend: the block (first argument) touched in the cache (ecx), then its chain of extra pieces
// (+0x14, linked at +0) grown downward from the clip's last frame to the first frame wanted (third argument): each
// frame's piece (the frame table, the second argument's +4, times the stride, fourth argument, plus 0x10) from the
// allocator's (+0) second virtual, the cache's back block (+4) freed while that fails. The second argument's slot
// keeps the chain's last piece
void NAL_BlockCache_Extend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0008F380 push ebx
    Push(c, c.ebp);  // 0008F381 push ebp
    Push(c, c.esi);  // 0008F382 push esi
    Push(c, c.edi);  // 0008F383 push edi
    c.edi = R32(c.esp + 0x14u);  // 0008F384 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0008F388 push edi
    c.ebp = c.ecx;  // 0008F389 mov ebp, ecx
    CallAt(c, 0x0008F220, 0x0008F390);  // 0008F38B call 0x0008F220
    c.ebx = R32(c.esp + 0x18u);  // 0008F390 mov ebx, [esp+0x18]
    c.esi = R32(c.ebx);  // 0008F394 mov esi, [ebx]
    c.ecx = R32(c.edi + 0x10u);  // 0008F396 mov ecx, [edi+0x10]
    c.esi = c.esi - 1u;  // 0008F399 dec esi
    c.eax = 0u;  // 0008F39A xor eax, eax
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 0008F39E mov [esp+0x18], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0008F3C9;  // 0008F3A2 jle 0x0008F3C9
    c.edx = R32(c.edi + 0x10u);  // 0008F3A4 mov edx, [edi+0x10]
    c.ecx = c.esi;  // 0008F3A7 mov ecx, esi
    c.ecx = c.ecx - c.edx;  // 0008F3A9 sub ecx, edx
    c.esi = c.esi - c.ecx;  // 0008F3AB sub esi, ecx
    goto loc_0008F3B3;  // 0008F3AD jmp 0x0008F3B3
loc_0008F3AF:
    c.eax = R32(c.esp + 0x18u);  // 0008F3AF mov eax, [esp+0x18]
loc_0008F3B3:
    if (c.eax == 0) {  // 0008F3B5 jnz 0x0008F3C0
        c.eax = R32(c.edi + 0x14u);  // 0008F3B7 mov eax, [edi+0x14]
        W32(c.esp + 0x18u, c.eax);  // 0008F3BA mov [esp+0x18], eax
        goto loc_0008F3C6;  // 0008F3BE jmp 0x0008F3C6
    }
    c.edx = R32(c.eax);  // 0008F3C0 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0008F3C2 mov [esp+0x18], edx
loc_0008F3C6:
    c.ecx = c.ecx - 1u;  // 0008F3C6 dec ecx
    if (c.ecx != 0) goto loc_0008F3AF;  // 0008F3C7 jnz 0x0008F3AF
loc_0008F3C9:
    c.eax = R32(c.esp + 0x1Cu);  // 0008F3C9 mov eax, [esp+0x1C]
    c.esi = c.esi - 1u;  // 0008F3CD dec esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0008F434;  // 0008F3D0 jl 0x0008F434
    c.edi = R32(c.esp + 0x20u);  // 0008F3D2 mov edi, [esp+0x20]
loc_0008F3D6:
    c.edx = R32(c.ebx + 0x4u);  // 0008F3D6 mov edx, [ebx+0x04]
    c.edx = R32(c.edx + c.esi * 4);  // 0008F3D9 mov edx, [edx+esi*4]
    c.ecx = R32(c.ebp);  // 0008F3DC mov ecx, [ebp]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.edi));  // 0008F3DF imul edx, edi
    c.eax = R32(c.ecx);  // 0008F3E2 mov eax, [ecx]
    c.edx = c.edx + 0x10u;  // 0008F3E4 add edx, 0x10
    Push(c, c.edx);  // 0008F3E7 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0008F3EB);  // 0008F3E8 call [eax+0x04]
    if (c.eax == 0) {  // 0008F3ED jnz 0x0008F3FC
        c.eax = R32(c.ebp + 0x4u);  // 0008F3EF mov eax, [ebp+0x04]
        Push(c, c.eax);  // 0008F3F2 push eax
        c.ecx = c.ebp;  // 0008F3F3 mov ecx, ebp
        CallAt(c, 0x0008F1A0, 0x0008F3FA);  // 0008F3F5 call 0x0008F1A0
        goto loc_0008F3D6;  // 0008F3FA jmp 0x0008F3D6
    }
    c.ecx = R32(c.ebx + 0x4u);  // 0008F3FC mov ecx, [ebx+0x04]
    c.edx = R32(c.ecx + c.esi * 4);  // 0008F3FF mov edx, [ecx+esi*4]
    c.ecx = R32(c.esp + 0x14u);  // 0008F402 mov ecx, [esp+0x14]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.edi));  // 0008F406 imul edx, edi
    c.edx = c.edx + 0x10u;  // 0008F409 add edx, 0x10
    W32(c.eax + 0x4u, c.edx);  // 0008F40C mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x14u);  // 0008F40F mov edx, [ecx+0x14]
    if (c.edx == 0) {  // 0008F414 jnz 0x0008F41B
        W32(c.ecx + 0x14u, c.eax);  // 0008F416 mov [ecx+0x14], eax
        goto loc_0008F421;  // 0008F419 jmp 0x0008F421
    }
    c.ecx = R32(c.esp + 0x18u);  // 0008F41B mov ecx, [esp+0x18]
    W32(c.ecx, c.eax);  // 0008F41F mov [ecx], eax
loc_0008F421:
    W32(c.eax, 0x0u);  // 0008F421 mov dword ptr [eax], 0x00
    W32(c.esp + 0x18u, c.eax);  // 0008F427 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0008F42B mov eax, [esp+0x1C]
    c.esi = c.esi - 1u;  // 0008F42F dec esi
    if (int32_t(c.esi) >= int32_t(c.eax)) goto loc_0008F3D6;  // 0008F432 jnl 0x0008F3D6
loc_0008F434:
    c.edi = Pop(c);  // 0008F434 pop edi
    c.esi = Pop(c);  // 0008F435 pop esi
    c.ebp = Pop(c);  // 0008F436 pop ebp
    c.ebx = Pop(c);  // 0008F437 pop ebx
    return Ret(c, 0x10);  // 0008F438 ret 0x10
}

// NAL_SampleOrCopy (002B7D50): with a track (esi): sampled and its looping bit (+0x10, +0x34 bit 1) returned; else
// the state copied and 0 (in: ESI)
void NAL_SampleOrCopy(X86Context& c) {
    if (c.esi != 0) {  // 002B7D52 jz 0x002B7D79
        Push(c, c.edx);  // 002B7D54 push edx
        c.edx = R32(c.esp + 0x10u);  // 002B7D55 mov edx, [esp+0x10]
        Push(c, c.edx);  // 002B7D59 push edx
        Push(c, c.eax);  // 002B7D5A push eax
        c.eax = R32(c.esp + 0x10u);  // 002B7D5B mov eax, [esp+0x10]
        Push(c, c.ecx);  // 002B7D5F push ecx
        c.ecx = R32(c.esp + 0x18u);  // 002B7D60 mov ecx, [esp+0x18]
        Push(c, c.eax);  // 002B7D64 push eax
        Push(c, c.ecx);  // 002B7D65 push ecx
        c.ecx = c.esi;  // 002B7D66 mov ecx, esi
        CallAt(c, 0x000881C0, 0x002B7D6D);  // 002B7D68 call 0x000881C0
        c.edx = R32(c.esi + 0x10u);  // 002B7D6D mov edx, [esi+0x10]
        c.eax = R32(c.edx + 0x34u);  // 002B7D70 mov eax, [edx+0x34]
        c.eax = c.eax >> 1u;  // 002B7D73 shr eax, 0x01
        c.eax = c.eax & 0x1u;  // 002B7D75 and eax, 0x01
        return Ret(c);  // 002B7D78 ret
    }
    Push(c, c.eax);  // 002B7D79 push eax
    CallAt(c, 0x00086E50, 0x002B7D7F);  // 002B7D7A call 0x00086E50
    SetLow8(c.eax, 0u);  // 002B7D7F xor al, al
    return Ret(c);  // 002B7D81 ret
}

// StaticInit_AnimHashStrings (00378830)
// StaticInit_AnimHashStrings: the anim type (0x00903fac, vtable 0x007c23ac) linked in front of the registered types
// (0x00909840) with its name (0x007c2dcc, a name object at +8) and the two type ids (0x00903f98, 0x00903fdc) after
// it; eax, ecx and edx as the game leaves them
void StaticInit_AnimHashStrings(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00378830 sub esp, 0x20
    Push(c, 0x7C2DCCu);  // 00378833 push 0x7C2DCC
    c.ecx = c.esp + 0x4u;  // 00378838 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00378841);  // 0037883C call 0x00011060
    c.eax = R32(0x909840u);  // 00378841 mov eax, [0x00909840]
    c.ecx = R32(c.esp);  // 00378846 mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 00378849 mov edx, [esp+0x04]
    W32(0x903FB0u, c.eax);  // 0037884D mov [0x00903FB0], eax
    c.eax = R32(c.esp + 0x8u);  // 00378852 mov eax, [esp+0x08]
    W32(0x903FB4u, c.ecx);  // 00378856 mov [0x00903FB4], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0037885C mov ecx, [esp+0x0C]
    W32(0x903FB8u, c.edx);  // 00378860 mov [0x00903FB8], edx
    c.edx = R32(c.esp + 0x10u);  // 00378866 mov edx, [esp+0x10]
    W32(0x903FBCu, c.eax);  // 0037886A mov [0x00903FBC], eax
    c.eax = R32(c.esp + 0x14u);  // 0037886F mov eax, [esp+0x14]
    W32(0x903FC0u, c.ecx);  // 00378873 mov [0x00903FC0], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00378879 mov ecx, [esp+0x18]
    W32(0x903FC4u, c.edx);  // 0037887D mov [0x00903FC4], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00378883 mov edx, [esp+0x1C]
    W32(0x903FC8u, c.eax);  // 00378887 mov [0x00903FC8], eax
    c.eax = R32(0x903F98u);  // 0037888C mov eax, [0x00903F98]
    W32(0x903FCCu, c.ecx);  // 00378891 mov [0x00903FCC], ecx
    c.ecx = R32(0x903FDCu);  // 00378897 mov ecx, [0x00903FDC]
    W32(0x909840u, 0x903FACu);  // 0037889D mov dword ptr [0x00909840], 0x903FAC
    W32(0x903FACu, 0x7C23ACu);  // 003788A7 mov dword ptr [0x00903FAC], 0x7C23AC
    W32(0x903FD0u, c.edx);  // 003788B1 mov [0x00903FD0], edx
    W32(0x903FD4u, c.eax);  // 003788B7 mov [0x00903FD4], eax
    W32(0x903FD8u, c.ecx);  // 003788BC mov [0x00903FD8], ecx
    c.esp = c.esp + 0x20u;  // 003788C2 add esp, 0x20
    return Ret(c);  // 003788C5 ret
}

// StaticInit_Vec4_909850 (00378CA0)
// StaticInit_Vec4_909850: the identity transform's constant (0x00909850) set to (0, 0, 0, 1)
void StaticInit_Vec4_909850(X86Context& c) {
    Push(c, c.ebp);  // 00378CA0 push ebp
    c.ebp = c.esp;  // 00378CA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00378CA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00378CA6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EB20u));  // 00378CA9 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00378CB1 movss [esp+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 00378CB7 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00378CBA movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00378CC0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00378CC6 movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 00378CCB movaps xmm0, [esp]
    M128(0x909850u) = c.xmm[0];  // 00378CCF movaps [0x00909850], xmm0
    c.esp = c.ebp;  // 00378CD6 mov esp, ebp
    c.ebp = Pop(c);  // 00378CD8 pop ebp
    return Ret(c);  // 00378CD9 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007BAC0) { decomp::exact::Anim_InitManagers(ctx); }
DECOMP_FUNC(0008E130) { decomp::exact::NAL_Skeleton_Register(ctx); }
DECOMP_FUNC(0008E350) { decomp::exact::NAL_DeletingDtor(ctx); }
DECOMP_FUNC(0008E370) { decomp::exact::NAL_StreamedAnim_Dtor(ctx); }
DECOMP_FUNC(0008E3F0) { decomp::exact::NAL_StreamedAnim_Create(ctx); }
DECOMP_FUNC(0008E480) { decomp::exact::NAL_StreamedAnim_Setup(ctx); }
DECOMP_FUNC(0008F1A0) { decomp::exact::NAL_BlockCache_Free(ctx); }
DECOMP_FUNC(0008F220) { decomp::exact::NAL_BlockCache_Touch(ctx); }
DECOMP_FUNC(0008F280) { decomp::exact::NAL_BlockCache_Alloc(ctx); }
DECOMP_FUNC(0008F380) { decomp::exact::NAL_BlockCache_Extend(ctx); }
DECOMP_FUNC(002B7D50) { decomp::exact::NAL_SampleOrCopy(ctx); }
DECOMP_FUNC(00378830) { decomp::exact::StaticInit_AnimHashStrings(ctx); }
DECOMP_FUNC(00378CA0) { decomp::exact::StaticInit_Vec4_909850(ctx); }
