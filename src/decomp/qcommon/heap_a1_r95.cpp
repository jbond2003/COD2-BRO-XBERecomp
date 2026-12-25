// qcommon / heap, agent 1 round 95: the heaps' totals and a block's new size
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Heap_TotalAllocated (000429A0): () the bytes in use in all the heaps, summed
void Heap_TotalAllocated(X86Context& c) {
    c.ecx = R32(0x8FFAC0u);  // 000429A0 mov ecx, [0x008FFAC0]
    c.eax = R32(0x8FFF54u);  // 000429A6 mov eax, [0x008FFF54]
    c.eax = c.eax + c.ecx;  // 000429AB add eax, ecx
    c.eax = c.eax + R32(0x9003E8u);  // 000429AD add eax, [0x009003E8]
    c.eax = c.eax + R32(0x90087Cu);  // 000429B3 add eax, [0x0090087C]
    c.eax = c.eax + R32(0x900D10u);  // 000429B9 add eax, [0x00900D10]
    c.eax = c.eax + R32(0x9011A4u);  // 000429BF add eax, [0x009011A4]
    c.eax = c.eax + R32(0x901638u);  // 000429C5 add eax, [0x00901638]
    c.eax = c.eax + R32(0x901ACCu);  // 000429CB add eax, [0x00901ACC]
    return Ret(c);  // 000429D1 ret
}

// Heap_TotalFree (00042A20): () the bytes left in all the heaps, summed
void Heap_TotalFree(X86Context& c) {
    c.ecx = R32(0x8FFABCu);  // 00042A20 mov ecx, [0x008FFABC]
    c.eax = R32(0x8FFF50u);  // 00042A26 mov eax, [0x008FFF50]
    c.edx = R32(0x9003E4u);  // 00042A2B mov edx, [0x009003E4]
    c.eax = c.eax + c.ecx;  // 00042A31 add eax, ecx
    c.ecx = R32(0x900878u);  // 00042A33 mov ecx, [0x00900878]
    c.eax = c.eax + c.edx;  // 00042A39 add eax, edx
    c.edx = R32(0x900D0Cu);  // 00042A3B mov edx, [0x00900D0C]
    c.eax = c.eax + c.ecx;  // 00042A41 add eax, ecx
    c.ecx = R32(0x9011A0u);  // 00042A43 mov ecx, [0x009011A0]
    c.eax = c.eax + c.edx;  // 00042A49 add eax, edx
    c.edx = R32(0x901634u);  // 00042A4B mov edx, [0x00901634]
    c.eax = c.eax + c.ecx;  // 00042A51 add eax, ecx
    c.ecx = R32(0x901AC8u);  // 00042A53 mov ecx, [0x00901AC8]
    c.eax = c.eax + c.edx;  // 00042A59 add eax, edx
    c.edx = R32(0x8FFF54u);  // 00042A5B mov edx, [0x008FFF54]
    c.eax = c.eax + c.ecx;  // 00042A61 add eax, ecx
    c.ecx = R32(0x8FFAC0u);  // 00042A63 mov ecx, [0x008FFAC0]
    c.ecx = c.ecx + c.edx;  // 00042A69 add ecx, edx
    c.ecx = c.ecx + R32(0x9003E8u);  // 00042A6B add ecx, [0x009003E8]
    c.ecx = c.ecx + R32(0x90087Cu);  // 00042A71 add ecx, [0x0090087C]
    c.ecx = c.ecx + R32(0x900D10u);  // 00042A77 add ecx, [0x00900D10]
    c.ecx = c.ecx + R32(0x9011A4u);  // 00042A7D add ecx, [0x009011A4]
    c.ecx = c.ecx + R32(0x901638u);  // 00042A83 add ecx, [0x00901638]
    c.ecx = c.ecx + R32(0x901ACCu);  // 00042A89 add ecx, [0x00901ACC]
    c.eax = c.eax - c.ecx;  // 00042A8F sub eax, ecx
    return Ret(c);  // 00042A91 ret
}

// Heap_Realloc (00043970): (the block, the new size) a block made larger or smaller: in place, into the free top or the free block after it, moved by the system, or by a new block, a copy and a free
void Heap_Realloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00043970 push ecx
    Push(c, c.ebp);  // 00043971 push ebp
    CallAt(c, 0x00042860, 0x00043977);  // 00043972 call 0x00042860
    c.ebp = R32(c.esp + 0xCu);  // 00043977 mov ebp, [esp+0x0C]
    ua = c.ebp;
    W32(c.esp + 0x4u, c.eax);  // 0004397D mov [esp+0x04], eax
    if (ua == 0) {  // 00043981 jnz 0x00043993
        c.eax = R32(c.esp + 0x10u);  // 00043983 mov eax, [esp+0x10]
        Push(c, c.eax);  // 00043987 push eax
        CallAt(c, 0x00043500, 0x0004398D);  // 00043988 call 0x00043500
        c.esp = c.esp + 0x4u;  // 0004398D add esp, 0x04
        c.ebp = Pop(c);  // 00043990 pop ebp
        c.ecx = Pop(c);  // 00043991 pop ecx
        return Ret(c);  // 00043992 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 00043993 mov ecx, [esp+0x10]
    if (c.ecx >= 0xFFFFFFE0u) {  // 0004399A jb 0x000439AC
        CallAt(c, 0x001F0AC5, 0x000439A1);  // 0004399C call 0x001F0AC5
        W32(c.eax, 0xCu);  // 000439A1 mov dword ptr [eax], 0x0C
        c.eax = 0u;  // 000439A7 xor eax, eax
        c.ebp = Pop(c);  // 000439A9 pop ebp
        c.ecx = Pop(c);  // 000439AA pop ecx
        return Ret(c);  // 000439AB ret
    }
    Push(c, c.esi);  // 000439AC push esi
    c.esi = c.ecx + 0xBu;  // 000439AD lea esi, [ecx+0x0B]
    if (c.esi < 0x10u) {  // 000439B3 jnb 0x000439BC
        c.esi = 0x10u;  // 000439B5 mov esi, 0x10
        goto loc_000439BF;  // 000439BA jmp 0x000439BF
    }
    c.esi = c.esi & 0xFFFFFFF8u;  // 000439BC and esi, 0xFFFFFFF8
loc_000439BF:
    c.edx = R32(c.ebp - 0x4u);  // 000439BF mov edx, [ebp-0x04]
    Push(c, c.edi);  // 000439C2 push edi
    c.edi = c.edx;  // 000439C3 mov edi, edx
    c.edi = c.edi & 0xFFFFFFFCu;  // 000439C5 and edi, 0xFFFFFFFC
    if (((c.edx & 0xFF) & 0x2u) != 0) goto loc_00043B5B;  // 000439CB jnz 0x00043B5B
    ua = c.edi; ub = c.esi;
    Push(c, c.ebx);  // 000439D3 push ebx
    if (ua >= ub) {  // 000439D4 jb 0x000439DD
        c.eax = c.edi;  // 000439D6 mov eax, edi
        goto loc_00043A75;  // 000439D8 jmp 0x00043A75
    }
    c.eax = R32(c.eax + 0x2Cu);  // 000439DD mov eax, [eax+0x2C]
    c.ebx = c.edi + c.ebp * 1 - 0x8u;  // 000439E0 lea ebx, [edi+ebp*1-0x08]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 000439E6 mov [esp+0x18], eax
    if (ua == ub) {  // 000439EA jnz 0x00043A26
        c.ecx = R32(c.ebx + 0x4u);  // 000439EC mov ecx, [ebx+0x04]
        c.ecx = c.ecx & 0xFFFFFFFCu;  // 000439EF and ecx, 0xFFFFFFFC
        c.ecx = c.ecx + c.edi;  // 000439F2 add ecx, edi
        c.eax = c.esi + 0x10u;  // 000439F4 lea eax, [esi+0x10]
        if (c.ecx >= c.eax) {  // 000439F9 jb 0x00043A1E
            c.edx = c.edx & 0x1u;  // 000439FB and edx, 0x01
            c.edx = c.edx | c.esi;  // 000439FE or edx, esi
            W32(c.ebp - 0x4u, c.edx);  // 00043A00 mov [ebp-0x04], edx
            c.edx = R32(c.esp + 0x10u);  // 00043A03 mov edx, [esp+0x10]
            c.eax = c.esi + c.ebp * 1 - 0x8u;  // 00043A07 lea eax, [esi+ebp*1-0x08]
            c.ebx = Pop(c);  // 00043A0B pop ebx
            c.ecx = c.ecx - c.esi;  // 00043A0C sub ecx, esi
            c.edi = Pop(c);  // 00043A0E pop edi
            W32(c.edx + 0x2Cu, c.eax);  // 00043A0F mov [edx+0x2C], eax
            c.ecx = c.ecx | 0x1u;  // 00043A12 or ecx, 0x01
            W32(c.eax + 0x4u, c.ecx);  // 00043A15 mov [eax+0x04], ecx
            c.esi = Pop(c);  // 00043A18 pop esi
            c.eax = c.ebp;  // 00043A19 mov eax, ebp
            c.ebp = Pop(c);  // 00043A1B pop ebp
            c.ecx = Pop(c);  // 00043A1C pop ecx
            return Ret(c);  // 00043A1D ret
        }
        c.eax = R32(c.esp + 0x18u);  // 00043A1E mov eax, [esp+0x18]
        if (c.ebx == c.eax) goto loc_00043A4C;  // 00043A24 jz 0x00043A4C
    }
    c.eax = R32(c.ebx + 0x4u);  // 00043A26 mov eax, [ebx+0x04]
    c.ecx = c.eax;  // 00043A29 mov ecx, eax
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 00043A2B and ecx, 0xFFFFFFFE
    if ((uint32_t(R8(c.ecx + c.ebx * 1 + 0x4u)) & 0x1u) != 0) goto loc_00043A4C;  // 00043A33 jnz 0x00043A4C
    c.eax = c.eax & 0xFFFFFFFCu;  // 00043A35 and eax, 0xFFFFFFFC
    c.eax = c.eax + c.edi;  // 00043A38 add eax, edi
    if (c.eax < c.esi) goto loc_00043A4C;  // 00043A3C jb 0x00043A4C
    c.ecx = R32(c.ebx + 0x8u);  // 00043A3E mov ecx, [ebx+0x08]
    c.ebx = R32(c.ebx + 0xCu);  // 00043A41 mov ebx, [ebx+0x0C]
    W32(c.ecx + 0xCu, c.ebx);  // 00043A44 mov [ecx+0x0C], ebx
    W32(c.ebx + 0x8u, c.ecx);  // 00043A47 mov [ebx+0x08], ecx
    goto loc_00043A75;  // 00043A4A jmp 0x00043A75
loc_00043A4C:
    c.edx = c.esi - 0x7u;  // 00043A4C lea edx, [esi-0x07]
    Push(c, c.edx);  // 00043A4F push edx
    CallAt(c, 0x00043500, 0x00043A55);  // 00043A50 call 0x00043500
    c.esp = c.esp + 0x4u;  // 00043A55 add esp, 0x04
    if (c.eax == 0) {  // 00043A5A jnz 0x00043A62
        c.ebx = Pop(c);  // 00043A5C pop ebx
        c.edi = Pop(c);  // 00043A5D pop edi
        c.esi = Pop(c);  // 00043A5E pop esi
        c.ebp = Pop(c);  // 00043A5F pop ebp
        c.ecx = Pop(c);  // 00043A60 pop ecx
        return Ret(c);  // 00043A61 ret
    }
    c.ecx = c.eax - 0x8u;  // 00043A62 lea ecx, [eax-0x08]
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x18u, c.ecx);  // 00043A67 mov [esp+0x18], ecx
    if (ua != ub) goto loc_00043ACC;  // 00043A6B jnz 0x00043ACC
    c.eax = R32(c.ecx + 0x4u);  // 00043A6D mov eax, [ecx+0x04]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00043A70 and eax, 0xFFFFFFFC
    c.eax = c.eax + c.edi;  // 00043A73 add eax, edi
loc_00043A75:
    c.ecx = c.eax;  // 00043A75 mov ecx, eax
    c.ecx = c.ecx - c.esi;  // 00043A77 sub ecx, esi
    if (c.ecx < 0x10u) {  // 00043A7C jnb 0x00043A9C
        c.ecx = R32(c.ebp - 0x4u);  // 00043A7E mov ecx, [ebp-0x04]
        c.ecx = c.ecx & 0x1u;  // 00043A81 and ecx, 0x01
        c.ecx = c.ecx | c.eax;  // 00043A84 or ecx, eax
        W32(c.ebp - 0x4u, c.ecx);  // 00043A86 mov [ebp-0x04], ecx
        c.ecx = R32(c.eax + c.ebp * 1 - 0x4u);  // 00043A89 mov ecx, [eax+ebp*1-0x04]
        c.ebx = Pop(c);  // 00043A8D pop ebx
        c.edi = Pop(c);  // 00043A8E pop edi
        c.ecx = c.ecx | 0x1u;  // 00043A8F or ecx, 0x01
        W32(c.eax + c.ebp * 1 - 0x4u, c.ecx);  // 00043A92 mov [eax+ebp*1-0x04], ecx
        c.esi = Pop(c);  // 00043A96 pop esi
        c.eax = c.ebp;  // 00043A97 mov eax, ebp
        c.ebp = Pop(c);  // 00043A99 pop ebp
        c.ecx = Pop(c);  // 00043A9A pop ecx
        return Ret(c);  // 00043A9B ret
    }
    c.edx = R32(c.ebp - 0x4u);  // 00043A9C mov edx, [ebp-0x04]
    c.edx = c.edx & 0x1u;  // 00043A9F and edx, 0x01
    c.edx = c.edx | c.esi;  // 00043AA2 or edx, esi
    W32(c.ebp - 0x4u, c.edx);  // 00043AA4 mov [ebp-0x04], edx
    c.eax = c.esi + c.ebp * 1 - 0x8u;  // 00043AA7 lea eax, [esi+ebp*1-0x08]
    c.edx = c.ecx;  // 00043AAB mov edx, ecx
    c.edx = c.edx | 0x1u;  // 00043AAD or edx, 0x01
    W32(c.eax + 0x4u, c.edx);  // 00043AB0 mov [eax+0x04], edx
    W32(c.eax + c.ecx * 1 + 0x4u, R32(c.eax + c.ecx * 1 + 0x4u) | 0x1u);  // 00043AB3 or dword ptr [eax+ecx*1+0x04], 0x01
    c.eax = c.eax + 0x8u;  // 00043AB8 add eax, 0x08
    Push(c, c.eax);  // 00043ABB push eax
    CallAt(c, 0x00043260, 0x00043AC1);  // 00043ABC call 0x00043260
    c.esp = c.esp + 0x4u;  // 00043AC1 add esp, 0x04
    c.ebx = Pop(c);  // 00043AC4 pop ebx
    c.edi = Pop(c);  // 00043AC5 pop edi
    c.esi = Pop(c);  // 00043AC6 pop esi
    c.eax = c.ebp;  // 00043AC7 mov eax, ebp
    c.ebp = Pop(c);  // 00043AC9 pop ebp
    c.ecx = Pop(c);  // 00043ACA pop ecx
    return Ret(c);  // 00043ACB ret
loc_00043ACC:
    c.ecx = c.edi - 0x4u;  // 00043ACC lea ecx, [edi-0x04]
    c.edx = c.ecx;  // 00043ACF mov edx, ecx
    c.edx = c.edx >> 2u;  // 00043AD1 shr edx, 0x02
    if (c.edx > 0x9u) {  // 00043AD7 jbe 0x00043B01
        c.edi = c.eax;  // 00043AD9 mov edi, eax
        c.eax = c.ecx;  // 00043ADB mov eax, ecx
        c.ecx = c.ecx >> 2u;  // 00043ADD shr ecx, 0x02
        c.esi = c.ebp;  // 00043AE0 mov esi, ebp
        x86_rep_movs(c, kernel::g_base, 4);  // 00043AE2 rep movsd
        c.ecx = c.eax;  // 00043AE4 mov ecx, eax
        c.ecx = c.ecx & 0x3u;  // 00043AE6 and ecx, 0x03
        Push(c, c.ebp);  // 00043AE9 push ebp
        x86_rep_movs(c, kernel::g_base, 1);  // 00043AEA rep movsb
        CallAt(c, 0x00043260, 0x00043AF1);  // 00043AEC call 0x00043260
        c.eax = R32(c.esp + 0x1Cu);  // 00043AF1 mov eax, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 00043AF5 add esp, 0x04
        c.ebx = Pop(c);  // 00043AF8 pop ebx
        c.edi = Pop(c);  // 00043AF9 pop edi
        c.esi = Pop(c);  // 00043AFA pop esi
        c.eax = c.eax + 0x8u;  // 00043AFB add eax, 0x08
        c.ebp = Pop(c);  // 00043AFE pop ebp
        c.ecx = Pop(c);  // 00043AFF pop ecx
        return Ret(c);  // 00043B00 ret
    }
    ua = c.edx; ub = 0x4u;
    c.ecx = R32(c.ebp);  // 00043B04 mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 00043B07 mov [eax], ecx
    c.ecx = R32(c.ebp + 0x4u);  // 00043B09 mov ecx, [ebp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00043B0C mov [eax+0x04], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 00043B0F mov ecx, [ebp+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00043B12 mov [eax+0x08], ecx
    if (ua <= ub) goto loc_00043B45;  // 00043B15 jbe 0x00043B45
    ua = c.edx; ub = 0x6u;
    c.ecx = R32(c.ebp + 0xCu);  // 00043B1A mov ecx, [ebp+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 00043B1D mov [eax+0x0C], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00043B20 mov ecx, [ebp+0x10]
    W32(c.eax + 0x10u, c.ecx);  // 00043B23 mov [eax+0x10], ecx
    if (ua <= ub) goto loc_00043B45;  // 00043B26 jbe 0x00043B45
    ua = c.edx; ub = 0x8u;
    c.ecx = R32(c.ebp + 0x14u);  // 00043B2B mov ecx, [ebp+0x14]
    W32(c.eax + 0x14u, c.ecx);  // 00043B2E mov [eax+0x14], ecx
    c.ecx = R32(c.ebp + 0x18u);  // 00043B31 mov ecx, [ebp+0x18]
    W32(c.eax + 0x18u, c.ecx);  // 00043B34 mov [eax+0x18], ecx
    if (ua <= ub) goto loc_00043B45;  // 00043B37 jbe 0x00043B45
    c.edx = R32(c.ebp + 0x1Cu);  // 00043B39 mov edx, [ebp+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 00043B3C mov [eax+0x1C], edx
    c.ecx = R32(c.ebp + 0x20u);  // 00043B3F mov ecx, [ebp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 00043B42 mov [eax+0x20], ecx
loc_00043B45:
    Push(c, c.ebp);  // 00043B45 push ebp
    CallAt(c, 0x00043260, 0x00043B4B);  // 00043B46 call 0x00043260
    c.eax = R32(c.esp + 0x1Cu);  // 00043B4B mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00043B4F add esp, 0x04
    c.ebx = Pop(c);  // 00043B52 pop ebx
    c.edi = Pop(c);  // 00043B53 pop edi
    c.esi = Pop(c);  // 00043B54 pop esi
    c.eax = c.eax + 0x8u;  // 00043B55 add eax, 0x08
    c.ebp = Pop(c);  // 00043B58 pop ebp
    c.ecx = Pop(c);  // 00043B59 pop ecx
    return Ret(c);  // 00043B5A ret
loc_00043B5B:
    CallAt(c, 0x001F0AC5, 0x00043B60);  // 00043B5B call 0x001F0AC5
    c.edi = Pop(c);  // 00043B60 pop edi
    c.esi = Pop(c);  // 00043B61 pop esi
    W32(c.eax, 0xCu);  // 00043B62 mov dword ptr [eax], 0x0C
    c.eax = 0u;  // 00043B68 xor eax, eax
    c.ebp = Pop(c);  // 00043B6A pop ebp
    c.ecx = Pop(c);  // 00043B6B pop ecx
    return Ret(c);  // 00043B6C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000429A0) { decomp::Heap_TotalAllocated(ctx); }
DECOMP_FUNC(00042A20) { decomp::Heap_TotalFree(ctx); }
DECOMP_FUNC(00043970) { decomp::Heap_Realloc(ctx); }
