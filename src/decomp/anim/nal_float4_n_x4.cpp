// anim/nal_float4_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_PackedEntropyFloat4_BeginBlock (00080070)
void NAL_PackedEntropyFloat4_BeginBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00080070 sub esp, 0x08
    Push(c, c.ebx);  // 00080073 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00080074 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 00080078 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0008007A add ecx, 0x03
    Push(c, c.ebp);  // 0008007D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0008007E mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 00080082 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00080085 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 00080088 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00080089 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0008008C mov [ebx], ecx
    Push(c, c.edi);  // 0008008E push edi
    c.edi = R32(c.eax);  // 0008008F mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 00080091 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00080094 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 00080097 mov [eax], edi
    c.edx = R32(c.esi);  // 00080099 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0008009B mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0008009F lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 000800A2 mov [eax], ecx
    c.edx = R32(c.esi);  // 000800A4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 000800A6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000800A9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 000800AC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 000800AE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 000800B2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000800B5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000800B8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 000800BC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_00080131;  // 000800C0 jle 0x00080131
loc_000800C2:
    c.ecx = R32(c.eax + 0x24u);  // 000800C2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 000800C5 add ecx, edx
    c.eax = c.ecx;  // 000800C7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000800C9 cdq
    c.edx = c.edx & 0x1Fu;  // 000800CA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000800CD add eax, edx
    c.edx = R32(c.ebp);  // 000800CF mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000800D2 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000800D5 and ecx, 0x1F
    c.ebp = 0x1u;  // 000800D8 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000800DD shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000800DF sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000800E5 jz 0x00080113
        c.eax = R32(c.esp + 0x10u);  // 000800E7 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 000800EB mov ecx, [eax]
        c.edx = R32(c.esi);  // 000800ED mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 000800EF mov eax, [esp+0x14]
        Push(c, c.ecx);  // 000800F3 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 000800F4 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 000800F8 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 000800F9 mov edx, [esp+0x2C]
        Push(c, c.edi);  // 000800FD push edi
        Push(c, c.eax);  // 000800FE push eax
        c.eax = R32(c.ebx);  // 000800FF mov eax, [ebx]
        Push(c, c.ecx);  // 00080101 push ecx
        Push(c, c.edx);  // 00080102 push edx
        Push(c, c.eax);  // 00080103 push eax
        CallAt(c, 0x00080D60, 0x00080109);  // 00080104 call 0x00080D60
        c.eax = R32(c.ebx);  // 00080109 mov eax, [ebx]
        c.esp = c.esp + 0x1Cu;  // 0008010B add esp, 0x1C
        c.eax = c.eax + 0x40u;  // 0008010E add eax, 0x40
        W32(c.ebx, c.eax);  // 00080111 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 00080113 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 00080115 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 00080119 mov edx, [esp+0x20]
    c.eax = c.eax + 0xCu;  // 0008011D add eax, 0x0C
    W32(c.esi, c.eax);  // 00080120 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00080122 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080125 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00080128 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0008012B mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000800C2;  // 0008012F jl 0x000800C2
loc_00080131:
    c.edi = Pop(c);  // 00080131 pop edi
    c.esi = Pop(c);  // 00080132 pop esi
    c.ebp = Pop(c);  // 00080133 pop ebp
    c.ebx = Pop(c);  // 00080134 pop ebx
    c.esp = c.esp + 0x8u;  // 00080135 add esp, 0x08
    return Ret(c, 0x10);  // 00080138 ret 0x10
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00080070) { decomp::exact::NAL_PackedEntropyFloat4_BeginBlock(ctx); }
