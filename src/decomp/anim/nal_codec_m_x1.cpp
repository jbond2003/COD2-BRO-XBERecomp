// anim/nal_codec: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_EntropyFloat1_SkipCachedFrame_7D1F0 (0007D1F0): NAL_EntropyFloat1_SkipCachedFrame; as NAL_SKIP_CACHED(0007D1F0, 4, 4) was
void NAL_EntropyFloat1_SkipCachedFrame_7D1F0(X86Context& c) {
    Push(c, c.ebx);  // 0007D1F0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007D1F1 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 0007D1F5 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 0007D1F7 add eax, 0x03
    Push(c, c.esi);  // 0007D1FA push esi
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D1FB and eax, 0xFFFFFFFC
    Push(c, c.edi);  // 0007D1FE push edi
    c.edi = R32(c.esp + 0x10u);  // 0007D1FF mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 0007D203 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0007D205 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D208 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007D20B xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007D245;  // 0007D20F jle 0x0007D245
    Push(c, c.ebp);  // 0007D211 push ebp
loc_0007D212:
    c.ecx = R32(c.eax + 0x24u);  // 0007D212 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007D215 add ecx, esi
    c.eax = c.ecx;  // 0007D217 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D219 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D21A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D21D add eax, edx
    c.edx = R32(c.edi);  // 0007D21F mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007D221 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D224 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D227 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D22C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D22E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007D234 jz 0x0007D239
        W32(c.ebx, R32(c.ebx) + 0x4u);  // 0007D236 add dword ptr [ebx], 0x04
    }
    c.eax = R32(c.edi + 0x4u);  // 0007D239 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D23C mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007D23F inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007D212;  // 0007D242 jl 0x0007D212
    c.ebp = Pop(c);  // 0007D244 pop ebp
loc_0007D245:
    c.edi = Pop(c);  // 0007D245 pop edi
    c.esi = Pop(c);  // 0007D246 pop esi
    c.ebx = Pop(c);  // 0007D247 pop ebx
    return Ret(c, 0x8);  // 0007D248 ret 0x08
}

// NAL_Float3_DecodeBlock_7D880 (0007D880): NAL_Float3_DecodeBlock; as NAL_DECODE_BLOCK(0007D880, 4, 4, 0x0C) was
void NAL_Float3_DecodeBlock_7D880(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007D880 push ebx
    Push(c, c.ebp);  // 0007D881 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007D882 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 0007D886 push edi
    c.edi = R32(c.esp + 0x14u);  // 0007D887 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 0007D88B mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 0007D88D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D890 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 0007D893 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007D895 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D898 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D89B xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.ebx);  // 0007D89F mov [esp+0x14], ebx
    if (int32_t(ua) <= 0) goto loc_0007D92F;  // 0007D8A3 jle 0x0007D92F
    Push(c, c.esi);  // 0007D8A9 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007D8AA mov esi, [esp+0x1C]
    // 0007D8AE mov edi, edi (filler)
loc_0007D8B0:
    c.ecx = R32(c.eax + 0x24u);  // 0007D8B0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007D8B3 add ecx, ebx
    c.eax = c.ecx;  // 0007D8B5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D8B7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D8B8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D8BB add eax, edx
    c.edx = R32(c.ebp);  // 0007D8BD mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007D8C0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D8C3 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D8C6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D8CB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D8CD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_0007D91B;  // 0007D8D3 jz 0x0007D91B
    c.eax = R32(c.esi);  // 0007D8D5 mov eax, [esi]
    c.ecx = R32(c.esp + 0x20u);  // 0007D8D7 mov ecx, [esp+0x20]
    c.eax = c.eax + 0x3u;  // 0007D8DB add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D8DE and eax, 0xFFFFFFFC
    ua = c.ecx;
    W32(c.esi, c.eax);  // 0007D8E3 mov [esi], eax
    c.eax = R32(c.edi);  // 0007D8E5 mov eax, [edi]
    if (int32_t(ua) <= 0) goto loc_0007D918;  // 0007D8E7 jle 0x0007D918
    // 0007D8E9 lea esp, [esp] (filler)
loc_0007D8F0:
    c.edx = R32(c.esi);  // 0007D8F0 mov edx, [esi]
    c.ebp = R32(c.edx);  // 0007D8F2 mov ebp, [edx]
    c.ebx = c.eax;  // 0007D8F4 mov ebx, eax
    W32(c.ebx, c.ebp);  // 0007D8F6 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 0007D8F8 mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0007D8FB mov [ebx+0x04], ebp
    c.edx = R32(c.edx + 0x8u);  // 0007D8FE mov edx, [edx+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 0007D901 mov [ebx+0x08], edx
    c.ebp = R32(c.esi);  // 0007D904 mov ebp, [esi]
    c.ebx = R32(c.esp + 0x24u);  // 0007D906 mov ebx, [esp+0x24]
    c.ebp = c.ebp + 0xCu;  // 0007D90A add ebp, 0x0C
    c.eax = c.eax + c.ebx;  // 0007D90D add eax, ebx
    c.ecx = c.ecx - 1u;  // 0007D90F dec ecx
    ua = c.ecx;
    W32(c.esi, c.ebp);  // 0007D910 mov [esi], ebp
    if (ua != 0) goto loc_0007D8F0;  // 0007D912 jnz 0x0007D8F0
    c.ebx = R32(c.esp + 0x18u);  // 0007D914 mov ebx, [esp+0x18]
loc_0007D918:
    W32(c.edi, R32(c.edi) + 0xCu);  // 0007D918 add dword ptr [edi], 0x0C
loc_0007D91B:
    c.ebp = R32(c.esp + 0x14u);  // 0007D91B mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007D91F mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D922 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007D925 inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 0007D928 mov [esp+0x18], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007D8B0;  // 0007D92C jl 0x0007D8B0
    c.esi = Pop(c);  // 0007D92E pop esi
loc_0007D92F:
    c.edi = Pop(c);  // 0007D92F pop edi
    c.ebp = Pop(c);  // 0007D930 pop ebp
    c.ebx = Pop(c);  // 0007D931 pop ebx
    return Ret(c, 0x14);  // 0007D932 ret 0x14
}

// NAL_Float3_SkipBlock_7D940 (0007D940): NAL_Float3_SkipBlock; as NAL_SKIP_BLOCK(0007D940, 4, 4, 0x0C, 0x0C) was
void NAL_Float3_SkipBlock_7D940(X86Context& c) {
    Push(c, c.ebx);  // 0007D940 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0007D941 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0007D945 push esi
    c.esi = R32(c.esp + 0x10u);  // 0007D946 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 0007D94A mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0007D94C add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D94F and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0007D952 mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007D954 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D957 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007D95A push edi
    c.edi = 0u;  // 0007D95B xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007D9AD;  // 0007D95F jle 0x0007D9AD
    Push(c, c.ebp);  // 0007D961 push ebp
loc_0007D962:
    c.ecx = R32(c.eax + 0x24u);  // 0007D962 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007D965 add ecx, edi
    c.eax = c.ecx;  // 0007D967 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D969 cdq
    c.edx = c.edx & 0x1Fu;  // 0007D96A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D96D add eax, edx
    c.edx = R32(c.ebx);  // 0007D96F mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007D971 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D974 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D977 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D97C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D97E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007D984 jz 0x0007D9A1
        c.ecx = R32(c.esp + 0x1Cu);  // 0007D986 mov ecx, [esp+0x1C]
        c.edx = R32(c.ecx);  // 0007D98A mov edx, [ecx]
        c.eax = R32(c.esp + 0x20u);  // 0007D98C mov eax, [esp+0x20]
        c.edx = c.edx + 0x3u;  // 0007D990 add edx, 0x03
        c.eax = c.eax + c.eax * 2;  // 0007D993 lea eax, [eax+eax*2]
        c.edx = c.edx & 0xFFFFFFFCu;  // 0007D996 and edx, 0xFFFFFFFC
        c.edx = c.edx + c.eax * 4;  // 0007D999 lea edx, [edx+eax*4]
        W32(c.ecx, c.edx);  // 0007D99C mov [ecx], edx
        W32(c.esi, R32(c.esi) + 0xCu);  // 0007D99E add dword ptr [esi], 0x0C
    }
    c.eax = R32(c.ebx + 0x4u);  // 0007D9A1 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D9A4 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007D9A7 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007D962;  // 0007D9AA jl 0x0007D962
    c.ebp = Pop(c);  // 0007D9AC pop ebp
loc_0007D9AD:
    c.edi = Pop(c);  // 0007D9AD pop edi
    c.esi = Pop(c);  // 0007D9AE pop esi
    c.ebx = Pop(c);  // 0007D9AF pop ebx
    return Ret(c, 0x10);  // 0007D9B0 ret 0x10
}

// NAL_Float3_SkipCachedFrame_7DB00 (0007DB00): NAL_Float3_SkipCachedFrame; as NAL_SKIP_CACHED(0007DB00, 4, 0x0C) was
void NAL_Float3_SkipCachedFrame_7DB00(X86Context& c) {
    Push(c, c.ebx);  // 0007DB00 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007DB01 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 0007DB05 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 0007DB07 add eax, 0x03
    Push(c, c.esi);  // 0007DB0A push esi
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007DB0B and eax, 0xFFFFFFFC
    Push(c, c.edi);  // 0007DB0E push edi
    c.edi = R32(c.esp + 0x10u);  // 0007DB0F mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 0007DB13 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0007DB15 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DB18 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007DB1B xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007DB55;  // 0007DB1F jle 0x0007DB55
    Push(c, c.ebp);  // 0007DB21 push ebp
loc_0007DB22:
    c.ecx = R32(c.eax + 0x24u);  // 0007DB22 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007DB25 add ecx, esi
    c.eax = c.ecx;  // 0007DB27 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007DB29 cdq
    c.edx = c.edx & 0x1Fu;  // 0007DB2A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007DB2D add eax, edx
    c.edx = R32(c.edi);  // 0007DB2F mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007DB31 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007DB34 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007DB37 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007DB3C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007DB3E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007DB44 jz 0x0007DB49
        W32(c.ebx, R32(c.ebx) + 0xCu);  // 0007DB46 add dword ptr [ebx], 0x0C
    }
    c.eax = R32(c.edi + 0x4u);  // 0007DB49 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DB4C mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007DB4F inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007DB22;  // 0007DB52 jl 0x0007DB22
    c.ebp = Pop(c);  // 0007DB54 pop ebp
loc_0007DB55:
    c.edi = Pop(c);  // 0007DB55 pop edi
    c.esi = Pop(c);  // 0007DB56 pop esi
    c.ebx = Pop(c);  // 0007DB57 pop ebx
    return Ret(c, 0x8);  // 0007DB58 ret 0x08
}

// NAL_EntropyFloat3_DecodeBlock_7DD80 (0007DD80): NAL_EntropyFloat3_DecodeBlock; as NAL_ENTROPY_DECODE_BLOCK(0007DD80, 4, 0x0007DE50, 0x0C, 4, ctx.esp + 8) was
void NAL_EntropyFloat3_DecodeBlock_7DD80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007DD80 sub esp, 0x08
    Push(c, c.ebx);  // 0007DD83 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007DD84 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0007DD88 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0007DD8A add ecx, 0x03
    Push(c, c.ebp);  // 0007DD8D push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007DD8E mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007DD92 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007DD95 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007DD98 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007DD99 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007DD9C mov [ebx], ecx
    Push(c, c.edi);  // 0007DD9E push edi
    c.edi = R32(c.eax);  // 0007DD9F mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007DDA1 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007DDA4 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 0007DDA7 mov [eax], edi
    c.edx = R32(c.esi);  // 0007DDA9 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0007DDAB mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0007DDAF lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007DDB2 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007DDB4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007DDB6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007DDB9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007DDBC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007DDBE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007DDC2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DDC5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007DDC8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007DDCC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007DE46;  // 0007DDD0 jle 0x0007DE46
loc_0007DDD2:
    c.ecx = R32(c.eax + 0x24u);  // 0007DDD2 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007DDD5 add ecx, edx
    c.eax = c.ecx;  // 0007DDD7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007DDD9 cdq
    c.edx = c.edx & 0x1Fu;  // 0007DDDA and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007DDDD add eax, edx
    c.edx = R32(c.ebp);  // 0007DDDF mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007DDE2 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007DDE5 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007DDE8 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007DDED shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007DDEF sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007DDF5 jz 0x0007DE28
        c.eax = R32(c.esp + 0x10u);  // 0007DDF7 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007DDFB mov ecx, [eax]
        c.edx = R32(c.esi);  // 0007DDFD mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0007DDFF mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0007DE03 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0007DE04 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0007DE08 push edx
        c.edx = R32(c.esp + 0x30u);  // 0007DE09 mov edx, [esp+0x30]
        Push(c, c.edi);  // 0007DE0D push edi
        Push(c, c.eax);  // 0007DE0E push eax
        c.eax = R32(c.esp + 0x34u);  // 0007DE0F mov eax, [esp+0x34]
        Push(c, c.ecx);  // 0007DE13 push ecx
        c.ecx = R32(c.ebx);  // 0007DE14 mov ecx, [ebx]
        Push(c, c.edx);  // 0007DE16 push edx
        Push(c, c.eax);  // 0007DE17 push eax
        Push(c, c.ecx);  // 0007DE18 push ecx
        CallAt(c, 0x0007DE50, 0x0007DE1E);  // 0007DE19 call 0x0007DE50
        c.eax = R32(c.ebx);  // 0007DE1E mov eax, [ebx]
        c.esp = c.esp + 0x20u;  // 0007DE20 add esp, 0x20
        c.eax = c.eax + 0xCu;  // 0007DE23 add eax, 0x0C
        W32(c.ebx, c.eax);  // 0007DE26 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0007DE28 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007DE2A mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0007DE2E mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0007DE32 add eax, 0x04
    W32(c.esi, c.eax);  // 0007DE35 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007DE37 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007DE3A mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007DE3D inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007DE40 mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007DDD2;  // 0007DE44 jl 0x0007DDD2
loc_0007DE46:
    c.edi = Pop(c);  // 0007DE46 pop edi
    c.esi = Pop(c);  // 0007DE47 pop esi
    c.ebp = Pop(c);  // 0007DE48 pop ebp
    c.ebx = Pop(c);  // 0007DE49 pop ebx
    c.esp = c.esp + 0x8u;  // 0007DE4A add esp, 0x08
    return Ret(c, 0x14);  // 0007DE4D ret 0x14
}

// NAL_Packed8EntropyFloat3_DecodeBlock_7E480 (0007E480): NAL_Packed8EntropyFloat3_DecodeBlock; as NAL_ENTROPY_DECODE_BLOCK(0007E480, 1, 0x0007E550, 3, 0x0C, ctx.esp - 8) was
void NAL_Packed8EntropyFloat3_DecodeBlock_7E480(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007E480 sub esp, 0x08
    Push(c, c.ebx);  // 0007E483 push ebx
    Push(c, c.ebp);  // 0007E484 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007E485 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0xCu);  // 0007E489 mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 0007E48C push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007E48D mov esi, [ebp+0x08]
    Push(c, c.edi);  // 0007E490 push edi
    c.edi = R32(c.ebx);  // 0007E491 mov edi, [ebx]
    c.edi = c.edi + 0x3u;  // 0007E493 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007E496 and edi, 0xFFFFFFFC
    W32(c.ebx, c.edi);  // 0007E499 mov [ebx], edi
    c.eax = R32(c.esi);  // 0007E49B mov eax, [esi]
    c.ecx = c.edi + 0x4u;  // 0007E49D lea ecx, [edi+0x04]
    W32(c.ebx, c.ecx);  // 0007E4A0 mov [ebx], ecx
    c.edx = R32(c.esi);  // 0007E4A2 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007E4A4 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007E4A7 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007E4AA mov [esi], edx
    W32(c.esp + 0x14u, c.eax);  // 0007E4AC mov [esp+0x14], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007E4B0 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007E4B3 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007E4B6 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007E4BA mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_0007E537;  // 0007E4BE jle 0x0007E537
loc_0007E4C0:
    c.ecx = R32(c.eax + 0x24u);  // 0007E4C0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007E4C3 add ecx, edx
    c.eax = c.ecx;  // 0007E4C5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007E4C7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007E4C8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007E4CB add eax, edx
    c.edx = R32(c.ebp);  // 0007E4CD mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007E4D0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007E4D3 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007E4D6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007E4DB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007E4DD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007E4E3 jz 0x0007E519
        c.eax = R32(c.ebx);  // 0007E4E5 mov eax, [ebx]
        c.ecx = R32(c.esi);  // 0007E4E7 mov ecx, [esi]
        c.edx = R32(c.esp + 0x14u);  // 0007E4E9 mov edx, [esp+0x14]
        c.ebp = R32(c.esp + 0x20u);  // 0007E4ED mov ebp, [esp+0x20]
        Push(c, c.eax);  // 0007E4F1 push eax
        c.eax = R32(c.esp + 0x30u);  // 0007E4F2 mov eax, [esp+0x30]
        Push(c, c.ecx);  // 0007E4F6 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0007E4F7 mov ecx, [esp+0x30]
        Push(c, c.edi);  // 0007E4FB push edi
        Push(c, c.edx);  // 0007E4FC push edx
        c.edx = R32(c.esp + 0x34u);  // 0007E4FD mov edx, [esp+0x34]
        Push(c, c.eax);  // 0007E501 push eax
        c.eax = R32(c.ebp);  // 0007E502 mov eax, [ebp]
        Push(c, c.ecx);  // 0007E505 push ecx
        Push(c, c.edx);  // 0007E506 push edx
        Push(c, c.eax);  // 0007E507 push eax
        CallAt(c, 0x0007E550, 0x0007E50D);  // 0007E508 call 0x0007E550
        c.eax = R32(c.ebp);  // 0007E50D mov eax, [ebp]
        c.esp = c.esp + 0x20u;  // 0007E510 add esp, 0x20
        c.eax = c.eax + 0x3u;  // 0007E513 add eax, 0x03
        W32(c.ebp, c.eax);  // 0007E516 mov [ebp], eax
    }
    c.eax = R32(c.esi);  // 0007E519 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007E51B mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 0007E51F mov edx, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 0007E523 add eax, 0x0C
    W32(c.esi, c.eax);  // 0007E526 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007E528 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007E52B mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007E52E inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007E531 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007E4C0;  // 0007E535 jl 0x0007E4C0
loc_0007E537:
    c.edi = Pop(c);  // 0007E537 pop edi
    c.esi = Pop(c);  // 0007E538 pop esi
    c.ebp = Pop(c);  // 0007E539 pop ebp
    c.ebx = Pop(c);  // 0007E53A pop ebx
    c.esp = c.esp + 0x8u;  // 0007E53B add esp, 0x08
    return Ret(c, 0x14);  // 0007E53E ret 0x14
}

// NAL_Packed16EntropyFloat3_DecodeBlock_7EED0 (0007EED0): NAL_Packed16EntropyFloat3_DecodeBlock; as NAL_ENTROPY_DECODE_BLOCK(0007EED0, 2, 0x0007EFA0, 6, 0x0C, ctx.esp + 8) was
void NAL_Packed16EntropyFloat3_DecodeBlock_7EED0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007EED0 sub esp, 0x08
    Push(c, c.ebx);  // 0007EED3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007EED4 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0007EED8 mov ecx, [ebx]
    c.ecx = c.ecx + 1u;  // 0007EEDA inc ecx
    Push(c, c.ebp);  // 0007EEDB push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007EEDC mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007EEE0 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 0007EEE3 and ecx, 0xFFFFFFFE
    Push(c, c.esi);  // 0007EEE6 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007EEE7 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007EEEA mov [ebx], ecx
    Push(c, c.edi);  // 0007EEEC push edi
    c.edi = R32(c.eax);  // 0007EEED mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007EEEF add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007EEF2 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 0007EEF5 mov [eax], edi
    c.edx = R32(c.esi);  // 0007EEF7 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0007EEF9 mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0007EEFD lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007EF00 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007EF02 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007EF04 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007EF07 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007EF0A mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007EF0C mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007EF10 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007EF13 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007EF16 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007EF1A mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007EF94;  // 0007EF1E jle 0x0007EF94
loc_0007EF20:
    c.ecx = R32(c.eax + 0x24u);  // 0007EF20 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007EF23 add ecx, edx
    c.eax = c.ecx;  // 0007EF25 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007EF27 cdq
    c.edx = c.edx & 0x1Fu;  // 0007EF28 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007EF2B add eax, edx
    c.edx = R32(c.ebp);  // 0007EF2D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007EF30 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007EF33 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007EF36 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007EF3B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007EF3D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007EF43 jz 0x0007EF76
        c.eax = R32(c.esp + 0x10u);  // 0007EF45 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007EF49 mov ecx, [eax]
        c.edx = R32(c.esi);  // 0007EF4B mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0007EF4D mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0007EF51 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0007EF52 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0007EF56 push edx
        c.edx = R32(c.esp + 0x30u);  // 0007EF57 mov edx, [esp+0x30]
        Push(c, c.edi);  // 0007EF5B push edi
        Push(c, c.eax);  // 0007EF5C push eax
        c.eax = R32(c.esp + 0x34u);  // 0007EF5D mov eax, [esp+0x34]
        Push(c, c.ecx);  // 0007EF61 push ecx
        c.ecx = R32(c.ebx);  // 0007EF62 mov ecx, [ebx]
        Push(c, c.edx);  // 0007EF64 push edx
        Push(c, c.eax);  // 0007EF65 push eax
        Push(c, c.ecx);  // 0007EF66 push ecx
        CallAt(c, 0x0007EFA0, 0x0007EF6C);  // 0007EF67 call 0x0007EFA0
        c.eax = R32(c.ebx);  // 0007EF6C mov eax, [ebx]
        c.esp = c.esp + 0x20u;  // 0007EF6E add esp, 0x20
        c.eax = c.eax + 0x6u;  // 0007EF71 add eax, 0x06
        W32(c.ebx, c.eax);  // 0007EF74 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0007EF76 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007EF78 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0007EF7C mov edx, [esp+0x20]
    c.eax = c.eax + 0xCu;  // 0007EF80 add eax, 0x0C
    W32(c.esi, c.eax);  // 0007EF83 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007EF85 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007EF88 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007EF8B inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007EF8E mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007EF20;  // 0007EF92 jl 0x0007EF20
loc_0007EF94:
    c.edi = Pop(c);  // 0007EF94 pop edi
    c.esi = Pop(c);  // 0007EF95 pop esi
    c.ebp = Pop(c);  // 0007EF96 pop ebp
    c.ebx = Pop(c);  // 0007EF97 pop ebx
    c.esp = c.esp + 0x8u;  // 0007EF98 add esp, 0x08
    return Ret(c, 0x14);  // 0007EF9B ret 0x14
}

// NAL_Packed16_7F4C0 (0007F4C0): NAL_Packed16 Float3 SkipCachedFrame; as NAL_SKIP_CACHED(0007F4C0, 2, 6) was
void NAL_Packed16_7F4C0(X86Context& c) {
    Push(c, c.ebx);  // 0007F4C0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007F4C1 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 0007F4C5 mov eax, [ebx]
    c.eax = c.eax + 1u;  // 0007F4C7 inc eax
    Push(c, c.esi);  // 0007F4C8 push esi
    c.eax = c.eax & 0xFFFFFFFEu;  // 0007F4C9 and eax, 0xFFFFFFFE
    Push(c, c.edi);  // 0007F4CC push edi
    c.edi = R32(c.esp + 0x10u);  // 0007F4CD mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 0007F4D1 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0007F4D3 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F4D6 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007F4D9 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007F513;  // 0007F4DD jle 0x0007F513
    Push(c, c.ebp);  // 0007F4DF push ebp
loc_0007F4E0:
    c.ecx = R32(c.eax + 0x24u);  // 0007F4E0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007F4E3 add ecx, esi
    c.eax = c.ecx;  // 0007F4E5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F4E7 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F4E8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F4EB add eax, edx
    c.edx = R32(c.edi);  // 0007F4ED mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007F4EF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F4F2 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F4F5 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F4FA shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F4FC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007F502 jz 0x0007F507
        W32(c.ebx, R32(c.ebx) + 0x6u);  // 0007F504 add dword ptr [ebx], 0x06
    }
    c.eax = R32(c.edi + 0x4u);  // 0007F507 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F50A mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007F50D inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007F4E0;  // 0007F510 jl 0x0007F4E0
    c.ebp = Pop(c);  // 0007F512 pop ebp
loc_0007F513:
    c.edi = Pop(c);  // 0007F513 pop edi
    c.esi = Pop(c);  // 0007F514 pop esi
    c.ebx = Pop(c);  // 0007F515 pop ebx
    return Ret(c, 0x8);  // 0007F516 ret 0x08
}

// NAL_Float4_SkipBlock_7F760 (0007F760): NAL_Float4_SkipBlock; as NAL_SKIP_BLOCK(0007F760, 4, 4, 0x10, 0x10) was
void NAL_Float4_SkipBlock_7F760(X86Context& c) {
    Push(c, c.ebx);  // 0007F760 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0007F761 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0007F765 push esi
    c.esi = R32(c.esp + 0x10u);  // 0007F766 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 0007F76A mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0007F76C add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F76F and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0007F772 mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0007F774 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F777 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0007F77A push edi
    c.edi = 0u;  // 0007F77B xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0007F7CC;  // 0007F77F jle 0x0007F7CC
    Push(c, c.ebp);  // 0007F781 push ebp
loc_0007F782:
    c.ecx = R32(c.eax + 0x24u);  // 0007F782 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 0007F785 add ecx, edi
    c.eax = c.ecx;  // 0007F787 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F789 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F78A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F78D add eax, edx
    c.edx = R32(c.ebx);  // 0007F78F mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 0007F791 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F794 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F797 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F79C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F79E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007F7A4 jz 0x0007F7C0
        c.eax = R32(c.esp + 0x1Cu);  // 0007F7A6 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 0007F7AA mov ecx, [eax]
        c.edx = R32(c.esp + 0x20u);  // 0007F7AC mov edx, [esp+0x20]
        c.ecx = c.ecx + 0x3u;  // 0007F7B0 add ecx, 0x03
        c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007F7B3 and ecx, 0xFFFFFFFC
        c.edx = c.edx << 4u;  // 0007F7B6 shl edx, 0x04
        c.ecx = c.ecx + c.edx;  // 0007F7B9 add ecx, edx
        W32(c.eax, c.ecx);  // 0007F7BB mov [eax], ecx
        W32(c.esi, R32(c.esi) + 0x10u);  // 0007F7BD add dword ptr [esi], 0x10
    }
    c.eax = R32(c.ebx + 0x4u);  // 0007F7C0 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F7C3 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0007F7C6 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0007F782;  // 0007F7C9 jl 0x0007F782
    c.ebp = Pop(c);  // 0007F7CB pop ebp
loc_0007F7CC:
    c.edi = Pop(c);  // 0007F7CC pop edi
    c.esi = Pop(c);  // 0007F7CD pop esi
    c.ebx = Pop(c);  // 0007F7CE pop ebx
    return Ret(c, 0x10);  // 0007F7CF ret 0x10
}

// NAL_Float4_SkipCachedFrame_7F940 (0007F940): NAL_Float4_SkipCachedFrame; as NAL_SKIP_CACHED(0007F940, 4, 0x10) was
void NAL_Float4_SkipCachedFrame_7F940(X86Context& c) {
    Push(c, c.ebx);  // 0007F940 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0007F941 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 0007F945 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 0007F947 add eax, 0x03
    Push(c, c.esi);  // 0007F94A push esi
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007F94B and eax, 0xFFFFFFFC
    Push(c, c.edi);  // 0007F94E push edi
    c.edi = R32(c.esp + 0x10u);  // 0007F94F mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 0007F953 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0007F955 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F958 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0007F95B xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0007F995;  // 0007F95F jle 0x0007F995
    Push(c, c.ebp);  // 0007F961 push ebp
loc_0007F962:
    c.ecx = R32(c.eax + 0x24u);  // 0007F962 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0007F965 add ecx, esi
    c.eax = c.ecx;  // 0007F967 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007F969 cdq
    c.edx = c.edx & 0x1Fu;  // 0007F96A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007F96D add eax, edx
    c.edx = R32(c.edi);  // 0007F96F mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0007F971 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007F974 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007F977 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007F97C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007F97E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007F984 jz 0x0007F989
        W32(c.ebx, R32(c.ebx) + 0x10u);  // 0007F986 add dword ptr [ebx], 0x10
    }
    c.eax = R32(c.edi + 0x4u);  // 0007F989 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007F98C mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0007F98F inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0007F962;  // 0007F992 jl 0x0007F962
    c.ebp = Pop(c);  // 0007F994 pop ebp
loc_0007F995:
    c.edi = Pop(c);  // 0007F995 pop edi
    c.esi = Pop(c);  // 0007F996 pop esi
    c.ebx = Pop(c);  // 0007F997 pop ebx
    return Ret(c, 0x8);  // 0007F998 ret 0x08
}

// NAL_EntropyFloat4_DecodeBlock_7FBE0 (0007FBE0): NAL_EntropyFloat4_DecodeBlock; as NAL_ENTROPY_DECODE_BLOCK(0007FBE0, 4, 0x0007FCB0, 0x10, 4, ctx.esp + 8) was
void NAL_EntropyFloat4_DecodeBlock_7FBE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0007FBE0 sub esp, 0x08
    Push(c, c.ebx);  // 0007FBE3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0007FBE4 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0007FBE8 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 0007FBEA add ecx, 0x03
    Push(c, c.ebp);  // 0007FBED push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0007FBEE mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 0007FBF2 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007FBF5 and ecx, 0xFFFFFFFC
    Push(c, c.esi);  // 0007FBF8 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007FBF9 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 0007FBFC mov [ebx], ecx
    Push(c, c.edi);  // 0007FBFE push edi
    c.edi = R32(c.eax);  // 0007FBFF mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 0007FC01 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 0007FC04 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 0007FC07 mov [eax], edi
    c.edx = R32(c.esi);  // 0007FC09 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 0007FC0B mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 0007FC0F lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 0007FC12 mov [eax], ecx
    c.edx = R32(c.esi);  // 0007FC14 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 0007FC16 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0007FC19 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 0007FC1C mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 0007FC1E mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007FC22 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FC25 mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007FC28 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007FC2C mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_0007FCA6;  // 0007FC30 jle 0x0007FCA6
loc_0007FC32:
    c.ecx = R32(c.eax + 0x24u);  // 0007FC32 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007FC35 add ecx, edx
    c.eax = c.ecx;  // 0007FC37 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007FC39 cdq
    c.edx = c.edx & 0x1Fu;  // 0007FC3A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007FC3D add eax, edx
    c.edx = R32(c.ebp);  // 0007FC3F mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007FC42 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007FC45 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007FC48 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007FC4D shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007FC4F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007FC55 jz 0x0007FC88
        c.eax = R32(c.esp + 0x10u);  // 0007FC57 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0007FC5B mov ecx, [eax]
        c.edx = R32(c.esi);  // 0007FC5D mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0007FC5F mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0007FC63 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0007FC64 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0007FC68 push edx
        c.edx = R32(c.esp + 0x30u);  // 0007FC69 mov edx, [esp+0x30]
        Push(c, c.edi);  // 0007FC6D push edi
        Push(c, c.eax);  // 0007FC6E push eax
        c.eax = R32(c.esp + 0x34u);  // 0007FC6F mov eax, [esp+0x34]
        Push(c, c.ecx);  // 0007FC73 push ecx
        c.ecx = R32(c.ebx);  // 0007FC74 mov ecx, [ebx]
        Push(c, c.edx);  // 0007FC76 push edx
        Push(c, c.eax);  // 0007FC77 push eax
        Push(c, c.ecx);  // 0007FC78 push ecx
        CallAt(c, 0x0007FCB0, 0x0007FC7E);  // 0007FC79 call 0x0007FCB0
        c.eax = R32(c.ebx);  // 0007FC7E mov eax, [ebx]
        c.esp = c.esp + 0x20u;  // 0007FC80 add esp, 0x20
        c.eax = c.eax + 0x10u;  // 0007FC83 add eax, 0x10
        W32(c.ebx, c.eax);  // 0007FC86 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 0007FC88 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0007FC8A mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0007FC8E mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0007FC92 add eax, 0x04
    W32(c.esi, c.eax);  // 0007FC95 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007FC97 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007FC9A mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007FC9D inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0007FCA0 mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007FC32;  // 0007FCA4 jl 0x0007FC32
loc_0007FCA6:
    c.edi = Pop(c);  // 0007FCA6 pop edi
    c.esi = Pop(c);  // 0007FCA7 pop esi
    c.ebp = Pop(c);  // 0007FCA8 pop ebp
    c.ebx = Pop(c);  // 0007FCA9 pop ebx
    c.esp = c.esp + 0x8u;  // 0007FCAA add esp, 0x08
    return Ret(c, 0x14);  // 0007FCAD ret 0x14
}

// NAL_Packed16EntropyFloat4_DecodeBlock_811C0 (000811C0): NAL_Packed16EntropyFloat4_DecodeBlock; as NAL_ENTROPY_DECODE_BLOCK(000811C0, 2, 0x00081290, 8, 0x0C, ctx.esp + 8) was
void NAL_Packed16EntropyFloat4_DecodeBlock_811C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000811C0 sub esp, 0x08
    Push(c, c.ebx);  // 000811C3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 000811C4 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 000811C8 mov ecx, [ebx]
    c.ecx = c.ecx + 1u;  // 000811CA inc ecx
    Push(c, c.ebp);  // 000811CB push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000811CC mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 000811D0 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 000811D3 and ecx, 0xFFFFFFFE
    Push(c, c.esi);  // 000811D6 push esi
    c.esi = R32(c.ebp + 0x8u);  // 000811D7 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 000811DA mov [ebx], ecx
    Push(c, c.edi);  // 000811DC push edi
    c.edi = R32(c.eax);  // 000811DD mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 000811DF add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000811E2 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 000811E5 mov [eax], edi
    c.edx = R32(c.esi);  // 000811E7 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 000811E9 mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 000811ED lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 000811F0 mov [eax], ecx
    c.edx = R32(c.esi);  // 000811F2 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 000811F4 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000811F7 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 000811FA mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 000811FC mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 00081200 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081203 mov ecx, [eax+0x28]
    c.edx = 0u;  // 00081206 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0008120A mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_00081284;  // 0008120E jle 0x00081284
loc_00081210:
    c.ecx = R32(c.eax + 0x24u);  // 00081210 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00081213 add ecx, edx
    c.eax = c.ecx;  // 00081215 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081217 cdq
    c.edx = c.edx & 0x1Fu;  // 00081218 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008121B add eax, edx
    c.edx = R32(c.ebp);  // 0008121D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00081220 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081223 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081226 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008122B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008122D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00081233 jz 0x00081266
        c.eax = R32(c.esp + 0x10u);  // 00081235 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 00081239 mov ecx, [eax]
        c.edx = R32(c.esi);  // 0008123B mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0008123D mov eax, [esp+0x14]
        Push(c, c.ecx);  // 00081241 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00081242 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 00081246 push edx
        c.edx = R32(c.esp + 0x30u);  // 00081247 mov edx, [esp+0x30]
        Push(c, c.edi);  // 0008124B push edi
        Push(c, c.eax);  // 0008124C push eax
        c.eax = R32(c.esp + 0x34u);  // 0008124D mov eax, [esp+0x34]
        Push(c, c.ecx);  // 00081251 push ecx
        c.ecx = R32(c.ebx);  // 00081252 mov ecx, [ebx]
        Push(c, c.edx);  // 00081254 push edx
        Push(c, c.eax);  // 00081255 push eax
        Push(c, c.ecx);  // 00081256 push ecx
        CallAt(c, 0x00081290, 0x0008125C);  // 00081257 call 0x00081290
        c.eax = R32(c.ebx);  // 0008125C mov eax, [ebx]
        c.esp = c.esp + 0x20u;  // 0008125E add esp, 0x20
        c.eax = c.eax + 0x8u;  // 00081261 add eax, 0x08
        W32(c.ebx, c.eax);  // 00081264 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 00081266 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 00081268 mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0008126C mov edx, [esp+0x20]
    c.eax = c.eax + 0xCu;  // 00081270 add eax, 0x0C
    W32(c.esi, c.eax);  // 00081273 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00081275 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081278 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008127B inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0008127E mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00081210;  // 00081282 jl 0x00081210
loc_00081284:
    c.edi = Pop(c);  // 00081284 pop edi
    c.esi = Pop(c);  // 00081285 pop esi
    c.ebp = Pop(c);  // 00081286 pop ebp
    c.ebx = Pop(c);  // 00081287 pop ebx
    c.esp = c.esp + 0x8u;  // 00081288 add esp, 0x08
    return Ret(c, 0x14);  // 0008128B ret 0x14
}

// NAL_Packed16Quat_SkipCachedFrame_81930 (00081930): NAL_Packed16Quat_SkipCachedFrame; as NAL_SKIP_CACHED(00081930, 2, 8) was
void NAL_Packed16Quat_SkipCachedFrame_81930(X86Context& c) {
    Push(c, c.ebx);  // 00081930 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00081931 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 00081935 mov eax, [ebx]
    c.eax = c.eax + 1u;  // 00081937 inc eax
    Push(c, c.esi);  // 00081938 push esi
    c.eax = c.eax & 0xFFFFFFFEu;  // 00081939 and eax, 0xFFFFFFFE
    Push(c, c.edi);  // 0008193C push edi
    c.edi = R32(c.esp + 0x10u);  // 0008193D mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 00081941 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00081943 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081946 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00081949 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00081983;  // 0008194D jle 0x00081983
    Push(c, c.ebp);  // 0008194F push ebp
loc_00081950:
    c.ecx = R32(c.eax + 0x24u);  // 00081950 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00081953 add ecx, esi
    c.eax = c.ecx;  // 00081955 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081957 cdq
    c.edx = c.edx & 0x1Fu;  // 00081958 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008195B add eax, edx
    c.edx = R32(c.edi);  // 0008195D mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0008195F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081962 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081965 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008196A shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008196C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00081972 jz 0x00081977
        W32(c.ebx, R32(c.ebx) + 0x8u);  // 00081974 add dword ptr [ebx], 0x08
    }
    c.eax = R32(c.edi + 0x4u);  // 00081977 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008197A mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0008197D inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00081950;  // 00081980 jl 0x00081950
    c.ebp = Pop(c);  // 00081982 pop ebp
loc_00081983:
    c.edi = Pop(c);  // 00081983 pop edi
    c.esi = Pop(c);  // 00081984 pop esi
    c.ebx = Pop(c);  // 00081985 pop ebx
    return Ret(c, 0x8);  // 00081986 ret 0x08
}

// NAL_Quat_DecodeBlock_81A50 (00081A50): NAL_Quat_DecodeBlock; as NAL_DECODE_BLOCK(00081A50, 0x10, 4, 0x10) was
void NAL_Quat_DecodeBlock_81A50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00081A50 push ebx
    Push(c, c.ebp);  // 00081A51 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00081A52 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 00081A56 push edi
    c.edi = R32(c.esp + 0x14u);  // 00081A57 mov edi, [esp+0x14]
    c.eax = R32(c.edi);  // 00081A5B mov eax, [edi]
    c.eax = c.eax + 0xFu;  // 00081A5D add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00081A60 and eax, 0xFFFFFFF0
    W32(c.edi, c.eax);  // 00081A63 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00081A65 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081A68 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 00081A6B xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.ebx);  // 00081A6F mov [esp+0x14], ebx
    if (int32_t(ua) <= 0) goto loc_00081B09;  // 00081A73 jle 0x00081B09
    Push(c, c.esi);  // 00081A79 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00081A7A mov esi, [esp+0x1C]
    // 00081A7E mov edi, edi (filler)
loc_00081A80:
    c.ecx = R32(c.eax + 0x24u);  // 00081A80 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 00081A83 add ecx, ebx
    c.eax = c.ecx;  // 00081A85 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081A87 cdq
    c.edx = c.edx & 0x1Fu;  // 00081A88 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081A8B add eax, edx
    c.edx = R32(c.ebp);  // 00081A8D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00081A90 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081A93 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081A96 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00081A9B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081A9D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_00081AF1;  // 00081AA3 jz 0x00081AF1
    c.eax = R32(c.esi);  // 00081AA5 mov eax, [esi]
    c.ecx = R32(c.esp + 0x20u);  // 00081AA7 mov ecx, [esp+0x20]
    c.eax = c.eax + 0x3u;  // 00081AAB add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00081AAE and eax, 0xFFFFFFFC
    ua = c.ecx;
    W32(c.esi, c.eax);  // 00081AB3 mov [esi], eax
    c.eax = R32(c.edi);  // 00081AB5 mov eax, [edi]
    if (int32_t(ua) <= 0) goto loc_00081AEE;  // 00081AB7 jle 0x00081AEE
    // 00081AB9 lea esp, [esp] (filler)
loc_00081AC0:
    c.edx = R32(c.esi);  // 00081AC0 mov edx, [esi]
    c.ebp = R32(c.edx);  // 00081AC2 mov ebp, [edx]
    c.ebx = c.eax;  // 00081AC4 mov ebx, eax
    W32(c.ebx, c.ebp);  // 00081AC6 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 00081AC8 mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 00081ACB mov [ebx+0x04], ebp
    c.ebp = R32(c.edx + 0x8u);  // 00081ACE mov ebp, [edx+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 00081AD1 mov [ebx+0x08], ebp
    c.edx = R32(c.edx + 0xCu);  // 00081AD4 mov edx, [edx+0x0C]
    W32(c.ebx + 0xCu, c.edx);  // 00081AD7 mov [ebx+0x0C], edx
    c.ebp = R32(c.esi);  // 00081ADA mov ebp, [esi]
    c.ebx = R32(c.esp + 0x24u);  // 00081ADC mov ebx, [esp+0x24]
    c.ebp = c.ebp + 0x10u;  // 00081AE0 add ebp, 0x10
    c.eax = c.eax + c.ebx;  // 00081AE3 add eax, ebx
    c.ecx = c.ecx - 1u;  // 00081AE5 dec ecx
    ua = c.ecx;
    W32(c.esi, c.ebp);  // 00081AE6 mov [esi], ebp
    if (ua != 0) goto loc_00081AC0;  // 00081AE8 jnz 0x00081AC0
    c.ebx = R32(c.esp + 0x18u);  // 00081AEA mov ebx, [esp+0x18]
loc_00081AEE:
    W32(c.edi, R32(c.edi) + 0x10u);  // 00081AEE add dword ptr [edi], 0x10
loc_00081AF1:
    c.ebp = R32(c.esp + 0x14u);  // 00081AF1 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00081AF5 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081AF8 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00081AFB inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x18u, c.ebx);  // 00081AFE mov [esp+0x18], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_00081A80;  // 00081B02 jl 0x00081A80
    c.esi = Pop(c);  // 00081B08 pop esi
loc_00081B09:
    c.edi = Pop(c);  // 00081B09 pop edi
    c.ebp = Pop(c);  // 00081B0A pop ebp
    c.ebx = Pop(c);  // 00081B0B pop ebx
    return Ret(c, 0x14);  // 00081B0C ret 0x14
}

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
loc_00081B81:
    c.edi = Pop(c);  // 00081B81 pop edi
    c.esi = Pop(c);  // 00081B82 pop esi
    c.ebp = Pop(c);  // 00081B83 pop ebp
    return Ret(c, 0x10);  // 00081B84 ret 0x10
}

// NAL_Packed16_SkipCachedFrame_81F50 (00081F50): NAL_Packed16_SkipCachedFrame; as NAL_SKIP_CACHED(00081F50, 0x10, 0x10) was
void NAL_Packed16_SkipCachedFrame_81F50(X86Context& c) {
    Push(c, c.ebx);  // 00081F50 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00081F51 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 00081F55 mov eax, [ebx]
    c.eax = c.eax + 0xFu;  // 00081F57 add eax, 0x0F
    Push(c, c.esi);  // 00081F5A push esi
    c.eax = c.eax & 0xFFFFFFF0u;  // 00081F5B and eax, 0xFFFFFFF0
    Push(c, c.edi);  // 00081F5E push edi
    c.edi = R32(c.esp + 0x10u);  // 00081F5F mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 00081F63 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00081F65 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081F68 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00081F6B xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00081FA5;  // 00081F6F jle 0x00081FA5
    Push(c, c.ebp);  // 00081F71 push ebp
loc_00081F72:
    c.ecx = R32(c.eax + 0x24u);  // 00081F72 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00081F75 add ecx, esi
    c.eax = c.ecx;  // 00081F77 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081F79 cdq
    c.edx = c.edx & 0x1Fu;  // 00081F7A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081F7D add eax, edx
    c.edx = R32(c.edi);  // 00081F7F mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00081F81 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081F84 and ecx, 0x1F
    c.ebp = 0x1u;  // 00081F87 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00081F8C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081F8E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00081F94 jz 0x00081F99
        W32(c.ebx, R32(c.ebx) + 0x10u);  // 00081F96 add dword ptr [ebx], 0x10
    }
    c.eax = R32(c.edi + 0x4u);  // 00081F99 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081F9C mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00081F9F inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00081F72;  // 00081FA2 jl 0x00081F72
    c.ebp = Pop(c);  // 00081FA4 pop ebp
loc_00081FA5:
    c.edi = Pop(c);  // 00081FA5 pop edi
    c.esi = Pop(c);  // 00081FA6 pop esi
    c.ebx = Pop(c);  // 00081FA7 pop ebx
    return Ret(c, 0x8);  // 00081FA8 ret 0x08
}

// NAL_Packed8Quat_SkipCachedFrame_82080 (00082080): NAL_Packed8Quat_SkipCachedFrame; as NAL_SKIP_CACHED(00082080, 1, 3) was
void NAL_Packed8Quat_SkipCachedFrame_82080(X86Context& c) {
    Push(c, c.esi);  // 00082080 push esi
    Push(c, c.edi);  // 00082081 push edi
    c.edi = R32(c.esp + 0xCu);  // 00082082 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x4u);  // 00082086 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082089 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0008208C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000820CC;  // 00082090 jle 0x000820CC
    Push(c, c.ebx);  // 00082092 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00082093 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00082097 push ebp
loc_00082098:
    c.ecx = R32(c.eax + 0x24u);  // 00082098 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 0008209B add ecx, esi
    c.eax = c.ecx;  // 0008209D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008209F cdq
    c.edx = c.edx & 0x1Fu;  // 000820A0 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000820A3 add eax, edx
    c.edx = R32(c.edi);  // 000820A5 mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 000820A7 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000820AA and ecx, 0x1F
    c.ebp = 0x1u;  // 000820AD mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000820B2 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000820B4 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000820BA jz 0x000820BF
        W32(c.ebx, R32(c.ebx) + 0x3u);  // 000820BC add dword ptr [ebx], 0x03
    }
    c.eax = R32(c.edi + 0x4u);  // 000820BF mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000820C2 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 000820C5 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00082098;  // 000820C8 jl 0x00082098
    c.ebp = Pop(c);  // 000820CA pop ebp
    c.ebx = Pop(c);  // 000820CB pop ebx
loc_000820CC:
    c.edi = Pop(c);  // 000820CC pop edi
    c.esi = Pop(c);  // 000820CD pop esi
    return Ret(c, 0x8);  // 000820CE ret 0x08
}

// NAL_PositionOrientation_DecodeBlock_82450 (00082450): NAL_PositionOrientation_DecodeBlock; as NAL_DECODE_BLOCK(00082450, 0x10, 0x10, 0x20) was
void NAL_PositionOrientation_DecodeBlock_82450(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00082450 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00082451 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp);  // 00082455 mov eax, [ebp]
    c.eax = c.eax + 0xFu;  // 00082458 add eax, 0x0F
    Push(c, c.esi);  // 0008245B push esi
    c.eax = c.eax & 0xFFFFFFF0u;  // 0008245C and eax, 0xFFFFFFF0
    Push(c, c.edi);  // 0008245F push edi
    c.edi = R32(c.esp + 0x10u);  // 00082460 mov edi, [esp+0x10]
    W32(c.ebp, c.eax);  // 00082464 mov [ebp], eax
    c.eax = R32(c.edi + 0x4u);  // 00082467 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008246A mov ecx, [eax+0x28]
    c.esi = 0u;  // 0008246D xor esi, esi
    ua = c.ecx;
    W32(c.esp + 0x14u, c.esi);  // 00082471 mov [esp+0x14], esi
    if (int32_t(ua) <= 0) goto loc_000824F7;  // 00082475 jle 0x000824F7
    Push(c, c.ebx);  // 0008247B push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0008247C mov ebx, [esp+0x1C]
loc_00082480:
    c.ecx = R32(c.eax + 0x24u);  // 00082480 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00082483 add ecx, esi
    c.eax = c.ecx;  // 00082485 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082487 cdq
    c.edx = c.edx & 0x1Fu;  // 00082488 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008248B add eax, edx
    c.edx = R32(c.edi);  // 0008248D mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 0008248F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082492 and ecx, 0x1F
    c.edi = 0x1u;  // 00082495 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0008249A shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008249C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_000824E3;  // 000824A2 jz 0x000824E3
    c.eax = R32(c.ebx);  // 000824A4 mov eax, [ebx]
    c.edx = R32(c.esp + 0x20u);  // 000824A6 mov edx, [esp+0x20]
    c.eax = c.eax + 0xFu;  // 000824AA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000824AD and eax, 0xFFFFFFF0
    ua = c.edx;
    W32(c.ebx, c.eax);  // 000824B2 mov [ebx], eax
    c.eax = R32(c.ebp);  // 000824B4 mov eax, [ebp]
    if (int32_t(ua) <= 0) goto loc_000824DF;  // 000824B7 jle 0x000824DF
    // 000824B9 lea esp, [esp] (filler)
loc_000824C0:
    c.esi = R32(c.ebx);  // 000824C0 mov esi, [ebx]
    c.edi = c.eax;  // 000824C2 mov edi, eax
    c.ecx = 0x8u;  // 000824C4 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 000824C9 rep movsd
    c.edi = R32(c.ebx);  // 000824CB mov edi, [ebx]
    c.esi = R32(c.esp + 0x24u);  // 000824CD mov esi, [esp+0x24]
    c.edi = c.edi + 0x20u;  // 000824D1 add edi, 0x20
    c.eax = c.eax + c.esi;  // 000824D4 add eax, esi
    c.edx = c.edx - 1u;  // 000824D6 dec edx
    ua = c.edx;
    W32(c.ebx, c.edi);  // 000824D7 mov [ebx], edi
    if (ua != 0) goto loc_000824C0;  // 000824D9 jnz 0x000824C0
    c.esi = R32(c.esp + 0x18u);  // 000824DB mov esi, [esp+0x18]
loc_000824DF:
    W32(c.ebp, R32(c.ebp) + 0x20u);  // 000824DF add dword ptr [ebp], 0x20
loc_000824E3:
    c.edi = R32(c.esp + 0x14u);  // 000824E3 mov edi, [esp+0x14]
    c.eax = R32(c.edi + 0x4u);  // 000824E7 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000824EA mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 000824ED inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x18u, c.esi);  // 000824F0 mov [esp+0x18], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00082480;  // 000824F4 jl 0x00082480
    c.ebx = Pop(c);  // 000824F6 pop ebx
loc_000824F7:
    c.edi = Pop(c);  // 000824F7 pop edi
    c.esi = Pop(c);  // 000824F8 pop esi
    c.ebp = Pop(c);  // 000824F9 pop ebp
    return Ret(c, 0x14);  // 000824FA ret 0x14
}

// NAL_PositionOrientation_SkipBlock_82500 (00082500): NAL_PositionOrientation_SkipBlock; as NAL_SKIP_BLOCK(00082500, 0x10, 0x10, 0x20, 0x20) was
void NAL_PositionOrientation_SkipBlock_82500(X86Context& c) {
    Push(c, c.ebx);  // 00082500 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00082501 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00082505 push esi
    c.esi = R32(c.esp + 0x10u);  // 00082506 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 0008250A mov eax, [esi]
    c.eax = c.eax + 0xFu;  // 0008250C add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0008250F and eax, 0xFFFFFFF0
    W32(c.esi, c.eax);  // 00082512 mov [esi], eax
    c.eax = R32(c.ebx + 0x4u);  // 00082514 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082517 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 0008251A push edi
    c.edi = 0u;  // 0008251B xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_0008256C;  // 0008251F jle 0x0008256C
    Push(c, c.ebp);  // 00082521 push ebp
loc_00082522:
    c.ecx = R32(c.eax + 0x24u);  // 00082522 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 00082525 add ecx, edi
    c.eax = c.ecx;  // 00082527 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082529 cdq
    c.edx = c.edx & 0x1Fu;  // 0008252A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008252D add eax, edx
    c.edx = R32(c.ebx);  // 0008252F mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 00082531 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082534 and ecx, 0x1F
    c.ebp = 0x1u;  // 00082537 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008253C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008253E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082544 jz 0x00082560
        c.eax = R32(c.esp + 0x1Cu);  // 00082546 mov eax, [esp+0x1C]
        c.ecx = R32(c.eax);  // 0008254A mov ecx, [eax]
        c.edx = R32(c.esp + 0x20u);  // 0008254C mov edx, [esp+0x20]
        c.ecx = c.ecx + 0xFu;  // 00082550 add ecx, 0x0F
        c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082553 and ecx, 0xFFFFFFF0
        c.edx = c.edx << 5u;  // 00082556 shl edx, 0x05
        c.ecx = c.ecx + c.edx;  // 00082559 add ecx, edx
        W32(c.eax, c.ecx);  // 0008255B mov [eax], ecx
        W32(c.esi, R32(c.esi) + 0x20u);  // 0008255D add dword ptr [esi], 0x20
    }
    c.eax = R32(c.ebx + 0x4u);  // 00082560 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082563 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 00082566 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00082522;  // 00082569 jl 0x00082522
    c.ebp = Pop(c);  // 0008256B pop ebp
loc_0008256C:
    c.edi = Pop(c);  // 0008256C pop edi
    c.esi = Pop(c);  // 0008256D pop esi
    c.ebx = Pop(c);  // 0008256E pop ebx
    return Ret(c, 0x10);  // 0008256F ret 0x10
}

// NAL_PosOri_SkipCachedFrame_832F0 (000832F0): NAL_PosOri_SkipCachedFrame; as NAL_SKIP_CACHED(000832F0, 0x10, 0x20) was
void NAL_PosOri_SkipCachedFrame_832F0(X86Context& c) {
    Push(c, c.ebx);  // 000832F0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000832F1 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 000832F5 mov eax, [ebx]
    c.eax = c.eax + 0xFu;  // 000832F7 add eax, 0x0F
    Push(c, c.esi);  // 000832FA push esi
    c.eax = c.eax & 0xFFFFFFF0u;  // 000832FB and eax, 0xFFFFFFF0
    Push(c, c.edi);  // 000832FE push edi
    c.edi = R32(c.esp + 0x10u);  // 000832FF mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 00083303 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00083305 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083308 mov ecx, [eax+0x28]
    c.esi = 0u;  // 0008330B xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00083345;  // 0008330F jle 0x00083345
    Push(c, c.ebp);  // 00083311 push ebp
loc_00083312:
    c.ecx = R32(c.eax + 0x24u);  // 00083312 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00083315 add ecx, esi
    c.eax = c.ecx;  // 00083317 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083319 cdq
    c.edx = c.edx & 0x1Fu;  // 0008331A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008331D add eax, edx
    c.edx = R32(c.edi);  // 0008331F mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00083321 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083324 and ecx, 0x1F
    c.ebp = 0x1u;  // 00083327 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008332C shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008332E sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00083334 jz 0x00083339
        W32(c.ebx, R32(c.ebx) + 0x20u);  // 00083336 add dword ptr [ebx], 0x20
    }
    c.eax = R32(c.edi + 0x4u);  // 00083339 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008333C mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 0008333F inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00083312;  // 00083342 jl 0x00083312
    c.ebp = Pop(c);  // 00083344 pop ebp
loc_00083345:
    c.edi = Pop(c);  // 00083345 pop edi
    c.esi = Pop(c);  // 00083346 pop esi
    c.ebx = Pop(c);  // 00083347 pop ebx
    return Ret(c, 0x8);  // 00083348 ret 0x08
}

// NAL_Packed16EntropyIKSpin_SkipCachedFrame_83C00 (00083C00): NAL_Packed16EntropyIKSpin_SkipCachedFrame; as NAL_SKIP_CACHED(00083C00, 2, 0x1A) was
void NAL_Packed16EntropyIKSpin_SkipCachedFrame_83C00(X86Context& c) {
    Push(c, c.ebx);  // 00083C00 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00083C01 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx);  // 00083C05 mov eax, [ebx]
    c.eax = c.eax + 1u;  // 00083C07 inc eax
    Push(c, c.esi);  // 00083C08 push esi
    c.eax = c.eax & 0xFFFFFFFEu;  // 00083C09 and eax, 0xFFFFFFFE
    Push(c, c.edi);  // 00083C0C push edi
    c.edi = R32(c.esp + 0x10u);  // 00083C0D mov edi, [esp+0x10]
    W32(c.ebx, c.eax);  // 00083C11 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00083C13 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083C16 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00083C19 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00083C53;  // 00083C1D jle 0x00083C53
    Push(c, c.ebp);  // 00083C1F push ebp
loc_00083C20:
    c.ecx = R32(c.eax + 0x24u);  // 00083C20 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00083C23 add ecx, esi
    c.eax = c.ecx;  // 00083C25 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083C27 cdq
    c.edx = c.edx & 0x1Fu;  // 00083C28 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00083C2B add eax, edx
    c.edx = R32(c.edi);  // 00083C2D mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00083C2F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083C32 and ecx, 0x1F
    c.ebp = 0x1u;  // 00083C35 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00083C3A shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083C3C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00083C42 jz 0x00083C47
        W32(c.ebx, R32(c.ebx) + 0x1Au);  // 00083C44 add dword ptr [ebx], 0x1A
    }
    c.eax = R32(c.edi + 0x4u);  // 00083C47 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083C4A mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00083C4D inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00083C20;  // 00083C50 jl 0x00083C20
    c.ebp = Pop(c);  // 00083C52 pop ebp
loc_00083C53:
    c.edi = Pop(c);  // 00083C53 pop edi
    c.esi = Pop(c);  // 00083C54 pop esi
    c.ebx = Pop(c);  // 00083C55 pop ebx
    return Ret(c, 0x8);  // 00083C56 ret 0x08
}

// NAL_EntropyPosOri_DecodeBlock_853B0 (000853B0): NAL_EntropyPosOri_DecodeBlock; as NAL_ENTROPY_DECODE_BLOCK(000853B0, 0x10, 0x00085480, 0x20, 8, ctx.esp + 8) was
void NAL_EntropyPosOri_DecodeBlock_853B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000853B0 sub esp, 0x08
    Push(c, c.ebx);  // 000853B3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 000853B4 mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 000853B8 mov ecx, [ebx]
    c.ecx = c.ecx + 0xFu;  // 000853BA add ecx, 0x0F
    Push(c, c.ebp);  // 000853BD push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000853BE mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0xCu);  // 000853C2 mov eax, [ebp+0x0C]
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000853C5 and ecx, 0xFFFFFFF0
    Push(c, c.esi);  // 000853C8 push esi
    c.esi = R32(c.ebp + 0x8u);  // 000853C9 mov esi, [ebp+0x08]
    W32(c.ebx, c.ecx);  // 000853CC mov [ebx], ecx
    Push(c, c.edi);  // 000853CE push edi
    c.edi = R32(c.eax);  // 000853CF mov edi, [eax]
    c.edi = c.edi + 0x3u;  // 000853D1 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 000853D4 and edi, 0xFFFFFFFC
    W32(c.eax, c.edi);  // 000853D7 mov [eax], edi
    c.edx = R32(c.esi);  // 000853D9 mov edx, [esi]
    W32(c.esp + 0x14u, c.edx);  // 000853DB mov [esp+0x14], edx
    c.ecx = c.edi + 0x4u;  // 000853DF lea ecx, [edi+0x04]
    W32(c.eax, c.ecx);  // 000853E2 mov [eax], ecx
    c.edx = R32(c.esi);  // 000853E4 mov edx, [esi]
    c.edx = c.edx + 0x3u;  // 000853E6 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000853E9 and edx, 0xFFFFFFFC
    W32(c.esi, c.edx);  // 000853EC mov [esi], edx
    W32(c.esp + 0x10u, c.eax);  // 000853EE mov [esp+0x10], eax
    c.eax = R32(c.ebp + 0x4u);  // 000853F2 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000853F5 mov ecx, [eax+0x28]
    c.edx = 0u;  // 000853F8 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 000853FC mov [esp+0x20], edx
    if (int32_t(ua) <= 0) goto loc_00085476;  // 00085400 jle 0x00085476
loc_00085402:
    c.ecx = R32(c.eax + 0x24u);  // 00085402 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 00085405 add ecx, edx
    c.eax = c.ecx;  // 00085407 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00085409 cdq
    c.edx = c.edx & 0x1Fu;  // 0008540A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008540D add eax, edx
    c.edx = R32(c.ebp);  // 0008540F mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00085412 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00085415 and ecx, 0x1F
    c.ebp = 0x1u;  // 00085418 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008541D shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008541F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00085425 jz 0x00085458
        c.eax = R32(c.esp + 0x10u);  // 00085427 mov eax, [esp+0x10]
        c.ecx = R32(c.eax);  // 0008542B mov ecx, [eax]
        c.edx = R32(c.esi);  // 0008542D mov edx, [esi]
        c.eax = R32(c.esp + 0x14u);  // 0008542F mov eax, [esp+0x14]
        Push(c, c.ecx);  // 00085433 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00085434 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 00085438 push edx
        c.edx = R32(c.esp + 0x30u);  // 00085439 mov edx, [esp+0x30]
        Push(c, c.edi);  // 0008543D push edi
        Push(c, c.eax);  // 0008543E push eax
        c.eax = R32(c.esp + 0x34u);  // 0008543F mov eax, [esp+0x34]
        Push(c, c.ecx);  // 00085443 push ecx
        c.ecx = R32(c.ebx);  // 00085444 mov ecx, [ebx]
        Push(c, c.edx);  // 00085446 push edx
        Push(c, c.eax);  // 00085447 push eax
        Push(c, c.ecx);  // 00085448 push ecx
        CallAt(c, 0x00085480, 0x0008544E);  // 00085449 call 0x00085480
        c.eax = R32(c.ebx);  // 0008544E mov eax, [ebx]
        c.esp = c.esp + 0x20u;  // 00085450 add esp, 0x20
        c.eax = c.eax + 0x20u;  // 00085453 add eax, 0x20
        W32(c.ebx, c.eax);  // 00085456 mov [ebx], eax
    }
    c.eax = R32(c.esi);  // 00085458 mov eax, [esi]
    c.ebp = R32(c.esp + 0x1Cu);  // 0008545A mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0008545E mov edx, [esp+0x20]
    c.eax = c.eax + 0x8u;  // 00085462 add eax, 0x08
    W32(c.esi, c.eax);  // 00085465 mov [esi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00085467 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008546A mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008546D inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 00085470 mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00085402;  // 00085474 jl 0x00085402
loc_00085476:
    c.edi = Pop(c);  // 00085476 pop edi
    c.esi = Pop(c);  // 00085477 pop esi
    c.ebp = Pop(c);  // 00085478 pop ebp
    c.ebx = Pop(c);  // 00085479 pop ebx
    c.esp = c.esp + 0x8u;  // 0008547A add esp, 0x08
    return Ret(c, 0x14);  // 0008547D ret 0x14
}

// NAL_Float3_DecodeFrames_7D7C0 (0007D7C0): NAL_Float3_DecodeFrames; as NAL_DECODE_FRAMES(0007D7C0, 4, 0x0C) was
void NAL_Float3_DecodeFrames_7D7C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0007D7C0 push ebx
    Push(c, c.ebp);  // 0007D7C1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007D7C2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0007D7C6 push esi
    c.esi = R32(c.esp + 0x18u);  // 0007D7C7 mov esi, [esp+0x18]
    c.eax = R32(c.esi);  // 0007D7CB mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0007D7CD add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 0007D7D0 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 0007D7D3 mov [esi], eax
    Push(c, c.edi);  // 0007D7D5 push edi
    c.edi = R32(c.esp + 0x18u);  // 0007D7D6 mov edi, [esp+0x18]
    c.ecx = R32(c.edi);  // 0007D7DA mov ecx, [edi]
    c.ecx = c.ecx + 0x3u;  // 0007D7DC add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007D7DF and ecx, 0xFFFFFFFC
    W32(c.edi, c.ecx);  // 0007D7E2 mov [edi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 0007D7E4 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D7E7 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007D7EA xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0007D7EE mov [esp+0x1C], ebx
    if (int32_t(ua) <= 0) goto loc_0007D86A;  // 0007D7F2 jle 0x0007D86A
loc_0007D7F4:
    c.ecx = R32(c.eax + 0x24u);  // 0007D7F4 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007D7F7 add ecx, ebx
    c.eax = c.ecx;  // 0007D7F9 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007D7FB cdq
    c.edx = c.edx & 0x1Fu;  // 0007D7FC and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007D7FF add eax, edx
    c.edx = R32(c.ebp);  // 0007D801 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007D804 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007D807 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007D80A mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007D80F shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007D811 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_0007D857;  // 0007D817 jz 0x0007D857
    c.edx = R32(c.esp + 0x28u);  // 0007D819 mov edx, [esp+0x28]
    ua = c.edx;
    c.ecx = R32(c.edi);  // 0007D81F mov ecx, [edi]
    c.eax = R32(c.esi);  // 0007D821 mov eax, [esi]
    if (int32_t(ua) <= 0) goto loc_0007D851;  // 0007D823 jle 0x0007D851
loc_0007D825:
    c.edi = R32(c.eax);  // 0007D825 mov edi, [eax]
    c.ebp = R32(c.edi);  // 0007D827 mov ebp, [edi]
    c.ebx = c.ecx;  // 0007D829 mov ebx, ecx
    W32(c.ebx, c.ebp);  // 0007D82B mov [ebx], ebp
    c.ebp = R32(c.edi + 0x4u);  // 0007D82D mov ebp, [edi+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0007D830 mov [ebx+0x04], ebp
    c.edi = R32(c.edi + 0x8u);  // 0007D833 mov edi, [edi+0x08]
    W32(c.ebx + 0x8u, c.edi);  // 0007D836 mov [ebx+0x08], edi
    c.ebp = R32(c.eax);  // 0007D839 mov ebp, [eax]
    c.ebx = R32(c.esp + 0x2Cu);  // 0007D83B mov ebx, [esp+0x2C]
    c.ebp = c.ebp + 0xCu;  // 0007D83F add ebp, 0x0C
    c.ecx = c.ecx + c.ebx;  // 0007D842 add ecx, ebx
    c.edx = c.edx - 1u;  // 0007D844 dec edx
    ua = c.edx;
    W32(c.eax, c.ebp);  // 0007D845 mov [eax], ebp
    if (ua != 0) goto loc_0007D825;  // 0007D847 jnz 0x0007D825
    c.edi = R32(c.esp + 0x18u);  // 0007D849 mov edi, [esp+0x18]
    c.ebx = R32(c.esp + 0x1Cu);  // 0007D84D mov ebx, [esp+0x1C]
loc_0007D851:
    W32(c.esi, R32(c.esi) + 0x4u);  // 0007D851 add dword ptr [esi], 0x04
    W32(c.edi, R32(c.edi) + 0xCu);  // 0007D854 add dword ptr [edi], 0x0C
loc_0007D857:
    c.ebp = R32(c.esp + 0x14u);  // 0007D857 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 0007D85B mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007D85E mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007D861 inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0007D864 mov [esp+0x1C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007D7F4;  // 0007D868 jl 0x0007D7F4
loc_0007D86A:
    c.edi = Pop(c);  // 0007D86A pop edi
    c.esi = Pop(c);  // 0007D86B pop esi
    c.ebp = Pop(c);  // 0007D86C pop ebp
    c.ebx = Pop(c);  // 0007D86D pop ebx
    return Ret(c, 0x1C);  // 0007D86E ret 0x1C
}

// NAL_Quat_DecodeFrames_81990 (00081990): NAL_Quat_DecodeFrames; as NAL_DECODE_FRAMES(00081990, 0x10, 0x10) was
void NAL_Quat_DecodeFrames_81990(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00081990 push ebx
    Push(c, c.ebp);  // 00081991 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00081992 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00081996 push esi
    c.esi = R32(c.esp + 0x18u);  // 00081997 mov esi, [esp+0x18]
    c.eax = R32(c.esi);  // 0008199B mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 0008199D add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000819A0 and eax, 0xFFFFFFFC
    W32(c.esi, c.eax);  // 000819A3 mov [esi], eax
    Push(c, c.edi);  // 000819A5 push edi
    c.edi = R32(c.esp + 0x18u);  // 000819A6 mov edi, [esp+0x18]
    c.ecx = R32(c.edi);  // 000819AA mov ecx, [edi]
    c.ecx = c.ecx + 0xFu;  // 000819AC add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000819AF and ecx, 0xFFFFFFF0
    W32(c.edi, c.ecx);  // 000819B2 mov [edi], ecx
    c.eax = R32(c.ebp + 0x4u);  // 000819B4 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000819B7 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 000819BA xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 000819BE mov [esp+0x1C], ebx
    if (int32_t(ua) <= 0) goto loc_00081A40;  // 000819C2 jle 0x00081A40
loc_000819C4:
    c.ecx = R32(c.eax + 0x24u);  // 000819C4 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 000819C7 add ecx, ebx
    c.eax = c.ecx;  // 000819C9 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000819CB cdq
    c.edx = c.edx & 0x1Fu;  // 000819CC and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000819CF add eax, edx
    c.edx = R32(c.ebp);  // 000819D1 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000819D4 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000819D7 and ecx, 0x1F
    c.ebp = 0x1u;  // 000819DA mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000819DF shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000819E1 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_00081A2D;  // 000819E7 jz 0x00081A2D
    c.edx = R32(c.esp + 0x28u);  // 000819E9 mov edx, [esp+0x28]
    ua = c.edx;
    c.ecx = R32(c.edi);  // 000819EF mov ecx, [edi]
    c.eax = R32(c.esi);  // 000819F1 mov eax, [esi]
    if (int32_t(ua) <= 0) goto loc_00081A27;  // 000819F3 jle 0x00081A27
loc_000819F5:
    c.edi = R32(c.eax);  // 000819F5 mov edi, [eax]
    c.ebp = R32(c.edi);  // 000819F7 mov ebp, [edi]
    c.ebx = c.ecx;  // 000819F9 mov ebx, ecx
    W32(c.ebx, c.ebp);  // 000819FB mov [ebx], ebp
    c.ebp = R32(c.edi + 0x4u);  // 000819FD mov ebp, [edi+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 00081A00 mov [ebx+0x04], ebp
    c.ebp = R32(c.edi + 0x8u);  // 00081A03 mov ebp, [edi+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 00081A06 mov [ebx+0x08], ebp
    c.edi = R32(c.edi + 0xCu);  // 00081A09 mov edi, [edi+0x0C]
    W32(c.ebx + 0xCu, c.edi);  // 00081A0C mov [ebx+0x0C], edi
    c.ebp = R32(c.eax);  // 00081A0F mov ebp, [eax]
    c.ebx = R32(c.esp + 0x2Cu);  // 00081A11 mov ebx, [esp+0x2C]
    c.ebp = c.ebp + 0x10u;  // 00081A15 add ebp, 0x10
    c.ecx = c.ecx + c.ebx;  // 00081A18 add ecx, ebx
    c.edx = c.edx - 1u;  // 00081A1A dec edx
    ua = c.edx;
    W32(c.eax, c.ebp);  // 00081A1B mov [eax], ebp
    if (ua != 0) goto loc_000819F5;  // 00081A1D jnz 0x000819F5
    c.edi = R32(c.esp + 0x18u);  // 00081A1F mov edi, [esp+0x18]
    c.ebx = R32(c.esp + 0x1Cu);  // 00081A23 mov ebx, [esp+0x1C]
loc_00081A27:
    W32(c.esi, R32(c.esi) + 0x4u);  // 00081A27 add dword ptr [esi], 0x04
    W32(c.edi, R32(c.edi) + 0x10u);  // 00081A2A add dword ptr [edi], 0x10
loc_00081A2D:
    c.ebp = R32(c.esp + 0x14u);  // 00081A2D mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00081A31 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081A34 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00081A37 inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 00081A3A mov [esp+0x1C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_000819C4;  // 00081A3E jl 0x000819C4
loc_00081A40:
    c.edi = Pop(c);  // 00081A40 pop edi
    c.esi = Pop(c);  // 00081A41 pop esi
    c.ebp = Pop(c);  // 00081A42 pop ebp
    c.ebx = Pop(c);  // 00081A43 pop ebx
    return Ret(c, 0x1C);  // 00081A44 ret 0x1C
}

// NAL_PositionOrientation_DecodeFrames_823A0 (000823A0): NAL_PositionOrientation_DecodeFrames; as NAL_DECODE_FRAMES(000823A0, 0x10, 0x20) was
void NAL_PositionOrientation_DecodeFrames_823A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000823A0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000823A1 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 000823A5 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000823A6 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp);  // 000823AA mov eax, [ebp]
    c.eax = c.eax + 0x3u;  // 000823AD add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000823B0 and eax, 0xFFFFFFFC
    Push(c, c.esi);  // 000823B3 push esi
    c.esi = R32(c.esp + 0x14u);  // 000823B4 mov esi, [esp+0x14]
    W32(c.ebp, c.eax);  // 000823B8 mov [ebp], eax
    c.ecx = R32(c.esi);  // 000823BB mov ecx, [esi]
    c.ecx = c.ecx + 0xFu;  // 000823BD add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000823C0 and ecx, 0xFFFFFFF0
    W32(c.esi, c.ecx);  // 000823C3 mov [esi], ecx
    c.eax = R32(c.ebx + 0x4u);  // 000823C5 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000823C8 mov ecx, [eax+0x28]
    Push(c, c.edi);  // 000823CB push edi
    c.edi = 0u;  // 000823CC xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edi);  // 000823D0 mov [esp+0x1C], edi
    if (int32_t(ua) <= 0) goto loc_00082444;  // 000823D4 jle 0x00082444
loc_000823D6:
    c.ecx = R32(c.eax + 0x24u);  // 000823D6 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edi;  // 000823D9 add ecx, edi
    c.eax = c.ecx;  // 000823DB mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000823DD cdq
    c.edx = c.edx & 0x1Fu;  // 000823DE and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000823E1 add eax, edx
    c.edx = R32(c.ebx);  // 000823E3 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 000823E5 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000823E8 and ecx, 0x1F
    c.ebx = 0x1u;  // 000823EB mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 000823F0 shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000823F2 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) == 0) goto loc_00082431;  // 000823F8 jz 0x00082431
    c.ebx = R32(c.esp + 0x28u);  // 000823FA mov ebx, [esp+0x28]
    ua = c.ebx;
    c.edx = R32(c.esi);  // 00082400 mov edx, [esi]
    c.eax = R32(c.ebp);  // 00082402 mov eax, [ebp]
    if (int32_t(ua) <= 0) goto loc_0008242A;  // 00082405 jle 0x0008242A
loc_00082407:
    c.esi = R32(c.eax);  // 00082407 mov esi, [eax]
    c.edi = c.edx;  // 00082409 mov edi, edx
    c.ecx = 0x8u;  // 0008240B mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00082410 rep movsd
    c.edi = R32(c.eax);  // 00082412 mov edi, [eax]
    c.esi = R32(c.esp + 0x2Cu);  // 00082414 mov esi, [esp+0x2C]
    c.edi = c.edi + 0x20u;  // 00082418 add edi, 0x20
    c.edx = c.edx + c.esi;  // 0008241B add edx, esi
    c.ebx = c.ebx - 1u;  // 0008241D dec ebx
    ua = c.ebx;
    W32(c.eax, c.edi);  // 0008241E mov [eax], edi
    if (ua != 0) goto loc_00082407;  // 00082420 jnz 0x00082407
    c.esi = R32(c.esp + 0x18u);  // 00082422 mov esi, [esp+0x18]
    c.edi = R32(c.esp + 0x1Cu);  // 00082426 mov edi, [esp+0x1C]
loc_0008242A:
    W32(c.ebp, R32(c.ebp) + 0x4u);  // 0008242A add dword ptr [ebp], 0x04
    W32(c.esi, R32(c.esi) + 0x20u);  // 0008242E add dword ptr [esi], 0x20
loc_00082431:
    c.ebx = R32(c.esp + 0x14u);  // 00082431 mov ebx, [esp+0x14]
    c.eax = R32(c.ebx + 0x4u);  // 00082435 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082438 mov ecx, [eax+0x28]
    c.edi = c.edi + 1u;  // 0008243B inc edi
    ua = c.edi; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.edi);  // 0008243E mov [esp+0x1C], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_000823D6;  // 00082442 jl 0x000823D6
loc_00082444:
    c.edi = Pop(c);  // 00082444 pop edi
    c.esi = Pop(c);  // 00082445 pop esi
    c.ebp = Pop(c);  // 00082446 pop ebp
    c.ebx = Pop(c);  // 00082447 pop ebx
    return Ret(c, 0x1C);  // 00082448 ret 0x1C
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007D1F0) { decomp::exact::NAL_EntropyFloat1_SkipCachedFrame_7D1F0(ctx); }
DECOMP_FUNC(0007D880) { decomp::exact::NAL_Float3_DecodeBlock_7D880(ctx); }
DECOMP_FUNC(0007D940) { decomp::exact::NAL_Float3_SkipBlock_7D940(ctx); }
DECOMP_FUNC(0007DB00) { decomp::exact::NAL_Float3_SkipCachedFrame_7DB00(ctx); }
DECOMP_FUNC(0007DD80) { decomp::exact::NAL_EntropyFloat3_DecodeBlock_7DD80(ctx); }
DECOMP_FUNC(0007E480) { decomp::exact::NAL_Packed8EntropyFloat3_DecodeBlock_7E480(ctx); }
DECOMP_FUNC(0007EED0) { decomp::exact::NAL_Packed16EntropyFloat3_DecodeBlock_7EED0(ctx); }
DECOMP_FUNC(0007F4C0) { decomp::exact::NAL_Packed16_7F4C0(ctx); }
DECOMP_FUNC(0007F760) { decomp::exact::NAL_Float4_SkipBlock_7F760(ctx); }
DECOMP_FUNC(0007F940) { decomp::exact::NAL_Float4_SkipCachedFrame_7F940(ctx); }
DECOMP_FUNC(0007FBE0) { decomp::exact::NAL_EntropyFloat4_DecodeBlock_7FBE0(ctx); }
DECOMP_FUNC(000811C0) { decomp::exact::NAL_Packed16EntropyFloat4_DecodeBlock_811C0(ctx); }
DECOMP_FUNC(00081930) { decomp::exact::NAL_Packed16Quat_SkipCachedFrame_81930(ctx); }
DECOMP_FUNC(00081A50) { decomp::exact::NAL_Quat_DecodeBlock_81A50(ctx); }
DECOMP_FUNC(00081B10) { decomp::exact::NAL_Quat_SkipBlock_81B10(ctx); }
DECOMP_FUNC(00081F50) { decomp::exact::NAL_Packed16_SkipCachedFrame_81F50(ctx); }
DECOMP_FUNC(00082080) { decomp::exact::NAL_Packed8Quat_SkipCachedFrame_82080(ctx); }
DECOMP_FUNC(00082450) { decomp::exact::NAL_PositionOrientation_DecodeBlock_82450(ctx); }
DECOMP_FUNC(00082500) { decomp::exact::NAL_PositionOrientation_SkipBlock_82500(ctx); }
DECOMP_FUNC(000832F0) { decomp::exact::NAL_PosOri_SkipCachedFrame_832F0(ctx); }
DECOMP_FUNC(00083C00) { decomp::exact::NAL_Packed16EntropyIKSpin_SkipCachedFrame_83C00(ctx); }
DECOMP_FUNC(000853B0) { decomp::exact::NAL_EntropyPosOri_DecodeBlock_853B0(ctx); }
DECOMP_FUNC(0007D7C0) { decomp::exact::NAL_Float3_DecodeFrames_7D7C0(ctx); }
DECOMP_FUNC(00081990) { decomp::exact::NAL_Quat_DecodeFrames_81990(ctx); }
DECOMP_FUNC(000823A0) { decomp::exact::NAL_PositionOrientation_DecodeFrames_823A0(ctx); }
