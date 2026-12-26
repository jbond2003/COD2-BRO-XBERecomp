// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SoundRef_GetParam (0001C340)
// a sound reference's (eax) parameter 0 or 0x1a (SndVoice_GetParam of its voice +4, default 1)
void SoundRef_GetParam(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 0001C340 mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 0001C343 push 0x3F800000
    Push(c, 0x0u);  // 0001C348 push 0x00
    Push(c, c.ecx);  // 0001C34A push ecx
    CallAt(c, 0x000C59B0, 0x0001C350);  // 0001C34B call 0x000C59B0
    c.esp = c.esp + 0xCu;  // 0001C350 add esp, 0x0C
    return Ret(c);  // 0001C353 ret
}

// SndVoice_AllocPools (000C35A0)
// the voice pools carved out of the sound arena (0x90a890 base, 0x90a894 used, 0x90a898 size): the voice and slot
// counts (0x8bd654, 0x8bd658) and two more words set from `counts` when given, then the voice handle table (12 bytes
// a voice, 0x90a8dc), the voices (0xf8, 0x90a8e0), the slot handle table (12 bytes a slot, 0x90a90c), the slots (0xc8,
// 0x90a910) and 16 bytes at 0x90a8a0, after the aligned arena start at 0x90a89c. -1 when the arena is in use already
// or (with an arena) out of room; else the arena's use (0x1f before the allocations: the reserved bytes)
void SndVoice_AllocPools(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90A894u);  // 000C35A0 mov eax, [0x0090A894]
    if (c.eax != 0) {  // 000C35A7 jz 0x000C35AD
        c.eax = c.eax | 0xFFFFFFFFu;  // 000C35A9 or eax, 0xFFFFFFFF
        return Ret(c);  // 000C35AC ret
    }
    c.eax = R32(c.esp + 0x4u);  // 000C35AD mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 000C35B3 push esi
    Push(c, c.edi);  // 000C35B4 push edi
    if (ua != 0) {  // 000C35B5 jz 0x000C35DC
        c.esi = R32(c.eax);  // 000C35B7 mov esi, [eax]
        W32(0x8BD654u, c.esi);  // 000C35B9 mov [0x008BD654], esi
        c.edi = R32(c.eax + 0x4u);  // 000C35BF mov edi, [eax+0x04]
        W32(0x8BD658u, c.edi);  // 000C35C2 mov [0x008BD658], edi
        c.ecx = R32(c.eax + 0x8u);  // 000C35C8 mov ecx, [eax+0x08]
        W32(0x8BD65Cu, c.ecx);  // 000C35CB mov [0x008BD65C], ecx
        c.edx = R32(c.eax + 0xCu);  // 000C35D1 mov edx, [eax+0x0C]
        W32(0x8BD660u, c.edx);  // 000C35D4 mov [0x008BD660], edx
        goto loc_000C35E8;  // 000C35DA jmp 0x000C35E8
    }
    c.edi = R32(0x8BD658u);  // 000C35DC mov edi, [0x008BD658]
    c.esi = R32(0x8BD654u);  // 000C35E2 mov esi, [0x008BD654]
loc_000C35E8:
    Push(c, c.ebx);  // 000C35E8 push ebx
    c.ebx = R32(0x90A890u);  // 000C35E9 mov ebx, [0x0090A890]
    c.eax = c.ebx + 0xFu;  // 000C35EF lea eax, [ebx+0x0F]
    c.eax = c.eax >> 4u;  // 000C35F2 shr eax, 0x04
    c.eax = c.eax << 4u;  // 000C35F5 shl eax, 0x04
    ua = c.ebx;
    c.ecx = 0x1Fu;  // 000C35FA mov ecx, 0x1F
    W32(0x90A894u, c.ecx);  // 000C35FF mov [0x0090A894], ecx
    if (ua == 0) goto loc_000C36BC;  // 000C3605 jz 0x000C36BC
    c.ecx = (R32(0x90A898u) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 000C3611 sbb ecx, ecx
    c.ecx = ~c.ecx;  // 000C3613 not ecx
    c.ecx = c.ecx & c.eax;  // 000C3615 and ecx, eax
    ua = c.ecx;
    W32(0x90A89Cu, c.ecx);  // 000C3619 mov [0x0090A89C], ecx
    if (ua == 0) goto loc_000C36B1;  // 000C361F jz 0x000C36B1
loc_000C3625:
    c.eax = c.esi + c.esi * 2;  // 000C3625 lea eax, [esi+esi*2]
    c.eax = c.eax << 2u;  // 000C3628 shl eax, 0x02
    Push(c, c.eax);  // 000C362B push eax
    c.ecx = 0x8u;  // 000C362C mov ecx, 0x08
    CallAt(c, 0x000C3550, 0x000C3636);  // 000C3631 call 0x000C3550
    c.esp = c.esp + 0x4u;  // 000C3636 add esp, 0x04
    ua = c.eax;
    W32(0x90A8DCu, c.eax);  // 000C363B mov [0x0090A8DC], eax
    if (ua == 0) goto loc_000C36B1;  // 000C3640 jz 0x000C36B1
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0xF8u));  // 000C3642 imul esi, esi, 0xF8
    Push(c, c.esi);  // 000C3648 push esi
    c.ecx = 0x8u;  // 000C3649 mov ecx, 0x08
    CallAt(c, 0x000C3550, 0x000C3653);  // 000C364E call 0x000C3550
    c.esp = c.esp + 0x4u;  // 000C3653 add esp, 0x04
    ua = c.eax;
    W32(0x90A8E0u, c.eax);  // 000C3658 mov [0x0090A8E0], eax
    if (ua == 0) goto loc_000C36B1;  // 000C365D jz 0x000C36B1
    c.ecx = c.edi + c.edi * 2;  // 000C365F lea ecx, [edi+edi*2]
    c.ecx = c.ecx << 2u;  // 000C3662 shl ecx, 0x02
    Push(c, c.ecx);  // 000C3665 push ecx
    c.ecx = 0x8u;  // 000C3666 mov ecx, 0x08
    CallAt(c, 0x000C3550, 0x000C3670);  // 000C366B call 0x000C3550
    c.esp = c.esp + 0x4u;  // 000C3670 add esp, 0x04
    ua = c.eax;
    W32(0x90A90Cu, c.eax);  // 000C3675 mov [0x0090A90C], eax
    if (ua == 0) goto loc_000C36B1;  // 000C367A jz 0x000C36B1
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0xC8u));  // 000C367C imul edi, edi, 0xC8
    Push(c, c.edi);  // 000C3682 push edi
    c.ecx = 0x8u;  // 000C3683 mov ecx, 0x08
    CallAt(c, 0x000C3550, 0x000C368D);  // 000C3688 call 0x000C3550
    c.esp = c.esp + 0x4u;  // 000C368D add esp, 0x04
    ua = c.eax;
    W32(0x90A910u, c.eax);  // 000C3692 mov [0x0090A910], eax
    if (ua == 0) goto loc_000C36B1;  // 000C3697 jz 0x000C36B1
    Push(c, 0x10u);  // 000C3699 push 0x10
    c.ecx = 0x10u;  // 000C369B mov ecx, 0x10
    CallAt(c, 0x000C3550, 0x000C36A5);  // 000C36A0 call 0x000C3550
    c.esp = c.esp + 0x4u;  // 000C36A5 add esp, 0x04
    ua = c.eax;
    W32(0x90A8A0u, c.eax);  // 000C36AA mov [0x0090A8A0], eax
    if (ua != 0) goto loc_000C36CB;  // 000C36AF jnz 0x000C36CB
loc_000C36B1:
    if (c.ebx == 0) goto loc_000C36CB;  // 000C36B3 jz 0x000C36CB
    c.ebx = Pop(c);  // 000C36B5 pop ebx
    c.edi = Pop(c);  // 000C36B6 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C36B7 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000C36BA pop esi
    return Ret(c);  // 000C36BB ret
loc_000C36BC:
    W32(0x90A89Cu, 0x1u);  // 000C36BC mov dword ptr [0x0090A89C], 0x01
    goto loc_000C3625;  // 000C36C6 jmp 0x000C3625
loc_000C36CB:
    c.eax = R32(0x90A894u);  // 000C36CB mov eax, [0x0090A894]
    c.ebx = Pop(c);  // 000C36D0 pop ebx
    c.edi = Pop(c);  // 000C36D1 pop edi
    c.esi = Pop(c);  // 000C36D2 pop esi
    return Ret(c);  // 000C36D3 ret
}

// SndBank_AllocAligned64 (000C37F0)
// 64-byte aligned bank memory (0x93950)
void SndBank_AllocAligned64(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C37F0 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 000C37F4 push 0x00
    Push(c, 0x40u);  // 000C37F6 push 0x40
    Push(c, c.eax);  // 000C37F8 push eax
    CallAt(c, 0x00093950, 0x000C37FE);  // 000C37F9 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000C37FE add esp, 0x0C
    return Ret(c);  // 000C3801 ret
}

// SndVoice_ReleaseHwSlot (000C3F00)
// a voice's hardware slot (+0xd0, a word, -1 for none) released (SndHw_ReleaseSlot) and cleared; eax as the code
// leaves it
void SndVoice_ReleaseHwSlot(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C3F00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C3F04 push eax
    Push(c, 0x90A8B4u);  // 000C3F05 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C3F0F);  // 000C3F0A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C3F0F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C3F4D;  // 000C3F15 jz 0x000C3F4D
    c.ecx = R32(0x90A8E0u);  // 000C3F17 mov ecx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C3F1D imul eax, eax, 0xF8
    c.eax = c.eax + c.ecx;  // 000C3F23 add eax, ecx
    ua = c.eax;
    Push(c, c.esi);  // 000C3F25 push esi
    c.esi = c.eax;  // 000C3F26 mov esi, eax
    if (ua == 0) goto loc_000C3F4C;  // 000C3F28 jz 0x000C3F4C
    SetLow16(c.eax, uint32_t(R16(c.esi + 0xD0u)));  // 000C3F2A mov ax, word ptr [esi+0xD0]
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_000C3F4C;  // 000C3F35 jz 0x000C3F4C
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000C3F37 movsx ecx, ax
    Push(c, c.ecx);  // 000C3F3A push ecx
    CallAt(c, 0x000C8580, 0x000C3F40);  // 000C3F3B call 0x000C8580
    c.esp = c.esp + 0x4u;  // 000C3F40 add esp, 0x04
    W16(c.esi + 0xD0u, uint16_t(0xFFFFu));  // 000C3F43 mov word ptr [esi+0xD0], 0xFFFF
loc_000C3F4C:
    c.esi = Pop(c);  // 000C3F4C pop esi
loc_000C3F4D:
    return Ret(c);  // 000C3F4D ret
}

// SndVoice_Free (000C3F50)
// a voice (by handle) freed: its hardware slot released (SndHw_ReleaseSlot) and its handle given back (0xcb580)
void SndVoice_Free(X86Context& c) {
    Push(c, c.esi);  // 000C3F50 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C3F51 mov esi, [esp+0x08]
    Push(c, c.esi);  // 000C3F55 push esi
    Push(c, 0x90A8B4u);  // 000C3F56 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C3F60);  // 000C3F5B call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C3F60 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C3FA1;  // 000C3F66 jz 0x000C3FA1
    c.edx = R32(0x90A8E0u);  // 000C3F68 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C3F6E imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C3F74 add eax, edx
    if (c.eax == 0) goto loc_000C3FA1;  // 000C3F78 jz 0x000C3FA1
    SetLow16(c.eax, uint32_t(R16(c.eax + 0xD0u)));  // 000C3F7A mov ax, word ptr [eax+0xD0]
    if ((c.eax & 0xFFFF) != 0xFFFFu) {  // 000C3F85 jz 0x000C3F93
        c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000C3F87 movsx eax, ax
        Push(c, c.eax);  // 000C3F8A push eax
        CallAt(c, 0x000C8580, 0x000C3F90);  // 000C3F8B call 0x000C8580
        c.esp = c.esp + 0x4u;  // 000C3F90 add esp, 0x04
    }
    Push(c, c.esi);  // 000C3F93 push esi
    Push(c, 0x90A8B4u);  // 000C3F94 push 0x90A8B4
    CallAt(c, 0x000CB580, 0x000C3F9E);  // 000C3F99 call 0x000CB580
    c.esp = c.esp + 0x8u;  // 000C3F9E add esp, 0x08
loc_000C3FA1:
    c.esi = Pop(c);  // 000C3FA1 pop esi
    return Ret(c);  // 000C3FA2 ret
}

// SndVoice_Queue (000C3FB0)
// a voice (by handle) queued (flag 1 of +0xd6), played (flags 3), its attenuation (+0xf4) cleared; eax the voice, or
// -1 for an unknown handle
void SndVoice_Queue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C3FB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C3FB4 push eax
    Push(c, 0x90A8B4u);  // 000C3FB5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C3FBF);  // 000C3FBA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C3FBF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C3FE0;  // 000C3FC5 jz 0x000C3FE0
    c.edx = R32(0x90A8E0u);  // 000C3FC7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C3FCD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C3FD3 add eax, edx
    if (c.eax == 0) goto loc_000C3FE0;  // 000C3FD7 jz 0x000C3FE0
    W8(c.eax + 0xD6u, uint8_t(uint32_t(R8(c.eax + 0xD6u)) | 0x1u));  // 000C3FD9 or byte ptr [eax+0xD6], 0x01
loc_000C3FE0:
    return Ret(c);  // 000C3FE0 ret
}

// SndVoice_Play (000C3FF0)
// cdecl: the voice handle
void SndVoice_Play(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C3FF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C3FF4 push eax
    Push(c, 0x90A8B4u);  // 000C3FF5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C3FFF);  // 000C3FFA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C3FFF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4020;  // 000C4005 jz 0x000C4020
    c.edx = R32(0x90A8E0u);  // 000C4007 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C400D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4013 add eax, edx
    if (c.eax == 0) goto loc_000C4020;  // 000C4017 jz 0x000C4020
    W8(c.eax + 0xD6u, uint8_t(uint32_t(R8(c.eax + 0xD6u)) | 0x3u));  // 000C4019 or byte ptr [eax+0xD6], 0x03
loc_000C4020:
    return Ret(c);  // 000C4020 ret
}

// SndVoice_ForEach (000C40C0)
// every voice (handle list 0x90a8b4) given to `fn` (when there is one) by handle; eax the smallest state (+0xd4) of
// the voices and 0, which is 0
void SndVoice_ForEach(X86Context& c) {
    Push(c, c.ebp);  // 000C40C0 push ebp
    Push(c, c.esi);  // 000C40C1 push esi
    Push(c, 0x90A8B4u);  // 000C40C2 push 0x90A8B4
    c.ebp = 0u;  // 000C40C7 xor ebp, ebp
    CallAt(c, 0x000CB5E0, 0x000C40CE);  // 000C40C9 call 0x000CB5E0
    c.esi = c.eax;  // 000C40CE mov esi, eax
    c.esp = c.esp + 0x4u;  // 000C40D0 add esp, 0x04
    if (c.esi == 0xFFFFFFFFu) goto loc_000C4137;  // 000C40D6 jz 0x000C4137
    Push(c, c.ebx);  // 000C40D8 push ebx
    Push(c, c.edi);  // 000C40D9 push edi
    // 000C40DA lea ebx, [ebx] (filler)
loc_000C40E0:
    Push(c, c.esi);  // 000C40E0 push esi
    Push(c, 0x90A8B4u);  // 000C40E1 push 0x90A8B4
    c.edi = c.esi;  // 000C40E6 mov edi, esi
    CallAt(c, 0x000CB600, 0x000C40ED);  // 000C40E8 call 0x000CB600
    Push(c, c.edi);  // 000C40ED push edi
    Push(c, 0x90A8B4u);  // 000C40EE push 0x90A8B4
    c.esi = c.eax;  // 000C40F3 mov esi, eax
    CallAt(c, 0x000CB440, 0x000C40FA);  // 000C40F5 call 0x000CB440
    c.esp = c.esp + 0x10u;  // 000C40FA add esp, 0x10
    if (c.eax != 0xFFFFFFFFu) {  // 000C4100 jz 0x000C4114
        c.ecx = R32(0x90A8E0u);  // 000C4102 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C4108 imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C410E add eax, ecx
        c.ebx = c.eax;  // 000C4110 mov ebx, eax
        goto loc_000C4116;  // 000C4112 jmp 0x000C4116
    }
    c.ebx = 0u;  // 000C4114 xor ebx, ebx
loc_000C4116:
    c.eax = R32(c.esp + 0x14u);  // 000C4116 mov eax, [esp+0x14]
    if (c.eax != 0) {  // 000C411C jz 0x000C4124
        Push(c, c.edi);  // 000C411E push edi
        CallAt(c, c.eax, 0x000C4121);  // 000C411F call eax
        c.esp = c.esp + 0x4u;  // 000C4121 add esp, 0x04
    }
    c.eax = uint32_t(R8(c.ebx + 0xD4u));  // 000C4124 movzx eax, byte ptr [ebx+0xD4]
    if (c.ebp > c.eax) c.ebp = c.eax;  // 000C412D cmovnbe ebp, eax
    if (c.esi != 0xFFFFFFFFu) goto loc_000C40E0;  // 000C4133 jnz 0x000C40E0
    c.edi = Pop(c);  // 000C4135 pop edi
    c.ebx = Pop(c);  // 000C4136 pop ebx
loc_000C4137:
    c.esi = Pop(c);  // 000C4137 pop esi
    c.eax = c.ebp;  // 000C4138 mov eax, ebp
    c.ebp = Pop(c);  // 000C413A pop ebp
    return Ret(c);  // 000C413B ret
}

// SndVoice_Resume (000C4220)
// a voice (by handle) whose sound is loaded resumed: its pause count (+0xd2) lowered, and on the last resume the voice
// marked to start (+0xd4 5: bit 2 of +0xd7) or unpaused (bit 1 of +0xd7 cleared). eax as the code leaves it
void SndVoice_Resume(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C4220 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4224 push eax
    Push(c, 0x90A8B4u);  // 000C4225 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C422F);  // 000C422A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C422F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C429A;  // 000C4235 jz 0x000C429A
    c.ecx = R32(0x90A8E0u);  // 000C4237 mov ecx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C423D imul eax, eax, 0xF8
    c.eax = c.eax + c.ecx;  // 000C4243 add eax, ecx
    ua = c.eax;
    Push(c, c.esi);  // 000C4245 push esi
    c.esi = c.eax;  // 000C4246 mov esi, eax
    if (ua == 0) goto loc_000C4299;  // 000C4248 jz 0x000C4299
    c.ecx = R32(c.esi + 0xC8u);  // 000C424A mov ecx, [esi+0xC8]
    Push(c, c.ecx);  // 000C4250 push ecx
    CallAt(c, 0x000C58B0, 0x000C4256);  // 000C4251 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C4256 add esp, 0x04
    if (c.eax == 0) goto loc_000C4299;  // 000C425B jz 0x000C4299
    c.eax = 0u;  // 000C425D xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0xD2u)));  // 000C425F mov ax, word ptr [esi+0xD2]
    if ((c.eax & 0xFFFF) == 0) goto loc_000C4299;  // 000C4269 jz 0x000C4299
    c.eax = c.eax - 1u;  // 000C426B dec eax
    ua = (c.eax & 0xFFFF);
    W16(c.esi + 0xD2u, uint16_t((c.eax & 0xFFFF)));  // 000C426F mov word ptr [esi+0xD2], ax
    if (ua != 0) goto loc_000C4299;  // 000C4276 jnz 0x000C4299
    ua = uint32_t(R8(c.esi + 0xD4u)); ub = 0x5u;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD7u)));  // 000C427F mov al, byte ptr [esi+0xD7]
    if (ua == ub) {  // 000C4285 jnz 0x000C4291
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);  // 000C4287 or al, 0x04
        W8(c.esi + 0xD7u, uint8_t((c.eax & 0xFF)));  // 000C4289 mov byte ptr [esi+0xD7], al
        c.esi = Pop(c);  // 000C428F pop esi
        return Ret(c);  // 000C4290 ret
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 000C4291 and al, 0xFD
    W8(c.esi + 0xD7u, uint8_t((c.eax & 0xFF)));  // 000C4293 mov byte ptr [esi+0xD7], al
loc_000C4299:
    c.esi = Pop(c);  // 000C4299 pop esi
loc_000C429A:
    return Ret(c);  // 000C429A ret
}

// SndVoice_GetState (000C4400)
// a voice's (by handle) state: 0 none, 5 stopping (+0xd4 5) or paused (bit 1 of +0xd7), 4 playing (bit 1 of +0xd6),
// 2 or 3 queued (bit 0 of +0xd6; 3 when +0xd4 is 3), otherwise +0xd4
void SndVoice_GetState(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4400 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4404 push eax
    Push(c, 0x90A8B4u);  // 000C4405 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C440F);  // 000C440A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C440F add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C4415 jz 0x000C4429
        c.edx = R32(0x90A8E0u);  // 000C4417 mov edx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C441D imul eax, eax, 0xF8
        c.eax = c.eax + c.edx;  // 000C4423 add eax, edx
        if (c.eax != 0) goto loc_000C442C;  // 000C4427 jnz 0x000C442C
    }
    c.eax = 0u;  // 000C4429 xor eax, eax
    return Ret(c);  // 000C442B ret
loc_000C442C:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xD4u)));  // 000C442C mov cl, byte ptr [eax+0xD4]
    if ((c.ecx & 0xFF) == 0x5u) goto loc_000C4464;  // 000C4435 jz 0x000C4464
    if ((uint32_t(R8(c.eax + 0xD7u)) & 0x2u) != 0) goto loc_000C4464;  // 000C443E jnz 0x000C4464
    SetLow8(c.eax, uint32_t(R8(c.eax + 0xD6u)));  // 000C4440 mov al, byte ptr [eax+0xD6]
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 000C4448 jz 0x000C4450
        c.eax = 0x4u;  // 000C444A mov eax, 0x04
        return Ret(c);  // 000C444F ret
    }
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 000C4452 jz 0x000C4460
        c.eax = 0u;  // 000C4454 xor eax, eax
        SetLow8(c.eax, ((c.ecx & 0xFF) == 0x3u) ? 1u : 0u);  // 000C4459 setz al
        c.eax = c.eax + 0x2u;  // 000C445C add eax, 0x02
        return Ret(c);  // 000C445F ret
    }
    c.eax = (c.ecx & 0xFF);  // 000C4460 movzx eax, cl
    return Ret(c);  // 000C4463 ret
loc_000C4464:
    c.eax = 0x5u;  // 000C4464 mov eax, 0x05
    return Ret(c);  // 000C4469 ret
}

// SndVoice_SetParam (000C44F0)
// a voice's (by handle) parameter `index` (below 0x2e) set (+0x10 + index*4) and marked dirty (bit `index` of the
// 64-bit word +8); eax the dirty word's high half, or the voice (-1, 0) when nothing was set
void SndVoice_SetParam(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C44F0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C44F4 push eax
    Push(c, 0x90A8B4u);  // 000C44F5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C44FF);  // 000C44FA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C44FF add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C4505 jz 0x000C4550
        c.ecx = R32(0x90A8E0u);  // 000C4507 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C450D imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C4513 add eax, ecx
        ua = c.eax;
        Push(c, c.esi);  // 000C4515 push esi
        c.esi = c.eax;  // 000C4516 mov esi, eax
        if (ua != 0) {  // 000C4518 jz 0x000C454F
            Push(c, c.edi);  // 000C451A push edi
            c.edi = R32(c.esp + 0x10u);  // 000C451B mov edi, [esp+0x10]
            if (c.edi < 0x2Eu) {  // 000C4522 jnb 0x000C454E
                c.eax = 0x1u;  // 000C4524 mov eax, 0x01
                c.edx = 0u;  // 000C4529 xor edx, edx
                c.ecx = c.edi;  // 000C452B mov ecx, edi
                CallAt(c, 0x001F1220, 0x000C4532);  // 000C452D call 0x001F1220
                c.ecx = R32(c.esi + 0x8u);  // 000C4532 mov ecx, [esi+0x08]
                LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C4535 movss xmm0, dword ptr [esp+0x14]
                c.ecx = c.ecx | c.eax;  // 000C453B or ecx, eax
                c.eax = R32(c.esi + 0xCu);  // 000C453D mov eax, [esi+0x0C]
                c.eax = c.eax | c.edx;  // 000C4540 or eax, edx
                W32(c.esi + 0x8u, c.ecx);  // 000C4542 mov [esi+0x08], ecx
                W32(c.esi + 0xCu, c.eax);  // 000C4545 mov [esi+0x0C], eax
                W32(c.esi + c.edi * 4 + 0x10u, c.xmm[0].u[0]);  // 000C4548 movss [esi+edi*4+0x10], xmm0
            }
            c.edi = Pop(c);  // 000C454E pop edi
        }
        c.esi = Pop(c);  // 000C454F pop esi
    }
    return Ret(c);  // 000C4550 ret
}

// SndVoice_SetVector (000C4690)
// a voice's (by handle) origin (+0x5c) or velocity (+0x68) set from a vector, and its dirty bits (+8) marked; eax the
// voice, or -1 for an unknown handle
void SndVoice_SetVector(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4690 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4694 push eax
    Push(c, 0x90A8B4u);  // 000C4695 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C469F);  // 000C469A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C469F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C46DF;  // 000C46A5 jz 0x000C46DF
    c.edx = R32(0x90A8E0u);  // 000C46A7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C46AD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C46B3 add eax, edx
    if (c.eax == 0) goto loc_000C46DF;  // 000C46B7 jz 0x000C46DF
    c.edx = R32(c.esp + 0x8u);  // 000C46B9 mov edx, [esp+0x08]
    Push(c, c.esi);  // 000C46BD push esi
    c.esi = R32(c.edx);  // 000C46BE mov esi, [edx]
    c.ecx = c.eax + 0x5Cu;  // 000C46C0 lea ecx, [eax+0x5C]
    W32(c.ecx, c.esi);  // 000C46C3 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000C46C5 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000C46C8 mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 000C46CB mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000C46CE mov [ecx+0x08], edx
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) | 0x380000u);  // 000C46D1 or dword ptr [eax+0x08], 0x380000
    c.ecx = R32(c.eax + 0xCu);  // 000C46D8 mov ecx, [eax+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 000C46DB mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 000C46DE pop esi
loc_000C46DF:
    return Ret(c);  // 000C46DF ret
}

// SndVoice_SetVector_000C47D0 (000C47D0)
// a voice's (by handle) origin (+0x5c) or velocity (+0x68) set from a vector, and its dirty bits (+8) marked; eax the
// voice, or -1 for an unknown handle
void SndVoice_SetVector_000C47D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C47D0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C47D4 push eax
    Push(c, 0x90A8B4u);  // 000C47D5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C47DF);  // 000C47DA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C47DF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C481F;  // 000C47E5 jz 0x000C481F
    c.edx = R32(0x90A8E0u);  // 000C47E7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C47ED imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C47F3 add eax, edx
    if (c.eax == 0) goto loc_000C481F;  // 000C47F7 jz 0x000C481F
    c.edx = R32(c.esp + 0x8u);  // 000C47F9 mov edx, [esp+0x08]
    Push(c, c.esi);  // 000C47FD push esi
    c.esi = R32(c.edx);  // 000C47FE mov esi, [edx]
    c.ecx = c.eax + 0x68u;  // 000C4800 lea ecx, [eax+0x68]
    W32(c.ecx, c.esi);  // 000C4803 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000C4805 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000C4808 mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 000C480B mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000C480E mov [ecx+0x08], edx
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) | 0x1C00000u);  // 000C4811 or dword ptr [eax+0x08], 0x1C00000
    c.ecx = R32(c.eax + 0xCu);  // 000C4818 mov ecx, [eax+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 000C481B mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 000C481E pop esi
loc_000C481F:
    return Ret(c);  // 000C481F ret
}

// SndSource_CommitDirty (000C5100)
// every sound source (list 0x90a8e4, sources of 0xc8 bytes from 0x90a910) given its pending dirty bits (+8, +0xc)
// into its dirty word (+0, +4), the pending ones cleared; eax the last source, -1 for none
void SndSource_CommitDirty(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000C5100 push esi
    Push(c, 0x90A8E4u);  // 000C5101 push 0x90A8E4
    CallAt(c, 0x000CB5E0, 0x000C510B);  // 000C5106 call 0x000CB5E0
    c.esi = c.eax;  // 000C510B mov esi, eax
    c.esp = c.esp + 0x4u;  // 000C510D add esp, 0x04
    if (c.esi == 0xFFFFFFFFu) goto loc_000C5175;  // 000C5113 jz 0x000C5175
    Push(c, c.ebx);  // 000C5115 push ebx
    Push(c, c.edi);  // 000C5116 push edi
    c.ebx = 0u;  // 000C5117 xor ebx, ebx
    // 000C5119 lea esp, [esp] (filler)
loc_000C5120:
    Push(c, c.esi);  // 000C5120 push esi
    Push(c, 0x90A8E4u);  // 000C5121 push 0x90A8E4
    c.edi = c.esi;  // 000C5126 mov edi, esi
    CallAt(c, 0x000CB600, 0x000C512D);  // 000C5128 call 0x000CB600
    Push(c, c.edi);  // 000C512D push edi
    Push(c, 0x90A8E4u);  // 000C512E push 0x90A8E4
    c.esi = c.eax;  // 000C5133 mov esi, eax
    CallAt(c, 0x000CB440, 0x000C513A);  // 000C5135 call 0x000CB440
    c.esp = c.esp + 0x10u;  // 000C513A add esp, 0x10
    if (c.eax != 0xFFFFFFFFu) {  // 000C5140 jz 0x000C5152
        c.ecx = R32(0x90A910u);  // 000C5142 mov ecx, [0x0090A910]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C5148 imul eax, eax, 0xC8
        c.eax = c.eax + c.ecx;  // 000C514E add eax, ecx
        goto loc_000C5154;  // 000C5150 jmp 0x000C5154
    }
    c.eax = 0u;  // 000C5152 xor eax, eax
loc_000C5154:
    c.ecx = R32(c.eax + 0x8u);  // 000C5154 mov ecx, [eax+0x08]
    c.edx = R32(c.eax);  // 000C5157 mov edx, [eax]
    c.edx = c.edx | c.ecx;  // 000C5159 or edx, ecx
    c.ecx = R32(c.eax + 0x4u);  // 000C515B mov ecx, [eax+0x04]
    W32(c.eax, c.edx);  // 000C515E mov [eax], edx
    c.edx = R32(c.eax + 0xCu);  // 000C5160 mov edx, [eax+0x0C]
    c.ecx = c.ecx | c.edx;  // 000C5163 or ecx, edx
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.eax + 0x4u, c.ecx);  // 000C5168 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ebx);  // 000C516B mov [eax+0x08], ebx
    W32(c.eax + 0xCu, c.ebx);  // 000C516E mov [eax+0x0C], ebx
    if (ua != ub) goto loc_000C5120;  // 000C5171 jnz 0x000C5120
    c.edi = Pop(c);  // 000C5173 pop edi
    c.ebx = Pop(c);  // 000C5174 pop ebx
loc_000C5175:
    c.esi = Pop(c);  // 000C5175 pop esi
    return Ret(c);  // 000C5176 ret
}

// SndVoice_ClearAttenuation (000C52B0)
// cdecl: the voice handle
void SndVoice_ClearAttenuation(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C52B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C52B4 push eax
    Push(c, 0x90A8B4u);  // 000C52B5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C52BF);  // 000C52BA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C52BF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C52E3;  // 000C52C5 jz 0x000C52E3
    c.edx = R32(0x90A8E0u);  // 000C52C7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C52CD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C52D3 add eax, edx
    if (c.eax == 0) goto loc_000C52E3;  // 000C52D7 jz 0x000C52E3
    W32(c.eax + 0xF4u, 0x0u);  // 000C52D9 mov dword ptr [eax+0xF4], 0x00
loc_000C52E3:
    return Ret(c);  // 000C52E3 ret
}

// Snd_SetVoiceVolumeScale (000C5390)
// the voices' volume scale (0x8bd768) set and applied to every voice (0xc5270, through the caller's argument slot)
void Snd_SetVoiceVolumeScale(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000C5390 movss xmm0, dword ptr [esp+0x04]
    W32(0x8BD768u, c.xmm[0].u[0]);  // 000C5396 movss [0x008BD768], xmm0
    W32(c.esp + 0x4u, 0xC5270u);  // 000C539E mov dword ptr [esp+0x04], 0xC5270
    return Jump(c, 0x000C40C0);  // 000C53A6 jmp 0x000C40C0
}

// S_ClearVoiceAttenuation (000C53B0)
// every voice's attenuation cleared (SndVoice_ClearAttenuation on each); ecx the function
void S_ClearVoiceAttenuation(X86Context& c) {
    Push(c, 0xC52B0u);  // 000C53B0 push 0xC52B0
    CallAt(c, 0x000C40C0, 0x000C53BA);  // 000C53B5 call 0x000C40C0
    c.ecx = Pop(c);  // 000C53BA pop ecx
    return Ret(c);  // 000C53BB ret
}

// SndVoice_GetSound (000C5400)
// a voice's sound entry (SndBank_GetSoundEntry of its +0xc8, through the caller's argument slot); eax the voice or -1
// when there is none
void SndVoice_GetSound(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5400 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5404 push eax
    Push(c, 0x90A8B4u);  // 000C5405 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C540F);  // 000C540A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C540F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C5438;  // 000C5415 jz 0x000C5438
    c.edx = R32(0x90A8E0u);  // 000C5417 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C541D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C5423 add eax, edx
    if (c.eax == 0) goto loc_000C5438;  // 000C5427 jz 0x000C5438
    c.ecx = R32(c.eax + 0xC8u);  // 000C5429 mov ecx, [eax+0xC8]
    W32(c.esp + 0x4u, c.ecx);  // 000C542F mov [esp+0x04], ecx
    return Jump(c, 0x000C58B0);  // 000C5433 jmp 0x000C58B0
loc_000C5438:
    return Ret(c);  // 000C5438 ret
}

// S_FindSoundByHash (000C5810)
// a sound's id by name (0: -1) in any loaded bank (the 12 requests at 0x8bd770, state 3, binary search as
// SndBank_FindSound with the key in a local): the request's handle's high half with the index
void S_FindSoundByHash(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 000C5810 sub esp, 0x28
    Push(c, c.ebx);  // 000C5813 push ebx
    c.ebx = R32(c.esp + 0x30u);  // 000C5814 mov ebx, [esp+0x30]
    if (c.ebx == 0) {  // 000C581A jnz 0x000C5824
        c.eax = c.eax | 0xFFFFFFFFu;  // 000C581C or eax, 0xFFFFFFFF
        c.ebx = Pop(c);  // 000C581F pop ebx
        c.esp = c.esp + 0x28u;  // 000C5820 add esp, 0x28
        return Ret(c);  // 000C5823 ret
    }
    Push(c, c.ebp);  // 000C5824 push ebp
    Push(c, c.edi);  // 000C5825 push edi
    c.ebp = 0u;  // 000C5826 xor ebp, ebp
    c.edi = 0x8BD788u;  // 000C5828 mov edi, 0x8BD788
    Push(c, c.esi);  // 000C582D push esi
    // 000C582E mov edi, edi (filler)
loc_000C5830:
    if (R32(c.edi - 0x14u) != 0x3u) goto loc_000C5877;  // 000C5834 jnz 0x000C5877
    c.esi = R32(c.edi);  // 000C5836 mov esi, [edi]
    c.eax = R32(c.esi + 0x40u);  // 000C5838 mov eax, [esi+0x40]
    c.ecx = R32(c.esi + 0x44u);  // 000C583B mov ecx, [esi+0x44]
    Push(c, 0xC5790u);  // 000C583E push 0xC5790
    Push(c, 0x28u);  // 000C5843 push 0x28
    Push(c, c.eax);  // 000C5845 push eax
    Push(c, c.ecx);  // 000C5846 push ecx
    c.edx = c.esp + 0x20u;  // 000C5847 lea edx, [esp+0x20]
    Push(c, c.edx);  // 000C584B push edx
    W32(c.esp + 0x24u, c.ebx);  // 000C584C mov [esp+0x24], ebx
    CallAt(c, 0x001F123F, 0x000C5855);  // 000C5850 call 0x001F123F
    c.esp = c.esp + 0x14u;  // 000C5855 add esp, 0x14
    if (c.eax == 0) goto loc_000C5877;  // 000C585A jz 0x000C5877
    c.eax = c.eax - R32(c.esi + 0x44u);  // 000C585C sub eax, [esi+0x44]
    c.ecx = c.eax;  // 000C585F mov ecx, eax
    c.eax = 0x66666667u;  // 000C5861 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000C5866 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 000C5868 sar edx, 0x04
    c.ecx = c.edx;  // 000C586B mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 000C586D shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 000C5870 add ecx, edx
    if (c.ecx != 0xFFFFFFFFu) goto loc_000C588E;  // 000C5875 jnz 0x000C588E
loc_000C5877:
    c.edi = c.edi + 0x20u;  // 000C5877 add edi, 0x20
    c.ebp = c.ebp + 1u;  // 000C587A inc ebp
    if (int32_t(c.edi) < int32_t(0x8BD908u)) goto loc_000C5830;  // 000C5881 jl 0x000C5830
    c.esi = Pop(c);  // 000C5883 pop esi
    c.edi = Pop(c);  // 000C5884 pop edi
    c.ebp = Pop(c);  // 000C5885 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5886 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C5889 pop ebx
    c.esp = c.esp + 0x28u;  // 000C588A add esp, 0x28
    return Ret(c);  // 000C588D ret
loc_000C588E:
    c.ebp = c.ebp << 5u;  // 000C588E shl ebp, 0x05
    c.eax = R32(c.ebp + 0x8BD770u);  // 000C5891 mov eax, [ebp+0x8BD770]
    c.esi = Pop(c);  // 000C5897 pop esi
    c.edi = Pop(c);  // 000C5898 pop edi
    c.eax = c.eax & 0xFFFF0000u;  // 000C5899 and eax, 0xFFFF0000
    c.ebp = Pop(c);  // 000C589E pop ebp
    c.eax = c.eax | c.ecx;  // 000C589F or eax, ecx
    c.ebx = Pop(c);  // 000C58A1 pop ebx
    c.esp = c.esp + 0x28u;  // 000C58A2 add esp, 0x28
    return Ret(c);  // 000C58A5 ret
}

// Snd_GetAliasName (000C5970)
// a sound entry's alias name (+0), group name (+0x10 +0x108) and flag 3 (bit 3 of +5); 0 for an unknown sound
void Snd_GetAliasName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5970 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5974 push eax
    CallAt(c, 0x000C58B0, 0x000C597A);  // 000C5975 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C597A add esp, 0x04
    if (c.eax != 0) {  // 000C597F jz 0x000C5984
        c.eax = R32(c.eax);  // 000C5981 mov eax, [eax]
        return Ret(c);  // 000C5983 ret
    }
    c.eax = 0u;  // 000C5984 xor eax, eax
    return Ret(c);  // 000C5986 ret
}

// SndBank_GetEntryGroupName (000C5990)
// cdecl: the sound id
void SndBank_GetEntryGroupName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5990 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5994 push eax
    CallAt(c, 0x000C58B0, 0x000C599A);  // 000C5995 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C599A add esp, 0x04
    if (c.eax != 0) {  // 000C599F jz 0x000C59AA
        c.eax = R32(c.eax + 0x10u);  // 000C59A1 mov eax, [eax+0x10]
        c.eax = c.eax + 0x108u;  // 000C59A4 add eax, 0x108
        return Ret(c);  // 000C59A9 ret
    }
    c.eax = 0u;  // 000C59AA xor eax, eax
    return Ret(c);  // 000C59AC ret
}

// SndVoice_GetParam (000C59B0)
// a sound's (by id) parameter `index` from its parameter set (+0x14: SndParams_Find 0xc56b0 of the index's bit, the
// values +8), else `def`; on the x87 stack (through a local), xmm0 the value. eax as the code leaves it
void SndVoice_GetParam(X86Context& c) {
    Push(c, c.ecx);  // 000C59B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000C59B1 mov eax, [esp+0x08]
    Push(c, c.eax);  // 000C59B5 push eax
    CallAt(c, 0x000C58B0, 0x000C59BB);  // 000C59B6 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C59BB add esp, 0x04
    if (c.eax == 0) goto loc_000C5A16;  // 000C59C0 jz 0x000C5A16
    c.ecx = R32(c.esp + 0xCu);  // 000C59C2 mov ecx, [esp+0x0C]
    if (c.ecx >= 0x2Eu) goto loc_000C5A16;  // 000C59C9 jnb 0x000C5A16
    Push(c, c.esi);  // 000C59CB push esi
    c.esi = R32(c.eax + 0x14u);  // 000C59CC mov esi, [eax+0x14]
    if (c.esi == 0) goto loc_000C5A03;  // 000C59D1 jz 0x000C5A03
    c.eax = 0x1u;  // 000C59D3 mov eax, 0x01
    c.edx = 0u;  // 000C59D8 xor edx, edx
    CallAt(c, 0x001F1220, 0x000C59DF);  // 000C59DA call 0x001F1220
    Push(c, c.edx);  // 000C59DF push edx
    Push(c, c.eax);  // 000C59E0 push eax
    c.eax = c.esi;  // 000C59E1 mov eax, esi
    CallAt(c, 0x000C56B0, 0x000C59E8);  // 000C59E3 call 0x000C56B0
    c.esp = c.esp + 0x8u;  // 000C59E8 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C5A03;  // 000C59EE jz 0x000C5A03
    LoadSS(c, 0, R32(c.esi + c.eax * 4 + 0x8u));  // 000C59F0 movss xmm0, dword ptr [esi+eax*4+0x08]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000C59F6 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 000C59FC fld [esp+0x04]
    c.esi = Pop(c);  // 000C5A00 pop esi
    c.ecx = Pop(c);  // 000C5A01 pop ecx
    return Ret(c);  // 000C5A02 ret
loc_000C5A03:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C5A03 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000C5A09 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 000C5A0F fld [esp+0x04]
    c.esi = Pop(c);  // 000C5A13 pop esi
    c.ecx = Pop(c);  // 000C5A14 pop ecx
    return Ret(c);  // 000C5A15 ret
loc_000C5A16:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000C5A16 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 000C5A1C movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C5A21 fld [esp]
    c.ecx = Pop(c);  // 000C5A24 pop ecx
    return Ret(c);  // 000C5A25 ret
}

// SndBank_GetEntryFlag3 (000C5A80)
// cdecl: the sound id
void SndBank_GetEntryFlag3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5A80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5A84 push eax
    CallAt(c, 0x000C58B0, 0x000C5A8A);  // 000C5A85 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C5A8A add esp, 0x04
    if (c.eax != 0) {  // 000C5A8F jz 0x000C5A9C
        c.eax = uint32_t(R8(c.eax + 0x5u));  // 000C5A91 movzx eax, byte ptr [eax+0x05]
        c.eax = c.eax >> 3u;  // 000C5A95 shr eax, 0x03
        c.eax = c.eax & 0x1u;  // 000C5A98 and eax, 0x01
        return Ret(c);  // 000C5A9B ret
    }
    c.eax = 0u;  // 000C5A9C xor eax, eax
    return Ret(c);  // 000C5A9E ret
}

// SndBank_LoadFromFile (000C6180)
// a bank load request with no callback slot (-1)
void SndBank_LoadFromFile(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000C6180 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 000C6184 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 000C6188 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 000C618C push 0xFFFFFFFF
    Push(c, c.eax);  // 000C618E push eax
    Push(c, c.ecx);  // 000C618F push ecx
    Push(c, c.edx);  // 000C6190 push edx
    CallAt(c, 0x000C5B90, 0x000C6196);  // 000C6191 call 0x000C5B90
    c.esp = c.esp + 0x10u;  // 000C6196 add esp, 0x10
    return Ret(c);  // 000C6199 ret
}

// SndGroup_FindByName (000C62E0)
// a volume group by name (0 for no name): one of the groups at 0x8bd8f0 (0x128 bytes each, their count 0x8beb70, the
// name +0x108, compared on 32 characters), or a new one (no ids +0, +4, both volumes 1.0 +8 +0xc) while there are
// fewer than 15; 0 when they are full
void SndGroup_FindByName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 000C62E0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000C62E1 mov ebx, [esp+0x08]
    if (c.ebx == 0) {  // 000C62E7 jnz 0x000C62ED
        c.eax = 0u;  // 000C62E9 xor eax, eax
        c.ebx = Pop(c);  // 000C62EB pop ebx
        return Ret(c);  // 000C62EC ret
    }
    c.eax = R32(0x8BEB70u);  // 000C62ED mov eax, [0x008BEB70]
    Push(c, c.esi);  // 000C62F2 push esi
    c.esi = 0u;  // 000C62F3 xor esi, esi
    ua = c.eax;
    Push(c, c.edi);  // 000C62F7 push edi
    if (int32_t(ua) <= 0) goto loc_000C6326;  // 000C62F8 jle 0x000C6326
    c.edi = 0x8BD8F0u;  // 000C62FA mov edi, 0x8BD8F0
loc_000C6300:
    Push(c, 0x20u);  // 000C6300 push 0x20
    c.eax = c.edi + 0x108u;  // 000C6302 lea eax, [edi+0x108]
    Push(c, c.eax);  // 000C6308 push eax
    Push(c, c.ebx);  // 000C6309 push ebx
    CallAt(c, 0x001F1486, 0x000C630F);  // 000C630A call 0x001F1486
    c.esp = c.esp + 0xCu;  // 000C630F add esp, 0x0C
    if (c.eax == 0) goto loc_000C6331;  // 000C6314 jz 0x000C6331
    c.eax = R32(0x8BEB70u);  // 000C6316 mov eax, [0x008BEB70]
    c.esi = c.esi + 1u;  // 000C631B inc esi
    c.edi = c.edi + 0x128u;  // 000C631C add edi, 0x128
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_000C6300;  // 000C6324 jl 0x000C6300
loc_000C6326:
    if (c.eax != 0xFu) goto loc_000C6337;  // 000C6329 jnz 0x000C6337
    c.edi = Pop(c);  // 000C632B pop edi
    c.esi = Pop(c);  // 000C632C pop esi
    c.eax = 0u;  // 000C632D xor eax, eax
    c.ebx = Pop(c);  // 000C632F pop ebx
    return Ret(c);  // 000C6330 ret
loc_000C6331:
    c.eax = c.edi;  // 000C6331 mov eax, edi
    c.edi = Pop(c);  // 000C6333 pop edi
    c.esi = Pop(c);  // 000C6334 pop esi
    c.ebx = Pop(c);  // 000C6335 pop ebx
    return Ret(c);  // 000C6336 ret
loc_000C6337:
    LoadSS(c, 0, R32(0x83EB20u));  // 000C6337 movss xmm0, dword ptr [0x0083EB20]
    c.esi = c.eax;  // 000C633F mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x128u));  // 000C6341 imul esi, esi, 0x128
    c.esi = c.esi + 0x8BD8F0u;  // 000C6347 add esi, 0x8BD8F0
    Push(c, 0x20u);  // 000C634D push 0x20
    c.ecx = c.esi + 0x108u;  // 000C634F lea ecx, [esi+0x108]
    c.eax = c.eax + 1u;  // 000C6355 inc eax
    Push(c, c.ebx);  // 000C6356 push ebx
    Push(c, c.ecx);  // 000C6357 push ecx
    W32(0x8BEB70u, c.eax);  // 000C6358 mov [0x008BEB70], eax
    W32(c.esi, 0xFFFFFFFFu);  // 000C635D mov dword ptr [esi], 0xFFFFFFFF
    W32(c.esi + 0x4u, 0xFFFFFFFFu);  // 000C6363 mov dword ptr [esi+0x04], 0xFFFFFFFF
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 000C636A movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000C636F movss [esi+0x0C], xmm0
    CallAt(c, 0x001EED80, 0x000C6379);  // 000C6374 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 000C6379 add esp, 0x0C
    c.edi = Pop(c);  // 000C637C pop edi
    c.eax = c.esi;  // 000C637D mov eax, esi
    c.esi = Pop(c);  // 000C637F pop esi
    c.ebx = Pop(c);  // 000C6380 pop ebx
    return Ret(c);  // 000C6381 ret
}

// S_SetMasterVolume (000C6490)
// the master group's volume set (flag 1 of +0, +8) and the master attenuation set again from the speaker mode
// (through the caller's argument slot)
void S_SetMasterVolume(X86Context& c) {
    Push(c, 0x7CE5CCu);  // 000C6490 push 0x7CE5CC
    CallAt(c, 0x000C62E0, 0x000C649A);  // 000C6495 call 0x000C62E0
    c.esp = c.esp + 0x4u;  // 000C649A add esp, 0x04
    if (c.eax != 0) {  // 000C649F jz 0x000C64B9
        c.ecx = R32(c.eax);  // 000C64A1 mov ecx, [eax]
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 000C64A3 movss xmm0, dword ptr [esp+0x04]
        c.ecx = c.ecx | 0x1u;  // 000C64A9 or ecx, 0x01
        W32(c.eax, c.ecx);  // 000C64AC mov [eax], ecx
        c.ecx = R32(c.eax + 0x4u);  // 000C64AE mov ecx, [eax+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 000C64B1 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C64B4 movss [eax+0x08], xmm0
    }
    CallAt(c, 0x000C34F0, 0x000C64BE);  // 000C64B9 call 0x000C34F0
    W32(c.esp + 0x4u, c.eax);  // 000C64BE mov [esp+0x04], eax
    return Jump(c, 0x000C3500);  // 000C64C2 jmp 0x000C3500
}

// Snd_SetListenerOrientation (000C6640)
// the listener's forward (0x8bdad8) and up (0x8bdae4) axes set and normalized (0xc6240), and the listener's dirty bits
// (0x8bda1c) marked; eax the dirty word
void Snd_SetListenerOrientation(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C6640 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 000C6644 mov ecx, [eax]
    W32(0x8BDAE4u, c.ecx);  // 000C6646 mov [0x008BDAE4], ecx
    c.edx = R32(c.eax + 0x4u);  // 000C664C mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 000C664F mov ecx, [esp+0x04]
    W32(0x8BDAE8u, c.edx);  // 000C6653 mov [0x008BDAE8], edx
    c.eax = R32(c.eax + 0x8u);  // 000C6659 mov eax, [eax+0x08]
    W32(0x8BDAECu, c.eax);  // 000C665C mov [0x008BDAEC], eax
    c.edx = R32(c.ecx);  // 000C6661 mov edx, [ecx]
    W32(0x8BDAD8u, c.edx);  // 000C6663 mov [0x008BDAD8], edx
    c.eax = R32(c.ecx + 0x4u);  // 000C6669 mov eax, [ecx+0x04]
    W32(0x8BDADCu, c.eax);  // 000C666C mov [0x008BDADC], eax
    c.ecx = R32(c.ecx + 0x8u);  // 000C6671 mov ecx, [ecx+0x08]
    W32(0x8BDAE0u, c.ecx);  // 000C6674 mov [0x008BDAE0], ecx
    c.ecx = 0x8BDAD8u;  // 000C667A mov ecx, 0x8BDAD8
    c.eax = c.ecx;  // 000C667F mov eax, ecx
    CallAt(c, 0x000C6240, 0x000C6686);  // 000C6681 call 0x000C6240
    c.ecx = 0x8BDAE4u;  // 000C6686 mov ecx, 0x8BDAE4
    c.eax = c.ecx;  // 000C668B mov eax, ecx
    CallAt(c, 0x000C6240, 0x000C6692);  // 000C668D call 0x000C6240
    c.eax = R32(0x8BDA1Cu);  // 000C6692 mov eax, [0x008BDA1C]
    c.edx = R32(0x8BDA18u);  // 000C6697 mov edx, [0x008BDA18]
    c.eax = c.eax | 0xFC000u;  // 000C669D or eax, 0xFC000
    W32(0x8BDA18u, c.edx);  // 000C66A2 mov [0x008BDA18], edx
    W32(0x8BDA1Cu, c.eax);  // 000C66A8 mov [0x008BDA1C], eax
    return Ret(c);  // 000C66AD ret
}

// SndFormat_GetVoiceType (000C6FB0)
// a sound format's (by pointer) voice type: 2 for type 6 (+4), else from its flags (+5) and channel count: 1 for 6
// channels, 7 or 8 for stereo above or not above 24000 Hz (+0x20), else 3 or 4 (bit 0) for flag 2, 5 or 6 without it;
// al only, the other bytes as the code leaves them
void SndFormat_GetVoiceType(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000C6FB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C6FB1 mov esi, [esp+0x08]
    if (uint32_t(R8(c.esi + 0x4u)) == 0x6u) {  // 000C6FB9 jnz 0x000C6FBF
        SetLow8(c.eax, 0x2u);  // 000C6FBB mov al, 0x02
        c.esi = Pop(c);  // 000C6FBD pop esi
        return Ret(c);  // 000C6FBE ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x5u)));  // 000C6FBF mov dl, byte ptr [esi+0x05]
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 000C6FC5 jz 0x000C7002
        c.eax = c.esi;  // 000C6FC7 mov eax, esi
        CallAt(c, 0x000C6710, 0x000C6FCE);  // 000C6FC9 call 0x000C6710
        if (c.eax == 0x6u) {  // 000C6FD1 jnz 0x000C6FD7
            SetLow8(c.eax, 0x1u);  // 000C6FD3 mov al, 0x01
            c.esi = Pop(c);  // 000C6FD5 pop esi
            return Ret(c);  // 000C6FD6 ret
        }
        c.eax = c.esi;  // 000C6FD7 mov eax, esi
        CallAt(c, 0x000C6710, 0x000C6FDE);  // 000C6FD9 call 0x000C6710
        if (c.eax == 0x2u) {  // 000C6FE1 jnz 0x000C6FF4
            c.eax = 0u;  // 000C6FE3 xor eax, eax
            SetLow16(c.eax, 0x5DC0u);  // 000C6FE5 mov ax, 0x5DC0
            ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.esi + 0x20u));
            c.esi = Pop(c);  // 000C6FED pop esi
            c.eax = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 000C6FEE sbb eax, eax
            c.eax = c.eax + 0x8u;  // 000C6FF0 add eax, 0x08
            return Ret(c);  // 000C6FF3 ret
        }
        SetLow8(c.edx, (c.edx & 0xFF) & 0x1u);  // 000C6FF4 and dl, 0x01
        SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 000C6FF7 neg dl
        ua = (c.edx & 0xFF);
        c.esi = Pop(c);  // 000C6FF9 pop esi
        c.edx = ((c.edx & 0xFF) != 0) ? 0xFFFFFFFFu : 0u;  // 000C6FFA sbb edx, edx
        c.edx = c.edx + 0x4u;  // 000C6FFC add edx, 0x04
        SetLow8(c.eax, (c.edx & 0xFF));  // 000C6FFF mov al, dl
        return Ret(c);  // 000C7001 ret
    }
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1u);  // 000C7002 and dl, 0x01
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 000C7005 neg dl
    ua = (c.edx & 0xFF);
    c.esi = Pop(c);  // 000C7007 pop esi
    c.edx = ((c.edx & 0xFF) != 0) ? 0xFFFFFFFFu : 0u;  // 000C7008 sbb edx, edx
    c.edx = c.edx + 0x6u;  // 000C700A add edx, 0x06
    SetLow8(c.eax, (c.edx & 0xFF));  // 000C700D mov al, dl
    return Ret(c);  // 000C700F ret
}

// SndMem_Alloc (000C8250)
// `size` bytes of sound memory (whole 0x240-byte blocks) taken from the high end (flags bit 0) or the low end of the
// block table (SndMem_Compact first, its high figure written over the size argument); eax the address, 0 when there
// is no room or no table slot
void SndMem_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000C8250 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 000C8251 mov ecx, [esp+0x0C]
    c.ecx = c.ecx + 0x23Fu;  // 000C8255 add ecx, 0x23F
    c.eax = 0x38E38E39u;  // 000C825B mov eax, 0x38E38E39
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000C8260 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000C8262 sar edx, 0x07
    c.eax = c.edx;  // 000C8265 mov eax, edx
    c.eax = c.eax >> 31u;  // 000C8267 shr eax, 0x1F
    Push(c, c.esi);  // 000C826A push esi
    c.eax = c.eax + c.edx;  // 000C826B add eax, edx
    c.esi = c.eax + c.eax * 8;  // 000C826D lea esi, [eax+eax*8]
    c.eax = c.esp + 0x10u;  // 000C8270 lea eax, [esp+0x10]
    Push(c, c.eax);  // 000C8274 push eax
    c.ecx = c.esp + 0x8u;  // 000C8275 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000C8279 push ecx
    c.esi = c.esi << 6u;  // 000C827A shl esi, 0x06
    CallAt(c, 0x000C8180, 0x000C8282);  // 000C827D call 0x000C8180
    c.esp = c.esp + 0x8u;  // 000C8282 add esp, 0x08
    if (c.eax >= c.esi) {  // 000C8287 jb 0x000C8299
        c.eax = R32(0x8BED08u);  // 000C8289 mov eax, [0x008BED08]
        c.ecx = R32(0x8BED04u);  // 000C828E mov ecx, [0x008BED04]
        c.eax = c.eax + 1u;  // 000C8294 inc eax
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_000C829E;  // 000C8297 jl 0x000C829E
    }
    c.eax = 0u;  // 000C8299 xor eax, eax
    c.esi = Pop(c);  // 000C829B pop esi
    c.ecx = Pop(c);  // 000C829C pop ecx
    return Ret(c);  // 000C829D ret
loc_000C829E:
    ua = uint32_t(R8(c.esp + 0xCu)); ub = 0x1u;
    Push(c, c.edi);  // 000C82A3 push edi
    if ((ua & ub) != 0) {  // 000C82A4 jz 0x000C82D4
        c.edi = R32(0x91F648u);  // 000C82A6 mov edi, [0x0091F648]
        c.eax = R32(c.esp + 0x14u);  // 000C82AC mov eax, [esp+0x14]
        c.ecx = c.ecx - 1u;  // 000C82B0 dec ecx
        Push(c, 0x0u);  // 000C82B1 push 0x00
        c.edi = c.edi - c.esi;  // 000C82B3 sub edi, esi
        Push(c, 0x0u);  // 000C82B5 push 0x00
        W32(0x8BED04u, c.ecx);  // 000C82B7 mov [0x008BED04], ecx
        W32(c.ecx * 4 + 0x91F548u, c.esi);  // 000C82BD mov [ecx*4+0x91F548], esi
        c.edi = c.edi + c.eax;  // 000C82C4 add edi, eax
        CallAt(c, 0x000C8180, 0x000C82CB);  // 000C82C6 call 0x000C8180
        c.esp = c.esp + 0x8u;  // 000C82CB add esp, 0x08
        c.eax = c.edi;  // 000C82CE mov eax, edi
        c.edi = Pop(c);  // 000C82D0 pop edi
        c.esi = Pop(c);  // 000C82D1 pop esi
        c.ecx = Pop(c);  // 000C82D2 pop ecx
        return Ret(c);  // 000C82D3 ret
    }
    c.edx = R32(c.esp + 0x8u);  // 000C82D4 mov edx, [esp+0x08]
    W32(0x8BED08u, c.eax);  // 000C82D8 mov [0x008BED08], eax
    W32(c.eax * 4 + 0x91F548u, c.esi);  // 000C82DD mov [eax*4+0x91F548], esi
    c.eax = R32(0x91F648u);  // 000C82E4 mov eax, [0x0091F648]
    Push(c, 0x0u);  // 000C82E9 push 0x00
    Push(c, 0x0u);  // 000C82EB push 0x00
    c.edi = c.eax + c.edx * 1;  // 000C82ED lea edi, [eax+edx*1]
    CallAt(c, 0x000C8180, 0x000C82F5);  // 000C82F0 call 0x000C8180
    c.esp = c.esp + 0x8u;  // 000C82F5 add esp, 0x08
    c.eax = c.edi;  // 000C82F8 mov eax, edi
    c.edi = Pop(c);  // 000C82FA pop edi
    c.esi = Pop(c);  // 000C82FB pop esi
    c.ecx = Pop(c);  // 000C82FC pop ecx
    return Ret(c);  // 000C82FD ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001C340) { decomp::exact::SoundRef_GetParam(ctx); }
DECOMP_FUNC(000C35A0) { decomp::exact::SndVoice_AllocPools(ctx); }
DECOMP_FUNC(000C37F0) { decomp::exact::SndBank_AllocAligned64(ctx); }
DECOMP_FUNC(000C3F00) { decomp::exact::SndVoice_ReleaseHwSlot(ctx); }
DECOMP_FUNC(000C3F50) { decomp::exact::SndVoice_Free(ctx); }
DECOMP_FUNC(000C3FB0) { decomp::exact::SndVoice_Queue(ctx); }
DECOMP_FUNC(000C3FF0) { decomp::exact::SndVoice_Play(ctx); }
DECOMP_FUNC(000C40C0) { decomp::exact::SndVoice_ForEach(ctx); }
DECOMP_FUNC(000C4220) { decomp::exact::SndVoice_Resume(ctx); }
DECOMP_FUNC(000C4400) { decomp::exact::SndVoice_GetState(ctx); }
DECOMP_FUNC(000C44F0) { decomp::exact::SndVoice_SetParam(ctx); }
DECOMP_FUNC(000C4690) { decomp::exact::SndVoice_SetVector(ctx); }
DECOMP_FUNC(000C47D0) { decomp::exact::SndVoice_SetVector_000C47D0(ctx); }
DECOMP_FUNC(000C5100) { decomp::exact::SndSource_CommitDirty(ctx); }
DECOMP_FUNC(000C52B0) { decomp::exact::SndVoice_ClearAttenuation(ctx); }
DECOMP_FUNC(000C5390) { decomp::exact::Snd_SetVoiceVolumeScale(ctx); }
DECOMP_FUNC(000C53B0) { decomp::exact::S_ClearVoiceAttenuation(ctx); }
DECOMP_FUNC(000C5400) { decomp::exact::SndVoice_GetSound(ctx); }
DECOMP_FUNC(000C5810) { decomp::exact::S_FindSoundByHash(ctx); }
DECOMP_FUNC(000C5970) { decomp::exact::Snd_GetAliasName(ctx); }
DECOMP_FUNC(000C5990) { decomp::exact::SndBank_GetEntryGroupName(ctx); }
DECOMP_FUNC(000C59B0) { decomp::exact::SndVoice_GetParam(ctx); }
DECOMP_FUNC(000C5A80) { decomp::exact::SndBank_GetEntryFlag3(ctx); }
DECOMP_FUNC(000C6180) { decomp::exact::SndBank_LoadFromFile(ctx); }
DECOMP_FUNC(000C62E0) { decomp::exact::SndGroup_FindByName(ctx); }
DECOMP_FUNC(000C6490) { decomp::exact::S_SetMasterVolume(ctx); }
DECOMP_FUNC(000C6640) { decomp::exact::Snd_SetListenerOrientation(ctx); }
DECOMP_FUNC(000C6FB0) { decomp::exact::SndFormat_GetVoiceType(ctx); }
DECOMP_FUNC(000C8250) { decomp::exact::SndMem_Alloc(ctx); }
