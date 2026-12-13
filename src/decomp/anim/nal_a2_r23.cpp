// agent 2, round 23: anim codec stream skipping and float4 channel merging, drafted by tools/decomp/draft.py and
// reviewed against the game's listing, register for register (src/decomp/regs.h); checked with made-up cases
// (tools/decomp/tests/a2_r23.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_Codec_SkipByteStringTriples8 (0007E7F0): (context, &n, &cursor, unused): stream B (+0xc) aligned and moved 4
// on, stream A (+8) aligned; for each channel of the group (+4: +0x24 the first, +0x28 the count) that is masked (bit
// of +0x54 of the context's first word) the cursor moved past three length-prefixed strings and n raised by 3; stream
// A moved 12 on per channel; the loop's tail runs on into 0x7e885 (ret 0x10)
void NAL_Codec_SkipByteStringTriples8(X86Context& c) {
    Push(c, c.ebx);  // 0007E7F0 push ebx
    Push(c, c.edi);  // 0007E7F1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0007E7F2 mov edi, [esp+0x0C]
    c.ecx = R32(c.edi + 0xCu);  // 0007E7F6 mov ecx, [edi+0x0C]
    c.edx = R32(c.ecx);  // 0007E7F9 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0007E7FB mov eax, [edi+0x08]
    c.edx = c.edx + 0x3u;  // 0007E7FE add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007E801 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 0007E804 add edx, 0x04
    W32(c.ecx, c.edx);  // 0007E807 mov [ecx], edx
    c.ecx = R32(c.eax);  // 0007E809 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007E80B add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007E80E and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007E811 mov [eax], ecx
    W32(c.esp + 0xCu, c.eax);  // 0007E813 mov [esp+0x0C], eax
    c.eax = R32(c.edi + 0x4u);  // 0007E817 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007E81A mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007E81D xor ebx, ebx
    if (int32_t(c.ecx) > 0) {  // 0007E821 jle 0x0007E88C
        Push(c, c.ebp);  // 0007E823 push ebp
        Push(c, c.esi);  // 0007E824 push esi
        c.esi = R32(c.esp + 0x1Cu);  // 0007E825 mov esi, [esp+0x1C]
        c.esp = c.esp;  // 0007E829 lea esp, [esp]
        c.ecx = R32(c.eax + 0x24u);  // 0007E830 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.ebx;  // 0007E833 add ecx, ebx
        c.eax = c.ecx;  // 0007E835 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007E837 cdq
        c.edx = c.edx & 0x1Fu;  // 0007E838 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007E83B add eax, edx
        c.edx = R32(c.edi);  // 0007E83D mov edx, [edi]
        c.edx = R32(c.edx + 0x54u);  // 0007E83F mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007E842 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007E845 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007E84A shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007E84C sar eax, 0x05
        if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007E852 jz 0x0007E878
            c.eax = R32(c.esi);  // 0007E854 mov eax, [esi]
            c.ecx = uint32_t(R8(c.eax));  // 0007E856 movzx ecx, byte ptr [eax]
            c.eax = c.ecx + c.eax * 1 + 0x1u;  // 0007E859 lea eax, [ecx+eax*1+0x01]
            W32(c.esi, c.eax);  // 0007E85D mov [esi], eax
            c.edx = uint32_t(R8(c.eax));  // 0007E85F movzx edx, byte ptr [eax]
            c.edx = c.edx + 1u;  // 0007E862 inc edx
            c.eax = c.eax + c.edx;  // 0007E863 add eax, edx
            W32(c.esi, c.eax);  // 0007E865 mov [esi], eax
            c.eax = uint32_t(R8(c.eax));  // 0007E867 movzx eax, byte ptr [eax]
            c.edx = R32(c.esi);  // 0007E86A mov edx, [esi]
            c.eax = c.eax + 1u;  // 0007E86C inc eax
            c.edx = c.edx + c.eax;  // 0007E86D add edx, eax
            c.eax = R32(c.esp + 0x18u);  // 0007E86F mov eax, [esp+0x18]
            W32(c.esi, c.edx);  // 0007E873 mov [esi], edx
            W32(c.eax, R32(c.eax) + 0x3u);  // 0007E875 add dword ptr [eax], 0x03
        }
        c.eax = R32(c.esp + 0x14u);  // 0007E878 mov eax, [esp+0x14]
        W32(c.eax, R32(c.eax) + 0xCu);  // 0007E87C add dword ptr [eax], 0x0C
        c.eax = R32(c.edi + 0x4u);  // 0007E87F mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x28u);  // 0007E882 mov ecx, [eax+0x28]
        return Jump(c, 0x0007E885);  // 0007E882 runs on into 0007E885
    }
    c.edi = Pop(c);  // 0007E88C pop edi
    c.ebx = Pop(c);  // 0007E88D pop ebx
    return Ret(c, 0x10);  // 0007E88E ret 0x10
}

// NAL_Float4_MergeChannels (0007FEF0): (context, dst, &cursor, defaults, offsets): the cursor aligned to 4, stream B
// (+0xc) aligned and moved 4 on, stream A (+8) aligned; for each channel of the group (+4: +0x24 the first, +0x28 the
// count) whose offset (offsets[first + i]) is not negative the 16 bytes at dst + offset taken from the cursor (moved
// 16 on) when the channel is masked (bit of +0x54 of the context's first word), else from defaults + offset; a masked
// channel without an offset still moves the cursor 16 on; stream A moved 4 on per channel; runs on into its return
// (0x7ffff)
void NAL_Float4_MergeChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007FEF0 push ecx
    Push(c, c.ebx);  // 0007FEF1 push ebx
    Push(c, c.ebp);  // 0007FEF2 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007FEF3 mov ebp, [esp+0x18]
    c.edx = R32(c.ebp);  // 0007FEF7 mov edx, [ebp]
    c.edx = c.edx + 0x3u;  // 0007FEFA add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007FEFD and edx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007FF00 push esi
    c.esi = R32(c.esp + 0x14u);  // 0007FF01 mov esi, [esp+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0007FF05 mov eax, [esi+0x08]
    c.ecx = R32(c.esi + 0xCu);  // 0007FF08 mov ecx, [esi+0x0C]
    W32(c.ebp, c.edx);  // 0007FF0B mov [ebp], edx
    c.edx = R32(c.ecx);  // 0007FF0E mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007FF10 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007FF13 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 0007FF16 add edx, 0x04
    W32(c.ecx, c.edx);  // 0007FF19 mov [ecx], edx
    c.ecx = R32(c.eax);  // 0007FF1B mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007FF1D add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007FF20 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007FF23 mov [eax], ecx
    W32(c.esp + 0xCu, c.eax);  // 0007FF25 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 0007FF29 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FF2C mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007FF2F xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007FFFB;  // 0007FF33 jle 0x0007FFFB
    Push(c, c.edi);  // 0007FF39 push edi
loc_0007FF3A:
    c.eax = R32(c.eax + 0x24u);  // 0007FF3A mov eax, [eax+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0007FF3D mov edx, [esp+0x28]
    c.ecx = c.eax + c.ebx * 1;  // 0007FF41 lea ecx, [eax+ebx*1]
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007FF48 jl 0x0007FFC1
        c.ecx = R32(c.esi + 0x4u);  // 0007FF4A mov ecx, [esi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 0007FF4D mov eax, [ecx+0x24]
        c.ecx = c.eax + c.ebx * 1;  // 0007FF50 lea ecx, [eax+ebx*1]
        c.eax = R32(c.edx + c.ecx * 4);  // 0007FF53 mov eax, [edx+ecx*4]
        c.edx = R32(c.esp + 0x24u);  // 0007FF56 mov edx, [esp+0x24]
        c.edx = c.edx + c.eax;  // 0007FF5A add edx, eax
        W32(c.esp + 0x18u, c.edx);  // 0007FF5C mov [esp+0x18], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0007FF60 mov edx, [esp+0x1C]
        c.edi = c.eax + c.edx * 1;  // 0007FF64 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 0007FF67 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007FF69 cdq
        c.edx = c.edx & 0x1Fu;  // 0007FF6A and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007FF6D add eax, edx
        c.edx = R32(c.esi);  // 0007FF6F mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0007FF71 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007FF74 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007FF77 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007FF7C shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007FF7E sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x20u);  // 0007FF84 mov ebp, [esp+0x20]
        if ((ua & ub) != 0) {  // 0007FF88 jz 0x0007FFA5
            c.eax = R32(c.ebp);  // 0007FF8A mov eax, [ebp]
            c.ecx = R32(c.eax);  // 0007FF8D mov ecx, [eax]
            W32(c.edi, c.ecx);  // 0007FF8F mov [edi], ecx
            c.edx = R32(c.eax + 0x4u);  // 0007FF91 mov edx, [eax+0x04]
            W32(c.edi + 0x4u, c.edx);  // 0007FF94 mov [edi+0x04], edx
            c.ecx = R32(c.eax + 0x8u);  // 0007FF97 mov ecx, [eax+0x08]
            W32(c.edi + 0x8u, c.ecx);  // 0007FF9A mov [edi+0x08], ecx
            c.edx = R32(c.eax + 0xCu);  // 0007FF9D mov edx, [eax+0x0C]
            W32(c.edi + 0xCu, c.edx);  // 0007FFA0 mov [edi+0x0C], edx
            goto loc_0007FFE0;  // 0007FFA3 jmp 0x0007FFE0
        }
        c.eax = R32(c.esp + 0x18u);  // 0007FFA5 mov eax, [esp+0x18]
        c.ecx = R32(c.eax);  // 0007FFA9 mov ecx, [eax]
        W32(c.edi, c.ecx);  // 0007FFAB mov [edi], ecx
        c.edx = R32(c.eax + 0x4u);  // 0007FFAD mov edx, [eax+0x04]
        W32(c.edi + 0x4u, c.edx);  // 0007FFB0 mov [edi+0x04], edx
        c.ecx = R32(c.eax + 0x8u);  // 0007FFB3 mov ecx, [eax+0x08]
        W32(c.edi + 0x8u, c.ecx);  // 0007FFB6 mov [edi+0x08], ecx
        c.edx = R32(c.eax + 0xCu);  // 0007FFB9 mov edx, [eax+0x0C]
        W32(c.edi + 0xCu, c.edx);  // 0007FFBC mov [edi+0x0C], edx
        goto loc_0007FFE4;  // 0007FFBF jmp 0x0007FFE4
    }
    c.eax = c.ecx;  // 0007FFC1 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007FFC3 cdq
    c.edx = c.edx & 0x1Fu;  // 0007FFC4 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007FFC7 add eax, edx
    c.edx = R32(c.esi);  // 0007FFC9 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007FFCB mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007FFCE and ecx, 0x1F
    c.edi = 0x1u;  // 0007FFD1 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0007FFD6 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007FFD8 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_0007FFE4;  // 0007FFDE jz 0x0007FFE4
loc_0007FFE0:
    W32(c.ebp, R32(c.ebp) + 0x10u);  // 0007FFE0 add dword ptr [ebp], 0x10
loc_0007FFE4:
    c.eax = R32(c.esp + 0x10u);  // 0007FFE4 mov eax, [esp+0x10]
    W32(c.eax, R32(c.eax) + 0x4u);  // 0007FFE8 add dword ptr [eax], 0x04
    c.eax = R32(c.esi + 0x4u);  // 0007FFEB mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FFEE mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007FFF1 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007FF3A;  // 0007FFF4 jl 0x0007FF3A
    c.edi = Pop(c);  // 0007FFFA pop edi
loc_0007FFFB:
    c.esi = Pop(c);  // 0007FFFB pop esi
    c.ebp = Pop(c);  // 0007FFFC pop ebp
    c.ebx = Pop(c);  // 0007FFFD pop ebx
    c.ecx = Pop(c);  // 0007FFFE pop ecx
    return Jump(c, 0x0007FFFF);  // 0007FFFE runs on into 0007FFFF
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0007E7F0) { decomp::NAL_Codec_SkipByteStringTriples8(ctx); }
DECOMP_FUNC(0007FEF0) { decomp::NAL_Float4_MergeChannels(ctx); }
