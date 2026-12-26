// agent 2, round 19: NAL codec stdcall thunks and cursor skips, anim lists, pose buffer setters, drafted by
// tools/decomp/draft.py and reviewed against the game's listing, register for register (src/decomp/regs.h); checked
// with made-up cases (tools/decomp/tests/a2_r19.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_SignalCounter_SkipStaticStd (0007C540): (six arguments): NAL_SignalCounter_SkipStatic (0x7c570, cdecl) called
// with them (ret 0x18)
void NAL_SignalCounter_SkipStaticStd(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 0007C540 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0007C544 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0007C548 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0007C54C push eax
    c.eax = R32(c.esp + 0x10u);  // 0007C54D mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0007C551 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0007C552 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0007C556 push edx
    c.edx = R32(c.esp + 0x10u);  // 0007C557 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0007C55B push eax
    Push(c, c.ecx);  // 0007C55C push ecx
    Push(c, c.edx);  // 0007C55D push edx
    CallAt(c, 0x0007C570, 0x0007C563);  // 0007C55E call 0x0007C570
    c.esp = c.esp + 0x18u;  // 0007C563 add esp, 0x18
    return Ret(c, 0x18);  // 0007C566 ret 0x18
}

// NAL_Codec_AddChannelCount (0007C5C0): (group, &n): n raised by the group's channel count (+0x28) (ret 8)
void NAL_Codec_AddChannelCount(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007C5C0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C5C4 mov ecx, [eax+0x28]
    c.eax = R32(c.esp + 0x8u);  // 0007C5C7 mov eax, [esp+0x08]
    W32(c.eax, R32(c.eax) + c.ecx);  // 0007C5CB add [eax], ecx
    return Ret(c, 0x8);  // 0007C5CD ret 0x08
}

// NAL_Codec_CountChannelsInto (0007C5D0): (group, &n): n raised by one for each of the group's channels (+0x28);
// returns the count (ret 8)
void NAL_Codec_CountChannelsInto(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0007C5D0 mov edx, [esp+0x04]
    c.ecx = R32(c.edx + 0x28u);  // 0007C5D4 mov ecx, [edx+0x28]
    c.eax = 0u;  // 0007C5D7 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0007C5ED;  // 0007C5DB jle 0x0007C5ED
    c.ecx = R32(c.esp + 0x8u);  // 0007C5DD mov ecx, [esp+0x08]
    Push(c, c.esi);  // 0007C5E1 push esi
loc_0007C5E2:
    W32(c.ecx, R32(c.ecx) + 1u);  // 0007C5E2 inc [ecx]
    c.esi = R32(c.edx + 0x28u);  // 0007C5E4 mov esi, [edx+0x28]
    c.eax = c.eax + 1u;  // 0007C5E7 inc eax
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0007C5E2;  // 0007C5EA jl 0x0007C5E2
    c.esi = Pop(c);  // 0007C5EC pop esi
loc_0007C5ED:
    return Ret(c, 0x8);  // 0007C5ED ret 0x08
}

// NAL_Int1_CopyStateStd (0007C8C0): (group, &dst, &src): NAL_Int1_CopyState (0x7c8e0, cdecl) called with them (ret
// 0xc)
void NAL_Int1_CopyStateStd(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0007C8C0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0007C8C4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007C8C8 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0007C8CC push eax
    Push(c, c.ecx);  // 0007C8CD push ecx
    Push(c, c.edx);  // 0007C8CE push edx
    CallAt(c, 0x0007C8E0, 0x0007C8D4);  // 0007C8CF call 0x0007C8E0
    c.esp = c.esp + 0xCu;  // 0007C8D4 add esp, 0x0C
    return Ret(c, 0xC);  // 0007C8D7 ret 0x0C
}

// NAL_Codec_CountMaskedChannels (0007C920): (context, &n): n raised by one for each channel of the context's group
// (+4: first +0x24, count +0x28) whose bit is set in the owner's mask (+0's +0x54) (ret 8)
void NAL_Codec_CountMaskedChannels(X86Context& c) {
    Push(c, c.esi);  // 0007C920 push esi
    Push(c, c.edi);  // 0007C921 push edi
    c.edi = R32(c.esp + 0xCu);  // 0007C922 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x4u);  // 0007C926 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C929 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007C92C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007C96B;  // 0007C930 jle 0x0007C96B
    Push(c, c.ebx);  // 0007C932 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007C933 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0007C937 push ebp
loc_0007C938:
    c.ecx = R32(c.eax + 0x24u);  // 0007C938 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007C93B add ecx, esi
    c.eax = c.ecx;  // 0007C93D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C93F cdq
    c.edx = c.edx & 0x1Fu;  // 0007C940 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C943 add eax, edx
    c.edx = R32(c.edi);  // 0007C945 mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007C947 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C94A and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C94D mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C952 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C954 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C95A jz 0x0007C95E
        W32(c.ebx, R32(c.ebx) + 1u);  // 0007C95C inc [ebx]
    }
    c.eax = R32(c.edi + 0x4u);  // 0007C95E mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C961 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007C964 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007C938;  // 0007C967 jl 0x0007C938
    c.ebp = Pop(c);  // 0007C969 pop ebp
    c.ebx = Pop(c);  // 0007C96A pop ebx
loc_0007C96B:
    c.edi = Pop(c);  // 0007C96B pop edi
    c.esi = Pop(c);  // 0007C96C pop esi
    return Ret(c, 0x8);  // 0007C96D ret 0x08
}

// NAL_Codec_SkipWordPerChannel (0007D260): (group, &cursor, unused): the cursor aligned to 4, then moved 4 bytes on
// per channel (+0x28) (ret 0xc)
void NAL_Codec_SkipWordPerChannel(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007D260 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 0007D264 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 0007D266 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x3u;  // 0007D26A add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D26D and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D270 mov [eax], ecx
    Push(c, c.esi);  // 0007D272 push esi
    c.esi = R32(c.edx + 0x28u);  // 0007D273 mov esi, [edx+0x28]
    c.ecx = 0u;  // 0007D276 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_0007D28B;  // 0007D27A jle 0x0007D28B
    c.esp = c.esp;  // 0007D27C lea esp, [esp]
loc_0007D280:
    W32(c.eax, R32(c.eax) + 0x4u);  // 0007D280 add dword ptr [eax], 0x04
    c.esi = R32(c.edx + 0x28u);  // 0007D283 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 0007D286 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0007D280;  // 0007D289 jl 0x0007D280
loc_0007D28B:
    c.esi = Pop(c);  // 0007D28B pop esi
    return Ret(c, 0xC);  // 0007D28C ret 0x0C
}

// NAL_Codec_SkipPairPerChannel (0007D5E0): (context, three unused): the context's stream A (+8) aligned to 4, then
// moved 8 bytes on per channel of its group (+4's +0x28) (ret 0x10)
void NAL_Codec_SkipPairPerChannel(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0007D5E0 mov edx, [esp+0x04]
    c.eax = R32(c.edx + 0x8u);  // 0007D5E4 mov eax, [edx+0x08]
    c.ecx = R32(c.eax);  // 0007D5E7 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007D5E9 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D5EC and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D5EF mov [eax], ecx
    Push(c, c.esi);  // 0007D5F1 push esi
    c.esi = R32(c.edx + 0x4u);  // 0007D5F2 mov esi, [edx+0x04]
    Push(c, c.edi);  // 0007D5F5 push edi
    c.edi = R32(c.esi + 0x28u);  // 0007D5F6 mov edi, [esi+0x28]
    c.ecx = 0u;  // 0007D5F9 xor ecx, ecx
    if (int32_t(c.edi) <= 0) goto loc_0007D60E;  // 0007D5FD jle 0x0007D60E
loc_0007D600:
    W32(c.eax, R32(c.eax) + 0x8u);  // 0007D600 add dword ptr [eax], 0x08
    c.esi = R32(c.edx + 0x4u);  // 0007D603 mov esi, [edx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 0007D606 mov edi, [esi+0x28]
    c.ecx = c.ecx + 1u;  // 0007D609 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_0007D600;  // 0007D60C jl 0x0007D600
loc_0007D60E:
    c.edi = Pop(c);  // 0007D60E pop edi
    c.esi = Pop(c);  // 0007D60F pop esi
    return Ret(c, 0x10);  // 0007D610 ret 0x10
}

// NAL_Packed8Float1_SkipStaticStd (0007D620): (six arguments): NAL_Packed8Float1_SkipStatic (0x7d650, cdecl) called
// with them (ret 0x18)
void NAL_Packed8Float1_SkipStaticStd(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 0007D620 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0007D624 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0007D628 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0007D62C push eax
    c.eax = R32(c.esp + 0x10u);  // 0007D62D mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0007D631 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0007D632 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0007D636 push edx
    c.edx = R32(c.esp + 0x10u);  // 0007D637 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0007D63B push eax
    Push(c, c.ecx);  // 0007D63C push ecx
    Push(c, c.edx);  // 0007D63D push edx
    CallAt(c, 0x0007D650, 0x0007D643);  // 0007D63E call 0x0007D650
    c.esp = c.esp + 0x18u;  // 0007D643 add esp, 0x18
    return Ret(c, 0x18);  // 0007D646 ret 0x18
}

// NAL_Codec_SkipWords (0007D690): (group, &cursor): the cursor aligned to 4, then moved 4 bytes on per channel
// (+0x28) at once (ret 8)
void NAL_Codec_SkipWords(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0007D690 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 0007D694 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 0007D696 mov edx, [esp+0x04]
    c.eax = c.eax + 0x3u;  // 0007D69A add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D69D and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 0007D6A0 mov [ecx], eax
    c.edx = R32(c.edx + 0x28u);  // 0007D6A2 mov edx, [edx+0x28]
    c.eax = c.eax + c.edx * 4;  // 0007D6A5 lea eax, [eax+edx*4]
    W32(c.ecx, c.eax);  // 0007D6A8 mov [ecx], eax
    return Ret(c, 0x8);  // 0007D6AA ret 0x08
}

// NAL_Codec_SkipWordPerChannel2 (0007D6B0): (group, &cursor): the cursor aligned to 4, then moved 4 bytes on per
// channel, one at a time (ret 8)
void NAL_Codec_SkipWordPerChannel2(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007D6B0 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 0007D6B4 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 0007D6B6 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x3u;  // 0007D6BA add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D6BD and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D6C0 mov [eax], ecx
    Push(c, c.esi);  // 0007D6C2 push esi
    c.esi = R32(c.edx + 0x28u);  // 0007D6C3 mov esi, [edx+0x28]
    c.ecx = 0u;  // 0007D6C6 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_0007D6DB;  // 0007D6CA jle 0x0007D6DB
    c.esp = c.esp;  // 0007D6CC lea esp, [esp]
loc_0007D6D0:
    W32(c.eax, R32(c.eax) + 0x4u);  // 0007D6D0 add dword ptr [eax], 0x04
    c.esi = R32(c.edx + 0x28u);  // 0007D6D3 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 0007D6D6 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0007D6D0;  // 0007D6D9 jl 0x0007D6D0
loc_0007D6DB:
    c.esi = Pop(c);  // 0007D6DB pop esi
    return Ret(c, 0x8);  // 0007D6DC ret 0x08
}

// NAL_Float1_CopyStateStd (0007D6E0): (group, &dst, &src): NAL_Float1_CopyState (0x7d1a0, cdecl) called with them
// (ret 0xc)
void NAL_Float1_CopyStateStd(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0007D6E0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0007D6E4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007D6E8 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0007D6EC push eax
    Push(c, c.ecx);  // 0007D6ED push ecx
    Push(c, c.edx);  // 0007D6EE push edx
    CallAt(c, 0x0007D1A0, 0x0007D6F4);  // 0007D6EF call 0x0007D1A0
    c.esp = c.esp + 0xCu;  // 0007D6F4 add esp, 0x0C
    return Ret(c, 0xC);  // 0007D6F7 ret 0x0C
}

// NAL_Codec_Nop4 (0007DAA0): (four arguments): does nothing (ret 0x10)
void NAL_Codec_Nop4(X86Context& c) {
    return Ret(c, 0x10);  // 0007DAA0 ret 0x10
}

// NAL_Codec_Add12 (0007E190): (&n): n raised by 12 (ret 4)
void NAL_Codec_Add12(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007E190 mov eax, [esp+0x04]
    W32(c.eax, R32(c.eax) + 0xCu);  // 0007E194 add dword ptr [eax], 0x0C
    return Ret(c, 0x4);  // 0007E197 ret 0x04
}

// NAL_Codec_SkipQuadPerChannel (0007F520): (group, &cursor, unused): the cursor aligned to 4, then moved 16 bytes on
// per channel, one at a time (ret 0xc)
void NAL_Codec_SkipQuadPerChannel(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007F520 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 0007F524 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 0007F526 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x3u;  // 0007F52A add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007F52D and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007F530 mov [eax], ecx
    Push(c, c.esi);  // 0007F532 push esi
    c.esi = R32(c.edx + 0x28u);  // 0007F533 mov esi, [edx+0x28]
    c.ecx = 0u;  // 0007F536 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_0007F54B;  // 0007F53A jle 0x0007F54B
    c.esp = c.esp;  // 0007F53C lea esp, [esp]
loc_0007F540:
    W32(c.eax, R32(c.eax) + 0x10u);  // 0007F540 add dword ptr [eax], 0x10
    c.esi = R32(c.edx + 0x28u);  // 0007F543 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 0007F546 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0007F540;  // 0007F549 jl 0x0007F540
loc_0007F54B:
    c.esi = Pop(c);  // 0007F54B pop esi
    return Ret(c, 0xC);  // 0007F54C ret 0x0C
}

// NAL_Codec_SkipQuads (0007F8D0): (group, &cursor): the cursor aligned to 4, then moved 16 bytes on per channel at
// once (ret 8)
void NAL_Codec_SkipQuads(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0007F8D0 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 0007F8D4 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 0007F8D6 mov edx, [esp+0x04]
    c.eax = c.eax + 0x3u;  // 0007F8DA add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F8DD and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 0007F8E0 mov [ecx], eax
    c.edx = R32(c.edx + 0x28u);  // 0007F8E2 mov edx, [edx+0x28]
    c.edx = c.edx << 4u;  // 0007F8E5 shl edx, 0x04
    c.edx = c.edx + c.eax;  // 0007F8E8 add edx, eax
    W32(c.ecx, c.edx);  // 0007F8EA mov [ecx], edx
    return Ret(c, 0x8);  // 0007F8EC ret 0x08
}

// NAL_Codec_SkipQuadPerChannel2 (0007F8F0): (group, &cursor): the cursor aligned to 4, then moved 16 bytes on per
// channel, one at a time (ret 8)
void NAL_Codec_SkipQuadPerChannel2(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007F8F0 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 0007F8F4 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 0007F8F6 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0x3u;  // 0007F8FA add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007F8FD and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007F900 mov [eax], ecx
    Push(c, c.esi);  // 0007F902 push esi
    c.esi = R32(c.edx + 0x28u);  // 0007F903 mov esi, [edx+0x28]
    c.ecx = 0u;  // 0007F906 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_0007F91B;  // 0007F90A jle 0x0007F91B
    c.esp = c.esp;  // 0007F90C lea esp, [esp]
loc_0007F910:
    W32(c.eax, R32(c.eax) + 0x10u);  // 0007F910 add dword ptr [eax], 0x10
    c.esi = R32(c.edx + 0x28u);  // 0007F913 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 0007F916 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0007F910;  // 0007F919 jl 0x0007F910
loc_0007F91B:
    c.esi = Pop(c);  // 0007F91B pop esi
    return Ret(c, 0x8);  // 0007F91C ret 0x08
}

// NAL_Float4_CopyChannelsStd (0007F920): (group, &dst, &src): NAL_Float4_CopyChannels (0x80cb0, cdecl) called with
// them (ret 0xc)
void NAL_Float4_CopyChannelsStd(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0007F920 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0007F924 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007F928 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0007F92C push eax
    Push(c, c.ecx);  // 0007F92D push ecx
    Push(c, c.edx);  // 0007F92E push edx
    CallAt(c, 0x00080CB0, 0x0007F934);  // 0007F92F call 0x00080CB0
    c.esp = c.esp + 0xCu;  // 0007F934 add esp, 0x0C
    return Ret(c, 0xC);  // 0007F937 ret 0x0C
}

// NAL_Float3_SkipFixedBlockStd (00080C30): (six arguments): NAL_Float3_SkipFixedBlock (0x80c60, cdecl) called with
// them (ret 0x18)
void NAL_Float3_SkipFixedBlockStd(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00080C30 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00080C34 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00080C38 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00080C3C push eax
    c.eax = R32(c.esp + 0x10u);  // 00080C3D mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00080C41 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00080C42 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00080C46 push edx
    c.edx = R32(c.esp + 0x10u);  // 00080C47 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00080C4B push eax
    Push(c, c.ecx);  // 00080C4C push ecx
    Push(c, c.edx);  // 00080C4D push edx
    CallAt(c, 0x00080C60, 0x00080C53);  // 00080C4E call 0x00080C60
    c.esp = c.esp + 0x18u;  // 00080C53 add esp, 0x18
    return Ret(c, 0x18);  // 00080C56 ret 0x18
}

// NAL_Codec_Call1B9A0Std (00082650): (six arguments): 0x1b9a0 (cdecl) called with them (ret 0x18)
void NAL_Codec_Call1B9A0Std(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00082650 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00082654 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00082658 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0008265C push eax
    c.eax = R32(c.esp + 0x10u);  // 0008265D mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00082661 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00082662 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00082666 push edx
    c.edx = R32(c.esp + 0x10u);  // 00082667 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0008266B push eax
    Push(c, c.ecx);  // 0008266C push ecx
    Push(c, c.edx);  // 0008266D push edx
    CallAt(c, 0x0001B9A0, 0x00082673);  // 0008266E call 0x0001B9A0
    c.esp = c.esp + 0x18u;  // 00082673 add esp, 0x18
    return Ret(c, 0x18);  // 00082676 ret 0x18
}

// NAL_Float2_SkipFixedBlockStd (000828A0): (six arguments): NAL_Float2_SkipFixedBlock (0x828d0, cdecl) called with
// them (ret 0x18)
void NAL_Float2_SkipFixedBlockStd(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 000828A0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 000828A4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 000828A8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 000828AC push eax
    c.eax = R32(c.esp + 0x10u);  // 000828AD mov eax, [esp+0x10]
    Push(c, c.ecx);  // 000828B1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 000828B2 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 000828B6 push edx
    c.edx = R32(c.esp + 0x10u);  // 000828B7 mov edx, [esp+0x10]
    Push(c, c.eax);  // 000828BB push eax
    Push(c, c.ecx);  // 000828BC push ecx
    Push(c, c.edx);  // 000828BD push edx
    CallAt(c, 0x000828D0, 0x000828C3);  // 000828BE call 0x000828D0
    c.esp = c.esp + 0x18u;  // 000828C3 add esp, 0x18
    return Ret(c, 0x18);  // 000828C6 ret 0x18
}

// NAL_TrajPosOri_ApplyWrapsStd (00082EB0): (six arguments): NAL_TrajPosOri_ApplyWraps (0x82ee0, cdecl) called with
// them (ret 0x18)
void NAL_TrajPosOri_ApplyWrapsStd(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00082EB0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00082EB4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00082EB8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00082EBC push eax
    c.eax = R32(c.esp + 0x10u);  // 00082EBD mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00082EC1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00082EC2 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00082EC6 push edx
    c.edx = R32(c.esp + 0x10u);  // 00082EC7 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00082ECB push eax
    Push(c, c.ecx);  // 00082ECC push ecx
    Push(c, c.edx);  // 00082ECD push edx
    CallAt(c, 0x00082EE0, 0x00082ED3);  // 00082ECE call 0x00082EE0
    c.esp = c.esp + 0x18u;  // 00082ED3 add esp, 0x18
    return Ret(c, 0x18);  // 00082ED6 ret 0x18
}

// NAL_Codec_Add20 (00083490): (&n): n raised by 0x14 (ret 4)
void NAL_Codec_Add20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00083490 mov eax, [esp+0x04]
    W32(c.eax, R32(c.eax) + 0x14u);  // 00083494 add dword ptr [eax], 0x14
    return Ret(c, 0x4);  // 00083497 ret 0x04
}

// NAL_Codec_Increment (000834A0): (&n): n raised by one (ret 4)
void NAL_Codec_Increment(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000834A0 mov eax, [esp+0x04]
    W32(c.eax, R32(c.eax) + 1u);  // 000834A4 inc [eax]
    return Ret(c, 0x4);  // 000834A6 ret 0x04
}

// AnimManager_RemoveThunk (00083D20): this in ecx: a tail jump to AnimManager_SkipListRemove (0x7bed0) with this + 4
void AnimManager_RemoveThunk(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 00083D20 add ecx, 0x04
    return Jump(c, 0x0007BED0);  // 00083D23 jmp 0x0007BED0
}

// AnimManager_NewIterator (00083D30): this in ecx: an iterator allocated (12 bytes, 0x93950): vtable 0x7c2cc0, +4
// this's +4, +8 the first node's value (+4 of the node at this's +0xc), or 0; returns it, or 0
void AnimManager_NewIterator(X86Context& c) {
    Push(c, c.esi);  // 00083D30 push esi
    Push(c, 0x0u);  // 00083D31 push 0x00
    Push(c, 0x4u);  // 00083D33 push 0x04
    Push(c, 0xCu);  // 00083D35 push 0x0C
    c.esi = c.ecx;  // 00083D37 mov esi, ecx
    CallAt(c, 0x00093950, 0x00083D3E);  // 00083D39 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00083D3E add esp, 0x0C
    if (c.eax != 0) {  // 00083D43 jz 0x00083D69
        c.ecx = c.esi + 0x4u;  // 00083D45 lea ecx, [esi+0x04]
        W32(c.eax, 0x7C2CC0u);  // 00083D48 mov dword ptr [eax], 0x7C2CC0
        W32(c.eax + 0x4u, c.ecx);  // 00083D4E mov [eax+0x04], ecx
        c.ecx = R32(c.ecx + 0x8u);  // 00083D51 mov ecx, [ecx+0x08]
        if (c.ecx != 0) {  // 00083D56 jz 0x00083D60
            c.ecx = R32(c.ecx + 0x4u);  // 00083D58 mov ecx, [ecx+0x04]
            W32(c.eax + 0x8u, c.ecx);  // 00083D5B mov [eax+0x08], ecx
            c.esi = Pop(c);  // 00083D5E pop esi
            return Ret(c);  // 00083D5F ret
        }
        W32(c.eax + 0x8u, 0x0u);  // 00083D60 mov dword ptr [eax+0x08], 0x00
        c.esi = Pop(c);  // 00083D67 pop esi
        return Ret(c);  // 00083D68 ret
    }
    c.eax = 0u;  // 00083D69 xor eax, eax
    c.esi = Pop(c);  // 00083D6B pop esi
    return Ret(c);  // 00083D6C ret
}

// AnimIterator_HasMore (00083D70): this in ecx: 1 when the iterator's node (+8) is not null
void AnimIterator_HasMore(X86Context& c) {
    c.edx = R32(c.ecx + 0x8u);  // 00083D70 mov edx, [ecx+0x08]
    c.eax = 0u;  // 00083D73 xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 00083D77 setnz al
    return Ret(c);  // 00083D7A ret
}

// NAL_ReadFloatLE (00086CF0): eax the cursor's address: four bytes read from the cursor (little-endian) into xmm0,
// the cursor moved 4 bytes on
void NAL_ReadFloatLE(X86Context& c) {
    Push(c, c.ecx);  // 00086CF0 push ecx
    c.edx = R32(c.eax);  // 00086CF1 mov edx, [eax]
    c.ecx = uint32_t(R8(c.edx));  // 00086CF3 movzx ecx, byte ptr [edx]
    Push(c, c.esi);  // 00086CF6 push esi
    c.esi = c.edx + 0x1u;  // 00086CF7 lea esi, [edx+0x01]
    W32(c.eax, c.esi);  // 00086CFA mov [eax], esi
    c.edx = 0u;  // 00086CFC xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi)));  // 00086CFE mov dh, byte ptr [esi]
    c.ecx = c.ecx | c.edx;  // 00086D00 or ecx, edx
    c.edx = c.esi + 0x1u;  // 00086D02 lea edx, [esi+0x01]
    W32(c.eax, c.edx);  // 00086D05 mov [eax], edx
    c.esi = uint32_t(R8(c.edx));  // 00086D07 movzx esi, byte ptr [edx]
    c.esi = c.esi << 16u;  // 00086D0A shl esi, 0x10
    c.ecx = c.ecx | c.esi;  // 00086D0D or ecx, esi
    c.edx = c.edx + 1u;  // 00086D0F inc edx
    W32(c.eax, c.edx);  // 00086D10 mov [eax], edx
    c.esi = uint32_t(R8(c.edx));  // 00086D12 movzx esi, byte ptr [edx]
    c.esi = c.esi << 24u;  // 00086D15 shl esi, 0x18
    c.ecx = c.ecx | c.esi;  // 00086D18 or ecx, esi
    W32(c.esp + 0x4u, c.ecx);  // 00086D1A mov [esp+0x04], ecx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00086D1E movss xmm0, dword ptr [esp+0x04]
    c.edx = c.edx + 1u;  // 00086D24 inc edx
    W32(c.eax, c.edx);  // 00086D25 mov [eax], edx
    c.esi = Pop(c);  // 00086D27 pop esi
    c.ecx = Pop(c);  // 00086D28 pop ecx
    return Ret(c);  // 00086D29 ret
}

// NAL_HashPair (00086D70): (a, b): ((b >> 3 ^ a) >> 3) modulo 0x43
void NAL_HashPair(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00086D70 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00086D74 mov edx, [esp+0x04]
    c.eax = c.eax >> 3u;  // 00086D78 shr eax, 0x03
    c.eax = c.eax ^ c.edx;  // 00086D7B xor eax, edx
    c.eax = c.eax >> 3u;  // 00086D7D shr eax, 0x03
    c.edx = 0u;  // 00086D80 xor edx, edx
    c.ecx = 0x43u;  // 00086D82 mov ecx, 0x43
    c.edx = c.eax % c.ecx, c.eax = c.eax / c.ecx;  // 00086D87 div ecx (edx is 0, ecx 0x43)
    c.eax = c.edx;  // 00086D89 mov eax, edx
    return Ret(c);  // 00086D8B ret
}

// NAL_GetBlockSize4000 (00086D90): (): 0x4000
void NAL_GetBlockSize4000(X86Context& c) {
    c.eax = 0x4000u;  // 00086D90 mov eax, 0x4000
    return Ret(c);  // 00086D95 ret
}

// NAL_Ref_GetField8C (00086E30): this in ecx: the +0x8c of the object this points to
void NAL_Ref_GetField8C(X86Context& c) {
    c.eax = R32(c.ecx);  // 00086E30 mov eax, [ecx]
    c.eax = R32(c.eax + 0x8Cu);  // 00086E32 mov eax, [eax+0x8C]
    return Ret(c);  // 00086E38 ret
}

// NAL_Ref_GetField90 (00086E40): this in ecx: the +0x90 of the object this points to
void NAL_Ref_GetField90(X86Context& c) {
    c.eax = R32(c.ecx);  // 00086E40 mov eax, [ecx]
    c.eax = R32(c.eax + 0x90u);  // 00086E42 mov eax, [eax+0x90]
    return Ret(c);  // 00086E48 ret
}

// NAL_PoseBuffer_SetBoneTransform (00086F20): (&ref, &xform), this in ecx: for the bone ref names (+0 the anim, +4
// the bone; its entry 0x30 bytes each at the anim's +0x74), unless the anim is null: the position (xform +0x10, three
// words) stored at the buffer (this +8) plus the entry's +0x24 unless bit 0 of its flags (+0x20) is set, and the
// rotation (xform +0, four words) at the buffer plus its +0x28 unless bit 1 is set (ret 8)
void NAL_PoseBuffer_SetBoneTransform(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00086F20 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 00086F24 mov edx, [eax]
    if (c.edx != 0) {  // 00086F28 jz 0x00086F8A
        c.eax = R32(c.eax + 0x4u);  // 00086F2A mov eax, [eax+0x04]
        Push(c, c.ebx);  // 00086F2D push ebx
        c.eax = c.eax + c.eax * 2;  // 00086F2E lea eax, [eax+eax*2]
        Push(c, c.esi);  // 00086F31 push esi
        c.esi = R32(c.edx + 0x74u);  // 00086F32 mov esi, [edx+0x74]
        c.eax = c.eax << 4u;  // 00086F35 shl eax, 0x04
        SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x20u)));  // 00086F38 mov dl, byte ptr [eax+esi*1+0x20]
        c.eax = c.eax + c.esi;  // 00086F3C add eax, esi
        ua = (c.edx & 0xFF); ub = 0x1u;
        c.edx = R32(c.esp + 0x10u);  // 00086F41 mov edx, [esp+0x10]
        if ((ua & ub) == 0) {  // 00086F45 jnz 0x00086F64
            c.ebx = R32(c.ecx + 0x8u);  // 00086F47 mov ebx, [ecx+0x08]
            Push(c, c.edi);  // 00086F4A push edi
            c.edi = R32(c.eax + 0x24u);  // 00086F4B mov edi, [eax+0x24]
            c.edi = c.edi + c.ebx;  // 00086F4E add edi, ebx
            c.esi = c.edx + 0x10u;  // 00086F50 lea esi, [edx+0x10]
            c.ebx = R32(c.esi);  // 00086F53 mov ebx, [esi]
            W32(c.edi, c.ebx);  // 00086F55 mov [edi], ebx
            c.ebx = R32(c.esi + 0x4u);  // 00086F57 mov ebx, [esi+0x04]
            W32(c.edi + 0x4u, c.ebx);  // 00086F5A mov [edi+0x04], ebx
            c.esi = R32(c.esi + 0x8u);  // 00086F5D mov esi, [esi+0x08]
            W32(c.edi + 0x8u, c.esi);  // 00086F60 mov [edi+0x08], esi
            c.edi = Pop(c);  // 00086F63 pop edi
        }
        if ((uint32_t(R8(c.eax + 0x20u)) & 0x2u) == 0) {  // 00086F68 jnz 0x00086F88
            c.esi = R32(c.ecx + 0x8u);  // 00086F6A mov esi, [ecx+0x08]
            c.eax = R32(c.eax + 0x28u);  // 00086F6D mov eax, [eax+0x28]
            c.ecx = R32(c.edx);  // 00086F70 mov ecx, [edx]
            c.eax = c.eax + c.esi;  // 00086F72 add eax, esi
            W32(c.eax, c.ecx);  // 00086F74 mov [eax], ecx
            c.ecx = R32(c.edx + 0x4u);  // 00086F76 mov ecx, [edx+0x04]
            W32(c.eax + 0x4u, c.ecx);  // 00086F79 mov [eax+0x04], ecx
            c.ecx = R32(c.edx + 0x8u);  // 00086F7C mov ecx, [edx+0x08]
            W32(c.eax + 0x8u, c.ecx);  // 00086F7F mov [eax+0x08], ecx
            c.edx = R32(c.edx + 0xCu);  // 00086F82 mov edx, [edx+0x0C]
            W32(c.eax + 0xCu, c.edx);  // 00086F85 mov [eax+0x0C], edx
        }
        c.esi = Pop(c);  // 00086F88 pop esi
        c.ebx = Pop(c);  // 00086F89 pop ebx
    }
    return Ret(c, 0x8);  // 00086F8A ret 0x08
}

// NAL_PoseBuffer_SetBonePosition (00086F90): (&ref, &pos), this in ecx: as NAL_PoseBuffer_SetBoneTransform for the
// position only (three words of pos) (ret 8)
void NAL_PoseBuffer_SetBonePosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00086F90 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 00086F94 mov edx, [eax]
    if (c.edx == 0) goto loc_00086FCF;  // 00086F98 jz 0x00086FCF
    c.eax = R32(c.eax + 0x4u);  // 00086F9A mov eax, [eax+0x04]
    c.eax = c.eax + c.eax * 2;  // 00086F9D lea eax, [eax+eax*2]
    Push(c, c.esi);  // 00086FA0 push esi
    c.esi = R32(c.edx + 0x74u);  // 00086FA1 mov esi, [edx+0x74]
    c.eax = c.eax << 4u;  // 00086FA4 shl eax, 0x04
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x20u)));  // 00086FA7 mov dl, byte ptr [eax+esi*1+0x20]
    c.eax = c.eax + c.esi;  // 00086FAB add eax, esi
    ua = (c.edx & 0xFF); ub = 0x1u;
    c.esi = Pop(c);  // 00086FB0 pop esi
    if ((ua & ub) != 0) goto loc_00086FCF;  // 00086FB1 jnz 0x00086FCF
    c.edx = R32(c.ecx + 0x8u);  // 00086FB3 mov edx, [ecx+0x08]
    c.eax = R32(c.eax + 0x24u);  // 00086FB6 mov eax, [eax+0x24]
    c.ecx = R32(c.esp + 0x8u);  // 00086FB9 mov ecx, [esp+0x08]
    c.eax = c.eax + c.edx;  // 00086FBD add eax, edx
    c.edx = R32(c.ecx);  // 00086FBF mov edx, [ecx]
    W32(c.eax, c.edx);  // 00086FC1 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00086FC3 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00086FC6 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00086FC9 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00086FCC mov [eax+0x08], ecx
loc_00086FCF:
    return Ret(c, 0x8);  // 00086FCF ret 0x08
}

// NAL_PoseBuffer_SetBoneRotation (00086FE0): (&ref, &rot), this in ecx: as NAL_PoseBuffer_SetBoneTransform for the
// rotation only (four words of rot) (ret 8)
void NAL_PoseBuffer_SetBoneRotation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00086FE0 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 00086FE4 mov edx, [eax]
    if (c.edx == 0) goto loc_00087025;  // 00086FE8 jz 0x00087025
    c.eax = R32(c.eax + 0x4u);  // 00086FEA mov eax, [eax+0x04]
    c.eax = c.eax + c.eax * 2;  // 00086FED lea eax, [eax+eax*2]
    Push(c, c.esi);  // 00086FF0 push esi
    c.esi = R32(c.edx + 0x74u);  // 00086FF1 mov esi, [edx+0x74]
    c.eax = c.eax << 4u;  // 00086FF4 shl eax, 0x04
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x20u)));  // 00086FF7 mov dl, byte ptr [eax+esi*1+0x20]
    c.eax = c.eax + c.esi;  // 00086FFB add eax, esi
    ua = (c.edx & 0xFF); ub = 0x2u;
    c.esi = Pop(c);  // 00087000 pop esi
    if ((ua & ub) != 0) goto loc_00087025;  // 00087001 jnz 0x00087025
    c.edx = R32(c.ecx + 0x8u);  // 00087003 mov edx, [ecx+0x08]
    c.eax = R32(c.eax + 0x28u);  // 00087006 mov eax, [eax+0x28]
    c.ecx = R32(c.esp + 0x8u);  // 00087009 mov ecx, [esp+0x08]
    c.eax = c.eax + c.edx;  // 0008700D add eax, edx
    c.edx = R32(c.ecx);  // 0008700F mov edx, [ecx]
    W32(c.eax, c.edx);  // 00087011 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00087013 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00087016 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 00087019 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0008701C mov [eax+0x08], edx
    c.ecx = R32(c.ecx + 0xCu);  // 0008701F mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 00087022 mov [eax+0x0C], ecx
loc_00087025:
    return Ret(c, 0x8);  // 00087025 ret 0x08
}

// NAL_Skeleton_BoneTransformRef (00087DB0): (out, &ref), this in ecx: NAL_Skeleton_BoneTransform (0x87cb0) with (out,
// the ref's bone (+4)); returns out (ret 8)
void NAL_Skeleton_BoneTransformRef(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00087DB0 mov eax, [esp+0x08]
    c.edx = R32(c.eax + 0x4u);  // 00087DB4 mov edx, [eax+0x04]
    Push(c, c.esi);  // 00087DB7 push esi
    c.esi = R32(c.esp + 0x8u);  // 00087DB8 mov esi, [esp+0x08]
    Push(c, c.edx);  // 00087DBC push edx
    Push(c, c.esi);  // 00087DBD push esi
    CallAt(c, 0x00087CB0, 0x00087DC3);  // 00087DBE call 0x00087CB0
    c.eax = c.esi;  // 00087DC3 mov eax, esi
    c.esi = Pop(c);  // 00087DC5 pop esi
    return Ret(c, 0x8);  // 00087DC6 ret 0x08
}

// NAL_Packed16EntropyIKSpin_LerpArray (0008D250): (n, out, a, b, &cursor): for each of n entries (0x50 bytes each in
// out, a and b): a weight t read from the cursor (moved 4 on) and NAL_Packed16EntropyIKSpin_Lerp (0x8cc40, b's entry
// in eax, a's in ecx) called with (out's entry, t, 1 - t) (ret 0x14)
void NAL_Packed16EntropyIKSpin_LerpArray(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0008D250 mov eax, [esp+0x04]
    if (int32_t(c.eax) <= 0) goto loc_0008D2BF;  // 0008D256 jle 0x0008D2BF
    Push(c, c.ebx);  // 0008D258 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0008D259 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0008D25D push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0008D25E mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0008D262 push esi
    c.esi = R32(c.esp + 0x14u);  // 0008D263 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0008D267 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0008D268 mov edi, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0008D26C mov [esp+0x14], eax
loc_0008D270:
    c.eax = R32(c.ebp);  // 0008D270 mov eax, [ebp]
    LoadSS(c, 0, R32(c.eax));  // 0008D273 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(0x83EB20u));  // 0008D277 movss xmm1, dword ptr [0x0083EB20]
    c.eax = c.eax + 0x4u;  // 0008D27F add eax, 0x04
    Push(c, c.ecx);  // 0008D282 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0008D283 movss [esp+0x28], xmm0
    W32(c.ebp, c.eax);  // 0008D289 mov [ebp], eax
    c.eax = R32(c.esp + 0x28u);  // 0008D28C mov eax, [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0008D290 subss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0008D294 movss [esp], xmm1
    Push(c, c.eax);  // 0008D299 push eax
    Push(c, c.esi);  // 0008D29A push esi
    c.eax = c.ebx;  // 0008D29B mov eax, ebx
    c.ecx = c.edi;  // 0008D29D mov ecx, edi
    CallAt(c, 0x0008CC40, 0x0008D2A4);  // 0008D29F call 0x0008CC40
    c.eax = R32(c.esp + 0x20u);  // 0008D2A4 mov eax, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0008D2A8 add esp, 0x0C
    c.esi = c.esi + 0x50u;  // 0008D2AB add esi, 0x50
    c.edi = c.edi + 0x50u;  // 0008D2AE add edi, 0x50
    c.ebx = c.ebx + 0x50u;  // 0008D2B1 add ebx, 0x50
    c.eax = c.eax - 1u;  // 0008D2B4 dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0008D2B5 mov [esp+0x14], eax
    if (ua != 0) goto loc_0008D270;  // 0008D2B9 jnz 0x0008D270
    c.edi = Pop(c);  // 0008D2BB pop edi
    c.esi = Pop(c);  // 0008D2BC pop esi
    c.ebp = Pop(c);  // 0008D2BD pop ebp
    c.ebx = Pop(c);  // 0008D2BE pop ebx
loc_0008D2BF:
    return Ret(c, 0x14);  // 0008D2BF ret 0x14
}

// NAL_Object_GetField34 (0008D970): (obj): the object's +0x34, 0 for no object
void NAL_Object_GetField34(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0008D970 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0008D976 jz 0x0008D97C
        c.eax = R32(c.eax + 0x34u);  // 0008D978 mov eax, [eax+0x34]
        return Ret(c);  // 0008D97B ret
    }
    c.eax = 0u;  // 0008D97C xor eax, eax
    return Ret(c);  // 0008D97E ret
}

// NAL_List2C_GetField34 (0008D980): (key): the +0x34 of the entry with this key in the list at [0x90982c] (vtable
// +8), 0 when missing
void NAL_List2C_GetField34(X86Context& c) {
    c.ecx = R32(0x90982Cu);  // 0008D980 mov ecx, [0x0090982C]
    c.edx = R32(c.esp + 0x4u);  // 0008D986 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008D98A mov eax, [ecx]
    Push(c, c.edx);  // 0008D98C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008D990);  // 0008D98D call [eax+0x08]
    if (c.eax != 0) {  // 0008D992 jz 0x0008D998
        c.eax = R32(c.eax + 0x34u);  // 0008D994 mov eax, [eax+0x34]
        return Ret(c);  // 0008D997 ret
    }
    c.eax = 0u;  // 0008D998 xor eax, eax
    return Ret(c);  // 0008D99A ret
}

// NAL_List2C_AddRef (0008DB80): (key): the entry with this key found (vtable +8) and its use count (+0x44) raised by
// one; when missing, the list's +0x1c is called with the key
void NAL_List2C_AddRef(X86Context& c) {
    c.ecx = R32(0x90982Cu);  // 0008DB80 mov ecx, [0x0090982C]
    c.eax = R32(c.ecx);  // 0008DB86 mov eax, [ecx]
    Push(c, c.esi);  // 0008DB88 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008DB89 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0008DB8D push esi
    CallAt(c, R32(c.eax + 0x8u), 0x0008DB91);  // 0008DB8E call [eax+0x08]
    if (c.eax != 0) {  // 0008DB93 jz 0x0008DB9A
        W32(c.eax + 0x44u, R32(c.eax + 0x44u) + 1u);  // 0008DB95 inc [eax+0x44]
        c.esi = Pop(c);  // 0008DB98 pop esi
        return Ret(c);  // 0008DB99 ret
    }
    c.ecx = R32(0x90982Cu);  // 0008DB9A mov ecx, [0x0090982C]
    c.edx = R32(c.ecx);  // 0008DBA0 mov edx, [ecx]
    Push(c, c.esi);  // 0008DBA2 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x0008DBA6);  // 0008DBA3 call [edx+0x1C]
    c.esi = Pop(c);  // 0008DBA6 pop esi
    return Ret(c);  // 0008DBA7 ret
}

// NAL_List2C_ReleaseKey (0008DCD0): (key): the entry with this key found and, when there is one, released (vtable
// +0x20 with (entry, 0, 0)); returns 0 when missing
void NAL_List2C_ReleaseKey(X86Context& c) {
    c.ecx = R32(0x90982Cu);  // 0008DCD0 mov ecx, [0x0090982C]
    c.edx = R32(c.esp + 0x4u);  // 0008DCD6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008DCDA mov eax, [ecx]
    Push(c, c.edx);  // 0008DCDC push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008DCE0);  // 0008DCDD call [eax+0x08]
    if (c.eax == 0) {  // 0008DCE2 jnz 0x0008DCE5
        return Ret(c);  // 0008DCE4 ret
    }
    c.ecx = R32(0x90982Cu);  // 0008DCE5 mov ecx, [0x0090982C]
    c.edx = R32(c.ecx);  // 0008DCEB mov edx, [ecx]
    Push(c, 0x0u);  // 0008DCED push 0x00
    Push(c, 0x0u);  // 0008DCEF push 0x00
    Push(c, c.eax);  // 0008DCF1 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0008DCF5);  // 0008DCF2 call [edx+0x20]
    return Ret(c);  // 0008DCF5 ret
}

// NAL_List2C_ReleaseAll (0008DD00): (): the list's ([0x90982c]) +0x18 called with (0, 0, 1)
void NAL_List2C_ReleaseAll(X86Context& c) {
    c.ecx = R32(0x90982Cu);  // 0008DD00 mov ecx, [0x0090982C]
    c.eax = R32(c.ecx);  // 0008DD06 mov eax, [ecx]
    Push(c, 0x1u);  // 0008DD08 push 0x01
    Push(c, 0x0u);  // 0008DD0A push 0x00
    Push(c, 0x0u);  // 0008DD0C push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x0008DD11);  // 0008DD0E call [eax+0x18]
    return Ret(c);  // 0008DD11 ret
}

// NAL_AnimFileList_Find (0008DD20): (key): the anim file with this key in the list at [0x909828] (vtable +8)
void NAL_AnimFileList_Find(X86Context& c) {
    c.ecx = R32(0x909828u);  // 0008DD20 mov ecx, [0x00909828]
    c.edx = R32(c.esp + 0x4u);  // 0008DD26 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008DD2A mov eax, [ecx]
    Push(c, c.edx);  // 0008DD2C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008DD30);  // 0008DD2D call [eax+0x08]
    return Ret(c);  // 0008DD30 ret
}

// NAL_AnimFileList_AddRef (0008DF50): (key): the anim file with this key found and its use count (+0x4c) raised by
// one; when missing, the list's +0x1c is called with the key
void NAL_AnimFileList_AddRef(X86Context& c) {
    c.ecx = R32(0x909828u);  // 0008DF50 mov ecx, [0x00909828]
    c.eax = R32(c.ecx);  // 0008DF56 mov eax, [ecx]
    Push(c, c.esi);  // 0008DF58 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008DF59 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0008DF5D push esi
    CallAt(c, R32(c.eax + 0x8u), 0x0008DF61);  // 0008DF5E call [eax+0x08]
    if (c.eax != 0) {  // 0008DF63 jz 0x0008DF6A
        W32(c.eax + 0x4Cu, R32(c.eax + 0x4Cu) + 1u);  // 0008DF65 inc [eax+0x4C]
        c.esi = Pop(c);  // 0008DF68 pop esi
        return Ret(c);  // 0008DF69 ret
    }
    c.ecx = R32(0x909828u);  // 0008DF6A mov ecx, [0x00909828]
    c.edx = R32(c.ecx);  // 0008DF70 mov edx, [ecx]
    Push(c, c.esi);  // 0008DF72 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x0008DF76);  // 0008DF73 call [edx+0x1C]
    c.esi = Pop(c);  // 0008DF76 pop esi
    return Ret(c);  // 0008DF77 ret
}

// NAL_AnimFileList_FindOrAdd (0008DF80): (key, file): the anim file with this key with its use count (+0x4c) raised
// by one; else file takes the 32-byte key (at +0x10), bit 2 of its flags (+4) and a use count of 1, is fixed up
// (NAL_GroupedAnimFile_Fixup 0x8dd40) and added to the list (vtable +0xc); returns it, or 0 when the fixup failed
void NAL_AnimFileList_FindOrAdd(X86Context& c) {
    c.ecx = R32(0x909828u);  // 0008DF80 mov ecx, [0x00909828]
    c.eax = R32(c.ecx);  // 0008DF86 mov eax, [ecx]
    Push(c, c.esi);  // 0008DF88 push esi
    Push(c, c.edi);  // 0008DF89 push edi
    c.edi = R32(c.esp + 0xCu);  // 0008DF8A mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0008DF8E push edi
    CallAt(c, R32(c.eax + 0x8u), 0x0008DF92);  // 0008DF8F call [eax+0x08]
    c.esi = c.eax;  // 0008DF92 mov esi, eax
    if (c.esi != 0) {  // 0008DF96 jz 0x0008DFA0
        W32(c.esi + 0x4Cu, R32(c.esi + 0x4Cu) + 1u);  // 0008DF98 inc [esi+0x4C]
        c.edi = Pop(c);  // 0008DF9B pop edi
        c.eax = c.esi;  // 0008DF9C mov eax, esi
        c.esi = Pop(c);  // 0008DF9E pop esi
        return Ret(c);  // 0008DF9F ret
    }
    c.esi = R32(c.esp + 0x10u);  // 0008DFA0 mov esi, [esp+0x10]
    c.ecx = R32(c.edi);  // 0008DFA4 mov ecx, [edi]
    W32(c.esi + 0x10u, c.ecx);  // 0008DFA6 mov [esi+0x10], ecx
    c.edx = R32(c.edi + 0x4u);  // 0008DFA9 mov edx, [edi+0x04]
    W32(c.esi + 0x14u, c.edx);  // 0008DFAC mov [esi+0x14], edx
    c.eax = R32(c.edi + 0x8u);  // 0008DFAF mov eax, [edi+0x08]
    W32(c.esi + 0x18u, c.eax);  // 0008DFB2 mov [esi+0x18], eax
    c.ecx = R32(c.edi + 0xCu);  // 0008DFB5 mov ecx, [edi+0x0C]
    W32(c.esi + 0x1Cu, c.ecx);  // 0008DFB8 mov [esi+0x1C], ecx
    c.edx = R32(c.edi + 0x10u);  // 0008DFBB mov edx, [edi+0x10]
    W32(c.esi + 0x20u, c.edx);  // 0008DFBE mov [esi+0x20], edx
    c.eax = R32(c.edi + 0x14u);  // 0008DFC1 mov eax, [edi+0x14]
    W32(c.esi + 0x24u, c.eax);  // 0008DFC4 mov [esi+0x24], eax
    c.ecx = R32(c.edi + 0x18u);  // 0008DFC7 mov ecx, [edi+0x18]
    W32(c.esi + 0x28u, c.ecx);  // 0008DFCA mov [esi+0x28], ecx
    c.edx = R32(c.edi + 0x1Cu);  // 0008DFCD mov edx, [edi+0x1C]
    W32(c.esi + 0x2Cu, c.edx);  // 0008DFD0 mov [esi+0x2C], edx
    c.eax = R32(c.esi + 0x4u);  // 0008DFD3 mov eax, [esi+0x04]
    c.eax = c.eax | 0x4u;  // 0008DFD6 or eax, 0x04
    Push(c, c.esi);  // 0008DFD9 push esi
    W32(c.esi + 0x4Cu, 0x1u);  // 0008DFDA mov dword ptr [esi+0x4C], 0x01
    W32(c.esi + 0x4u, c.eax);  // 0008DFE1 mov [esi+0x04], eax
    CallAt(c, 0x0008DD40, 0x0008DFE9);  // 0008DFE4 call 0x0008DD40
    c.esp = c.esp + 0x4u;  // 0008DFE9 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0008DFEE jnz 0x0008DFF5
        c.edi = Pop(c);  // 0008DFF0 pop edi
        c.eax = 0u;  // 0008DFF1 xor eax, eax
        c.esi = Pop(c);  // 0008DFF3 pop esi
        return Ret(c);  // 0008DFF4 ret
    }
    c.ecx = R32(0x909828u);  // 0008DFF5 mov ecx, [0x00909828]
    c.eax = R32(c.ecx);  // 0008DFFB mov eax, [ecx]
    Push(c, c.esi);  // 0008DFFD push esi
    CallAt(c, R32(c.eax + 0xCu), 0x0008E001);  // 0008DFFE call [eax+0x0C]
    c.edi = Pop(c);  // 0008E001 pop edi
    c.eax = c.esi;  // 0008E002 mov eax, esi
    c.esi = Pop(c);  // 0008E004 pop esi
    return Ret(c);  // 0008E005 ret
}

// NAL_AnimFileList_ReleaseKey (0008E080): (key): the anim file with this key found and, when there is one, released
// (vtable +0x20 with (file, 0, 0)); returns 0 when missing
void NAL_AnimFileList_ReleaseKey(X86Context& c) {
    c.ecx = R32(0x909828u);  // 0008E080 mov ecx, [0x00909828]
    c.edx = R32(c.esp + 0x4u);  // 0008E086 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008E08A mov eax, [ecx]
    Push(c, c.edx);  // 0008E08C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008E090);  // 0008E08D call [eax+0x08]
    if (c.eax == 0) {  // 0008E092 jnz 0x0008E095
        return Ret(c);  // 0008E094 ret
    }
    c.ecx = R32(0x909828u);  // 0008E095 mov ecx, [0x00909828]
    c.edx = R32(c.ecx);  // 0008E09B mov edx, [ecx]
    Push(c, 0x0u);  // 0008E09D push 0x00
    Push(c, 0x0u);  // 0008E09F push 0x00
    Push(c, c.eax);  // 0008E0A1 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0008E0A5);  // 0008E0A2 call [edx+0x20]
    return Ret(c);  // 0008E0A5 ret
}

// NAL_AnimFileList_ReleaseAll (0008E0B0): (): the list's ([0x909828]) +0x18 called with (0, 0, 1)
void NAL_AnimFileList_ReleaseAll(X86Context& c) {
    c.ecx = R32(0x909828u);  // 0008E0B0 mov ecx, [0x00909828]
    c.eax = R32(c.ecx);  // 0008E0B6 mov eax, [ecx]
    Push(c, 0x1u);  // 0008E0B8 push 0x01
    Push(c, 0x0u);  // 0008E0BA push 0x00
    Push(c, 0x0u);  // 0008E0BC push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x0008E0C1);  // 0008E0BE call [eax+0x18]
    return Ret(c);  // 0008E0C1 ret
}

// NAL_AnimObject_BindClass (0008E0F0): (obj): the object's class found by its name (+0x28) in the class map at
// 0x903fe0 (HashStrMap_Find): its vtable (the class's +0x20's +0x2c) given to the object, the vtable's +0x10 and +8
// called on it, +0x50 cleared; returns obj
void NAL_AnimObject_BindClass(X86Context& c) {
    Push(c, c.esi);  // 0008E0F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E0F1 mov esi, [esp+0x08]
    c.eax = c.esi + 0x28u;  // 0008E0F5 lea eax, [esi+0x28]
    Push(c, c.eax);  // 0008E0F8 push eax
    c.ecx = 0x903FE0u;  // 0008E0F9 mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008E103);  // 0008E0FE call 0x00093F10
    c.ecx = R32(c.eax + 0x20u);  // 0008E103 mov ecx, [eax+0x20]
    c.eax = R32(c.ecx + 0x2Cu);  // 0008E106 mov eax, [ecx+0x2C]
    c.ecx = c.esi;  // 0008E109 mov ecx, esi
    W32(c.esi, c.eax);  // 0008E10B mov [esi], eax
    CallAt(c, R32(c.eax + 0x10u), 0x0008E110);  // 0008E10D call [eax+0x10]
    c.edx = R32(c.esi);  // 0008E110 mov edx, [esi]
    c.ecx = c.esi;  // 0008E112 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0008E117);  // 0008E114 call [edx+0x08]
    W32(c.esi + 0x50u, 0x0u);  // 0008E117 mov dword ptr [esi+0x50], 0x00
    c.eax = c.esi;  // 0008E11E mov eax, esi
    c.esi = Pop(c);  // 0008E120 pop esi
    return Ret(c);  // 0008E121 ret
}

// NAL_List38_AddRef (0008E240): (key): the entry with this key in the list at [0x909838] found and its use count
// (+0x48) raised by one; when missing, the list's +0x1c is called with the key
void NAL_List38_AddRef(X86Context& c) {
    c.ecx = R32(0x909838u);  // 0008E240 mov ecx, [0x00909838]
    c.eax = R32(c.ecx);  // 0008E246 mov eax, [ecx]
    Push(c, c.esi);  // 0008E248 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E249 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0008E24D push esi
    CallAt(c, R32(c.eax + 0x8u), 0x0008E251);  // 0008E24E call [eax+0x08]
    if (c.eax != 0) {  // 0008E253 jz 0x0008E25A
        W32(c.eax + 0x48u, R32(c.eax + 0x48u) + 1u);  // 0008E255 inc [eax+0x48]
        c.esi = Pop(c);  // 0008E258 pop esi
        return Ret(c);  // 0008E259 ret
    }
    c.ecx = R32(0x909838u);  // 0008E25A mov ecx, [0x00909838]
    c.edx = R32(c.ecx);  // 0008E260 mov edx, [ecx]
    Push(c, c.esi);  // 0008E262 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x0008E266);  // 0008E263 call [edx+0x1C]
    c.esi = Pop(c);  // 0008E266 pop esi
    return Ret(c);  // 0008E267 ret
}

// NAL_List38_ReleaseKey (0008E2E0): (key): the entry with this key found and, when there is one, released (vtable
// +0x20 with (entry, 0, 0)); returns 0 when missing
void NAL_List38_ReleaseKey(X86Context& c) {
    c.ecx = R32(0x909838u);  // 0008E2E0 mov ecx, [0x00909838]
    c.edx = R32(c.esp + 0x4u);  // 0008E2E6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0008E2EA mov eax, [ecx]
    Push(c, c.edx);  // 0008E2EC push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008E2F0);  // 0008E2ED call [eax+0x08]
    if (c.eax == 0) {  // 0008E2F2 jnz 0x0008E2F5
        return Ret(c);  // 0008E2F4 ret
    }
    c.ecx = R32(0x909838u);  // 0008E2F5 mov ecx, [0x00909838]
    c.edx = R32(c.ecx);  // 0008E2FB mov edx, [ecx]
    Push(c, 0x0u);  // 0008E2FD push 0x00
    Push(c, 0x0u);  // 0008E2FF push 0x00
    Push(c, c.eax);  // 0008E301 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0008E305);  // 0008E302 call [edx+0x20]
    return Ret(c);  // 0008E305 ret
}

// NAL_List38_ReleaseAll (0008E310): (): the list's ([0x909838]) +0x18 called with (0, 0, 1)
void NAL_List38_ReleaseAll(X86Context& c) {
    c.ecx = R32(0x909838u);  // 0008E310 mov ecx, [0x00909838]
    c.eax = R32(c.ecx);  // 0008E316 mov eax, [ecx]
    Push(c, 0x1u);  // 0008E318 push 0x01
    Push(c, 0x0u);  // 0008E31A push 0x00
    Push(c, 0x0u);  // 0008E31C push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x0008E321);  // 0008E31E call [eax+0x18]
    return Ret(c);  // 0008E321 ret
}

// NAL_Controller_UpdateNodes (0008EDF0): this in ecx: the rate (+0x14 over the +0x38 of +0x18's +8) passed to each
// node of the list at +8 (chained by +0xc): a node without a state (+8) gets one from its object's (+0) vtable +0
// with its +4, then the object's vtable +8 is called with (state, &rate)
void NAL_Controller_UpdateNodes(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0008EDF0 push ecx
    c.eax = R32(c.ecx + 0x18u);  // 0008EDF1 mov eax, [ecx+0x18]
    c.edx = R32(c.eax + 0x8u);  // 0008EDF4 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 0008EDF7 movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edx + 0x38u);  // 0008EDFC divss xmm0, [edx+0x38]
    Push(c, c.esi);  // 0008EE01 push esi
    c.esi = R32(c.ecx + 0x8u);  // 0008EE02 mov esi, [ecx+0x08]
    ua = c.esi;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0008EE07 movss [esp+0x04], xmm0
    if (ua == 0) goto loc_0008EE3C;  // 0008EE0D jz 0x0008EE3C
    Push(c, c.edi);  // 0008EE0F push edi
    c.edi = R32(c.esp + 0x8u);  // 0008EE10 mov edi, [esp+0x08]
loc_0008EE14:
    c.eax = R32(c.esi + 0x8u);  // 0008EE14 mov eax, [esi+0x08]
    if (c.eax == 0) {  // 0008EE19 jnz 0x0008EE28
        c.ecx = R32(c.esi);  // 0008EE1B mov ecx, [esi]
        c.edx = R32(c.esi + 0x4u);  // 0008EE1D mov edx, [esi+0x04]
        c.eax = R32(c.ecx);  // 0008EE20 mov eax, [ecx]
        Push(c, c.edx);  // 0008EE22 push edx
        CallAt(c, R32(c.eax), 0x0008EE25);  // 0008EE23 call [eax]
        W32(c.esi + 0x8u, c.eax);  // 0008EE25 mov [esi+0x08], eax
    }
    c.ecx = R32(c.esi);  // 0008EE28 mov ecx, [esi]
    c.edx = R32(c.esi + 0x8u);  // 0008EE2A mov edx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0008EE2D mov eax, [ecx]
    Push(c, c.edi);  // 0008EE2F push edi
    Push(c, c.edx);  // 0008EE30 push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0008EE34);  // 0008EE31 call [eax+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0008EE34 mov esi, [esi+0x0C]
    if (c.esi != 0) goto loc_0008EE14;  // 0008EE39 jnz 0x0008EE14
    c.edi = Pop(c);  // 0008EE3B pop edi
loc_0008EE3C:
    c.esi = Pop(c);  // 0008EE3C pop esi
    c.ecx = Pop(c);  // 0008EE3D pop ecx
    return Ret(c);  // 0008EE3E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0007C540) { decomp::NAL_SignalCounter_SkipStaticStd(ctx); }
DECOMP_FUNC(0007C5C0) { decomp::NAL_Codec_AddChannelCount(ctx); }
DECOMP_FUNC(0007C5D0) { decomp::NAL_Codec_CountChannelsInto(ctx); }
DECOMP_FUNC(0007C8C0) { decomp::NAL_Int1_CopyStateStd(ctx); }
DECOMP_FUNC(0007C920) { decomp::NAL_Codec_CountMaskedChannels(ctx); }
DECOMP_FUNC(0007D260) { decomp::NAL_Codec_SkipWordPerChannel(ctx); }
DECOMP_FUNC(0007D5E0) { decomp::NAL_Codec_SkipPairPerChannel(ctx); }
DECOMP_FUNC(0007D620) { decomp::NAL_Packed8Float1_SkipStaticStd(ctx); }
DECOMP_FUNC(0007D690) { decomp::NAL_Codec_SkipWords(ctx); }
DECOMP_FUNC(0007D6B0) { decomp::NAL_Codec_SkipWordPerChannel2(ctx); }
DECOMP_FUNC(0007D6E0) { decomp::NAL_Float1_CopyStateStd(ctx); }
DECOMP_FUNC(0007DAA0) { decomp::NAL_Codec_Nop4(ctx); }
DECOMP_FUNC(0007E190) { decomp::NAL_Codec_Add12(ctx); }
DECOMP_FUNC(0007F520) { decomp::NAL_Codec_SkipQuadPerChannel(ctx); }
DECOMP_FUNC(0007F8D0) { decomp::NAL_Codec_SkipQuads(ctx); }
DECOMP_FUNC(0007F8F0) { decomp::NAL_Codec_SkipQuadPerChannel2(ctx); }
DECOMP_FUNC(0007F920) { decomp::NAL_Float4_CopyChannelsStd(ctx); }
DECOMP_FUNC(00080C30) { decomp::NAL_Float3_SkipFixedBlockStd(ctx); }
DECOMP_FUNC(00082650) { decomp::NAL_Codec_Call1B9A0Std(ctx); }
DECOMP_FUNC(000828A0) { decomp::NAL_Float2_SkipFixedBlockStd(ctx); }
DECOMP_FUNC(00082EB0) { decomp::NAL_TrajPosOri_ApplyWrapsStd(ctx); }
DECOMP_FUNC(00083490) { decomp::NAL_Codec_Add20(ctx); }
DECOMP_FUNC(000834A0) { decomp::NAL_Codec_Increment(ctx); }
DECOMP_FUNC(00083D20) { decomp::AnimManager_RemoveThunk(ctx); }
DECOMP_FUNC(00083D30) { decomp::AnimManager_NewIterator(ctx); }
DECOMP_FUNC(00083D70) { decomp::AnimIterator_HasMore(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// AnimIterator_DeletingDtor (00083D80): (flags), this in ecx: the vtable set to 0x7c2cd4, the iterator freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
static void AnimIterator_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00083D85 push esi
    c.esi = c.ecx;  // 00083D86 mov esi, ecx
    W32(c.esi, 0x7C2CD4u);  // 00083D88 mov dword ptr [esi], 0x7C2CD4
    if ((ua & ub) != 0) {  // 00083D8E jz 0x00083D99
        Push(c, c.esi);  // 00083D90 push esi
        CallAt(c, 0x000939B0, 0x00083D96);  // 00083D91 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00083D96 add esp, 0x04
    }
    c.eax = c.esi;  // 00083D99 mov eax, esi
    c.esi = Pop(c);  // 00083D9B pop esi
    return Ret(c, 0x4);  // 00083D9C ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00083D80) { decomp::exact::AnimIterator_DeletingDtor(ctx); }
DECOMP_FUNC(00086CF0) { decomp::NAL_ReadFloatLE(ctx); }
DECOMP_FUNC(00086D70) { decomp::NAL_HashPair(ctx); }
DECOMP_FUNC(00086D90) { decomp::NAL_GetBlockSize4000(ctx); }
DECOMP_FUNC(00086E30) { decomp::NAL_Ref_GetField8C(ctx); }
DECOMP_FUNC(00086E40) { decomp::NAL_Ref_GetField90(ctx); }
DECOMP_FUNC(00086F20) { decomp::NAL_PoseBuffer_SetBoneTransform(ctx); }
DECOMP_FUNC(00086F90) { decomp::NAL_PoseBuffer_SetBonePosition(ctx); }
DECOMP_FUNC(00086FE0) { decomp::NAL_PoseBuffer_SetBoneRotation(ctx); }
DECOMP_FUNC(00087DB0) { decomp::NAL_Skeleton_BoneTransformRef(ctx); }
DECOMP_FUNC(0008D250) { decomp::NAL_Packed16EntropyIKSpin_LerpArray(ctx); }
DECOMP_FUNC(0008D970) { decomp::NAL_Object_GetField34(ctx); }
DECOMP_FUNC(0008D980) { decomp::NAL_List2C_GetField34(ctx); }
DECOMP_FUNC(0008DB80) { decomp::NAL_List2C_AddRef(ctx); }
DECOMP_FUNC(0008DCD0) { decomp::NAL_List2C_ReleaseKey(ctx); }
DECOMP_FUNC(0008DD00) { decomp::NAL_List2C_ReleaseAll(ctx); }
DECOMP_FUNC(0008DD20) { decomp::NAL_AnimFileList_Find(ctx); }
DECOMP_FUNC(0008DF50) { decomp::NAL_AnimFileList_AddRef(ctx); }
DECOMP_FUNC(0008DF80) { decomp::NAL_AnimFileList_FindOrAdd(ctx); }
DECOMP_FUNC(0008E080) { decomp::NAL_AnimFileList_ReleaseKey(ctx); }
DECOMP_FUNC(0008E0B0) { decomp::NAL_AnimFileList_ReleaseAll(ctx); }
DECOMP_FUNC(0008E0F0) { decomp::NAL_AnimObject_BindClass(ctx); }
DECOMP_FUNC(0008E240) { decomp::NAL_List38_AddRef(ctx); }
DECOMP_FUNC(0008E2E0) { decomp::NAL_List38_ReleaseKey(ctx); }
DECOMP_FUNC(0008E310) { decomp::NAL_List38_ReleaseAll(ctx); }
DECOMP_FUNC(0008EDF0) { decomp::NAL_Controller_UpdateNodes(ctx); }
