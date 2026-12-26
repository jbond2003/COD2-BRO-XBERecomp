// qcommon/save_device: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Save_GetFreeSpace (000D1B40): (stack the record filled) the free and the total bytes of the memory unit in use (GetDiskFreeSpaceEx,
// 0x1E9827) and both as blocks of 16 KB, at most 50001; the result kept as the last save result
void Save_GetFreeSpace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x920AF4u);  // 000D1B40 mov eax, [0x00920AF4]
    c.esp = c.esp - 0x18u;  // 000D1B45 sub esp, 0x18
    if (c.eax != 0) {  // 000D1B4A jz 0x000D1B5F
        Push(c, 0xFFFFFFEFu);  // 000D1B4C push 0xFFFFFFEF
        CallAt(c, 0x000D0C50, 0x000D1B53);  // 000D1B4E call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D1B53 add esp, 0x04
        CallAt(c, 0x000D0C40, 0x000D1B5B);  // 000D1B56 call 0x000D0C40
        c.esp = c.esp + 0x18u;  // 000D1B5B add esp, 0x18
        return Ret(c);  // 000D1B5E ret
    }
    CallAt(c, 0x000D16A0, 0x000D1B64);  // 000D1B5F call 0x000D16A0
    Push(c, c.eax);  // 000D1B64 push eax
    CallAt(c, 0x000D0C50, 0x000D1B6A);  // 000D1B65 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1B6A add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1B72);  // 000D1B6D call 0x000D0C40
    if (c.eax == 0) {  // 000D1B74 jnz 0x000D1BA7
        SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1B76 mov al, byte ptr [0x008C02D4]
        c.ecx = c.esp + 0x10u;  // 000D1B7B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 000D1B7F push ecx
        c.edx = c.esp + 0xCu;  // 000D1B80 lea edx, [esp+0x0C]
        W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D1B84 mov byte ptr [0x008C02D8], al
        Push(c, c.edx);  // 000D1B89 push edx
        c.eax = c.esp + 0x8u;  // 000D1B8A lea eax, [esp+0x08]
        Push(c, c.eax);  // 000D1B8E push eax
        Push(c, 0x8C02D8u);  // 000D1B8F push 0x8C02D8
        CallAt(c, 0x001E9827, 0x000D1B99);  // 000D1B94 call 0x001E9827
        if (c.eax != 0) goto loc_000D1BB5;  // 000D1B9B jnz 0x000D1BB5
        Push(c, 0xFFFFFFFFu);  // 000D1B9D push 0xFFFFFFFF
        CallAt(c, 0x000D0C50, 0x000D1BA4);  // 000D1B9F call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D1BA4 add esp, 0x04
    }
    CallAt(c, 0x000D1730, 0x000D1BAC);  // 000D1BA7 call 0x000D1730
    CallAt(c, 0x000D0C40, 0x000D1BB1);  // 000D1BAC call 0x000D0C40
    c.esp = c.esp + 0x18u;  // 000D1BB1 add esp, 0x18
    return Ret(c);  // 000D1BB4 ret
loc_000D1BB5:
    c.eax = R32(c.esp + 0x1Cu);  // 000D1BB5 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp);  // 000D1BB9 mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 000D1BBC mov edx, [esp+0x04]
    W32(c.eax, c.ecx);  // 000D1BC0 mov [eax], ecx
    c.ecx = c.ecx + 0x3FFFu;  // 000D1BC2 add ecx, 0x3FFF
    W32(c.eax + 0x4u, c.edx);  // 000D1BC8 mov [eax+0x04], edx
    c.edx = c.edx + (c.ecx < 0x3FFFu ? 1u : 0u);  // adc edx, 0x00
    { uint32_t a = c.ecx, b = c.edx; uint32_t c_ = (uint32_t)(0xEu) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.ecx = (uint32_t)(r); } }  // 000D1BCE shrd ecx, edx, 0x0E
    c.edx = c.edx >> 14u;  // 000D1BD2 shr edx, 0x0E
    ua = c.ecx; ub = 0xC351u;
    W32(c.eax + 0x10u, c.ecx);  // 000D1BDB mov [eax+0x10], ecx
    if (ua > ub) {  // 000D1BDE jbe 0x000D1BE7
        W32(c.eax + 0x10u, 0xC351u);  // 000D1BE0 mov dword ptr [eax+0x10], 0xC351
    }
    c.ecx = R32(c.esp + 0x8u);  // 000D1BE7 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 000D1BEB mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 000D1BEF mov [eax+0x08], ecx
    c.ecx = c.ecx + 0x3FFFu;  // 000D1BF2 add ecx, 0x3FFF
    W32(c.eax + 0xCu, c.edx);  // 000D1BF8 mov [eax+0x0C], edx
    c.edx = c.edx + (c.ecx < 0x3FFFu ? 1u : 0u);  // adc edx, 0x00
    { uint32_t a = c.ecx, b = c.edx; uint32_t c_ = (uint32_t)(0xEu) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.ecx = (uint32_t)(r); } }  // 000D1BFE shrd ecx, edx, 0x0E
    c.edx = c.edx >> 14u;  // 000D1C02 shr edx, 0x0E
    ua = c.ecx; ub = 0xC351u;
    W32(c.eax + 0x14u, c.ecx);  // 000D1C0B mov [eax+0x14], ecx
    if (ua > ub) {  // 000D1C0E jbe 0x000D1C17
        W32(c.eax + 0x14u, 0xC351u);  // 000D1C10 mov dword ptr [eax+0x14], 0xC351
    }
    W32(c.eax + 0x18u, 0x1u);  // 000D1C17 mov dword ptr [eax+0x18], 0x01
    CallAt(c, 0x000D1730, 0x000D1C23);  // 000D1C1E call 0x000D1730
    Push(c, c.eax);  // 000D1C23 push eax
    CallAt(c, 0x000D0C50, 0x000D1C29);  // 000D1C24 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1C29 add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1C31);  // 000D1C2C call 0x000D0C40
    CallAt(c, 0x000D0C40, 0x000D1C36);  // 000D1C31 call 0x000D0C40
    c.esp = c.esp + 0x18u;  // 000D1C36 add esp, 0x18
    return Ret(c);  // 000D1C39 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D1B40) { decomp::exact::Save_GetFreeSpace(ctx); }
