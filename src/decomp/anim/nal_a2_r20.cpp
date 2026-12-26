// agent 2, round 20: NAL codec channel decoders and anim list iterators, drafted by tools/decomp/draft.py and
// reviewed against the game's listing, register for register (src/decomp/regs.h); checked with made-up cases
// (tools/decomp/tests/a2_r20.h) and autotest.py.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_Int1_DecodeChannelsCounted (0007C3E0): (context, dst offset, &cursor, src offset, slots): for each channel of
// the group with a slot (slots[ch] >= 0): the byte at slot+dst offset read from the cursor when the channel's mask
// bit is set (cursor and stream B moved one on), else copied from slot+src offset; masked channels without a slot
// still move both on (ret 0x14)
void NAL_Int1_DecodeChannelsCounted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007C3E0 push ebx
    Push(c, c.esi);  // 0007C3E1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0007C3E2 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 0007C3E6 mov eax, [esi+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 0007C3E9 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 0007C3ED mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C3F0 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007C3F3 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007C499;  // 0007C3F7 jle 0x0007C499
    Push(c, c.ebp);  // 0007C3FD push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007C3FE mov ebp, [esp+0x18]
    Push(c, c.edi);  // 0007C402 push edi
loc_0007C403:
    c.ecx = R32(c.eax + 0x24u);  // 0007C403 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0007C406 mov edx, [esp+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007C40A add ecx, ebx
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007C410 jl 0x0007C45C
        c.eax = R32(c.esi + 0x4u);  // 0007C412 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0007C415 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.ebx;  // 0007C418 add ecx, ebx
        c.edi = R32(c.edx + c.ecx * 4);  // 0007C41A mov edi, [edx+ecx*4]
        c.eax = c.ecx;  // 0007C41D mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C41F cdq
        c.edx = c.edx & 0x1Fu;  // 0007C420 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007C423 add eax, edx
        c.edx = R32(c.esi);  // 0007C425 mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0007C427 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007C42A and ecx, 0x1F
        c.ebp = 0x1u;  // 0007C42D mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007C432 shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C434 sar eax, 0x05
        c.ecx = R32(c.edx + c.eax * 4);  // 0007C437 mov ecx, [edx+eax*4]
        c.edx = R32(c.esp + 0x18u);  // 0007C43A mov edx, [esp+0x18]
        ua = c.ebp; ub = c.ecx;
        c.ebp = R32(c.esp + 0x1Cu);  // 0007C440 mov ebp, [esp+0x1C]
        if ((ua & ub) != 0) {  // 0007C444 jz 0x0007C450
            c.eax = R32(c.ebp);  // 0007C446 mov eax, [ebp]
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007C449 mov cl, byte ptr [eax]
            W8(c.edi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 0007C44B mov byte ptr [edi+edx*1], cl
            goto loc_0007C47B;  // 0007C44E jmp 0x0007C47B
        }
        c.eax = R32(c.esp + 0x20u);  // 0007C450 mov eax, [esp+0x20]
        SetLow8(c.ecx, uint32_t(R8(c.edi + c.eax * 1)));  // 0007C454 mov cl, byte ptr [edi+eax*1]
        W8(c.edi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 0007C457 mov byte ptr [edi+edx*1], cl
        goto loc_0007C488;  // 0007C45A jmp 0x0007C488
    }
    c.eax = c.ecx;  // 0007C45C mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C45E cdq
    c.edx = c.edx & 0x1Fu;  // 0007C45F and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C462 add eax, edx
    c.edx = R32(c.esi);  // 0007C464 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007C466 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C469 and ecx, 0x1F
    c.edi = 0x1u;  // 0007C46C mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0007C471 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C473 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_0007C488;  // 0007C479 jz 0x0007C488
loc_0007C47B:
    c.edx = R32(c.ebp);  // 0007C47B mov edx, [ebp]
    c.eax = R32(c.esp + 0x14u);  // 0007C47E mov eax, [esp+0x14]
    c.edx = c.edx + 1u;  // 0007C482 inc edx
    W32(c.ebp, c.edx);  // 0007C483 mov [ebp], edx
    W32(c.eax, R32(c.eax) + 1u);  // 0007C486 inc [eax]
loc_0007C488:
    c.eax = R32(c.esi + 0x4u);  // 0007C488 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C48B mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007C48E inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007C403;  // 0007C491 jl 0x0007C403
    c.edi = Pop(c);  // 0007C497 pop edi
    c.ebp = Pop(c);  // 0007C498 pop ebp
loc_0007C499:
    c.esi = Pop(c);  // 0007C499 pop esi
    c.ebx = Pop(c);  // 0007C49A pop ebx
    return Ret(c, 0x14);  // 0007C49B ret 0x14
}

// NAL_Int1_DecodeMaskedChannels (0007C4A0): (context, dst offset, unused, slots): for each masked channel the byte at
// stream B written to slot+dst offset (when the slot is >= 0) and stream B moved one on (ret 0x10)
void NAL_Int1_DecodeMaskedChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0007C4A0 push ebp
    Push(c, c.esi);  // 0007C4A1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0007C4A2 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 0007C4A6 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C4A9 mov ecx, [eax+0x28]
    c.ebp = R32(c.esi + 0xCu);  // 0007C4AC mov ebp, [esi+0x0C]
    Push(c, c.edi);  // 0007C4AF push edi
    c.edi = 0u;  // 0007C4B0 xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ebp);  // 0007C4B4 mov [esp+0x10], ebp
    if (int32_t(ua) <= 0) goto loc_0007C536;  // 0007C4B8 jle 0x0007C536
    Push(c, c.ebx);  // 0007C4BA push ebx
    goto loc_0007C4C0;  // 0007C4BB jmp 0x0007C4C0
loc_0007C4C0:
    c.eax = R32(c.eax + 0x24u);  // 0007C4C0 mov eax, [eax+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0007C4C3 mov edx, [esp+0x20]
    c.ecx = c.eax + c.edi * 1;  // 0007C4C7 lea ecx, [eax+edi*1]
    c.ebx = R32(c.edx + c.ecx * 4);  // 0007C4CA mov ebx, [edx+ecx*4]
    if (int32_t(c.ebx) < 0) goto loc_0007C500;  // 0007C4CF jl 0x0007C500
    c.eax = c.ecx;  // 0007C4D1 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C4D3 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C4D4 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C4D7 add eax, edx
    c.edx = R32(c.esi);  // 0007C4D9 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007C4DB mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C4DE and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C4E1 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C4E6 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C4E8 sar eax, 0x05
    ua = R32(c.edx + c.eax * 4); ub = c.ebp;
    c.ebp = R32(c.esp + 0x14u);  // 0007C4EE mov ebp, [esp+0x14]
    if ((ua & ub) == 0) goto loc_0007C500;  // 0007C4F2 jz 0x0007C500
    c.eax = R32(c.ebp);  // 0007C4F4 mov eax, [ebp]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007C4F7 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x18u);  // 0007C4F9 mov edx, [esp+0x18]
    W8(c.ebx + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 0007C4FD mov byte ptr [ebx+edx*1], cl
loc_0007C500:
    c.eax = R32(c.esi + 0x4u);  // 0007C500 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0007C503 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007C506 add ecx, edi
    c.eax = c.ecx;  // 0007C508 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C50A cdq
    c.edx = c.edx & 0x1Fu;  // 0007C50B and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C50E add eax, edx
    c.edx = R32(c.esi);  // 0007C510 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007C512 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C515 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007C518 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007C51D shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C51F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 0007C525 jz 0x0007C52A
        W32(c.ebp, R32(c.ebp) + 1u);  // 0007C527 inc [ebp]
    }
    c.eax = R32(c.esi + 0x4u);  // 0007C52A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C52D mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007C530 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007C4C0;  // 0007C533 jl 0x0007C4C0
    c.ebx = Pop(c);  // 0007C535 pop ebx
loc_0007C536:
    c.edi = Pop(c);  // 0007C536 pop edi
    c.esi = Pop(c);  // 0007C537 pop esi
    c.ebp = Pop(c);  // 0007C538 pop ebp
    return Ret(c, 0x10);  // 0007C539 ret 0x10
}

// NAL_Codec_DecodeLengthBlocks (0007C700): (context, &index, &cursor, a, b): for each masked channel the cursor
// aligned to 4, a length word read, a reader on the block after it run (0x7c260 with index, b, a), the cursor moved
// past the block and index raised by one (ret 0x14)
void NAL_Codec_DecodeLengthBlocks(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007C700 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x4u);  // 0007C704 mov eax, [eax+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C707 mov ecx, [eax+0x28]
    c.esp = c.esp - 0x8u;  // 0007C70A sub esp, 0x08
    Push(c, c.ebx);  // 0007C70D push ebx
    c.ebx = 0u;  // 0007C70E xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007C78E;  // 0007C712 jle 0x0007C78E
    Push(c, c.ebp);  // 0007C714 push ebp
    Push(c, c.esi);  // 0007C715 push esi
    c.esi = R32(c.esp + 0x20u);  // 0007C716 mov esi, [esp+0x20]
    Push(c, c.edi);  // 0007C71A push edi
    c.edi = R32(c.esp + 0x20u);  // 0007C71B mov edi, [esp+0x20]
loc_0007C720:
    c.ecx = R32(c.eax + 0x24u);  // 0007C720 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007C723 add ecx, ebx
    c.eax = c.ecx;  // 0007C725 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C727 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C728 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C72B add eax, edx
    c.edx = R32(c.esp + 0x1Cu);  // 0007C72D mov edx, [esp+0x1C]
    c.edx = R32(c.edx);  // 0007C731 mov edx, [edx]
    c.edx = R32(c.edx + 0x54u);  // 0007C733 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C736 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C739 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C73E shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C740 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C746 jz 0x0007C77C
        c.eax = R32(c.esi);  // 0007C748 mov eax, [esi]
        c.edx = R32(c.esp + 0x2Cu);  // 0007C74A mov edx, [esp+0x2C]
        c.eax = c.eax + 0x3u;  // 0007C74E add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007C751 and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007C754 mov [esi], eax
        c.ebp = R32(c.eax);  // 0007C756 mov ebp, [eax]
        c.ecx = R32(c.edi);  // 0007C758 mov ecx, [edi]
        c.eax = c.eax + 0x4u;  // 0007C75A add eax, 0x04
        W32(c.esi, c.eax);  // 0007C75D mov [esi], eax
        W32(c.esp + 0x10u, c.eax);  // 0007C75F mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x28u);  // 0007C763 mov eax, [esp+0x28]
        Push(c, c.eax);  // 0007C767 push eax
        Push(c, c.edx);  // 0007C768 push edx
        Push(c, c.ecx);  // 0007C769 push ecx
        c.ecx = c.esp + 0x1Cu;  // 0007C76A lea ecx, [esp+0x1C]
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 0007C76E mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0007C260, 0x0007C778);  // 0007C773 call 0x0007C260
        W32(c.esi, R32(c.esi) + c.ebp);  // 0007C778 add [esi], ebp
        W32(c.edi, R32(c.edi) + 1u);  // 0007C77A inc [edi]
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0007C77C mov eax, [esp+0x1C]
    c.eax = R32(c.eax + 0x4u);  // 0007C780 mov eax, [eax+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C783 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007C786 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007C720;  // 0007C789 jl 0x0007C720
    c.edi = Pop(c);  // 0007C78B pop edi
    c.esi = Pop(c);  // 0007C78C pop esi
    c.ebp = Pop(c);  // 0007C78D pop ebp
loc_0007C78E:
    c.ebx = Pop(c);  // 0007C78E pop ebx
    c.esp = c.esp + 0x8u;  // 0007C78F add esp, 0x08
    return Ret(c, 0x14);  // 0007C792 ret 0x14
}

// NAL_Int1_DecodeChannels (0007C810): (context, dst offset, &cursor, src offset, slots): for each channel with a slot
// the byte at slot+dst offset read from the cursor when masked (cursor moved one on), else copied from slot+src
// offset; masked channels without a slot still move the cursor (ret 0x14)
void NAL_Int1_DecodeChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007C810 push ebx
    Push(c, c.edi);  // 0007C811 push edi
    c.edi = R32(c.esp + 0xCu);  // 0007C812 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x4u);  // 0007C816 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C819 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007C81C xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007C8BA;  // 0007C820 jle 0x0007C8BA
    Push(c, c.ebp);  // 0007C826 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007C827 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0007C82B push esi
loc_0007C82C:
    c.eax = R32(c.eax + 0x24u);  // 0007C82C mov eax, [eax+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0007C82F mov edx, [esp+0x24]
    c.ecx = c.eax + c.ebx * 1;  // 0007C833 lea ecx, [eax+ebx*1]
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007C83A jl 0x0007C887
        c.ecx = R32(c.edi + 0x4u);  // 0007C83C mov ecx, [edi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 0007C83F mov eax, [ecx+0x24]
        c.ecx = c.eax + c.ebx * 1;  // 0007C842 lea ecx, [eax+ebx*1]
        c.esi = R32(c.edx + c.ecx * 4);  // 0007C845 mov esi, [edx+ecx*4]
        c.eax = c.ecx;  // 0007C848 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C84A cdq
        c.edx = c.edx & 0x1Fu;  // 0007C84B and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007C84E add eax, edx
        c.edx = R32(c.edi);  // 0007C850 mov edx, [edi]
        c.edx = R32(c.edx + 0x54u);  // 0007C852 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007C855 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007C858 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007C85D shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C85F sar eax, 0x05
        c.ecx = R32(c.edx + c.eax * 4);  // 0007C862 mov ecx, [edx+eax*4]
        c.edx = R32(c.esp + 0x18u);  // 0007C865 mov edx, [esp+0x18]
        ua = c.ebp; ub = c.ecx;
        c.ebp = R32(c.esp + 0x1Cu);  // 0007C86B mov ebp, [esp+0x1C]
        if ((ua & ub) != 0) {  // 0007C86F jz 0x0007C87B
            c.eax = R32(c.ebp);  // 0007C871 mov eax, [ebp]
            SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007C874 mov cl, byte ptr [eax]
            W8(c.esi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 0007C876 mov byte ptr [esi+edx*1], cl
            goto loc_0007C8A6;  // 0007C879 jmp 0x0007C8A6
        }
        c.eax = R32(c.esp + 0x20u);  // 0007C87B mov eax, [esp+0x20]
        SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));  // 0007C87F mov cl, byte ptr [esi+eax*1]
        W8(c.esi + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 0007C882 mov byte ptr [esi+edx*1], cl
        goto loc_0007C8A9;  // 0007C885 jmp 0x0007C8A9
    }
    c.eax = c.ecx;  // 0007C887 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C889 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C88A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C88D add eax, edx
    c.edx = R32(c.edi);  // 0007C88F mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007C891 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C894 and ecx, 0x1F
    c.esi = 0x1u;  // 0007C897 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0007C89C shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C89E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.esi) == 0) goto loc_0007C8A9;  // 0007C8A4 jz 0x0007C8A9
loc_0007C8A6:
    W32(c.ebp, R32(c.ebp) + 1u);  // 0007C8A6 inc [ebp]
loc_0007C8A9:
    c.eax = R32(c.edi + 0x4u);  // 0007C8A9 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C8AC mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007C8AF inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007C82C;  // 0007C8B2 jl 0x0007C82C
    c.esi = Pop(c);  // 0007C8B8 pop esi
    c.ebp = Pop(c);  // 0007C8B9 pop ebp
loc_0007C8BA:
    c.edi = Pop(c);  // 0007C8BA pop edi
    c.ebx = Pop(c);  // 0007C8BB pop ebx
    return Ret(c, 0x14);  // 0007C8BC ret 0x14
}

// NAL_Codec_BuildByteStringRecords (0007C970): (context, &records, &cursor, unused): streams A and B aligned (B moved
// 4 on); for each masked channel a 16-byte record (cursor, 0, 0xff, 0) written when records is not null, the cursor
// moved past the length-prefixed string, records moved 16 on; stream A moved 4 on per channel (ret 0x10)
void NAL_Codec_BuildByteStringRecords(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007C970 push ecx
    Push(c, c.esi);  // 0007C971 push esi
    c.esi = R32(c.esp + 0xCu);  // 0007C972 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0007C976 mov ecx, [esi+0x08]
    c.eax = R32(c.esi + 0xCu);  // 0007C979 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0007C97C push edi
    c.edi = R32(c.esp + 0x14u);  // 0007C97D mov edi, [esp+0x14]
    c.edx = R32(c.edi);  // 0007C981 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 0007C983 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007C986 and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0007C989 mov [edi], edx
    c.edx = R32(c.eax);  // 0007C98B mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 0007C98D add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007C990 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 0007C993 add edx, 0x04
    W32(c.eax, c.edx);  // 0007C996 mov [eax], edx
    c.eax = R32(c.ecx);  // 0007C998 mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 0007C99A add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007C99D and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 0007C9A0 mov [ecx], eax
    c.eax = R32(c.esi + 0x4u);  // 0007C9A2 mov eax, [esi+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 0007C9A5 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x28u);  // 0007C9A9 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007C9AC xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007C9B0 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_0007CA30;  // 0007C9B4 jle 0x0007CA30
    Push(c, c.ebx);  // 0007C9B6 push ebx
    Push(c, c.ebp);  // 0007C9B7 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 0007C9B8 mov ebp, [esp+0x20]
    c.esp = c.esp;  // 0007C9BC lea esp, [esp]
loc_0007C9C0:
    c.ecx = R32(c.eax + 0x24u);  // 0007C9C0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007C9C3 add ecx, edx
    c.eax = c.ecx;  // 0007C9C5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C9C7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C9C8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C9CB add eax, edx
    c.edx = R32(c.esi);  // 0007C9CD mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007C9CF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C9D2 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007C9D5 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007C9DA shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C9DC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 0007C9E2 jz 0x0007CA10
        c.ecx = R32(c.ebp);  // 0007C9E4 mov ecx, [ebp]
        c.eax = R32(c.edi);  // 0007C9E7 mov eax, [edi]
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0007C9E9 mov dl, byte ptr [ecx]
        c.ecx = c.ecx + 1u;  // 0007C9EB inc ecx
        c.ebx = 0u;  // 0007C9EC xor ebx, ebx
        ua = c.eax; ub = c.ebx;
        W32(c.ebp, c.ecx);  // 0007C9F0 mov [ebp], ecx
        if (ua != ub) {  // 0007C9F3 jz 0x0007CA02
            W32(c.eax, c.ecx);  // 0007C9F5 mov [eax], ecx
            W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0007C9F7 mov byte ptr [eax+0x04], bl
            W8(c.eax + 0x5u, uint8_t(0xFFu));  // 0007C9FA mov byte ptr [eax+0x05], 0xFF
            W16(c.eax + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 0007C9FE mov word ptr [eax+0x06], bx
        }
        c.ecx = R32(c.ebp);  // 0007CA02 mov ecx, [ebp]
        c.eax = (c.edx & 0xFF);  // 0007CA05 movzx eax, dl
        c.ecx = c.ecx + c.eax;  // 0007CA08 add ecx, eax
        W32(c.ebp, c.ecx);  // 0007CA0A mov [ebp], ecx
        W32(c.edi, R32(c.edi) + 0x10u);  // 0007CA0D add dword ptr [edi], 0x10
    }
    c.eax = R32(c.esp + 0x10u);  // 0007CA10 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0007CA14 mov ecx, [eax]
    c.edx = R32(c.esp + 0x18u);  // 0007CA16 mov edx, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 0007CA1A add ecx, 0x04
    W32(c.eax, c.ecx);  // 0007CA1D mov [eax], ecx
    c.eax = R32(c.esi + 0x4u);  // 0007CA1F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007CA22 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007CA25 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 0007CA28 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007C9C0;  // 0007CA2C jl 0x0007C9C0
    c.ebp = Pop(c);  // 0007CA2E pop ebp
    c.ebx = Pop(c);  // 0007CA2F pop ebx
loc_0007CA30:
    c.edi = Pop(c);  // 0007CA30 pop edi
    c.esi = Pop(c);  // 0007CA31 pop esi
    c.ecx = Pop(c);  // 0007CA32 pop ecx
    return Ret(c, 0x10);  // 0007CA33 ret 0x10
}

// NAL_Codec_SkipByteStrings (0007D020): (context, &n, &cursor, unused): n and stream A aligned to 4, stream B aligned
// and moved 4 on; for each masked channel the cursor moved past a length-prefixed string and n raised by 4; stream A
// moved 4 on per channel (ret 0x10)
void NAL_Codec_SkipByteStrings(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0007D020 mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 0007D024 mov edx, [ecx]
    Push(c, c.ebx);  // 0007D026 push ebx
    c.edx = c.edx + 0x3u;  // 0007D027 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007D02A and edx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007D02D push esi
    c.esi = R32(c.esp + 0xCu);  // 0007D02E mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 0007D032 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0007D035 push edi
    c.edi = R32(c.esi + 0x8u);  // 0007D036 mov edi, [esi+0x08]
    W32(c.ecx, c.edx);  // 0007D039 mov [ecx], edx
    c.ecx = R32(c.eax);  // 0007D03B mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007D03D add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D040 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 0007D043 add ecx, 0x04
    W32(c.eax, c.ecx);  // 0007D046 mov [eax], ecx
    c.edx = R32(c.edi);  // 0007D048 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 0007D04A add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007D04D and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0007D050 mov [edi], edx
    c.eax = R32(c.esi + 0x4u);  // 0007D052 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D055 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D058 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007D0A9;  // 0007D05C jle 0x0007D0A9
    Push(c, c.ebp);  // 0007D05E push ebp
loc_0007D060:
    c.ecx = R32(c.eax + 0x24u);  // 0007D060 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007D063 add ecx, ebx
    c.eax = c.ecx;  // 0007D065 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D067 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D068 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D06B add eax, edx
    c.edx = R32(c.esi);  // 0007D06D mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007D06F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D072 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D075 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D07A shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D07C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007D082 jz 0x0007D09A
        c.ecx = R32(c.esp + 0x1Cu);  // 0007D084 mov ecx, [esp+0x1C]
        c.eax = R32(c.ecx);  // 0007D088 mov eax, [ecx]
        c.edx = uint32_t(R8(c.eax));  // 0007D08A movzx edx, byte ptr [eax]
        c.eax = c.edx + c.eax * 1 + 0x1u;  // 0007D08D lea eax, [edx+eax*1+0x01]
        W32(c.ecx, c.eax);  // 0007D091 mov [ecx], eax
        c.eax = R32(c.esp + 0x18u);  // 0007D093 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 0x4u);  // 0007D097 add dword ptr [eax], 0x04
    }
    W32(c.edi, R32(c.edi) + 0x4u);  // 0007D09A add dword ptr [edi], 0x04
    c.eax = R32(c.esi + 0x4u);  // 0007D09D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D0A0 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007D0A3 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007D060;  // 0007D0A6 jl 0x0007D060
    c.ebp = Pop(c);  // 0007D0A8 pop ebp
loc_0007D0A9:
    c.edi = Pop(c);  // 0007D0A9 pop edi
    c.esi = Pop(c);  // 0007D0AA pop esi
    c.ebx = Pop(c);  // 0007D0AB pop ebx
    return Ret(c, 0x10);  // 0007D0AC ret 0x10
}

// NAL_Codec_LinkBlocks (0007D290): (context, &links, &cursor, size): links aligned to 4, stream A aligned; for each
// masked channel the cursor aligned to 4 and stored through links (when not null), then moved size on and links moved
// 4 on; stream A moved 8 on per channel (ret 0x10)
void NAL_Codec_LinkBlocks(X86Context& c) {
    Push(c, c.ecx);  // 0007D290 push ecx
    Push(c, c.ebx);  // 0007D291 push ebx
    Push(c, c.ebp);  // 0007D292 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0007D293 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp + 0x8u);  // 0007D297 mov eax, [ebp+0x08]
    Push(c, c.edi);  // 0007D29A push edi
    c.edi = R32(c.esp + 0x18u);  // 0007D29B mov edi, [esp+0x18]
    c.ecx = R32(c.edi);  // 0007D29F mov ecx, [edi]
    c.ecx = c.ecx + 0x3u;  // 0007D2A1 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D2A4 and ecx, 0xFFFFFFFC
    W32(c.edi, c.ecx);  // 0007D2A7 mov [edi], ecx
    c.edx = R32(c.eax);  // 0007D2A9 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 0007D2AB add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007D2AE and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 0007D2B1 mov [eax], edx
    W32(c.esp + 0xCu, c.eax);  // 0007D2B3 mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007D2B7 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D2BA mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D2BD xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007D323;  // 0007D2C1 jle 0x0007D323
    Push(c, c.esi);  // 0007D2C3 push esi
    c.esi = R32(c.esp + 0x20u);  // 0007D2C4 mov esi, [esp+0x20]
loc_0007D2C8:
    c.ecx = R32(c.eax + 0x24u);  // 0007D2C8 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007D2CB add ecx, ebx
    c.eax = c.ecx;  // 0007D2CD mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D2CF cdq
    c.edx = c.edx & 0x1Fu;  // 0007D2D0 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D2D3 add eax, edx
    c.edx = R32(c.ebp);  // 0007D2D5 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007D2D8 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D2DB and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D2DE mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D2E3 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D2E5 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007D2EB jz 0x0007D30C
        c.eax = R32(c.esi);  // 0007D2ED mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007D2EF add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007D2F2 and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007D2F5 mov [esi], eax
        c.ecx = R32(c.edi);  // 0007D2F7 mov ecx, [edi]
        if (c.ecx != 0) {  // 0007D2FB jz 0x0007D2FF
            W32(c.ecx, c.eax);  // 0007D2FD mov [ecx], eax
        }
        c.ecx = R32(c.esi);  // 0007D2FF mov ecx, [esi]
        c.eax = R32(c.esp + 0x24u);  // 0007D301 mov eax, [esp+0x24]
        c.ecx = c.ecx + c.eax;  // 0007D305 add ecx, eax
        W32(c.esi, c.ecx);  // 0007D307 mov [esi], ecx
        W32(c.edi, R32(c.edi) + 0x4u);  // 0007D309 add dword ptr [edi], 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 0007D30C mov eax, [esp+0x10]
    W32(c.eax, R32(c.eax) + 0x8u);  // 0007D310 add dword ptr [eax], 0x08
    c.ebp = R32(c.esp + 0x18u);  // 0007D313 mov ebp, [esp+0x18]
    c.eax = R32(c.ebp + 0x4u);  // 0007D317 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D31A mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007D31D inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007D2C8;  // 0007D320 jl 0x0007D2C8
    c.esi = Pop(c);  // 0007D322 pop esi
loc_0007D323:
    c.edi = Pop(c);  // 0007D323 pop edi
    c.ebp = Pop(c);  // 0007D324 pop ebp
    c.ebx = Pop(c);  // 0007D325 pop ebx
    c.ecx = Pop(c);  // 0007D326 pop ecx
    return Ret(c, 0x10);  // 0007D327 ret 0x10
}

// NAL_Int1_GatherStrided (0007D330): (context, &dst, &sources, two unused, n, stride): sources aligned to 4, stream A
// aligned; for each masked channel n bytes copied from the next source's cursor to dst with the stride, the source
// moved one on, sources moved 4 on and dst one on; stream A moved 8 on per channel (ret 0x1c)
void NAL_Int1_GatherStrided(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0007D330 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 0007D334 mov ecx, [eax]
    Push(c, c.ebx);  // 0007D336 push ebx
    c.ecx = c.ecx + 0x3u;  // 0007D337 add ecx, 0x03
    Push(c, c.ebp);  // 0007D33A push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007D33B mov ebp, [esp+0x0C]
    c.ebx = R32(c.ebp + 0x8u);  // 0007D33F mov ebx, [ebp+0x08]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D342 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D345 mov [eax], ecx
    c.edx = R32(c.ebx);  // 0007D347 mov edx, [ebx]
    c.edx = c.edx + 0x3u;  // 0007D349 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007D34C and edx, 0xFFFFFFFC
    W32(c.ebx, c.edx);  // 0007D34F mov [ebx], edx
    c.eax = R32(c.ebp + 0x4u);  // 0007D351 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D354 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007D357 push edi
    c.edi = 0u;  // 0007D358 xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007D3CB;  // 0007D35C jle 0x0007D3CB
    Push(c, c.esi);  // 0007D35E push esi
loc_0007D360:
    c.ecx = R32(c.eax + 0x24u);  // 0007D360 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007D363 add ecx, edi
    c.eax = c.ecx;  // 0007D365 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D367 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D368 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D36B add eax, edx
    c.edx = R32(c.ebp);  // 0007D36D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007D370 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D373 and ecx, 0x1F
    c.esi = 0x1u;  // 0007D376 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0007D37B shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D37D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.esi) == 0) goto loc_0007D3BC;  // 0007D383 jz 0x0007D3BC
    ua = R32(c.esp + 0x28u); ub = 0x0u;
    c.edx = R32(c.esp + 0x18u);  // 0007D38A mov edx, [esp+0x18]
    c.esi = R32(c.esp + 0x1Cu);  // 0007D38E mov esi, [esp+0x1C]
    c.ecx = R32(c.edx);  // 0007D392 mov ecx, [edx]
    c.eax = R32(c.esi);  // 0007D394 mov eax, [esi]
    if (int32_t(ua) <= int32_t(ub)) goto loc_0007D3B7;  // 0007D396 jle 0x0007D3B7
    c.esi = R32(c.esp + 0x28u);  // 0007D398 mov esi, [esp+0x28]
    c.esp = c.esp;  // 0007D39C lea esp, [esp]
loc_0007D3A0:
    c.edx = R32(c.eax);  // 0007D3A0 mov edx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0007D3A2 mov dl, byte ptr [edx]
    W8(c.ecx, uint8_t((c.edx & 0xFF)));  // 0007D3A4 mov byte ptr [ecx], dl
    W32(c.eax, R32(c.eax) + 1u);  // 0007D3A6 inc [eax]
    c.ecx = c.ecx + R32(c.esp + 0x2Cu);  // 0007D3A8 add ecx, [esp+0x2C]
    c.esi = c.esi - 1u;  // 0007D3AC dec esi
    if (c.esi != 0) goto loc_0007D3A0;  // 0007D3AD jnz 0x0007D3A0
    c.edx = R32(c.esp + 0x18u);  // 0007D3AF mov edx, [esp+0x18]
    c.esi = R32(c.esp + 0x1Cu);  // 0007D3B3 mov esi, [esp+0x1C]
loc_0007D3B7:
    W32(c.esi, R32(c.esi) + 0x4u);  // 0007D3B7 add dword ptr [esi], 0x04
    W32(c.edx, R32(c.edx) + 1u);  // 0007D3BA inc [edx]
loc_0007D3BC:
    W32(c.ebx, R32(c.ebx) + 0x8u);  // 0007D3BC add dword ptr [ebx], 0x08
    c.eax = R32(c.ebp + 0x4u);  // 0007D3BF mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D3C2 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007D3C5 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007D360;  // 0007D3C8 jl 0x0007D360
    c.esi = Pop(c);  // 0007D3CA pop esi
loc_0007D3CB:
    c.edi = Pop(c);  // 0007D3CB pop edi
    c.ebp = Pop(c);  // 0007D3CC pop ebp
    c.ebx = Pop(c);  // 0007D3CD pop ebx
    return Ret(c, 0x1C);  // 0007D3CE ret 0x1C
}

// NAL_Packed8Float1_DecodeChannels (0007D500): (context, dst offset, &cursor, src offset, slots): stream A aligned;
// for each channel with a slot the float at slot+dst offset decoded from the signed byte at the cursor (byte * scale
// + bias from stream A) when masked (cursor moved one on), else copied from slot+src offset; stream A moved 8 on per
// channel (ret 0x14)
void NAL_Packed8Float1_DecodeChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007D500 push ebx
    Push(c, c.esi);  // 0007D501 push esi
    c.esi = R32(c.esp + 0xCu);  // 0007D502 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0007D506 mov eax, [esi+0x08]
    c.ecx = R32(c.eax);  // 0007D509 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007D50B add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D50E and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007D511 mov [eax], ecx
    W32(c.esp + 0xCu, c.eax);  // 0007D513 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 0007D517 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D51A mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D51D xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007D5DA;  // 0007D521 jle 0x0007D5DA
    Push(c, c.ebp);  // 0007D527 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0007D528 mov ebp, [esp+0x18]
    Push(c, c.edi);  // 0007D52C push edi
loc_0007D52D:
    c.eax = R32(c.eax + 0x24u);  // 0007D52D mov eax, [eax+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0007D530 mov edx, [esp+0x24]
    c.ecx = c.eax + c.ebx * 1;  // 0007D534 lea ecx, [eax+ebx*1]
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 0007D53B jl 0x0007D5A0
        c.ecx = R32(c.esi + 0x4u);  // 0007D53D mov ecx, [esi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 0007D540 mov eax, [ecx+0x24]
        c.ecx = c.eax + c.ebx * 1;  // 0007D543 lea ecx, [eax+ebx*1]
        c.edi = R32(c.edx + c.ecx * 4);  // 0007D546 mov edi, [edx+ecx*4]
        c.eax = c.ecx;  // 0007D549 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D54B cdq
        c.edx = c.edx & 0x1Fu;  // 0007D54C and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007D54F add eax, edx
        c.edx = R32(c.esi);  // 0007D551 mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 0007D553 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007D556 and ecx, 0x1F
        c.ebp = 0x1u;  // 0007D559 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 0007D55E shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D560 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x1Cu);  // 0007D566 mov ebp, [esp+0x1C]
        if ((ua & ub) != 0) {  // 0007D56A jz 0x0007D590
            c.ecx = R32(c.ebp);  // 0007D56C mov ecx, [ebp]
            c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 0007D56F movsx edx, byte ptr [ecx]
            c.eax = R32(c.esp + 0x14u);  // 0007D572 mov eax, [esp+0x14]
            c.eax = R32(c.eax);  // 0007D576 mov eax, [eax]
            c.xmm[0].f[0] = float(int32_t(c.edx));  // 0007D578 cvtsi2ss xmm0, edx
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 0007D57C mulss xmm0, [eax+0x04]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 0007D581 addss xmm0, [eax]
            c.eax = R32(c.esp + 0x18u);  // 0007D585 mov eax, [esp+0x18]
            W32(c.edi + c.eax * 1, c.xmm[0].u[0]);  // 0007D589 movss [edi+eax*1], xmm0
            goto loc_0007D5BF;  // 0007D58E jmp 0x0007D5BF
        }
        c.ecx = R32(c.esp + 0x20u);  // 0007D590 mov ecx, [esp+0x20]
        c.edx = R32(c.edi + c.ecx * 1);  // 0007D594 mov edx, [edi+ecx*1]
        c.eax = R32(c.esp + 0x18u);  // 0007D597 mov eax, [esp+0x18]
        W32(c.edi + c.eax * 1, c.edx);  // 0007D59B mov [edi+eax*1], edx
        goto loc_0007D5C2;  // 0007D59E jmp 0x0007D5C2
    }
    c.eax = c.ecx;  // 0007D5A0 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D5A2 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D5A3 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D5A6 add eax, edx
    c.edx = R32(c.esi);  // 0007D5A8 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0007D5AA mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D5AD and ecx, 0x1F
    c.edi = 0x1u;  // 0007D5B0 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0007D5B5 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D5B7 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_0007D5C2;  // 0007D5BD jz 0x0007D5C2
loc_0007D5BF:
    W32(c.ebp, R32(c.ebp) + 1u);  // 0007D5BF inc [ebp]
loc_0007D5C2:
    c.eax = R32(c.esp + 0x14u);  // 0007D5C2 mov eax, [esp+0x14]
    W32(c.eax, R32(c.eax) + 0x8u);  // 0007D5C6 add dword ptr [eax], 0x08
    c.eax = R32(c.esi + 0x4u);  // 0007D5C9 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D5CC mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007D5CF inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007D52D;  // 0007D5D2 jl 0x0007D52D
    c.edi = Pop(c);  // 0007D5D8 pop edi
    c.ebp = Pop(c);  // 0007D5D9 pop ebp
loc_0007D5DA:
    c.esi = Pop(c);  // 0007D5DA pop esi
    c.ebx = Pop(c);  // 0007D5DB pop ebx
    return Ret(c, 0x14);  // 0007D5DC ret 0x14
}

// NAL_Codec_SkipByteStringTriples (0007F250): (context, &n, &cursor, unused): n aligned to 2, stream B aligned and
// moved 4 on, stream A aligned; for each masked channel the cursor moved past three length-prefixed strings and n
// raised by 6; stream A moved 12 on per channel (ret 0x10)
void NAL_Codec_SkipByteStringTriples(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007F250 push ecx
    Push(c, c.ebx);  // 0007F251 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007F252 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx + 0x8u);  // 0007F256 mov eax, [ebx+0x08]
    c.ecx = R32(c.ebx + 0xCu);  // 0007F259 mov ecx, [ebx+0x0C]
    Push(c, c.edi);  // 0007F25C push edi
    c.edi = R32(c.esp + 0x14u);  // 0007F25D mov edi, [esp+0x14]
    c.edx = R32(c.edi);  // 0007F261 mov edx, [edi]
    c.edx = c.edx + 1u;  // 0007F263 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 0007F264 and edx, 0xFFFFFFFE
    W32(c.edi, c.edx);  // 0007F267 mov [edi], edx
    c.edx = R32(c.ecx);  // 0007F269 mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 0007F26B add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007F26E and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 0007F271 add edx, 0x04
    W32(c.ecx, c.edx);  // 0007F274 mov [ecx], edx
    c.ecx = R32(c.eax);  // 0007F276 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0007F278 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007F27B and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 0007F27E mov [eax], ecx
    W32(c.esp + 0x8u, c.eax);  // 0007F280 mov [esp+0x08], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007F284 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F287 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007F28A xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007F28E mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_0007F308;  // 0007F292 jle 0x0007F308
    Push(c, c.ebp);  // 0007F294 push ebp
    Push(c, c.esi);  // 0007F295 push esi
    c.esi = R32(c.esp + 0x20u);  // 0007F296 mov esi, [esp+0x20]
    c.ebx = c.ebx;  // 0007F29A lea ebx, [ebx]
loc_0007F2A0:
    c.ecx = R32(c.eax + 0x24u);  // 0007F2A0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007F2A3 add ecx, edx
    c.eax = c.ecx;  // 0007F2A5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F2A7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F2A8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F2AB add eax, edx
    c.edx = R32(c.ebx);  // 0007F2AD mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007F2AF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F2B2 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F2B5 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F2BA shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F2BC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007F2C2 jz 0x0007F2E8
        c.eax = R32(c.esi);  // 0007F2C4 mov eax, [esi]
        c.ecx = uint32_t(R8(c.eax));  // 0007F2C6 movzx ecx, byte ptr [eax]
        c.eax = c.ecx + c.eax * 1 + 0x1u;  // 0007F2C9 lea eax, [ecx+eax*1+0x01]
        W32(c.esi, c.eax);  // 0007F2CD mov [esi], eax
        c.edx = uint32_t(R8(c.eax));  // 0007F2CF movzx edx, byte ptr [eax]
        c.ebp = c.eax;  // 0007F2D2 mov ebp, eax
        c.edx = c.edx + 1u;  // 0007F2D4 inc edx
        c.ebp = c.ebp + c.edx;  // 0007F2D5 add ebp, edx
        W32(c.esi, c.ebp);  // 0007F2D7 mov [esi], ebp
        c.eax = c.ebp;  // 0007F2D9 mov eax, ebp
        c.eax = uint32_t(R8(c.eax));  // 0007F2DB movzx eax, byte ptr [eax]
        c.eax = c.eax + 1u;  // 0007F2DE inc eax
        c.ecx = c.ebp;  // 0007F2DF mov ecx, ebp
        c.ecx = c.ecx + c.eax;  // 0007F2E1 add ecx, eax
        W32(c.esi, c.ecx);  // 0007F2E3 mov [esi], ecx
        W32(c.edi, R32(c.edi) + 0x6u);  // 0007F2E5 add dword ptr [edi], 0x06
    }
    c.eax = R32(c.esp + 0x10u);  // 0007F2E8 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0007F2EC mov ecx, [eax]
    c.edx = R32(c.esp + 0x18u);  // 0007F2EE mov edx, [esp+0x18]
    c.ecx = c.ecx + 0xCu;  // 0007F2F2 add ecx, 0x0C
    W32(c.eax, c.ecx);  // 0007F2F5 mov [eax], ecx
    c.eax = R32(c.ebx + 0x4u);  // 0007F2F7 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F2FA mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007F2FD inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 0007F300 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007F2A0;  // 0007F304 jl 0x0007F2A0
    c.esi = Pop(c);  // 0007F306 pop esi
    c.ebp = Pop(c);  // 0007F307 pop ebp
loc_0007F308:
    c.edi = Pop(c);  // 0007F308 pop edi
    c.ebx = Pop(c);  // 0007F309 pop ebx
    c.ecx = Pop(c);  // 0007F30A pop ecx
    return Ret(c, 0x10);  // 0007F30B ret 0x10
}

// NAL_Float4_GatherStrided (0007F5E0): (context, &dst, &sources, two unused, n, stride): dst and sources aligned to
// 4; for each masked channel n 16-byte values copied from the next source's cursor to dst with the stride (the source
// moved 16 on each), sources moved 4 on and dst 16 on (ret 0x1c)
void NAL_Float4_GatherStrided(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007F5E0 push ebx
    Push(c, c.ebp);  // 0007F5E1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007F5E2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0007F5E6 push esi
    c.esi = R32(c.esp + 0x18u);  // 0007F5E7 mov esi, [esp+0x18]
    c.eax = R32(c.esi);  // 0007F5EB mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0007F5ED add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F5F0 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0007F5F3 mov [esi], eax
    Push(c, c.edi);  // 0007F5F5 push edi
    c.edi = R32(c.esp + 0x18u);  // 0007F5F6 mov edi, [esp+0x18]
    c.ecx = R32(c.edi);  // 0007F5FA mov ecx, [edi]
    c.ecx = c.ecx + 0x3u;  // 0007F5FC add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007F5FF and ecx, 0xFFFFFFFC
    W32(c.edi, c.ecx);  // 0007F602 mov [edi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 0007F604 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F607 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007F60A xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0007F60E mov [esp+0x1C], ebx
    if (int32_t(ua) <= 0) goto loc_0007F690;  // 0007F612 jle 0x0007F690
loc_0007F614:
    c.ecx = R32(c.eax + 0x24u);  // 0007F614 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007F617 add ecx, ebx
    c.eax = c.ecx;  // 0007F619 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F61B cdq
    c.edx = c.edx & 0x1Fu;  // 0007F61C and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F61F add eax, edx
    c.edx = R32(c.ebp);  // 0007F621 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007F624 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F627 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F62A mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F62F shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F631 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_0007F67D;  // 0007F637 jz 0x0007F67D
    c.edx = R32(c.esp + 0x28u);  // 0007F639 mov edx, [esp+0x28]
    ua = c.edx;
    c.ecx = R32(c.edi);  // 0007F63F mov ecx, [edi]
    c.eax = R32(c.esi);  // 0007F641 mov eax, [esi]
    if (int32_t(ua) <= 0) goto loc_0007F677;  // 0007F643 jle 0x0007F677
loc_0007F645:
    c.edi = R32(c.eax);  // 0007F645 mov edi, [eax]
    c.ebp = R32(c.edi);  // 0007F647 mov ebp, [edi]
    c.ebx = c.ecx;  // 0007F649 mov ebx, ecx
    W32(c.ebx, c.ebp);  // 0007F64B mov [ebx], ebp
    c.ebp = R32(c.edi + 0x4u);  // 0007F64D mov ebp, [edi+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0007F650 mov [ebx+0x04], ebp
    c.ebp = R32(c.edi + 0x8u);  // 0007F653 mov ebp, [edi+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 0007F656 mov [ebx+0x08], ebp
    c.edi = R32(c.edi + 0xCu);  // 0007F659 mov edi, [edi+0x0C]
    W32(c.ebx + 0xCu, c.edi);  // 0007F65C mov [ebx+0x0C], edi
    c.ebp = R32(c.eax);  // 0007F65F mov ebp, [eax]
    c.ebx = R32(c.esp + 0x2Cu);  // 0007F661 mov ebx, [esp+0x2C]
    c.ebp = c.ebp + 0x10u;  // 0007F665 add ebp, 0x10
    c.ecx = c.ecx + c.ebx;  // 0007F668 add ecx, ebx
    c.edx = c.edx - 1u;  // 0007F66A dec edx
    ua = c.edx;
    W32(c.eax, c.ebp);  // 0007F66B mov [eax], ebp
    if (ua != 0) goto loc_0007F645;  // 0007F66D jnz 0x0007F645
    c.edi = R32(c.esp + 0x18u);  // 0007F66F mov edi, [esp+0x18]
    c.ebx = R32(c.esp + 0x1Cu);  // 0007F673 mov ebx, [esp+0x1C]
loc_0007F677:
    W32(c.esi, R32(c.esi) + 0x4u);  // 0007F677 add dword ptr [esi], 0x04
    W32(c.edi, R32(c.edi) + 0x10u);  // 0007F67A add dword ptr [edi], 0x10
loc_0007F67D:
    c.ebp = R32(c.esp + 0x14u);  // 0007F67D mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007F681 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F684 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007F687 inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0007F68A mov [esp+0x1C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007F614;  // 0007F68E jl 0x0007F614
loc_0007F690:
    c.edi = Pop(c);  // 0007F690 pop edi
    c.esi = Pop(c);  // 0007F691 pop esi
    c.ebp = Pop(c);  // 0007F692 pop ebp
    c.ebx = Pop(c);  // 0007F693 pop ebx
    return Ret(c, 0x1C);  // 0007F694 ret 0x1C
}

// NAL_Float4_CopyStrided (0007F6A0): (context, &dst, &cursor, n, stride): dst aligned to 4; for each masked channel
// the cursor aligned and n 16-byte values copied from it to dst with the stride, dst moved 16 on (ret 0x14)
void NAL_Float4_CopyStrided(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007F6A0 push ebx
    Push(c, c.ebp);  // 0007F6A1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007F6A2 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 0007F6A6 push edi
    c.edi = R32(c.esp + 0x14u);  // 0007F6A7 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 0007F6AB mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007F6AD add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F6B0 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007F6B3 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007F6B5 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F6B8 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007F6BB xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.ebx);  // 0007F6BF mov [esp+0x14], ebx
    if (int32_t(ua) <= 0) goto loc_0007F759;  // 0007F6C3 jle 0x0007F759
    Push(c, c.esi);  // 0007F6C9 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007F6CA mov esi, [esp+0x1C]
    c.edi = c.edi;  // 0007F6CE mov edi, edi
loc_0007F6D0:
    c.ecx = R32(c.eax + 0x24u);  // 0007F6D0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007F6D3 add ecx, ebx
    c.eax = c.ecx;  // 0007F6D5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F6D7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F6D8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F6DB add eax, edx
    c.edx = R32(c.ebp);  // 0007F6DD mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007F6E0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F6E3 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F6E6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F6EB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F6ED sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_0007F741;  // 0007F6F3 jz 0x0007F741
    c.eax = R32(c.esi);  // 0007F6F5 mov eax, [esi]
    c.ecx = R32(c.esp + 0x20u);  // 0007F6F7 mov ecx, [esp+0x20]
    c.eax = c.eax + 0x3u;  // 0007F6FB add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F6FE and eax, 0xFFFFFFFC
    ua = c.ecx;
    W32(c.esi, c.eax);  // 0007F703 mov [esi], eax
    c.eax = R32(c.edi);  // 0007F705 mov eax, [edi]
    if (int32_t(ua) <= 0) goto loc_0007F73E;  // 0007F707 jle 0x0007F73E
    c.esp = c.esp;  // 0007F709 lea esp, [esp]
loc_0007F710:
    c.edx = R32(c.esi);  // 0007F710 mov edx, [esi]
    c.ebp = R32(c.edx);  // 0007F712 mov ebp, [edx]
    c.ebx = c.eax;  // 0007F714 mov ebx, eax
    W32(c.ebx, c.ebp);  // 0007F716 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 0007F718 mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0007F71B mov [ebx+0x04], ebp
    c.ebp = R32(c.edx + 0x8u);  // 0007F71E mov ebp, [edx+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 0007F721 mov [ebx+0x08], ebp
    c.edx = R32(c.edx + 0xCu);  // 0007F724 mov edx, [edx+0x0C]
    W32(c.ebx + 0xCu, c.edx);  // 0007F727 mov [ebx+0x0C], edx
    c.ebp = R32(c.esi);  // 0007F72A mov ebp, [esi]
    c.ebx = R32(c.esp + 0x24u);  // 0007F72C mov ebx, [esp+0x24]
    c.ebp = c.ebp + 0x10u;  // 0007F730 add ebp, 0x10
    c.eax = c.eax + c.ebx;  // 0007F733 add eax, ebx
    c.ecx = c.ecx - 1u;  // 0007F735 dec ecx
    ua = c.ecx;
    W32(c.esi, c.ebp);  // 0007F736 mov [esi], ebp
    if (ua != 0) goto loc_0007F710;  // 0007F738 jnz 0x0007F710
    c.ebx = R32(c.esp + 0x18u);  // 0007F73A mov ebx, [esp+0x18]
loc_0007F73E:
    W32(c.edi, R32(c.edi) + 0x10u);  // 0007F73E add dword ptr [edi], 0x10
loc_0007F741:
    c.ebp = R32(c.esp + 0x14u);  // 0007F741 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007F745 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F748 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007F74B inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 0007F74E mov [esp+0x18], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007F6D0;  // 0007F752 jl 0x0007F6D0
    c.esi = Pop(c);  // 0007F758 pop esi
loc_0007F759:
    c.edi = Pop(c);  // 0007F759 pop edi
    c.ebp = Pop(c);  // 0007F75A pop ebp
    c.ebx = Pop(c);  // 0007F75B pop ebx
    return Ret(c, 0x14);  // 0007F75C ret 0x14
}

// NAL_Float4_DecodeChannels (0007F7E0): (context, dst offset, &cursor, src offset, slots): the cursor aligned to 4;
// for each channel with a slot the 16 bytes at slot+dst offset read from the cursor when masked (cursor moved 16 on),
// else copied from slot+src offset; masked channels without a slot still move the cursor (ret 0x14)
void NAL_Float4_DecodeChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007F7E0 push ecx
    Push(c, c.ebx);  // 0007F7E1 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007F7E2 mov ebx, [esp+0x14]
    c.eax = R32(c.ebx);  // 0007F7E6 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 0007F7E8 add eax, 0x03
    Push(c, c.esi);  // 0007F7EB push esi
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F7EC and eax, 0xFFFFFFFC
    Push(c, c.edi);  // 0007F7EF push edi
    c.edi = R32(c.esp + 0x14u);  // 0007F7F0 mov edi, [esp+0x14]
    W32(c.ebx, c.eax);  // 0007F7F4 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0007F7F6 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F7F9 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007F7FC xor esi, esi
    ua = c.ecx;
    W32(c.esp + 0xCu, c.esi);  // 0007F800 mov [esp+0x0C], esi
    if (int32_t(ua) <= 0) goto loc_0007F8C5;  // 0007F804 jle 0x0007F8C5
    Push(c, c.ebp);  // 0007F80A push ebp
loc_0007F80B:
    c.ecx = R32(c.eax + 0x24u);  // 0007F80B mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0007F80E mov edx, [esp+0x28]
    c.ecx = c.ecx + c.esi;  // 0007F812 add ecx, esi
    ua = R32(c.edx + c.ecx * 4); ub = 0x0u;
    c.ebp = 0x1u;  // 0007F818 mov ebp, 0x01
    if (int32_t(ua) >= int32_t(ub)) {  // 0007F81D jl 0x0007F894
        c.eax = R32(c.edi + 0x4u);  // 0007F81F mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0007F822 mov ecx, [eax+0x24]
        c.ecx = c.ecx + c.esi;  // 0007F825 add ecx, esi
        c.eax = R32(c.edx + c.ecx * 4);  // 0007F827 mov eax, [edx+ecx*4]
        c.edx = R32(c.esp + 0x24u);  // 0007F82A mov edx, [esp+0x24]
        c.ebx = c.eax + c.edx * 1;  // 0007F82E lea ebx, [eax+edx*1]
        c.edx = R32(c.esp + 0x1Cu);  // 0007F831 mov edx, [esp+0x1C]
        c.esi = c.eax + c.edx * 1;  // 0007F835 lea esi, [eax+edx*1]
        c.eax = c.ecx;  // 0007F838 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F83A cdq
        c.edx = c.edx & 0x1Fu;  // 0007F83B and edx, 0x1F
        c.eax = c.eax + c.edx;  // 0007F83E add eax, edx
        c.edx = R32(c.edi);  // 0007F840 mov edx, [edi]
        c.edx = R32(c.edx + 0x54u);  // 0007F842 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 0007F845 and ecx, 0x1F
        c.ebp = c.ebp << (c.ecx & 31);  // 0007F848 shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F84A sar eax, 0x05
        if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007F850 jz 0x0007F874
            c.ebx = R32(c.esp + 0x20u);  // 0007F852 mov ebx, [esp+0x20]
            c.eax = R32(c.ebx);  // 0007F856 mov eax, [ebx]
            c.ecx = R32(c.eax);  // 0007F858 mov ecx, [eax]
            W32(c.esi, c.ecx);  // 0007F85A mov [esi], ecx
            c.edx = R32(c.eax + 0x4u);  // 0007F85C mov edx, [eax+0x04]
            W32(c.esi + 0x4u, c.edx);  // 0007F85F mov [esi+0x04], edx
            c.ecx = R32(c.eax + 0x8u);  // 0007F862 mov ecx, [eax+0x08]
            W32(c.esi + 0x8u, c.ecx);  // 0007F865 mov [esi+0x08], ecx
            c.edx = R32(c.eax + 0xCu);  // 0007F868 mov edx, [eax+0x0C]
            W32(c.esi + 0xCu, c.edx);  // 0007F86B mov [esi+0x0C], edx
            c.esi = R32(c.esp + 0x10u);  // 0007F86E mov esi, [esp+0x10]
            goto loc_0007F8AE;  // 0007F872 jmp 0x0007F8AE
        }
        c.eax = R32(c.ebx);  // 0007F874 mov eax, [ebx]
        W32(c.esi, c.eax);  // 0007F876 mov [esi], eax
        c.ecx = R32(c.ebx + 0x4u);  // 0007F878 mov ecx, [ebx+0x04]
        W32(c.esi + 0x4u, c.ecx);  // 0007F87B mov [esi+0x04], ecx
        c.edx = R32(c.ebx + 0x8u);  // 0007F87E mov edx, [ebx+0x08]
        W32(c.esi + 0x8u, c.edx);  // 0007F881 mov [esi+0x08], edx
        c.eax = R32(c.ebx + 0xCu);  // 0007F884 mov eax, [ebx+0x0C]
        c.ebx = R32(c.esp + 0x20u);  // 0007F887 mov ebx, [esp+0x20]
        W32(c.esi + 0xCu, c.eax);  // 0007F88B mov [esi+0x0C], eax
        c.esi = R32(c.esp + 0x10u);  // 0007F88E mov esi, [esp+0x10]
        goto loc_0007F8B1;  // 0007F892 jmp 0x0007F8B1
    }
    c.eax = c.ecx;  // 0007F894 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F896 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F897 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F89A add eax, edx
    c.edx = R32(c.edi);  // 0007F89C mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007F89E mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F8A1 and ecx, 0x1F
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F8A4 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F8A6 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_0007F8B1;  // 0007F8AC jz 0x0007F8B1
loc_0007F8AE:
    W32(c.ebx, R32(c.ebx) + 0x10u);  // 0007F8AE add dword ptr [ebx], 0x10
loc_0007F8B1:
    c.eax = R32(c.edi + 0x4u);  // 0007F8B1 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F8B4 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007F8B7 inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x10u, c.esi);  // 0007F8BA mov [esp+0x10], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_0007F80B;  // 0007F8BE jl 0x0007F80B
    c.ebp = Pop(c);  // 0007F8C4 pop ebp
loc_0007F8C5:
    c.edi = Pop(c);  // 0007F8C5 pop edi
    c.esi = Pop(c);  // 0007F8C6 pop esi
    c.ebx = Pop(c);  // 0007F8C7 pop ebx
    c.ecx = Pop(c);  // 0007F8C8 pop ecx
    return Ret(c, 0x14);  // 0007F8C9 ret 0x14
}

// NAL_Codec_CountMaskedWords (00080D00): (context, &n): n raised by 4 for each masked channel of the group (ret 8)
void NAL_Codec_CountMaskedWords(X86Context& c) {
    Push(c, c.esi);  // 00080D00 push esi
    Push(c, c.edi);  // 00080D01 push edi
    c.edi = R32(c.esp + 0xCu);  // 00080D02 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x4u);  // 00080D06 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080D09 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00080D0C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00080D4C;  // 00080D10 jle 0x00080D4C
    Push(c, c.ebx);  // 00080D12 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00080D13 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00080D17 push ebp
loc_00080D18:
    c.ecx = R32(c.eax + 0x24u);  // 00080D18 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00080D1B add ecx, esi
    c.eax = c.ecx;  // 00080D1D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00080D1F cdq
    c.edx = c.edx & 0x1Fu;  // 00080D20 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00080D23 add eax, edx
    c.edx = R32(c.edi);  // 00080D25 mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00080D27 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00080D2A and ecx, 0x1F
    c.ebp = 0x1u;  // 00080D2D mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00080D32 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00080D34 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00080D3A jz 0x00080D3F
        W32(c.ebx, R32(c.ebx) + 0x4u);  // 00080D3C add dword ptr [ebx], 0x04
    }
    c.eax = R32(c.edi + 0x4u);  // 00080D3F mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00080D42 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00080D45 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00080D18;  // 00080D48 jl 0x00080D18
    c.ebp = Pop(c);  // 00080D4A pop ebp
    c.ebx = Pop(c);  // 00080D4B pop ebx
loc_00080D4C:
    c.edi = Pop(c);  // 00080D4C pop edi
    c.esi = Pop(c);  // 00080D4D pop esi
    return Ret(c, 0x8);  // 00080D4E ret 0x08
}

// NAL_Codec_SkipTriplePerChannel3 (000818E0): (context, three unused): stream B aligned and moved 4 on, stream A
// aligned and moved 12 on per channel (ret 0x10)
void NAL_Codec_SkipTriplePerChannel3(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000818E0 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0xCu);  // 000818E4 mov edx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x8u);  // 000818E7 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 000818EA push esi
    c.esi = R32(c.edx);  // 000818EB mov esi, [edx]
    c.esi = c.esi + 0x3u;  // 000818ED add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 000818F0 and esi, 0xFFFFFFFC
    c.esi = c.esi + 0x4u;  // 000818F3 add esi, 0x04
    W32(c.edx, c.esi);  // 000818F6 mov [edx], esi
    c.edx = R32(c.eax);  // 000818F8 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 000818FA add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000818FD and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00081900 mov [eax], edx
    c.esi = R32(c.ecx + 0x4u);  // 00081902 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 00081905 push edi
    c.edi = R32(c.esi + 0x28u);  // 00081906 mov edi, [esi+0x28]
    c.edx = 0u;  // 00081909 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_0008191E;  // 0008190D jle 0x0008191E
loc_00081910:
    W32(c.eax, R32(c.eax) + 0xCu);  // 00081910 add dword ptr [eax], 0x0C
    c.esi = R32(c.ecx + 0x4u);  // 00081913 mov esi, [ecx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 00081916 mov edi, [esi+0x28]
    c.edx = c.edx + 1u;  // 00081919 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00081910;  // 0008191C jl 0x00081910
loc_0008191E:
    c.edi = Pop(c);  // 0008191E pop edi
    c.esi = Pop(c);  // 0008191F pop esi
    return Ret(c, 0x10);  // 00081920 ret 0x10
}

// NAL_Codec_SkipPairPerChannel3 (00082850): (context, three unused): stream B aligned and moved 4 on, stream A
// aligned and moved 8 on per channel (ret 0x10)
void NAL_Codec_SkipPairPerChannel3(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00082850 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0xCu);  // 00082854 mov edx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x8u);  // 00082857 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 0008285A push esi
    c.esi = R32(c.edx);  // 0008285B mov esi, [edx]
    c.esi = c.esi + 0x3u;  // 0008285D add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00082860 and esi, 0xFFFFFFFC
    c.esi = c.esi + 0x4u;  // 00082863 add esi, 0x04
    W32(c.edx, c.esi);  // 00082866 mov [edx], esi
    c.edx = R32(c.eax);  // 00082868 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 0008286A add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008286D and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00082870 mov [eax], edx
    c.esi = R32(c.ecx + 0x4u);  // 00082872 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 00082875 push edi
    c.edi = R32(c.esi + 0x28u);  // 00082876 mov edi, [esi+0x28]
    c.edx = 0u;  // 00082879 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_0008288E;  // 0008287D jle 0x0008288E
loc_00082880:
    W32(c.eax, R32(c.eax) + 0x8u);  // 00082880 add dword ptr [eax], 0x08
    c.esi = R32(c.ecx + 0x4u);  // 00082883 mov esi, [ecx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 00082886 mov edi, [esi+0x28]
    c.edx = c.edx + 1u;  // 00082889 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00082880;  // 0008288C jl 0x00082880
loc_0008288E:
    c.edi = Pop(c);  // 0008288E pop edi
    c.esi = Pop(c);  // 0008288F pop esi
    return Ret(c, 0x10);  // 00082890 ret 0x10
}

// NAL_Codec_LinkAlignedBlocks (00082310): (context, &links, &cursor, size): links aligned to 4; for each masked
// channel the cursor aligned to 16 and stored through links (when not null), then moved size on and links moved 4 on
// (ret 0x10)
void NAL_Codec_LinkAlignedBlocks(X86Context& c) {
    Push(c, c.ebx);  // 00082310 push ebx
    Push(c, c.ebp);  // 00082311 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00082312 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 00082316 push edi
    c.edi = R32(c.esp + 0x14u);  // 00082317 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 0008231B mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0008231D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00082320 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 00082323 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00082325 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082328 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0008232B xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0008238D;  // 0008232F jle 0x0008238D
    Push(c, c.esi);  // 00082331 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00082332 mov esi, [esp+0x1C]
loc_00082336:
    c.ecx = R32(c.eax + 0x24u);  // 00082336 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 00082339 add ecx, ebx
    c.eax = c.ecx;  // 0008233B mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008233D cdq
    c.edx = c.edx & 0x1Fu;  // 0008233E and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082341 add eax, edx
    c.edx = R32(c.ebp);  // 00082343 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00082346 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082349 and ecx, 0x1F
    c.ebp = 0x1u;  // 0008234C mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00082351 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082353 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082359 jz 0x0008237D
        c.eax = R32(c.esi);  // 0008235B mov eax, [esi]
        c.eax = c.eax + 0xFu;  // 0008235D add eax, 0x0F
        c.eax = c.eax & 0xFFFFFFF0u;  // 00082360 and eax, 0xFFFFFFF0
        W32(c.esi, c.eax);  // 00082363 mov [esi], eax
        c.ecx = R32(c.edi);  // 00082365 mov ecx, [edi]
        if (c.ecx != 0) {  // 00082369 jz 0x0008236D
            W32(c.ecx, c.eax);  // 0008236B mov [ecx], eax
        }
        c.eax = R32(c.esp + 0x20u);  // 0008236D mov eax, [esp+0x20]
        c.ecx = R32(c.esi);  // 00082371 mov ecx, [esi]
        c.eax = c.eax << 5u;  // 00082373 shl eax, 0x05
        c.ecx = c.ecx + c.eax;  // 00082376 add ecx, eax
        W32(c.esi, c.ecx);  // 00082378 mov [esi], ecx
        W32(c.edi, R32(c.edi) + 0x4u);  // 0008237A add dword ptr [edi], 0x04
    }
    c.ebp = R32(c.esp + 0x14u);  // 0008237D mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00082381 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082384 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00082387 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00082336;  // 0008238A jl 0x00082336
    c.esi = Pop(c);  // 0008238C pop esi
loc_0008238D:
    c.edi = Pop(c);  // 0008238D pop edi
    c.ebp = Pop(c);  // 0008238E pop ebp
    c.ebx = Pop(c);  // 0008238F pop ebx
    return Ret(c, 0x10);  // 00082390 ret 0x10
}

// NAL_Codec_LinkAlignedBlocks32 (000829F0): (context, &links, &cursor, size): links aligned to 4, stream B aligned to
// 16; for each masked channel the cursor aligned to 16 and stored through links (when not null), moved size on, links
// moved 4 on and stream B 32 on (ret 0x10)
void NAL_Codec_LinkAlignedBlocks32(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000829F0 push ebx
    Push(c, c.ebp);  // 000829F1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000829F2 mov ebp, [esp+0x0C]
    c.ebx = R32(c.ebp + 0xCu);  // 000829F6 mov ebx, [ebp+0x0C]
    Push(c, c.edi);  // 000829F9 push edi
    c.edi = R32(c.esp + 0x14u);  // 000829FA mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 000829FE mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 00082A00 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00082A03 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 00082A06 mov [edi], eax
    c.ecx = R32(c.ebx);  // 00082A08 mov ecx, [ebx]
    c.ecx = c.ecx + 0xFu;  // 00082A0A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082A0D and ecx, 0xFFFFFFF0
    W32(c.ebx, c.ecx);  // 00082A10 mov [ebx], ecx
    c.eax = R32(c.ebp + 0x4u);  // 00082A12 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082A15 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00082A18 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 00082A1C mov [esp+0x14], edx
    if (int32_t(ua) <= 0) goto loc_00082A89;  // 00082A20 jle 0x00082A89
    Push(c, c.esi);  // 00082A22 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00082A23 mov esi, [esp+0x1C]
loc_00082A27:
    c.ecx = R32(c.eax + 0x24u);  // 00082A27 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00082A2A add ecx, edx
    c.eax = c.ecx;  // 00082A2C mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082A2E cdq
    c.edx = c.edx & 0x1Fu;  // 00082A2F and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082A32 add eax, edx
    c.edx = R32(c.ebp);  // 00082A34 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00082A37 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082A3A and ecx, 0x1F
    c.ebp = 0x1u;  // 00082A3D mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00082A42 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082A44 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082A4A jz 0x00082A71
        c.eax = R32(c.esi);  // 00082A4C mov eax, [esi]
        c.eax = c.eax + 0xFu;  // 00082A4E add eax, 0x0F
        c.eax = c.eax & 0xFFFFFFF0u;  // 00082A51 and eax, 0xFFFFFFF0
        W32(c.esi, c.eax);  // 00082A54 mov [esi], eax
        c.ecx = R32(c.edi);  // 00082A56 mov ecx, [edi]
        if (c.ecx != 0) {  // 00082A5A jz 0x00082A5E
            W32(c.ecx, c.eax);  // 00082A5C mov [ecx], eax
        }
        c.edx = R32(c.esi);  // 00082A5E mov edx, [esi]
        c.eax = R32(c.esp + 0x20u);  // 00082A60 mov eax, [esp+0x20]
        c.eax = c.eax << 5u;  // 00082A64 shl eax, 0x05
        c.edx = c.edx + c.eax;  // 00082A67 add edx, eax
        W32(c.esi, c.edx);  // 00082A69 mov [esi], edx
        W32(c.edi, R32(c.edi) + 0x4u);  // 00082A6B add dword ptr [edi], 0x04
        W32(c.ebx, R32(c.ebx) + 0x20u);  // 00082A6E add dword ptr [ebx], 0x20
    }
    c.ebp = R32(c.esp + 0x14u);  // 00082A71 mov ebp, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00082A75 mov edx, [esp+0x18]
    c.eax = R32(c.ebp + 0x4u);  // 00082A79 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082A7C mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00082A7F inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00082A82 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00082A27;  // 00082A86 jl 0x00082A27
    c.esi = Pop(c);  // 00082A88 pop esi
loc_00082A89:
    c.edi = Pop(c);  // 00082A89 pop edi
    c.ebp = Pop(c);  // 00082A8A pop ebp
    c.ebx = Pop(c);  // 00082A8B pop ebx
    return Ret(c, 0x10);  // 00082A8C ret 0x10
}

// NAL_Block32_GatherStrided (00082A90): (context, &dst, &sources, two unused, n, stride): sources aligned to 4, dst
// and stream B to 16; for each masked channel n 32-byte blocks copied from the next source's cursor to dst with the
// stride (the source moved 32 on each), sources moved 4 on, dst and stream B 32 on (ret 0x1c)
void NAL_Block32_GatherStrided(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00082A90 push ecx
    Push(c, c.ebx);  // 00082A91 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00082A92 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00082A96 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00082A97 mov ebp, [esp+0x18]
    c.eax = R32(c.ebp);  // 00082A9B mov eax, [ebp]
    c.eax = c.eax + 0x3u;  // 00082A9E add eax, 0x03
    Push(c, c.esi);  // 00082AA1 push esi
    c.esi = R32(c.esp + 0x18u);  // 00082AA2 mov esi, [esp+0x18]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00082AA6 and eax, 0xFFFFFFFC
    Push(c, c.edi);  // 00082AA9 push edi
    c.edi = R32(c.ebx + 0xCu);  // 00082AAA mov edi, [ebx+0x0C]
    W32(c.ebp, c.eax);  // 00082AAD mov [ebp], eax
    c.ecx = R32(c.esi);  // 00082AB0 mov ecx, [esi]
    c.ecx = c.ecx + 0xFu;  // 00082AB2 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082AB5 and ecx, 0xFFFFFFF0
    W32(c.esi, c.ecx);  // 00082AB8 mov [esi], ecx
    c.edx = R32(c.edi);  // 00082ABA mov edx, [edi]
    c.edx = c.edx + 0xFu;  // 00082ABC add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00082ABF and edx, 0xFFFFFFF0
    W32(c.edi, c.edx);  // 00082AC2 mov [edi], edx
    c.eax = R32(c.ebx + 0x4u);  // 00082AC4 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082AC7 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00082ACA xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 00082ACE mov [esp+0x10], edi
    W32(c.esp + 0x20u, c.edx);  // 00082AD2 mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_00082B54;  // 00082AD6 jle 0x00082B54
loc_00082AD8:
    c.ecx = R32(c.eax + 0x24u);  // 00082AD8 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00082ADB add ecx, edx
    c.eax = c.ecx;  // 00082ADD mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082ADF cdq
    c.edx = c.edx & 0x1Fu;  // 00082AE0 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082AE3 add eax, edx
    c.edx = R32(c.ebx);  // 00082AE5 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00082AE7 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082AEA and ecx, 0x1F
    c.ebx = 0x1u;  // 00082AED mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 00082AF2 shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082AF4 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) == 0) goto loc_00082B3D;  // 00082AFA jz 0x00082B3D
    c.ebx = R32(c.esp + 0x2Cu);  // 00082AFC mov ebx, [esp+0x2C]
    ua = c.ebx;
    c.edx = R32(c.esi);  // 00082B02 mov edx, [esi]
    c.eax = R32(c.ebp);  // 00082B04 mov eax, [ebp]
    if (int32_t(ua) <= 0) goto loc_00082B33;  // 00082B07 jle 0x00082B33
    c.esp = c.esp;  // 00082B09 lea esp, [esp]
loc_00082B10:
    c.esi = R32(c.eax);  // 00082B10 mov esi, [eax]
    c.edi = c.edx;  // 00082B12 mov edi, edx
    c.ecx = 0x8u;  // 00082B14 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00082B19 rep movsd
    c.edi = R32(c.eax);  // 00082B1B mov edi, [eax]
    c.esi = R32(c.esp + 0x30u);  // 00082B1D mov esi, [esp+0x30]
    c.edi = c.edi + 0x20u;  // 00082B21 add edi, 0x20
    c.edx = c.edx + c.esi;  // 00082B24 add edx, esi
    c.ebx = c.ebx - 1u;  // 00082B26 dec ebx
    ua = c.ebx;
    W32(c.eax, c.edi);  // 00082B27 mov [eax], edi
    if (ua != 0) goto loc_00082B10;  // 00082B29 jnz 0x00082B10
    c.esi = R32(c.esp + 0x1Cu);  // 00082B2B mov esi, [esp+0x1C]
    c.edi = R32(c.esp + 0x10u);  // 00082B2F mov edi, [esp+0x10]
loc_00082B33:
    W32(c.ebp, R32(c.ebp) + 0x4u);  // 00082B33 add dword ptr [ebp], 0x04
    W32(c.esi, R32(c.esi) + 0x20u);  // 00082B37 add dword ptr [esi], 0x20
    W32(c.edi, R32(c.edi) + 0x20u);  // 00082B3A add dword ptr [edi], 0x20
loc_00082B3D:
    c.ebx = R32(c.esp + 0x18u);  // 00082B3D mov ebx, [esp+0x18]
    c.edx = R32(c.esp + 0x20u);  // 00082B41 mov edx, [esp+0x20]
    c.eax = R32(c.ebx + 0x4u);  // 00082B45 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082B48 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00082B4B inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 00082B4E mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00082AD8;  // 00082B52 jl 0x00082AD8
loc_00082B54:
    c.edi = Pop(c);  // 00082B54 pop edi
    c.esi = Pop(c);  // 00082B55 pop esi
    c.ebp = Pop(c);  // 00082B56 pop ebp
    c.ebx = Pop(c);  // 00082B57 pop ebx
    c.ecx = Pop(c);  // 00082B58 pop ecx
    return Ret(c, 0x1C);  // 00082B59 ret 0x1C
}

// NAL_Block32_CopyStrided (00082B60): (context, &dst, &cursor, n, stride): dst and stream B aligned to 16; for each
// masked channel the cursor aligned to 16 and n 32-byte blocks copied from it to dst with the stride, dst and stream
// B moved 32 on (ret 0x14)
void NAL_Block32_CopyStrided(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00082B60 push ecx
    Push(c, c.ebp);  // 00082B61 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00082B62 mov ebp, [esp+0x10]
    c.ecx = R32(c.ebp);  // 00082B66 mov ecx, [ebp]
    c.ecx = c.ecx + 0xFu;  // 00082B69 add ecx, 0x0F
    Push(c, c.esi);  // 00082B6C push esi
    c.esi = R32(c.esp + 0x10u);  // 00082B6D mov esi, [esp+0x10]
    c.eax = R32(c.esi + 0xCu);  // 00082B71 mov eax, [esi+0x0C]
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082B74 and ecx, 0xFFFFFFF0
    W32(c.ebp, c.ecx);  // 00082B77 mov [ebp], ecx
    c.edx = R32(c.eax);  // 00082B7A mov edx, [eax]
    c.edx = c.edx + 0xFu;  // 00082B7C add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00082B7F and edx, 0xFFFFFFF0
    W32(c.eax, c.edx);  // 00082B82 mov [eax], edx
    W32(c.esp + 0x8u, c.eax);  // 00082B84 mov [esp+0x08], eax
    c.eax = R32(c.esi + 0x4u);  // 00082B88 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082B8B mov ecx, [eax+0x28]
    c.edx = 0u;  // 00082B8E xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 00082B92 mov [esp+0x14], edx
    if (int32_t(ua) <= 0) goto loc_00082C24;  // 00082B96 jle 0x00082C24
    Push(c, c.ebx);  // 00082B9C push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00082B9D mov ebx, [esp+0x1C]
    Push(c, c.edi);  // 00082BA1 push edi
loc_00082BA2:
    c.ecx = R32(c.eax + 0x24u);  // 00082BA2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00082BA5 add ecx, edx
    c.eax = c.ecx;  // 00082BA7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082BA9 cdq
    c.edx = c.edx & 0x1Fu;  // 00082BAA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082BAD add eax, edx
    c.edx = R32(c.esi);  // 00082BAF mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00082BB1 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082BB4 and ecx, 0x1F
    c.edi = 0x1u;  // 00082BB7 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00082BBC shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082BBE sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00082C0F;  // 00082BC4 jz 0x00082C0F
    c.eax = R32(c.ebx);  // 00082BC6 mov eax, [ebx]
    c.edx = R32(c.esp + 0x24u);  // 00082BC8 mov edx, [esp+0x24]
    c.eax = c.eax + 0xFu;  // 00082BCC add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082BCF and eax, 0xFFFFFFF0
    ua = c.edx;
    W32(c.ebx, c.eax);  // 00082BD4 mov [ebx], eax
    c.eax = R32(c.ebp);  // 00082BD6 mov eax, [ebp]
    if (int32_t(ua) <= 0) goto loc_00082BFF;  // 00082BD9 jle 0x00082BFF
    goto loc_00082BE0;  // 00082BDB jmp 0x00082BE0
loc_00082BE0:
    c.esi = R32(c.ebx);  // 00082BE0 mov esi, [ebx]
    c.edi = c.eax;  // 00082BE2 mov edi, eax
    c.ecx = 0x8u;  // 00082BE4 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00082BE9 rep movsd
    c.edi = R32(c.ebx);  // 00082BEB mov edi, [ebx]
    c.esi = R32(c.esp + 0x28u);  // 00082BED mov esi, [esp+0x28]
    c.edi = c.edi + 0x20u;  // 00082BF1 add edi, 0x20
    c.eax = c.eax + c.esi;  // 00082BF4 add eax, esi
    c.edx = c.edx - 1u;  // 00082BF6 dec edx
    ua = c.edx;
    W32(c.ebx, c.edi);  // 00082BF7 mov [ebx], edi
    if (ua != 0) goto loc_00082BE0;  // 00082BF9 jnz 0x00082BE0
    c.esi = R32(c.esp + 0x18u);  // 00082BFB mov esi, [esp+0x18]
loc_00082BFF:
    c.edx = R32(c.ebp);  // 00082BFF mov edx, [ebp]
    c.eax = R32(c.esp + 0x10u);  // 00082C02 mov eax, [esp+0x10]
    c.edx = c.edx + 0x20u;  // 00082C06 add edx, 0x20
    W32(c.ebp, c.edx);  // 00082C09 mov [ebp], edx
    W32(c.eax, R32(c.eax) + 0x20u);  // 00082C0C add dword ptr [eax], 0x20
loc_00082C0F:
    c.edx = R32(c.esp + 0x1Cu);  // 00082C0F mov edx, [esp+0x1C]
    c.eax = R32(c.esi + 0x4u);  // 00082C13 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082C16 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 00082C19 inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 00082C1C mov [esp+0x1C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00082BA2;  // 00082C20 jl 0x00082BA2
    c.edi = Pop(c);  // 00082C22 pop edi
    c.ebx = Pop(c);  // 00082C23 pop ebx
loc_00082C24:
    c.esi = Pop(c);  // 00082C24 pop esi
    c.ebp = Pop(c);  // 00082C25 pop ebp
    c.ecx = Pop(c);  // 00082C26 pop ecx
    return Ret(c, 0x14);  // 00082C27 ret 0x14
}

// NAL_Block32_DecodeChannels (00082CC0): (context, dst offset, &cursor, src offset, slots): the cursor and stream B
// aligned to 16; for each channel with a slot the 32 bytes at slot+dst offset read from the cursor when masked
// (cursor and stream B moved 32 on), else copied from slot+src offset; masked channels without a slot still move both
// (ret 0x14)
void NAL_Block32_DecodeChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00082CC0 push ecx
    Push(c, c.ebx);  // 00082CC1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00082CC2 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 00082CC6 mov eax, [ebx+0x0C]
    Push(c, c.ebp);  // 00082CC9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00082CCA mov ebp, [esp+0x18]
    c.ecx = R32(c.ebp);  // 00082CCE mov ecx, [ebp]
    c.ecx = c.ecx + 0xFu;  // 00082CD1 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082CD4 and ecx, 0xFFFFFFF0
    W32(c.ebp, c.ecx);  // 00082CD7 mov [ebp], ecx
    c.edx = R32(c.eax);  // 00082CDA mov edx, [eax]
    c.edx = c.edx + 0xFu;  // 00082CDC add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00082CDF and edx, 0xFFFFFFF0
    W32(c.eax, c.edx);  // 00082CE2 mov [eax], edx
    W32(c.esp + 0x8u, c.eax);  // 00082CE4 mov [esp+0x08], eax
    c.eax = R32(c.ebx + 0x4u);  // 00082CE8 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082CEB mov ecx, [eax+0x28]
    Push(c, c.esi);  // 00082CEE push esi
    c.esi = 0u;  // 00082CEF xor esi, esi
    ua = c.ecx;
    W32(c.esp + 0x14u, c.esi);  // 00082CF3 mov [esp+0x14], esi
    if (int32_t(ua) <= 0) goto loc_00082DAB;  // 00082CF7 jle 0x00082DAB
    Push(c, c.edi);  // 00082CFD push edi
    c.edi = c.edi;  // 00082CFE mov edi, edi
loc_00082D00:
    c.eax = R32(c.eax + 0x24u);  // 00082D00 mov eax, [eax+0x24]
    c.ecx = c.eax + c.esi * 1;  // 00082D03 lea ecx, [eax+esi*1]
    c.eax = R32(c.esp + 0x28u);  // 00082D06 mov eax, [esp+0x28]
    if (int32_t(R32(c.eax + c.ecx * 4)) >= int32_t(0x0u)) {  // 00082D0E jl 0x00082D68
        c.ecx = R32(c.ebx + 0x4u);  // 00082D10 mov ecx, [ebx+0x04]
        c.edx = R32(c.ecx + 0x24u);  // 00082D13 mov edx, [ecx+0x24]
        c.ecx = c.edx + c.esi * 1;  // 00082D16 lea ecx, [edx+esi*1]
        c.eax = R32(c.eax + c.ecx * 4);  // 00082D19 mov eax, [eax+ecx*4]
        c.edx = R32(c.esp + 0x24u);  // 00082D1C mov edx, [esp+0x24]
        c.edx = c.edx + c.eax;  // 00082D20 add edx, eax
        W32(c.esp + 0x20u, c.edx);  // 00082D22 mov [esp+0x20], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00082D26 mov edx, [esp+0x1C]
        c.edi = c.eax + c.edx * 1;  // 00082D2A lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 00082D2D mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082D2F cdq
        c.edx = c.edx & 0x1Fu;  // 00082D30 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 00082D33 add eax, edx
        c.edx = R32(c.ebx);  // 00082D35 mov edx, [ebx]
        c.edx = R32(c.edx + 0x54u);  // 00082D37 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00082D3A and ecx, 0x1F
        c.esi = 0x1u;  // 00082D3D mov esi, 0x01
        c.esi = c.esi << (c.ecx & 31);  // 00082D42 shl esi, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082D44 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.esi;
        c.ecx = 0x8u;  // 00082D4A mov ecx, 0x08
        if ((ua & ub) != 0) {  // 00082D4F jz 0x00082D5C
            c.esi = R32(c.ebp);  // 00082D51 mov esi, [ebp]
            x86_rep_movs(c, kernel::g_base, 4);  // 00082D54 rep movsd
            c.esi = R32(c.esp + 0x18u);  // 00082D56 mov esi, [esp+0x18]
            goto loc_00082D87;  // 00082D5A jmp 0x00082D87
        }
        c.esi = R32(c.esp + 0x20u);  // 00082D5C mov esi, [esp+0x20]
        x86_rep_movs(c, kernel::g_base, 4);  // 00082D60 rep movsd
        c.esi = R32(c.esp + 0x18u);  // 00082D62 mov esi, [esp+0x18]
        goto loc_00082D97;  // 00082D66 jmp 0x00082D97
    }
    c.eax = c.ecx;  // 00082D68 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082D6A cdq
    c.edx = c.edx & 0x1Fu;  // 00082D6B and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082D6E add eax, edx
    c.edx = R32(c.ebx);  // 00082D70 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00082D72 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082D75 and ecx, 0x1F
    c.edi = 0x1u;  // 00082D78 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00082D7D shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082D7F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00082D97;  // 00082D85 jz 0x00082D97
loc_00082D87:
    c.edx = R32(c.ebp);  // 00082D87 mov edx, [ebp]
    c.eax = R32(c.esp + 0x10u);  // 00082D8A mov eax, [esp+0x10]
    c.edx = c.edx + 0x20u;  // 00082D8E add edx, 0x20
    W32(c.ebp, c.edx);  // 00082D91 mov [ebp], edx
    W32(c.eax, R32(c.eax) + 0x20u);  // 00082D94 add dword ptr [eax], 0x20
loc_00082D97:
    c.eax = R32(c.ebx + 0x4u);  // 00082D97 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082D9A mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00082D9D inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x18u, c.esi);  // 00082DA0 mov [esp+0x18], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00082D00;  // 00082DA4 jl 0x00082D00
    c.edi = Pop(c);  // 00082DAA pop edi
loc_00082DAB:
    c.esi = Pop(c);  // 00082DAB pop esi
    c.ebp = Pop(c);  // 00082DAC pop ebp
    c.ebx = Pop(c);  // 00082DAD pop ebx
    c.ecx = Pop(c);  // 00082DAE pop ecx
    return Ret(c, 0x14);  // 00082DAF ret 0x14
}

// NAL_Block32_CopyStaticChannels (00082DC0): (context, unused, dst offset, skip, slots): stream B aligned to 16; for
// each masked channel, unless skip is set, the 32 bytes at stream B copied to slot+dst offset; stream B moved 32 on
// per masked channel (ret 0x10)
void NAL_Block32_CopyStaticChannels(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00082DC0 push ebx
    Push(c, c.ebp);  // 00082DC1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00082DC2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00082DC6 push esi
    c.esi = R32(c.ebp + 0xCu);  // 00082DC7 mov esi, [ebp+0x0C]
    c.eax = R32(c.esi);  // 00082DCA mov eax, [esi]
    c.eax = c.eax + 0xFu;  // 00082DCC add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082DCF and eax, 0xFFFFFFF0
    W32(c.esi, c.eax);  // 00082DD2 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00082DD4 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082DD7 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 00082DDA xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.esi);  // 00082DDE mov [esp+0x10], esi
    if (int32_t(ua) <= 0) goto loc_00082E7A;  // 00082DE2 jle 0x00082E7A
    Push(c, c.edi);  // 00082DE8 push edi
    c.esp = c.esp;  // 00082DE9 lea esp, [esp]
loc_00082DF0:
    c.ecx = R32(c.eax + 0x24u);  // 00082DF0 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x20u);  // 00082DF3 mov edx, [esp+0x20]
    c.ecx = c.ecx + c.ebx;  // 00082DF7 add ecx, ebx
    c.edi = R32(c.edx + c.ecx * 4);  // 00082DF9 mov edi, [edx+ecx*4]
    if (int32_t(c.edi) < 0) goto loc_00082E3F;  // 00082DFE jl 0x00082E3F
    c.eax = c.ecx;  // 00082E00 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082E02 cdq
    c.edx = c.edx & 0x1Fu;  // 00082E03 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082E06 add eax, edx
    c.edx = R32(c.ebp);  // 00082E08 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00082E0B mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082E0E and ecx, 0x1F
    c.esi = 0x1u;  // 00082E11 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00082E16 shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082E18 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.esi) == 0) goto loc_00082E3B;  // 00082E1E jz 0x00082E3B
    c.eax = R32(c.esp + 0x14u);  // 00082E20 mov eax, [esp+0x14]
    c.esi = R32(c.eax);  // 00082E24 mov esi, [eax]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00082E26 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) != 0) goto loc_00082E3B;  // 00082E2C jnz 0x00082E3B
    c.ecx = R32(c.esp + 0x18u);  // 00082E2E mov ecx, [esp+0x18]
    c.edi = c.edi + c.ecx;  // 00082E32 add edi, ecx
    c.ecx = 0x8u;  // 00082E34 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00082E39 rep movsd
loc_00082E3B:
    c.esi = R32(c.esp + 0x14u);  // 00082E3B mov esi, [esp+0x14]
loc_00082E3F:
    c.edx = R32(c.ebp + 0x4u);  // 00082E3F mov edx, [ebp+0x04]
    c.ecx = R32(c.edx + 0x24u);  // 00082E42 mov ecx, [edx+0x24]
    c.ecx = c.ecx + c.ebx;  // 00082E45 add ecx, ebx
    c.eax = c.ecx;  // 00082E47 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082E49 cdq
    c.edx = c.edx & 0x1Fu;  // 00082E4A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00082E4D add eax, edx
    c.edx = R32(c.ebp);  // 00082E4F mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00082E52 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082E55 and ecx, 0x1F
    c.edi = 0x1u;  // 00082E58 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00082E5D shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082E5F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) != 0) {  // 00082E65 jz 0x00082E6A
        W32(c.esi, R32(c.esi) + 0x20u);  // 00082E67 add dword ptr [esi], 0x20
    }
    c.eax = R32(c.ebp + 0x4u);  // 00082E6A mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082E6D mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00082E70 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00082DF0;  // 00082E73 jl 0x00082DF0
    c.edi = Pop(c);  // 00082E79 pop edi
loc_00082E7A:
    c.esi = Pop(c);  // 00082E7A pop esi
    c.ebp = Pop(c);  // 00082E7B pop ebp
    c.ebx = Pop(c);  // 00082E7C pop ebx
    return Ret(c, 0x10);  // 00082E7D ret 0x10
}

// AnimList2_NewIterator (00083F00): this in ecx: an iterator allocated (12 bytes, 0x93950): vtable 0x7c2d0c, +4
// this+4, +8 the first node's value (+4 of this's +0xc), or 0; returns it, or 0
void AnimList2_NewIterator(X86Context& c) {
    Push(c, c.esi);  // 00083F00 push esi
    Push(c, 0x0u);  // 00083F01 push 0x00
    Push(c, 0x4u);  // 00083F03 push 0x04
    Push(c, 0xCu);  // 00083F05 push 0x0C
    c.esi = c.ecx;  // 00083F07 mov esi, ecx
    CallAt(c, 0x00093950, 0x00083F0E);  // 00083F09 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00083F0E add esp, 0x0C
    if (c.eax != 0) {  // 00083F13 jz 0x00083F39
        c.ecx = c.esi + 0x4u;  // 00083F15 lea ecx, [esi+0x04]
        W32(c.eax, 0x7C2D0Cu);  // 00083F18 mov dword ptr [eax], 0x7C2D0C
        W32(c.eax + 0x4u, c.ecx);  // 00083F1E mov [eax+0x04], ecx
        c.ecx = R32(c.ecx + 0x8u);  // 00083F21 mov ecx, [ecx+0x08]
        if (c.ecx != 0) {  // 00083F26 jz 0x00083F30
            c.ecx = R32(c.ecx + 0x4u);  // 00083F28 mov ecx, [ecx+0x04]
            W32(c.eax + 0x8u, c.ecx);  // 00083F2B mov [eax+0x08], ecx
            c.esi = Pop(c);  // 00083F2E pop esi
            return Ret(c);  // 00083F2F ret
        }
        W32(c.eax + 0x8u, 0x0u);  // 00083F30 mov dword ptr [eax+0x08], 0x00
        c.esi = Pop(c);  // 00083F37 pop esi
        return Ret(c);  // 00083F38 ret
    }
    c.eax = 0u;  // 00083F39 xor eax, eax
    c.esi = Pop(c);  // 00083F3B pop esi
    return Ret(c);  // 00083F3C ret
}

// AnimList3_NewIterator (00084030): this in ecx: an iterator allocated (12 bytes, 0x93950): vtable 0x7c2d58, +4
// this+4, +8 the first node's value (+4 of this's +0xc), or 0; returns it, or 0
void AnimList3_NewIterator(X86Context& c) {
    Push(c, c.esi);  // 00084030 push esi
    Push(c, 0x0u);  // 00084031 push 0x00
    Push(c, 0x4u);  // 00084033 push 0x04
    Push(c, 0xCu);  // 00084035 push 0x0C
    c.esi = c.ecx;  // 00084037 mov esi, ecx
    CallAt(c, 0x00093950, 0x0008403E);  // 00084039 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0008403E add esp, 0x0C
    if (c.eax != 0) {  // 00084043 jz 0x00084069
        c.ecx = c.esi + 0x4u;  // 00084045 lea ecx, [esi+0x04]
        W32(c.eax, 0x7C2D58u);  // 00084048 mov dword ptr [eax], 0x7C2D58
        W32(c.eax + 0x4u, c.ecx);  // 0008404E mov [eax+0x04], ecx
        c.ecx = R32(c.ecx + 0x8u);  // 00084051 mov ecx, [ecx+0x08]
        if (c.ecx != 0) {  // 00084056 jz 0x00084060
            c.ecx = R32(c.ecx + 0x4u);  // 00084058 mov ecx, [ecx+0x04]
            W32(c.eax + 0x8u, c.ecx);  // 0008405B mov [eax+0x08], ecx
            c.esi = Pop(c);  // 0008405E pop esi
            return Ret(c);  // 0008405F ret
        }
        W32(c.eax + 0x8u, 0x0u);  // 00084060 mov dword ptr [eax+0x08], 0x00
        c.esi = Pop(c);  // 00084067 pop esi
        return Ret(c);  // 00084068 ret
    }
    c.eax = 0u;  // 00084069 xor eax, eax
    c.esi = Pop(c);  // 0008406B pop esi
    return Ret(c);  // 0008406C ret
}

// AnimList3Iterator_DeletingDtor (00084070): (flags), this in ecx: the vtable set to 0x7c2d6c, the iterator freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
void AnimList3Iterator_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00084075 push esi
    c.esi = c.ecx;  // 00084076 mov esi, ecx
    W32(c.esi, 0x7C2D6Cu);  // 00084078 mov dword ptr [esi], 0x7C2D6C
    if ((ua & ub) != 0) {  // 0008407E jz 0x00084089
        Push(c, c.esi);  // 00084080 push esi
        CallAt(c, 0x000939B0, 0x00084086);  // 00084081 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00084086 add esp, 0x04
    }
    c.eax = c.esi;  // 00084089 mov eax, esi
    c.esi = Pop(c);  // 0008408B pop esi
    return Ret(c, 0x4);  // 0008408C ret 0x04
}

// AnimList4_NewIterator (00084150): this in ecx: an iterator allocated (12 bytes, 0x93950): vtable 0x7c2da4, +4
// this+4, +8 the first node's value (+4 of this's +0xc), or 0; returns it, or 0
void AnimList4_NewIterator(X86Context& c) {
    Push(c, c.esi);  // 00084150 push esi
    Push(c, 0x0u);  // 00084151 push 0x00
    Push(c, 0x4u);  // 00084153 push 0x04
    Push(c, 0xCu);  // 00084155 push 0x0C
    c.esi = c.ecx;  // 00084157 mov esi, ecx
    CallAt(c, 0x00093950, 0x0008415E);  // 00084159 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0008415E add esp, 0x0C
    if (c.eax != 0) {  // 00084163 jz 0x00084189
        c.ecx = c.esi + 0x4u;  // 00084165 lea ecx, [esi+0x04]
        W32(c.eax, 0x7C2DA4u);  // 00084168 mov dword ptr [eax], 0x7C2DA4
        W32(c.eax + 0x4u, c.ecx);  // 0008416E mov [eax+0x04], ecx
        c.ecx = R32(c.ecx + 0x8u);  // 00084171 mov ecx, [ecx+0x08]
        if (c.ecx != 0) {  // 00084176 jz 0x00084180
            c.ecx = R32(c.ecx + 0x4u);  // 00084178 mov ecx, [ecx+0x04]
            W32(c.eax + 0x8u, c.ecx);  // 0008417B mov [eax+0x08], ecx
            c.esi = Pop(c);  // 0008417E pop esi
            return Ret(c);  // 0008417F ret
        }
        W32(c.eax + 0x8u, 0x0u);  // 00084180 mov dword ptr [eax+0x08], 0x00
        c.esi = Pop(c);  // 00084187 pop esi
        return Ret(c);  // 00084188 ret
    }
    c.eax = 0u;  // 00084189 xor eax, eax
    c.esi = Pop(c);  // 0008418B pop esi
    return Ret(c);  // 0008418C ret
}

// AnimList4Iterator_DeletingDtor (00084190): (flags), this in ecx: the vtable set to 0x7c2db8, the iterator freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
void AnimList4Iterator_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00084195 push esi
    c.esi = c.ecx;  // 00084196 mov esi, ecx
    W32(c.esi, 0x7C2DB8u);  // 00084198 mov dword ptr [esi], 0x7C2DB8
    if ((ua & ub) != 0) {  // 0008419E jz 0x000841A9
        Push(c, c.esi);  // 000841A0 push esi
        CallAt(c, 0x000939B0, 0x000841A6);  // 000841A1 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000841A6 add esp, 0x04
    }
    c.eax = c.esi;  // 000841A9 mov eax, esi
    c.esi = Pop(c);  // 000841AB pop esi
    return Ret(c, 0x4);  // 000841AC ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0007C3E0) { decomp::NAL_Int1_DecodeChannelsCounted(ctx); }
DECOMP_FUNC(0007C4A0) { decomp::NAL_Int1_DecodeMaskedChannels(ctx); }
DECOMP_FUNC(0007C700) { decomp::NAL_Codec_DecodeLengthBlocks(ctx); }
DECOMP_FUNC(0007C810) { decomp::NAL_Int1_DecodeChannels(ctx); }
DECOMP_FUNC(0007C970) { decomp::NAL_Codec_BuildByteStringRecords(ctx); }
DECOMP_FUNC(0007D020) { decomp::NAL_Codec_SkipByteStrings(ctx); }
DECOMP_FUNC(0007D290) { decomp::NAL_Codec_LinkBlocks(ctx); }
DECOMP_FUNC(0007D330) { decomp::NAL_Int1_GatherStrided(ctx); }
DECOMP_FUNC(0007D500) { decomp::NAL_Packed8Float1_DecodeChannels(ctx); }
DECOMP_FUNC(0007F250) { decomp::NAL_Codec_SkipByteStringTriples(ctx); }
DECOMP_FUNC(0007F5E0) { decomp::NAL_Float4_GatherStrided(ctx); }
DECOMP_FUNC(0007F6A0) { decomp::NAL_Float4_CopyStrided(ctx); }
DECOMP_FUNC(0007F7E0) { decomp::NAL_Float4_DecodeChannels(ctx); }
DECOMP_FUNC(00080D00) { decomp::NAL_Codec_CountMaskedWords(ctx); }
DECOMP_FUNC(000818E0) { decomp::NAL_Codec_SkipTriplePerChannel3(ctx); }
DECOMP_FUNC(00082850) { decomp::NAL_Codec_SkipPairPerChannel3(ctx); }
DECOMP_FUNC(00082310) { decomp::NAL_Codec_LinkAlignedBlocks(ctx); }
DECOMP_FUNC(000829F0) { decomp::NAL_Codec_LinkAlignedBlocks32(ctx); }
DECOMP_FUNC(00082A90) { decomp::NAL_Block32_GatherStrided(ctx); }
DECOMP_FUNC(00082B60) { decomp::NAL_Block32_CopyStrided(ctx); }
DECOMP_FUNC(00082CC0) { decomp::NAL_Block32_DecodeChannels(ctx); }
DECOMP_FUNC(00082DC0) { decomp::NAL_Block32_CopyStaticChannels(ctx); }
DECOMP_FUNC(00083F00) { decomp::AnimList2_NewIterator(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// AnimList2Iterator_DeletingDtor (00083F40): (flags), this in ecx: the vtable set to 0x7c2d20, the iterator freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
static void AnimList2Iterator_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00083F45 push esi
    c.esi = c.ecx;  // 00083F46 mov esi, ecx
    W32(c.esi, 0x7C2D20u);  // 00083F48 mov dword ptr [esi], 0x7C2D20
    if ((ua & ub) != 0) {  // 00083F4E jz 0x00083F59
        Push(c, c.esi);  // 00083F50 push esi
        CallAt(c, 0x000939B0, 0x00083F56);  // 00083F51 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00083F56 add esp, 0x04
    }
    c.eax = c.esi;  // 00083F59 mov eax, esi
    c.esi = Pop(c);  // 00083F5B pop esi
    return Ret(c, 0x4);  // 00083F5C ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00083F40) { decomp::exact::AnimList2Iterator_DeletingDtor(ctx); }
DECOMP_FUNC(00084030) { decomp::AnimList3_NewIterator(ctx); }
DECOMP_FUNC(00084070) { decomp::AnimList3Iterator_DeletingDtor(ctx); }
DECOMP_FUNC(00084150) { decomp::AnimList4_NewIterator(ctx); }
DECOMP_FUNC(00084190) { decomp::AnimList4Iterator_DeletingDtor(ctx); }
