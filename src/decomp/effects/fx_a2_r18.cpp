// agent 2, round 18: the effects and particle library's small functions (pools, allocator wrappers, effect stages,
// type tags and sizes), drafted by tools/decomp/draft.py and reviewed against the game's listing, register for
// register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r18.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FxSystems_Free (00094180): (): the systems block ([0x909908]) freed when there is one (FxSystems_FreeBlock 0x9d0e0,
// then the allocator [0x8bb760]'s +8), and bit 0 of [0x909944] cleared
void FxSystems_Free(X86Context& c) {
    c.ecx = R32(0x909908u);  // 00094180 mov ecx, [0x00909908]
    if (c.ecx != 0) {  // 00094188 jz 0x000941A1
        CallAt(c, 0x0009D0E0, 0x0009418F);  // 0009418A call 0x0009D0E0
        c.ecx = R32(0x8BB760u);  // 0009418F mov ecx, [0x008BB760]
        c.edx = R32(0x909908u);  // 00094195 mov edx, [0x00909908]
        c.eax = R32(c.ecx);  // 0009419B mov eax, [ecx]
        Push(c, c.edx);  // 0009419D push edx
        CallAt(c, R32(c.eax + 0x8u), 0x000941A1);  // 0009419E call [eax+0x08]
    }
    W32(0x909944u, R32(0x909944u) & 0xFFFFFFFEu);  // 000941A1 and dword ptr [0x00909944], 0xFFFFFFFE
    return Ret(c);  // 000941A8 ret
}

// FxSystem_AddEmitterSlot (00094840): (e), this in ecx: when the first word is 0 and fewer than 120 entries are held
// (+0x1e4), e appended to the entries (+4) and 1 returned; else 0 (ret 4)
void FxSystem_AddEmitterSlot(X86Context& c) {
    if (R32(c.ecx) == 0x0u) {  // 00094843 jnz 0x00094850
        c.eax = R32(c.ecx + 0x1E4u);  // 00094845 mov eax, [ecx+0x1E4]
        if (c.eax != 0x78u) goto loc_00094855;  // 0009484E jnz 0x00094855
    }
    c.eax = 0u;  // 00094850 xor eax, eax
    return Ret(c, 0x4);  // 00094852 ret 0x04
loc_00094855:
    c.edx = R32(c.esp + 0x4u);  // 00094855 mov edx, [esp+0x04]
    W32(c.ecx + c.eax * 4 + 0x4u, c.edx);  // 00094859 mov [ecx+eax*4+0x04], edx
    W32(c.ecx + 0x1E4u, R32(c.ecx + 0x1E4u) + 1u);  // 0009485D inc [ecx+0x1E4]
    c.eax = 0x1u;  // 00094863 mov eax, 0x01
    return Ret(c, 0x4);  // 00094868 ret 0x04
}

// FxSystemPool_IsExhausted (00094870): (): 1 when the system pool's ([0x909994]) +8 equals its +0xc, else 0
void FxSystemPool_IsExhausted(X86Context& c) {
    c.ecx = R32(0x909994u);  // 00094870 mov ecx, [0x00909994]
    c.eax = R32(c.ecx + 0x8u);  // 00094876 mov eax, [ecx+0x08]
    c.eax = c.eax - R32(c.ecx + 0xCu);  // 00094879 sub eax, [ecx+0x0C]
    const bool cf = c.eax != 0;  // the carry of neg
    c.eax = 0u - c.eax;  // 0009487C neg eax
    c.eax = cf ? 0xFFFFFFFFu : 0u;  // 0009487E sbb eax, eax
    c.eax = c.eax + 1u;  // 00094880 inc eax
    return Ret(c);  // 00094881 ret
}

// FxSystemPool_GetLimit (000948C0): (): the system pool's ([0x909994]) +0xc plus [0x909b8c]
void FxSystemPool_GetLimit(X86Context& c) {
    c.eax = R32(0x909994u);  // 000948C0 mov eax, [0x00909994]
    c.eax = R32(c.eax + 0xCu);  // 000948C5 mov eax, [eax+0x0C]
    c.eax = c.eax + R32(0x909B8Cu);  // 000948C8 add eax, [0x00909B8C]
    return Ret(c);  // 000948CE ret
}

// FxSystem_MarkEffect (000948D0): this in ecx: when the system has an effect (+0x48) whose +0xc0 is 0, a tail jump to
// FxEffect_SetFlagC0 (0x96430) on it
void FxSystem_MarkEffect(X86Context& c) {
    c.ecx = R32(c.ecx + 0x48u);  // 000948D0 mov ecx, [ecx+0x48]
    if (c.ecx == 0) goto loc_000948E6;  // 000948D5 jz 0x000948E6
    c.eax = R32(c.ecx + 0xC0u);  // 000948D7 mov eax, [ecx+0xC0]
    if (c.eax != 0) goto loc_000948E6;  // 000948DF jnz 0x000948E6
    return Jump(c, 0x00096430);  // 000948E1 jmp 0x00096430
loc_000948E6:
    return Ret(c);  // 000948E6 ret
}

// FxSystem_SumEmitterC0 (000948F0): this in ecx: the sum of +0xc0 over the system's emitters (+0x54, count the word
// +0x5a; null ones skipped)
void FxSystem_SumEmitterC0(X86Context& c) {
    c.edx = R32(c.ecx + 0x54u);  // 000948F0 mov edx, [ecx+0x54]
    Push(c, c.esi);  // 000948F3 push esi
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x5Au)))));  // 000948F4 movsx esi, word ptr [ecx+0x5A]
    c.ecx = c.edx;  // 000948F8 mov ecx, edx
    c.esi = c.ecx + c.esi * 4;  // 000948FA lea esi, [ecx+esi*4]
    c.eax = 0u;  // 000948FD xor eax, eax
    if (c.edx == c.esi) goto loc_00094916;  // 00094901 jz 0x00094916
loc_00094903:
    c.ecx = R32(c.edx);  // 00094903 mov ecx, [edx]
    if (c.ecx != 0) {  // 00094907 jz 0x0009490F
        c.eax = c.eax + R32(c.ecx + 0xC0u);  // 00094909 add eax, [ecx+0xC0]
    }
    c.edx = c.edx + 0x4u;  // 0009490F add edx, 0x04
    if (c.edx != c.esi) goto loc_00094903;  // 00094914 jnz 0x00094903
loc_00094916:
    c.esi = Pop(c);  // 00094916 pop esi
    return Ret(c);  // 00094917 ret
}

// FxSystem_GetParamValue (00094940): (i), this in ecx: the float +8 of parameter i (12 bytes each at +0x5c) on the
// x87 stack (ret 4)
void FxSystem_GetParamValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00094940 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx + 0x5Cu);  // 00094944 mov ecx, [ecx+0x5C]
    c.eax = c.eax + c.eax * 2;  // 00094947 lea eax, [eax+eax*2]
    x87_push(c, double(F(c.ecx + c.eax * 4u + 0x8u)));  // 0009494A fld [ecx+eax*4+0x08]
    return Ret(c, 0x4);  // 0009494E ret 0x04
}

// FxSystem_SetEmittersOrigin (00094A80): (origin), this in ecx: FxEmitter_SetOrigin (0x97340) on each emitter of the
// system that is there (ret 4)
void FxSystem_SetEmittersOrigin(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x5Au)))));  // 00094A80 movsx eax, word ptr [ecx+0x5A]
    Push(c, c.esi);  // 00094A84 push esi
    c.esi = R32(c.ecx + 0x54u);  // 00094A85 mov esi, [ecx+0x54]
    c.ecx = c.esi;  // 00094A88 mov ecx, esi
    Push(c, c.edi);  // 00094A8A push edi
    c.edi = c.ecx + c.eax * 4;  // 00094A8B lea edi, [ecx+eax*4]
    if (c.esi == c.edi) goto loc_00094AAB;  // 00094A90 jz 0x00094AAB
    Push(c, c.ebx);  // 00094A92 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00094A93 mov ebx, [esp+0x10]
loc_00094A97:
    c.ecx = R32(c.esi);  // 00094A97 mov ecx, [esi]
    if (c.ecx != 0) {  // 00094A9B jz 0x00094AA3
        Push(c, c.ebx);  // 00094A9D push ebx
        CallAt(c, 0x00097340, 0x00094AA3);  // 00094A9E call 0x00097340
    }
    c.esi = c.esi + 0x4u;  // 00094AA3 add esi, 0x04
    if (c.esi != c.edi) goto loc_00094A97;  // 00094AA8 jnz 0x00094A97
    c.ebx = Pop(c);  // 00094AAA pop ebx
loc_00094AAB:
    c.edi = Pop(c);  // 00094AAB pop edi
    c.esi = Pop(c);  // 00094AAC pop esi
    return Ret(c, 0x4);  // 00094AAD ret 0x04
}

// FxSystem_Kill (00095190): (quiet), this in ecx: bit 2 of the word +0x4e set when quiet, the system destroyed
// (FxSystem_Destroy 0x94ad0); returns 1 (ret 4)
void FxSystem_Kill(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00095190 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00095196 jz 0x000951A4
        SetLow16(c.eax, uint32_t(R16(c.ecx + 0x4Eu)));  // 00095198 mov ax, word ptr [ecx+0x4E]
        SetLow16(c.eax, (c.eax & 0xFFFF) | 0x4u);  // 0009519C or ax, 0x04
        W16(c.ecx + 0x4Eu, uint16_t((c.eax & 0xFFFF)));  // 000951A0 mov word ptr [ecx+0x4E], ax
    }
    CallAt(c, 0x00094AD0, 0x000951A9);  // 000951A4 call 0x00094AD0
    c.eax = 0x1u;  // 000951A9 mov eax, 0x01
    return Ret(c, 0x4);  // 000951AE ret 0x04
}

// FxSystemPool_Free (00095640): (): the system pool ([0x909994]) destroyed (FxSystemPool_Destroy 0x95f80) and freed
// (the allocator's +8) when there is one
void FxSystemPool_Free(X86Context& c) {
    c.ecx = R32(0x909994u);  // 00095640 mov ecx, [0x00909994]
    if (c.ecx != 0) {  // 00095648 jz 0x00095661
        CallAt(c, 0x00095F80, 0x0009564F);  // 0009564A call 0x00095F80
        c.ecx = R32(0x8BB760u);  // 0009564F mov ecx, [0x008BB760]
        c.edx = R32(0x909994u);  // 00095655 mov edx, [0x00909994]
        c.eax = R32(c.ecx);  // 0009565B mov eax, [ecx]
        Push(c, c.edx);  // 0009565D push edx
        CallAt(c, R32(c.eax + 0x8u), 0x00095661);  // 0009565E call [eax+0x08]
    }
    return Ret(c);  // 00095661 ret
}

// apsPtrArray_InitCopy (00095A00): (n, src), this in ecx: an array of n words allocated (the allocator's +4 with
// align 4, its settings [0x8bb764] and [0x909948] set to -1 and 1 for the call) and the n words of src copied in, the
// count and capacity words (+6, +4) set to n; both 0 when the allocation failed; returns this (ret 8)
void apsPtrArray_InitCopy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00095A00 push ebx
    c.ebx = R32(0x8BB764u);  // 00095A01 mov ebx, [0x008BB764]
    Push(c, c.ebp);  // 00095A07 push ebp
    c.ebp = R32(0x909948u);  // 00095A08 mov ebp, [0x00909948]
    Push(c, c.esi);  // 00095A0E push esi
    Push(c, c.edi);  // 00095A0F push edi
    c.edi = R32(c.esp + 0x14u);  // 00095A10 mov edi, [esp+0x14]
    c.esi = c.ecx;  // 00095A14 mov esi, ecx
    c.ecx = R32(0x8BB760u);  // 00095A16 mov ecx, [0x008BB760]
    Push(c, 0x4u);  // 00095A1C push 0x04
    c.edx = c.edi * 4;  // 00095A1E lea edx, [edi*4]
    W32(0x8BB764u, 0xFFFFFFFFu);  // 00095A25 mov dword ptr [0x008BB764], 0xFFFFFFFF
    W32(0x909948u, 0x1u);  // 00095A2F mov dword ptr [0x00909948], 0x01
    c.eax = R32(c.ecx);  // 00095A39 mov eax, [ecx]
    Push(c, c.edx);  // 00095A3B push edx
    CallAt(c, R32(c.eax + 0x4u), 0x00095A3F);  // 00095A3C call [eax+0x04]
    c.ecx = 0u;  // 00095A3F xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(0x909948u, c.ebp);  // 00095A43 mov [0x00909948], ebp
    W32(0x8BB764u, c.ebx);  // 00095A49 mov [0x008BB764], ebx
    W32(c.esi, c.eax);  // 00095A4F mov [esi], eax
    if (ua == ub) goto loc_00095A7F;  // 00095A51 jz 0x00095A7F
    c.eax = 0u;  // 00095A53 xor eax, eax
    ua = (c.edi & 0xFFFF); ub = (c.ecx & 0xFFFF);
    W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 00095A58 mov word ptr [esi+0x06], di
    W16(c.esi + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 00095A5C mov word ptr [esi+0x04], di
    if (int16_t(ua) <= int16_t(ub)) goto loc_00095A87;  // 00095A60 jle 0x00095A87
    c.ecx = R32(c.esp + 0x18u);  // 00095A62 mov ecx, [esp+0x18]
loc_00095A66:
    c.edx = R32(c.esi);  // 00095A66 mov edx, [esi]
    c.edi = R32(c.ecx);  // 00095A68 mov edi, [ecx]
    W32(c.edx + c.eax * 4, c.edi);  // 00095A6A mov [edx+eax*4], edi
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00095A6D movsx edx, word ptr [esi+0x06]
    c.eax = c.eax + 1u;  // 00095A71 inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00095A66;  // 00095A74 jl 0x00095A66
    c.edi = Pop(c);  // 00095A76 pop edi
    c.eax = c.esi;  // 00095A77 mov eax, esi
    c.esi = Pop(c);  // 00095A79 pop esi
    c.ebp = Pop(c);  // 00095A7A pop ebp
    c.ebx = Pop(c);  // 00095A7B pop ebx
    return Ret(c, 0x8);  // 00095A7C ret 0x08
loc_00095A7F:
    W16(c.esi + 0x6u, uint16_t((c.ecx & 0xFFFF)));  // 00095A7F mov word ptr [esi+0x06], cx
    W16(c.esi + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 00095A83 mov word ptr [esi+0x04], cx
loc_00095A87:
    c.edi = Pop(c);  // 00095A87 pop edi
    c.eax = c.esi;  // 00095A88 mov eax, esi
    c.esi = Pop(c);  // 00095A8A pop esi
    c.ebp = Pop(c);  // 00095A8B pop ebp
    c.ebx = Pop(c);  // 00095A8C pop ebx
    return Ret(c, 0x8);  // 00095A8D ret 0x08
}

// FxEffectDef_SetElementFloat (00096440): (i, value), this in ecx: the float +4 of element i (0x3c bytes each at
// +0x50) set (ret 8)
void FxEffectDef_SetElementFloat(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00096440 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx + 0x50u);  // 00096444 mov ecx, [ecx+0x50]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Cu));  // 00096447 imul eax, eax, 0x3C
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0009644A movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + c.ecx * 1 + 0x4u, c.xmm[0].u[0]);  // 00096450 movss [eax+ecx*1+0x04], xmm0
    return Ret(c, 0x8);  // 00096456 ret 0x08
}

// FxEffectDef_SetElementFlag2 (00096480): (i, on), this in ecx: bit 1 of element i's +0xc set when on, else cleared
// (ret 8)
void FxEffectDef_SetElementFlag2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00096480 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x50u);  // 00096484 mov edx, [ecx+0x50]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Cu));  // 00096487 imul eax, eax, 0x3C
    c.ecx = R32(c.esp + 0x8u);  // 0009648A mov ecx, [esp+0x08]
    c.eax = c.eax + c.edx;  // 0009648E add eax, edx
    c.edx = R32(c.eax + 0xCu);  // 00096490 mov edx, [eax+0x0C]
    const bool cf = c.ecx != 0;  // the carry of neg
    c.ecx = 0u - c.ecx;  // 00096493 neg ecx
    c.ecx = cf ? 0xFFFFFFFFu : 0u;  // 00096495 sbb ecx, ecx
    c.ecx = c.ecx & 0x2u;  // 00096497 and ecx, 0x02
    c.edx = c.edx & 0xFFFFFFFDu;  // 0009649A and edx, 0xFFFFFFFD
    c.ecx = c.ecx | c.edx;  // 0009649D or ecx, edx
    W32(c.eax + 0xCu, c.ecx);  // 0009649F mov [eax+0x0C], ecx
    return Ret(c, 0x8);  // 000964A2 ret 0x08
}

// FxEffectDef_SetElementFlag1 (00096570): (i, on), this in ecx: bit 0 of element i's +0xc set when on, else cleared
// (ret 8)
void FxEffectDef_SetElementFlag1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00096570 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x50u);  // 00096574 mov edx, [ecx+0x50]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Cu));  // 00096577 imul eax, eax, 0x3C
    c.eax = c.eax + c.edx;  // 0009657A add eax, edx
    c.edx = R32(c.esp + 0x8u);  // 0009657C mov edx, [esp+0x08]
    c.ecx = 0u;  // 00096580 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0xCu);  // 00096584 mov edx, [eax+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00096587 setnz cl
    c.edx = c.edx & 0xFFFFFFFEu;  // 0009658A and edx, 0xFFFFFFFE
    c.ecx = c.ecx | c.edx;  // 0009658D or ecx, edx
    W32(c.eax + 0xCu, c.ecx);  // 0009658F mov [eax+0x0C], ecx
    return Ret(c, 0x8);  // 00096592 ret 0x08
}

// FxEffect_GetDataSize (000965C0): (arg), this in ecx: the effect's data size: 0xd0 plus 0x3c per stage (+0x50, count
// the word +0x56) plus each stage's object's size (+0x10, vtable +0x18) and element list's size (+0x14,
// FxElementList_GetDataSize 0x9ca30), plus 0x2c per emitter (the word +0x5e) (ret 4)
void FxEffect_GetDataSize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000965C0 push ecx
    Push(c, c.ebx);  // 000965C1 push ebx
    c.eax = c.ecx;  // 000965C2 mov eax, ecx
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x56u)))));  // 000965C4 movsx ebx, word ptr [eax+0x56]
    Push(c, c.esi);  // 000965C8 push esi
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x3Cu));  // 000965C9 imul ebx, ebx, 0x3C
    c.esi = R32(c.eax + 0x50u);  // 000965CC mov esi, [eax+0x50]
    Push(c, c.edi);  // 000965CF push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x56u)))));  // 000965D0 movsx edi, word ptr [eax+0x56]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3Cu));  // 000965D4 imul edi, edi, 0x3C
    c.edx = c.esi;  // 000965D7 mov edx, esi
    c.ebx = c.ebx + c.edx;  // 000965D9 add ebx, edx
    c.edi = c.edi + 0xD0u;  // 000965DB add edi, 0xD0
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0xCu, c.eax);  // 000965E3 mov [esp+0x0C], eax
    if (ua == ub) goto loc_0009661E;  // 000965E7 jz 0x0009661E
    Push(c, c.ebp);  // 000965E9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000965EA mov ebp, [esp+0x18]
    c.edi = c.edi;  // 000965EE mov edi, edi
loc_000965F0:
    c.ecx = R32(c.esi + 0x10u);  // 000965F0 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 000965F5 jz 0x00096603
        c.eax = R32(c.ecx);  // 000965F7 mov eax, [ecx]
        Push(c, c.ebp);  // 000965F9 push ebp
        CallAt(c, R32(c.eax + 0x18u), 0x000965FD);  // 000965FA call [eax+0x18]
        c.edi = c.edi + c.eax;  // 000965FD add edi, eax
        c.eax = R32(c.esp + 0x10u);  // 000965FF mov eax, [esp+0x10]
    }
    c.ecx = R32(c.esi + 0x14u);  // 00096603 mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 00096608 jz 0x00096616
        Push(c, c.ebp);  // 0009660A push ebp
        CallAt(c, 0x0009CA30, 0x00096610);  // 0009660B call 0x0009CA30
        c.edi = c.edi + c.eax;  // 00096610 add edi, eax
        c.eax = R32(c.esp + 0x10u);  // 00096612 mov eax, [esp+0x10]
    }
    c.esi = c.esi + 0x3Cu;  // 00096616 add esi, 0x3C
    if (c.esi != c.ebx) goto loc_000965F0;  // 0009661B jnz 0x000965F0
    c.ebp = Pop(c);  // 0009661D pop ebp
loc_0009661E:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x5Eu)))));  // 0009661E movsx eax, word ptr [eax+0x5E]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 00096622 imul eax, eax, 0x2C
    c.eax = c.eax + c.edi;  // 00096625 add eax, edi
    c.edi = Pop(c);  // 00096627 pop edi
    c.esi = Pop(c);  // 00096628 pop esi
    c.ebx = Pop(c);  // 00096629 pop ebx
    c.ecx = Pop(c);  // 0009662A pop ecx
    return Ret(c, 0x4);  // 0009662B ret 0x04
}

// FxEffect_CanAllocStages (000966A0): this in ecx: 1 when the pools have room (apsCanAlloc 0x9be00) for each stage's
// block (its +0 times its +0x1c), else 0
void FxEffect_CanAllocStages(X86Context& c) {
    Push(c, c.esi);  // 000966A0 push esi
    c.esi = R32(c.ecx + 0x50u);  // 000966A1 mov esi, [ecx+0x50]
    Push(c, c.edi);  // 000966A4 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x56u)))));  // 000966A5 movsx edi, word ptr [ecx+0x56]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x3Cu));  // 000966A9 imul edi, edi, 0x3C
    c.edx = c.esi;  // 000966AC mov edx, esi
    c.edi = c.edi + c.edx;  // 000966AE add edi, edx
    if (c.esi == c.edi) goto loc_000966D0;  // 000966B2 jz 0x000966D0
loc_000966B4:
    c.eax = R32(c.esi + 0x1Cu);  // 000966B4 mov eax, [esi+0x1C]
    c.ecx = R32(c.esi);  // 000966B7 mov ecx, [esi]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 000966B9 imul ecx, eax
    Push(c, c.ecx);  // 000966BC push ecx
    CallAt(c, 0x0009BE00, 0x000966C2);  // 000966BD call 0x0009BE00
    c.esp = c.esp + 0x4u;  // 000966C2 add esp, 0x04
    if (c.eax == 0) goto loc_000966D8;  // 000966C7 jz 0x000966D8
    c.esi = c.esi + 0x3Cu;  // 000966C9 add esi, 0x3C
    if (c.esi != c.edi) goto loc_000966B4;  // 000966CE jnz 0x000966B4
loc_000966D0:
    c.edi = Pop(c);  // 000966D0 pop edi
    c.eax = 0x1u;  // 000966D1 mov eax, 0x01
    c.esi = Pop(c);  // 000966D6 pop esi
    return Ret(c);  // 000966D7 ret
loc_000966D8:
    c.edi = Pop(c);  // 000966D8 pop edi
    c.eax = 0u;  // 000966D9 xor eax, eax
    c.esi = Pop(c);  // 000966DB pop esi
    return Ret(c);  // 000966DC ret
}

// FxEffect_RemoveStage (00096990): (i), this in ecx: stage i's object (+0x10, deleted through its vtable +0 with 0
// and freed) and element list (+0x14, apsPtrVector_DeleteAll 0x9ca90 and freed) released, the stages after it moved
// down one (0x3c bytes each), the count (+0x56) lowered and the stage sizes worked out again
// (FxEffect_ComputeStageSizes 0x96630) (ret 4)
void FxEffect_RemoveStage(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00096990 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00096991 mov ebx, [esp+0x08]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x3Cu));  // 00096995 imul ebx, ebx, 0x3C
    Push(c, c.ebp);  // 00096998 push ebp
    Push(c, c.esi);  // 00096999 push esi
    c.ebp = c.ecx;  // 0009699A mov ebp, ecx
    c.esi = R32(c.ebp + 0x50u);  // 0009699C mov esi, [ebp+0x50]
    c.ecx = R32(c.esi + c.ebx * 1 + 0x10u);  // 0009699F mov ecx, [esi+ebx*1+0x10]
    c.esi = c.esi + c.ebx;  // 000969A3 add esi, ebx
    ua = c.ecx;
    Push(c, c.edi);  // 000969A7 push edi
    if (ua != 0) {  // 000969A8 jz 0x000969BF
        c.eax = R32(c.ecx);  // 000969AA mov eax, [ecx]
        Push(c, 0x0u);  // 000969AC push 0x00
        CallAt(c, R32(c.eax), 0x000969B0);  // 000969AE call [eax]
        c.ecx = R32(0x8BB760u);  // 000969B0 mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x10u);  // 000969B6 mov eax, [esi+0x10]
        c.edx = R32(c.ecx);  // 000969B9 mov edx, [ecx]
        Push(c, c.eax);  // 000969BB push eax
        CallAt(c, R32(c.edx + 0x8u), 0x000969BF);  // 000969BC call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x14u);  // 000969BF mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 000969C4 jz 0x000969DA
        CallAt(c, 0x0009CA90, 0x000969CB);  // 000969C6 call 0x0009CA90
        c.ecx = R32(0x8BB760u);  // 000969CB mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x14u);  // 000969D1 mov eax, [esi+0x14]
        c.edx = R32(c.ecx);  // 000969D4 mov edx, [ecx]
        Push(c, c.eax);  // 000969D6 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x000969DA);  // 000969D7 call [edx+0x08]
    }
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x56u)))));  // 000969DA movsx ecx, word ptr [ebp+0x56]
    c.edi = R32(c.ebp + 0x50u);  // 000969DE mov edi, [ebp+0x50]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 000969E1 imul ecx, ecx, 0x3C
    c.edx = R32(c.ebp + 0x50u);  // 000969E4 mov edx, [ebp+0x50]
    c.edi = c.edi + c.ebx;  // 000969E7 add edi, ebx
    c.eax = c.ecx + c.edx * 1;  // 000969E9 lea eax, [ecx+edx*1]
    if (c.edi == c.eax) goto loc_00096A16;  // 000969EE jz 0x00096A16
    c.edx = c.eax - 0x3Cu;  // 000969F0 lea edx, [eax-0x3C]
    if (c.edi == c.edx) goto loc_00096A12;  // 000969F5 jz 0x00096A12
    goto loc_00096A00;  // 000969F7 jmp 0x00096A00
loc_00096A00:
    c.eax = c.edi + 0x3Cu;  // 00096A00 lea eax, [edi+0x3C]
    c.ecx = 0xFu;  // 00096A03 mov ecx, 0x0F
    c.esi = c.eax;  // 00096A08 mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00096A0A rep movsd
    c.edi = c.eax;  // 00096A0C mov edi, eax
    if (c.edi != c.edx) goto loc_00096A00;  // 00096A10 jnz 0x00096A00
loc_00096A12:
    W16(c.ebp + 0x56u, uint16_t(uint32_t(R16(c.ebp + 0x56u)) - 1u));  // 00096A12 dec word ptr [ebp+0x56]
loc_00096A16:
    c.ecx = c.ebp;  // 00096A16 mov ecx, ebp
    CallAt(c, 0x00096630, 0x00096A1D);  // 00096A18 call 0x00096630
    c.edi = Pop(c);  // 00096A1D pop edi
    c.esi = Pop(c);  // 00096A1E pop esi
    c.ebp = Pop(c);  // 00096A1F pop ebp
    c.ebx = Pop(c);  // 00096A20 pop ebx
    return Ret(c, 0x4);  // 00096A21 ret 0x04
}

// FxEffect_SetStageWord0 (00096A30): (i, value), this in ecx: stage i's first word set and the stage sizes worked out
// again (0x96630) (ret 8)
void FxEffect_SetStageWord0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00096A30 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x50u);  // 00096A34 mov edx, [ecx+0x50]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Cu));  // 00096A37 imul eax, eax, 0x3C
    Push(c, c.esi);  // 00096A3A push esi
    c.esi = R32(c.esp + 0xCu);  // 00096A3B mov esi, [esp+0x0C]
    W32(c.eax + c.edx * 1, c.esi);  // 00096A3F mov [eax+edx*1], esi
    CallAt(c, 0x00096630, 0x00096A47);  // 00096A42 call 0x00096630
    c.esi = Pop(c);  // 00096A47 pop esi
    return Ret(c, 0x8);  // 00096A48 ret 0x08
}

// FxEffect_SetStageObject (00096A50): (i, obj), this in ecx: stage i's object (+0x10) deleted (vtable +0 with 0) and
// freed when there is one, obj put in its place, the stage sizes worked out again (ret 8)
void FxEffect_SetStageObject(X86Context& c) {
    Push(c, c.esi);  // 00096A50 push esi
    c.esi = R32(c.esp + 0x8u);  // 00096A51 mov esi, [esp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3Cu));  // 00096A55 imul esi, esi, 0x3C
    Push(c, c.edi);  // 00096A58 push edi
    c.edi = c.ecx;  // 00096A59 mov edi, ecx
    c.eax = R32(c.edi + 0x50u);  // 00096A5B mov eax, [edi+0x50]
    c.ecx = R32(c.eax + c.esi * 1 + 0x10u);  // 00096A5E mov ecx, [eax+esi*1+0x10]
    if (c.ecx != 0) {  // 00096A64 jz 0x00096A7F
        c.edx = R32(c.ecx);  // 00096A66 mov edx, [ecx]
        Push(c, 0x0u);  // 00096A68 push 0x00
        CallAt(c, R32(c.edx), 0x00096A6C);  // 00096A6A call [edx]
        c.edx = R32(c.edi + 0x50u);  // 00096A6C mov edx, [edi+0x50]
        c.ecx = R32(0x8BB760u);  // 00096A6F mov ecx, [0x008BB760]
        c.edx = R32(c.edx + c.esi * 1 + 0x10u);  // 00096A75 mov edx, [edx+esi*1+0x10]
        c.eax = R32(c.ecx);  // 00096A79 mov eax, [ecx]
        Push(c, c.edx);  // 00096A7B push edx
        CallAt(c, R32(c.eax + 0x8u), 0x00096A7F);  // 00096A7C call [eax+0x08]
    }
    c.eax = R32(c.edi + 0x50u);  // 00096A7F mov eax, [edi+0x50]
    c.ecx = R32(c.esp + 0x10u);  // 00096A82 mov ecx, [esp+0x10]
    W32(c.eax + c.esi * 1 + 0x10u, c.ecx);  // 00096A86 mov [eax+esi*1+0x10], ecx
    c.ecx = c.edi;  // 00096A8A mov ecx, edi
    CallAt(c, 0x00096630, 0x00096A91);  // 00096A8C call 0x00096630
    c.edi = Pop(c);  // 00096A91 pop edi
    c.esi = Pop(c);  // 00096A92 pop esi
    return Ret(c, 0x8);  // 00096A93 ret 0x08
}

// FxEffect_SetStageElements (00096AA0): (i, list), this in ecx: stage i's element list (+0x14) released
// (apsPtrVector_DeleteAll and freed) when there is one, list put in its place, the stage sizes worked out again (ret
// 8)
void FxEffect_SetStageElements(X86Context& c) {
    Push(c, c.esi);  // 00096AA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00096AA1 mov esi, [esp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3Cu));  // 00096AA5 imul esi, esi, 0x3C
    Push(c, c.edi);  // 00096AA8 push edi
    c.edi = c.ecx;  // 00096AA9 mov edi, ecx
    c.eax = R32(c.edi + 0x50u);  // 00096AAB mov eax, [edi+0x50]
    c.ecx = R32(c.eax + c.esi * 1 + 0x14u);  // 00096AAE mov ecx, [eax+esi*1+0x14]
    if (c.ecx != 0) {  // 00096AB4 jz 0x00096ACE
        CallAt(c, 0x0009CA90, 0x00096ABB);  // 00096AB6 call 0x0009CA90
        c.eax = R32(c.edi + 0x50u);  // 00096ABB mov eax, [edi+0x50]
        c.ecx = R32(0x8BB760u);  // 00096ABE mov ecx, [0x008BB760]
        c.eax = R32(c.eax + c.esi * 1 + 0x14u);  // 00096AC4 mov eax, [eax+esi*1+0x14]
        c.edx = R32(c.ecx);  // 00096AC8 mov edx, [ecx]
        Push(c, c.eax);  // 00096ACA push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096ACE);  // 00096ACB call [edx+0x08]
    }
    c.ecx = R32(c.edi + 0x50u);  // 00096ACE mov ecx, [edi+0x50]
    c.edx = R32(c.esp + 0x10u);  // 00096AD1 mov edx, [esp+0x10]
    W32(c.ecx + c.esi * 1 + 0x14u, c.edx);  // 00096AD5 mov [ecx+esi*1+0x14], edx
    c.ecx = c.edi;  // 00096AD9 mov ecx, edi
    CallAt(c, 0x00096630, 0x00096AE0);  // 00096ADB call 0x00096630
    c.edi = Pop(c);  // 00096AE0 pop edi
    c.esi = Pop(c);  // 00096AE1 pop esi
    return Ret(c, 0x8);  // 00096AE2 ret 0x08
}

// FxEffect_RemoveEmitter (00096C00): (i), this in ecx: emitter entry i (0x2c bytes each, the array at +0x58) taken
// out: the entries after it moved down one and the count (the word +0x5e) lowered, unless i is the end (ret 4)
void FxEffect_RemoveEmitter(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00096C00 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x58u);  // 00096C04 mov edx, [ecx+0x58]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 00096C07 imul eax, eax, 0x2C
    c.ecx = c.ecx + 0x58u;  // 00096C0A add ecx, 0x58
    c.eax = c.eax + c.edx;  // 00096C0D add eax, edx
    W32(c.esp + 0x4u, c.eax);  // 00096C0F mov [esp+0x04], eax
    goto loc_00097040;  // 00096C13 jmp 0x00097040
loc_00097040:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 00097040 movsx eax, word ptr [ecx+0x06]
    c.edx = R32(c.ecx);  // 00097044 mov edx, [ecx]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 00097046 imul eax, eax, 0x2C
    Push(c, c.esi);  // 00097049 push esi
    c.esi = R32(c.esp + 0x8u);  // 0009704A mov esi, [esp+0x08]
    c.eax = c.eax + c.edx;  // 0009704E add eax, edx
    if (c.esi == c.eax) goto loc_000970AF;  // 00097052 jz 0x000970AF
    c.edx = c.eax - 0x2Cu;  // 00097054 lea edx, [eax-0x2C]
    if (c.esi == c.edx) goto loc_000970AB;  // 00097059 jz 0x000970AB
    c.eax = c.esi + 0x34u;  // 0009705B lea eax, [esi+0x34]
    c.edi = c.edi;  // 0009705E mov edi, edi
loc_00097060:
    c.esi = R32(c.eax - 0x8u);  // 00097060 mov esi, [eax-0x08]
    W32(c.eax - 0x34u, c.esi);  // 00097063 mov [eax-0x34], esi
    c.esi = R32(c.eax - 0x4u);  // 00097066 mov esi, [eax-0x04]
    W32(c.eax - 0x30u, c.esi);  // 00097069 mov [eax-0x30], esi
    c.esi = R32(c.eax);  // 0009706C mov esi, [eax]
    W32(c.eax - 0x2Cu, c.esi);  // 0009706E mov [eax-0x2C], esi
    c.esi = R32(c.eax + 0x4u);  // 00097071 mov esi, [eax+0x04]
    W32(c.eax - 0x28u, c.esi);  // 00097074 mov [eax-0x28], esi
    c.esi = R32(c.eax + 0x8u);  // 00097077 mov esi, [eax+0x08]
    W32(c.eax - 0x24u, c.esi);  // 0009707A mov [eax-0x24], esi
    c.esi = R32(c.eax + 0xCu);  // 0009707D mov esi, [eax+0x0C]
    W32(c.eax - 0x20u, c.esi);  // 00097080 mov [eax-0x20], esi
    c.esi = R32(c.eax + 0x10u);  // 00097083 mov esi, [eax+0x10]
    W32(c.eax - 0x1Cu, c.esi);  // 00097086 mov [eax-0x1C], esi
    c.esi = R32(c.eax + 0x14u);  // 00097089 mov esi, [eax+0x14]
    W32(c.eax - 0x18u, c.esi);  // 0009708C mov [eax-0x18], esi
    c.esi = R32(c.eax + 0x18u);  // 0009708F mov esi, [eax+0x18]
    W32(c.eax - 0x14u, c.esi);  // 00097092 mov [eax-0x14], esi
    c.esi = R32(c.eax + 0x1Cu);  // 00097095 mov esi, [eax+0x1C]
    W32(c.eax - 0x10u, c.esi);  // 00097098 mov [eax-0x10], esi
    c.esi = R32(c.eax + 0x20u);  // 0009709B mov esi, [eax+0x20]
    W32(c.eax - 0xCu, c.esi);  // 0009709E mov [eax-0x0C], esi
    c.eax = c.eax + 0x2Cu;  // 000970A1 add eax, 0x2C
    c.esi = c.eax - 0x34u;  // 000970A4 lea esi, [eax-0x34]
    if (c.esi != c.edx) goto loc_00097060;  // 000970A9 jnz 0x00097060
loc_000970AB:
    W16(c.ecx + 0x6u, uint16_t(uint32_t(R16(c.ecx + 0x6u)) - 1u));  // 000970AB dec word ptr [ecx+0x06]
loc_000970AF:
    c.esi = Pop(c);  // 000970AF pop esi
    return Ret(c, 0x4);  // 000970B0 ret 0x04
}

// FxKillQueue_Push (000970C0): (e): e stored in the queue of 200 words at 0x909ba0 at its index ([0x909ed4], back to
// 0 after 200) and the index raised (ret 4)
void FxKillQueue_Push(X86Context& c) {
    c.eax = R32(0x909ED4u);  // 000970C0 mov eax, [0x00909ED4]
    if (c.eax == 0xC8u) {  // 000970CA jnz 0x000970E2
        c.ecx = R32(c.esp + 0x4u);  // 000970CC mov ecx, [esp+0x04]
        c.eax = 0u;  // 000970D0 xor eax, eax
        W32(c.eax * 4 + 0x909BA0u, c.ecx);  // 000970D2 mov [eax*4+0x909BA0], ecx
        c.eax = c.eax + 1u;  // 000970D9 inc eax
        W32(0x909ED4u, c.eax);  // 000970DA mov [0x00909ED4], eax
        return Ret(c, 0x4);  // 000970DF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 000970E2 mov edx, [esp+0x04]
    W32(c.eax * 4 + 0x909BA0u, c.edx);  // 000970E6 mov [eax*4+0x909BA0], edx
    c.eax = c.eax + 1u;  // 000970ED inc eax
    W32(0x909ED4u, c.eax);  // 000970EE mov [0x00909ED4], eax
    return Ret(c, 0x4);  // 000970F3 ret 0x04
}

// FxVec3Words_GetSize (00097CC0): (unused): 4 (ret 4)
void FxVec3Words_GetSize(X86Context& c) {
    c.eax = 0x4u;  // 00097CC0 mov eax, 0x04
    return Ret(c, 0x4);  // 00097CC5 ret 0x04
}

// FxTag_1dBx (00099240): (): the tag '1dBx' (0x31644278)
void FxTag_1dBx(X86Context& c) {
    c.eax = 0x31644278u;  // 00099240 mov eax, 0x31644278
    return Ret(c);  // 00099245 ret
}

// FxTag_3dBx (00099330): (): the tag '3dBx' (0x33644278)
void FxTag_3dBx(X86Context& c) {
    c.eax = 0x33644278u;  // 00099330 mov eax, 0x33644278
    return Ret(c);  // 00099335 ret
}

// FxTag_1dPt (00099540): (): the tag '1dPt' (0x31645074)
void FxTag_1dPt(X86Context& c) {
    c.eax = 0x31645074u;  // 00099540 mov eax, 0x31645074
    return Ret(c);  // 00099545 ret
}

// Fx1dPt_GetSize (00099550): (unused): 8 (ret 4)
void Fx1dPt_GetSize(X86Context& c) {
    c.eax = 0x8u;  // 00099550 mov eax, 0x08
    return Ret(c, 0x4);  // 00099555 ret 0x04
}

// FxTag_3dPt (000995B0): (): the tag '3dPt' (0x33645074)
void FxTag_3dPt(X86Context& c) {
    c.eax = 0x33645074u;  // 000995B0 mov eax, 0x33645074
    return Ret(c);  // 000995B5 ret
}

// Fx3dPt_GetSize (000995C0): (unused): 0x10 (ret 4)
void Fx3dPt_GetSize(X86Context& c) {
    c.eax = 0x10u;  // 000995C0 mov eax, 0x10
    return Ret(c, 0x4);  // 000995C5 ret 0x04
}

// FxTag_1dBu (00099690): (): the tag '1dBu' (0x31644275)
void FxTag_1dBu(X86Context& c) {
    c.eax = 0x31644275u;  // 00099690 mov eax, 0x31644275
    return Ret(c);  // 00099695 ret
}

// Fx1dBu_GetSize (000996A0): (unused): 0xc (ret 4)
void Fx1dBu_GetSize(X86Context& c) {
    c.eax = 0xCu;  // 000996A0 mov eax, 0x0C
    return Ret(c, 0x4);  // 000996A5 ret 0x04
}

// FxTag_3dBu (00099990): (): the tag '3dBu' (0x33644275)
void FxTag_3dBu(X86Context& c) {
    c.eax = 0x33644275u;  // 00099990 mov eax, 0x33644275
    return Ret(c);  // 00099995 ret
}

// Fx3dBu_GetSize (000999A0): (unused): 0x1c (ret 4)
void Fx3dBu_GetSize(X86Context& c) {
    c.eax = 0x1Cu;  // 000999A0 mov eax, 0x1C
    return Ret(c, 0x4);  // 000999A5 ret 0x04
}

// FxObject7C57A0_DeletingDtor (0009A280): (flags), this in ecx: the vtable set to 0x7c57a0, the object freed
// (0x11050) when bit 0 of flags is set; returns this (ret 4)
void FxObject7C57A0_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0009A285 push esi
    c.esi = c.ecx;  // 0009A286 mov esi, ecx
    W32(c.esi, 0x7C57A0u);  // 0009A288 mov dword ptr [esi], 0x7C57A0
    if ((ua & ub) != 0) {  // 0009A28E jz 0x0009A299
        Push(c, c.esi);  // 0009A290 push esi
        CallAt(c, 0x00011050, 0x0009A296);  // 0009A291 call 0x00011050
        c.esp = c.esp + 0x4u;  // 0009A296 add esp, 0x04
    }
    c.eax = c.esi;  // 0009A299 mov eax, esi
    c.esi = Pop(c);  // 0009A29B pop esi
    return Ret(c, 0x4);  // 0009A29C ret 0x04
}

// FxPool_SlotTableBytes (0009B6C0): (n): the bytes of a slot table for n slots: n * 8 + 0xa3 rounded down to 0x80
void FxPool_SlotTableBytes(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009B6C0 mov eax, [esp+0x04]
    c.eax = c.eax * 8 + 0xA3u;  // 0009B6C4 lea eax, [eax*8+0xA3]
    c.eax = c.eax & 0xFFFFFF80u;  // 0009B6CB and eax, 0xFFFFFF80
    return Ret(c);  // 0009B6CE ret
}

// FxPool_BlockBytes (0009B6D0): (n, size): n * size rounded up to 0x80
void FxPool_BlockBytes(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009B6D0 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x8u)));  // 0009B6D4 imul eax, [esp+0x08]
    c.eax = c.eax + 0x7Fu;  // 0009B6D9 add eax, 0x7F
    c.eax = c.eax & 0xFFFFFF80u;  // 0009B6DC and eax, 0xFFFFFF80
    return Ret(c);  // 0009B6DF ret
}

// apsMemoryPool_Contains (0009B7B0): (p), this in ecx: 1 when the pool has a block (+0x18) and p lies from its start
// to the start of its last slot (count +0, stride +0x14), signed; else 0 (ret 4)
void apsMemoryPool_Contains(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x18u);  // 0009B7B0 mov eax, [ecx+0x18]
    if (c.eax == 0) {  // 0009B7B5 jnz 0x0009B7BC
        c.eax = 0u;  // 0009B7B7 xor eax, eax
        return Ret(c, 0x4);  // 0009B7B9 ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0009B7BC mov edx, [esp+0x04]
    c.eax = R32(c.ecx + 0x18u);  // 0009B7C0 mov eax, [ecx+0x18]
    Push(c, c.esi);  // 0009B7C3 push esi
    c.esi = c.edx;  // 0009B7C4 mov esi, edx
    ua = c.esi; ub = c.eax;
    c.esi = c.esi - c.eax;  // 0009B7C6 sub esi, eax
    if (int32_t(ua - ub) < 0) goto loc_0009B7E0;  // 0009B7C8 js 0x0009B7E0
    c.esi = R32(c.ecx);  // 0009B7CA mov esi, [ecx]
    c.esi = c.esi - 1u;  // 0009B7CC dec esi
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(R32(c.ecx + 0x14u)));  // 0009B7CD imul esi, [ecx+0x14]
    c.esi = c.esi - c.edx;  // 0009B7D1 sub esi, edx
    c.esi = c.esi + c.eax;  // 0009B7D3 add esi, eax
    if (int32_t(c.esi) < 0) goto loc_0009B7E0;  // 0009B7D5 js 0x0009B7E0
    c.eax = 0x1u;  // 0009B7D7 mov eax, 0x01
    c.esi = Pop(c);  // 0009B7DC pop esi
    return Ret(c, 0x4);  // 0009B7DD ret 0x04
loc_0009B7E0:
    c.eax = 0u;  // 0009B7E0 xor eax, eax
    c.esi = Pop(c);  // 0009B7E2 pop esi
    return Ret(c, 0x4);  // 0009B7E3 ret 0x04
}

// apsMemoryPool_LastFreeIndex (0009B7F0): this in ecx: from the first free index (the word +0x20) the chain of next
// indices (the word +2 of each 8-byte entry of +0x1c) followed to its end; returns the last index, or -1
void apsMemoryPool_LastFreeIndex(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x20u)))));  // 0009B7F0 movsx eax, word ptr [ecx+0x20]
    if (c.eax == 0xFFFFFFFFu) goto loc_0009B80A;  // 0009B7F7 jz 0x0009B80A
    c.ecx = R32(c.ecx + 0x1Cu);  // 0009B7F9 mov ecx, [ecx+0x1C]
    c.esp = c.esp;  // 0009B7FC lea esp, [esp]
loc_0009B800:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 8 + 0x2u)))));  // 0009B800 movsx eax, word ptr [ecx+eax*8+0x02]
    if (c.eax != 0xFFFFFFFFu) goto loc_0009B800;  // 0009B808 jnz 0x0009B800
loc_0009B80A:
    return Ret(c);  // 0009B80A ret
}

// apsAllocator_Alloc (0009B970): a tail jump to the allocator's ([0x8bb760]) +4
void apsAllocator_Alloc(X86Context& c) {
    c.ecx = R32(0x8BB760u);  // 0009B970 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009B976 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x4u));  // 0009B978 jmp [eax+0x04]
}

// apsAllocator_Free (0009B980): (p): when p is not null, a tail jump to the allocator's +8 with it (ret 4)
void apsAllocator_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009B980 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0009B986 jz 0x0009B997
        c.ecx = R32(0x8BB760u);  // 0009B988 mov ecx, [0x008BB760]
        c.edx = R32(c.ecx);  // 0009B98E mov edx, [ecx]
        W32(c.esp + 0x4u, c.eax);  // 0009B990 mov [esp+0x04], eax
        return Jump(c, R32(c.edx + 0x8u));  // 0009B994 jmp [edx+0x08]
    }
    return Ret(c, 0x4);  // 0009B997 ret 0x04
}

// FxReturnZero_9B9A0 (0009B9A0): (): 0
void FxReturnZero_9B9A0(X86Context& c) {
    c.eax = 0u;  // 0009B9A0 xor eax, eax
    return Ret(c);  // 0009B9A2 ret
}

// FxNop_9B9B0 (0009B9B0): (): does nothing
void FxNop_9B9B0(X86Context& c) {
    return Ret(c);  // 0009B9B0 ret
}

// apsPoolSet_CanAlloc (0009BB30): (size), this in ecx: the pool (+0 array, count the word +6) whose stride (+0x14) is
// size, else the one with the smallest stride above it; 1 when that pool's +0 and +4 differ (a slot free), else 0; 0
// for size 0 (ret 4)
void apsPoolSet_CanAlloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0009BB30 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0009BB31 mov ebp, [esp+0x08]
    if (c.ebp == 0) {  // 0009BB37 jnz 0x0009BB3F
        c.eax = 0u;  // 0009BB39 xor eax, eax
        c.ebp = Pop(c);  // 0009BB3B pop ebp
        return Ret(c, 0x4);  // 0009BB3C ret 0x04
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009BB3F movsx eax, word ptr [ecx+0x06]
    c.edx = R32(c.ecx);  // 0009BB43 mov edx, [ecx]
    Push(c, c.ebx);  // 0009BB45 push ebx
    Push(c, c.esi);  // 0009BB46 push esi
    c.ebx = c.edx + c.eax * 4;  // 0009BB47 lea ebx, [edx+eax*4]
    c.esi = 0u;  // 0009BB4A xor esi, esi
    ua = c.edx; ub = c.ebx;
    Push(c, c.edi);  // 0009BB4E push edi
    c.edi = 0x40000000u;  // 0009BB4F mov edi, 0x40000000
    if (ua == ub) goto loc_0009BB8D;  // 0009BB54 jz 0x0009BB8D
loc_0009BB56:
    c.ecx = R32(c.edx);  // 0009BB56 mov ecx, [edx]
    c.eax = R32(c.ecx + 0x14u);  // 0009BB58 mov eax, [ecx+0x14]
    ua = c.eax; ub = c.ebp;
    c.eax = c.eax - c.ebp;  // 0009BB5B sub eax, ebp
    if (ua == ub) goto loc_0009BB74;  // 0009BB5D jz 0x0009BB74
    if (int32_t(c.eax) < 0) goto loc_0009BB6B;  // 0009BB61 jl 0x0009BB6B
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_0009BB6B;  // 0009BB65 jnl 0x0009BB6B
    c.edi = c.eax;  // 0009BB67 mov edi, eax
    c.esi = c.ecx;  // 0009BB69 mov esi, ecx
loc_0009BB6B:
    c.edx = c.edx + 0x4u;  // 0009BB6B add edx, 0x04
    if (c.edx != c.ebx) goto loc_0009BB56;  // 0009BB70 jnz 0x0009BB56
    goto loc_0009BB76;  // 0009BB72 jmp 0x0009BB76
loc_0009BB74:
    c.esi = R32(c.edx);  // 0009BB74 mov esi, [edx]
loc_0009BB76:
    if (c.esi == 0) goto loc_0009BB8D;  // 0009BB78 jz 0x0009BB8D
    c.ecx = R32(c.esi);  // 0009BB7A mov ecx, [esi]
    ua = c.ecx; ub = R32(c.esi + 0x4u);
    c.ecx = c.ecx - R32(c.esi + 0x4u);  // 0009BB7C sub ecx, [esi+0x04]
    if (ua == ub) goto loc_0009BB8D;  // 0009BB7F jz 0x0009BB8D
    c.edi = Pop(c);  // 0009BB81 pop edi
    c.esi = Pop(c);  // 0009BB82 pop esi
    c.ebx = Pop(c);  // 0009BB83 pop ebx
    c.eax = 0x1u;  // 0009BB84 mov eax, 0x01
    c.ebp = Pop(c);  // 0009BB89 pop ebp
    return Ret(c, 0x4);  // 0009BB8A ret 0x04
loc_0009BB8D:
    c.edi = Pop(c);  // 0009BB8D pop edi
    c.esi = Pop(c);  // 0009BB8E pop esi
    c.ebx = Pop(c);  // 0009BB8F pop ebx
    c.eax = 0u;  // 0009BB90 xor eax, eax
    c.ebp = Pop(c);  // 0009BB92 pop ebp
    return Ret(c, 0x4);  // 0009BB93 ret 0x04
}

// FxPools_GetPoolStats (0009BD90): (i, &a, &b, &c, &d): when i is a pool of the pool set ([0x909f08]), its stats
// (FxPool_GetStats 0x9b830) written out (words +0x10, +0, +4 and +0xc) and 1 returned; else 0
void FxPools_GetPoolStats(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009BD90 mov eax, [esp+0x04]
    c.esp = c.esp - 0x48u;  // 0009BD94 sub esp, 0x48
    if (int32_t(c.eax) < 0) goto loc_0009BDE7;  // 0009BD99 jl 0x0009BDE7
    c.ecx = R32(0x909F08u);  // 0009BD9B mov ecx, [0x00909F08]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009BDA1 movsx edx, word ptr [ecx+0x06]
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_0009BDE7;  // 0009BDA7 jnl 0x0009BDE7
    c.ecx = R32(c.ecx);  // 0009BDA9 mov ecx, [ecx]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0009BDAB mov ecx, [ecx+eax*4]
    c.edx = c.esp;  // 0009BDAE lea edx, [esp]
    Push(c, c.edx);  // 0009BDB1 push edx
    CallAt(c, 0x0009B830, 0x0009BDB7);  // 0009BDB2 call 0x0009B830
    c.edx = R32(c.esp + 0x50u);  // 0009BDB7 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x10u);  // 0009BDBB mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x54u);  // 0009BDBF mov ecx, [esp+0x54]
    W32(c.edx, c.eax);  // 0009BDC3 mov [edx], eax
    c.edx = R32(c.esp);  // 0009BDC5 mov edx, [esp]
    c.eax = R32(c.esp + 0x58u);  // 0009BDC8 mov eax, [esp+0x58]
    W32(c.ecx, c.edx);  // 0009BDCC mov [ecx], edx
    c.ecx = R32(c.esp + 0x4u);  // 0009BDCE mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x5Cu);  // 0009BDD2 mov edx, [esp+0x5C]
    W32(c.eax, c.ecx);  // 0009BDD6 mov [eax], ecx
    c.eax = R32(c.esp + 0xCu);  // 0009BDD8 mov eax, [esp+0x0C]
    W32(c.edx, c.eax);  // 0009BDDC mov [edx], eax
    c.eax = 0x1u;  // 0009BDDE mov eax, 0x01
    c.esp = c.esp + 0x48u;  // 0009BDE3 add esp, 0x48
    return Ret(c);  // 0009BDE6 ret
loc_0009BDE7:
    c.eax = 0u;  // 0009BDE7 xor eax, eax
    c.esp = c.esp + 0x48u;  // 0009BDE9 add esp, 0x48
    return Ret(c);  // 0009BDEC ret
}

// FxPools_GetField18 (0009BDF0): (): the pool set's ([0x909f08]) +0x18
void FxPools_GetField18(X86Context& c) {
    c.eax = R32(0x909F08u);  // 0009BDF0 mov eax, [0x00909F08]
    c.eax = R32(c.eax + 0x18u);  // 0009BDF5 mov eax, [eax+0x18]
    return Ret(c);  // 0009BDF8 ret
}

// apsCanAlloc (0009BE00): (size): apsPoolSet_CanAlloc (0x9bb30) on the pool set ([0x909f08])
void apsCanAlloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009BE00 mov eax, [esp+0x04]
    c.ecx = R32(0x909F08u);  // 0009BE04 mov ecx, [0x00909F08]
    Push(c, c.eax);  // 0009BE0A push eax
    CallAt(c, 0x0009BB30, 0x0009BE10);  // 0009BE0B call 0x0009BB30
    return Ret(c);  // 0009BE10 ret
}

// apsAllocAligned (0009BE20): (size, align): the allocator's ([0x8bb760]) +4 with (size, align)
void apsAllocAligned(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0009BE20 mov edx, [esp+0x08]
    c.ecx = R32(0x8BB760u);  // 0009BE24 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009BE2A mov eax, [ecx]
    Push(c, c.edx);  // 0009BE2C push edx
    c.edx = R32(c.esp + 0x8u);  // 0009BE2D mov edx, [esp+0x08]
    Push(c, c.edx);  // 0009BE31 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0009BE35);  // 0009BE32 call [eax+0x04]
    return Ret(c);  // 0009BE35 ret
}

// apsFree (0009BE40): (p): the allocator's +8 with p when it is not null
void apsFree(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009BE40 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0009BE46 jz 0x0009BE54
        c.ecx = R32(0x8BB760u);  // 0009BE48 mov ecx, [0x008BB760]
        c.edx = R32(c.ecx);  // 0009BE4E mov edx, [ecx]
        Push(c, c.eax);  // 0009BE50 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009BE54);  // 0009BE51 call [edx+0x08]
    }
    return Ret(c);  // 0009BE54 ret
}

// apsCanAlloc2 (0009BE60): (size): apsPoolSet_CanAlloc on the pool set (a second copy of apsCanAlloc)
void apsCanAlloc2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009BE60 mov eax, [esp+0x04]
    c.ecx = R32(0x909F08u);  // 0009BE64 mov ecx, [0x00909F08]
    Push(c, c.eax);  // 0009BE6A push eax
    CallAt(c, 0x0009BB30, 0x0009BE70);  // 0009BE6B call 0x0009BB30
    return Ret(c);  // 0009BE70 ret
}

// FxGetObject909F04 (0009BED0): (): the object at [0x909f04]
void FxGetObject909F04(X86Context& c) {
    c.eax = R32(0x909F04u);  // 0009BED0 mov eax, [0x00909F04]
    return Ret(c);  // 0009BED5 ret
}

// apsPoolSet_Init (0009BF10): (unused, n), this in ecx: made the pool set ([0x909f08]): array, count and capacity
// cleared, room for n reserved (apsPtrVector_Reserve 0x9f4c0) and the size set to 0 (apsPtrVector_Resize 0x9c620),
// +8..+0x18 cleared; returns this (ret 8)
void apsPoolSet_Init(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0009BF10 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0009BF14 push esi
    c.esi = c.ecx;  // 0009BF15 mov esi, ecx
    Push(c, c.edi);  // 0009BF17 push edi
    W32(0x909F08u, c.esi);  // 0009BF18 mov [0x00909F08], esi
    c.edi = 0u;  // 0009BF1E xor edi, edi
    Push(c, c.eax);  // 0009BF20 push eax
    W32(c.esi, c.edi);  // 0009BF21 mov [esi], edi
    W16(c.esi + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 0009BF23 mov word ptr [esi+0x04], di
    W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 0009BF27 mov word ptr [esi+0x06], di
    CallAt(c, 0x0009F4C0, 0x0009BF30);  // 0009BF2B call 0x0009F4C0
    Push(c, c.edi);  // 0009BF30 push edi
    c.ecx = c.esi;  // 0009BF31 mov ecx, esi
    CallAt(c, 0x0009C620, 0x0009BF38);  // 0009BF33 call 0x0009C620
    W32(c.esi + 0x18u, c.edi);  // 0009BF38 mov [esi+0x18], edi
    W32(c.esi + 0x14u, c.edi);  // 0009BF3B mov [esi+0x14], edi
    W32(c.esi + 0xCu, c.edi);  // 0009BF3E mov [esi+0x0C], edi
    W32(c.esi + 0x10u, c.edi);  // 0009BF41 mov [esi+0x10], edi
    W32(c.esi + 0x8u, c.edi);  // 0009BF44 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0009BF47 pop edi
    c.eax = c.esi;  // 0009BF48 mov eax, esi
    c.esi = Pop(c);  // 0009BF4A pop esi
    return Ret(c, 0x8);  // 0009BF4B ret 0x08
}

// apsPoolSet_ClearThunk (0009C170): a tail jump to apsPoolSet_Clear (0x9bff0)
void apsPoolSet_ClearThunk(X86Context& c) {
    return Jump(c, 0x0009BFF0);  // 0009C170 jmp 0x0009BFF0
}

// FX_ShutdownParticleLibrary (0009C190): (): the system pool freed (0x95640), the emitters ([0x909f60],
// FxEmitters_Destroy) freed, [0x90993c] cleared, the object at [0x909f04] deleted (vtable +0 with 0) and freed, and
// the pool set ([0x909f08]) destroyed (apsPoolSet_Destroy 0x9c2e0) and freed
void FX_ShutdownParticleLibrary(X86Context& c) {
    uint32_t ua = 0;
    CallAt(c, 0x00095640, 0x0009C195);  // 0009C190 call 0x00095640
    c.ecx = R32(0x909F60u);  // 0009C195 mov ecx, [0x00909F60]
    if (c.ecx != 0) {  // 0009C19D jz 0x0009C1B6
        CallAt(c, 0x0009F450, 0x0009C1A4);  // 0009C19F call 0x0009F450
        c.ecx = R32(0x8BB760u);  // 0009C1A4 mov ecx, [0x008BB760]
        c.edx = R32(0x909F60u);  // 0009C1AA mov edx, [0x00909F60]
        c.eax = R32(c.ecx);  // 0009C1B0 mov eax, [ecx]
        Push(c, c.edx);  // 0009C1B2 push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009C1B6);  // 0009C1B3 call [eax+0x08]
    }
    c.ecx = R32(0x909F04u);  // 0009C1B6 mov ecx, [0x00909F04]
    ua = c.ecx;
    W32(0x90993Cu, 0x0u);  // 0009C1BE mov dword ptr [0x0090993C], 0x00
    if (ua != 0) {  // 0009C1C8 jz 0x0009C1E1
        c.eax = R32(c.ecx);  // 0009C1CA mov eax, [ecx]
        Push(c, 0x0u);  // 0009C1CC push 0x00
        CallAt(c, R32(c.eax), 0x0009C1D0);  // 0009C1CE call [eax]
        c.ecx = R32(0x8BB760u);  // 0009C1D0 mov ecx, [0x008BB760]
        c.eax = R32(0x909F04u);  // 0009C1D6 mov eax, [0x00909F04]
        c.edx = R32(c.ecx);  // 0009C1DB mov edx, [ecx]
        Push(c, c.eax);  // 0009C1DD push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009C1E1);  // 0009C1DE call [edx+0x08]
    }
    c.eax = R32(0x909F08u);  // 0009C1E1 mov eax, [0x00909F08]
    if (c.eax != 0) {  // 0009C1E8 jz 0x0009C204
        Push(c, c.eax);  // 0009C1EA push eax
        CallAt(c, 0x0009C2E0, 0x0009C1F0);  // 0009C1EB call 0x0009C2E0
        c.ecx = R32(0x8BB760u);  // 0009C1F0 mov ecx, [0x008BB760]
        c.eax = R32(0x909F08u);  // 0009C1F6 mov eax, [0x00909F08]
        c.edx = R32(c.ecx);  // 0009C1FB mov edx, [ecx]
        c.esp = c.esp + 0x4u;  // 0009C1FD add esp, 0x04
        Push(c, c.eax);  // 0009C200 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009C204);  // 0009C201 call [edx+0x08]
    }
    return Ret(c);  // 0009C204 ret
}

// FxObject909F04_DeletingDtor (0009C260): (flags), this in ecx: [0x909f04] cleared, the vtable set to the base's
// (0x7c4d90), the object freed (0x11050) when bit 0 of flags is set; returns this (ret 4)
void FxObject909F04_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0009C265 push esi
    c.esi = c.ecx;  // 0009C266 mov esi, ecx
    W32(0x909F04u, 0x0u);  // 0009C268 mov dword ptr [0x00909F04], 0x00
    W32(c.esi, 0x7C4D90u);  // 0009C272 mov dword ptr [esi], 0x7C4D90
    if ((ua & ub) != 0) {  // 0009C278 jz 0x0009C283
        Push(c, c.esi);  // 0009C27A push esi
        CallAt(c, 0x00011050, 0x0009C280);  // 0009C27B call 0x00011050
        c.esp = c.esp + 0x4u;  // 0009C280 add esp, 0x04
    }
    c.eax = c.esi;  // 0009C283 mov eax, esi
    c.esi = Pop(c);  // 0009C285 pop esi
    return Ret(c, 0x4);  // 0009C286 ret 0x04
}

// apsPoolAlloc (0009C290): (size, tag): for a size not 0, a tail jump to apsPoolSet_Alloc (0x9bba0) on the pool set
// ([0x909f08]); else 0 (ret 8)
void apsPoolAlloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009C290 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 0009C296 jnz 0x0009C29B
        return Ret(c, 0x8);  // 0009C298 ret 0x08
    }
    c.ecx = R32(0x909F08u);  // 0009C29B mov ecx, [0x00909F08]
    W32(c.esp + 0x4u, c.eax);  // 0009C2A1 mov [esp+0x04], eax
    return Jump(c, 0x0009BBA0);  // 0009C2A5 jmp 0x0009BBA0
}

// apsPoolsRelease (0009C2B0): a tail jump to FxPools_Release (0x9bc50) on the pool set ([0x909f08])
void apsPoolsRelease(X86Context& c) {
    c.ecx = R32(0x909F08u);  // 0009C2B0 mov ecx, [0x00909F08]
    return Jump(c, 0x0009BC50);  // 0009C2B6 jmp 0x0009BC50
}

// apsPoolSetTag (0009C2C0): (p, tag, unused): for a tag not 0, FxPools_SetSlotTag (0x9bce0) on the pool set with (p,
// tag) (ret 0xc)
void apsPoolSetTag(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0009C2C0 mov eax, [esp+0x08]
    if (c.eax == 0) {  // 0009C2C6 jnz 0x0009C2CB
        return Ret(c, 0xC);  // 0009C2C8 ret 0x0C
    }
    c.ecx = R32(0x909F08u);  // 0009C2CB mov ecx, [0x00909F08]
    Push(c, c.eax);  // 0009C2D1 push eax
    c.eax = R32(c.esp + 0x8u);  // 0009C2D2 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0009C2D6 push eax
    CallAt(c, 0x0009BCE0, 0x0009C2DC);  // 0009C2D7 call 0x0009BCE0
    return Ret(c, 0xC);  // 0009C2DC ret 0x0C
}

// apsPoolSet_Destroy (0009C2E0): (set): the set cleared (apsPoolSet_Clear 0x9bff0), its array freed (the allocator's
// +8, [0x909948] 0 for the call) and its array, count and capacity zeroed; [0x909f08] cleared
void apsPoolSet_Destroy(X86Context& c) {
    Push(c, c.esi);  // 0009C2E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0009C2E1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0009C2E5 push edi
    c.ecx = c.esi;  // 0009C2E6 mov ecx, esi
    CallAt(c, 0x0009BFF0, 0x0009C2ED);  // 0009C2E8 call 0x0009BFF0
    c.eax = R32(c.esi);  // 0009C2ED mov eax, [esi]
    c.edi = 0u;  // 0009C2EF xor edi, edi
    if (c.eax != c.edi) {  // 0009C2F3 jz 0x0009C321
        c.ecx = R32(0x8BB760u);  // 0009C2F5 mov ecx, [0x008BB760]
        Push(c, c.ebx);  // 0009C2FB push ebx
        c.ebx = R32(0x909948u);  // 0009C2FC mov ebx, [0x00909948]
        W32(0x909948u, c.edi);  // 0009C302 mov [0x00909948], edi
        c.edx = R32(c.esi);  // 0009C308 mov edx, [esi]
        c.eax = R32(c.ecx);  // 0009C30A mov eax, [ecx]
        Push(c, c.edx);  // 0009C30C push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009C310);  // 0009C30D call [eax+0x08]
        W32(0x909948u, c.ebx);  // 0009C310 mov [0x00909948], ebx
        W32(c.esi, c.edi);  // 0009C316 mov [esi], edi
        W16(c.esi + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 0009C318 mov word ptr [esi+0x04], di
        W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 0009C31C mov word ptr [esi+0x06], di
        c.ebx = Pop(c);  // 0009C320 pop ebx
    }
    W32(0x909F08u, c.edi);  // 0009C321 mov [0x00909F08], edi
    c.edi = Pop(c);  // 0009C327 pop edi
    c.esi = Pop(c);  // 0009C328 pop esi
    return Ret(c);  // 0009C329 ret
}

// FxAction_GetDataSize (0009C370): (arg), this in ecx: 0x1c plus 4 per entry (the words +0xa and +0x12 summed) plus
// each action's size (the array +0xc, count the word +0x12, vtable +0x14) (ret 4)
void FxAction_GetDataSize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0xAu)))));  // 0009C370 movsx eax, word ptr [ecx+0x0A]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x12u)))));  // 0009C374 movsx edx, word ptr [ecx+0x12]
    Push(c, c.ebx);  // 0009C378 push ebx
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x12u)))));  // 0009C379 movsx ebx, word ptr [ecx+0x12]
    Push(c, c.esi);  // 0009C37D push esi
    c.esi = R32(c.ecx + 0xCu);  // 0009C37E mov esi, [ecx+0x0C]
    c.ebx = c.ebx + c.eax;  // 0009C381 add ebx, eax
    c.eax = c.esi;  // 0009C383 mov eax, esi
    Push(c, c.edi);  // 0009C385 push edi
    c.edi = c.eax + c.edx * 4;  // 0009C386 lea edi, [eax+edx*4]
    ua = c.esi; ub = c.edi;
    c.ebx = c.ebx * 4 + 0x1Cu;  // 0009C38B lea ebx, [ebx*4+0x1C]
    if (ua == ub) goto loc_0009C3B6;  // 0009C392 jz 0x0009C3B6
    Push(c, c.ebp);  // 0009C394 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0009C395 mov ebp, [esp+0x14]
    c.esp = c.esp;  // 0009C399 lea esp, [esp]
loc_0009C3A0:
    c.ecx = R32(c.esi);  // 0009C3A0 mov ecx, [esi]
    if (c.ecx != 0) {  // 0009C3A4 jz 0x0009C3AE
        c.edx = R32(c.ecx);  // 0009C3A6 mov edx, [ecx]
        Push(c, c.ebp);  // 0009C3A8 push ebp
        CallAt(c, R32(c.edx + 0x14u), 0x0009C3AC);  // 0009C3A9 call [edx+0x14]
        c.ebx = c.ebx + c.eax;  // 0009C3AC add ebx, eax
    }
    c.esi = c.esi + 0x4u;  // 0009C3AE add esi, 0x04
    if (c.esi != c.edi) goto loc_0009C3A0;  // 0009C3B3 jnz 0x0009C3A0
    c.ebp = Pop(c);  // 0009C3B5 pop ebp
loc_0009C3B6:
    c.edi = Pop(c);  // 0009C3B6 pop edi
    c.esi = Pop(c);  // 0009C3B7 pop esi
    c.eax = c.ebx;  // 0009C3B8 mov eax, ebx
    c.ebx = Pop(c);  // 0009C3BA pop ebx
    return Ret(c, 0x4);  // 0009C3BB ret 0x04
}

// FxElementList_GetDataSize (0009CA30): (arg), this in ecx: 0xc plus 4 per element (+0, count the word +6) plus each
// element's size (vtable +0x10) (ret 4)
void FxElementList_GetDataSize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009CA30 movsx eax, word ptr [ecx+0x06]
    Push(c, c.ebx);  // 0009CA34 push ebx
    Push(c, c.esi);  // 0009CA35 push esi
    c.esi = R32(c.ecx);  // 0009CA36 mov esi, [ecx]
    Push(c, c.edi);  // 0009CA38 push edi
    c.edi = c.esi + c.eax * 4;  // 0009CA39 lea edi, [esi+eax*4]
    ua = c.esi; ub = c.edi;
    c.ebx = c.eax * 4 + 0xCu;  // 0009CA3E lea ebx, [eax*4+0x0C]
    if (ua == ub) goto loc_0009CA66;  // 0009CA45 jz 0x0009CA66
    Push(c, c.ebp);  // 0009CA47 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0009CA48 mov ebp, [esp+0x14]
    c.esp = c.esp;  // 0009CA4C lea esp, [esp]
loc_0009CA50:
    c.ecx = R32(c.esi);  // 0009CA50 mov ecx, [esi]
    if (c.ecx != 0) {  // 0009CA54 jz 0x0009CA5E
        c.eax = R32(c.ecx);  // 0009CA56 mov eax, [ecx]
        Push(c, c.ebp);  // 0009CA58 push ebp
        CallAt(c, R32(c.eax + 0x10u), 0x0009CA5C);  // 0009CA59 call [eax+0x10]
        c.ebx = c.ebx + c.eax;  // 0009CA5C add ebx, eax
    }
    c.esi = c.esi + 0x4u;  // 0009CA5E add esi, 0x04
    if (c.esi != c.edi) goto loc_0009CA50;  // 0009CA63 jnz 0x0009CA50
    c.ebp = Pop(c);  // 0009CA65 pop ebp
loc_0009CA66:
    c.edi = Pop(c);  // 0009CA66 pop edi
    c.esi = Pop(c);  // 0009CA67 pop esi
    c.eax = c.ebx;  // 0009CA68 mov eax, ebx
    c.ebx = Pop(c);  // 0009CA6A pop ebx
    return Ret(c, 0x4);  // 0009CA6B ret 0x04
}

// FxOp31_GetSize (0009CC90): (unused): 0x14 (ret 4)
void FxOp31_GetSize(X86Context& c) {
    c.eax = 0x14u;  // 0009CC90 mov eax, 0x14
    return Ret(c, 0x4);  // 0009CC95 ret 0x04
}

// FxTag_SMsh (0009CEF0): (): the tag 'SMsh' (0x534d7368)
void FxTag_SMsh(X86Context& c) {
    c.eax = 0x534D7368u;  // 0009CEF0 mov eax, 0x534D7368
    return Ret(c);  // 0009CEF5 ret
}

// FxOp1d5_GetSize (0009E180): (unused): 0x40 (ret 4)
void FxOp1d5_GetSize(X86Context& c) {
    c.eax = 0x40u;  // 0009E180 mov eax, 0x40
    return Ret(c, 0x4);  // 0009E185 ret 0x04
}

// FxTag_Shmp (0009E480): (): the tag 'Shmp' (0x53686d70)
void FxTag_Shmp(X86Context& c) {
    c.eax = 0x53686D70u;  // 0009E480 mov eax, 0x53686D70
    return Ret(c);  // 0009E485 ret
}

// FxOp_SetVec10 (0009E630): (&v), this in ecx: the four words of v copied to +0x10 (ret 4)
void FxOp_SetVec10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009E630 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 0009E634 mov edx, [eax]
    c.ecx = c.ecx + 0x10u;  // 0009E636 add ecx, 0x10
    W32(c.ecx, c.edx);  // 0009E639 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009E63B mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009E63E mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009E641 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0009E644 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0009E647 mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0009E64A mov [ecx+0x0C], eax
    return Ret(c, 0x4);  // 0009E64D ret 0x04
}

// FxTag_CRct (0009E650): (): the tag 'CRct' (0x43526374)
void FxTag_CRct(X86Context& c) {
    c.eax = 0x43526374u;  // 0009E650 mov eax, 0x43526374
    return Ret(c);  // 0009E655 ret
}

// FxTag_cUVr (0009E7C0): (): the tag 'cUVr' (0x63555672)
void FxTag_cUVr(X86Context& c) {
    c.eax = 0x63555672u;  // 0009E7C0 mov eax, 0x63555672
    return Ret(c);  // 0009E7C5 ret
}

// FxTag_UVRe (0009E900): (): the tag 'UVRe' (0x55565265)
void FxTag_UVRe(X86Context& c) {
    c.eax = 0x55565265u;  // 0009E900 mov eax, 0x55565265
    return Ret(c);  // 0009E905 ret
}

// FxTag_Rect (0009EA40): (): the tag 'Rect' (0x52656374)
void FxTag_Rect(X86Context& c) {
    c.eax = 0x52656374u;  // 0009EA40 mov eax, 0x52656374
    return Ret(c);  // 0009EA45 ret
}

// FxTag_CUVA (0009EB80): (): the tag 'CUVA' (0x43555641)
void FxTag_CUVA(X86Context& c) {
    c.eax = 0x43555641u;  // 0009EB80 mov eax, 0x43555641
    return Ret(c);  // 0009EB85 ret
}

// FxTag_CBlb (0009ECC0): (): the tag 'CBlb' (0x43426c62)
void FxTag_CBlb(X86Context& c) {
    c.eax = 0x43426C62u;  // 0009ECC0 mov eax, 0x43426C62
    return Ret(c);  // 0009ECC5 ret
}

// FxOpGrid_GetSize (0009ECD0): (unused): 0x50 (ret 4)
void FxOpGrid_GetSize(X86Context& c) {
    c.eax = 0x50u;  // 0009ECD0 mov eax, 0x50
    return Ret(c, 0x4);  // 0009ECD5 ret 0x04
}

// FxTag_UVAR (0009EE90): (): the tag 'UVAR' (0x55564152)
void FxTag_UVAR(X86Context& c) {
    c.eax = 0x55564152u;  // 0009EE90 mov eax, 0x55564152
    return Ret(c);  // 0009EE95 ret
}

// FxObject7C66F0_DeletingDtor (0009EEA0): (flags), this in ecx: the vtable set to 0x7c66f0, the object freed
// (0x11050) when bit 0 of flags is set; returns this (ret 4)
void FxObject7C66F0_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0009EEA5 push esi
    c.esi = c.ecx;  // 0009EEA6 mov esi, ecx
    W32(c.esi, 0x7C66F0u);  // 0009EEA8 mov dword ptr [esi], 0x7C66F0
    if ((ua & ub) != 0) {  // 0009EEAE jz 0x0009EEB9
        Push(c, c.esi);  // 0009EEB0 push esi
        CallAt(c, 0x00011050, 0x0009EEB6);  // 0009EEB1 call 0x00011050
        c.esp = c.esp + 0x4u;  // 0009EEB6 add esp, 0x04
    }
    c.eax = c.esi;  // 0009EEB9 mov eax, esi
    c.esi = Pop(c);  // 0009EEBB pop esi
    return Ret(c, 0x4);  // 0009EEBC ret 0x04
}

// FxOp53_GetSize (0009EEC0): (unused): 0x40 (ret 4)
void FxOp53_GetSize(X86Context& c) {
    c.eax = 0x40u;  // 0009EEC0 mov eax, 0x40
    return Ret(c, 0x4);  // 0009EEC5 ret 0x04
}

// FxTag_Blbo (0009F1C0): (): the tag 'Blbo' (0x426c626f)
void FxTag_Blbo(X86Context& c) {
    c.eax = 0x426C626Fu;  // 0009F1C0 mov eax, 0x426C626F
    return Ret(c);  // 0009F1C5 ret
}

// FxNop_9F240 (0009F240): (): does nothing
void FxNop_9F240(X86Context& c) {
    return Ret(c);  // 0009F240 ret
}

// FxClampF (000A0880): (hi), xmm1 the value, xmm0 the low end: xmm0 the low end when it is above the value, else hi
// when the value is above it, else the value
void FxClampF(X86Context& c) {
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_000A0893;  // 000A0883 jnbe 0x000A0893
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000A0885 movss xmm0, dword ptr [esp+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_000A0893;  // 000A088E jnbe 0x000A0893
    c.xmm[0] = c.xmm[1];  // 000A0890 movaps xmm0, xmm1
loc_000A0893:
    return Ret(c);  // 000A0893 ret
}

// FxSaturateF (000A08A0): xmm1 the value: xmm0 the value kept between 0 and 1 ([0x83eb20]): 0 when 0 is above it, 1
// when it is above 1
void FxSaturateF(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 000A08A0 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_000A08B8;  // 000A08A6 jnbe 0x000A08B8
    LoadSS(c, 0, R32(0x83EB20u));  // 000A08A8 movss xmm0, dword ptr [0x0083EB20]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_000A08B8;  // 000A08B3 jnbe 0x000A08B8
    c.xmm[0] = c.xmm[1];  // 000A08B5 movaps xmm0, xmm1
loc_000A08B8:
    return Ret(c);  // 000A08B8 ret
}

// FxAction8df0_Construct (000A08E0): (a, b, flags), this in ecx: FxAction_Init (0x9c520) with (a, b, 0, flags |
// 0x200), then the vtable 0x7c8df0; returns this (ret 0xc)
void FxAction8df0_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000A08E0 mov eax, [esp+0x0C]
    c.edx = R32(c.esp + 0x4u);  // 000A08E4 mov edx, [esp+0x04]
    Push(c, c.esi);  // 000A08E8 push esi
    c.eax = c.eax | 0x200u;  // 000A08E9 or eax, 0x200
    Push(c, c.eax);  // 000A08EE push eax
    c.esi = c.ecx;  // 000A08EF mov esi, ecx
    c.ecx = R32(c.esp + 0x10u);  // 000A08F1 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 000A08F5 push 0x00
    Push(c, c.ecx);  // 000A08F7 push ecx
    Push(c, c.edx);  // 000A08F8 push edx
    c.ecx = c.esi;  // 000A08F9 mov ecx, esi
    CallAt(c, 0x0009C520, 0x000A0900);  // 000A08FB call 0x0009C520
    W32(c.esi, 0x7C8DF0u);  // 000A0900 mov dword ptr [esi], 0x7C8DF0
    c.eax = c.esi;  // 000A0906 mov eax, esi
    c.esi = Pop(c);  // 000A0908 pop esi
    return Ret(c, 0xC);  // 000A0909 ret 0x0C
}

// FxWordTriples_FindEnd (000A0E20): (p): the address of the first 12-byte entry from p (three words each) with a word
// of -1
void FxWordTriples_FindEnd(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000A0E20 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 000A0E24 mov edx, [eax]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 000A0E26 or ecx, 0xFFFFFFFF
    if (c.edx == c.ecx) goto loc_000A0E44;  // 000A0E2B jz 0x000A0E44
    c.ecx = c.ecx;  // 000A0E2D lea ecx, [ecx]
loc_000A0E30:
    if (R32(c.eax + 0x4u) == c.ecx) goto loc_000A0E44;  // 000A0E33 jz 0x000A0E44
    if (R32(c.eax + 0x8u) == c.ecx) goto loc_000A0E44;  // 000A0E38 jz 0x000A0E44
    c.edx = R32(c.eax + 0xCu);  // 000A0E3A mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 000A0E3D add eax, 0x0C
    if (c.edx != c.ecx) goto loc_000A0E30;  // 000A0E42 jnz 0x000A0E30
loc_000A0E44:
    return Ret(c);  // 000A0E44 ret
}

// FxActionVec9330_Construct (000A4DE0): (&v), this in ecx: the vtable 0x7c9330 and the four words of v at +0x10;
// returns this (ret 4)
void FxActionVec9330_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000A4DE0 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 000A4DE4 mov eax, ecx
    Push(c, c.esi);  // 000A4DE6 push esi
    W32(c.eax, 0x7C9330u);  // 000A4DE7 mov dword ptr [eax], 0x7C9330
    c.esi = R32(c.edx);  // 000A4DED mov esi, [edx]
    c.ecx = c.eax + 0x10u;  // 000A4DEF lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 000A4DF2 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000A4DF4 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000A4DF7 mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000A4DFA mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000A4DFD mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000A4E00 mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000A4E03 mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 000A4E06 pop esi
    return Ret(c, 0x4);  // 000A4E07 ret 0x04
}

// FxActionVec9348_Construct (000A4E10): (&v), this in ecx: the vtable 0x7c9348 and the four words of v at +0x10;
// returns this (ret 4)
void FxActionVec9348_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000A4E10 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 000A4E14 mov eax, ecx
    Push(c, c.esi);  // 000A4E16 push esi
    W32(c.eax, 0x7C9348u);  // 000A4E17 mov dword ptr [eax], 0x7C9348
    c.esi = R32(c.edx);  // 000A4E1D mov esi, [edx]
    c.ecx = c.eax + 0x10u;  // 000A4E1F lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 000A4E22 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000A4E24 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000A4E27 mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000A4E2A mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000A4E2D mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000A4E30 mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000A4E33 mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 000A4E36 pop esi
    return Ret(c, 0x4);  // 000A4E37 ret 0x04
}

// FxActionVec9360_Construct (000A4E40): (&v), this in ecx: the vtable 0x7c9360 and the four words of v at +0x10;
// returns this (ret 4)
void FxActionVec9360_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000A4E40 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 000A4E44 mov eax, ecx
    Push(c, c.esi);  // 000A4E46 push esi
    W32(c.eax, 0x7C9360u);  // 000A4E47 mov dword ptr [eax], 0x7C9360
    c.esi = R32(c.edx);  // 000A4E4D mov esi, [edx]
    c.ecx = c.eax + 0x10u;  // 000A4E4F lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 000A4E52 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000A4E54 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000A4E57 mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000A4E5A mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000A4E5D mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000A4E60 mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000A4E63 mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 000A4E66 pop esi
    return Ret(c, 0x4);  // 000A4E67 ret 0x04
}

// FxActionVec9378_Construct (000A4E70): (&v), this in ecx: the vtable 0x7c9378 and the four words of v at +0x10;
// returns this (ret 4)
void FxActionVec9378_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000A4E70 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 000A4E74 mov eax, ecx
    Push(c, c.esi);  // 000A4E76 push esi
    W32(c.eax, 0x7C9378u);  // 000A4E77 mov dword ptr [eax], 0x7C9378
    c.esi = R32(c.edx);  // 000A4E7D mov esi, [edx]
    c.ecx = c.eax + 0x10u;  // 000A4E7F lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 000A4E82 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000A4E84 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000A4E87 mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000A4E8A mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000A4E8D mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000A4E90 mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000A4E93 mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 000A4E96 pop esi
    return Ret(c, 0x4);  // 000A4E97 ret 0x04
}

// FxReturnZero_A4EA0 (000A4EA0): (a, b): 0 (ret 8)
void FxReturnZero_A4EA0(X86Context& c) {
    c.eax = 0u;  // 000A4EA0 xor eax, eax
    return Ret(c, 0x8);  // 000A4EA2 ret 0x08
}

// FxReturnZero_A4EB0 (000A4EB0): (a, b): 0 (ret 8)
void FxReturnZero_A4EB0(X86Context& c) {
    c.eax = 0u;  // 000A4EB0 xor eax, eax
    return Ret(c, 0x8);  // 000A4EB2 ret 0x08
}

// FxReturnZero_A4EC0 (000A4EC0): (a, b): 0 (ret 8)
void FxReturnZero_A4EC0(X86Context& c) {
    c.eax = 0u;  // 000A4EC0 xor eax, eax
    return Ret(c, 0x8);  // 000A4EC2 ret 0x08
}

// FxTag_Sphe (000A63A0): (): the tag 'Sphe' (0x53706865)
void FxTag_Sphe(X86Context& c) {
    c.eax = 0x53706865u;  // 000A63A0 mov eax, 0x53706865
    return Ret(c);  // 000A63A5 ret
}

// FxDomainSphere_GetSize (000A63B0): (unused): 0x20 (ret 4)
void FxDomainSphere_GetSize(X86Context& c) {
    c.eax = 0x20u;  // 000A63B0 mov eax, 0x20
    return Ret(c, 0x4);  // 000A63B5 ret 0x04
}

// FxTag_YHSp (000A63C0): (): the tag 'YHSp' (0x59485370)
void FxTag_YHSp(X86Context& c) {
    c.eax = 0x59485370u;  // 000A63C0 mov eax, 0x59485370
    return Ret(c);  // 000A63C5 ret
}

// FxTag_ZHSp (000A63D0): (): the tag 'ZHSp' (0x5a485370)
void FxTag_ZHSp(X86Context& c) {
    c.eax = 0x5A485370u;  // 000A63D0 mov eax, 0x5A485370
    return Ret(c);  // 000A63D5 ret
}

// FxTag_SpSu (000A63E0): (): the tag 'SpSu' (0x53705375)
void FxTag_SpSu(X86Context& c) {
    c.eax = 0x53705375u;  // 000A63E0 mov eax, 0x53705375
    return Ret(c);  // 000A63E5 ret
}

// FxTag_Line (000A63F0): (): the tag 'Line' (0x4c696e65)
void FxTag_Line(X86Context& c) {
    c.eax = 0x4C696E65u;  // 000A63F0 mov eax, 0x4C696E65
    return Ret(c);  // 000A63F5 ret
}

// FxDomainLine_GetSize (000A6400): (unused): 0x30 (ret 4)
void FxDomainLine_GetSize(X86Context& c) {
    c.eax = 0x30u;  // 000A6400 mov eax, 0x30
    return Ret(c, 0x4);  // 000A6405 ret 0x04
}

// FxTag_Disc (000A6410): (): the tag 'Disc' (0x44697363)
void FxTag_Disc(X86Context& c) {
    c.eax = 0x44697363u;  // 000A6410 mov eax, 0x44697363
    return Ret(c);  // 000A6415 ret
}

// FxDomainDisc_GetSize (000A6420): (unused): 0x40 (ret 4)
void FxDomainDisc_GetSize(X86Context& c) {
    c.eax = 0x40u;  // 000A6420 mov eax, 0x40
    return Ret(c, 0x4);  // 000A6425 ret 0x04
}

// FxTag_Crcl (000A6430): (): the tag 'Crcl' (0x4372636c)
void FxTag_Crcl(X86Context& c) {
    c.eax = 0x4372636Cu;  // 000A6430 mov eax, 0x4372636C
    return Ret(c);  // 000A6435 ret
}

// FxCallA8390OnSelf (000A8380): this in ecx: 0xa8390 called with this pointing at a local holding this
void FxCallA8390OnSelf(X86Context& c) {
    Push(c, c.ecx);  // 000A8380 push ecx
    W32(c.esp, c.ecx);  // 000A8381 mov [esp], ecx
    c.ecx = c.esp;  // 000A8384 lea ecx, [esp]
    CallAt(c, 0x000A8390, 0x000A838C);  // 000A8387 call 0x000A8390
    c.ecx = Pop(c);  // 000A838C pop ecx
    return Ret(c);  // 000A838D ret
}

// FxCallAAE90OnSelf (000AAE80): this in ecx: 0xaae90 called with this pointing at a local holding this
void FxCallAAE90OnSelf(X86Context& c) {
    Push(c, c.ecx);  // 000AAE80 push ecx
    W32(c.esp, c.ecx);  // 000AAE81 mov [esp], ecx
    c.ecx = c.esp;  // 000AAE84 lea ecx, [esp]
    CallAt(c, 0x000AAE90, 0x000AAE8C);  // 000AAE87 call 0x000AAE90
    c.ecx = Pop(c);  // 000AAE8C pop ecx
    return Ret(c);  // 000AAE8D ret
}

// FxCallAC3B0OnSelf (000AC3A0): this in ecx: 0xac3b0 called with this pointing at a local holding this
void FxCallAC3B0OnSelf(X86Context& c) {
    Push(c, c.ecx);  // 000AC3A0 push ecx
    W32(c.esp, c.ecx);  // 000AC3A1 mov [esp], ecx
    c.ecx = c.esp;  // 000AC3A4 lea ecx, [esp]
    CallAt(c, 0x000AC3B0, 0x000AC3AC);  // 000AC3A7 call 0x000AC3B0
    c.ecx = Pop(c);  // 000AC3AC pop ecx
    return Ret(c);  // 000AC3AD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00094180) { decomp::FxSystems_Free(ctx); }
DECOMP_FUNC(00094840) { decomp::FxSystem_AddEmitterSlot(ctx); }
DECOMP_FUNC(00094870) { decomp::FxSystemPool_IsExhausted(ctx); }
DECOMP_FUNC(000948C0) { decomp::FxSystemPool_GetLimit(ctx); }
DECOMP_FUNC(000948D0) { decomp::FxSystem_MarkEffect(ctx); }
DECOMP_FUNC(000948F0) { decomp::FxSystem_SumEmitterC0(ctx); }
DECOMP_FUNC(00094940) { decomp::FxSystem_GetParamValue(ctx); }
DECOMP_FUNC(00094A80) { decomp::FxSystem_SetEmittersOrigin(ctx); }
DECOMP_FUNC(00095190) { decomp::FxSystem_Kill(ctx); }
DECOMP_FUNC(00095640) { decomp::FxSystemPool_Free(ctx); }
DECOMP_FUNC(00095A00) { decomp::apsPtrArray_InitCopy(ctx); }
DECOMP_FUNC(00096440) { decomp::FxEffectDef_SetElementFloat(ctx); }
DECOMP_FUNC(00096480) { decomp::FxEffectDef_SetElementFlag2(ctx); }
DECOMP_FUNC(00096570) { decomp::FxEffectDef_SetElementFlag1(ctx); }
DECOMP_FUNC(000965C0) { decomp::FxEffect_GetDataSize(ctx); }
DECOMP_FUNC(000966A0) { decomp::FxEffect_CanAllocStages(ctx); }
DECOMP_FUNC(00096990) { decomp::FxEffect_RemoveStage(ctx); }
DECOMP_FUNC(00096A30) { decomp::FxEffect_SetStageWord0(ctx); }
DECOMP_FUNC(00096A50) { decomp::FxEffect_SetStageObject(ctx); }
DECOMP_FUNC(00096AA0) { decomp::FxEffect_SetStageElements(ctx); }
DECOMP_FUNC(00096C00) { decomp::FxEffect_RemoveEmitter(ctx); }
DECOMP_FUNC(000970C0) { decomp::FxKillQueue_Push(ctx); }
DECOMP_FUNC(00097CC0) { decomp::FxVec3Words_GetSize(ctx); }
DECOMP_FUNC(00099240) { decomp::FxTag_1dBx(ctx); }
DECOMP_FUNC(00099330) { decomp::FxTag_3dBx(ctx); }
DECOMP_FUNC(00099540) { decomp::FxTag_1dPt(ctx); }
DECOMP_FUNC(00099550) { decomp::Fx1dPt_GetSize(ctx); }
DECOMP_FUNC(000995B0) { decomp::FxTag_3dPt(ctx); }
DECOMP_FUNC(000995C0) { decomp::Fx3dPt_GetSize(ctx); }
DECOMP_FUNC(00099690) { decomp::FxTag_1dBu(ctx); }
DECOMP_FUNC(000996A0) { decomp::Fx1dBu_GetSize(ctx); }
DECOMP_FUNC(00099990) { decomp::FxTag_3dBu(ctx); }
DECOMP_FUNC(000999A0) { decomp::Fx3dBu_GetSize(ctx); }
DECOMP_FUNC(0009A280) { decomp::FxObject7C57A0_DeletingDtor(ctx); }
DECOMP_FUNC(0009B6C0) { decomp::FxPool_SlotTableBytes(ctx); }
DECOMP_FUNC(0009B6D0) { decomp::FxPool_BlockBytes(ctx); }
DECOMP_FUNC(0009B7B0) { decomp::apsMemoryPool_Contains(ctx); }
DECOMP_FUNC(0009B7F0) { decomp::apsMemoryPool_LastFreeIndex(ctx); }
DECOMP_FUNC(0009B970) { decomp::apsAllocator_Alloc(ctx); }
DECOMP_FUNC(0009B980) { decomp::apsAllocator_Free(ctx); }
DECOMP_FUNC(0009B9A0) { decomp::FxReturnZero_9B9A0(ctx); }
DECOMP_FUNC(0009B9B0) { decomp::FxNop_9B9B0(ctx); }
DECOMP_FUNC(0009BB30) { decomp::apsPoolSet_CanAlloc(ctx); }
DECOMP_FUNC(0009BD90) { decomp::FxPools_GetPoolStats(ctx); }
DECOMP_FUNC(0009BDF0) { decomp::FxPools_GetField18(ctx); }
DECOMP_FUNC(0009BE00) { decomp::apsCanAlloc(ctx); }
DECOMP_FUNC(0009BE20) { decomp::apsAllocAligned(ctx); }
DECOMP_FUNC(0009BE40) { decomp::apsFree(ctx); }
DECOMP_FUNC(0009BE60) { decomp::apsCanAlloc2(ctx); }
DECOMP_FUNC(0009BED0) { decomp::FxGetObject909F04(ctx); }
DECOMP_FUNC(0009BF10) { decomp::apsPoolSet_Init(ctx); }
DECOMP_FUNC(0009C170) { decomp::apsPoolSet_ClearThunk(ctx); }
DECOMP_FUNC(0009C190) { decomp::FX_ShutdownParticleLibrary(ctx); }
DECOMP_FUNC(0009C260) { decomp::FxObject909F04_DeletingDtor(ctx); }
DECOMP_FUNC(0009C290) { decomp::apsPoolAlloc(ctx); }
DECOMP_FUNC(0009C2B0) { decomp::apsPoolsRelease(ctx); }
DECOMP_FUNC(0009C2C0) { decomp::apsPoolSetTag(ctx); }
DECOMP_FUNC(0009C2E0) { decomp::apsPoolSet_Destroy(ctx); }
DECOMP_FUNC(0009C370) { decomp::FxAction_GetDataSize(ctx); }
DECOMP_FUNC(0009CA30) { decomp::FxElementList_GetDataSize(ctx); }
DECOMP_FUNC(0009CC90) { decomp::FxOp31_GetSize(ctx); }
DECOMP_FUNC(0009CEF0) { decomp::FxTag_SMsh(ctx); }
DECOMP_FUNC(0009E180) { decomp::FxOp1d5_GetSize(ctx); }
DECOMP_FUNC(0009E480) { decomp::FxTag_Shmp(ctx); }
DECOMP_FUNC(0009E630) { decomp::FxOp_SetVec10(ctx); }
DECOMP_FUNC(0009E650) { decomp::FxTag_CRct(ctx); }
DECOMP_FUNC(0009E7C0) { decomp::FxTag_cUVr(ctx); }
DECOMP_FUNC(0009E900) { decomp::FxTag_UVRe(ctx); }
DECOMP_FUNC(0009EA40) { decomp::FxTag_Rect(ctx); }
DECOMP_FUNC(0009EB80) { decomp::FxTag_CUVA(ctx); }
DECOMP_FUNC(0009ECC0) { decomp::FxTag_CBlb(ctx); }
DECOMP_FUNC(0009ECD0) { decomp::FxOpGrid_GetSize(ctx); }
DECOMP_FUNC(0009EE90) { decomp::FxTag_UVAR(ctx); }
DECOMP_FUNC(0009EEA0) { decomp::FxObject7C66F0_DeletingDtor(ctx); }
DECOMP_FUNC(0009EEC0) { decomp::FxOp53_GetSize(ctx); }
DECOMP_FUNC(0009F1C0) { decomp::FxTag_Blbo(ctx); }
DECOMP_FUNC(0009F240) { decomp::FxNop_9F240(ctx); }
DECOMP_FUNC(000A0880) { decomp::FxClampF(ctx); }
DECOMP_FUNC(000A08A0) { decomp::FxSaturateF(ctx); }
DECOMP_FUNC(000A08E0) { decomp::FxAction8df0_Construct(ctx); }
DECOMP_FUNC(000A0E20) { decomp::FxWordTriples_FindEnd(ctx); }
DECOMP_FUNC(000A4DE0) { decomp::FxActionVec9330_Construct(ctx); }
DECOMP_FUNC(000A4E10) { decomp::FxActionVec9348_Construct(ctx); }
DECOMP_FUNC(000A4E40) { decomp::FxActionVec9360_Construct(ctx); }
DECOMP_FUNC(000A4E70) { decomp::FxActionVec9378_Construct(ctx); }
DECOMP_FUNC(000A4EA0) { decomp::FxReturnZero_A4EA0(ctx); }
DECOMP_FUNC(000A4EB0) { decomp::FxReturnZero_A4EB0(ctx); }
DECOMP_FUNC(000A4EC0) { decomp::FxReturnZero_A4EC0(ctx); }
DECOMP_FUNC(000A63A0) { decomp::FxTag_Sphe(ctx); }
DECOMP_FUNC(000A63B0) { decomp::FxDomainSphere_GetSize(ctx); }
DECOMP_FUNC(000A63C0) { decomp::FxTag_YHSp(ctx); }
DECOMP_FUNC(000A63D0) { decomp::FxTag_ZHSp(ctx); }
DECOMP_FUNC(000A63E0) { decomp::FxTag_SpSu(ctx); }
DECOMP_FUNC(000A63F0) { decomp::FxTag_Line(ctx); }
DECOMP_FUNC(000A6400) { decomp::FxDomainLine_GetSize(ctx); }
DECOMP_FUNC(000A6410) { decomp::FxTag_Disc(ctx); }
DECOMP_FUNC(000A6420) { decomp::FxDomainDisc_GetSize(ctx); }
DECOMP_FUNC(000A6430) { decomp::FxTag_Crcl(ctx); }
DECOMP_FUNC(000A8380) { decomp::FxCallA8390OnSelf(ctx); }
DECOMP_FUNC(000AAE80) { decomp::FxCallAAE90OnSelf(ctx); }
DECOMP_FUNC(000AC3A0) { decomp::FxCallAC3B0OnSelf(ctx); }
