// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Stream_PointInAnyBox (00024DF0)
// Stream_PointInAnyBox: whether p is inside any of the boxes (count +4, 32-byte boxes from the address at +8); the
// result in al over the last test's eax (or the caller's eax when there are none). ecx and edx as the game leaves them
void Stream_PointInAnyBox(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00024DF0 push ebx
    c.ebx = R32(c.edi + 0x4u);  // 00024DF1 mov ebx, [edi+0x04]
    Push(c, c.ebp);  // 00024DF4 push ebp
    Push(c, c.esi);  // 00024DF5 push esi
    c.esi = 0u;  // 00024DF6 xor esi, esi
    if (int32_t(c.ebx) == 0) goto loc_00024E22;  // 00024DFA jbe 0x00024E22
    c.ebp = c.ebx;  // 00024DFC mov ebp, ebx
    // 00024DFE mov edi, edi (filler)
loc_00024E00:
    ua = c.esi; ub = c.ebp;
    c.ecx = c.esi;  // 00024E02 mov ecx, esi
    if (ua >= ub) {  // 00024E04 jb 0x00024E08
        c.ecx = 0u;  // 00024E06 xor ecx, ecx
    }
    c.edx = R32(c.edi + 0x8u);  // 00024E08 mov edx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00024E0B mov eax, [esp+0x10]
    c.ecx = c.ecx << 5u;  // 00024E0F shl ecx, 0x05
    c.ecx = c.ecx + c.edx;  // 00024E12 add ecx, edx
    CallAt(c, 0x00024CB0, 0x00024E19);  // 00024E14 call 0x00024CB0
    if ((c.eax & 0xFF) != 0) goto loc_00024E2A;  // 00024E1B jnz 0x00024E2A
    c.esi = c.esi + 1u;  // 00024E1D inc esi
    if (c.esi < c.ebx) goto loc_00024E00;  // 00024E20 jb 0x00024E00
loc_00024E22:
    c.esi = Pop(c);  // 00024E22 pop esi
    c.ebp = Pop(c);  // 00024E23 pop ebp
    SetLow8(c.eax, 0u);  // 00024E24 xor al, al
    c.ebx = Pop(c);  // 00024E26 pop ebx
    return Ret(c, 0x4);  // 00024E27 ret 0x04
loc_00024E2A:
    c.esi = Pop(c);  // 00024E2A pop esi
    c.ebp = Pop(c);  // 00024E2B pop ebp
    SetLow8(c.eax, 0x1u);  // 00024E2C mov al, 0x01
    c.ebx = Pop(c);  // 00024E2E pop ebx
    return Ret(c, 0x4);  // 00024E2F ret 0x04
}

// Stream_SetLoadProgress (00024E40)
// Stream_SetLoadProgress: the record's position (+0) set to value, the load progress in KB (record +4 plus value,
// over 1024) at 0x95f61c and its fraction of the span (+0xc minus +8) at 0x95f618, 0 for an empty span (x87 at the
// game's precision; a negative count gets 2^32 added). eax the bytes (ah the compare's flags), edx the KB, xmm0 the
// span and xmm1 0, as the game leaves them
void Stream_SetLoadProgress(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00024E40 sub esp, 0x08
    c.eax = R32(c.ecx + 0x4u);  // 00024E43 mov eax, [ecx+0x04]
    c.xmm[1] = X86Xmm{};  // 00024E46 xorps xmm1, xmm1
    c.eax = c.eax + c.edx;  // 00024E49 add eax, edx
    W32(c.ecx, c.edx);  // 00024E4B mov [ecx], edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00024E4D cdq
    c.edx = c.edx & 0x3FFu;  // 00024E4E and edx, 0x3FF
    c.edx = c.edx + c.eax;  // 00024E54 add edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 10u);  // 00024E56 sar edx, 0x0A
    c.xmm[0] = c.xmm[1];  // 00024E59 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 00024E5C subss xmm0, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0xCu));  // 00024E61 addss xmm0, [ecx+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00024E69 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x95F61Cu, c.edx);  // 00024E6D mov [0x0095F61C], edx
    W32(c.esp, c.xmm[0].u[0]);  // 00024E73 movss [esp], xmm0
    if (EvenParity(ua & ub)) {  // 00024E78 jnp 0x00024E99
        ua = c.edx;
        W32(c.esp + 0x4u, c.edx);  // 00024E7C mov [esp+0x04], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00024E80 fild [esp+0x04]
        if (int32_t(ua) < 0) {  // 00024E84 jnl 0x00024E8C
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00024E86 fadd [0x0083EB2C]
        }
        { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00024E8C fdiv [esp]
        FstpF(c, 0x95F618u);  // 00024E8F fstp [0x0095F618]
        c.esp = c.esp + 0x8u;  // 00024E95 add esp, 0x08
        return Ret(c);  // 00024E98 ret
    }
    W32(0x95F618u, c.xmm[1].u[0]);  // 00024E99 movss [0x0095F618], xmm1
    c.esp = c.esp + 0x8u;  // 00024EA1 add esp, 0x08
    return Ret(c);  // 00024EA4 ret
}

// ZoneMap_Lookup (00024ED0)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00024ED0 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00024ED3 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00024ED4 mov [esp+0x04], ecx
    c.esi = c.edi + 0x8u;  // 00024ED8 lea esi, [edi+0x08]
    if (ua != 0) goto loc_00024EEA;  // 00024EDB jnz 0x00024EEA
    if (c.eax == 0) goto loc_00024EEA;  // 00024EDF jz 0x00024EEA
    CallAt(c, 0x0001D830, 0x00024EE6);  // 00024EE1 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00024EE6 mov [esp+0x04], eax
loc_00024EEA:
    c.eax = c.esp + 0x4u;  // 00024EEA lea eax, [esp+0x04]
    Push(c, c.eax);  // 00024EEE push eax
    Push(c, c.esi);  // 00024EEF push esi
    CallAt(c, 0x000231F0, 0x00024EF5);  // 00024EF0 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 00024EF7 pop esi
    if (ua != 0) {  // 00024EF8 jz 0x00024F01
        c.eax = R32(c.eax);  // 00024EFA mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00024F05;  // 00024EFF jnz 0x00024F05
    }
    c.eax = 0u;  // 00024F01 xor eax, eax
    c.ecx = Pop(c);  // 00024F03 pop ecx
    return Ret(c);  // 00024F04 ret
loc_00024F05:
    if (c.eax >= R32(c.edi + 0x10u)) {  // 00024F08 jb 0x00024F0C
        c.eax = 0u;  // 00024F0A xor eax, eax
    }
    c.ecx = R32(c.edi + 0x14u);  // 00024F0C mov ecx, [edi+0x14]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00024F0F lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 00024F13 pop ecx
    return Ret(c);  // 00024F14 ret
}

// ZoneMap_Lookup_00024F20 (00024F20)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00024F20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00024F20 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00024F23 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00024F24 mov [esp+0x04], ecx
    c.esi = c.edi + 0x18u;  // 00024F28 lea esi, [edi+0x18]
    if (ua != 0) goto loc_00024F3A;  // 00024F2B jnz 0x00024F3A
    if (c.eax == 0) goto loc_00024F3A;  // 00024F2F jz 0x00024F3A
    CallAt(c, 0x0001D830, 0x00024F36);  // 00024F31 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00024F36 mov [esp+0x04], eax
loc_00024F3A:
    c.eax = c.esp + 0x4u;  // 00024F3A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00024F3E push eax
    Push(c, c.esi);  // 00024F3F push esi
    CallAt(c, 0x000231F0, 0x00024F45);  // 00024F40 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 00024F47 pop esi
    if (ua != 0) {  // 00024F48 jz 0x00024F51
        c.eax = R32(c.eax);  // 00024F4A mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00024F55;  // 00024F4F jnz 0x00024F55
    }
    c.eax = 0u;  // 00024F51 xor eax, eax
    c.ecx = Pop(c);  // 00024F53 pop ecx
    return Ret(c);  // 00024F54 ret
loc_00024F55:
    if (c.eax >= R32(c.edi + 0x20u)) {  // 00024F58 jb 0x00024F5C
        c.eax = 0u;  // 00024F5A xor eax, eax
    }
    c.ecx = R32(c.edi + 0x24u);  // 00024F5C mov ecx, [edi+0x24]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00024F5F lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 00024F63 pop ecx
    return Ret(c);  // 00024F64 ret
}

// ZoneMap_Lookup_00024F70 (00024F70)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00024F70(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00024F70 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00024F73 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00024F74 mov [esp+0x04], ecx
    c.esi = c.edi + 0x28u;  // 00024F78 lea esi, [edi+0x28]
    if (ua != 0) goto loc_00024F8A;  // 00024F7B jnz 0x00024F8A
    if (c.eax == 0) goto loc_00024F8A;  // 00024F7F jz 0x00024F8A
    CallAt(c, 0x0001D830, 0x00024F86);  // 00024F81 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00024F86 mov [esp+0x04], eax
loc_00024F8A:
    c.eax = c.esp + 0x4u;  // 00024F8A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00024F8E push eax
    Push(c, c.esi);  // 00024F8F push esi
    CallAt(c, 0x000231F0, 0x00024F95);  // 00024F90 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 00024F97 pop esi
    if (ua != 0) {  // 00024F98 jz 0x00024FA1
        c.eax = R32(c.eax);  // 00024F9A mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00024FA5;  // 00024F9F jnz 0x00024FA5
    }
    c.eax = 0u;  // 00024FA1 xor eax, eax
    c.ecx = Pop(c);  // 00024FA3 pop ecx
    return Ret(c);  // 00024FA4 ret
loc_00024FA5:
    if (c.eax >= R32(c.edi + 0x30u)) {  // 00024FA8 jb 0x00024FAC
        c.eax = 0u;  // 00024FAA xor eax, eax
    }
    c.ecx = R32(c.edi + 0x34u);  // 00024FAC mov ecx, [edi+0x34]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00024FAF lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 00024FB3 pop ecx
    return Ret(c);  // 00024FB4 ret
}

// ZoneMap_Lookup_00024FC0 (00024FC0)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00024FC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00024FC0 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00024FC3 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00024FC4 mov [esp+0x04], ecx
    c.esi = c.edi + 0x38u;  // 00024FC8 lea esi, [edi+0x38]
    if (ua != 0) goto loc_00024FDA;  // 00024FCB jnz 0x00024FDA
    if (c.eax == 0) goto loc_00024FDA;  // 00024FCF jz 0x00024FDA
    CallAt(c, 0x0001D830, 0x00024FD6);  // 00024FD1 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00024FD6 mov [esp+0x04], eax
loc_00024FDA:
    c.eax = c.esp + 0x4u;  // 00024FDA lea eax, [esp+0x04]
    Push(c, c.eax);  // 00024FDE push eax
    Push(c, c.esi);  // 00024FDF push esi
    CallAt(c, 0x000231F0, 0x00024FE5);  // 00024FE0 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 00024FE7 pop esi
    if (ua != 0) {  // 00024FE8 jz 0x00024FF1
        c.eax = R32(c.eax);  // 00024FEA mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00024FF5;  // 00024FEF jnz 0x00024FF5
    }
    c.eax = 0u;  // 00024FF1 xor eax, eax
    c.ecx = Pop(c);  // 00024FF3 pop ecx
    return Ret(c);  // 00024FF4 ret
loc_00024FF5:
    if (c.eax >= R32(c.edi + 0x40u)) {  // 00024FF8 jb 0x00024FFC
        c.eax = 0u;  // 00024FFA xor eax, eax
    }
    c.ecx = R32(c.edi + 0x44u);  // 00024FFC mov ecx, [edi+0x44]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00024FFF lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 00025003 pop ecx
    return Ret(c);  // 00025004 ret
}

// ZoneMap_Lookup_00025010 (00025010)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00025010(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00025010 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00025013 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00025014 mov [esp+0x04], ecx
    c.esi = c.edi + 0x88u;  // 00025018 lea esi, [edi+0x88]
    if (ua != 0) goto loc_0002502D;  // 0002501E jnz 0x0002502D
    if (c.eax == 0) goto loc_0002502D;  // 00025022 jz 0x0002502D
    CallAt(c, 0x0001D830, 0x00025029);  // 00025024 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00025029 mov [esp+0x04], eax
loc_0002502D:
    c.eax = c.esp + 0x4u;  // 0002502D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00025031 push eax
    Push(c, c.esi);  // 00025032 push esi
    CallAt(c, 0x000231F0, 0x00025038);  // 00025033 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 0002503A pop esi
    if (ua != 0) {  // 0002503B jz 0x00025044
        c.eax = R32(c.eax);  // 0002503D mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00025048;  // 00025042 jnz 0x00025048
    }
    c.eax = 0u;  // 00025044 xor eax, eax
    c.ecx = Pop(c);  // 00025046 pop ecx
    return Ret(c);  // 00025047 ret
loc_00025048:
    if (c.eax >= R32(c.edi + 0x90u)) {  // 0002504E jb 0x00025052
        c.eax = 0u;  // 00025050 xor eax, eax
    }
    c.ecx = R32(c.edi + 0x94u);  // 00025052 mov ecx, [edi+0x94]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00025058 lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 0002505C pop ecx
    return Ret(c);  // 0002505D ret
}

// ZoneMap_Lookup_00025060 (00025060)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00025060(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00025060 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00025063 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00025064 mov [esp+0x04], ecx
    c.esi = c.edi + 0x98u;  // 00025068 lea esi, [edi+0x98]
    if (ua != 0) goto loc_0002507D;  // 0002506E jnz 0x0002507D
    if (c.eax == 0) goto loc_0002507D;  // 00025072 jz 0x0002507D
    CallAt(c, 0x0001D830, 0x00025079);  // 00025074 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00025079 mov [esp+0x04], eax
loc_0002507D:
    c.eax = c.esp + 0x4u;  // 0002507D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00025081 push eax
    Push(c, c.esi);  // 00025082 push esi
    CallAt(c, 0x000231F0, 0x00025088);  // 00025083 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 0002508A pop esi
    if (ua != 0) {  // 0002508B jz 0x00025094
        c.eax = R32(c.eax);  // 0002508D mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00025098;  // 00025092 jnz 0x00025098
    }
    c.eax = 0u;  // 00025094 xor eax, eax
    c.ecx = Pop(c);  // 00025096 pop ecx
    return Ret(c);  // 00025097 ret
loc_00025098:
    if (c.eax >= R32(c.edi + 0xA0u)) {  // 0002509E jb 0x000250A2
        c.eax = 0u;  // 000250A0 xor eax, eax
    }
    c.ecx = R32(c.edi + 0xA4u);  // 000250A2 mov ecx, [edi+0xA4]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 000250A8 lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 000250AC pop ecx
    return Ret(c);  // 000250AD ret
}

// ZoneMap_Lookup_00025100 (00025100)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00025100(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00025100 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00025103 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00025104 mov [esp+0x04], ecx
    c.esi = c.edi + 0xB8u;  // 00025108 lea esi, [edi+0xB8]
    if (ua != 0) goto loc_0002511D;  // 0002510E jnz 0x0002511D
    if (c.eax == 0) goto loc_0002511D;  // 00025112 jz 0x0002511D
    CallAt(c, 0x0001D830, 0x00025119);  // 00025114 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00025119 mov [esp+0x04], eax
loc_0002511D:
    c.eax = c.esp + 0x4u;  // 0002511D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00025121 push eax
    Push(c, c.esi);  // 00025122 push esi
    CallAt(c, 0x000231F0, 0x00025128);  // 00025123 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 0002512A pop esi
    if (ua != 0) {  // 0002512B jz 0x00025134
        c.eax = R32(c.eax);  // 0002512D mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00025138;  // 00025132 jnz 0x00025138
    }
    c.eax = 0u;  // 00025134 xor eax, eax
    c.ecx = Pop(c);  // 00025136 pop ecx
    return Ret(c);  // 00025137 ret
loc_00025138:
    if (c.eax >= R32(c.edi + 0xC0u)) {  // 0002513E jb 0x00025142
        c.eax = 0u;  // 00025140 xor eax, eax
    }
    c.ecx = R32(c.edi + 0xC4u);  // 00025142 mov ecx, [edi+0xC4]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00025148 lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 0002514C pop ecx
    return Ret(c);  // 0002514D ret
}

// ZoneMap_Lookup_00025150 (00025150)
// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
void ZoneMap_Lookup_00025150(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00025150 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 00025153 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00025154 mov [esp+0x04], ecx
    c.esi = c.edi + 0xC8u;  // 00025158 lea esi, [edi+0xC8]
    if (ua != 0) goto loc_0002516D;  // 0002515E jnz 0x0002516D
    if (c.eax == 0) goto loc_0002516D;  // 00025162 jz 0x0002516D
    CallAt(c, 0x0001D830, 0x00025169);  // 00025164 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 00025169 mov [esp+0x04], eax
loc_0002516D:
    c.eax = c.esp + 0x4u;  // 0002516D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00025171 push eax
    Push(c, c.esi);  // 00025172 push esi
    CallAt(c, 0x000231F0, 0x00025178);  // 00025173 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 0002517A pop esi
    if (ua != 0) {  // 0002517B jz 0x00025184
        c.eax = R32(c.eax);  // 0002517D mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_00025188;  // 00025182 jnz 0x00025188
    }
    c.eax = 0u;  // 00025184 xor eax, eax
    c.ecx = Pop(c);  // 00025186 pop ecx
    return Ret(c);  // 00025187 ret
loc_00025188:
    if (c.eax >= R32(c.edi + 0xD0u)) {  // 0002518E jb 0x00025192
        c.eax = 0u;  // 00025190 xor eax, eax
    }
    c.ecx = R32(c.edi + 0xD4u);  // 00025192 mov ecx, [edi+0xD4]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 00025198 lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 0002519C pop ecx
    return Ret(c);  // 0002519D ret
}

// FixedStr512_BaseName (00025330)
// FixedStr512_BaseName: a path's base name (0x44500, into a 512-byte string on the stack) copied into the fixed
// string in esi (0x44370, its length word at +0x1fe); the answer esi
void FixedStr512_BaseName(X86Context& c) {
    c.esp = c.esp - 0x208u;  // 00025330 sub esp, 0x208
    c.edx = uint32_t(R16(c.eax + 0x1FEu));  // 00025336 movzx edx, word ptr [eax+0x1FE]
    c.ecx = 0u;  // 0002533D xor ecx, ecx
    W16(c.esp + 0x206u, uint16_t((c.ecx & 0xFFFF)));  // 0002533F mov word ptr [esp+0x206], cx
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00025347 mov byte ptr [esp+0x08], cl
    c.ecx = R32(c.esp + 0x20Cu);  // 0002534B mov ecx, [esp+0x20C]
    Push(c, c.ecx);  // 00025352 push ecx
    Push(c, c.edx);  // 00025353 push edx
    Push(c, c.eax);  // 00025354 push eax
    c.eax = c.esp + 0x10u;  // 00025355 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00025359 push eax
    c.ecx = c.esp + 0x18u;  // 0002535A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0002535E push ecx
    CallAt(c, 0x00044500, 0x00025364);  // 0002535F call 0x00044500
    c.eax = R32(c.esp + 0x18u);  // 00025364 mov eax, [esp+0x18]
    c.edx = (c.eax & 0xFFFF);  // 00025368 movzx edx, ax
    Push(c, c.edx);  // 0002536B push edx
    W16(c.esp + 0x21Eu, uint16_t((c.eax & 0xFFFF)));  // 0002536C mov word ptr [esp+0x21E], ax
    c.eax = c.esp + 0x20u;  // 00025374 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00025378 push eax
    Push(c, 0x1FEu);  // 00025379 push 0x1FE
    c.ecx = c.esp + 0x20u;  // 0002537E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00025382 push ecx
    Push(c, c.esi);  // 00025383 push esi
    CallAt(c, 0x00044370, 0x00025389);  // 00025384 call 0x00044370
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x28u)));  // 00025389 mov dx, word ptr [esp+0x28]
    W16(c.esi + 0x1FEu, uint16_t((c.edx & 0xFFFF)));  // 0002538E mov word ptr [esi+0x1FE], dx
    c.eax = c.esi;  // 00025395 mov eax, esi
    c.esp = c.esp + 0x230u;  // 00025397 add esp, 0x230
    return Ret(c, 0x4);  // 0002539D ret 0x04
}

// ZoneManager_Find (00025B10)
// ecx the manager, the name on the stack (ret 4); the name in the register the game keeps it in (esi or ebx) while it
// asks
void ZoneManager_Find(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025B10 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 00025B15 push esi
    c.esi = R32(c.esp + 0x8u);  // 00025B16 mov esi, [esp+0x08]
    if (ua != 0) {  // 00025B1A jz 0x00025B28
        c.ecx = c.eax;  // 00025B1C mov ecx, eax
        c.eax = R32(c.ecx);  // 00025B1E mov eax, [ecx]
        Push(c, c.esi);  // 00025B20 push esi
        CallAt(c, R32(c.eax + 0x8u), 0x00025B24);  // 00025B21 call [eax+0x08]
        if (c.eax != 0) goto loc_00025B43;  // 00025B26 jnz 0x00025B43
    }
    c.edx = R32(0x95F630u);  // 00025B28 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025B2E mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025B33 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025B37 push ecx
    Push(c, 0x1u);  // 00025B38 push 0x01
    Push(c, c.esi);  // 00025B3A push esi
    Push(c, 0xFFFFFFFFu);  // 00025B3B push 0xFFFFFFFF
    Push(c, c.edx);  // 00025B3D push edx
    CallAt(c, 0x00290620, 0x00025B43);  // 00025B3E call 0x00290620
loc_00025B43:
    c.esi = Pop(c);  // 00025B43 pop esi
    return Ret(c, 0x4);  // 00025B44 ret 0x04
}

// ZoneManager_Add (00025B50)
// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
void ZoneManager_Add(X86Context& c) {
    Push(c, c.esi);  // 00025B50 push esi
    c.esi = c.ecx;  // 00025B51 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025B53 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025B58 jnz 0x00025B62
        c.eax = R32(c.esp + 0x8u);  // 00025B5A mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025B5E pop esi
        return Ret(c, 0x4);  // 00025B5F ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025B62 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025B68 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025B70 jz 0x00025B87
        c.eax = c.eax - 1u;  // 00025B72 dec eax
        c.ecx = 0u;  // 00025B73 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025B77 setle cl
        c.ecx = c.ecx - 1u;  // 00025B7A dec ecx
        c.eax = c.eax & c.ecx;  // 00025B7B and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025B90;  // 00025B85 jnz 0x00025B90
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025B87 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025B8A mov edx, [ecx]
    c.esi = Pop(c);  // 00025B8C pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025B8D jmp [edx+0x0C]
loc_00025B90:
    c.ecx = R32(c.esp + 0x8u);  // 00025B90 mov ecx, [esp+0x08]
    c.edx = R32(0x95F630u);  // 00025B94 mov edx, [0x0095F630]
    Push(c, c.ecx);  // 00025B9A push ecx
    Push(c, c.edx);  // 00025B9B push edx
    CallAt(c, 0x0028E930, 0x00025BA1);  // 00025B9C call 0x0028E930
    c.esi = Pop(c);  // 00025BA1 pop esi
    return Ret(c, 0x4);  // 00025BA2 ret 0x04
}

// ZoneManager_Find_00025BB0 (00025BB0)
// ecx the manager, the name on the stack (ret 4); the name in the register the game keeps it in (esi or ebx) while it
// asks
void ZoneManager_Find_00025BB0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025BB0 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 00025BB5 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00025BB6 mov ebx, [esp+0x08]
    if (ua != 0) {  // 00025BBA jz 0x00025BC8
        c.ecx = c.eax;  // 00025BBC mov ecx, eax
        c.eax = R32(c.ecx);  // 00025BBE mov eax, [ecx]
        Push(c, c.ebx);  // 00025BC0 push ebx
        CallAt(c, R32(c.eax + 0x8u), 0x00025BC4);  // 00025BC1 call [eax+0x08]
        if (c.eax != 0) goto loc_00025BE2;  // 00025BC6 jnz 0x00025BE2
    }
    c.edx = R32(0x95F630u);  // 00025BC8 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025BCE mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025BD3 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025BD7 push ecx
    Push(c, 0x1u);  // 00025BD8 push 0x01
    Push(c, 0xFFFFFFFFu);  // 00025BDA push 0xFFFFFFFF
    Push(c, c.edx);  // 00025BDC push edx
    CallAt(c, 0x00290400, 0x00025BE2);  // 00025BDD call 0x00290400
loc_00025BE2:
    c.ebx = Pop(c);  // 00025BE2 pop ebx
    return Ret(c, 0x4);  // 00025BE3 ret 0x04
}

// ZoneManager_Add_00025BF0 (00025BF0)
// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
void ZoneManager_Add_00025BF0(X86Context& c) {
    Push(c, c.esi);  // 00025BF0 push esi
    c.esi = c.ecx;  // 00025BF1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025BF3 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025BF8 jnz 0x00025C02
        c.eax = R32(c.esp + 0x8u);  // 00025BFA mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025BFE pop esi
        return Ret(c, 0x4);  // 00025BFF ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025C02 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025C08 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025C10 jz 0x00025C27
        c.eax = c.eax - 1u;  // 00025C12 dec eax
        c.ecx = 0u;  // 00025C13 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025C17 setle cl
        c.ecx = c.ecx - 1u;  // 00025C1A dec ecx
        c.eax = c.eax & c.ecx;  // 00025C1B and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025C30;  // 00025C25 jnz 0x00025C30
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025C27 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025C2A mov edx, [ecx]
    c.esi = Pop(c);  // 00025C2C pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025C2D jmp [edx+0x0C]
loc_00025C30:
    c.ecx = R32(c.esp + 0x8u);  // 00025C30 mov ecx, [esp+0x08]
    c.edx = R32(0x95F630u);  // 00025C34 mov edx, [0x0095F630]
    Push(c, c.ecx);  // 00025C3A push ecx
    Push(c, c.edx);  // 00025C3B push edx
    CallAt(c, 0x0028E7E0, 0x00025C41);  // 00025C3C call 0x0028E7E0
    c.esi = Pop(c);  // 00025C41 pop esi
    return Ret(c, 0x4);  // 00025C42 ret 0x04
}

// ZoneManager_Find_00025C50 (00025C50)
// ecx the manager, the name on the stack (ret 4); the name in the register the game keeps it in (esi or ebx) while it
// asks
void ZoneManager_Find_00025C50(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025C50 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 00025C55 push esi
    c.esi = R32(c.esp + 0x8u);  // 00025C56 mov esi, [esp+0x08]
    if (ua != 0) {  // 00025C5A jz 0x00025C68
        c.ecx = c.eax;  // 00025C5C mov ecx, eax
        c.eax = R32(c.ecx);  // 00025C5E mov eax, [ecx]
        Push(c, c.esi);  // 00025C60 push esi
        CallAt(c, R32(c.eax + 0x8u), 0x00025C64);  // 00025C61 call [eax+0x08]
        if (c.eax != 0) goto loc_00025C84;  // 00025C66 jnz 0x00025C84
    }
    c.edx = R32(0x95F630u);  // 00025C68 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025C6E mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025C73 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025C77 push ecx
    Push(c, 0xFFFFFFFFu);  // 00025C78 push 0xFFFFFFFF
    Push(c, c.edx);  // 00025C7A push edx
    SetLow8(c.eax, 0x1u);  // 00025C7B mov al, 0x01
    c.ecx = c.esi;  // 00025C7D mov ecx, esi
    CallAt(c, 0x002904B0, 0x00025C84);  // 00025C7F call 0x002904B0
loc_00025C84:
    c.esi = Pop(c);  // 00025C84 pop esi
    return Ret(c, 0x4);  // 00025C85 ret 0x04
}

// ZoneManager_Add_00025C90 (00025C90)
// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
void ZoneManager_Add_00025C90(X86Context& c) {
    Push(c, c.esi);  // 00025C90 push esi
    c.esi = c.ecx;  // 00025C91 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025C93 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025C98 jnz 0x00025CA2
        c.eax = R32(c.esp + 0x8u);  // 00025C9A mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025C9E pop esi
        return Ret(c, 0x4);  // 00025C9F ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025CA2 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025CA8 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025CB0 jz 0x00025CC7
        c.eax = c.eax - 1u;  // 00025CB2 dec eax
        c.ecx = 0u;  // 00025CB3 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025CB7 setle cl
        c.ecx = c.ecx - 1u;  // 00025CBA dec ecx
        c.eax = c.eax & c.ecx;  // 00025CBB and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025CD0;  // 00025CC5 jnz 0x00025CD0
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025CC7 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025CCA mov edx, [ecx]
    c.esi = Pop(c);  // 00025CCC pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025CCD jmp [edx+0x0C]
loc_00025CD0:
    c.ecx = R32(c.esp + 0x8u);  // 00025CD0 mov ecx, [esp+0x08]
    c.edx = R32(0x95F630u);  // 00025CD4 mov edx, [0x0095F630]
    Push(c, c.ecx);  // 00025CDA push ecx
    Push(c, c.edx);  // 00025CDB push edx
    CallAt(c, 0x0028E880, 0x00025CE1);  // 00025CDC call 0x0028E880
    c.esi = Pop(c);  // 00025CE1 pop esi
    return Ret(c, 0x4);  // 00025CE2 ret 0x04
}

// ZoneManager_Add_00025D30 (00025D30)
// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
void ZoneManager_Add_00025D30(X86Context& c) {
    Push(c, c.esi);  // 00025D30 push esi
    c.esi = c.ecx;  // 00025D31 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025D33 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025D38 jnz 0x00025D42
        c.eax = R32(c.esp + 0x8u);  // 00025D3A mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025D3E pop esi
        return Ret(c, 0x4);  // 00025D3F ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025D42 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025D48 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025D50 jz 0x00025D67
        c.eax = c.eax - 1u;  // 00025D52 dec eax
        c.ecx = 0u;  // 00025D53 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025D57 setle cl
        c.ecx = c.ecx - 1u;  // 00025D5A dec ecx
        c.eax = c.eax & c.ecx;  // 00025D5B and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025D70;  // 00025D65 jnz 0x00025D70
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025D67 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025D6A mov edx, [ecx]
    c.esi = Pop(c);  // 00025D6C pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025D6D jmp [edx+0x0C]
loc_00025D70:
    c.ecx = R32(0x95F630u);  // 00025D70 mov ecx, [0x0095F630]
    c.esi = R32(c.esp + 0x8u);  // 00025D76 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00025D7A push ecx
    CallAt(c, 0x0028E740, 0x00025D80);  // 00025D7B call 0x0028E740
    c.esi = Pop(c);  // 00025D80 pop esi
    return Ret(c, 0x4);  // 00025D81 ret 0x04
}

// ZoneManager_Find_00025E30 (00025E30)
// ecx the manager, the name on the stack (ret 4); the name in the register the game keeps it in (esi or ebx) while it
// asks
void ZoneManager_Find_00025E30(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025E30 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 00025E35 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00025E36 mov ebx, [esp+0x08]
    if (ua != 0) {  // 00025E3A jz 0x00025E48
        c.ecx = c.eax;  // 00025E3C mov ecx, eax
        c.eax = R32(c.ecx);  // 00025E3E mov eax, [ecx]
        Push(c, c.ebx);  // 00025E40 push ebx
        CallAt(c, R32(c.eax + 0x8u), 0x00025E44);  // 00025E41 call [eax+0x08]
        if (c.eax != 0) goto loc_00025E62;  // 00025E46 jnz 0x00025E62
    }
    c.edx = R32(0x95F630u);  // 00025E48 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025E4E mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025E53 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025E57 push ecx
    Push(c, 0x1u);  // 00025E58 push 0x01
    Push(c, 0xFFFFFFFFu);  // 00025E5A push 0xFFFFFFFF
    Push(c, c.edx);  // 00025E5C push edx
    CallAt(c, 0x002902A0, 0x00025E62);  // 00025E5D call 0x002902A0
loc_00025E62:
    c.ebx = Pop(c);  // 00025E62 pop ebx
    return Ret(c, 0x4);  // 00025E63 ret 0x04
}

// ZoneManager_Add_00025E70 (00025E70)
// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
void ZoneManager_Add_00025E70(X86Context& c) {
    Push(c, c.esi);  // 00025E70 push esi
    c.esi = c.ecx;  // 00025E71 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025E73 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025E78 jnz 0x00025E82
        c.eax = R32(c.esp + 0x8u);  // 00025E7A mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025E7E pop esi
        return Ret(c, 0x4);  // 00025E7F ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025E82 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025E88 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025E90 jz 0x00025EA7
        c.eax = c.eax - 1u;  // 00025E92 dec eax
        c.ecx = 0u;  // 00025E93 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025E97 setle cl
        c.ecx = c.ecx - 1u;  // 00025E9A dec ecx
        c.eax = c.eax & c.ecx;  // 00025E9B and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025EB0;  // 00025EA5 jnz 0x00025EB0
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025EA7 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025EAA mov edx, [ecx]
    c.esi = Pop(c);  // 00025EAC pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025EAD jmp [edx+0x0C]
loc_00025EB0:
    c.ecx = R32(0x95F630u);  // 00025EB0 mov ecx, [0x0095F630]
    c.esi = R32(c.esp + 0x8u);  // 00025EB6 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00025EBA push ecx
    CallAt(c, 0x0028E790, 0x00025EC0);  // 00025EBB call 0x0028E790
    c.esi = Pop(c);  // 00025EC0 pop esi
    return Ret(c, 0x4);  // 00025EC1 ret 0x04
}

// ZoneManager_Find_00025ED0 (00025ED0)
// ecx the manager, the name on the stack (ret 4); the name in the register the game keeps it in (esi or ebx) while it
// asks
void ZoneManager_Find_00025ED0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025ED0 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 00025ED5 push esi
    c.esi = R32(c.esp + 0x8u);  // 00025ED6 mov esi, [esp+0x08]
    if (ua != 0) {  // 00025EDA jz 0x00025EE8
        c.ecx = c.eax;  // 00025EDC mov ecx, eax
        c.eax = R32(c.ecx);  // 00025EDE mov eax, [ecx]
        Push(c, c.esi);  // 00025EE0 push esi
        CallAt(c, R32(c.eax + 0x8u), 0x00025EE4);  // 00025EE1 call [eax+0x08]
        if (c.eax != 0) goto loc_00025F03;  // 00025EE6 jnz 0x00025F03
    }
    c.edx = R32(0x95F630u);  // 00025EE8 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025EEE mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025EF3 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025EF7 push ecx
    Push(c, c.esi);  // 00025EF8 push esi
    Push(c, 0xFFFFFFFFu);  // 00025EF9 push 0xFFFFFFFF
    Push(c, c.edx);  // 00025EFB push edx
    SetLow8(c.eax, 0x1u);  // 00025EFC mov al, 0x01
    CallAt(c, 0x002901F0, 0x00025F03);  // 00025EFE call 0x002901F0
loc_00025F03:
    c.esi = Pop(c);  // 00025F03 pop esi
    return Ret(c, 0x4);  // 00025F04 ret 0x04
}

// ZoneManager_Add_00025F10 (00025F10)
// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
void ZoneManager_Add_00025F10(X86Context& c) {
    Push(c, c.esi);  // 00025F10 push esi
    c.esi = c.ecx;  // 00025F11 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025F13 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025F18 jnz 0x00025F22
        c.eax = R32(c.esp + 0x8u);  // 00025F1A mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025F1E pop esi
        return Ret(c, 0x4);  // 00025F1F ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025F22 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025F28 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025F30 jz 0x00025F47
        c.eax = c.eax - 1u;  // 00025F32 dec eax
        c.ecx = 0u;  // 00025F33 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025F37 setle cl
        c.ecx = c.ecx - 1u;  // 00025F3A dec ecx
        c.eax = c.eax & c.ecx;  // 00025F3B and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025F50;  // 00025F45 jnz 0x00025F50
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025F47 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025F4A mov edx, [ecx]
    c.esi = Pop(c);  // 00025F4C pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025F4D jmp [edx+0x0C]
loc_00025F50:
    c.ecx = R32(0x95F630u);  // 00025F50 mov ecx, [0x0095F630]
    c.esi = R32(c.esp + 0x8u);  // 00025F56 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00025F5A push ecx
    CallAt(c, 0x0028E690, 0x00025F60);  // 00025F5B call 0x0028E690
    c.esi = Pop(c);  // 00025F60 pop esi
    return Ret(c, 0x4);  // 00025F61 ret 0x04
}

// Func_000554B0 (000554B0)
// MemStream_Init: the stream in ecx, the data and its size on the stack (removed by the function); position 0, not
// owning its data. eax the stream, ecx 0, edx the size
void Func_000554B0(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 000554B0 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 000554B4 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000554B6 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 000554BA mov [eax+0x04], ecx
    c.ecx = 0u;  // 000554BD xor ecx, ecx
    W32(c.eax, 0x7BAD98u);  // 000554BF mov dword ptr [eax], 0x7BAD98
    W32(c.eax + 0x8u, c.edx);  // 000554C5 mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.ecx);  // 000554C8 mov [eax+0x0C], ecx
    W8(c.eax + 0x10u, uint8_t((c.ecx & 0xFF)));  // 000554CB mov byte ptr [eax+0x10], cl
    return Ret(c, 0x8);  // 000554CE ret 0x08
}

// MemStream_Destroy (000554E0)
// MemStream_Destroy: the memory stream's vtable, its data freed when it owns it, then the base vtable. eax's low byte
// the ownership flag (eax the data, or Z_Free's eax, when it owns data)
void MemStream_Destroy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000554E0 push esi
    c.esi = c.ecx;  // 000554E1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 000554E3 mov al, byte ptr [esi+0x10]
    ua = (c.eax & 0xFF);
    W32(c.esi, 0x7BAD98u);  // 000554E8 mov dword ptr [esi], 0x7BAD98
    if (ua == 0) goto loc_00055500;  // 000554EE jz 0x00055500
    c.eax = R32(c.esi + 0x4u);  // 000554F0 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_00055500;  // 000554F5 jz 0x00055500
    Push(c, c.eax);  // 000554F7 push eax
    CallAt(c, 0x000428D0, 0x000554FD);  // 000554F8 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 000554FD add esp, 0x04
loc_00055500:
    W32(c.esi, 0x7BAD80u);  // 00055500 mov dword ptr [esi], 0x7BAD80
    c.esi = Pop(c);  // 00055506 pop esi
    return Ret(c);  // 00055507 ret
}

// MemStream_Read (00055590)
// MemStream_Read (buf, n): unless the stream says it is at its end (vtable +8, al), n bytes copied from its data (+4)
// at its position (+0xc) when they fit in its size (+8, compared signed), as rep movsd then rep movsb, and the
// position moved on. `e` the stack pointer at entry. Returns eax as the game leaves it (the end test's at the end, n
// after a copy, the position when the bytes do not fit); ecx and edx as the game leaves them
void MemStream_Read(X86Context& c) {
    Push(c, c.ebx);  // 00055590 push ebx
    c.ebx = c.ecx;  // 00055591 mov ebx, ecx
    c.eax = R32(c.ebx);  // 00055593 mov eax, [ebx]
    CallAt(c, R32(c.eax + 0x8u), 0x00055598);  // 00055595 call [eax+0x08]
    if ((c.eax & 0xFF) == 0) {  // 0005559A jnz 0x000555CD
        c.eax = R32(c.ebx + 0xCu);  // 0005559C mov eax, [ebx+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0005559F mov edx, [esp+0x0C]
        Push(c, c.esi);  // 000555A3 push esi
        c.esi = R32(c.ebx + 0x8u);  // 000555A4 mov esi, [ebx+0x08]
        c.ecx = c.eax + c.edx * 1;  // 000555A7 lea ecx, [eax+edx*1]
        if (int32_t(c.ecx) <= int32_t(c.esi)) {  // 000555AC jnle 0x000555CC
            c.esi = R32(c.ebx + 0x4u);  // 000555AE mov esi, [ebx+0x04]
            c.esi = c.esi + c.eax;  // 000555B1 add esi, eax
            Push(c, c.edi);  // 000555B3 push edi
            c.edi = R32(c.esp + 0x10u);  // 000555B4 mov edi, [esp+0x10]
            c.ecx = c.edx;  // 000555B8 mov ecx, edx
            c.eax = c.ecx;  // 000555BA mov eax, ecx
            c.ecx = c.ecx >> 2u;  // 000555BC shr ecx, 0x02
            x86_rep_movs(c, kernel::g_base, 4);  // 000555BF rep movsd
            c.ecx = c.eax;  // 000555C1 mov ecx, eax
            c.ecx = c.ecx & 0x3u;  // 000555C3 and ecx, 0x03
            x86_rep_movs(c, kernel::g_base, 1);  // 000555C6 rep movsb
            W32(c.ebx + 0xCu, R32(c.ebx + 0xCu) + c.edx);  // 000555C8 add [ebx+0x0C], edx
            c.edi = Pop(c);  // 000555CB pop edi
        }
        c.esi = Pop(c);  // 000555CC pop esi
    }
    c.ebx = Pop(c);  // 000555CD pop ebx
    return Ret(c, 0x8);  // 000555CE ret 0x08
}

// Stream_ShutdownList (0028E5E0): the command 0x8383A0 removed and the list at 0x95F608 (count 0x95F60C) freed and
// cleared
void Stream_ShutdownList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x8383A0u);  // 0028E5E0 push 0x8383A0
    CallAt(c, 0x002B1DC0, 0x0028E5EA);  // 0028E5E5 call 0x002B1DC0
    c.eax = R32(0x95F608u);  // 0028E5EA mov eax, [0x0095F608]
    c.ecx = 0u;  // 0028E5EF xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0028E5F1 add esp, 0x04
    ua = c.eax; ub = c.ecx;
    W32(0x95F60Cu, c.ecx);  // 0028E5F6 mov [0x0095F60C], ecx
    W32(0x95F608u, c.ecx);  // 0028E5FC mov [0x0095F608], ecx
    if (ua != ub) {  // 0028E602 jz 0x0028E60B
        Push(c, c.eax);  // 0028E604 push eax
        CallAt(c, 0x000428D0, 0x0028E60A);  // 0028E605 call 0x000428D0
        c.ecx = Pop(c);  // 0028E60A pop ecx
    }
    return Ret(c);  // 0028E60B ret
}

// Stream_AddNamedAssetToZone (0028E690)
// Stream_AddSkelToZone, Stream_AddClipToZone, Stream_AddAnimToZone: the asset (key at asset + key, its name right
// after) put in its kind's map of the current zone's record (pak +0x5c by zone) through the kind's finder (ecx the
// key, eax the name, edi the record); returns the entry's old asset. A missing entry gives a write at address 0, as
// in the game. ecx the old asset, edx as the finder leaves it
void Stream_AddNamedAssetToZone(X86Context& c) {
    c.ecx = R32(0x95F638u);  // 0028E690 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x374u);  // 0028E696 mov eax, [ecx+0x374]
    if (c.eax == 0) {  // 0028E69E jnz 0x0028E6A5
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 0028E6A0 or ecx, 0xFFFFFFFF
        goto loc_0028E6BD;  // 0028E6A3 jmp 0x0028E6BD
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028E6A5 mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028E6AB dec eax
    c.edx = 0u;  // 0028E6AC xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028E6B0 setle dl
    c.edx = c.edx - 1u;  // 0028E6B3 dec edx
    c.eax = c.eax & c.edx;  // 0028E6B4 and eax, edx
    c.ecx = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028E6B6 mov ecx, [ecx+eax*4+0x378]
loc_0028E6BD:
    c.eax = R32(c.esp + 0x4u);  // 0028E6BD mov eax, [esp+0x04]
    Push(c, c.edi);  // 0028E6C1 push edi
    c.edi = R32(c.eax + c.ecx * 4 + 0x5Cu);  // 0028E6C2 mov edi, [eax+ecx*4+0x5C]
    c.ecx = R32(c.esi + 0x8u);  // 0028E6C6 mov ecx, [esi+0x08]
    c.eax = c.esi + 0xCu;  // 0028E6C9 lea eax, [esi+0x0C]
    CallAt(c, 0x00025100, 0x0028E6D1);  // 0028E6CC call 0x00025100
    c.ecx = R32(c.eax);  // 0028E6D1 mov ecx, [eax]
    W32(c.eax, c.esi);  // 0028E6D3 mov [eax], esi
    c.eax = c.ecx;  // 0028E6D5 mov eax, ecx
    c.edi = Pop(c);  // 0028E6D7 pop edi
    return Ret(c, 0x4);  // 0028E6D8 ret 0x04
}

// Stream_AddClipSetToZone (0028E6E0)
void Stream_AddClipSetToZone(X86Context& c) {
    Push(c, 0x0u);  // 0028E6E0 push 0x00
    Push(c, 0x0u);  // 0028E6E2 push 0x00
    c.ecx = c.esi;  // 0028E6E4 mov ecx, esi
    CallAt(c, 0x0008EE40, 0x0028E6EB);  // 0028E6E6 call 0x0008EE40
    c.ecx = R32(0x95F638u);  // 0028E6EB mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x374u);  // 0028E6F1 mov eax, [ecx+0x374]
    if (c.eax == 0) {  // 0028E6F9 jnz 0x0028E700
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 0028E6FB or ecx, 0xFFFFFFFF
        goto loc_0028E718;  // 0028E6FE jmp 0x0028E718
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028E700 mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028E706 dec eax
    c.edx = 0u;  // 0028E707 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028E70B setle dl
    c.edx = c.edx - 1u;  // 0028E70E dec edx
    c.eax = c.eax & c.edx;  // 0028E70F and eax, edx
    c.ecx = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028E711 mov ecx, [ecx+eax*4+0x378]
loc_0028E718:
    c.eax = R32(c.esp + 0x4u);  // 0028E718 mov eax, [esp+0x04]
    Push(c, c.edi);  // 0028E71C push edi
    c.edi = R32(c.eax + c.ecx * 4 + 0x5Cu);  // 0028E71D mov edi, [eax+ecx*4+0x5C]
    c.ecx = R32(c.esi + 0x10u);  // 0028E721 mov ecx, [esi+0x10]
    c.eax = c.esi + 0x14u;  // 0028E724 lea eax, [esi+0x14]
    CallAt(c, 0x000250B0, 0x0028E72C);  // 0028E727 call 0x000250B0
    c.ecx = R32(c.eax);  // 0028E72C mov ecx, [eax]
    W32(c.eax, c.esi);  // 0028E72E mov [eax], esi
    c.eax = c.ecx;  // 0028E730 mov eax, ecx
    c.edi = Pop(c);  // 0028E732 pop edi
    return Ret(c, 0x4);  // 0028E733 ret 0x04
}

// Stream_AddNamedAssetToZone_0028E740 (0028E740)
// Stream_AddSkelToZone, Stream_AddClipToZone, Stream_AddAnimToZone: the asset (key at asset + key, its name right
// after) put in its kind's map of the current zone's record (pak +0x5c by zone) through the kind's finder (ecx the
// key, eax the name, edi the record); returns the entry's old asset. A missing entry gives a write at address 0, as
// in the game. ecx the old asset, edx as the finder leaves it
void Stream_AddNamedAssetToZone_0028E740(X86Context& c) {
    c.ecx = R32(0x95F638u);  // 0028E740 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x374u);  // 0028E746 mov eax, [ecx+0x374]
    if (c.eax == 0) {  // 0028E74E jnz 0x0028E755
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 0028E750 or ecx, 0xFFFFFFFF
        goto loc_0028E76D;  // 0028E753 jmp 0x0028E76D
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028E755 mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028E75B dec eax
    c.edx = 0u;  // 0028E75C xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028E760 setle dl
    c.edx = c.edx - 1u;  // 0028E763 dec edx
    c.eax = c.eax & c.edx;  // 0028E764 and eax, edx
    c.ecx = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028E766 mov ecx, [ecx+eax*4+0x378]
loc_0028E76D:
    c.eax = R32(c.esp + 0x4u);  // 0028E76D mov eax, [esp+0x04]
    Push(c, c.edi);  // 0028E771 push edi
    c.edi = R32(c.eax + c.ecx * 4 + 0x5Cu);  // 0028E772 mov edi, [eax+ecx*4+0x5C]
    c.ecx = R32(c.esi + 0x8u);  // 0028E776 mov ecx, [esi+0x08]
    c.eax = c.esi + 0xCu;  // 0028E779 lea eax, [esi+0x0C]
    CallAt(c, 0x00025060, 0x0028E781);  // 0028E77C call 0x00025060
    c.ecx = R32(c.eax);  // 0028E781 mov ecx, [eax]
    W32(c.eax, c.esi);  // 0028E783 mov [eax], esi
    c.eax = c.ecx;  // 0028E785 mov eax, ecx
    c.edi = Pop(c);  // 0028E787 pop edi
    return Ret(c, 0x4);  // 0028E788 ret 0x04
}

// Stream_AddNamedAssetToZone_0028E790 (0028E790)
// Stream_AddSkelToZone, Stream_AddClipToZone, Stream_AddAnimToZone: the asset (key at asset + key, its name right
// after) put in its kind's map of the current zone's record (pak +0x5c by zone) through the kind's finder (ecx the
// key, eax the name, edi the record); returns the entry's old asset. A missing entry gives a write at address 0, as
// in the game. ecx the old asset, edx as the finder leaves it
void Stream_AddNamedAssetToZone_0028E790(X86Context& c) {
    c.ecx = R32(0x95F638u);  // 0028E790 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x374u);  // 0028E796 mov eax, [ecx+0x374]
    if (c.eax == 0) {  // 0028E79E jnz 0x0028E7A5
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 0028E7A0 or ecx, 0xFFFFFFFF
        goto loc_0028E7BD;  // 0028E7A3 jmp 0x0028E7BD
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028E7A5 mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028E7AB dec eax
    c.edx = 0u;  // 0028E7AC xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028E7B0 setle dl
    c.edx = c.edx - 1u;  // 0028E7B3 dec edx
    c.eax = c.eax & c.edx;  // 0028E7B4 and eax, edx
    c.ecx = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028E7B6 mov ecx, [ecx+eax*4+0x378]
loc_0028E7BD:
    c.eax = R32(c.esp + 0x4u);  // 0028E7BD mov eax, [esp+0x04]
    Push(c, c.edi);  // 0028E7C1 push edi
    c.edi = R32(c.eax + c.ecx * 4 + 0x5Cu);  // 0028E7C2 mov edi, [eax+ecx*4+0x5C]
    c.ecx = R32(c.esi + 0x10u);  // 0028E7C6 mov ecx, [esi+0x10]
    c.eax = c.esi + 0x14u;  // 0028E7C9 lea eax, [esi+0x14]
    CallAt(c, 0x00025010, 0x0028E7D1);  // 0028E7CC call 0x00025010
    c.ecx = R32(c.eax);  // 0028E7D1 mov ecx, [eax]
    W32(c.eax, c.esi);  // 0028E7D3 mov [eax], esi
    c.eax = c.ecx;  // 0028E7D5 mov eax, ecx
    c.edi = Pop(c);  // 0028E7D7 pop edi
    return Ret(c, 0x4);  // 0028E7D8 ret 0x04
}

// Stream_AddMeshFileToZone (0028E7E0)
// Stream_AddMeshFileToZone (the asset's key +0, name +4; the map at the record's +0x38), Stream_AddTextureToZone
// (key +0x54, name +0x58; the map at +8) and Stream_AddMeshToZone (the asset by its pointer *ptr, key +0, name +4;
// the map at +0x28): the asset (ptr for a mesh) put in the current zone's map entry, the key kept in the game's
// stack slot; returns the old entry. A missing entry writes at address 0 (a texture just returns 0). ecx the entry
// (0 when missing) and edx as the game leaves them
void Stream_AddMeshFileToZone(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F638u);  // 0028E7E0 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x374u);  // 0028E7E6 mov eax, [ecx+0x374]
    ua = c.eax;
    Push(c, c.ebp);  // 0028E7EE push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028E7EF mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0028E7F3 push esi
    if (ua == 0) {  // 0028E7F4 jnz 0x0028E7FB
        c.eax = c.eax | 0xFFFFFFFFu;  // 0028E7F6 or eax, 0xFFFFFFFF
        goto loc_0028E813;  // 0028E7F9 jmp 0x0028E813
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028E7FB mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028E801 dec eax
    c.edx = 0u;  // 0028E802 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028E806 setle dl
    c.edx = c.edx - 1u;  // 0028E809 dec edx
    c.eax = c.eax & c.edx;  // 0028E80A and eax, edx
    c.eax = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028E80C mov eax, [ecx+eax*4+0x378]
loc_0028E813:
    c.ecx = R32(c.esp + 0xCu);  // 0028E813 mov ecx, [esp+0x0C]
    c.esi = R32(c.ecx + c.eax * 4 + 0x5Cu);  // 0028E817 mov esi, [ecx+eax*4+0x5C]
    c.ecx = R32(c.ebp);  // 0028E81B mov ecx, [ebp]
    ua = c.ecx;
    Push(c, c.edi);  // 0028E820 push edi
    c.eax = c.ebp + 0x4u;  // 0028E821 lea eax, [ebp+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0028E824 mov [esp+0x14], ecx
    c.edi = c.esi + 0x38u;  // 0028E828 lea edi, [esi+0x38]
    if (ua != 0) goto loc_0028E83A;  // 0028E82B jnz 0x0028E83A
    if (c.eax == 0) goto loc_0028E83A;  // 0028E82F jz 0x0028E83A
    CallAt(c, 0x0001D830, 0x0028E836);  // 0028E831 call 0x0001D830
    W32(c.esp + 0x14u, c.eax);  // 0028E836 mov [esp+0x14], eax
loc_0028E83A:
    c.edx = c.esp + 0x14u;  // 0028E83A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0028E83E push edx
    Push(c, c.edi);  // 0028E83F push edi
    CallAt(c, 0x000231F0, 0x0028E845);  // 0028E840 call 0x000231F0
    ua = c.eax;
    c.edi = Pop(c);  // 0028E847 pop edi
    if (ua != 0) {  // 0028E848 jz 0x0028E851
        c.eax = R32(c.eax);  // 0028E84A mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_0028E85C;  // 0028E84F jnz 0x0028E85C
    }
    c.ecx = 0u;  // 0028E851 xor ecx, ecx
    c.eax = R32(c.ecx);  // 0028E853 mov eax, [ecx]
    c.esi = Pop(c);  // 0028E855 pop esi
    W32(c.ecx, c.ebp);  // 0028E856 mov [ecx], ebp
    c.ebp = Pop(c);  // 0028E858 pop ebp
    return Ret(c, 0x8);  // 0028E859 ret 0x08
loc_0028E85C:
    if (c.eax >= R32(c.esi + 0x40u)) {  // 0028E85F jb 0x0028E863
        c.eax = 0u;  // 0028E861 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x44u);  // 0028E863 mov ecx, [esi+0x44]
    c.ecx = c.ecx + c.eax * 8 + 0x4u;  // 0028E866 lea ecx, [ecx+eax*8+0x04]
    c.eax = R32(c.ecx);  // 0028E86A mov eax, [ecx]
    c.esi = Pop(c);  // 0028E86C pop esi
    W32(c.ecx, c.ebp);  // 0028E86D mov [ecx], ebp
    c.ebp = Pop(c);  // 0028E86F pop ebp
    return Ret(c, 0x8);  // 0028E870 ret 0x08
}

// Stream_AddMeshToZone (0028E880)
// Stream_AddMeshToZone: the pak and the asset's pointer on the stack (removed by the function; the key kept in the
// pak's slot)
void Stream_AddMeshToZone(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 0028E880 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0028E884 mov eax, [eax]
    c.edx = R32(0x95F638u);  // 0028E886 mov edx, [0x0095F638]
    Push(c, c.ebx);  // 0028E88C push ebx
    Push(c, c.ebp);  // 0028E88D push ebp
    Push(c, c.esi);  // 0028E88E push esi
    c.esi = R32(c.eax);  // 0028E88F mov esi, [eax]
    c.ebp = c.eax + 0x4u;  // 0028E891 lea ebp, [eax+0x04]
    c.eax = R32(c.edx + 0x374u);  // 0028E894 mov eax, [edx+0x374]
    ua = c.eax;
    Push(c, c.edi);  // 0028E89C push edi
    if (ua == 0) {  // 0028E89D jnz 0x0028E8A4
        c.edx = c.edx | 0xFFFFFFFFu;  // 0028E89F or edx, 0xFFFFFFFF
        goto loc_0028E8BC;  // 0028E8A2 jmp 0x0028E8BC
    }
    c.ecx = R32(c.edx + 0x374u);  // 0028E8A4 mov ecx, [edx+0x374]
    c.ecx = c.ecx - 1u;  // 0028E8AA dec ecx
    c.eax = 0u;  // 0028E8AB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 0028E8AF setle al
    c.eax = c.eax - 1u;  // 0028E8B2 dec eax
    c.ecx = c.ecx & c.eax;  // 0028E8B3 and ecx, eax
    c.edx = R32(c.edx + c.ecx * 4 + 0x378u);  // 0028E8B5 mov edx, [edx+ecx*4+0x378]
loc_0028E8BC:
    ua = c.esi;
    c.ecx = R32(c.esp + 0x14u);  // 0028E8BE mov ecx, [esp+0x14]
    c.edi = R32(c.ecx + c.edx * 4 + 0x5Cu);  // 0028E8C2 mov edi, [ecx+edx*4+0x5C]
    W32(c.esp + 0x14u, c.esi);  // 0028E8C6 mov [esp+0x14], esi
    c.ebx = c.edi + 0x28u;  // 0028E8CA lea ebx, [edi+0x28]
    if (ua != 0) goto loc_0028E8DE;  // 0028E8CD jnz 0x0028E8DE
    if (c.ebp == 0) goto loc_0028E8DE;  // 0028E8D1 jz 0x0028E8DE
    c.eax = c.ebp;  // 0028E8D3 mov eax, ebp
    CallAt(c, 0x0001D830, 0x0028E8DA);  // 0028E8D5 call 0x0001D830
    W32(c.esp + 0x14u, c.eax);  // 0028E8DA mov [esp+0x14], eax
loc_0028E8DE:
    c.edx = c.esp + 0x14u;  // 0028E8DE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0028E8E2 push edx
    Push(c, c.ebx);  // 0028E8E3 push ebx
    CallAt(c, 0x000231F0, 0x0028E8E9);  // 0028E8E4 call 0x000231F0
    if (c.eax != 0) {  // 0028E8EB jz 0x0028E8F4
        c.eax = R32(c.eax);  // 0028E8ED mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_0028E905;  // 0028E8F2 jnz 0x0028E905
    }
    c.edx = R32(c.esp + 0x18u);  // 0028E8F4 mov edx, [esp+0x18]
    c.edi = Pop(c);  // 0028E8F8 pop edi
    c.esi = Pop(c);  // 0028E8F9 pop esi
    c.ecx = 0u;  // 0028E8FA xor ecx, ecx
    c.eax = R32(c.ecx);  // 0028E8FC mov eax, [ecx]
    c.ebp = Pop(c);  // 0028E8FE pop ebp
    W32(c.ecx, c.edx);  // 0028E8FF mov [ecx], edx
    c.ebx = Pop(c);  // 0028E901 pop ebx
    return Ret(c, 0x8);  // 0028E902 ret 0x08
loc_0028E905:
    if (c.eax >= R32(c.edi + 0x30u)) {  // 0028E908 jb 0x0028E90C
        c.eax = 0u;  // 0028E90A xor eax, eax
    }
    c.ecx = R32(c.edi + 0x34u);  // 0028E90C mov ecx, [edi+0x34]
    c.edx = R32(c.esp + 0x18u);  // 0028E90F mov edx, [esp+0x18]
    c.edi = Pop(c);  // 0028E913 pop edi
    c.esi = Pop(c);  // 0028E914 pop esi
    c.ecx = c.ecx + c.eax * 8 + 0x4u;  // 0028E915 lea ecx, [ecx+eax*8+0x04]
    c.eax = R32(c.ecx);  // 0028E919 mov eax, [ecx]
    c.ebp = Pop(c);  // 0028E91B pop ebp
    W32(c.ecx, c.edx);  // 0028E91C mov [ecx], edx
    c.ebx = Pop(c);  // 0028E91E pop ebx
    return Ret(c, 0x8);  // 0028E91F ret 0x08
}

// Stream_AddTextureToZone (0028E930)
// Stream_AddTextureToZone: the pak and the asset on the stack (removed by the function; the key kept in the asset's
// slot)
void Stream_AddTextureToZone(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F638u);  // 0028E930 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x374u);  // 0028E936 mov eax, [ecx+0x374]
    ua = c.eax;
    Push(c, c.ebp);  // 0028E93E push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028E93F mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0028E943 push esi
    if (ua == 0) {  // 0028E944 jnz 0x0028E94B
        c.eax = c.eax | 0xFFFFFFFFu;  // 0028E946 or eax, 0xFFFFFFFF
        goto loc_0028E963;  // 0028E949 jmp 0x0028E963
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028E94B mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028E951 dec eax
    c.edx = 0u;  // 0028E952 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028E956 setle dl
    c.edx = c.edx - 1u;  // 0028E959 dec edx
    c.eax = c.eax & c.edx;  // 0028E95A and eax, edx
    c.eax = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028E95C mov eax, [ecx+eax*4+0x378]
loc_0028E963:
    c.ecx = R32(c.esp + 0xCu);  // 0028E963 mov ecx, [esp+0x0C]
    c.esi = R32(c.ecx + c.eax * 4 + 0x5Cu);  // 0028E967 mov esi, [ecx+eax*4+0x5C]
    c.ecx = R32(c.ebp + 0x54u);  // 0028E96B mov ecx, [ebp+0x54]
    ua = c.ecx;
    Push(c, c.edi);  // 0028E970 push edi
    c.eax = c.ebp + 0x58u;  // 0028E971 lea eax, [ebp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 0028E974 mov [esp+0x14], ecx
    c.edi = c.esi + 0x8u;  // 0028E978 lea edi, [esi+0x08]
    if (ua != 0) goto loc_0028E98A;  // 0028E97B jnz 0x0028E98A
    if (c.eax == 0) goto loc_0028E98A;  // 0028E97F jz 0x0028E98A
    CallAt(c, 0x0001D830, 0x0028E986);  // 0028E981 call 0x0001D830
    W32(c.esp + 0x14u, c.eax);  // 0028E986 mov [esp+0x14], eax
loc_0028E98A:
    c.edx = c.esp + 0x14u;  // 0028E98A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0028E98E push edx
    Push(c, c.edi);  // 0028E98F push edi
    CallAt(c, 0x000231F0, 0x0028E995);  // 0028E990 call 0x000231F0
    ua = c.eax;
    c.edi = Pop(c);  // 0028E997 pop edi
    if (ua == 0) goto loc_0028E9BC;  // 0028E998 jz 0x0028E9BC
    c.eax = R32(c.eax);  // 0028E99A mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028E9BC;  // 0028E99F jz 0x0028E9BC
    if (c.eax >= R32(c.esi + 0x10u)) {  // 0028E9A4 jb 0x0028E9A8
        c.eax = 0u;  // 0028E9A6 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 0028E9A8 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 8 + 0x4u;  // 0028E9AB lea ecx, [ecx+eax*8+0x04]
    if (c.ecx == 0) goto loc_0028E9BC;  // 0028E9B1 jz 0x0028E9BC
    c.eax = R32(c.ecx);  // 0028E9B3 mov eax, [ecx]
    c.esi = Pop(c);  // 0028E9B5 pop esi
    W32(c.ecx, c.ebp);  // 0028E9B6 mov [ecx], ebp
    c.ebp = Pop(c);  // 0028E9B8 pop ebp
    return Ret(c, 0x8);  // 0028E9B9 ret 0x08
loc_0028E9BC:
    c.esi = Pop(c);  // 0028E9BC pop esi
    c.eax = 0u;  // 0028E9BD xor eax, eax
    c.ebp = Pop(c);  // 0028E9BF pop ebp
    return Ret(c, 0x8);  // 0028E9C0 ret 0x08
}

// Stream_RelocateRawPack (0028E9D0): the pack (esi): table (+0x14) relocated, its +8 set and stored in +0x58 of the
// first argument (ret 8) (in: ESI)
void Stream_RelocateRawPack(X86Context& c) {
    c.ecx = R32(c.esi + 0x14u);  // 0028E9D0 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.esi;  // 0028E9D3 add ecx, esi
    Push(c, c.esi);  // 0028E9D5 push esi
    W32(c.esi + 0x14u, c.ecx);  // 0028E9D6 mov [esi+0x14], ecx
    CallAt(c, 0x00055B00, 0x0028E9DE);  // 0028E9D9 call 0x00055B00
    c.eax = R32(c.esp + 0x8u);  // 0028E9DE mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0028E9E2 mov ecx, [esp+0x04]
    W32(c.esi + 0x8u, c.eax);  // 0028E9E6 mov [esi+0x08], eax
    W32(c.ecx + 0x58u, c.esi);  // 0028E9E9 mov [ecx+0x58], esi
    return Ret(c, 0x8);  // 0028E9EC ret 0x08
}

// Stream_RelocateZonePack (0028E9F0): the pack (esi): table (+0xE8) relocated and stored in slot (second argument)
// of the first (ret 8) (in: ESI)
void Stream_RelocateZonePack(X86Context& c) {
    c.ecx = R32(c.esi + 0xE8u);  // 0028E9F0 mov ecx, [esi+0xE8]
    c.ecx = c.ecx + c.esi;  // 0028E9F6 add ecx, esi
    Push(c, c.esi);  // 0028E9F8 push esi
    W32(c.esi + 0xE8u, c.ecx);  // 0028E9F9 mov [esi+0xE8], ecx
    CallAt(c, 0x00055B00, 0x0028EA04);  // 0028E9FF call 0x00055B00
    c.eax = R32(c.esp + 0x4u);  // 0028EA04 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 0028EA08 mov ecx, [esp+0x08]
    W32(c.eax + c.ecx * 4 + 0x5Cu, c.esi);  // 0028EA0C mov [eax+ecx*4+0x5C], esi
    return Ret(c, 0x8);  // 0028EA10 ret 0x08
}

// Stream_FindZoneRawFile (0028EA20)
// Stream_FindZoneRawFile: a raw file of the pak's zone (the zone's record at pak +0x5c + 4 * zone) found by its
// name's hash (0x0001d830 of the name, 0 for no name) in the zone's file map (+0xd8, found by 0x000231f0): its data
// and size (the record's first two words, the record at +0xe4 + 8 * index + 4, index 0 when out of range +0xe0) into
// *data and *size; false (al 0) for none. The hash is kept in the pushed ecx slot, which the game pops back into ecx
void Stream_FindZoneRawFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028EA20 push ecx
    ua = c.ecx; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0028EA24 push esi
    if (ua == ub) goto loc_0028EA96;  // 0028EA25 jz 0x0028EA96
    c.esi = R32(c.edx + c.ecx * 4 + 0x5Cu);  // 0028EA27 mov esi, [edx+ecx*4+0x5C]
    if (c.esi == 0) goto loc_0028EA96;  // 0028EA2D jz 0x0028EA96
    ua = c.eax;
    Push(c, c.edi);  // 0028EA31 push edi
    W32(c.esp + 0x8u, 0x0u);  // 0028EA32 mov dword ptr [esp+0x08], 0x00
    c.edi = c.esi + 0xD8u;  // 0028EA3A lea edi, [esi+0xD8]
    if (ua != 0) {  // 0028EA40 jz 0x0028EA4B
        CallAt(c, 0x0001D830, 0x0028EA47);  // 0028EA42 call 0x0001D830
        W32(c.esp + 0x8u, c.eax);  // 0028EA47 mov [esp+0x08], eax
    }
    c.eax = c.esp + 0x8u;  // 0028EA4B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0028EA4F push eax
    Push(c, c.edi);  // 0028EA50 push edi
    CallAt(c, 0x000231F0, 0x0028EA56);  // 0028EA51 call 0x000231F0
    ua = c.eax;
    c.edi = Pop(c);  // 0028EA58 pop edi
    if (ua == 0) goto loc_0028EA96;  // 0028EA59 jz 0x0028EA96
    c.eax = R32(c.eax);  // 0028EA5B mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028EA96;  // 0028EA60 jz 0x0028EA96
    if (c.eax >= R32(c.esi + 0xE0u)) {  // 0028EA68 jb 0x0028EA6C
        c.eax = 0u;  // 0028EA6A xor eax, eax
    }
    c.ecx = R32(c.esi + 0xE4u);  // 0028EA6C mov ecx, [esi+0xE4]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 0028EA72 lea eax, [ecx+eax*8+0x04]
    if (c.eax == 0) goto loc_0028EA96;  // 0028EA78 jz 0x0028EA96
    c.edx = R32(c.eax);  // 0028EA7A mov edx, [eax]
    c.ecx = R32(c.edx);  // 0028EA7C mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 0028EA7E mov edx, [esp+0x0C]
    W32(c.edx, c.ecx);  // 0028EA82 mov [edx], ecx
    c.eax = R32(c.eax);  // 0028EA84 mov eax, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0028EA86 mov ecx, [eax+0x04]
    c.edx = R32(c.esp + 0x10u);  // 0028EA89 mov edx, [esp+0x10]
    W32(c.edx, c.ecx);  // 0028EA8D mov [edx], ecx
    SetLow8(c.eax, 0x1u);  // 0028EA8F mov al, 0x01
    c.esi = Pop(c);  // 0028EA91 pop esi
    c.ecx = Pop(c);  // 0028EA92 pop ecx
    return Ret(c, 0x8);  // 0028EA93 ret 0x08
loc_0028EA96:
    SetLow8(c.eax, 0u);  // 0028EA96 xor al, al
    c.esi = Pop(c);  // 0028EA98 pop esi
    c.ecx = Pop(c);  // 0028EA99 pop ecx
    return Ret(c, 0x8);  // 0028EA9A ret 0x08
}

// Stream_AddZoneRawFile (0028EAA0): a raw file record {data, size} made (from the zone's memory context, else an
// aligned heap block) and stored under the hash of the name's base name; returns the entry's value address (ret 0xC)
// (in: ECX)
void Stream_AddZoneRawFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0028EAA0 push ebp
    c.ebp = c.esp;  // 0028EAA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0028EAA3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x104u;  // 0028EAA6 sub esp, 0x104
    Push(c, c.ebx);  // 0028EAAC push ebx
    Push(c, c.esi);  // 0028EAAD push esi
    Push(c, c.edi);  // 0028EAAE push edi
    Push(c, c.eax);  // 0028EAAF push eax
    c.ebx = c.ecx;  // 0028EAB0 mov ebx, ecx
    Push(c, 0x7Fu);  // 0028EAB2 push 0x7F
    c.ecx = c.esp + 0x14u;  // 0028EAB4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0028EAB8 push ecx
    c.edx = c.esp + 0x1Cu;  // 0028EAB9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0028EABD push edx
    CallAt(c, 0x000442E0, 0x0028EAC3);  // 0028EABE call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 0028EAC3 mov al, byte ptr [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0028EAC7 add esp, 0x10
    W8(c.esp + 0x8Fu, uint8_t((c.eax & 0xFF)));  // 0028EACA mov byte ptr [esp+0x8F], al
    Push(c, 0x1u);  // 0028EAD1 push 0x01
    c.esi = c.esp + 0x94u;  // 0028EAD3 lea esi, [esp+0x94]
    c.eax = c.esp + 0x14u;  // 0028EADA lea eax, [esp+0x14]
    CallAt(c, 0x0001F040, 0x0028EAE3);  // 0028EADE call 0x0001F040
    ua = c.ebx; ub = 0xFFFFFFFFu;
    c.ecx = 0x20u;  // 0028EAE6 mov ecx, 0x20
    c.esi = c.eax;  // 0028EAEB mov esi, eax
    c.edi = c.esp + 0x10u;  // 0028EAED lea edi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 0028EAF1 rep movsd
    if (ua == ub) goto loc_0028EB19;  // 0028EAF3 jz 0x0028EB19
    if (int32_t(c.ebx) < 0) goto loc_0028EB0A;  // 0028EAF7 jl 0x0028EB0A
    if (int32_t(c.ebx) >= int32_t(0x63u)) goto loc_0028EB0A;  // 0028EAFC jnl 0x0028EB0A
    c.ecx = R32(0x95F638u);  // 0028EAFE mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.ebx * 4 + 0x38u);  // 0028EB04 mov ecx, [ecx+ebx*4+0x38]
    goto loc_0028EB0C;  // 0028EB08 jmp 0x0028EB0C
loc_0028EB0A:
    c.ecx = 0u;  // 0028EB0A xor ecx, ecx
loc_0028EB0C:
    Push(c, 0x8u);  // 0028EB0C push 0x08
    Push(c, 0x10u);  // 0028EB0E push 0x10
    CallAt(c, 0x0028C0F0, 0x0028EB15);  // 0028EB10 call 0x0028C0F0
    if (c.eax != 0) goto loc_0028EB25;  // 0028EB17 jnz 0x0028EB25
loc_0028EB19:
    Push(c, 0x8u);  // 0028EB19 push 0x08
    Push(c, 0x10u);  // 0028EB1B push 0x10
    CallAt(c, 0x00042C50, 0x0028EB22);  // 0028EB1D call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0028EB22 add esp, 0x08
loc_0028EB25:
    c.edx = R32(c.ebp + 0xCu);  // 0028EB25 mov edx, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x8u);  // 0028EB28 mov ecx, [ebp+0x08]
    c.esi = c.eax;  // 0028EB2B mov esi, eax
    c.eax = R32(c.ebp + 0x10u);  // 0028EB2D mov eax, [ebp+0x10]
    W32(c.esi + 0x4u, c.eax);  // 0028EB30 mov [esi+0x04], eax
    W32(c.esi, c.edx);  // 0028EB33 mov [esi], edx
    c.edi = R32(c.ecx + c.ebx * 4 + 0x5Cu);  // 0028EB35 mov edi, [ecx+ebx*4+0x5C]
    c.eax = c.esp + 0x10u;  // 0028EB39 lea eax, [esp+0x10]
    c.ebx = c.edi + 0xD8u;  // 0028EB3D lea ebx, [edi+0xD8]
    CallAt(c, 0x0001D830, 0x0028EB48);  // 0028EB43 call 0x0001D830
    c.edx = c.esp + 0xCu;  // 0028EB48 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0028EB4C push edx
    Push(c, c.ebx);  // 0028EB4D push ebx
    W32(c.esp + 0x14u, c.eax);  // 0028EB4E mov [esp+0x14], eax
    CallAt(c, 0x000231F0, 0x0028EB57);  // 0028EB52 call 0x000231F0
    if (c.eax != 0) {  // 0028EB59 jz 0x0028EB62
        c.eax = R32(c.eax);  // 0028EB5B mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_0028EB6F;  // 0028EB60 jnz 0x0028EB6F
    }
    c.eax = 0u;  // 0028EB62 xor eax, eax
    W32(c.eax, c.esi);  // 0028EB64 mov [eax], esi
    c.edi = Pop(c);  // 0028EB66 pop edi
    c.esi = Pop(c);  // 0028EB67 pop esi
    c.ebx = Pop(c);  // 0028EB68 pop ebx
    c.esp = c.ebp;  // 0028EB69 mov esp, ebp
    c.ebp = Pop(c);  // 0028EB6B pop ebp
    return Ret(c, 0xC);  // 0028EB6C ret 0x0C
loc_0028EB6F:
    if (c.eax >= R32(c.edi + 0xE0u)) {  // 0028EB75 jb 0x0028EB79
        c.eax = 0u;  // 0028EB77 xor eax, eax
    }
    c.ecx = R32(c.edi + 0xE4u);  // 0028EB79 mov ecx, [edi+0xE4]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 0028EB7F lea eax, [ecx+eax*8+0x04]
    c.edi = Pop(c);  // 0028EB83 pop edi
    W32(c.eax, c.esi);  // 0028EB84 mov [eax], esi
    c.esi = Pop(c);  // 0028EB86 pop esi
    c.ebx = Pop(c);  // 0028EB87 pop ebx
    c.esp = c.ebp;  // 0028EB88 mov esp, ebp
    c.ebp = Pop(c);  // 0028EB8A pop ebp
    return Ret(c, 0xC);  // 0028EB8B ret 0x0C
}

// Stream_FindZoneRawFileGlobal (0028ED60): Stream_FindZoneRawFile on the resource manager
void Stream_FindZoneRawFileGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);  // 0028ED60 mov edx, [0x0095F630]
    Push(c, c.eax);  // 0028ED66 push eax
    c.eax = R32(c.esp + 0x8u);  // 0028ED67 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0028ED6B push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0028ED6C mov ecx, [esp+0x10]
    CallAt(c, 0x0028EA20, 0x0028ED75);  // 0028ED70 call 0x0028EA20
    return Ret(c);  // 0028ED75 ret
}

// Stream_AddZoneRawFileGlobal (0028ED80): Stream_AddZoneRawFile on the resource manager
void Stream_AddZoneRawFileGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);  // 0028ED80 mov edx, [0x0095F630]
    Push(c, c.eax);  // 0028ED86 push eax
    c.eax = R32(c.esp + 0x8u);  // 0028ED87 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0028ED8B push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0028ED8C mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0028ED90 push edx
    CallAt(c, 0x0028EAA0, 0x0028ED96);  // 0028ED91 call 0x0028EAA0
    return Ret(c);  // 0028ED96 ret
}

// Stream_RelocateRawPackGlobal (0028EDA0): as Stream_RelocateRawPack into the resource manager (in: ESI)
void Stream_RelocateRawPackGlobal(X86Context& c) {
    c.ecx = R32(c.esi + 0x14u);  // 0028EDA0 mov ecx, [esi+0x14]
    Push(c, c.edi);  // 0028EDA3 push edi
    c.edi = R32(0x95F630u);  // 0028EDA4 mov edi, [0x0095F630]
    c.ecx = c.ecx + c.esi;  // 0028EDAA add ecx, esi
    Push(c, c.esi);  // 0028EDAC push esi
    W32(c.esi + 0x14u, c.ecx);  // 0028EDAD mov [esi+0x14], ecx
    CallAt(c, 0x00055B00, 0x0028EDB5);  // 0028EDB0 call 0x00055B00
    c.eax = R32(c.esp + 0x8u);  // 0028EDB5 mov eax, [esp+0x08]
    W32(c.esi + 0x8u, c.eax);  // 0028EDB9 mov [esi+0x08], eax
    W32(c.edi + 0x58u, c.esi);  // 0028EDBC mov [edi+0x58], esi
    c.edi = Pop(c);  // 0028EDBF pop edi
    return Ret(c);  // 0028EDC0 ret
}

// Stream_RelocateZonePackGlobal (0028EDD0): as Stream_RelocateZonePack into the resource manager (in: ESI)
void Stream_RelocateZonePackGlobal(X86Context& c) {
    c.ecx = R32(c.esi + 0xE8u);  // 0028EDD0 mov ecx, [esi+0xE8]
    Push(c, c.edi);  // 0028EDD6 push edi
    c.edi = R32(0x95F630u);  // 0028EDD7 mov edi, [0x0095F630]
    c.ecx = c.ecx + c.esi;  // 0028EDDD add ecx, esi
    Push(c, c.esi);  // 0028EDDF push esi
    W32(c.esi + 0xE8u, c.ecx);  // 0028EDE0 mov [esi+0xE8], ecx
    CallAt(c, 0x00055B00, 0x0028EDEB);  // 0028EDE6 call 0x00055B00
    c.eax = R32(c.esp + 0x8u);  // 0028EDEB mov eax, [esp+0x08]
    W32(c.edi + c.eax * 4 + 0x5Cu, c.esi);  // 0028EDEF mov [edi+eax*4+0x5C], esi
    c.edi = Pop(c);  // 0028EDF3 pop edi
    return Ret(c);  // 0028EDF4 ret
}

// Stream_LoadStb (0028EE00): a string table (.stb) loaded from the stream
void Stream_LoadStb(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0028EE00 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x8u);  // 0028EE04 mov ecx, [esp+0x08]
    c.edx = R32(0x95F5D8u);  // 0028EE08 mov edx, [0x0095F5D8]
    Push(c, c.eax);  // 0028EE0E push eax
    Push(c, c.ecx);  // 0028EE0F push ecx
    Push(c, c.edx);  // 0028EE10 push edx
    CallAt(c, 0x002963F0, 0x0028EE16);  // 0028EE11 call 0x002963F0
    return Ret(c);  // 0028EE16 ret
}

// Stream_LoadTabled (0028EE20)
// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled(X86Context& c) {
    Push(c, c.esi);  // 0028EE20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028EE21 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x18u);  // 0028EE25 mov ecx, [esi+0x18]
    Push(c, c.edi);  // 0028EE28 push edi
    c.edi = R32(0x95F5A8u);  // 0028EE29 mov edi, [0x0095F5A8]
    c.ecx = c.ecx + c.esi;  // 0028EE2F add ecx, esi
    Push(c, c.esi);  // 0028EE31 push esi
    W32(c.esi + 0x18u, c.ecx);  // 0028EE32 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x0028EE3A);  // 0028EE35 call 0x00055B00
    c.eax = R32(c.esp + 0x18u);  // 0028EE3A mov eax, [esp+0x18]
    W32(c.edi + c.eax * 4 + 0x4u, c.esi);  // 0028EE3E mov [edi+eax*4+0x04], esi
    c.edi = Pop(c);  // 0028EE42 pop edi
    c.esi = Pop(c);  // 0028EE43 pop esi
    return Ret(c);  // 0028EE44 ret
}

// Stream_LoadIb (0028EE50)
// Stream_LoadIb: an index buffer (pointer table at +0xe8) put in the texture manager's slot +0x5c. eax the slot
void Stream_LoadIb(X86Context& c) {
    Push(c, c.esi);  // 0028EE50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028EE51 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0xE8u);  // 0028EE55 mov ecx, [esi+0xE8]
    Push(c, c.edi);  // 0028EE5B push edi
    c.edi = R32(0x95F630u);  // 0028EE5C mov edi, [0x0095F630]
    c.ecx = c.ecx + c.esi;  // 0028EE62 add ecx, esi
    Push(c, c.esi);  // 0028EE64 push esi
    W32(c.esi + 0xE8u, c.ecx);  // 0028EE65 mov [esi+0xE8], ecx
    CallAt(c, 0x00055B00, 0x0028EE70);  // 0028EE6B call 0x00055B00
    c.eax = R32(c.esp + 0x18u);  // 0028EE70 mov eax, [esp+0x18]
    W32(c.edi + c.eax * 4 + 0x5Cu, c.esi);  // 0028EE74 mov [edi+eax*4+0x5C], esi
    c.edi = Pop(c);  // 0028EE78 pop edi
    c.esi = Pop(c);  // 0028EE79 pop esi
    return Ret(c);  // 0028EE7A ret
}

// Stream_LoadBmips (0028EE80)
// Stream_LoadBmips: the mip bank (pointer table at +0x14) given its slot (+8) and made the texture manager's
// (+0x58). eax the slot
void Stream_LoadBmips(X86Context& c) {
    Push(c, c.esi);  // 0028EE80 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028EE81 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x14u);  // 0028EE85 mov ecx, [esi+0x14]
    Push(c, c.edi);  // 0028EE88 push edi
    c.edi = R32(0x95F630u);  // 0028EE89 mov edi, [0x0095F630]
    c.ecx = c.ecx + c.esi;  // 0028EE8F add ecx, esi
    Push(c, c.esi);  // 0028EE91 push esi
    W32(c.esi + 0x14u, c.ecx);  // 0028EE92 mov [esi+0x14], ecx
    CallAt(c, 0x00055B00, 0x0028EE9A);  // 0028EE95 call 0x00055B00
    c.eax = R32(c.esp + 0x18u);  // 0028EE9A mov eax, [esp+0x18]
    W32(c.esi + 0x8u, c.eax);  // 0028EE9E mov [esi+0x08], eax
    W32(c.edi + 0x58u, c.esi);  // 0028EEA1 mov [edi+0x58], esi
    c.edi = Pop(c);  // 0028EEA4 pop edi
    c.esi = Pop(c);  // 0028EEA5 pop esi
    return Ret(c);  // 0028EEA6 ret
}

// Stream_HashFileName (0028EEB0)
// Stream_HashFileName: the zone key of a file name (0x20 bytes into key): the name copied into a 0x200-byte string
// (at most 0x1fe characters, its length kept in the string's last word), its base name taken, and the key made from
// that; the game's frame from the entry esp. Returns key
void Stream_HashFileName(X86Context& c) {
    c.esp = c.esp - 0x424u;  // 0028EEB0 sub esp, 0x424
    Push(c, c.esi);  // 0028EEB6 push esi
    Push(c, c.eax);  // 0028EEB7 push eax
    Push(c, 0x1FEu);  // 0028EEB8 push 0x1FE
    c.ecx = c.esp + 0xCu;  // 0028EEBD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0028EEC1 push ecx
    c.edx = c.esp + 0x34u;  // 0028EEC2 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0028EEC6 push edx
    CallAt(c, 0x000442E0, 0x0028EECC);  // 0028EEC7 call 0x000442E0
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x14u)));  // 0028EECC mov ax, word ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0028EED1 add esp, 0x10
    W16(c.esp + 0x226u, uint16_t((c.eax & 0xFFFF)));  // 0028EED4 mov word ptr [esp+0x226], ax
    Push(c, 0x1u);  // 0028EEDC push 0x01
    c.esi = c.esp + 0x22Cu;  // 0028EEDE lea esi, [esp+0x22C]
    c.eax = c.esp + 0x2Cu;  // 0028EEE5 lea eax, [esp+0x2C]
    CallAt(c, 0x00025330, 0x0028EEEE);  // 0028EEE9 call 0x00025330
    Push(c, c.eax);  // 0028EEEE push eax
    c.ecx = c.esp + 0xCu;  // 0028EEEF lea ecx, [esp+0x0C]
    CallAt(c, 0x00011060, 0x0028EEF8);  // 0028EEF3 call 0x00011060
    c.ecx = R32(c.esp + 0x8u);  // 0028EEF8 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 0028EEFC mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 0028EF00 mov eax, [esp+0x10]
    W32(c.edi, c.ecx);  // 0028EF04 mov [edi], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0028EF06 mov ecx, [esp+0x14]
    W32(c.edi + 0x4u, c.edx);  // 0028EF0A mov [edi+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 0028EF0D mov edx, [esp+0x18]
    W32(c.edi + 0x8u, c.eax);  // 0028EF11 mov [edi+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0028EF14 mov eax, [esp+0x1C]
    W32(c.edi + 0xCu, c.ecx);  // 0028EF18 mov [edi+0x0C], ecx
    c.ecx = R32(c.esp + 0x20u);  // 0028EF1B mov ecx, [esp+0x20]
    W32(c.edi + 0x10u, c.edx);  // 0028EF1F mov [edi+0x10], edx
    c.edx = R32(c.esp + 0x24u);  // 0028EF22 mov edx, [esp+0x24]
    W32(c.edi + 0x14u, c.eax);  // 0028EF26 mov [edi+0x14], eax
    W32(c.edi + 0x18u, c.ecx);  // 0028EF29 mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.edx);  // 0028EF2C mov [edi+0x1C], edx
    c.eax = c.edi;  // 0028EF2F mov eax, edi
    c.esi = Pop(c);  // 0028EF31 pop esi
    c.esp = c.esp + 0x424u;  // 0028EF32 add esp, 0x424
    return Ret(c);  // 0028EF38 ret
}

// StreamRequest_Abort (0028F480): a loading request (esi, +0xDC 1) cancelled (StreamRequest_Cancel) and marked done
// (+0xDC 2) and aborted (+0xE0 4) (in: ESI)
void StreamRequest_Abort(X86Context& c) {
    if (R32(c.esi + 0xDCu) == 0x1u) {  // 0028F487 jnz 0x0028F48F
        Push(c, c.esi);  // 0028F489 push esi
        CallAt(c, 0x0028F2F0, 0x0028F48F);  // 0028F48A call 0x0028F2F0
    }
    W32(c.esi + 0xDCu, 0x2u);  // 0028F48F mov dword ptr [esi+0xDC], 0x02
    W32(c.esi + 0xE0u, 0x4u);  // 0028F499 mov dword ptr [esi+0xE0], 0x04
    return Ret(c);  // 0028F4A3 ret
}

// Stream_InitSmallHeaps (0028F4B0): the small heaps 0x95F624 (0xE4-byte blocks, 12 a page) and the heap header pool
// 0x95F628 (0x494-byte headers, 16 a page) set up over Z_Malloc'd objects (0 when that fails)
void Stream_InitSmallHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 0028F4B0 sub esp, 0xC4
    Push(c, c.ebx);  // 0028F4B6 push ebx
    Push(c, c.esi);  // 0028F4B7 push esi
    Push(c, c.edi);  // 0028F4B8 push edi
    c.edi = 0u;  // 0028F4B9 xor edi, edi
    W32(c.esp + 0xCu, c.edi);  // 0028F4BB mov [esp+0x0C], edi
    c.eax = c.esp + 0x18u;  // 0028F4BF lea eax, [esp+0x18]
    c.ecx = 0x10u;  // 0028F4C3 mov ecx, 0x10
    c.ebx = 0x4u;  // 0028F4C8 mov ebx, 0x04
    // 0028F4CD lea ecx, [ecx] (filler)
loc_0028F4D0:
    W32(c.eax - 0x8u, c.edi);  // 0028F4D0 mov [eax-0x08], edi
    W32(c.eax - 0x4u, c.ebx);  // 0028F4D3 mov [eax-0x04], ebx
    W32(c.eax, c.edi);  // 0028F4D6 mov [eax], edi
    c.eax = c.eax + 0xCu;  // 0028F4D8 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0028F4DB dec ecx
    if (c.ecx != 0) goto loc_0028F4D0;  // 0028F4DC jnz 0x0028F4D0
    c.eax = R32(c.esp + 0xCu);  // 0028F4DE mov eax, [esp+0x0C]
    ua = c.eax; ub = 0x10u;
    c.ecx = 0xE4u;  // 0028F4E5 mov ecx, 0xE4
    c.edx = c.ebx;  // 0028F4EA mov edx, ebx
    c.esi = 0xCu;  // 0028F4EC mov esi, 0x0C
    if (int32_t(ua) < int32_t(ub)) {  // 0028F4F1 jnl 0x0028F506
        c.eax = c.eax + c.eax * 2;  // 0028F4F3 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x10u;  // 0028F4F6 lea eax, [esp+eax*4+0x10]
        W32(c.eax, c.ecx);  // 0028F4FA mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0028F4FC mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 0028F4FF mov [eax+0x08], esi
        W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);  // 0028F502 inc [esp+0x0C]
    }
    Push(c, 0x3Cu);  // 0028F506 push 0x3C
    CallAt(c, 0x00042C10, 0x0028F50D);  // 0028F508 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0028F50D add esp, 0x04
    if (c.eax != c.edi) {  // 0028F512 jz 0x0028F52A
        Push(c, c.edi);  // 0028F514 push edi
        Push(c, 0x1u);  // 0028F515 push 0x01
        c.ecx = c.esp + 0x14u;  // 0028F517 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0028F51B push ecx
        c.ecx = c.eax;  // 0028F51C mov ecx, eax
        CallAt(c, 0x00044770, 0x0028F523);  // 0028F51E call 0x00044770
        W32(0x95F624u, c.eax);  // 0028F523 mov [0x0095F624], eax
        goto loc_0028F530;  // 0028F528 jmp 0x0028F530
    }
    W32(0x95F624u, c.edi);  // 0028F52A mov [0x0095F624], edi
loc_0028F530:
    W32(c.esp + 0xCu, c.edi);  // 0028F530 mov [esp+0x0C], edi
    c.eax = c.esp + 0x18u;  // 0028F534 lea eax, [esp+0x18]
    c.ecx = 0x10u;  // 0028F538 mov ecx, 0x10
    // 0028F53D lea ecx, [ecx] (filler)
loc_0028F540:
    W32(c.eax - 0x8u, c.edi);  // 0028F540 mov [eax-0x08], edi
    W32(c.eax - 0x4u, c.ebx);  // 0028F543 mov [eax-0x04], ebx
    W32(c.eax, c.edi);  // 0028F546 mov [eax], edi
    c.eax = c.eax + 0xCu;  // 0028F548 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0028F54B dec ecx
    if (c.ecx != 0) goto loc_0028F540;  // 0028F54C jnz 0x0028F540
    c.eax = R32(c.esp + 0xCu);  // 0028F54E mov eax, [esp+0x0C]
    c.esi = 0x10u;  // 0028F552 mov esi, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = 0x494u;  // 0028F559 mov ecx, 0x494
    c.edx = c.ebx;  // 0028F55E mov edx, ebx
    if (int32_t(ua) < int32_t(ub)) {  // 0028F560 jnl 0x0028F575
        c.eax = c.eax + c.eax * 2;  // 0028F562 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x10u;  // 0028F565 lea eax, [esp+eax*4+0x10]
        W32(c.eax, c.ecx);  // 0028F569 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0028F56B mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 0028F56E mov [eax+0x08], esi
        W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);  // 0028F571 inc [esp+0x0C]
    }
    Push(c, 0x3Cu);  // 0028F575 push 0x3C
    CallAt(c, 0x00042C10, 0x0028F57C);  // 0028F577 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0028F57C add esp, 0x04
    if (c.eax != c.edi) {  // 0028F581 jz 0x0028F5A1
        Push(c, c.edi);  // 0028F583 push edi
        Push(c, 0x1u);  // 0028F584 push 0x01
        c.ecx = c.esp + 0x14u;  // 0028F586 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0028F58A push ecx
        c.ecx = c.eax;  // 0028F58B mov ecx, eax
        CallAt(c, 0x00044770, 0x0028F592);  // 0028F58D call 0x00044770
        c.edi = Pop(c);  // 0028F592 pop edi
        c.esi = Pop(c);  // 0028F593 pop esi
        W32(0x95F628u, c.eax);  // 0028F594 mov [0x0095F628], eax
        c.ebx = Pop(c);  // 0028F599 pop ebx
        c.esp = c.esp + 0xC4u;  // 0028F59A add esp, 0xC4
        return Ret(c);  // 0028F5A0 ret
    }
    W32(0x95F628u, c.edi);  // 0028F5A1 mov [0x0095F628], edi
    c.edi = Pop(c);  // 0028F5A7 pop edi
    c.esi = Pop(c);  // 0028F5A8 pop esi
    c.ebx = Pop(c);  // 0028F5A9 pop ebx
    c.esp = c.esp + 0xC4u;  // 0028F5AA add esp, 0xC4
    return Ret(c);  // 0028F5B0 ret
}

// ZoneGraph_Init (0028F620)
// ZoneGraph_Init: the zone graph registered, its 0x63 slots cleared, its vtable, its two -1/0 pairs at +0x1c4, its
// frame function added while the list has room, its list head at +0x190 cleared, and its console command added.
// Returns the graph; ecx and edx as Cmd_AddCommand leaves them
void ZoneGraph_Init(X86Context& c) {
    W32(c.esi, 0x838220u);  // 0028F620 mov dword ptr [esi], 0x838220
    c.eax = R32(0x9719F8u);  // 0028F626 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 0028F62E jnl 0x0028F63D
        W32(c.eax * 4 + 0x9719FCu, c.esi);  // 0028F630 mov [eax*4+0x9719FC], esi
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0028F637 inc [0x009719F8]
    }
    c.eax = 0u;  // 0028F63D xor eax, eax
    Push(c, c.edi);  // 0028F63F push edi
    c.edi = c.esi + 0x4u;  // 0028F640 lea edi, [esi+0x04]
    c.ecx = 0x63u;  // 0028F643 mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 0028F648 rep stosd
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 0028F64A or ecx, 0xFFFFFFFF
    W32(c.esi, 0x838214u);  // 0028F64D mov dword ptr [esi], 0x838214
    W32(c.esi + 0x1C4u, c.ecx);  // 0028F653 mov [esi+0x1C4], ecx
    W32(c.esi + 0x1C8u, c.eax);  // 0028F659 mov [esi+0x1C8], eax
    W32(c.esi + 0x1CCu, c.ecx);  // 0028F65F mov [esi+0x1CC], ecx
    W32(c.esi + 0x1D0u, c.eax);  // 0028F665 mov [esi+0x1D0], eax
    c.eax = R32(0x988780u);  // 0028F66B mov eax, [0x00988780]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 0028F673 jnl 0x0028F686
        W32(c.eax * 4 + 0x988784u, 0x1B9A0u);  // 0028F675 mov dword ptr [eax*4+0x988784], 0x1B9A0
        W32(0x988780u, R32(0x988780u) + 1u);  // 0028F680 inc [0x00988780]
    }
    c.eax = c.esi + 0x190u;  // 0028F686 lea eax, [esi+0x190]
    c.ecx = 0u;  // 0028F68C xor ecx, ecx
    c.edx = c.eax;  // 0028F68E mov edx, eax
    W32(c.edx, c.ecx);  // 0028F690 mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 0028F692 mov [edx+0x04], ecx
    c.edi = R32(c.eax);  // 0028F695 mov edi, [eax]
    Push(c, 0x28C430u);  // 0028F697 push 0x28C430
    c.edi = c.edi & 0xFFFFFFFEu;  // 0028F69C and edi, 0xFFFFFFFE
    Push(c, 0x838320u);  // 0028F69F push 0x838320
    W32(c.eax, c.edi);  // 0028F6A4 mov [eax], edi
    CallAt(c, 0x002BA5C0, 0x0028F6AB);  // 0028F6A6 call 0x002BA5C0
    c.esp = c.esp + 0x8u;  // 0028F6AB add esp, 0x08
    c.eax = c.esi;  // 0028F6AE mov eax, esi
    c.edi = Pop(c);  // 0028F6B0 pop edi
    return Ret(c);  // 0028F6B1 ret
}

// MemContext_Push (0028F6C0)
// MemContext_Push: an id pushed on a memory context's stack (+0x378, count +0x374, 0x80 at most) after a -1 mark;
// an id not already on the stack, when the context has zones (+0x18), makes the id's zone record current instead
// (0x0028e550 finds it, 0x0028bc50 activates it); returns what the game leaves in eax
void MemContext_Push(X86Context& c) {
    c.eax = R32(c.esi + 0x374u);  // 0028F6C0 mov eax, [esi+0x374]
    if (int32_t(c.eax) < int32_t(0x80u)) {  // 0028F6CB jnl 0x0028F6DE
        W32(c.esi + c.eax * 4 + 0x378u, 0xFFFFFFFFu);  // 0028F6CD mov dword ptr [esi+eax*4+0x378], 0xFFFFFFFF
        W32(c.esi + 0x374u, R32(c.esi + 0x374u) + 1u);  // 0028F6D8 inc [esi+0x374]
    }
    c.edx = R32(c.esi + 0x374u);  // 0028F6DE mov edx, [esi+0x374]
    c.eax = 0u;  // 0028F6E4 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_0028F6FC;  // 0028F6E8 jle 0x0028F6FC
    c.ecx = c.esi + 0x378u;  // 0028F6EA lea ecx, [esi+0x378]
loc_0028F6F0:
    if (R32(c.ecx) == c.edi) goto loc_0028F718;  // 0028F6F2 jz 0x0028F718
    c.eax = c.eax + 1u;  // 0028F6F4 inc eax
    c.ecx = c.ecx + 0x4u;  // 0028F6F5 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0028F6F0;  // 0028F6FA jl 0x0028F6F0
loc_0028F6FC:
    c.eax = R32(c.esi + 0x18u);  // 0028F6FC mov eax, [esi+0x18]
    if (c.eax == 0) goto loc_0028F718;  // 0028F701 jz 0x0028F718
    Push(c, c.edi);  // 0028F703 push edi
    c.ecx = c.esi;  // 0028F704 mov ecx, esi
    CallAt(c, 0x0028E550, 0x0028F70B);  // 0028F706 call 0x0028E550
    if (c.eax == 0) goto loc_0028F732;  // 0028F70D jz 0x0028F732
    Push(c, c.eax);  // 0028F70F push eax
    c.ecx = c.esi;  // 0028F710 mov ecx, esi
    CallAt(c, 0x0028BC50, 0x0028F717);  // 0028F712 call 0x0028BC50
    return Ret(c);  // 0028F717 ret
loc_0028F718:
    c.eax = R32(c.esi + 0x374u);  // 0028F718 mov eax, [esi+0x374]
    if (int32_t(c.eax) >= int32_t(0x80u)) goto loc_0028F732;  // 0028F723 jnl 0x0028F732
    W32(c.esi + c.eax * 4 + 0x378u, c.edi);  // 0028F725 mov [esi+eax*4+0x378], edi
    W32(c.esi + 0x374u, R32(c.esi + 0x374u) + 1u);  // 0028F72C inc [esi+0x374]
loc_0028F732:
    return Ret(c);  // 0028F732 ret
}

// Stream_CollectSearchZones_r (0028F850)
// Stream_CollectSearchZones_r: a zone id (stack) added to a list and its bit to a seen set, then the zones its
// context reaches: from the context's cached bit set (+0x44) the 99 ids not yet seen; without one, every child
// zone's (+0x20, count +0x1c; its id +0x28) zones collected into a local list and set, the set kept in a 16-byte
// block from the context's zone (+0x28) as the cache, and the local ids not yet seen added. ecx the system.
void Stream_CollectSearchZones_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x9Cu;  // 0028F850 sub esp, 0x9C
    c.edx = R32(c.esp + 0xA0u);  // 0028F856 mov edx, [esp+0xA0]
    ua = c.edx; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0028F860 push esi
    c.esi = c.ecx;  // 0028F861 mov esi, ecx
    W32(c.esp + 0x18u, c.esi);  // 0028F863 mov [esp+0x18], esi
    if (ua == ub) goto loc_0028FAB7;  // 0028F867 jz 0x0028FAB7
    Push(c, c.ebx);  // 0028F86D push ebx
    c.ebx = R32(c.esp + 0xACu);  // 0028F86E mov ebx, [esp+0xAC]
    c.eax = R32(c.ebx);  // 0028F875 mov eax, [ebx]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 0028F87A jnl 0x0028F882
        W32(c.ebx + c.eax * 4 + 0x4u, c.edx);  // 0028F87C mov [ebx+eax*4+0x04], edx
        W32(c.ebx, R32(c.ebx) + 1u);  // 0028F880 inc [ebx]
    }
    Push(c, c.ebp);  // 0028F882 push ebp
    c.ecx = c.edx;  // 0028F883 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028F885 and ecx, 0x1F
    c.ebp = 0x1u;  // 0028F888 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0028F88D shl ebp, cl
    c.eax = c.edx;  // 0028F88F mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028F891 sar eax, 0x05
    Push(c, c.edi);  // 0028F894 push edi
    c.edi = R32(c.esp + 0xB8u);  // 0028F895 mov edi, [esp+0xB8]
    W32(c.edi + c.eax * 4, R32(c.edi + c.eax * 4) | c.ebp);  // 0028F89C or [edi+eax*4], ebp
    c.eax = R32(c.esi + 0x18u);  // 0028F89F mov eax, [esi+0x18]
    c.ebp = 0u;  // 0028F8A2 xor ebp, ebp
    if (c.eax == c.ebp) goto loc_0028FAB4;  // 0028F8A6 jz 0x0028FAB4
    Push(c, c.edx);  // 0028F8AC push edx
    c.ecx = c.esi;  // 0028F8AD mov ecx, esi
    CallAt(c, 0x0028E550, 0x0028F8B4);  // 0028F8AF call 0x0028E550
    c.esi = c.eax;  // 0028F8B4 mov esi, eax
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x10u, c.esi);  // 0028F8B8 mov [esp+0x10], esi
    if (ua == ub) goto loc_0028FAB4;  // 0028F8BC jz 0x0028FAB4
    if (R32(c.esi + 0x44u) == c.ebp) goto loc_0028F996;  // 0028F8C5 jz 0x0028F996
    c.ebp = 0x2u;  // 0028F8CB mov ebp, 0x02
loc_0028F8D0:
    c.esi = c.ebp - 0x2u;  // 0028F8D0 lea esi, [ebp-0x02]
    c.ecx = c.esi;  // 0028F8D3 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028F8D5 and ecx, 0x1F
    c.edx = 0x1u;  // 0028F8D8 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028F8DD shl edx, cl
    c.ecx = R32(c.esp + 0x10u);  // 0028F8DF mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx + 0x44u);  // 0028F8E3 mov ecx, [ecx+0x44]
    c.eax = c.esi;  // 0028F8E6 mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028F8E8 sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4) & c.edx) == 0) goto loc_0028F909;  // 0028F8EE jz 0x0028F909
    c.ecx = R32(c.edi + c.eax * 4);  // 0028F8F0 mov ecx, [edi+eax*4]
    if ((c.edx & c.ecx) != 0) goto loc_0028F909;  // 0028F8F5 jnz 0x0028F909
    c.ecx = c.ecx | c.edx;  // 0028F8F7 or ecx, edx
    W32(c.edi + c.eax * 4, c.ecx);  // 0028F8F9 mov [edi+eax*4], ecx
    c.eax = R32(c.ebx);  // 0028F8FC mov eax, [ebx]
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0028F909;  // 0028F901 jnl 0x0028F909
    W32(c.ebx + c.eax * 4 + 0x4u, c.esi);  // 0028F903 mov [ebx+eax*4+0x04], esi
    W32(c.ebx, R32(c.ebx) + 1u);  // 0028F907 inc [ebx]
loc_0028F909:
    c.esi = c.ebp - 0x1u;  // 0028F909 lea esi, [ebp-0x01]
    c.ecx = c.esi;  // 0028F90C mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028F90E and ecx, 0x1F
    c.edx = 0x1u;  // 0028F911 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028F916 shl edx, cl
    c.ecx = R32(c.esp + 0x10u);  // 0028F918 mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx + 0x44u);  // 0028F91C mov ecx, [ecx+0x44]
    c.eax = c.esi;  // 0028F91F mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028F921 sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4) & c.edx) == 0) goto loc_0028F942;  // 0028F927 jz 0x0028F942
    c.ecx = R32(c.edi + c.eax * 4);  // 0028F929 mov ecx, [edi+eax*4]
    if ((c.edx & c.ecx) != 0) goto loc_0028F942;  // 0028F92E jnz 0x0028F942
    c.ecx = c.ecx | c.edx;  // 0028F930 or ecx, edx
    W32(c.edi + c.eax * 4, c.ecx);  // 0028F932 mov [edi+eax*4], ecx
    c.eax = R32(c.ebx);  // 0028F935 mov eax, [ebx]
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0028F942;  // 0028F93A jnl 0x0028F942
    W32(c.ebx + c.eax * 4 + 0x4u, c.esi);  // 0028F93C mov [ebx+eax*4+0x04], esi
    W32(c.ebx, R32(c.ebx) + 1u);  // 0028F940 inc [ebx]
loc_0028F942:
    c.ecx = c.ebp;  // 0028F942 mov ecx, ebp
    c.ecx = c.ecx & 0x1Fu;  // 0028F944 and ecx, 0x1F
    c.edx = 0x1u;  // 0028F947 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028F94C shl edx, cl
    c.ecx = R32(c.esp + 0x10u);  // 0028F94E mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx + 0x44u);  // 0028F952 mov ecx, [ecx+0x44]
    c.eax = c.ebp;  // 0028F955 mov eax, ebp
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028F957 sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4) & c.edx) == 0) goto loc_0028F97A;  // 0028F95D jz 0x0028F97A
    c.ecx = R32(c.edi + c.eax * 4);  // 0028F95F mov ecx, [edi+eax*4]
    if ((c.edx & c.ecx) != 0) goto loc_0028F97A;  // 0028F964 jnz 0x0028F97A
    c.esi = c.ecx;  // 0028F966 mov esi, ecx
    c.esi = c.esi | c.edx;  // 0028F968 or esi, edx
    W32(c.edi + c.eax * 4, c.esi);  // 0028F96A mov [edi+eax*4], esi
    c.eax = R32(c.ebx);  // 0028F96D mov eax, [ebx]
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0028F97A;  // 0028F972 jnl 0x0028F97A
    W32(c.ebx + c.eax * 4 + 0x4u, c.ebp);  // 0028F974 mov [ebx+eax*4+0x04], ebp
    W32(c.ebx, R32(c.ebx) + 1u);  // 0028F978 inc [ebx]
loc_0028F97A:
    c.ebp = c.ebp + 0x3u;  // 0028F97A add ebp, 0x03
    c.edx = c.ebp - 0x2u;  // 0028F97D lea edx, [ebp-0x02]
    if (int32_t(c.edx) < int32_t(0x63u)) goto loc_0028F8D0;  // 0028F983 jl 0x0028F8D0
    c.edi = Pop(c);  // 0028F989 pop edi
    c.ebp = Pop(c);  // 0028F98A pop ebp
    c.ebx = Pop(c);  // 0028F98B pop ebx
    c.esi = Pop(c);  // 0028F98C pop esi
    c.esp = c.esp + 0x9Cu;  // 0028F98D add esp, 0x9C
    return Ret(c, 0xC);  // 0028F993 ret 0x0C
loc_0028F996:
    c.eax = R32(c.esi + 0x1Cu);  // 0028F996 mov eax, [esi+0x1C]
    ua = c.eax;
    W32(c.esp + 0x20u, c.ebp);  // 0028F99B mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0028F99F mov [esp+0x1C], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0028F9A3 mov [esp+0x18], ebp
    W32(c.esp + 0x14u, c.ebp);  // 0028F9A7 mov [esp+0x14], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0028F9AB mov [esp+0x28], ebp
    if (int32_t(ua) == 0) goto loc_0028F9F6;  // 0028F9AF jbe 0x0028F9F6
loc_0028F9B1:
    ua = c.ebp; ub = R32(c.esi + 0x1Cu);
    c.eax = c.ebp;  // 0028F9B4 mov eax, ebp
    if (ua >= ub) {  // 0028F9B6 jb 0x0028F9BA
        c.eax = 0u;  // 0028F9B8 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x20u);  // 0028F9BA mov ecx, [esi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028F9BD mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x28u);  // 0028F9C0 mov eax, [edx+0x28]
    c.ecx = c.eax;  // 0028F9C3 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0028F9C5 and ecx, 0x1F
    c.edx = 0x1u;  // 0028F9C8 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028F9CD shl edx, cl
    c.ecx = c.eax;  // 0028F9CF mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028F9D1 sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x14u) & c.edx) == 0) {  // 0028F9D8 jnz 0x0028F9EE
        c.edx = c.esp + 0x14u;  // 0028F9DA lea edx, [esp+0x14]
        Push(c, c.edx);  // 0028F9DE push edx
        c.ecx = c.esp + 0x2Cu;  // 0028F9DF lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0028F9E3 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0028F9E4 mov ecx, [esp+0x2C]
        Push(c, c.eax);  // 0028F9E8 push eax
        CallAt(c, 0x0028F850, 0x0028F9EE);  // 0028F9E9 call 0x0028F850
    }
    c.eax = R32(c.esi + 0x1Cu);  // 0028F9EE mov eax, [esi+0x1C]
    c.ebp = c.ebp + 1u;  // 0028F9F1 inc ebp
    if (c.ebp < c.eax) goto loc_0028F9B1;  // 0028F9F4 jb 0x0028F9B1
loc_0028F9F6:
    c.esi = R32(c.esi + 0x28u);  // 0028F9F6 mov esi, [esi+0x28]
    if (c.esi == 0) goto loc_0028FA40;  // 0028F9FB jz 0x0028FA40
    c.eax = c.esi;  // 0028F9FD mov eax, esi
    c.esi = 0x10u;  // 0028F9FF mov esi, 0x10
    CallAt(c, 0x0001B960, 0x0028FA09);  // 0028FA04 call 0x0001B960
    c.ecx = 0u;  // 0028FA09 xor ecx, ecx
    if (c.eax != c.ecx) {  // 0028FA0D jz 0x0028FA1C
        W32(c.eax + 0xCu, c.ecx);  // 0028FA0F mov [eax+0x0C], ecx
        W32(c.eax + 0x8u, c.ecx);  // 0028FA12 mov [eax+0x08], ecx
        W32(c.eax + 0x4u, c.ecx);  // 0028FA15 mov [eax+0x04], ecx
        W32(c.eax, c.ecx);  // 0028FA18 mov [eax], ecx
        goto loc_0028FA1E;  // 0028FA1A jmp 0x0028FA1E
    }
    c.eax = 0u;  // 0028FA1C xor eax, eax
loc_0028FA1E:
    c.ecx = R32(c.esp + 0x14u);  // 0028FA1E mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0028FA22 mov edx, [esp+0x10]
    W32(c.edx + 0x44u, c.eax);  // 0028FA26 mov [edx+0x44], eax
    W32(c.eax, c.ecx);  // 0028FA29 mov [eax], ecx
    c.edx = R32(c.esp + 0x18u);  // 0028FA2B mov edx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0028FA2F mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0028FA32 mov ecx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0028FA36 mov [eax+0x08], ecx
    c.edx = R32(c.esp + 0x20u);  // 0028FA39 mov edx, [esp+0x20]
    W32(c.eax + 0xCu, c.edx);  // 0028FA3D mov [eax+0x0C], edx
loc_0028FA40:
    c.eax = R32(c.esp + 0x28u);  // 0028FA40 mov eax, [esp+0x28]
    c.esi = 0u;  // 0028FA44 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0028FAB4;  // 0028FA48 jle 0x0028FAB4
    // 0028FA4A lea ebx, [ebx] (filler)
loc_0028FA50:
    c.edx = R32(c.esp + c.esi * 4 + 0x2Cu);  // 0028FA50 mov edx, [esp+esi*4+0x2C]
    c.ecx = c.edx;  // 0028FA54 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028FA56 and ecx, 0x1F
    c.eax = 0x1u;  // 0028FA59 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0028FA5E shl eax, cl
    c.ecx = c.edx;  // 0028FA60 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028FA62 sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x14u) & c.eax) == 0) goto loc_0028FAAB;  // 0028FA69 jz 0x0028FAAB
    c.ecx = c.edx;  // 0028FA6B mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028FA6D and ecx, 0x1F
    c.eax = 0x1u;  // 0028FA70 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0028FA75 shl eax, cl
    c.ecx = c.edx;  // 0028FA77 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028FA79 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4) & c.eax) != 0) goto loc_0028FAAB;  // 0028FA7F jnz 0x0028FAAB
    c.ecx = c.edx;  // 0028FA81 mov ecx, edx
    c.eax = c.edx;  // 0028FA83 mov eax, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028FA85 and ecx, 0x1F
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028FA88 sar eax, 0x05
    c.ebp = R32(c.edi + c.eax * 4);  // 0028FA8B mov ebp, [edi+eax*4]
    c.edx = 0x1u;  // 0028FA8E mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028FA93 shl edx, cl
    c.ebp = c.ebp | c.edx;  // 0028FA95 or ebp, edx
    W32(c.edi + c.eax * 4, c.ebp);  // 0028FA97 mov [edi+eax*4], ebp
    c.eax = R32(c.ebx);  // 0028FA9A mov eax, [ebx]
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0028FAAB;  // 0028FA9F jnl 0x0028FAAB
    c.ecx = R32(c.esp + c.esi * 4 + 0x2Cu);  // 0028FAA1 mov ecx, [esp+esi*4+0x2C]
    W32(c.ebx + c.eax * 4 + 0x4u, c.ecx);  // 0028FAA5 mov [ebx+eax*4+0x04], ecx
    W32(c.ebx, R32(c.ebx) + 1u);  // 0028FAA9 inc [ebx]
loc_0028FAAB:
    c.eax = R32(c.esp + 0x28u);  // 0028FAAB mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 0028FAAF inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0028FA50;  // 0028FAB2 jl 0x0028FA50
loc_0028FAB4:
    c.edi = Pop(c);  // 0028FAB4 pop edi
    c.ebp = Pop(c);  // 0028FAB5 pop ebp
    c.ebx = Pop(c);  // 0028FAB6 pop ebx
loc_0028FAB7:
    c.esi = Pop(c);  // 0028FAB7 pop esi
    c.esp = c.esp + 0x9Cu;  // 0028FAB8 add esp, 0x9C
    return Ret(c, 0xC);  // 0028FABE ret 0x0C
}

// Stream_ListSearchZones (0028FB10)
// Stream_ListSearchZones: the zones to search from a zone (in edx) listed into esi's list: the zone and those it
// reaches (Stream_CollectSearchZones_r), then the pak's two zones unless already seen; without a pak, the zone only
void Stream_ListSearchZones(X86Context& c) {
    c.ecx = R32(0x95F638u);  // 0028FB10 mov ecx, [0x0095F638]
    c.eax = 0u;  // 0028FB16 xor eax, eax
    c.esp = c.esp - 0x10u;  // 0028FB18 sub esp, 0x10
    if (c.ecx == c.eax) goto loc_0028FBA3;  // 0028FB1D jz 0x0028FBA3
    Push(c, c.edi);  // 0028FB23 push edi
    W32(c.esp + 0x10u, c.eax);  // 0028FB24 mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.eax);  // 0028FB28 mov [esp+0x0C], eax
    W32(c.esp + 0x8u, c.eax);  // 0028FB2C mov [esp+0x08], eax
    W32(c.esp + 0x4u, c.eax);  // 0028FB30 mov [esp+0x04], eax
    c.eax = c.esp + 0x4u;  // 0028FB34 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0028FB38 push eax
    Push(c, c.esi);  // 0028FB39 push esi
    Push(c, c.edx);  // 0028FB3A push edx
    CallAt(c, 0x0028F850, 0x0028FB40);  // 0028FB3B call 0x0028F850
    c.edx = R32(0x95F638u);  // 0028FB40 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x28u);  // 0028FB46 mov eax, [edx+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028FB72;  // 0028FB4C jz 0x0028FB72
    c.ecx = c.eax;  // 0028FB4E mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0028FB50 and ecx, 0x1F
    c.edi = 0x1u;  // 0028FB53 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0028FB58 shl edi, cl
    c.ecx = c.eax;  // 0028FB5A mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028FB5C sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x4u) & c.edi) != 0) goto loc_0028FB72;  // 0028FB63 jnz 0x0028FB72
    c.ecx = R32(c.esi);  // 0028FB65 mov ecx, [esi]
    if (int32_t(c.ecx) >= int32_t(0x20u)) goto loc_0028FB72;  // 0028FB6A jnl 0x0028FB72
    W32(c.esi + c.ecx * 4 + 0x4u, c.eax);  // 0028FB6C mov [esi+ecx*4+0x04], eax
    W32(c.esi, R32(c.esi) + 1u);  // 0028FB70 inc [esi]
loc_0028FB72:
    c.eax = R32(c.edx + 0x2Cu);  // 0028FB72 mov eax, [edx+0x2C]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028FB9E;  // 0028FB78 jz 0x0028FB9E
    c.ecx = c.eax;  // 0028FB7A mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0028FB7C and ecx, 0x1F
    c.edx = 0x1u;  // 0028FB7F mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028FB84 shl edx, cl
    c.ecx = c.eax;  // 0028FB86 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028FB88 sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x4u) & c.edx) != 0) goto loc_0028FB9E;  // 0028FB8F jnz 0x0028FB9E
    c.ecx = R32(c.esi);  // 0028FB91 mov ecx, [esi]
    if (int32_t(c.ecx) >= int32_t(0x20u)) goto loc_0028FB9E;  // 0028FB96 jnl 0x0028FB9E
    W32(c.esi + c.ecx * 4 + 0x4u, c.eax);  // 0028FB98 mov [esi+ecx*4+0x04], eax
    W32(c.esi, R32(c.esi) + 1u);  // 0028FB9C inc [esi]
loc_0028FB9E:
    c.edi = Pop(c);  // 0028FB9E pop edi
loc_0028FB9F:
    c.esp = c.esp + 0x10u;  // 0028FB9F add esp, 0x10
    return Ret(c);  // 0028FBA2 ret
loc_0028FBA3:
    c.eax = R32(c.esi);  // 0028FBA3 mov eax, [esi]
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0028FB9F;  // 0028FBA8 jnl 0x0028FB9F
    W32(c.esi + c.eax * 4 + 0x4u, c.edx);  // 0028FBAA mov [esi+eax*4+0x04], edx
    W32(c.esi, R32(c.esi) + 1u);  // 0028FBAE inc [esi]
    c.esp = c.esp + 0x10u;  // 0028FBB0 add esp, 0x10
    return Ret(c);  // 0028FBB3 ret
}

// Stream_Call28E610 (0028FBC0): 0x28E610 on the resource manager with a cleared byte
void Stream_Call28E610(X86Context& c) {
    Push(c, c.ecx);  // 0028FBC0 push ecx
    c.ecx = R32(0x95F630u);  // 0028FBC1 mov ecx, [0x0095F630]
    W8(c.esp, uint8_t(0x0u));  // 0028FBC7 mov byte ptr [esp], 0x00
    c.eax = R32(c.esp);  // 0028FBCB mov eax, [esp]
    Push(c, c.eax);  // 0028FBCE push eax
    Push(c, c.ecx);  // 0028FBCF push ecx
    CallAt(c, 0x0028E610, 0x0028FBD5);  // 0028FBD0 call 0x0028E610
    c.ecx = Pop(c);  // 0028FBD5 pop ecx
    return Ret(c);  // 0028FBD6 ret
}

// Stream_RegisterFont (0028FBE0)
// Stream_RegisterFont: a font file loaded (0x658f0) under the zone's name (ebx; 0x28eeb0 into a string on the frame)
// and kept in the texture manager's record of its slot (0x24f20); its name (31 characters) found among the 8 font
// names (0x30f2b0), the font put in that table slot (0x95f8d4) marked loaded (0x95f90c)
void Stream_RegisterFont(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 0028FBE0 sub esp, 0x40
    Push(c, c.esi);  // 0028FBE3 push esi
    Push(c, c.edi);  // 0028FBE4 push edi
    c.eax = c.ebx;  // 0028FBE5 mov eax, ebx
    c.edi = c.esp + 0x8u;  // 0028FBE7 lea edi, [esp+0x08]
    CallAt(c, 0x0028EEB0, 0x0028FBF0);  // 0028FBEB call 0x0028EEB0
    c.eax = R32(c.esp + 0x50u);  // 0028FBF0 mov eax, [esp+0x50]
    Push(c, c.eax);  // 0028FBF4 push eax
    c.ecx = c.edi;  // 0028FBF5 mov ecx, edi
    Push(c, c.ecx);  // 0028FBF7 push ecx
    CallAt(c, 0x000658F0, 0x0028FBFD);  // 0028FBF8 call 0x000658F0
    c.esi = c.eax;  // 0028FBFD mov esi, eax
    c.esp = c.esp + 0x8u;  // 0028FBFF add esp, 0x08
    if (c.esi == 0) goto loc_0028FC54;  // 0028FC04 jz 0x0028FC54
    c.edx = R32(c.esp + 0x4Cu);  // 0028FC06 mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x54u);  // 0028FC0A mov eax, [esp+0x54]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 0028FC0E mov edi, [edx+eax*4+0x5C]
    c.ecx = R32(c.esp + 0x8u);  // 0028FC12 mov ecx, [esp+0x08]
    c.eax = c.esp + 0xCu;  // 0028FC16 lea eax, [esp+0x0C]
    CallAt(c, 0x00024F20, 0x0028FC1F);  // 0028FC1A call 0x00024F20
    Push(c, 0x1Fu);  // 0028FC1F push 0x1F
    c.ecx = c.esp + 0x2Cu;  // 0028FC21 lea ecx, [esp+0x2C]
    Push(c, c.ebx);  // 0028FC25 push ebx
    Push(c, c.ecx);  // 0028FC26 push ecx
    W32(c.eax, c.esi);  // 0028FC27 mov [eax], esi
    CallAt(c, 0x001EED80, 0x0028FC2E);  // 0028FC29 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0028FC2E add esp, 0x0C
    Push(c, 0x1u);  // 0028FC31 push 0x01
    c.eax = c.esp + 0x2Cu;  // 0028FC33 lea eax, [esp+0x2C]
    W8(c.esp + 0x4Bu, uint8_t(0x0u));  // 0028FC37 mov byte ptr [esp+0x4B], 0x00
    CallAt(c, 0x0030F2B0, 0x0028FC41);  // 0028FC3C call 0x0030F2B0
    if (c.eax == 0x8u) goto loc_0028FC54;  // 0028FC44 jz 0x0028FC54
    W32(c.eax * 4 + 0x95F8D4u, c.esi);  // 0028FC46 mov [eax*4+0x95F8D4], esi
    W8(c.eax + 0x95F90Cu, uint8_t(0x1u));  // 0028FC4D mov byte ptr [eax+0x95F90C], 0x01
loc_0028FC54:
    c.edi = Pop(c);  // 0028FC54 pop edi
    c.esi = Pop(c);  // 0028FC55 pop esi
    c.esp = c.esp + 0x40u;  // 0028FC56 add esp, 0x40
    return Ret(c, 0xC);  // 0028FC59 ret 0x0C
}

// CallScratch (0028FC60)
// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
void CallScratch(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0028FC60 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x8u);  // 0028FC64 mov ecx, [esp+0x08]
    c.edx = R32(0x95F630u);  // 0028FC68 mov edx, [0x0095F630]
    Push(c, c.ebx);  // 0028FC6E push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0028FC6F mov ebx, [esp+0x08]
    Push(c, c.eax);  // 0028FC73 push eax
    Push(c, c.ecx);  // 0028FC74 push ecx
    Push(c, c.edx);  // 0028FC75 push edx
    CallAt(c, 0x0028FBE0, 0x0028FC7B);  // 0028FC76 call 0x0028FBE0
    c.ebx = Pop(c);  // 0028FC7B pop ebx
    return Ret(c);  // 0028FC7C ret
}

// Stream_CreateResourceManager (0028FC80): the resource manager allocated (0x42C60, 0x1E8 bytes) and constructed
// (ResourceManager_Construct) into 0x95F630, or 0 when that fails
void Stream_CreateResourceManager(X86Context& c) {
    Push(c, 0x1E8u);  // 0028FC80 push 0x1E8
    Push(c, 0x4u);  // 0028FC85 push 0x04
    CallAt(c, 0x00042C60, 0x0028FC8C);  // 0028FC87 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 0028FC8C add esp, 0x08
    if (c.eax != 0) {  // 0028FC91 jz 0x0028FCA2
        Push(c, c.esi);  // 0028FC93 push esi
        c.esi = c.eax;  // 0028FC94 mov esi, eax
        CallAt(c, 0x0028EC30, 0x0028FC9B);  // 0028FC96 call 0x0028EC30
        W32(0x95F630u, c.eax);  // 0028FC9B mov [0x0095F630], eax
        c.esi = Pop(c);  // 0028FCA0 pop esi
        return Ret(c);  // 0028FCA1 ret
    }
    W32(0x95F630u, 0x0u);  // 0028FCA2 mov dword ptr [0x0095F630], 0x00
    return Ret(c);  // 0028FCAC ret
}

// Stream_RegisterFontGlobal (0028FCB0): Stream_RegisterFont on the resource manager
void Stream_RegisterFontGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);  // 0028FCB0 mov edx, [0x0095F630]
    Push(c, c.eax);  // 0028FCB6 push eax
    Push(c, c.ecx);  // 0028FCB7 push ecx
    Push(c, c.edx);  // 0028FCB8 push edx
    CallAt(c, 0x0028FBE0, 0x0028FCBE);  // 0028FCB9 call 0x0028FBE0
    return Ret(c);  // 0028FCBE ret
}

// Stream_SetZoneDistancesFromMask (0028FD00)
// Stream_SetZoneDistancesFromMask: each zone of a set (ebx: count +0x10, the zones +0x14) given its distance
// (Zone_SetDistance_r 0x0028ca10 on the zone manager, the zone's +0x24): the next of the distances (a count, then
// the values; the first when past the count) for a zone whose bit is set in the 64-bit mask, else 0x0082eed0; 1
// (0x0083eb20) when the cvar 0x00833a4c is set. The game keeps the distance in the slot it saved ecx in, so ecx comes
// back as the last one; eax the count, edx as the last call leaves it
void Stream_SetZoneDistancesFromMask(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028FD00 push ecx
    c.eax = R32(c.ebx + 0x10u);  // 0028FD01 mov eax, [ebx+0x10]
    Push(c, c.ebp);  // 0028FD04 push ebp
    Push(c, c.esi);  // 0028FD05 push esi
    c.ebp = 0u;  // 0028FD06 xor ebp, ebp
    c.esi = 0u;  // 0028FD08 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0028FDAA;  // 0028FD0C jbe 0x0028FDAA
    Push(c, c.edi);  // 0028FD12 push edi
loc_0028FD13:
    c.ecx = c.esi;  // 0028FD13 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028FD15 and ecx, 0x1F
    c.eax = 0x1u;  // 0028FD18 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0028FD1D shl eax, cl
    c.ecx = c.esi;  // 0028FD1F mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028FD21 sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x14u) & c.eax) != 0) {  // 0028FD28 jz 0x0028FD41
        c.ecx = R32(c.esp + 0x1Cu);  // 0028FD2A mov ecx, [esp+0x1C]
        ua = c.ebp; ub = R32(c.ecx);
        c.eax = c.ebp;  // 0028FD30 mov eax, ebp
        if (ua >= ub) {  // 0028FD32 jb 0x0028FD36
            c.eax = 0u;  // 0028FD34 xor eax, eax
        }
        c.edx = R32(c.ecx + 0x4u);  // 0028FD36 mov edx, [ecx+0x04]
        LoadSS(c, 0, R32(c.edx + c.eax * 4));  // 0028FD39 movss xmm0, dword ptr [edx+eax*4]
        c.ebp = c.ebp + 1u;  // 0028FD3E inc ebp
        goto loc_0028FD49;  // 0028FD3F jmp 0x0028FD49
    }
    LoadSS(c, 0, R32(0x82EED0u));  // 0028FD41 movss xmm0, dword ptr [0x0082EED0]
loc_0028FD49:
    ua = c.esi; ub = R32(c.ebx + 0x10u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0028FD4C movss [esp+0x0C], xmm0
    c.eax = c.esi;  // 0028FD52 mov eax, esi
    if (ua >= ub) {  // 0028FD54 jb 0x0028FD58
        c.eax = 0u;  // 0028FD56 xor eax, eax
    }
    c.ecx = R32(c.ebx + 0x14u);  // 0028FD58 mov ecx, [ebx+0x14]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028FD5B mov edx, [ecx+eax*4]
    c.edi = R32(c.edx + 0x24u);  // 0028FD5E mov edi, [edx+0x24]
    Push(c, 0x0u);  // 0028FD61 push 0x00
    Push(c, 0x82E098u);  // 0028FD63 push 0x82E098
    Push(c, 0x833A4Cu);  // 0028FD68 push 0x833A4C
    CallAt(c, 0x0029C2D0, 0x0028FD72);  // 0028FD6D call 0x0029C2D0
    c.ecx = R32(c.eax + 0x20u);  // 0028FD72 mov ecx, [eax+0x20]
    c.esp = c.esp + 0xCu;  // 0028FD75 add esp, 0x0C
    if (c.ecx != 0) {  // 0028FD7A jz 0x0028FD8A
        LoadSS(c, 0, R32(0x83EB20u));  // 0028FD7C movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0028FD84 movss [esp+0x0C], xmm0
    }
    c.eax = R32(c.esp + 0xCu);  // 0028FD8A mov eax, [esp+0x0C]
    c.ecx = R32(0x95F638u);  // 0028FD8E mov ecx, [0x0095F638]
    Push(c, 0x0u);  // 0028FD94 push 0x00
    Push(c, c.eax);  // 0028FD96 push eax
    Push(c, c.edi);  // 0028FD97 push edi
    CallAt(c, 0x0028CA10, 0x0028FD9D);  // 0028FD98 call 0x0028CA10
    c.eax = R32(c.ebx + 0x10u);  // 0028FD9D mov eax, [ebx+0x10]
    c.esi = c.esi + 1u;  // 0028FDA0 inc esi
    if (c.esi < c.eax) goto loc_0028FD13;  // 0028FDA3 jb 0x0028FD13
    c.edi = Pop(c);  // 0028FDA9 pop edi
loc_0028FDAA:
    c.esi = Pop(c);  // 0028FDAA pop esi
    c.ebp = Pop(c);  // 0028FDAB pop ebp
    c.ecx = Pop(c);  // 0028FDAC pop ecx
    return Ret(c, 0xC);  // 0028FDAD ret 0x0C
}

// Stream_UpdateZoneDistances (0028FDB0)
// Stream_UpdateZoneDistances: the stream system's zone distances reset, then for each of the manager's selectors
// (first +0x1cc, each next +0x3c, by index into the manager's table +4): the distances of its picked volume point
// (+0x44), and for each of its flags (+0x38, count +0x34) that is set, the flag's distances, then each of its links
// (+0x20, count +0x1c, 12 bytes: zone +4, distance +8; a distance of 1 with a nonzero cvar at 0x833a4c) lowering its
// zone's distance (+0x30) and the zone's own ids (+0x20, count +0x1c) set to it (0 meaning FLT_MAX). Pops its argument.
void Stream_UpdateZoneDistances(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 0028FDB0 sub esp, 0x1C
    Push(c, c.ebp);  // 0028FDB3 push ebp
    Push(c, c.esi);  // 0028FDB4 push esi
    c.esi = R32(0x95F638u);  // 0028FDB5 mov esi, [0x0095F638]
    Push(c, 0x0u);  // 0028FDBB push 0x00
    CallAt(c, 0x0028CA90, 0x0028FDC2);  // 0028FDBD call 0x0028CA90
    c.eax = R32(c.esp + 0x28u);  // 0028FDC2 mov eax, [esp+0x28]
    c.ebp = R32(c.eax + 0x1CCu);  // 0028FDC6 mov ebp, [eax+0x1CC]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.ebp);  // 0028FDCF mov [esp+0x08], ebp
    if (ua == ub) goto loc_0028FF60;  // 0028FDD3 jz 0x0028FF60
    Push(c, c.ebx);  // 0028FDD9 push ebx
    Push(c, c.edi);  // 0028FDDA push edi
    goto loc_0028FDE1;  // 0028FDDB jmp 0x0028FDE1
loc_0028FDDD:
    c.ebp = R32(c.esp + 0x10u);  // 0028FDDD mov ebp, [esp+0x10]
loc_0028FDE1:
    c.ecx = R32(c.esp + 0x30u);  // 0028FDE1 mov ecx, [esp+0x30]
    c.edi = R32(c.ecx + c.ebp * 4 + 0x4u);  // 0028FDE5 mov edi, [ecx+ebp*4+0x04]
    c.eax = R32(c.edi + 0x44u);  // 0028FDE9 mov eax, [edi+0x44]
    ua = c.eax;
    W32(c.esp + 0x18u, c.edi);  // 0028FDEE mov [esp+0x18], edi
    if (ua != 0) {  // 0028FDF2 jz 0x0028FE07
        c.ecx = R32(c.eax + 0x1Cu);  // 0028FDF4 mov ecx, [eax+0x1C]
        c.edx = c.eax + 0x20u;  // 0028FDF7 lea edx, [eax+0x20]
        Push(c, c.edx);  // 0028FDFA push edx
        c.edx = R32(c.eax + 0x18u);  // 0028FDFB mov edx, [eax+0x18]
        Push(c, c.ecx);  // 0028FDFE push ecx
        Push(c, c.edx);  // 0028FDFF push edx
        c.ebx = c.edi;  // 0028FE00 mov ebx, edi
        CallAt(c, 0x0028FD00, 0x0028FE07);  // 0028FE02 call 0x0028FD00
    }
    c.eax = R32(c.edi + 0x34u);  // 0028FE07 mov eax, [edi+0x34]
    c.esi = 0u;  // 0028FE0A xor esi, esi
    ua = c.eax;
    W32(c.esp + 0x20u, c.esi);  // 0028FE0E mov [esp+0x20], esi
    if (int32_t(ua) == 0) goto loc_0028FF46;  // 0028FE12 jbe 0x0028FF46
loc_0028FE18:
    ua = c.esi; ub = R32(c.edi + 0x34u);
    c.eax = c.esi;  // 0028FE1B mov eax, esi
    if (ua >= ub) {  // 0028FE1D jb 0x0028FE21
        c.eax = 0u;  // 0028FE1F xor eax, eax
    }
    c.ecx = R32(c.edi + 0x38u);  // 0028FE21 mov ecx, [edi+0x38]
    c.ebp = R32(c.ecx + c.eax * 4);  // 0028FE24 mov ebp, [ecx+eax*4]
    ua = R32(c.ebp); ub = 0x0u;
    W32(c.esp + 0x28u, c.ebp);  // 0028FE2B mov [esp+0x28], ebp
    if (ua == ub) goto loc_0028FF32;  // 0028FE2F jz 0x0028FF32
    c.eax = R32(c.ebp + 0x10u);  // 0028FE35 mov eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0xCu);  // 0028FE38 mov ecx, [ebp+0x0C]
    c.edx = c.ebp + 0x14u;  // 0028FE3B lea edx, [ebp+0x14]
    Push(c, c.edx);  // 0028FE3E push edx
    Push(c, c.eax);  // 0028FE3F push eax
    Push(c, c.ecx);  // 0028FE40 push ecx
    c.ebx = c.edi;  // 0028FE41 mov ebx, edi
    CallAt(c, 0x0028FD00, 0x0028FE48);  // 0028FE43 call 0x0028FD00
    c.ecx = R32(c.ebp + 0x1Cu);  // 0028FE48 mov ecx, [ebp+0x1C]
    c.ebx = 0u;  // 0028FE4B xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0028FE4F mov [esp+0x1C], ebx
    if (int32_t(ua) == 0) goto loc_0028FF32;  // 0028FE53 jbe 0x0028FF32
    // 0028FE59 lea esp, [esp] (filler)
loc_0028FE60:
    ua = c.ebx; ub = c.ecx;
    c.eax = c.ebx;  // 0028FE62 mov eax, ebx
    if (ua >= ub) {  // 0028FE64 jb 0x0028FE68
        c.eax = 0u;  // 0028FE66 xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 0028FE68 lea edx, [eax+eax*2]
    c.eax = R32(c.ebp + 0x20u);  // 0028FE6B mov eax, [ebp+0x20]
    LoadSS(c, 0, R32(c.eax + c.edx * 4 + 0x8u));  // 0028FE6E movss xmm0, dword ptr [eax+edx*4+0x08]
    c.esi = R32(c.eax + c.edx * 4 + 0x4u);  // 0028FE74 mov esi, [eax+edx*4+0x04]
    Push(c, 0x0u);  // 0028FE78 push 0x00
    c.eax = c.eax + c.edx * 4;  // 0028FE7A lea eax, [eax+edx*4]
    Push(c, 0x82E098u);  // 0028FE7D push 0x82E098
    Push(c, 0x833A4Cu);  // 0028FE82 push 0x833A4C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0028FE87 movss [esp+0x30], xmm0
    CallAt(c, 0x0029C2D0, 0x0028FE92);  // 0028FE8D call 0x0029C2D0
    c.ecx = R32(c.eax + 0x20u);  // 0028FE92 mov ecx, [eax+0x20]
    LoadSS(c, 0, R32(0x83EB20u));  // 0028FE95 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0xCu;  // 0028FE9D add esp, 0x0C
    if (c.ecx == 0) {  // 0028FEA2 jnz 0x0028FEAA
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 0028FEA4 movss xmm0, dword ptr [esp+0x24]
    }
    if (c.xmm[0].f[0] > F(c.esi + 0x30u)) goto loc_0028FF1E;  // 0028FEAE jnbe 0x0028FF1E
    if (c.xmm[0].f[0] > F(c.esi + 0x30u)) {  // 0028FEB4 jbe 0x0028FEBB
        LoadSS(c, 0, R32(c.esi + 0x30u));  // 0028FEB6 movss xmm0, dword ptr [esi+0x30]
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));  // 0028FEC2 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0028FEC6 movss [esi+0x30], xmm0
    if (!EvenParity(ua & ub)) {  // 0028FECB jp 0x0028FED5
        LoadSS(c, 0, R32(0x82EED0u));  // 0028FECD movss xmm0, dword ptr [0x0082EED0]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 0028FED5 mov eax, [esi+0x1C]
    c.edi = 0u;  // 0028FED8 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0028FEDC movss [esp+0x14], xmm0
    if (int32_t(ua) == 0) goto loc_0028FF1A;  // 0028FEE2 jbe 0x0028FF1A
    c.ebx = R32(c.esp + 0x14u);  // 0028FEE4 mov ebx, [esp+0x14]
    c.ebp = R32(0x95F638u);  // 0028FEE8 mov ebp, [0x0095F638]
    // 0028FEEE mov edi, edi (filler)
loc_0028FEF0:
    ua = c.edi; ub = R32(c.esi + 0x1Cu);
    c.eax = c.edi;  // 0028FEF3 mov eax, edi
    if (ua >= ub) {  // 0028FEF5 jb 0x0028FEF9
        c.eax = 0u;  // 0028FEF7 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x20u);  // 0028FEF9 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028FEFC mov edx, [ecx+eax*4]
    Push(c, 0x0u);  // 0028FEFF push 0x00
    Push(c, c.ebx);  // 0028FF01 push ebx
    Push(c, c.edx);  // 0028FF02 push edx
    c.ecx = c.ebp;  // 0028FF03 mov ecx, ebp
    CallAt(c, 0x0028CA10, 0x0028FF0A);  // 0028FF05 call 0x0028CA10
    c.eax = R32(c.esi + 0x1Cu);  // 0028FF0A mov eax, [esi+0x1C]
    c.edi = c.edi + 1u;  // 0028FF0D inc edi
    if (c.edi < c.eax) goto loc_0028FEF0;  // 0028FF10 jb 0x0028FEF0
    c.ebx = R32(c.esp + 0x1Cu);  // 0028FF12 mov ebx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x28u);  // 0028FF16 mov ebp, [esp+0x28]
loc_0028FF1A:
    c.edi = R32(c.esp + 0x18u);  // 0028FF1A mov edi, [esp+0x18]
loc_0028FF1E:
    c.ecx = R32(c.ebp + 0x1Cu);  // 0028FF1E mov ecx, [ebp+0x1C]
    c.ebx = c.ebx + 1u;  // 0028FF21 inc ebx
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0028FF24 mov [esp+0x1C], ebx
    if (ua < ub) goto loc_0028FE60;  // 0028FF28 jb 0x0028FE60
    c.esi = R32(c.esp + 0x20u);  // 0028FF2E mov esi, [esp+0x20]
loc_0028FF32:
    c.eax = R32(c.edi + 0x34u);  // 0028FF32 mov eax, [edi+0x34]
    c.esi = c.esi + 1u;  // 0028FF35 inc esi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x20u, c.esi);  // 0028FF38 mov [esp+0x20], esi
    if (ua < ub) goto loc_0028FE18;  // 0028FF3C jb 0x0028FE18
    c.ebp = R32(c.esp + 0x10u);  // 0028FF42 mov ebp, [esp+0x10]
loc_0028FF46:
    c.eax = R32(c.esp + 0x30u);  // 0028FF46 mov eax, [esp+0x30]
    c.ecx = R32(c.eax + c.ebp * 4 + 0x4u);  // 0028FF4A mov ecx, [eax+ebp*4+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0028FF4E mov eax, [ecx+0x3C]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0028FF54 mov [esp+0x10], eax
    if (ua != ub) goto loc_0028FDDD;  // 0028FF58 jnz 0x0028FDDD
    c.edi = Pop(c);  // 0028FF5E pop edi
    c.ebx = Pop(c);  // 0028FF5F pop ebx
loc_0028FF60:
    c.esi = Pop(c);  // 0028FF60 pop esi
    c.ebp = Pop(c);  // 0028FF61 pop ebp
    c.esp = c.esp + 0x1Cu;  // 0028FF62 add esp, 0x1C
    return Ret(c, 0x4);  // 0028FF65 ret 0x04
}

// MemContext_ListActive (0028FF70)
// MemContext_ListActive: the zones of the manager's stack (count +0x374, the ids from +0x378, read from the top),
// each once (a 128-bit mask in the game's frame), added to list (a count, then at most 0x20 ids), with the
// manager's two base zones (+0x28, +0x2c) pushed on the global zone manager's stack for the walk and popped after
// (MemContext_Push 0x0028f6c0, MemContext_Pop 0x0028c690). eax, ecx and edx as the game leaves them
void MemContext_ListActive(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0028FF70 sub esp, 0x10
    Push(c, c.ebx);  // 0028FF73 push ebx
    Push(c, c.ebp);  // 0028FF74 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0028FF75 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0028FF79 push esi
    c.esi = R32(0x95F638u);  // 0028FF7A mov esi, [0x0095F638]
    c.ebx = c.eax;  // 0028FF80 mov ebx, eax
    Push(c, c.edi);  // 0028FF82 push edi
    c.edi = R32(c.ebx + 0x28u);  // 0028FF83 mov edi, [ebx+0x28]
    CallAt(c, 0x0028F6C0, 0x0028FF8B);  // 0028FF86 call 0x0028F6C0
    c.edi = R32(c.ebx + 0x2Cu);  // 0028FF8B mov edi, [ebx+0x2C]
    c.esi = R32(0x95F638u);  // 0028FF8E mov esi, [0x0095F638]
    CallAt(c, 0x0028F6C0, 0x0028FF99);  // 0028FF94 call 0x0028F6C0
    c.eax = 0u;  // 0028FF99 xor eax, eax
    W32(c.esp + 0x1Cu, c.eax);  // 0028FF9B mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.eax);  // 0028FF9F mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.eax);  // 0028FFA3 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.eax);  // 0028FFA7 mov [esp+0x10], eax
    c.eax = R32(c.ebx + 0x374u);  // 0028FFAB mov eax, [ebx+0x374]
    c.eax = c.eax - 1u;  // 0028FFB1 dec eax
    if (int32_t(c.eax) < 0) goto loc_0028FFFF;  // 0028FFB2 js 0x0028FFFF
    c.esi = c.ebx + c.eax * 4 + 0x378u;  // 0028FFB4 lea esi, [ebx+eax*4+0x378]
    c.edi = c.eax + 0x1u;  // 0028FFBB lea edi, [eax+0x01]
    // 0028FFBE mov edi, edi (filler)
loc_0028FFC0:
    c.edx = R32(c.esi);  // 0028FFC0 mov edx, [esi]
    if (c.edx == 0xFFFFFFFFu) goto loc_0028FFF9;  // 0028FFC5 jz 0x0028FFF9
    c.ecx = c.edx;  // 0028FFC7 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028FFC9 and ecx, 0x1F
    c.eax = 0x1u;  // 0028FFCC mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0028FFD1 shl eax, cl
    c.ecx = c.edx;  // 0028FFD3 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028FFD5 sar ecx, 0x05
    if ((R32(c.esp + c.ecx * 4 + 0x10u) & c.eax) != 0) goto loc_0028FFF9;  // 0028FFDC jnz 0x0028FFF9
    c.ebx = R32(c.esp + c.ecx * 4 + 0x10u);  // 0028FFDE mov ebx, [esp+ecx*4+0x10]
    c.ecx = c.esp + c.ecx * 4 + 0x10u;  // 0028FFE2 lea ecx, [esp+ecx*4+0x10]
    c.ebx = c.ebx | c.eax;  // 0028FFE6 or ebx, eax
    c.eax = R32(c.ebp);  // 0028FFE8 mov eax, [ebp]
    ua = c.eax; ub = 0x20u;
    W32(c.ecx, c.ebx);  // 0028FFEE mov [ecx], ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0028FFF9;  // 0028FFF0 jnl 0x0028FFF9
    W32(c.ebp + c.eax * 4 + 0x4u, c.edx);  // 0028FFF2 mov [ebp+eax*4+0x04], edx
    W32(c.ebp, R32(c.ebp) + 1u);  // 0028FFF6 inc [ebp]
loc_0028FFF9:
    c.esi = c.esi - 0x4u;  // 0028FFF9 sub esi, 0x04
    c.edi = c.edi - 1u;  // 0028FFFC dec edi
    if (c.edi != 0) goto loc_0028FFC0;  // 0028FFFD jnz 0x0028FFC0
loc_0028FFFF:
    c.edx = R32(0x95F638u);  // 0028FFFF mov edx, [0x0095F638]
    CallAt(c, 0x0028C690, 0x0029000A);  // 00290005 call 0x0028C690
    CallAt(c, 0x0028C690, 0x0029000F);  // 0029000A call 0x0028C690
    c.edi = Pop(c);  // 0029000F pop edi
    c.esi = Pop(c);  // 00290010 pop esi
    c.ebp = Pop(c);  // 00290011 pop ebp
    c.ebx = Pop(c);  // 00290012 pop ebx
    c.esp = c.esp + 0x10u;  // 00290013 add esp, 0x10
    return Ret(c, 0x4);  // 00290016 ret 0x04
}

// MemContext_ListActiveIfAny (00290140): MemContext_ListActive when there is a context manager
void MemContext_ListActiveIfAny(X86Context& c) {
    c.eax = R32(0x95F638u);  // 00290140 mov eax, [0x0095F638]
    if (c.eax != 0) {  // 00290147 jz 0x0029014F
        Push(c, c.ecx);  // 00290149 push ecx
        CallAt(c, 0x0028FF70, 0x0029014F);  // 0029014A call 0x0028FF70
    }
    return Ret(c);  // 0029014F ret
}

// Stream_FindEffect (00290150)
// Stream_FindEffect: an effect by its key (ebx: its hash +0, name +4) in the pak's zones (their effect maps at
// +0x5c by zone id, looked up by 0x00025150): the loaded zones, then with all the active ones, else those searched
// from zone; the first found (the map's value), else 0
void Stream_FindEffect(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 00290150 sub esp, 0x84
    Push(c, c.ebp);  // 00290156 push ebp
    Push(c, c.esi);  // 00290157 push esi
    Push(c, c.edi);  // 00290158 push edi
    c.esi = c.esp + 0xCu;  // 00290159 lea esi, [esp+0x0C]
    W32(c.esp + 0xCu, 0x0u);  // 0029015D mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0028CCF0, 0x0029016A);  // 00290165 call 0x0028CCF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x9Cu)));  // 0029016A mov al, byte ptr [esp+0x9C]
    if ((c.eax & 0xFF) != 0) {  // 00290173 jz 0x00290188
        c.eax = R32(0x95F638u);  // 00290175 mov eax, [0x0095F638]
        if (c.eax == 0) goto loc_00290198;  // 0029017C jz 0x00290198
        c.ecx = c.esi;  // 0029017E mov ecx, esi
        Push(c, c.ecx);  // 00290180 push ecx
        CallAt(c, 0x0028FF70, 0x00290186);  // 00290181 call 0x0028FF70
        goto loc_00290198;  // 00290186 jmp 0x00290198
    }
    c.edx = R32(c.esp + 0x98u);  // 00290188 mov edx, [esp+0x98]
    c.esi = c.esp + 0xCu;  // 0029018F lea esi, [esp+0x0C]
    CallAt(c, 0x0028FB10, 0x00290198);  // 00290193 call 0x0028FB10
loc_00290198:
    c.ebp = R32(c.esp + 0xCu);  // 00290198 mov ebp, [esp+0x0C]
    c.esi = 0u;  // 0029019C xor esi, esi
    if (int32_t(c.ebp) <= 0) goto loc_002901CD;  // 002901A0 jle 0x002901CD
loc_002901A2:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 002901A2 mov eax, [esp+esi*4+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_002901C8;  // 002901A9 jz 0x002901C8
    c.edx = R32(c.esp + 0x94u);  // 002901AB mov edx, [esp+0x94]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 002901B2 mov edi, [edx+eax*4+0x5C]
    if (c.edi == 0) goto loc_002901C8;  // 002901B8 jz 0x002901C8
    c.ecx = R32(c.ebx);  // 002901BA mov ecx, [ebx]
    c.eax = c.ebx + 0x4u;  // 002901BC lea eax, [ebx+0x04]
    CallAt(c, 0x00025150, 0x002901C4);  // 002901BF call 0x00025150
    if (c.eax != 0) goto loc_002901DB;  // 002901C6 jnz 0x002901DB
loc_002901C8:
    c.esi = c.esi + 1u;  // 002901C8 inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_002901A2;  // 002901CB jl 0x002901A2
loc_002901CD:
    c.edi = Pop(c);  // 002901CD pop edi
    c.esi = Pop(c);  // 002901CE pop esi
    c.eax = 0u;  // 002901CF xor eax, eax
    c.ebp = Pop(c);  // 002901D1 pop ebp
    c.esp = c.esp + 0x84u;  // 002901D2 add esp, 0x84
    return Ret(c, 0x10);  // 002901D8 ret 0x10
loc_002901DB:
    c.eax = R32(c.eax);  // 002901DB mov eax, [eax]
    c.edi = Pop(c);  // 002901DD pop edi
    c.esi = Pop(c);  // 002901DE pop esi
    c.ebp = Pop(c);  // 002901DF pop ebp
    c.esp = c.esp + 0x84u;  // 002901E0 add esp, 0x84
    return Ret(c, 0x10);  // 002901E6 ret 0x10
}

// Stream_FindSkel (002901F0)
void Stream_FindSkel(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002901F0 sub esp, 0x84
    Push(c, c.ebx);  // 002901F6 push ebx
    Push(c, c.ebp);  // 002901F7 push ebp
    c.ebp = R32(c.esp + 0x98u);  // 002901F8 mov ebp, [esp+0x98]
    Push(c, c.esi);  // 002901FF push esi
    return Jump(c, 0x00290200);  // 002901FF runs on into 00290200
}

// Stream_FindInSearchZones (00290400)
// Stream_FindMeshFile and Stream_FindMapA8: an asset found by name (ebx: the name's hash +0, its text +4) in the zones
// to search: none while the kind's busy flag is set; the zones listed from the active memory contexts (0x0028ff70, when
// there are any at 0x0095f638) or from the pak's search zones (0x0028fb10 of pak), into the frame's list (its count,
// then up to 0x20 zone ids); then each listed zone's record (zones +0x5c + 4 * id) asked through the kind's finder
// (ecx the hash, eax the text, edi the record). Returns the found entry's first word, or 0; ecx and edx as the game
// leaves them
void Stream_FindInSearchZones(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F635u)));  // 00290400 mov al, byte ptr [0x0095F635]
    c.esp = c.esp - 0x84u;  // 00290405 sub esp, 0x84
    if ((c.eax & 0xFF) != 0) {  // 0029040D jz 0x0029041A
        c.eax = 0u;  // 0029040F xor eax, eax
        c.esp = c.esp + 0x84u;  // 00290411 add esp, 0x84
        return Ret(c, 0x10);  // 00290417 ret 0x10
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 0029041A mov al, byte ptr [esp+0x90]
    Push(c, c.ebp);  // 00290421 push ebp
    c.ebp = 0u;  // 00290422 xor ebp, ebp
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00290426 push esi
    W32(c.esp + 0x8u, c.ebp);  // 00290427 mov [esp+0x08], ebp
    if (ua != 0) {  // 0029042B jz 0x00290442
        c.eax = R32(0x95F638u);  // 0029042D mov eax, [0x0095F638]
        if (c.eax == 0) goto loc_00290456;  // 00290434 jz 0x00290456
        c.ecx = c.esp + 0x8u;  // 00290436 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0029043A push ecx
        CallAt(c, 0x0028FF70, 0x00290440);  // 0029043B call 0x0028FF70
        goto loc_00290452;  // 00290440 jmp 0x00290452
    }
    c.edx = R32(c.esp + 0x94u);  // 00290442 mov edx, [esp+0x94]
    c.esi = c.esp + 0x8u;  // 00290449 lea esi, [esp+0x08]
    CallAt(c, 0x0028FB10, 0x00290452);  // 0029044D call 0x0028FB10
loc_00290452:
    c.ebp = R32(c.esp + 0x8u);  // 00290452 mov ebp, [esp+0x08]
loc_00290456:
    c.esi = 0u;  // 00290456 xor esi, esi
    ua = c.ebp;
    Push(c, c.edi);  // 0029045A push edi
    if (int32_t(ua) <= 0) goto loc_0029048B;  // 0029045B jle 0x0029048B
    // 0029045D lea ecx, [ecx] (filler)
loc_00290460:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 00290460 mov eax, [esp+esi*4+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_00290486;  // 00290467 jz 0x00290486
    c.edx = R32(c.esp + 0x94u);  // 00290469 mov edx, [esp+0x94]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 00290470 mov edi, [edx+eax*4+0x5C]
    if (c.edi == 0) goto loc_00290486;  // 00290476 jz 0x00290486
    c.ecx = R32(c.ebx);  // 00290478 mov ecx, [ebx]
    c.eax = c.ebx + 0x4u;  // 0029047A lea eax, [ebx+0x04]
    CallAt(c, 0x00024FC0, 0x00290482);  // 0029047D call 0x00024FC0
    if (c.eax != 0) goto loc_00290499;  // 00290484 jnz 0x00290499
loc_00290486:
    c.esi = c.esi + 1u;  // 00290486 inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_00290460;  // 00290489 jl 0x00290460
loc_0029048B:
    c.edi = Pop(c);  // 0029048B pop edi
    c.esi = Pop(c);  // 0029048C pop esi
    c.eax = 0u;  // 0029048D xor eax, eax
    c.ebp = Pop(c);  // 0029048F pop ebp
    c.esp = c.esp + 0x84u;  // 00290490 add esp, 0x84
    return Ret(c, 0x10);  // 00290496 ret 0x10
loc_00290499:
    c.eax = R32(c.eax);  // 00290499 mov eax, [eax]
    c.edi = Pop(c);  // 0029049B pop edi
    c.esi = Pop(c);  // 0029049C pop esi
    c.ebp = Pop(c);  // 0029049D pop ebp
    c.esp = c.esp + 0x84u;  // 0029049E add esp, 0x84
    return Ret(c, 0x10);  // 002904A4 ret 0x10
}

// Stream_FindInZones (002904B0)
// Stream_FindInZones: an asset by its key (hash +0, name +4) in the pak's zones' maps (+0x5c by zone id, looked up
// by 0x00024f70): with all the active zones, else those searched from zone (no loaded zones first); the map's value,
// else 0
void Stream_FindInZones(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x84u;  // 002904B0 sub esp, 0x84
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 002904B8 push ebx
    Push(c, c.ebp);  // 002904B9 push ebp
    Push(c, c.esi);  // 002904BA push esi
    Push(c, c.edi);  // 002904BB push edi
    c.edi = c.ecx;  // 002904BC mov edi, ecx
    W32(c.esp + 0x10u, 0x0u);  // 002904BE mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 002904C6 jz 0x002904DD
        c.eax = R32(0x95F638u);  // 002904C8 mov eax, [0x0095F638]
        if (c.eax == 0) goto loc_002904ED;  // 002904CF jz 0x002904ED
        c.ecx = c.esp + 0x10u;  // 002904D1 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 002904D5 push ecx
        CallAt(c, 0x0028FF70, 0x002904DB);  // 002904D6 call 0x0028FF70
        goto loc_002904ED;  // 002904DB jmp 0x002904ED
    }
    c.edx = R32(c.esp + 0x9Cu);  // 002904DD mov edx, [esp+0x9C]
    c.esi = c.esp + 0x10u;  // 002904E4 lea esi, [esp+0x10]
    CallAt(c, 0x0028FB10, 0x002904ED);  // 002904E8 call 0x0028FB10
loc_002904ED:
    c.eax = R32(c.esp + 0x10u);  // 002904ED mov eax, [esp+0x10]
    c.ebx = R32(c.edi);  // 002904F1 mov ebx, [edi]
    c.esi = 0u;  // 002904F3 xor esi, esi
    ua = c.eax;
    c.ebp = c.edi + 0x4u;  // 002904F7 lea ebp, [edi+0x04]
    if (int32_t(ua) <= 0) goto loc_0029052E;  // 002904FA jle 0x0029052E
    // 002904FC lea esp, [esp] (filler)
loc_00290500:
    c.eax = R32(c.esp + c.esi * 4 + 0x14u);  // 00290500 mov eax, [esp+esi*4+0x14]
    if (c.eax == 0xFFFFFFFFu) goto loc_00290525;  // 00290507 jz 0x00290525
    c.edx = R32(c.esp + 0x98u);  // 00290509 mov edx, [esp+0x98]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 00290510 mov edi, [edx+eax*4+0x5C]
    if (c.edi == 0) goto loc_00290525;  // 00290516 jz 0x00290525
    c.ecx = c.ebx;  // 00290518 mov ecx, ebx
    c.eax = c.ebp;  // 0029051A mov eax, ebp
    CallAt(c, 0x00024F70, 0x00290521);  // 0029051C call 0x00024F70
    if (c.eax != 0) goto loc_0029053D;  // 00290523 jnz 0x0029053D
loc_00290525:
    c.eax = R32(c.esp + 0x10u);  // 00290525 mov eax, [esp+0x10]
    c.esi = c.esi + 1u;  // 00290529 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00290500;  // 0029052C jl 0x00290500
loc_0029052E:
    c.edi = Pop(c);  // 0029052E pop edi
    c.esi = Pop(c);  // 0029052F pop esi
    c.ebp = Pop(c);  // 00290530 pop ebp
    c.eax = 0u;  // 00290531 xor eax, eax
    c.ebx = Pop(c);  // 00290533 pop ebx
    c.esp = c.esp + 0x84u;  // 00290534 add esp, 0x84
    return Ret(c, 0xC);  // 0029053A ret 0x0C
loc_0029053D:
    c.eax = R32(c.eax);  // 0029053D mov eax, [eax]
    c.edi = Pop(c);  // 0029053F pop edi
    c.esi = Pop(c);  // 00290540 pop esi
    c.ebp = Pop(c);  // 00290541 pop ebp
    c.ebx = Pop(c);  // 00290542 pop ebx
    c.esp = c.esp + 0x84u;  // 00290543 add esp, 0x84
    return Ret(c, 0xC);  // 00290549 ret 0x0C
}

// Stream_FindTexture (00290620)
// Stream_FindTexture: a texture by its file name (+4 of name) in the pak's zones' texture maps (+0x5c by zone id,
// looked up by ZoneTextureMap_Lookup 0x00024ed0 with the name's zone key): 0 while the streaming is off
// (0x0095f634); with all the active zones (none without a manager), else those searched from zone; the map's value,
// else 0
void Stream_FindTexture(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F634u)));  // 00290620 mov al, byte ptr [0x0095F634]
    c.esp = c.esp - 0xA4u;  // 00290625 sub esp, 0xA4
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 0029062D push ebp
    c.ebp = R32(c.esp + 0xACu);  // 0029062E mov ebp, [esp+0xAC]
    if (ua != 0) {  // 00290635 jz 0x00290643
        c.eax = 0u;  // 00290637 xor eax, eax
        c.ebp = Pop(c);  // 00290639 pop ebp
        c.esp = c.esp + 0xA4u;  // 0029063A add esp, 0xA4
        return Ret(c, 0x14);  // 00290640 ret 0x14
    }
    c.eax = R32(c.esp + 0xB4u);  // 00290643 mov eax, [esp+0xB4]
    Push(c, c.ebx);  // 0029064A push ebx
    Push(c, c.esi);  // 0029064B push esi
    Push(c, c.edi);  // 0029064C push edi
    c.eax = c.eax + 0x4u;  // 0029064D add eax, 0x04
    c.edi = c.esp + 0x10u;  // 00290650 lea edi, [esp+0x10]
    CallAt(c, 0x0028EEB0, 0x00290659);  // 00290654 call 0x0028EEB0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xC4u)));  // 00290659 mov al, byte ptr [esp+0xC4]
    c.ebx = 0u;  // 00290660 xor ebx, ebx
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x30u, c.ebx);  // 00290664 mov [esp+0x30], ebx
    if (ua != 0) {  // 00290668 jz 0x0029067F
        c.eax = R32(0x95F638u);  // 0029066A mov eax, [0x0095F638]
        if (c.eax == 0) goto loc_00290693;  // 00290671 jz 0x00290693
        c.ecx = c.esp + 0x30u;  // 00290673 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00290677 push ecx
        CallAt(c, 0x0028FF70, 0x0029067D);  // 00290678 call 0x0028FF70
        goto loc_0029068F;  // 0029067D jmp 0x0029068F
    }
    c.edx = R32(c.esp + 0xBCu);  // 0029067F mov edx, [esp+0xBC]
    c.esi = c.esp + 0x30u;  // 00290686 lea esi, [esp+0x30]
    CallAt(c, 0x0028FB10, 0x0029068F);  // 0029068A call 0x0028FB10
loc_0029068F:
    c.ebx = R32(c.esp + 0x30u);  // 0029068F mov ebx, [esp+0x30]
loc_00290693:
    c.esi = 0u;  // 00290693 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002906C7;  // 00290697 jle 0x002906C7
    // 00290699 lea esp, [esp] (filler)
loc_002906A0:
    c.eax = R32(c.esp + c.esi * 4 + 0x34u);  // 002906A0 mov eax, [esp+esi*4+0x34]
    if (c.eax == 0xFFFFFFFFu) goto loc_002906C2;  // 002906A7 jz 0x002906C2
    c.edi = R32(c.ebp + c.eax * 4 + 0x5Cu);  // 002906A9 mov edi, [ebp+eax*4+0x5C]
    if (c.edi == 0) goto loc_002906C2;  // 002906AF jz 0x002906C2
    c.ecx = R32(c.esp + 0x10u);  // 002906B1 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x14u;  // 002906B5 lea eax, [esp+0x14]
    CallAt(c, 0x00024ED0, 0x002906BE);  // 002906B9 call 0x00024ED0
    if (c.eax != 0) goto loc_002906D6;  // 002906C0 jnz 0x002906D6
loc_002906C2:
    c.esi = c.esi + 1u;  // 002906C2 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002906A0;  // 002906C5 jl 0x002906A0
loc_002906C7:
    c.edi = Pop(c);  // 002906C7 pop edi
    c.esi = Pop(c);  // 002906C8 pop esi
    c.ebx = Pop(c);  // 002906C9 pop ebx
    c.eax = 0u;  // 002906CA xor eax, eax
    c.ebp = Pop(c);  // 002906CC pop ebp
    c.esp = c.esp + 0xA4u;  // 002906CD add esp, 0xA4
    return Ret(c, 0x14);  // 002906D3 ret 0x14
loc_002906D6:
    c.eax = R32(c.eax);  // 002906D6 mov eax, [eax]
    c.edi = Pop(c);  // 002906D8 pop edi
    c.esi = Pop(c);  // 002906D9 pop esi
    c.ebx = Pop(c);  // 002906DA pop ebx
    c.ebp = Pop(c);  // 002906DB pop ebp
    c.esp = c.esp + 0xA4u;  // 002906DC add esp, 0xA4
    return Ret(c, 0x14);  // 002906E2 ret 0x14
}

// Stream_LoadLpth (002906F0)
// Stream_LoadLpth: a path file's four offsets relocated; a type 9 file is made the game's level path (+0x194 of
// the level) and the level's path set up. eax the file (or the setup's result), ecx its type, edx the last offset
void Stream_LoadLpth(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 002906F0 mov eax, [esp+0x08]
    c.edx = R32(c.eax + 0x14u);  // 002906F4 mov edx, [eax+0x14]
    c.ecx = R32(c.eax + 0x10u);  // 002906F7 mov ecx, [eax+0x10]
    c.edx = c.edx + c.eax;  // 002906FA add edx, eax
    c.ecx = c.ecx + c.eax;  // 002906FC add ecx, eax
    Push(c, c.esi);  // 002906FE push esi
    c.esi = R32(c.eax + 0x18u);  // 002906FF mov esi, [eax+0x18]
    W32(c.eax + 0x14u, c.edx);  // 00290702 mov [eax+0x14], edx
    c.edx = R32(c.eax + 0x1Cu);  // 00290705 mov edx, [eax+0x1C]
    W32(c.eax + 0x10u, c.ecx);  // 00290708 mov [eax+0x10], ecx
    c.ecx = R32(c.eax);  // 0029070B mov ecx, [eax]
    c.esi = c.esi + c.eax;  // 0029070D add esi, eax
    c.edx = c.edx + c.eax;  // 0029070F add edx, eax
    ua = c.ecx; ub = 0x9u;
    W32(c.eax + 0x18u, c.esi);  // 00290714 mov [eax+0x18], esi
    W32(c.eax + 0x1Cu, c.edx);  // 00290717 mov [eax+0x1C], edx
    if (ua == ub) {  // 0029071A jnz 0x0029072D
        c.esi = R32(0x95F4F4u);  // 0029071C mov esi, [0x0095F4F4]
        W32(c.esi + 0x194u, c.eax);  // 00290722 mov [esi+0x194], eax
        CallAt(c, 0x002C0B80, 0x0029072D);  // 00290728 call 0x002C0B80
    }
    c.esi = Pop(c);  // 0029072D pop esi
    return Ret(c);  // 0029072E ret
}

// Stream_LoadXmb (00290730)
// Stream_LoadXmb: a model's table (+0x18) relocated, its parts resolved (Stream_ResolveXmbParts, the model in ebx),
// the model put in its manager's slot
void Stream_LoadXmb(X86Context& c) {
    Push(c, c.ebx);  // 00290730 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00290731 mov ebx, [esp+0x0C]
    c.edx = R32(c.ebx + 0x18u);  // 00290735 mov edx, [ebx+0x18]
    Push(c, c.esi);  // 00290738 push esi
    c.esi = R32(0x95F6ACu);  // 00290739 mov esi, [0x0095F6AC]
    c.edx = c.edx + c.ebx;  // 0029073F add edx, ebx
    Push(c, c.edi);  // 00290741 push edi
    Push(c, c.ebx);  // 00290742 push ebx
    c.ecx = c.edx;  // 00290743 mov ecx, edx
    W32(c.ebx + 0x18u, c.edx);  // 00290745 mov [ebx+0x18], edx
    CallAt(c, 0x00055B00, 0x0029074D);  // 00290748 call 0x00055B00
    c.edi = R32(c.esp + 0x1Cu);  // 0029074D mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00290751 push edi
    CallAt(c, 0x0023CFB0, 0x00290757);  // 00290752 call 0x0023CFB0
    W32(c.esi + c.edi * 4 + 0x4u, c.ebx);  // 00290757 mov [esi+edi*4+0x04], ebx
    c.edi = Pop(c);  // 0029075B pop edi
    c.esi = Pop(c);  // 0029075C pop esi
    c.ebx = Pop(c);  // 0029075D pop ebx
    return Ret(c);  // 0029075E ret
}

// Stream_LoadXbanim (00290760)
// Stream_LoadXbanim: an animation file loaded (0x8dbb0) under its name (0x28eeb0 into a string on the frame), the
// load counter 0x8d508c counted up; in its zone when it has one
void Stream_LoadXbanim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x28u;  // 00290760 sub esp, 0x28
    Push(c, c.ebx);  // 00290763 push ebx
    Push(c, c.ebp);  // 00290764 push ebp
    c.ebp = R32(c.esp + 0x40u);  // 00290765 mov ebp, [esp+0x40]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 0029076C push edi
    if (ua != ub) {  // 0029076D jz 0x00290795
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0029076F mov al, byte ptr [0x0095F5D0]
        Push(c, c.esi);  // 00290774 push esi
        c.esi = R32(0x95F638u);  // 00290775 mov esi, [0x0095F638]
        c.edi = c.ebp;  // 0029077B mov edi, ebp
        W8(0x95F5D1u, uint8_t(0x0u));  // 0029077D mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 00290784 mov byte ptr [0x0095F5D0], 0x01
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0029078B mov bl, al
        CallAt(c, 0x0028F6C0, 0x00290792);  // 0029078D call 0x0028F6C0
        c.esi = Pop(c);  // 00290792 pop esi
        goto loc_00290799;  // 00290793 jmp 0x00290799
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 00290795 mov bl, byte ptr [esp+0x10]
loc_00290799:
    c.edi = R32(0x8D508Cu);  // 00290799 mov edi, [0x008D508C]
    c.eax = R32(c.esp + 0x38u);  // 0029079F mov eax, [esp+0x38]
    c.edi = c.edi + 1u;  // 002907A3 inc edi
    W32(0x8D508Cu, c.edi);  // 002907A4 mov [0x008D508C], edi
    c.edi = c.esp + 0x14u;  // 002907AA lea edi, [esp+0x14]
    CallAt(c, 0x0028EEB0, 0x002907B3);  // 002907AE call 0x0028EEB0
    c.eax = R32(c.esp + 0x3Cu);  // 002907B3 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 002907B7 push eax
    c.ecx = c.edi;  // 002907B8 mov ecx, edi
    Push(c, c.ecx);  // 002907BA push ecx
    CallAt(c, 0x0008DBB0, 0x002907C0);  // 002907BB call 0x0008DBB0
    c.esp = c.esp + 0x8u;  // 002907C0 add esp, 0x08
    if (c.ebp != 0xFFFFFFFFu) {  // 002907C6 jz 0x002907E0
        c.edx = R32(0x95F638u);  // 002907C8 mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002907CE mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 002907D5 mov byte ptr [0x0095F5D0], bl
        CallAt(c, 0x0028C690, 0x002907E0);  // 002907DB call 0x0028C690
    }
    c.edi = Pop(c);  // 002907E0 pop edi
    c.ebp = Pop(c);  // 002907E1 pop ebp
    c.ebx = Pop(c);  // 002907E2 pop ebx
    c.esp = c.esp + 0x28u;  // 002907E3 add esp, 0x28
    return Ret(c);  // 002907E6 ret
}

// Stream_LoadXbskel (002907F0)
// Stream_LoadXbskel: a skeleton file loaded (0x8e130), in its zone when it has one (not -1). Without a zone the game
// reads a never-written byte of its frame for the flag byte it then does not use
void Stream_LoadXbskel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002907F0 sub esp, 0x08
    Push(c, c.ebx);  // 002907F3 push ebx
    Push(c, c.edi);  // 002907F4 push edi
    c.edi = R32(c.esp + 0x20u);  // 002907F5 mov edi, [esp+0x20]
    if (c.edi != 0xFFFFFFFFu) {  // 002907FC jz 0x00290822
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002907FE mov al, byte ptr [0x0095F5D0]
        Push(c, c.esi);  // 00290803 push esi
        c.esi = R32(0x95F638u);  // 00290804 mov esi, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 0029080A mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 00290811 mov byte ptr [0x0095F5D0], 0x01
        SetLow8(c.ebx, (c.eax & 0xFF));  // 00290818 mov bl, al
        CallAt(c, 0x0028F6C0, 0x0029081F);  // 0029081A call 0x0028F6C0
        c.esi = Pop(c);  // 0029081F pop esi
        goto loc_00290826;  // 00290820 jmp 0x00290826
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 00290822 mov bl, byte ptr [esp+0x0C]
loc_00290826:
    c.eax = R32(c.esp + 0x18u);  // 00290826 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0029082A push eax
    CallAt(c, 0x0008E130, 0x00290830);  // 0029082B call 0x0008E130
    c.esp = c.esp + 0x4u;  // 00290830 add esp, 0x04
    ua = c.edi; ub = 0xFFFFFFFFu;
    c.edi = Pop(c);  // 00290836 pop edi
    if (ua != ub) {  // 00290837 jz 0x00290855
        c.edx = R32(0x95F638u);  // 00290839 mov edx, [0x0095F638]
        W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 0029083F mov byte ptr [0x0095F5D0], bl
        W8(0x95F5D1u, uint8_t(0x0u));  // 00290845 mov byte ptr [0x0095F5D1], 0x00
        c.ebx = Pop(c);  // 0029084C pop ebx
        c.esp = c.esp + 0x8u;  // 0029084D add esp, 0x08
        return Jump(c, 0x0028C690);  // 00290850 jmp 0x0028C690
    }
    c.ebx = Pop(c);  // 00290855 pop ebx
    c.esp = c.esp + 0x8u;  // 00290856 add esp, 0x08
    return Ret(c);  // 00290859 ret
}

// Stream_LoadTexture (00290860)
// Stream_LoadTexture: a texture loaded (0x635a0) under its name (ebx; a name starting with the three characters at
// 0x83843c gets a 'p' first), the static default name string (0x98bc98) made once; in its zone when it has one
void Stream_LoadTexture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x28u;  // 00290860 sub esp, 0x28
    Push(c, c.ebp);  // 00290863 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 00290864 mov ebp, [esp+0x38]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 0029086B push edi
    if (ua != ub) {  // 0029086C jz 0x00290894
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0029086E mov al, byte ptr [0x0095F5D0]
        Push(c, c.esi);  // 00290873 push esi
        c.esi = R32(0x95F638u);  // 00290874 mov esi, [0x0095F638]
        c.edi = c.ebp;  // 0029087A mov edi, ebp
        W8(0x95F5D1u, uint8_t(0x0u));  // 0029087C mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 00290883 mov byte ptr [0x0095F5D0], 0x01
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0029088A mov byte ptr [esp+0x10], al
        CallAt(c, 0x0028F6C0, 0x00290893);  // 0029088E call 0x0028F6C0
        c.esi = Pop(c);  // 00290893 pop esi
    }
    Push(c, 0x3u);  // 00290894 push 0x03
    Push(c, 0x83843Cu);  // 00290896 push 0x83843C
    Push(c, c.ebx);  // 0029089B push ebx
    CallAt(c, 0x001EEAF0, 0x002908A1);  // 0029089C call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 002908A1 add esp, 0x0C
    if (c.eax == 0) {  // 002908A6 jnz 0x002908AB
        W8(c.ebx, uint8_t(0x70u));  // 002908A8 mov byte ptr [ebx], 0x70
    }
    c.eax = c.ebx;  // 002908AB mov eax, ebx
    c.edi = c.esp + 0x10u;  // 002908AD lea edi, [esp+0x10]
    CallAt(c, 0x0028EEB0, 0x002908B6);  // 002908B1 call 0x0028EEB0
    if ((uint32_t(R8(0x98BCB8u)) & 0x1u) == 0) {  // 002908BD jnz 0x002908D5
        W32(0x98BCB8u, R32(0x98BCB8u) | 0x1u);  // 002908BF or dword ptr [0x0098BCB8], 0x01
        Push(c, 0x838434u);  // 002908C6 push 0x838434
        c.ecx = 0x98BC98u;  // 002908CB mov ecx, 0x98BC98
        CallAt(c, 0x00011060, 0x002908D5);  // 002908D0 call 0x00011060
    }
    c.eax = R32(c.esp + 0x38u);  // 002908D5 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x34u);  // 002908D9 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x40u);  // 002908DD mov edx, [esp+0x40]
    Push(c, c.eax);  // 002908E1 push eax
    Push(c, c.ecx);  // 002908E2 push ecx
    Push(c, c.edx);  // 002908E3 push edx
    c.eax = c.esp + 0x1Cu;  // 002908E4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002908E8 push eax
    CallAt(c, 0x000635A0, 0x002908EE);  // 002908E9 call 0x000635A0
    c.esp = c.esp + 0x10u;  // 002908EE add esp, 0x10
    c.edi = Pop(c);  // 002908F1 pop edi
    ua = c.ebp; ub = 0xFFFFFFFFu;
    c.ebp = Pop(c);  // 002908F5 pop ebp
    if (ua != ub) {  // 002908F6 jz 0x00290914
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 002908F8 mov cl, byte ptr [esp+0x04]
        c.edx = R32(0x95F638u);  // 002908FC mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 00290902 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.ecx & 0xFF)));  // 00290909 mov byte ptr [0x0095F5D0], cl
        CallAt(c, 0x0028C690, 0x00290914);  // 0029090F call 0x0028C690
    }
    c.esp = c.esp + 0x28u;  // 00290914 add esp, 0x28
    return Ret(c);  // 00290917 ret
}

// Stream_LoadMeshFile (00290920)
// Stream_LoadMeshFile: a mesh file loaded (0x68230) under its name after its data is made read only (0x1e76aa); its
// meshes (+0x138, linked by +0x38) flagged 0x1000000; in its zone when it has one
void Stream_LoadMeshFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x28u;  // 00290920 sub esp, 0x28
    Push(c, c.ebp);  // 00290923 push ebp
    c.ebp = R32(c.esp + 0x3Cu);  // 00290924 mov ebp, [esp+0x3C]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0029092B push esi
    Push(c, c.edi);  // 0029092C push edi
    if (ua != ub) {  // 0029092D jz 0x00290953
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0029092F mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 00290934 mov esi, [0x0095F638]
        c.edi = c.ebp;  // 0029093A mov edi, ebp
        W8(0x95F5D1u, uint8_t(0x0u));  // 0029093C mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 00290943 mov byte ptr [0x0095F5D0], 0x01
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0029094A mov byte ptr [esp+0x10], al
        CallAt(c, 0x0028F6C0, 0x00290953);  // 0029094E call 0x0028F6C0
    }
    c.eax = R32(c.esp + 0x38u);  // 00290953 mov eax, [esp+0x38]
    c.edi = c.esp + 0x14u;  // 00290957 lea edi, [esp+0x14]
    CallAt(c, 0x0028EEB0, 0x00290960);  // 0029095B call 0x0028EEB0
    c.eax = R32(c.esp + 0x40u);  // 00290960 mov eax, [esp+0x40]
    c.esi = R32(c.esp + 0x3Cu);  // 00290964 mov esi, [esp+0x3C]
    Push(c, 0x400u);  // 00290968 push 0x400
    Push(c, c.eax);  // 0029096D push eax
    Push(c, c.esi);  // 0029096E push esi
    CallAt(c, 0x001E76AA, 0x00290974);  // 0029096F call 0x001E76AA
    c.ecx = c.edi;  // 00290974 mov ecx, edi
    Push(c, c.esi);  // 00290976 push esi
    Push(c, c.ecx);  // 00290977 push ecx
    CallAt(c, 0x00068230, 0x0029097D);  // 00290978 call 0x00068230
    c.eax = R32(c.eax + 0x138u);  // 0029097D mov eax, [eax+0x138]
    c.esp = c.esp + 0x8u;  // 00290983 add esp, 0x08
    if (c.eax == 0) goto loc_0029099A;  // 00290988 jz 0x0029099A
    c.ecx = 0x1000000u;  // 0029098A mov ecx, 0x1000000
loc_00290990:
    W32(c.eax + 0x4u, R32(c.eax + 0x4u) | c.ecx);  // 00290990 or [eax+0x04], ecx
    c.eax = R32(c.eax + 0x38u);  // 00290993 mov eax, [eax+0x38]
    if (c.eax != 0) goto loc_00290990;  // 00290998 jnz 0x00290990
loc_0029099A:
    c.edi = Pop(c);  // 0029099A pop edi
    c.esi = Pop(c);  // 0029099B pop esi
    ua = c.ebp; ub = 0xFFFFFFFFu;
    c.ebp = Pop(c);  // 0029099F pop ebp
    if (ua != ub) {  // 002909A0 jz 0x002909BE
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 002909A2 mov dl, byte ptr [esp+0x04]
        W8(0x95F5D0u, uint8_t((c.edx & 0xFF)));  // 002909A6 mov byte ptr [0x0095F5D0], dl
        c.edx = R32(0x95F638u);  // 002909AC mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002909B2 mov byte ptr [0x0095F5D1], 0x00
        CallAt(c, 0x0028C690, 0x002909BE);  // 002909B9 call 0x0028C690
    }
    c.esp = c.esp + 0x28u;  // 002909BE add esp, 0x28
    return Ret(c);  // 002909C1 ret
}

// ListPair_Init (00296A20): the record at eax: 1, then two empty list heads (each pointing at its own sentinel) (in:
// EAX)
void ListPair_Init(X86Context& c) {
    W32(c.eax, 0x1u);  // 00296A20 mov dword ptr [eax], 0x01
    c.ecx = c.eax + 0x4u;  // 00296A26 lea ecx, [eax+0x04]
    Push(c, c.esi);  // 00296A29 push esi
    c.esi = c.ecx + 0x4u;  // 00296A2A lea esi, [ecx+0x04]
    c.edx = c.ecx + 0x8u;  // 00296A2D lea edx, [ecx+0x08]
    W32(c.ecx + 0xCu, c.esi);  // 00296A30 mov [ecx+0x0C], esi
    c.ecx = c.ecx + 0x10u;  // 00296A33 add ecx, 0x10
    W32(c.ecx - 0x10u, 0x0u);  // 00296A36 mov dword ptr [ecx-0x10], 0x00
    W32(c.esi, c.edx);  // 00296A3D mov [esi], edx
    W32(c.edx, 0x0u);  // 00296A3F mov dword ptr [edx], 0x00
    c.esi = c.ecx + 0x4u;  // 00296A45 lea esi, [ecx+0x04]
    c.edx = c.ecx + 0x8u;  // 00296A48 lea edx, [ecx+0x08]
    W32(c.esi, c.edx);  // 00296A4B mov [esi], edx
    W32(c.ecx + 0xCu, c.esi);  // 00296A4D mov [ecx+0x0C], esi
    W32(c.ecx, 0x0u);  // 00296A50 mov dword ptr [ecx], 0x00
    W32(c.edx, 0x0u);  // 00296A56 mov dword ptr [edx], 0x00
    c.esi = Pop(c);  // 00296A5C pop esi
    return Ret(c);  // 00296A5D ret
}

// Stream_IsIdleUnflagged (00296CF0): 1 when bit 1 of +0x50 is clear and +0 is 0, else 0 (in: EAX)
void Stream_IsIdleUnflagged(X86Context& c) {
    c.ecx = R32(c.eax + 0x50u);  // 00296CF0 mov ecx, [eax+0x50]
    c.ecx = c.ecx >> 1u;  // 00296CF3 shr ecx, 0x01
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_00296D05;  // 00296CF8 jnz 0x00296D05
    if (R32(c.eax) != 0x0u) goto loc_00296D05;  // 00296CFD jnz 0x00296D05
    c.eax = 0x1u;  // 00296CFF mov eax, 0x01
    return Ret(c);  // 00296D04 ret
loc_00296D05:
    c.eax = 0u;  // 00296D05 xor eax, eax
    return Ret(c);  // 00296D07 ret
}

// Pack_RelocateIntoSlot2 (00296DC0): the pack (esi): table (+0x18) relocated and stored in slot (second argument) of
// the first (ret 8) (in: ESI)
void Pack_RelocateIntoSlot2(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);  // 00296DC0 mov ecx, [esi+0x18]
    c.ecx = c.ecx + c.esi;  // 00296DC3 add ecx, esi
    Push(c, c.esi);  // 00296DC5 push esi
    W32(c.esi + 0x18u, c.ecx);  // 00296DC6 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x00296DCE);  // 00296DC9 call 0x00055B00
    c.eax = R32(c.esp + 0x4u);  // 00296DCE mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00296DD2 mov ecx, [esp+0x08]
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);  // 00296DD6 mov [eax+ecx*4+0x04], esi
    return Ret(c, 0x8);  // 00296DDA ret 0x08
}

// Pack_RelocateIntoSlot3 (00296E30): the same for another pack type (ret 8) (in: ESI)
void Pack_RelocateIntoSlot3(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);  // 00296E30 mov ecx, [esi+0x18]
    c.ecx = c.ecx + c.esi;  // 00296E33 add ecx, esi
    Push(c, c.esi);  // 00296E35 push esi
    W32(c.esi + 0x18u, c.ecx);  // 00296E36 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x00296E3E);  // 00296E39 call 0x00055B00
    c.eax = R32(c.esp + 0x4u);  // 00296E3E mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00296E42 mov ecx, [esp+0x08]
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);  // 00296E46 mov [eax+ecx*4+0x04], esi
    return Ret(c, 0x8);  // 00296E4A ret 0x08
}

// Zone_LookupValue (00298440): the +4 of the entry for key ecx in zone eax of the zone table (0x95F5D8), 0 when
// missing (in: EAX, ECX)
void Zone_LookupValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00298440 push ecx
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 00298444 push esi
    W32(c.esp + 0x4u, c.ecx);  // 00298445 mov [esp+0x04], ecx
    if (ua == ub) goto loc_00298484;  // 00298449 jz 0x00298484
    c.edx = R32(0x95F5D8u);  // 0029844B mov edx, [0x0095F5D8]
    c.esi = R32(c.edx + c.eax * 4 + 0x4u);  // 00298451 mov esi, [edx+eax*4+0x04]
    if (c.esi == 0) goto loc_00298484;  // 00298457 jz 0x00298484
    c.eax = c.esp + 0x4u;  // 00298459 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0029845D push eax
    c.ecx = c.esi + 0x8u;  // 0029845E lea ecx, [esi+0x08]
    Push(c, c.ecx);  // 00298461 push ecx
    CallAt(c, 0x000231F0, 0x00298467);  // 00298462 call 0x000231F0
    if (c.eax == 0) goto loc_00298484;  // 00298469 jz 0x00298484
    c.eax = R32(c.eax);  // 0029846B mov eax, [eax]
    if (c.eax >= R32(c.esi + 0x10u)) {  // 00298470 jb 0x00298474
        c.eax = 0u;  // 00298472 xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 00298474 mov edx, [esi+0x14]
    c.eax = R32(c.edx + c.eax * 4);  // 00298477 mov eax, [edx+eax*4]
    if (c.eax == 0) goto loc_00298484;  // 0029847C jz 0x00298484
    c.eax = R32(c.eax + 0x4u);  // 0029847E mov eax, [eax+0x04]
    c.esi = Pop(c);  // 00298481 pop esi
    c.ecx = Pop(c);  // 00298482 pop ecx
    return Ret(c);  // 00298483 ret
loc_00298484:
    c.eax = 0u;  // 00298484 xor eax, eax
    c.esi = Pop(c);  // 00298486 pop esi
    c.ecx = Pop(c);  // 00298487 pop ecx
    return Ret(c);  // 00298488 ret
}

// Zone_FindAssetByName (00298490): (EAX zone index or -1, ECX name hash): the zone's asset of that hash, its loaded
// data (+0x8) or else its default (+0xC); 0 when not found (in: ECX, EAX)
void Zone_FindAssetByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00298490 push ecx
    Push(c, c.edi);  // 00298491 push edi
    c.edi = 0u;  // 00298492 xor edi, edi
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00298497 mov [esp+0x04], ecx
    if (ua != ub) {  // 0029849B jz 0x002984DF
        c.edx = R32(0x95F5D8u);  // 0029849D mov edx, [0x0095F5D8]
        Push(c, c.esi);  // 002984A3 push esi
        c.esi = R32(c.edx + c.eax * 4 + 0x4u);  // 002984A4 mov esi, [edx+eax*4+0x04]
        if (c.esi == 0) goto loc_002984E4;  // 002984AA jz 0x002984E4
        c.eax = c.esp + 0x8u;  // 002984AC lea eax, [esp+0x08]
        Push(c, c.eax);  // 002984B0 push eax
        c.ecx = c.esi + 0x8u;  // 002984B1 lea ecx, [esi+0x08]
        Push(c, c.ecx);  // 002984B4 push ecx
        CallAt(c, 0x000231F0, 0x002984BA);  // 002984B5 call 0x000231F0
        if (c.eax == 0) goto loc_002984E4;  // 002984BC jz 0x002984E4
        c.eax = R32(c.eax);  // 002984BE mov eax, [eax]
        if (c.eax >= R32(c.esi + 0x10u)) {  // 002984C3 jb 0x002984C7
            c.eax = 0u;  // 002984C5 xor eax, eax
        }
        c.edx = R32(c.esi + 0x14u);  // 002984C7 mov edx, [esi+0x14]
        c.ecx = R32(c.edx + c.eax * 4);  // 002984CA mov ecx, [edx+eax*4]
        if (c.ecx == 0) goto loc_002984E4;  // 002984CF jz 0x002984E4
        c.eax = R32(c.ecx + 0x8u);  // 002984D1 mov eax, [ecx+0x08]
        if (c.eax != 0) goto loc_002984E6;  // 002984D6 jnz 0x002984E6
        c.eax = R32(c.ecx + 0xCu);  // 002984D8 mov eax, [ecx+0x0C]
        c.esi = Pop(c);  // 002984DB pop esi
        c.edi = Pop(c);  // 002984DC pop edi
        c.ecx = Pop(c);  // 002984DD pop ecx
        return Ret(c);  // 002984DE ret
    }
    c.eax = c.edi;  // 002984DF mov eax, edi
    c.edi = Pop(c);  // 002984E1 pop edi
    c.ecx = Pop(c);  // 002984E2 pop ecx
    return Ret(c);  // 002984E3 ret
loc_002984E4:
    c.eax = c.edi;  // 002984E4 mov eax, edi
loc_002984E6:
    c.esi = Pop(c);  // 002984E6 pop esi
    c.edi = Pop(c);  // 002984E7 pop edi
    c.ecx = Pop(c);  // 002984E8 pop ecx
    return Ret(c);  // 002984E9 ret
}

// Stream_LoadTabled_00298570 (00298570)
// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled_00298570(X86Context& c) {
    Push(c, c.esi);  // 00298570 push esi
    c.esi = R32(c.esp + 0xCu);  // 00298571 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x18u);  // 00298575 mov ecx, [esi+0x18]
    Push(c, c.edi);  // 00298578 push edi
    c.edi = R32(0x95F5D4u);  // 00298579 mov edi, [0x0095F5D4]
    c.ecx = c.ecx + c.esi;  // 0029857F add ecx, esi
    Push(c, c.esi);  // 00298581 push esi
    W32(c.esi + 0x18u, c.ecx);  // 00298582 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x0029858A);  // 00298585 call 0x00055B00
    c.eax = R32(c.esp + 0x18u);  // 0029858A mov eax, [esp+0x18]
    W32(c.edi + c.eax * 4 + 0x4u, c.esi);  // 0029858E mov [edi+eax*4+0x04], esi
    c.edi = Pop(c);  // 00298592 pop edi
    c.esi = Pop(c);  // 00298593 pop esi
    return Ret(c);  // 00298594 ret
}

// Zone_FindAssetByNameThunk (002B8980): a jump to Zone_FindAssetByName
void Zone_FindAssetByNameThunk(X86Context& c) {
    return Jump(c, 0x00298490);  // 002B8980 jmp 0x00298490
}

// Stream_RelocateDcg (002CAA40)
// Stream_RelocateDcg: a decal group file relocated (0x1cf50 with an alignment of 8 on the frame), put in its manager's
// slot, and every group's (0x50 bytes from +4) entries (0x40 bytes) given their vtable 0x8325ec and their flags fixed:
// 0x1000000 cleared, then 0x4000 turned into 0x1000000
void Stream_RelocateDcg(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CAA40 push ebp
    c.ebp = c.esp;  // 002CAA41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CAA43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 002CAA46 sub esp, 0x14
    Push(c, c.ebx);  // 002CAA49 push ebx
    Push(c, c.esi);  // 002CAA4A push esi
    Push(c, c.edi);  // 002CAA4B push edi
    c.edi = c.eax;  // 002CAA4C mov edi, eax
    Push(c, c.edi);  // 002CAA4E push edi
    c.esi = c.esp + 0x20u;  // 002CAA4F lea esi, [esp+0x20]
    W32(c.esp + 0x20u, 0x8u);  // 002CAA53 mov dword ptr [esp+0x20], 0x08
    CallAt(c, 0x0001CF50, 0x002CAA60);  // 002CAA5B call 0x0001CF50
    c.eax = R32(c.ebp + 0x8u);  // 002CAA60 mov eax, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 002CAA63 mov ecx, [ebp+0x0C]
    W32(c.eax + c.ecx * 4 + 0x4u, c.edi);  // 002CAA66 mov [eax+ecx*4+0x04], edi
    c.ecx = R32(c.edi);  // 002CAA6A mov ecx, [edi]
    c.eax = 0u;  // 002CAA6C xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002CAA70 mov [esp+0x1C], eax
    if (ua <= ub) goto loc_002CAAEF;  // 002CAA74 jbe 0x002CAAEF
    W32(c.esp + 0x18u, c.eax);  // 002CAA76 mov [esp+0x18], eax
    // 002CAA7A lea ebx, [ebx] (filler)
loc_002CAA80:
    c.edx = R32(c.edi + 0x4u);  // 002CAA80 mov edx, [edi+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 002CAA83 mov ecx, [esp+0x18]
    c.eax = R32(c.edx + c.ecx * 1);  // 002CAA87 mov eax, [edx+ecx*1]
    c.edx = c.edx + c.ecx;  // 002CAA8A add edx, ecx
    c.ebx = 0u;  // 002CAA8C xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_002CAAD5;  // 002CAA90 jbe 0x002CAAD5
    c.esi = 0u;  // 002CAA92 xor esi, esi
loc_002CAA94:
    c.eax = R32(c.edx + 0x4u);  // 002CAA94 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + c.esi * 1 + 0x8u);  // 002CAA97 mov ecx, [eax+esi*1+0x08]
    c.eax = c.eax + c.esi;  // 002CAA9B add eax, esi
    ua = c.ecx; ub = 0x1000000u;
    W32(c.eax, 0x8325ECu);  // 002CAAA3 mov dword ptr [eax], 0x8325EC
    if ((ua & ub) != 0) {  // 002CAAA9 jz 0x002CAAB4
        c.ecx = c.ecx & 0xFEFFFFFFu;  // 002CAAAB and ecx, 0xFEFFFFFF
        W32(c.eax + 0x8u, c.ecx);  // 002CAAB1 mov [eax+0x08], ecx
    }
    c.ecx = R32(c.eax + 0x8u);  // 002CAAB4 mov ecx, [eax+0x08]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) != 0) {  // 002CAABA jz 0x002CAACB
        c.ecx = c.ecx & 0xFFFFBFFFu;  // 002CAABC and ecx, 0xFFFFBFFF
        c.ecx = c.ecx | 0x1000000u;  // 002CAAC2 or ecx, 0x1000000
        W32(c.eax + 0x8u, c.ecx);  // 002CAAC8 mov [eax+0x08], ecx
    }
    c.eax = R32(c.edx);  // 002CAACB mov eax, [edx]
    c.ebx = c.ebx + 1u;  // 002CAACD inc ebx
    c.esi = c.esi + 0x40u;  // 002CAACE add esi, 0x40
    if (c.ebx < c.eax) goto loc_002CAA94;  // 002CAAD3 jb 0x002CAA94
loc_002CAAD5:
    c.eax = R32(c.esp + 0x1Cu);  // 002CAAD5 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 002CAAD9 mov edx, [esp+0x18]
    c.ecx = R32(c.edi);  // 002CAADD mov ecx, [edi]
    c.eax = c.eax + 1u;  // 002CAADF inc eax
    c.edx = c.edx + 0x50u;  // 002CAAE0 add edx, 0x50
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 002CAAE5 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 002CAAE9 mov [esp+0x18], edx
    if (ua < ub) goto loc_002CAA80;  // 002CAAED jb 0x002CAA80
loc_002CAAEF:
    c.edi = Pop(c);  // 002CAAEF pop edi
    c.esi = Pop(c);  // 002CAAF0 pop esi
    c.ebx = Pop(c);  // 002CAAF1 pop ebx
    c.esp = c.ebp;  // 002CAAF2 mov esp, ebp
    c.ebp = Pop(c);  // 002CAAF4 pop ebp
    return Ret(c, 0x8);  // 002CAAF5 ret 0x08
}

// CallAt_qcommon_glue (002CABA0)
// CallScratch with its arguments pushed from esp, the game's own stack position at that call
void CallAt_qcommon_glue(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 002CABA0 mov eax, [esp+0x10]
    c.ecx = R32(0x95F500u);  // 002CABA4 mov ecx, [0x0095F500]
    Push(c, c.eax);  // 002CABAA push eax
    c.eax = R32(c.esp + 0xCu);  // 002CABAB mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 002CABAF push ecx
    CallAt(c, 0x002CAA40, 0x002CABB5);  // 002CABB0 call 0x002CAA40
    return Ret(c);  // 002CABB5 ret
}

// Scn_LoadZoneData (002EE600): a zone's scene data (eax) relocated (table ebx +0x4C) and stored at table + 4 + zone
// (edi) * 4, its free block handed to the zone's memory context, the byte list cleared, then Scn_SpawnZone and table
// +0x194 set (in: EAX, EBX, EDI)
void Scn_LoadZoneData(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002EE600 push esi
    c.esi = c.eax;  // 002EE601 mov esi, eax
    c.edx = R32(c.esi + 0x4Cu);  // 002EE603 mov edx, [esi+0x4C]
    c.edx = c.edx + c.esi;  // 002EE606 add edx, esi
    Push(c, c.esi);  // 002EE608 push esi
    c.ecx = c.edx;  // 002EE609 mov ecx, edx
    W32(c.esi + 0x4Cu, c.edx);  // 002EE60B mov [esi+0x4C], edx
    CallAt(c, 0x00055B00, 0x002EE613);  // 002EE60E call 0x00055B00
    W32(c.ebx + c.edi * 4 + 0x4u, c.esi);  // 002EE613 mov [ebx+edi*4+0x04], esi
    c.ecx = R32(c.esi + 0x48u);  // 002EE617 mov ecx, [esi+0x48]
    if (c.ecx == 0) goto loc_002EE63D;  // 002EE61C jz 0x002EE63D
    if (int32_t(c.edi) < 0) goto loc_002EE632;  // 002EE620 jl 0x002EE632
    if (int32_t(c.edi) >= int32_t(0x63u)) goto loc_002EE632;  // 002EE625 jnl 0x002EE632
    c.eax = R32(0x95F638u);  // 002EE627 mov eax, [0x0095F638]
    c.eax = R32(c.eax + c.edi * 4 + 0x38u);  // 002EE62C mov eax, [eax+edi*4+0x38]
    goto loc_002EE634;  // 002EE630 jmp 0x002EE634
loc_002EE632:
    c.eax = 0u;  // 002EE632 xor eax, eax
loc_002EE634:
    c.edx = R32(c.esi + 0x8u);  // 002EE634 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 002EE637 push ecx
    CallAt(c, 0x0028D860, 0x002EE63D);  // 002EE638 call 0x0028D860
loc_002EE63D:
    c.ecx = R32(c.esi + 0x40u);  // 002EE63D mov ecx, [esi+0x40]
    c.esi = c.esi + 0x40u;  // 002EE640 add esi, 0x40
    c.eax = 0u;  // 002EE643 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002EE666;  // 002EE647 jbe 0x002EE666
    // 002EE649 lea esp, [esp] (filler)
loc_002EE650:
    ua = c.eax; ub = R32(c.esi);
    c.ecx = c.eax;  // 002EE652 mov ecx, eax
    if (ua >= ub) {  // 002EE654 jb 0x002EE658
        c.ecx = 0u;  // 002EE656 xor ecx, ecx
    }
    c.edx = R32(c.esi + 0x4u);  // 002EE658 mov edx, [esi+0x04]
    W8(c.ecx + c.edx * 1, uint8_t(0x0u));  // 002EE65B mov byte ptr [ecx+edx*1], 0x00
    c.ecx = R32(c.esi);  // 002EE65F mov ecx, [esi]
    c.eax = c.eax + 1u;  // 002EE661 inc eax
    if (c.eax < c.ecx) goto loc_002EE650;  // 002EE664 jb 0x002EE650
loc_002EE666:
    Push(c, c.edi);  // 002EE666 push edi
    Push(c, c.ebx);  // 002EE667 push ebx
    CallAt(c, 0x002EE550, 0x002EE66D);  // 002EE668 call 0x002EE550
    if (R32(c.esi) > 0x0u) {  // 002EE670 jbe 0x002EE678
        W32(c.ebx + 0x194u, c.esi);  // 002EE672 mov [ebx+0x194], esi
    }
    c.esi = Pop(c);  // 002EE678 pop esi
    return Ret(c);  // 002EE679 ret
}

// Stream_LoadScn (002EE680): (load handler): with scn_zoneScenes (0x0095f4f8).
void Stream_LoadScn(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002EE680 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 002EE684 push ebx
    c.ebx = R32(0x95F4F8u);  // 002EE685 mov ebx, [0x0095F4F8]
    Push(c, c.edi);  // 002EE68B push edi
    c.edi = R32(c.esp + 0x18u);  // 002EE68C mov edi, [esp+0x18]
    CallAt(c, 0x002EE600, 0x002EE695);  // 002EE690 call 0x002EE600
    c.edi = Pop(c);  // 002EE695 pop edi
    c.ebx = Pop(c);  // 002EE696 pop ebx
    return Ret(c);  // 002EE697 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00024DF0) { decomp::exact::Stream_PointInAnyBox(ctx); }
DECOMP_FUNC(00024E40) { decomp::exact::Stream_SetLoadProgress(ctx); }
DECOMP_FUNC(00024ED0) { decomp::exact::ZoneMap_Lookup(ctx); }
DECOMP_FUNC(00024F20) { decomp::exact::ZoneMap_Lookup_00024F20(ctx); }
DECOMP_FUNC(00024F70) { decomp::exact::ZoneMap_Lookup_00024F70(ctx); }
DECOMP_FUNC(00024FC0) { decomp::exact::ZoneMap_Lookup_00024FC0(ctx); }
DECOMP_FUNC(00025010) { decomp::exact::ZoneMap_Lookup_00025010(ctx); }
DECOMP_FUNC(00025060) { decomp::exact::ZoneMap_Lookup_00025060(ctx); }
DECOMP_FUNC(00025100) { decomp::exact::ZoneMap_Lookup_00025100(ctx); }
DECOMP_FUNC(00025150) { decomp::exact::ZoneMap_Lookup_00025150(ctx); }
DECOMP_FUNC(00025330) { decomp::exact::FixedStr512_BaseName(ctx); }
DECOMP_FUNC(00025B10) { decomp::exact::ZoneManager_Find(ctx); }
DECOMP_FUNC(00025B50) { decomp::exact::ZoneManager_Add(ctx); }
DECOMP_FUNC(00025BB0) { decomp::exact::ZoneManager_Find_00025BB0(ctx); }
DECOMP_FUNC(00025BF0) { decomp::exact::ZoneManager_Add_00025BF0(ctx); }
DECOMP_FUNC(00025C50) { decomp::exact::ZoneManager_Find_00025C50(ctx); }
DECOMP_FUNC(00025C90) { decomp::exact::ZoneManager_Add_00025C90(ctx); }
DECOMP_FUNC(00025D30) { decomp::exact::ZoneManager_Add_00025D30(ctx); }
DECOMP_FUNC(00025E30) { decomp::exact::ZoneManager_Find_00025E30(ctx); }
DECOMP_FUNC(00025E70) { decomp::exact::ZoneManager_Add_00025E70(ctx); }
DECOMP_FUNC(00025ED0) { decomp::exact::ZoneManager_Find_00025ED0(ctx); }
DECOMP_FUNC(00025F10) { decomp::exact::ZoneManager_Add_00025F10(ctx); }
DECOMP_FUNC(000554B0) { decomp::exact::Func_000554B0(ctx); }
DECOMP_FUNC(000554E0) { decomp::exact::MemStream_Destroy(ctx); }
DECOMP_FUNC(00055590) { decomp::exact::MemStream_Read(ctx); }
DECOMP_FUNC(0028E5E0) { decomp::exact::Stream_ShutdownList(ctx); }
DECOMP_FUNC(0028E690) { decomp::exact::Stream_AddNamedAssetToZone(ctx); }
DECOMP_FUNC(0028E6E0) { decomp::exact::Stream_AddClipSetToZone(ctx); }
DECOMP_FUNC(0028E740) { decomp::exact::Stream_AddNamedAssetToZone_0028E740(ctx); }
DECOMP_FUNC(0028E790) { decomp::exact::Stream_AddNamedAssetToZone_0028E790(ctx); }
DECOMP_FUNC(0028E7E0) { decomp::exact::Stream_AddMeshFileToZone(ctx); }
DECOMP_FUNC(0028E880) { decomp::exact::Stream_AddMeshToZone(ctx); }
DECOMP_FUNC(0028E930) { decomp::exact::Stream_AddTextureToZone(ctx); }
DECOMP_FUNC(0028E9D0) { decomp::exact::Stream_RelocateRawPack(ctx); }
DECOMP_FUNC(0028E9F0) { decomp::exact::Stream_RelocateZonePack(ctx); }
DECOMP_FUNC(0028EA20) { decomp::exact::Stream_FindZoneRawFile(ctx); }
DECOMP_FUNC(0028EAA0) { decomp::exact::Stream_AddZoneRawFile(ctx); }
DECOMP_FUNC(0028ED60) { decomp::exact::Stream_FindZoneRawFileGlobal(ctx); }
DECOMP_FUNC(0028ED80) { decomp::exact::Stream_AddZoneRawFileGlobal(ctx); }
DECOMP_FUNC(0028EDA0) { decomp::exact::Stream_RelocateRawPackGlobal(ctx); }
DECOMP_FUNC(0028EDD0) { decomp::exact::Stream_RelocateZonePackGlobal(ctx); }
DECOMP_FUNC(0028EE00) { decomp::exact::Stream_LoadStb(ctx); }
DECOMP_FUNC(0028EE20) { decomp::exact::Stream_LoadTabled(ctx); }
DECOMP_FUNC(0028EE50) { decomp::exact::Stream_LoadIb(ctx); }
DECOMP_FUNC(0028EE80) { decomp::exact::Stream_LoadBmips(ctx); }
DECOMP_FUNC(0028EEB0) { decomp::exact::Stream_HashFileName(ctx); }
DECOMP_FUNC(0028F480) { decomp::exact::StreamRequest_Abort(ctx); }
DECOMP_FUNC(0028F4B0) { decomp::exact::Stream_InitSmallHeaps(ctx); }
DECOMP_FUNC(0028F620) { decomp::exact::ZoneGraph_Init(ctx); }
DECOMP_FUNC(0028F6C0) { decomp::exact::MemContext_Push(ctx); }
DECOMP_FUNC(0028F850) { decomp::exact::Stream_CollectSearchZones_r(ctx); }
DECOMP_FUNC(0028FB10) { decomp::exact::Stream_ListSearchZones(ctx); }
DECOMP_FUNC(0028FBC0) { decomp::exact::Stream_Call28E610(ctx); }
DECOMP_FUNC(0028FBE0) { decomp::exact::Stream_RegisterFont(ctx); }
DECOMP_FUNC(0028FC60) { decomp::exact::CallScratch(ctx); }
DECOMP_FUNC(0028FC80) { decomp::exact::Stream_CreateResourceManager(ctx); }
DECOMP_FUNC(0028FCB0) { decomp::exact::Stream_RegisterFontGlobal(ctx); }
DECOMP_FUNC(0028FD00) { decomp::exact::Stream_SetZoneDistancesFromMask(ctx); }
DECOMP_FUNC(0028FDB0) { decomp::exact::Stream_UpdateZoneDistances(ctx); }
DECOMP_FUNC(0028FF70) { decomp::exact::MemContext_ListActive(ctx); }
DECOMP_FUNC(00290140) { decomp::exact::MemContext_ListActiveIfAny(ctx); }
DECOMP_FUNC(00290150) { decomp::exact::Stream_FindEffect(ctx); }
DECOMP_FUNC(002901F0) { decomp::exact::Stream_FindSkel(ctx); }
DECOMP_FUNC(00290400) { decomp::exact::Stream_FindInSearchZones(ctx); }
DECOMP_FUNC(002904B0) { decomp::exact::Stream_FindInZones(ctx); }
DECOMP_FUNC(00290620) { decomp::exact::Stream_FindTexture(ctx); }
DECOMP_FUNC(002906F0) { decomp::exact::Stream_LoadLpth(ctx); }
DECOMP_FUNC(00290730) { decomp::exact::Stream_LoadXmb(ctx); }
DECOMP_FUNC(00290760) { decomp::exact::Stream_LoadXbanim(ctx); }
DECOMP_FUNC(002907F0) { decomp::exact::Stream_LoadXbskel(ctx); }
DECOMP_FUNC(00290860) { decomp::exact::Stream_LoadTexture(ctx); }
DECOMP_FUNC(00290920) { decomp::exact::Stream_LoadMeshFile(ctx); }
DECOMP_FUNC(00296A20) { decomp::exact::ListPair_Init(ctx); }
DECOMP_FUNC(00296CF0) { decomp::exact::Stream_IsIdleUnflagged(ctx); }
DECOMP_FUNC(00296DC0) { decomp::exact::Pack_RelocateIntoSlot2(ctx); }
DECOMP_FUNC(00296E30) { decomp::exact::Pack_RelocateIntoSlot3(ctx); }
DECOMP_FUNC(00298440) { decomp::exact::Zone_LookupValue(ctx); }
DECOMP_FUNC(00298490) { decomp::exact::Zone_FindAssetByName(ctx); }
DECOMP_FUNC(00298570) { decomp::exact::Stream_LoadTabled_00298570(ctx); }
DECOMP_FUNC(002B8980) { decomp::exact::Zone_FindAssetByNameThunk(ctx); }
DECOMP_FUNC(002CAA40) { decomp::exact::Stream_RelocateDcg(ctx); }
DECOMP_FUNC(002CABA0) { decomp::exact::CallAt_qcommon_glue(ctx); }
DECOMP_FUNC(002EE600) { decomp::exact::Scn_LoadZoneData(ctx); }
DECOMP_FUNC(002EE680) { decomp::exact::Stream_LoadScn(ctx); }
