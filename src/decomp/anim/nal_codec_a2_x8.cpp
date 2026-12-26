// anim/nal_codec: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_Packed16EntropyFloat3_DecodeFrames (0007EBD0)
// NAL_Packed16EntropyFloat3_DecodeFrames: the same for packed 16-bit entropy coded float3 channels, seven arguments:
// the outputs *second (aligned to 2, moved 6 a channel) and *third (aligned to 4, moved 0x30), the fourth to seventh
// passed on (0x0007ecd0); the second argument's slot keeps the base and the third's counts the channels
void NAL_Packed16EntropyFloat3_DecodeFrames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007EBD0 sub esp, 0x08
    Push(c, c.ebx);  // 0007EBD3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007EBD4 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0007EBD8 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007EBD9 mov ebp, [esp+0x14]
    c.ecx = R32(c.ebp + 0xCu);  // 0007EBDD mov ecx, [ebp+0x0C]
    Push(c, c.esi);  // 0007EBE0 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007EBE1 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 0007EBE4 push edi
    c.edi = R32(c.esp + 0x24u);  // 0007EBE5 mov edi, [esp+0x24]
    c.eax = R32(c.edi);  // 0007EBE9 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007EBEB add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007EBEE and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007EBF1 mov [edi], eax
    c.edx = R32(c.ebx);  // 0007EBF3 mov edx, [ebx]
    c.edx = c.edx + 1u;  // 0007EBF5 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 0007EBF6 and edx, 0xFFFFFFFE
    W32(c.ebx, c.edx);  // 0007EBF9 mov [ebx], edx
    c.eax = R32(c.ecx);  // 0007EBFB mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 0007EBFD add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007EC00 and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 0007EC03 mov [ecx], eax
    c.edx = R32(c.esi);  // 0007EC05 mov edx, [esi]
    W32(c.esp + 0x20u, c.eax);  // 0007EC07 mov [esp+0x20], eax
    c.eax = c.eax + 0x4u;  // 0007EC0B add eax, 0x04
    W32(c.ecx, c.eax);  // 0007EC0E mov [ecx], eax
    c.eax = R32(c.esi);  // 0007EC10 mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0007EC12 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007EC15 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0007EC18 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007EC1A mov eax, [ebp+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0007EC1D mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x28u);  // 0007EC21 mov ecx, [eax+0x28]
    W32(c.esp + 0x14u, c.edx);  // 0007EC24 mov [esp+0x14], edx
    c.edx = 0u;  // 0007EC28 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0007EC2C mov [esp+0x24], edx
    if (int32_t(ua) <= 0) goto loc_0007ECBD;  // 0007EC30 jle 0x0007ECBD
loc_0007EC36:
    c.ecx = R32(c.eax + 0x24u);  // 0007EC36 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007EC39 add ecx, edx
    c.eax = c.ecx;  // 0007EC3B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007EC3D cdq
    c.edx = c.edx & 0x1Fu;  // 0007EC3E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007EC41 add eax, edx
    c.edx = R32(c.ebp);  // 0007EC43 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007EC46 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007EC49 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007EC4C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007EC51 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007EC53 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_0007EC9B;  // 0007EC59 jz 0x0007EC9B
    c.eax = R32(c.esp + 0x10u);  // 0007EC5B mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0007EC5F mov ecx, [eax]
    c.edx = R32(c.esi);  // 0007EC61 mov edx, [esi]
    c.eax = R32(c.esp + 0x20u);  // 0007EC63 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 0007EC67 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0007EC68 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 0007EC6C push edx
    c.edx = R32(c.esp + 0x3Cu);  // 0007EC6D mov edx, [esp+0x3C]
    Push(c, c.eax);  // 0007EC71 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 0007EC72 mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 0007EC76 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0007EC77 mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 0007EC7B push edx
    c.edx = R32(c.esp + 0x3Cu);  // 0007EC7C mov edx, [esp+0x3C]
    Push(c, c.eax);  // 0007EC80 push eax
    c.eax = R32(c.ebx);  // 0007EC81 mov eax, [ebx]
    Push(c, c.ecx);  // 0007EC83 push ecx
    c.ecx = R32(c.edi);  // 0007EC84 mov ecx, [edi]
    Push(c, c.edx);  // 0007EC86 push edx
    Push(c, c.eax);  // 0007EC87 push eax
    Push(c, c.ecx);  // 0007EC88 push ecx
    CallAt(c, 0x0007ECD0, 0x0007EC8E);  // 0007EC89 call 0x0007ECD0
    W32(c.edi, R32(c.edi) + 0x30u);  // 0007EC8E add dword ptr [edi], 0x30
    c.eax = R32(c.ebx);  // 0007EC91 mov eax, [ebx]
    c.esp = c.esp + 0x28u;  // 0007EC93 add esp, 0x28
    c.eax = c.eax + 0x6u;  // 0007EC96 add eax, 0x06
    W32(c.ebx, c.eax);  // 0007EC99 mov [ebx], eax
loc_0007EC9B:
    c.eax = R32(c.esi);  // 0007EC9B mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007EC9D mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 0007ECA1 mov edx, [esp+0x24]
    c.eax = c.eax + 0xCu;  // 0007ECA5 add eax, 0x0C
    W32(c.esi, c.eax);  // 0007ECA8 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007ECAA mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007ECAD mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007ECB0 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 0007ECB3 mov [esp+0x24], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007EC36;  // 0007ECB7 jl 0x0007EC36
loc_0007ECBD:
    c.edi = Pop(c);  // 0007ECBD pop edi
    c.esi = Pop(c);  // 0007ECBE pop esi
    c.ebp = Pop(c);  // 0007ECBF pop ebp
    c.ebx = Pop(c);  // 0007ECC0 pop ebx
    c.esp = c.esp + 0x8u;  // 0007ECC1 add esp, 0x08
    return Ret(c, 0x1C);  // 0007ECC4 ret 0x1C
}

// NAL_Packed8EntropyFloat4_DecodeBlock (000804C0)
// NAL_Packed8EntropyFloat4_DecodeBlock: a block of the packed 8-bit entropy coded float4 channels of the context
// (first argument {anim, group, &stream A, &stream B}): stream B aligned to 4 is the block's base and moves 4, stream
// A aligned to 4 (its cursor before that kept); each marked channel decoded (0x00080590: the output (*second
// argument), the third to fifth arguments, the old A cursor, the base, the A and B cursors) and the output moved 4.
// The game's esp at the return address
void NAL_Packed8EntropyFloat4_DecodeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 000804C0 sub esp, 0x0C
    Push(c, c.ebp);  // 000804C3 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000804C4 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 000804C8 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 000804CB push esi
    c.esi = R32(c.ebp + 0x8u);  // 000804CC mov esi, [ebp+0x08]
    Push(c, c.edi);  // 000804CF push edi
    c.edi = R32(c.eax);  // 000804D0 mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 000804D2 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000804D5 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 000804D8 mov [eax], edi
    c.ecx = R32(c.esi);  // 000804DA mov ecx, [esi]
    W32(c.esp + 0x10u, c.eax);  // 000804DC mov [esp+0x10], eax
    c.edx = c.edi + 0x4u;  // 000804E0 lea edx, [edi+0x04]
    W32(c.eax, c.edx);  // 000804E3 mov [eax], edx
    c.eax = R32(c.esi);  // 000804E5 mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 000804E7 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000804EA and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 000804ED mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 000804EF mov eax, [ebp+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 000804F2 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x28u);  // 000804F6 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000804F9 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0xCu, c.edx);  // 000804FD mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_0008057D;  // 00080501 jle 0x0008057D
    Push(c, c.ebx);  // 00080503 push ebx
    c.ebx = R32(c.esp + 0x24u);  // 00080504 mov ebx, [esp+0x24]
loc_00080508:
    c.ecx = R32(c.eax + 0x24u);  // 00080508 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0008050B add ecx, edx
    c.eax = c.ecx;  // 0008050D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008050F cdq
    c.edx = c.edx & 0x1Fu;  // 00080510 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00080513 add eax, edx
    c.edx = R32(c.ebp);  // 00080515 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00080518 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008051B and ecx, 0x1F
    c.ebp = 0x1u;  // 0008051E mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00080523 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00080525 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0008052B jz 0x0008055E
        c.eax = R32(c.esp + 0x14u);  // 0008052D mov eax, [esp+0x14]
        c.ecx = R32(c.eax);  // 00080531 mov ecx, [eax]
        c.edx = R32(c.esi);  // 00080533 mov edx, [esi]
        c.eax = R32(c.esp + 0x18u);  // 00080535 mov eax, [esp+0x18]
        Push(c, c.ecx);  // 00080539 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0008053A mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0008053E push edx
        c.edx = R32(c.esp + 0x34u);  // 0008053F mov edx, [esp+0x34]
        Push(c, c.edi);  // 00080543 push edi
        Push(c, c.eax);  // 00080544 push eax
        c.eax = R32(c.esp + 0x38u);  // 00080545 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 00080549 push ecx
        c.ecx = R32(c.ebx);  // 0008054A mov ecx, [ebx]
        Push(c, c.edx);  // 0008054C push edx
        Push(c, c.eax);  // 0008054D push eax
        Push(c, c.ecx);  // 0008054E push ecx
        CallAt(c, 0x00080590, 0x00080554);  // 0008054F call 0x00080590
        c.eax = R32(c.ebx);  // 00080554 mov eax, [ebx]
        c.esp = c.esp + 0x20u;  // 00080556 add esp, 0x20
        c.eax = c.eax + 0x4u;  // 00080559 add eax, 0x04
        W32(c.ebx, c.eax);  // 0008055C mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0008055E mov eax, [esi]
    c.ebp = R32(c.esp + 0x20u);  // 00080560 mov ebp, [esp+0x20]
    c.edx = R32(c.esp + 0x10u);  // 00080564 mov edx, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 00080568 add eax, 0x0C
    W32(c.esi, c.eax);  // 0008056B mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0008056D mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080570 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00080573 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00080576 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00080508;  // 0008057A jl 0x00080508
    c.ebx = Pop(c);  // 0008057C pop ebx
loc_0008057D:
    c.edi = Pop(c);  // 0008057D pop edi
    c.esi = Pop(c);  // 0008057E pop esi
    c.ebp = Pop(c);  // 0008057F pop ebp
    c.esp = c.esp + 0xCu;  // 00080580 add esp, 0x0C
    return Ret(c, 0x14);  // 00080583 ret 0x14
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007EBD0) { decomp::exact::NAL_Packed16EntropyFloat3_DecodeFrames(ctx); }
DECOMP_FUNC(000804C0) { decomp::exact::NAL_Packed8EntropyFloat4_DecodeBlock(ctx); }
