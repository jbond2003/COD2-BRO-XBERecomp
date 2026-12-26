// sound/snd_bank_get_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SndBank_Get_000C5D50 (000C5D50)
void SndBank_Get_000C5D50(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5D50 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5D54 xor edx, edx
    Push(c, c.esi);  // 000C5D56 push esi
    c.eax = c.ecx;  // 000C5D57 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5D59 shr eax, 0x10
    c.esi = 0xCu;  // 000C5D5C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5D61, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5D61, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5D61 div esi
    c.eax = 0u;  // 000C5D63 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5D65 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5D68 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5D70 setnz al
    c.esi = Pop(c);  // 000C5D73 pop esi
    c.eax = c.eax - 1u;  // 000C5D74 dec eax
    c.eax = c.eax & c.edx;  // 000C5D75 and eax, edx
    if (c.eax == 0) goto loc_000C5D84;  // 000C5D77 jz 0x000C5D84
    c.eax = R32(c.eax + 0x18u);  // 000C5D79 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C5D84;  // 000C5D7E jz 0x000C5D84
    c.eax = c.eax + 0x20u;  // 000C5D80 add eax, 0x20
    return Ret(c);  // 000C5D83 ret
loc_000C5D84:
    c.eax = 0u;  // 000C5D84 xor eax, eax
    return Ret(c);  // 000C5D86 ret
}

// SndBank_Get_000C5D90 (000C5D90)
void SndBank_Get_000C5D90(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5D90 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5D94 xor edx, edx
    Push(c, c.esi);  // 000C5D96 push esi
    c.eax = c.ecx;  // 000C5D97 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5D99 shr eax, 0x10
    c.esi = 0xCu;  // 000C5D9C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5DA1, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5DA1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5DA1 div esi
    c.eax = 0u;  // 000C5DA3 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5DA5 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5DA8 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5DB0 setnz al
    c.esi = Pop(c);  // 000C5DB3 pop esi
    c.eax = c.eax - 1u;  // 000C5DB4 dec eax
    c.eax = c.eax & c.edx;  // 000C5DB5 and eax, edx
    if (c.eax == 0) goto loc_000C5DC4;  // 000C5DB7 jz 0x000C5DC4
    c.ecx = R32(c.eax + 0x18u);  // 000C5DB9 mov ecx, [eax+0x18]
    if (c.ecx == 0) goto loc_000C5DC4;  // 000C5DBE jz 0x000C5DC4
    c.eax = R32(c.eax + 0xCu);  // 000C5DC0 mov eax, [eax+0x0C]
    return Ret(c);  // 000C5DC3 ret
loc_000C5DC4:
    c.eax = 0u;  // 000C5DC4 xor eax, eax
    return Ret(c);  // 000C5DC6 ret
}

// SndBank_Get_000C5DD0 (000C5DD0)
void SndBank_Get_000C5DD0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5DD0 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5DD4 xor edx, edx
    Push(c, c.esi);  // 000C5DD6 push esi
    c.eax = c.ecx;  // 000C5DD7 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5DD9 shr eax, 0x10
    c.esi = 0xCu;  // 000C5DDC mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5DE1, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5DE1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5DE1 div esi
    c.eax = 0u;  // 000C5DE3 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5DE5 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5DE8 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5DF0 setnz al
    c.esi = Pop(c);  // 000C5DF3 pop esi
    c.eax = c.eax - 1u;  // 000C5DF4 dec eax
    c.eax = c.eax & c.edx;  // 000C5DF5 and eax, edx
    if (c.eax == 0) goto loc_000C5E04;  // 000C5DF7 jz 0x000C5E04
    c.ecx = R32(c.eax + 0x18u);  // 000C5DF9 mov ecx, [eax+0x18]
    if (c.ecx == 0) goto loc_000C5E04;  // 000C5DFE jz 0x000C5E04
    c.eax = R32(c.eax + 0x10u);  // 000C5E00 mov eax, [eax+0x10]
    return Ret(c);  // 000C5E03 ret
loc_000C5E04:
    c.eax = 0u;  // 000C5E04 xor eax, eax
    return Ret(c);  // 000C5E06 ret
}

// SndBank_Get_000C5E10 (000C5E10)
void SndBank_Get_000C5E10(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5E10 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5E14 xor edx, edx
    Push(c, c.esi);  // 000C5E16 push esi
    c.eax = c.ecx;  // 000C5E17 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5E19 shr eax, 0x10
    c.esi = 0xCu;  // 000C5E1C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5E21, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5E21, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5E21 div esi
    c.eax = 0u;  // 000C5E23 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5E25 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5E28 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5E30 setnz al
    c.eax = c.eax - 1u;  // 000C5E33 dec eax
    c.eax = c.eax & c.edx;  // 000C5E34 and eax, edx
    if (c.eax == 0) goto loc_000C5E55;  // 000C5E36 jz 0x000C5E55
    if (R32(c.eax + 0x4u) != 0x3u) goto loc_000C5E55;  // 000C5E3C jnz 0x000C5E55
    c.edx = R32(c.eax + 0x18u);  // 000C5E3E mov edx, [eax+0x18]
    c.ecx = R32(c.esp + 0xCu);  // 000C5E41 mov ecx, [esp+0x0C]
    if (c.ecx >= R32(c.edx + 0x40u)) goto loc_000C5E55;  // 000C5E48 jnb 0x000C5E55
    c.eax = R32(c.eax);  // 000C5E4A mov eax, [eax]
    c.eax = c.eax & 0xFFFF0000u;  // 000C5E4C and eax, 0xFFFF0000
    c.eax = c.eax | c.ecx;  // 000C5E51 or eax, ecx
    c.esi = Pop(c);  // 000C5E53 pop esi
    return Ret(c);  // 000C5E54 ret
loc_000C5E55:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5E55 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000C5E58 pop esi
    return Ret(c);  // 000C5E59 ret
}

// SndBank_Get_000C5E60 (000C5E60)
void SndBank_Get_000C5E60(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000C5E60 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5E64 xor edx, edx
    Push(c, c.esi);  // 000C5E66 push esi
    c.eax = c.ecx;  // 000C5E67 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5E69 shr eax, 0x10
    c.esi = 0xCu;  // 000C5E6C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5E71, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5E71, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5E71 div esi
    c.eax = 0u;  // 000C5E73 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5E75 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5E78 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5E80 setnz al
    c.eax = c.eax - 1u;  // 000C5E83 dec eax
    c.eax = c.eax & c.edx;  // 000C5E84 and eax, edx
    if (c.eax == 0) goto loc_000C5EA5;  // 000C5E86 jz 0x000C5EA5
    if (R32(c.eax + 0x4u) != 0x3u) goto loc_000C5EA5;  // 000C5E8C jnz 0x000C5EA5
    c.edx = R32(c.eax + 0x18u);  // 000C5E8E mov edx, [eax+0x18]
    c.ecx = R32(c.esp + 0xCu);  // 000C5E91 mov ecx, [esp+0x0C]
    if (c.ecx >= R32(c.edx + 0x40u)) goto loc_000C5EA5;  // 000C5E98 jnb 0x000C5EA5
    c.eax = R32(c.eax);  // 000C5E9A mov eax, [eax]
    c.eax = c.eax & 0xFFFF0000u;  // 000C5E9C and eax, 0xFFFF0000
    c.eax = c.eax | c.ecx;  // 000C5EA1 or eax, ecx
    goto loc_000C5EA8;  // 000C5EA3 jmp 0x000C5EA8
loc_000C5EA5:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5EA5 or eax, 0xFFFFFFFF
loc_000C5EA8:
    Push(c, c.eax);  // 000C5EA8 push eax
    CallAt(c, 0x000C58B0, 0x000C5EAE);  // 000C5EA9 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C5EAE add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 000C5EB3 pop esi
    if (ua != 0) {  // 000C5EB4 jz 0x000C5EB9
        c.eax = R32(c.eax);  // 000C5EB6 mov eax, [eax]
        return Ret(c);  // 000C5EB8 ret
    }
    c.eax = 0u;  // 000C5EB9 xor eax, eax
    return Ret(c);  // 000C5EBB ret
}

// SndBank_Get_000C5EC0 (000C5EC0)
void SndBank_Get_000C5EC0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5EC0 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5EC4 xor edx, edx
    Push(c, c.esi);  // 000C5EC6 push esi
    c.eax = c.ecx;  // 000C5EC7 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5EC9 shr eax, 0x10
    c.esi = 0xCu;  // 000C5ECC mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5ED1, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5ED1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5ED1 div esi
    c.eax = 0u;  // 000C5ED3 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5ED5 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5ED8 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5EE0 setnz al
    c.esi = Pop(c);  // 000C5EE3 pop esi
    c.eax = c.eax - 1u;  // 000C5EE4 dec eax
    c.eax = c.eax & c.edx;  // 000C5EE5 and eax, edx
    if (c.eax == 0) goto loc_000C5EF4;  // 000C5EE7 jz 0x000C5EF4
    c.eax = R32(c.eax + 0x18u);  // 000C5EE9 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C5EF4;  // 000C5EEE jz 0x000C5EF4
    c.eax = R32(c.eax + 0x40u);  // 000C5EF0 mov eax, [eax+0x40]
    return Ret(c);  // 000C5EF3 ret
loc_000C5EF4:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5EF4 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C5EF7 ret
}

// SndBank_Get_000C5F00 (000C5F00)
void SndBank_Get_000C5F00(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5F00 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5F04 xor edx, edx
    Push(c, c.esi);  // 000C5F06 push esi
    c.eax = c.ecx;  // 000C5F07 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5F09 shr eax, 0x10
    c.esi = 0xCu;  // 000C5F0C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5F11, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5F11, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5F11 div esi
    c.eax = 0u;  // 000C5F13 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5F15 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5F18 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5F20 setnz al
    c.esi = Pop(c);  // 000C5F23 pop esi
    c.eax = c.eax - 1u;  // 000C5F24 dec eax
    c.eax = c.eax & c.edx;  // 000C5F25 and eax, edx
    if (c.eax == 0) goto loc_000C5F34;  // 000C5F27 jz 0x000C5F34
    c.eax = R32(c.eax + 0x18u);  // 000C5F29 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C5F34;  // 000C5F2E jz 0x000C5F34
    c.eax = R32(c.eax + 0x14u);  // 000C5F30 mov eax, [eax+0x14]
    return Ret(c);  // 000C5F33 ret
loc_000C5F34:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5F34 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C5F37 ret
}

// SndBank_Get_000C5F40 (000C5F40)
void SndBank_Get_000C5F40(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5F40 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5F44 xor edx, edx
    Push(c, c.esi);  // 000C5F46 push esi
    c.eax = c.ecx;  // 000C5F47 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5F49 shr eax, 0x10
    c.esi = 0xCu;  // 000C5F4C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5F51, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5F51, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5F51 div esi
    c.eax = 0u;  // 000C5F53 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5F55 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5F58 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5F60 setnz al
    c.esi = Pop(c);  // 000C5F63 pop esi
    c.eax = c.eax - 1u;  // 000C5F64 dec eax
    c.eax = c.eax & c.edx;  // 000C5F65 and eax, edx
    if (c.eax == 0) goto loc_000C5F74;  // 000C5F67 jz 0x000C5F74
    c.eax = R32(c.eax + 0x18u);  // 000C5F69 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C5F74;  // 000C5F6E jz 0x000C5F74
    c.eax = R32(c.eax + 0x58u);  // 000C5F70 mov eax, [eax+0x58]
    return Ret(c);  // 000C5F73 ret
loc_000C5F74:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5F74 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C5F77 ret
}

// SndBank_Get_000C5F80 (000C5F80)
void SndBank_Get_000C5F80(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5F80 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5F84 xor edx, edx
    Push(c, c.esi);  // 000C5F86 push esi
    c.eax = c.ecx;  // 000C5F87 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5F89 shr eax, 0x10
    c.esi = 0xCu;  // 000C5F8C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5F91, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5F91, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5F91 div esi
    c.eax = 0u;  // 000C5F93 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5F95 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5F98 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5FA0 setnz al
    c.esi = Pop(c);  // 000C5FA3 pop esi
    c.eax = c.eax - 1u;  // 000C5FA4 dec eax
    c.eax = c.eax & c.edx;  // 000C5FA5 and eax, edx
    if (c.eax == 0) goto loc_000C5FB4;  // 000C5FA7 jz 0x000C5FB4
    c.eax = R32(c.eax + 0x18u);  // 000C5FA9 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C5FB4;  // 000C5FAE jz 0x000C5FB4
    c.eax = R32(c.eax + 0x60u);  // 000C5FB0 mov eax, [eax+0x60]
    return Ret(c);  // 000C5FB3 ret
loc_000C5FB4:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5FB4 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C5FB7 ret
}

// SndBank_Get_000C5FC0 (000C5FC0)
void SndBank_Get_000C5FC0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5FC0 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5FC4 xor edx, edx
    Push(c, c.esi);  // 000C5FC6 push esi
    c.eax = c.ecx;  // 000C5FC7 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5FC9 shr eax, 0x10
    c.esi = 0xCu;  // 000C5FCC mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5FD1, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5FD1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5FD1 div esi
    c.eax = 0u;  // 000C5FD3 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5FD5 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5FD8 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5FE0 setnz al
    c.esi = Pop(c);  // 000C5FE3 pop esi
    c.eax = c.eax - 1u;  // 000C5FE4 dec eax
    c.eax = c.eax & c.edx;  // 000C5FE5 and eax, edx
    if (c.eax == 0) goto loc_000C5FF4;  // 000C5FE7 jz 0x000C5FF4
    c.eax = R32(c.eax + 0x18u);  // 000C5FE9 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C5FF4;  // 000C5FEE jz 0x000C5FF4
    c.eax = R32(c.eax + 0x50u);  // 000C5FF0 mov eax, [eax+0x50]
    return Ret(c);  // 000C5FF3 ret
loc_000C5FF4:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C5FF4 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C5FF7 ret
}

// SndBank_Get_000C6000 (000C6000)
void SndBank_Get_000C6000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C6000 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C6004 xor edx, edx
    Push(c, c.esi);  // 000C6006 push esi
    c.eax = c.ecx;  // 000C6007 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C6009 shr eax, 0x10
    c.esi = 0xCu;  // 000C600C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC6011, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC6011, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C6011 div esi
    c.eax = 0u;  // 000C6013 xor eax, eax
    c.edx = c.edx << 5u;  // 000C6015 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C6018 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C6020 setnz al
    c.esi = Pop(c);  // 000C6023 pop esi
    c.eax = c.eax - 1u;  // 000C6024 dec eax
    c.eax = c.eax & c.edx;  // 000C6025 and eax, edx
    if (c.eax == 0) goto loc_000C6034;  // 000C6027 jz 0x000C6034
    c.eax = R32(c.eax + 0x18u);  // 000C6029 mov eax, [eax+0x18]
    if (c.eax == 0) goto loc_000C6034;  // 000C602E jz 0x000C6034
    c.eax = R32(c.eax + 0x1Cu);  // 000C6030 mov eax, [eax+0x1C]
    return Ret(c);  // 000C6033 ret
loc_000C6034:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C6034 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C6037 ret
}

// SndBank_Get_000C6040 (000C6040)
void SndBank_Get_000C6040(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C6040 mov eax, [esp+0x04]
    if (c.eax >= 0xCu) goto loc_000C605D;  // 000C6047 jnb 0x000C605D
    c.eax = c.eax << 5u;  // 000C6049 shl eax, 0x05
    c.ecx = R32(c.eax + 0x8BD774u);  // 000C604C mov ecx, [eax+0x8BD774]
    if (c.ecx == 0) goto loc_000C605D;  // 000C6054 jz 0x000C605D
    c.eax = R32(c.eax + 0x8BD770u);  // 000C6056 mov eax, [eax+0x8BD770]
    return Ret(c);  // 000C605C ret
loc_000C605D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C605D or eax, 0xFFFFFFFF
    return Ret(c);  // 000C6060 ret
}

// SndBank_Get_000C6070 (000C6070)
void SndBank_Get_000C6070(X86Context& c) {
    c.eax = 0xCu;  // 000C6070 mov eax, 0x0C
    return Ret(c);  // 000C6075 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C5D50) { decomp::exact::SndBank_Get_000C5D50(ctx); }
DECOMP_FUNC(000C5D90) { decomp::exact::SndBank_Get_000C5D90(ctx); }
DECOMP_FUNC(000C5DD0) { decomp::exact::SndBank_Get_000C5DD0(ctx); }
DECOMP_FUNC(000C5E10) { decomp::exact::SndBank_Get_000C5E10(ctx); }
DECOMP_FUNC(000C5E60) { decomp::exact::SndBank_Get_000C5E60(ctx); }
DECOMP_FUNC(000C5EC0) { decomp::exact::SndBank_Get_000C5EC0(ctx); }
DECOMP_FUNC(000C5F00) { decomp::exact::SndBank_Get_000C5F00(ctx); }
DECOMP_FUNC(000C5F40) { decomp::exact::SndBank_Get_000C5F40(ctx); }
DECOMP_FUNC(000C5F80) { decomp::exact::SndBank_Get_000C5F80(ctx); }
DECOMP_FUNC(000C5FC0) { decomp::exact::SndBank_Get_000C5FC0(ctx); }
DECOMP_FUNC(000C6000) { decomp::exact::SndBank_Get_000C6000(ctx); }
DECOMP_FUNC(000C6040) { decomp::exact::SndBank_Get_000C6040(ctx); }
DECOMP_FUNC(000C6070) { decomp::exact::SndBank_Get_000C6070(ctx); }
