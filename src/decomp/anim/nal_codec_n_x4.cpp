// anim/nal_codec_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_Quat_SkipBlock_81B10 (00081B10): NAL_Quat_SkipBlock; as NAL_SKIP_BLOCK(00081B10, 0x10, 4, 0x10, 0x10) was
void NAL_Quat_SkipBlock_81B10(X86Context& c) {
    Push(c, c.ebp);  // 00081B10 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00081B11 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00081B15 push esi
    c.esi = R32(c.esp + 0x10u);  // 00081B16 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 00081B1A mov eax, [esi]
    c.eax = c.eax + 0xFu;  // 00081B1C add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00081B1F and eax, 0xFFFFFFF0
    W32(c.esi, c.eax);  // 00081B22 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00081B24 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081B27 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 00081B2A push edi
    c.edi = 0u;  // 00081B2B xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_00081B81;  // 00081B2F jle 0x00081B81
    Push(c, c.ebx);  // 00081B31 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00081B32 mov ebx, [esp+0x1C]
loc_00081B36:
    c.ecx = R32(c.eax + 0x24u);  // 00081B36 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00081B39 add ecx, edi
    c.eax = c.ecx;  // 00081B3B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081B3D cdq
    c.edx = c.edx & 0x1Fu;  // 00081B3E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081B41 add eax, edx
    c.edx = R32(c.ebp);  // 00081B43 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00081B46 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081B49 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081B4C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00081B51 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081B53 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00081B59 jz 0x00081B71
        c.eax = R32(c.ebx);  // 00081B5B mov eax, [ebx]
        c.ecx = R32(c.esp + 0x20u);  // 00081B5D mov ecx, [esp+0x20]
        c.eax = c.eax + 0x3u;  // 00081B61 add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 00081B64 and eax, 0xFFFFFFFC
        c.ecx = c.ecx << 4u;  // 00081B67 shl ecx, 0x04
        c.eax = c.eax + c.ecx;  // 00081B6A add eax, ecx
        W32(c.ebx, c.eax);  // 00081B6C mov [ebx], eax
        W32(c.esi, R32(c.esi) + 0x10u);  // 00081B6E add dword ptr [esi], 0x10
    }
    c.ebp = R32(c.esp + 0x14u);  // 00081B71 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00081B75 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081B78 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00081B7B inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00081B36;  // 00081B7E jl 0x00081B36
    c.ebx = Pop(c);  // 00081B80 pop ebx
loc_00081B81:
    c.edi = Pop(c);  // 00081B81 pop edi
    c.esi = Pop(c);  // 00081B82 pop esi
    c.ebp = Pop(c);  // 00081B83 pop ebp
    return Ret(c, 0x10);  // 00081B84 ret 0x10
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00081B10) { decomp::exact::NAL_Quat_SkipBlock_81B10(ctx); }
