// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_FindLevelScriptModule (002F54C0)
// the level script module entry for a level name (_stricmp against each level's name), 0 when none
void G_FindLevelScriptModule(X86Context& c) {
    Push(c, 0x8325D0u);  // 002F54C0 push 0x8325D0
    Push(c, c.esi);  // 002F54C5 push esi
    CallAt(c, 0x001F1443, 0x002F54CB);  // 002F54C6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F54CB add esp, 0x08
    if (c.eax == 0) {  // 002F54D0 jnz 0x002F54D8
        c.eax = 0x4588D0u;  // 002F54D2 mov eax, 0x4588D0
        return Ret(c);  // 002F54D7 ret
    }
    Push(c, 0x82BC60u);  // 002F54D8 push 0x82BC60
    Push(c, c.esi);  // 002F54DD push esi
    CallAt(c, 0x001F1443, 0x002F54E3);  // 002F54DE call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F54E3 add esp, 0x08
    if (c.eax == 0) {  // 002F54E8 jnz 0x002F54F0
        c.eax = 0x4AF780u;  // 002F54EA mov eax, 0x4AF780
        return Ret(c);  // 002F54EF ret
    }
    Push(c, 0x82BC58u);  // 002F54F0 push 0x82BC58
    Push(c, c.esi);  // 002F54F5 push esi
    CallAt(c, 0x001F1443, 0x002F54FB);  // 002F54F6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F54FB add esp, 0x08
    if (c.eax == 0) {  // 002F5500 jnz 0x002F5508
        c.eax = 0x4E8F30u;  // 002F5502 mov eax, 0x4E8F30
        return Ret(c);  // 002F5507 ret
    }
    Push(c, 0x82BC48u);  // 002F5508 push 0x82BC48
    Push(c, c.esi);  // 002F550D push esi
    CallAt(c, 0x001F1443, 0x002F5513);  // 002F550E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F5513 add esp, 0x08
    if (c.eax == 0) {  // 002F5518 jnz 0x002F5520
        c.eax = 0x52B580u;  // 002F551A mov eax, 0x52B580
        return Ret(c);  // 002F551F ret
    }
    Push(c, 0x82BC3Cu);  // 002F5520 push 0x82BC3C
    Push(c, c.esi);  // 002F5525 push esi
    CallAt(c, 0x001F1443, 0x002F552B);  // 002F5526 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F552B add esp, 0x08
    if (c.eax == 0) {  // 002F5530 jnz 0x002F5538
        c.eax = 0x564950u;  // 002F5532 mov eax, 0x564950
        return Ret(c);  // 002F5537 ret
    }
    Push(c, 0x82CC0Cu);  // 002F5538 push 0x82CC0C
    Push(c, c.esi);  // 002F553D push esi
    CallAt(c, 0x001F1443, 0x002F5543);  // 002F553E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F5543 add esp, 0x08
    if (c.eax == 0) {  // 002F5548 jnz 0x002F5550
        c.eax = 0x5B3DC0u;  // 002F554A mov eax, 0x5B3DC0
        return Ret(c);  // 002F554F ret
    }
    Push(c, 0x82BC34u);  // 002F5550 push 0x82BC34
    Push(c, c.esi);  // 002F5555 push esi
    CallAt(c, 0x001F1443, 0x002F555B);  // 002F5556 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F555B add esp, 0x08
    if (c.eax == 0) {  // 002F5560 jnz 0x002F5568
        c.eax = 0x601E40u;  // 002F5562 mov eax, 0x601E40
        return Ret(c);  // 002F5567 ret
    }
    Push(c, 0x82BC28u);  // 002F5568 push 0x82BC28
    Push(c, c.esi);  // 002F556D push esi
    CallAt(c, 0x001F1443, 0x002F5573);  // 002F556E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F5573 add esp, 0x08
    if (c.eax == 0) {  // 002F5578 jnz 0x002F5580
        c.eax = 0x65F680u;  // 002F557A mov eax, 0x65F680
        return Ret(c);  // 002F557F ret
    }
    Push(c, 0x82BC20u);  // 002F5580 push 0x82BC20
    Push(c, c.esi);  // 002F5585 push esi
    CallAt(c, 0x001F1443, 0x002F558B);  // 002F5586 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F558B add esp, 0x08
    if (c.eax == 0) {  // 002F5590 jnz 0x002F5598
        c.eax = 0x690340u;  // 002F5592 mov eax, 0x690340
        return Ret(c);  // 002F5597 ret
    }
    Push(c, 0x82BCC0u);  // 002F5598 push 0x82BCC0
    Push(c, c.esi);  // 002F559D push esi
    CallAt(c, 0x001F1443, 0x002F55A3);  // 002F559E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F55A3 add esp, 0x08
    if (c.eax == 0) {  // 002F55A8 jnz 0x002F55B0
        c.eax = 0x6D04E0u;  // 002F55AA mov eax, 0x6D04E0
        return Ret(c);  // 002F55AF ret
    }
    Push(c, 0x82BCB8u);  // 002F55B0 push 0x82BCB8
    Push(c, c.esi);  // 002F55B5 push esi
    CallAt(c, 0x001F1443, 0x002F55BB);  // 002F55B6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F55BB add esp, 0x08
    if (c.eax == 0) {  // 002F55C0 jnz 0x002F55C8
        c.eax = 0x739560u;  // 002F55C2 mov eax, 0x739560
        return Ret(c);  // 002F55C7 ret
    }
    Push(c, 0x82BCACu);  // 002F55C8 push 0x82BCAC
    Push(c, c.esi);  // 002F55CD push esi
    CallAt(c, 0x001F1443, 0x002F55D3);  // 002F55CE call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F55D3 add esp, 0x08
    if (c.eax == 0) {  // 002F55D8 jnz 0x002F55E0
        c.eax = 0x75E7C0u;  // 002F55DA mov eax, 0x75E7C0
        return Ret(c);  // 002F55DF ret
    }
    Push(c, 0x82BCA0u);  // 002F55E0 push 0x82BCA0
    Push(c, c.esi);  // 002F55E5 push esi
    CallAt(c, 0x001F1443, 0x002F55EB);  // 002F55E6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F55EB add esp, 0x08
    if (c.eax == 0) {  // 002F55F0 jnz 0x002F55F8
        c.eax = 0x78A010u;  // 002F55F2 mov eax, 0x78A010
        return Ret(c);  // 002F55F7 ret
    }
    Push(c, 0x82BC90u);  // 002F55F8 push 0x82BC90
    Push(c, c.esi);  // 002F55FD push esi
    CallAt(c, 0x001F1443, 0x002F5603);  // 002F55FE call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F5603 add esp, 0x08
    c.eax = 0u - c.eax;  // 002F5606 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002F5608 sbb eax, eax
    c.eax = ~c.eax;  // 002F560A not eax
    c.eax = c.eax & 0x7A8AE0u;  // 002F560C and eax, 0x7A8AE0
    return Ret(c);  // 002F5611 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F54C0) { decomp::exact::G_FindLevelScriptModule(ctx); }
