// agent 2, round 17: NAL's shutdown, generic anim and codec helpers, drafted by tools/decomp/draft.py and reviewed
// against the game's listing, register for register (src/decomp/regs.h); checked with made-up cases
// (tools/decomp/tests/a2_r17.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_Shutdown (0007BA30): (): the animation system shut down: 0x8e0b0, 0x8dd00 and 0x8e310 called, the block cache
// at 0x903f9c freed (NAL_BlockCache_FreeAll), the string maps at 0x903fe0 and 0x903ff4 cleared (HashStrMap_Clear),
// the four objects at 0x909838, 0x909828, 0x909830 and 0x90982c deleted (vtable +0 with 1) when there, and the use
// count at 0x9098c8 lowered: at 0 the block at 0x9098d0 freed (0x939b0) and cleared
void NAL_Shutdown(X86Context& c) {
    CallAt(c, 0x0008E0B0, 0x0007BA35);  // 0007BA30 call 0x0008E0B0
    CallAt(c, 0x0008DD00, 0x0007BA3A);  // 0007BA35 call 0x0008DD00
    CallAt(c, 0x0008E310, 0x0007BA3F);  // 0007BA3A call 0x0008E310
    c.ecx = 0x903F9Cu;  // 0007BA3F mov ecx, 0x903F9C
    CallAt(c, 0x0008F170, 0x0007BA49);  // 0007BA44 call 0x0008F170
    c.ecx = 0x903FE0u;  // 0007BA49 mov ecx, 0x903FE0
    CallAt(c, 0x00094010, 0x0007BA53);  // 0007BA4E call 0x00094010
    c.ecx = 0x903FF4u;  // 0007BA53 mov ecx, 0x903FF4
    CallAt(c, 0x00094010, 0x0007BA5D);  // 0007BA58 call 0x00094010
    c.ecx = R32(0x909838u);  // 0007BA5D mov ecx, [0x00909838]
    if (c.ecx != 0) {  // 0007BA65 jz 0x0007BA6D
        c.eax = R32(c.ecx);  // 0007BA67 mov eax, [ecx]
        Push(c, 0x1u);  // 0007BA69 push 0x01
        CallAt(c, R32(c.eax), 0x0007BA6D);  // 0007BA6B call [eax]
    }
    c.ecx = R32(0x909828u);  // 0007BA6D mov ecx, [0x00909828]
    if (c.ecx != 0) {  // 0007BA75 jz 0x0007BA7D
        c.edx = R32(c.ecx);  // 0007BA77 mov edx, [ecx]
        Push(c, 0x1u);  // 0007BA79 push 0x01
        CallAt(c, R32(c.edx), 0x0007BA7D);  // 0007BA7B call [edx]
    }
    c.ecx = R32(0x909830u);  // 0007BA7D mov ecx, [0x00909830]
    if (c.ecx != 0) {  // 0007BA85 jz 0x0007BA8D
        c.eax = R32(c.ecx);  // 0007BA87 mov eax, [ecx]
        Push(c, 0x1u);  // 0007BA89 push 0x01
        CallAt(c, R32(c.eax), 0x0007BA8D);  // 0007BA8B call [eax]
    }
    c.ecx = R32(0x90982Cu);  // 0007BA8D mov ecx, [0x0090982C]
    if (c.ecx != 0) {  // 0007BA95 jz 0x0007BA9D
        c.edx = R32(c.ecx);  // 0007BA97 mov edx, [ecx]
        Push(c, 0x1u);  // 0007BA99 push 0x01
        CallAt(c, R32(c.edx), 0x0007BA9D);  // 0007BA9B call [edx]
    }
    W32(0x9098C8u, R32(0x9098C8u) - 1u);  // 0007BA9D dec [0x009098C8]
    if (R32(0x9098C8u) == 0) {  // 0007BAA3 jnz 0x0007BABD
        c.eax = R32(0x9098D0u);  // 0007BAA5 mov eax, [0x009098D0]
        Push(c, c.eax);  // 0007BAAA push eax
        CallAt(c, 0x000939B0, 0x0007BAB0);  // 0007BAAB call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007BAB0 add esp, 0x04
        W32(0x9098D0u, 0x0u);  // 0007BAB3 mov dword ptr [0x009098D0], 0x00
    }
    return Ret(c);  // 0007BABD ret
}

// NAL_GenericAnim_GetField60 (0007BC40): this in ecx: the +0x60 word
void NAL_GenericAnim_GetField60(X86Context& c) {
    c.eax = R32(c.ecx + 0x60u);  // 0007BC40 mov eax, [ecx+0x60]
    return Ret(c);  // 0007BC43 ret
}

// NAL_GenericAnim_GetEntry (0007BC50): (i), this in ecx: the first word of entry i (20 bytes each) of the table at
// +0x64 (ret 4)
void NAL_GenericAnim_GetEntry(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007BC50 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx + 0x64u);  // 0007BC54 mov ecx, [ecx+0x64]
    c.eax = c.eax + c.eax * 4;  // 0007BC57 lea eax, [eax+eax*4]
    c.eax = R32(c.ecx + c.eax * 4);  // 0007BC5A mov eax, [ecx+eax*4]
    return Ret(c, 0x4);  // 0007BC5D ret 0x04
}

// NAL_GenericAnim_EvaluatePoseThunk (0007BC60): a tail jump to NAL_GenericAnim_EvaluatePose (0x886f0)
void NAL_GenericAnim_EvaluatePoseThunk(X86Context& c) {
    return Jump(c, 0x000886F0);  // 0007BC60 jmp 0x000886F0
}

// NAL_GenericAnim_GetRootTransformThunk (0007BC70): a tail jump to NAL_GenericAnim_GetRootTransform (0x86d30)
void NAL_GenericAnim_GetRootTransformThunk(X86Context& c) {
    return Jump(c, 0x00086D30);  // 0007BC70 jmp 0x00086D30
}

// NAL_GenericAnim_GetFieldC8 (0007BC90): this in ecx: the address of +0xc8
void NAL_GenericAnim_GetFieldC8(X86Context& c) {
    c.eax = c.ecx + 0xC8u;  // 0007BC90 lea eax, [ecx+0xC8]
    return Ret(c);  // 0007BC96 ret
}

// NAL_GenericAnim_NewAnimState (0007BCA0): this in ecx: an anim state allocated (16 bytes, 0x93950) and set up for
// this (NAL_AnimState_Init with (this, 0)); returns it, or 0
void NAL_GenericAnim_NewAnimState(X86Context& c) {
    goto loc_0007BCB0;  // 0007BCA0 jmp 0x0007BCB0
loc_0007BCB0:
    Push(c, c.esi);  // 0007BCB0 push esi
    Push(c, 0x0u);  // 0007BCB1 push 0x00
    Push(c, 0x4u);  // 0007BCB3 push 0x04
    Push(c, 0x10u);  // 0007BCB5 push 0x10
    c.esi = c.ecx;  // 0007BCB7 mov esi, ecx
    CallAt(c, 0x00093950, 0x0007BCBE);  // 0007BCB9 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0007BCBE add esp, 0x0C
    if (c.eax != 0) {  // 0007BCC3 jz 0x0007BCD1
        Push(c, 0x0u);  // 0007BCC5 push 0x00
        Push(c, c.esi);  // 0007BCC7 push esi
        c.ecx = c.eax;  // 0007BCC8 mov ecx, eax
        CallAt(c, 0x00087AD0, 0x0007BCCF);  // 0007BCCA call 0x00087AD0
        c.esi = Pop(c);  // 0007BCCF pop esi
        return Ret(c);  // 0007BCD0 ret
    }
    c.eax = 0u;  // 0007BCD1 xor eax, eax
    c.esi = Pop(c);  // 0007BCD3 pop esi
    return Ret(c);  // 0007BCD4 ret
}

// NAL_GenericAnim_CopyAnimState (0007BCE0): (dst, src): dst made a copy of src (NAL_AnimState_Copy) (ret 8)
void NAL_GenericAnim_CopyAnimState(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007BCE0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0007BCE4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0007BCE8 push eax
    CallAt(c, 0x00086E50, 0x0007BCEE);  // 0007BCE9 call 0x00086E50
    return Ret(c, 0x8);  // 0007BCEE ret 0x08
}

// NAL_GenericAnim_BlendAnimStates (0007BD00): (a, b, c, d): NAL_AnimState_Blend called with the four (ret 0x10)
void NAL_GenericAnim_BlendAnimStates(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0007BD00 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0007BD04 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0007BD08 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0007BD0C push eax
    c.eax = R32(c.esp + 0x8u);  // 0007BD0D mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0007BD11 push ecx
    Push(c, c.edx);  // 0007BD12 push edx
    Push(c, c.eax);  // 0007BD13 push eax
    CallAt(c, 0x00087890, 0x0007BD19);  // 0007BD14 call 0x00087890
    c.esp = c.esp + 0x10u;  // 0007BD19 add esp, 0x10
    return Ret(c, 0x10);  // 0007BD1C ret 0x10
}

// NAL_BudgetAlloc_Alloc (0007BD90): (size), this in ecx: when the used count (+8) plus size stays within the budget
// (+4), the count raised and a block of size bytes (aligned 16) allocated (0x93950); else 0 (ret 4)
void NAL_BudgetAlloc_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x8u);  // 0007BD90 mov eax, [ecx+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007BD93 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0007BD97 push esi
    c.esi = R32(c.ecx + 0x4u);  // 0007BD98 mov esi, [ecx+0x04]
    c.eax = c.eax + c.edx;  // 0007BD9B add eax, edx
    ua = c.eax; ub = c.esi;
    c.esi = Pop(c);  // 0007BD9F pop esi
    if (int32_t(ua) <= int32_t(ub)) {  // 0007BDA0 jnle 0x0007BDB5
        Push(c, 0x0u);  // 0007BDA2 push 0x00
        Push(c, 0x10u);  // 0007BDA4 push 0x10
        Push(c, c.edx);  // 0007BDA6 push edx
        W32(c.ecx + 0x8u, c.eax);  // 0007BDA7 mov [ecx+0x08], eax
        CallAt(c, 0x00093950, 0x0007BDAF);  // 0007BDAA call 0x00093950
        c.esp = c.esp + 0xCu;  // 0007BDAF add esp, 0x0C
        return Ret(c, 0x4);  // 0007BDB2 ret 0x04
    }
    c.eax = 0u;  // 0007BDB5 xor eax, eax
    return Ret(c, 0x4);  // 0007BDB7 ret 0x04
}

// NAL_BudgetAlloc_Free (0007BDC0): (block, size), this in ecx: the used count (+8) lowered by size and the block
// freed (0x939b0) (ret 8)
void NAL_BudgetAlloc_Free(X86Context& c) {
    c.edx = R32(c.ecx + 0x8u);  // 0007BDC0 mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x8u);  // 0007BDC3 mov eax, [esp+0x08]
    c.edx = c.edx - c.eax;  // 0007BDC7 sub edx, eax
    W32(c.ecx + 0x8u, c.edx);  // 0007BDC9 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x4u);  // 0007BDCC mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0007BDD0 push ecx
    CallAt(c, 0x000939B0, 0x0007BDD6);  // 0007BDD1 call 0x000939B0
    c.ecx = Pop(c);  // 0007BDD6 pop ecx
    return Ret(c, 0x8);  // 0007BDD7 ret 0x08
}

// NAL_Object83760C_DeletingDtor (0007BDE0): (flags), this in ecx: the vtable set to 0x83760c, the object freed
// (0x11050) when bit 0 of flags is set; returns this (ret 4)
void NAL_Object83760C_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0007BDE5 push esi
    c.esi = c.ecx;  // 0007BDE6 mov esi, ecx
    W32(c.esi, 0x83760Cu);  // 0007BDE8 mov dword ptr [esi], 0x83760C
    if ((ua & ub) != 0) {  // 0007BDEE jz 0x0007BDF9
        Push(c, c.esi);  // 0007BDF0 push esi
        CallAt(c, 0x00011050, 0x0007BDF6);  // 0007BDF1 call 0x00011050
        c.esp = c.esp + 0x4u;  // 0007BDF6 add esp, 0x04
    }
    c.eax = c.esi;  // 0007BDF9 mov eax, esi
    c.esi = Pop(c);  // 0007BDFB pop esi
    return Ret(c, 0x4);  // 0007BDFC ret 0x04
}

// NAL_GetTypeTag909821 (0007BE00): (): the address 0x909821 (a type tag)
void NAL_GetTypeTag909821(X86Context& c) {
    c.eax = 0x909821u;  // 0007BE00 mov eax, 0x909821
    return Ret(c);  // 0007BE05 ret
}

// NAL_GetTypeTag909823 (0007BE20): (): the address 0x909823 (a type tag)
void NAL_GetTypeTag909823(X86Context& c) {
    c.eax = 0x909823u;  // 0007BE20 mov eax, 0x909823
    return Ret(c);  // 0007BE25 ret
}

// NAL_GetTypeTag909825 (0007BE50): (): the address 0x909825 (a type tag)
void NAL_GetTypeTag909825(X86Context& c) {
    c.eax = 0x909825u;  // 0007BE50 mov eax, 0x909825
    return Ret(c);  // 0007BE55 ret
}

// NAL_GetTypeTag909822 (0007BEA0): (): the address 0x909822 (a type tag)
void NAL_GetTypeTag909822(X86Context& c) {
    c.eax = 0x909822u;  // 0007BEA0 mov eax, 0x909822
    return Ret(c);  // 0007BEA5 ret
}

// NAL_GetStateSize50 (0007BEB0): (): 0x50
void NAL_GetStateSize50(X86Context& c) {
    c.eax = 0x50u;  // 0007BEB0 mov eax, 0x50
    return Ret(c);  // 0007BEB5 ret
}

// NAL_Codec_CountChannels (0007C110): (track, &count, unused): the count raised by one for each of the track's
// channels (+0x28); returns the channel count (ret 0xc)
void NAL_Codec_CountChannels(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0007C110 mov edx, [esp+0x04]
    c.ecx = R32(c.edx + 0x28u);  // 0007C114 mov ecx, [edx+0x28]
    c.eax = 0u;  // 0007C117 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0007C12D;  // 0007C11B jle 0x0007C12D
    c.ecx = R32(c.esp + 0x8u);  // 0007C11D mov ecx, [esp+0x08]
    Push(c, c.esi);  // 0007C121 push esi
loc_0007C122:
    W32(c.ecx, R32(c.ecx) + 1u);  // 0007C122 inc [ecx]
    c.esi = R32(c.edx + 0x28u);  // 0007C124 mov esi, [edx+0x28]
    c.eax = c.eax + 1u;  // 0007C127 inc eax
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0007C122;  // 0007C12A jl 0x0007C122
    c.esi = Pop(c);  // 0007C12C pop esi
loc_0007C12D:
    return Ret(c, 0xC);  // 0007C12D ret 0x0C
}

// NAL_Codec_SkipChannels (0007C130): (codec, &out, &cursor, unused): out and the cursor aligned to 4; for each
// channel of the codec's track (+4: first +0x24, count +0x28) whose bit is set in the mask (codec +0's +0x54): the
// cursor moved past a length word and that many bytes, out (when not null) given the data's address and a zero flag
// and moved 8 bytes on, and the count codec +0xc points to raised (ret 0x10)
void NAL_Codec_SkipChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007C130 push ecx
    Push(c, c.ebp);  // 0007C131 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007C132 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 0007C136 mov eax, [ebp+0x0C]
    Push(c, c.edi);  // 0007C139 push edi
    c.edi = R32(c.esp + 0x14u);  // 0007C13A mov edi, [esp+0x14]
    c.ecx = R32(c.edi);  // 0007C13E mov ecx, [edi]
    c.ecx = c.ecx + 0x3u;  // 0007C140 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007C143 and ecx, 0xFFFFFFFC
    W32(c.edi, c.ecx);  // 0007C146 mov [edi], ecx
    W32(c.esp + 0x8u, c.eax);  // 0007C148 mov [esp+0x08], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007C14C mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C14F mov ecx, [eax+0x28]
    c.edx = 0u;  // 0007C152 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0007C156 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_0007C1C8;  // 0007C15A jle 0x0007C1C8
    Push(c, c.ebx);  // 0007C15C push ebx
    Push(c, c.esi);  // 0007C15D push esi
    c.esi = R32(c.esp + 0x20u);  // 0007C15E mov esi, [esp+0x20]
loc_0007C162:
    c.ecx = R32(c.eax + 0x24u);  // 0007C162 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0007C165 add ecx, edx
    c.eax = c.ecx;  // 0007C167 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C169 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C16A and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C16D add eax, edx
    c.edx = R32(c.ebp);  // 0007C16F mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007C172 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C175 and ecx, 0x1F
    c.ebx = 0x1u;  // 0007C178 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0007C17D shl ebx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C17F sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebx) != 0) {  // 0007C185 jz 0x0007C1B3
        c.eax = R32(c.esi);  // 0007C187 mov eax, [esi]
        c.eax = c.eax + 0x3u;  // 0007C189 add eax, 0x03
        c.eax = c.eax & 0xFFFFFFFCu;  // 0007C18C and eax, 0xFFFFFFFC
        W32(c.esi, c.eax);  // 0007C18F mov [esi], eax
        c.ecx = R32(c.edi);  // 0007C191 mov ecx, [edi]
        c.edx = R32(c.eax);  // 0007C193 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0007C195 add eax, 0x04
        ua = c.ecx;
        W32(c.esi, c.eax);  // 0007C19A mov [esi], eax
        if (ua != 0) {  // 0007C19C jz 0x0007C1A4
            W32(c.ecx, c.eax);  // 0007C19E mov [ecx], eax
            W8(c.ecx + 0x4u, uint8_t(0x0u));  // 0007C1A0 mov byte ptr [ecx+0x04], 0x00
        }
        c.ebx = R32(c.esi);  // 0007C1A4 mov ebx, [esi]
        c.eax = R32(c.esp + 0x10u);  // 0007C1A6 mov eax, [esp+0x10]
        c.ebx = c.ebx + c.edx;  // 0007C1AA add ebx, edx
        W32(c.esi, c.ebx);  // 0007C1AC mov [esi], ebx
        W32(c.edi, R32(c.edi) + 0x8u);  // 0007C1AE add dword ptr [edi], 0x08
        W32(c.eax, R32(c.eax) + 1u);  // 0007C1B1 inc [eax]
    }
    c.edx = R32(c.esp + 0x18u);  // 0007C1B3 mov edx, [esp+0x18]
    c.eax = R32(c.ebp + 0x4u);  // 0007C1B7 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C1BA mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0007C1BD inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 0007C1C0 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0007C162;  // 0007C1C4 jl 0x0007C162
    c.esi = Pop(c);  // 0007C1C6 pop esi
    c.ebx = Pop(c);  // 0007C1C7 pop ebx
loc_0007C1C8:
    c.edi = Pop(c);  // 0007C1C8 pop edi
    c.ebp = Pop(c);  // 0007C1C9 pop ebp
    c.ecx = Pop(c);  // 0007C1CA pop ecx
    return Ret(c, 0x10);  // 0007C1CB ret 0x10
}

// NAL_Codec_ReadChannels (0007C1D0): (codec, &n, &out, unused, unused, a, b): out aligned to 4; for each channel
// whose bit is set in the codec's mask: NAL_RleReader_ReadBytes (0x7c260) on out (as this) with (n, b, a), out moved
// 8 bytes on, n and the count codec +0xc points to raised (ret 0x1c)
void NAL_Codec_ReadChannels(X86Context& c) {
    Push(c, c.ecx);  // 0007C1D0 push ecx
    Push(c, c.ebx);  // 0007C1D1 push ebx
    Push(c, c.ebp);  // 0007C1D2 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0007C1D3 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp + 0xCu);  // 0007C1D7 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 0007C1DA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0007C1DB mov esi, [esp+0x1C]
    c.ecx = R32(c.esi);  // 0007C1DF mov ecx, [esi]
    c.ecx = c.ecx + 0x3u;  // 0007C1E1 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0007C1E4 and ecx, 0xFFFFFFFC
    W32(c.esi, c.ecx);  // 0007C1E7 mov [esi], ecx
    W32(c.esp + 0xCu, c.eax);  // 0007C1E9 mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x4u);  // 0007C1ED mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C1F0 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0007C1F3 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_0007C258;  // 0007C1F7 jle 0x0007C258
    Push(c, c.edi);  // 0007C1F9 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0007C1FA mov edi, [esp+0x1C]
    c.edi = c.edi;  // 0007C1FE mov edi, edi
loc_0007C200:
    c.ecx = R32(c.eax + 0x24u);  // 0007C200 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0007C203 add ecx, ebx
    c.eax = c.ecx;  // 0007C205 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007C207 cdq
    c.edx = c.edx & 0x1Fu;  // 0007C208 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0007C20B add eax, edx
    c.edx = R32(c.ebp);  // 0007C20D mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0007C210 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0007C213 and ecx, 0x1F
    c.ebp = 0x1u;  // 0007C216 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0007C21B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0007C21D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0007C223 jz 0x0007C248
        c.eax = R32(c.esp + 0x2Cu);  // 0007C225 mov eax, [esp+0x2C]
        c.ecx = R32(c.esp + 0x30u);  // 0007C229 mov ecx, [esp+0x30]
        c.edx = R32(c.edi);  // 0007C22D mov edx, [edi]
        Push(c, c.eax);  // 0007C22F push eax
        Push(c, c.ecx);  // 0007C230 push ecx
        c.ecx = R32(c.esi);  // 0007C231 mov ecx, [esi]
        Push(c, c.edx);  // 0007C233 push edx
        CallAt(c, 0x0007C260, 0x0007C239);  // 0007C234 call 0x0007C260
        c.ebp = R32(c.esi);  // 0007C239 mov ebp, [esi]
        c.eax = R32(c.esp + 0x10u);  // 0007C23B mov eax, [esp+0x10]
        c.ebp = c.ebp + 0x8u;  // 0007C23F add ebp, 0x08
        W32(c.esi, c.ebp);  // 0007C242 mov [esi], ebp
        W32(c.edi, R32(c.edi) + 1u);  // 0007C244 inc [edi]
        W32(c.eax, R32(c.eax) + 1u);  // 0007C246 inc [eax]
    }
    c.ebp = R32(c.esp + 0x18u);  // 0007C248 mov ebp, [esp+0x18]
    c.eax = R32(c.ebp + 0x4u);  // 0007C24C mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0007C24F mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0007C252 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0007C200;  // 0007C255 jl 0x0007C200
    c.edi = Pop(c);  // 0007C257 pop edi
loc_0007C258:
    c.esi = Pop(c);  // 0007C258 pop esi
    c.ebp = Pop(c);  // 0007C259 pop ebp
    c.ebx = Pop(c);  // 0007C25A pop ebx
    c.ecx = Pop(c);  // 0007C25B pop ecx
    return Ret(c, 0x1C);  // 0007C25C ret 0x1C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0007BA30) { decomp::NAL_Shutdown(ctx); }
DECOMP_FUNC(0007BC40) { decomp::NAL_GenericAnim_GetField60(ctx); }
DECOMP_FUNC(0007BC50) { decomp::NAL_GenericAnim_GetEntry(ctx); }
DECOMP_FUNC(0007BC60) { decomp::NAL_GenericAnim_EvaluatePoseThunk(ctx); }
DECOMP_FUNC(0007BC70) { decomp::NAL_GenericAnim_GetRootTransformThunk(ctx); }
DECOMP_FUNC(0007BC90) { decomp::NAL_GenericAnim_GetFieldC8(ctx); }
DECOMP_FUNC(0007BCA0) { decomp::NAL_GenericAnim_NewAnimState(ctx); }
DECOMP_FUNC(0007BCE0) { decomp::NAL_GenericAnim_CopyAnimState(ctx); }
DECOMP_FUNC(0007BD00) { decomp::NAL_GenericAnim_BlendAnimStates(ctx); }
DECOMP_FUNC(0007BD90) { decomp::NAL_BudgetAlloc_Alloc(ctx); }
DECOMP_FUNC(0007BDC0) { decomp::NAL_BudgetAlloc_Free(ctx); }
DECOMP_FUNC(0007BDE0) { decomp::NAL_Object83760C_DeletingDtor(ctx); }
DECOMP_FUNC(0007BE00) { decomp::NAL_GetTypeTag909821(ctx); }
DECOMP_FUNC(0007BE20) { decomp::NAL_GetTypeTag909823(ctx); }
DECOMP_FUNC(0007BE50) { decomp::NAL_GetTypeTag909825(ctx); }
DECOMP_FUNC(0007BEA0) { decomp::NAL_GetTypeTag909822(ctx); }
DECOMP_FUNC(0007BEB0) { decomp::NAL_GetStateSize50(ctx); }
DECOMP_FUNC(0007C110) { decomp::NAL_Codec_CountChannels(ctx); }
DECOMP_FUNC(0007C130) { decomp::NAL_Codec_SkipChannels(ctx); }
DECOMP_FUNC(0007C1D0) { decomp::NAL_Codec_ReadChannels(ctx); }
