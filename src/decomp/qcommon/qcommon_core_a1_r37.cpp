// qcommon / core, agent 1 round 37: the memory module's block compare, pool pop and an empty entry, drafted by
// tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the instruction it
// comes from): the same registers, pushes and return addresses as the game; the zero flag carried past the
// remainder fix-up and the cmov written by hand.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Mem_EqualBlocks (00044220): (a, a's length, b, b's length) al 0 when b's length is neither a's nor negative; else 1 when the first a's-length bytes of a and b match (compared four bytes at a time, then the rest byte by byte), 0 at the first difference
void Mem_EqualBlocks(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x10u);  // 00044220 mov eax, [esp+0x10]
    Push(c, c.edi);  // 00044224 push edi
    c.edi = R32(c.esp + 0xCu);  // 00044225 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_00044235;  // 0004422B jz 0x00044235
    if (int32_t(c.eax) < 0) goto loc_00044235;  // 0004422F jl 0x00044235
    SetLow8(c.eax, 0u);  // 00044231 xor al, al
    c.edi = Pop(c);  // 00044233 pop edi
    return Ret(c);  // 00044234 ret
loc_00044235:
    c.ecx = R32(c.esp + 0x8u);  // 00044235 mov ecx, [esp+0x08]
    c.eax = c.edi;  // 00044239 mov eax, edi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0004423B cdq
    c.edx = c.edx & 0x3u;  // 0004423C and edx, 0x03
    c.eax = c.eax + c.edx;  // 0004423F add eax, edx
    Push(c, c.ebx);  // 00044241 push ebx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00044242 sar eax, 0x02
    ua = c.eax;
    Push(c, c.esi);  // 00044247 push esi
    c.esi = R32(c.esp + 0x18u);  // 00044248 mov esi, [esp+0x18]
    if (ua == 0) goto loc_00044263;  // 0004424C jz 0x00044263
    c.edi = c.edi;  // 0004424E mov edi, edi
loc_00044250:
    c.edx = R32(c.ecx);  // 00044250 mov edx, [ecx]
    c.ebx = R32(c.esi);  // 00044252 mov ebx, [esi]
    c.eax = c.eax - 1u;  // 00044254 dec eax
    c.esi = c.esi + 0x4u;  // 00044255 add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 00044258 add ecx, 0x04
    if (c.edx != c.ebx) goto loc_0004428B;  // 0004425D jnz 0x0004428B
    if (c.eax != 0) goto loc_00044250;  // 00044261 jnz 0x00044250
loc_00044263:
    c.edi = c.edi & 0x80000003u;  // 00044263 and edi, 0x80000003
    ua = c.edi;
    c.eax = c.ecx;  // 00044269 mov eax, ecx
    if (int32_t(ua) < 0) {  // 0004426B jns 0x00044272
        c.edi = c.edi - 1u;  // 0004426D dec edi
        c.edi = c.edi | 0xFFFFFFFCu;  // 0004426E or edi, 0xFFFFFFFC
        c.edi = c.edi + 1u;  // 00044271 inc edi
    }
    if (c.edi == 0) goto loc_00044285;  // 00044272 jz 0x00044285 (the zero flag of and or inc: edi is 0)
    c.esi = c.esi - c.ecx;  // 00044274 sub esi, ecx
loc_00044276:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00044276 mov cl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1)));  // 00044278 mov dl, byte ptr [esi+eax*1]
    c.edi = c.edi - 1u;  // 0004427B dec edi
    c.eax = c.eax + 1u;  // 0004427C inc eax
    if ((c.ecx & 0xFF) != (c.edx & 0xFF)) goto loc_0004428B;  // 0004427F jnz 0x0004428B
    if (c.edi != 0) goto loc_00044276;  // 00044283 jnz 0x00044276
loc_00044285:
    c.esi = Pop(c);  // 00044285 pop esi
    c.ebx = Pop(c);  // 00044286 pop ebx
    SetLow8(c.eax, 0x1u);  // 00044287 mov al, 0x01
    c.edi = Pop(c);  // 00044289 pop edi
    return Ret(c);  // 0004428A ret
loc_0004428B:
    c.esi = Pop(c);  // 0004428B pop esi
    c.ebx = Pop(c);  // 0004428C pop ebx
    SetLow8(c.eax, 0u);  // 0004428D xor al, al
    c.edi = Pop(c);  // 0004428F pop edi
    return Ret(c);  // 00044290 ret
}

// MemPool_PopFree (00044710): (ecx the pool) its free list's head (+0x24) unlinked and returned as its block (the link word less 4), or 0 when the list is empty (nothing else changed); taking one also lowers the free count (+8) and raises the peak use (+0x14) to the size (+4) less that count when larger
void MemPool_PopFree(X86Context& c) {
    c.eax = R32(c.ecx + 0x24u);  // 00044710 mov eax, [ecx+0x24]
    if (c.eax == 0) goto loc_00044743;  // 00044715 jz 0x00044743
    if (c.eax != 0) {  // 00044719 jz 0x00044725
        c.edx = R32(c.eax);  // 0004471B mov edx, [eax]
        W32(c.ecx + 0x24u, c.edx);  // 0004471D mov [ecx+0x24], edx
        c.eax = c.eax + 0xFFFFFFFCu;  // 00044720 add eax, 0xFFFFFFFC
        goto loc_00044727;  // 00044723 jmp 0x00044727
    }
    c.eax = 0u;  // 00044725 xor eax, eax
loc_00044727:
    c.edx = R32(c.ecx + 0x8u);  // 00044727 mov edx, [ecx+0x08]
    c.edx = c.edx - 1u;  // 0004472A dec edx
    Push(c, c.esi);  // 0004472B push esi
    W32(c.ecx + 0x8u, c.edx);  // 0004472C mov [ecx+0x08], edx
    c.esi = c.edx;  // 0004472F mov esi, edx
    c.edx = R32(c.ecx + 0x4u);  // 00044731 mov edx, [ecx+0x04]
    c.edx = c.edx - c.esi;  // 00044734 sub edx, esi
    c.esi = R32(c.ecx + 0x14u);  // 00044736 mov esi, [ecx+0x14]
    if (c.esi > c.edx) c.edx = c.esi;  // 0004473B cmovnbe edx, esi
    W32(c.ecx + 0x14u, c.edx);  // 0004473E mov [ecx+0x14], edx
    c.esi = Pop(c);  // 00044741 pop esi
    return Ret(c);  // 00044742 ret
loc_00044743:
    c.eax = 0u;  // 00044743 xor eax, eax
    return Ret(c);  // 00044745 ret
}

// EmptyStub_449A0 (000449A0): returns at once
void EmptyStub_449A0(X86Context& c) {
    return Ret(c);  // 000449A0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00044220) { decomp::Mem_EqualBlocks(ctx); }
DECOMP_FUNC(00044710) { decomp::MemPool_PopFree(ctx); }
DECOMP_FUNC(000449A0) { decomp::EmptyStub_449A0(ctx); }
