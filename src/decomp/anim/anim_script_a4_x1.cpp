// anim/anim_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_Clip_FindChannel (00022EB0)
// NAL_Clip_FindPosOriChannel / NAL_Clip_FindFloat3Channel: the channel of the clip (esi) whose names match (the
// bone name, 8 dwords, against the channel's +0; the parent name against the clip's name table +0x74 by the
// channel's +0x20) and whose group's object is of the type (0x00909824 or 0x00909820). out gets {clip, group, index
// in the group, ...}; the last three words start as what lies on the stack below the call, as in the game, and the
// game returns the last of them when found; else eax ends at the group count
void NAL_Clip_FindChannel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00022EB0 sub esp, 0x1C
    c.ecx = R32(c.esp + 0x20u);  // 00022EB3 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x10u);  // 00022EB7 mov edx, [esp+0x10]
    c.eax = 0u;  // 00022EBB xor eax, eax
    W32(c.ecx, c.eax);  // 00022EBD mov [ecx], eax
    W32(c.ecx + 0x4u, c.edx);  // 00022EBF mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 00022EC2 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 00022EC6 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x18u);  // 00022EC9 mov edx, [esp+0x18]
    W32(c.ecx + 0xCu, c.edx);  // 00022ECD mov [ecx+0x0C], edx
    ua = R32(c.esi + 0x84u); ub = c.eax;
    W32(c.esp, c.eax);  // 00022ED6 mov [esp], eax
    W32(c.esp + 0x4u, c.eax);  // 00022ED9 mov [esp+0x04], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00022FEB;  // 00022EDD jle 0x00022FEB
    Push(c, c.ebx);  // 00022EE3 push ebx
    Push(c, c.ebp);  // 00022EE4 push ebp
    Push(c, c.edi);  // 00022EE5 push edi
    c.ebx = 0u;  // 00022EE6 xor ebx, ebx
    goto loc_00022EF0;  // 00022EE8 jmp 0x00022EF0
loc_00022EEA:
    c.eax = 0u;  // 00022EEA xor eax, eax
    // 00022EEC lea esp, [esp] (filler)
loc_00022EF0:
    c.ecx = R32(c.esi + 0x88u);  // 00022EF0 mov ecx, [esi+0x88]
    ua = R32(c.ecx + c.ebx * 1 + 0x28u); ub = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00022EFA mov [esp+0x14], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00022F9C;  // 00022EFE jle 0x00022F9C
    c.edi = R32(c.esp + 0xCu);  // 00022F04 mov edi, [esp+0x0C]
    c.edi = c.edi + c.edi * 4;  // 00022F08 lea edi, [edi+edi*4]
    c.edi = c.edi << 3u;  // 00022F0B shl edi, 0x03
    // 00022F0E mov edi, edi (filler)
loc_00022F10:
    c.edx = R32(c.esi + 0x80u);  // 00022F10 mov edx, [esi+0x80]
    c.eax = 0u;  // 00022F16 xor eax, eax
    c.edx = c.edx + c.edi;  // 00022F18 add edx, edi
    c.ecx = c.edx;  // 00022F1A mov ecx, edx
    // 00022F1C lea esp, [esp] (filler)
loc_00022F20:
    c.ebp = R32(c.esp + 0x34u);  // 00022F20 mov ebp, [esp+0x34]
    c.ebp = R32(c.ebp + c.eax * 4);  // 00022F24 mov ebp, [ebp+eax*4]
    if (c.ebp != R32(c.ecx)) goto loc_00022F75;  // 00022F2A jnz 0x00022F75
    c.eax = c.eax + 1u;  // 00022F2C inc eax
    c.ecx = c.ecx + 0x4u;  // 00022F2D add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00022F20;  // 00022F33 jl 0x00022F20
    c.eax = R32(c.edx + 0x20u);  // 00022F35 mov eax, [edx+0x20]
    c.edx = R32(c.esi + 0x74u);  // 00022F38 mov edx, [esi+0x74]
    c.eax = c.eax + c.eax * 2;  // 00022F3B lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00022F3E shl eax, 0x04
    c.ecx = 0u;  // 00022F41 xor ecx, ecx
    c.eax = c.eax + c.edx;  // 00022F43 add eax, edx
    c.edx = R32(c.esp + 0x30u);  // 00022F45 mov edx, [esp+0x30]
    // 00022F49 lea esp, [esp] (filler)
loc_00022F50:
    c.ebp = R32(c.edx + c.ecx * 4);  // 00022F50 mov ebp, [edx+ecx*4]
    if (c.ebp != R32(c.eax)) goto loc_00022F75;  // 00022F55 jnz 0x00022F75
    c.ecx = c.ecx + 1u;  // 00022F57 inc ecx
    c.eax = c.eax + 0x4u;  // 00022F58 add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00022F50;  // 00022F5E jl 0x00022F50
    c.eax = R32(c.esi + 0x88u);  // 00022F60 mov eax, [esi+0x88]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x20u);  // 00022F66 mov ecx, [eax+ebx*1+0x20]
    c.edx = R32(c.ecx);  // 00022F6A mov edx, [ecx]
    CallAt(c, R32(c.edx), 0x00022F6E);  // 00022F6C call [edx]
    if (c.eax == 0x909824u) goto loc_00022FBF;  // 00022F73 jz 0x00022FBF
loc_00022F75:
    c.eax = R32(c.esp + 0x14u);  // 00022F75 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0xCu);  // 00022F79 mov ecx, [esp+0x0C]
    c.eax = c.eax + 1u;  // 00022F7D inc eax
    c.ecx = c.ecx + 1u;  // 00022F7E inc ecx
    W32(c.esp + 0xCu, c.ecx);  // 00022F7F mov [esp+0x0C], ecx
    c.ecx = R32(c.esi + 0x88u);  // 00022F83 mov ecx, [esi+0x88]
    c.edx = R32(c.ecx + c.ebx * 1 + 0x28u);  // 00022F89 mov edx, [ecx+ebx*1+0x28]
    c.edi = c.edi + 0x28u;  // 00022F8D add edi, 0x28
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 00022F92 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00022F10;  // 00022F96 jl 0x00022F10
loc_00022F9C:
    c.eax = R32(c.esp + 0x10u);  // 00022F9C mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x84u);  // 00022FA0 mov ecx, [esi+0x84]
    c.eax = c.eax + 1u;  // 00022FA6 inc eax
    c.ebx = c.ebx + 0x30u;  // 00022FA7 add ebx, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 00022FAC mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00022EEA;  // 00022FB0 jl 0x00022EEA
    c.edi = Pop(c);  // 00022FB6 pop edi
    c.ebp = Pop(c);  // 00022FB7 pop ebp
    c.ebx = Pop(c);  // 00022FB8 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00022FB9 add esp, 0x1C
    return Ret(c, 0xC);  // 00022FBC ret 0x0C
loc_00022FBF:
    c.ecx = R32(c.esi + 0x88u);  // 00022FBF mov ecx, [esi+0x88]
    c.eax = R32(c.esp + 0x10u);  // 00022FC5 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00022FC9 mov edx, [esp+0x14]
    c.eax = c.eax + c.eax * 2;  // 00022FCD lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00022FD0 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 00022FD3 add eax, ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00022FD5 mov ecx, [esp+0x2C]
    W32(c.ecx, c.esi);  // 00022FD9 mov [ecx], esi
    W32(c.ecx + 0x4u, c.eax);  // 00022FDB mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 00022FDE mov eax, [esp+0x24]
    c.edi = Pop(c);  // 00022FE2 pop edi
    c.ebp = Pop(c);  // 00022FE3 pop ebp
    W32(c.ecx + 0x8u, c.edx);  // 00022FE4 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 00022FE7 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 00022FEA pop ebx
loc_00022FEB:
    c.esp = c.esp + 0x1Cu;  // 00022FEB add esp, 0x1C
    return Ret(c, 0xC);  // 00022FEE ret 0x0C
}

// NAL_Clip_FindChannel_00023000 (00023000)
// NAL_Clip_FindPosOriChannel / NAL_Clip_FindFloat3Channel: the channel of the clip (esi) whose names match (the
// bone name, 8 dwords, against the channel's +0; the parent name against the clip's name table +0x74 by the
// channel's +0x20) and whose group's object is of the type (0x00909824 or 0x00909820). out gets {clip, group, index
// in the group, ...}; the last three words start as what lies on the stack below the call, as in the game, and the
// game returns the last of them when found; else eax ends at the group count
void NAL_Clip_FindChannel_00023000(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00023000 sub esp, 0x1C
    c.ecx = R32(c.esp + 0x20u);  // 00023003 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x10u);  // 00023007 mov edx, [esp+0x10]
    c.eax = 0u;  // 0002300B xor eax, eax
    W32(c.ecx, c.eax);  // 0002300D mov [ecx], eax
    W32(c.ecx + 0x4u, c.edx);  // 0002300F mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 00023012 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 00023016 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x18u);  // 00023019 mov edx, [esp+0x18]
    W32(c.ecx + 0xCu, c.edx);  // 0002301D mov [ecx+0x0C], edx
    ua = R32(c.esi + 0x84u); ub = c.eax;
    W32(c.esp, c.eax);  // 00023026 mov [esp], eax
    W32(c.esp + 0x4u, c.eax);  // 00023029 mov [esp+0x04], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0002313B;  // 0002302D jle 0x0002313B
    Push(c, c.ebx);  // 00023033 push ebx
    Push(c, c.ebp);  // 00023034 push ebp
    Push(c, c.edi);  // 00023035 push edi
    c.ebx = 0u;  // 00023036 xor ebx, ebx
    goto loc_00023040;  // 00023038 jmp 0x00023040
loc_0002303A:
    c.eax = 0u;  // 0002303A xor eax, eax
    // 0002303C lea esp, [esp] (filler)
loc_00023040:
    c.ecx = R32(c.esi + 0x88u);  // 00023040 mov ecx, [esi+0x88]
    ua = R32(c.ecx + c.ebx * 1 + 0x28u); ub = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0002304A mov [esp+0x14], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_000230EC;  // 0002304E jle 0x000230EC
    c.edi = R32(c.esp + 0xCu);  // 00023054 mov edi, [esp+0x0C]
    c.edi = c.edi + c.edi * 4;  // 00023058 lea edi, [edi+edi*4]
    c.edi = c.edi << 3u;  // 0002305B shl edi, 0x03
    // 0002305E mov edi, edi (filler)
loc_00023060:
    c.edx = R32(c.esi + 0x80u);  // 00023060 mov edx, [esi+0x80]
    c.eax = 0u;  // 00023066 xor eax, eax
    c.edx = c.edx + c.edi;  // 00023068 add edx, edi
    c.ecx = c.edx;  // 0002306A mov ecx, edx
    // 0002306C lea esp, [esp] (filler)
loc_00023070:
    c.ebp = R32(c.esp + 0x34u);  // 00023070 mov ebp, [esp+0x34]
    c.ebp = R32(c.ebp + c.eax * 4);  // 00023074 mov ebp, [ebp+eax*4]
    if (c.ebp != R32(c.ecx)) goto loc_000230C5;  // 0002307A jnz 0x000230C5
    c.eax = c.eax + 1u;  // 0002307C inc eax
    c.ecx = c.ecx + 0x4u;  // 0002307D add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00023070;  // 00023083 jl 0x00023070
    c.eax = R32(c.edx + 0x20u);  // 00023085 mov eax, [edx+0x20]
    c.edx = R32(c.esi + 0x74u);  // 00023088 mov edx, [esi+0x74]
    c.eax = c.eax + c.eax * 2;  // 0002308B lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 0002308E shl eax, 0x04
    c.ecx = 0u;  // 00023091 xor ecx, ecx
    c.eax = c.eax + c.edx;  // 00023093 add eax, edx
    c.edx = R32(c.esp + 0x30u);  // 00023095 mov edx, [esp+0x30]
    // 00023099 lea esp, [esp] (filler)
loc_000230A0:
    c.ebp = R32(c.edx + c.ecx * 4);  // 000230A0 mov ebp, [edx+ecx*4]
    if (c.ebp != R32(c.eax)) goto loc_000230C5;  // 000230A5 jnz 0x000230C5
    c.ecx = c.ecx + 1u;  // 000230A7 inc ecx
    c.eax = c.eax + 0x4u;  // 000230A8 add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_000230A0;  // 000230AE jl 0x000230A0
    c.eax = R32(c.esi + 0x88u);  // 000230B0 mov eax, [esi+0x88]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x20u);  // 000230B6 mov ecx, [eax+ebx*1+0x20]
    c.edx = R32(c.ecx);  // 000230BA mov edx, [ecx]
    CallAt(c, R32(c.edx), 0x000230BE);  // 000230BC call [edx]
    if (c.eax == 0x909820u) goto loc_0002310F;  // 000230C3 jz 0x0002310F
loc_000230C5:
    c.eax = R32(c.esp + 0x14u);  // 000230C5 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0xCu);  // 000230C9 mov ecx, [esp+0x0C]
    c.eax = c.eax + 1u;  // 000230CD inc eax
    c.ecx = c.ecx + 1u;  // 000230CE inc ecx
    W32(c.esp + 0xCu, c.ecx);  // 000230CF mov [esp+0x0C], ecx
    c.ecx = R32(c.esi + 0x88u);  // 000230D3 mov ecx, [esi+0x88]
    c.edx = R32(c.ecx + c.ebx * 1 + 0x28u);  // 000230D9 mov edx, [ecx+ebx*1+0x28]
    c.edi = c.edi + 0x28u;  // 000230DD add edi, 0x28
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 000230E2 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00023060;  // 000230E6 jl 0x00023060
loc_000230EC:
    c.eax = R32(c.esp + 0x10u);  // 000230EC mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x84u);  // 000230F0 mov ecx, [esi+0x84]
    c.eax = c.eax + 1u;  // 000230F6 inc eax
    c.ebx = c.ebx + 0x30u;  // 000230F7 add ebx, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 000230FC mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0002303A;  // 00023100 jl 0x0002303A
    c.edi = Pop(c);  // 00023106 pop edi
    c.ebp = Pop(c);  // 00023107 pop ebp
    c.ebx = Pop(c);  // 00023108 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00023109 add esp, 0x1C
    return Ret(c, 0xC);  // 0002310C ret 0x0C
loc_0002310F:
    c.ecx = R32(c.esi + 0x88u);  // 0002310F mov ecx, [esi+0x88]
    c.eax = R32(c.esp + 0x10u);  // 00023115 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00023119 mov edx, [esp+0x14]
    c.eax = c.eax + c.eax * 2;  // 0002311D lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00023120 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 00023123 add eax, ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00023125 mov ecx, [esp+0x2C]
    W32(c.ecx, c.esi);  // 00023129 mov [ecx], esi
    W32(c.ecx + 0x4u, c.eax);  // 0002312B mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 0002312E mov eax, [esp+0x24]
    c.edi = Pop(c);  // 00023132 pop edi
    c.ebp = Pop(c);  // 00023133 pop ebp
    W32(c.ecx + 0x8u, c.edx);  // 00023134 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 00023137 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 0002313A pop ebx
loc_0002313B:
    c.esp = c.esp + 0x1Cu;  // 0002313B add esp, 0x1C
    return Ret(c, 0xC);  // 0002313E ret 0x0C
}

// AnimWeightRef_Get (00023150)
// AnimWeightRef_GetA/B: the weight slot a reference points at in the weights: for an empty reference the shared
// default (0x0098ad20 or 0x0098ad1c), else weights +8 indexed by the tree's base (+0x24) plus the reference's +8
void AnimWeightRef_Get(X86Context& c) {
    if (R32(c.eax) == 0x0u) {  // 00023153 jnz 0x0002315D
        c.eax = 0x98AD20u;  // 00023155 mov eax, 0x98AD20
        return Ret(c, 0x4);  // 0002315A ret 0x04
    }
    c.ecx = R32(c.eax + 0x4u);  // 0002315D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x24u);  // 00023160 mov edx, [ecx+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 00023163 mov ecx, [eax+0x08]
    c.eax = R32(c.esp + 0x4u);  // 00023166 mov eax, [esp+0x04]
    c.edx = c.edx + c.ecx;  // 0002316A add edx, ecx
    c.ecx = R32(c.eax + 0x8u);  // 0002316C mov ecx, [eax+0x08]
    c.eax = c.ecx + c.edx * 4;  // 0002316F lea eax, [ecx+edx*4]
    return Ret(c, 0x4);  // 00023172 ret 0x04
}

// AnimWeightRef_Get_00023180 (00023180)
// AnimWeightRef_GetA/B: the weight slot a reference points at in the weights: for an empty reference the shared
// default (0x0098ad20 or 0x0098ad1c), else weights +8 indexed by the tree's base (+0x24) plus the reference's +8
void AnimWeightRef_Get_00023180(X86Context& c) {
    if (R32(c.eax) == 0x0u) {  // 00023183 jnz 0x0002318D
        c.eax = 0x98AD1Cu;  // 00023185 mov eax, 0x98AD1C
        return Ret(c, 0x4);  // 0002318A ret 0x04
    }
    c.ecx = R32(c.eax + 0x4u);  // 0002318D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x24u);  // 00023190 mov edx, [ecx+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 00023193 mov ecx, [eax+0x08]
    c.eax = R32(c.esp + 0x4u);  // 00023196 mov eax, [esp+0x04]
    c.edx = c.edx + c.ecx;  // 0002319A add edx, ecx
    c.ecx = R32(c.eax + 0x8u);  // 0002319C mov ecx, [eax+0x08]
    c.eax = c.ecx + c.edx * 4;  // 0002319F lea eax, [ecx+edx*4]
    return Ret(c, 0x4);  // 000231A2 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00022EB0) { decomp::exact::NAL_Clip_FindChannel(ctx); }
DECOMP_FUNC(00023000) { decomp::exact::NAL_Clip_FindChannel_00023000(ctx); }
DECOMP_FUNC(00023150) { decomp::exact::AnimWeightRef_Get(ctx); }
DECOMP_FUNC(00023180) { decomp::exact::AnimWeightRef_Get_00023180(ctx); }
