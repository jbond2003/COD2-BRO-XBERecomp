// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000D0E40 (000D0E40)
// Save_GetOpState
void Func_000D0E40(X86Context& c) {
    c.eax = R32(0x920AF4u);  // 000D0E40 mov eax, [0x00920AF4]
    return Ret(c);  // 000D0E45 ret
}

// Save_SetDriveNames (000D0E60)
// the drive name of every port copied from names (0x40 bytes each, by port); ecx's low byte the last zero copied
void Save_SetDriveNames(X86Context& c) {
    Push(c, c.ebx);  // 000D0E60 push ebx
    CallAt(c, 0x000D13C0, 0x000D0E66);  // 000D0E61 call 0x000D13C0
    c.ebx = c.eax;  // 000D0E66 mov ebx, eax
    CallAt(c, 0x000D13D0, 0x000D0E6D);  // 000D0E68 call 0x000D13D0
    if (int32_t(c.ebx) > int32_t(c.eax)) goto loc_000D0EA0;  // 000D0E6F jnle 0x000D0EA0
    c.eax = R32(c.esp + 0x8u);  // 000D0E71 mov eax, [esp+0x08]
    Push(c, c.esi);  // 000D0E75 push esi
    Push(c, c.edi);  // 000D0E76 push edi
    c.edi = c.ebx;  // 000D0E77 mov edi, ebx
    c.edi = c.edi << 6u;  // 000D0E79 shl edi, 0x06
    c.esi = 0x920860u;  // 000D0E7C mov esi, 0x920860
    c.edi = c.edi + c.eax;  // 000D0E81 add edi, eax
    c.esi = c.esi - c.eax;  // 000D0E83 sub esi, eax
loc_000D0E85:
    c.eax = c.edi;  // 000D0E85 mov eax, edi
loc_000D0E87:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000D0E87 mov cl, byte ptr [eax]
    W8(c.esi + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 000D0E89 mov byte ptr [esi+eax*1], cl
    c.eax = c.eax + 1u;  // 000D0E8C inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000D0E87;  // 000D0E8F jnz 0x000D0E87
    c.ebx = c.ebx + 1u;  // 000D0E91 inc ebx
    c.edi = c.edi + 0x40u;  // 000D0E92 add edi, 0x40
    CallAt(c, 0x000D13D0, 0x000D0E9A);  // 000D0E95 call 0x000D13D0
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_000D0E85;  // 000D0E9C jle 0x000D0E85
    c.edi = Pop(c);  // 000D0E9E pop edi
    c.esi = Pop(c);  // 000D0E9F pop esi
loc_000D0EA0:
    c.ebx = Pop(c);  // 000D0EA0 pop ebx
    return Ret(c);  // 000D0EA1 ret
}

// SaveRequest_Reset (000D11D0)
// SaveRequest_SetFileName and SaveRequest_Init: the request's file name copied from name and its file list emptied;
// returns the address past name's zero
void SaveRequest_Reset(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000D11D0 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 000D11D4 push ebx
    c.eax = c.ecx;  // 000D11D5 mov eax, ecx
    Push(c, c.esi);  // 000D11D7 push esi
    c.esi = c.eax + 0x248u;  // 000D11D8 lea esi, [eax+0x248]
    c.esi = c.esi - c.edx;  // 000D11DE sub esi, edx
    c.ecx = 0u;  // 000D11E0 xor ecx, ecx
loc_000D11E2:
    SetLow8(c.ebx, uint32_t(R8(c.edx)));  // 000D11E2 mov bl, byte ptr [edx]
    W8(c.esi + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 000D11E4 mov byte ptr [esi+edx*1], bl
    c.edx = c.edx + 1u;  // 000D11E7 inc edx
    if ((c.ebx & 0xFF) != (c.ecx & 0xFF)) goto loc_000D11E2;  // 000D11EA jnz 0x000D11E2
    c.esi = Pop(c);  // 000D11EC pop esi
    W32(c.eax + 0x240u, c.ecx);  // 000D11ED mov [eax+0x240], ecx
    W32(c.eax + 0x244u, c.ecx);  // 000D11F3 mov [eax+0x244], ecx
    c.ebx = Pop(c);  // 000D11F9 pop ebx
    return Ret(c, 0x4);  // 000D11FA ret 0x04
}

// Save_TranslateError (000D1360)
// a device error as the game's own code: none 0, 0x70 (disk full) -3, 0x55 -17, 0x48f -10, anything else -1
void Save_TranslateError(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000D1360 mov eax, [esp+0x04]
    if (int32_t(c.eax) <= int32_t(0x70u)) {  // 000D1367 jnle 0x000D1383
        if (c.eax != 0x70u) {  // 000D1369 jz 0x000D137D
            if (c.eax != 0) {  // 000D136D jz 0x000D137A
                if (c.eax != 0x55u) goto loc_000D138A;  // 000D1372 jnz 0x000D138A
                c.eax = 0xFFFFFFEFu;  // 000D1374 mov eax, 0xFFFFFFEF
                return Ret(c);  // 000D1379 ret
            }
            c.eax = 0u;  // 000D137A xor eax, eax
            return Ret(c);  // 000D137C ret
        }
        c.eax = 0xFFFFFFFDu;  // 000D137D mov eax, 0xFFFFFFFD
        return Ret(c);  // 000D1382 ret
    }
    if (c.eax == 0x48Fu) goto loc_000D138E;  // 000D1388 jz 0x000D138E
loc_000D138A:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D138A or eax, 0xFFFFFFFF
    return Ret(c);  // 000D138D ret
loc_000D138E:
    c.eax = 0xFFFFFFF6u;  // 000D138E mov eax, 0xFFFFFFF6
    return Ret(c);  // 000D1393 ret
}

// Save_LastPort (000D13D0)
// Save_LastPort
void Save_LastPort(X86Context& c) {
    c.eax = 0x8u;  // 000D13D0 mov eax, 0x08
    return Ret(c);  // 000D13D5 ret
}

// BytesToBlocks (000D1610)
// a size of bytes (64 bits, lo and hi) in 16 KB blocks, rounded up; ecx the high word, as the game leaves it
void BytesToBlocks(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000D1610 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 000D1614 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x3FFFu;  // 000D1618 add eax, 0x3FFF
    c.ecx = c.ecx + (c.eax < 0x3FFFu ? 1u : 0u);  // 000D161D adc ecx, 0x00
    { uint32_t a = c.eax, b = c.ecx; uint32_t c_ = (uint32_t)(0xEu) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.eax = (uint32_t)(r); } }  // 000D1620 shrd eax, ecx, 0x0E
    c.ecx = c.ecx >> 14u;  // 000D1624 shr ecx, 0x0E
    return Ret(c);  // 000D1627 ret
}

// Save_PortToDevice (000D1630)
// port 0..8 as its controller (port / 2) and slot (port % 2): 0 and both written, else -18 and nothing written. The
// game reads the controller from a table of four on its stack, so port 8 reads the word past it: the return address
// (ret, the word at the entry esp). ecx and edx as the game leaves them
void Save_PortToDevice(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000D1630 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000D1634 xor edx, edx
    c.esp = c.esp - 0x18u;  // 000D1636 sub esp, 0x18
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_000D1693;  // 000D163B jl 0x000D1693
    if (int32_t(c.ecx) > int32_t(0x8u)) goto loc_000D1693;  // 000D1640 jnle 0x000D1693
    c.eax = 0x1u;  // 000D1642 mov eax, 0x01
    W32(c.esp + 0xCu, c.eax);  // 000D1647 mov [esp+0x0C], eax
    W32(c.esp + 0x4u, c.eax);  // 000D164B mov [esp+0x04], eax
    W32(c.esp + 0x8u, c.edx);  // 000D164F mov [esp+0x08], edx
    c.eax = c.ecx;  // 000D1653 mov eax, ecx
    W32(c.esp, c.edx);  // 000D1655 mov [esp], edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000D1658 cdq
    c.eax = c.eax - c.edx;  // 000D1659 sub eax, edx
    c.edx = R32(c.esp + 0x20u);  // 000D165B mov edx, [esp+0x20]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000D165F sar eax, 0x01
    c.ecx = c.ecx & 0x80000001u;  // 000D1661 and ecx, 0x80000001
    ua = c.ecx;
    W32(c.esp + 0x10u, 0x2u);  // 000D1667 mov dword ptr [esp+0x10], 0x02
    W32(c.esp + 0x14u, 0x3u);  // 000D166F mov dword ptr [esp+0x14], 0x03
    c.eax = R32(c.esp + c.eax * 4 + 0x8u);  // 000D1677 mov eax, [esp+eax*4+0x08]
    W32(c.edx, c.eax);  // 000D167B mov [edx], eax
    if (int32_t(ua) < 0) {  // 000D167D jns 0x000D1684
        c.ecx = c.ecx - 1u;  // 000D167F dec ecx
        c.ecx = c.ecx | 0xFFFFFFFEu;  // 000D1680 or ecx, 0xFFFFFFFE
        c.ecx = c.ecx + 1u;  // 000D1683 inc ecx
    }
    c.eax = R32(c.esp + c.ecx * 4);  // 000D1684 mov eax, [esp+ecx*4]
    c.ecx = R32(c.esp + 0x24u);  // 000D1687 mov ecx, [esp+0x24]
    W32(c.ecx, c.eax);  // 000D168B mov [ecx], eax
    c.eax = 0u;  // 000D168D xor eax, eax
    c.esp = c.esp + 0x18u;  // 000D168F add esp, 0x18
    return Ret(c);  // 000D1692 ret
loc_000D1693:
    c.eax = 0xFFFFFFEEu;  // 000D1693 mov eax, 0xFFFFFFEE
    c.esp = c.esp + 0x18u;  // 000D1698 add esp, 0x18
    return Ret(c);  // 000D169B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D0E40) { decomp::exact::Func_000D0E40(ctx); }
DECOMP_FUNC(000D0E60) { decomp::exact::Save_SetDriveNames(ctx); }
DECOMP_FUNC(000D11D0) { decomp::exact::SaveRequest_Reset(ctx); }
DECOMP_FUNC(000D1360) { decomp::exact::Save_TranslateError(ctx); }
DECOMP_FUNC(000D13D0) { decomp::exact::Save_LastPort(ctx); }
DECOMP_FUNC(000D1610) { decomp::exact::BytesToBlocks(ctx); }
DECOMP_FUNC(000D1630) { decomp::exact::Save_PortToDevice(ctx); }
