// CRT functions whose flags cross a label or come from a carry (_ftol2, _control87, wcsncpy, wcscmp, the C locale's
// CompareStringA, the exception type match, the 12-byte long double multiply) and a wide string hash (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. A carry an adc or sbb reads is worked out from the instruction that set it (each such line
// says which), as is a jump whose compare comes before a label.
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// CRT_ftol2: _ftol2's x87 path: st0 to a 64-bit integer in edx:eax, truncated whatever the rounding mode: rounded by fistp, then the difference from st0 (as a float) moves the result by one toward zero when the rounding went the other way; st0 is popped
void CRT_ftol2(X86Context& c) {
    uint32_t cf = 0;
    Push(c, c.ebp);  // 001F0BF4 push ebp
    c.ebp = c.esp;  // 001F0BF5 mov ebp, esp
    c.esp = c.esp - 0x20u;  // 001F0BF7 sub esp, 0x20
    c.esp = c.esp & 0xFFFFFFF0u;  // 001F0BFA and esp, 0xFFFFFFF0
    { double v = ST(c, 0); x87_push(c, v); }  // 001F0BFD fld st0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 001F0BFF fst [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<uint64_t>(ea) = (uint64_t)x87_to_i64(c, ST(c, 0)); x87_pop(c); }  // 001F0C03 fistp [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 001F0C07 fild [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 001F0C0B mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x10u);  // 001F0C0F mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_001F0C53;  // 001F0C15 jz 0x001F0C53
loc_001F0C17:
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d - s)); x87_pop(c); }  // 001F0C17 fsubp st1, st0
    if (int32_t(c.edx) < 0) {  // 001F0C1B jns 0x001F0C3B
        FstpF(c, c.esp);  // 001F0C1D fstp [esp]
        c.ecx = R32(c.esp);  // 001F0C20 mov ecx, [esp]
        c.ecx = c.ecx ^ 0x80000000u;  // 001F0C23 xor ecx, 0x80000000
        cf = c.ecx >= 0x80000001u;  // the carry of the add below
        c.ecx = c.ecx + 0x7FFFFFFFu;  // 001F0C29 add ecx, 0x7FFFFFFF
        c.eax = c.eax + cf;  // 001F0C2F adc eax, 0x00
        cf = cf && c.eax == 0u;  // its carry
        c.edx = R32(c.esp + 0x14u);  // 001F0C32 mov edx, [esp+0x14]
        c.edx = c.edx + cf;  // 001F0C36 adc edx, 0x00
        goto loc_001F0C67;  // 001F0C39 jmp 0x001F0C67
    }
    FstpF(c, c.esp);  // 001F0C3B fstp [esp]
    c.ecx = R32(c.esp);  // 001F0C3E mov ecx, [esp]
    cf = c.ecx >= 0x80000001u;  // the carry of the add below
    c.ecx = c.ecx + 0x7FFFFFFFu;  // 001F0C41 add ecx, 0x7FFFFFFF
    { const uint32_t borrow = cf && c.eax == 0u; c.eax = c.eax - cf; cf = borrow; }  // 001F0C47 sbb eax, 0x00
    c.edx = R32(c.esp + 0x14u);  // 001F0C4A mov edx, [esp+0x14]
    c.edx = c.edx - cf;  // 001F0C4E sbb edx, 0x00
    goto loc_001F0C67;  // 001F0C51 jmp 0x001F0C67
loc_001F0C53:
    c.edx = R32(c.esp + 0x14u);  // 001F0C53 mov edx, [esp+0x14]
    if ((c.edx & 0x7FFFFFFFu) != 0) goto loc_001F0C17;  // 001F0C5D jnz 0x001F0C17
    FstpF(c, c.esp + 0x18u);  // 001F0C5F fstp [esp+0x18]
    FstpF(c, c.esp + 0x18u);  // 001F0C63 fstp [esp+0x18]
loc_001F0C67:
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F0C67 leave
    return Ret(c);  // 001F0C68 ret
}

// WStr_HashToHex12: the hash of a wide string (first argument): for each character h = (h * 0x10000 + ch) mod 0xFFFFFFFFFFC5 (CRT_allmul, CRT_aullrem), written as 12 hex digits at the second argument, most significant first, then a 0 (ret 0xC)
void WStr_HashToHex12(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001E8B82 push ebp
    c.ebp = c.esp;  // 001E8B83 mov ebp, esp
    Push(c, c.ecx);  // 001E8B85 push ecx
    Push(c, c.ecx);  // 001E8B86 push ecx
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) & 0x0u);  // 001E8B87 and dword ptr [ebp-0x08], 0x00
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001E8B8B and dword ptr [ebp-0x04], 0x00
    Push(c, c.ebx);  // 001E8B8F push ebx
    Push(c, c.esi);  // 001E8B90 push esi
    c.esi = R32(c.ebp + 0x8u);  // 001E8B91 mov esi, [ebp+0x08]
    c.eax = 0u;  // 001E8B94 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 001E8B96 mov ax, word ptr [esi]
    ua = (c.eax & 0xFFFF);
    Push(c, c.edi);  // 001E8B9C push edi
    if (ua == 0) goto loc_001E8BDF;  // 001E8B9D jz 0x001E8BDF
    c.edi = c.eax;  // 001E8B9F mov edi, eax
loc_001E8BA1:
    Push(c, 0x0u);  // 001E8BA1 push 0x00
    Push(c, 0x10000u);  // 001E8BA3 push 0x10000
    Push(c, R32(c.ebp - 0x4u));  // 001E8BA8 push [ebp-0x04]
    Push(c, R32(c.ebp - 0x8u));  // 001E8BAB push [ebp-0x08]
    CallAt(c, 0x001F1170, 0x001E8BB3);  // 001E8BAE call 0x001F1170
    c.ecx = c.eax;  // 001E8BB3 mov ecx, eax
    c.eax = (c.edi & 0xFFFF);  // 001E8BB5 movzx eax, di
    c.ebx = c.edx;  // 001E8BB8 mov ebx, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001E8BBA cdq
    Push(c, 0xFFFFu);  // 001E8BBB push 0xFFFF
    c.ecx = c.ecx + c.eax;  // 001E8BC0 add ecx, eax
    Push(c, 0xFFFFFFC5u);  // 001E8BC2 push 0xFFFFFFC5
    c.ebx = c.ebx + c.edx + (c.ecx < c.eax ? 1u : 0u);  // 001E8BC4 adc ebx, edx (the carry of add ecx, eax)
    Push(c, c.ebx);  // 001E8BC6 push ebx
    Push(c, c.ecx);  // 001E8BC7 push ecx
    CallAt(c, 0x001F1730, 0x001E8BCD);  // 001E8BC8 call 0x001F1730
    c.esi = c.esi + 1u;  // 001E8BCD inc esi
    c.esi = c.esi + 1u;  // 001E8BCE inc esi
    c.edi = 0u;  // 001E8BCF xor edi, edi
    SetLow16(c.edi, uint32_t(R16(c.esi)));  // 001E8BD1 mov di, word ptr [esi]
    ua = (c.edi & 0xFFFF);
    W32(c.ebp - 0x8u, c.eax);  // 001E8BD7 mov [ebp-0x08], eax
    W32(c.ebp - 0x4u, c.edx);  // 001E8BDA mov [ebp-0x04], edx
    if (ua != 0) goto loc_001E8BA1;  // 001E8BDD jnz 0x001E8BA1
loc_001E8BDF:
    c.edi = R32(c.ebp + 0xCu);  // 001E8BDF mov edi, [ebp+0x0C]
    Push(c, 0xBu);  // 001E8BE2 push 0x0B
    c.esi = Pop(c);  // 001E8BE4 pop esi
    c.ebx = 0u;  // 001E8BE5 xor ebx, ebx
loc_001E8BE7:
    c.eax = R32(c.ebp - 0x8u);  // 001E8BE7 mov eax, [ebp-0x08]
    c.edx = R32(c.ebp - 0x4u);  // 001E8BEA mov edx, [ebp-0x04]
    c.ecx = c.ebx;  // 001E8BED mov ecx, ebx
    CallAt(c, 0x001F2470, 0x001E8BF4);  // 001E8BEF call 0x001F2470
    c.eax = c.eax & 0xFu;  // 001E8BF4 and eax, 0x0F
    Push(c, c.eax);  // 001E8BF7 push eax
    CallAt(c, 0x001E8B6E, 0x001E8BFD);  // 001E8BF8 call 0x001E8B6E
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 001E8BFD mov byte ptr [esi+edi*1], al
    c.ebx = c.ebx + 0x4u;  // 001E8C00 add ebx, 0x04
    c.esi = c.esi - 1u;  // 001E8C03 dec esi
    if (int32_t(c.ebx) <= int32_t(0x2Cu)) goto loc_001E8BE7;  // 001E8C07 jle 0x001E8BE7
    W8(c.edi + 0xCu, uint8_t(0x0u));  // 001E8C09 mov byte ptr [edi+0x0C], 0x00
    c.edi = Pop(c);  // 001E8C0D pop edi
    c.esi = Pop(c);  // 001E8C0E pop esi
    c.ebx = Pop(c);  // 001E8C0F pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001E8C10 leave
    return Ret(c, 0xC);  // 001E8C11 ret 0x0C
}

// CRT_CompareStringA: the C locale's CompareStringA (flags, string 1, length 1, string 2, length 2; ret 0x14): 1, 2 or 3 for less, equal or greater, by the character class table 0x8CFF18 and the flags 1, 4 and 0x1000 (the result through the table 0x8D0318); 0 and error 0x57 (0x1E7CAC) for a null string or a length below -1
void CRT_CompareStringA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001EE4F6 push ebp
    c.ebp = c.esp;  // 001EE4F7 mov ebp, esp
    Push(c, c.ecx);  // 001EE4F9 push ecx
    Push(c, c.ecx);  // 001EE4FA push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 001EE4FB mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 001EE4FE mov eax, ecx
    c.eax = c.eax >> 12u;  // 001EE500 shr eax, 0x0C
    Push(c, c.ebx);  // 001EE503 push ebx
    Push(c, c.esi);  // 001EE504 push esi
    c.edx = c.ecx;  // 001EE505 mov edx, ecx
    c.esi = 0u;  // 001EE507 xor esi, esi
    c.eax = ~c.eax;  // 001EE509 not eax
    c.edx = c.edx & 0x1u;  // 001EE50B and edx, 0x01
    c.ecx = c.ecx & 0x4u;  // 001EE50E and ecx, 0x04
    c.eax = c.eax & 0x1u;  // 001EE511 and eax, 0x01
    ua = R32(c.ebp + 0xCu); ub = c.esi;
    Push(c, c.edi);  // 001EE517 push edi
    W32(c.ebp - 0x4u, c.esi);  // 001EE518 mov [ebp-0x04], esi
    W32(c.ebp - 0x8u, c.edx);  // 001EE51B mov [ebp-0x08], edx
    W32(c.ebp + 0x8u, c.ecx);  // 001EE51E mov [ebp+0x08], ecx
    if (ua == ub) goto loc_001EE66F;  // 001EE521 jz 0x001EE66F
    if (R32(c.ebp + 0x14u) == c.esi) goto loc_001EE66F;  // 001EE52A jz 0x001EE66F
    if (int32_t(R32(c.ebp + 0x10u)) < int32_t(0xFFFFFFFFu)) goto loc_001EE66F;  // 001EE534 jl 0x001EE66F
    if (int32_t(R32(c.ebp + 0x18u)) < int32_t(0xFFFFFFFFu)) goto loc_001EE66F;  // 001EE53E jl 0x001EE66F
loc_001EE547:
    if (R32(c.ebp + 0x10u) == c.esi) goto loc_001EE650;  // 001EE547 jz 0x001EE650 (001EE544 and 001EE631 cmp [ebp+0x10], esi)
    ua = R32(c.ebp + 0x18u); ub = c.esi;
    c.ecx = 0x10000u;  // 001EE550 mov ecx, 0x10000
    if (ua == ub) goto loc_001EE64B;  // 001EE555 jz 0x001EE64B
    c.edx = R32(c.ebp + 0xCu);  // 001EE55B mov edx, [ebp+0x0C]
    SetLow8(c.edx, uint32_t(R8(c.edx)));  // 001EE55E mov dl, byte ptr [edx]
    if ((c.edx & 0xFF) == 0) goto loc_001EE639;  // 001EE562 jz 0x001EE639
    c.esi = R32(c.ebp + 0x14u);  // 001EE568 mov esi, [ebp+0x14]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 001EE56B mov bl, byte ptr [esi]
    if ((c.ebx & 0xFF) == 0) goto loc_001EE646;  // 001EE56F jz 0x001EE646
    ua = c.eax;
    SetLow16(c.edx, (c.edx & 0xFF));  // 001EE577 movzx dx, dl
    SetLow16(c.ebx, (c.ebx & 0xFF));  // 001EE57B movzx bx, bl
    c.edi = (c.edx & 0xFFFF);  // 001EE57F movzx edi, dx
    c.esi = R32(c.edi * 4 + 0x8CFF18u);  // 001EE582 mov esi, [edi*4+0x8CFF18]
    c.ebx = (c.ebx & 0xFFFF);  // 001EE589 movzx ebx, bx
    c.edx = R32(c.ebx * 4 + 0x8CFF18u);  // 001EE58C mov edx, [ebx*4+0x8CFF18]
    if (ua == 0) goto loc_001EE5E5;  // 001EE593 jz 0x001EE5E5
    if ((c.ecx & c.esi) == 0) goto loc_001EE5CE;  // 001EE597 jz 0x001EE5CE
    if ((c.ecx & c.edx) != 0) {  // 001EE59B jz 0x001EE5B5
        if (c.esi < c.edx) {  // 001EE59F jnb 0x001EE5AA
            W32(c.ebp - 0x4u, 0x7u);  // 001EE5A1 mov dword ptr [ebp-0x04], 0x07
            goto loc_001EE623;  // 001EE5A8 jmp 0x001EE623
        }
        if (c.esi <= c.edx) goto loc_001EE623;  // 001EE5AA jbe 0x001EE623 (001EE59D cmp esi, edx)
        W32(c.ebp - 0x4u, 0xBu);  // 001EE5AC mov dword ptr [ebp-0x04], 0x0B
        goto loc_001EE623;  // 001EE5B3 jmp 0x001EE623
    }
    if (R32(c.ebp - 0x4u) == 0x0u) {  // 001EE5B9 jnz 0x001EE5C2
        W32(c.ebp - 0x4u, 0x4u);  // 001EE5BB mov dword ptr [ebp-0x04], 0x04
    }
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0x1u);  // 001EE5C2 or dword ptr [ebp-0x04], 0x01
loc_001EE5C6:
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) + 1u);  // 001EE5C6 inc [ebp+0x0C]
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001EE5C9 dec [ebp+0x10]
    goto loc_001EE62F;  // 001EE5CC jmp 0x001EE62F
loc_001EE5CE:
    if ((c.ecx & c.edx) == 0) goto loc_001EE5E5;  // 001EE5D0 jz 0x001EE5E5
    if (R32(c.ebp - 0x4u) == 0x0u) {  // 001EE5D6 jnz 0x001EE5DF
        W32(c.ebp - 0x4u, 0x8u);  // 001EE5D8 mov dword ptr [ebp-0x04], 0x08
    }
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0x2u);  // 001EE5DF or dword ptr [ebp-0x04], 0x02
    goto loc_001EE629;  // 001EE5E3 jmp 0x001EE629
loc_001EE5E5:
    if (R32(c.ebp + 0x8u) != 0x0u) {  // 001EE5E9 jz 0x001EE5F8
        c.ecx = 0x20000u;  // 001EE5EB mov ecx, 0x20000
        if ((c.ecx & c.esi) != 0) goto loc_001EE5C6;  // 001EE5F2 jnz 0x001EE5C6
        if ((c.ecx & c.edx) != 0) goto loc_001EE629;  // 001EE5F6 jnz 0x001EE629
    }
    if (R32(c.ebp - 0x8u) == 0x0u) goto loc_001EE61D;  // 001EE5FC jz 0x001EE61D
    c.ecx = 0x100000u;  // 001EE5FE mov ecx, 0x100000
    if ((c.ecx & c.esi) != 0) {  // 001EE605 jz 0x001EE610
        c.esi = c.edi + 0x20u;  // 001EE607 lea esi, [edi+0x20]
        c.esi = c.esi | 0x80000u;  // 001EE60A or esi, 0x80000
    }
    if ((c.ecx & c.edx) == 0) goto loc_001EE61D;  // 001EE612 jz 0x001EE61D
    c.edx = c.ebx + 0x20u;  // 001EE614 lea edx, [ebx+0x20]
    c.edx = c.edx | 0x80000u;  // 001EE617 or edx, 0x80000
loc_001EE61D:
    if (c.esi < c.edx) goto loc_001EE641;  // 001EE61F jb 0x001EE641
    if (c.esi > c.edx) goto loc_001EE646;  // 001EE621 jnbe 0x001EE646
loc_001EE623:
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) + 1u);  // 001EE623 inc [ebp+0x0C]
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001EE626 dec [ebp+0x10]
loc_001EE629:
    W32(c.ebp + 0x14u, R32(c.ebp + 0x14u) + 1u);  // 001EE629 inc [ebp+0x14]
    W32(c.ebp + 0x18u, R32(c.ebp + 0x18u) - 1u);  // 001EE62C dec [ebp+0x18]
loc_001EE62F:
    c.esi = 0u;  // 001EE62F xor esi, esi
    goto loc_001EE547;  // 001EE634 jmp 0x001EE547
loc_001EE639:
    c.eax = R32(c.ebp + 0x14u);  // 001EE639 mov eax, [ebp+0x14]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001EE655;  // 001EE63F jz 0x001EE655
loc_001EE641:
    c.eax = 0u;  // 001EE641 xor eax, eax
    c.eax = c.eax + 1u;  // 001EE643 inc eax
    goto loc_001EE678;  // 001EE644 jmp 0x001EE678
loc_001EE646:
    Push(c, 0x3u);  // 001EE646 push 0x03
    c.eax = Pop(c);  // 001EE648 pop eax
    goto loc_001EE678;  // 001EE649 jmp 0x001EE678
loc_001EE64B:
    if (R32(c.ebp + 0x10u) != c.esi) goto loc_001EE661;  // 001EE64E jnz 0x001EE661
loc_001EE650:
    if (R32(c.ebp + 0x18u) != c.esi) goto loc_001EE661;  // 001EE653 jnz 0x001EE661
loc_001EE655:
    c.eax = R32(c.ebp - 0x4u);  // 001EE655 mov eax, [ebp-0x04]
    c.eax = R32(c.eax * 4 + 0x8D0318u);  // 001EE658 mov eax, [eax*4+0x8D0318]
    goto loc_001EE678;  // 001EE65F jmp 0x001EE678
loc_001EE661:
    c.eax = 0u;  // 001EE661 xor eax, eax
    SetLow8(c.eax, (R32(c.ebp + 0x10u) == c.esi) ? 1u : 0u);  // 001EE666 setz al
    c.eax = c.eax + c.eax * 1 + 0x1u;  // 001EE669 lea eax, [eax+eax*1+0x01]
    goto loc_001EE678;  // 001EE66D jmp 0x001EE678
loc_001EE66F:
    Push(c, 0x57u);  // 001EE66F push 0x57
    CallAt(c, 0x001E7CAC, 0x001EE676);  // 001EE671 call 0x001E7CAC
    c.eax = 0u;  // 001EE676 xor eax, eax
loc_001EE678:
    c.edi = Pop(c);  // 001EE678 pop edi
    c.esi = Pop(c);  // 001EE679 pop esi
    c.ebx = Pop(c);  // 001EE67A pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EE67B leave
    return Ret(c, 0x14);  // 001EE67C ret 0x14
}

// CRT_control87: _control87(new, mask): the x87 control word turned into the abstract one, its masked bits replaced by those of new, turned back and loaded; returns the new abstract word
void CRT_control87(X86Context& c) {
    Push(c, c.ebp);  // 001F0A0E push ebp
    c.ebp = c.esp;  // 001F0A0F mov ebp, esp
    Push(c, c.ecx);  // 001F0A11 push ecx
    Push(c, c.ebx);  // 001F0A12 push ebx
    { uint32_t ea = (uint32_t)(c.ebp + 0xFFFFFFFCu); kernel::G<uint16_t>(ea) = c.fcw; }  // 001F0A14 fnstcw word ptr [ebp-0x04]
    c.ebx = R32(c.ebp - 0x4u);  // 001F0A17 mov ebx, [ebp-0x04]
    CallAt(c, 0x001F08EE, 0x001F0A1F);  // 001F0A1A call 0x001F08EE
    c.ebx = c.eax;  // 001F0A1F mov ebx, eax
    c.eax = R32(c.ebp + 0xCu);  // 001F0A21 mov eax, [ebp+0x0C]
    c.eax = ~c.eax;  // 001F0A24 not eax
    c.ebx = c.ebx & c.eax;  // 001F0A26 and ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 001F0A28 mov eax, [ebp+0x08]
    c.eax = c.eax & R32(c.ebp + 0xCu);  // 001F0A2B and eax, [ebp+0x0C]
    c.ebx = c.ebx | c.eax;  // 001F0A2E or ebx, eax
    CallAt(c, 0x001F0980, 0x001F0A35);  // 001F0A30 call 0x001F0980
    W32(c.ebp + 0xCu, c.eax);  // 001F0A35 mov [ebp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.ebp + 0xCu); c.fcw = kernel::G<uint16_t>(ea); }  // 001F0A38 fldcw word ptr [ebp+0x0C]
    c.eax = c.ebx;  // 001F0A3B mov eax, ebx
    c.ebx = Pop(c);  // 001F0A3D pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F0A3E leave
    return Ret(c);  // 001F0A3F ret
}

// CRT_wcsncpy: wcsncpy: up to count wide characters copied from the second argument to the first, the rest of count filled with 0 (rep stosd, then one rep stosw for an odd one); returns the destination
void CRT_wcsncpy(X86Context& c) {
    uint32_t cf = 0;
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001F1397 mov ecx, [esp+0x0C]
    ua = c.ecx;
    Push(c, c.esi);  // 001F139D push esi
    Push(c, c.edi);  // 001F139E push edi
    c.edi = R32(c.esp + 0xCu);  // 001F139F mov edi, [esp+0x0C]
    c.esi = c.edi;  // 001F13A3 mov esi, edi
    if (ua == 0) goto loc_001F13CF;  // 001F13A5 jz 0x001F13CF
    c.edx = R32(c.esp + 0x10u);  // 001F13A7 mov edx, [esp+0x10]
loc_001F13AB:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 001F13AB mov ax, word ptr [edx]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 001F13AE mov word ptr [edi], ax
    c.edi = c.edi + 1u;  // 001F13B1 inc edi
    c.edi = c.edi + 1u;  // 001F13B2 inc edi
    c.edx = c.edx + 1u;  // 001F13B3 inc edx
    c.edx = c.edx + 1u;  // 001F13B4 inc edx
    if ((c.eax & 0xFFFF) != 0) {  // 001F13B8 jz 0x001F13BD
        c.ecx = c.ecx - 1u;  // 001F13BA dec ecx
        if (c.ecx != 0) goto loc_001F13AB;  // 001F13BB jnz 0x001F13AB
    }
    if (c.ecx == 0) goto loc_001F13CF;  // 001F13BF jz 0x001F13CF
    c.ecx = c.ecx - 1u;  // 001F13C1 dec ecx
    if (c.ecx == 0) goto loc_001F13CF;  // 001F13C2 jz 0x001F13CF
    c.eax = 0u;  // 001F13C4 xor eax, eax
    cf = c.ecx & 1u;  // the bit shifted out
    c.ecx = c.ecx >> 1u;  // 001F13C6 shr ecx, 0x01
    x86_rep_stos(c, kernel::g_base, 4);  // 001F13C8 rep stosd
    c.ecx = c.ecx + c.ecx + cf;  // 001F13CA adc ecx, ecx
    x86_rep_stos(c, kernel::g_base, 2);  // 001F13CC rep stosw
loc_001F13CF:
    c.edi = Pop(c);  // 001F13CF pop edi
    c.eax = c.esi;  // 001F13D0 mov eax, esi
    c.esi = Pop(c);  // 001F13D2 pop esi
    return Ret(c);  // 001F13D3 ret
}

// CRT_wcscmp: wcscmp: the two wide strings compared: -1, 0 or 1
void CRT_wcscmp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 001F24ED mov edx, [esp+0x04]
    Push(c, c.esi);  // 001F24F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 001F24F2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 001F24F6 push edi
    goto loc_001F2502;  // 001F24F7 jmp 0x001F2502
loc_001F24F9:
    if ((c.ecx & 0xFFFF) == 0) goto loc_001F250F;  // 001F24FC jz 0x001F250F
    c.edx = c.edx + 1u;  // 001F24FE inc edx
    c.edx = c.edx + 1u;  // 001F24FF inc edx
    c.esi = c.esi + 1u;  // 001F2500 inc esi
    c.esi = c.esi + 1u;  // 001F2501 inc esi
loc_001F2502:
    SetLow16(c.ecx, uint32_t(R16(c.esi)));  // 001F2502 mov cx, word ptr [esi]
    c.eax = uint32_t(R16(c.edx));  // 001F2505 movzx eax, word ptr [edx]
    c.edi = (c.ecx & 0xFFFF);  // 001F2508 movzx edi, cx
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;  // 001F250B sub eax, edi
    if (ua == ub) goto loc_001F24F9;  // 001F250D jz 0x001F24F9
loc_001F250F:
    ua = c.eax;
    c.edi = Pop(c);  // 001F2511 pop edi
    c.esi = Pop(c);  // 001F2512 pop esi
    if (int32_t(ua) < 0) {  // 001F2513 jnl 0x001F2519
        c.eax = c.eax | 0xFFFFFFFFu;  // 001F2515 or eax, 0xFFFFFFFF
        return Ret(c);  // 001F2518 ret
    }
    if (int32_t(ua) <= 0) return Ret(c);  // 001F2519 jle 0x001F251E (the test eax, eax at 001F250F)
    c.eax = 0u;  // 001F251B xor eax, eax
    c.eax = c.eax + 1u;  // 001F251D inc eax
    return Ret(c);  // 001F251E ret
}

// CRT_TypeMatch: the exception type match: whether the catch's type (edi) takes the thrown type (edx, the throw info on the stack): the same type descriptor or the same name, and the const, volatile and reference bits allow it (a catch with no type takes any)
void CRT_TypeMatch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x4u);  // 001F7554 mov eax, [edi+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 001F7559 push esi
    if (ua == 0) goto loc_001F75C1;  // 001F755A jz 0x001F75C1
    c.esi = c.eax + 0x8u;  // 001F755C lea esi, [eax+0x08]
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_001F75C1;  // 001F7562 jz 0x001F75C1
    c.ecx = R32(c.edx + 0x4u);  // 001F7564 mov ecx, [edx+0x04]
    if (c.eax == c.ecx) goto loc_001F759B;  // 001F7569 jz 0x001F759B
    c.eax = c.ecx + 0x8u;  // 001F756B lea eax, [ecx+0x08]
    Push(c, c.ebx);  // 001F756E push ebx
loc_001F756F:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 001F756F mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 001F7571 mov cl, bl
    ub = uint32_t(R8(c.eax));
    if ((c.ebx & 0xFF) != ub) goto loc_001F7591;  // 001F7575 jnz 0x001F7591 (001F7573 cmp bl, [eax])
    if ((c.ecx & 0xFF) != 0) {  // 001F7579 jz 0x001F758D
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 001F757B mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 001F757E mov cl, bl
        ub = uint32_t(R8(c.eax + 0x1u));
        if ((c.ebx & 0xFF) != ub) goto loc_001F7591;  // 001F7583 jnz 0x001F7591 (001F7580 cmp bl, [eax+0x01])
        c.esi = c.esi + 1u;  // 001F7585 inc esi
        c.esi = c.esi + 1u;  // 001F7586 inc esi
        c.eax = c.eax + 1u;  // 001F7587 inc eax
        c.eax = c.eax + 1u;  // 001F7588 inc eax
        if ((c.ecx & 0xFF) != 0) goto loc_001F756F;  // 001F758B jnz 0x001F756F
    }
    c.eax = 0u;  // 001F758D xor eax, eax
    goto loc_001F7596;  // 001F758F jmp 0x001F7596
loc_001F7591:
    c.eax = (c.ebx & 0xFF) < ub ? 0xFFFFFFFFu : 0u;  // 001F7591 sbb eax, eax (the carry of the cmp bl)
    c.eax = c.eax + 1u - (c.eax != 0u ? 1u : 0u);  // 001F7593 sbb eax, 0xFFFFFFFF (the carry of the sbb before: set when eax is -1)
loc_001F7596:
    ua = c.eax;
    c.ebx = Pop(c);  // 001F7598 pop ebx
    if (ua != 0) goto loc_001F75BD;  // 001F7599 jnz 0x001F75BD
loc_001F759B:
    if ((uint32_t(R8(c.edx)) & 0x2u) != 0) {  // 001F759E jz 0x001F75A5
        if ((uint32_t(R8(c.edi)) & 0x8u) == 0) goto loc_001F75BD;  // 001F75A3 jz 0x001F75BD
    }
    c.eax = R32(c.esp + 0x8u);  // 001F75A5 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 001F75A9 mov eax, [eax]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 001F75AD jz 0x001F75B4
        if ((uint32_t(R8(c.edi)) & 0x1u) == 0) goto loc_001F75BD;  // 001F75B2 jz 0x001F75BD
    }
    if (((c.eax & 0xFF) & 0x2u) == 0) goto loc_001F75C1;  // 001F75B6 jz 0x001F75C1
    if ((uint32_t(R8(c.edi)) & 0x2u) != 0) goto loc_001F75C1;  // 001F75BB jnz 0x001F75C1
loc_001F75BD:
    c.eax = 0u;  // 001F75BD xor eax, eax
    c.esi = Pop(c);  // 001F75BF pop esi
    return Ret(c);  // 001F75C0 ret
loc_001F75C1:
    c.eax = 0u;  // 001F75C1 xor eax, eax
    c.eax = c.eax + 1u;  // 001F75C3 inc eax
    c.esi = Pop(c);  // 001F75C4 pop esi
    return Ret(c);  // 001F75C5 ret
}

// CRT_ld12mul: the 12-byte long double multiply: the first argument times the second, in place (signs, exponents, the word products added with CRT_AddWithCarry, normalising, rounding, and infinity or 0 on an overflow or underflow)
void CRT_ld12mul(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F9939 push ebp
    c.ebp = c.esp;  // 001F993A mov ebp, esp
    c.esp = c.esp - 0x24u;  // 001F993C sub esp, 0x24
    c.eax = 0u;  // 001F993F xor eax, eax
    Push(c, c.ebx);  // 001F9941 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 001F9942 mov ebx, [ebp+0x0C]
    c.ecx = 0u;  // 001F9945 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.ebx + 0xAu)));  // 001F9947 mov cx, word ptr [ebx+0x0A]
    Push(c, c.esi);  // 001F994B push esi
    c.esi = R32(c.ebp + 0x8u);  // 001F994C mov esi, [ebp+0x08]
    W32(c.ebp - 0x14u, c.eax);  // 001F994F mov [ebp-0x14], eax
    W32(c.ebp - 0x24u, c.eax);  // 001F9952 mov [ebp-0x24], eax
    W32(c.ebp - 0x20u, c.eax);  // 001F9955 mov [ebp-0x20], eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001F9958 mov [ebp-0x1C], eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0xAu)));  // 001F995B mov ax, word ptr [esi+0x0A]
    Push(c, c.edi);  // 001F995F push edi
    c.edi = c.ecx;  // 001F9960 mov edi, ecx
    c.edx = 0x7FFFu;  // 001F9962 mov edx, 0x7FFF
    c.ecx = c.ecx & c.edx;  // 001F9967 and ecx, edx
    c.edi = c.edi ^ c.eax;  // 001F9969 xor edi, eax
    c.eax = c.eax & c.edx;  // 001F996B and eax, edx
    c.edi = c.edi & 0x8000u;  // 001F996D and edi, 0x8000
    ua = (c.eax & 0xFFFF); ub = 0x7FFFu;
    c.edx = c.ecx + c.eax * 1;  // 001F9977 lea edx, [ecx+eax*1]
    W32(c.ebp + 0x8u, c.edx);  // 001F997A mov [ebp+0x08], edx
    if (ua >= ub) goto loc_001F9B3B;  // 001F997D jnb 0x001F9B3B
    if ((c.ecx & 0xFFFF) >= 0x7FFFu) goto loc_001F9B3B;  // 001F9988 jnb 0x001F9B3B
    if ((c.edx & 0xFFFF) > 0xBFFDu) goto loc_001F9B3B;  // 001F9993 jnbe 0x001F9B3B
    if ((c.edx & 0xFFFF) <= 0x3FBFu) {  // 001F999E jnbe 0x001F99A4
        c.eax = 0u;  // 001F99A0 xor eax, eax
        goto loc_001F99DE;  // 001F99A2 jmp 0x001F99DE
    }
    ua = (c.eax & 0xFFFF);
    c.edx = 0x7FFFFFFFu;  // 001F99A7 mov edx, 0x7FFFFFFF
    if (ua == 0) {  // 001F99AC jnz 0x001F99C6
        W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F99AE inc [ebp+0x08]
        c.eax = 0u;  // 001F99B1 xor eax, eax
        if ((R32(c.esi + 0x8u) & c.edx) != 0) goto loc_001F99C8;  // 001F99B6 jnz 0x001F99C8
        if (R32(c.esi + 0x4u) != c.eax) goto loc_001F99C8;  // 001F99BB jnz 0x001F99C8
        if (R32(c.esi) != c.eax) goto loc_001F99C8;  // 001F99BF jnz 0x001F99C8
        goto loc_001F9B35;  // 001F99C1 jmp 0x001F9B35
    }
    c.eax = 0u;  // 001F99C6 xor eax, eax
loc_001F99C8:
    if ((c.ecx & 0xFFFF) != (c.eax & 0xFFFF)) goto loc_001F99EB;  // 001F99CB jnz 0x001F99EB
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F99CD inc [ebp+0x08]
    if ((R32(c.ebx + 0x8u) & c.edx) != 0) goto loc_001F99EB;  // 001F99D3 jnz 0x001F99EB
    if (R32(c.ebx + 0x4u) != c.eax) goto loc_001F99EB;  // 001F99D8 jnz 0x001F99EB
    if (R32(c.ebx) != c.eax) goto loc_001F99EB;  // 001F99DC jnz 0x001F99EB
loc_001F99DE:
    W32(c.esi + 0x8u, c.eax);  // 001F99DE mov [esi+0x08], eax
    W32(c.esi + 0x4u, c.eax);  // 001F99E1 mov [esi+0x04], eax
    W32(c.esi, c.eax);  // 001F99E4 mov [esi], eax
    goto loc_001F9B56;  // 001F99E6 jmp 0x001F9B56
loc_001F99EB:
    W32(c.ebp - 0x10u, c.eax);  // 001F99EB mov [ebp-0x10], eax
    c.eax = c.ebp - 0x20u;  // 001F99EE lea eax, [ebp-0x20]
    W32(c.ebp - 0x4u, c.eax);  // 001F99F1 mov [ebp-0x04], eax
    W32(c.ebp + 0xCu, 0x5u);  // 001F99F4 mov dword ptr [ebp+0x0C], 0x05
loc_001F99FB:
    c.eax = R32(c.ebp - 0x10u);  // 001F99FB mov eax, [ebp-0x10]
    c.eax = c.eax + c.eax;  // 001F99FE add eax, eax
    if (int32_t(R32(c.ebp + 0xCu)) <= int32_t(0x0u)) goto loc_001F9A4F;  // 001F9A04 jle 0x001F9A4F
    c.eax = c.eax + c.esi;  // 001F9A06 add eax, esi
    W32(c.ebp - 0x8u, c.eax);  // 001F9A08 mov [ebp-0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 001F9A0B mov eax, [ebp+0x0C]
    c.ecx = c.ebx + 0x8u;  // 001F9A0E lea ecx, [ebx+0x08]
    W32(c.ebp - 0xCu, c.ecx);  // 001F9A11 mov [ebp-0x0C], ecx
    W32(c.ebp - 0x18u, c.eax);  // 001F9A14 mov [ebp-0x18], eax
loc_001F9A17:
    c.eax = R32(c.ebp - 0xCu);  // 001F9A17 mov eax, [ebp-0x0C]
    c.ecx = R32(c.ebp - 0x8u);  // 001F9A1A mov ecx, [ebp-0x08]
    c.ecx = uint32_t(R16(c.ecx));  // 001F9A1D movzx ecx, word ptr [ecx]
    c.eax = uint32_t(R16(c.eax));  // 001F9A20 movzx eax, word ptr [eax]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(c.ecx));  // 001F9A23 imul eax, ecx
    c.ecx = R32(c.ebp - 0x4u);  // 001F9A26 mov ecx, [ebp-0x04]
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001F9A29 add ecx, 0xFFFFFFFC
    Push(c, c.ecx);  // 001F9A2C push ecx
    Push(c, c.eax);  // 001F9A2D push eax
    Push(c, R32(c.ecx));  // 001F9A2E push [ecx]
    CallAt(c, 0x001F9791, 0x001F9A35);  // 001F9A30 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F9A35 add esp, 0x0C
    if (c.eax != 0) {  // 001F9A3A jz 0x001F9A42
        c.eax = R32(c.ebp - 0x4u);  // 001F9A3C mov eax, [ebp-0x04]
        W16(c.eax, uint16_t(uint32_t(R16(c.eax)) + 1u));  // 001F9A3F inc word ptr [eax]
    }
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) + 0x2u);  // 001F9A42 add dword ptr [ebp-0x08], 0x02
    W32(c.ebp - 0xCu, R32(c.ebp - 0xCu) - 0x2u);  // 001F9A46 sub dword ptr [ebp-0x0C], 0x02
    W32(c.ebp - 0x18u, R32(c.ebp - 0x18u) - 1u);  // 001F9A4A dec [ebp-0x18]
    if (R32(c.ebp - 0x18u) != 0) goto loc_001F9A17;  // 001F9A4D jnz 0x001F9A17
loc_001F9A4F:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 0x2u);  // 001F9A4F add dword ptr [ebp-0x04], 0x02
    W32(c.ebp - 0x10u, R32(c.ebp - 0x10u) + 1u);  // 001F9A53 inc [ebp-0x10]
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) - 1u);  // 001F9A56 dec [ebp+0x0C]
    if (int32_t(R32(c.ebp + 0xCu)) > int32_t(0x0u)) goto loc_001F99FB;  // 001F9A5D jnle 0x001F99FB
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 0xC002u);  // 001F9A5F add dword ptr [ebp+0x08], 0xC002
    if (int16_t(uint32_t(R16(c.ebp + 0x8u))) <= int16_t(0x0u)) goto loc_001F9A92;  // 001F9A6B jle 0x001F9A92
loc_001F9A6D:
    if ((uint32_t(R8(c.ebp - 0x19u)) & 0x80u) == 0) {  // 001F9A71 jnz 0x001F9A8B
        c.eax = c.ebp - 0x24u;  // 001F9A73 lea eax, [ebp-0x24]
        Push(c, c.eax);  // 001F9A76 push eax
        CallAt(c, 0x001F9810, 0x001F9A7C);  // 001F9A77 call 0x001F9810
        W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 0xFFFFu);  // 001F9A7C add dword ptr [ebp+0x08], 0xFFFF
        ua = uint32_t(R16(c.ebp + 0x8u)); ub = 0x0u;
        c.ecx = Pop(c);  // 001F9A88 pop ecx
        if (int16_t(ua) > int16_t(ub)) goto loc_001F9A6D;  // 001F9A89 jnle 0x001F9A6D
    }
    if (int16_t(uint32_t(R16(c.ebp + 0x8u))) > int16_t(0x0u)) goto loc_001F9ACB;  // 001F9A90 jnle 0x001F9ACB
loc_001F9A92:
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 0xFFFFu);  // 001F9A92 add dword ptr [ebp+0x08], 0xFFFF
    if (int16_t(uint32_t(R16(c.ebp + 0x8u))) >= int16_t(0x0u)) goto loc_001F9ACB;  // 001F9A9E jnl 0x001F9ACB
    c.eax = R32(c.ebp + 0x8u);  // 001F9AA0 mov eax, [ebp+0x08]
    c.eax = 0u - c.eax;  // 001F9AA3 neg eax
    c.ebx = (c.eax & 0xFFFF);  // 001F9AA5 movzx ebx, ax
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + c.ebx);  // 001F9AA8 add [ebp+0x08], ebx
loc_001F9AAB:
    if ((uint32_t(R8(c.ebp - 0x24u)) & 0x1u) != 0) {  // 001F9AAF jz 0x001F9AB4
        W32(c.ebp - 0x14u, R32(c.ebp - 0x14u) + 1u);  // 001F9AB1 inc [ebp-0x14]
    }
    c.eax = c.ebp - 0x24u;  // 001F9AB4 lea eax, [ebp-0x24]
    Push(c, c.eax);  // 001F9AB7 push eax
    CallAt(c, 0x001F983E, 0x001F9ABD);  // 001F9AB8 call 0x001F983E
    c.ebx = c.ebx - 1u;  // 001F9ABD dec ebx
    ua = c.ebx;
    c.ecx = Pop(c);  // 001F9ABE pop ecx
    if (ua != 0) goto loc_001F9AAB;  // 001F9ABF jnz 0x001F9AAB
    if (R32(c.ebp - 0x14u) == 0x0u) goto loc_001F9ACB;  // 001F9AC5 jz 0x001F9ACB
    W8(c.ebp - 0x24u, uint8_t(uint32_t(R8(c.ebp - 0x24u)) | 0x1u));  // 001F9AC7 or byte ptr [ebp-0x24], 0x01
loc_001F9ACB:
    if (uint32_t(R16(c.ebp - 0x24u)) <= 0x8000u) {  // 001F9AD1 jnbe 0x001F9AE2
        c.eax = R32(c.ebp - 0x24u);  // 001F9AD3 mov eax, [ebp-0x24]
        c.eax = c.eax & 0x1FFFFu;  // 001F9AD6 and eax, 0x1FFFF
        if (c.eax != 0x18000u) goto loc_001F9B17;  // 001F9AE0 jnz 0x001F9B17
    }
    if (R32(c.ebp - 0x22u) == 0xFFFFFFFFu) {  // 001F9AE6 jnz 0x001F9B14
        W32(c.ebp - 0x22u, R32(c.ebp - 0x22u) & 0x0u);  // 001F9AE8 and dword ptr [ebp-0x22], 0x00
        if (R32(c.ebp - 0x1Eu) == 0xFFFFFFFFu) {  // 001F9AF0 jnz 0x001F9B0F
            W32(c.ebp - 0x1Eu, R32(c.ebp - 0x1Eu) & 0x0u);  // 001F9AF2 and dword ptr [ebp-0x1E], 0x00
            if (uint32_t(R16(c.ebp - 0x1Au)) == 0xFFFFu) {  // 001F9AFC jnz 0x001F9B09
                W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F9AFE inc [ebp+0x08]
                W16(c.ebp - 0x1Au, uint16_t(0x8000u));  // 001F9B01 mov word ptr [ebp-0x1A], 0x8000
                goto loc_001F9B17;  // 001F9B07 jmp 0x001F9B17
            }
            W16(c.ebp - 0x1Au, uint16_t(uint32_t(R16(c.ebp - 0x1Au)) + 1u));  // 001F9B09 inc word ptr [ebp-0x1A]
            goto loc_001F9B17;  // 001F9B0D jmp 0x001F9B17
        }
        W32(c.ebp - 0x1Eu, R32(c.ebp - 0x1Eu) + 1u);  // 001F9B0F inc [ebp-0x1E]
        goto loc_001F9B17;  // 001F9B12 jmp 0x001F9B17
    }
    W32(c.ebp - 0x22u, R32(c.ebp - 0x22u) + 1u);  // 001F9B14 inc [ebp-0x22]
loc_001F9B17:
    c.eax = R32(c.ebp + 0x8u);  // 001F9B17 mov eax, [ebp+0x08]
    if ((c.eax & 0xFFFF) >= 0x7FFFu) goto loc_001F9B3B;  // 001F9B1E jnb 0x001F9B3B
    SetLow16(c.ecx, uint32_t(R16(c.ebp - 0x22u)));  // 001F9B20 mov cx, word ptr [ebp-0x22]
    W16(c.esi, uint16_t((c.ecx & 0xFFFF)));  // 001F9B24 mov word ptr [esi], cx
    c.ecx = R32(c.ebp - 0x20u);  // 001F9B27 mov ecx, [ebp-0x20]
    W32(c.esi + 0x2u, c.ecx);  // 001F9B2A mov [esi+0x02], ecx
    c.ecx = R32(c.ebp - 0x1Cu);  // 001F9B2D mov ecx, [ebp-0x1C]
    W32(c.esi + 0x6u, c.ecx);  // 001F9B30 mov [esi+0x06], ecx
    c.eax = c.eax | c.edi;  // 001F9B33 or eax, edi
loc_001F9B35:
    W16(c.esi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 001F9B35 mov word ptr [esi+0x0A], ax
    goto loc_001F9B56;  // 001F9B39 jmp 0x001F9B56
loc_001F9B3B:
    SetLow16(c.edi, 0u - (c.edi & 0xFFFF));  // 001F9B3B neg di
    c.edi = (c.edi & 0xFFFF) != 0u ? 0xFFFFFFFFu : 0u;  // 001F9B3E sbb edi, edi (the carry of neg: di was not 0)
    W32(c.esi + 0x4u, R32(c.esi + 0x4u) & 0x0u);  // 001F9B40 and dword ptr [esi+0x04], 0x00
    c.edi = c.edi & 0x80000000u;  // 001F9B44 and edi, 0x80000000
    c.edi = c.edi + 0x7FFF8000u;  // 001F9B4A add edi, 0x7FFF8000
    W32(c.esi, R32(c.esi) & 0x0u);  // 001F9B50 and dword ptr [esi], 0x00
    W32(c.esi + 0x8u, c.edi);  // 001F9B53 mov [esi+0x08], edi
loc_001F9B56:
    c.edi = Pop(c);  // 001F9B56 pop edi
    c.esi = Pop(c);  // 001F9B57 pop esi
    c.ebx = Pop(c);  // 001F9B58 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F9B59 leave
    return Ret(c);  // 001F9B5A ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(001E8B82) { WStr_HashToHex12(ctx); }
DECOMP_FUNC(001EE4F6) { CRT_CompareStringA(ctx); }
DECOMP_FUNC(001F0A0E) { CRT_control87(ctx); }
DECOMP_FUNC(001F0BF4) { CRT_ftol2(ctx); }
DECOMP_FUNC(001F1397) { CRT_wcsncpy(ctx); }
DECOMP_FUNC(001F24ED) { CRT_wcscmp(ctx); }
DECOMP_FUNC(001F7554) { CRT_TypeMatch(ctx); }
DECOMP_FUNC(001F9939) { CRT_ld12mul(ctx); }
