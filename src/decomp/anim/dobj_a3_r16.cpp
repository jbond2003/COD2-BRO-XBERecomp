// anim / dobj, agent 3 round 16: small functions (0x23AD30, 0x23AD80, 0x23AF00).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// DObj_AnyModelHasNotify (0023AD30): (eax the object) 1 when one of its models (count +0x2E, from +0x38) has a notify,
// else 0
void DObj_AnyModelHasNotify(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0023AD30 push ebx
    Push(c, c.esi);  // 0023AD31 push esi
    c.esi = uint32_t(R8(c.eax + 0x2Eu));  // 0023AD32 movzx esi, byte ptr [eax+0x2E]
    c.esi = c.esi - 1u;  // 0023AD36 dec esi
    ua = c.esi;
    Push(c, c.edi);  // 0023AD37 push edi
    if (int32_t(ua) < 0) goto loc_0023AD70;  // 0023AD38 js 0x0023AD70
    c.edi = c.eax + c.esi * 4 + 0x38u;  // 0023AD3A lea edi, [eax+esi*4+0x38]
    c.edi = c.edi;  // 0023AD3E mov edi, edi
loc_0023AD40:
    c.edx = R32(c.edi);  // 0023AD40 mov edx, [edi]
    if (c.edx == 0) goto loc_0023AD76;  // 0023AD44 jz 0x0023AD76
    c.ebx = R32(c.edx + 0x24u);  // 0023AD46 mov ebx, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 0023AD49 lea eax, [edx+0x24]
    c.ecx = 0u;  // 0023AD4C xor ecx, ecx
    if (c.ebx != 0) goto loc_0023AD5D;  // 0023AD50 jnz 0x0023AD5D
loc_0023AD52:
    c.ebx = R32(c.eax + 0x4u);  // 0023AD52 mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023AD55 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023AD58 inc ecx
    if (c.ebx == 0) goto loc_0023AD52;  // 0023AD5B jz 0x0023AD52
loc_0023AD5D:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 0023AD5D mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0023AD61 mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_0023AD76;  // 0023AD66 jz 0x0023AD76
    c.esi = c.esi - 1u;  // 0023AD68 dec esi
    c.edi = c.edi - 0x4u;  // 0023AD69 sub edi, 0x04
    if (int32_t(c.esi) >= 0) goto loc_0023AD40;  // 0023AD6E jnl 0x0023AD40
loc_0023AD70:
    c.edi = Pop(c);  // 0023AD70 pop edi
    c.esi = Pop(c);  // 0023AD71 pop esi
    c.eax = 0u;  // 0023AD72 xor eax, eax
    c.ebx = Pop(c);  // 0023AD74 pop ebx
    return Ret(c);  // 0023AD75 ret
loc_0023AD76:
    c.edi = Pop(c);  // 0023AD76 pop edi
    c.esi = Pop(c);  // 0023AD77 pop esi
    c.eax = 0x1u;  // 0023AD78 mov eax, 0x01
    c.ebx = Pop(c);  // 0023AD7D pop ebx
    return Ret(c);  // 0023AD7E ret
}

// DObj_CountModelBones (0023AD80): (eax the object) the models' parts counted
void DObj_CountModelBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0023AD80 sub esp, 0x08
    c.ecx = uint32_t(R8(c.eax + 0x2Eu));  // 0023AD83 movzx ecx, byte ptr [eax+0x2E]
    Push(c, c.ebx);  // 0023AD87 push ebx
    Push(c, c.ebp);  // 0023AD88 push ebp
    c.ebp = 0u;  // 0023AD89 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    Push(c, c.esi);  // 0023AD8D push esi
    Push(c, c.edi);  // 0023AD8E push edi
    W32(c.esp + 0x14u, c.ecx);  // 0023AD8F mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.ebp);  // 0023AD93 mov [esp+0x10], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_0023AE53;  // 0023AD97 jle 0x0023AE53
    c.ebx = c.eax + 0x38u;  // 0023AD9D lea ebx, [eax+0x38]
loc_0023ADA0:
    c.esi = R32(c.ebx);  // 0023ADA0 mov esi, [ebx]
    c.edi = R32(c.esi + 0x24u);  // 0023ADA2 mov edi, [esi+0x24]
    c.eax = c.esi + 0x24u;  // 0023ADA5 lea eax, [esi+0x24]
    c.edx = 0u;  // 0023ADA8 xor edx, edx
    if (c.edi != 0) goto loc_0023ADB9;  // 0023ADAC jnz 0x0023ADB9
    c.ecx = c.eax;  // 0023ADAE mov ecx, eax
loc_0023ADB0:
    c.ecx = c.ecx + 0x4u;  // 0023ADB0 add ecx, 0x04
    c.edx = c.edx + 1u;  // 0023ADB3 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_0023ADB0;  // 0023ADB7 jz 0x0023ADB0
loc_0023ADB9:
    c.ecx = R32(c.esi + c.edx * 4 + 0x24u);  // 0023ADB9 mov ecx, [esi+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0023ADBD mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_0023ADE5;  // 0023ADC2 jz 0x0023ADE5
    c.edx = 0u;  // 0023ADC4 xor edx, edx
    if (c.edi != 0) goto loc_0023ADD9;  // 0023ADC8 jnz 0x0023ADD9
    c.ecx = c.eax;  // 0023ADCA mov ecx, eax
    c.esp = c.esp;  // 0023ADCC lea esp, [esp]
loc_0023ADD0:
    c.ecx = c.ecx + 0x4u;  // 0023ADD0 add ecx, 0x04
    c.edx = c.edx + 1u;  // 0023ADD3 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_0023ADD0;  // 0023ADD7 jz 0x0023ADD0
loc_0023ADD9:
    c.edx = R32(c.esi + c.edx * 4 + 0x24u);  // 0023ADD9 mov edx, [esi+edx*4+0x24]
    c.ecx = R32(c.edx + 0x8u);  // 0023ADDD mov ecx, [edx+0x08]
    c.edx = R32(c.ecx + 0x10u);  // 0023ADE0 mov edx, [ecx+0x10]
    goto loc_0023ADE7;  // 0023ADE3 jmp 0x0023ADE7
loc_0023ADE5:
    c.edx = 0u;  // 0023ADE5 xor edx, edx
loc_0023ADE7:
    c.ecx = R32(c.esp + 0x1Cu);  // 0023ADE7 mov ecx, [esp+0x1C]
    c.ecx = c.ecx - R32(c.esp + 0x10u);  // 0023ADEB sub ecx, [esp+0x10]
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0023AE5D;  // 0023ADF1 jl 0x0023AE5D
    c.edx = 0u;  // 0023ADF3 xor edx, edx
    if (c.edi != 0) goto loc_0023AE09;  // 0023ADF7 jnz 0x0023AE09
    c.ecx = c.eax;  // 0023ADF9 mov ecx, eax
    goto loc_0023AE00;  // 0023ADFB jmp 0x0023AE00
loc_0023AE00:
    c.ecx = c.ecx + 0x4u;  // 0023AE00 add ecx, 0x04
    c.edx = c.edx + 1u;  // 0023AE03 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_0023AE00;  // 0023AE07 jz 0x0023AE00
loc_0023AE09:
    c.edx = R32(c.esi + c.edx * 4 + 0x24u);  // 0023AE09 mov edx, [esi+edx*4+0x24]
    c.ecx = R32(c.edx + 0x8u);  // 0023AE0D mov ecx, [edx+0x08]
    if (c.ecx == 0) goto loc_0023AE37;  // 0023AE12 jz 0x0023AE37
    c.ecx = 0u;  // 0023AE14 xor ecx, ecx
    if (c.edi != 0) goto loc_0023AE2B;  // 0023AE18 jnz 0x0023AE2B
    c.ebx = c.ebx;  // 0023AE1A lea ebx, [ebx]
loc_0023AE20:
    c.edx = R32(c.eax + 0x4u);  // 0023AE20 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023AE23 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023AE26 inc ecx
    if (c.edx == 0) goto loc_0023AE20;  // 0023AE29 jz 0x0023AE20
loc_0023AE2B:
    c.eax = R32(c.esi + c.ecx * 4 + 0x24u);  // 0023AE2B mov eax, [esi+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0023AE2F mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 0023AE32 mov eax, [ecx+0x10]
    goto loc_0023AE39;  // 0023AE35 jmp 0x0023AE39
loc_0023AE37:
    c.eax = 0u;  // 0023AE37 xor eax, eax
loc_0023AE39:
    c.esi = R32(c.esp + 0x10u);  // 0023AE39 mov esi, [esp+0x10]
    c.esi = c.esi + c.eax;  // 0023AE3D add esi, eax
    c.eax = R32(c.esp + 0x14u);  // 0023AE3F mov eax, [esp+0x14]
    c.ebp = c.ebp + 1u;  // 0023AE43 inc ebp
    c.ebx = c.ebx + 0x4u;  // 0023AE44 add ebx, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, c.esi);  // 0023AE49 mov [esp+0x10], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_0023ADA0;  // 0023AE4D jl 0x0023ADA0
loc_0023AE53:
    c.edi = Pop(c);  // 0023AE53 pop edi
    c.esi = Pop(c);  // 0023AE54 pop esi
    c.ebp = Pop(c);  // 0023AE55 pop ebp
    c.eax = 0u;  // 0023AE56 xor eax, eax
    c.ebx = Pop(c);  // 0023AE58 pop ebx
    c.esp = c.esp + 0x8u;  // 0023AE59 add esp, 0x08
    return Ret(c);  // 0023AE5C ret
loc_0023AE5D:
    c.edi = R32(c.esi + 0x24u);  // 0023AE5D mov edi, [esi+0x24]
    c.eax = c.esi + 0x24u;  // 0023AE60 lea eax, [esi+0x24]
    c.edx = 0u;  // 0023AE63 xor edx, edx
    if (c.edi != 0) goto loc_0023AE7B;  // 0023AE67 jnz 0x0023AE7B
    c.esp = c.esp;  // 0023AE69 lea esp, [esp]
loc_0023AE70:
    c.edi = R32(c.eax + 0x4u);  // 0023AE70 mov edi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023AE73 add eax, 0x04
    c.edx = c.edx + 1u;  // 0023AE76 inc edx
    if (c.edi == 0) goto loc_0023AE70;  // 0023AE79 jz 0x0023AE70
loc_0023AE7B:
    c.edx = R32(c.esi + c.edx * 4 + 0x24u);  // 0023AE7B mov edx, [esi+edx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 0023AE7F mov eax, [edx+0x08]
    c.edx = R32(c.eax + 0x10u);  // 0023AE82 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0023AE85 add eax, 0x10
    if (c.ecx >= c.edx) {  // 0023AE8A jb 0x0023AE8E
        c.ecx = 0u;  // 0023AE8C xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x4u);  // 0023AE8E mov edx, [eax+0x04]
    c.edi = Pop(c);  // 0023AE91 pop edi
    c.esi = Pop(c);  // 0023AE92 pop esi
    c.ecx = c.ecx + c.ecx * 2;  // 0023AE93 lea ecx, [ecx+ecx*2]
    c.eax = R32(c.edx + c.ecx * 4);  // 0023AE96 mov eax, [edx+ecx*4]
    c.ebp = Pop(c);  // 0023AE99 pop ebp
    c.ebx = Pop(c);  // 0023AE9A pop ebx
    c.esp = c.esp + 0x8u;  // 0023AE9B add esp, 0x08
    return Ret(c);  // 0023AE9E ret
}

// DObj_FindModelPart (0023AF00): (the object, the name) the model part found
void DObj_FindModelPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0023AF00 push ecx
    Push(c, c.ebx);  // 0023AF01 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0023AF02 mov ebx, [esp+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x2Eu)));  // 0023AF06 mov al, byte ptr [ebx+0x2E]
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 0023AF0B push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0023AF0C mov ebp, [esp+0x14]
    W32(c.esp + 0x8u, 0x0u);  // 0023AF10 mov dword ptr [esp+0x08], 0x00
    if (int8_t(ua) == 0) goto loc_0023AFD0;  // 0023AF18 jbe 0x0023AFD0
    Push(c, c.esi);  // 0023AF1E push esi
    c.ebx = c.ebx + 0x38u;  // 0023AF1F add ebx, 0x38
    Push(c, c.edi);  // 0023AF22 push edi
loc_0023AF23:
    c.edi = R32(c.ebx);  // 0023AF23 mov edi, [ebx]
    c.esi = R32(c.edi + 0x24u);  // 0023AF25 mov esi, [edi+0x24]
    c.eax = c.edi + 0x24u;  // 0023AF28 lea eax, [edi+0x24]
    c.edx = 0u;  // 0023AF2B xor edx, edx
    if (c.esi != 0) goto loc_0023AF3C;  // 0023AF2F jnz 0x0023AF3C
    c.ecx = c.eax;  // 0023AF31 mov ecx, eax
loc_0023AF33:
    c.ecx = c.ecx + 0x4u;  // 0023AF33 add ecx, 0x04
    c.edx = c.edx + 1u;  // 0023AF36 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_0023AF33;  // 0023AF3A jz 0x0023AF33
loc_0023AF3C:
    c.ecx = R32(c.edi + c.edx * 4 + 0x24u);  // 0023AF3C mov ecx, [edi+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0023AF40 mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_0023AF67;  // 0023AF45 jz 0x0023AF67
    c.ecx = 0u;  // 0023AF47 xor ecx, ecx
    if (c.esi != 0) goto loc_0023AF5B;  // 0023AF4B jnz 0x0023AF5B
    c.ecx = c.ecx;  // 0023AF4D lea ecx, [ecx]
loc_0023AF50:
    c.edx = R32(c.eax + 0x4u);  // 0023AF50 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023AF53 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023AF56 inc ecx
    if (c.edx == 0) goto loc_0023AF50;  // 0023AF59 jz 0x0023AF50
loc_0023AF5B:
    c.edx = R32(c.edi + c.ecx * 4 + 0x24u);  // 0023AF5B mov edx, [edi+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 0023AF5F mov eax, [edx+0x08]
    c.edi = R32(c.eax + 0x10u);  // 0023AF62 mov edi, [eax+0x10]
    goto loc_0023AF69;  // 0023AF65 jmp 0x0023AF69
loc_0023AF67:
    c.edi = 0u;  // 0023AF67 xor edi, edi
loc_0023AF69:
    c.edx = 0u;  // 0023AF69 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_0023AFB2;  // 0023AF6D jle 0x0023AFB2
loc_0023AF70:
    c.esi = R32(c.ebx);  // 0023AF70 mov esi, [ebx]
    c.eax = 0u;  // 0023AF72 xor eax, eax
    ua = R32(c.esi + 0x24u); ub = c.eax;
    c.ecx = c.esi + 0x24u;  // 0023AF77 lea ecx, [esi+0x24]
    if (ua != ub) goto loc_0023AF89;  // 0023AF7A jnz 0x0023AF89
    c.esp = c.esp;  // 0023AF7C lea esp, [esp]
loc_0023AF80:
    c.ecx = c.ecx + 0x4u;  // 0023AF80 add ecx, 0x04
    c.eax = c.eax + 1u;  // 0023AF83 inc eax
    if (R32(c.ecx) == 0x0u) goto loc_0023AF80;  // 0023AF87 jz 0x0023AF80
loc_0023AF89:
    c.eax = R32(c.esi + c.eax * 4 + 0x24u);  // 0023AF89 mov eax, [esi+eax*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 0023AF8D mov eax, [eax+0x08]
    c.esi = R32(c.eax + 0x8u);  // 0023AF90 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0023AF93 add eax, 0x08
    ua = c.edx; ub = c.esi;
    c.ecx = c.edx;  // 0023AF98 mov ecx, edx
    if (ua >= ub) {  // 0023AF9A jb 0x0023AF9E
        c.ecx = 0u;  // 0023AF9C xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 0023AF9E mov eax, [eax+0x04]
    c.ecx = c.ecx + c.ecx * 4;  // 0023AFA1 lea ecx, [ecx+ecx*4]
    c.ecx = c.eax + c.ecx * 8;  // 0023AFA4 lea ecx, [eax+ecx*8]
    W32(c.ebp, c.ecx);  // 0023AFA7 mov [ebp], ecx
    c.edx = c.edx + 1u;  // 0023AFAA inc edx
    c.ebp = c.ebp + 0x4u;  // 0023AFAB add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_0023AF70;  // 0023AFB0 jl 0x0023AF70
loc_0023AFB2:
    c.edx = R32(c.esp + 0x18u);  // 0023AFB2 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x10u);  // 0023AFB6 mov eax, [esp+0x10]
    c.ecx = uint32_t(R8(c.edx + 0x2Eu));  // 0023AFBA movzx ecx, byte ptr [edx+0x2E]
    c.eax = c.eax + 1u;  // 0023AFBE inc eax
    c.ebx = c.ebx + 0x4u;  // 0023AFBF add ebx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0023AFC4 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0023AF23;  // 0023AFC8 jl 0x0023AF23
    c.edi = Pop(c);  // 0023AFCE pop edi
    c.esi = Pop(c);  // 0023AFCF pop esi
loc_0023AFD0:
    c.ebp = Pop(c);  // 0023AFD0 pop ebp
    c.ebx = Pop(c);  // 0023AFD1 pop ebx
    c.ecx = Pop(c);  // 0023AFD2 pop ecx
    return Ret(c);  // 0023AFD3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0023AD30) { decomp::DObj_AnyModelHasNotify(ctx); }
DECOMP_FUNC(0023AD80) { decomp::DObj_CountModelBones(ctx); }
DECOMP_FUNC(0023AF00) { decomp::DObj_FindModelPart(ctx); }
