// Small C runtime functions of the game's own copy of the CRT, second batch: the 64-bit shifts, divides and
// remainders, strncmp, strcspn, the lowest set bit and the millisecond timeout turned into a kernel time.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// div r32: edx:eax divided by d (quotient eax, remainder edx), the game's divide error on 0 or an overflow
inline void Div(X86Context& c, uint32_t d, uint32_t va) {
    const uint64_t n = (uint64_t(c.edx) << 32) | c.eax;
    if (!d) x86_trap(c, va, "divide error");
    const uint64_t q = n / d;
    if (q > 0xFFFFFFFFull) x86_trap(c, va, "divide error");
    c.eax = uint32_t(q);
    c.edx = uint32_t(n % d);
}

// shr hi, 1 then rcr lo, 1: a 64-bit value in hi:lo shifted right by one
inline void Shr64(uint32_t& hi, uint32_t& lo) {
    const uint32_t cf = hi & 1u;
    hi = hi >> 1u;
    lo = (lo >> 1u) | (cf << 31);
}

// Time_MsToRelative: a timeout in milliseconds (second argument) as a relative kernel time in 100 ns units,
// -(ms * 10000), written as 64 bits to the first argument, whose address is returned; 0 (no timeout) for -1 (ret 8)
void Time_MsToRelative(X86Context& c) {
    uint32_t cf = 0;
    c.eax = R32(c.esp + 0x8u);  // 001EDFB0 mov eax, [esp+0x08]
    if (c.eax == 0xFFFFFFFFu) {  // 001EDFB4 cmp eax, 0xFFFFFFFF / 001EDFB7 jnz 0x001EDFBD
        c.eax = 0u;  // 001EDFB9 xor eax, eax
        goto loc_001EDFDB;  // 001EDFBB jmp 0x001EDFDB
    }
    c.ecx = 0x2710u;  // 001EDFBD mov ecx, 0x2710
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001EDFC2 mul ecx
    c.ecx = R32(c.esp + 0x4u);  // 001EDFC4 mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 001EDFC8 mov [ecx], eax
    cf = c.eax != 0u;
    c.eax = 0u - c.eax;  // 001EDFCA neg eax
    W32(c.ecx + 0x4u, c.edx);  // 001EDFCC mov [ecx+0x04], edx
    c.edx = c.edx + cf;  // 001EDFCF adc edx, 0x00
    c.edx = 0u - c.edx;  // 001EDFD2 neg edx
    W32(c.ecx, c.eax);  // 001EDFD4 mov [ecx], eax
    W32(c.ecx + 0x4u, c.edx);  // 001EDFD6 mov [ecx+0x04], edx
    c.eax = c.ecx;  // 001EDFD9 mov eax, ecx
loc_001EDFDB:
    return Ret(c, 0x8);  // 001EDFDB ret 0x08
}

// CRT_LowestSetBit: the index of the lowest set bit of ecx in eax (eax kept when ecx is 0)
void CRT_LowestSetBit(X86Context& c) {
    if (c.ecx) c.eax = uint32_t(__builtin_ctz(c.ecx));  // 001EE680 bsf eax, ecx
    return Ret(c);  // 001EE683 ret
}

// CRT_strncmp: strncmp: the first count bytes of the two strings compared, up to the first one's terminator: 0, 1 or -1
void CRT_strncmp(X86Context& c) {
    const int32_t d = c.df ? -1 : 1;
    uint32_t a = 0, b = 0;
    Push(c, c.ebp);  // 001EEAF0 push ebp
    c.ebp = c.esp;  // 001EEAF1 mov ebp, esp
    Push(c, c.edi);  // 001EEAF3 push edi
    Push(c, c.esi);  // 001EEAF4 push esi
    Push(c, c.ebx);  // 001EEAF5 push ebx
    c.ecx = R32(c.ebp + 0x10u);  // 001EEAF6 mov ecx, [ebp+0x10]
    if (c.ecx == 0) goto loc_001EEB22;  // 001EEAF9 jecxz 0x001EEB22
    c.ebx = c.ecx;  // 001EEAFB mov ebx, ecx
    c.edi = R32(c.ebp + 0x8u);  // 001EEAFD mov edi, [ebp+0x08]
    c.esi = c.edi;  // 001EEB00 mov esi, edi
    c.eax = 0u;  // 001EEB02 xor eax, eax
    while (c.ecx) {  // 001EEB04 repne scasb
        const uint8_t v = R8(c.edi);
        c.edi += d;
        c.ecx--;
        if (uint8_t(c.eax) == v) break;
    }
    c.ecx = 0u - c.ecx;  // 001EEB06 neg ecx
    c.ecx = c.ecx + c.ebx;  // 001EEB08 add ecx, ebx
    c.edi = c.esi;  // 001EEB0A mov edi, esi
    c.esi = R32(c.ebp + 0xCu);  // 001EEB0C mov esi, [ebp+0x0C]
    while (c.ecx) {  // 001EEB0F repe cmpsb
        const uint8_t x = R8(c.esi), y = R8(c.edi);
        c.esi += d;
        c.edi += d;
        c.ecx--;
        if (x != y) break;
    }
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x1u)));  // 001EEB11 mov al, byte ptr [esi-0x01]
    c.ecx = 0u;  // 001EEB14 xor ecx, ecx
    a = c.eax & 0xFFu;
    b = uint32_t(R8(c.edi - 0x1u));  // 001EEB16 cmp al, byte ptr [edi-0x01]
    if (a > b) goto loc_001EEB20;  // 001EEB19 jnbe 0x001EEB20
    if (a == b) goto loc_001EEB22;  // 001EEB1B jz 0x001EEB22
    c.ecx = c.ecx - 0x2u;  // 001EEB1D sub ecx, 0x02
loc_001EEB20:
    c.ecx = ~c.ecx;  // 001EEB20 not ecx
loc_001EEB22:
    c.eax = c.ecx;  // 001EEB22 mov eax, ecx
    c.ebx = Pop(c);  // 001EEB24 pop ebx
    c.esi = Pop(c);  // 001EEB25 pop esi
    c.edi = Pop(c);  // 001EEB26 pop edi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EEB27 leave
    return Ret(c);  // 001EEB28 ret
}

// CRT_strcspn: strcspn: the length of the first string's start made of bytes not in the second (a 256-bit set of
// the second's bytes built on the stack)
void CRT_strcspn(X86Context& c) {
    Push(c, c.ebp);  // 001EF010 push ebp
    c.ebp = c.esp;  // 001EF011 mov ebp, esp
    Push(c, c.esi);  // 001EF013 push esi
    c.eax = 0u;  // 001EF014 xor eax, eax
    for (int i = 0; i < 8; i++) Push(c, c.eax);  // 001EF016..001EF01D push eax (8 times)
    c.edx = R32(c.ebp + 0xCu);  // 001EF01E mov edx, [ebp+0x0C]
loc_001EF024:
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 001EF024 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) != 0) {  // 001EF026 or al, al / 001EF028 jz 0x001EF033
        c.edx = c.edx + 0x1u;  // 001EF02A add edx, 0x01
        {  // 001EF02D bts [esp], eax
            const uint32_t a2 = c.esp + uint32_t((int32_t(c.eax) >> 5) * 4);
            W32(a2, R32(a2) | (1u << (c.eax & 31u)));
        }
        goto loc_001EF024;  // 001EF031 jmp 0x001EF024
    }
    c.esi = R32(c.ebp + 0x8u);  // 001EF033 mov esi, [ebp+0x08]
    c.ecx = 0xFFFFFFFFu;  // 001EF036 or ecx, 0xFFFFFFFF
loc_001EF03C:
    c.ecx = c.ecx + 0x1u;  // 001EF03C add ecx, 0x01
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EF03F mov al, byte ptr [esi]
    if ((c.eax & 0xFF) != 0) {  // 001EF041 or al, al / 001EF043 jz 0x001EF04E
        c.esi = c.esi + 0x1u;  // 001EF045 add esi, 0x01
        const uint32_t a2 = c.esp + uint32_t((int32_t(c.eax) >> 5) * 4);  // 001EF048 bt [esp], eax
        if (((R32(a2) >> (c.eax & 31u)) & 1u) == 0) goto loc_001EF03C;  // 001EF04C jnb 0x001EF03C
    }
    c.eax = c.ecx;  // 001EF04E mov eax, ecx
    c.esp = c.esp + 0x20u;  // 001EF050 add esp, 0x20
    c.esi = Pop(c);  // 001EF053 pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EF054 leave
    return Ret(c);  // 001EF055 ret
}

// CRT_aulldiv: unsigned 64-bit divide (_aulldiv): the first argument by the second, quotient in edx:eax (ret 0x10)
void CRT_aulldiv(X86Context& c) {
    uint32_t s = 0;
    bool cy = false;
    Push(c, c.ebx);  // 001F11B0 push ebx
    Push(c, c.esi);  // 001F11B1 push esi
    c.eax = R32(c.esp + 0x18u);  // 001F11B2 mov eax, [esp+0x18]
    if (c.eax == 0) {  // 001F11B6 or eax, eax / 001F11B8 jnz 0x001F11D2
        c.ecx = R32(c.esp + 0x14u);  // 001F11BA mov ecx, [esp+0x14]
        c.eax = R32(c.esp + 0x10u);  // 001F11BE mov eax, [esp+0x10]
        c.edx = 0u;  // 001F11C2 xor edx, edx
        Div(c, c.ecx, 0x001F11C4);  // 001F11C4 div ecx
        c.ebx = c.eax;  // 001F11C6 mov ebx, eax
        c.eax = R32(c.esp + 0xCu);  // 001F11C8 mov eax, [esp+0x0C]
        Div(c, c.ecx, 0x001F11CC);  // 001F11CC div ecx
        c.edx = c.ebx;  // 001F11CE mov edx, ebx
        goto loc_001F1213;  // 001F11D0 jmp 0x001F1213
    }
    c.ecx = c.eax;  // 001F11D2 mov ecx, eax
    c.ebx = R32(c.esp + 0x14u);  // 001F11D4 mov ebx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 001F11D8 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 001F11DC mov eax, [esp+0x0C]
    do {
        Shr64(c.ecx, c.ebx);  // 001F11E0 shr ecx, 0x01 / 001F11E2 rcr ebx, 0x01
        Shr64(c.edx, c.eax);  // 001F11E4 shr edx, 0x01 / 001F11E6 rcr eax, 0x01
    } while (c.ecx != 0);  // 001F11E8 or ecx, ecx / 001F11EA jnz 0x001F11E0
    Div(c, c.ebx, 0x001F11EC);  // 001F11EC div ebx
    c.esi = c.eax;  // 001F11EE mov esi, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x18u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F11F0 mul [esp+0x18]
    c.ecx = c.eax;  // 001F11F4 mov ecx, eax
    c.eax = R32(c.esp + 0x14u);  // 001F11F6 mov eax, [esp+0x14]
    { const uint64_t p = uint64_t(c.eax) * c.esi; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F11FA mul esi
    s = c.edx + c.ecx;  // 001F11FC add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F120E;  // 001F11FE jb 0x001F120E
    if (c.edx > R32(c.esp + 0x10u)) goto loc_001F120E;  // 001F1200 cmp edx, [esp+0x10] / 001F1204 jnbe 0x001F120E
    if (c.edx < R32(c.esp + 0x10u)) goto loc_001F120F;  // 001F1206 jb 0x001F120F
    if (c.eax <= R32(c.esp + 0xCu)) goto loc_001F120F;  // 001F1208 cmp eax, [esp+0x0C] / 001F120C jbe 0x001F120F
loc_001F120E:
    c.esi = c.esi - 1u;  // 001F120E dec esi
loc_001F120F:
    c.edx = 0u;  // 001F120F xor edx, edx
    c.eax = c.esi;  // 001F1211 mov eax, esi
loc_001F1213:
    c.esi = Pop(c);  // 001F1213 pop esi
    c.ebx = Pop(c);  // 001F1214 pop ebx
    return Ret(c, 0x10);  // 001F1215 ret 0x10
}

// CRT_allshl: 64-bit shift left (_allshl) of edx:eax by cl (0 from 64 on)
void CRT_allshl(X86Context& c) {
    if ((c.ecx & 0xFF) >= 0x40u) goto loc_001F123A;  // 001F1220 cmp cl, 0x40 / 001F1223 jnb 0x001F123A
    if ((c.ecx & 0xFF) >= 0x20u) goto loc_001F1230;  // 001F1225 cmp cl, 0x20 / 001F1228 jnb 0x001F1230
    if (c.ecx & 31u) c.edx = (c.edx << (c.ecx & 31u)) | (c.eax >> (32u - (c.ecx & 31u)));  // 001F122A shld edx, eax, cl
    c.eax = c.eax << (c.ecx & 31u);  // 001F122D shl eax, cl
    return Ret(c);  // 001F122F ret
loc_001F1230:
    c.edx = c.eax;  // 001F1230 mov edx, eax
    c.eax = 0u;  // 001F1232 xor eax, eax
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1Fu);  // 001F1234 and cl, 0x1F
    c.edx = c.edx << (c.ecx & 31u);  // 001F1237 shl edx, cl
    return Ret(c);  // 001F1239 ret
loc_001F123A:
    c.eax = 0u;  // 001F123A xor eax, eax
    c.edx = 0u;  // 001F123C xor edx, edx
    return Ret(c);  // 001F123E ret
}

// CRT_alldiv: signed 64-bit divide (_alldiv): the first argument by the second, quotient in edx:eax (ret 0x10)
void CRT_alldiv(X86Context& c) {
    uint32_t s = 0, cf = 0;
    bool cy = false;
    Push(c, c.edi);  // 001F1580 push edi
    Push(c, c.esi);  // 001F1581 push esi
    Push(c, c.ebx);  // 001F1582 push ebx
    c.edi = 0u;  // 001F1583 xor edi, edi
    c.eax = R32(c.esp + 0x14u);  // 001F1585 mov eax, [esp+0x14]
    if (int32_t(c.eax) < 0) {  // 001F1589 or eax, eax / 001F158B jnl 0x001F15A1
        c.edi = c.edi + 1u;  // 001F158D inc edi
        c.edx = R32(c.esp + 0x10u);  // 001F158E mov edx, [esp+0x10]
        c.eax = 0u - c.eax;  // 001F1592 neg eax
        cf = c.edx != 0u;
        c.edx = 0u - c.edx;  // 001F1594 neg edx
        c.eax = c.eax - cf;  // 001F1596 sbb eax, 0x00
        W32(c.esp + 0x14u, c.eax);  // 001F1599 mov [esp+0x14], eax
        W32(c.esp + 0x10u, c.edx);  // 001F159D mov [esp+0x10], edx
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001F15A1 mov eax, [esp+0x1C]
    if (int32_t(c.eax) < 0) {  // 001F15A5 or eax, eax / 001F15A7 jnl 0x001F15BD
        c.edi = c.edi + 1u;  // 001F15A9 inc edi
        c.edx = R32(c.esp + 0x18u);  // 001F15AA mov edx, [esp+0x18]
        c.eax = 0u - c.eax;  // 001F15AE neg eax
        cf = c.edx != 0u;
        c.edx = 0u - c.edx;  // 001F15B0 neg edx
        c.eax = c.eax - cf;  // 001F15B2 sbb eax, 0x00
        W32(c.esp + 0x1Cu, c.eax);  // 001F15B5 mov [esp+0x1C], eax
        W32(c.esp + 0x18u, c.edx);  // 001F15B9 mov [esp+0x18], edx
    }
    if (c.eax == 0) {  // 001F15BD or eax, eax / 001F15BF jnz 0x001F15D9
        c.ecx = R32(c.esp + 0x18u);  // 001F15C1 mov ecx, [esp+0x18]
        c.eax = R32(c.esp + 0x14u);  // 001F15C5 mov eax, [esp+0x14]
        c.edx = 0u;  // 001F15C9 xor edx, edx
        Div(c, c.ecx, 0x001F15CB);  // 001F15CB div ecx
        c.ebx = c.eax;  // 001F15CD mov ebx, eax
        c.eax = R32(c.esp + 0x10u);  // 001F15CF mov eax, [esp+0x10]
        Div(c, c.ecx, 0x001F15D3);  // 001F15D3 div ecx
        c.edx = c.ebx;  // 001F15D5 mov edx, ebx
        goto loc_001F161A;  // 001F15D7 jmp 0x001F161A
    }
    c.ebx = c.eax;  // 001F15D9 mov ebx, eax
    c.ecx = R32(c.esp + 0x18u);  // 001F15DB mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 001F15DF mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 001F15E3 mov eax, [esp+0x10]
    do {
        Shr64(c.ebx, c.ecx);  // 001F15E7 shr ebx, 0x01 / 001F15E9 rcr ecx, 0x01
        Shr64(c.edx, c.eax);  // 001F15EB shr edx, 0x01 / 001F15ED rcr eax, 0x01
    } while (c.ebx != 0);  // 001F15EF or ebx, ebx / 001F15F1 jnz 0x001F15E7
    Div(c, c.ecx, 0x001F15F3);  // 001F15F3 div ecx
    c.esi = c.eax;  // 001F15F5 mov esi, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x1Cu); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F15F7 mul [esp+0x1C]
    c.ecx = c.eax;  // 001F15FB mov ecx, eax
    c.eax = R32(c.esp + 0x18u);  // 001F15FD mov eax, [esp+0x18]
    { const uint64_t p = uint64_t(c.eax) * c.esi; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1601 mul esi
    s = c.edx + c.ecx;  // 001F1603 add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F1615;  // 001F1605 jb 0x001F1615
    if (c.edx > R32(c.esp + 0x14u)) goto loc_001F1615;  // 001F1607 cmp edx, [esp+0x14] / 001F160B jnbe 0x001F1615
    if (c.edx < R32(c.esp + 0x14u)) goto loc_001F1616;  // 001F160D jb 0x001F1616
    if (c.eax <= R32(c.esp + 0x10u)) goto loc_001F1616;  // 001F160F cmp eax, [esp+0x10] / 001F1613 jbe 0x001F1616
loc_001F1615:
    c.esi = c.esi - 1u;  // 001F1615 dec esi
loc_001F1616:
    c.edx = 0u;  // 001F1616 xor edx, edx
    c.eax = c.esi;  // 001F1618 mov eax, esi
loc_001F161A:
    c.edi = c.edi - 1u;  // 001F161A dec edi
    if (c.edi == 0) {  // 001F161B jnz 0x001F1624
        c.edx = 0u - c.edx;  // 001F161D neg edx
        cf = c.eax != 0u;
        c.eax = 0u - c.eax;  // 001F161F neg eax
        c.edx = c.edx - cf;  // 001F1621 sbb edx, 0x00
    }
    c.ebx = Pop(c);  // 001F1624 pop ebx
    c.esi = Pop(c);  // 001F1625 pop esi
    c.edi = Pop(c);  // 001F1626 pop edi
    return Ret(c, 0x10);  // 001F1627 ret 0x10
}

// CRT_aullrem: unsigned 64-bit remainder (_aullrem): the first argument modulo the second, in edx:eax (ret 0x10)
void CRT_aullrem(X86Context& c) {
    uint32_t s = 0, b = 0, cf = 0;
    bool cy = false;
    Push(c, c.ebx);  // 001F1730 push ebx
    c.eax = R32(c.esp + 0x14u);  // 001F1731 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 001F1735 or eax, eax / 001F1737 jnz 0x001F1751
        c.ecx = R32(c.esp + 0x10u);  // 001F1739 mov ecx, [esp+0x10]
        c.eax = R32(c.esp + 0xCu);  // 001F173D mov eax, [esp+0x0C]
        c.edx = 0u;  // 001F1741 xor edx, edx
        Div(c, c.ecx, 0x001F1743);  // 001F1743 div ecx
        c.eax = R32(c.esp + 0x8u);  // 001F1745 mov eax, [esp+0x08]
        Div(c, c.ecx, 0x001F1749);  // 001F1749 div ecx
        c.eax = c.edx;  // 001F174B mov eax, edx
        c.edx = 0u;  // 001F174D xor edx, edx
        goto loc_001F17A1;  // 001F174F jmp 0x001F17A1
    }
    c.ecx = c.eax;  // 001F1751 mov ecx, eax
    c.ebx = R32(c.esp + 0x10u);  // 001F1753 mov ebx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 001F1757 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 001F175B mov eax, [esp+0x08]
    do {
        Shr64(c.ecx, c.ebx);  // 001F175F shr ecx, 0x01 / 001F1761 rcr ebx, 0x01
        Shr64(c.edx, c.eax);  // 001F1763 shr edx, 0x01 / 001F1765 rcr eax, 0x01
    } while (c.ecx != 0);  // 001F1767 or ecx, ecx / 001F1769 jnz 0x001F175F
    Div(c, c.ebx, 0x001F176B);  // 001F176B div ebx
    c.ecx = c.eax;  // 001F176D mov ecx, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x14u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F176F mul [esp+0x14]
    std::swap(c.ecx, c.eax);  // 001F1773 xchg ecx, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x10u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1774 mul [esp+0x10]
    s = c.edx + c.ecx;  // 001F1778 add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F178A;  // 001F177A jb 0x001F178A
    if (c.edx > R32(c.esp + 0xCu)) goto loc_001F178A;  // 001F177C cmp edx, [esp+0x0C] / 001F1780 jnbe 0x001F178A
    if (c.edx < R32(c.esp + 0xCu)) goto loc_001F1792;  // 001F1782 jb 0x001F1792
    if (c.eax <= R32(c.esp + 0x8u)) goto loc_001F1792;  // 001F1784 cmp eax, [esp+0x08] / 001F1788 jbe 0x001F1792
loc_001F178A:
    b = R32(c.esp + 0x10u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F178A sub eax, [esp+0x10]
    c.edx = c.edx - R32(c.esp + 0x14u) - cf;  // 001F178E sbb edx, [esp+0x14]
loc_001F1792:
    b = R32(c.esp + 0x8u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F1792 sub eax, [esp+0x08]
    c.edx = c.edx - R32(c.esp + 0xCu) - cf;  // 001F1796 sbb edx, [esp+0x0C]
    c.edx = 0u - c.edx;  // 001F179A neg edx
    cf = c.eax != 0u;
    c.eax = 0u - c.eax;  // 001F179C neg eax
    c.edx = c.edx - cf;  // 001F179E sbb edx, 0x00
loc_001F17A1:
    c.ebx = Pop(c);  // 001F17A1 pop ebx
    return Ret(c, 0x10);  // 001F17A2 ret 0x10
}

// CRT_aullshr: unsigned 64-bit shift right (_aullshr) of edx:eax by cl (0 from 64 on)
void CRT_aullshr(X86Context& c) {
    if ((c.ecx & 0xFF) >= 0x40u) goto loc_001F248A;  // 001F2470 cmp cl, 0x40 / 001F2473 jnb 0x001F248A
    if ((c.ecx & 0xFF) >= 0x20u) goto loc_001F2480;  // 001F2475 cmp cl, 0x20 / 001F2478 jnb 0x001F2480
    if (c.ecx & 31u) c.eax = (c.eax >> (c.ecx & 31u)) | (c.edx << (32u - (c.ecx & 31u)));  // 001F247A shrd eax, edx, cl
    c.edx = c.edx >> (c.ecx & 31u);  // 001F247D shr edx, cl
    return Ret(c);  // 001F247F ret
loc_001F2480:
    c.eax = c.edx;  // 001F2480 mov eax, edx
    c.edx = 0u;  // 001F2482 xor edx, edx
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1Fu);  // 001F2484 and cl, 0x1F
    c.eax = c.eax >> (c.ecx & 31u);  // 001F2487 shr eax, cl
    return Ret(c);  // 001F2489 ret
loc_001F248A:
    c.eax = 0u;  // 001F248A xor eax, eax
    c.edx = 0u;  // 001F248C xor edx, edx
    return Ret(c);  // 001F248E ret
}

// CRT_allshr: signed 64-bit shift right (_allshr) of edx:eax by cl (the sign from 64 on)
void CRT_allshr(X86Context& c) {
    if ((c.ecx & 0xFF) >= 0x40u) goto loc_001F25AB;  // 001F2590 cmp cl, 0x40 / 001F2593 jnb 0x001F25AB
    if ((c.ecx & 0xFF) >= 0x20u) goto loc_001F25A0;  // 001F2595 cmp cl, 0x20 / 001F2598 jnb 0x001F25A0
    if (c.ecx & 31u) c.eax = (c.eax >> (c.ecx & 31u)) | (c.edx << (32u - (c.ecx & 31u)));  // 001F259A shrd eax, edx, cl
    c.edx = uint32_t(int32_t(c.edx) >> (c.ecx & 31u));  // 001F259D sar edx, cl
    return Ret(c);  // 001F259F ret
loc_001F25A0:
    c.eax = c.edx;  // 001F25A0 mov eax, edx
    c.edx = uint32_t(int32_t(c.edx) >> 31u);  // 001F25A2 sar edx, 0x1F
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1Fu);  // 001F25A5 and cl, 0x1F
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31u));  // 001F25A8 sar eax, cl
    return Ret(c);  // 001F25AA ret
loc_001F25AB:
    c.edx = uint32_t(int32_t(c.edx) >> 31u);  // 001F25AB sar edx, 0x1F
    c.eax = c.edx;  // 001F25AE mov eax, edx
    return Ret(c);  // 001F25B0 ret
}

// CRT_aulldvrm: unsigned 64-bit divide with remainder (_aulldvrm): quotient in edx:eax, remainder in ebx:ecx (ret 0x10)
void CRT_aulldvrm(X86Context& c) {
    uint32_t s = 0, b = 0, cf = 0;
    bool cy = false;
    Push(c, c.esi);  // 001F7F50 push esi
    c.eax = R32(c.esp + 0x14u);  // 001F7F51 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 001F7F55 or eax, eax / 001F7F57 jnz 0x001F7F81
        c.ecx = R32(c.esp + 0x10u);  // 001F7F59 mov ecx, [esp+0x10]
        c.eax = R32(c.esp + 0xCu);  // 001F7F5D mov eax, [esp+0x0C]
        c.edx = 0u;  // 001F7F61 xor edx, edx
        Div(c, c.ecx, 0x001F7F63);  // 001F7F63 div ecx
        c.ebx = c.eax;  // 001F7F65 mov ebx, eax
        c.eax = R32(c.esp + 0x8u);  // 001F7F67 mov eax, [esp+0x08]
        Div(c, c.ecx, 0x001F7F6B);  // 001F7F6B div ecx
        c.esi = c.eax;  // 001F7F6D mov esi, eax
        c.eax = c.ebx;  // 001F7F6F mov eax, ebx
        { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x10u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7F71 mul [esp+0x10]
        c.ecx = c.eax;  // 001F7F75 mov ecx, eax
        c.eax = c.esi;  // 001F7F77 mov eax, esi
        { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x10u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7F79 mul [esp+0x10]
        c.edx = c.edx + c.ecx;  // 001F7F7D add edx, ecx
        goto loc_001F7FC8;  // 001F7F7F jmp 0x001F7FC8
    }
    c.ecx = c.eax;  // 001F7F81 mov ecx, eax
    c.ebx = R32(c.esp + 0x10u);  // 001F7F83 mov ebx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 001F7F87 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 001F7F8B mov eax, [esp+0x08]
    do {
        Shr64(c.ecx, c.ebx);  // 001F7F8F shr ecx, 0x01 / 001F7F91 rcr ebx, 0x01
        Shr64(c.edx, c.eax);  // 001F7F93 shr edx, 0x01 / 001F7F95 rcr eax, 0x01
    } while (c.ecx != 0);  // 001F7F97 or ecx, ecx / 001F7F99 jnz 0x001F7F8F
    Div(c, c.ebx, 0x001F7F9B);  // 001F7F9B div ebx
    c.esi = c.eax;  // 001F7F9D mov esi, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x14u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7F9F mul [esp+0x14]
    c.ecx = c.eax;  // 001F7FA3 mov ecx, eax
    c.eax = R32(c.esp + 0x10u);  // 001F7FA5 mov eax, [esp+0x10]
    { const uint64_t p = uint64_t(c.eax) * c.esi; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7FA9 mul esi
    s = c.edx + c.ecx;  // 001F7FAB add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F7FBD;  // 001F7FAD jb 0x001F7FBD
    if (c.edx > R32(c.esp + 0xCu)) goto loc_001F7FBD;  // 001F7FAF cmp edx, [esp+0x0C] / 001F7FB3 jnbe 0x001F7FBD
    if (c.edx < R32(c.esp + 0xCu)) goto loc_001F7FC6;  // 001F7FB5 jb 0x001F7FC6
    if (c.eax <= R32(c.esp + 0x8u)) goto loc_001F7FC6;  // 001F7FB7 cmp eax, [esp+0x08] / 001F7FBB jbe 0x001F7FC6
loc_001F7FBD:
    c.esi = c.esi - 1u;  // 001F7FBD dec esi
    b = R32(c.esp + 0x10u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F7FBE sub eax, [esp+0x10]
    c.edx = c.edx - R32(c.esp + 0x14u) - cf;  // 001F7FC2 sbb edx, [esp+0x14]
loc_001F7FC6:
    c.ebx = 0u;  // 001F7FC6 xor ebx, ebx
loc_001F7FC8:
    b = R32(c.esp + 0x8u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F7FC8 sub eax, [esp+0x08]
    c.edx = c.edx - R32(c.esp + 0xCu) - cf;  // 001F7FCC sbb edx, [esp+0x0C]
    c.edx = 0u - c.edx;  // 001F7FD0 neg edx
    cf = c.eax != 0u;
    c.eax = 0u - c.eax;  // 001F7FD2 neg eax
    c.edx = c.edx - cf;  // 001F7FD4 sbb edx, 0x00
    c.ecx = c.edx;  // 001F7FD7 mov ecx, edx
    c.edx = c.ebx;  // 001F7FD9 mov edx, ebx
    c.ebx = c.ecx;  // 001F7FDB mov ebx, ecx
    c.ecx = c.eax;  // 001F7FDD mov ecx, eax
    c.eax = c.esi;  // 001F7FDF mov eax, esi
    c.esi = Pop(c);  // 001F7FE1 pop esi
    return Ret(c, 0x10);  // 001F7FE2 ret 0x10
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(001EDFB0) { Time_MsToRelative(ctx); }
DECOMP_FUNC(001EE680) { CRT_LowestSetBit(ctx); }
DECOMP_FUNC(001EEAF0) { CRT_strncmp(ctx); }
DECOMP_FUNC(001EF010) { CRT_strcspn(ctx); }
DECOMP_FUNC(001F11B0) { CRT_aulldiv(ctx); }
DECOMP_FUNC(001F1220) { CRT_allshl(ctx); }
DECOMP_FUNC(001F1580) { CRT_alldiv(ctx); }
DECOMP_FUNC(001F1730) { CRT_aullrem(ctx); }
DECOMP_FUNC(001F2470) { CRT_aullshr(ctx); }
DECOMP_FUNC(001F2590) { CRT_allshr(ctx); }
DECOMP_FUNC(001F7F50) { CRT_aulldvrm(ctx); }
