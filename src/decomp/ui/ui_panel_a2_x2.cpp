// ui/ui_panel: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Panel_Draw (00310010)
// a panel drawn: its pictures (+0x44) but the one at +0x18, then, unless its texts are hidden (+0x1c), each text
// (+0x44, and +0x3c when that drew nothing). eax as the game's code leaves it
void Panel_Draw(X86Context& c) {
    c.eax = R32(c.esi + 0x8u);  // 00310010 mov eax, [esi+0x08]
    Push(c, c.edi);  // 00310013 push edi
    c.edi = 0u;  // 00310014 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00310037;  // 00310018 jbe 0x00310037
    // 0031001A lea ebx, [ebx] (filler)
loc_00310020:
    if (c.edi != R32(c.esi + 0x18u)) {  // 00310023 jz 0x0031002F
        c.eax = R32(c.esi);  // 00310025 mov eax, [esi]
        c.ecx = R32(c.eax + c.edi * 4);  // 00310027 mov ecx, [eax+edi*4]
        c.edx = R32(c.ecx);  // 0031002A mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x0031002F);  // 0031002C call [edx+0x44]
    }
    c.eax = R32(c.esi + 0x8u);  // 0031002F mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 00310032 inc edi
    if (c.edi < c.eax) goto loc_00310020;  // 00310035 jb 0x00310020
loc_00310037:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1Cu)));  // 00310037 mov al, byte ptr [esi+0x1C]
    if ((c.eax & 0xFF) != 0) goto loc_00310069;  // 0031003C jnz 0x00310069
    c.eax = R32(c.esi + 0x14u);  // 0031003E mov eax, [esi+0x14]
    c.edi = 0u;  // 00310041 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00310069;  // 00310045 jbe 0x00310069
loc_00310047:
    c.eax = R32(c.esi + 0xCu);  // 00310047 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax + c.edi * 4);  // 0031004A mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 0031004D mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00310052);  // 0031004F call [edx+0x44]
    if ((c.eax & 0xFF) == 0) {  // 00310054 jnz 0x00310061
        c.eax = R32(c.esi + 0xCu);  // 00310056 mov eax, [esi+0x0C]
        c.ecx = R32(c.eax + c.edi * 4);  // 00310059 mov ecx, [eax+edi*4]
        c.edx = R32(c.ecx);  // 0031005C mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x3Cu), 0x00310061);  // 0031005E call [edx+0x3C]
    }
    c.eax = R32(c.esi + 0x14u);  // 00310061 mov eax, [esi+0x14]
    c.edi = c.edi + 1u;  // 00310064 inc edi
    if (c.edi < c.eax) goto loc_00310047;  // 00310067 jb 0x00310047
loc_00310069:
    c.edi = Pop(c);  // 00310069 pop edi
    return Ret(c);  // 0031006A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00310010) { decomp::exact::Panel_Draw(ctx); }
