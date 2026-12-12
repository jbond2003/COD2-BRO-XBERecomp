// agent 2, round 15: NGL's resource helpers and skip lists, drafted by tools/decomp/draft.py and reviewed against the
// game's listing, register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r15.h).
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// AlignedAllocator_DeletingDtor (00094100): (flags), this in ecx: the vtable set back to the base's (0x7c4d90), the
// object freed (0x11050) when bit 0 of flags is set; returns this (ret 4)
void AlignedAllocator_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00094105 push esi
    c.esi = c.ecx;  // 00094106 mov esi, ecx
    W32(c.esi, 0x7C4D90u);  // 00094108 mov dword ptr [esi], 0x7C4D90
    if ((ua & ub) != 0) {  // 0009410E jz 0x00094119
        Push(c, c.esi);  // 00094110 push esi
        CallAt(c, 0x00011050, 0x00094116);  // 00094111 call 0x00011050
        c.esp = c.esp + 0x4u;  // 00094116 add esp, 0x04
    }
    c.eax = c.esi;  // 00094119 mov eax, esi
    c.esi = Pop(c);  // 0009411B pop esi
    return Ret(c, 0x4);  // 0009411C ret 0x04
}
// HashStrMap_Clear (00094010): this in ecx (+0 the bucket array, +4 the sentinel, whose +0x28 is the first entry):
// every entry removed (HashStrMap_Remove 0x93dc0) until the first is the bucket array's own, then the bucket array and
// the sentinel freed (Mem_AlignedFree 0x939b0) and both fields cleared
void HashStrMap_Clear(X86Context& c) {
    Push(c, c.esi);  // 00094010 push esi
    c.esi = c.ecx;  // 00094011 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00094013 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_00094033;  // 00094018 jz 0x00094033
    c.eax = R32(c.eax + 0x28u);  // 0009401A mov eax, [eax+0x28]
    if (c.eax == R32(c.esi)) goto loc_00094033;  // 0009401F jz 0x00094033
loc_00094021:
    Push(c, c.eax);  // 00094021 push eax
    c.ecx = c.esi;  // 00094022 mov ecx, esi
    CallAt(c, 0x00093DC0, 0x00094029);  // 00094024 call 0x00093DC0
    c.eax = R32(c.esi + 0x4u);  // 00094029 mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x28u);  // 0009402C mov eax, [eax+0x28]
    if (c.eax != R32(c.esi)) goto loc_00094021;  // 00094031 jnz 0x00094021
loc_00094033:
    c.eax = R32(c.esi);  // 00094033 mov eax, [esi]
    if (c.eax != 0) {  // 00094037 jz 0x00094042
        Push(c, c.eax);  // 00094039 push eax
        CallAt(c, 0x000939B0, 0x0009403F);  // 0009403A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0009403F add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4u);  // 00094042 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 00094047 jz 0x00094052
        Push(c, c.eax);  // 00094049 push eax
        CallAt(c, 0x000939B0, 0x0009404F);  // 0009404A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0009404F add esp, 0x04
    }
    W32(c.esi, 0x0u);  // 00094052 mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 00094058 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0009405F pop esi
    return Ret(c);  // 00094060 ret
}
// The skip lists below (this in ecx: +0x08 the head node, +0x0C the top level in use; a node: +0 its key object,
// +4 + 4 * i its next node on level i) are sorted by a key of eight words (compared as unsigned words, the first
// first) at a fixed offset in the key object.

// nglSkipList_Remove (0007AD80): (key) the node whose key object is key itself (its key at +0) taken out of every
// level it is on and freed (Mem_AlignedFree), the top level lowered past the levels left empty; 1, or 0 when there
// is no such node (an equal key in another object is not it) (ret 4)
void nglSkipList_Remove(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x54u;  // 0007AD80 sub esp, 0x54
    c.eax = R32(c.ecx + 0x8u);  // 0007AD83 mov eax, [ecx+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0007AD88 mov [esp+0x10], ecx
    if (ua == 0) {  // 0007AD8C jnz 0x0007AD96
        SetLow8(c.eax, 0u);  // 0007AD8E xor al, al
        c.esp = c.esp + 0x54u;  // 0007AD90 add esp, 0x54
        return Ret(c, 0x4);  // 0007AD93 ret 0x04
    }
    Push(c, c.ebx);  // 0007AD96 push ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 0007AD97 mov ebx, [esp+0x5C]
    Push(c, c.esi);  // 0007AD9B push esi
    c.esi = R32(c.ecx + 0xCu);  // 0007AD9C mov esi, [ecx+0x0C]
    Push(c, c.edi);  // 0007AD9F push edi
    c.edi = c.eax;  // 0007ADA0 mov edi, eax
    c.eax = c.esi * 4;  // 0007ADA2 lea eax, [esi*4]
    W32(c.esp + 0x14u, c.edi);  // 0007ADA9 mov [esp+0x14], edi
    W32(c.esp + 0xCu, c.esi);  // 0007ADAD mov [esp+0x0C], esi
    W32(c.esp + 0x18u, c.esi);  // 0007ADB1 mov [esp+0x18], esi
    W32(c.esp + 0x10u, c.eax);  // 0007ADB5 mov [esp+0x10], eax
    Push(c, c.ebp);  // 0007ADB9 push ebp
    c.ebx = c.ebx;  // 0007ADBA lea ebx, [ebx]
loc_0007ADC0:
    c.edx = R32(c.eax + c.edi * 1 + 0x4u);  // 0007ADC0 mov edx, [eax+edi*1+0x04]
    if (c.edx == 0) goto loc_0007AE0A;  // 0007ADC6 jz 0x0007AE0A
loc_0007ADC8:
    c.edi = R32(c.edx);  // 0007ADC8 mov edi, [edx]
    c.esi = c.edi;  // 0007ADCA mov esi, edi
    c.eax = 0u;  // 0007ADCC xor eax, eax
    c.ecx = c.ebx;  // 0007ADCE mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 0007ADD0 sub esi, ebx
loc_0007ADD2:
    c.ebp = R32(c.esi + c.ecx * 1);  // 0007ADD2 mov ebp, [esi+ecx*1]
    if (c.ebp == R32(c.ecx)) {  // 0007ADD7 jnz 0x0007ADE4
        c.eax = c.eax + 1u;  // 0007ADD9 inc eax
        c.ecx = c.ecx + 0x4u;  // 0007ADDA add ecx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_0007ADD2;  // 0007ADE0 jl 0x0007ADD2
        goto loc_0007AE06;  // 0007ADE2 jmp 0x0007AE06
    }
    c.ecx = R32(c.edi + c.eax * 4);  // 0007ADE4 mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx + c.eax * 4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 0007ADEA sbb eax, eax
    c.eax = c.eax & 0x2u;  // 0007ADEC and eax, 0x02
    c.eax = c.eax - 1u;  // 0007ADEF dec eax
    ua = c.eax;
    W32(c.esp + 0x68u, c.eax);  // 0007ADF0 mov [esp+0x68], eax
    if (int32_t(ua) >= 0) goto loc_0007AE06;  // 0007ADF4 jns 0x0007AE06
    c.ecx = R32(c.esp + 0x14u);  // 0007ADF6 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 0007ADFA mov [esp+0x18], edx
    c.edx = R32(c.ecx + c.edx * 1 + 0x4u);  // 0007ADFE mov edx, [ecx+edx*1+0x04]
    if (c.edx != 0) goto loc_0007ADC8;  // 0007AE04 jnz 0x0007ADC8
loc_0007AE06:
    c.esi = R32(c.esp + 0x10u);  // 0007AE06 mov esi, [esp+0x10]
loc_0007AE0A:
    c.eax = R32(c.esp + 0x14u);  // 0007AE0A mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 0007AE0E mov ecx, [esp+0x1C]
    c.edi = R32(c.esp + 0x18u);  // 0007AE12 mov edi, [esp+0x18]
    c.ecx = c.ecx - 1u;  // 0007AE16 dec ecx
    W32(c.esp + c.eax * 1 + 0x24u, c.edi);  // 0007AE17 mov [esp+eax*1+0x24], edi
    c.eax = c.eax - 0x4u;  // 0007AE1B sub eax, 0x04
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 0007AE20 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.eax);  // 0007AE24 mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_0007ADC0;  // 0007AE28 jnl 0x0007ADC0
    ua = c.edx;
    c.ebp = Pop(c);  // 0007AE2C pop ebp
    if (ua == 0) goto loc_0007AE8D;  // 0007AE2D jz 0x0007AE8D
    if (R32(c.edx) != c.ebx) goto loc_0007AE8D;  // 0007AE31 jnz 0x0007AE8D
    c.eax = 0u;  // 0007AE33 xor eax, eax
    if (int32_t(c.esi) < 0) goto loc_0007AE58;  // 0007AE37 jl 0x0007AE58
    c.edi = c.edx + 0x4u;  // 0007AE39 lea edi, [edx+0x04]
    c.esp = c.esp;  // 0007AE3C lea esp, [esp]
loc_0007AE40:
    c.ecx = R32(c.esp + c.eax * 4 + 0x20u);  // 0007AE40 mov ecx, [esp+eax*4+0x20]
    if (R32(c.ecx + c.eax * 4 + 0x4u) != c.edx) goto loc_0007AE58;  // 0007AE48 jnz 0x0007AE58
    c.ebx = R32(c.edi);  // 0007AE4A mov ebx, [edi]
    W32(c.ecx + c.eax * 4 + 0x4u, c.ebx);  // 0007AE4C mov [ecx+eax*4+0x04], ebx
    c.eax = c.eax + 1u;  // 0007AE50 inc eax
    c.edi = c.edi + 0x4u;  // 0007AE51 add edi, 0x04
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0007AE40;  // 0007AE56 jle 0x0007AE40
loc_0007AE58:
    Push(c, c.edx);  // 0007AE58 push edx
    CallAt(c, 0x000939B0, 0x0007AE5E);  // 0007AE59 call 0x000939B0
    c.eax = R32(c.esp + 0x20u);  // 0007AE5E mov eax, [esp+0x20]
    c.edx = R32(c.eax + 0x8u);  // 0007AE62 mov edx, [eax+0x08]
    c.ecx = R32(c.edx + c.esi * 4 + 0x4u);  // 0007AE65 mov ecx, [edx+esi*4+0x04]
    c.esp = c.esp + 0x4u;  // 0007AE69 add esp, 0x04
    if (c.ecx != 0) goto loc_0007AE7F;  // 0007AE6E jnz 0x0007AE7F
loc_0007AE70:
    if (int32_t(c.esi) <= 0) goto loc_0007AE7F;  // 0007AE72 jle 0x0007AE7F
    c.ecx = R32(c.eax + 0x8u);  // 0007AE74 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx + c.esi * 4);  // 0007AE77 mov edx, [ecx+esi*4]
    c.esi = c.esi - 1u;  // 0007AE7A dec esi
    if (c.edx == 0) goto loc_0007AE70;  // 0007AE7D jz 0x0007AE70
loc_0007AE7F:
    c.edi = Pop(c);  // 0007AE7F pop edi
    W32(c.eax + 0xCu, c.esi);  // 0007AE80 mov [eax+0x0C], esi
    c.esi = Pop(c);  // 0007AE83 pop esi
    SetLow8(c.eax, 0x1u);  // 0007AE84 mov al, 0x01
    c.ebx = Pop(c);  // 0007AE86 pop ebx
    c.esp = c.esp + 0x54u;  // 0007AE87 add esp, 0x54
    return Ret(c, 0x4);  // 0007AE8A ret 0x04
loc_0007AE8D:
    c.edi = Pop(c);  // 0007AE8D pop edi
    c.esi = Pop(c);  // 0007AE8E pop esi
    SetLow8(c.eax, 0u);  // 0007AE8F xor al, al
    c.ebx = Pop(c);  // 0007AE91 pop ebx
    c.esp = c.esp + 0x54u;  // 0007AE92 add esp, 0x54
    return Ret(c, 0x4);  // 0007AE95 ret 0x04
}
// AnimManager_SkipListRemove (0007BED0): the same with the key at +0x10 of the key object
void AnimManager_SkipListRemove(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x58u;  // 0007BED0 sub esp, 0x58
    c.eax = R32(c.ecx + 0x8u);  // 0007BED3 mov eax, [ecx+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0007BED8 mov [esp+0x10], ecx
    if (ua == 0) {  // 0007BEDC jnz 0x0007BEE6
        SetLow8(c.eax, 0u);  // 0007BEDE xor al, al
        c.esp = c.esp + 0x58u;  // 0007BEE0 add esp, 0x58
        return Ret(c, 0x4);  // 0007BEE3 ret 0x04
    }
    Push(c, c.ebx);  // 0007BEE6 push ebx
    c.ebx = R32(c.esp + 0x60u);  // 0007BEE7 mov ebx, [esp+0x60]
    Push(c, c.edi);  // 0007BEEB push edi
    c.edi = R32(c.ecx + 0xCu);  // 0007BEEC mov edi, [ecx+0x0C]
    c.edx = c.eax;  // 0007BEEF mov edx, eax
    c.eax = c.edi * 4;  // 0007BEF1 lea eax, [edi*4]
    Push(c, c.ebp);  // 0007BEF8 push ebp
    c.ebx = c.ebx + 0x10u;  // 0007BEF9 add ebx, 0x10
    W32(c.esp + 0x14u, c.edx);  // 0007BEFC mov [esp+0x14], edx
    W32(c.esp + 0xCu, c.edi);  // 0007BF00 mov [esp+0x0C], edi
    W32(c.esp + 0x18u, c.edi);  // 0007BF04 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.eax);  // 0007BF08 mov [esp+0x10], eax
    Push(c, c.esi);  // 0007BF0C push esi
    c.ecx = c.ecx;  // 0007BF0D lea ecx, [ecx]
loc_0007BF10:
    c.esi = R32(c.eax + c.edx * 1 + 0x4u);  // 0007BF10 mov esi, [eax+edx*1+0x04]
    if (c.esi == 0) goto loc_0007BF5F;  // 0007BF16 jz 0x0007BF5F
loc_0007BF18:
    c.ecx = R32(c.esi);  // 0007BF18 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0007BF1A add ecx, 0x10
    c.edi = c.ecx;  // 0007BF1D mov edi, ecx
    c.eax = 0u;  // 0007BF1F xor eax, eax
    c.edx = c.ebx;  // 0007BF21 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 0007BF23 sub edi, ebx
loc_0007BF25:
    c.ebp = R32(c.edi + c.edx * 1);  // 0007BF25 mov ebp, [edi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 0007BF2A jnz 0x0007BF37
        c.eax = c.eax + 1u;  // 0007BF2C inc eax
        c.edx = c.edx + 0x4u;  // 0007BF2D add edx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_0007BF25;  // 0007BF33 jl 0x0007BF25
        goto loc_0007BF5B;  // 0007BF35 jmp 0x0007BF5B
    }
    c.edx = R32(c.ebx + c.eax * 4);  // 0007BF37 mov edx, [ebx+eax*4]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0007BF3A mov ecx, [ecx+eax*4]
    c.edx = (c.edx < c.ecx) ? 0xFFFFFFFFu : 0u;  // 0007BF3F sbb edx, edx
    c.edx = c.edx & 0x2u;  // 0007BF41 and edx, 0x02
    c.edx = c.edx - 1u;  // 0007BF44 dec edx
    ua = c.edx;
    W32(c.esp + 0x24u, c.edx);  // 0007BF45 mov [esp+0x24], edx
    if (int32_t(ua) >= 0) goto loc_0007BF5B;  // 0007BF49 jns 0x0007BF5B
    c.eax = R32(c.esp + 0x14u);  // 0007BF4B mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 0007BF4F mov [esp+0x18], esi
    c.esi = R32(c.eax + c.esi * 1 + 0x4u);  // 0007BF53 mov esi, [eax+esi*1+0x04]
    if (c.esi != 0) goto loc_0007BF18;  // 0007BF59 jnz 0x0007BF18
loc_0007BF5B:
    c.edi = R32(c.esp + 0x10u);  // 0007BF5B mov edi, [esp+0x10]
loc_0007BF5F:
    c.eax = R32(c.esp + 0x14u);  // 0007BF5F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 0007BF63 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 0007BF67 mov edx, [esp+0x18]
    c.ecx = c.ecx - 1u;  // 0007BF6B dec ecx
    W32(c.esp + c.eax * 1 + 0x28u, c.edx);  // 0007BF6C mov [esp+eax*1+0x28], edx
    c.eax = c.eax - 0x4u;  // 0007BF70 sub eax, 0x04
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 0007BF75 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.eax);  // 0007BF79 mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_0007BF10;  // 0007BF7D jnl 0x0007BF10
    if (c.esi == 0) goto loc_0007BFE2;  // 0007BF81 jz 0x0007BFE2
    c.ecx = R32(c.esp + 0x6Cu);  // 0007BF83 mov ecx, [esp+0x6C]
    if (R32(c.esi) != c.ecx) goto loc_0007BFE2;  // 0007BF89 jnz 0x0007BFE2
    c.eax = 0u;  // 0007BF8B xor eax, eax
    if (int32_t(c.edi) < 0) goto loc_0007BFAC;  // 0007BF8F jl 0x0007BFAC
    c.edx = c.esi + 0x4u;  // 0007BF91 lea edx, [esi+0x04]
loc_0007BF94:
    c.ecx = R32(c.esp + c.eax * 4 + 0x28u);  // 0007BF94 mov ecx, [esp+eax*4+0x28]
    if (R32(c.ecx + c.eax * 4 + 0x4u) != c.esi) goto loc_0007BFAC;  // 0007BF9C jnz 0x0007BFAC
    c.ebx = R32(c.edx);  // 0007BF9E mov ebx, [edx]
    W32(c.ecx + c.eax * 4 + 0x4u, c.ebx);  // 0007BFA0 mov [ecx+eax*4+0x04], ebx
    c.eax = c.eax + 1u;  // 0007BFA4 inc eax
    c.edx = c.edx + 0x4u;  // 0007BFA5 add edx, 0x04
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_0007BF94;  // 0007BFAA jle 0x0007BF94
loc_0007BFAC:
    Push(c, c.esi);  // 0007BFAC push esi
    CallAt(c, 0x000939B0, 0x0007BFB2);  // 0007BFAD call 0x000939B0
    c.eax = R32(c.esp + 0x24u);  // 0007BFB2 mov eax, [esp+0x24]
    c.edx = R32(c.eax + 0x8u);  // 0007BFB6 mov edx, [eax+0x08]
    c.ecx = R32(c.edx + c.edi * 4 + 0x4u);  // 0007BFB9 mov ecx, [edx+edi*4+0x04]
    c.esp = c.esp + 0x4u;  // 0007BFBD add esp, 0x04
    if (c.ecx != 0) goto loc_0007BFD3;  // 0007BFC2 jnz 0x0007BFD3
loc_0007BFC4:
    if (int32_t(c.edi) <= 0) goto loc_0007BFD3;  // 0007BFC6 jle 0x0007BFD3
    c.ecx = R32(c.eax + 0x8u);  // 0007BFC8 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx + c.edi * 4);  // 0007BFCB mov edx, [ecx+edi*4]
    c.edi = c.edi - 1u;  // 0007BFCE dec edi
    if (c.edx == 0) goto loc_0007BFC4;  // 0007BFD1 jz 0x0007BFC4
loc_0007BFD3:
    c.esi = Pop(c);  // 0007BFD3 pop esi
    c.ebp = Pop(c);  // 0007BFD4 pop ebp
    W32(c.eax + 0xCu, c.edi);  // 0007BFD5 mov [eax+0x0C], edi
    c.edi = Pop(c);  // 0007BFD8 pop edi
    SetLow8(c.eax, 0x1u);  // 0007BFD9 mov al, 0x01
    c.ebx = Pop(c);  // 0007BFDB pop ebx
    c.esp = c.esp + 0x58u;  // 0007BFDC add esp, 0x58
    return Ret(c, 0x4);  // 0007BFDF ret 0x04
loc_0007BFE2:
    c.esi = Pop(c);  // 0007BFE2 pop esi
    c.ebp = Pop(c);  // 0007BFE3 pop ebp
    c.edi = Pop(c);  // 0007BFE4 pop edi
    SetLow8(c.eax, 0u);  // 0007BFE5 xor al, al
    c.ebx = Pop(c);  // 0007BFE7 pop ebx
    c.esp = c.esp + 0x58u;  // 0007BFE8 add esp, 0x58
    return Ret(c, 0x4);  // 0007BFEB ret 0x04
}
// NalManager_SkipListRemoveKey8 (0007BFF0): the same with the key at +0x08 of the key object
void NalManager_SkipListRemoveKey8(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x58u;  // 0007BFF0 sub esp, 0x58
    c.eax = R32(c.ecx + 0x8u);  // 0007BFF3 mov eax, [ecx+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0007BFF8 mov [esp+0x10], ecx
    if (ua == 0) {  // 0007BFFC jnz 0x0007C006
        SetLow8(c.eax, 0u);  // 0007BFFE xor al, al
        c.esp = c.esp + 0x58u;  // 0007C000 add esp, 0x58
        return Ret(c, 0x4);  // 0007C003 ret 0x04
    }
    Push(c, c.ebx);  // 0007C006 push ebx
    c.ebx = R32(c.esp + 0x60u);  // 0007C007 mov ebx, [esp+0x60]
    Push(c, c.edi);  // 0007C00B push edi
    c.edi = R32(c.ecx + 0xCu);  // 0007C00C mov edi, [ecx+0x0C]
    c.edx = c.eax;  // 0007C00F mov edx, eax
    c.eax = c.edi * 4;  // 0007C011 lea eax, [edi*4]
    Push(c, c.ebp);  // 0007C018 push ebp
    c.ebx = c.ebx + 0x8u;  // 0007C019 add ebx, 0x08
    W32(c.esp + 0x14u, c.edx);  // 0007C01C mov [esp+0x14], edx
    W32(c.esp + 0xCu, c.edi);  // 0007C020 mov [esp+0x0C], edi
    W32(c.esp + 0x18u, c.edi);  // 0007C024 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.eax);  // 0007C028 mov [esp+0x10], eax
    Push(c, c.esi);  // 0007C02C push esi
    c.ecx = c.ecx;  // 0007C02D lea ecx, [ecx]
loc_0007C030:
    c.esi = R32(c.eax + c.edx * 1 + 0x4u);  // 0007C030 mov esi, [eax+edx*1+0x04]
    if (c.esi == 0) goto loc_0007C07F;  // 0007C036 jz 0x0007C07F
loc_0007C038:
    c.ecx = R32(c.esi);  // 0007C038 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0007C03A add ecx, 0x08
    c.edi = c.ecx;  // 0007C03D mov edi, ecx
    c.eax = 0u;  // 0007C03F xor eax, eax
    c.edx = c.ebx;  // 0007C041 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 0007C043 sub edi, ebx
loc_0007C045:
    c.ebp = R32(c.edi + c.edx * 1);  // 0007C045 mov ebp, [edi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 0007C04A jnz 0x0007C057
        c.eax = c.eax + 1u;  // 0007C04C inc eax
        c.edx = c.edx + 0x4u;  // 0007C04D add edx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_0007C045;  // 0007C053 jl 0x0007C045
        goto loc_0007C07B;  // 0007C055 jmp 0x0007C07B
    }
    c.edx = R32(c.ebx + c.eax * 4);  // 0007C057 mov edx, [ebx+eax*4]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0007C05A mov ecx, [ecx+eax*4]
    c.edx = (c.edx < c.ecx) ? 0xFFFFFFFFu : 0u;  // 0007C05F sbb edx, edx
    c.edx = c.edx & 0x2u;  // 0007C061 and edx, 0x02
    c.edx = c.edx - 1u;  // 0007C064 dec edx
    ua = c.edx;
    W32(c.esp + 0x24u, c.edx);  // 0007C065 mov [esp+0x24], edx
    if (int32_t(ua) >= 0) goto loc_0007C07B;  // 0007C069 jns 0x0007C07B
    c.eax = R32(c.esp + 0x14u);  // 0007C06B mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 0007C06F mov [esp+0x18], esi
    c.esi = R32(c.eax + c.esi * 1 + 0x4u);  // 0007C073 mov esi, [eax+esi*1+0x04]
    if (c.esi != 0) goto loc_0007C038;  // 0007C079 jnz 0x0007C038
loc_0007C07B:
    c.edi = R32(c.esp + 0x10u);  // 0007C07B mov edi, [esp+0x10]
loc_0007C07F:
    c.eax = R32(c.esp + 0x14u);  // 0007C07F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 0007C083 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 0007C087 mov edx, [esp+0x18]
    c.ecx = c.ecx - 1u;  // 0007C08B dec ecx
    W32(c.esp + c.eax * 1 + 0x28u, c.edx);  // 0007C08C mov [esp+eax*1+0x28], edx
    c.eax = c.eax - 0x4u;  // 0007C090 sub eax, 0x04
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 0007C095 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.eax);  // 0007C099 mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_0007C030;  // 0007C09D jnl 0x0007C030
    if (c.esi == 0) goto loc_0007C102;  // 0007C0A1 jz 0x0007C102
    c.ecx = R32(c.esp + 0x6Cu);  // 0007C0A3 mov ecx, [esp+0x6C]
    if (R32(c.esi) != c.ecx) goto loc_0007C102;  // 0007C0A9 jnz 0x0007C102
    c.eax = 0u;  // 0007C0AB xor eax, eax
    if (int32_t(c.edi) < 0) goto loc_0007C0CC;  // 0007C0AF jl 0x0007C0CC
    c.edx = c.esi + 0x4u;  // 0007C0B1 lea edx, [esi+0x04]
loc_0007C0B4:
    c.ecx = R32(c.esp + c.eax * 4 + 0x28u);  // 0007C0B4 mov ecx, [esp+eax*4+0x28]
    if (R32(c.ecx + c.eax * 4 + 0x4u) != c.esi) goto loc_0007C0CC;  // 0007C0BC jnz 0x0007C0CC
    c.ebx = R32(c.edx);  // 0007C0BE mov ebx, [edx]
    W32(c.ecx + c.eax * 4 + 0x4u, c.ebx);  // 0007C0C0 mov [ecx+eax*4+0x04], ebx
    c.eax = c.eax + 1u;  // 0007C0C4 inc eax
    c.edx = c.edx + 0x4u;  // 0007C0C5 add edx, 0x04
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_0007C0B4;  // 0007C0CA jle 0x0007C0B4
loc_0007C0CC:
    Push(c, c.esi);  // 0007C0CC push esi
    CallAt(c, 0x000939B0, 0x0007C0D2);  // 0007C0CD call 0x000939B0
    c.eax = R32(c.esp + 0x24u);  // 0007C0D2 mov eax, [esp+0x24]
    c.edx = R32(c.eax + 0x8u);  // 0007C0D6 mov edx, [eax+0x08]
    c.ecx = R32(c.edx + c.edi * 4 + 0x4u);  // 0007C0D9 mov ecx, [edx+edi*4+0x04]
    c.esp = c.esp + 0x4u;  // 0007C0DD add esp, 0x04
    if (c.ecx != 0) goto loc_0007C0F3;  // 0007C0E2 jnz 0x0007C0F3
loc_0007C0E4:
    if (int32_t(c.edi) <= 0) goto loc_0007C0F3;  // 0007C0E6 jle 0x0007C0F3
    c.ecx = R32(c.eax + 0x8u);  // 0007C0E8 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx + c.edi * 4);  // 0007C0EB mov edx, [ecx+edi*4]
    c.edi = c.edi - 1u;  // 0007C0EE dec edi
    if (c.edx == 0) goto loc_0007C0E4;  // 0007C0F1 jz 0x0007C0E4
loc_0007C0F3:
    c.esi = Pop(c);  // 0007C0F3 pop esi
    c.ebp = Pop(c);  // 0007C0F4 pop ebp
    W32(c.eax + 0xCu, c.edi);  // 0007C0F5 mov [eax+0x0C], edi
    c.edi = Pop(c);  // 0007C0F8 pop edi
    SetLow8(c.eax, 0x1u);  // 0007C0F9 mov al, 0x01
    c.ebx = Pop(c);  // 0007C0FB pop ebx
    c.esp = c.esp + 0x58u;  // 0007C0FC add esp, 0x58
    return Ret(c, 0x4);  // 0007C0FF ret 0x04
loc_0007C102:
    c.esi = Pop(c);  // 0007C102 pop esi
    c.ebp = Pop(c);  // 0007C103 pop ebp
    c.edi = Pop(c);  // 0007C104 pop edi
    SetLow8(c.eax, 0u);  // 0007C105 xor al, al
    c.ebx = Pop(c);  // 0007C107 pop ebx
    c.esp = c.esp + 0x58u;  // 0007C108 add esp, 0x58
    return Ret(c, 0x4);  // 0007C10B ret 0x04
}
// nglResourceManager_Add (0007AF20): (key) this + 4 is a skip list as above (key at +0); the game jumps into the
// insert at 0x69E00 (code of no function of its own, translated here with it): the key object of the node with an equal key returned
// when there is one, else a node of a random level (0x64040, the top level raised by one at most) allocated
// (Mem_AlignedAlloc), linked in after the last node below the key on each level, and 0 returned (ret 4)
void nglResourceManager_Add(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0007AF20;
loc_00069E00:
    c.esp = c.esp - 0x4Cu;  // 00069E00 sub esp, 0x4C
    Push(c, c.ebx);  // 00069E03 push ebx
    Push(c, c.ebp);  // 00069E04 push ebp
    c.ebp = c.ecx;  // 00069E05 mov ebp, ecx
    c.eax = R32(c.ebp + 0x8u);  // 00069E07 mov eax, [ebp+0x08]
    ua = c.eax;
    Push(c, c.esi);  // 00069E0C push esi
    Push(c, c.edi);  // 00069E0D push edi
    W32(c.esp + 0x10u, c.ebp);  // 00069E0E mov [esp+0x10], ebp
    if (ua == 0) {  // 00069E12 jnz 0x00069E19
        CallAt(c, 0x00066760, 0x00069E19);  // 00069E14 call 0x00066760
    }
    c.ecx = R32(c.ebp + 0x8u);  // 00069E19 mov ecx, [ebp+0x08]
    c.eax = R32(c.ebp + 0xCu);  // 00069E1C mov eax, [ebp+0x0C]
    c.ebx = R32(c.esp + 0x60u);  // 00069E1F mov ebx, [esp+0x60]
    W32(c.esp + 0x18u, c.ecx);  // 00069E23 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.eax);  // 00069E27 mov [esp+0x14], eax
    goto loc_00069E30;  // 00069E2B jmp 0x00069E30
loc_00069E30:
    c.edx = R32(c.ecx + c.eax * 4 + 0x4u);  // 00069E30 mov edx, [ecx+eax*4+0x04]
    if (c.edx == 0) goto loc_00069E7A;  // 00069E36 jz 0x00069E7A
loc_00069E38:
    c.edi = R32(c.edx);  // 00069E38 mov edi, [edx]
    c.esi = c.edi;  // 00069E3A mov esi, edi
    c.eax = 0u;  // 00069E3C xor eax, eax
    c.ecx = c.ebx;  // 00069E3E mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 00069E40 sub esi, ebx
loc_00069E42:
    c.ebp = R32(c.esi + c.ecx * 1);  // 00069E42 mov ebp, [esi+ecx*1]
    if (c.ebp == R32(c.ecx)) {  // 00069E47 jnz 0x00069E54
        c.eax = c.eax + 1u;  // 00069E49 inc eax
        c.ecx = c.ecx + 0x4u;  // 00069E4A add ecx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00069E42;  // 00069E50 jl 0x00069E42
        goto loc_00069E76;  // 00069E52 jmp 0x00069E76
    }
    c.ecx = R32(c.edi + c.eax * 4);  // 00069E54 mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx + c.eax * 4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00069E5A sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00069E5C and eax, 0x02
    c.eax = c.eax - 1u;  // 00069E5F dec eax
    ua = c.eax;
    W32(c.esp + 0x60u, c.eax);  // 00069E60 mov [esp+0x60], eax
    if (int32_t(ua) >= 0) goto loc_00069E76;  // 00069E64 jns 0x00069E76
    c.ecx = R32(c.esp + 0x14u);  // 00069E66 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 00069E6A mov [esp+0x18], edx
    c.edx = R32(c.edx + c.ecx * 4 + 0x4u);  // 00069E6E mov edx, [edx+ecx*4+0x04]
    if (c.edx != 0) goto loc_00069E38;  // 00069E74 jnz 0x00069E38
loc_00069E76:
    c.ebp = R32(c.esp + 0x10u);  // 00069E76 mov ebp, [esp+0x10]
loc_00069E7A:
    c.eax = R32(c.esp + 0x14u);  // 00069E7A mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00069E7E mov ecx, [esp+0x18]
    W32(c.esp + c.eax * 4 + 0x1Cu, c.ecx);  // 00069E82 mov [esp+eax*4+0x1C], ecx
    c.eax = c.eax - 1u;  // 00069E86 dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00069E87 mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_00069E30;  // 00069E8B jns 0x00069E30
    if (c.edx == 0) goto loc_00069EBC;  // 00069E8F jz 0x00069EBC
    c.edx = R32(c.edx);  // 00069E91 mov edx, [edx]
    c.edi = c.edx;  // 00069E93 mov edi, edx
    c.esi = 0u;  // 00069E95 xor esi, esi
    c.ecx = c.ebx;  // 00069E97 mov ecx, ebx
    c.edi = c.edi - c.ebx;  // 00069E99 sub edi, ebx
    goto loc_00069EA0;  // 00069E9B jmp 0x00069EA0
loc_00069EA0:
    c.eax = R32(c.edi + c.ecx * 1);  // 00069EA0 mov eax, [edi+ecx*1]
    if (c.eax != R32(c.ecx)) goto loc_00069EBC;  // 00069EA5 jnz 0x00069EBC
    c.esi = c.esi + 1u;  // 00069EA7 inc esi
    c.ecx = c.ecx + 0x4u;  // 00069EA8 add ecx, 0x04
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00069EA0;  // 00069EAE jl 0x00069EA0
    c.edi = Pop(c);  // 00069EB0 pop edi
    c.esi = Pop(c);  // 00069EB1 pop esi
    c.ebp = Pop(c);  // 00069EB2 pop ebp
    c.eax = c.edx;  // 00069EB3 mov eax, edx
    c.ebx = Pop(c);  // 00069EB5 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00069EB6 add esp, 0x4C
    return Ret(c, 0x4);  // 00069EB9 ret 0x04
loc_00069EBC:
    c.ecx = c.ebp;  // 00069EBC mov ecx, ebp
    CallAt(c, 0x00064040, 0x00069EC3);  // 00069EBE call 0x00064040
    c.esi = c.eax;  // 00069EC3 mov esi, eax
    c.eax = R32(c.ebp + 0xCu);  // 00069EC5 mov eax, [ebp+0x0C]
    if (int32_t(c.esi) > int32_t(c.eax)) {  // 00069ECA jle 0x00069ED9
        c.ecx = R32(c.ebp + 0x8u);  // 00069ECC mov ecx, [ebp+0x08]
        c.esi = c.eax + 0x1u;  // 00069ECF lea esi, [eax+0x01]
        W32(c.ebp + 0xCu, c.esi);  // 00069ED2 mov [ebp+0x0C], esi
        W32(c.esp + c.esi * 4 + 0x1Cu, c.ecx);  // 00069ED5 mov [esp+esi*4+0x1C], ecx
    }
    Push(c, 0x0u);  // 00069ED9 push 0x00
    c.edx = c.esi * 4 + 0x8u;  // 00069EDB lea edx, [esi*4+0x08]
    Push(c, 0x4u);  // 00069EE2 push 0x04
    Push(c, c.edx);  // 00069EE4 push edx
    CallAt(c, 0x00093950, 0x00069EEA);  // 00069EE5 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00069EEA add esp, 0x0C
    W32(c.eax, c.ebx);  // 00069EED mov [eax], ebx
    c.edx = c.eax + c.esi * 4 + 0x4u;  // 00069EEF lea edx, [eax+esi*4+0x04]
loc_00069EF3:
    c.ecx = R32(c.esp + c.esi * 4 + 0x1Cu);  // 00069EF3 mov ecx, [esp+esi*4+0x1C]
    c.edi = R32(c.ecx + c.esi * 4 + 0x4u);  // 00069EF7 mov edi, [ecx+esi*4+0x04]
    W32(c.edx, c.edi);  // 00069EFB mov [edx], edi
    W32(c.ecx + c.esi * 4 + 0x4u, c.eax);  // 00069EFD mov [ecx+esi*4+0x04], eax
    c.esi = c.esi - 1u;  // 00069F01 dec esi
    c.edx = c.edx - 0x4u;  // 00069F02 sub edx, 0x04
    if (int32_t(c.esi) >= 0) goto loc_00069EF3;  // 00069F07 jnl 0x00069EF3
    c.edi = Pop(c);  // 00069F09 pop edi
    c.esi = Pop(c);  // 00069F0A pop esi
    c.ebp = Pop(c);  // 00069F0B pop ebp
    c.eax = 0u;  // 00069F0C xor eax, eax
    c.ebx = Pop(c);  // 00069F0E pop ebx
    c.esp = c.esp + 0x4Cu;  // 00069F0F add esp, 0x4C
    return Ret(c, 0x4);  // 00069F12 ret 0x04
loc_0007AF20:
    c.ecx = c.ecx + 0x4u;  // 0007AF20 add ecx, 0x04
    goto loc_00069E00;  // 0007AF23 jmp 0x00069E00
}

// The string maps below (this in ecx: +0 the end node, whose key is above every other, +4 the head node, +0x10 the
// top level in use) are skip lists of nodes with their key (eight words, compared as unsigned words, the first
// first) at +0, a value at +0x20, a count of users at +0x24 and their next node on level i at +0x28 + 4 * i.

// ShaderCache_FindOrAdd (00093C70): (key, value): the count of the node with an equal key raised by one (its count
// returned in ecx, eax the node), else a node of a random level (0x93C30, the top level raised by one at most)
// allocated (Mem_AlignedAlloc) with the key, the value and a count of 1, linked in after the last node below the key
// on each level, and 0 returned (ret 8)
void ShaderCache_FindOrAdd(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x50u;  // 00093C70 sub esp, 0x50
    Push(c, c.ebx);  // 00093C73 push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 00093C74 mov ebx, [ecx+0x04]
    Push(c, c.ebp);  // 00093C77 push ebp
    c.eax = 0x28u;  // 00093C78 mov eax, 0x28
    c.edx = c.esp + 0x18u;  // 00093C7D lea edx, [esp+0x18]
    Push(c, c.esi);  // 00093C81 push esi
    c.esi = R32(c.esp + 0x60u);  // 00093C82 mov esi, [esp+0x60]
    W32(c.esp + 0x14u, c.ecx);  // 00093C86 mov [esp+0x14], ecx
    c.ecx = R32(c.ecx + 0x10u);  // 00093C8A mov ecx, [ecx+0x10]
    c.eax = c.eax - c.edx;  // 00093C8D sub eax, edx
    Push(c, c.edi);  // 00093C8F push edi
    W32(c.esp + 0x10u, c.ecx);  // 00093C90 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.eax);  // 00093C94 mov [esp+0x14], eax
    goto loc_00093CA0;  // 00093C98 jmp 0x00093CA0
loc_00093C9A:
    c.eax = R32(c.esp + 0x14u);  // 00093C9A mov eax, [esp+0x14]
    c.edi = c.edi;  // 00093C9E mov edi, edi
loc_00093CA0:
    c.eax = c.eax + c.ecx * 4;  // 00093CA0 lea eax, [eax+ecx*4]
    c.ecx = c.esp + c.eax * 1 + 0x20u;  // 00093CA3 lea ecx, [esp+eax*1+0x20]
    W32(c.esp + 0x64u, c.ecx);  // 00093CA7 mov [esp+0x64], ecx
    goto loc_00093CB0;  // 00093CAB jmp 0x00093CB0
loc_00093CB0:
    c.edx = R32(c.esp + 0x64u);  // 00093CB0 mov edx, [esp+0x64]
    c.eax = R32(c.edx + c.ebx * 1);  // 00093CB4 mov eax, [edx+ebx*1]
    c.edi = c.eax;  // 00093CB7 mov edi, eax
    c.ecx = 0u;  // 00093CB9 xor ecx, ecx
    c.edx = c.esi;  // 00093CBB mov edx, esi
    c.edi = c.edi - c.esi;  // 00093CBD sub edi, esi
loc_00093CC0:
    c.ebp = R32(c.edi + c.edx * 1);  // 00093CC0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_00093D08;  // 00093CC5 jnz 0x00093D08
    c.ecx = c.ecx + 1u;  // 00093CC7 inc ecx
    c.edx = c.edx + 0x4u;  // 00093CC8 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00093CC0;  // 00093CCE jl 0x00093CC0
loc_00093CD0:
    c.ecx = R32(c.esp + 0x10u);  // 00093CD0 mov ecx, [esp+0x10]
    W32(c.esp + c.ecx * 4 + 0x20u, c.ebx);  // 00093CD4 mov [esp+ecx*4+0x20], ebx
    c.ecx = c.ecx - 1u;  // 00093CD8 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00093CD9 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00093C9A;  // 00093CDD jns 0x00093C9A
    c.edi = c.eax;  // 00093CDF mov edi, eax
    c.edx = 0u;  // 00093CE1 xor edx, edx
    c.ecx = c.esi;  // 00093CE3 mov ecx, esi
    c.edi = c.edi - c.esi;  // 00093CE5 sub edi, esi
loc_00093CE7:
    c.ebx = R32(c.ecx + c.edi * 1);  // 00093CE7 mov ebx, [ecx+edi*1]
    if (c.ebx != R32(c.ecx)) goto loc_00093D1E;  // 00093CEC jnz 0x00093D1E
    c.edx = c.edx + 1u;  // 00093CEE inc edx
    c.ecx = c.ecx + 0x4u;  // 00093CEF add ecx, 0x04
    if (int32_t(c.edx) < int32_t(0x8u)) goto loc_00093CE7;  // 00093CF5 jl 0x00093CE7
    c.ecx = R32(c.eax + 0x24u);  // 00093CF7 mov ecx, [eax+0x24]
    c.edi = Pop(c);  // 00093CFA pop edi
    c.esi = Pop(c);  // 00093CFB pop esi
    c.ecx = c.ecx + 1u;  // 00093CFC inc ecx
    c.ebp = Pop(c);  // 00093CFD pop ebp
    W32(c.eax + 0x24u, c.ecx);  // 00093CFE mov [eax+0x24], ecx
    c.ebx = Pop(c);  // 00093D01 pop ebx
    c.esp = c.esp + 0x50u;  // 00093D02 add esp, 0x50
    return Ret(c, 0x8);  // 00093D05 ret 0x08
loc_00093D08:
    c.edx = R32(c.eax + c.ecx * 4);  // 00093D08 mov edx, [eax+ecx*4]
    c.ecx = (R32(c.esi + c.ecx * 4) < c.edx) ? 0xFFFFFFFFu : 0u;  // 00093D0E sbb ecx, ecx
    c.ecx = c.ecx & 0x2u;  // 00093D10 and ecx, 0x02
    c.ecx = c.ecx - 1u;  // 00093D13 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 00093D14 mov [esp+0x1C], ecx
    if (int32_t(ua) >= 0) goto loc_00093CD0;  // 00093D18 jns 0x00093CD0
    c.ebx = c.eax;  // 00093D1A mov ebx, eax
    goto loc_00093CB0;  // 00093D1C jmp 0x00093CB0
loc_00093D1E:
    c.ebx = R32(c.esp + 0x18u);  // 00093D1E mov ebx, [esp+0x18]
    c.ecx = c.ebx;  // 00093D22 mov ecx, ebx
    CallAt(c, 0x00093C30, 0x00093D29);  // 00093D24 call 0x00093C30
    c.edi = c.eax;  // 00093D29 mov edi, eax
    c.eax = R32(c.ebx + 0x10u);  // 00093D2B mov eax, [ebx+0x10]
    if (int32_t(c.edi) > int32_t(c.eax)) {  // 00093D30 jle 0x00093D3F
        c.edx = R32(c.ebx + 0x4u);  // 00093D32 mov edx, [ebx+0x04]
        c.edi = c.eax + 0x1u;  // 00093D35 lea edi, [eax+0x01]
        W32(c.ebx + 0x10u, c.edi);  // 00093D38 mov [ebx+0x10], edi
        W32(c.esp + c.edi * 4 + 0x20u, c.edx);  // 00093D3B mov [esp+edi*4+0x20], edx
    }
    Push(c, 0x0u);  // 00093D3F push 0x00
    c.eax = c.edi * 4 + 0x2Cu;  // 00093D41 lea eax, [edi*4+0x2C]
    Push(c, 0x4u);  // 00093D48 push 0x04
    Push(c, c.eax);  // 00093D4A push eax
    CallAt(c, 0x00093950, 0x00093D50);  // 00093D4B call 0x00093950
    c.ecx = R32(c.esi);  // 00093D50 mov ecx, [esi]
    W32(c.eax, c.ecx);  // 00093D52 mov [eax], ecx
    c.edx = R32(c.esi + 0x4u);  // 00093D54 mov edx, [esi+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00093D57 mov [eax+0x04], edx
    c.ecx = R32(c.esi + 0x8u);  // 00093D5A mov ecx, [esi+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00093D5D mov [eax+0x08], ecx
    c.edx = R32(c.esi + 0xCu);  // 00093D60 mov edx, [esi+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 00093D63 mov [eax+0x0C], edx
    c.ecx = R32(c.esi + 0x10u);  // 00093D66 mov ecx, [esi+0x10]
    W32(c.eax + 0x10u, c.ecx);  // 00093D69 mov [eax+0x10], ecx
    c.edx = R32(c.esi + 0x14u);  // 00093D6C mov edx, [esi+0x14]
    W32(c.eax + 0x14u, c.edx);  // 00093D6F mov [eax+0x14], edx
    c.ecx = R32(c.esi + 0x18u);  // 00093D72 mov ecx, [esi+0x18]
    W32(c.eax + 0x18u, c.ecx);  // 00093D75 mov [eax+0x18], ecx
    c.edx = R32(c.esi + 0x1Cu);  // 00093D78 mov edx, [esi+0x1C]
    c.ecx = R32(c.esp + 0x74u);  // 00093D7B mov ecx, [esp+0x74]
    W32(c.eax + 0x1Cu, c.edx);  // 00093D7F mov [eax+0x1C], edx
    c.esi = c.esp + 0x2Cu;  // 00093D82 lea esi, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 00093D86 add esp, 0x0C
    W32(c.eax + 0x20u, c.ecx);  // 00093D89 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, 0x1u);  // 00093D8C mov dword ptr [eax+0x24], 0x01
    c.ecx = c.edi * 4 + 0x28u;  // 00093D93 lea ecx, [edi*4+0x28]
    c.esi = c.esi - 0x28u;  // 00093D9A sub esi, 0x28
    c.ecx = c.ecx;  // 00093D9D lea ecx, [ecx]
loc_00093DA0:
    c.edx = R32(c.esi + c.ecx * 1);  // 00093DA0 mov edx, [esi+ecx*1]
    c.ebx = R32(c.ecx + c.edx * 1);  // 00093DA3 mov ebx, [ecx+edx*1]
    W32(c.ecx + c.eax * 1, c.ebx);  // 00093DA6 mov [ecx+eax*1], ebx
    W32(c.ecx + c.edx * 1, c.eax);  // 00093DA9 mov [ecx+edx*1], eax
    c.edi = c.edi - 1u;  // 00093DAC dec edi
    c.ecx = c.ecx - 0x4u;  // 00093DAD sub ecx, 0x04
    if (int32_t(c.edi) >= 0) goto loc_00093DA0;  // 00093DB2 jnl 0x00093DA0
    c.edi = Pop(c);  // 00093DB4 pop edi
    c.esi = Pop(c);  // 00093DB5 pop esi
    c.ebp = Pop(c);  // 00093DB6 pop ebp
    c.eax = 0u;  // 00093DB7 xor eax, eax
    c.ebx = Pop(c);  // 00093DB9 pop ebx
    c.esp = c.esp + 0x50u;  // 00093DBA add esp, 0x50
    return Ret(c, 0x8);  // 00093DBD ret 0x08
}
// HashStrMap_Remove (00093DC0): (key): the count of the node with an equal key lowered by one; when it reaches 0 the
// node is taken out of every level and freed (Mem_AlignedFree) and the top level lowered past the levels left
// empty; returns the count left, -1 when the key is missing (ret 4)
void HashStrMap_Remove(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x54u;  // 00093DC0 sub esp, 0x54
    c.eax = R32(c.ecx + 0x10u);  // 00093DC3 mov eax, [ecx+0x10]
    Push(c, c.ebx);  // 00093DC6 push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 00093DC7 mov ebx, [ecx+0x04]
    Push(c, c.ebp);  // 00093DCA push ebp
    W32(c.esp + 0x14u, c.ecx);  // 00093DCB mov [esp+0x14], ecx
    c.ecx = 0x28u;  // 00093DCF mov ecx, 0x28
    c.edx = c.esp + 0x1Cu;  // 00093DD4 lea edx, [esp+0x1C]
    Push(c, c.esi);  // 00093DD8 push esi
    c.ecx = c.ecx - c.edx;  // 00093DD9 sub ecx, edx
    Push(c, c.edi);  // 00093DDB push edi
    c.edi = R32(c.esp + 0x68u);  // 00093DDC mov edi, [esp+0x68]
    W32(c.esp + 0x18u, c.eax);  // 00093DE0 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.eax);  // 00093DE4 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 00093DE8 mov [esp+0x14], ecx
    goto loc_00093DF2;  // 00093DEC jmp 0x00093DF2
loc_00093DEE:
    c.ecx = R32(c.esp + 0x14u);  // 00093DEE mov ecx, [esp+0x14]
loc_00093DF2:
    c.eax = c.ecx + c.eax * 4;  // 00093DF2 lea eax, [ecx+eax*4]
    c.ecx = c.esp + c.eax * 1 + 0x24u;  // 00093DF5 lea ecx, [esp+eax*1+0x24]
    W32(c.esp + 0x68u, c.ecx);  // 00093DF9 mov [esp+0x68], ecx
    c.ecx = c.ecx;  // 00093DFD lea ecx, [ecx]
loc_00093E00:
    c.edx = R32(c.esp + 0x68u);  // 00093E00 mov edx, [esp+0x68]
    c.edx = R32(c.edx + c.ebx * 1);  // 00093E04 mov edx, [edx+ebx*1]
    c.esi = c.edx;  // 00093E07 mov esi, edx
    c.eax = 0u;  // 00093E09 xor eax, eax
    c.ecx = c.edi;  // 00093E0B mov ecx, edi
    c.esi = c.esi - c.edi;  // 00093E0D sub esi, edi
loc_00093E10:
    c.ebp = R32(c.esi + c.ecx * 1);  // 00093E10 mov ebp, [esi+ecx*1]
    if (c.ebp != R32(c.ecx)) goto loc_00093EDC;  // 00093E15 jnz 0x00093EDC
    c.eax = c.eax + 1u;  // 00093E1B inc eax
    c.ecx = c.ecx + 0x4u;  // 00093E1C add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00093E10;  // 00093E22 jl 0x00093E10
loc_00093E24:
    c.eax = R32(c.esp + 0x10u);  // 00093E24 mov eax, [esp+0x10]
    W32(c.esp + c.eax * 4 + 0x24u, c.ebx);  // 00093E28 mov [esp+eax*4+0x24], ebx
    c.eax = c.eax - 1u;  // 00093E2C dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 00093E2D mov [esp+0x10], eax
    if (int32_t(ua) >= 0) goto loc_00093DEE;  // 00093E31 jns 0x00093DEE
    c.esi = c.edx;  // 00093E33 mov esi, edx
    c.ecx = 0u;  // 00093E35 xor ecx, ecx
    c.eax = c.edi;  // 00093E37 mov eax, edi
    c.esi = c.esi - c.edi;  // 00093E39 sub esi, edi
    goto loc_00093E40;  // 00093E3B jmp 0x00093E40
loc_00093E40:
    c.edi = R32(c.eax + c.esi * 1);  // 00093E40 mov edi, [eax+esi*1]
    if (c.edi != R32(c.eax)) goto loc_00093EF9;  // 00093E45 jnz 0x00093EF9
    c.ecx = c.ecx + 1u;  // 00093E4B inc ecx
    c.eax = c.eax + 0x4u;  // 00093E4C add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00093E40;  // 00093E52 jl 0x00093E40
    c.esi = R32(c.edx + 0x24u);  // 00093E54 mov esi, [edx+0x24]
    c.esi = c.esi - 1u;  // 00093E57 dec esi
    c.eax = c.esi;  // 00093E58 mov eax, esi
    ua = c.eax;
    W32(c.edx + 0x24u, c.esi);  // 00093E5C mov [edx+0x24], esi
    W32(c.esp + 0x68u, c.eax);  // 00093E5F mov [esp+0x68], eax
    if (int32_t(ua) > 0) goto loc_00093EFC;  // 00093E63 jnle 0x00093EFC
    c.edi = R32(c.esp + 0x18u);  // 00093E69 mov edi, [esp+0x18]
    c.esi = 0u;  // 00093E6D xor esi, esi
    if (int32_t(c.edi) < 0) goto loc_00093E96;  // 00093E71 jl 0x00093E96
    c.eax = 0x28u;  // 00093E73 mov eax, 0x28
    c.ebx = c.esp + 0x24u;  // 00093E78 lea ebx, [esp+0x24]
    c.ebx = c.ebx - c.eax;  // 00093E7C sub ebx, eax
    c.edi = c.edi;  // 00093E7E mov edi, edi
loc_00093E80:
    c.ecx = R32(c.ebx + c.eax * 1);  // 00093E80 mov ecx, [ebx+eax*1]
    if (R32(c.eax + c.ecx * 1) != c.edx) goto loc_00093E96;  // 00093E86 jnz 0x00093E96
    c.ebp = R32(c.eax + c.edx * 1);  // 00093E88 mov ebp, [eax+edx*1]
    W32(c.eax + c.ecx * 1, c.ebp);  // 00093E8B mov [eax+ecx*1], ebp
    c.esi = c.esi + 1u;  // 00093E8E inc esi
    c.eax = c.eax + 0x4u;  // 00093E8F add eax, 0x04
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_00093E80;  // 00093E94 jle 0x00093E80
loc_00093E96:
    Push(c, c.edx);  // 00093E96 push edx
    CallAt(c, 0x000939B0, 0x00093E9C);  // 00093E97 call 0x000939B0
    c.ecx = R32(c.esp + 0x20u);  // 00093E9C mov ecx, [esp+0x20]
    c.edx = R32(c.ecx + 0x4u);  // 00093EA0 mov edx, [ecx+0x04]
    c.esi = R32(c.ecx);  // 00093EA3 mov esi, [ecx]
    c.eax = c.edi * 4 + 0x28u;  // 00093EA5 lea eax, [edi*4+0x28]
    c.edx = R32(c.eax + c.edx * 1);  // 00093EAC mov edx, [eax+edx*1]
    c.esp = c.esp + 0x4u;  // 00093EAF add esp, 0x04
    if (c.edx != c.esi) goto loc_00093ECB;  // 00093EB4 jnz 0x00093ECB
loc_00093EB6:
    if (int32_t(c.edi) <= 0) goto loc_00093ECB;  // 00093EB8 jle 0x00093ECB
    c.edx = R32(c.ecx + 0x4u);  // 00093EBA mov edx, [ecx+0x04]
    c.edx = R32(c.eax + c.edx * 1 - 0x4u);  // 00093EBD mov edx, [eax+edx*1-0x04]
    c.esi = R32(c.ecx);  // 00093EC1 mov esi, [ecx]
    c.eax = c.eax - 0x4u;  // 00093EC3 sub eax, 0x04
    c.edi = c.edi - 1u;  // 00093EC6 dec edi
    if (c.edx == c.esi) goto loc_00093EB6;  // 00093EC9 jz 0x00093EB6
loc_00093ECB:
    c.eax = R32(c.esp + 0x68u);  // 00093ECB mov eax, [esp+0x68]
    W32(c.ecx + 0x10u, c.edi);  // 00093ECF mov [ecx+0x10], edi
    c.edi = Pop(c);  // 00093ED2 pop edi
    c.esi = Pop(c);  // 00093ED3 pop esi
    c.ebp = Pop(c);  // 00093ED4 pop ebp
    c.ebx = Pop(c);  // 00093ED5 pop ebx
    c.esp = c.esp + 0x54u;  // 00093ED6 add esp, 0x54
    return Ret(c, 0x4);  // 00093ED9 ret 0x04
loc_00093EDC:
    c.ecx = R32(c.edx + c.eax * 4);  // 00093EDC mov ecx, [edx+eax*4]
    c.eax = (R32(c.edi + c.eax * 4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00093EE2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00093EE4 and eax, 0x02
    c.eax = c.eax - 1u;  // 00093EE7 dec eax
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 00093EE8 mov [esp+0x20], eax
    if (int32_t(ua) >= 0) goto loc_00093E24;  // 00093EEC jns 0x00093E24
    c.ebx = c.edx;  // 00093EF2 mov ebx, edx
    goto loc_00093E00;  // 00093EF4 jmp 0x00093E00
loc_00093EF9:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00093EF9 or eax, 0xFFFFFFFF
loc_00093EFC:
    c.edi = Pop(c);  // 00093EFC pop edi
    c.esi = Pop(c);  // 00093EFD pop esi
    c.ebp = Pop(c);  // 00093EFE pop ebp
    c.ebx = Pop(c);  // 00093EFF pop ebx
    c.esp = c.esp + 0x54u;  // 00093F00 add esp, 0x54
    return Ret(c, 0x4);  // 00093F03 ret 0x04
}

// nglSetBlendMode (00075AC0): (mode, arg, ref), this in ecx (the render state: +0xE8 the mode, +0xEC arg, +0xF0 ref):
// unless the mode and arg are those set already (mode 1 is always set again), the blend states of the mode (0-8, by
// the game's jump table at 0x75D6C; above 8 none) set through the render-state setters (0x47DC0, 0x47DF0, 0x47E20,
// 0x47E50, 0x48FD0, 0x49000, 0x49030, 0x76050),
// then the three remembered (ret 0xC)
void nglSetBlendMode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00075AC0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00075AC1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00075AC5 push esi
    c.esi = c.ecx;  // 00075AC6 mov esi, ecx
    ua = R32(c.esi + 0xE8u); ub = c.ebx;
    Push(c, c.edi);  // 00075ACE push edi
    c.edi = R32(c.esp + 0x14u);  // 00075ACF mov edi, [esp+0x14]
    if (ua != ub) goto loc_00075AE6;  // 00075AD3 jnz 0x00075AE6
    if (R32(c.esi + 0xECu) != c.edi) goto loc_00075AE6;  // 00075ADB jnz 0x00075AE6
    if (c.ebx != 0x1u) goto loc_00075D66;  // 00075AE0 jnz 0x00075D66
loc_00075AE6:
    ua = c.ebx; ub = 0x8u;
    Push(c, c.ebp);  // 00075AE9 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00075AEA mov ebp, [esp+0x1C]
    if (ua > ub) goto loc_00075D53;  // 00075AEE jnbe 0x00075D53
    switch (R32(c.ebx * 4 + 0x75D6Cu)) {  // 00075AF4 jmp [ebx*4+0x75D6C]
    case 0x75B44u: goto loc_00075B44;
    case 0x75B5Bu: goto loc_00075B5B;
    case 0x75AFBu: goto loc_00075AFB;
    case 0x75BE3u: goto loc_00075BE3;
    case 0x75C6Eu: goto loc_00075C6E;
    case 0x75B86u: goto loc_00075B86;
    case 0x75C14u: goto loc_00075C14;
    case 0x75CB4u: goto loc_00075CB4;
    case 0x75D0Bu: goto loc_00075D0B;
    default: return Jump(c, R32(c.ebx * 4 + 0x75D6Cu));
    }
loc_00075AFB:
    Push(c, 0x1u);  // 00075AFB push 0x01
    c.ecx = c.esi;  // 00075AFD mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075B04);  // 00075AFF call 0x00047DC0
    Push(c, 0x204u);  // 00075B04 push 0x204
    c.ecx = c.esi;  // 00075B09 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075B10);  // 00075B0B call 0x00047DF0
    Push(c, 0x0u);  // 00075B10 push 0x00
    c.ecx = c.esi;  // 00075B12 mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075B19);  // 00075B14 call 0x00047E20
    Push(c, 0x1u);  // 00075B19 push 0x01
    c.ecx = c.esi;  // 00075B1B mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075B22);  // 00075B1D call 0x00047E50
    Push(c, 0x8006u);  // 00075B22 push 0x8006
    c.ecx = c.esi;  // 00075B27 mov ecx, esi
    CallAt(c, 0x00049030, 0x00075B2E);  // 00075B29 call 0x00049030
    Push(c, 0x302u);  // 00075B2E push 0x302
    c.ecx = c.esi;  // 00075B33 mov ecx, esi
    CallAt(c, 0x00048FD0, 0x00075B3A);  // 00075B35 call 0x00048FD0
    Push(c, 0x303u);  // 00075B3A push 0x303
    goto loc_00075D4C;  // 00075B3F jmp 0x00075D4C
loc_00075B44:
    Push(c, 0x0u);  // 00075B44 push 0x00
    c.ecx = c.esi;  // 00075B46 mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075B4D);  // 00075B48 call 0x00047DC0
    Push(c, 0x0u);  // 00075B4D push 0x00
    c.ecx = c.esi;  // 00075B4F mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075B56);  // 00075B51 call 0x00047E50
    goto loc_00075D53;  // 00075B56 jmp 0x00075D53
loc_00075B5B:
    Push(c, 0x1u);  // 00075B5B push 0x01
    c.ecx = c.esi;  // 00075B5D mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075B64);  // 00075B5F call 0x00047DC0
    Push(c, 0x204u);  // 00075B64 push 0x204
    c.ecx = c.esi;  // 00075B69 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075B70);  // 00075B6B call 0x00047DF0
    Push(c, c.ebp);  // 00075B70 push ebp
    c.ecx = c.esi;  // 00075B71 mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075B78);  // 00075B73 call 0x00047E20
    Push(c, 0x0u);  // 00075B78 push 0x00
    c.ecx = c.esi;  // 00075B7A mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075B81);  // 00075B7C call 0x00047E50
    goto loc_00075D53;  // 00075B81 jmp 0x00075D53
loc_00075B86:
    Push(c, 0x1u);  // 00075B86 push 0x01
    c.ecx = c.esi;  // 00075B88 mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075B8F);  // 00075B8A call 0x00047DC0
    Push(c, 0x204u);  // 00075B8F push 0x204
    c.ecx = c.esi;  // 00075B94 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075B9B);  // 00075B96 call 0x00047DF0
    Push(c, 0x0u);  // 00075B9B push 0x00
    c.ecx = c.esi;  // 00075B9D mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075BA4);  // 00075B9F call 0x00047E20
    Push(c, 0x1u);  // 00075BA4 push 0x01
    c.ecx = c.esi;  // 00075BA6 mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075BAD);  // 00075BA8 call 0x00047E50
    Push(c, 0x8006u);  // 00075BAD push 0x8006
    c.ecx = c.esi;  // 00075BB2 mov ecx, esi
    CallAt(c, 0x00049030, 0x00075BB9);  // 00075BB4 call 0x00049030
    Push(c, 0x8003u);  // 00075BB9 push 0x8003
    c.ecx = c.esi;  // 00075BBE mov ecx, esi
    CallAt(c, 0x00048FD0, 0x00075BC5);  // 00075BC0 call 0x00048FD0
    Push(c, 0x8004u);  // 00075BC5 push 0x8004
    c.ecx = c.esi;  // 00075BCA mov ecx, esi
    CallAt(c, 0x00049000, 0x00075BD1);  // 00075BCC call 0x00049000
    c.eax = c.edi;  // 00075BD1 mov eax, edi
    c.eax = c.eax << 24u;  // 00075BD3 shl eax, 0x18
    Push(c, c.eax);  // 00075BD6 push eax
    c.ecx = c.esi;  // 00075BD7 mov ecx, esi
    CallAt(c, 0x00076050, 0x00075BDE);  // 00075BD9 call 0x00076050
    goto loc_00075D53;  // 00075BDE jmp 0x00075D53
loc_00075BE3:
    Push(c, 0x1u);  // 00075BE3 push 0x01
    c.ecx = c.esi;  // 00075BE5 mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075BEC);  // 00075BE7 call 0x00047DC0
    Push(c, 0x204u);  // 00075BEC push 0x204
    c.ecx = c.esi;  // 00075BF1 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075BF8);  // 00075BF3 call 0x00047DF0
    Push(c, 0x0u);  // 00075BF8 push 0x00
    c.ecx = c.esi;  // 00075BFA mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075C01);  // 00075BFC call 0x00047E20
    Push(c, 0x1u);  // 00075C01 push 0x01
    c.ecx = c.esi;  // 00075C03 mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075C0A);  // 00075C05 call 0x00047E50
    Push(c, 0x8006u);  // 00075C0A push 0x8006
    goto loc_00075C9A;  // 00075C0F jmp 0x00075C9A
loc_00075C14:
    Push(c, 0x1u);  // 00075C14 push 0x01
    c.ecx = c.esi;  // 00075C16 mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075C1D);  // 00075C18 call 0x00047DC0
    Push(c, 0x204u);  // 00075C1D push 0x204
    c.ecx = c.esi;  // 00075C22 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075C29);  // 00075C24 call 0x00047DF0
    Push(c, 0x0u);  // 00075C29 push 0x00
    c.ecx = c.esi;  // 00075C2B mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075C32);  // 00075C2D call 0x00047E20
    Push(c, 0x1u);  // 00075C32 push 0x01
    c.ecx = c.esi;  // 00075C34 mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075C3B);  // 00075C36 call 0x00047E50
    Push(c, 0x8006u);  // 00075C3B push 0x8006
    c.ecx = c.esi;  // 00075C40 mov ecx, esi
    CallAt(c, 0x00049030, 0x00075C47);  // 00075C42 call 0x00049030
    Push(c, 0x8003u);  // 00075C47 push 0x8003
    c.ecx = c.esi;  // 00075C4C mov ecx, esi
    CallAt(c, 0x00048FD0, 0x00075C53);  // 00075C4E call 0x00048FD0
    Push(c, 0x1u);  // 00075C53 push 0x01
    c.ecx = c.esi;  // 00075C55 mov ecx, esi
    CallAt(c, 0x00049000, 0x00075C5C);  // 00075C57 call 0x00049000
    c.ecx = c.edi;  // 00075C5C mov ecx, edi
    c.ecx = c.ecx << 24u;  // 00075C5E shl ecx, 0x18
    Push(c, c.ecx);  // 00075C61 push ecx
    c.ecx = c.esi;  // 00075C62 mov ecx, esi
    CallAt(c, 0x00076050, 0x00075C69);  // 00075C64 call 0x00076050
    goto loc_00075D53;  // 00075C69 jmp 0x00075D53
loc_00075C6E:
    Push(c, 0x1u);  // 00075C6E push 0x01
    c.ecx = c.esi;  // 00075C70 mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075C77);  // 00075C72 call 0x00047DC0
    Push(c, 0x204u);  // 00075C77 push 0x204
    c.ecx = c.esi;  // 00075C7C mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075C83);  // 00075C7E call 0x00047DF0
    Push(c, 0x0u);  // 00075C83 push 0x00
    c.ecx = c.esi;  // 00075C85 mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075C8C);  // 00075C87 call 0x00047E20
    Push(c, 0x1u);  // 00075C8C push 0x01
    c.ecx = c.esi;  // 00075C8E mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075C95);  // 00075C90 call 0x00047E50
    Push(c, 0x800Bu);  // 00075C95 push 0x800B
loc_00075C9A:
    c.ecx = c.esi;  // 00075C9A mov ecx, esi
    CallAt(c, 0x00049030, 0x00075CA1);  // 00075C9C call 0x00049030
    Push(c, 0x302u);  // 00075CA1 push 0x302
    c.ecx = c.esi;  // 00075CA6 mov ecx, esi
    CallAt(c, 0x00048FD0, 0x00075CAD);  // 00075CA8 call 0x00048FD0
    Push(c, 0x1u);  // 00075CAD push 0x01
    goto loc_00075D4C;  // 00075CAF jmp 0x00075D4C
loc_00075CB4:
    Push(c, 0x1u);  // 00075CB4 push 0x01
    c.ecx = c.esi;  // 00075CB6 mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075CBD);  // 00075CB8 call 0x00047DC0
    Push(c, 0x204u);  // 00075CBD push 0x204
    c.ecx = c.esi;  // 00075CC2 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075CC9);  // 00075CC4 call 0x00047DF0
    Push(c, 0x0u);  // 00075CC9 push 0x00
    c.ecx = c.esi;  // 00075CCB mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075CD2);  // 00075CCD call 0x00047E20
    Push(c, 0x1u);  // 00075CD2 push 0x01
    c.ecx = c.esi;  // 00075CD4 mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075CDB);  // 00075CD6 call 0x00047E50
    Push(c, 0x800Bu);  // 00075CDB push 0x800B
    c.ecx = c.esi;  // 00075CE0 mov ecx, esi
    CallAt(c, 0x00049030, 0x00075CE7);  // 00075CE2 call 0x00049030
    Push(c, 0x8003u);  // 00075CE7 push 0x8003
    c.ecx = c.esi;  // 00075CEC mov ecx, esi
    CallAt(c, 0x00048FD0, 0x00075CF3);  // 00075CEE call 0x00048FD0
    Push(c, 0x1u);  // 00075CF3 push 0x01
    c.ecx = c.esi;  // 00075CF5 mov ecx, esi
    CallAt(c, 0x00049000, 0x00075CFC);  // 00075CF7 call 0x00049000
    c.edx = c.edi;  // 00075CFC mov edx, edi
    c.edx = c.edx << 24u;  // 00075CFE shl edx, 0x18
    Push(c, c.edx);  // 00075D01 push edx
    c.ecx = c.esi;  // 00075D02 mov ecx, esi
    CallAt(c, 0x00076050, 0x00075D09);  // 00075D04 call 0x00076050
    goto loc_00075D53;  // 00075D09 jmp 0x00075D53
loc_00075D0B:
    Push(c, 0x1u);  // 00075D0B push 0x01
    c.ecx = c.esi;  // 00075D0D mov ecx, esi
    CallAt(c, 0x00047DC0, 0x00075D14);  // 00075D0F call 0x00047DC0
    Push(c, 0x204u);  // 00075D14 push 0x204
    c.ecx = c.esi;  // 00075D19 mov ecx, esi
    CallAt(c, 0x00047DF0, 0x00075D20);  // 00075D1B call 0x00047DF0
    Push(c, 0x0u);  // 00075D20 push 0x00
    c.ecx = c.esi;  // 00075D22 mov ecx, esi
    CallAt(c, 0x00047E20, 0x00075D29);  // 00075D24 call 0x00047E20
    Push(c, 0x1u);  // 00075D29 push 0x01
    c.ecx = c.esi;  // 00075D2B mov ecx, esi
    CallAt(c, 0x00047E50, 0x00075D32);  // 00075D2D call 0x00047E50
    Push(c, 0x8006u);  // 00075D32 push 0x8006
    c.ecx = c.esi;  // 00075D37 mov ecx, esi
    CallAt(c, 0x00049030, 0x00075D3E);  // 00075D39 call 0x00049030
    Push(c, 0x0u);  // 00075D3E push 0x00
    c.ecx = c.esi;  // 00075D40 mov ecx, esi
    CallAt(c, 0x00048FD0, 0x00075D47);  // 00075D42 call 0x00048FD0
    Push(c, 0x302u);  // 00075D47 push 0x302
loc_00075D4C:
    c.ecx = c.esi;  // 00075D4C mov ecx, esi
    CallAt(c, 0x00049000, 0x00075D53);  // 00075D4E call 0x00049000
loc_00075D53:
    W32(c.esi + 0xF0u, c.ebp);  // 00075D53 mov [esi+0xF0], ebp
    W32(c.esi + 0xE8u, c.ebx);  // 00075D59 mov [esi+0xE8], ebx
    W32(c.esi + 0xECu, c.edi);  // 00075D5F mov [esi+0xEC], edi
    c.ebp = Pop(c);  // 00075D65 pop ebp
loc_00075D66:
    c.edi = Pop(c);  // 00075D66 pop edi
    c.esi = Pop(c);  // 00075D67 pop esi
    c.ebx = Pop(c);  // 00075D68 pop ebx
    return Ret(c, 0xC);  // 00075D69 ret 0x0C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00094100) { decomp::AlignedAllocator_DeletingDtor(ctx); }
DECOMP_FUNC(00094010) { decomp::HashStrMap_Clear(ctx); }
DECOMP_FUNC(0007AD80) { decomp::nglSkipList_Remove(ctx); }
DECOMP_FUNC(0007BED0) { decomp::AnimManager_SkipListRemove(ctx); }
DECOMP_FUNC(0007BFF0) { decomp::NalManager_SkipListRemoveKey8(ctx); }
DECOMP_FUNC(0007AF20) { decomp::nglResourceManager_Add(ctx); }
DECOMP_FUNC(00093C70) { decomp::ShaderCache_FindOrAdd(ctx); }
DECOMP_FUNC(00093DC0) { decomp::HashStrMap_Remove(ctx); }
DECOMP_FUNC(00075AC0) { decomp::nglSetBlendMode(ctx); }
