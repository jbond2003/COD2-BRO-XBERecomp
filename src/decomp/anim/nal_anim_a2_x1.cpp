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

// NAL_Packed16EntropyIKSpin_Blend (0008D1E0)
// NAL_Packed16EntropyIKSpin_Blend: count (first argument) channels of 0x50 bytes blended by
// NAL_Packed16EntropyIKSpin_Lerp (eax the fourth argument's, ecx the third's, then the second's, t and 1 - t), the
// three cursors moving together; the count's slot counts down. eax as the game leaves it
void NAL_Packed16EntropyIKSpin_Blend(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0008D1E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0008D1E1 mov eax, [esp+0x08]
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EB20u));  // 0008D1E7 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0008D1EF subss xmm0, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 0008D1F5 movss [esp], xmm0
    if (int32_t(ua) <= 0) goto loc_0008D23F;  // 0008D1FA jle 0x0008D23F
    Push(c, c.ebx);  // 0008D1FC push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0008D1FD mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0008D201 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 0008D202 mov ebp, [esp+0x20]
    Push(c, c.esi);  // 0008D206 push esi
    c.esi = R32(c.esp + 0x18u);  // 0008D207 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0008D20B push edi
    c.edi = R32(c.esp + 0x20u);  // 0008D20C mov edi, [esp+0x20]
    W32(c.esp + 0x18u, c.eax);  // 0008D210 mov [esp+0x18], eax
loc_0008D214:
    c.eax = R32(c.esp + 0x10u);  // 0008D214 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0008D218 push eax
    Push(c, c.ebp);  // 0008D219 push ebp
    Push(c, c.esi);  // 0008D21A push esi
    c.eax = c.ebx;  // 0008D21B mov eax, ebx
    c.ecx = c.edi;  // 0008D21D mov ecx, edi
    CallAt(c, 0x0008CC40, 0x0008D224);  // 0008D21F call 0x0008CC40
    c.eax = R32(c.esp + 0x24u);  // 0008D224 mov eax, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0008D228 add esp, 0x0C
    c.esi = c.esi + 0x50u;  // 0008D22B add esi, 0x50
    c.edi = c.edi + 0x50u;  // 0008D22E add edi, 0x50
    c.ebx = c.ebx + 0x50u;  // 0008D231 add ebx, 0x50
    c.eax = c.eax - 1u;  // 0008D234 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0008D235 mov [esp+0x18], eax
    if (ua != 0) goto loc_0008D214;  // 0008D239 jnz 0x0008D214
    c.edi = Pop(c);  // 0008D23B pop edi
    c.esi = Pop(c);  // 0008D23C pop esi
    c.ebp = Pop(c);  // 0008D23D pop ebp
    c.ebx = Pop(c);  // 0008D23E pop ebx
loc_0008D23F:
    c.ecx = Pop(c);  // 0008D23F pop ecx
    return Ret(c, 0x14);  // 0008D240 ret 0x14
}

// NAL_ManagerRelease (0008DCB0)
// NAL_AnimFile_Release, NAL_Manager828_Release, NAL_Skeleton_Release: the item handed back to its manager
void NAL_ManagerRelease(X86Context& c) {
    c.ecx = R32(0x90982Cu);  // 0008DCB0 mov ecx, [0x0090982C]
    c.edx = R32(c.esp + 0x4u);  // 0008DCB6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008DCBA mov eax, [ecx]
    Push(c, 0x0u);  // 0008DCBC push 0x00
    Push(c, 0x0u);  // 0008DCBE push 0x00
    Push(c, c.edx);  // 0008DCC0 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x0008DCC4);  // 0008DCC1 call [eax+0x20]
    return Ret(c);  // 0008DCC4 ret
}

// NAL_GroupedAnimFile_Fixup (0008DD40)
// NAL_GroupedAnimFile_Fixup: the grouped file's skeletons (+0xc names of 0x20 bytes from +0x50) looked up into a
// temporary table; each group (+0x34, offsets from the file, linked at +0) and each of its clips (+8, linked at +4)
// made pointers, the clips given their skeleton (+0x30 from +0x28) and its type's vtable (as NAL_AnimFile_Fixup)
// and set up (their +0xc and +4 virtuals). 1 in al
void NAL_GroupedAnimFile_Fixup(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0008DD40 push ebx
    Push(c, c.ebp);  // 0008DD41 push ebp
    Push(c, c.esi);  // 0008DD42 push esi
    Push(c, c.edi);  // 0008DD43 push edi
    c.edi = R32(c.esp + 0x14u);  // 0008DD44 mov edi, [esp+0x14]
    c.eax = R32(c.edi + 0xCu);  // 0008DD48 mov eax, [edi+0x0C]
    Push(c, 0x0u);  // 0008DD4B push 0x00
    c.eax = c.eax << 2u;  // 0008DD4D shl eax, 0x02
    Push(c, 0x4u);  // 0008DD50 push 0x04
    Push(c, c.eax);  // 0008DD52 push eax
    c.ebx = c.edi + 0x50u;  // 0008DD53 lea ebx, [edi+0x50]
    CallAt(c, 0x00093950, 0x0008DD5B);  // 0008DD56 call 0x00093950
    c.ebp = c.eax;  // 0008DD5B mov ebp, eax
    c.eax = R32(c.edi + 0xCu);  // 0008DD5D mov eax, [edi+0x0C]
    c.esp = c.esp + 0xCu;  // 0008DD60 add esp, 0x0C
    c.esi = 0u;  // 0008DD63 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0008DD8B;  // 0008DD67 jle 0x0008DD8B
    // 0008DD69 lea esp, [esp] (filler)
loc_0008DD70:
    c.ecx = R32(0x909838u);  // 0008DD70 mov ecx, [0x00909838]
    c.edx = R32(c.ecx);  // 0008DD76 mov edx, [ecx]
    Push(c, c.ebx);  // 0008DD78 push ebx
    CallAt(c, R32(c.edx + 0x8u), 0x0008DD7C);  // 0008DD79 call [edx+0x08]
    W32(c.ebp + c.esi * 4, c.eax);  // 0008DD7C mov [ebp+esi*4], eax
    c.eax = R32(c.edi + 0xCu);  // 0008DD80 mov eax, [edi+0x0C]
    c.esi = c.esi + 1u;  // 0008DD83 inc esi
    c.ebx = c.ebx + 0x20u;  // 0008DD84 add ebx, 0x20
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0008DD70;  // 0008DD89 jl 0x0008DD70
loc_0008DD8B:
    c.eax = R32(c.edi + 0x34u);  // 0008DD8B mov eax, [edi+0x34]
    if (c.eax == 0) goto loc_0008DE05;  // 0008DD90 jz 0x0008DE05
    c.eax = c.eax + c.edi;  // 0008DD92 add eax, edi
    ua = c.eax;
    W32(c.edi + 0x34u, c.eax);  // 0008DD94 mov [edi+0x34], eax
    c.edi = c.eax;  // 0008DD97 mov edi, eax
    if (ua == 0) goto loc_0008DE05;  // 0008DD99 jz 0x0008DE05
    goto loc_0008DDA0;  // 0008DD9B jmp 0x0008DDA0
loc_0008DDA0:
    c.eax = R32(c.edi);  // 0008DDA0 mov eax, [edi]
    if (c.eax != 0) {  // 0008DDA4 jz 0x0008DDAA
        c.eax = c.eax + c.edi;  // 0008DDA6 add eax, edi
        W32(c.edi, c.eax);  // 0008DDA8 mov [edi], eax
    }
    c.eax = R32(c.edi + 0x8u);  // 0008DDAA mov eax, [edi+0x08]
    if (c.eax == 0) goto loc_0008DDFF;  // 0008DDAF jz 0x0008DDFF
    c.esi = c.eax + c.edi * 1;  // 0008DDB1 lea esi, [eax+edi*1]
    ua = c.esi;
    W32(c.edi + 0x8u, c.esi);  // 0008DDB6 mov [edi+0x08], esi
    if (ua == 0) goto loc_0008DDFF;  // 0008DDB9 jz 0x0008DDFF
    goto loc_0008DDC0;  // 0008DDBB jmp 0x0008DDC0
loc_0008DDC0:
    c.eax = R32(c.esi + 0x4u);  // 0008DDC0 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0008DDC5 jz 0x0008DDCC
        c.eax = c.eax + c.esi;  // 0008DDC7 add eax, esi
        W32(c.esi + 0x4u, c.eax);  // 0008DDC9 mov [esi+0x04], eax
    }
    c.eax = R32(c.esi + 0x28u);  // 0008DDCC mov eax, [esi+0x28]
    c.eax = R32(c.ebp + c.eax * 4);  // 0008DDCF mov eax, [ebp+eax*4]
    W32(c.esi + 0x30u, c.eax);  // 0008DDD3 mov [esi+0x30], eax
    c.eax = c.eax + 0x28u;  // 0008DDD6 add eax, 0x28
    Push(c, c.eax);  // 0008DDD9 push eax
    c.ecx = 0x903FE0u;  // 0008DDDA mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008DDE4);  // 0008DDDF call 0x00093F10
    c.ecx = R32(c.eax + 0x20u);  // 0008DDE4 mov ecx, [eax+0x20]
    c.eax = R32(c.ecx + 0x28u);  // 0008DDE7 mov eax, [ecx+0x28]
    c.ecx = c.esi;  // 0008DDEA mov ecx, esi
    W32(c.esi, c.eax);  // 0008DDEC mov [esi], eax
    CallAt(c, R32(c.eax + 0xCu), 0x0008DDF1);  // 0008DDEE call [eax+0x0C]
    c.edx = R32(c.esi);  // 0008DDF1 mov edx, [esi]
    c.ecx = c.esi;  // 0008DDF3 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0008DDF8);  // 0008DDF5 call [edx+0x04]
    c.esi = R32(c.esi + 0x4u);  // 0008DDF8 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008DDC0;  // 0008DDFD jnz 0x0008DDC0
loc_0008DDFF:
    c.edi = R32(c.edi);  // 0008DDFF mov edi, [edi]
    if (c.edi != 0) goto loc_0008DDA0;  // 0008DE03 jnz 0x0008DDA0
loc_0008DE05:
    Push(c, c.ebp);  // 0008DE05 push ebp
    CallAt(c, 0x000939B0, 0x0008DE0B);  // 0008DE06 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0008DE0B add esp, 0x04
    c.edi = Pop(c);  // 0008DE0E pop edi
    c.esi = Pop(c);  // 0008DE0F pop esi
    c.ebp = Pop(c);  // 0008DE10 pop ebp
    SetLow8(c.eax, 0x1u);  // 0008DE11 mov al, 0x01
    c.ebx = Pop(c);  // 0008DE13 pop ebx
    return Ret(c);  // 0008DE14 ret
}

// NAL_GroupedAnimFile_ForEachClip (0008DE20)
// NAL_GroupedAnimFile_ForEachClip: each clip of each group of the file (groups at +0x34 linked at +0, clips at the
// group's +8 linked at +4) given its third virtual; eax is the last one's result, the file without any
void NAL_GroupedAnimFile_ForEachClip(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0008DE20 mov eax, [esp+0x04]
    Push(c, c.edi);  // 0008DE24 push edi
    c.edi = R32(c.eax + 0x34u);  // 0008DE25 mov edi, [eax+0x34]
    if (c.edi == 0) goto loc_0008DE4C;  // 0008DE2A jz 0x0008DE4C
    Push(c, c.esi);  // 0008DE2C push esi
    // 0008DE2D lea ecx, [ecx] (filler)
loc_0008DE30:
    c.esi = R32(c.edi + 0x8u);  // 0008DE30 mov esi, [edi+0x08]
    if (c.esi == 0) goto loc_0008DE45;  // 0008DE35 jz 0x0008DE45
loc_0008DE37:
    c.edx = R32(c.esi);  // 0008DE37 mov edx, [esi]
    c.ecx = c.esi;  // 0008DE39 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0008DE3E);  // 0008DE3B call [edx+0x08]
    c.esi = R32(c.esi + 0x4u);  // 0008DE3E mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008DE37;  // 0008DE43 jnz 0x0008DE37
loc_0008DE45:
    c.edi = R32(c.edi);  // 0008DE45 mov edi, [edi]
    if (c.edi != 0) goto loc_0008DE30;  // 0008DE49 jnz 0x0008DE30
    c.esi = Pop(c);  // 0008DE4B pop esi
loc_0008DE4C:
    c.edi = Pop(c);  // 0008DE4C pop edi
    return Ret(c);  // 0008DE4D ret
}

// NAL_ManagerRelease_0008E060 (0008E060)
// NAL_AnimFile_Release, NAL_Manager828_Release, NAL_Skeleton_Release: the item handed back to its manager
void NAL_ManagerRelease_0008E060(X86Context& c) {
    c.ecx = R32(0x909828u);  // 0008E060 mov ecx, [0x00909828]
    c.edx = R32(c.esp + 0x4u);  // 0008E066 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008E06A mov eax, [ecx]
    Push(c, 0x0u);  // 0008E06C push 0x00
    Push(c, 0x0u);  // 0008E06E push 0x00
    Push(c, c.edx);  // 0008E070 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x0008E074);  // 0008E071 call [eax+0x20]
    return Ret(c);  // 0008E074 ret
}

// NAL_FindSkeleton (0008E0D0)
// NAL_FindSkeleton: the skeleton manager's (0x00909838) lookup of name
void NAL_FindSkeleton(X86Context& c) {
    c.ecx = R32(0x909838u);  // 0008E0D0 mov ecx, [0x00909838]
    c.edx = R32(c.esp + 0x4u);  // 0008E0D6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008E0DA mov eax, [ecx]
    Push(c, c.edx);  // 0008E0DC push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008E0E0);  // 0008E0DD call [eax+0x08]
    return Ret(c);  // 0008E0E0 ret
}

// NAL_ManagerRelease_0008E2C0 (0008E2C0)
// NAL_AnimFile_Release, NAL_Manager828_Release, NAL_Skeleton_Release: the item handed back to its manager
void NAL_ManagerRelease_0008E2C0(X86Context& c) {
    c.ecx = R32(0x909838u);  // 0008E2C0 mov ecx, [0x00909838]
    c.edx = R32(c.esp + 0x4u);  // 0008E2C6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008E2CA mov eax, [ecx]
    Push(c, 0x0u);  // 0008E2CC push 0x00
    Push(c, 0x0u);  // 0008E2CE push 0x00
    Push(c, c.edx);  // 0008E2D0 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x0008E2D4);  // 0008E2D1 call [eax+0x20]
    return Ret(c);  // 0008E2D4 ret
}

// NAL_DeletingDtor (0008E330)
// the deleting destructors of NAL_AnimTrack (0x87420), NAL_AnimPlayer (0x8ED50) and NAL_StreamedAnim (0x8E370):
// the destructor, then the free when flags bit 0 is set; self
void NAL_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0008E330 push esi
    c.esi = c.ecx;  // 0008E331 mov esi, ecx
    CallAt(c, 0x0008ED50, 0x0008E338);  // 0008E333 call 0x0008ED50
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0008E33D jz 0x0008E348
        Push(c, c.esi);  // 0008E33F push esi
        CallAt(c, 0x000939B0, 0x0008E345);  // 0008E340 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0008E345 add esp, 0x04
    }
    c.eax = c.esi;  // 0008E348 mov eax, esi
    c.esi = Pop(c);  // 0008E34A pop esi
    return Ret(c, 0x4);  // 0008E34B ret 0x04
}

// NAL_StreamedAnim_RequestNext (0008E560)
// NAL_StreamedAnim_RequestNext: the anim's (ecx) next read: when the pending one (+0x6c, -1 for none) is done
// (0x000c9db0 not 4) the position (+0x5c) moves on by its length (+0x68) and the buffer (+0x79) flips; while the
// buffers are not both in use (+0x78), the next read (0x000caed0 on the file +0x28) of the remaining length
// (+0x44 less the header +0x3c) into the other buffer (+0x48 table), from the start again when the anim loops
// (its clip's +4 flag 2). eax as the game leaves it
void NAL_StreamedAnim_RequestNext(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0008E560 push esi
    c.esi = c.ecx;  // 0008E561 mov esi, ecx
    c.eax = R32(c.esi + 0x6Cu);  // 0008E563 mov eax, [esi+0x6C]
    if (c.eax == 0xFFFFFFFFu) {  // 0008E569 jnz 0x0008E57C
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x79u)));  // 0008E56B mov cl, byte ptr [esi+0x79]
        if ((c.ecx & 0xFF) == uint32_t(R8(c.esi + 0x78u))) goto loc_0008E628;  // 0008E571 jz 0x0008E628
        c.eax = R32(c.esi + 0x5Cu);  // 0008E577 mov eax, [esi+0x5C]
        goto loc_0008E5B2;  // 0008E57A jmp 0x0008E5B2
    }
    Push(c, c.eax);  // 0008E57C push eax
    CallAt(c, 0x000C9DB0, 0x0008E582);  // 0008E57D call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 0008E582 add esp, 0x04
    if (c.eax == 0x4u) goto loc_0008E628;  // 0008E588 jz 0x0008E628
    c.eax = R32(c.esi + 0x68u);  // 0008E58E mov eax, [esi+0x68]
    c.edx = R32(c.esi + 0x5Cu);  // 0008E591 mov edx, [esi+0x5C]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x79u)));  // 0008E594 mov cl, byte ptr [esi+0x79]
    c.edx = c.edx + c.eax;  // 0008E597 add edx, eax
    W32(c.esi + 0x5Cu, c.edx);  // 0008E599 mov [esi+0x5C], edx
    c.eax = c.edx;  // 0008E59C mov eax, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x78u)));  // 0008E59E mov dl, byte ptr [esi+0x78]
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0x1u);  // 0008E5A1 xor cl, 0x01
    ua = (c.ecx & 0xFF); ub = (c.edx & 0xFF);
    W32(c.esi + 0x6Cu, 0xFFFFFFFFu);  // 0008E5A6 mov dword ptr [esi+0x6C], 0xFFFFFFFF
    W8(c.esi + 0x79u, uint8_t((c.ecx & 0xFF)));  // 0008E5AD mov byte ptr [esi+0x79], cl
    if (ua == ub) goto loc_0008E628;  // 0008E5B0 jz 0x0008E628
loc_0008E5B2:
    if (int32_t(c.eax) < int32_t(R32(c.esi + 0x70u))) {  // 0008E5B5 jnl 0x0008E5F0
        c.eax = c.eax - R32(c.esi + 0x3Cu);  // 0008E5B7 sub eax, [esi+0x3C]
        c.ecx = (c.ecx & 0xFF);  // 0008E5BA movzx ecx, cl
        W32(c.esi + c.ecx * 4 + 0x50u, c.eax);  // 0008E5BD mov [esi+ecx*4+0x50], eax
        c.ecx = R32(c.esi + 0x3Cu);  // 0008E5C1 mov ecx, [esi+0x3C]
        c.eax = R32(c.esi + 0x44u);  // 0008E5C4 mov eax, [esi+0x44]
        c.edx = uint32_t(R8(c.esi + 0x79u));  // 0008E5C7 movzx edx, byte ptr [esi+0x79]
        c.eax = c.eax - c.ecx;  // 0008E5CB sub eax, ecx
        Push(c, c.eax);  // 0008E5CD push eax
        W32(c.esi + 0x68u, c.eax);  // 0008E5CE mov [esi+0x68], eax
        c.eax = R32(c.esi + c.edx * 4 + 0x48u);  // 0008E5D1 mov eax, [esi+edx*4+0x48]
        c.edx = R32(c.esi + 0x28u);  // 0008E5D5 mov edx, [esi+0x28]
        c.eax = c.eax + c.ecx;  // 0008E5D8 add eax, ecx
        c.ecx = R32(c.esi + 0x58u);  // 0008E5DA mov ecx, [esi+0x58]
        Push(c, c.eax);  // 0008E5DD push eax
        c.ecx = c.ecx + R32(c.esi + 0x5Cu);  // 0008E5DE add ecx, [esi+0x5C]
        Push(c, c.ecx);  // 0008E5E1 push ecx
        Push(c, c.edx);  // 0008E5E2 push edx
        CallAt(c, 0x000CAED0, 0x0008E5E8);  // 0008E5E3 call 0x000CAED0
        c.esp = c.esp + 0x10u;  // 0008E5E8 add esp, 0x10
        W32(c.esi + 0x6Cu, c.eax);  // 0008E5EB mov [esi+0x6C], eax
        c.esi = Pop(c);  // 0008E5EE pop esi
        return Ret(c);  // 0008E5EF ret
    }
    c.eax = R32(c.esi + 0x4u);  // 0008E5F0 mov eax, [esi+0x04]
    if ((uint32_t(R8(c.eax + 0x4u)) & 0x2u) == 0) goto loc_0008E628;  // 0008E5F7 jz 0x0008E628
    c.eax = 0u;  // 0008E5F9 xor eax, eax
    c.ecx = (c.ecx & 0xFF);  // 0008E5FB movzx ecx, cl
    W32(c.esi + 0x5Cu, c.eax);  // 0008E5FE mov [esi+0x5C], eax
    W32(c.esi + c.ecx * 4 + 0x50u, c.eax);  // 0008E601 mov [esi+ecx*4+0x50], eax
    c.eax = R32(c.esi + 0x44u);  // 0008E605 mov eax, [esi+0x44]
    c.edx = uint32_t(R8(c.esi + 0x79u));  // 0008E608 movzx edx, byte ptr [esi+0x79]
    c.ecx = R32(c.esi + 0x58u);  // 0008E60C mov ecx, [esi+0x58]
    Push(c, c.eax);  // 0008E60F push eax
    W32(c.esi + 0x68u, c.eax);  // 0008E610 mov [esi+0x68], eax
    c.eax = R32(c.esi + c.edx * 4 + 0x48u);  // 0008E613 mov eax, [esi+edx*4+0x48]
    c.edx = R32(c.esi + 0x28u);  // 0008E617 mov edx, [esi+0x28]
    Push(c, c.eax);  // 0008E61A push eax
    Push(c, c.ecx);  // 0008E61B push ecx
    Push(c, c.edx);  // 0008E61C push edx
    CallAt(c, 0x000CAED0, 0x0008E622);  // 0008E61D call 0x000CAED0
    c.esp = c.esp + 0x10u;  // 0008E622 add esp, 0x10
    W32(c.esi + 0x6Cu, c.eax);  // 0008E625 mov [esi+0x6C], eax
loc_0008E628:
    c.esi = Pop(c);  // 0008E628 pop esi
    return Ret(c);  // 0008E629 ret
}

// NAL_InitRegisteredTypes (0008ED30)
// NAL_InitRegisteredTypes: each registered type (the list at 0x00909840, linked at +4) initialised by its first
// virtual; eax is the last one's result, untouched without any
void NAL_InitRegisteredTypes(X86Context& c) {
    Push(c, c.esi);  // 0008ED30 push esi
    c.esi = R32(0x909840u);  // 0008ED31 mov esi, [0x00909840]
    if (c.esi == 0) goto loc_0008ED4D;  // 0008ED39 jz 0x0008ED4D
    goto loc_0008ED40;  // 0008ED3B jmp 0x0008ED40
loc_0008ED40:
    c.eax = R32(c.esi);  // 0008ED40 mov eax, [esi]
    c.ecx = c.esi;  // 0008ED42 mov ecx, esi
    CallAt(c, R32(c.eax), 0x0008ED46);  // 0008ED44 call [eax]
    c.esi = R32(c.esi + 0x4u);  // 0008ED46 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008ED40;  // 0008ED4B jnz 0x0008ED40
loc_0008ED4D:
    c.esi = Pop(c);  // 0008ED4D pop esi
    return Ret(c);  // 0008ED4E ret
}

// NAL_AnimPlayer_Dtor (0008ED50)
// NAL_AnimPlayer_Dtor: the player's (ecx) vtable set; each binding (+8, linked at +0xc) unlinked, its anim (+0)
// given its fourth virtual, its state (+8, if any) deleted, then freed
void NAL_AnimPlayer_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0008ED50 push edi
    c.edi = c.ecx;  // 0008ED51 mov edi, ecx
    c.eax = R32(c.edi + 0x8u);  // 0008ED53 mov eax, [edi+0x08]
    ua = c.eax;
    W32(c.edi, 0x7C3C60u);  // 0008ED58 mov dword ptr [edi], 0x7C3C60
    if (ua == 0) goto loc_0008ED8F;  // 0008ED5E jz 0x0008ED8F
    Push(c, c.esi);  // 0008ED60 push esi
loc_0008ED61:
    c.esi = R32(c.edi + 0x8u);  // 0008ED61 mov esi, [edi+0x08]
    c.eax = R32(c.esi + 0xCu);  // 0008ED64 mov eax, [esi+0x0C]
    W32(c.edi + 0x8u, c.eax);  // 0008ED67 mov [edi+0x08], eax
    c.ecx = R32(c.esi);  // 0008ED6A mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0008ED6C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x0008ED71);  // 0008ED6E call [edx+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0008ED71 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 0008ED76 jz 0x0008ED7E
        c.eax = R32(c.ecx);  // 0008ED78 mov eax, [ecx]
        Push(c, 0x1u);  // 0008ED7A push 0x01
        CallAt(c, R32(c.eax), 0x0008ED7E);  // 0008ED7C call [eax]
    }
    Push(c, c.esi);  // 0008ED7E push esi
    CallAt(c, 0x000939B0, 0x0008ED84);  // 0008ED7F call 0x000939B0
    c.eax = R32(c.edi + 0x8u);  // 0008ED84 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0008ED87 add esp, 0x04
    if (c.eax != 0) goto loc_0008ED61;  // 0008ED8C jnz 0x0008ED61
    c.esi = Pop(c);  // 0008ED8E pop esi
loc_0008ED8F:
    c.edi = Pop(c);  // 0008ED8F pop edi
    return Ret(c);  // 0008ED90 ret
}

// NAL_AnimPlayer_AddBinding (0008EDA0)
// NAL_AnimPlayer_AddBinding: a binding (0x10 bytes: a, b, then two zeros) appended to the player's (ecx) list
// (+8 first, +0xc last, linked at +0xc); the binding
void NAL_AnimPlayer_AddBinding(X86Context& c) {
    Push(c, c.esi);  // 0008EDA0 push esi
    Push(c, 0x0u);  // 0008EDA1 push 0x00
    Push(c, 0x4u);  // 0008EDA3 push 0x04
    Push(c, 0x10u);  // 0008EDA5 push 0x10
    c.esi = c.ecx;  // 0008EDA7 mov esi, ecx
    CallAt(c, 0x00093950, 0x0008EDAE);  // 0008EDA9 call 0x00093950
    c.ecx = R32(c.esp + 0x14u);  // 0008EDAE mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 0008EDB2 mov edx, [esp+0x18]
    W32(c.eax, c.ecx);  // 0008EDB6 mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 0008EDB8 mov [eax+0x04], edx
    W32(c.eax + 0x8u, 0x0u);  // 0008EDBB mov dword ptr [eax+0x08], 0x00
    W32(c.eax + 0xCu, 0x0u);  // 0008EDC2 mov dword ptr [eax+0x0C], 0x00
    c.ecx = R32(c.esi + 0xCu);  // 0008EDC9 mov ecx, [esi+0x0C]
    c.esp = c.esp + 0xCu;  // 0008EDCC add esp, 0x0C
    if (c.ecx != 0) {  // 0008EDD1 jz 0x0008EDDD
        W32(c.ecx + 0xCu, c.eax);  // 0008EDD3 mov [ecx+0x0C], eax
        W32(c.esi + 0xCu, c.eax);  // 0008EDD6 mov [esi+0x0C], eax
        c.esi = Pop(c);  // 0008EDD9 pop esi
        return Ret(c, 0x8);  // 0008EDDA ret 0x08
    }
    W32(c.esi + 0x8u, c.eax);  // 0008EDDD mov [esi+0x08], eax
    W32(c.esi + 0xCu, c.eax);  // 0008EDE0 mov [esi+0x0C], eax
    c.esi = Pop(c);  // 0008EDE3 pop esi
    return Ret(c, 0x8);  // 0008EDE4 ret 0x08
}

// NAL_ClipSetPlayer_Create (0008EE40)
// NAL_ClipSetPlayer_Create: a clip set player (0x20 bytes) for the owner (ecx), NAL_ClipSetPlayer_Init with a and b;
// the player, or 0
void NAL_ClipSetPlayer_Create(X86Context& c) {
    Push(c, c.esi);  // 0008EE40 push esi
    Push(c, 0x0u);  // 0008EE41 push 0x00
    Push(c, 0x4u);  // 0008EE43 push 0x04
    Push(c, 0x20u);  // 0008EE45 push 0x20
    c.esi = c.ecx;  // 0008EE47 mov esi, ecx
    CallAt(c, 0x00093950, 0x0008EE4E);  // 0008EE49 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0008EE4E add esp, 0x0C
    if (c.eax != 0) {  // 0008EE53 jz 0x0008EE6B
        c.ecx = R32(c.esp + 0xCu);  // 0008EE55 mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x8u);  // 0008EE59 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0008EE5D push ecx
        Push(c, c.edx);  // 0008EE5E push edx
        Push(c, c.esi);  // 0008EE5F push esi
        c.ecx = c.eax;  // 0008EE60 mov ecx, eax
        CallAt(c, 0x0008F0D0, 0x0008EE67);  // 0008EE62 call 0x0008F0D0
        c.esi = Pop(c);  // 0008EE67 pop esi
        return Ret(c, 0x8);  // 0008EE68 ret 0x08
    }
    c.eax = 0u;  // 0008EE6B xor eax, eax
    c.esi = Pop(c);  // 0008EE6D pop esi
    return Ret(c, 0x8);  // 0008EE6E ret 0x08
}

// NAL_ClipSetPlayer_Update (0008EE80)
// NAL_ClipSetPlayer_Update: the player (ecx) advanced by dt (the argument): unless its file (+4) loops (flags +4 bit
// 1) and the time (+0x10) is past the file's end (+0x3c), the clip time (+0x14) grows by dt; while it reaches the
// current clip's (+0x18 group's +8) length (+0x38) the bindings (+8, linked at +0xc; a state made by the anim's
// first virtual when missing) are played to the clip's end through the anim's second virtual (state, to, from,
// time, the previous time; fractions of the length, to at most 1), the time moved on, and the next group taken
// (+0, or the first +0x1c when looping; none ends the loop) with the bindings rebound to its clips (states deleted);
// then the rest of dt played the same way. The dt slot ends as the last scale; xmm0-xmm4 and eax as the game leaves
// them
void NAL_ClipSetPlayer_Update(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x14u;  // 0008EE80 sub esp, 0x14
    Push(c, c.edi);  // 0008EE83 push edi
    c.edi = c.ecx;  // 0008EE84 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0008EE86 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0008EE89 mov ecx, [eax+0x04]
    c.ecx = c.ecx >> 1u;  // 0008EE8C shr ecx, 0x01
    if (((c.ecx & 0xFF) & 0x1u) == 0) {  // 0008EE91 jnz 0x0008EEA2
        LoadSS(c, 0, R32(c.edi + 0x10u));  // 0008EE93 movss xmm0, dword ptr [edi+0x10]
        if (c.xmm[0].f[0] >= F(c.eax + 0x3Cu)) goto loc_0008F0C4;  // 0008EE9C jnb 0x0008F0C4
    }
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 0008EEA2 movss xmm0, dword ptr [edi+0x10]
    c.edx = R32(c.edi + 0x18u);  // 0008EEA7 mov edx, [edi+0x18]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0008EEAA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 0008EEB0 movss xmm0, dword ptr [edi+0x14]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0008EEB5 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0008EEBB addss xmm0, [esp+0x1C]
    W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 0008EEC1 movss [edi+0x14], xmm0
    c.eax = R32(c.edx + 0x8u);  // 0008EEC6 mov eax, [edx+0x08]
    LoadSS(c, 2, R32(c.eax + 0x38u));  // 0008EEC9 movss xmm2, dword ptr [eax+0x38]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.ebx);  // 0008EED1 push ebx
    Push(c, c.ebp);  // 0008EED2 push ebp
    Push(c, c.esi);  // 0008EED3 push esi
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0008EED4 movss [esp+0x10], xmm2
    if (!(fa >= fb)) goto loc_0008F042;  // 0008EEDA jb 0x0008F042
loc_0008EEE0:
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 0008EEE0 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0008EEE6 movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(0x83EB20u));  // 0008EEEC movss xmm3, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[2];  // 0008EEF4 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0008EEF7 subss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0008EEFB subss xmm1, xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0008EEFF movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.edi + 0x10u));  // 0008EF05 movss xmm1, dword ptr [edi+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008EF0A addss xmm1, xmm0
    W32(c.edi + 0x10u, c.xmm[1].u[0]);  // 0008EF0E movss [edi+0x10], xmm1
    c.xmm[0] = c.xmm[3];  // 0008EF13 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0008EF16 divss xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0008EF1A movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x14u));  // 0008EF1D mulss xmm1, [edi+0x14]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0008EF25 movss [esp+0x20], xmm3
    if (!(fa > fb)) {  // 0008EF2B jnbe 0x0008EF33
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0008EF2D movss [esp+0x20], xmm1
    }
    c.esi = R32(c.edi + 0x8u);  // 0008EF33 mov esi, [edi+0x08]
    if (c.esi == 0) goto loc_0008EF8F;  // 0008EF38 jz 0x0008EF8F
    c.ebx = R32(c.esp + 0x20u);  // 0008EF3A mov ebx, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0008EF3E mulss xmm0, xmm4
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0008EF42 movss [esp+0x18], xmm0
    c.ebp = R32(c.esp + 0x18u);  // 0008EF48 mov ebp, [esp+0x18]
    // 0008EF4C lea esp, [esp] (filler)
loc_0008EF50:
    c.eax = R32(c.esi + 0x8u);  // 0008EF50 mov eax, [esi+0x08]
    if (c.eax == 0) {  // 0008EF55 jnz 0x0008EF64
        c.ecx = R32(c.esi);  // 0008EF57 mov ecx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0008EF59 mov eax, [esi+0x04]
        c.edx = R32(c.ecx);  // 0008EF5C mov edx, [ecx]
        Push(c, c.eax);  // 0008EF5E push eax
        CallAt(c, R32(c.edx), 0x0008EF61);  // 0008EF5F call [edx]
        W32(c.esi + 0x8u, c.eax);  // 0008EF61 mov [esi+0x08], eax
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0008EF64 mov eax, [esp+0x1C]
    c.ecx = R32(c.esi);  // 0008EF68 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0008EF6A mov edx, [ecx]
    Push(c, c.eax);  // 0008EF6C push eax
    c.eax = R32(c.edi + 0x10u);  // 0008EF6D mov eax, [edi+0x10]
    Push(c, c.eax);  // 0008EF70 push eax
    c.eax = R32(c.esi + 0x8u);  // 0008EF71 mov eax, [esi+0x08]
    Push(c, c.ebp);  // 0008EF74 push ebp
    Push(c, c.ebx);  // 0008EF75 push ebx
    Push(c, c.eax);  // 0008EF76 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0008EF7A);  // 0008EF77 call [edx+0x04]
    c.esi = R32(c.esi + 0xCu);  // 0008EF7A mov esi, [esi+0x0C]
    if (c.esi != 0) goto loc_0008EF50;  // 0008EF7F jnz 0x0008EF50
    LoadSS(c, 3, R32(0x83EB20u));  // 0008EF81 movss xmm3, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0008EF89 movss xmm2, dword ptr [esp+0x10]
loc_0008EF8F:
    c.eax = R32(c.edi + 0x18u);  // 0008EF8F mov eax, [edi+0x18]
    if (R32(c.eax) != 0x0u) {  // 0008EF95 jz 0x0008EFA9
        LoadSS(c, 0, R32(c.edi + 0x14u));  // 0008EF97 movss xmm0, dword ptr [edi+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0008EF9C subss xmm0, xmm2
        W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 0008EFA0 movss [edi+0x14], xmm0
        c.ecx = R32(c.eax);  // 0008EFA5 mov ecx, [eax]
        goto loc_0008EFCA;  // 0008EFA7 jmp 0x0008EFCA
    }
    c.edx = R32(c.edi + 0x4u);  // 0008EFA9 mov edx, [edi+0x04]
    c.eax = R32(c.edx + 0x4u);  // 0008EFAC mov eax, [edx+0x04]
    c.eax = c.eax >> 1u;  // 0008EFAF shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0008F04A;  // 0008EFB3 jz 0x0008F04A
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 0008EFB9 movss xmm0, dword ptr [edi+0x14]
    c.ecx = R32(c.edi + 0x1Cu);  // 0008EFBE mov ecx, [edi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0008EFC1 subss xmm0, xmm2
    W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 0008EFC5 movss [edi+0x14], xmm0
loc_0008EFCA:
    c.esi = R32(c.edi + 0x8u);  // 0008EFCA mov esi, [edi+0x08]
    ua = c.esi;
    c.xmm[0] = X86Xmm{};  // 0008EFCF xorps xmm0, xmm0
    c.edx = c.ecx;  // 0008EFD2 mov edx, ecx
    W32(c.edi + 0x18u, c.ecx);  // 0008EFD4 mov [edi+0x18], ecx
    c.ebx = R32(c.edx + 0x8u);  // 0008EFD7 mov ebx, [edx+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0008EFDA movss [esp+0x14], xmm0
    if (ua == 0) goto loc_0008F013;  // 0008EFE0 jz 0x0008F013
loc_0008EFE2:
    c.ecx = R32(c.esi + 0x8u);  // 0008EFE2 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 0008EFE7 jz 0x0008EFEF
        c.eax = R32(c.ecx);  // 0008EFE9 mov eax, [ecx]
        Push(c, 0x1u);  // 0008EFEB push 0x01
        CallAt(c, R32(c.eax), 0x0008EFEF);  // 0008EFED call [eax]
    }
    Push(c, c.ebx);  // 0008EFEF push ebx
    W32(c.esi + 0x4u, c.ebx);  // 0008EFF0 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, 0x0u);  // 0008EFF3 mov dword ptr [esi+0x08], 0x00
    CallAt(c, 0x0008D9A0, 0x0008EFFF);  // 0008EFFA call 0x0008D9A0
    c.esi = R32(c.esi + 0xCu);  // 0008EFFF mov esi, [esi+0x0C]
    c.esp = c.esp + 0x4u;  // 0008F002 add esp, 0x04
    ua = c.esi;
    c.ebx = c.eax;  // 0008F007 mov ebx, eax
    if (ua != 0) goto loc_0008EFE2;  // 0008F009 jnz 0x0008EFE2
    LoadSS(c, 3, R32(0x83EB20u));  // 0008F00B movss xmm3, dword ptr [0x0083EB20]
loc_0008F013:
    c.ecx = R32(c.edi + 0x18u);  // 0008F013 mov ecx, [edi+0x18]
    LoadSS(c, 1, R32(c.edi + 0x10u));  // 0008F016 movss xmm1, dword ptr [edi+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 0008F01B mov edx, [ecx+0x08]
    LoadSS(c, 0, R32(c.edx + 0x38u));  // 0008F01E movss xmm0, dword ptr [edx+0x38]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0008F023 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.edi + 0x14u));  // 0008F029 movss xmm1, dword ptr [edi+0x14]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0008F031 movss [esp+0x10], xmm0
    c.xmm[2] = c.xmm[0];  // 0008F037 movaps xmm2, xmm0
    if (fa >= fb) goto loc_0008EEE0;  // 0008F03A jnb 0x0008EEE0
    goto loc_0008F04A;  // 0008F040 jmp 0x0008F04A
loc_0008F042:
    LoadSS(c, 3, R32(0x83EB20u));  // 0008F042 movss xmm3, dword ptr [0x0083EB20]
loc_0008F04A:
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 0008F04A movss xmm0, dword ptr [edi+0x10]
    c.esi = R32(c.edi + 0x8u);  // 0008F04F mov esi, [edi+0x08]
    ua = c.esi;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0008F054 addss xmm0, [esp+0x28]
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 0008F05A movss [edi+0x10], xmm0
    if (ua == 0) goto loc_0008F0C1;  // 0008F05F jz 0x0008F0C1
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];  // 0008F061 divss xmm3, xmm2
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0008F065 movss [esp+0x28], xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x14u));  // 0008F06B mulss xmm3, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0008F071 movss [esp+0x18], xmm3
    c.ebx = R32(c.esp + 0x18u);  // 0008F077 mov ebx, [esp+0x18]
    goto loc_0008F080;  // 0008F07B jmp 0x0008F080
loc_0008F080:
    c.eax = R32(c.esi + 0x8u);  // 0008F080 mov eax, [esi+0x08]
    if (c.eax == 0) {  // 0008F085 jnz 0x0008F094
        c.ecx = R32(c.esi);  // 0008F087 mov ecx, [esi]
        c.edx = R32(c.esi + 0x4u);  // 0008F089 mov edx, [esi+0x04]
        c.eax = R32(c.ecx);  // 0008F08C mov eax, [ecx]
        Push(c, c.edx);  // 0008F08E push edx
        CallAt(c, R32(c.eax), 0x0008F091);  // 0008F08F call [eax]
        W32(c.esi + 0x8u, c.eax);  // 0008F091 mov [esi+0x08], eax
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0008F094 mov edx, [esp+0x1C]
    c.ecx = R32(c.esi);  // 0008F098 mov ecx, [esi]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0008F09A movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x14u));  // 0008F0A0 mulss xmm0, [edi+0x14]
    c.eax = R32(c.ecx);  // 0008F0A5 mov eax, [ecx]
    Push(c, c.edx);  // 0008F0A7 push edx
    c.edx = R32(c.edi + 0x10u);  // 0008F0A8 mov edx, [edi+0x10]
    Push(c, c.edx);  // 0008F0AB push edx
    c.edx = R32(c.esi + 0x8u);  // 0008F0AC mov edx, [esi+0x08]
    Push(c, c.ebx);  // 0008F0AF push ebx
    Push(c, c.ecx);  // 0008F0B0 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0008F0B1 movss [esp], xmm0
    Push(c, c.edx);  // 0008F0B6 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0008F0BA);  // 0008F0B7 call [eax+0x04]
    c.esi = R32(c.esi + 0xCu);  // 0008F0BA mov esi, [esi+0x0C]
    if (c.esi != 0) goto loc_0008F080;  // 0008F0BF jnz 0x0008F080
loc_0008F0C1:
    c.esi = Pop(c);  // 0008F0C1 pop esi
    c.ebp = Pop(c);  // 0008F0C2 pop ebp
    c.ebx = Pop(c);  // 0008F0C3 pop ebx
loc_0008F0C4:
    c.edi = Pop(c);  // 0008F0C4 pop edi
    c.esp = c.esp + 0x14u;  // 0008F0C5 add esp, 0x14
    return Ret(c, 0x4);  // 0008F0C8 ret 0x04
}

// NAL_ClipSetPlayer_Init (0008F0D0)
// NAL_ClipSetPlayer_Init: the player (ecx) for the grouped file's (first argument) first group (+0x34): a binding
// (0x10 bytes: the anim, the clip, two zeros) for each clip (the group's +8, then NAL_PtrField4) the filter (second
// argument, cdecl: file, the clip's name +8, the context third argument) gives an anim for. The player
void NAL_ClipSetPlayer_Init(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 0008F0D0 xorps xmm0, xmm0
    Push(c, c.ebp);  // 0008F0D3 push ebp
    Push(c, c.esi);  // 0008F0D4 push esi
    c.esi = c.ecx;  // 0008F0D5 mov esi, ecx
    c.ecx = R32(c.esp + 0xCu);  // 0008F0D7 mov ecx, [esp+0x0C]
    c.ebp = 0u;  // 0008F0DB xor ebp, ebp
    W32(c.esi + 0x18u, c.ebp);  // 0008F0DD mov [esi+0x18], ebp
    W32(c.esi + 0x4u, c.ecx);  // 0008F0E0 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ebp);  // 0008F0E3 mov [esi+0x08], ebp
    W32(c.esi + 0xCu, c.ebp);  // 0008F0E6 mov [esi+0x0C], ebp
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 0008F0E9 movss [esi+0x10], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0008F0EE movss [esi+0x14], xmm0
    W32(c.esi, 0x7C4160u);  // 0008F0F3 mov dword ptr [esi], 0x7C4160
    c.eax = R32(c.ecx + 0x34u);  // 0008F0F9 mov eax, [ecx+0x34]
    Push(c, c.edi);  // 0008F0FC push edi
    W32(c.esi + 0x1Cu, c.eax);  // 0008F0FD mov [esi+0x1C], eax
    W32(c.esi + 0x18u, c.eax);  // 0008F100 mov [esi+0x18], eax
    c.edi = R32(c.eax + 0x8u);  // 0008F103 mov edi, [eax+0x08]
    if (c.edi == c.ebp) goto loc_0008F162;  // 0008F108 jz 0x0008F162
    Push(c, c.ebx);  // 0008F10A push ebx
    goto loc_0008F111;  // 0008F10B jmp 0x0008F111
loc_0008F10D:
    c.ecx = R32(c.esp + 0x14u);  // 0008F10D mov ecx, [esp+0x14]
loc_0008F111:
    c.eax = R32(c.esp + 0x1Cu);  // 0008F111 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0008F115 push eax
    c.edx = c.edi + 0x8u;  // 0008F116 lea edx, [edi+0x08]
    Push(c, c.edx);  // 0008F119 push edx
    Push(c, c.ecx);  // 0008F11A push ecx
    CallAt(c, R32(c.esp + 0x24u), 0x0008F11F);  // 0008F11B call [esp+0x24]
    c.ebx = c.eax;  // 0008F11F mov ebx, eax
    c.esp = c.esp + 0xCu;  // 0008F121 add esp, 0x0C
    if (c.ebx == c.ebp) goto loc_0008F152;  // 0008F126 jz 0x0008F152
    Push(c, c.ebp);  // 0008F128 push ebp
    Push(c, 0x4u);  // 0008F129 push 0x04
    Push(c, 0x10u);  // 0008F12B push 0x10
    CallAt(c, 0x00093950, 0x0008F132);  // 0008F12D call 0x00093950
    W32(c.eax, c.ebx);  // 0008F132 mov [eax], ebx
    W32(c.eax + 0x4u, c.edi);  // 0008F134 mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebp);  // 0008F137 mov [eax+0x08], ebp
    W32(c.eax + 0xCu, c.ebp);  // 0008F13A mov [eax+0x0C], ebp
    c.ecx = R32(c.esi + 0xCu);  // 0008F13D mov ecx, [esi+0x0C]
    c.esp = c.esp + 0xCu;  // 0008F140 add esp, 0x0C
    if (c.ecx != c.ebp) {  // 0008F145 jz 0x0008F14C
        W32(c.ecx + 0xCu, c.eax);  // 0008F147 mov [ecx+0x0C], eax
        goto loc_0008F14F;  // 0008F14A jmp 0x0008F14F
    }
    W32(c.esi + 0x8u, c.eax);  // 0008F14C mov [esi+0x08], eax
loc_0008F14F:
    W32(c.esi + 0xCu, c.eax);  // 0008F14F mov [esi+0x0C], eax
loc_0008F152:
    Push(c, c.edi);  // 0008F152 push edi
    CallAt(c, 0x0008D9A0, 0x0008F158);  // 0008F153 call 0x0008D9A0
    c.edi = c.eax;  // 0008F158 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0008F15A add esp, 0x04
    if (c.edi != c.ebp) goto loc_0008F10D;  // 0008F15F jnz 0x0008F10D
    c.ebx = Pop(c);  // 0008F161 pop ebx
loc_0008F162:
    c.edi = Pop(c);  // 0008F162 pop edi
    c.eax = c.esi;  // 0008F163 mov eax, esi
    c.esi = Pop(c);  // 0008F165 pop esi
    c.ebp = Pop(c);  // 0008F166 pop ebp
    return Ret(c, 0xC);  // 0008F167 ret 0x0C
}

// NAL_BlockCache_FreeAll (0008F170)
// NAL_BlockCache_FreeAll: each block of the cache's (ecx) list (+8, linked at +8) unlinked and handed to its
// allocator's (+0) free virtual with its size (+0xc)
void NAL_BlockCache_FreeAll(X86Context& c) {
    Push(c, c.esi);  // 0008F170 push esi
    c.esi = c.ecx;  // 0008F171 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0008F173 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0008F19D;  // 0008F178 jz 0x0008F19D
    Push(c, c.edi);  // 0008F17A push edi
    goto loc_0008F180;  // 0008F17B jmp 0x0008F180
loc_0008F180:
    c.eax = R32(c.esi + 0x8u);  // 0008F180 mov eax, [esi+0x08]
    c.ecx = R32(c.eax + 0x8u);  // 0008F183 mov ecx, [eax+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 0008F186 mov [esi+0x08], ecx
    c.edi = R32(c.eax + 0xCu);  // 0008F189 mov edi, [eax+0x0C]
    c.ecx = R32(c.esi);  // 0008F18C mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0008F18E mov edx, [ecx]
    Push(c, c.edi);  // 0008F190 push edi
    Push(c, c.eax);  // 0008F191 push eax
    CallAt(c, R32(c.edx + 0x8u), 0x0008F195);  // 0008F192 call [edx+0x08]
    c.eax = R32(c.esi + 0x8u);  // 0008F195 mov eax, [esi+0x08]
    if (c.eax != 0) goto loc_0008F180;  // 0008F19A jnz 0x0008F180
    c.edi = Pop(c);  // 0008F19C pop edi
loc_0008F19D:
    c.esi = Pop(c);  // 0008F19D pop esi
    return Ret(c);  // 0008F19E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008D1E0) { decomp::exact::NAL_Packed16EntropyIKSpin_Blend(ctx); }
DECOMP_FUNC(0008DCB0) { decomp::exact::NAL_ManagerRelease(ctx); }
DECOMP_FUNC(0008DD40) { decomp::exact::NAL_GroupedAnimFile_Fixup(ctx); }
DECOMP_FUNC(0008DE20) { decomp::exact::NAL_GroupedAnimFile_ForEachClip(ctx); }
DECOMP_FUNC(0008E060) { decomp::exact::NAL_ManagerRelease_0008E060(ctx); }
DECOMP_FUNC(0008E0D0) { decomp::exact::NAL_FindSkeleton(ctx); }
DECOMP_FUNC(0008E2C0) { decomp::exact::NAL_ManagerRelease_0008E2C0(ctx); }
DECOMP_FUNC(0008E330) { decomp::exact::NAL_DeletingDtor(ctx); }
DECOMP_FUNC(0008E560) { decomp::exact::NAL_StreamedAnim_RequestNext(ctx); }
DECOMP_FUNC(0008ED30) { decomp::exact::NAL_InitRegisteredTypes(ctx); }
DECOMP_FUNC(0008ED50) { decomp::exact::NAL_AnimPlayer_Dtor(ctx); }
DECOMP_FUNC(0008EDA0) { decomp::exact::NAL_AnimPlayer_AddBinding(ctx); }
DECOMP_FUNC(0008EE40) { decomp::exact::NAL_ClipSetPlayer_Create(ctx); }
DECOMP_FUNC(0008EE80) { decomp::exact::NAL_ClipSetPlayer_Update(ctx); }
DECOMP_FUNC(0008F0D0) { decomp::exact::NAL_ClipSetPlayer_Init(ctx); }
DECOMP_FUNC(0008F170) { decomp::exact::NAL_BlockCache_FreeAll(ctx); }
