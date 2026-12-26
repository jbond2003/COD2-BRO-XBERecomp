// qcommon/unzip: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// strcmpcasenosensitive_internal (00056B80)
// the names in eax and edx
void strcmpcasenosensitive_internal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00056B80 push esi
    c.esi = c.eax;  // 00056B81 mov esi, eax
loc_00056B83:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 00056B83 mov cl, byte ptr [edx]
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00056B85 mov al, byte ptr [esi]
    c.edx = c.edx + 1u;  // 00056B87 inc edx
    c.esi = c.esi + 1u;  // 00056B88 inc esi
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x61u)) goto loc_00056B96;  // 00056B8C jl 0x00056B96
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x7Au)) goto loc_00056B96;  // 00056B91 jnle 0x00056B96
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0xE0u);  // 00056B93 add cl, 0xE0
loc_00056B96:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x61u)) goto loc_00056BA0;  // 00056B98 jl 0x00056BA0
    if (int8_t((c.eax & 0xFF)) > int8_t(0x7Au)) goto loc_00056BA0;  // 00056B9C jnle 0x00056BA0
    SetLow8(c.eax, (c.eax & 0xFF) + 0xE0u);  // 00056B9E add al, 0xE0
loc_00056BA0:
    if ((c.ecx & 0xFF) != 0) {  // 00056BA2 jz 0x00056BB5
        if ((c.eax & 0xFF) != 0) {  // 00056BA6 jz 0x00056BAE
            if (int8_t((c.ecx & 0xFF)) < int8_t((c.eax & 0xFF))) goto loc_00056BBB;  // 00056BAA jl 0x00056BBB
            if (int8_t((c.ecx & 0xFF)) <= int8_t((c.eax & 0xFF))) goto loc_00056B83;  // 00056BAC jle 0x00056B83
        }
        c.eax = 0x1u;  // 00056BAE mov eax, 0x01
        c.esi = Pop(c);  // 00056BB3 pop esi
        return Ret(c);  // 00056BB4 ret
    }
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00056BB5 neg al
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 00056BB7 pop esi
    c.eax = ua != 0 ? 0xFFFFFFFFu : 0u;  // 00056BB8 sbb eax, eax (the carry of the neg)
    return Ret(c);  // 00056BBA ret
loc_00056BBB:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00056BBB or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00056BBE pop esi
    return Ret(c);  // 00056BBF ret
}

// unztell (00057810)
// minizip's unztell: how far into the open file the reading is (the bytes given out so far); UNZ_PARAMERROR without a
// file or an open file in it
void unztell(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00057810 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00057816 jz 0x0005781F
        c.eax = R32(c.eax + 0x7Cu);  // 00057818 mov eax, [eax+0x7C]
        if (c.eax != 0) goto loc_00057825;  // 0005781D jnz 0x00057825
    }
    c.eax = 0xFFFFFF9Au;  // 0005781F mov eax, 0xFFFFFF9A
    return Ret(c);  // 00057824 ret
loc_00057825:
    c.eax = R32(c.eax + 0x18u);  // 00057825 mov eax, [eax+0x18]
    return Ret(c);  // 00057828 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00056B80) { decomp::exact::strcmpcasenosensitive_internal(ctx); }
DECOMP_FUNC(00057810) { decomp::exact::unztell(ctx); }
