// sound / snd, agent 3 round 18: small functions (0x293350, 0x293380, 0x2933B0, 0x2933E0, 0x2AD900, 0x2AD940, 0x2AE180,
// 0x2CEA40).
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

// SND_ForEachVoiceCall24 (00293350): (ebx the list; ret 4) each voice's +0x24 called
void SND_ForEachVoiceCall24(X86Context& c) {
    c.eax = R32(c.ebx);  // 00293350 mov eax, [ebx]
    Push(c, c.ebp);  // 00293352 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00293353 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00293357 push esi
    c.esi = 0u;  // 00293358 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00293375;  // 0029335C jbe 0x00293375
    Push(c, c.edi);  // 0029335E push edi
    c.edi = c.ebx + 0x4u;  // 0029335F lea edi, [ebx+0x04]
loc_00293362:
    c.ecx = R32(c.edi);  // 00293362 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00293364 mov eax, [ecx]
    Push(c, c.ebp);  // 00293366 push ebp
    CallAt(c, R32(c.eax + 0x24u), 0x0029336A);  // 00293367 call [eax+0x24]
    c.eax = R32(c.ebx);  // 0029336A mov eax, [ebx]
    c.esi = c.esi + 1u;  // 0029336C inc esi
    c.edi = c.edi + 0x4u;  // 0029336D add edi, 0x04
    if (c.esi < c.eax) goto loc_00293362;  // 00293372 jb 0x00293362
    c.edi = Pop(c);  // 00293374 pop edi
loc_00293375:
    c.esi = Pop(c);  // 00293375 pop esi
    c.ebp = Pop(c);  // 00293376 pop ebp
    return Ret(c, 0x4);  // 00293377 ret 0x04
}

// SND_ForEachVoiceCall0C (00293380): (ebx the list) each voice's +0xC called
void SND_ForEachVoiceCall0C(X86Context& c) {
    c.eax = R32(c.ebx);  // 00293380 mov eax, [ebx]
    Push(c, c.esi);  // 00293382 push esi
    c.esi = 0u;  // 00293383 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_002933A2;  // 00293387 jbe 0x002933A2
    Push(c, c.edi);  // 00293389 push edi
    c.edi = c.ebx + 0x4u;  // 0029338A lea edi, [ebx+0x04]
    c.ecx = c.ecx;  // 0029338D lea ecx, [ecx]
loc_00293390:
    c.ecx = R32(c.edi);  // 00293390 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00293392 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xCu), 0x00293397);  // 00293394 call [eax+0x0C]
    c.eax = R32(c.ebx);  // 00293397 mov eax, [ebx]
    c.esi = c.esi + 1u;  // 00293399 inc esi
    c.edi = c.edi + 0x4u;  // 0029339A add edi, 0x04
    if (c.esi < c.eax) goto loc_00293390;  // 0029339F jb 0x00293390
    c.edi = Pop(c);  // 002933A1 pop edi
loc_002933A2:
    c.esi = Pop(c);  // 002933A2 pop esi
    return Ret(c);  // 002933A3 ret
}

// SND_ForEachVoiceCall14 (002933B0): (ebx the list; ret 4) each voice's +0x14 called
void SND_ForEachVoiceCall14(X86Context& c) {
    c.eax = R32(c.ebx);  // 002933B0 mov eax, [ebx]
    Push(c, c.esi);  // 002933B2 push esi
    c.esi = 0u;  // 002933B3 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_002933D6;  // 002933B7 jbe 0x002933D6
    Push(c, c.ebp);  // 002933B9 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002933BA mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 002933BE push edi
    c.edi = c.ebx + 0x4u;  // 002933BF lea edi, [ebx+0x04]
loc_002933C2:
    c.ecx = R32(c.edi);  // 002933C2 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 002933C4 mov eax, [ecx]
    Push(c, c.ebp);  // 002933C6 push ebp
    CallAt(c, R32(c.eax + 0x14u), 0x002933CA);  // 002933C7 call [eax+0x14]
    c.eax = R32(c.ebx);  // 002933CA mov eax, [ebx]
    c.esi = c.esi + 1u;  // 002933CC inc esi
    c.edi = c.edi + 0x4u;  // 002933CD add edi, 0x04
    if (c.esi < c.eax) goto loc_002933C2;  // 002933D2 jb 0x002933C2
    c.edi = Pop(c);  // 002933D4 pop edi
    c.ebp = Pop(c);  // 002933D5 pop ebp
loc_002933D6:
    c.esi = Pop(c);  // 002933D6 pop esi
    return Ret(c, 0x4);  // 002933D7 ret 0x04
}

// SND_ForEachVoiceCall08 (002933E0): (ebx the list; ret 8) each voice's +8 called
void SND_ForEachVoiceCall08(X86Context& c) {
    c.eax = R32(c.ebx);  // 002933E0 mov eax, [ebx]
    Push(c, c.esi);  // 002933E2 push esi
    c.esi = 0u;  // 002933E3 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0029340B;  // 002933E7 jbe 0x0029340B
    Push(c, c.ebp);  // 002933E9 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002933EA mov ebp, [esp+0x10]
    Push(c, c.edi);  // 002933EE push edi
    c.edi = c.ebx + 0x4u;  // 002933EF lea edi, [ebx+0x04]
loc_002933F2:
    c.ecx = R32(c.edi);  // 002933F2 mov ecx, [edi]
    c.edx = R32(c.esp + 0x10u);  // 002933F4 mov edx, [esp+0x10]
    c.eax = R32(c.ecx);  // 002933F8 mov eax, [ecx]
    Push(c, c.ebp);  // 002933FA push ebp
    Push(c, c.edx);  // 002933FB push edx
    CallAt(c, R32(c.eax + 0x8u), 0x002933FF);  // 002933FC call [eax+0x08]
    c.eax = R32(c.ebx);  // 002933FF mov eax, [ebx]
    c.esi = c.esi + 1u;  // 00293401 inc esi
    c.edi = c.edi + 0x4u;  // 00293402 add edi, 0x04
    if (c.esi < c.eax) goto loc_002933F2;  // 00293407 jb 0x002933F2
    c.edi = Pop(c);  // 00293409 pop edi
    c.ebp = Pop(c);  // 0029340A pop ebp
loc_0029340B:
    c.esi = Pop(c);  // 0029340B pop esi
    return Ret(c, 0x8);  // 0029340C ret 0x08
}

// SND_GetOutputMode (002AD900): the sound output mode (0xC34F0) as 1, 2 or 3
void SND_GetOutputMode(X86Context& c) {
    CallAt(c, 0x000C34F0, 0x002AD905);  // 002AD900 call 0x000C34F0
    c.eax = c.eax - 1u;  // 002AD905 dec eax
    if (c.eax > 0x3u) goto loc_002AD924;  // 002AD909 jnbe 0x002AD924
    switch (R32(c.eax * 4 + 0x2AD92Cu)) {  // 002AD90B jmp [eax*4+0x2AD92C]
    case 0x2AD929u: goto loc_002AD929;
    case 0x2AD912u: goto loc_002AD912;
    case 0x2AD91Eu: goto loc_002AD91E;
    case 0x2AD918u: goto loc_002AD918;
    default: return Jump(c, R32(c.eax * 4 + 0x2AD92Cu));
    }
loc_002AD912:
    c.eax = 0x1u;  // 002AD912 mov eax, 0x01
    return Ret(c);  // 002AD917 ret
loc_002AD918:
    c.eax = 0x2u;  // 002AD918 mov eax, 0x02
    return Ret(c);  // 002AD91D ret
loc_002AD91E:
    c.eax = 0x3u;  // 002AD91E mov eax, 0x03
    return Ret(c);  // 002AD923 ret
loc_002AD924:
    CallAt(c, 0x00042460, 0x002AD929);  // 002AD924 call 0x00042460
loc_002AD929:
    c.eax = 0u;  // 002AD929 xor eax, eax
    return Ret(c);  // 002AD92B ret
}

// SND_FindAlias (002AE180): (edx the table) the matching 12-byte entry, else an error (0x42460)
void SND_FindAlias(X86Context& c) {
    c.eax = 0u;  // 002AE180 xor eax, eax
    c.ecx = c.edx + 0x4u;  // 002AE182 lea ecx, [edx+0x04]
loc_002AE185:
    if (R32(c.ecx) != 0xFFFFFFFFu) {  // 002AE188 jz 0x002AE19B
        c.eax = c.eax + 1u;  // 002AE18A inc eax
        c.ecx = c.ecx + 0xCu;  // 002AE18B add ecx, 0x0C
        if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002AE185;  // 002AE191 jl 0x002AE185
        CallAt(c, 0x00042460, 0x002AE198);  // 002AE193 call 0x00042460
        c.eax = 0u;  // 002AE198 xor eax, eax
        return Ret(c);  // 002AE19A ret
    }
    c.eax = c.eax + c.eax * 2;  // 002AE19B lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4 + 0x4u;  // 002AE19E lea eax, [edx+eax*4+0x04]
    return Ret(c);  // 002AE1A2 ret
}

// SND_StopEntityVoices (002CEA40): (ecx the list; the entity) the entity's voices stopped (0x2CE760)
void SND_StopEntityVoices(X86Context& c) {
    Push(c, c.ebp);  // 002CEA40 push ebp
    Push(c, c.edi);  // 002CEA41 push edi
    c.edi = c.ecx;  // 002CEA42 mov edi, ecx
    c.eax = R32(c.edi + 0x8u);  // 002CEA44 mov eax, [edi+0x08]
    c.ebp = 0u;  // 002CEA47 xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_002CEABD;  // 002CEA4B jle 0x002CEABD
    Push(c, c.ebx);  // 002CEA4D push ebx
    Push(c, c.esi);  // 002CEA4E push esi
    c.ebx = 0u;  // 002CEA4F xor ebx, ebx
    c.esi = c.edi + 0xCu;  // 002CEA51 lea esi, [edi+0x0C]
loc_002CEA54:
    c.eax = R32(c.esp + 0x14u);  // 002CEA54 mov eax, [esp+0x14]
    if (R32(c.esi + 0x20u) != c.eax) goto loc_002CEAA7;  // 002CEA5B jnz 0x002CEAA7
    Push(c, 0x0u);  // 002CEA5D push 0x00
    Push(c, c.esi);  // 002CEA5F push esi
    CallAt(c, 0x002CE760, 0x002CEA65);  // 002CEA60 call 0x002CE760
    c.eax = R32(c.edi + 0x8u);  // 002CEA65 mov eax, [edi+0x08]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_002CEA8F;  // 002CEA6B jle 0x002CEA8F
    if (int32_t(c.ebp) >= int32_t(c.eax)) goto loc_002CEA8F;  // 002CEA6F jnl 0x002CEA8F
    c.eax = c.eax - 1u;  // 002CEA71 dec eax
    c.ecx = 0u;  // 002CEA72 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002CEA76 setle cl
    c.ecx = c.ecx - 1u;  // 002CEA79 dec ecx
    c.eax = c.eax & c.ecx;  // 002CEA7A and eax, ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x84u));  // 002CEA7C imul eax, eax, 0x84
    c.ecx = c.eax + c.edi * 1 + 0xCu;  // 002CEA82 lea ecx, [eax+edi*1+0x0C]
    c.eax = c.ebx + c.edi * 1 + 0xCu;  // 002CEA86 lea eax, [ebx+edi*1+0x0C]
    CallAt(c, 0x0001F740, 0x002CEA8F);  // 002CEA8A call 0x0001F740
loc_002CEA8F:
    c.eax = R32(c.edi + 0x8u);  // 002CEA8F mov eax, [edi+0x08]
    if (c.eax != 0) {  // 002CEA94 jz 0x002CEA9A
        c.eax = c.eax - 1u;  // 002CEA96 dec eax
        W32(c.edi + 0x8u, c.eax);  // 002CEA97 mov [edi+0x08], eax
    }
    c.ebp = c.ebp - 1u;  // 002CEA9A dec ebp
    c.ebx = c.ebx - 0x84u;  // 002CEA9B sub ebx, 0x84
    c.esi = c.esi - 0x84u;  // 002CEAA1 sub esi, 0x84
loc_002CEAA7:
    c.eax = R32(c.edi + 0x8u);  // 002CEAA7 mov eax, [edi+0x08]
    c.ebp = c.ebp + 1u;  // 002CEAAA inc ebp
    c.ebx = c.ebx + 0x84u;  // 002CEAAB add ebx, 0x84
    c.esi = c.esi + 0x84u;  // 002CEAB1 add esi, 0x84
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002CEA54;  // 002CEAB9 jl 0x002CEA54
    c.esi = Pop(c);  // 002CEABB pop esi
    c.ebx = Pop(c);  // 002CEABC pop ebx
loc_002CEABD:
    c.edi = Pop(c);  // 002CEABD pop edi
    c.ebp = Pop(c);  // 002CEABE pop ebp
    return Ret(c, 0x4);  // 002CEABF ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00293350) { decomp::SND_ForEachVoiceCall24(ctx); }
DECOMP_FUNC(00293380) { decomp::SND_ForEachVoiceCall0C(ctx); }
DECOMP_FUNC(002933B0) { decomp::SND_ForEachVoiceCall14(ctx); }
DECOMP_FUNC(002933E0) { decomp::SND_ForEachVoiceCall08(ctx); }
DECOMP_FUNC(002AD900) { decomp::SND_GetOutputMode(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// SND_SetOutputMode (002AD940): (eax the mode) set (0xC3500)
static void SND_SetOutputMode(X86Context& c) {
    if (c.eax > 0x3u) goto loc_002AD975;  // 002AD943 jnbe 0x002AD975
    switch (R32(c.eax * 4 + 0x2AD978u)) {  // 002AD945 jmp [eax*4+0x2AD978]
    case 0x2AD94Cu: goto loc_002AD94C;
    case 0x2AD957u: goto loc_002AD957;
    case 0x2AD962u: goto loc_002AD962;
    case 0x2AD96Du: goto loc_002AD96D;
    default: return Jump(c, R32(c.eax * 4 + 0x2AD978u));
    }
loc_002AD94C:
    Push(c, 0x1u);  // 002AD94C push 0x01
    CallAt(c, 0x000C3500, 0x002AD953);  // 002AD94E call 0x000C3500
    c.esp = c.esp + 0x4u;  // 002AD953 add esp, 0x04
    return Ret(c);  // 002AD956 ret
loc_002AD957:
    Push(c, 0x2u);  // 002AD957 push 0x02
    CallAt(c, 0x000C3500, 0x002AD95E);  // 002AD959 call 0x000C3500
    c.esp = c.esp + 0x4u;  // 002AD95E add esp, 0x04
    return Ret(c);  // 002AD961 ret
loc_002AD962:
    Push(c, 0x4u);  // 002AD962 push 0x04
    CallAt(c, 0x000C3500, 0x002AD969);  // 002AD964 call 0x000C3500
    c.esp = c.esp + 0x4u;  // 002AD969 add esp, 0x04
    return Ret(c);  // 002AD96C ret
loc_002AD96D:
    Push(c, 0x3u);  // 002AD96D push 0x03
    CallAt(c, 0x000C3500, 0x002AD974);  // 002AD96F call 0x000C3500
    c.ecx = Pop(c);  // 002AD974 pop ecx
loc_002AD975:
    return Ret(c);  // 002AD975 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AD940) { decomp::exact::SND_SetOutputMode(ctx); }
DECOMP_FUNC(002AE180) { decomp::SND_FindAlias(ctx); }
DECOMP_FUNC(002CEA40) { decomp::SND_StopEntityVoices(ctx); }
